# Porting Scenario 1 (started 12 Oct 2026)

Scenario 1 (US release MK-81383 V1.001, the translated disc in `tools/text/x5lib.py` DISCS) becomes
scenario bank 1, as S2 became bank 2 (`PORT_S2.md`). S1's engine is older than S2's and differs more
from S3's: scene files load elsewhere, their headers differ, warps live in X002, battles use bigger
tables, and some engine functions S1's scenes call are gone from S3. Background: `S1_S2_GAPS.md`,
`PORTING_S1_S2.md`.

## 1. Character ids (decided 12 Oct 2026: option A)

S1 numbers its party as S3 does (Synbios's force 0x00-0x13, and the S2/S3 characters it shares:
Gracia 0x1F, Rogan, Edmund, Honesty, Produn, Spiriel, Jane). It gives 26 ids that S3 assigns to party
members (mostly Medion's force) to its own people. The census (`s1census`, all 169 scene files and 82
dialogue banks; S1 calls translated to S3 slots):

| Use | Ids |
|---|---|
| Names in dialogue only (code 0x11) | 0x19 Conrad, 0x1C Tristus, 0x1D Margaret, 0x1E Algernon, 0x20 Wilmer, 0x21 Braff, 0x22 Garvin, 0x26 Bulzome, 0x27 Saraband, 0x28 Elbesem, 0x2B Imperial, 0x2C Republic, 0x2D Empire, 0x2E Malorie, 0x2F Flagard, 0x30 Palsis, 0x34 Vandal |
| Cutscene actors | 0x18 Benetram (X1ASPI_H, X1END3, X1Z_AS), 0x39 "PC58" (the same three files), 0x23 Titan and 0x25 Domaric (X1CHOU00 actor list) |
| Battle units | none: S1's 43 battle tables place only Synbios's force as guests (0x04, 0x06, 0x07, 0x0A, 0x12) |
| Unused | 0x33 PC52, 0x36-0x38 PC55-57, 0x3A PC59 |

Decision (the owner): **each story character gets its own id**, never one of S3's party ids, so every
character keeps one id across scenarios. Renumbering S3's Medion force instead was considered and
rejected: ids 0-59 are the engine's characters (cutscene actors, portraits by id, force values,
menus); Medion's force appears throughout S3 and S2 (Medion's name alone 3,686 times in S2's text)
and the working S2 port uses the same ids.

Plan (A1, chosen 12 Oct 2026):
- Names in dialogue: the port writes S1's names out as text (`charmap.name_codes`, as for S2).
- The four cutscene actors keep their S1 numbers as **actor handles inside S1's own scenes** only:
  there they have no record, force value or battle role (Benetram is a portrait-only speaker, never
  placed; PC58, Titan and Domaric are placed figures with no portrait that never speak). Their looks
  are S1's in bank 1: Benetram's lines use S1's portrait (bank data version 5 actor faces: actor 0x18
  -> bank face 169 = S1 KAO024.DAT; checked in Beetle: "I guess a lot has happened since I left the
  Synbios army." shows it, where S3's face 0x18 is Waltz). No character record is shared.
- **Status (12 Oct 2026): done.** Placed figures take their sprite from the scene's sprite sheet by
  code (X005 slot 2 creates the object with the code as its sprite key; S1's sheets carry 0x39 in
  XASPI_H, XEND3 and XLAST1.CHR), so bank 1 shows S1's PC58 with no change: in X1ASPI_H's opening
  cutscene the figure that walks in matches native S1. Titan (0x23) and Domaric (0x25) appear only in
  X1CHOU00, a test town whose sheet (XTOWNTST.CHR) has neither, so S1 never showed them either.
