/* Split battles: the continuation record (22 Nov 2026; OPT_SPLIT_BATTLE, decomp/s3/splitbtl.c, docs/SYNC_BATTLES.md "The
 * continuation record"). A battle that stops partway (result 61, the cut of a chronological scene switch) keeps what it
 * changed in a compact record; entered again, it is set up as a fresh battle (deployment, monster set-up) and the
 * record is laid over it.
 *
 * (27 Nov 2026, the Synchronology's phase 3: docs/SYNC_BATTLES.md "Phase 3") X039 holds the code (sync4b: splitbtl.c
 * compiled into x039.c, three HELPERs X007's x007_battle calls by address, below; in X007 it left the all-in-one's X007
 * 1,366 bytes over), the record names its battle (+4, the game state's battle id +0x18), and two battles can wait at once:
 * - the home, SPLIT_REC_ADDR: X039's reserved tail (tools/decomp/x039_map.json; saved with the game, save_unified.h
 *   su_cont); the waiting battle a save keeps;
 * - the second, SPLIT_TMP_ADDR: a battle cut while another waits in the home (the waterfall: Medion's battle at the end
 *   of the map while Synbios's waits) waits here until the home's is resumed, and then takes the home. Not saved: in the
 *   waterfall it waits through a cutscene and the scenario switch only, where no save can be made. The slave CPU's
 *   stack's unused depth, 0x06001000-0x06001CFF (SCENARIO_BANKS.md 13.11: zero in all of 1,458 states; the slave's stack
 *   starts at 0x06002000 and idles at 0x06001DE8), its lowest 1,600 bytes. Write watch (27 Nov 2026, sync4b,
 *   emu/split_tmp_watch.py: the tracing core's write log and read marks on the S3 disc, 5 of the user's battle states
 *   12,000 frames each with the force AI-led, combat scenes and a battle's end into its town included, and 3 field states
 *   6,000 each): nothing wrote 0x06001000-0x06001DBF (the stack reaches 0x06001DDC every frame), nothing read or ran
 *   0x06001000-0x0600163F;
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
/* (22 Dec 2026, wfp3: the waterfall's restart, the owner's WO3 B; sync_fall.h) the restart copy: Synbios's battle B15 as it
 * stood right after the ambush's tail (X1BTL115 slot 6 at the resume after switch W4), a record like the home's, which a
 * fall while both battles are on puts back into the home. Not saved (the save format unchanged: WX3 pending); cleared at
 * every new game and load (x002.c), so an earlier game's is never applied. The slave stack's unused depth above the second
 * place: 0x06001640-0x06001C7F, under emu/ram_watch.py's read watch (wfp3, 22 Dec 2026: the tracing core over
 * 0x06001640-0x06001C83 on R8's image, docs/SYNC_BATTLES.md "The waterfall's restart, Egress and old saves": an S1 and an
 * S2 battle with combat scenes, the battle map's menu and Save, a Load from the title, a town: nothing of the game wrote,
 * read or ran there; the BIOS only at power-on, before the game's first code) */
#ifndef SPLIT_RST_ADDR
#define SPLIT_RST_ADDR  (SPLIT_TMP_ADDR + SPLIT_REC_MAX)
#endif
#define SPLIT_ARM_ADDR  (SPLIT_REC_ADDR + SPLIT_REC_MAX)
#define SPLIT_REC       ((u8 *)SPLIT_REC_ADDR)
#define SPLIT_TMP       ((u8 *)SPLIT_TMP_ADDR)
#define SPLIT_RST       ((u8 *)SPLIT_RST_ADDR)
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
 * Standalone (SPLIT_SELF: emu/split_battle_test.py compiles splitbtl.c alone) they are functions of their own; in X039
 * (x039.c includes splitbtl.c with OPT_SPLIT_BATTLE) they are static and inlined into the HELPERs below */
#ifdef SPLIT_SELF
s32 split_capture(u8 *rec, const SplitVar *vars, s32 nvars);
s32 split_apply(u8 *rec, const SplitVar *vars, s32 nvars);
#endif

/* X039's HELPERs for X007 (27 Nov 2026, sync4b; decomp/s3/x039.c, tools/decomp/x039_map.json pins: only the relinked
 * all-in-one with the Synchronology has them, its X039 resident from x002_main's first load to the ending, so through every
 * battle's set-up and end). X007's x007_battle calls them by address:
 * - x039_split_begin: at the battle's start, the waiting record of this battle (the home's, else the second place's while
 *   the home holds another), 0 none; with one, flag 0x109 cleared (the battle is set up fresh without its start hooks);
 * - x039_split_resume(rec): after the fresh set-up, the record laid over it (the battle's variables: S2 battle 10's round
 *   0x060610EC), then flag 0x109 (the engine's own resume: no slots 5 and 6 first) and a second waiting record into the home;
 * - x039_split_cut: at the end of a battle with result 61, the flag X007 sets: 0x10B (no healing) after writing the record
 *   when a scene armed the cut (the home, or the second place while another waits there), else 0x109 (the original's)
 * - x039_split_alt (22 Dec 2026, wfp2: the waterfall's alternation, phase 2 of the owner's order): at `loop:` with the turn
 *   list done (the round's end), 1 when the battle is to wait in its record while the other scenario's plays a round (the
 *   cut armed and the move to 255 made: X007 ends the battle with result 61), else 0; at a round-start resume (flag 0x109)
 *   flag 0x147, so slot 6 runs for the new round's first unit (decomp/s3/x039.c)
 * Pins in the relinked layout's free tail, clear of the other pins, islands and the record's home (x039_map.json, each
 * with its whole code: 108, 776 and 856 bytes); the packed layout holds none of them (its largest free part is 300 bytes),
 * so with the switch X039 is built by the relink only */
#define SP_AT_BEGIN     0x060C59FC      /* in 0x060C59DC's slot, to 0x060C5A68 (the island at 0x060C5CEC above) */
#define SP_AT_RESUME    0x060C5DF0      /* in 0x060C5DEC's, to 0x060C60F8 (su_keep's packed mark 0x060C6104 above) */
#define SP_AT_CUT       0x060C64A8      /* in 0x060C644C's, to 0x060C6800 (after TURN_ORDER_STRIP's x039_ts_marks) */
#define SP_AT_ALT       0x060C6800      /* (22 Dec 2026, wfp2) in 0x060C6764's, after x039_split_cut's room (to x039_bc_sort's pin) */
#define SP_AT_MODLOAD   0x060C68A8      /* (22 Dec 2026, wfp5: T4a, sync_fast.h MOD_LOAD) after x039_split_alt's room */
#define SP_AT_MODSUMS   0x060C693C      /* (wfp5: T4a) x039_mod_load's sums (24 bytes, baked), to x039_bc_sort's pin */
#ifndef SPLIT_X039
#define x039_split_begin    CALLF(SP_AT_BEGIN, u8 *, (void))
#define x039_split_resume   CALLF(SP_AT_RESUME, void, (u8 *))
#define x039_split_cut      CALLF(SP_AT_CUT, s32, (void))
#define x039_split_alt      CALLF(SP_AT_ALT, s32, (void))
#endif

#endif
