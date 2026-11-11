/* The sound driver's routines of level 1, batch lv1_b (decomp/drv68k/README.md; brief: Work/sound_driver/BRIEF_DRV.md):
 * routines that call the leaf routines of cmd.c, lv0_a.c, lv0_b.c and lv0_c.c. Each names the original's address; the
 * original's register interface (tools/drv68k/reginfo.py) is noted where it differs from C's. Names are our own. */
#include "drv.h"

/* the host area and the player flags sit at sound RAM addresses under 0x1000: GCC takes them for null-pointer use */
#pragma GCC diagnostic ignored "-Warray-bounds"
#pragma GCC diagnostic ignored "-Wnull-dereference"

/* work-area and host layout used here (to move into drv.h later) */
#define SLOTS           (WORK + 0x1000) /* 32 slot records of 0x40 bytes */
#define SLOT(n)         (SLOTS + (n) * 0x40)
#define SLOT_REG(n)     (CHIP + (n) * 0x20)     /* a slot's 0x20 chip registers */
#define MIX_LEVELS      (WORK + 0x187E) /* the level byte each effect return / CD channel keeps for chip reg 0x17 */
#define STREAM_TABLE    (WORK + 0x1890) /* 8 pairs of u8: the two slot numbers of each PCM stream (bit 7: running) */
#define TONE_PTR        (DATA(drv_note_cells) + 4) /* u32: the tone data's table (sound RAM), its word +4 / +6 an offset */
#define STEP_TABLE      DATA(drv_squares) /* 256 words, entry i = i*i (0x42AA in the original) */
#define HOST_FLAGS_423  0x0423          /* host status byte: bits the driver raises to report trouble */
#define HOST_MIXER_CTL  0x0484          /* host byte: bits 4/5 say the host wants mixer-register writes (0x46B2) */
#define HOST_MIXER_BASE 0x0485          /* host byte: offset into the chip's 0x700 mixer registers */
#define CUR_CHANNEL     (WORK + 0x180A) /* word: offset (from WORK) of the current song player's channel record */

/* the callees of the earlier batches */
extern u32 cmd_exit_flags(u32 d0);                              /* 0x1AC2 (lv0_b.c) */
extern u32 area_find(u32 bank);                                 /* 0x1774 (lv0_c.c) */
extern u32 mix_levels_load(u32 a0);                             /* 0x1802 (lv0_a.c) */
extern void mix_levels_clear(void);                             /* 0x3ADA (lv0_a.c) */
extern void error_report(u32 code);                             /* 0x4FFC (lv0_c.c) */
extern void player_bases(u32 *out);                             /* 0x4F5A (lv0_c.c) */
extern void chip_slot_ctl_10(u32 slot);                         /* 0x23D2 (lv0_c.c) */
extern u32 ram_test_64k(u32 start, u32 *a0_out);                /* 0x247A (lv0_b.c) */
extern void chip_test_tone(u32 d2);                             /* 0x2518 (lv0_a.c) */
extern u32 curve_lookup(u32 x);                                 /* 0x44AA (lv0_c.c) */
extern u32 level_average(u32 src, u32 dst);                     /* 0x512E (lv0_c.c) */

/* 0x1222: load the chip's slots from their records: first the 16 effect-return level bytes (0x1802, unless a fade
 * runs), then the pan/level byte (+4) of each of the 32 slot records into the slot's chip register 0x16 */
void slot_levels_load(void)
{
    u32 i;
    mix_levels_load(0);
    for (i = 0; i < 32; i++) V8(SLOT_REG(i) + 0x16) = M8(SLOT(i) + 4);
}

/* 0x1758, command 87 (in: A0 two parameter bytes: the tone bank, the song/setting number 0-0x7F): find the bank in
 * the area map (0x1774); the number is kept (word +0x1848, address +0x184C). The bank's data starts with two word
 * offsets (to the settings and to their end); the numbered setting is a record of 18 bytes there, whose first 16
 * bytes become the 16 effect-return level bytes (MIX_LEVELS), which are then written to the chip (0x1802). A
 * number past the end, or an address of 0, clears the levels (0x3ADA) and raises 0x423 bit 0. A bank not found
 * does nothing more (0x1774 has raised its flag) */
void cmd_mixer_select(const u8 *p)
{
    u32 a, a0, a1, n, i;
    M16(WORK + 0x1848) = p[1] & 0x7F;
    n = area_find(p[0]);
    if (n == 0xFFFFFFFF) return;
    M32(WORK + 0x184C) = n;
    a = M32(WORK + 0x184C);
    if (a == 0) {
        V8(HOST_FLAGS_423) |= 0x01;
        mix_levels_clear();
        return;
    }
    n = M16(WORK + 0x1848);
    a1 = a + (u32)(s32)(s16)M16(a + 2);
    a0 = a + (u32)(s32)(s16)M16(a);
    a0 += n * 2;
    a0 += n * 16;
    if (a0 >= a1) {
        V8(HOST_FLAGS_423) |= 0x01;
        mix_levels_clear();
        return;
    }
    for (i = 0; i < 4; i++) M32(MIX_LEVELS + i * 4) = M32(a0 + i * 4);
    mix_levels_load(a0 + 16);
}