- **Rechecked against the roster (13 Oct 2026): no remap needed.** Every use of 0x18 and 0x39 in the
  retargeted X1ASPI_H, X1END3 and X1Z_AS is an X022 actor call (say 19 ×10 for 0x18; actor_get 28,
  scripts 30/32, walk 33/34, set_pos 35, anim 36/37, boing 40, turns 42/43/44, script_tgt 83) or a code in
  an actor list (0x39 ×3); none is an X002 record, force or item call, so S3's Waltz (0x18) and Turk
  (0x39) are never read or written. The sprite comes from the scene sheet by code: S1's 0x39 sheet
  sprite is a blue-haired swordsman with a blue cloak (XASPI_H, XEND3, XLAST1.CHR). X1END3 also places
  Medion's team (0x14-0x17), which S1 numbers as S3 does. X1END3's 0x18 calls name an actor no list
  places (native S1 behaves the same). The roster's ids for S1's story characters (Benetram 99, Palsis
  94, Wilmer 106, Braff 105, Garvin 61, Domaric 115) are for new content where they fight, join or
  speak in compiled scenes.
- Extension characters as cutscene speakers and actors (A2) are not needed for S1's scenes, but new
  content needs them (recruitment scenes for monster-based characters, episodes led by Varlant or
  Spiriel): to be built with the scene compiler.
- Story characters that later fight or join (and S1/S2's shared ones: Garvin and Domaric are S1
  0x22/0x25 and S2 0x2F/0x2E) get SF3X extension ids (60-126), one per character for all scenarios.

## 2. Scene file layout (`tools/port/s1layout.py`)

- S1 loads scene files at **0x0605F000** (S3 0x0605E000).
- **Field header: 7 slots** (0 init, 1 talk table, 2 actor placement, 3 entry points, 4 scene-start
  event, 5/6 object lookup). S3 has 9: it adds warps (slot 2) and place names (slot 8). Found by the
  header offsets each engine module reads (S1: +0x18 by X008/X012, +0x24 X007/X008 …).
- **Warps**: one table in S1's X002 (0x0602DBB8, 785 words, 154 sections headed by the scene number),
  read by S1's resolver 0x0602A630, which is S3's 0x0602C6F8 with the table pointer taken from X002
  instead of the scene header. Same word format.
- **Battle header: 31 slots**, battle tables through +0x18 (S3 +0x24), up to 72 units (S3 52).
- Scene table: S1 X002 offset 0x47A4, 173 rows in S3's 16-byte layout.

The converter builds S3's header, then the scene's warp sections and an empty place-name list, then
S1's body; every pointer into the scene (code literals, data words, header slots by number) moves
with it (−0xFE0 or so; the scene's work memory past its end keeps its place relative to the body).
All 133 field scenes convert (13,153 code literals and 7,299 data words relocated); battles (35
files) not yet. Output: `WORK/S1/X1S3`, which `retarget.py --src S1` reads.

## 3. Engine references (`retarget.py --src S1`, `xlate_S1_S3.json`)

S1 → S3 address map: S1's X002 loads at 0x06028800 (S3 0x0602A000), X003 0x06034B00 (0x06036800),
X005 0x0603DC00 (0x0603C900), X007/X008 0x06056000 (0x06054500); X022 renumbers 66 of its 90 slots.
Of 23,043 engine references in the 133 field scenes, 22,701 map (98.5%). The rest are S1 engine
functions and data S3 no longer has:

| S1 reference | Uses | What it is |
|---|---|---|
| X005 slot 5 (0x0603ED48) | 136 calls, every field scene | set an object's script: obj+0 = script, clears +4, +95, +99, +100 (and the sprite's +67) |
| X008 slot 18 (0x0605B700) | 50 calls, 18 scenes | — |
| X008 slot 21 (0x060574D4) | 14 | load character c's field sprite (r5 = 0: at once, 1: into 0x002E8000 with a callback); churches reload the leader's after a promotion. **= S3 X008 0x060559E4** (unexported; S3's scene start loads the leader with it): native mapping |
| X008 slot 10 (data, 0x0605C250) | 11 | an X008 table scenes read (sprite file streaming) |
| X002 slot 73 (0x0602A27C) | 16 | — |
| X024 slot 5 | 13 | — |
| X022 slot 11 (0x0607082C) | 11 | — |
| X003 slot 10 (0x060357CC) | 10 | allocate a cleared 48-byte display record (VDP1 sprite/window: the caller fills +8..+46, then X003 slot 11 links it; slot 11 is byte-identical on S1 and S3) or 0; S1 takes it from a ring of 256 in its X003 data (0x0603A360). X1MY_BAR, X1MY_RM, X1MY_RM2, X1RINOIN, X1SHOP_T, two calls each. **= S3 X003 slot 10** (0x0603757C: the same contract over a free list; the code differs, so the address map gave none): native mapping |
| 1ST 0x06011B68 | 22 (low confidence) | — |

**Transplants** (`tools/port/transplant.py`): such functions are copied from S1's module into the
bank's cartridge data with their own references translated (and callees with no S3 counterpart
copied too). All of the above are small leaf functions without branches out of their code (22-164
bytes; 648 bytes together). Still to map by hand: the S1 engine data some of them touch (X008 work
memory 0x0605C660 and 0x0605E400, a low-RAM buffer at 0x002E8000, an X003 reference).

