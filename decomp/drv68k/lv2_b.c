/* The sound driver's routines of level 2, batch lv2_b (decomp/drv68k/README.md; brief: Work/sound_driver/BRIEF_DRV.md):
 * routines that call the ones in cmd.c, lv0_a.c, lv0_b.c, lv0_c.c, lv1_a.c, lv1_b.c and lv1_c.c. Each routine names
 * the original's address; the original's register interface (tools/drv68k/reginfo.py) is noted where it differs from
 * C's. Names are our own. */
#include "drv.h"

/* host and player areas sit at sound RAM addresses under 0x1000: GCC takes them for null-pointer use */
#pragma GCC diagnostic ignored "-Warray-bounds"
#pragma GCC diagnostic ignored "-Wnull-dereference"

/* work-area and host layout used here (to move into drv.h later) */
#define SLOTS           (WORK + 0x1000) /* 32 slot records of 0x40 bytes; slot n's chip registers are at CHIP + n * 0x20 */
#define CMD_LOG         0x0800          /* the host's log of the commands the driver has taken: 128 entries of 16 bytes */
#define CMD_LOG_POS     (WORK + 0x183A) /* u16: the next log entry's offset (a multiple of 16, ring of 0x800) */
#define CMD_LOG_EXTRA   (WORK + 0x1838) /* u16: a word the driver adds to the entry, cleared after (the entry's last word) */
#define CMD_LOG_POS_OUT 0x041A          /* the host's copy of CMD_LOG_POS */
#define LEVEL_FADE_ID   (WORK + 0x1800) /* u16: the channel word a "level ramp start" asks for (the slot's +6 must equal it) */
#define HOST_MIXER_REQ  0x0480          /* the host's mixer block (+4 flag bits 6-7, +8.. a request of 7 bytes) */

/* routines in the earlier files */
extern u32 slot_pitch_mod(u32 a4, u32 d5);                         /* 0x1540 */
extern u32 slot_pitch_env(u32 a4, u32 d5);                         /* 0x15E6 */
extern u32 slot_pitch_set(u32 d5, u32 a2, u32 a4, u32 a5);         /* 0x360C */
extern void player_notes_release(u32 rec, u32 free_it);            /* 0x4F6E */
extern u32 player_status0_set(u32 rec);                            /* 0x4FC0 */
extern void effect_bank_prepare(u32 bank);                         /* 0x2EAC */
extern u32 player_byte21_set(u32 d0, u32 d1);                      /* 0x4DBE */
extern void mixer_block_update(void);                              /* 0x5696 */
extern void slot_level_ramp_setup(u32 a4, u32 d5, u32 d6, u32 *out);   /* 0x38C2 */
extern void hw_check_ram_7(void);                                  /* 0x243A */
extern void drv_243e(void);                                        /* 0x243E */
extern void hw_check_midi(void);                                   /* 0x24A8 */
extern void chip_test_tone(u32 d2);                                /* 0x2518 */
extern void chip_test_tone_ff(void);                               /* 0x250E */
extern void drv_2514(void);                                        /* 0x2514 */
extern u32 flags_from_word(u32 d0);                                /* 0x4668 */

/* the command handlers (the dispatcher's table). Those already in C are declared by their names; the ones not yet in
 * C (other batches) are weak, named after the README's table, so this file links before they exist: calling one
 * that isn't there is a jump to 0, which only the dispatcher's test avoids */
