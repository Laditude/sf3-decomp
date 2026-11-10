/* The 68000 sound driver's leaf routines, batch lv0_b (decomp/drv68k/README.md). One C function per original
 * routine, in address order; each names the original's address. Register interfaces are noted where they differ
 * from C's (tools/drv68k/reginfo.py): the fixed bases A5 (the chip, CHIP) and A6 (the work area, WORK) are not
 * parameters; a routine that takes A6 or A4 as a record pointer gets that record's address as a parameter. */
#include "drv.h"

/* work-area layout used here (candidates for drv.h) */
#define SLOTS           (WORK + 0x1000)     /* 32 slot records of 0x40 bytes (the 128 channel records of 0x20 bytes
                                             * that 0x1F54 resets start at WORK itself, 0x1000 bytes) */
#define STREAM_SLOTS    (WORK + 0x1890)     /* per stream (8): two bytes, the left and right slot numbers; bit 7 of
                                             * the first = the stream is running, bit 7 of the second = it is stereo */
#define MIX_FLAGS       (WORK + 0x1831)     /* bit 7: affects how a stream's level bits are written (0x22E6) */
#define MIDI_LOG_POS    (WORK + 0x1868)     /* u16: next free byte of the MIDI message log (ring of 0x400 bytes) */
#define MIDI_LOG        (WORK + 0x2000)
#define SEQ_STREAMS     DATA(drv_seq_streams)   /* 8 sequence-stream records of 0x20 bytes, inside the original's code
                                             * range at 0x5260 (the driver fills them while running) */
#define POINTER_412     0x0412              /* u32 in the host interface: points at a record whose +6 and +7 pick
                                             * the chip's mixer-register groups 0x700 and 0x780 for 0x5842 */

/* 0x1248: on all 32 sound-chip slots, keep only the top 3 bits of chip register 0x16 (and of 0x17 for the first
 * 18 slots) and clear the low 5 bits; slot n's registers are at CHIP + 0x20 * n */
void chip_slots_keep_high_bits(void)
{
    u32 i;
    for (i = 0; i < 18; i++)
        M16(CHIP + 0x16 + i * 0x20) &= 0xE0E0;
    for (; i < 32; i++)
        M8(CHIP + 0x16 + i * 0x20) &= 0xE0;
}

/* 0x1728: the four bytes at 0x1754 must be 0D 0A 0D 0A; if not, bit 4 of the host flag byte 0x421 is set (the
 * driver's start-up check: used at 0x10B2) */
void host_marker_check(void)
{
    if (M8(DATA(drv_marker)) != 0x0D || M8(DATA(drv_marker) + 1) != 0x0A || M8(DATA(drv_marker) + 2) != 0x0D
        || M8(DATA(drv_marker) + 3) != 0x0A)
        M8(0x421) |= 0x10;
}

/* 0x1AC2 (in: D0): the common exit of the command dispatcher (0x1A30) and the target of the table entries for
 * commands that do nothing. The original only sets the flags from D0's low word before returning. Returns D0's low
 * word (0 = Z set) */
u32 cmd_exit_flags(u32 d0)
{
    return d0 & 0xFFFF;
}

/* 0x1F54: reset the 128 channel records (0x20 bytes each, 16 per song player, from WORK) and the 8 song players'
 * seven words at +0x40..+0x4C; two words of the work area (+0x1800, +0x180A) are cleared. Each record gets zeros
 * in bytes +0, +1, +3, +4..+7 and word +8, 0x7F in the words +0x10, +0x12, +0x14, +0x18, +0x1A, and the address of
 * its player in the long at +0x1C */
