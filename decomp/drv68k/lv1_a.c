/* The sound driver's routines of level 1, batch lv1_a (decomp/drv68k/README.md; brief: Work/sound_driver/BRIEF_DRV.md):
 * routines that call only the level-0 ones in cmd.c, lv0_a.c, lv0_b.c and lv0_c.c. Each routine names the original's
 * address; the original's register interface (tools/drv68k/reginfo.py) is noted where it differs from C's. Names are
 * our own. */
#include "drv.h"

/* host and player areas sit at sound RAM addresses under 0x1000: GCC takes them for null-pointer use */
#pragma GCC diagnostic ignored "-Warray-bounds"
#pragma GCC diagnostic ignored "-Wnull-dereference"

/* work-area and host layout used here, more than once (to move into drv.h later) */
#define HOST_FLAGS_421  0x0421          /* host status bytes 0x421, 0x422: bits the driver raises to report trouble */
#define HOST_FLAGS_422  0x0422
#define MIXER_BLOCK_PTR 0x0412          /* u32 in the host interface: the address of the host's mixer block */
#define PLAYER_FLAGS    0x0780          /* 8 pairs of u8, one pair per song player (bit 2: a fade is running) */
#define NOTES           0x9C00          /* 32 records of 12 bytes: the notes the song players have sounding (+0 bit 7 in
                                         * use, +1 channel, +2 key, +3 velocity, +8 the long: the owner's player record) */
#define AREA_MAP        0x0500          /* the current area map: 32 entries of 8 bytes */
#define AREA_LISTS      0xA000          /* the loaded areas' lists of entries, up to AREA_LISTS_END */
#define AREA_LISTS_END  0xB000

/* the level-0 routines used here (the files named above) */
extern void player_levels_to_chip(u32 off, u32 rec);              /* 0x1D76 */
extern u32 step_table_signed(u32 d0);                             /* 0x428C */
extern u32 curve_lookup(u32 x);                                   /* 0x44AA */
extern void slots_stop_all(void);                                 /* 0x2C88 */
extern void chip_fade_out(void);                                  /* 0x4DEE */
extern void chip_fade_wait(void);                                 /* 0x4E28 */
extern void master_volume_ramp(void);                             /* 0x4EA8 */
extern u32 cmd_exit_flags(u32 d0);                                /* 0x1AC2 */
extern void drv_55f2(void);                                       /* 0x55F2 */
extern u32 chip_handshake(u32 v);                                 /* 0x24DE */
extern void host_flag_422_bit1_set(void);                         /* 0x2E74 */
extern void drv_2e84(void);                                       /* 0x2E84 */
extern void chip_reg0d_fill(void);                                /* 0x3A70 */
extern void chip_slots_write_0x10(void);                          /* 0x3A7A */
extern void chip_common_clear(void);                              /* 0x3A8C */
extern void chip_clear_0800(void);                                /* 0x3AFE */
extern void chip_regs_780_clear(void);                            /* 0x3B08 */
extern void chip_block_700_clear(void);                           /* 0x3B10 */
extern void chip_clear_0c00(void);                                /* 0x3B18 */
extern void player_bases(u32 *out);                               /* 0x4F5A */
extern void midi_enqueue_event(u32 d0, u32 d1, u32 d2, u32 rec, u32 *out);   /* 0x505A */
extern void sweep_setup(u32 rec, u32 d5, u32 d6, u32 d7, u32 *out);          /* 0x5774 */
extern void mixer_fade_step(u32 rec, u32 d2, u32 d3, u32 d4, u32 d5, u32 d6, u32 d7);   /* 0x5842 */

/* 0x119C (the sequence tick's fade step: no inputs; the original leaves D0, D1, D4 as scratch, nobody reads them):
 * for each of the 8 song players whose record has +0x4C clear and a fade step (word +0x40) set: raise the player's
 * flag bit 2 if its flag byte is nonzero, count the word +0x46 down, and when it reaches zero (and the step isn't
 * 0x8000, "no fade") add the step to the current level (+0x48). Reaching the target (+0x42) ends the fade (step
 * cleared, flag bit 2 down; a target of 0 also marks +0x4A = 0x8000 and stops there); otherwise (or at a target
 * other than 0) the channel levels are written to the chip (0x1D76) and the counter reloads from +0x44 */
