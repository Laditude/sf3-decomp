/* Level-1 routines, batch c (decomp/drv68k/README.md): routines that call level-0 routines already in C
 * (cmd.c, lv0_a.c .. lv0_c.c). Each names the original's address; register interfaces differ from C's where noted. */
#include "drv.h"

/* level-0 routines used here (their address comments are in the files named) */
extern u32 mix_levels_load(u32 a0);                                   /* lv0_a.c 0x1802 */
extern void mix_levels_clear(void);                                   /* lv0_a.c 0x3ADA */
extern void chip_test_tone(u32 d2);                                   /* lv0_a.c 0x2518 */
extern u32 player_status0_set(u32 rec);                               /* lv0_a.c 0x4FC0 */
extern u32 stream_level_poll(u32 a0, u32 a1, u32 d0, u32 d1);         /* lv0_a.c 0x51BE */
extern u32 cmd_exit_flags(u32 d0);                                    /* lv0_b.c 0x1AC2 */
extern u32 ram_test_64k(u32 start, u32 *a0_out);                      /* lv0_b.c 0x247A */
extern u32 step_table_signed(u32 d0);                                 /* lv0_b.c 0x428C */
extern void midi_enqueue_event(u32 d0, u32 d1, u32 d2, u32 rec, u32 *out); /* lv0_b.c 0x505A */
extern u32 curve_lookup(u32 x);                                       /* lv0_c.c 0x44AA */
extern void player_bases(u32 *out);                                   /* lv0_c.c 0x4F5A */
extern void error_report(u32 code);                                   /* lv0_c.c 0x4FFC */

/* work area fields used here (for drv.h later) */
#define CUR_PLAYER      (WORK + 0x1800) /* u16: the current song player's offset (0x200 per player) */
#define EFFECT_END      (WORK + 0x1804) /* u32: end of the effect bank's work memory (bank start + 0x4000 << size code) */
#define EFFECT_CTRL     (WORK + 0x1808) /* u16: a copy of the value written to chip reg 0x402 */
#define BANK_FLAG       (WORK + 0x1827) /* u8: bits 0-1 set: the effect fade tick does nothing */
#define FADE_COUNT      (WORK + 0x1832) /* u8: fade-out steps left (the tick takes 0x20 off each level per step) */
#define EFFECT_COPY_END (WORK + 0x182C) /* u32: where the bank's coefficient copy stopped */
#define BANK_INDEX      (WORK + 0x1848) /* u16: the tone bank (song) number picked by 0x17B8 */
#define BANK_PTR        (WORK + 0x184C) /* u32: the bank table's address picked by 0x17B8 (area map entry's) */
#define EFFECT_FILL     (WORK + 0x1850) /* u32: start of the effect bank's work memory, filled with 0x6000 words */
#define EFFECT_FILL_LEN (WORK + 0x1854) /* u32: its size in bytes */
#define EFFECT_HEADER   (WORK + 0x1858) /* u32: the address of the effect bank's header in sound RAM */
#define MIX_LEVELS      (WORK + 0x187E) /* 16+ u8: the level byte each effect return keeps for chip reg 0x17 */
#define SYS_FLAGS       0x0423          /* host status byte: bit 0 bank table entry past its end, bit 3 no table */

/* 0x126C: the timer tick's effect-bank step (called with the tick's A5/A6 as always). Does nothing while bits 0-1
 * of BANK_FLAG are set or no fade runs. Otherwise takes one step (0x20) off the level bits of reg 0x17 of slots
 * 0-15 where they are not already zero, and counts the fade down; when it reaches zero, loads the new effect bank
 * (effect_bank_load). The original returns with registers left over: nothing reads them */
void effect_fade_tick(void);
void effect_bank_load(void);

void effect_fade_tick(void)
{
    u32 i, r;
    u8 c;
    if (M8(BANK_FLAG) & 3) return;
    if (M8(FADE_COUNT) == 0) return;
    for (i = 0; i < 16; i++) {
        r = CHIP + i * 0x20 + 0x17;
        if (V8(r) & 0xE0) V8(r) = (u8)(V8(r) - 0x20);
    }
    c = (u8)(M8(FADE_COUNT) - 1);
    M8(FADE_COUNT) = c;
    if (c != 0) return;
    effect_bank_load();
}