void slots_and_players_reset(void)
{
    u32 rec = WORK, p, i, k;
    M16(WORK + 0x1800) = 0;
    M16(WORK + 0x180A) = 0;
    for (p = PLAYERS; p < PLAYERS + 8 * 96; p += 96) {
        for (k = 0x40; k <= 0x4C; k += 2)
            M16(p + k) = 0;
        for (i = 0; i < 16; i++, rec += 0x20) {
            M8(rec + 0) = 0;
            M8(rec + 1) = 0;
            M8(rec + 3) = 0;
            M32(rec + 4) = 0;
            M16(rec + 8) = 0;
            M16(rec + 0x10) = 0x7F;
            M16(rec + 0x12) = 0x7F;
            M16(rec + 0x14) = 0x7F;
            M16(rec + 0x18) = 0x7F;
            M16(rec + 0x1A) = 0x7F;
            M32(rec + 0x1C) = p & 0xFFFF;
        }
    }
}

/* 0x20C2, command 82 (in: A0 the parameter bytes): the overall volume, 0-15: the low 4 bits of the first
 * parameter go to the chip's register 0x401 and to the word at 0x7F6 */
void cmd_master_volume(const u8 *p)
{
    u32 v = p[0] & 0xF;
    M8(CHIP + 0x401) = (u8)v;
    M16(0x7F6) = (u16)v;
}

/* 0x22E6, command 8A (in: A0 the parameter bytes): change a running PCM stream's settings. p[0] & 7 is the
 * stream; if the stream isn't running (bit 7 of its first slot byte clear) nothing happens. Otherwise for the
 * stream's slot(s) (mono: the first; stereo: both, the second one marked by bit 7 of the second slot byte) this
 * writes chip register 0x16 from p[1] (low 5 bits forced on unless MIX_FLAGS bit 7 is set; mono: cleared when
 * it is; the second slot of a stereo pair gets 0x10 added), register 0x0D from p[6], the word at 0x10 from p[2..3],
 * register 0x15 from p[4] (first slot) and p[5] (second slot), and copies the 0x16 value into the slot record
 * (SLOTS + slot * 0x40 + 4) */
void cmd_stream_params(const u8 *p)
{
    u32 i = (p[0] & 7) * 2;
    u32 s0 = M8(STREAM_SLOTS + i), s1, d0, a, b;
    if (!(s0 & 0x80))
        return;
    s1 = M8(STREAM_SLOTS + i + 1);
    if (s1 & 0x80) {                                    /* stereo: both slots */
        a = (s0 & 0x1F) << 5;
        b = (s1 & 0x1F) << 5;
        d0 = p[1] & 0xE0;
        if (!(M8(MIX_FLAGS) & 0x80))
            d0 |= 0x0F;
        M8(CHIP + 0x16 + a) = (u8)d0;
        M8(CHIP + 0x0D + a) = p[6];
        M8(SLOTS + 4 + a * 2) = (u8)d0;
        d0 |= 0x10;
        M8(CHIP + 0x16 + b) = (u8)d0;
        M8(CHIP + 0x0D + b) = p[6];
        M8(SLOTS + 4 + b * 2) = (u8)d0;
        d0 = ((u32)p[2] << 8) | p[3];
        M16(CHIP + 0x10 + a) = (u16)d0;
        M16(CHIP + 0x10 + b) = (u16)d0;
        M8(CHIP + 0x15 + a) = p[4];
        M8(CHIP + 0x15 + b) = p[5];
    } else {                                            /* mono: the first slot only */
        a = (s0 & 0x1F) << 5;
        d0 = p[1];
        if (M8(MIX_FLAGS) & 0x80)
            d0 &= 0xE0;
        M8(CHIP + 0x16 + a) = (u8)d0;
        M8(CHIP + 0x0D + a) = p[6];
        M8(SLOTS + 4 + a * 2) = (u8)d0;
        M16(CHIP + 0x10 + a) = (u16)(((u32)p[2] << 8) | p[3]);
        M8(CHIP + 0x15 + a) = p[4];
    }
}

/* 0x247A (in: A0 the start): test 0x10000 bytes of sound RAM from `start` as 0x4000 longs: each is replaced by
 * 0x55555555 and then 0xAAAAAAAA and must read back; a good one is restored. Returns 1 for a failure (the original
 * sets the carry flag), else 0; *a0_out gets the address where it stopped (the original's A0: the failing long,
 * or start + 0x10000) */