void player_fade_tick(void)
{
    u32 n;
    for (n = 0; n < 8; n++) {
        u32 rec = PLAYER(n), flag = PLAYER_FLAGS + 2 * n;
        u16 step, cnt, cur;
        if (M8(rec + 0x4C) != 0) continue;
        step = M16(rec + 0x40);
        if (step == 0) continue;
        if (M8(flag) != 0) M8(flag) |= 4;
        cnt = (u16)(M16(rec + 0x46) - 1);
        M16(rec + 0x46) = cnt;
        if (cnt != 0) continue;
        if (step == 0x8000) continue;
        if (M8(rec + 0x4C) != 0) continue;
        cur = (u16)(step + M16(rec + 0x48));
        M16(rec + 0x48) = cur;
        if (cur == M16(rec + 0x42)) {
            M16(rec + 0x40) = 0;
            M8(flag) &= ~4;
            if (cur == 0) {
                M16(rec + 0x4A) = 0x8000;
                continue;
            }
        }
        player_levels_to_chip(n * 0x200, rec);
        M16(rec + 0x46) = M16(rec + 0x44);
    }
}

/* 0x15E6 (in: A4 a slot record, D5 the pitch; out: D5; the original also leaves D0, D2 as scratch): the slot's
 * pitch envelope, a step on the way from 0x1540's twin. The byte +0x2E (low 3 bits) is the state; +0x20 is the
 * 16.16 pitch offset, +0x24 its step per tick, +0x28 the target of the segment, +0x2C a delay word, +0x30 the
 * address of the envelope's data. The data holds, per segment, a rate byte and a level byte (a rate of 0 followed by
 * a second 0 ends it: the state steps on and it starts over). The pitch offset's top word is added to D5.
 *   0  nothing (D5 returns unchanged)
 *   1  the delay (+0x2C) counts down by 4; when it runs out the state steps on and the first segment is read
 *   2-4 (6) the offset moves by its step; when it would pass the target it is set to the target, the state
 *      steps on and (2-4) the next segment (the data at +2*state) is read; mode 6 has no data to read
 *   5, 7 nothing happens
 * A segment: the rate byte (the first nonzero of two) through 0x428C into the step (a 16-bit word as the top half
 * of a 32-bit value, /16), the level byte after it through 0x44AA into the target (top half) */
u32 slot_pitch_env(u32 a4, u32 d5)
{
    const u32 bias = 0x80000000u;
    for (;;) {
        u32 mode = M8(a4 + 0x2E) & 7;
        u32 a1 = 0, d0, d2, d6, b;
        if (mode == 0) return d5;
        if (mode == 5 || mode == 7) break;
        if (mode == 1) {
            u16 w = M16(a4 + 0x2C);
            M16(a4 + 0x2C) = (u16)(w - 4);
            if (w >= 4) break;
            a1 = M32(a4 + 0x30) + 2;
            M8(a4 + 0x2E) = (u8)(M8(a4 + 0x2E) + 1);
        } else {
            d0 = M32(a4 + 0x20) + bias;
            d2 = M32(a4 + 0x28) + bias;
            d6 = M32(a4 + 0x24);
            d0 += d6;
            if (mode != 6) a1 = M32(a4 + 0x30) + 2 * mode;
            if ((s32)d6 >= 0 ? d0 < d2 : d2 < d0) {     /* still on the way: the offset moves */
                M32(a4 + 0x20) = d0 - bias;
                break;
            }
            M32(a4 + 0x20) = d2 - bias;                  /* arrived: at the target */
            M8(a4 + 0x2E) = (u8)(M8(a4 + 0x2E) + 1);
            if (mode == 6) break;
        }
        b = M8(a1++);
        if (b == 0) {
            b = M8(a1++);
            if (b == 0) continue;                        /* an empty segment: the original starts again */
        }
        d0 = step_table_signed(b);
        M32(a4 + 0x24) = (u32)((s32)((d0 & 0xFFFF) << 16) >> 4);
        d0 = curve_lookup(M8(a1));
        M32(a4 + 0x28) = (d0 & 0xFFFF) << 16;
        break;
    }
    return (d5 & 0xFFFF0000u) | (u16)(d5 + M16(a4 + 0x20));
}

