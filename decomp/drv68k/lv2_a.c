/* The sound driver's routines of level 2, batch lv2_a (decomp/drv68k/README.md; brief: Work/sound_driver/BRIEF_DRV.md):
 * routines that call the ones in cmd.c, lv0_*.c and lv1_*.c. Each routine names the original's address; the
 * original's register interface (tools/drv68k/reginfo.py) is noted where it differs from C's. Names are our own. */
#include "drv.h"

/* host and player areas sit at sound RAM addresses under 0x1000: GCC takes them for null-pointer use */
#pragma GCC diagnostic ignored "-Warray-bounds"
#pragma GCC diagnostic ignored "-Wnull-dereference"

/* work-area and tone-data layout used here (to move into drv.h later) */
#define MONO_FLAG_L2    (WORK + 0x1831) /* u8, bit 7: mono output (the pan bits are forced to centre); the host's byte
                                         * 0x483 copied here by 0x1212 */
#define CUR_CHANNEL     (WORK + 0x180A) /* u16: the current song player's channel record offset (0x20 per channel) */
#define CUR_PLAYER_L2   (WORK + 0x1800) /* u16: the current song player's offset (0x200 per player) */
#define TONE_TABLE      (DATA(drv_note_cells) + 4) /* u32: the tone data's table (sound RAM; 0x37A4) */
#define NOTES_L2        0x9C00          /* 32 records of 12 bytes: the notes the song players have sounding */
#define SEQ_NOTE_LOW    DATA(drv_note_cells)    /* (0x37A0) two data bytes the driver keeps inside its code range:
                                         * slot +2 (word) and +1 (low byte of the word at 0x37A2) of a slot being started */
#define SLOT_LOAD_6250  DATA(drv_note_counter)  /* u16 inside the code range (0x6250): copied to word +0x3E of a slot
                                         * being started */

extern void chip_slots_keep_high_bits(void);                          /* 0x1248 (lv0_b.c) */
extern void slot_levels_load(void);                                   /* 0x1222 (lv1_b.c) */
extern void area_activate(u32 area);                                  /* 0x186A (lv1_a.c) */
extern void areas_reset(void);                                        /* 0x391A (lv0_c.c) */
extern void player_tempo_apply(u32 player, u32 t);                    /* 0x4D72 (lv1_a.c) */
extern void mixer_regs_load(u32 d0, u32 d1);                          /* 0x46B2 (lv1_b.c) */
extern u32 player_tempo_set(u32 d0, u32 d2);                          /* 0x4DD6 (lv1_c.c) */
extern void stream_pair_stop(u32 d7);                                 /* 0x23A4 (lv1_b.c) */
extern u32 slot_pitch_set(u32 d5, u32 a2, u32 a4, u32 a5);            /* 0x360C (lv0_a.c) */
extern void slot_env_load(u32 tone, u32 slot);                        /* 0x3684 (lv0_b.c) */
extern u32 slot_mod_load(u32 a2, u32 a4, u32 d5);                     /* 0x370A (lv1_b.c) */
extern void error_report(u32 code);                                   /* 0x4FFC (lv0_c.c) */
extern void player_notes_release(u32 rec, u32 free_it);               /* 0x4F6E (lv1_a.c) */
extern u32 player_status0_set(u32 rec);                               /* 0x4FC0 (lv0_a.c) */
extern u32 pending_event_add(u32 table, u32 d0, u32 d1, u32 d2, u32 d4, u32 a6);   /* 0x5014 (lv0_a.c) */
extern void midi_enqueue_event(u32 d0, u32 d1, u32 d2, u32 rec, u32 *out);         /* 0x505A (lv0_b.c) */
extern void seq_step(u32 mode, u32 stream, u32 d2, u32 d4, u32 d5, u32 a0, u32 *out);   /* 0x51FE (lv0_b.c) */

/* 0x1212 (in: D0 the host's output-mode byte, bit 7 set: mono; the main loop calls it when the host's byte 0x483
 * differs from the copy at +0x1831; the original leaves D4-D7 as scratch): keeps the byte as the mono flag. Stereo:
 * every slot's chip level/pan byte is loaded again from its record (0x1222); in both modes the pan bits of the
 * chip's reg 0x16 (and 0x17) are then dropped (0x1248), so mono output ends with the sounding slots centred */