u32 ram_test_64k(u32 start, u32 *a0_out)
{
    u32 a0 = start, n, saved;
    for (n = 0; n < 0x4000; n++) {
        saved = M32(a0);
        M32(a0) = 0x55555555;
        if (M32(a0) != 0x55555555)
            goto fail;
        M32(a0) = 0xAAAAAAAA;
        if (M32(a0) != 0xAAAAAAAA)
            goto fail;
        M32(a0) = saved;
        a0 += 4;
    }
    *a0_out = a0;
    return 0;
fail:
    *a0_out = a0;
    return 1;
}

/* 0x2584, command 8B (in: A0 the parameter bytes): for a stream's two slots (p[0] & 7 picks the stream) set the
 * slot records' flag byte +0x34 to 0x80 and bit 7 of +0x3B; if bit 7 of p[0] is clear, the second slot instead gets
 * +0x34 = 0 and bit 7 of +0x3B cleared */
void cmd_8b_stream_flags(const u8 *p)
{
    u32 i = (p[0] & 7) * 2;
    u32 a = ((u32)M8(STREAM_SLOTS + i) & 0x1F) << 6;
    u32 b;
    M8(SLOTS + 0x34 + a) = 0x80;
    M8(SLOTS + 0x3B + a) |= 0x80;
    b = ((u32)M8(STREAM_SLOTS + i + 1) & 0x1F) << 6;
    if (p[0] & 0x80) {
        M8(SLOTS + 0x34 + b) = 0x80;
        M8(SLOTS + 0x3B + b) |= 0x80;
    } else {
        M8(SLOTS + 0x34 + b) = 0;
        M8(SLOTS + 0x3B + b) &= 0x7F;
    }
}

/* 0x2A3A (in: A1 the message's 4 bytes): append a MIDI message to the log ring at MIDI_LOG (0x400 bytes, position
 * MIDI_LOG_POS): a status byte made of the first byte's low nibble (as the high nibble, bit 7 set) and the second's
 * low nibble, then one data byte if the status is 0xC0-0xDF (program change, channel pressure), else two. The
 * 0x29DC call to this is nopped at start-up unless the host's option byte says to keep it */
void midi_msg_log(const u8 *msg)
{
    u32 pos = M16(MIDI_LOG_POS) & 0x3FF;
    u8 st = (u8)((u8)(msg[0] << 4) | 0x80 | (msg[1] & 0xF));
    M8(MIDI_LOG + pos) = st;
    pos = (pos + 1) & 0x3FF;
    M8(MIDI_LOG + pos) = msg[2];
    if (!(st >= 0xC0 && st < 0xE0)) {
        pos = (pos + 1) & 0x3FF;
        M8(MIDI_LOG + pos) = msg[3];
    }
    pos = (pos + 1) & 0x3FF;
    M16(MIDI_LOG_POS) = (u16)pos;
}

/* 0x2E84: set bit 3 of the host flag byte 0x422 */
void drv_2e84(void)
{
    M8(0x422) |= 0x08;
}

/* 0x3684 (in: A2 the tone/voice record, A4 the slot record): load a slot's envelope numbers from a 4-byte entry of
 * the table whose address is the long at 0x37A4 (its word +6 is the entry area's offset; entry = tone byte +0x1F).
 * Each of the entry's four bytes indexes the word table at 0x42AA: the slot record gets +0x18 = first >> 2,
 * +0x10 (long) = second << 8 (and a copy at +0x14), +0x1A = third >> 4, +0x1C = that value (halved if the fourth's
 * >> 6 is zero) and +0x1E = fourth's >> 6 doubled less one (0 if zero); +0xC is cleared and bit 5 of +0 is set */