/* 0x186A (in: D0 the area number, low byte; out: D0, D4 are scratch, the caller 0x1858 only sets flags from D0):
 * command 08's work: make another area's map the current one. Stops every slot, fades the chip out and waits for
 * the quiet; clears the current map (0x500, 256 bytes), the channel records' longs +4 (128 of them, 0x20 apart,
 * from the work area), and each of the 32 slot records' bytes +0 and +0x34 and long +8. Then walks the lists at
 * 0xA000 to area N: an entry is 8 bytes (+0 bit 7 clear), a list ends with a byte with bit 7 set (one byte); each
 * ended list counts one. Running past 0xB000 raises host flag 0x423 bit 1 and stops there (the original has
 * cleared the map by then). Otherwise the list's 256 bytes are copied to 0x500, the chip's 0x700-0xBFF cleared and
 * the master volume ramped up again */
void area_activate(u32 area)
{
    u32 i, a0, n;
    slots_stop_all();
    chip_fade_out();
    chip_fade_wait();
    for (i = 0; i < 256; i += 4) M32(AREA_MAP + i) = 0;
    for (i = 0; i < 128; i++) M32(WORK + 4 + i * 0x20) = 0;
    for (i = 0; i < 32; i++) {
        u32 s = WORK + 0x1000 + i * 0x40;
        M8(s) = 0;
        M8(s + 0x34) = 0;
        M32(s + 8) = 0;
    }
    a0 = AREA_LISTS;
    n = area & 0xFF;
    if (n != 0) {
        n--;
        for (;;) {
            if (M8(a0) & 0x80) {
                a0 += 1;
                if (n-- == 0) break;                     /* the original's dbf on a word counter */
            } else {
                a0 += 8;
                if (AREA_LISTS_END < a0) {
                    M8(0x423) |= 2;
                    return;
                }
            }
        }
    }
    for (i = 0; i < 256; i++) M8(AREA_MAP + i) = M8(a0 + i);
    for (i = 0; i < 0x500; i += 4) M32(CHIP + 0x700 + i) = 0;
    master_volume_ramp();
}

/* 0x1AFE: command 8E has no handler of its own: the original jumps to the common exit 0x1AC2 (in: D0; the Z flag
 * from D0's low word; returns it, 0 = Z set) */
u32 cmd_8e(u32 d0)
{
    return cmd_exit_flags(d0);
}

/* 0x1B3A: command 0D, the same: the common exit */
u32 cmd_0d(u32 d0)
{
    return cmd_exit_flags(d0);
}

/* 0x1B62: command 17, the same */
u32 cmd_17(u32 d0)
{
    return cmd_exit_flags(d0);
}

/* 0x1B6E: command 1A, the same */
u32 cmd_1a(u32 d0)
{
    return cmd_exit_flags(d0);
}

/* 0x1B7A: command 1D, the same */
u32 cmd_1d(u32 d0)
{
    return cmd_exit_flags(d0);
}

/* 0x1CF8, command 05 (in: A0 the three parameter bytes: the player 0-7 (above: nothing happens), the target level,
 * the rate): a song player's volume fade. The target goes to +0x42. With a rate (nonzero) the rate goes to +0x44
 * and +0x46 (the counter) and the step +0x40 is set by the target's side of the current level (+0x48): +1 when the
 * target is above it, 0xFFFF (-1) when below, left alone if equal. Without a rate (and a target other than 0) the fade is stopped (+0x40
 * cleared, the player's flag bit 2 down) and the current level jumps to the target, written to the chip's slots by
 * 0x1D76. The original ends with flags from D0 that nobody reads */
void cmd_song_volume(const u8 *p)
{
    u32 n = p[0], rec, target, rate;
    if (n > 7) return;
    rec = PLAYER(n);
    target = p[1];
    M16(rec + 0x42) = (u16)target;
    rate = p[2];
    if (rate != 0) {
        u32 cur = M16(rec + 0x48);
        M16(rec + 0x44) = (u16)rate;
        M16(rec + 0x46) = (u16)rate;
        if (target == cur) return;
        M16(rec + 0x40) = (target < cur) ? 0xFFFF : 1;
        return;
    }
    if (target == 0) return;
    M16(rec + 0x40) = 0;
    M8(PLAYER_FLAGS + 2 * n) &= ~4;
    M16(rec + 0x48) = M16(rec + 0x42);
    player_levels_to_chip(n << 9, rec);
}