void output_mode_apply(u32 d0)
{
    M8(MONO_FLAG_L2) = (u8)d0;
    if (!(d0 & 0x80)) slot_levels_load();
    chip_slots_keep_high_bits();
}

/* 0x1858, command 08 (in: A0 the parameters: byte 0 the area number; the original ends with flags set from D0): make
 * another area's map the current one (0x186A), then set up the song players and their channel records again
 * (0x391A) */
void cmd_area_select(const u8 *p)
{
    area_activate(p[0]);
    areas_reset();
}

/* 0x1DF4, command 07 (in: A0 the parameters: byte 0 the song player, byte 1 unused, bytes 2-3 the tempo relative to
 * the song's own, 0x1000 doubles it): 0x4D72 */
void cmd_song_tempo(const u8 *p)
{
    player_tempo_apply(p[0], ((u32)p[2] << 8) | p[3]);
}

/* 0x2010, command 12 (in: A0 the parameters: byte 0 the group, byte 1 the preset): the chip's mixer registers of a
 * group loaded from a preset (0x46B2) */
void cmd_12(const u8 *p)
{
    mixer_regs_load(p[0], p[1]);
}

/* 0x202C, command 15 (in: A0 the parameters: byte 0 the song player, byte 1 unused, bytes 2-3 the tempo ratio): the
 * tempo like command 07 but also kept in the player's record (0x4DD6) */
void cmd_15(const u8 *p)
{
    player_tempo_set(p[0], ((u32)p[2] << 8) | p[3]);
}

/* 0x239C, command 86 (in: A0 the parameters: byte 0 the stream, low 3 bits): stop a PCM stream's two slots
 * (0x23A4; its table offset is two per stream) */
void cmd_stream_stop(const u8 *p)
{
    stream_pair_stop((p[0] & 7) * 2);
}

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

/* a word register used as an index: sign-extended */
#define IDX(w)  ((u32)(s32)(s16)(u16)(w))

/* 0x33C4 (in: A3 the cell holding the tone record's address, A4 the slot record, A5 the slot's chip registers; the
 * original leaves D0-D3, D5, D6 as scratch and A0-A2 changed, nobody reads them): start a note on a slot: load its
 * chip registers from the tone record (the record's address goes to +8 of the slot record), work out the pan/level
 * byte (+0x16: the tone's, the current channel's, forced to centre in mono), the velocity-scaled level (+0xD) and,
 * unless the tone has no velocity or level shaping, its envelope (0x3684) and modulation (0x370A) and the pitch
 * (0x360C). A level that comes out of range reports error 0x88 (0x4FFC) and stops there. Bit 7 of chip reg 0x12 is
 * cleared at the end */
