/* The sound driver's leaf routines, batch lv0_a (decomp/drv68k/README.md; brief: Work/sound_driver/BRIEF_DRV.md).
 * Each routine names the original's address; the original's register interface (tools/drv68k/reginfo.py) is
 * noted where it differs from C's. Names are our own. */
#include "drv.h"

/* the host area and the player flags sit at sound RAM addresses under 0x1000: GCC takes them for null-pointer use */
#pragma GCC diagnostic ignored "-Warray-bounds"
#pragma GCC diagnostic ignored "-Wnull-dereference"

/* work-area and chip layout used here, more than once (to move into drv.h later) */
#define MONO_FLAG       (WORK + 0x1831) /* u8, bit 7: mono output (the pan bits of a level byte are forced to centre) */
#define FADE_COUNT      (WORK + 0x1832) /* u8: nonzero while a fade-out runs (the master fade routine counts it down) */
#define MIX_LEVELS      (WORK + 0x187E) /* 18 u8: the level byte each effect return / CD channel keeps for chip reg 0x17 */
#define STREAM_TABLE    (WORK + 0x1890) /* 8 pairs of u8: the two slot numbers of each PCM stream (bit 7: in use) */
#define SLOTS           (WORK + 0x1000) /* 32 slot records of 0x40 bytes */
#define SLOT(n)         (SLOTS + (n) * 0x40)
#define SLOT_REG(n)     (CHIP + (n) * 0x20)     /* a slot's 0x20 chip registers */
#define AREA_MAP        0x0500          /* 32 entries of 8 bytes: +0 type/bank (bit 7 end), +1.. address, +4 bit 7 ready */
#define HOST_FLAGS_421  0x0421          /* host status bytes 0x420-0x423: bits the driver raises to report trouble */
#define PLAYER_FLAGS    0x0780          /* 8 pairs of u8 (one per song player) */

static u32 w16(const u8 *p, u32 k) { return ((u32)p[k] << 8) | p[k + 1]; }

/* 0x116A: send the bytes queued in the MIDI-out ring (work +0x2000, 0x400 bytes; get index +0x186A, put index
 * +0x1868) to the chip's MIDI-out register 0x407, while the chip's output buffer isn't full (reg 0x404 bit 4) */
void midi_out_flush(void)
{
    u16 get = M16(WORK + 0x186A);
    while (get != M16(WORK + 0x1868) && !(V8(CHIP + 0x404) & 0x10)) {
        V8(CHIP + 0x407) = M8(WORK + 0x2000 + (s16)get);
        get = (get + 1) & 0x3FF;
        M16(WORK + 0x186A) = get;
    }
}

/* the MIDI player's log switch (0x29DC's call to 0x2A3A in the original): on in the image, as the original's code is */
u8 drv_midi_log = 1;

/* 0x1714 (start-up): with bit 6 of the host's option byte 0x4E1 clear, the MIDI player stops copying its messages to
 * the log. The original writes two nops over its call at 0x29DC (README "The driver patches itself"); the C keeps the
 * decision in drv_midi_log instead. Like the nops, it is only ever turned off: a later start with the bit set (after
 * a fault) doesn't bring the log back */
void driver_self_patch(void)
{
    if (!(V8(HOST_OPTIONS + 1) & 0x40)) drv_midi_log = 0;
}

/* 0x1802: put the 16 effect-return level bytes (MIX_LEVELS) into the chip's reg 0x17 of slots 0-15, unless a fade
 * runs; in mono mode the pan bits are dropped. The original also leaves its A0 at the end of the table, and the
 * caller at 0x1F40 goes on reading its command bytes through it: returned here (the input a0 comes back when a
 * fade is running) */
u32 mix_levels_load(u32 a0)
{
    u32 i;
    if (M8(FADE_COUNT) != 0) return a0;
    if (M8(MONO_FLAG) & 0x80) {
        for (i = 0; i < 16; i++) V8(SLOT_REG(i) + 0x17) = M8(MIX_LEVELS + i) & 0xE0;
    } else {
        for (i = 0; i < 16; i++) V8(SLOT_REG(i) + 0x17) = M8(MIX_LEVELS + i);
    }
    return MIX_LEVELS + 16;
}

