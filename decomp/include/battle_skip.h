/* Battle Skip (the Options row, item menu-battle-skip; CFG_F_BATTLE_SKIP On): the overlay host. The skip's code (the script walker, the
 * message lines, X031's level-up handling, the window: decomp/s3/bskip.c, 2 Dec 2026) is an overlay of its own, linked at BSKIP_BASE =
 * X013's place by tools/decomp/bskip_build.py, on the disc as _BSKIP.BIN (one per scenario directory, as _BPREP.BIN). No module has
 * room for it (docs/ENGINE_NOTES.md "Battle Skip").
 *
 * x007_battle (X007) calls x007_skip instead of the combat scene when the row is On: the action's set-up as the other actions do it,
 * x013_combat (X013 works the action out and writes the command script at 0x060C8000), then X013 is DONE and the overlay is read
 * over its place (BSKIP_CODE_BYTES from file BSKIP_FILE); the overlay walks the script, applies what the scene's handlers would, and
 * shows the lines. X013 is read back (file 0x1CF) before anything that may call it (x013_export4 after the action, x007_map_return).
 * A level-up or a weapon skill rise needs X031 over the map's data (0x0604C800): the overlay fades out, reads it, and returns
 * BskipLines.x031 = 1 before its windows; the host then reads X013 back, builds the map again (x007_map_return, a short fade in),
 * reads the overlay again and shows the windows (mode 1). With the row Off nothing here is compiled in or read.
 *
 * The three open questions (sheet SK1-SK3, unanswered; the recommended answers built as PROVISIONAL, each one line below):
 *  SK1 what the lines are: the scene's own message lines in one window (BSKIP_LINES_SCENE 1); the other answer (new text for the
 *      attacker, target, damage dealt and taken, EXP) is not built;
 *  SK2 how long a window stays: until a button (BSKIP_WAIT_FRAMES 0, as built); with a number it stays at most that many frames, a
 *      button closing it sooner (the "Message Speed plus a button" answer: set it from Message Speed's value, GS +0xFC);
 *  SK3 a level-up or weapon skill rise reads X031 over the map and needs the map built again: the short fade out and in
 *      (BSKIP_FADE_FRAMES; the interim of Work/runs/agents B2). */
#ifndef BATTLE_SKIP_H
#define BATTLE_SKIP_H

#ifndef BSKIP_FILE
#define BSKIP_FILE          1207            /* the file's id on the image (the builder names it: -DBSKIP_FILE=N; this default is only
                                               so the engine's code is compiled, measured and fitted without a build) */
#endif
#define BSKIP_BASE          0x06080000      /* X013's place */
#define BSKIP_CODE_BYTES    0x1000          /* what is read: the overlay (its builder stops if it is larger) */
#define BSKIP_LINES_SCENE   1               /* SK1 (provisional): the scene's own message ids */
#define BSKIP_WAIT_FRAMES   0               /* SK2 (provisional): 0 until a button; n at most n frames (a button sooner) */
#define BSKIP_FADE_FRAMES   10              /* SK3 (provisional): the fade out for X031 and the map's fade in after it */

#ifndef BSKIP_ONE_WINDOW
#define BSKIP_ONE_WINDOW    0               /* SK1 follow-up (phase 4): 1 = the action's lines in ONE three-line window that scrolls (the
                                               scenes' own message window: X003 exports 8 and 9); 0 = today's windows of up to nine lines.
                                               The builder passes -DBSKIP_ONE_WINDOW=1 from the environment variable BSKIP_ONE_WINDOW */
#endif
#define BSKIP_BUF           150             /* s16 words: the action's lines */
#define BSKIP_LV            44              /* the level-ups' */

/* the lines: s16 words, per line {message id, argument count, (value, kind) per argument}; pa and pb their ends; an the
 * arguments pending (after the end of a list, the next line's); x031 set when X031 was read over the map. Owned by the host (its
 * stack), written by the overlay */
typedef struct {
    s16 a[BSKIP_BUF], b[BSKIP_LV];
    s16 pa, pb, an, x031;
} BskipLines;

/* the entry (the overlay's first word): (the lines, mode, the acting unit, the right side's unit). Mode 0 walks the script, applies it
 * and shows the windows unless X031 was needed (x031 set: the host builds the map again first); mode 1 shows the windows */
#define BSKIP_ENTRY         CALLF(BSKIP_BASE, void, (BskipLines *, s32, s32, s32))

#endif
