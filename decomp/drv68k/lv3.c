/* The sound driver's routines of level 3, batch lv3 (decomp/drv68k/README.md; brief: Work/sound_driver/BRIEF_DRV.md):
 * command 06 (0x1DE4), command 10 (0x1ECC), command 11 (0x2004), the MIDI message player (0x29C2 with everything its
 * status and controller tables reach), the song players' command dispatcher (0x4644 with its handlers) and the timer
 * interrupt's music routine (0x4852). They call the routines of cmd.c, lv0_a.c .. lv2_b.c. Each routine names the
 * original's address; the original's register interface (tools/drv68k/reginfo.py) is noted where it differs from C's.
 * Names are our own. */
#include "drv.h"

/* host and player areas sit at sound RAM addresses under 0x1000: GCC takes them for null-pointer use */
#pragma GCC diagnostic ignored "-Warray-bounds"
#pragma GCC diagnostic ignored "-Wnull-dereference"

/* work-area and host layout used here (to move into drv.h later) */
#define SLOTS           (WORK + 0x1000) /* 32 slot records of 0x40 bytes; slot n's chip registers are at CHIP + n * 0x20 */
#define CUR_PLAYER      (WORK + 0x1800) /* u16: the current song player's offset (0x200 per player) */
#define CUR_CHANNEL     (WORK + 0x180A) /* u16: the current channel record's offset from WORK (0x20 per channel) */
#define CUR_CHAN_NO     (WORK + 0x1802) /* u16: the message's channel number (0-15) */
#define MIX_FLAGS       (WORK + 0x1831) /* bit 7: mono output */
#define MIX_LEVELS      (WORK + 0x187E) /* 16 bytes: the level/pan byte of each channel's effect return (chip reg 0x17) */
#define LAYER_LIST      (WORK + 0x1900) /* the note's layers, 8 bytes each: +0 the tone entry's address, +4 the slot's offset, +7 the layer's number */
#define LAYER_COUNT     (WORK + 0x1824) /* u16: the layers found for the note */
#define VOICE_PTR       (WORK + 0x182C) /* u32: the table of 0x18-byte voice (envelope) entries of the bank */
#define VOICE_COUNT     (WORK + 0x1830) /* u8: its number of entries */
#define VOICE_STATE     (WORK + 0x1E00) /* 0x10 bytes per voice entry: the state of its envelope */
#define CODE_NOTE       DATA(drv_note_cells)        /* (0x37A0) u8 channel, u8 note, u16 velocity of the note being played (kept in the code range) */
#define CODE_TONE_BASE  (DATA(drv_note_cells) + 4)  /* (0x37A4) u32: the bank's address of the note being played */
#define CODE_COUNTER    DATA(drv_note_counter)      /* (0x6250) u16: counted up for every note started (in the code range) */
#define CODE_MIXER_REQ  DATA(drv_mixer_cells)       /* (0x3082) 3 bytes: the controllers 0x51-0x53 keep the mixer request's three values here */
#define HOST_FLAGS_417  0x0417          /* host bits: the MIDI messages the player doesn't act on */
#define HOST_FLAGS_421  0x0421          /* host bits: trouble finding a note's tone / layers */
#define HOST_FLAGS_422  0x0422          /* host bit 6: a controller that isn't handled */
#define NOTES           0x9C00          /* 32 records of 12 bytes: the notes the song players have sounding */
#define LEVEL_REC       0x9800          /* the level-report record */
#define HOST_MIXER_REQ  0x0480          /* the host's mixer block (+4 flag bits 6-7) */
#define SEQ_PLAYER_STAT 0x0700          /* the host's per-player blocks (+0x80 and +0xB0 per player: 2 bytes each) */

/* a word register used as an index: sign-extended */
#define IDX(w)  ((u32)(s32)(s16)(u16)(w))

/* routines in the earlier files */
extern u32 players_reset_all(void);                                    /* 0x1FD4 (lv2_b.c) */
extern void chip_slots_or_1f_at_0b(void);                              /* 0x3AAC (lv0_b.c) */
extern void player_flags_clear(void);                                  /* 0x3A9C (lv0_a.c) */
extern void stream_pair_stop(u32 d7);                                  /* 0x23A4 (lv1_b.c) */
extern u32 mix_levels_load(u32 a0);                                    /* 0x1802 (lv0_a.c) */
extern void chip_slot_reg15_clear(void);                               /* 0x3AC6 (lv0_c.c) */
extern void mix_levels_clear(void);                                    /* 0x3ADA (lv0_a.c) */
extern void chip_clear_0800(void);                                     /* 0x3AFE (lv0_b.c) */
extern void chip_regs_780_clear(void);                                 /* 0x3B08 (lv0_c.c) */
extern void chip_block_700_clear(void);                                /* 0x3B10 (lv0_a.c) */
extern void chip_clear_0c00(void);                                     /* 0x3B18 (lv0_b.c) */
extern u32 mixer_request_set(u32 d0, u32 d1, u32 d2);                  /* 0x46FE (lv2_b.c) */
extern void mixer_block_update(void);                                  /* 0x5696 (lv1_a.c) */
extern void level_meter_update(u32 a4);                                /* 0x50C8 (lv1_b.c) */
extern void stream_levels_report(u32 a4);                              /* 0x514A (lv1_c.c) */
extern void pending_event_tick(u32 a5);                                /* 0x4D04 (lv1_c.c) */
extern void player_tick(u32 rec);                                      /* 0x48D6 (lv2_a.c) */
extern void player_notes_release(u32 rec, u32 free_it);                /* 0x4F6E (lv1_a.c) */
extern u32 player_status0_set(u32 rec);                                /* 0x4FC0 (lv0_a.c) */
extern void player_result_post(u32 rec);                               /* 0x4FDE (lv0_b.c) */
extern void seq_step(u32 mode, u32 stream, u32 d2, u32 d4, u32 d5, u32 a0, u32 *out);   /* 0x51FE (lv0_b.c) */
extern void error_report(u32 code);                                    /* 0x4FFC (lv0_c.c) */
extern void midi_msg_log(const u8 *msg);                               /* 0x2A3A (lv0_b.c) */
extern u32 area_find(u32 bank);                                        /* 0x1774 (lv0_c.c) */
extern void mixer_bank_select(u32 d1, u32 d3);                         /* 0x17B8 (lv1_c.c) */
extern void mixer_regs_load(u32 d0, u32 d1);                           /* 0x46B2 (lv1_b.c) */
extern void channel_program_set(u32 d2);                               /* 0x1994 (lv1_b.c) */
extern void effect_bank_prepare(u32 bank);                             /* 0x2EAC (lv1_a.c) */
extern void slots_stop_all(void);                                      /* 0x2C88 (lv0_c.c) */
extern void slot_level_ramp_setup(u32 a4, u32 d5, u32 d6, u32 *out);   /* 0x38C2 (lv1_c.c) */
extern u32 chan_pos_bits(u32 id, u32 pos);                             /* 0x3266 (lv0_c.c) */
extern void slot_voice_start(u32 a3, u32 a4, u32 a5);                  /* 0x33C4 (lv2_a.c) */