void slot_env_load(u32 tone, u32 slot)
{
    u32 a1, w2, w3;
    M32(slot + 0x0C) = 0;
    a1 = M32(DATA(drv_note_cells) + 4);
    a1 += M16(a1 + 6);
    a1 += (u32)M8(tone + 0x1F) * 4;
    M16(slot + 0x18) = M16(DATA(drv_squares) + (u32)M8(a1) * 2) >> 2;
    M32(slot + 0x10) = (u32)M16(DATA(drv_squares) + (u32)M8(a1 + 1) * 2) << 8;
    w2 = M16(DATA(drv_squares) + (u32)M8(a1 + 2) * 2) >> 4;
    M16(slot + 0x1A) = (u16)w2;
    w3 = M16(DATA(drv_squares) + (u32)M8(a1 + 3) * 2) >> 6;
    if (w3 == 0)
        w2 >>= 1;
    else
        w3 = w3 * 2 - 1;
    M16(slot + 0x1C) = (u16)w2;
    M16(slot + 0x1E) = (u16)w3;
    M32(slot + 0x14) = M32(slot + 0x10);
    M8(slot) |= 0x20;
}

/* 0x3A7A: write 0x10 to chip register 0 of each of the 32 slots */
void chip_slots_write_0x10(void)
{
    u32 i;
    for (i = 0; i < 32; i++)
        M8(CHIP + i * 0x20) = 0x10;
}

/* 0x3AAC (the original also loads A5 = CHIP, which C has fixed): set the low 5 bits of chip register 0x0B of each of
 * the 32 slots */
void chip_slots_or_1f_at_0b(void)
{
    u32 i;
    for (i = 0; i < 32; i++)
        M8(CHIP + 0x0B + i * 0x20) |= 0x1F;
}

/* 0x3AFE: clear the chip's 0x400 bytes from 0x800 (the original shares its loop with 0x3B18) */
void chip_clear_0800(void)
{
    u32 a;
    for (a = CHIP + 0x800; a < CHIP + 0xC00; a += 4)
        M32(a) = 0;
}

/* 0x3B18: clear the chip's 0x200 bytes from 0xC00 */
void chip_clear_0c00(void)
{
    u32 a;
    for (a = CHIP + 0xC00; a < CHIP + 0xE00; a += 4)
        M32(a) = 0;
}

/* 0x428C (in: D0 a byte, out: D0): a word from the 0x42AA table by the byte's low 7 bits, negated if bit 7 of the
 * byte is set. Callers pass a byte (the original keeps D0's upper word as it was; here it comes back 0) */
u32 step_table_signed(u32 d0)
{
    u32 v = M16(DATA(drv_squares) + (d0 & 0x7F) * 2);
    if (d0 & 0x80)
        v = (0 - v) & 0xFFFF;
    return v;
}

/* 0x466C: only sets the carry flag (a command-handler result: "failed"); returns 1 for carry set */
u32 drv_466c(void)
{
    return 1;
}

/* 0x4EA8: step the chip's volume register 0x401 up from 1 to the value at 0x7F6 (0-15, from command 82), one
 * value per ~128-iteration wait (wrapping 15 -> 0), so the volume ramps up instead of jumping; the register gets
 * every value 1, 2, ... up to the target (target 0: 1..15 then 0) */
void master_volume_ramp(void)
{
    u32 target = M16(0x7F6), v = 1;
    volatile u32 n;
    for (;;) {
        M8(CHIP + 0x401) = (u8)v;
        for (n = 0; n < 128; n++)
            ;
        if (v == target)
            break;
        v = (v + 1) & 0xF;
    }
}

/* 0x4FDE (A6 = a song player's record): post the player's result byte (+3) in the host interface, at 0x781 + 2 *
 * (the player's number, +1) */
void player_result_post(u32 rec)
{
    M8(0x781 + (u32)M8(rec + 1) * 2) = M8(rec + 3);
}

/* 0x505A (in: D0 status byte, D1 first data byte, D2 second data byte, A6 the song player's record; out: D0, D2):
 * queue a MIDI-style event for the main loop's player (same ring as command 09: MIDI_QUEUE, MIDI_PUT) as four bytes:
 * the status's bits 4-6, its low nibble plus the player's number (+1) in bits 5-7, D1, D2. For a note-on (0x9n)
 * the second data byte is first lowered by the player's +0x22 (+0x24 if bit 4 of its +0 is set), to a minimum of 0.
 * out[0] = D0 (its low byte cut to the high nibble), out[1] = D2 as changed */
