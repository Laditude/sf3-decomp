# Scenario 3 code modules

Status 11 Oct 2026. Roles marked **known** come from SF3X's work or from community patches that
edit the module for a stated purpose; **likely** is inferred from who loads the module and what it
touches. Modules sharing a base are overlays: only one of them is in memory at a time.

| Module | Role | Confidence |
|---|---|---|
| 1ST | Main program: SGL graphics, GFS file system, file/module loading. Its game code (boot, jobs, frame interrupt and wait, CD loader, sound requests, decompression, texture handles, gouraud tables, fades, debug prints, the SCU DSP jobs) **is in C (1 Nov 2026, `decomp/s3/1st.c`, 152 functions)**; SGL, the gouraud library, the sound-driver library, CDC, GFS, the compiler's helpers and ZSYS stay as they are (ENGINE_NOTES "The program, 1ST") | known |
| X001 | The boot module: 1ST runs its export at boot, which calls X002's main loop; the rest is debug starts (a debug new game, the battle modules, a sprite viewer, X022's and X026's tests, X046's combat test) picked by the button held (ENGINE_NOTES "The boot module, X001", 31 Oct 2026). SF3X puts its item stub and table in this boot-only block | known |
| X002 | Game state, always resident: character records, force membership, friendship, items | known |
| X003 | Text and window system (translation patches it for menu alignment) | likely |
| X005, X006 | Field/town engine | likely |
| X007 | Battle: units, turn order, map objects, HUD faces, sprite sets | known |
| X008 | Field counterpart of X007 (actors, faces) | likely |
| X011, X021 | Menus: unit info window, item icons (X011 battle side, X021 field side) | known/likely |
| X012 | Battle set-up and the library battle scripts call (deploy, 74 exports) | known |
| X013 | Battle results: experience, friendship, critical/counter rules | known |
| X014 | Combat scenes (3D cut-ins): models, lighting, animation | known |
| X015 | Combat-scene helpers (the cut-in HUD's numbers and text): X014 calls its exports 0, 1, 3, 4, 5, 6, 10, 1ST export 2 every frame of a combat scene; reached only through its export table (traces, 26 Oct 2026). Show High HP touches it. First module of the decomp, **complete in C (27 Oct 2026, `decomp/s3/x015.c`)**: export 0 sets a combat scene's HUD state and splits each side's HP (hundreds 0..5 and the rest below 100), 1 opens a side's window, 2 is the per-frame gauge task, 4 takes new HP, 10 starts side 0's gauge; 0x0609E980 draws the 10-row gauge picture into the buffer at *0x0609FC48 (0x060B4000), 0x0609F3C0 the name, level and HP text; 8 is a developer test | known |
| X017 | Status screens and portraits (face select/draw) | known |
| X018 | Options, difficulty, sound test | known |
| X019 | Battle set-up: deployment (exports 1 and 2) and the monster records (0x060A0EB0, 0x4C each), loaded by X012 at a battle's start (ENGINE_NOTES "Deployment", corrected 30 Oct 2026) | known |
| X022 | Scene script library (actor movement scripts, cutscene helpers) | known |
| X023 | Shops (haggle patches) | known |
| X024 | Church promotion (runs from low work RAM, 0x0028C000) | known |
| X025 | HQ advisor menu and bookcase (Bookcase Ordered patch) | known |
| X026 | HQ Reserves / party screen | known |
| X027 | Blacksmith | known |
| X031, X033 | Character stats rows, level-up growth (Garosh, Hagane, Penn patches) | known |
| X032 | Save / load (Backup RAM) | known |
| X035 | The field's equip screen: X008's item menu loads it for "equip" (ENGINE_NOTES "The equip screen, X035", 31 Oct 2026) | known |
| X039 | Sega's PCM streaming library ("PCM Version 1.27 1997-10-18") with SF3's voice player: export 0 plays a clip (file, sector) from VOICE.DAT / VOICEEG.DAT through a 2 KB header buffer (0x060C75F4) and an 8 KB ring in sound RAM (0x25A7C000); combat voices (X014), defeat voices (X007), X1DORA, X1EPILOG, the sound test. Loaded by `x002_main` once a session, resident to the ending (Work/analysis/x039_scrutiny_2026-11-23.md; its dead bytes host our code: `tools/decomp/x039_map.json`) | known |
| X049 | The ending's movie player (X009 plays the opening's) | known |
| X044 | The combat-scene model viewer, a debug tool: only X046's combat test loads it; mostly copies of X014's model code (ENGINE_NOTES "The combat-scene model viewer, X044", 1 Nov 2026; until then listed as the equip screen's 3D model) | known |
| X045 | The combat scenes' voices: X014 loads it with Voice on and asks it for an action's or a special's clip (ENGINE_NOTES "The combat voices, X045", 31 Oct 2026) | known |
| X046 | The combat-scene test (debug): X001's B start runs export 0, X014's debug viewer the rest (the model, action and effect tests, the pad-2 camera and view, the target marker); its data holds character records for the weapons, the test's names and a copy of X002's scene table (16-byte rows from 0x060479A0) (ENGINE_NOTES "The combat-scene test, X046", 1 Nov 2026); the Garosh fix also touches it | known |
| X016 | The battle map's overview: X007's map menu (third choice) loads it over X017 (ENGINE_NOTES "The battle map's overview, X016", 31 Oct 2026) | known |
| X048 | The battle's debug action editor: X013 runs it before each action with story flag 0x128 (ENGINE_NOTES "The debug action editor, X048", 31 Oct 2026) | known |
| X004 | Dead: an older 3D model system (model slots "POLYCHAR", user objects, parts, trails "KISEKI", colour pulses; parts of X014's and X044's code) linked against an older 1ST: byte-identical on all four discs, none of its 1ST call targets is a function start in any disc's 1ST, and nothing loads file 0x1C7 (ENGINE_NOTES "X004", 31 Oct 2026). Not decompiled: the build keeps the file as it is | known |
| X009 | Not yet identified | — |

## Load addresses, exports and loaders

Loaders are found by searching for the module's file id (its root-directory position) as a code
literal. Coincidental matches are possible.

| Module | Base | Size | Exports | File id | Loaded by modules | Loaded by scenes |
|---|---|---|---|---|---|---|
| 1ST | 06004000 | 124272 | 0 | 0x2 | 1ST, X007, X009 | X1BEER, X1BTL87, X1BTLA3, X1DIDO00, X1DREAM |
| X001 | 060F6000 | 1768 | 1 | 0x1c4 | 1ST, X007, X009, X012, X049 |  |
| X002 | 0602A000 | 25600 | 77 | 0x1c5 | 1ST, X001 |  |
| X003 | 06036800 | 20012 | 43 | 0x1c6 | 1ST, X001 | X1OPMOV |
| X004 | 06048000 | 12464 | 36 | 0x1c7 |  |  |
| X005 | 0603C900 | 20292 | 36 | 0x1c8 | 1ST, X007, X009, X012, X039, X049 | X1OPMOV |
| X006 | 06043D00 | 18856 | 34 | 0x1c9 | 1ST | X1OPMOV |
| X007 | 06054500 | 37696 | 27 | 0x1ca | X001, X002 |  |
| X008 | 06054500 | 32580 | 22 | 0x1cb | X002 | X1OPMOV |
| X009 | 06037000 | 25548 | 1 | 0x1cc | X002, X007, X009, X012, X039, X049 |  |
| X011 | 06068000 | 27736 | 18 | 0x1cd | X001, X002, X007 |  |
| X012 | 06070000 | 47832 | 74 | 0x1ce | X002, X007 | X1BTL305, X1BTL307, X1BTL309, X1BTL314, X1BTL317, X1BTL318 … (7 scenes) |
| X013 | 06080000 | 32364 | 12 | 0x1cf | X002, X007 | X1ENDING, X1OPMOV |
| X014 | 06088000 | 85744 | 86 | 0x1d0 | X001, X002, X007, X012, X039 | X1SNDN00 |
| X015 | 0609D800 | 9636 | 12 | 0x1d1 | X001, X002, X007 |  |
| X016 | 06088000 | 3500 | 1 | 0x1d2 | X007 |  |
| X017 | 06088000 | 27032 | 8 | 0x1d3 | X002, X007, X008 | X1ASPI_C, X1BEERCH, X1BTLAHL, X1DLMA_C, X1DREAM, X1DST_C … (21 scenes) |
| X018 | 06088000 | 9576 | 6 | 0x1d4 | X003, X007, X008, X012, X039 | X1D_PORT |
| X019 | 060A0000 | 19872 | 2 | 0x1d5 | X007 | X1D_PORT |
| X021 | 06068000 | 22668 | 11 | 0x1d6 | X002 | X1D_PORT, X1OPMOV |
| X022 | 06070000 | 29632 | 86 | 0x1d7 | X001, X002 | X1BTL305, X1BTL307, X1BTL309, X1BTL314, X1BTL317, X1BTL323 … (19 scenes) |
| X023 | 06078000 | 25268 | 3 | 0x1d8 | X007, X012, X039 | X1A_RM01, X1BEERIN, X1DLROOM, X1DST_I, X1D_PORT, X1FNKA01 … (14 scenes) |
| X024 | 0028C000 | 8996 | 8 | 0x1d9 |  | X1ASPI_C, X1BEERCH, X1DLMA_C, X1DST_C, X1D_PORT, X1FNKA01 … (17 scenes) |
| X025 | 06078000 | 10868 | 1 | 0x1da |  | X1ASPI_H, X1BEERJI, X1DLMA2J, X1DLMA_J, X1DST_J, X1D_PORT … (17 scenes) |
| X026 | 06078000 | 25816 | 4 | 0x1db | X001 | X1ASPI_H, X1BEERJI, X1DLMA2J, X1DLMA_J, X1DST_J, X1D_PORT … (20 scenes) |
| X027 | 06078000 | 24948 | 1 | 0x1dc | 1ST, X007, X012, X039 | X1BEERIN, X1DLROOM, X1D_PORT, X1FUTTIN, X1GLRM01, X1HOWIN … (9 scenes) |
| X031 | 0604C800 | 23596 | 2 | 0x1dd | X014 | X1D_PORT |
| X032 | 06088000 | 34652 | 27 | 0x1de | X002, X003, X007 | X1ASPI_C, X1BEERCH, X1DLMA_C, X1DREAM, X1DST_C, X1D_PORT … (18 scenes) |
| X033 | 06078000 | 23656 | 7 | 0x1df | 1ST, X003, X008 | X1ASPI_C, X1BEERCH, X1BTLAHL, X1DLMA_C, X1DREAM, X1DST_C … (19 scenes) |
| X035 | 06088000 | 14980 | 4 | 0x1e0 | 1ST, X007, X008, X039 | X1BEERIN, X1BTL306, X1BTL313, X1GUILD, X1LEMON, X1MAYA … (8 scenes) |
| X039 | 060C0100 | 29404 | 4 | 0x1e1 | X001, X002, X011 | X1BEERIN, X1BTL306, X1DREAM, X1ENDING |
| X044 | 06078000 | 27928 | 2 | 0x1e2 | X011, X021, X046 | X1BEERIN, X1BTL306 |
| X045 | 060A0000 | 5848 | 2 | 0x1e3 | X011, X014, X021, X046 | X1BEERIN, X1BTL306, X1ENDING |
| X046 | 06040000 | 36012 | 7 | 0x1e4 | 1ST, X001, X013, X039 |  |
| X048 | 06048D00 | 1772 | 1 | 0x1e5 | X013 | X1BTL306 |
| X049 | 06048D00 | 26268 | 1 | 0x1e6 |  | X1BTL306, X1ENDING |

Note (PORT_S2.md): load addresses differ by scenario; S2 loads X001 at 0x060FD000, X049 at 0x060A0000 and X046 at 0x06060000 (the table above is S3's). All scenarios: next section.

## Load addresses in every scenario (measured, 26 Oct 2026)

Two independent kinds of evidence, both from our own discs and save states:
- **static**: `disasm.find_base`, the base that puts every export-table target on a function prologue;
- **RAM**: `emu/residency.py`, the base where at least 90% of the file (32-byte blocks) sits in the work RAM
  of a save state made on that disc. 1,630 states: S1 USA 930 + NA debug 97 + JP Rev A 49, S2 T24 401 +
  JP Rev A 135, S3 JP 10 + V25.1 7, PD 1.

`tools/sh2/loadmap.py` writes one report per disc (`Work/runs/residency/*.md`: every file, state counts,
an example state and scene). Wherever both exist they agree, in every disc version. **R** = seen in RAM,
s = static only (no state has it loaded). JP and US/translated discs load everything at the same address,
except S1 X003 (JP Rev A 0x06034C00, USA 0x06034B00).

| Module | S1 | S2 | S3 | PD |
|---|---|---|---|---|
| 1ST | 06004000 R | 06004000 R | 06004000 R | 06004000 R |
| X001 | 060FD000 R | 060FD000 R | 060F6000 R | 060F6000 R |
| X002 | 06028800 R | 0602A000 R | 0602A000 R | 0602A000 R |
| X003 | 06034B00 R | 06036000 R | 06036800 R | 06036800 R |
| X004 | 06048000 s | 06048000 s | 06048000 s | 06048000 s |
| X005 | 0603DC00 R | 0603C100 R | 0603C900 R | 0603C900 R |
| X006 | 06046000 R | 06044800 R | 06043D00 R | 06043D00 R |
| X007 | 06056000 R | 06054800 R | 06054500 R | 06054500 s |
| X008 | 06056000 R | 06054800 R | 06054500 R | 06054500 R |
| X009 | 06035000 s | 06036000 s | 06037000 s | 06037000 s |
| X011 | 06068000 R | 06068000 R | 06068000 R | 06068000 s |
| X012 | 06070000 R | 06070000 R | 06070000 R | 06070000 s |
| X013 | 06080000 R | 06080000 R | 06080000 R | 06080000 s |
| X014 | 06088000 R | 06088000 R | 06088000 R | 06088000 R |
| X015 | 0609D800 R | 0609D800 R | 0609D800 R | 0609D800 s |
| X016 | 06088000 s | 06088000 s | 06088000 s | 06088000 s |
| X017 | 06088000 R | 06088000 R | 06088000 R | 06088000 s |
| X018 | 06088000 R | 06088000 R | 06088000 s | 06088000 s |
| X019 | 060A0000 R (no export table) | not seen | 060A0000 s | 060A0000 s |
| X021 | 06068000 R | 06068000 R | 06068000 R | 06068000 R |
| X022 | 06070000 R | 06070000 R | 06070000 R | 06070000 s |
| X023 | 06078000 R | 06078000 R | 06078000 R | 06078000 s |
| X024 | **0607B000** R | 0028C000 R | 0028C000 R | 0028C000 s |
| X025 | — | 06078000 s | 06078000 s | 06078000 s |
| X026 | 06078000 R | 06078000 R | 06078000 R | 06078000 s |
| X027 | — | — | 06078000 s | 06078000 s |
| X031 | 06053000 s | 0604C800 s | 0604C800 s | 0604C800 s |
| X032 | 06088000 R | 06088000 s | 06088000 R | 06088000 s |
| X033 | 06078000 R | 06078000 R | 06078000 R | 06078000 s |
| X035 | 06088000 R | 06088000 s | 06088000 s | 06088000 s |
| X039 | 060C0100 R | 060C0100 R | 060C0100 R | 060C0100 R |
| X044 | — | — | 06078000 s | 06078000 R |
| X045 | — | — | 060A0000 R | 060A0000 s |
| X046 | 06046000 s | 06060000 s | 06040000 s | 06040000 s |
| X048 | — | 06049000 s | 06048D00 s | 06048D00 s |
| X049 | 060A0000 s | 060A0000 s | 06048D00 s | 06048D00 s |

- **Other files.** Scenes (X1): S1 0x0605F000 (82 seen), S2/S3/PD 0x0605E000. Text and data banks (X5):
  0x00200000 (low work RAM) in every scenario. S1/S2 spell-effect overlays (X3): S1 0x0604A800, S2 0x06049000;
  only the first 3-9 KB of one was ever found (BLAZE, FREEZE, HEL; S2 BLAZE, LIGHTX, SIGCTL): the rest had
  been overwritten by the time of the state. No state holds an S3 EFFECT.BIN section (no state mid-animation).
- **X031 is X033's code linked for another address.** 94% of S1's X031 (8,208 bytes) equals X033 from
  +0x30 on; only the export table and literal words differ (S2 and S3 JP the same, from the RAM matches).
  In S3 it is loaded by X014 (and the scene X1D_PORT; table above), so it is probably the level-up code for
  use during combat, where 0x06078000 is taken. Unconfirmed: no state has it loaded.
- **X011's and X021's item icon table pointer at 0x060F8CC0 is SF3X's, not the translation's** (corrected
  19 Nov 2026). Some of the user's S3 states hold export slot 5 (+0x3C) and the literal word (X011 +0x111C,
  X021 +0x10BC) as 0x060F8CC0 instead of the disc's 0x0606BAAC / 0x0606A124: those are states of SF3X images
  (same product code), whose patch `patches/sf3x/dfr/X011.BIN.DFR` / `X021.BIN.DFR` / `X026.BIN.DFR` re-aims
  the pointer at its 400-entry table in its work-RAM block. All 11 such states have SF3X's block
  (0x060F8840-0x060F9CF4) filled; all 19 clean V25.1 states hold the disc's own words with that block zero.
  The translated discs' X011 / X021 equal the originals' at these words, and no translated file holds
  0x060F8CC0 (`RAM_SLACK.md` "Not free").
- **1ST's first 64 bytes differ from the file in RAM** (S2, S3, PD): changed at run time; the rest matches.
- **Never seen in RAM** in any disc version: X004, X009, X016, X025, X027, X031, X046, X048, X049 (and S2's
  X019). States that would close the gaps: an HQ advisor or bookcase (X025), the blacksmith (X027), a
  level-up inside combat (X031), a spell or special mid-animation (X3 / EFFECT.BIN), the options or sound test
  (X018), the ending (X049), and in S3 any shop, church, HQ, Reserves or save screen (only 17 S3 states).
- Shared code: scenes and some modules carry identical copies of library code (residency counts thousands of
  such fragments). A decomp can name each copy once.

## Code executed in play (tracing core, 26 Oct 2026)

`emu/sf3trace.py` on the tracing core (`tools/tracecore/`): each save state played 1,200 frames with
pseudo-random pad input; every call/jump and executed instruction filed under module + offset. Results:
`Work/runs/trace/*.json` (per module: entry points reached with call counts, call edges with kind, covered
ranges). Percent = share of the module's bytes executed as instructions; fn = distinct call targets reached.

| Module | S1 USA (1,015 states) | S2 T24 (401) | S3 JP (8) | S3 V25.1 (7) |
|---|---|---|---|---|
| 1ST | 69% 439 fn | 27% 454 | 23% 386 | 18% 312 |
| X002 | 20% 58 | 22% 64 | 9% 31 | 2% 12 |
| X003 | 59% 81 | 60% 83 | 50% 78 | 44% 59 |
| X005 | 52% 94 | 50% 96 | 40% 77 | 30% 41 |
| X006 | 66% 68 | 68% 73 | 54% 56 | 25% 26 |
| X007 | 55% 95 | 51% 103 | 22% 49 | 2% 5 |
| X008 | 41% 77 | 44% 87 | 21% 46 | 13% 29 |
| X011 | 38% 50 | 37% 51 | 23% 34 | 9% 19 |
| X012 | 66% 205 | 62% 191 | 13% 57 | 9% 49 |
| X013 | 45% 123 | 44% 125 | 2% 11 | 1% 2 |
| X014 | 41% 307 | 47% 334 | 16% 123 | — |
| X015 | 64% 18 | 62% 19 | 43% 16 | — |
| X016 | 78% 9 | 69% 9 | — | — |
| X017 | 50% 44 | 49% 43 | 25% 32 | — |
| X018 | 38% 8 | 34% 8 | 23% 7 | 30% 8 |
| X021 | 25% 34 | 25% 34 | 18% 24 | 11% 17 |
| X022 | 32% 71 | 32% 63 | 20% 27 | — |
| X023 | 26% 33 | 32% 38 | 19% 26 | — |
| X024 | 15% 13 | 2% 2 | — | — |
| X031 | 15% 7 | 8% 7 | 1% 3 | — |
| X032 | 24% 61 | 14% 41 | — | — |
| X033 | 8% 5 | 5% 5 | — | — |
| X035 | 8% 8 | 10% 8 | — | — |
| X039 | 33% 90 | 0% 2 | 0% 1 | — |

- Engine code executed: S1 44% of 693 KB (about 2,000 entry points), S2 36%, S3 14-20% (15 states only),
  PD 13% (one state). **S3, the decomp's base, needs many more states** (battles, towns, HQ, shops,
  church, menus, combat animations, saves).