## 4. Port (`port_scenes.py --src S1`)

S1 source settings: scene table above, current-message global 0x06022144, system window X003 slot
14 (0x06034BA8), monster names from bank string 0x44A (142 monsters), character names at 0x137 in
every bank (no X5JINMEI), loader thunk source 1, prefix `_S`, bank 1. Faces: S1's X022 table
0x060755BC (256 entries, characters below 120, NPC faces from 120) and NPC table X002 0x0602B20C,
through the bank face numbering of `PORT_S2.md` §13. Battles, monster stats and S1's MPD format are
not handled yet.

## 4b. Smoke test (`emu/smoke_scenes.py`, test portal 0x1C8 = a quiet S1 room)

- First run from portal 0x1C7 (Aspia hall) was invalid: the hall's opening cutscene holds off scene
  changes, so every scene showed the hall. Portal 0x1C8 lands in X1BAL_1 (empty start event).
- 137 rows: 91 ran, 46 faulted. 43 faults were S1's streaming maps (models in chunk 1 without
  flag 0x80, `ENGINE_NOTES.md` map files): first fixed by setting 0x80, which was wrong (§4c);
  now the table moves to chunk 20 (`mpd.model_chunk`, 40 maps).
- **Correction (stricter check):** the smoke test counted a scene as running when the CPU had left
  the 1ST error loops, but 16 S1 rows had run into invalid memory without an exception (PC
  0x000000D3, 0xDEF70618 …, scene numbers corrupted). `smoke_scenes.py` now fails a PC outside work
  RAM / cart and a scene number that changed by itself. True count: **116 run, 5 fault, 16 run away**:
  X1TWN108, X1TWN08B, X1BTL019, X1BOCHI, X1YAKA3, X1YAKA4, X1FURAIN, X1CHOU00, X1INKA00,
  X1SHIEF2/3/4, X1SAMPLE (3 rows, S1's test scene), plus X1SHIEF1 faulting. Object-script VM checked:
  29 of S1's 47 opcodes map to the same handler, 15 share the unused-opcode handler on both
  discs, opcodes 0, 29 and 31 have handlers the map could not pair (to read).
- Before that correction: 133 of 137 run. The 4 faults:
  - X1ENDING (S1's ending sequence: loads battle and ending modules, calls a 1ST function S3 lacks).
    Not needed as is: the campaign continues past S1's ending; parked with the opening and dream.
    **Runs since 13 Oct 2026:** the "missing" function is S3's 0x0601700C (register a callback with
    interrupts masked; S1 0x06017660 calls set_imask where S3 inlines it), and S1's CD status query
    0x0601A9EC is S3's 0x0601B2D0 (retarget had picked 0x0601DCCC by its first 16 bytes; X1DREAM,
    X1LOGO and X1SAMPLE use it too). Both are hand mappings for S1 only (`xlate.py` MANUAL_SRC). Its 32
    movies play one generated placeholder (`DISC_BUDGET.md`); the credits run and the scene hands
    over to X1AS_OKU (scene 125) at 440 s.
  - X1BALSA (Balsamo): **the engines number actors differently** (corrected 15 Oct 2026, fixed in
    build 66). The start event plays the first-visit cutscene while flag 0x400 is clear; it moves
    actor 73. S1 numbers only the actors it places: with 0x408 clear (it is set by this same start
    event, and only once X1BAL_3 has set 0x407) actor 73 is the record with code 0x52 at (912, 560).
    S3 numbers every record, so its actor 73 was the 13th record (cond 0x1408), not placed: X022
    actor_get's dummy object, a fault. Earlier read as "blank story flags" (the smoke test); the S1
    story run hit it with S1's own flags. `ENGINE_NOTES.md` S1 engine, actor numbering.
  - X1BTL114 (battle 14) faulted after its victory (S1 story run, 15 Oct 2026): when Julian leaves,
    the scene puts his items in the depot through S1's X002 slot 73 (0x06028B6C, byte counters at
    0x0602F5F0), which the translation had no counterpart for, so the literal stayed S1's (X1BTL128
    too). Slots 73/75 are now mapped by hand to S3's (`xlate.py` MANUAL_SRC, as S2's): build 66
    retarget. Ten more scenes (shops, churches, X1BAKA...) had called a transplanted copy of S1's
    slot 73 on S1's byte layout; they now use S3's depot as well. Unmapped calls still left in the
    ported files: only X1TANIDA's (six S1 1ST functions without a counterpart; no warp leads to row
    112, a developer scene) and X039's voice-clip slot 2 (0x060C0118, the same address on S3).
  - Battle 2 (X1BTL102): recruiting Hayward by talking hung the game, and his and some force
    members' map sprites flickered through other sheets' sprites (the owner, unified80). The scene calls a
    transplant of S1 X007 slot 20 (refresh a unit's map sprite), which reads S1's per-character
    sprite-set table 0x0605E658; the votes had translated it to 0x0605DCC0, 16 bytes before S3's unit
    table, so Hayward's entry was Synbios's map object, registered as a sprite sheet: X005
    0x0603D194 relocated its "frame lists" through memory (flicker) and could run away (hang). S3's
    table is 0x0605D840 (X007 0x06054DB4 registers it), 60 characters then 16 more at +0xF0 as S1's:
    `xlate.py` RAM_MANUAL (build 67 port).
  - Portraits (S1 story run review, 15 Oct 2026): S1's X022 slot 18 (say_keep) had been paired with
    S3's slot 25 say_face_keep (similar, 0.6), whose face argument r6 S1 never sets: 39 lines, the
    ones before a Yes/No, showed whatever face r6 held (Kahn's on Varlant's and Medion's lines in
    X1TWN108/08B). Mapped by hand to S3's slot 18. And S1's NPC face table names faces below 120 for
    some NPCs (15, 18, 24, 40); in the bank those ids are S3's character faces, so Zero (S1 face 24 =
    KAO024, byte for byte S3's KAO027) showed Waltz. `port_scenes.py` gives any such NPC face whose
    source file differs its own slot (S1 24 -> 169, S2 40 -> 168).
  - X1YAKATA: X008 slot 14 (cell table lookup through X006 0x06043D54) followed a bad pointer:
    the stale model table of §4c; runs since that fix.
  - X1Z_AS: faulted in its own code (0x06061F80): S1's scene helper reads the 3-model chunk 19 at
    0x060A0000 on this 0x80 map, which S3 never copied; fixed with §4c (chunk 19 -> 20).
- **After §4c and the native mappings (12 Oct 2026): 135 of 137 rows run** (X1OP101 hands over to
  scene 39 by itself, as S1's opening does); the 2 faults are X1ENDING (parked) and X1BALSA (needs
  S1's story flags). No S1 field scene calls the stub any more. Seen on the screenshots: X1HOME and
  X1HEYA1 had purple/pink tints: S3 adds a per-map light tint from header word 3, which S1 never
  used (47 S1 maps hold other values there); fixed with `mpd.zero_tint` (compared with S1 running
  natively, `ENGINE_NOTES.md` map light ramp). Battle maps came out dark (S1 battle 1): S3's back-light step for header
  byte 0 bit 0x20, which 51 S1 maps set and S1's engine ignores; cleared by `mpd.clear_backlight` (build 57). X1RAIL1 was black at frame 480: it opens with the
  "Chapter 2" title card (frames ~350-650), as natively.
- **Native S1 reference** (scratchpad `s1boot.py`, `s1jump.py`): the translated S1 disc boots in
  Beetle; a new game reaches scene 38 → 39; scenes are entered as in S3's debug jump (game state
  *(0x06028854) +0x10, mode 999 at *(0x0602886C)+4).
- Address map fix: S1's X008 work memory (0x0605E3D0-0x0605EFFF) lies in what was treated as the
  scene area (S2/S3 scenes start at 0x0605E000, S1's at 0x0605F000), so its votes were dropped;
  now 0x0605E400 -> 0x0605CC90 etc. (S1 X008 slot 18 transplants with it).
- S1 X005 slot 5 calls go to S3's own unexported set-script (0x0603DBD4), the same function.

## 4c. The runaway S1 scenes: model tables read from stale memory (12 Oct 2026, solved)

Symptom (X1BOCHI, row 90, and 15 more): about 310 frames after entering the scene, SF3X's work-RAM
code (0x060F9300-0x060F9D6A) is overwritten, then the vectors and SGL's work area, and the CPU runs
off. Traced with per-frame work-RAM diffs and both CPUs' registers from Beetle states:
- It is no stack and no single copy: from frame 308 (the first frame the map is drawn, after X008
  slot 0 loads it) a write grows 7-20 KB per frame from 0x060D0E98 upward. The records are SGL
  polygon records (36 bytes, linked per z-bucket, bucket heads at 0x060D0698); the writer is the
  **slave** CPU in 1ST 0x06015EEC with its write pointer in r11, one job that never ends: its polygon
  count (slave stack +16) was 0x1FFFFEA5 and its source pointers walked from 1ST's code through all
  of work RAM-H. VDP1 was idle throughout (EDSR 3).
- The job came from a map model whose PDATA pointer led to garbage: the draw-job queue held polygon
  jobs with PDATA fields {0, 0, 1, 0x10000, 0}.
- Cause: S1's streaming maps keep their model table in chunk 1, laid out for 0x060A0000 (pointers
  0x060Axxxx; S1's engine copies the chunk there). The port had set flag 0x80, which makes S3 read
  chunk 1 in place, so every model pointed into whatever the previous map left at 0x060A0000 (here
  S3's 0xCF00 surface block of the portal room). All 40 of the port's S1 streaming maps were affected,
  not only the 16 that ran away: they drew stale geometry.
- Fix: `mpd.model_chunk` points chunk 20's directory entry, which S3 copies to 0x060A0000, at the
  chunk S1's own X006 copies there: chunk 1 on the 49 maps without 0x80, chunk 19 on Z_AS.MPD (0x80;
  read by the helper every S1 scene links) (`ENGINE_NOTES.md` map files). X1BOCHI then runs 900
  frames with SF3X's code intact and draws the graveyard correctly; the 16 runaways, X1YAKATA and
  X1Z_AS run.
- Not replicated: S1 also copies chunk 19 over 0x00292100 on five maps without 0x80 (NASU00, TNKA00,
  TORI00, TURI00, FED06: a 0x22E-byte block, not a model table; S1's X009/X049 read 0x00292102,
  probably the minigames). Their field scenes run; check when the minigames are ported.
- Tools (scratchpad): `extent.py <scene> <f0> <f1>` (work-RAM diff per frame, runs of changes),
  `cpus.py` (both SH-2s' registers per frame from the state), `vdp1.py`, `job.py` (states and RAM
  dumps around a frame), `mpdclass.py` / `mpdsurvey.py` (chunk layouts of every disc's maps).

## 6. Battles (12 Oct 2026, in progress)

**Header.** S1 battle files have 31 header entries (data at 1, 2 and 20), S2's 41, S3's 45 (data at
1, 2, 3, 21 and 32). Matching the S1 and S3 functions that read each slot (address map) gives the
field rule again: S1 slot k = S3 slot k for k < 2, k + 1 from 2 on (S3 slot 2 = warps). S3 slots
32-44 have no S1 source; in S2/S3 battles they hold:
- 32: data (map objects per active force; 16 zero bytes in most battles);
- 33, 34, 36: `return 0`; 35: `return`; 41, 43: `return -1`; 42: `*(s16 *)r4 = -1, return 0`;
  44: `return (s8)r4`;
- 37-40: the battle's terrain rules, the same library code in every S3 battle with per-battle
  tables: 37 movement cost per terrain type for a unit (fills 16 halfwords), 38 land effect (0, 15,
  30 %), 39 and 40 per-unit-pair checks. S1 has these as X012 functions with global tables:
  37 = 0x06070F4C, 38 = 0x06070FF4, 39 = 0x06071048, 40 = 0x060710A8 (tables 0x0607B65C-0x0607B91C:
  13 movement types x 16 bytes, byte lists and key/value lists with pointer arrays). 37/38 are the
  same algorithm; S3 changed 39/40 to key on the other unit's id where S1 keys on its class. S3's
  callers pass the same arguments (two unit ids, or a unit and a buffer), so S1 battles get S1's
  own functions in these slots (transplanted with their table block) and keep S1's rules.

**Placement tables.** Same root (P: 5 table pointers, spawn flags, two side masks) and the same
0x34-byte unit slot from +0x0A, but S1 has 72 slots: regions +0xEAA, AI target points +0xFCA,
paths +0x104A, spawn points +0x130A (72 x 4), 0x142A bytes (S3 52 slots: +0xA9A, +0xBBA, +0xC3A, +0xEFA,
0x1022). Every later section moves by -0x410; S1 battles use at most 46 slots.

**Done (12 Oct 2026):**
- `s1layout.convert_battle`: all 35 S1 battles in S3's layout (header, defaults, tables in place,
  pointer relocation; the table length was first taken as 0x1432, which lost the table pointer
  behind the last table: 0x142A is right).
- `transplant.py` copies data blocks; the port points battle slots 37-40 at S1's terrain functions
  and their tables; S1 X007 slot 20 (refresh a unit's map sprite, X1BTL102) transplanted.
- Monster bank 1 (`_SB0000.BIN`): S1's 142 X019 records, its combat music by monster (X007
  0x0605E49C; S1's music ids play the same songs on S3), its sprite alias (X007 0x0605E068). Every
  monster of the checked battles has its map sprite in the battle's own sheet under 0xC8 + S1 alias.
- HUD figures: S1 has none; bank 1 carries S3's table with each S1 monster's alias index pointing at
  S3's figure for the monster of the same name (85 indices; 29 S1-only names have none yet).
- SF3X build 30: banks with an alias but no sprite sets get no "extra monster" preloads (S3's
  campaign variables 0x180 + 8k loaded garbage sets through S1's alias; battle 103 faulted).
- Engine references in the battle scripts: 7,862 rewritten, 69 unmapped (all but X007 slot 20 and
  7 without votes covered by native mappings and transplants).
- Checked in Beetle (Synbios's force joined): battle 101 (Saraband, scripted: the monks flee, then
  scene 51 as in S1), 102 (harbour) and 103 (Railhead road: intro, then the soldiers on the map).

- Battle smoke test (36 rows, Synbios's force joined, 6000 frames each): 29 ran on the first pass;
  battle 111 (and the spell-area routine generally) fixed by transplanting S1's own X012 slot 20 and
  its inner routine (0x060724C4): the address map had paired them with S3 functions that take
  different arguments (S3 slot 15 takes a spell id where S1's takes spell and level; S1's inner calls
  the battle header's slot 29). `transplant.py` can now force a copy over a mapping and translates S1
  scene-header addresses with s1layout's slot maps; the port's `force_transplants`/`force_copy`.
  **30 of 36 run.**
- Second pass (12 Oct 2026): three port errors in which module sits at 0x06070000 (X012 in battle,
  X022 during a cutscene; `retarget.contexts`):
  - The cutscene begin/end calls that switch the overlay were looked for at S3's X002 addresses
    (0x0602A000 + 68/69 x 12); S1's X002 is at 0x06028800, so no S1 battle function had a known
    state and every overlay call without other evidence was taken as X012. 418 references now read
    as X022 (e.g. 96 calls of S1 X022 slot 19). Battle 108 had called S1 X022 48 as X012 48 -> S3
    46, which at run time was X022's colour-effect start: it left a V-blank callback in 1ST's list
    that ran X012's bytes once the battle reloaded X012 (`ENGINE_NOTES.md`, frame callbacks).
  - Where the state was known, a slot the resident module has but S3 lacks fell back to the other
    module's same-numbered slot: S1 X022 slot 11 ("character joins", no S3 counterpart) became X012
    11 -> S3 9, whose callee reached X007's placement with the list 7 (battle 107). It is now
    unmapped and goes to the transplant (battles 107, 110, 111, 117 and one more call).
  - `port_scenes` matched transplants by address only; X012 and X022 share their slot addresses,
    so the forced transplant of X012 slot 20 also took X022 slot 20 calls (0x060700F0) in about 30
    field scenes (churches, shops, HQ rooms) and S1 X022 47 calls in battles. Transplants now apply
    to references of their own module.
  - The address map let one scene vote overrule a byte-identical or same-shape pairing (S1 X022 57
    -> S3 74, 1ST 0x06011B68 -> 0x06011564: the vote was the previous function's `rts`); one vote no
    longer does. New forced transplants: S1 X022 36 (unit sprite flash: S3's nearest takes a colour
    argument, X1BTL102) and X012 47 (battle AI search; its pairing was the middle of an S3 function,
    X1BTL115).
  - Smoke test after the second pass: 107 and 108 run; field scenes unchanged (171 of 173 rows,
    X1ENDING and X1BALSA as before).

- Third pass (12 Oct 2026):
  - 109, 110, 198 (and the fields X1GDI4-6, X1HNSN00, X1HRRAIL): with S1 X006 slot 3 stubbed out
    the battle ran 6000 frames (stubbing slots 11, 12, 14, 23, 27 changed nothing). Slot 3 installs
    the scene's map hooks (`ENGINE_NOTES.md`, map hooks); the scene's hook 1 draws up to 64 map
    objects from X006's work tables, whose S1 addresses (0x0604C800, 0x0604CA80) had no vote and
    were left as they were, so S3 drew unrelated memory as models and the slave's polygon loop ran
    away. `xlate.RAM_MANUAL` maps S1's X006 work buffers to S3's (same sizes, same set-up order).
  - 114: the scene wipe was X012 slot 0's 8 KB grid fill on a buffer at 0x0605DC00. The battle AI
    function at 0x060600B8 dispatches through a switch table; the disassembler did not follow
    switch tables, so 464 instructions of case bodies were invisible, and their call of S1 X012
    slot 47 was read as a data word and kept S1's address: S3's slot 47 ran with S1's arguments.
    `tools/sh2/disasm.py` follows GCC switch tables now; the call goes to the slot 47 transplant.
    S2 and PD outputs are unchanged byte for byte.
  - Smoke test after the third pass (image with all three): **all 36 battle rows run 6000 frames**
    (114 past its first enemy turn; 109 draws its train car with the crates); field scenes 171 of
    173 (X1ENDING parked, X1BALSA needs S1's story flags), as before.

**Open:**
- The smoke test enters each battle with Synbios's force and taps confirm; most battles may not
  reach an attack in 6000 frames, so combat scenes are still largely untested.
- Combat (attack) scenes: S1's monsters show S3's model for the same alias index; S1's battle
  backgrounds (X4EN bitmaps) and combat stage numbers (X2ST, S1 100-112) collide with S3's
  (`S1_S2_GAPS.md` C); the same model question is open for S2.
- Titan's arm/Orb logic (S1 X013 tests monster 0x6A in six places, four in functions with no S3
  counterpart; one battle).
- S1-only items (Gladius, Dark Rapier, Negate Cane, Spark Blade, Elbesem Orb key) need new item ids.
- S1-only monster HUD figures: done in build 36 for the monsters S1 fields (Sniper Elf, Refugee, Garosh; Elbesem Statue has no sprite).

## 5. Next

1. Visual pass over the S1 field scenes against S1 running natively (tints fixed, X1RAIL1 fine);
   interactive checks of churches (promotion reloads the leader's sprite through S3 X008
   0x060559E4) and the room/shop displays (X003 slot 10).
2. Battles: 35 files, 31-slot headers and 72-unit tables to S3's layout, terrain tables, S1's X012
   slots (`S1_S2_GAPS.md` A2), monster bank 1 (142 monsters), S1-only items.
3. S1's minigame maps' chunk 19 (§4c) when the minigames are ported.