void slot_voice_start(u32 a3, u32 a4, u32 a5)
{
    u32 a1, a2, d1, d5, i;
    u32 d6, e, shift, carry, mode;
    u16 w, v;
    u8 b, x;

    M16(a4 + 0x3E) = M16(SLOT_LOAD_6250);
    V8(a5) = (u8)((V8(a5) & 7) | 0x10);
    M16(a4 + 6) = M16(CUR_PLAYER_L2);
    M16(a4 + 2) = M16(SEQ_NOTE_LOW);
    M8(a4 + 1) = M8(SEQ_NOTE_LOW + 3);

    a2 = M32(a3);
    d6 = M16(a2 + 0x10);
    M32(a4 + 8) = a2;
    V32(a5) = M32(TONE_TABLE) + M32(a2 + 2);
    V16(a5 + 0xE) = (u16)d6;
    V32(a5 + 4) = M32(a2 + 6);
    V32(a5 + 8) = M32(a2 + 0xA);
    b = M8(a2 + 0xE);
    w = M16(a2 + 0x14);
    V8(a5 + 0xC) = b;
    if (b & 0x80) w &= 0xFF18;
    V16(a5 + 0x12) = w;
    V16(a5 + 0x14) = M16(a2 + 0x16);

    /* the pan/level byte */
    x = M8(a2 + 0x18);
    if (M8(MONO_FLAG_L2) & 0x80) {
        x &= 0xE0;
    } else {
        b = M8(WORK + 1 + IDX(M16(CUR_CHANNEL)));
        if (b & 0xC0) x = (u8)((x & 0xE0) | (b & 0x1F));
    }
    if (x != V8(a5 + 0x16)) V8(a5 + 0x16) = x;
    M8(a4 + 4) = x;

    if (!(M8(a2 + 2) & 0x20) && !(M8(a2 + 0x17) & 7) && !(M8(a2 + 0x18) & 0xE0)) {
        /* nothing shapes the level: the tone's own level byte */
        x = M8(a2 + 0xF);
        M8(a4 + 5) &= 0xFE;
    } else {
        /* the level by the velocity (the slot's +1) through the tone's curve table: segments of 4 bytes, the
         * segment found by the velocity; the segment's mode picks how the velocity is turned into a level */
        M8(a4 + 5) |= 1;
        d6 = M8(a4 + 1);
        a1 = M32(TONE_TABLE);
        a1 += IDX(M16(a1 + 2));
        a1 += (u32)M8(a2 + 0x1D) * 10;
        d1 = 0;
        e = 0;
        b = M8(a1++);                                   /* the first segment's mode byte */
        for (i = 0; i < 3; i++) {
            if (d6 <= M8(a1)) break;
            d1 = M8(a1++);
            e = M8(a1++);
            b = M8(a1++);
        }
        x = (u8)(d6 - d1);
        mode = b & 7;
        carry = (b >> 3) & 1;
        shift = b >> 4;
        switch (mode) {
        case 0: case 4: x = (u8)e; break;
        case 2: x = (u8)(x + e); break;
        case 6: x = (u8)(e - x); break;
        case 1:
            if (!carry) {
                x = (u8)((u8)(x << shift) + e);
            } else {
                w = (u16)((u16)((u32)(x & 0x7F) * 12 << shift) >> 3);
                x = (u8)(w + e);
            }
            break;
        case 3: x = (u8)((u8)(x >> shift) + e); break;
        case 5: x = (u8)(e - (u8)(x >> shift)); break;
        default: /* 7 */
            if (!carry) {
                x = (u8)(x << shift);
            } else {
                w = (u16)((u16)((u32)(x & 0x7F) * 12 << shift) >> 3);
                x = (u8)w;
            }
            x = (u8)(e - x);
            break;
        }
        if (x & 0x80) x = (x & 0x40) ? 0 : 0x7F;        /* clamp: a negative result */
        v = x & 0x7F;
        if (v == 0) v = 1;

        d1 = M16(CUR_CHANNEL);
        d5 = (u8)~M8(a2 + 0xF);
        b = M8(WORK + 0xE + IDX(d1));
        if (b != 0) {
            d5 = (u16)(d5 + (u32)(s32)(s8)b);
            if ((d5 & 0x8000) || d5 >= 0x100) {
                error_report(0x88);
                return;
            }
        }
        w = (u16)((u32)v * d5 >> 8);
        M16(a4 + 0x36) = w;
        w = (u16)((u16)((u32)w * M16(WORK + 0x10 + IDX(d1))) >> 6);
        M16(WORK + 0x1A + IDX(d1)) = w;
        a1 = M32(WORK + 0x1C + IDX(d1));
        d5 = (u16)(M16(a1 + 0x48) ^ 0x80);
        if (d5 == 0) {
            x = (u8)w;
        } else {
            w = (u16)(w + (u32)(s32)(s8)d5);
            if ((w & 0x8000) || w >= 0x100) x = (w & 0x8000) ? 0 : 0xFF;
            else x = (u8)w;
        }
        x = (u8)~x;
    }
    if (x != V8(a5 + 0xD)) V8(a5 + 0xD) = x;

    M8(a4) &= 0xDF;
    if (M8(a2 + 2) & 0x40) slot_env_load(a2, a4);
    d5 = 0;
    M8(a4) &= 0xBF;
    if (M8(a2 + 2) & 0x80) d5 = slot_mod_load(a2, a4, d5);
    d1 = (u16)(((u32)M8(a4 + 2) << 5) | M16(a4 + 6));
    d5 = (d5 & 0xFFFF0000u) | (u16)(d5 + M16(WORK + 8 + IDX(d1)));
    M16(a4 + 0x38) = (u16)d5;
    slot_pitch_set(d5, a2, a4, a5);
    V8(a5 + 0x12) &= 0x7F;
}