/* 0x1E44, command 0E (in: A0 the command's parameters: byte 0 bits 0-2 the player, byte 1 the pan, bit 7 set:
 * release the override): sets the pan bits of a song player's 16 channel bytes (work +player*0x200+1, 0x20
 * apart) and of the chip's reg 0x16 (and the slot records' byte 4) of every slot that belongs to the player.
 * The pan 0-0x7F becomes a distance from the centre 0-0x1F; mono mode drops it for the chip */
void cmd_song_pan(const u8 *p)
{
    u32 base = (u32)(p[0] & 7) << 9;
    u8 v = p[1], x, m, d3;
    u32 i;
    if (v & 0x80) {
        for (i = 0; i < 16; i++) M8(WORK + base + 1 + i * 0x20) &= 0x3F;
        return;
    }
    x = v >> 2;
    if (x >= 0x10) m = x - 0x10;
    else m = (u8)(~(u8)(x - 0x10) + 0x10);
    for (i = 0; i < 16; i++) M8(WORK + base + 1 + i * 0x20) = m | 0xC0;
    d3 = (M8(MONO_FLAG) & 0x80) ? 0 : m;
    for (i = 0; i < 32; i++) {
        u32 s = SLOT(i);
        if (M16(s + 6) == base && !(M8(s + 0x34) & 0x80)) {
            u8 r = (V8(SLOT_REG(i) + 0x16) & 0xE0) | d3;
            V8(SLOT_REG(i) + 0x16) = r;
            M8(s + 4) = r;
        }
    }
}

/* 0x207E, command 81 (in: A0 two parameter bytes): the low 5 bits of the two CD-channel level bytes (work
 * +0x188E/+0x188F, chip reg 0x217 and 0x237 = slots 16, 17); the top 3 bits stay; mono mode zeroes the 5 bits */
void cmd_cd_pan(const u8 *p)
{
    u8 mono = M8(MONO_FLAG) & 0x80;
    u8 v = (p[0] & 0x1F) | (M8(MIX_LEVELS + 16) & 0xE0);
    if (mono) v &= 0xE0;
    M8(MIX_LEVELS + 16) = v;
    V8(SLOT_REG(16) + 0x17) = v;
    v = (p[1] & 0x1F) | (M8(MIX_LEVELS + 17) & 0xE0);
    if (mono) v &= 0xE0;
    M8(MIX_LEVELS + 17) = v;
    V8(SLOT_REG(17) + 0x17) = v;
}

/* 0x20DC, command 85 (in: A0 the parameters): start a PCM stream. Byte 0: bit 7 stereo (two slots, left and
 * right buffers one after the other), bits 0-2 the stream, bit 4 8-bit samples (the second channel's start adds
 * the size once instead of twice); +1 level/pan; +2,+3 buffer address/16; +4,+5 size; +6,+7 pitch; +8,+9 sends;
 * +0xA the loop mode. The stream's two slot numbers come from STREAM_TABLE; the slots are claimed in their
 * records (+0x34 the stream, +0x3B bit 7) and set up in the chip. Mono: the second slot is released */