void midi_enqueue_event(u32 d0, u32 d1, u32 d2, u32 rec, u32 *out)
{
    u32 hi = d0 & 0xF0, vel = d2 & 0xFF, sub, i, q;
    u8 b0 = (u8)((d0 >> 4) & 7);
    u8 b1;
    u16 sr;
    if (hi == 0x90) {
        sub = M8(rec + 0x22);
        if (M8(rec) & 0x10)
            sub = M8(rec + 0x24);
        vel = vel >= sub ? vel - sub : 0;
    }
    b1 = (u8)((d0 & 0xF) | (u8)(M8(rec + 1) << 5));
    sr = sr_get();
    sr_set(0x2700);
    i = M8(MIDI_PUT);
    M8(MIDI_PUT) = (u8)(i + 1);
    q = MIDI_QUEUE + i * 4;
    M32(q) = ((u32)b0 << 24) | ((u32)b1 << 16) | ((u32)(d1 & 0xFF) << 8) | vel;   /* the original's 4 byte stores (one long
                                                         * here: GCC 14.2 got the third of four byte stores wrong) */
    sr_set(sr);
    out[0] = (d0 & 0xFFFFFF00u) | hi;
    out[1] = (d2 & 0xFFFFFF00u) | vel;
}

/* 0x51FE: read the next event of one of the 8 sequence streams (records at SEQ_STREAMS, 0x20 bytes: +0 read
 * pointer, +4 return/loop point (0 = none), +8 restart point, +0xC base of the song's data, +0x10 current and +0x14
 * restart entry of the table of start values, +0x18 repeat counter).
 *   mode 0: read the next event from the stream's pointer
 *   mode 1: start the stream: a0 = header; the stream's data starts at the header + the signed word at +4 (that's
 *           also the base); pointers cleared; then read the first event
 *   mode 2: set the stream's base to header + signed word at +4, the restart entry to header + word at +6 (0 =
 *           none), and take the first pair of longs (header + 8) as the start values
 *   mode 3: take the next pair of start values; at the end of the table (current = base) go back to the restart
 *           entry; if there is none the result is 1
 * An event: notes (first byte 0-0x7F: key/length byte, three more bytes: two sums of delay/length values), or
 * a control byte >= 0x80 (80-83: end, repeat with a jump, call/return, end marker; 88-8F: add a constant to the
 * sums; A0-BF, C0-DF, E0-EF: a note-like event with extra bytes; others: end, result 0xFF).
 * Results (out[0..4], the registers the callers read): d0 = the result code (0 an event or start values, 1 the end,
 * 0xFF an unknown control byte) plus the event's low nibble (with 0x10 if flagged) times 0x100; d1 = the first sum
 * (the delay), d2 = the second sum, d3 = the event's class (0x90 for a note, else its high nibble; 0x13E or 0x1C6 for the end / unknown results), d4 = d4 with its
 * halves swapped and d5's low byte added to its low byte. Modes 2 and 3 take the caller's d2, d4, d5. In mode 3's
 * "no restart entry" end, d1 is the stream number times 0x20 and d2/d3 are whatever the caller had in D6/D3
 * (here 0); the original also leaves D5-D7 in ways its callers don't use */