/* 0x48D6 (in: A6 a song player's record; A5 = NOTES_L2 as the song players' code keeps it; the original leaves
 * D0-D7 and A0 changed, nobody reads them): one timer tick of a song player (the main tick, 0x4852, calls it for
 * the 8 players). A record's byte +0: bit 7 running, bit 6 held (nothing happens unless 7 set and 6 clear), bit 0
 * the end of the sequence has been read, bit 4 as in the MIDI event queue. Fields: +1 the player/stream number,
 * +2 and +3 the status and result bytes the host reads (0x4FC0), +6 the song's tempo word (0x18-0x3C0), +8 the
 * start tempo, +0xC the last start values' first, +0x14 the step the counters run down by each tick, +0x18 the
 * delay left to the next event, +0x1C the time left to the next start-value pair (a pair of the stream's table:
 * tempo and length), +0x20 the number of notes sounding, +0x21 the tempo-change mode (0 none, bit 7 set: the
 * ratio word +0x36 applies), +0x28 the event's own delay, +0x2C..+0x2F the next event's bytes (the status byte, 2
 * data bytes, the flag), +0x30 the unscaled step, +0x34 a counter 0-0x31 that bumps the word at the pointer +0x38
 * once in 0x32 ticks, +0x4A set to 0x8000: stop the player (0x4ACA). The sequence's next event comes from
 * seq_step (0x51FE): mode 3 for the next start values when +0x1C runs out, mode 0 for each event. Errors the
 * sequence reports (or a tempo outside 0x30D40-0x16E360) are put in +3 and the player stops, its notes released.
 * Interrupts end up off when a note was queued (0x5014 leaves them so) */
void player_tick(u32 rec)
{
    if (!(M8(rec) & 0x80)) return;
    if (M8(rec) & 0x40) return;
    player_tick_running(rec);
}

/* 0x48E2 on: player_tick for a running player that isn't held. Out of line (drv.h): the checks above are inlined
 * into the main tick's loop (lv3.c music_tick), so the 8 players' calls cost a frame (the registers this saves) only
 * for the players that run, as the original's two tests at 0x48D6 cost it nothing more. Flattened (every routine it
 * calls inlined: the sequence reader 0x51FE, the queueing 0x505A, 0x5014, ...): their arguments and results then stay
 * in registers, as the original's do, instead of costing each event a call, a frame and the out[] arrays. The busiest
 * ticks (a few players' events at once) are the ones that run past timer B's period and slow the song: README
 * "Timer B" */