void cmd_stream_start(const u8 *p)
{
    u32 b0 = p[0];
    u32 i = (b0 & 7) * 2;
    u32 d4, d5, d0, d1, v;
    u32 flags = ((b0 & 0x10) | 0x20) << 16;
    u8 lv;
    d4 = M8(STREAM_TABLE + i);
    M8(STREAM_TABLE + i) = d4 | 0x80;
    d4 = (d4 & 0x1F) << 6;
    d5 = M8(STREAM_TABLE + i + 1);
    if (b0 & 0x80) M8(STREAM_TABLE + i + 1) = d5 | 0x80;
    else M8(STREAM_TABLE + i + 1) = d5 & 0x7F;
    d5 = (d5 & 0x1F) << 6;
    v = 0x80 | (b0 & 7);
    M8(SLOTS + d4 + 0x34) = v;
    if (b0 & 0x80) {
        M8(SLOTS + d5 + 0x34) = v;
        M8(SLOTS + d4 + 0x3B) |= 0x80;
        M8(SLOTS + d5 + 0x3B) |= 0x80;
        d4 >>= 1; d5 >>= 1;
        V8(CHIP + d4) = 0x10;
        V8(CHIP + d5) = 0x10;
        V16(CHIP + d4 + 4) = 0;
        V16(CHIP + d5 + 4) = 0;
        d0 = (w16(p, 2) << 4) | flags;
        V32(CHIP + d4) = d0;
        V8(CHIP + d4 + 0xC) = 0;
        V8(CHIP + d4 + 0xD) = p[0xA];
        V16(CHIP + d4 + 0xE) = 0;
        V8(CHIP + d5 + 0xC) = 0;
        V8(CHIP + d5 + 0xD) = p[0xA];
        V16(CHIP + d5 + 0xE) = 0;
        V16(CHIP + d4 + 0x12) = 0;
        V16(CHIP + d5 + 0x12) = 0;
        d1 = (w16(p, 4) - 1) & 0xFFFF;
        V16(CHIP + d4 + 6) = d1;
        V16(CHIP + d5 + 6) = d1;
        d1 += 1;
        d0 += d1;
        if (!(flags & 0x100000)) d0 += d1;
        V32(CHIP + d5) = d0;
        lv = (p[1] & 0xE0) | 0x0F;
        if (M8(MONO_FLAG) & 0x80) lv &= 0xF0;
        V8(CHIP + d4 + 0x16) = lv;
        M8(SLOTS + d4 * 2 + 4) = lv;
        lv |= 0x10;
        V8(CHIP + d5 + 0x16) = lv;
        M8(SLOTS + d5 * 2 + 4) = lv;
        V32(CHIP + d4 + 8) = 0x001F001F;
        V32(CHIP + d5 + 8) = 0x001F001F;
        V8(CHIP + d4 + 0x15) = p[8];
        V8(CHIP + d5 + 0x15) = p[9];
        V16(CHIP + d4 + 0x10) = w16(p, 6);
        V16(CHIP + d5 + 0x10) = w16(p, 6);
        V8(CHIP + d4) = 0x08;
        V8(CHIP + d5) = 0x18;
    } else {
        M8(SLOTS + d4 + 0x3B) |= 0x80;
        M8(SLOTS + d5 + 0x34) = 0;
        M8(SLOTS + d5 + 0x3B) &= 0x7F;
        d4 >>= 1; d5 >>= 1;
        V8(CHIP + d4) = 0x10;
        V8(CHIP + d5) = 0x10;
        V16(CHIP + d4 + 4) = 0;
        V32(CHIP + d4) = (w16(p, 2) << 4) | flags;
        V8(CHIP + d4 + 0xC) = 0;
        V8(CHIP + d4 + 0xD) = p[0xA];
        V16(CHIP + d4 + 0xE) = 0;
        V16(CHIP + d4 + 0x12) = 0;
        V16(CHIP + d4 + 6) = (w16(p, 4) - 1) & 0xFFFF;
        lv = p[1];
        if (M8(MONO_FLAG) & 0x80) lv &= 0xF0;
        V8(CHIP + d4 + 0x16) = lv;
        V32(CHIP + d4 + 8) = 0x001F001F;
        V8(CHIP + d4 + 0x15) = p[8];
        V16(CHIP + d4 + 0x10) = w16(p, 6);
        V8(CHIP + d4) = 0x18;
        M8(SLOTS + d4 * 2 + 4) = lv;
    }
}

/* 0x23E2, command 88 (in: A0 two bytes): effect return / CD channel n (0-0x11)'s level byte, kept in MIX_LEVELS and
 * written to the chip's reg 0x17 of slot n. Out of range: nothing */
void cmd_mixer_set(const u8 *p)
{
    u32 n = p[0];
    if (n >= 0x12) return;
    M8(MIX_LEVELS + n) = p[1];
    V8(SLOT_REG(n) + 0x17) = p[1];
}

/* 0x2518 (entries 0x2508/0x250E/0x2514 pass D2 = 0xE0/0xFF/0xEF): the output test tone. Loads slot 0's 24 chip
 * registers from the table at 0x254C, puts D2 in reg 0x16, starts the slot (reg 0 = 0x18), waits a fixed
 * time (nested counting loops), stops it (reg 0 = 0x10) */
void chip_test_tone(u32 d2)
{
    u32 i;
    volatile u32 junk = 0;
    u32 a, b;
    for (i = 0; i < 6; i++) V32(CHIP + i * 4) = M32(DATA(drv_test_tone) + i * 4);
    V8(CHIP + 0x16) = d2;
    V8(CHIP) = 0x18;
    for (a = 0; a <= 0x2000; a++)
        for (b = 0; b <= 0x10; b++) junk <<= 8;
    V8(CHIP) = 0x10;
}