/* the 68000's divu (a 32-bit dividend by a 16-bit divisor): the remainder in the high half, the quotient in the
 * low half; when the quotient does not fit 16 bits the destination stays as it was (a divisor of 0 still divides,
 * and traps as divu does). One division (libgcc's, two divu.w for a 16-bit divisor) and the remainder by a 16-bit
 * multiply: a % would cost a second division and a 32-bit multiply */
static u32 divu16(u32 dividend, u32 divisor)
{
    u16 q;
    divisor &= 0xFFFF;
    if (divisor != 0 && (dividend >> 16) >= divisor) return dividend;
    q = (u16)(dividend / divisor);
    return ((dividend - (u32)q * (u16)divisor) << 16) | q;
}

/* 0x1F54's reset of the 128 channel records and the 8 song players' words, with its A6 as a parameter: the original
 * works from A6 (the channel records start at A6, and the two words at A6 + 0x1800 and + 0x180A) and from the
 * players at 0x9900. See cmd_06 for why the base isn't always WORK. (lv0_b.c's copy has the base fixed.) */
static void channels_reset_from(u32 base)
{
    u32 rec = base, p, i, k;
    V16(base + 0x1800) = 0;
    V16(base + 0x180A) = 0;
    for (p = PLAYERS; p < PLAYERS + 8 * 96; p += 96) {
        for (k = 0x40; k <= 0x4C; k += 2)
            V16(p + k) = 0;
        for (i = 0; i < 16; i++, rec += 0x20) {
            V8(rec + 0) = 0;
            V8(rec + 1) = 0;
            V8(rec + 3) = 0;
            V32(rec + 4) = 0;
            V16(rec + 8) = 0;
            V16(rec + 0x10) = 0x7F;
            V16(rec + 0x12) = 0x7F;
            V16(rec + 0x14) = 0x7F;
            V16(rec + 0x18) = 0x7F;
            V16(rec + 0x1A) = 0x7F;
            V32(rec + 0x1C) = p & 0xFFFF;
        }
    }
}

/* 0x1DE4, command 06 (no parameters used): a full stop of the song players. The 8 players are reset (0x1FD4: notes
 * released through the MIDI queue, status bytes cleared), the chip's register 0x0B of every slot gets its low 5
 * bits set (0x3AAC), then the 128 channel records and the players' words are reset (0x1F54).
 * A QUIRK OF THE ORIGINAL, reproduced: 0x1FD4 leaves A6 at 0x9C00 (past the 8 players), and 0x3AAC does not touch A6,
 * so 0x1F54 runs with A6 = 0x9C00 instead of the work area 0x7000: it clears 128 records of 0x20 bytes from 0x9C00
 * (through 0xABFF: the note table, the stack page and what lies above it) and the words at 0xB400 and 0xB40A, and
 * leaves the real channel records alone. (The dispatcher's caller restores A6, but the stack it returns through lies
 * inside the cleared range.) Nothing in the game's own code is known to send command 06 */
void cmd_06(const u8 *p)
{
    u32 base;
    (void)p;
    base = players_reset_all();             /* the original's A6 afterwards: 0x9C00 */
    chip_slots_or_1f_at_0b();
#if OPT_FIX_SND_COMMAND_06
    base = WORK;                            /* the channel records' base, not the stack page */
#endif
    channels_reset_from(base);
}

/* 0x1ECC, command 10 (in: A0 the parameter bytes): five switches, each done when its byte is 1 (any other value
 * skips it), with interrupts off throughout:
 *   p[0]: all song players reset (0x1FD4), the chip's register 0x0B bits (0x3AAC), the players' status bytes at 0x780
 *         cleared (0x3A9C)
 *   p[1]: the 8 PCM streams' slots stopped (0x23A4)
 *   p[2]: the chip's bytes +0x217 and +0x237 cleared
 *   p[3]: the chip's mixer levels and register groups cleared (0x3AC6, 0x3ADA, 0x3AFE, 0x3B08, 0x3B10, 0x3B18), then the
 *         effect-return levels put back on the chip (0x1802)
 *   p[4]: the effect-return levels cleared (0x3ADA) and the channel records reset (0x1F54)
 * A QUIRK OF THE ORIGINAL, reproduced: 0x1802 leaves A0 (the original's parameter pointer) at the end of the level
 * table (unless a fade is running, when it returns it unchanged), and the original reads the fifth byte through that A0:
 * so p[4] is really the byte after the 16 level bytes, 0x888E (WORK + 0x187E + 16), whenever p[3] was 1 and no fade
 * runs. (After the first switch the original's A6 stays 0x9C00 until the stream loop or the reload at 0x1F18 sets
 * it right; none of the routines in between uses it.) */
void cmd_10(const u8 *p)
{
    u16 sr = sr_get();
    u32 a = (u32)p, i;
    sr_set(0x2700);
    if (V8(a++) == 1) {
        players_reset_all();
        chip_slots_or_1f_at_0b();
        player_flags_clear();
    }
    if (V8(a++) == 1) {
        for (i = 0; i < 8; i++) stream_pair_stop(i * 2);
    }
    if (V8(a++) == 1) {
        V8(CHIP + 0x217) = 0;
        V8(CHIP + 0x237) = 0;
    }
    if (V8(a++) == 1) {
        chip_slot_reg15_clear();
        mix_levels_clear();
        chip_clear_0800();
        chip_regs_780_clear();
        chip_block_700_clear();
        chip_clear_0c00();
#if OPT_FIX_SND_COMMAND_10
        mix_levels_load(a);                 /* the returned A0 is not used: p[4] stays p[4] */
#else
        a = mix_levels_load(a);
#endif
    }
    if (V8(a++) == 1) {
        mix_levels_clear();
        channels_reset_from(WORK);
    }
    sr_set(sr);
}

/* 0x2004, command 11 (in: A0 the parameter bytes): the host's mixer request, three bytes (0x46FE) */
void cmd_11(const u8 *p)
{
    mixer_request_set(p[0], p[1], p[2]);
}

/* ---- the MIDI message player, 0x29C2 ------------------------------------------------------------------------- */

/* a pan value 0-0x7F as a distance from the centre, 0-0x1F: the value quartered (0-0x1F) less 0x10, folded back
 * when that goes below zero (the original's byte arithmetic with the borrow test), as 0x2BD0 and 0x2D72 do it */
static u32 pan_distance(u32 v)
{
    u32 x = (v & 0x7F) >> 2;
    if (x >= 0x10) return x - 0x10;
    return (u8)(~(u8)(x - 0x10) + 0x10);
}

