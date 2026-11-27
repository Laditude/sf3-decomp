/* Split battles: the continuation record (22 Nov 2026; OPT_SPLIT_BATTLE, decomp/s3/splitbtl.c, docs/SYNC_BATTLES.md "The
 * continuation record"). A battle that stops partway (result 61, the cut of a chronological scene switch) keeps what it
 * changed in a compact record; entered again, it is set up as a fresh battle (deployment, monster set-up) and the
 * record is laid over it.
 *
 * (27 Nov 2026, the Synchronology's phase 3: docs/SYNC_BATTLES.md "Phase 3") X007 holds the code (splitbtl.c compiled into
 * x007.c), the record names its battle (+4, the game state's battle id +0x18), and two battles can wait at once:
 * - the home, SPLIT_REC_ADDR: X039's reserved tail (tools/decomp/x039_map.json; saved with the game, save_unified.h
 *   su_cont); the waiting battle a save keeps;
 * - the second, SPLIT_TMP_ADDR: a battle cut while another waits in the home (the waterfall: Medion's battle at the end
 *   of the map while Synbios's waits) waits here until the home's is resumed, and then takes the home. Not saved: in the
 *   waterfall it waits through a cutscene and the scenario switch only, where no save can be made. The slave CPU's
 *   stack's unused depth, 0x06001000-0x06001CFF (SCENARIO_BANKS.md 13.11: zero in all of 1,458 states; the slave's stack
 *   starts at 0x06002000 and idles at 0x06001DE8), its lowest 1,600 bytes;
 * - the arming byte, SPLIT_ARM_ADDR (the home's first byte past the record's 1,600: not saved): SPLIT_ARMED while a scene
 *   has asked for the cut (X007 ends the battle at its next check with result 61 and writes the record).
 * Byte 0 of a record is its state: 0 none, SPLIT_VERSION a record is there. */
#ifndef SPLIT_H
#define SPLIT_H
#include "sf3.h"

#define SPLIT_VERSION   2       /* (27 Nov 2026) 2: +4 the battle id; 1 (22 Nov) had none */
#define SPLIT_ARMED     0xFE
#define SPLIT_REC_MAX   1600    /* the record block: the synthetic worst case of S1 battle 15 (every unit with every status) is 1,581 */

#ifndef SPLIT_REC_ADDR
#define SPLIT_REC_ADDR  0x060C6D4C      /* X039's reservation (x039_map.json), 1,604 bytes: the record and the arming byte */
#endif
#ifndef SPLIT_TMP_ADDR
#define SPLIT_TMP_ADDR  0x06001000      /* the slave stack's unused depth (above) */
#endif
#define SPLIT_ARM_ADDR  (SPLIT_REC_ADDR + SPLIT_REC_MAX)
#define SPLIT_REC       ((u8 *)SPLIT_REC_ADDR)
#define SPLIT_TMP       ((u8 *)SPLIT_TMP_ADDR)
#define SPLIT_ARM       (*(volatile u8 *)SPLIT_ARM_ADDR)
/* a scene's cut: the battle ends at X007's next check (after the scene hook that armed it: slot 17's reinforcements, or
 * the hook returns 61 itself) and its record is written */
#define split_arm()     (SPLIT_ARM = SPLIT_ARMED)

/* a variable of the battle file that a continuation must keep (X1BTL210's round number 0x060610EC): its address in the
 * scene file's area and its size. Capture and apply take the battle's own table (x007.c split_vars, by battle id) */
typedef struct {
    u32 addr;
    u32 len;
} SplitVar;

/* split_capture: the record written at the cut (rec, SPLIT_REC_MAX bytes at most): its size, or -1 (no room: no record).
 * split_apply: the record laid over a freshly set-up battle: its size, or -1 for no record (byte 0 not SPLIT_VERSION) or
 * a record of another variable count. The record is cleared after.
 * Standalone (SPLIT_SELF: emu/split_battle_test.py compiles splitbtl.c alone) they are functions of their own; in X007
 * (x007.c includes splitbtl.c, whatever the switch: with it off nothing calls them and no byte is made) they are static
 * and inlined into x007_battle, their only caller */
#ifdef SPLIT_SELF
s32 split_capture(u8 *rec, const SplitVar *vars, s32 nvars);
s32 split_apply(u8 *rec, const SplitVar *vars, s32 nvars);
#endif

#endif
