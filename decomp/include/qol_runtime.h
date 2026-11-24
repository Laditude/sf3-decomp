/* qol_runtime.h: quality-of-life settings read at run time (24 Nov 2026), for the in-game config page (the user, round
 * 29: "a secondary config window accessible by pressing L or R on the standard config window", for the QoL settings
 * that can change in play). The build gives each one its default (its switch's value); the page writes the byte, and
 * the code reads it each time it draws.
 *
 * Home: game state +0xF7 (GS, 0x06030C50 + 0xF7). S3's engine reads it nowhere; x002_carry_over copies it with the
 * settings (+0xF4-+0xFC) from an earlier scenario's save, the save keeps it with the game state, and a new game clears
 * it (0 in 59 saved states of the translated S3: the user's and the scene runs'). So 0 means "the build's default" and
 * a value set in play stays with the save.
 *
 *   bits 0-1  Friendship Counter (OPT_FRIENDSHIP_COUNTER, X017 x017_page_friends): 0 the build's default, 1 the points
 *             beside every name in the list, 2 only the selected pair's points beside the level name ("Ally 2", the
 *             12 Nov mock-up), 3 none (the level name's colour stays)
 *   bits 2-7  free for the config page's other settings
 */
#ifndef QOL_RUNTIME_H
#define QOL_RUNTIME_H

#define QR_GS_BYTE          0xF7
#define QR_BYTE             (((u8 *)MEM32(0x0602A054))[QR_GS_BYTE])

#define QR_FC_SHIFT         0
#define QR_FC_MASK          3
#define QR_FC_DEFAULT       0
#define QR_FC_NAMES         1
#define QR_FC_LEVEL         2
#define QR_FC_NONE          3
/* the mode in effect: the byte's, else the build's (OPT_FRIENDSHIP_COUNTER 1 names, 2 level) */
#define QR_FC_MODE()        ({ u32 qr_m = QR_BYTE >> QR_FC_SHIFT & QR_FC_MASK; qr_m ? qr_m : (u32)OPT_FRIENDSHIP_COUNTER; })

#endif