/* 0x37A8, status 0x8n (note off; in: D1 the channel, D2 the key): the note and channel go to the code-range cell
 * 0x37A0/0x37A1, then every slot of the current player that holds this note (+0x3B bit 3 set, player word +6 =
 * the current player, channel +2, key +3, +0x34 bit 7 clear) is released: unless the channel's hold pedal (record +3
 * bit 6) is down, its envelope's release is set up (0x38C2, when bit 6 of byte +0 is set) and the chip's register 0
 * gets key-off (low 3 bits kept, 0x10); the slot's bit 3 and byte +0x3A are cleared.
 * A BUG OF THE ORIGINAL, reproduced: the routine meant to go on to the bank's voice entries (those of this channel,
 * at VOICE_PTR, 0x18 bytes each: a release rate from the square of byte +0xE) when a slot was released. It keeps the
 * "a slot was released" word in a stack word, but the store (move.w D4w,(2,SP)) lands 2 bytes past that word, in the
 * saved register area, so the word stays 0 and the original always ends after the slot loop (0x38BC). The code
 * from 0x3848 on never runs, and so is not written here */
static void midi_note_off(u32 chan, u32 note)
{
    u32 k, a4 = SLOTS, a5 = CHIP, o[2];
    M8(CODE_NOTE) = (u8)chan;
    M8(CODE_NOTE + 1) = (u8)note;
    for (k = 0; k < 32; k++, a4 += 0x40, a5 += 0x20) {
        if (!(M8(a4 + 0x3B) & 0x08)) continue;
        if (M16(a4 + 6) != M16(CUR_PLAYER)) continue;
        if (M8(CODE_NOTE) != M8(a4 + 2)) continue;
        if (M8(CODE_NOTE + 1) != M8(a4 + 3)) continue;
        if (M8(a4 + 0x34) & 0x80) continue;
        if (!(M8(WORK + IDX(M16(CUR_CHANNEL)) + 3) & 0x40)) {
            if (M8(a4) & 0x40) slot_level_ramp_setup(a4, 0, 0, o);
            V8(a5) = (u8)((V8(a5) & 7) | 0x10);
        }
        M8(a4 + 0x3B) &= ~0x08;
        M8(a4 + 0x3A) = 0;
#if OPT_FIX_SND_SLOT_LRU
        /* the slot's time word (+0x3E) becomes the release time: note-on's free-slot choice reads it. Nothing else reads
         * +0x3E of a released slot (a slot with +0x3A == 0 is found by the first search, never by the oldest-note one),
         * and a restart overwrites it */
        M16(a4 + 0x3E) = M16(CODE_COUNTER);
#endif
    }
}

/* 0x3086, status 0x9n (note on; in: D1 the channel, D2 the key, D3 the velocity; velocity 0 is a note off). The note
 * goes to the code-range cells 0x37A0 (channel, key) and 0x37A2 (velocity). The bank's voice entries (0x18 bytes each,
 * VOICE_COUNT) of this channel get a state record at 0x1E00 (+0x10 each): byte 0 the entry's +1, +8 the entry's
 * address, +6 cleared, +1 the entry's +0x11, +4 its +0x10 times 48, +2 cleared. The channel record's long +4 is the bank
 * (none: host bit 0x421.1); its tone number (+0) picks the tone entry by the word at bank + 8 + 2 * number. The
 * entry's byte +2 (bit 7 set: host bit 0x417.5) counts the layers (+1): each layer's key range (bytes at +4 + 0x20 * n,
 * low and high) is tested against the key; the matches go to LAYER_LIST (entry address and layer number; a 33rd:
 * host bit 0x417.6) - none: host bit 0x421.0. The channel record's last-key history (+0xA, +0xB, +0xC) moves on
 * with this key, +0xD gets the velocity and +0xE the entry's byte +3; the bank's address goes to 0x37A4; the entry's
 * byte 0 bits 4-6 set: error 0x8A. The counter at 0x6250 counts up. Then a slot is found for each layer: a layer
 * whose byte +0x19 has bit 7 set needs a free slot (word +0x3A & ~0x37 clear: all the layers are given theirs first,
 * else error 0x92) and starts (0x33C4); the other layers take the first slot whose +0x3A is 0, else a releasing one
 * of the same note, else the oldest by the time word +0x3E (error 0x99 when there is none); each started slot's
 * flags get +0x3A |= 8 (|= 0xFF08 for the first kind) and +0x3C = 0x1000 and its chip register 0x0B 0x1F. At the end the
 * chip's pan/position word (reg 0xE: the tone's word +0x10 or'ed with the positions 0x3266 finds for its bytes +0x1B
 * and +0x1C) is written and the slots keyed (reg 0 low 3 bits kept, 0x18 or 0x10) */
