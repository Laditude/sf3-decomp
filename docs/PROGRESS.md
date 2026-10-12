# Progress log

## 12 Oct 2026 (overnight session)

### Done (SF3X build 26; build 23 installed in Custom Mods)

| Build | What | Checked |
|---|---|---|
| 30 | **S1 field scenes run on S3's engine: 135 of 137.** The 16 runaways were S1's streaming maps: their model table is laid out for 0x060A0000, where S1's engine copies it, and the port had made S3 read it in place, so every model pointed at the previous map's leftovers; one bad polygon job made the slave CPU write polygons over all of work RAM (SF3X's code, vectors, stacks). The port now points chunk 20 (which S3 copies to 0x060A0000) at the chunk S1 copies (`mpd.model_chunk`), which also fixed X1YAKATA and X1Z_AS. The last two S1 engine functions on the stub map to S3's own (X008 0x060559E4 field-sprite load, X003 slot 10 display records). | Beetle smoke test, S1 bank: 135 run, 2 faults (X1ENDING parked, X1BALSA story flags); X1BOCHI 900 frames with SF3X's code intact, graveyard drawn; test_states.py all passed. |
| 29 | **S2 portraits.** S2 numbers NPC portraits where S3 keeps its characters' second promotion tier, and has its own NPC portrait table: ported S2 scenes showed wrong portraits or none. Bank 2 now keeps S2's numbering: its own face table (S2's NPC faces pointing at identical S3 files or the 16 S2-only files, S3's character faces), S2's NPC table and the leader's faces; SF3X installs the table in X022 while bank 2 is active (hooks on X002 slots 67/68). | Beetle: S2 ship scene shows the captain's portrait (S2's file); bank-2 table in X022 in bank 2, S3's back after a portal to S3. test_states.py 31/31. |
| 28 | **One id per character across scenarios.** S2 has two Julians (7, unused, and 0x1F) and puts Gracia at 0x28; the port rewrites S2's ids to S3's (Julian 7, Gracia 0x1F) at 210 sites in 10 scenes: actor and character call arguments (including calls through registers), face arguments, actor lists, talk keys, battle guest slots (`tools/port/charmap.py`). Names in S2's dialogue (code 0x11, read from the records) follow: 191 codes in 24 banks remapped or written out (S2 story names S3 gives to party members). | Beetle: S2 scene 133 shows Julian's portrait for his lines and "So, what you're saying, Julian…" (was "Gracia"); S2 battle 53 places record 7 (Julian) as table 2's hidden reserve. |
| 27 | **Force context and the event compiler.** One roster across scenarios; 20 gold/storage stores following the controlled force (merge for S3's united army); scene API to switch force and leader and restore (temporary forces); S3's protagonist defeat checks only for deployed characters, plus per-battle required units. Event compiler v1 (`scenes/`, `tools/scenes/`): new scenes and events from C and text on top of an S3 room. | Emulator: test_recruit (new NPC, dialogue, yes/no, Leon joins) and test_force (temporary force with its own purse, restored); S2 battle 201 still plays; test_states.py 30/30. |
| 26 | **S2's own battle rules.** Battles 71–76 get their own monster swaps (each its own copy of the shared scene file); battle 68's second front, spawn point, reinforcements and sprite list, and battle 77's reinforcements follow S2's engine (`cart/rules.c`). Engine scene API documented (`docs/SCENE_API.md`) for the scene compiler. | Beetle: battle 71 shows its own monsters (Succubus), battle 68 plays with both fronts deployed; smoke test of all S2 battles on build 25: no crash, all render except battle 69 (S2's final battle, redesign planned). |
| 25 | **S2 sprite sheets bigger than S3's.** Five S2 battle sheets (and three of S1's) are larger than any S3 battle sheet, and the party's sprites overwrote their last sets (battle 202's Grewart group showed as stripes). Those sets now live on the cart. Engine findings for the teams go into the new `docs/ENGINE_NOTES.md` log (with `BATTLE_TABLES.md`: placement tables, sides, fronts, loss conditions; `EXP_PROMOTION.md`: who earns EXP, silent level-ups and promotions). | Beetle: battle 202's intro and battle phase draw correctly except one monster (Masked Priest); test_states.py 29/29. |
| 24 | **S2 battles play on the S3 engine.** The black screen after S2 battle intros was the scenario number: S3's engine reads game state +0x101/+0x102 (1/2/3 = whose story) all over, and a battle picks its force's placement table by it; S2 battles hold table 2 while the game said 3, so every turn ended at once with nothing drawn. Each bank now keeps its own leader/scenario bytes (S2: Medion, 2), and S3's "lose if Gracia falls" check reads the leader in S1/S2 banks. | Beetle: S2 battle 201 (dock) and 202 (after its intro) play: map, Medion's force, S2 enemies with S2 stats, combat cut-ins; test_states.py 28/28. S2-only monster sprites still show garbled (known, monster graphics). |
| 23 | **Scenario banks** (`docs/BANKS.md`): each scenario keeps its own scene numbers and event flags; portals (scene numbers 0x1C0+, `campaign.json`) cross between them; flags swap per bank except the shared system range 0x100–0x1FF (engine flag census); bank state saved with the game. **All 148 non-battle S2 scenes ported** as bank 2; **S2 battles run** with S2's monster stats and names (51 of 53 without a fault in the smoke test). `tools/build_unified.py` builds the whole test disc. | Beetle smoke test (`emu/smoke_scenes.py`): 148 S2 scenes entered from S3 through a portal, no crash, no missing file; test_states.py 24/24 (portal round trip with flags). |
| 22 | **First Scenario 2 content running on the S3 engine** (`docs/PORT_S2.md` §6–7). The S2 town of Balsamo (12 scenes: town, houses, shops, church, HQ) is ported by `tools/port/port_scenes.py`: retargeted code, S3-layout dialogue banks with renumbered message ids, MPD header converter, warps renumbered. SF3X adds loader thunks so ported scenes load their own files by S2 id (port map in the data file). | Beetle: the town's opening cutscene plays with correct S2 dialogue and portraits, walking/inspecting works, church and HQ load; every warp resolves to the right scene; test_states.py 22/22. |
| 14 | **Battle 2 hang fixed.** The end of every battle (won or lost) listed the force into a 60-entry stack buffer; with 60 members the list's end mark overwrote the return address (→ 0xFFFFAF92). Five callers (X002, X008 ×4) now get a capped list. Same latent bug in the PD. | Beetle from your state 5: boss defeated (victory scenes) and battle lost (church) both run on; build 13 crashes at the same point. |
| 15 | **Classes beyond 107** (`docs/CLASSES.md`). The game's class stays in record +0x78 (all rules unchanged); the class shown lives in +0x72 (proven unused). 27 name displays read it; names for 0x6B–0xFF come from `classes_ext.json`. 149 new ids available. | Beetle: battle HUD reads "Julian Swordmaster L5" with the test roster; test_states.py. |
| 21 | **Monster-look characters' specials** use the normal attack animation (their combat model is the monster's, without weapon-slot special animations), as monsters' new specials already did. | test_states.py 21/21. |
| 20 | **Item names/descriptions for items 300+** (they showed monster names: 0x51C + 300 = monster 0). `items_ext.json` items take `name`/`desc`; one names block (data file +0x40) now serves class, special and item names (13 + 13 item sites patched). | test_states.py 20/20; Beetle: the item list shows "Test Blade" with its description. |
| 19 | **Fix: names inside messages.** Builds 15–18 crashed when a battle message embedded a special's name (any special firing, incl. Critical Hit) or a class name (promotions): X003's nested message reader wasn't hooked. X033's cart copy moved to cart code (WRAM space). | test_states.py 19/19 incl. names in messages; Beetle: a monster fires a new special ("Test Wave": damage, sleep, name) and the battle carries on. |
| 18 | **More than 169 scenes**: the scene load table moves to the cart (game rows copied at boot + rows from `scenes_ext.json`); X002 reads it through one pointer, scene numbers are 16-bit. The 1300-file directory step moved into cart code (`cart/boot.c`). | Beetle: jumping to scene 169 (test row = copy of scene 5) loads Battle 2 exactly as scene 5. |
| 17 | **More than 1300 files** (`docs/DISC_BUDGET.md`): with a 4 MB cart, SF3X's boot re-reads the root directory into a 4096-entry table on the cart when the game's 1300 are full. | Beetle: 1406-entry test disc boots and loads file 1405; normal disc untouched. |
| 16 | **Specials 0x100–0x1FF** (`docs/SPECIALS.md` §6). Definitions + overrides (character/class, weapon item, monster) in `specials_ext.json`; five X013 hooks; names via the same text extension. | test_states.py 18/18; Beetle: the game picked special 0x100 through the hooks. |