/* 0x1486 (entered with A0 = where the bank's coefficient block goes, A2 = its source in the bank, D4 = the bank
 * header's byte +0x21; the end of 0x126C): copies 16 longs 5 * b * 16 times from `src` to `dest` (b = 0:
 * nothing; the count is 16 bit like the original's), keeps the source's end in EFFECT_COPY_END and puts the
 * level bytes on the chip (mix_levels_load) */
void effect_bank_copy(u32 dest, u32 src, u32 b)
{
    u32 i, n, d0;
    d0 = (b * 5) & 0xFFFF;
    if (d0 != 0) {
        n = (d0 << 4) & 0xFFFF;              /* the original's word arithmetic: 0 would mean 65536 passes */
        if (n == 0) n = 0x10000;
        while (n--) {
            for (i = 0; i < 16; i++) M32(dest + i * 4) = M32(src + i * 4);
            dest += 64;
            src += 64;
        }
    }
    M32(EFFECT_COPY_END) = src;
    mix_levels_load(0);
}

/* 0x12A8 (the end of 0x126C): load the effect bank named by EFFECT_HEADER: clear the chip's 0x800-0xDFF; fill
 * EFFECT_FILL_LEN/16 times 16 bytes of 0x60006000 at EFFECT_FILL (the original's loop count is off by one: a
 * count of 1 does nothing, a count of 0 in the low word runs 65536 passes); take the header's +0x23 into host
 * byte 0x484 and, by its sign, +0x24 into 0x485 or +0x24/+0x25 into 0x486/0x487; clear the chip's 0xEC0-0xEDF; put
 * (header +0x20 bits 0-1) << 7 and the high half of EFFECT_FILL << 3 together in the chip's reg 0x402 (and
 * EFFECT_CTRL); copy the header's +0x40.. 0x500 bytes to the chip's 0x700-0xBFF; then the rest in
 * effect_bank_copy (EFFECT_END = fill start + 0x4000 << (header +0x20 & 3); 64 bytes cleared there, the copy goes on after them) */
void effect_bank_load(void)
{
    u32 a, hdr, fill, n, d0, d5, d3, k;
    for (a = CHIP + 0x800; a < CHIP + 0xE00; a += 4) V32(a) = 0;
    hdr = M32(EFFECT_HEADER);
    fill = M32(EFFECT_FILL);
    n = M32(EFFECT_FILL_LEN) >> 4;
    if (n != 0) {
        k = (u32)(u16)(n - 1);
        if (k != 0) {
            for (n = k + 1; n; n--, fill += 16) {
                M32(fill) = 0x60006000;
                M32(fill + 4) = 0x60006000;
                M32(fill + 8) = 0x60006000;
                M32(fill + 12) = 0x60006000;
            }
        }
    }
    d0 = M8(hdr + 0x23);
    V8(0x484) = (u8)d0;
    if (d0 != 0) {
        if (!(d0 & 0x80)) {
            V8(0x485) = M8(hdr + 0x24);
        } else {
            V8(0x486) = M8(hdr + 0x24);
            V8(0x487) = M8(hdr + 0x25);
        }
    }
    for (a = CHIP + 0xEC0; a < CHIP + 0xEE0; a += 4) V32(a) = 0;
    d5 = M32(EFFECT_FILL) << 3;
    d0 = ((M8(hdr + 0x20) & 3) << 7) | (d5 >> 16);
    V16(CHIP + 0x402) = (u16)d0;
    M16(EFFECT_CTRL) = (u16)d0;
    for (k = 0; k < 0x140; k++) V32(CHIP + 0x700 + k * 4) = M32(hdr + 0x40 + k * 4);
    d3 = 0x4000;
    if (M8(hdr + 0x20) & 3) d3 <<= (M8(hdr + 0x20) & 3);
    d5 = (d5 >> 3) + d3;
    M32(EFFECT_END) = d5;
    for (k = 0; k < 16; k++) M32(d5 + k * 4) = 0;
    effect_bank_copy(d5 + 64, hdr + 0x540, M8(hdr + 0x21));
}

