/* The sound driver's leaf routines, batch lv0_c (decomp/drv68k/README.md). Each routine names the original's address it
 * replaces; the original's register interface (tools/drv68k/reginfo.py) is noted where it differs from C's.
 * Sound RAM addresses used more than once are #defined here (to move into drv.h when the batches merge). */
#include "drv.h"

#define SLOTS           (WORK + 0x1000) /* the 32 voice slots, 0x40 bytes each; the chip's slot n has its registers at CHIP + n * 0x20 */
#define SLOT(n)         (SLOTS + (n) * 0x40)
#define CUR_PLAYER      (WORK + 0x1800) /* word: the current song player's offset (0x200 per player) */
#define CD_LEVEL_L      (WORK + 0x188E) /* byte: CD audio level (top 3 bits) and the pan (low 5), left */
#define CD_LEVEL_R      (WORK + 0x188F) /* the same, right */
#define STREAM_SLOTS    (WORK + 0x1890) /* 16 bytes: two slot numbers for each of 8 streams */
#define MUTE_FLAGS      (WORK + 0x1831) /* byte: bit 7 set mutes the CD level */
#define AREA_MAP        0x0500          /* 32 entries of 8 bytes: +0 id (bit 7 end, 0x70 flags, low nibble), +1.. address, +4 bit 7 loaded */
#define SYS_FLAGS       0x0423          /* byte: bit 2 is set when an area isn't found */
#define MASTER_FADE     0x07F6          /* word: the master volume at the end of a stop (high byte 0) */
#define ERROR_BASE      0x0781          /* error bytes the host reads: one per value of the current player word's high byte */
#define LEVEL_BLOCK     0x0412          /* long: the address of the host's level-meter block */

/* the 128-entry curve of 0x44C2 (rising 0 to 0x5FFF); the original reads it from its own code */
static const u16 curve_table[128] = {
    0x0000, 0x0020, 0x0040, 0x0060, 0x0080, 0x00A0, 0x00C0, 0x00E0,
    0x0100, 0x0120, 0x0140, 0x0160, 0x0180, 0x01A0, 0x01C0, 0x01E0,
    0x0200, 0x0220, 0x0240, 0x0260, 0x0280, 0x02A0, 0x02C0, 0x02E0,
    0x0300, 0x0320, 0x0340, 0x0360, 0x0380, 0x03A0, 0x03C0, 0x03E0,
    0x0400, 0x0440, 0x0480, 0x04C0, 0x0500, 0x0540, 0x0580, 0x05C0,
    0x0600, 0x0640, 0x0680, 0x06C0, 0x0700, 0x0740, 0x0780, 0x07C0,
    0x0800, 0x0840, 0x0880, 0x08C0, 0x0900, 0x0940, 0x0980, 0x09C0,
    0x0A00, 0x0A40, 0x0A80, 0x0AC0, 0x0B00, 0x0B40, 0x0B80, 0x0BC0,
    0x0C00, 0x0C80, 0x0D00, 0x0D80, 0x0E00, 0x0E80, 0x0F00, 0x0F80,
    0x1000, 0x1080, 0x1100, 0x1180, 0x1200, 0x1280, 0x1300, 0x1380,
    0x1400, 0x1500, 0x1600, 0x1700, 0x1800, 0x1900, 0x1A00, 0x1B00,
    0x1C00, 0x1D00, 0x1E00, 0x1F00, 0x2000, 0x2100, 0x2200, 0x2300,
    0x2400, 0x2500, 0x2600, 0x2700, 0x2800, 0x2900, 0x2A00, 0x2B00,
    0x2C00, 0x2D00, 0x2E00, 0x2F00, 0x3000, 0x3100, 0x3200, 0x3300,
    0x3400, 0x3600, 0x3800, 0x3A00, 0x3C00, 0x3E00, 0x4000, 0x4200,
    0x4400, 0x4800, 0x4C00, 0x5000, 0x5400, 0x5800, 0x5C00, 0x5FFF,
};

/* 0x1540 (in: A4 a slot record, D5 the pitch; out: D5): the slot's pitch modulation, run each tick. +0x18 is a
 * delay that counts down by 4 first (the pitch comes back unchanged meanwhile). Then +0x1C counts down by 4 and,
 * until it passes below zero, the position +0x0C (a 16.16 value whose top word goes into the pitch) moves by 4
 * steps of +0x14. When +0x1C passes below zero it is reloaded (from +0x1A, keeping the overshoot) and, by its old
 * low two bits, the 4 steps are split between the old step and a new one (the old step plus +0x10, negated); +0x1E
 * counts how many times +0x10 is also negated. Returns the pitch with the position's top word added to its low
 * word */