- X016 and X031 run in S1/S2 play although no save state holds them: they are loaded only briefly.
- About 20 KB of S1 code ran outside every known module ("RAM" in the trace): code at addresses no
  module covers, still to identify.
- Almost every call is `JSR @Rn` with the target from a literal pool (GCC long calls), so "indirect"
  in the trace includes ordinary calls; true function pointers need the static view (register not
  loaded from a literal right before the call).

### S3 engine after the owner's unified127 states and autobattles (26 Oct 2026)

Sources added: his 39 unified127 states (battles 1-3, HQ, church, shops, Reserves, save, Destonia) and
`emu/autobattle.py` on his 11 battle states (20,000 frames each: AI on both sides; three spell sets, single
spells, and specials forced at 100% with in-combat level-ups). Unified images need sf3trace's measured-base
fallback: SF3X points export entries of patched modules at cartridge hooks, so find_base can't place them.

| Module | Before | Now | Functions |
|---|---|---|---|
| X012 | 13% | 57% | 62 -> 177 |
| X013 | 2% | 38% | 11 -> 103 |
| X014 | 16% | 46% | 123 -> 347 |
| X007 | 22% | 35% | 50 -> 69 |
| X002 | 10% | 19% | 32 -> 58 |
| X022 | 20% | 29% | 27 -> 78 |
| X032 (save) | 0% | 28% | 0 -> 72 |
| X039 | 0% | 33% | 1 -> 91 (runs in normal play: not only a movie player) |
| X026 (Reserves) | 0% | 18% | 0 -> 24 |
| engine total | 17.8% of 727 KB | 33.3% | 1,108 -> 2,045 |