static void midi_note_on(u32 chan, u32 key, u32 vel)
{
    u32 d0, d5, d6, d7, a1, a2, a3, a4, a5, i, off, cnt, n, d4;
    u32 d1, d2;

    if ((vel & 0xFFFF) == 0) {
        midi_note_off(chan, key);
        return;
    }
    M8(CODE_NOTE) = (u8)chan;
    M8(CODE_NOTE + 1) = (u8)key;
    M16(CODE_NOTE + 2) = (u16)vel;

    d0 = M8(WORK + IDX(M16(CUR_CHANNEL)));
    cnt = M8(VOICE_COUNT);
    if (cnt != 0) {
        a1 = M32(VOICE_PTR);
        a2 = VOICE_STATE;
        n = (cnt - 1) & 0x1F;
        for (i = 0; i <= n; i++, a1 += 0x18, a2 += 0x10) {
            if (M8(a1) != (chan & 0xFF)) continue;
            M8(a2) = M8(a1 + 1);
            M32(a2 + 8) = a1;
            M8(a2 + 6) = 0;
            M8(a2 + 1) = M8(a1 + 0x11);
            d5 = (u16)((u32)M8(a1 + 0x10) << 4);
            M16(a2 + 4) = (u16)d5;
            d5 = (u16)(d5 + d5);
            M16(a2 + 4) = (u16)(M16(a2 + 4) + d5);
            M16(a2 + 2) = 0;
        }
    }

    d5 = IDX(M16(CUR_CHANNEL));
    d6 = M32(WORK + 4 + d5);
    if (d6 == 0) {
        V8(HOST_FLAGS_421) |= 0x02;
        return;
    }
    a2 = d6;
    d0 = (u16)(d0 + d0);
    a2 += IDX(M16(a2 + 8 + IDX(d0)));

    a1 = LAYER_LIST;
    d5 = 0;
    d6 = 0;
    d7 = M8(a2 + 2);
    if (d7 & 0x80) {
        V8(HOST_FLAGS_417) |= 0x20;
        return;
    }
    d7 &= 0x7F;
    off = 4;
    for (;;) {
        if (!((key & 0xFF) < M8(a2 + off)) && !((key & 0xFF) > M8(a2 + off + 1))) {
#if OPT_FIX_SND_33RD_LAYER
            if (d6 >= 0x20) {               /* the table holds 32: refuse the 33rd before the store */
                V8(HOST_FLAGS_417) |= 0x40;
                return;
            }
#endif
            M32(a1) = a2 + off;
            M32(a1 + 4) = d5;
            a1 += 8;
            d6 = (u16)(d6 + 1);
            if (d6 >= 0x21) {
                V8(HOST_FLAGS_417) |= 0x40;
                return;
            }
        }
        d5 = (u16)(d5 + 1);
        off = (u16)(off + 0x20);
        if (d7-- == 0) break;
    }
    M16(LAYER_COUNT) = (u16)d6;
    M16(WORK + 0x1828) = (u16)d6;
    if (d6 == 0) {
        V8(HOST_FLAGS_421) |= 0x01;
        return;
    }

    d5 = IDX(M16(CUR_CHANNEL));
    M8(WORK + d5 + 0xC) = M8(WORK + d5 + 0xB);
    M8(WORK + d5 + 0xB) = M8(WORK + d5 + 0xA);
    M8(WORK + d5 + 0xA) = (u8)key;
    M8(WORK + d5 + 0xD) = (u8)vel;
    a3 = M32(WORK + 4 + d5);
    M32(CODE_TONE_BASE) = a3;
    M8(WORK + d5 + 0xE) = M8(a2 + 3);
    d0 = M8(a2) & 0x70;
    M8(WORK + 0x1815) = (u8)d0;
    if (d0 != 0) {
        error_report(0x8A);
        return;
    }
    M16(CODE_COUNTER) = (u16)(M16(CODE_COUNTER) + 1);

    d7 = M16(LAYER_COUNT);
    a3 = LAYER_LIST;
    a2 = M32(a3);
    if (M8(a2 + 0x19) & 0x80) {
        /* layers that need free slots: all are found first, then started */
        u32 j, found = 0;
        a4 = SLOTS;
        d4 = 0;
        d5 = 0;
        for (j = 0; j < 32; j++, d4 += 0x40, a4 += 0x40) {
            if ((M16(a4 + 0x3A) & 0xFFC8) != 0) continue;
            d5 = (u16)(d5 + 1);
            M16(a3 + 4) = (u16)d4;
            a3 += 8;
            if (d5 == (d7 & 0xFFFF)) {
                found = 1;
                break;
            }
        }
        if (!found) {
            error_report(0x92);
            return;
        }
        a3 = LAYER_LIST;
        do {
            d4 = M16(a3 + 4);
            a4 = SLOTS + IDX(d4);
            a5 = CHIP + IDX(d4 >> 1);
            M16(a4 + 0x3A) |= 0xFF08;
            M16(a4 + 0x3C) = 0x1000;
            slot_voice_start(a3, a4, a5);
            V8(a5 + 0x0B) |= 0x1F;
            a3 += 8;
            d7 = (u16)(d7 - 1);
        } while (d7 != 0);

        d7 = M16(LAYER_COUNT);
        a3 = LAYER_LIST;
        do {
            u32 w, p3;
            a2 = M32(a3);
            d4 = M16(a3 + 4);
            d5 = d4 >> 1;
            d0 = M16(a2 + 0x10);
            d1 = M8(a2 + 0x1B);
            p3 = chan_pos_bits(d1, d4);
            d0 |= p3 & 0xFFFF;
            d1 = M8(a2 + 0x1C);
            w = chan_pos_bits(d1, d4);
            d0 |= (w & 0xFFFF) >> 6;
            V16(CHIP + 0x0E + d5) = (u16)d0;
            V8(CHIP + d5) = (u8)((V8(CHIP + d5) & 7) | 0x18);
            a3 += 8;
            d7 = (u16)(d7 - 1);
        } while (d7 != 0);
        V8(CHIP) |= 0x10;
        return;
    }

    /* the other layers: one slot each, the first free one, else a releasing slot of the same note, else the oldest.
     * The search keeps four candidates, the last slot (its record's offset) of each kind, 0xFFFF for none (the
     * original keeps them in the halves of D1 and D2): any slot whose +0x3A has none of bits 0xFFCC (D1 low); of
     * the current player's slots with none of 0xFFC0, any (D2 low), those with none of 0xFFC8 (D2 high) and of
     * those the ones holding this note (D1 high) */
    for (;;) {
        u32 j, use = 0, have = 0;
        u16 cur = M16(CUR_PLAYER), note = M16(CODE_NOTE), off = 0, f;
        u16 any_free = 0xFFFF, same_note = 0xFFFF, mine = 0xFFFF, mine_free = 0xFFFF;
#if OPT_FIX_SND_SLOT_LRU
        u16 best_age = 0;
#endif
        a4 = SLOTS;
        for (j = 0; j < 32; j++, off += 0x40, a4 += 0x40) {
            f = M16(a4 + 0x3A);
            if (f == 0) {
#if OPT_FIX_SND_SLOT_LRU
                /* of the free slots, the one released longest ago (the greatest counter difference; the first on a
                 * tie), so a slot just released keeps its release tail for as long as the others allow. Slots never
                 * used have the oldest time words */
                u16 age = (u16)(M16(CODE_COUNTER) - M16(a4 + 0x3E));
                if (!have || age > best_age) { best_age = age; use = off; have = 1; }
                continue;
#else
                use = off;
                have = 1;
                break;
#endif
            }
            if (!(f & 0xFFCC)) any_free = off;
            if (M16(a4 + 6) != cur) continue;
            if (f & 0xFFC0) continue;
            mine = off;
            if (!(f & 0xFFC8)) {
                if (note == M16(a4 + 2)) same_note = off;
                mine_free = off;
            }
        }
        if (!have) {
            if (!(any_free & 0x8000)) { use = any_free; have = 1; }
            else if (!(same_note & 0x8000)) { use = same_note; have = 1; }
            else if (!(mine_free & 0x8000)) { use = mine_free; have = 1; }
            else if (!(mine & 0x8000)) { use = mine; have = 1; }
        }
        if (!have) {
            /* none of those: the slot with the oldest time word (+0x3E, compared with a bias when it is near the wrap) */
            u32 best, bias = 0, cur, k;
            a4 = SLOTS;
            best = M16(a4 + 0x3E);
            if (best <= 0x1000 || best >= 0xF000) {
                bias = 0x8000;
                best = (u16)(best + bias);
            }
            d2 = 0;
            for (k = 0; k < 32; k++, d2 += 0x40) {
                cur = (u16)(M16(a4 + 0x3E + d2) + bias);
                if (cur < best) continue;
                best = cur;
                if ((M16(a4 + 0x3A + d2) & 0xFFC0) != 0) continue;
                use = d2;
                have = 1;
                break;
            }
            if (!have) {
                error_report(0x99);
                return;
            }
        }
        d4 = use;
        a4 = SLOTS + IDX(d4);
        a5 = CHIP + IDX((d4 & 0xFFFF) >> 1);
        V8(a5 + 0x0B) |= 0x1F;
        M16(a4 + 0x3A) |= 0x08;
        M16(a4 + 0x3C) = 0x1000;
        slot_voice_start(a3, a4, a5);
        V8(a5) = (u8)((V8(a5) & 7) | 0x18);
        a3 += 8;
        d7 = (u16)(d7 - 1);
        if (d7 == 0) break;
    }
    V8(CHIP) |= 0x10;
}