u32 slot_pitch_mod(u32 a4, u32 d5)
{
    u32 d0, d1, d6, pos;
    u16 w;

    w = M16(a4 + 0x18);
    if (w) {
        M16(a4 + 0x18) = (w >= 4) ? (u16)(w - 4) : 0;
        return d5;
    }
    w = M16(a4 + 0x1C);
    d0 = (u16)(w - 4);
    if (!(d0 & 0x8000)) {
        M16(a4 + 0x1C) = (u16)d0;
        M32(a4 + 0x0C) += M32(a4 + 0x14) * 4;
    } else {
        M16(a4 + 0x1C) = (u16)(d0 + M16(a4 + 0x1A));
        d1 = 0;
        if (M16(a4 + 0x1E)) {
            M16(a4 + 0x1E) = (u16)(M16(a4 + 0x1E) - 1);
            d1 = M32(a4 + 0x10);
            M32(a4 + 0x10) = -d1;
        }
        d6 = M32(a4 + 0x14);
        pos = M32(a4 + 0x0C);
        switch (w & 3) {
        case 0:  d6 = -(d6 + d1); pos += 4 * d6; break;
        case 1:  pos += d6; d6 = -(d6 + d1); pos += 3 * d6; break;
        case 2:  pos += 2 * d6; d6 = -(d6 + d1); pos += 2 * d6; break;
        default: pos += 3 * d6; d6 = -(d6 + d1); pos += d6; break;
        }
        M32(a4 + 0x14) = d6;
        M32(a4 + 0x0C) = pos;
    }
    return (d5 & 0xFFFF0000) | (u16)(d5 + M16(a4 + 0x0C));
}

/* 0x1774 (in: D0 a tone bank; out: D2 the address, carry set when not found): looks up an area map entry by its low
 * nibble (entries with flag bits 0x70 are skipped, the first entry with bit 7 set ends the list). Returns the
 * entry's address (its first long and 0xFFFFF) when the entry is found and loaded (+4 bit 7); otherwise sets bit 2
 * of the flags byte 0x423 and returns 0xFFFFFFFF (the original's carry; its D2 holds a leftover then) */
u32 area_find(u32 bank)
{
    u32 a, n, addr;
    u8 id;

    bank &= 0xF;
    a = AREA_MAP;
    for (n = 0; n < 32; n++, a += 8) {
        id = M8(a);
        if (id & 0x80) break;
        if ((id & 0x70) == 0 && (id & 0xF) == bank) {
            addr = M32(a) & 0xFFFFF;
            if (M8(a + 4) & 0x80) return addr;
            break;
        }
    }
    M8(SYS_FLAGS) |= 4;
    return 0xFFFFFFFF;
}

/* 0x1D76 (in: D0 a song player's offset, A1 its record): for each of the player's 16 channels, turns the channel's
 * word at +0x1A of its 0x20-byte record (work area + offset) plus the player's detune (A1+0x48's low byte, taken
 * relative to 0x80) into a byte level (inverted, clamped to 0..0xFF) and writes it into the chip's byte 0xD of every
 * slot that this channel owns (slot +6 the player offset, +2 the channel, +0x34 bit 7 clear, +5 bit 0 set). The
 * original keeps all registers */
void player_levels_to_chip(u32 off, u32 rec)
{
    u32 chan, s;
    u16 idx, sum;
    s16 detune;
    u8 lv;

    for (chan = 0; chan < 16; chan++) {
        idx = (u16)(off + 0x20 * chan);
        detune = (s8)((u8)M16(rec + 0x48) ^ 0x80);
        sum = (u16)(M16(WORK + 0x1A + (s16)idx) + detune);
        if (sum & 0x8000) lv = 0xFF;
        else if (sum >= 0x100) lv = 0x00;
        else lv = (u8)~sum;
        for (s = 0; s < 32; s++) {
            if (M16(SLOT(s) + 6) == (u16)off && M8(SLOT(s) + 2) == chan &&
                !(M8(SLOT(s) + 0x34) & 0x80) && (M8(SLOT(s) + 5) & 1))
                M8(CHIP + 0xD + s * 0x20) = lv;
        }
    }
}

/* 0x203A, command 80 (in: A0 the 2 parameter bytes): the CD audio level, left then right. The parameter's top 3
 * bits become the level; the low 5 bits (the pan) stay as they were. With the mute flag (0x1831 bit 7) set the level
 * bits are cleared. Stored in the work area and written to the chip's CD registers 0x217 and 0x237 */
