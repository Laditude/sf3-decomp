/* (22 Dec 2026, wfp5 and wfp6: the waterfall in the owner's new order, phase 5: faster switches without the cartridge;
 * Work/runs/agents/2026-12-22_wfx1_handover.md section 5, docs/SYNC_BATTLES.md "Phase 5: faster switches") Engine work on the
 * Synchronology's waterfall switches only: nothing a player sees or plays changes, only what is read and when. Every macro
 * here is 0 (no code) in every build without the Synchronology (BANK_SYNC), so those builds' objects are main's. No byte of
 * X002 or X039: their spare bytes with the Synchronology are gaps between relinked functions (wfp6_A2fdn, 22 Dec 2026: T4a's
 * 176 bytes in X039 and 4 in X002 left neither relinkable). The W1 fix is the layer's (banks.c) and the emblem overlay's.
 *
 * The W1 fix (wfx1 2.3, "waste 2"): at the waterfall's first switch (W1: S1 78 -> 20 redirected into S2 102.1, the only
 * waterfall switch that shows the switch emblem, WO2 A) X002 read the next scene's files ahead (x002_scene_files 0: the scene
 * file, its text bank and its sheet, into the CD block's buffer) before the emblem's own reads (its code, picture, tone bank
 * and sequence). Those reads waited behind the read-ahead, and they then threw it out of the CD block's buffer (S2 102's sheet
 * is 166-175 sectors), so the three files were read a second time after the emblem: about 120 frames of black lost.
 * With the fix (the lead's Q4 A, 22 Dec 2026):
 * - the layer, as W1's switch fires (banks.c bank_transition: the switch whose done bit is SYNC_FALL_FIRST), marks the new
 *   scene's files as read ahead already, in X002's own words: PREFETCHED (0x0603665C) = the new scene and flag 0x107 set.
 *   X002's read-ahead (x002_scene_files 0: `if (!flag 0x107) PREFETCHED = -1; if (PREFETCHED == scene) return 0;`) then
 *   returns at once, as it does for a scene it has read ahead itself;
 * - the emblem overlay, once its own reads are done (emblem.c `ahead`, EMB_W1: W1's done bit on, W2's not), sets PREFETCHED
 *   to -1 and makes the read-ahead itself (X002's export 1 mode 0), during its picture's fade-in and display, so the three
 *   files are in the CD block's buffer when X002 loads them after it (x002_scene_files 3).
 * Only where the emblem is built (OPT_SYNC_EMBLEM, EMBLEM_FILE: the layer is compiled with them, banks_build.py layer): without
 * it nothing reads ahead in the emblem's place, so the layer leaves X002's read-ahead alone. Not the PC's (its reads take no
 * time; X002 reads ahead there as before). */
#ifndef SYNC_FAST_H
#define SYNC_FAST_H
#include "banks.h"
#include "sync_emblem.h"

#if BANK_SYNC && OPT_SCENARIO_BANKS && OPT_SYNC_EMBLEM && EMBLEM_FILE && !defined(PLATFORM_PC)
#define SYNC_W1_ON          1
#include "sync_cuts.h"                  /* SYNC_FALL_FIRST: W1's done bit (banks.h names it only outside the layer) */
#else
#define SYNC_W1_ON          0
#endif
#define SYNC_PREFETCHED     MEMS32(0x0603665C)  /* X002's x002_scene_files: the scene whose files export 1 mode 0 read ahead */
#define SYNC_PREFETCH_FLAG  0x107               /* ... valid while this flag is set (mode 0 and 3 set it) */

#endif