Both new configs only contain placeholders marked `"test"` (test-roster builds only): classes
"Swordmaster" (Julian, P1) and "Oracle" (Gracia, P1); special "Test Wave" on Julian.

### Found on the way
- The "monsters can't use specials" crash was the nested-reader bug (fixed in 19). Remaining
  constraint for monsters and monster-look characters alike: an effect overlay that waits for an
  animation event the model's animation lacks stalls the combat scene (e.g. type 0 / Dimension on
  an archer's normal shot). The editor must test or flag effect/animation pairs.
- Weapon types: no real "family" tier in the engine (triangle/crit come from per-item fields);
  62 free type ids; a character can use at most 4 weapon types over the game
  (`docs/WEAPON_TYPES_AUDIT.md`). Elbesem Staff gets sword hit sparks (bug).
- Kill EXP uses the S1/S2 0x40 tier boundary (S3 bug). David's and Unoma's classes trip the
  Abdark/Colossus boss checks (S3 bug).
- Emulator harness: upgrading a state to another build now re-points GFS's cached directory and
  open file handles (otherwise files load from the old disc's sectors); `emu/make_image.py` builds
  test discs; `emu/nav.py` scripts inputs.

### In progress
- **S2 port:** flag/location census for the merged flag space, then the S2 overworld and battles
  (`docs/PORT_S2.md` §8).

### Waiting on you (none of it blocks)
- The class list (names, tiers, characters); the specials you want.
- Shining the Holy Ark disc image (music format check).
- Your in-game saves (S3 before the Remotest switch, S3 penultimate, S2 Kraken/final, S1 Titan).
- A battle save where a character with a new special can attack straight away, to see one fire.