__attribute__((flatten)) void player_tick_running(u32 rec)
{
    u32 o[5], d0, d1, d2, d3, d4, t, old;

    if (M16(rec + 0x4A) == 0x8000) goto stop;

    d0 = M32(rec + 0x14);
    old = M32(rec + 0x1C);
    M32(rec + 0x1C) = old - d0;
    if (old < d0) {
        /* the time to the next start values has run out */
        seq_step(3, M8(rec + 1), 0, 0, 0, 0, o);
        d0 = o[0]; d1 = o[1]; d2 = o[2];
        t = d0 & 0xFF;
        if (t != 0 && t != 2) {
            if (t < 2) goto after_values;
            M8(rec + 3) = (u8)t;
            goto release;
        }
        if (d2 < 0x30D40 || d2 >= 0x16E361) {
            M8(rec + 3) = 0x83;
            goto release;
        }
        M32(rec + 0xC) = d1;
        M32(rec + 0x1C) = d1 << 8;
        t = M8(rec + 0x21);
        if (t == 0) {
            M32(rec + 8) = d2;
            d2 = divu16(d2, M16(rec + 6));
            d0 = divu16(0x7D000, d2) & 0xFFFF;
            M32(rec + 0x14) = d0;
            M32(rec + 0x30) = d0;
        } else if (t & 0x80) {
            d2 = divu16(d2, M16(rec + 6));
            d0 = divu16(0x7D000, d2) & 0xFFFF;
            M32(rec + 0x30) = d0;
            d2 = (d2 & 0xFFFF0000u) | M16(rec + 0x36);
            if (d2 & 0x8000) {
                d2 = (u16)((u16)(0 - d2) + 0x1000);
                d3 = (M32(rec + 0x30) & 0xFFFF) * 0x1000;
                M32(rec + 0x14) = divu16(d3, d2) & 0xFFFF;
            } else {
                d2 = (u16)(d2 + 0x1000);
                d3 = (u32)(u16)M32(rec + 0x30) * (u16)d2;       /* d2 below 0x10000: mulu */
                M32(rec + 0x14) = d3 >> 12;
            }
        }
    }
after_values:
    /* the counter that bumps the host's word every 0x32 ticks */
    old = M8(rec + 0x34);
    M8(rec + 0x34) = (u8)(old - 1);
    if (old == 0) {
        M8(rec + 0x34) = 0x31;
        t = M32(rec + 0x38);
        V16(t) = (u16)(V16(t) + 1);
    }
    if (M8(rec) & 1) return;                            /* the sequence has ended: only the notes finish */

    d0 = M32(rec + 0x14);
    old = M32(rec + 0x18);
    M32(rec + 0x18) = old - d0;
    if (old > d0) return;                               /* not yet: the delay hasn't run out */

    /* the next event is due: send the one prepared at +0x2C..+0x2F, then read the following one */
    for (;;) {
        u32 o2[2];
        midi_enqueue_event(M8(rec + 0x2D), M8(rec + 0x2E), M8(rec + 0x2F), rec, o2);
        if ((o2[0] & 0xFF) == 0x90) {
            d4 = M32(rec + 0x28) + M32(rec + 0x18);
            pending_event_add(NOTES_L2, M8(rec + 0x2D), M8(rec + 0x2E), o2[1], d4, rec);
            M8(rec + 0x20) = (u8)(M8(rec + 0x20) + 1);
        }
        seq_step(0, M8(rec + 1), 0, 0, 0, 0, o);
        d0 = o[0]; d1 = o[1]; d2 = o[2]; d3 = o[3]; d4 = o[4];
        t = d0 & 0xFF;
        if (t == 1) {
            M8(rec) |= 1;
            if (M8(rec + 0x20) == 0) goto stopped;
            return;
        }
        if (t != 0) {
            M8(rec + 3) = (u8)t;
            goto release;
        }
        M8(rec + 0x2D) = (u8)(d3 & 0xF0);
        M8(rec + 0x2F) = (u8)d4;
        M8(rec + 0x2E) = (u8)(d4 >> 16);
        t = (d0 & 0xFFFF) >> 8;
        M8(rec + 0x2D) |= (u8)(t & 0xF);
        M8(rec + 0x2C) = (u8)((t >> 4) & 1);
        M32(rec + 0x28) = d2 << 8;
        d1 <<= 8;
        old = M32(rec + 0x18) + d1;
        M32(rec + 0x18) = old;
        if (old != 0 && !(old & 0x80000000u)) return;   /* positive: the next event waits */
    }

release:
    player_notes_release(rec, 1);
    M8(rec + 2) = 0;
    M8(rec) = 0;
    player_status0_set(rec);
    M16(rec + 0x4A) = 0;
    return;

stop:
    M16(rec + 0x40) = 0;
    M16(rec + 0x42) = 0;
    M16(rec + 0x44) = 0;
    M16(rec + 0x46) = 0;
    M16(rec + 0x48) = 0;
stopped:
    M8(rec + 3) = 0;
    M8(rec + 2) = 0;
    M8(rec) = 0;
    player_status0_set(rec);
    M16(rec + 0x4A) = 0;
}