void seq_step(u32 mode, u32 stream, u32 d2, u32 d4, u32 d5, u32 a0, u32 *out)
{
    u32 rec = SEQ_STREAMS + (u32)(s32)(s16)(u16)(stream << 5);
    u32 d0 = 0, d1 = (stream << 5) & 0xFFFF, d3 = 0, d6 = 0, d7, a2, base;
    u16 m = (u16)(mode << 1);

    if (m == 0) {
        a0 = M32(rec);
        goto play;
    } else if (m == 2) {
        a0 += (u32)(s32)(s16)M16(a0 + 4);
        M32(rec) = a0;
        M32(rec + 0x0C) = a0;
        M32(rec + 4) = 0;
        M8(rec + 0x18) = 0;
        goto play;
    } else if (m == 4) {
        a2 = a0 + (u32)(s32)(s16)M16(a0 + 4);
        M32(rec + 0x0C) = a2;
        M32(rec + 0x14) = 0;
        d7 = M16(a0 + 6);
        if (d7 != 0)
            M32(rec + 0x14) = d7 + a0;
        a2 = a0 + 8;
        goto start_values;
    } else if (m == 6) {
        a2 = M32(rec + 0x10);
        if (a2 == M32(rec + 0x0C)) {
            if (M32(rec + 0x14) == 0) {
                d0 = 1;
                goto finish;
            }
            M32(rec + 0x10) = M32(rec + 0x14);
            a2 = M32(rec + 0x10);
        }
        goto start_values;
    }
    return;                                     /* other modes: not used by the driver */

start_values:
    d1 = M32(a2);
    d6 = M32(a2 + 4);
    M32(rec + 0x10) = a2 + 8;
    d0 = 0;
    goto finish;

play:
    d0 = d1 = d2 = d3 = d4 = d5 = d6 = 0;
again:
    d2 = M8(a0++);
    if (d2 > 0x7F)
        goto control;
    d4 = (d4 & ~0xFFu) | M8(a0++);
    d5 = (d5 & ~0xFFu) | M8(a0++);
    d7 = d2;
    d7 = (d7 << 2) & 0xFFFF;                    /* word arithmetic, upper word 0 */
    d3 = d7;
    d7 = ((d7 & 0xFF) << 1) & 0xFFFF;
    d3 = (d3 & ~0xFFu) | M8(a0++);
    d6 += d3;
    d7 = (d7 & ~0xFFu) | M8(a0++);
    d1 += d7;
    d2 &= 0xF;
    d3 = 0x90;
after_event:
    if (M16(rec + 0x18) != 0) {
        u8 c = (u8)(M8(rec + 0x18) - 1);
        M8(rec + 0x18) = c;
        if (c == 0) {
            M32(rec) = M32(rec + 8);
            goto finish;
        }
    }
    M32(rec) = a0;
    goto finish;

control:
    d7 = (d2 - 0x80) * 2;                       /* handler by the control byte (the original's jump table at 0x539C) */
    if (d2 == 0x81) {                           /* repeat: count, then jump to base + offset */
        d7 = (u32)M8(a0++) << 8;
        d7 |= M8(a0++);
        M8(rec + 0x18) = M8(a0++);
        M32(rec + 8) = a0;
        base = M32(rec + 0x0C);
        a0 = base + d7;
        goto again;
    } else if (d2 == 0x82) {                    /* call/return point */
        d7 = M8(a0++);
        d1 += d7;
        if (M32(rec + 4) == 0)
            M32(rec + 4) = a0;
        else
            a0 = M32(rec + 4);
        goto again;
    } else if (d2 == 0x83) {                    /* end marker: result 1, the pointer isn't advanced */
        d0 = 1;
        d3 = 0x13E;                             /* the original leaves its jump-table word in D3 */
        goto finish;
    } else if ((d2 >= 0xC0 && d2 <= 0xDF) || (d2 >= 0xA0 && d2 <= 0xBF) || (d2 >= 0xE0 && d2 <= 0xEF)) {
        u32 flag;
        if (d2 >= 0xC0 && d2 <= 0xDF) {         /* one extra byte (d4) */
            d4 = (d4 & ~0xFFu) | M8(a0++);
            flag = d4 & 0x80;
            d4 &= ~0x80u;
        } else if (d2 >= 0xE0) {                /* one extra byte (d5), d4 = 0 */
            d4 = 0;
            d5 = (d5 & ~0xFFu) | M8(a0++);
            flag = d5 & 0x80;
            d5 &= ~0x80u;
        } else {                                /* two extra bytes (d4, d5) */
            d4 = (d4 & ~0xFFu) | M8(a0++);
            d5 = (d5 & ~0xFFu) | M8(a0++);
            flag = d4 & 0x80;
            d4 &= ~0x80u;
        }
        d3 = d2;
        d2 &= 0xF;
        if (flag)
            d2 |= 0x10;
        d3 &= 0xF0;
        d7 = M8(a0++);
        d1 += d7;
        goto after_event;
    } else if (d2 >= 0x88 && d2 <= 0x8B) {      /* add a constant to the first sum */
        d3 = M16(DATA(drv_seq_add) + (d7 & 0xFFFF));
        d6 += d3;
        goto again;
    } else if (d2 >= 0x8C && d2 <= 0x8F) {      /* add a constant to the second sum */
        d3 = M16(DATA(drv_seq_add) + (d7 & 0xFFFF));
        d1 += d3;
        goto again;
    }
    d0 = 0xFF;                                  /* anything else: result 0xFF, pointer not advanced */
    d3 = 0x1C6;                                 /* (the jump-table word again) */

finish:
    {
        u32 old = d0;
        d0 = (d0 & 0xFFFF0000u) | ((((d0 & 0xFF00u) | (d2 & 0xFF)) << 8) & 0xFFFF);
        d0 += old;
        d2 = d6;
        d4 = (d4 << 16) | (d4 >> 16);
        d4 = (d4 & ~0xFFu) | ((d4 + d5) & 0xFF);
    }
    out[0] = d0;
    out[1] = d1;
    out[2] = d2;
    out[3] = d3;
    out[4] = d4;
}