extern void cmd_song_volume(const u8 *p);                          /* 0x1CF8, command 05 */
extern u32 cmd_midi_direct(const u8 *msg);                         /* 0x1E02, command 09 */
extern void cmd_level_watch_on(void);                              /* 0x1E28, command 0A */
extern void cmd_level_watch_off(void);                             /* 0x1E36, command 0B */
extern void cmd_song_pan(const u8 *p);                             /* 0x1E44, command 0E */
extern void cmd_13(void);                                          /* 0x201A, command 13 */
extern void cmd_cd_level(const u8 *p);                             /* 0x203A, command 80 (and 90) */
extern void cmd_cd_pan(const u8 *p);                               /* 0x207E, command 81 */
extern void cmd_master_volume(const u8 *p);                        /* 0x20C2, command 82 */
extern void cmd_84(void);                                          /* 0x20DA, command 84 */
extern void cmd_stream_start(const u8 *p);                         /* 0x20DC, command 85 */
extern void cmd_mixer_select(const u8 *p);                         /* 0x1758, command 87 */
extern void cmd_mixer_set(const u8 *p);                            /* 0x23E2, command 88 */
extern void cmd_stream_params(const u8 *p);                        /* 0x22E6, command 8A */
extern void cmd_8b_stream_flags(const u8 *p);                      /* 0x2584, command 8B */
extern void cmd_8c(const u8 *p);                                   /* 0x25FA, command 8C */
extern void cmd_song_start(const u8 *p) __attribute__((weak));     /* 0x1B86, command 01 */
extern void cmd_song_stop(const u8 *p) __attribute__((weak));      /* 0x1C42, command 02 */
extern void cmd_song_pause(const u8 *p) __attribute__((weak));     /* 0x1C90, command 03 */
extern void cmd_song_resume(const u8 *p) __attribute__((weak));    /* 0x1CC0, command 04 */
extern void cmd_06(const u8 *p) __attribute__((weak));             /* 0x1DE4, command 06 */
extern void cmd_song_tempo(const u8 *p) __attribute__((weak));     /* 0x1DF4, command 07 */
extern void cmd_area_select(const u8 *p) __attribute__((weak));    /* 0x1858, command 08 */
extern void cmd_10(const u8 *p) __attribute__((weak));             /* 0x1ECC, command 10 */
extern void cmd_11(const u8 *p) __attribute__((weak));             /* 0x2004, command 11 */
extern void cmd_12(const u8 *p) __attribute__((weak));             /* 0x2010, command 12 */
extern void cmd_15(const u8 *p) __attribute__((weak));             /* 0x202C, command 15 */
extern void cmd_stream_stop(const u8 *p) __attribute__((weak));    /* 0x239C, command 86 */

void cmd_14(const u8 *p);
void cmd_effect_bank(const u8 *p);
void cmd_hw_check(const u8 *p);

/* 0x14CE (no inputs; the original leaves D0, D1, D2, D5, D6, D7 as scratch, the one caller reads none): the slots'
 * pitch, run each tick. For each of the 32 slot records whose byte +0x34 has bit 7 clear and whose long +8 (the tone
 * record) is nonzero: the note is a word of the work area, read at WORK + 8 + the signed word (byte +2 * 32 | word
 * +6); the pitch modulation (0x1540) runs when bit 5 of the slot's byte +0 is set, then the pitch envelope (0x15E6)
 * when bit 6 is. When the result's low word differs from the slot's last pitch (+0x38), it is stored there and the
 * pitch goes to the chip (0x360C) */
void slots_pitch_tick(void)
{
    u32 k;
    for (k = 0; k < 32; k++) {
        u32 a4 = SLOTS + k * 0x40, a5 = CHIP + k * 0x20, a2, d5;
        if (M8(a4 + 0x34) & 0x80) continue;
        d5 = (((u32)M8(a4 + 2) << 5) & 0xFFFF) | M16(a4 + 6);
        d5 = M16(WORK + 8 + (u32)(s32)(s16)d5);
        a2 = M32(a4 + 8);
        if (a2 == 0) continue;
        if (M8(a4) & 0x20) d5 = slot_pitch_mod(a4, d5);
        if (M8(a4) & 0x40) d5 = slot_pitch_env(a4, d5);
        if ((u16)d5 == M16(a4 + 0x38)) continue;
        M16(a4 + 0x38) = (u16)d5;
        slot_pitch_set(d5, a2, a4, a5);
    }
}

/* 0x1A30 (the host's command dispatcher; in: A0 a command block of 16 bytes at 0x700 + n * 16, D0 its code byte; the
 * original reads the code from D0, which the main loop loads from the block): first the block is copied into the
 * log at 0x800 (ring of 128 entries: the block's 14 bytes, then the word at WORK +0x1838, which is cleared), the
 * position (WORK +0x183A, kept as a multiple of 16 below 0x800, so 0x800 after the last entry) moves on an entry and is copied to 0x41A, and the next entry is filled with 0xFF. Then the
 * code picks the handler, which gets the block's parameters (from byte 2 on). Codes 0x00-0x1F are in one table, 0x80-0x90
 * in another (0x90 takes entry 0: the 0x80 handler); anything else does nothing. Many entries are "nothing to do". For the
 * song commands (below 0x20) the original keeps A6 = WORK and saves A5/A6; C has them fixed, so nothing is done for it */
