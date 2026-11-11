/* The sound driver's routines of level 4, batch lv4 (decomp/drv68k/README.md; brief: Work/sound_driver/BRIEF_DRV.md):
 * the four song commands: start (01, 0x1B86), stop (02, 0x1C42), pause (03, 0x1C90) and resume (04, 0x1CC0). They call
 * routines of cmd.c, lv0_a.c and lv2_b.c / lv3.c. The names are our own. Each takes the command block's parameter bytes
 * (the original: A0 on them; A5/A6 are the fixed bases, nothing to pass). */
#include "drv.h"

/* host and player areas sit at sound RAM addresses under 0x1000: GCC takes them for null-pointer use */
#pragma GCC diagnostic ignored "-Warray-bounds"
#pragma GCC diagnostic ignored "-Wnull-dereference"

/* work-area layout used here (to move into drv.h later) */
#define CUR_PLAYER      (WORK + 0x1800) /* u16: the current song player's offset */
#define CUR_CHANNEL     (WORK + 0x180A) /* u16: the current channel record's offset from WORK */
#define CHAN_RECS(n)    (WORK + (n) * 0x200) /* the 16 channel records (0x20 bytes) of song player n */
#define HOST_PLAYER_ST  0x0780          /* host table: a word per player, byte +1 of each (0x781 + 2n) is cleared by a stop */
#define HOST_CMD_RESULT 0x07F4          /* u16: cleared when a start command is done (not when its slot is out of range) */

extern void player_clear_4c(u32 n);                                 /* cmd.c 0x1CDC */
extern u32 area_song_find(u32 bank, u32 song, u32 *a2);             /* lv0_a.c 0x263A */
extern void slots_level_ramp_start(u32 d0);                         /* lv2_b.c 0x4ED2 */
extern void player_command(u32 d0, u32 d1, u32 d2, u32 a0, u32 d7); /* lv3.c 0x4644 */

/* 0x1B86, command 01 (in: A0 the parameter bytes: the slot 0-7, the sequence bank, the song, then the two start
 * values the player takes (+4 and +5 of its record)): a slot above 7 only clears the host's word 0x7F4. Otherwise
 * the player's byte +0x4C is cleared (0x1CDC), the level ramps of the slots on its channels are started (0x4ED2), the
 * work-area words 0x1800 and 0x180A (the current player and channel) cleared, the player's words +0x40, +0x42, +0x44,
 * +0x46 and +0x4A cleared, and each of its 16 channel records (0x20 bytes, 0x200 per player from WORK) reset: bytes
 * +0, +1, +3, long +4 and word +8 zero, words +0x10, +0x12, +0x14, +0x18, +0x1A = 0x7F and long +0x1C = the
 * player's address. Then the song is looked up in the area map by bank and song (0x263A) and, when found, the player
 * is started on it (0x4644, command 0) with the two start values; a failed lookup leaves the flags it raised.
 * Word 0x7F4 is cleared at the end whichever way */
void cmd_song_start(const u8 *p)
{
    u32 n = p[0], rec, ch, k, song;
    if (n <= 7) {
        player_clear_4c(n);
        slots_level_ramp_start(n);
        rec = PLAYER(n);
        ch = CHAN_RECS(n);
        M16(CUR_PLAYER) = 0;
        M16(CUR_CHANNEL) = 0;
        V16(rec + 0x40) = 0;
        V16(rec + 0x42) = 0;
        V16(rec + 0x44) = 0;
        V16(rec + 0x46) = 0;
        V16(rec + 0x4A) = 0;
        for (k = 0; k < 16; k++, ch += 0x20) {
            M8(ch + 0) = 0;
            M8(ch + 1) = 0;
            M8(ch + 3) = 0;
            M32(ch + 4) = 0;
            M16(ch + 8) = 0;
            M16(ch + 0x10) = 0x7F;
            M16(ch + 0x12) = 0x7F;
            M16(ch + 0x14) = 0x7F;
            M16(ch + 0x18) = 0x7F;
            M16(ch + 0x1A) = 0x7F;
            M32(ch + 0x1C) = rec & 0xFFFF;
        }
        if (area_song_find(p[1], p[2], &song) == 0)
            player_command(n, p[3], p[4], song, 0);
    }
    V16(HOST_CMD_RESULT) = 0;
}

/* 0x1C42, command 02 (in: A0 the parameter bytes: the slot 0-7, then a byte whose bit 7 asks for the player's word +0x40
 * to be cleared as well): a slot above 7 does nothing. Otherwise the host's byte 0x781 + 2 * slot is cleared, the
 * player's byte +0x4C is cleared (0x1CDC), the level ramps are started (0x4ED2), a song lookup runs (0x263A) whose only
 * effect is the host flags it sets or clears (it is given the SLOT as the song and whatever D2 held as the bank:
 * a leftover the original never sets, not repeatable; the C looks for bank 0), and the player is stopped (0x4644,
 * command 8: only a running or paused player is touched). Then, with bit 7 of the second byte set, the player's word
 * +0x40 is cleared */
void cmd_song_stop(const u8 *p)
{
    u32 n = p[0], a2;
    if (n > 7) return;
    V8(HOST_PLAYER_ST + 1 + 2 * n) = 0;
    player_clear_4c(n);
    slots_level_ramp_start(n);
    area_song_find(0, n, &a2);
    player_command(n, p[1], 0, a2, 8);
    if (p[1] & 0x80) V16(PLAYER(n) + 0x40) = 0;
}

/* 0x1C90, command 03 (in: A0 the parameter bytes: the slot 0-7): a slot above 7 does nothing. Otherwise the player's
 * byte +0x4C is set to 0xFF, the level ramps are started (0x4ED2) and the player is paused (0x4644, command 0x10: a
 * running one only) */
void cmd_song_pause(const u8 *p)
{
    u32 n = p[0];
    if (n > 7) return;
    V8(PLAYER(n) + 0x4C) = 0xFF;
    slots_level_ramp_start(n);
    player_command(n, 0, 0, 0, 0x10);
}

/* 0x1CC0, command 04 (in: A0 the parameter bytes: the slot 0-7): a slot above 7 does nothing. Otherwise the player's
 * byte +0x4C is cleared (0x1CDC), the level ramps are started (0x4ED2) and the player is resumed (0x4644, command
 * 0x18: a paused one only) */
void cmd_song_resume(const u8 *p)
{
    u32 n = p[0];
    if (n > 7) return;
    player_clear_4c(n);
    slots_level_ramp_start(n);
    player_command(n, 0, 0, 0, 0x18);
}