/* 0x2F92, status 0xEn (pitch bend; in: D1 the channel, D2 the low 7 bits, D3 the high 7 bits): the 14-bit value less
 * 0x2000, scaled by the tone's bend range (the tone entry's byte 0 low nibble, picked by the channel record's tone
 * number through the bank's word table): the value shifted down and sums of shifts (nibble 0: 0; 1: /32; 2: /16;
 * 3: /16*1.5; 4: /8; 5: /8*1.25; 6: /8*1.5; 7: /8*1.75; 8: /4; 9: /4*1.25 ... up to 14, 15), stored in the channel
 * record's word +8. (Entry 14 jumps into the middle of the shared code: it adds its D3 as it stands, the high bits
 * shifted up, instead of the value itself.) */
static void midi_pitch_bend(u32 chan, u32 d2, u32 d3)
{
    s32 v, t;
    u32 off, tone, a2, w, r, rec;
    v = (s32)((d2 & 0x7F) | ((d3 & 0x7F) << 7)) - 0x2000;
    t = (s32)(((d3 & 0x7F) << 7) & 0xFFFF);          /* D3w as the original has it at this point (entry 14 uses it) */
    off = (u16)((chan << 5) + M16(CUR_PLAYER));
    tone = M8(WORK + IDX(off));
    a2 = M32(WORK + 4 + IDX(off));
    w = M16(a2 + 8 + IDX((u16)(tone * 2)));
    r = M8(a2 + IDX(w)) & 0xF;
    {
        s32 d4 = 0;
        enum { STORE, L2FFE, L3004, L300A, L3010, L3016, L301A, L301E } go = STORE;
        switch (r) {
        case 0:  v = 0; break;
        case 1:  v >>= 5; break;
        case 2:  v >>= 4; break;
        case 3:  v >>= 4; go = L2FFE; break;
        case 4:  v >>= 3; break;
        case 5:  v >>= 3; go = L3010; break;
        case 6:  v >>= 3; go = L2FFE; break;
        case 7:  v >>= 3; go = L3016; break;
        case 8:  v >>= 2; break;
        case 9:  v >>= 2; go = L300A; break;
        case 10: v >>= 2; go = L3010; break;
        case 11: v >>= 2; go = L3004; break;
        case 12: v >>= 2; go = L2FFE; break;
        case 13: v >>= 1; go = L2FFE; break;
        case 14: d4 = 1; go = L301E; break;
        default: go = L3004; break;
        }
        switch (go) {
        case L2FFE: t = v; d4 = 1; go = L301E; break;
        case L3004: t = v >> 2; go = L301A; break;
        case L300A: t = v; d4 = 3; go = L301E; break;
        case L3010: t = v; d4 = 2; go = L301E; break;
        case L3016: t = v >> 1; go = L301A; break;
        default: break;
        }
        if (go == L301A) { v += t; d4 = 1; go = L301E; }
        if (go == L301E) { t >>= d4; v += t; }
    }
    rec = (u16)(M16(CUR_PLAYER) + (u16)(chan << 5));
    M16(WORK + IDX(rec) + 8) = (u16)v;
}

/* 0x1918, controller 0x20 (in: D1 the channel, D3 the bank number): the channel record's bank (long +4) becomes the
 * area map's address for the bank (0x1774: none: error 0x85); then each tone in its table (the table's size is its
 * first word; the entries are words from 8 on) is walked: a tone whose layers (count in byte +2, 0x20 bytes apart from
 * +4) have any bits in their words +0x10 gets bit 7 set in each layer's byte +0x19 */
static void channel_bank_select(u32 chan, u32 bank)
{
    u32 addr = area_find(bank), a0, d2, d3, a1, d7, d6, d0, rec;
    if (addr == 0xFFFFFFFF) {
        error_report(0x85);
        return;
    }
    rec = (u16)((chan << 5) + M16(CUR_PLAYER));
    M32(WORK + 4 + IDX(rec)) = addr;
    a0 = addr;
    d2 = 0;
    for (;;) {
        d3 = (u16)(8 + d2);
        if (d3 >= M16(a0)) break;
        d6 = M16(a0 + d3);
        a1 = a0 + d6;
        d7 = M8(a1 + 2);
        a1 += 4;
        d0 = 0;
        for (d6 = 0, d3 = d7 + 1; d3 != 0; d3--, d6 = (u16)(d6 + 0x20))
            d0 |= M16(a1 + 0x10 + IDX(d6));
        if ((d0 & 0xFFFF) != 0) {
            for (d6 = 0, d3 = d7 + 1; d3 != 0; d3--, d6 = (u16)(d6 + 0x20))
                M8(a1 + 0x19 + IDX(d6)) |= 0x80;
        }
        d2 = (u16)(d2 + 2);
    }
}

/* the controllers that sets a channel's level (0x2CCE: 0x02 and 0x0B, word +0x14; 0x2CE2: 0x07, word +0x12): the
 * value (7 bits) goes to its word in the channel record, the record's word +0x10 becomes the product of the two >> 7,
 * and each slot of this channel (and player, not +0x34 bit 7, with bit 0 of byte +5 set) gets its level byte
 * (chip register 0x0D): the slot's word +0x36 times that >> 6, plus the player's word +0x48 (the sign bit flipped,
 * as a signed byte), the word limited to 0-0xFF and inverted */
static void midi_level_set(u32 chan, u32 value, u32 which)
{
    u32 d2 = M16(CUR_PLAYER), d0, d3, d4, k, a1, a4 = SLOTS;
    d3 = value & 0x7F;
    d0 = (u16)((chan << 5) + d2);
    M16(WORK + IDX(d0) + which) = (u16)d3;
    d3 = M16(WORK + IDX(d0) + 0x14);
    d4 = M16(WORK + IDX(d0) + 0x12);
    d3 = ((d3 * d4) & 0xFFFF) >> 7;
    M16(WORK + IDX(d0) + 0x10) = (u16)d3;
    d4 = 0;
    for (k = 0; k < 32; k++, d4 += 0x40, a4 += 0x40) {
        s32 s;
        u32 b;
        if (M16(a4 + 6) != d2) continue;
        if (M8(a4 + 2) != (chan & 0xFF)) continue;
        if (M8(a4 + 0x34) & 0x80) continue;
        if (!(M8(a4 + 5) & 0x01)) continue;
        d3 = M16(WORK + IDX(d0) + 0x10);
        d3 = ((d3 * M16(a4 + 0x36)) & 0xFFFF) >> 6;
        M16(WORK + IDX(d0) + 0x1A) = (u16)d3;
        a1 = M32(WORK + IDX(d0) + 0x1C);
        b = (M16(a1 + 0x48) & 0xFF) ^ 0x80;
        s = (s32)(s8)b;
        d3 = (u16)(d3 + s);
        if ((d3 & 0x8000) || d3 >= 0x100) b = (d3 & 0x8000) ? 0xFF : 0x00;
        else b = (~d3) & 0xFF;
        V8(CHIP + (d4 >> 1) + 0x0D) = (u8)b;
    }
}