void cmd_dispatch(const u8 *blk, u32 d0)
{
    u32 pos = M16(CMD_LOG_POS), e = CMD_LOG + (pos & 0x7F0), code = d0 & 0xFF;
    const u8 *p = blk + 2;
    u32 i;

    V16(e) = V16((u32)blk);
    V32(e + 2) = V32((u32)blk + 2);
    V32(e + 6) = V32((u32)blk + 6);
    V32(e + 10) = V32((u32)blk + 10);
    pos = (pos & 0x7F0) + 0x10;
    M16(CMD_LOG_POS) = (u16)pos;
    V16(CMD_LOG_POS_OUT) = (u16)pos;
    V16(e + 14) = V16(CMD_LOG_EXTRA);
    V16(CMD_LOG_EXTRA) = 0;
    e = CMD_LOG + (pos & 0x7F0);
    for (i = 0; i < 16; i += 4) V32(e + i) = 0xFFFFFFFF;

    if (code & 0x80) {
        if (code >= 0x91) return;
        switch (code & 0xF) {
        case 0x0: cmd_cd_level(p); break;
        case 0x1: cmd_cd_pan(p); break;
        case 0x2: cmd_master_volume(p); break;
        case 0x3: cmd_effect_bank(p); break;
        case 0x4: cmd_84(); break;
        case 0x5: cmd_stream_start(p); break;
        case 0x6: cmd_stream_stop(p); break;
        case 0x7: cmd_mixer_select(p); break;
        case 0x8: cmd_mixer_set(p); break;
        case 0x9: cmd_hw_check(p); break;
        case 0xA: cmd_stream_params(p); break;
        case 0xB: cmd_8b_stream_flags(p); break;
        case 0xC: cmd_8c(p); break;
        default: break;                         /* 0x8D-0x8F: nothing (0x1AFA, 0x1AFE, 0x1B02) */
        }
        return;
    }
    if (code >= 0x20) return;
    switch (code) {
    case 0x01: cmd_song_start(p); break;
    case 0x02: cmd_song_stop(p); break;
    case 0x03: cmd_song_pause(p); break;
    case 0x04: cmd_song_resume(p); break;
    case 0x05: cmd_song_volume(p); break;
    case 0x06: cmd_06(p); break;
    case 0x07: cmd_song_tempo(p); break;
    case 0x08: cmd_area_select(p); break;
    case 0x09: cmd_midi_direct(p); break;
    case 0x0A: cmd_level_watch_on(); break;
    case 0x0B: cmd_level_watch_off(); break;
    case 0x0E: cmd_song_pan(p); break;
    case 0x10: cmd_10(p); break;
    case 0x11: cmd_11(p); break;
    case 0x12: cmd_12(p); break;
    case 0x13: cmd_13(); break;
    case 0x14: cmd_14(p); break;
    case 0x15: cmd_15(p); break;
    default: break;             /* 0x00 (an rts), 0x0C, 0x0D, 0x0F, 0x16-0x1F: nothing */
    }
}

/* 0x1FD4 (command 06's first step, and command 10's; the original returns D0 as scratch and leaves A6 = 0x9C00,
 * the end of the 8 players, which its callers go on with: the C returns that value): for each of the 8 song players
 * (records of 0x60 bytes at PLAYERS): byte +0 cleared, every sounding note that belongs to it released (and freed)
 * through the MIDI queue (0x4F6E), bytes +2 and +3 cleared, and the status byte +2 (now 0) copied to the host's
 * player table (0x4FC0) */
u32 players_reset_all(void)
{
    u32 n, rec;
    for (n = 0; n < 8; n++) {
        rec = PLAYER(n);
        V8(rec) = 0;
        player_notes_release(rec, 1);
        V8(rec + 2) = 0;
        V8(rec + 3) = 0;
        player_status0_set(rec);
    }
    return PLAYER(8);
}