void cmd_cd_level(const u8 *p)
{
    u8 d0, d2, mute;

    mute = M8(MUTE_FLAGS);
    d0 = (p[0] & 0xE0) | (M8(CD_LEVEL_L) & 0x1F);
    if (mute & 0x80) d0 &= 0xE0;
    M8(CD_LEVEL_L) = d0;
    M8(CHIP + 0x217) = d0;
    d2 = (p[1] & 0xE0) | (M8(CD_LEVEL_R) & 0x1F);
    if (mute & 0x80) d2 &= 0xE0;
    M8(CD_LEVEL_R) = d2;
    M8(CHIP + 0x237) = d2;
}

/* 0x20DA, command 84: does nothing (a bare return) */
void cmd_84(void)
{
}

/* 0x23D2 (in: D4 a slot number; the original also leaves D4 changed): writes 0x10 into byte 0 of that slot's chip
 * registers (the number taken mod 32) */
void chip_slot_ctl_10(u32 slot)
{
    M8(CHIP + (slot & 0x1F) * 0x20) = 0x10;
}

/* 0x24DE (in: D0 a byte; out: carry set when it fails): writes the byte to the chip's register 0x407, waits for
 * bit 3 of 0x421 to come up (at most 0x81 looks), then compares the chip's 0x405 with the byte. Returns 0 when it
 * answers with the same byte, 1 (the original's carry) when the wait runs out or it answers with another */
u32 chip_handshake(u32 v)
{
    u32 n;

    M8(CHIP + 0x407) = (u8)v;
    for (n = 0; n < 0x81; n++) {
        if (M16(CHIP + 0x420) & 8) return M8(CHIP + 0x405) != (u8)v;
    }
    return 1;
}

/* 0x25FA, command 8C (in: A0 the parameter bytes): the first parameter's low 3 bits pick one of 8 streams; the
 * stream's two slots (the pair at 0x1890 + 2 * stream, each mod 32) get byte 0x34 cleared and bit 7 of 0x3B
 * cleared */
void cmd_8c(const u8 *p)
{
    u32 i, k, s;

    i = (p[0] & 7) * 2;
    for (k = 0; k < 2; k++) {
        s = M8(STREAM_SLOTS + i + k) & 0x1F;
        M8(SLOT(s) + 0x34) = 0;
        M8(SLOT(s) + 0x3B) &= 0x7F;
    }
}

/* 0x2C88: stops every slot: for each of the 32 slots clears its word +0x3A and byte +0, and rewrites the chip's byte 0
 * of the slot as (old & 7) | 0x10; then clears byte +3 of the 128 channel records (0x20 bytes each from the work
 * area's start). The original keeps all registers */
void slots_stop_all(void)
{
    u32 i;

    for (i = 0; i < 32; i++) {
        M16(SLOT(i) + 0x3A) = 0;
        M8(SLOT(i)) = 0;
        M8(CHIP + i * 0x20) = (M8(CHIP + i * 0x20) & 7) | 0x10;
    }
    for (i = 0; i < 128; i++) M8(WORK + i * 0x20 + 3) = 0;
}

/* 0x3266 (in: D1 a channel number with flag bit 7, D4 a position; out: D3): finds the entry of the 8-byte table at
 * work + 0x1900 whose byte +7 is the channel number (no end check: the entry must exist), takes its word +4 minus
 * the position, keeps bits 6-10, adds 0x800 when that is 0x700 or more, adds 0x800 again when the flag is set, and
 * keeps bits 6-11. Returns that (the original's D3 word) */
u32 chan_pos_bits(u32 id, u32 pos)
{
    u32 a, d3;

    a = WORK + 0x1900;
    while (M8(a + 7) != (id & 0x7F)) a += 8;
    d3 = (u16)(M16(a + 4) - pos) & 0x7C0;
    if (d3 >= 0x700) d3 += 0x800;
    if (id & 0x80) d3 += 0x800;
    return d3 & 0xFC0;
}

/* 0x391A (command 08's area select; the original keeps all registers): clears the current player and the word
 * +0x180A, then for 7 players (records at 0x9900 + 96 * n) zeroes the words +0x40..+0x46 and +0x4A, sets +0x48 to
 * 0x80 and sets up the player's 16 channel records (words +0x10, +0x12, +0x14, +0x18, +0x1A = 0x7F; long +0x1C =
 * the player record's address). The 8th player is set up the same way and also given the first area map entry
 * without flag bits 0x70: its address goes into each channel record's long +4, with byte +0 and word +8 cleared.
 * When no such entry exists, bit 2 of 0x423 is set and the 8th player is left alone */