After the owner's 55 unified128 states (battles 3-5, chapter 1's end, status and item screens, a monster recruit)
and the same autobattle passes on 12 of them: **35.1% of 764 KB, 2,251 functions**; X012 65%, X007 47%, X013
43%, X017 47%, X016 71% and X019/X035 first seen in S3; 49 of 69 EFFECT.BIN sections (item use and Egress's
slot 38 now among them).

Then his 14 shop, HQ, church and Reserves states (unified127 5-19) again, with `sf3trace.py --seeds 8 --frames 3000`
(eight different pseudo-random pad sequences of 3,000 frames from each state, `Work/runs/trace/u127_shops.json`):
**34.1% -> 36.5% of 787 KB** (the union of every S3 set). X026 (party screen, Reserves) 18% -> 46% (24 -> 45
functions), X025 (HQ advisor) 1.5% -> 19% (1 -> 9), X018 34% -> 50%, X008 (actors) 31% -> 41%, X023 (shops)
32% -> 37% (37 -> 45), X033 first seen (5%). One 600-frame sequence per state had only opened the menus; more and
longer sequences reach their sub-menus (buy, sell, repair, deposit, swap).

His unified128 states 100-110 the same way (blacksmith with several ores, a story promotion prompt, Rollie's and
Brigit's status spells; `u128_smith.json`): **35.4% -> 36.8% of 812 KB**; X027 (blacksmith) first seen, 0% -> 20%
(28 functions), X033 5% -> 19%, X001 23% -> 27%. The promotion prompt (state 105) is a story scene's own, so X024
(the church's promotion menu) is still unseen.

His unified128 states 111-125 (the Defenda battle with its cannons, a church promotion and revival, an in-combat
level-up; `u128_defenda.json`): **36.8% -> 37.4%**; X024 (church: promotion, revival) 2% -> 23% (2 -> 13
functions), X007 49% -> 51%; EFFECT.BIN section 64 (Bombardment, the cannons) first seen: 52 of 69 sections.

His unified128 states 135-146 (saving at a church, chapter 2's end card, the load screen, the title screen, the
dream room, the HQ advisor, the biographical encyclopedia; `u128_title.json`): **36.3% -> 38.4% of 837 KB**; X009
(the opening movie and title) first seen, 0% -> 49% (109 functions), X032 (save/load) 30% -> 36%, X033 20% -> 24%,
1ST 27% -> 29%.

**Every EFFECT.BIN section has run** (26 Oct): `emu/autobattle.py --effect-remap` points every spell's and special's
animation at one of the 17 unseen slots in turn (400 frames each) on 14 battle states, so the casts the AI makes run
the code of the ones it never picks (`auto128_remap.json`): slots 1 (the player-side status spells), 3 and 43 (special
types 8 and 24), 8, 34, 35 (Boomerang, Orb, Hammer), 9 (Bubble/Black Breath), 16, 18 (Tremor), 22 (Thanatos), 40,
52, 55, 56 (Chaos), 60 (Demon Breath), 61 (Negative Flash), 66 (Rockfall): 69 of 69. Coverage only: the animations
didn't match the spells cast.

`autobattle.py --statuses 40` (random statuses on both sides every 300 frames, the owner's suggestion) on the same 14
states added little: 38.4% -> 38.6%, X017 (status screens) 49% -> 51%, X013 45%, X015 68%; the status ticks and
cures had already run.

His first unified129 states (the blacksmith's order and pickup, Support and Attack cast by his side, a Bulzome
Golem's Rockfall, a battle's end; `u129_a.json`): **39.0%**; X014 49% -> 51% (13 functions: the real casts of
Support and Rockfall run combat-scene code the remapped animations didn't), X013 46%, X008 43%, X027 21%. The
pickup didn't load X044 (then thought the equip screen's 3D model; it is the debug model viewer); X1BEERIN's literals name it with X035/X045.

His plain-S3 states (27 Oct; `GS-9203_V1.001.state4`-`15` on the translated plain disc: battle 1 mid-combat and with
the poison message, battle 3, a shop, the church, a special deal; `s3_t25b.json`, the earlier plain states included):
**the plain disc alone 16.9% -> 24.2% of 764 KB** (functions 1,108 -> 1,570): X012 13% -> 42%, X013 2% -> 24%, X014
16% -> 36%, X007 22% -> 36%, X002 10% -> 16%, X022 20% -> 25%, X017 25% -> 35%. These are the states the decomp's
captures and lockstep run on (plain modules: SF3X patches X002 and others). States saved with the 4 MB RAM cart need
`sf3trace.py --cart "Extended RAM (4MB)"` (with the default, Backup Memory, none of them loads).

EFFECT.BIN: 46 of 69 sections run (before the unified128 states). Not yet: the support/status spells (slots 0, 1, 13, 46: the AI never casts
them for the player side), Egress and every item effect (slot 38: the AI uses no items), and some monster
spells (breaths 9/60/61, Tremor 18, Chaos 56, Thanatos 22, Bombardment 64, Rockfall 66). X024 (promotion),
X025 (advisor), X027 (blacksmith), X031 (in-combat level-up: 3.5%) still need states.