/* 0x17D4 (the second half of 0x17B8, entered by 0x1758 too): the bank table at BANK_PTR and the song number
 * BANK_INDEX (0-0x7F): the table's first word is the offset (from the table's start) of its records, the second
 * the offset of their end; a record is 18 bytes and the first 16 are the level bytes: copied to MIX_LEVELS and
 * put on the chip (mix_levels_load). No table (0) or a record past the end: the levels are cleared (host flag
 * 0x423 bit 0) */
void mixer_bank_apply(void)
{
    u32 p = M32(BANK_PTR), d, a0, a1, i;
    u16 t;
    if (p == 0) {
        V8(SYS_FLAGS) |= 0x01;
        mix_levels_clear();
        return;
    }
    d = M16(BANK_INDEX);
    a1 = p + (u32)(s32)(s16)M16(p + 2);
    a0 = p + (u32)(s32)(s16)M16(p);
    t = (u16)(d + d);
    a0 += (u32)(s32)(s16)t;
    t = (u16)(t << 3);
    a0 += (u32)(s32)(s16)t;
    if (a0 >= a1) {
        V8(SYS_FLAGS) |= 0x01;
        mix_levels_clear();
        return;
    }
    for (i = 0; i < 4; i++) M32(MIX_LEVELS + i * 4) = M32(a0 + i * 4);
    mix_levels_load(0);
}

/* 0x17B8 (in: D1 a channel number, D3 the song number): the current player's channel record (0x20 bytes each,
 * from WORK + CUR_PLAYER) holds at +4 the address of its bank table; 0: host flag 0x423 bit 3, error code 0x89
 * and the levels cleared. Else BANK_PTR/BANK_INDEX (D3 & 0x7F) are set and mixer_bank_apply does the rest */
void mixer_bank_select(u32 d1, u32 d3)
{
    u32 d2 = (u16)(M16(CUR_PLAYER) + (u16)(d1 << 5));
    u32 p = M32(WORK + 4 + (u32)(s32)(s16)d2);
    if (p == 0) {
        V8(SYS_FLAGS) |= 0x08;
        error_report(0x89);
        mix_levels_clear();
        return;
    }
    M32(BANK_PTR) = p;
    M16(BANK_INDEX) = d3 & 0x7F;
    mixer_bank_apply();
}

/* 0x1AFA, 0x1B36, 0x1B5E, 0x1B6A, 0x1B76, 0x1B82, 0x2432: command table entries that only jump to 0x1AC2
 * (the dispatcher's exit): commands with nothing to do. One C function each (D0: the result flags, here the
 * word, 0 = Z set) */
u32 drv_1afa(u32 d0) { return cmd_exit_flags(d0); }
u32 drv_1b36(u32 d0) { return cmd_exit_flags(d0); }
u32 drv_1b5e(u32 d0) { return cmd_exit_flags(d0); }
u32 drv_1b6a(u32 d0) { return cmd_exit_flags(d0); }
u32 drv_1b76(u32 d0) { return cmd_exit_flags(d0); }
u32 drv_1b82(u32 d0) { return cmd_exit_flags(d0); }
u32 drv_2432(u32 d0) { return cmd_exit_flags(d0); }

/* 0x1E36, command 0B (the original's A4/A5/A6 are set by 0x4F5A and the dispatcher restores A5/A6): stop the
 * level report: clear bit 7 of byte +2 of the record at A4 (0x9800) */
void cmd_level_watch_off(void)
{
    u32 b[3];
    player_bases(b);
    V8(b[0] + 2) &= 0x7F;
}

/* 0x2440 (the shared body of 0x243A and 0x243E; in: D6 the number of 64 KB blocks to test, minus 1): with
 * interrupts off, clears the chip's 0x700-0xBFF, then tests sound RAM from 0x10000 block by block (ram_test_64k);
 * stops at the first bad one. The word at host 0x418 gets 0x7FFF if a block failed, else 0x8000 */