/* 0x263A (in: D2 the sequence bank, D3 the song): find the bank in the area map (entries with type 1 in bits 4-6,
 * bank number in the low nibble), then the song's data in it. Returns 0 when found, 1 (the original's carry
 * set) when not, after raising a host flag for the reason (0x423 bit 6: no such bank; 0x422 bit 0: the bank
 * isn't loaded; 0x421 bit 2: the song number is past the bank's count); and clearing the flags of the reasons
 * it got past. *a2 gets the original's A2: the song data address when found; where it stopped otherwise
 * (callers use it on the failure paths too) */
u32 area_song_find(u32 bank, u32 song, u32 *a2)
{
    u32 e = AREA_MAP, base, n;
    u8 b, st;
    for (n = 0; n < 32; n++, e += 8) {
        b = V8(e);
        if (b & 0x80) break;
        if ((b & 0x70) == 0x10 && (b & 0xF) == (u8)bank) goto found;
    }
    V8(0x423) |= 0x40;
    *a2 = e;
    return 1;
found:
    V8(0x423) &= ~0x40;
    base = V32(e);
    st = V8(e + 4);
    if (!(st & 0x80)) {
        V8(0x422) |= 0x01;
        *a2 = e + 5;
        return 1;
    }
    V8(0x422) &= ~0x01;
    base &= 0xFFFFF;
    song &= 0xFF;
    if (song >= M16(base)) {
        V8(HOST_FLAGS_421) |= 0x04;
        *a2 = base;
        return 1;
    }
    V8(HOST_FLAGS_421) &= ~0x04;
    *a2 = base + M32(base + 2 + song * 4);
    return 0;
}

/* 0x2E74: raise host flag 0x422 bit 1 */
void host_flag_422_bit1_set(void)
{
    V8(0x422) |= 0x02;
}

/* 0x360C (in: D5 the note as key*256+fraction, A2 the tone record, A4 the slot record, A5 the slot's chip
 * registers): the pitch the chip is given. The key plus the tone's fine tune (signed byte +0x1A) and the slot's
 * transpose (+3) minus the tone's base key (+0x19) selects an octave/semitone byte from the table at 0x3BA6
 * (its octave in bits 11-14); the fraction and key select a 12-bit pitch step from the table at 0x3C66, with
 * 0x100 added per boundary passed (0x1EF, 0x383, 0x4D9); the pitch is written to reg 0x10 of the slot if it
 * changed. Returns the original's D2 (the index into the second table) */
u32 slot_pitch_set(u32 d5, u32 a2, u32 a4, u32 a5)
{
    u32 d6, d2, step;
    d5 = (d5 + (u32)(s32)(s8)M8(a2 + 0x1A)) & 0xFFFF;
    d6 = ((d5 >> 8) + M8(a4 + 3) + 0x60 - (M8(a2 + 0x19) & 0x7F)) & 0xFF;
    d6 = M8(DATA(drv_pitch_octave) + d6);
    d6 = (d6 << 7) & 0xFFFF;
    d2 = ((d6 << 1) & 0xFFFF & 0xFF00) | (d5 & 0xFF);
    d6 &= 0x7800;
    d2 = (d2 & 0xFFE) >> 1;
    step = M8(DATA(drv_pitch_step) + d2);
    if (d2 >= 0x1EF) {
        step += 0x100;
        if (d2 >= 0x383) {
            step += 0x100;
            if (d2 >= 0x4D9) step += 0x100;
        }
    }
    d6 = (d6 | step) & 0xFFFF;
    if (d6 != V16(a5 + 0x10)) V16(a5 + 0x10) = d6;
    return d2;
}

/* 0x3A70: reg 0x0D of all 32 slots = 0xFF */
void chip_reg0d_fill(void)
{
    u32 i;
    for (i = 0; i < 32; i++) V8(SLOT_REG(i) + 0x0D) = 0xFF;
}

/* 0x3A9C: clear the song players' 16 status bytes at 0x780 */
void player_flags_clear(void)
{
    u32 i;
    for (i = 0; i < 4; i++) V32(PLAYER_FLAGS + i * 4) = 0;
}