/* 0x201A, command 13: only calls 0x55F2, the reset of the host's level-meter block */
void cmd_13(void)
{
    drv_55f2();
}

/* 0x2436: hardware-check sub-command 7 (command 89's table at 0x241A): no handler of its own, the common exit
 * 0x1AC2 (in: D0; returns D0's low word, 0 = Z set) */
u32 hw_check_7(u32 d0)
{
    return cmd_exit_flags(d0);
}

/* 0x24A8 (command 89, sub-command 2; the original sets A5 = the chip and leaves D0, D1, D3, D7 as scratch): the
 * MIDI loop-back check. Four reads of the chip's MIDI-in byte 0x405 empty its buffer, then 0x55 and 0xAA are sent
 * and must come back (0x24DE). The result word goes to sound RAM 0x418: 0x8000 when both came back, 0x7FFF when a
 * byte failed */
void hw_check_midi(void)
{
    u32 r = 0x7FFF;
    (void)M8(CHIP + 0x405);
    (void)M8(CHIP + 0x405);
    (void)M8(CHIP + 0x405);
    (void)M8(CHIP + 0x405);
    if (chip_handshake(0x55) == 0 && chip_handshake(0xAA) == 0) r++;
    M16(0x418) = (u16)r;
}

/* 0x2EAC (in: D3 the bank number; the command 83's work, also reached from the MIDI status table at 0x2AC6): load
 * an effect bank. Error flags go to the host bytes 0x421 and 0x422 and stop it:
 *   bank >= 16                                          0x421 bit 6
 *   no area entry 0x20+bank (the list ends at a byte    0x422 bit 1
 *     with bit 7)
 *   the entry's second long has bit 31 clear            0x422 bit 2 (not loaded)
 *   no entry of type 0x30 (id & 0x70)                   0x422 bit 3
 *   that entry's first long & 0x1FFF not zero           0x422 bit 4
 *   that entry's size (second long, 20 bits) >= 0x20041 0x421 bit 3
 *   the size below what the bank's header asks          0x422 bit 5: 0x4000 shifted left by the header's byte +0x20
 *     (0x4000 << (b & 3)) + 0x40 + byte +0x21 * 0xA00
 * Each stage clears its own flag when it passes. At the end the type-0x30 entry's address (first long & 0xFE000)
 * and size go to work +0x1850 and +0x1854, the bank's address (20 bits) to +0x1858, the header's byte +0x22 to
 * +0x1830 and +0x1832 gets 8. The bank's address is where the entry 0x20+bank points */
void effect_bank_prepare(u32 bank)
{
    u32 b = bank & 0xFF, want, i, a = 0, hdr, size, base, need, d4;
    if (b >= 0x10) {
        M8(HOST_FLAGS_421) |= 0x40;
        return;
    }
    want = b | 0x20;
    for (i = 0; i < 32; i++) {
        a = AREA_MAP + i * 8;
        if (M8(a) & 0x80) {
            host_flag_422_bit1_set();
            return;
        }
        if (M8(a) == want) break;
    }
    if (i == 32) {
        host_flag_422_bit1_set();
        return;
    }
    M8(HOST_FLAGS_422) &= ~2;
    hdr = M32(a) & 0xFFFFF;
    if (!(M32(a + 4) & 0x80000000u)) {
        M8(HOST_FLAGS_422) |= 4;
        return;
    }
    M8(HOST_FLAGS_422) &= ~4;
    M32(WORK + 0x1858) = hdr;
    for (i = 0; i < 32; i++) {
        a = AREA_MAP + i * 8;
        if (M8(a) & 0x80) {
            drv_2e84();
            return;
        }
        M8(HOST_FLAGS_422) &= ~8;
        if ((M8(a) & 0x70) == 0x30) break;
    }
    if (i == 32) {
        drv_2e84();
        return;
    }
    base = M32(a);
    if ((base & 0x1FFF) != 0) {
        M8(HOST_FLAGS_422) |= 0x10;
        return;
    }
    M8(HOST_FLAGS_422) &= ~0x10;
    base &= 0xFE000;
    size = M32(a + 4) & 0xFFFFF;
    if (size >= 0x20041) {
        M8(HOST_FLAGS_421) |= 8;
        return;
    }
    M8(HOST_FLAGS_421) &= ~8;
    M32(WORK + 0x1850) = base;
    M32(WORK + 0x1854) = size;
    M8(WORK + 0x1830) = M8(hdr + 0x22);
    need = 0x4000;
    if (M8(hdr + 0x20) & 3) need <<= (M8(hdr + 0x20) & 3);
    need += 0x40;
    d4 = M8(hdr + 0x21);
    if (d4 != 0) d4 *= 0xA00;
    need += d4;
    if (size < need) {
        M8(HOST_FLAGS_422) |= 0x20;
        return;
    }
    M8(HOST_FLAGS_422) &= ~0x20;
    M8(WORK + 0x1832) = 8;
}