void areas_reset(void)
{
    u32 p, rec, off, c, a, addr;

    M16(CUR_PLAYER) = 0;
    M16(WORK + 0x180A) = 0;
    for (p = 0; p < 7; p++) {
        rec = PLAYER(p);
        off = p * 0x200;
        M16(rec + 0x40) = 0;
        M16(rec + 0x42) = 0;
        M16(rec + 0x44) = 0;
        M16(rec + 0x46) = 0;
        M16(rec + 0x48) = 0x80;
        M16(rec + 0x4A) = 0;
        for (c = 0; c < 16; c++) {
            M16(WORK + off + c * 0x20 + 0x10) = 0x7F;
            M16(WORK + off + c * 0x20 + 0x12) = 0x7F;
            M16(WORK + off + c * 0x20 + 0x14) = 0x7F;
            M16(WORK + off + c * 0x20 + 0x18) = 0x7F;
            M16(WORK + off + c * 0x20 + 0x1A) = 0x7F;
            M32(WORK + off + c * 0x20 + 0x1C) = rec & 0xFFFF;
        }
    }
    rec = PLAYER(7);
    off = 7 * 0x200;
    for (a = AREA_MAP, c = 0; c < 32; c++, a += 8) {
        if ((M8(a) & 0x70) == 0) break;
    }
    if (c == 32) {
        M8(SYS_FLAGS) |= 4;
        return;
    }
    addr = M32(a) & 0xFFFFF;
    M16(rec + 0x40) = 0;
    M16(rec + 0x42) = 0;
    M16(rec + 0x44) = 0;
    M16(rec + 0x46) = 0;
    M16(rec + 0x48) = 0x80;
    M16(rec + 0x4A) = 0;
    for (c = 0; c < 16; c++) {
        M32(WORK + off + c * 0x20 + 4) = addr;
        M8(WORK + off + c * 0x20) = 0;
        M16(WORK + off + c * 0x20 + 8) = 0;
        M16(WORK + off + c * 0x20 + 0x10) = 0x7F;
        M16(WORK + off + c * 0x20 + 0x12) = 0x7F;
        M16(WORK + off + c * 0x20 + 0x14) = 0x7F;
        M16(WORK + off + c * 0x20 + 0x18) = 0x7F;
        M16(WORK + off + c * 0x20 + 0x1A) = 0x7F;
        M32(WORK + off + c * 0x20 + 0x1C) = rec & 0xFFFF;
    }
}

/* 0x3A8C: clears the first 0x400 bytes of the chip's registers */
void chip_common_clear(void)
{
    u32 i;

    for (i = 0; i < 0x400; i += 4) M32(CHIP + i) = 0;
}

/* 0x3AC6: clears byte 0x15 of each of the 32 slots' chip registers */
void chip_slot_reg15_clear(void)
{
    u32 i;

    for (i = 0; i < 32; i++) M8(CHIP + 0x15 + i * 0x20) = 0;
}

/* 0x3B08: clears 0x80 bytes of the chip's registers from 0x780 (0x3B10 and 0x3B18 are the same loop from 0x700 and
 * 0xC00, with their own lengths) */
void chip_regs_780_clear(void)
{
    u32 i;

    for (i = 0; i < 0x80; i += 4) M32(CHIP + 0x780 + i) = 0;
}

/* 0x3B5A (the second half of 0x3B4A, entered with D0 = 0): fills the 4 x 8 word table at work + 0x18C0 (the word
 * at +2 * column + 8 * row holds 0x40 * (8 * column + row)), sets the word +0x182A to 0x20, the 16 bytes at
 * +0x1890 to 0..15, and clears 0x400 bytes from work + 0x2000 */
void work_tables_init(void)
{
    u32 i, j;

    for (i = 0; i < 4; i++)
        for (j = 0; j < 8; j++) M16(WORK + 0x18C0 + 2 * i + 8 * j) = 0x40 * (8 * i + j);
    M16(WORK + 0x182A) = 0x20;
    for (i = 0; i < 16; i++) M8(WORK + 0x1890 + i) = i;
    for (i = 0; i < 0x400; i += 4) M32(WORK + 0x2000 + i) = 0;
}

/* NOT TESTED standalone (the harness's stack, 0x9F00, lies inside the area this clears; only its second half is
 * tested, as work_tables_init at 0x3B5A): 0x3B4A, the driver's start-up call. Clears 0xBF1 longs of the work area
 * (0x7000..0x9FC3), then builds its tables */