/* 0x2BD0 (controllers 0x11 and 0x46 with the channel's bits): the pan of an effect-return level byte */
static void midi_return_pan(u32 chan, u32 value)
{
    u32 d3 = pan_distance(value), d0, idx;
    if (M8(MIX_FLAGS) & 0x80) d3 &= 0xE0;
    idx = chan + 0x187E;
    d0 = M8(WORK + IDX(idx)) & 0xE0;
    d3 = (d3 | d0) & 0xFF;
    M8(WORK + IDX(idx)) = (u8)d3;
    V8(CHIP + 0x17 + ((chan << 5) & 0xFFFF)) = (u8)d3;
}

/* 0x2C08 (controller 0x47): the level bits (3) of an effect-return level byte */
static void midi_return_level(u32 chan, u32 value)
{
    u32 d3, d0, idx;
    if ((chan & 0xFF) >= 0x12) return;
    d3 = (u8)((value & 0x70) << 1);
    idx = chan + 0x187E;
    d0 = M8(WORK + IDX(idx)) & 0x1F;
    d3 = (d3 | d0) & 0xFF;
    M8(WORK + IDX(idx)) = (u8)d3;
    V8(CHIP + 0x17 + ((chan << 5) & 0xFFFF)) = (u8)d3;
}

/* 0x2C32 (controller 0x01): for each slot of this channel and player (not +0x34 bit 7) whose tone record's byte +0xE
 * is nonzero, the chip's register 0x13 is the tone's byte +0x15, with only bits 3-4 kept when the value's (doubled)
 * bit 7 is clear */
static void midi_modulation(u32 chan, u32 value)
{
    u32 d2 = M16(CUR_PLAYER), k, a1, d5, d4 = 0, d3 = (u8)((value & 0xFF) * 2) & 0xE0;
    for (k = 0; k < 32; k++, d4 += 0x40) {
        u32 a0 = SLOTS + d4;
        if (M8(a0 + 2) != (chan & 0xFF)) continue;
        if (M8(a0 + 0x34) & 0x80) continue;
        if (M16(a0 + 6) != d2) continue;
        a1 = M32(a0 + 8);
        if (M8(a1 + 0xE) == 0) continue;
        d5 = M8(a1 + 0x15);
        if (!(d3 & 0x80)) d5 &= 0x18;
        V8(CHIP + 0x13 + (d4 >> 1)) = (u8)d5;
    }
}

/* 0x2D72 (controller 0x0A, the channel's pan): the channel record's +1 gets bit 7 set; the pan (as a distance from the
 * centre) goes to its low 5 bits unless bit 6 of that byte says the channel's pan is fixed or the output is mono
 * (then 0), and into the chip's register 0x16 of each slot of the channel. The original compares the slot's player word
 * with the channel record's offset (not the player's) in the two paths that don't reload it: reproduced */
static void midi_pan(u32 chan, u32 value)
{
    u32 d3 = pan_distance(value), d0 = M16(CUR_CHANNEL), d4, k;
    M8(WORK + IDX(d0) + 1) |= 0x80;
    d4 = M8(WORK + IDX(d0) + 1);
    if (d4 & 0x40) {
        if (!(M8(MIX_FLAGS) & 0x80)) return;
        d3 = 0;
    } else if (M8(MIX_FLAGS) & 0x80) {
        d3 = 0;
    } else {
        d3 = (d3 & 0xFF) | 0x80;
        M8(WORK + IDX(d0) + 1) = (u8)d3;
        d3 &= 0x1F;
        d0 = M16(CUR_PLAYER);
    }
#if OPT_FIX_SND_PAN_CONTROLLER
    d0 = M16(CUR_PLAYER);                   /* the mono and override paths compare with the player too */
#endif
    d4 = 0;
    for (k = 0; k < 32; k++, d4 += 0x40) {
        u32 a0 = SLOTS + d4, d5;
        if (M8(a0 + 2) != (chan & 0xFF)) continue;
        if (M16(a0 + 6) != (d0 & 0xFFFF)) continue;
        if (M8(a0 + 0x34) & 0x80) continue;
        d5 = (V8(CHIP + 0x16 + (d4 >> 1)) & 0xE0) | (d3 & 0xFF);
        V8(CHIP + 0x16 + (d4 >> 1)) = (u8)d5;
    }
}

/* 0x2DFA (controller 0x40, the hold pedal): bit 6 of the value set: the channel record's +3 bit 6 is set. Clear: it is
 * cleared and every slot of the channel that is held (+0x3B bit 3 clear: the original tests bit 3 set to skip) and
 * alive gets its envelope's release (0x38C2) and key-off. The original compares the slots' player word with D6, which
 * it also loads each time with the slot's byte +0x34 and the release setup changes: reproduced */
static void midi_hold_pedal(u32 chan, u32 value)
{
    u32 d7 = (u16)((chan << 5) + M16(CUR_PLAYER)), d6 = M16(CUR_PLAYER), k, a4 = SLOTS, a5 = CHIP, o[2];
#if OPT_FIX_SND_HOLD_PEDAL
    u32 player = d6;
#endif
    if (value & 0x40) {
        M8(WORK + IDX(d7) + 3) |= 0x40;
        return;
    }
    M8(WORK + IDX(d7) + 3) &= ~0x40;
    for (k = 0; k < 32; k++, a4 += 0x40, a5 += 0x20) {
        u32 d5;
#if OPT_FIX_SND_HOLD_PEDAL
        /* the player stays in its own variable; the ramp setup's third parameter (D6, passed through) is the slot's +0x34 */
        if (M16(a4 + 6) != (player & 0xFFFF)) continue;
        if (M8(a4 + 2) != (chan & 0xFF)) continue;
        if (M8(a4 + 0x34) & 0x80) continue;
        if (M8(a4 + 0x3B) & 0x08) continue;
        if (M8(a4) & 0x40) slot_level_ramp_setup(a4, 0, M8(a4 + 0x34), o);
#else
        if (M16(a4 + 6) != (d6 & 0xFFFF)) continue;
        if (M8(a4 + 2) != (chan & 0xFF)) continue;
        d6 = (d6 & 0xFFFFFF00u) | M8(a4 + 0x34);
        if (M8(a4 + 0x34) & 0x80) continue;
        if (M8(a4 + 0x3B) & 0x08) continue;
        if (M8(a4) & 0x40) {
            slot_level_ramp_setup(a4, 0, d6, o);
            d6 = o[1];
        }
#endif
        d5 = (V8(a5) & 7) | 0x10;
        V8(a5) = (u8)d5;
    }
}