void drv_2440(u32 d6)
{
    u16 sr = sr_get();
    u32 a, n, a0 = 0x10000, d3 = 0x7FFF;
    sr_set(0x2700);
    for (a = CHIP + 0x700; a < CHIP + 0xC00; a += 4) V32(a) = 0;
    for (n = (d6 & 0xFFFF) + 1; n; n--) {
        if (ram_test_64k(a0, &a0)) goto done;
    }
    d3++;
done:
    V16(0x418) = (u16)d3;
    sr_set(sr);
}

/* 0x243E (hardware check 2 of command 89): the test over 15 blocks, 0x10000-0xFFFFF. NOT SAME (untestable): the
 * interpreter's sound RAM ends at 0x80000, so the original can't run it; the body is drv_2440, tested there */
void drv_243e(void)
{
    drv_2440(14);
}

/* 0x2514: the output test tone with 0xEF in reg 0x16 (the entry for the third output of command 89) */
void drv_2514(void)
{
    chip_test_tone(0xEF);
}

/* 0x38C2 (in: A4 a slot record (0x40 bytes: +0x20 the level now, +0x24 its step, +0x28 its target, +0x2E a
 * state byte, +0x30 the address of its envelope table); D5, D6 are passed through, as the original's callers
 * keep D6 across it; out[0] = D5, out[1] = D6 as the original leaves them; D0 (the original's other output) is
 * not read by its callers and isn't returned): set up a slot's level ramp. State byte +0x2E = 6. From the table
 * (bytes 8 and 9): byte 8 = 0 ends (state 7, nothing else); else the step is the signed word of
 * step_table_signed(byte 8) as a 16.16 value divided by 16 (D6), the target is curve_lookup(byte 9) << 16,
 * stored at +0x28. Target == the level (+0x20) (both taken as signed): state 7. Otherwise +0x24 = the step with
 * the sign of (target - level): positive above, negative below. D5 comes back as target + 0x80000000 */
void slot_level_ramp_setup(u32 a4, u32 d5, u32 d6, u32 *out)
{
    u32 a1, d0, d3;
    M8(a4 + 0x2E) = 6;
    a1 = M32(a4 + 0x30) + 8;
    d0 = M8(a1);
    a1++;
    if (d0 == 0) {
        M8(a4 + 0x2E) = (u8)(M8(a4 + 0x2E) + 1);
        out[0] = d5;
        out[1] = d6;
        return;
    }
    d6 = (u32)((s32)(step_table_signed(d0) << 16) >> 4);
    d5 = curve_lookup(M8(a1)) << 16;
    M32(a4 + 0x28) = d5;
    d5 += 0x80000000u;
    d3 = M32(a4 + 0x20) + 0x80000000u;
    if (d5 == d3) {
        M8(a4 + 0x2E) = (u8)(M8(a4 + 0x2E) + 1);
    } else {
        if (d5 > d3) {
            if ((s32)d6 < 0) d6 = 0 - d6;
        } else {
            if ((s32)d6 >= 0) d6 = 0 - d6;
        }
        M32(a4 + 0x24) = d6;
    }
    out[0] = d5;
    out[1] = d6;
}

/* 0x4D28 (the end of 0x4D04, with A5 = a pending-event record (12 bytes, see pending_event_add), A6 = the
 * player's record it points to): play the event: its bytes +1, +2, +3 (the status's low nibble with 0x80, the
 * two data bytes) go to the main loop's MIDI queue (midi_enqueue_event); the record's bit 7 is cleared. The
 * player's countdown +0x20 takes one off; at zero, if bit 0 of its byte +0 is set, bytes +0, +2, +3 are cleared
 * and its status byte goes to the host's player table (player_status0_set). Flattened, as player_tick_running is
 * (lv2_a.c): a note's end costs no calls */