void work_area_init(void)
{
    u32 i;

    for (i = 0; i < 0xBF1; i++) M32(WORK + i * 4) = 0;
    work_tables_init();
}

/* 0x44AA (in: D0 a byte; out: D0's word): a signed curve lookup. For 0..0x7F the 128-entry table's entry; for
 * 0x80..0xFF the negated entry (0x100 - x) & 0x7F (so 0x80 gives 0). Returns the word zero-extended (the original
 * keeps D0's top half) */
u32 curve_lookup(u32 x)
{
    x &= 0xFF;
    if (x < 0x80) return curve_table[x];
    return (u16)-curve_table[(0x100 - x) & 0x7F];
}

/* 0x4DEE: the stop-all fade. Writes the master volume byte (the word at MASTER_FADE, its high byte is 0) to the
 * chip's 0x401 and counts it down to 1, with a short wait after each write; then sets the low 5 bits of the chip's
 * byte 0xB of each of the 32 slots (read, or 0x1F, write). The original keeps all registers */
void chip_fade_out(void)
{
    u16 v;
    u32 i;
    volatile u32 wait;

    v = M16(MASTER_FADE);
    if (v) {
        do {
            M8(CHIP + 0x401) = (u8)v;
            v = (v & 0xFF00) | (u8)((u8)v - 1);
            for (wait = 0x80; wait; wait--) ;
        } while (v);
    }
    for (i = 0; i < 32; i++) M8(CHIP + 0xB + i * 0x20) |= 0x1F;
}

/* 0x4F5A (out: A4, A5, A6): the original sets its three base registers to the work areas the song players' code
 * uses: A4 = 0x9800, A5 = 0x9C00, A6 = 0x9900 (PLAYERS). Stored in that order */
void player_bases(u32 *out)
{
    out[0] = 0x9800;
    out[1] = 0x9C00;
    out[2] = PLAYERS;
}

/* 0x4FFC (in: D0 an error code): writes the byte to ERROR_BASE + the high byte of the current player word (the
 * byte at CUR_PLAYER) */
void error_report(u32 code)
{
    M8(ERROR_BASE + M8(CUR_PLAYER)) = (u8)code;
}

/* 0x512E (in: A0 a word source, A1 a word that holds an average; out: D0 the new average): the average's new value
 * is (|*A0| + *A1) / 2 (the absolute value as a 16-bit negate, the sum and shift in 16 bits). Stored at A1 and
 * returned as the word */
u32 level_average(u32 src, u32 dst)
{
    u16 v;

    v = M16(src);
    if (v & 0x8000) v = (u16)-v;
    v = (u16)(v + M16(dst)) >> 1;
    M16(dst) = v;
    return v;
}

/* 0x55F2 (command 13; the original keeps all registers): resets the host's level-meter block, whose address is
 * the long at LEVEL_BLOCK (p): the bytes p+8..p+0xE and p+0x10..p+0x11 to 0 except p+0xA = 0x20, p+0x12 = 0x20, and
 * the 23 words p+0x28..p+0x54 to 0 except p+0x2C and p+0x38 = 0x2000 */
void drv_55f2(void)
{
    u32 p, b, w;

    p = M32(LEVEL_BLOCK);
    b = p + 8;
    w = p + 0x28;
    M8(b + 0) = 0;
    M8(b + 1) = 0;
    M8(b + 2) = 0x20;
    M8(b + 3) = 0;
    M8(b + 4) = 0;
    M8(b + 5) = 0;
    M8(b + 6) = 0;
    M8(b + 8) = 0;
    M8(b + 9) = 0;
    M8(b + 10) = 0x20;
    M16(w + 0x00) = 0;
    M16(w + 0x02) = 0;
    M16(w + 0x04) = 0x2000;
    M16(w + 0x06) = 0;
    M16(w + 0x08) = 0;
    M16(w + 0x0A) = 0;
    M16(w + 0x26) = 0;
    M16(w + 0x28) = 0;
    M16(w + 0x2A) = 0;
    M16(w + 0x0C) = 0;
    M16(w + 0x0E) = 0;
    M16(w + 0x10) = 0x2000;
    M16(w + 0x12) = 0;
    M16(w + 0x14) = 0;
    M16(w + 0x16) = 0;
    M16(w + 0x18) = 0;
    M16(w + 0x2C) = 0;
    M16(w + 0x1A) = 0;
    M16(w + 0x1C) = 0;
    M16(w + 0x1E) = 0;
    M16(w + 0x20) = 0;
    M16(w + 0x22) = 0;
    M16(w + 0x24) = 0;
}
