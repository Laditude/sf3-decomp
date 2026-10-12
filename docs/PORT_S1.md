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
| X008 slot 21 (0x060574D4) | 14 | — |
| X008 slot 10 (data, 0x0605C250) | 11 | an X008 table scenes read (sprite file streaming) |
| X002 slot 73 (0x0602A27C) | 16 | — |
| X024 slot 5 | 13 | — |
| X022 slot 11 (0x0607082C) | 11 | — |
| X003 slot 10 (0x060357CC) | 10 | — |
| 1ST 0x06011B68 | 22 (low confidence) | — |

**Transplants** (`tools/port/transplant.py`): such functions are copied from S1's module into the
bank's cartridge data with their own references translated (and callees with no S3 counterpart
copied too). All of the above are small leaf functions without branches out of their code (22-164
bytes; 648 bytes together). Still to map by hand: the S1 engine data some of them touch (X008 work
memory 0x0605C660 and 0x0605E400, a low-RAM buffer at 0x002E8000, an X003 reference).

## 4. Port (`port_scenes.py --src S1`)

S1 source settings: scene table above, current-message global 0x06022144, system window X003 slot
14 (0x06034BA8), monster names from bank string 0x44A (142 monsters), character names at 0x137 in
every bank (no X5JINMEI), loader thunk source 1, prefix `_1`, bank 1. Faces: S1's X022 table
0x060755BC (256 entries, characters below 120, NPC faces from 120) and NPC table X002 0x0602B20C,
through the bank face numbering of `PORT_S2.md` §13. Battles, monster stats and S1's MPD format are
not handled yet.

## 4b. Smoke test (`emu/smoke_scenes.py`, test portal 0x1C8 = a quiet S1 room)

- First run from portal 0x1C7 (Aspia hall) was invalid: the hall's opening cutscene holds off scene
  changes, so every scene showed the hall. Portal 0x1C8 lands in X1BAL_1 (empty start event).
- 137 rows: 91 ran, 46 faulted. 43 faults were S1's streaming maps (models in chunk 1 without
  flag 0x80, `ENGINE_NOTES.md` map files): fixed in the port (`mpd.model_flag`, 40 maps).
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
  - X1BALSA (Balsamo): **story state, not the port.** The start event plays the first-visit
    cutscene while flag 0x400 is clear; that cutscene uses actor 73, which the placement list
    creates only while flag 0x408 is set (cond 0x1408; S1 and S3 read the 0x1000 bit alike: set =
    the flag must be set). In S1's story 0x408 is set before Balsamo; the smoke test enters with
    blank S1 flags.
  - X1YAKATA: X008 slot 14 (cell table lookup through X006 0x06043D54) follows a bad pointer. Its
    map has S1-only chunks 17/18 like the maps that run; open.
  - X1Z_AS: faults in its own code (0x06061F80); open.
- Address map fix: S1's X008 work memory (0x0605E3D0-0x0605EFFF) lies in what was treated as the
  scene area (S2/S3 scenes start at 0x0605E000, S1's at 0x0605F000), so its votes were dropped;
  now 0x0605E400 -> 0x0605CC90 etc. (S1 X008 slot 18 transplants with it).
- S1 X005 slot 5 calls go to S3's own unexported set-script (0x0603DBD4), the same function.

## 4c. The runaway S1 scenes: a stack runs through SF3X's code (12 Oct 2026, open)

Traced on X1BOCHI (row 90) with per-frame checks in Beetle and the SH-2 interpreter:
- At frame ~310 after entering the scene, the whole of SF3X's work-RAM code (0x060F9300-0x060F9D6A)
  is overwritten with stack contents: frame-pointer chains from 0x060F9EC0 down to 0x060F8FD8,
  return addresses into SGL's interrupt stubs (0x0600083C, 0x0600094A) and 1ST. A stack whose top
  is near 0x060FA000 (the X005 object pool starts there), which S3 normally uses less than 0x296
  bytes of, runs over 4 KB deep. The SH-2 DMA channels, SCU DMA and the CD transfer table show no
  transfer there, and two frames of main-task code (interpreter, write watch) don't write there:
  it is interrupt-context or slave work.
- Afterwards any SF3X hook jumps into garbage: the draw-job queue pointer (0x060FFC48) and SGL's
  work area at 0x060FFC00 turn to garbage at frame 320, the vector table (0x06000000-0x06003C48)
  is overwritten, and the CPU runs off at frame 321.
- The same overwrite happens in BOCHIM (row 91), counted as running only because nothing called an
  SF3X hook within the test window: likely every scene on a flagged S1 streaming map is affected.
- S3's own streaming maps with models in chunk 1 (AHIRU, AHIRU2, ASBRK3, BEER) leave SF3X's code
  intact for 600 frames: the deep stack comes from S1's map data on S3's engine.
- Correction: it is **not a stack**. The overwritten words hold almost no return addresses (only
  library stub addresses), and a canary test (memory filled with 0xA5 from 0x060F0000 to the pool
  at 0x060FA000, SF3X's code excluded) shows nothing below 0x060F9DA8 (the matrix stack base) is
  touched for 300 frames, then between frames 300 and 315 **everything from 0x060F0000 up** is
  written at once: a single sudden write of 40 KB or more (the lower end not yet measured), not a
  gradual leak or a deep stack. The content mixes self-linked pointers (0x060F8FD8 … 0x060F9EC0)
  and old code bytes.
- Tools for continuing (scratchpad scripts, all on the unified image and the b10 state 4):
  `corrupt.py`/`gbrwatch.py`/`wramframe.py <scene>` find the first bad frame and save the state
  before it; `watch.py` resumes that state in the SH-2 interpreter from the frame-wait frame
  (stack frame: PR at sp+8, r14..r8 at sp+12..; stubs for 1ST 0x060111C0 frame wait, 0x060120D8 CD
  wait, 0x060128E8 sound, 0x0601ED24 CD file server) with a write watch; `heapwatch.py` runs the
  canary test. Beetle's state loader does not restore GBR; the core has no hardware watchpoint.
- Next: measure the lower end of the write and its exact frame, then catch the writer: run the
  frame before in the interpreter with the write watch on 0x060F0000-0x060FA000 (main task), and if
  nothing triggers, the V-blank handler (vector 0x40) and the slave's draw jobs. Suspects: S3's
  streaming code handling S1's map data (S1-only chunks 17/18), a block decompressed or copied with a
  bad size.

## 5. Next

1. First S1 scene running in S3 (Aspia castle hall, S1 row 128): transplants wired into the port,
   then the smoke test over all field scenes.
2. The cutscene actors of §1.
3. Battles: 72-slot tables to S3's layout, terrain tables, S1's X012 slots (`S1_S2_GAPS.md` A2),
   monster bank 1.