/* the controllers, by number (0x2ABA with its table at 0x2AC8; in: D1 the channel, D2 the number, D3 the value).
 * Numbers not listed: host bit 0x422.6 */
static void midi_control_change(u32 chan, u32 num, u32 value)
{
    switch (num & 0x7F) {
    case 0x01: midi_modulation(chan, value); break;                 /* 0x2C32 */
    case 0x02:                                                      /* 0x2CCE */
    case 0x0B: midi_level_set(chan, value, 0x14); break;
    case 0x07: midi_level_set(chan, value, 0x12); break;            /* 0x2CE2 */
    case 0x0A: midi_pan(chan, value); break;                        /* 0x2D72 */
    case 0x10: mixer_bank_select(chan, value); break;               /* 0x17B8 */
    case 0x11:                                                      /* 0x2BD0 */
    case 0x46: midi_return_pan(chan, value); break;
    case 0x20: channel_bank_select(chan, value); break;             /* 0x1918 */
    case 0x40: midi_hold_pedal(chan, value); break;                 /* 0x2DFA */
    case 0x47: midi_return_level(chan, value); break;               /* 0x2C08 */
    case 0x50: mixer_regs_load(chan, value); break;                 /* 0x3030 */
    case 0x51:                                                      /* 0x303A: the first of the mixer request's three bytes */
        M8(CODE_MIXER_REQ) = (u8)value;
        mixer_request_set(value, M8(CODE_MIXER_REQ + 1), M8(CODE_MIXER_REQ + 2));
        break;
    case 0x52:                                                      /* 0x3052: the second */
        M8(CODE_MIXER_REQ + 1) = (u8)value;
        mixer_request_set(M8(CODE_MIXER_REQ), value, M8(CODE_MIXER_REQ + 2));
        break;
    case 0x53:                                                      /* 0x306A: the third */
        M8(CODE_MIXER_REQ + 2) = (u8)value;
        mixer_request_set(M8(CODE_MIXER_REQ), M8(CODE_MIXER_REQ + 1), value);
        break;
    case 0x5B: effect_bank_prepare(value); break;                   /* 0x2EAC */
    case 0x7B:                                                      /* 0x2C80: all notes off */
        error_report(0x91);
        slots_stop_all();
        break;
    default: V8(HOST_FLAGS_422) |= 0x40; break;                     /* 0x2BC8 */
    }
}

/* 0x29C2 (in: D0 the index of the queue entry the main loop plays; the loop calls it while MIDI_GET differs from
 * MIDI_PUT): play one MIDI message of the queue at 0x8A00 (command 09 puts them there; 4 bytes each: +0 the status's
 * type (low 3 bits: 0 note off, 1 note on, 2 aftertouch, 3 controller, 4 program, 5 channel pressure, 6 pitch
 * bend, 7 system), +1 the player (bits 5-7) and channel (bits 0-3), +2 and +3 the data bytes). MIDI_GET moves on one.
 * The message is first copied to the MIDI log (0x2A3A) when the start-up left drv_midi_log on (0x1714: the host's
 * option byte 0x4E1 had bit 6 set; the original's call at 0x29DC is nopped otherwise, README "The driver patches itself"). The current player word
 * (0x1800: 0x200 per player) and channel record offset (0x180A) and the channel number (0x1802) are set, then:
 *   0x8n note off (0x37A8)          0x9n note on (0x3086)              0xAn host bit 0x417.2 (nothing else)
 *   0xBn controller (0x2ABA)        0xCn program change (0x1994)       0xDn host bit 0x417.3
 *   0xEn pitch bend (0x2F92)        0xFn host bit 0x417.4
 * (A channel number past 15, which the mask can't give, would report error 0x94.) The original leaves D1 (channel),
 * D3 (value), D4 and A3 as scratch; its caller reads none of them */
void midi_message_play(u32 d0)
{
    u32 msg = MIDI_QUEUE + ((d0 & 0xFF) << 2), d1, d2, d3, player, chan;
    M8(MIDI_GET) = (u8)(M8(MIDI_GET) + 1);
    if (drv_midi_log) midi_msg_log((const u8 *)msg);
    d1 = V8(msg + 1);
    player = (d1 & 0xE0) << 4;
    M16(CUR_PLAYER) = (u16)player;
    chan = d1 & 0xF;
    if (chan >= 0x10) {
        error_report(0x94);
        return;
    }
    M16(CUR_CHANNEL) = (u16)(player + (chan << 5));
    M16(CUR_CHAN_NO) = (u16)chan;
    d2 = V8(msg + 2);
    d3 = V8(msg + 3);
    switch (V8(msg) & 7) {
    case 0: midi_note_off(chan, d2); break;
    case 1: midi_note_on(chan, d2, d3); break;
    case 2: V8(HOST_FLAGS_417) |= 0x04; break;
    case 3: midi_control_change(chan, d2, d3); break;
    case 4: channel_program_set(d2); break;
    case 5: V8(HOST_FLAGS_417) |= 0x08; break;
    case 6: midi_pitch_bend(chan, d2, d3); break;
    default: V8(HOST_FLAGS_417) |= 0x10; break;
    }
}

/* ---- the song players' command dispatcher, 0x4644 ------------------------------------------------------------- */

/* 0x4CC4 (a stop of a running or paused player), 0x4C9C / 0x4CA4 (pause: state 3 or 7), 0x4CE4 / 0x4CEC (resume: state
 * 1 or 5): the player's state byte +2 and flags, its notes released (0x4F6E, and freed for the stop), the result byte
 * +3 cleared and the status published (0x4FC0) */
static void player_stop_now(u32 rec)
{
    V8(rec) = 0;
    player_notes_release(rec, 1);
    V8(rec + 2) = 0;
    V8(rec + 3) = 0;
    player_status0_set(rec);
}

static void player_pause_state(u32 rec, u32 state)
{
    V8(rec + 2) = (u8)state;
    V8(rec) |= 0x40;
    player_notes_release(rec, 0);
    V8(rec + 3) = 0;
    player_status0_set(rec);
}

static void player_resume_state(u32 rec, u32 state)
{
    V8(rec + 2) = (u8)state;
    V8(rec) &= ~0x40;
    V8(rec + 3) = 0;
    player_status0_set(rec);
}