/* 0x2020, command 14 (in: A0 the parameter bytes: the player, a byte): the player's record byte +0x21 (0x4DBE) */
void cmd_14(const u8 *p)
{
    player_byte21_set(p[0], p[1]);
}

/* 0x20D2, command 83 (in: A0 the parameter bytes: the bank number): load an effect bank (0x2EAC) */
void cmd_effect_bank(const u8 *p)
{
    effect_bank_prepare(p[0]);
}

/* 0x2400, command 89 (in: A0 the parameter bytes: the check): a hardware self-test by the first byte (8 and up:
 * nothing): 0 the RAM test over 7 blocks, 1 over 15 blocks, 2 the MIDI loop-back, 3, 4 and 5 the output test tone
 * with 0xE0, 0xFF and 0xEF in chip reg 0x16, 6 and 7 nothing. The result goes to the host's word 0x418 */
void cmd_hw_check(const u8 *p)
{
    u32 c = p[0];
    if (c >= 8) return;
    switch (c) {
    case 0: hw_check_ram_7(); break;
    case 1: drv_243e(); break;
    case 2: hw_check_midi(); break;
    case 3: chip_test_tone(0xE0); break;
    case 4: chip_test_tone_ff(); break;
    case 5: drv_2514(); break;
    default: break;
    }
}

/* 0x46FE, command 11's core (in: D0, D1, D2 bytes; the original also leaves D4 as scratch; the flags follow D0's low
 * word, returned here, 0 = Z set): the host's mixer block at 0x480. When its flag byte +4 has bit 6 or 7 set, the
 * three bytes go to +8, +9, +10 with 0x80, 0x7F, 0x7F, 0x7F after them (the flag byte +0xB bit 7 is the "new request"
 * mark 0x5696 looks for), and the block's update runs (0x5696) */
u32 mixer_request_set(u32 d0, u32 d1, u32 d2)
{
    if ((V8(HOST_MIXER_REQ + 4) & 0xC0) != 0) {
        V8(HOST_MIXER_REQ + 8) = (u8)d0;
        V8(HOST_MIXER_REQ + 9) = (u8)d1;
        V8(HOST_MIXER_REQ + 10) = (u8)d2;
        V8(HOST_MIXER_REQ + 11) = 0x80;
        V8(HOST_MIXER_REQ + 12) = 0x7F;
        V8(HOST_MIXER_REQ + 13) = 0x7F;
        V8(HOST_MIXER_REQ + 14) = 0x7F;
        mixer_block_update();
    }
    return flags_from_word(d0);
}

/* 0x4ED2 (in: D0 a channel number word; all registers kept): start the level ramps of the slots that play on a
 * channel word. The word D0 * 512 goes to WORK +0x1800; bit 6 of byte +3 is cleared in each of the first 16 channel
 * records (0x20 bytes apart). Then for each of the 32 slots whose byte +0x34 has bit 7 clear and whose word +6 equals
 * that value: bits 3 and 1 of its byte +5 are cleared, the level ramp is set up when bit 6 of byte +0 is set
 * (0x38C2), and the chip's register 0 of the slot gets its low three bits with bit 4 set (0x10) */
void slots_level_ramp_start(u32 d0)
{
    u32 k, out[2], w = (d0 << 9) & 0xFFFF;
    M16(LEVEL_FADE_ID) = (u16)w;
    for (k = 0; k < 16; k++) M8(WORK + 3 + k * 0x20) &= ~0x40;
    for (k = 0; k < 32; k++) {
        u32 a4 = SLOTS + k * 0x40, a5 = CHIP + k * 0x20;
        if (M8(a4 + 0x34) & 0x80) continue;
        if (M16(a4 + 6) != M16(LEVEL_FADE_ID)) continue;
        M8(a4 + 5) &= ~0x08;
        M8(a4 + 5) &= ~0x02;
        if (M8(a4) & 0x40) slot_level_ramp_setup(a4, 0, 0, out);
        V8(a5) = (u8)((V8(a5) & 7) | 0x10);
    }
}