/* 0x3ADA: reg 0x17 (level/pan) of all 32 slots = 0, and the 16 stored level bytes MIX_LEVELS = 0 */
void mix_levels_clear(void)
{
    u32 i;
    for (i = 0; i < 32; i++) V8(SLOT_REG(i) + 0x17) = 0;
    for (i = 0; i < 4; i++) M32(MIX_LEVELS + i * 4) = 0;
}

/* 0x3B10: clear the chip's 128 bytes at +0x700 */
void chip_block_700_clear(void)
{
    u32 i;
    for (i = 0; i < 32; i++) V32(CHIP + 0x700 + i * 4) = 0;
}

/* 0x426C (in: D0 a signed byte): its square as a 16-bit value with the sign of the byte (the original reads
 * the square from a table of 128 words at 0x42AA, entry i = i*i; -x for x < 0). Result in the low word */
u32 signed_square(u32 d0)
{
    u32 i = d0 & 0xFF;
    u32 sq;
    if (!(i & 0x80)) return (i * i) & 0xFFFF;
    i = (0 - i) & 0x7F;
    sq = (i * i) & 0xFFFF;
    return (0 - sq) & 0xFFFF;
}

/* 0x4668: the shared return "flags from D0's low word" of the song players' routines: returns D0's low word,
 * 0 when the original leaves Z set */
u32 flags_from_word(u32 d0)
{
    return d0 & 0xFFFF;
}

/* 0x4E28 (all registers kept): the end-of-load quiet. Clears the chip's 1 KB at +0x800; waits (up to 0xFFFE
 * rounds) until the low nibble of word +0x3A is zero in all 32 slot records (the timer interrupt clears them);
 * then ramps the 16 words at chip +0xEC0 one step to zero per round (a word below 0x8000 counts down,
 * above counts up), up to 0x1000 rounds, until all are zero. Weakly tested: the harness's chip registers start at
 * zero (nothing to ramp, nothing visible in the clearing), and the wait needs a state whose slot records are all
 * quiet (run with --state Work/runs/scenes/boot_x009_f1830.state; the default state would spin 65,534 rounds) */
void chip_fade_wait(void)
{
    u32 i, k, d7, d5, w;
    for (i = 0; i < 256; i++) V32(CHIP + 0x800 + i * 4) = 0;
    d7 = 0xFFFE;
    do {
        u32 d1 = 0;
        for (k = 0; k < 32; k++) d1 |= V16(SLOT(k) + 0x3A) & 0xF;
        if (!d1) break;
        d7 = (d7 - 1) & 0xFFFF;
    } while (d7 != 0xFFFF);
    d7 = 0xFFF;
    do {
        d5 = 0;
        for (k = 0; k < 16; k++) {
            w = V16(CHIP + 0xEC0 + k * 2);
            if (w) {
                d5 |= w;
                w = (w + ((w < 0x8000) ? 0xFFFF : 1)) & 0xFFFF;
                V16(CHIP + 0xEC0 + k * 2) = w;
            }
        }
        if (!d5) break;
        d7 = (d7 - 1) & 0xFFFF;
    } while (d7 != 0xFFFF);
}

/* 0x4FC0 (in: A6 a song player's record, here a pointer): the player's status byte 0 (+2) into the player table
 * at 0x780, entry +1 of the record. Returns the byte (the original's Z flag follows it) */
u32 player_status0_set(u32 rec)
{
    u8 v = M8(rec + 2);
    V8(PLAYER_FLAGS + (u32)M8(rec + 1) * 2) = v;
    return v;
}

/* 0x5014 (in: A5 a table of 32 records of 12 bytes; D0, D1, D2 bytes, D4 a long, A6 a long): put a pending
 * event into the first free record (bit 7 of byte 0 clear): +1 D0, +2 D1, +3 D2, +4 D4, +8 A6, byte 0 bit 7 set.
 * Interrupts are off for the search (SR 0x2700) and the original leaves them off. Returns 0 when stored,
 * 1 (carry) when the table is full */