/* 0x4B2E (start a song on a stopped player; also 0x4B14, which first stops a running one: flags cleared, notes released
 * and freed, +0x20 cleared; in: D0 the player (bits 0-2), D1 the song's number (low 5 bits, +4), D2 bit 0 (+5), A0 the
 * song's header): the record gets them and the header (long +0x10), state 1 (5 when flag bit 4 is set), result 0, the
 * status published and the host's two pointers (+0x3C: the player's 0x780 + 2n word, +0x38 the counter word at 0x7B0 + 2n,
 * cleared). The header's tempo word (0x18-0x3C0, else result 0x80) goes to +6. The sequence stream is set up (0x51FE
 * mode 2: the start values; a result other than 0 goes to the result byte; its tempo (second long, 0x30D40-0x16E360, else
 * result 0x83) and length become +8, +0xC, the counters +0x1C, the step +0x14 and +0x30 (0x7D000 / (tempo / the word +6)),
 * tempo-change mode +0x21 and ratio +0x36 cleared) and the first event read (mode 1: result 1: 0x82; 0: the event's
 * status byte +0x2D, data +0x2E/+0x2F, delay +0x18, length +0x28, flags +0x00 = running). Any failure puts its
 * result in +3 and publishes it (0x4FDE) */
static void player_start(u32 rec, u32 d0, u32 d1, u32 d2, u32 a0)
{
    u32 a1, d4, o[5], r, t;
    d0 &= 7;
    d1 &= 0x1F;
    d2 &= 1;
    V8(rec + 1) = (u8)d0;
    V8(rec + 4) = (u8)d1;
    V8(rec + 5) = (u8)d2;
    V32(rec + 0x10) = a0;
    V8(rec + 2) = 1;
    if (V8(rec) & 0x10) V8(rec + 2) = 5;
    V8(rec + 3) = 0;
    player_status0_set(rec);
    a1 = SEQ_PLAYER_STAT + (d0 << 1);
    V32(rec + 0x3C) = a1 + 0x80;
    V32(rec + 0x38) = a1 + 0xB0;
    V16(a1 + 0xB0) = 0;
    d0 = M16(a0);
    if (d0 < 0x18 || d0 >= 0x3C1) {
        V8(rec + 3) = 0x80;
        goto fail;
    }
    V16(rec + 6) = (u16)d0;
    V8(rec + 0x20) = 0;
    seq_step(2, V8(rec + 1), d2, 0, 0, V32(rec + 0x10), o);
    if ((o[0] & 0xFF) != 0) {
        V8(rec + 3) = (u8)o[0];
        goto fail;
    }
    if (o[2] < 0x30D40 || o[2] >= 0x16E361) {
        V8(rec + 3) = 0x83;
        goto fail;
    }
    V32(rec + 0x0C) = o[1];
    V32(rec + 8) = o[2];
    V32(rec + 0x1C) = o[1] << 8;
    t = divu16(o[2], V16(rec + 6));
    t = divu16(0x7D000, t) & 0xFFFF;
    V32(rec + 0x14) = t;
    V32(rec + 0x30) = t;
    V8(rec + 0x21) = 0;
    V16(rec + 0x36) = 0;
    seq_step(1, V8(rec + 1), 0, 0, 0, V32(rec + 0x10), o);
    r = o[0] & 0xFF;
    if (r == 1) {
        V8(rec + 3) = 0x82;
        goto fail;
    }
    if (r != 0) {
        V8(rec + 3) = (u8)r;
        goto fail;
    }
    V8(rec + 0x2D) = (u8)(o[3] & 0xF0);
    d4 = o[4];
    V8(rec + 0x2F) = (u8)d4;
    V8(rec + 0x2E) = (u8)(d4 >> 16);
    V32(rec + 0x18) = o[1] << 8;
    V32(rec + 0x28) = o[2] << 8;
    V8(rec + 0x2D) |= (u8)(((o[0] & 0xFFFF) >> 8) & 0xF);
    V8(rec) = (u8)((V8(rec) & 0x10) | 0x80);
    return;
fail:
    player_result_post(rec);
}

/* 0x4644 (in: D0 the player 0-7, D1/D2/A0 the start parameters as above, D7 the command: 0 start, 8 stop, 0x10 pause,
 * 0x18 resume; A4, A5, A6 are set to the players' bases by 0x4F5A and A6 moved to the player's record, 96 bytes each):
 * the handler comes from a table of 32 jumps at 0x4672 by the command plus the player's state byte +2 (0 stopped, 1 running,
 * 3 or 7 paused, 5 ...: an odd state is a running one):
 *   start (0 + state):    0x4B2E for even states (start), 0x4B14 for odd ones (stop it first, then start)
 *   stop (8 + state):     odd states 0x4CC4 (stop), the others nothing
 *   pause (0x10 + state): state 1: 0x4C9C (state 3), state 5: 0x4CA4 (state 7), the others nothing
 *   resume (0x18 + state): state 3: 0x4CE4 (state 1), state 7: 0x4CEC (state 5), the others nothing
 * The table's other entries (states past 7) read past it: not reproduced (an index of 32 or more does nothing) */
void player_command(u32 d0, u32 d1, u32 d2, u32 a0, u32 d7)
{
    u32 rec = PLAYERS + 3 * IDX((u16)(d0 << 5)), idx;
    idx = ((d7 & 0xFFFFFF00u) | ((d7 + V8(rec + 2)) & 0xFF)) & 0xFFFF;
    switch (idx) {
    case 0: case 2: case 4: case 6:
        player_start(rec, d0, d1, d2, a0);
        break;
    case 1: case 3: case 5: case 7:
        V8(rec) = 0;
        player_notes_release(rec, 1);
        V8(rec + 0x20) = 0;
        player_start(rec, d0, d1, d2, a0);
        break;
    case 9: case 11: case 13: case 15:
        player_stop_now(rec);
        break;
    case 17: player_pause_state(rec, 3); break;
    case 21: player_pause_state(rec, 7); break;
    case 27: player_resume_state(rec, 1); break;
    case 31: player_resume_state(rec, 5); break;
    default: break;
    }
}

/* ---- the timer interrupt's music routine, 0x4852 ----------------------------------------------------------- */

/* 0x4852 (run from the interrupt at 0x16E0, about 501 times a second; no inputs, the original sets A4, A5, A6 to the song
 * players' bases with 0x4F5A): when the host's mixer block (0x484) has bit 7 set, its update runs (0x5696); when the level-report
 * record's byte +2 (0x9802) has bit 7 set, the level meters are averaged (0x50C8); the PCM streams' levels are polled
 * (0x514A); the 32 pending-note records (0x9C00, 12 bytes each) are ticked (0x4D04); the 8 song players (0x9900, 96 bytes
 * each) are ticked (0x48D6) */
void music_tick(void)
{
    u32 k;
    if (V8(HOST_MIXER_REQ + 4) & 0x80) mixer_block_update();
    if (M8(LEVEL_REC + 2) & 0x80) level_meter_update(LEVEL_REC);
    stream_levels_report(LEVEL_REC);
    for (k = 0; k < 32; k++) pending_event_tick(NOTES + k * 12);
    for (k = 0; k < 8; k++) player_tick(PLAYER(k));
}