/* 0x39FA (no inputs; the original sets A5 = the chip and ends with it there; D0, D7, A0, A1 scratch): the sound
 * chip's start-up setup. Chip register 0x400 = 2; four reads of the MIDI-in byte 0x405 (empty its buffer); clears
 * the chip's 0x800-0xBFF, 0x780-0x7FF, 0x700-0x77F, 0xC00-0xDFF and 0x000-0x3FF (in that order), sets register 0x0D
 * of the 32 slots to 0xFF and register 0 to 0x10; master volume (0x401) and the host's copy (0x7F6) = 15; then 16
 * bytes from the table at 0x3A5C (word offset 0x041A, word count - 1 = 15, the bytes: the timer B reload 0x01D4 at
 * 0x41A, 0 at 0x41C, 0x0088 at 0x41E, 0 at 0x420, 0x00C0 at 0x422, 8 at 0x424, 0x0080 at 0x426, 8 at 0x428). Last
 * the timer A reload (0x418) = 0x4E and the timer status word (0x422) = 0x40 */
void chip_init(void)
{
    static const u8 tab[16] = { 0x01, 0xD4, 0x00, 0x00, 0x00, 0x88, 0x00, 0x00,
                                0x00, 0xC0, 0x00, 0x08, 0x00, 0x80, 0x00, 0x08 };
    u32 i;
    M8(CHIP + 0x400) = 2;
    (void)M8(CHIP + 0x405);
    (void)M8(CHIP + 0x405);
    (void)M8(CHIP + 0x405);
    (void)M8(CHIP + 0x405);
    chip_clear_0800();
    chip_regs_780_clear();
    chip_block_700_clear();
    chip_clear_0c00();
    chip_common_clear();
    chip_reg0d_fill();
    chip_slots_write_0x10();
    M8(CHIP + 0x401) = 0xF;
    M16(0x7F6) = 0xF;
    for (i = 0; i < 16; i++) M8(CHIP + 0x41A + i) = tab[i];
    M16(CHIP + 0x418) = 0x4E;
    M16(CHIP + 0x422) = 0x40;
}

/* 0x4D72 (command 07's work; in: D0 the player (low 3 bits), D2 a signed word, the tempo relative to the song's own:
 * 0 = unchanged, 0x1000 = double, -0x1000 .. below = slower; the original leaves A4, A5, A6 set by 0x4F5A and the flags
 * from D0): sets the player's tempo factor (long +0x14) from its base tempo (long +0x30, low 16 bits used). Faster:
 * base * (0x1000 + t) >> 12. Slower: base * 0x1000 / (0x1000 - t), a 16-bit quotient */
void player_tempo_apply(u32 player, u32 t)
{
    u32 bases[3], rec, base, d2;
    player_bases(bases);
    rec = bases[2] + (player & 7) * 0x60;
    d2 = t & 0xFFFF;
    base = M32(rec + 0x30);
    if (d2 & 0x8000) {
        d2 = (0x10000 - d2) & 0xFFFF;
        d2 = (d2 + 0x1000) & 0xFFFF;
        M32(rec + 0x14) = ((base & 0xFFFF) * 0x1000) / d2 & 0xFFFF;
    } else {
        d2 = (d2 + 0x1000) & 0xFFFF;
        M32(rec + 0x14) = ((base & 0xFFFF) * d2) >> 12;
    }
}

