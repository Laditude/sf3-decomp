# Open issues

Things found in passing that are not fixed yet: one row each, kept until fixed (then the fixing commit) or decided.
The user's playtest reports live in `Work/runs/playtest_issues.md`; the user's decisions in `DECISIONS.md`; engineering
choices in `ENGINEERING_LOG.md`. Agents add a row here for anything they find and leave open.

| # | Found | Where | Issue | Status |
|---|---|---|---|---|
| O1 | 23 Nov | PD X1DREAM `f_060603D4` | kept original in packed builds, so `build_scene_switches` refuses a PD X1DREAM build with any switch (STRIP_DEBUG, FIX_CARRY_ITEM_SHIFT): a PD Definitive with its default switches may not build | open (room-dividend pass) |
| O2 | 23 Nov | X005 0x06040BFC, X014 `x014_hit_step`, X012 `x012_ai_choose` (WIDE+EXT+BANKS) | functions left as the original's code because their C did not fit | open (room-dividend pass) |
| O3 | 23 Nov | X012 packing | MAGIC_RANGE_DISPLAY + SCENARIO_BANKS (32 combinations) and Definitive + SCENARIO_BANKS do not pack (relinked builds work) | open (room-dividend pass) |
| O4 | 23 Nov | X012 parity | `x012_ai_action_slots` one-argument calls 4 bytes deeper than the original; `x012_ai_member_turn` frame 0x1D8 (plan-record bytes differ); `x012_ai_pick_target` with n = 0 reads its own unset locals; X1BTL329's hook calls magic at the scene C's depth | open |
| O5 | 23 Nov | PD decomp/pd/scenes/x1dream.c | calls the port's loader thunks 0x024312A8 / 0x024312A0 by raw address (lines ~887, 1309, 1337): check they are never reached without the cartridge | open |
| O6 | 23 Nov | emu/campsel_test.py | contains NUL bytes, does not run | open |
| O7 | 23 Nov | nightly bank_battles "layer off identity" | must build the layer with the image's switches once unified-save is in a template (BANK_BOOT_WORD adds 16 bytes) | open |
| O8 | 23 Nov | main checkout | lib_effect.c and effects.py with CRLF line endings: codespace shows E34 out of date | open |
| O9 | 23 Nov | X1LEMON | still has the original library copy of 0x06060584 (carry import), never seen making that call | watch |
| O10 | 23 Nov | jane_rec.py | prints "max HP" 1: wrong offset in the script | open |
| O11 | 23 Nov | PD hub | how the PD reaches Special Battles 2-10 from the hub is not traced (the hub only starts scene 4) | open |
| O12 | 23 Nov | Work/decomp/full/*SC2 Ghidra drafts | predate 12 Nov (made from an SF3X-patched image): check any C taken from them against Work/decomp_build/<disc>/originals | note |
| O13 | 23 Nov | all-in-one | tested image not from one clean recipe run (clean rebuild queued: tb2_all_clean); not on real hardware | open |
| O14 | 23 Nov | X006 / X007 packing | X006's x006_map_colours (1,120 of the 1,132 bytes it may take, with COLOUR_BLIND_PALETTE and MAGIC_RANGE_DISPLAY) and X007's x007_map_look (1,544 of its 1,556-byte slot, palette + MAGIC_RANGE_DISPLAY + FIRST_PERSON) have little packed room left | watch |
| O15 | 23 Nov | S2 Standalone, S1 carry-over | S2's Begin on a completed S1 record (X1DREAM imports after X002's new game) not tested since `bank_new_game` stopped running X033 again in a Standalone; before, the second run reset the imported characters 0-19 to S2's start rows | open (test) |
| O16 | 23 Nov | builder, definitive-s3 | the recipe refuses to start while the template lists items without switches (campaign, translation, PD data ...), even with --force; the 24 Nov S3 Standalone was built through `recipes.s3_base_run` directly | open |
| O17 | 23 Nov | every image | "kept original (no place)" functions: the nightly 2026-11-23 images keep about 40 in the modules each (1ST 16 incl. the SGL asm, X014 4-5, X049 5, X009 4, X003 3, X045 2, others) and in scene files S3 50, S1 125, S2 82, PD 3, all with C, kept because the C is bigger than its slot and no gap fits. Proposal (side session, 23 Nov, for the user's goal of entirely generated discs): lay out every module and scene file from scratch (extend relink.py / relink_modules.py) with the pins (cross-file calls by address incl. stale mid-function calls, export slot tables, data read by other files or saves, overlay bases, the SGL asm); steps: count the pins, relink X014 end to end and test, then all modules, then scene files per disc; on a branch, merged when images pass lockstep, story states and nightly battles with zero kept | decided 23 Nov: next after the room-dividend pass, before the planned QoL items |