/* 0x1994 (in: D2 the number, masked to 0-0x7F; the current song player's channel record is at WORK + the word
 * CUR_CHANNEL): the channel's sound number. The channel record's long +4 points at the table of its tone data,
 * whose first word is the table's size in bytes; the number counts 2 bytes from 8. Number inside the table: it
 * goes into the record's byte +0, the word +8 is cleared and, when bit 6 of byte +1 is clear, its bit 7 is
 * cleared. No table (long 0): error 0x87 and 0x423 bit 4. Past the table: error 0x86 and 0x423 bit 5 */
void channel_program_set(u32 d2)
{
    u32 rec, hdr, d3;
    u8 v;
    d2 &= 0x7F;
    rec = WORK + (u32)(s32)(s16)M16(CUR_CHANNEL);
    hdr = M32(rec + 4);
    if (hdr == 0) {
        error_report(0x87);
        V8(HOST_FLAGS_423) |= 0x10;
        return;
    }
    d3 = (8 + d2 + d2) & 0xFFFF;
    if (d3 >= M16(hdr)) {
        error_report(0x86);
        V8(HOST_FLAGS_423) |= 0x20;
        return;
    }
    rec = WORK + (u32)(s32)(s16)M16(CUR_CHANNEL);
    M8(rec) = d2;
    M16(rec + 8) = 0;
    v = M8(rec + 1);
    if (!(v & 0x40)) M8(rec + 1) = v & 0x7F;
}

/* the empty commands of the host's tables (the entries jump to 0x1AC2): codes 0x8F, 0x0F, 0x18, 0x1B and 0x1E.
 * Each returns D0's low word, the flags the original leaves (0 = Z set) */

/* 0x1B02: command 8F */
u32 cmd_none_8f(u32 d0) { return cmd_exit_flags(d0); }

/* 0x1B42: command 0F */
u32 cmd_none_0f(u32 d0) { return cmd_exit_flags(d0); }

/* 0x1B66: command 18 */
u32 cmd_none_18(u32 d0) { return cmd_exit_flags(d0); }

/* 0x1B72: command 1B */
u32 cmd_none_1b(u32 d0) { return cmd_exit_flags(d0); }

/* 0x1B7E: command 1E */
u32 cmd_none_1e(u32 d0) { return cmd_exit_flags(d0); }

/* 0x1E28, command 0A: report output levels on: bit 7 of byte +2 of the level-report record (0x9802, the one the
 * song players' base routine 0x4F5A returns as A4) */
void cmd_level_watch_on(void)
{
    u32 b[3];
    player_bases(b);
    V8(b[0] + 2) |= 0x80;
}

/* 0x23A4 (in: D7 the table offset of the stream: 2 per stream; the original also leaves D4 and A5): stop a stream's
 * slots: of the stream's two slot bytes in STREAM_TABLE each one with bit 7 set (running) is cleared of it and its
 * slot's chip control byte gets 0x10 (0x23D2) */
void stream_pair_stop(u32 d7)
{
    u32 a = STREAM_TABLE + (u32)(s32)(s16)d7;
    u8 v;
    v = M8(a);
    if (v & 0x80) {
        M8(a) = v & 0x7F;
        chip_slot_ctl_10(v);
    }
    v = M8(a + 1);
    if (v & 0x80) {
        M8(a + 1) = v & 0x7F;
        chip_slot_ctl_10(v);
    }
}

/* the body of the RAM self-test of command 89 (0x2440; the entry 0x243A passes D6 = 6, 0x243E passes 0xE): with
 * interrupts off, clears the chip's 0x500 bytes from 0x700, then tests 64 KB blocks of sound RAM (0x247A) from
 * 0x10000 on, d6 + 1 of them, stopping at the first failure. The result word at 0x418 is 0x8000 when all passed and
 * 0x7FFF when one failed */
static void ram_check(u32 d6)
{
    u16 sr = sr_get();
    u32 i, a0 = 0x10000, d3 = 0x8000;
    sr_set(0x2700);
    for (i = 0; i < 0x140; i++) V32(CHIP + 0x700 + i * 4) = 0;
    for (i = 0; i <= d6; i++) {
        if (ram_test_64k(a0, &a0)) {
            d3 = 0x7FFF;
            break;
        }
    }
    V16(0x418) = d3;
    sr_set(sr);
}