/* one chip level word of 0x5842: ((table byte - base) * gain + 0x40) >> 7, plus base, as the high byte of a word.
 * All the arithmetic is 16 bits wide, as in the original */
static u16 fade_word(u32 table_byte, u32 base, u32 gain)
{
    s32 p = (s32)(s16)(u16)(table_byte - base) * (s32)(s16)gain;
    u16 w = (u16)(p + 0x40);
    w = (u16)((s16)w >> 7);
    w = (u16)(w + base);
    return (u16)(w << 8);
}

/* one of 0x5842's three values (k = 0, 2, 4 picks the fields: step +6+k, countdown +0x20+k, rate +0x26+k): if it is not at
 * its target, set flag +0x2C bit 0, add the step, take the rate off the countdown, and jump to the target when the
 * countdown does not stay above 0; the result keeps 7 bits. (Split out of the main routine also because GCC 14.2 at -O2
 * miscompiled the flag byte's address when the three were written out in one function.) */
static u32 fade_value(u32 rec, u32 k, u32 cur, u32 target)
{
    u8 sub, old;
    if (cur == target)
        return cur;
    sub = M8(rec + 0x26 + k);
    M8(rec + 0x2C) |= 1;
    cur = (cur + M8(rec + 6 + k)) & 0xFF;
    old = M8(rec + 0x20 + k);
    M8(rec + 0x20 + k) = (u8)(old - sub);
    if (!(old > sub))
        cur = target;
    return cur & 0x7F;
}

/* the four level tables of 0x5842 (0x5EFE, 0x5FA8, 0x6052 and 0x60FC in the original, 0x88 bytes each): triangles over
 * the second value's circle of 128 that peak (127) at 0, 0x20, 0x40 and 0x60 and fall by 4 a step to 0. Worked out
 * here: they are the original's bytes for 0..0x87 (past those it reads its own code; the values only reach 0x7F) */
static u32 fade_triangle(u32 i, u32 peak)
{
    u32 d = (i - peak) & 0x7F;
    s32 v;
    if (d > 64) d = 128 - d;
    v = 128 - 4 * (s32)d;
    return v < 0 ? 0 : v > 127 ? 127 : (u32)v;
}