/* 0x4F6E (in: A5 the table of notes NOTES (always, from the song players' code), A6 a song player's record, D7 a byte;
 * the original leaves D0-D3 as scratch, no caller reads them): for each of the 32 note records that is in use (+0 bit
 * 7) and belongs to this player (long +8 == the record), queue a MIDI note-off style event through 0x505A: status
 * 0x80 | the channel's low nibble (+1), key +2 and velocity +3. A nonzero D7 also marks the note free (bit 7 cleared)
 * first */
void player_notes_release(u32 rec, u32 free_it)
{
    u32 i, out[2];
    for (i = 0; i < 32; i++) {
        u32 e = NOTES + i * 12;
        if (!(M8(e) & 0x80)) continue;
        if (M32(e + 8) != rec) continue;
        if ((free_it & 0xFF) != 0) M8(e) &= 0x7F;
        midi_enqueue_event((M8(e + 1) & 0xF) | 0x80, M8(e + 2), M8(e + 3), rec, out);
    }
}

/* 0x5696 (no inputs: the original saves every register; its D0 result is flags nobody reads): the host's mixer
 * block, at the address held in 0x412 (A2): its record at +0x28 holds the fade state (see 0x5842) and the host's
 * request at +8 (7 bytes: three target values, a flag byte +3 whose bit 7 means "new request", three rates). A new
 * request (bit 7 cleared here) is copied into the record's +0x12, +0x14, +0x16, +0x18 and the rates +0x1A, +0x1C,
 * +0x1E (a rate of 0, for the last two a rate with its low 7 bits 0, becomes 1) and flags +0x2C bit 1. Then, with the
 * record's three current values in D5-D7 and its targets +0xC, +0xE, +0x10: if +0x2C bit 0 is set the fade steps on
 * (0x5842); otherwise, if bit 1 is set (cleared now), the sweep is set up first (0x5774, which returns the targets)
 * and stepped. The current values (+0, +2, +4) are published to the host's block at +0x10 .. +0x12 */
void mixer_block_update(void)
{
    u32 a2 = M32(MIXER_BLOCK_PTR), rec = a2 + 0x28, req = a2 + 8;
    u32 d2, d3, d4, d5, d6, d7, out[4];
    u8 flags, v;

    flags = M8(req + 3);
    M8(req + 3) = flags & 0x7F;
    if (flags & 0x80) {
        M8(rec + 0x12) = M8(req + 0);
        M8(rec + 0x14) = M8(req + 1);
        M8(rec + 0x16) = M8(req + 2);
        M8(rec + 0x18) = M8(req + 3);
        v = M8(req + 4);
        M8(rec + 0x1A) = v;
        if (v == 0) M8(rec + 0x1A) = 1;
        M8(rec + 0x1C) = M8(req + 5);
        if ((M8(req + 5) & 0x7F) == 0) M8(rec + 0x1C) = 1;
        M8(rec + 0x1E) = M8(req + 6);
        if ((M8(req + 6) & 0x7F) == 0) M8(rec + 0x1E) = 1;
        M8(rec + 0x2C) |= 2;
    }
    d2 = M8(rec + 0xC);
    d3 = M8(rec + 0xE);
    d4 = M8(rec + 0x10);
    d5 = M8(rec + 0);
    d6 = M8(rec + 2);
    d7 = M8(rec + 4);
    if (!(M8(rec + 0x2C) & 1)) {
        flags = M8(rec + 0x2C);
        M8(rec + 0x2C) = flags & ~2;
        if (flags & 2) {
            sweep_setup(rec, d5, d6, d7, out);
            d2 = out[1];
            d3 = out[2];
            d4 = out[3];
            mixer_fade_step(rec, d2, d3, d4, d5, d6, d7);
        }
    } else {
        mixer_fade_step(rec, d2, d3, d4, d5, d6, d7);
    }
    M8(req + 8) = M8(rec + 0);
    M8(req + 9) = M8(rec + 2);
    M8(req + 10) = M8(rec + 4);
}