__attribute__((flatten)) void pending_event_fire(u32 a5, u32 a6)
{
    u32 out[2];
    u8 c;
    midi_enqueue_event((M8(a5 + 1) & 0x0F) | 0x80, M8(a5 + 2), M8(a5 + 3), a6, out);
    M8(a5) &= 0x7F;
    c = (u8)(M8(a6 + 0x20) - 1);
    M8(a6 + 0x20) = c;
    if (c != 0) return;
    if (!(M8(a6) & 0x01)) return;
    M8(a6) = 0;
    M8(a6 + 2) = 0;
    M8(a6 + 3) = 0;
    player_status0_set(a6);
}

/* 0x4D04 (in: A5 a pending-event record; the timer loop at 0x4886 calls it for the 32 records): a record
 * with bit 7 set belongs to the player at +8; when that player's bit 6 of byte +0 is clear, the player's long
 * +0x14 is taken off the record's long +4 and, once that is zero or negative, the event plays
 * (pending_event_fire). The original leaves its A6 and some data registers changed: nothing reads them */
void pending_event_tick(u32 a5)
{
    u32 a6, r;
    if (!(M8(a5) & 0x80)) return;
    a6 = M32(a5 + 8);
    if (M8(a6) & 0x40) return;
    r = M32(a5 + 4) - M32(a6 + 0x14);
    M32(a5 + 4) = r;
    if (r != 0 && (s32)r > 0) return;
    pending_event_fire(a5, a6);
}

/* 0x4DD6 (in: D0 the song player (0-7), D2 a signed word, the tempo ratio of 0x1000 = 1.0; out: D0 the player
 * number as masked): the word is kept at +0x36 of the player's record, then the player's step at +0x14 is made
 * from its base step +0x30 (low 16 bits): at or above 0 it is scaled by (1 + d2/0x1000); below 0 it is divided
 * by (1 + |d2|/0x1000) (the divisor word's sum stays within 0x1001-0x9000) */
u32 player_tempo_set(u32 d0, u32 d2)
{
    u32 b[3], rec, d7, div;
    player_bases(b);
    d0 &= 7;
    rec = b[2] + 0x60 * d0;
    V16(rec + 0x36) = (u16)d2;
    d2 &= 0xFFFF;
    if (d2 & 0x8000) {
        div = (u16)((u16)(0 - d2) + 0x1000);
        d7 = (V32(rec + 0x30) & 0xFFFF) * 0x1000;
        V32(rec + 0x14) = (d7 / div) & 0xFFFF;
    } else {
        div = (u16)(d2 + 0x1000);
        d7 = (V32(rec + 0x30) & 0xFFFF) * div;
        V32(rec + 0x14) = d7 >> 12;
    }
    return d0;
}

/* 0x514A (in: A4 a record (0x9800 in the timer loop) whose byte +4 is a countdown): once every 8 calls (the
 * byte counts 7..0; at the borrow it is reset to 7) polls the 8 PCM streams' level meters (stream_level_poll
 * for the stream bytes at WORK+0x1890, pairs, and the kept levels at 0x7A0, pairs) collecting the bits of the
 * streams whose level changed. If the host's level report is on (bit 7 of 0x480) and anything changed: 0x482 =
 * the changed bits, 0x481 = 1, and the chip's words 0x42A and 0x42C = 0x20 */
void stream_levels_report(u32 a4)
{
    u32 a0, a1, d0, d1 = 0;
    u8 c = (u8)(M8(a4 + 4) - 1);
    M8(a4 + 4) = c;
    if (c != 0xFF) return;
    M8(a4 + 4) = 7;
    a0 = WORK + 0x1890;
    a1 = 0x700 + 0xA0;
    for (d0 = 0; d0 < 8; d0++, a0 += 2, a1 += 2)
        d1 = stream_level_poll(a0, a1, d0, d1);
    if (!(V8(0x480) & 0x80)) return;
    if ((d1 & 0xFF) == 0) return;
    V8(0x482) = (u8)d1;
    V8(0x481) = 1;
    V16(CHIP + 0x42A) = 0x20;
    V16(CHIP + 0x42C) = 0x20;
}
