/* Split battles: the continuation record (22 Nov 2026; OPT_SPLIT_BATTLE, decomp/s3/splitbtl.c, docs/SYNC_BATTLES.md "The
 * continuation record"). A battle that stops partway (result 61, the cut of a chronological scene switch) keeps what it
 * changed in a compact record; entered again, it is set up as a fresh battle (deployment, monster set-up) and the
 * record is laid over it.
 *
 * The record lives where the caller says (the campaign block's field, or a test's scratch RAM). Byte 0 is its state:
 * 0 none, SPLIT_ARMED the battle is to write one at its cut, SPLIT_VERSION a record is there. */
#ifndef SPLIT_H
#define SPLIT_H
#include "sf3.h"

#define SPLIT_VERSION   1
#define SPLIT_ARMED     0xFE
#define SPLIT_REC_MAX   1600    /* the record block: the synthetic worst case of S1 battle 15 (every unit with every status) is 1,581 */

/* a variable of the battle file that a continuation must keep (X1BTL210's round number 0x060610EC): its address in the
 * scene file's area and its size. The file's table is the caller's; capture and apply must be given the same one */
typedef struct {
    u32 addr;
    u32 len;
} SplitVar;

/* Where the record and its code are (not decided: the layer is full, docs/SYNC_BATTLES.md "Where the code goes"). A build
 * that turns OPT_SPLIT_BATTLE on gives them with -D: SPLIT_REC_ADDR (the record's SPLIT_REC_MAX bytes: the campaign
 * block's field, or cartridge RAM) and SPLIT_CAPTURE_ADDR / SPLIT_APPLY_ADDR (the two functions below, built from
 * splitbtl.c and linked there). SPLIT_VARS and SPLIT_NVARS name the battle file's variable table (none yet) */
#ifdef SPLIT_SELF
s32 split_capture(u8 *rec, const SplitVar *vars, s32 nvars);
s32 split_apply(u8 *rec, const SplitVar *vars, s32 nvars);
#elif OPT_SPLIT_BATTLE
#if !defined(SPLIT_REC_ADDR) || !defined(SPLIT_CAPTURE_ADDR) || !defined(SPLIT_APPLY_ADDR)
#error OPT_SPLIT_BATTLE needs SPLIT_REC_ADDR, SPLIT_CAPTURE_ADDR and SPLIT_APPLY_ADDR
#endif
#define split_capture   ((s32 (*)(u8 *, const SplitVar *, s32))SPLIT_CAPTURE_ADDR)
#define split_apply     ((s32 (*)(u8 *, const SplitVar *, s32))SPLIT_APPLY_ADDR)
#define SPLIT_REC       ((u8 *)SPLIT_REC_ADDR)
#define SPLIT_VARS      ((const SplitVar *)0)
#define SPLIT_NVARS     0
#endif
/* split_capture: the record written at the cut (rec, SPLIT_REC_MAX bytes at most): its size.
 * split_apply: the record laid over a freshly set-up battle: its size, or -1 for no record (byte 0 not SPLIT_VERSION) or
 * a record of another variable count. The record is cleared after */

#endif
