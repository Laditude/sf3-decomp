# SF3X reference (internal: not for publishing)

**Internal. Do not publish this file or copy it into a community release.** SF3X was an earlier cartridge-based
patch (another project, deprecated; nothing of it ships in SF3Sync's builds). These notes were moved out of
`ENGINE_NOTES.md` on 19 Nov 2026 so that the engine notes can be published; they are kept for reference only. The
engine facts they found stay in `ENGINE_NOTES.md`. Also here: the notes that named the translation patcher's
patches (the patch wizard's options), which the engine notes now leave out.

Entries are in the order of the old `ENGINE_NOTES.md`; each heading names the entry it came from.

## Moved from ENGINE_NOTES (19 Nov 2026)

### X011/X021's item icon table at 0x060F8CC0 (Memory map and modules)

- SF3X's patch (`patches/sf3x/dfr/X011.BIN.DFR`, `X021.BIN.DFR`, `X026.BIN.DFR`) re-aims X011's and X021's item icon table pointer (export slot 5, +0x3C, and the literal word: X011 +0x111C, X021 +0x10BC) at 0x060F8CC0, its 400-entry table in SF3X's work-RAM block, after loading. ENGINE_NOTES said until 19 Nov 2026 that the translated S3 disc does this; it doesn't: the translated discs' X011 / X021 equal the originals' at these words (corrected in 3161da2, `MODULES.md`, `RAM_SLACK.md`). 0x060F8CC0 lies inside the draw-job queue's room (0x060F6000-0x060F9DA7).

### SF3X's cartridge (4 MB, build 63): memory map

- **SF3X's cartridge (4 MB, build 63)**, cached addresses (0x22xxxxxx is the cache-through mirror):
  0x02400000 control; 0x02401000 persistent block (saved with the game, 32 KB: ext characters, force
  nibbles, item counters, bank state 0x6000-0x6930 incl. HP-per-level bonuses at 0x6040, force stores
  from 0x6910); 0x02409000 staged block of the last save read; 0x02411000 / 0x02421000 save scratch
  A / B (64 KB each); **0x02431000 the data file** (header, cart code linked at 0x02431200, tables;
  the room ends at 0x02450000: 124 KB, `src/sf3x.h STATIC_MAX`; up to 64 KB the boot reads it whole
  into work RAM 0x060A0000, larger in 64 KB pieces with 1ST's partial load 0x06012510, each only
  after GFS has finished with the file's handle: two reads of one file back to back hang the boot,
  as build 63's header-then-file read did on unified68, `cart/cdload.c`); 0x02450000 runtime area
  (Reserves lists and face work, 0x02462200 vars, 0x02464000 rows, 0x02465000 colour LUT);
  0x02470000 recolour cache (64 KB); 0x02480000 halved NPC portraits; 0x024A0000-0x02560000 face
  blobs; 0x02560000-0x02564000 small scratch (0x02560D00 last scene, 0x02560D04 new game pending,
  0x02560D10 carry-on answer, 0x02560D20/24 slot 67's caller PR and r15 (cart.h FACE_CTX), 0x02560D28 a fifth weapon type's
  weapon-level entry (cart.h WEAPON_SPARE, build 69), 0x02563C00
  save-slot banks); 0x02570000 item rows (512 x 24);
  0x02574000 music tables; **0x02580000 X033's copy** (character set-up and level-ups; build 63,
  before at 0x02442000 inside the data file's room); 0x02600000 battle sheet tail (512 KB);
  0x02710000-0x0273FFFF scenario banks 1-3's data files (64 KB each); 0x02766000 portrait load
  buffer; 0x02779000 decoded frame; 0x027E0000 scene table; 0x027F0000 the big GFS directory.
  0x02586000-0x0258AFFF the S1 bank's actor lists (5 x 0x1000, build 68; 0x800 in build 66,
  `cart/objects.c s1_list`). 0x0258B000-0x0258CD03 spells (build 70-73, `cart/spells.c`: rows, effect
  slots, icons, behaviour, presentation and after-hit ids), 0x0258CE00-0x0258CE03 its two variables. 0x025A0000-0x025A053F
  Battle Scenes off (build 85, `cart/skip.c`): the messages waiting for the map (16 + 32 x 10 words).
  Free: 0x0258CF00-0x0259FFFF and 0x025A0540-0x025FFFFF (X033's copy ends at 0x02585C90). 0x02680000-0x02689FFF banks 1-5's scene
  table copies (8 KB each, `cart/banks.c` BANK_TABLES), 0x0268A000-0x0268C93F the Gaiden carry-over's
  copy of the force (CARRY_SAVE, 60 x 0xB0), 0x0268D000-0x026F47FF the portrait maker's cache
  (`cart/facegen.c`: figure table, magic +0x300, directory +0x400, next +0x500; 40 slots of 0x2800 from
  0x0268E000, then MON_SLOT, a monster's made portrait); 0x0268CA00-0x0268CBB7 the bank's per-front maps
  (build 79, banks.c FRONTS). Build 78 moved that cache from 0x02700000,
  where slots 6 on overwrote the banks' data files (0x02710000 on, loaded only at boot). Free:
  0x026F4800-0x0270FFFF.

### Unit records

- SF3X keeps characters 60–126 on the cartridge (`patches/sf3x/ROSTER.md`).

- Record +0x72 is SF3X's "class shown" (`CLASSES.md`).

### Force membership

- SF3X keeps the force nibbles of ids 60–126 on the cart.

### Scenario number, active force and leader

- SF3X build 24 keeps these bytes per scenario bank (`BANKS.md`).

### Combat backdrop layer

- SF3X build 59 sets map header bit 0x08 in RAM for S1 battles (`x006_map_view`).

### Map header flags across discs

- SF3X sets map header bit 0x08 for S1 battles only (`x006_map_view`).

- SF3X leaves byte 1 bit 0x02 of S1 maps as it is (toggling it changed nothing).

### S2's monster -> model

- The S2 bank used S3's monster -> model pairs before SF3X build 35.

### Monster recruits: deployment

- SF3X build 46 counts every member of Medion's force for the room (X019 0x060A0E68).

### Who earns EXP

- SF3X widens S3's id check (X013 0x06081474) for its extension characters.

### Silent promotion

- SF3X's set-class hook also writes +0x72.

### The church's decision for every character (sh2emu, 20 Oct 2026)

- (verified in sh2emu, 20 Oct 2026) **The church's decision for every character** matches the roster
  check's model (`tools_roster.py` promotion_path): `emu/church_check.py` puts the built X024 in a
  saved state and calls SF3X hook 9 for each of the 121 characters with a starting class (59 from
  S3's starting kit rows, 62 extension characters) at level 20 with flag 0x15F set, 276 calls. X024's
  own code keys the second promotion by (character, class) only; the cart's adds "any row with the
  class" for extension characters. Every class reached has its own stats row.

### Stats rows

- SF3X's `sf3x_stats_find` gives an extension character its base's row of the same tier.

- SF3X build 81 copies the PD's Jane rows in (`tools/fixes` pd_jane).

### Text parameters

- SF3X's class names are message 0xB00 + class.

### The church's promotion flow

- SF3X hooks X024 export 7 as its hook 9.

### Party sprite sets

- SF3X build 25 moves the party's frames to the cart (`cart/banks.c` chr_register).

### Items, build 37 (Work RAM and other October findings)

- (verified) **Items, build 37:** getItem (X002 0x0602BC48) jumps to a stub in the X001 block
  (0x060F8000 since SF3X build 82; 0x060F6700 before); the stub reads 512 rows of 24 bytes on the
  cartridge (0x02570000) once sf3x_boot has filled them (rows word at stub + 0x28), X002's own 300 rows
  before that (the game-state reset looks items up before X001's entry) or without a cartridge. Icon
  offsets: 512 x 4 at stub + 0x40 (0x060F8040; 0x060F6740 before). Item 0 is
  the empty slot (inventory words 0), so 511 items. The extended-item index builder (0x0602C0B4)
  scans rows 0..299 only. The depot and "deals" counters (X002 0x0602C140 get / 0x0602C1A0 set:
  4-bit packed per id, byte counters for flagged items from index 0x96, 256-byte arrays) reject ids
  above 0x12B. Build 38: X002's six wrappers (deals add/get/remove 0x0602C220/0x0602C270/0x0602C2C4,
  storage add/get/remove 0x0602C2F8/0x0602C32C/0x0602C38C) are the only callers; their literals now
  go to cart/force.c item_count_get/_set, which keep 4-bit counters for items 300+ per store.

### Titan (the translation patcher)

- The translation patcher's "Titan defeatable with Orb" patch removes the US Orb code's Titan skip (S1).

### Titan

- SF3X build 40 hooks S3's empty Titan call (cart/rules.c x013_after_hit).

### Shops

- SF3X build 39 points X023's shop-table literal at a cart copy filled per bank (cart/banks.c shops_sync).

### Ruins, per scenario

- SF3X build 47 fixed the ported ruins floors' per-stage rewards (0x0605E404/5A0/73C).

### GFS root re-read race (SF3X's boot)

- (verified) **GFS root re-read race:** cart/boot.c big_directory's GFS_LOAD_ROOT (1ST 0x0601A8C8 ->
  0x0601AF20) returns -1 without a GFS error when called right after the data file read on some
  timings (build 37's WRAM code layout hit it on every cold boot; build 36 never): every file past
  1300 then waits forever (the bank data load at boot hung). Retrying after a short pause works.
  **(verified 14 Oct 2026) It can also hang inside GFS for good:** 1ST's CD queue processor
  (0x06011CA0) runs from the VBlank handler and sends CD commands of its own on every pass (buffer
  status through 0x0601A51C / 0x0601B2D0, Get Buffer Size 0x50), unless the queue's lock word
  0x06021548 is set (it returns at once; 1ST's enqueue 0x06012238 sets it over its own GFS open and
  close). One of those commands landing inside the main thread's directory read breaks its command
  handshake: the read stops part way (one PVD sector, or 14-36 of the root's 62 sectors, left in a
  partition) and GFS polls the status (0x0601B9E8) forever. Timing decides: the user's unified54 boot
  after a console reset; headless, 4 of 240 reset timings on unified54 (two of the user's mid-game
  states, reset 0-119 frames later; scratch `resetrepro.py`). Closing the queue's open files before
  the read made it worse (6 of 22: they aren't the cause). Build 56 holds the lock over the read:
  0 of the same 240. Rule: **main-thread GFS calls from SF3X code must hold 0x06021548.**

### Stacks

- SF3X's work-RAM code sat just below the matrix stack at 0x060F9300-0x060F9D6A before its build 82 (then 0x060F8840-0x060F9CF4); the draw-job queue grows into that space.

### Story outcomes: debug mode (the translation patcher)

- Builds with the translation patcher's "Enable Debug Mode" patch beep while battles load (the flag 0x06023A10 makes the battle load play effect 0x200 once per unit placed).

### Voice clips

- A ported scene passing S1's voice id streamed S3's file 0x145 and waited for good (a test save, unified56); SF3X build 57 maps the id (port thunk 7).

### X032's save slots

- so SF3Sync's bank saves showed S3 places and "Scenario 3";
  `cart/save.c sf3x_slot_draw` (hook 71) points the two literals at the bank's place names (virtual
  messages 0x1300 + 0x100 (bank - 1) + scene from the bank data file, `src/sf3x.c bank_place`) and
  "1" / "2" / "PD" for the call.

### Scene messages

- Message ids from 0xB00 are SF3X virtual names
  (`src/sf3x.c virtual_name`): a scene's messages must stay below (S3's banks leave a few hundred; build
  check).

### Item stat pairs and placement

- SF3X's stat type 0x20 (HP per level) hooks X012's placement there (pool word 0x06075130, `cart/battle.c`).

### CBPnn.CHP (the translation patcher)

- The translation patcher's "Rogan Sprite Fix" rewrites the character id at the start of CBP41's sets (0x36 in S3).

### SGL polygon limit

- SF3X set 1ST's polygon-limit constant (word 0x06010152) to 1000; build 44 went back to S3's 1500 (the same frames at both, pixel-identical).

- In that test SF3X's block (above 0x060F6000) was never written.

### The draw-job queue in X1DESU02 and SF3X's block (26 Oct 2026)

- (verified, 26 Oct 2026) **The draw-job queue reaches 0x060F6E40 in S3's own X1DESU02** (scene 127,
  Destonia's tower top, entry 4; 35,864 bytes, peak at one camera view about 75 frames in), past X001
  (boot only) into what was SF3X's block: the getItem stub (0x060F6700) and icon offsets were
  overwritten every frame there, and the next item lookup (X012 deployment 0x06074FB8 ->
  X002 0x0602A1EC -> stub) ran into data: undefined instruction at 0x060F6700, 1ST's handler loop
  0x06010632 (the user's unified127 hang entering S3 battle 3, state40). In the original game the space
  from X001 to SGL's matrix stack (0x060F6000-0x060F9DA8: X001 is boot-only, 0x060F7000+ holds only
  1ST's stack-depth markers 0x19670704 every 0x100) is room the queue can grow into: about 48 KB
  from 0x060EE228. SF3X build 82 moves its block to the top of that space (stub 0x060F8000, code
  0x060F8840-0x060F9CF4), 4.5 KB above the measured peak; in state39's 1200 frames nothing writes
  there. Queue peaks of the user's other 38 unified127 states: at most 20 KB. Robust fix still open: SF3X's
  runtime on the cartridge, the X001 block boot-only (`BUGS_AND_FIXES.md`). (Corrected 17 Nov 2026: the queue does
  reach the top of this space, so none of 0x060F6000-0x060F9DA7 is free for other data: "The draw-job queue
  overflows in a battle cutscene" below, `RAM_SLACK.md`.)

- No battle's queue reached 0x060F6700 (SF3X's old block) in the 151-battle survey (26 Oct 2026).

### Character sprite sets (the translation patcher)

- The translation patcher's "Rogan Sprite Fix" rewrites that id in CBP41's sets.

### Dialogue faces beyond 300 (SF3X build 31)

- (verified) **Dialogue faces beyond 300** (SF3X build 31, `cart/faces.c`): X022 reads its face table
  (0x060765B0, 300 x 12 bytes) through four literals (0x06073D60, 0x06074C30, 0x06074CB4,
  0x06074D3C) and refuses faces above 299 in four functions (limit words 0x0607391A, 0x06074C2A,
  0x06074CB0, 0x06074D36: the dialogue face routine 0x0607388C, the loads 0x06074BB4 / 0x06074CC0 and
  slot 98 0x06074C44, which returns -3 out of range, -1 no file). With the cartridge they point at a
  512-entry table on the cart after every X022 load; extension character c's face at tier t is
  300 + 66 t + (c - 61) (`characters_ext.json` 'dialogue_faces').

### X014's combat scenery

- SF3X sets X014's scenery and model tables from X014's scenery lookup (0x06090468).

### NPC portraits in battle cutscenes (SF3X build 67)

- (code + Beetle, 15 Oct 2026; build 67) **NPC portraits in battle cutscenes.** X002 slot 67 looks an
  actor 61+ up itself (0x0602B998 -> the X007/X008 export 0x0605450C) and keys the face on the object's
  sprite data (+0x58 -> +0x22) when its +0x5C low nibble is 1. In battle SF3X keeps cutscene actors in
  its own table (`cart/objects.c`, build 7) and hands them out only to requests it traces back to a
  scene through X022's frames (objroute.json); slot 67's call came from X002 and got the unit table's
  empty entry, so **every NPC speaker in a battle cutscene had no portrait** (S2 X1BTL202's opening,
  S3's battles alike). Build 67 walks out of slot 67's frame (PR at sp + 0, 20 bytes) and SF3X's own
  slot-67 hook (its entry in `cart/hooks.s` notes the caller's PR and r15), and objroute.json lists
  X022's portrait functions (slots 16, 20, 21, 22, 23: `tools/survey/x022graph.py` treats slot 67 as a
  lookup). Checked with S2 battle 2: Spiriel, the masked monk and Grantack now speak with portraits;
  generic soldiers (no face key) without, as before.

### Face -> file

- SF3X build 29 gives a ported bank its own face numbering (`PORT_S2.md` §13, `cart/faces.c`).

### Scene changes

- SF3X hooks X002 70 (prefetch_exit) separately: `scene_prefetch`.

### Ported scenes' module loads through the cart's thunks (27 Oct, 11 Nov 2026)

- (code, 27 Oct 2026) Ported scenes load modules through the cart's thunks at 0x02431200 + 8 x (8 x source +
  loader) with the source disc's file ids: S1 X023 0x15D, X026 0x15F, X033 0x162; S2 X023 0x174, X025 0x176,
  X026 0x177, X033 0x17A; PD X023 0x19B, X025 0x19D, X026 0x19E, X027 0x19F, X033 0x1A2.
- (code, 11 Nov 2026; `tools/decomp/unthunk.py`, `SCENARIO_BANKS.md` §9) Two port bugs in those thunk calls:
  - `port_scenes.py`'s `redirect_loads` turns every literal 0x060C0100 into the voice thunk (X039's export 0 is at
    its base). That includes three load destinations: PD X1ENDING 0x0605F8E8 and X1SEWIN 0x0605E32C/0x0605E944,
    where the PD's disc has 0x060C0100. So the ported scenes load file 0x1A4 to cartridge 0x024312B8, over SF3X's
    scene API (X1SEWIN's recorded fault from cart code 0x0243677C fits).
  - Eight calls pass X002 export 6's chapter file, an S3-numbered id (0x2CA/0x2CB), through the source disc's map:
    S1 X1DREAM, X1OPMOV; PD X1DREAM (2), X1F3BKUP, X1BTLPRE, X1OPMOV, X1OPPREM. S1's map makes 0x2CB 0xA04, the
    PD's 0x3CD, so their 0x800-byte window palettes come from other files.

### Actor numbering differs from S3's (S1)

- SF3X (build 66) hands
  the game, in the S1 bank only, a copy of each list without the NPC records whose condition fails
  (`cart/objects.c s1_list`, hooks `x008_place` and `x007_place`): S3 then numbers it as S1 did, and
  the copy lasts as long as the game keeps the list.

### The location banner

- In the S1 bank this showed S3's place for the same scene number ("Destonia Factory" in Saraband,
  the user). SF3X build 67 sets the literal to 0x1600 and `src/sf3x.c virtual_name` gives 0x1600 +
  scene the current bank's place name (`bank_place`, the same table the save slots use), or S3's
  own 0x20A + scene in bank 0 and for scene numbers past 0xFF (build 68; test_states 45). Checked
  on unified83 (flag set by hand, Saraband -> scene 48): "Saraband Indoors 1".

### Spell levels 3-4

- SF3X build 52 fixed Confuse's level test (0x06085458).

### Spell ids past 0x49

- SF3X builds 70-71 patched X012's two 0x04D2 frame offsets to 0x1900, so every AI spell decision wrote 16 bits ~5 KB above its frame; build 72 restores them (test_states 49 checks).

- X012's two id sets see the spell's own id, not SF3X build 71's behaviour id.

- SF3X build 70 (`cart/spells.c`, `spells_ext.json`) moves the first three to the cartridge (0x0258B000)
  and the names and descriptions to virtual 0x1900 / 0x1A00 + id. Verified in Beetle (16 Oct 2026): new
  ids cast by the AI and through the menu at levels 3-4 (summons, shared-slot animations, amalgams of one
  spell's record with another's animation), with the right MP, damage, names, icons and descriptions.
  Sweep of every code module (1ST, X001-X049, 44 scene modules; 16 Oct 2026, after build 71): no code
  or data still points at the old records

### Spell effects keyed by id

- The cast set-up's id tests (Fake Charm, Blessing, Shining) are not reached by SF3X's behaviour ids.

### Spell effects keyed by id: SF3X build 71's behaviour ids

- SF3X build 71 (`cart/spells.c` as_behaviour): every spell has a behaviour id (cart 0x0258CB04, u8 x 256;
a game spell's own id; a new spell's clone's, or spells_ext.json "behaviour"). The four handlers are
hooked: for a new spell, 0x06087E8A holds the behaviour id and that id's record slot holds the new
spell's record while the handler runs, then both are put back. Verified in Beetle (unified90): Mend
(Heal's behaviour) and Sanctuary (Aura's) heal 17 HP at L1 and ~286 at L4 (power 0xFF), Heal / Aura
unchanged (13 / 12, 285 / 286).

### Spell damage per target

- Build 75: 0x06083D44 (one caller,
  pool word 0x06084334) is hooked to read a per-spell flag (cart SPELL_AFTER bit 7; the game's list
  by default, a new spell its behaviour's), so any spell can split (Beetle, unified96: Mass Drain
  L3, power 40, 17 + 14 on two 200-HP monks, 30 HP drained).

### Status AI: SF3X build 76

- SF3X build 76
  (cart/ai_status.c): stub 34 by default runs the same rule (by behaviour id; plus a silenced caster
  doesn't try, immune and empty-level skips, no zero-target casts), and each monster that knows such a
  spell and has no kind-5 slot gets its last slot made kind 5 at load (X012 0x0607534C, pool words
  0x0607501C and export 0x06070350). Option: spells_ext.json "status_ai" (spell block +0x1D04 bit 0).
  Beetle (unified97/98): S3 test battle (scene 6), every monster given Sleep / Slow / Confuse and a kind-5
  slot: Sleep, then Slow, then Confuse landed on Synbios (+0x9E 2, +0x9D -3, +0x9F 2), each caster passing
  over what the target already had; no fault in 50000 frames. Real data, AI vs AI, no fault in 40000 frames
  each: S1 battle 113 (its Master Mages got the slot: 01 01 01 01 01 05), S2 battle 218 (Masked Mages got
  it; they are reserves that never entered), S3 battle 320 (the Chimeras' own slot; counters at cart
  0x0258CE04: 4 calls in 24000 frames, each with no cast square in reach, so no cast). Test counters
  (cart/ai_status.c AI_COUNT): calls, scene stub, off/silenced, no spell, no hostile, no square, casts.

### Spell presentation

- Build 73 looks both up as the spell's presentation id (spells_ext.json "animation"), and levels 3-4
    of a spell the table lists only to L2 take L2's code (cart/spells.c spell_fxcode, snap).

### Status functions the monster specials use

- Build 73 offers these as after-hit statuses
    (spells_ext.json "after"; cart/spells.c spell_hit wraps the per-target hit 0x0608443C).

### Drain levels 3-4

- Build 73: Drain L3 = the L1 path
    at L3's power, L4 = L1 then L2 (skipped for a target without MP, as the game's L2 says 'no effect').

### *Meat heals nothing

- SF3X build 74 makes *Meat (0x2B) behave as *Heal (0x16): +5.

### Summon creatures

- SF3X build 70's L3/L4 casts of the summons' copies played without faults (unified89).

### Spell tables by scenario

- On SF3X builds 70+ the PD's casts of spells 74-76 read spell 0's row / the test spells.

### Talk tables switched by story stage

- The port renumbered only slot 1's talk table until unified84, so the others showed "?".

### SF3X hook table (build 42)

- Up to 128 hooks (`src/hooklist.py` MAX_HOOKS; a thunk is `bra hook_common; mov #k,r0`, k <= 127).
  `hook_common` (src/wrap.s) takes hooks 0-63 from the data file's table at +0x100 (it ends where the
  cart code starts, +0x200, a fixed address scenes link against) and hooks 64+ from a second table
  whose address - 0x100 is at data file +0xEC, so r0 stays 4 x k on both paths (`cart_event` reads
  it). Each hook costs 8 bytes of WRAM (thunk + fallback); the WRAM region has ~8 KB free.

### Party (X002 resize)

- SF3X makes X002's resize (slot 26) trim only (branch at 0x0602A872 to the end).

### Party (X026)

- SF3X refuses A on the
  actual leader's cell (game state +0x100) the same way, and `leader_active` (force.c) puts a benched
  leader back through slot 24 when the Reserves screen opens and before a force deploys.

### Boss rule

- SF3X adds the boss id test in place in both.

### Hit sparks

- Since SF3X build 42 hit-spark class 2 tests types 0x3C-0x3F by `type >> 2 == 15`.

### Scene loop rows

- SF3X's portals change the scene number inside slot 1 and leave a matching row at the old number: cart/banks.c portal_rows (BANKS.md).

### Per-front maps

- Before build 79 S3's table served every bank:
  S1's and S2's row 31 battles (scenario bytes 1 and 2) loaded BTLA8 with S3's sheet and music, S1 114/117
  and S2 203/209/214's ruins fronts S3's ruins maps, and the other ruins fronts kept their main map.

- Now `cart/banks.c fronts_load` (bank boot, apply, switch) copies the bank's table (data file +0xD4,
  `build_sf3x.py fronts_block`, from port_scenes.py "fronts" with the maps added to the bank's files) to
  0x0268CA00 (11 entries; unused ones never match) and points X002 at it (bound 10); a bank not in the
  block (bank 0) gets S3's back. Checked: S1/S2 row 31 their own maps; S2 row 9 force 4 ZOKU01 (S2's);
  S1 row 19 force 4 SHIEF3; back in bank 0 S3's table.

### X013's action variables

- SF3X's cart code names the first of X013's action variables (0x06087E78 on).

### X011's item icon table

- SF3X's patch rewrites X011's literal word +0x111C (and X021's +0x10BC) with its own item icon table (word 5) after loading; ENGINE_NOTES said the translated disc did (corrected 19 Nov 2026, `MODULES.md`).

### X023's shop lists

- SF3X points X023's shop-list literal (0x0607AF70) at copies.

### X024 export 7

- SF3X hooks X024 export 7 through its slot 0x0028C054.

### The 68000 sound driver

- SF3X build 51 plays StHA's songs and tone banks on SF3's driver.

### Titan's thresholds

- SF3X's port of S1's Titan checks the flags and both thresholds.

### EXP and gold (X014)

- SF3X's X014 EXP step treats ids up to 126 as characters.

### Battle Scenes off

- SF3X build 85's `x014_scene` flushes the load queue and queues the map's files as the combat scene does.

### The queue's stall inside a combat scene

- SF3X's watchdog (build 55, `cart/boot.c cd_queue_tick`) closes the read-ahead-only files after 30 paused frames.

### Battle Scenes off (SF3X build 85, `cart/skip.c`)

- **Battle Scenes off** (SF3X build 85, `cart/skip.c`): with game state +0xFD = 0 the hook `x007_scene_prep`
  leaves the read-ahead out, and `x014_scene` takes X007's scene call: it goes through the script itself and does
  each command's game changes as above, level-ups through SF3X's cartridge copy of X033 (0x02580D2C, 0x02580DD8,
  so no disc read), and ends as the scene does (the load queue flushed, the map's files queued). X007's
  change-over still runs, so an action is about 2 seconds of black instead of about 10 of
  scene. Messages can't show in the dark (X003's message window waits for ever there), so they wait in a list until
  `x007_scene_back` (X007's call of 0x060568B0 at 0x0605AB28) has the map back, and show then in the map's window
  (X003 export 14, as X013's turn-start messages). `emu/skip_test.py` checks that each action's game state is the
  same as with the scene (a level-up's random stat gains can differ: the scene draws random numbers for its
  effects first) and that whole battles go on with the scenes off.

### The options menu: sound output

- SF3X build 85 makes the four always stereo and uses +0xFD for Battle Scenes (new games: 1, On).

### 0x060F7600-0x060F83FF in the test saves

- SF3X's code and data fill 0x060F7600-0x060F83FF in `GS-9203_V1.001.state`, `.state1`-`.state3` and every `b10` state (SF3X images).
