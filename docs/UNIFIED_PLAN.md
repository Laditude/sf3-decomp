# The unified Scenario 3: plan

The patch pipeline below keeps working until the decomp replaces it (`STRUCTURE.md`, 26 Oct 2026).

Goal: one disc (4 MB RAM cartridge) that plays S1, S2, S3 and the Premium Disc as one continuous
campaign in the order of `CAMPAIGN.md`, on the S3 engine (GS-9203 V1.001 + translation + SF3X).
Players supply their own translated discs; the project ships tools, code and its own data only.

## Pipeline (what the player runs)

1. **Inputs:** the four translated disc images (S1 MK-81383, S2 GS-9188, S3 GS-9203, PD 6106979),
   optionally Shining the Holy Ark (music).
2. **SF3X:** `patches/sf3x/build_sf3x.py` patches S3's modules (DFRs) and writes the data file
   (classes, specials, scenes, items, characters, events).
3. **Port:** for each S1/S2/PD scene in the campaign: retarget its scene file to S3 (`tools/port/`),
   convert its dialogue bank (`tools/text/`), map its ids (characters, items, spells, monsters,
   files, messages, flags, music), and give it a scene number from 169 on.
4. **Disc:** `tools/disc/build_disc.py` writes S3's files in place (ids kept) and appends every
   ported file under a unique name sorting after S3's (`_` prefix), plus the scene rows
   (`scenes_ext.json` generated) and the data file.
5. **Test:** the headless emulator (`emu/`) plays scripted checks and compares with the originals.

## Engine limits and status

| Limit | Need | Status |
|---|---|---|
| Files on disc (GFS reads 1300) | ~2500–3000 | **Done** (build 17): 4096 with the 4 MB cart |
| Scenes (169 rows) | ~350 | **Done** (build 18): up to 4096 rows, 16-bit scene numbers |
| Characters (60) | S1/S2/PD extras | Done (SF3X ids 61–126) |
| Classes (107) | + S1/S2 P2 + new | **Done** (build 15): 255 |
| Specials (256, ~9 free) | S1/S2/PD + new | **Done** (build 16): 512 |
| Items (300) | merge | 400 now, named (build 20); 511 needs a cart-based lookup (deferred until the merged count is known) |
| Dialogue banks | per ported scene | **Tools done** (`tools/text`, `TEXT_BANKS.md`): byte-exact encoder, S3-layout banks for ported scenes |
| Monsters (one byte, 212 in S3) | ~364 + PD bosses | Designed (`MONSTER_BANKS.md`): per-battle banks |
| Scene code (S1/S2 engine calls) | all ported scenes | S2: **all 148 non-battle S2 scenes run in S3** as scenario bank 2 (`tools/port/port_scenes.py`, `PORT_S2.md` §6–8, `BANKS.md`). S1 needs a converter too (`S1_S2_GAPS.md` §2) |
| Battle end with a 60-member force | — | Fixed (build 14) |

## Order of work

1. ~~S2 scene retargeting (closest engine) → one S2 town loading in S3 through a new scene row.~~ Done (build 22).
2. ~~Text: per-scene X5 banks (engine-shared ranges from S3 + the scene's dialogue).~~ Done (port_scenes.py).
3. Id mapping tables (S2 → S3: characters, items, spells, monsters, music). Scene numbers and flags: per scenario bank (build 23), no mapping needed.
4. Monster banks (S2 battles), then the first S2 battle.
5. The unified disc builder driving all of the above; S2's opening as the proof of concept.
6. S1 (converter for the older scene layout), then PD content and the sync/multi-force battles
   (`CAMPAIGN.md`), the force-choice prototype for S2's final battle, Titan's S1 logic.
7. Music (StHA, from the player's disc), UI work (selection screens), editors (specials, classes).