/* 0x243A: the hardware check's RAM test over 7 blocks (0x10000-0x7FFFF). The same as the original with the C linked
 * outside those blocks (its test: code_at 0xE000); linked inside them, the test overwrites the code running it and
 * reports a failure (0x7FFF for 0x8000). For the real build: the driver's code has to sit below 0x10000, as the
 * original's does */
void hw_check_ram_7(void)
{
    ram_check(6);
}

/* 0x250E: the output test tone with D2 = 0xFF in chip register 0x16 (0x2518) */
void chip_test_tone_ff(void)
{
    chip_test_tone(0xFF);
}

/* 0x370A (in: A2 the tone record, A4 the slot record, D5 the pitch; out: D5): set up a slot's modulation from the
 * tone's entry in the tone table (the long TONE_PTR; its word +4 an offset; entries of 10 bytes, the tone's byte
 * +0x1E the entry). Slot +0x2E = 1; +0x30 = the entry's address; the entry's first byte picks a word of the step
 * table, quartered, into +0x2C; +0x24 and +0x28 are cleared; the second byte goes through the signed curve (0x44AA):
 * its word is the low word of the returned D5 and, in the high word, the long +0x20; bit 6 of byte +0 is set */
u32 slot_mod_load(u32 a2, u32 a4, u32 d5)
{
    u32 a1, d2, d0;
    M8(a4 + 0x2E) = 1;
    a1 = M32(TONE_PTR);
    a1 += M16(a1 + 4);
    d2 = M8(a2 + 0x1E);
    a1 += d2 * 2;
    a1 += d2 * 8;
    M32(a4 + 0x30) = a1;
    d0 = M16(STEP_TABLE + (u32)M8(a1) * 2) >> 2;
    a1++;
    M16(a4 + 0x2C) = (u16)d0;
    M32(a4 + 0x28) = 0;
    M32(a4 + 0x24) = 0;
    d0 = curve_lookup(M8(a1)) & 0xFFFF;
    d5 = (d5 & 0xFFFF0000) | d0;
    M32(a4 + 0x20) = d0 << 16;
    M8(a4) |= 0x40;
    return d5;
}

/* 0x46B2 (commands 11 and a MIDI controller; in: D0 the group, D1 the preset): when the host's mixer bits (0x484 bits
 * 4/5) allow, copy 8 bytes (4 words) of preset D1 (0-0x1F, the table of 8-byte entries at 0x475A) into the chip's
 * mixer registers at 0x700 + the host's base byte 0x485 + 8 * the group (D0 masked to 0-3, or 0-7 when bit 4 is
 * set) */
void mixer_regs_load(u32 d0, u32 d1)
{
    u32 d2 = V8(HOST_MIXER_CTL) & 0x30, d3, a1, a2, i;
    if (!d2) return;
    d3 = (d2 & 0x10) ? 7 : 3;
    d0 = (d0 & d3) << 3;
    d1 = (d1 & 0x1F) << 3;
    a1 = CHIP + 0x700 + V8(HOST_MIXER_BASE) + d0;
    a2 = DATA(drv_mixer_presets) + d1;
    for (i = 0; i < 4; i++) V16(a1 + i * 2) = M16(a2 + i * 2);
}

/* 0x4DBE (command 14; in: D0 the song player 0-7, D1 a byte): byte +0x21 of the song player's record. Returns the
 * player number (the original's flags follow it) */
u32 player_byte21_set(u32 d0, u32 d1)
{
    u32 b[3];
    player_bases(b);
    d0 &= 7;
    V8(b[2] + d0 * 0x60 + 0x21) = (u8)d1;
    return d0;
}

/* 0x50C8 (in: A4 the level-report record; run each timer tick while its bit 7 of +2 is set): a counter (+3) counts
 * down from 7; when it runs out it is reloaded and the chip's five level words at 0xEE0, 0xEE2, 0xED2, 0xED4,
 * 0xED6 are averaged (0x512E) into the host's words at 0x790, 0x792, 0x794, 0x798, 0x79C; the last three
 * are copied to 0x796, 0x79A, 0x79E */
void level_meter_update(u32 a4)
{
    u32 d0;
    u8 c = M8(a4 + 3);
    M8(a4 + 3) = c - 1;
    if (c != 0) return;
    M8(a4 + 3) = 7;
    level_average(CHIP + 0xEE0, 0x790);
    level_average(CHIP + 0xEE2, 0x792);
    d0 = level_average(CHIP + 0xED2, 0x794);
    V16(0x796) = (u16)d0;
    d0 = level_average(CHIP + 0xED4, 0x798);
    V16(0x79A) = (u16)d0;
    d0 = level_average(CHIP + 0xED6, 0x79C);
    V16(0x79E) = (u16)d0;
}
