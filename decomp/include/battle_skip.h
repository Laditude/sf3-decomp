/* Battle Skip (the Options row, item menu-battle-skip; CFG_F_BATTLE_SKIP On): the overlay host. The skip's code (the script walker, the
 * message lines, X031's level-up handling, the window: decomp/s3/bskip.c, 2 Dec 2026) is an overlay of its own, linked at BSKIP_BASE =
 * X013's place by tools/decomp/bskip_build.py, on the disc as _BSKIP.BIN (one per scenario directory, as _BPREP.BIN). No module has
 * room for it (docs/ENGINE_NOTES.md "Battle Skip").
 *
 * x007_battle (X007) calls x007_skip instead of the combat scene when the row is On: the action's set-up as the other actions do it,
 * x013_combat (X013 works the action out and writes the command script at 0x060C8000), then X013 is DONE and the overlay is read
 * over its place (BSKIP_CODE_BYTES from file BSKIP_FILE); the overlay walks the script, applies what the scene's handlers would, and
 * shows the lines. X013 is read back (file 0x1CF) before anything that may call it (x013_export4 after the action). With the row Off
 * nothing here is compiled in or read.
 *
 * A level-up or a weapon skill rise needs X031 (the character rules, file 0x1DD) at its link address 0x0604C800, where the battle map
 * keeps data. The skip does NOT fade or rebuild the map (round 82 SK3: "no fade if this switch is on"): X031 is read into X013's
 * place behind the overlay (BSKIP_X031_SCRATCH: free while X013 is done), the interrupts are masked, the two blocks are exchanged
 * word by word (the map's data now waits in the scratch), X031's exports run, the exchange is undone and the mask restored: no frame
 * passes with X031 at its address. The level-up's lines are lines of the action's list: the same window(s).
 *
 * The answers (the user's, round 82):
 *  SK1 what the lines are: the scene's own message lines (BSKIP_LINES_SCENE 1), in one window of up to nine lines (BSKIP_ONE_WINDOW 0)
 *      or the scrolling three-line window (1);
 *  SK2 how long: each line waits the scene's own Message Speed wait (X014's table at 0x06099E74, GS +0xFC), a button pressed sooner
 *      closes it; the window closes by itself after the last wait;
 *  SK3 a level-up or weapon skill rise: no fade, shown as the other lines. */
#ifndef BATTLE_SKIP_H
#define BATTLE_SKIP_H

#ifndef BSKIP_FILE
#define BSKIP_FILE          1207            /* the file's id on the image (the builder names it: -DBSKIP_FILE=N; this default is only
                                               so the engine's code is compiled, measured and fitted without a build) */
#endif
#define BSKIP_BASE          0x06080000      /* X013's place */
#define BSKIP_CODE_BYTES    0x1000          /* what is read: the overlay (its builder stops if it is larger) */
#define BSKIP_LINES_SCENE   1               /* SK1 (provisional): the scene's own message ids */
#define BSKIP_WAIT_PER_LINE 1               /* SK2, form 0 only: a window of n lines waits n times the Message Speed wait (the scene's own
                                               total: it waits once after each line); 0 = one wait for the window. ASKED in the handover */
#define BSKIP_X031_SCRATCH  0x06081000      /* where X031 is read: X013's place behind the overlay (BSKIP_CODE_BYTES) */
#define BSKIP_X031_BASE     0x0604C800      /* X031's link address (its file 0x1DD) */
#define BSKIP_X031_FILE     23596           /* its file's size (the builder checks the built file) */
#define BSKIP_X031_SPAN     0x5C50          /* what is exchanged: the file and the result blocks to 0x06052450 */

#ifndef BSKIP_ONE_WINDOW
#define BSKIP_ONE_WINDOW    0               /* SK1 follow-up (phase 4): 1 = the action's lines in ONE three-line window that scrolls (the
                                               scenes' own message window: X003 exports 8 and 9); 0 = today's windows of up to nine lines.
                                               The builder passes -DBSKIP_ONE_WINDOW=1 from the environment variable BSKIP_ONE_WINDOW */
#endif
#define BSKIP_BUF           194             /* s16 words: the action's lines (and the level-up's, in the same list) */

/* the lines: s16 words, per line {message id, argument count, (value, kind) per argument}; pa its end; an the arguments pending (after
 * the end of a list, the next line's); x031 the state of X031's exchange; sr the status register kept while it is in; v the words at 0x06086A0C and 0x06086A10 (X013's DROP_N variable;
 * the scratch covers them): the host puts them back after it has read X013 again when x031 is set. Owned by the host (its stack),
 * written by the overlay */
typedef struct {
    s16 a[BSKIP_BUF];
    s16 pa, an, x031, pad;      /* x031: 0 not read, 1 exchanged in, 2 used and exchanged back */
    u32 sr, v[2];
} BskipLines;

/* the entry (the overlay's first word): (the lines, the acting unit, the right side's unit): walks the script, applies it, shows the
 * windows */
#define BSKIP_ENTRY         CALLF(BSKIP_BASE, void, (BskipLines *, s32, s32))

#endif