u32 pending_event_add(u32 table, u32 d0, u32 d1, u32 d2, u32 d4, u32 a6)
{
    u32 n;
#if OPT_FIX_SND_EVENT_IRQ
    u16 sr = sr_get();
#endif
    sr_set(0x2700);
    for (n = 0; n < 0x20; n++, table += 12) {
        if (M8(table) & 0x80) continue;
        M8(table + 1) = d0;
        M8(table + 2) = d1;
        M8(table + 3) = d2;
        M32(table + 4) = d4;
        M32(table + 8) = a6;
        M8(table) |= 0x80;
#if OPT_FIX_SND_EVENT_IRQ
        sr_set(sr);
#endif
        return 0;
    }
#if OPT_FIX_SND_EVENT_IRQ
    sr_set(sr);
#endif
    return 1;
}

/* 0x51BE (in: A0 a stream state byte, A1 the level kept for it, D0 the stream number, D1 a change bitmask):
 * with the stream in use (bit 7 of (A0)), read the chip's level meter for its slot (write slot*0x800 into reg
 * 0x408, wait a little, read it back, bits 7-10 are the level): if the level is not the kept one, keep it and set
 * bit D0 in the mask; a stream not in use clears its kept level. Returns the mask */
u32 stream_level_poll(u32 a0, u32 a1, u32 d0, u32 d1)
{
    u32 lvl;
    volatile u32 wait;
    if (!(M8(a0) & 0x80)) {
        V8(a1) = 0;
        return d1;
    }
    V16(CHIP + 0x408) = (M8(a0) & 0x1F) << 11;
    for (wait = 0; wait < 15; wait++) ;
    lvl = (V16(CHIP + 0x408) >> 7) & 0xF;
    if (lvl != V8(a1)) {
        V8(a1) = lvl;
        d1 |= 1u << (d0 & 31);
    }
    return d1;
}

/* 0x5774 (in: A6 a song player's fade/sweep record, D5, D6, D7 the player's current three bytes (+0, +2, +4 of
 * its other record), the targets are in the record at +0x12, +0x14, +0x16): sets up three linear sweeps. For
 * each: the distance to the target (+0x20, +0x22, +0x24; the last two wrap at 0x80), and the step size and
 * direction from the rates +0x1A, +0x1C, +0x1E (bit 7 the direction; copies +6, +8, +0xA and the negated
 * +0x26 (rate 1 only), +0x28, +0x2A); the targets copied to +0xC, +0xE, +0x10; flag +0x2C bit 0 set.
 * out: D1..D4 (the last rate byte, and the three targets) */
void sweep_setup(u32 rec, u32 d5, u32 d6, u32 d7, u32 *out)
{
    u8 a5 = d5, a6 = d6, a7 = d7;
    u8 d1, d2, d3, d4, d0;
    V8(rec + 0x2C) |= 1;
    d2 = V8(rec + 0x12);
    d3 = V8(rec + 0x14);
    d4 = V8(rec + 0x16);
    d1 = V8(rec + 0x1A) & 0x7F;
    V8(rec + 0x26) = d1;
    if (d2 >= a5) {
        d0 = d2 - a5;
        V8(rec + 0x20) = d0;
        V8(rec + 6) = d1;
    } else {
        d0 = a5 - d2;
        V8(rec + 0x20) = d0;
        d1 = -d1;
        V8(rec + 6) = d1;
    }
    d1 = V8(rec + 0x1C);
    V8(rec + 8) = d1;
    if (d1 & 0x80) {
        d1 = -d1;
        V8(rec + 0x28) = d1;
        d0 = a6 - d3;
        if (a6 < d3) d0 += 0x80;
    } else {
        V8(rec + 0x28) = d1;
        d0 = d3 - a6;
        if (d3 < a6) d0 += 0x80;
    }
    V8(rec + 0x22) = d0;
    d1 = V8(rec + 0x1E);
    V8(rec + 0xA) = d1;
    if (d1 & 0x80) {
        d1 = -d1;
        V8(rec + 0x2A) = d1;
        d0 = a7 - d4;
        if (a7 < d4) d0 += 0x80;
    } else {
        V8(rec + 0x2A) = d1;
        d0 = d4 - a7;
        if (d4 < a7) d0 += 0x80;
    }
    V8(rec + 0x24) = d0;
    V8(rec + 0xC) = d2;
    V8(rec + 0xE) = d3;
    V8(rec + 0x10) = d4;
    out[0] = d1;
    out[1] = d2;
    out[2] = d3;
    out[3] = d4;
}
