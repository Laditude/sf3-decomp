/* (22 Dec 2026, wfp5: the waterfall in the owner's new order, phase 5: faster switches without the cartridge;
 * Work/runs/agents/2026-12-22_wfx1_handover.md section 5, docs/SYNC_BATTLES.md "Phase 5: faster switches") Engine work on the
 * Synchronology's waterfall switches only: nothing a player sees or plays changes, only what is read and when. Every macro
 * here is 0 (no code) in every build without the Synchronology (BANK_SYNC), so those builds' objects are main's.
 *
 * The W1 fix (wfx1 2.3, "waste 2"): at the waterfall's first switch (W1: S1 78 -> 20 redirected into S2 102.1, the only
 * waterfall switch that shows the switch emblem, WO2 A) X002 read the next scene's files ahead (x002_scene_files 0: the scene
 * file, its text bank and its sheet, into the CD block's buffer) before the emblem's own reads (its code, picture, tone bank
 * and sequence). Those reads waited behind the read-ahead, and they then threw it out of the CD block's buffer (S2 102's sheet
 * is 166-175 sectors), so the three files were read a second time after the emblem: about 120 frames of black lost. With the
 * fix X002 does not read ahead there (SYNC_W1_NOW); the emblem's overlay reads ahead itself once its own reads are done
 * (emblem.c, `ahead`), during its picture's fade-in and display, so the three files are in the CD block's buffer when X002
 * loads them after it. Not the PC's (its reads take no time; X002 reads ahead there as before).
 */
#ifndef SYNC_FAST_H
#define SYNC_FAST_H
#include "banks.h"
#include "sync_emblem.h"
#include "sync_chapters.h"

#if SYNC_CH_ON && OPT_SYNC_EMBLEM && EMBLEM_FILE && !defined(PLATFORM_PC)
#define SYNC_W1_ON          1
/* the scene load in X002's loop is W1's: the waterfall's first switch's done bit on (bank_scene_request turns it on at W1's
 * move) and W2's not yet (an old save's rule sets both at once: sync_fall.h). W1's load is X002's only one between them (S2's
 * scene 102 part A runs to W2's cut; no save there); a game saved by an older build between its switches 24 and 25 and
 * loaded comes in there too: its first load is then not read ahead (it shows no emblem), as a cost of time only. The bank
 * change itself is not tested: X002's room */
#define SYNC_W1_NOW()       (BANK_DONE_BIT(SYNC_FALL_FIRST) && !BANK_DONE_BIT(SYNC_CUT_S2_PARTA))
#else
#define SYNC_W1_ON          0
#define SYNC_W1_NOW()       0
#endif

#endif