/* 0x5842 (A6 = a fading record; in: D2-D4 the three targets, D5-D7 the three current values, all bytes): move each of
 * the record's three values (+0, +2, +4: volume-like 0-0x7F levels) a step towards its target: when current != target,
 * flag +0x2C bit 0 is set, the value gets the step at +6/+8/+0xA added, and the countdown at +0x20/+0x22/+0x24 loses the
 * rate at +0x26/+0x28/+0x2A; the value jumps to the target when the countdown runs out (does not stay above 0). The
 * values are stored, then the chip's mixer words (group A4 = 0x700 + the byte at pointer-at-0x412's +6) get new
 * levels worked out from table lookups: +0x5A from the first value; +0x4C from the third (folded to 0-0x3F around bit
 * 6); a 2-D table (at 0x5A6A, 0x21 wide) by the folded second and third values goes into the A3 words (+8, +0xA) of
 * group 0x780, and +0x4E..+0x58 from the tables at 0x5EFE, 0x5FA8, 0x6052, 0x60FC and 0x61C8 (twice: by the second
 * value and by 0x80 minus it; the first four are triangles, fade_triangle), scaled by a gain from the table at 0x5EAC.
 * The names of these three values (volume, pan, ...) aren't settled */
void mixer_fade_step(u32 rec, u32 d2, u32 d3, u32 d4, u32 d5, u32 d6, u32 d7)
{
    u32 a2 = M32(POINTER_412);
    u32 a4 = CHIP + 0x700 + M8(a2 + 6);
    u32 a3 = CHIP + 0x780 + M8(a2 + 7);
    u32 d0, g, t1, t4, idx;
    d2 &= 0xFF; d3 &= 0xFF; d4 &= 0xFF; d5 &= 0xFF; d6 &= 0xFF; d7 &= 0xFF;

    M8(rec + 0x2C) &= 0xFE;
    d5 = fade_value(rec, 0, d5, d2);
    d6 = fade_value(rec, 2, d6, d3);
    d7 = fade_value(rec, 4, d7, d4);
    M8(rec) = (u8)d5;
    M8(rec + 2) = (u8)d6;
    M8(rec + 4) = (u8)d7;

    M16(a4 + 0x5A) = (u16)((u32)M8(DATA(drv_tab_58f8) + d5) << 8);
    d0 = (d7 & 0x40) ? ((0x80 - d7) & 0xFF) : d7;
    M16(a4 + 0x4C) = (u16)((u32)M8(DATA(drv_tab_599a) + d0) << 8);

    t4 = d0 & 0x3F;                                     /* d0 still the folded third value */
    if (t4 & 0x20)
        t4 = (0x40 - d0) & 0xFF;
    d0 = (d6 & 0x40) ? ((0x80 - d6) & 0xFF) : d6;
    t1 = d0 & 0x3F;
    if (t1 & 0x20)
        t1 = (0x40 - d0) & 0xFF;
    idx = (t1 * 0x20 + t1 + t4) & 0xFFFF;
    d0 = M8(DATA(drv_tab_5a6a) + idx);
    if (d6 & 0x40) {
        d0 = (d0 + M16(a3)) & 0xFFFF;
        M16(a3 + 8) = (u16)d0;
        M16(a3 + 0xA) = M16(a3 + 2);
    } else {
        d0 = (d0 + M16(a3 + 2)) & 0xFFFF;
        M16(a3 + 8) = M16(a3);
        M16(a3 + 0xA) = (u16)d0;
    }

    g = M8(DATA(drv_tab_5eac) + t4);
    M16(a4 + 0x4E) = fade_word(fade_triangle(d6, 0x00), 0x20, g);
    M16(a4 + 0x50) = fade_word(fade_triangle(d6, 0x20), 0x20, g);
    M16(a4 + 0x52) = fade_word(fade_triangle(d6, 0x40), 0x20, g);
    M16(a4 + 0x54) = fade_word(fade_triangle(d6, 0x60), 0x20, g);
    M16(a4 + 0x58) = fade_word(M8(DATA(drv_tab_61c8) + d6), 0x50, g);
    M16(a4 + 0x56) = fade_word(M8(DATA(drv_tab_61c8) + ((0x80 - d6) & 0xFF)), 0x50, g);
}
