# Scenario 3 code modules

Status 11 Oct 2026. Roles marked **known** come from SF3X's work or from community patches that
edit the module for a stated purpose; **likely** is inferred from who loads the module and what it
touches. Modules sharing a base are overlays: only one of them is in memory at a time.

| Module | Role | Confidence |
|---|---|---|
| 1ST | Main program: SGL graphics, GFS file system, file/module loading | known |
| X001 | Item lookup helper (SF3X puts its item stub and table in this area) | known |
| X002 | Game state, always resident: character records, force membership, friendship, items | known |
| X003 | Text and window system (translation patches it for menu alignment) | likely |
| X005, X006 | Field/town engine | likely |
| X007 | Battle: units, turn order, map objects, HUD faces, sprite sets | known |
| X008 | Field counterpart of X007 (actors, faces) | likely |
| X011, X021 | Menus: unit info window, item icons (X011 battle side, X021 field side) | known/likely |
| X012 | Battle set-up and the library battle scripts call (deploy, 74 exports) | known |
| X013 | Battle results: experience, friendship, critical/counter rules | known |
| X014 | Combat scenes (3D cut-ins): models, lighting, animation | known |
| X015 | Battle targeting / AI helpers (Show High HP touches it) | likely |
| X017 | Status screens and portraits (face select/draw) | known |
| X018 | Options, difficulty, sound test | known |
| X019 | Special battle effects (Kraken Support/Slow fix) | likely |
| X022 | Scene script library (actor movement scripts, cutscene helpers) | known |
| X023 | Shops (haggle patches) | known |
| X024 | Church promotion (runs from low work RAM, 0x0028C000) | known |
| X025 | HQ advisor menu and bookcase (Bookcase Ordered patch) | known |
| X026 | HQ Reserves / party screen | known |
| X027 | Blacksmith | known |
| X031, X033 | Character stats rows, level-up growth (Garosh, Hagane, Penn patches) | known |
| X032 | Save / load (Backup RAM) | known |
| X035 | Used by a few towns and battles (GUILD, LEMON, MAYA) | unknown |
| X039, X049 | Identical across S2/S3/PD; loaded by the ending and opening scenes. Likely the movie player | likely |
| X044 | Equip-screen 3D model | known |
| X045 | Model helper used by menus and combat | likely |
| X046 | Combat-scene test driver (export 0), a spell/effect id table, and a **copy of X002's scene table** (0x060479B0, 168 rows); the Garosh fix also touches it | known |
| X004, X009, X016, X048 | Not yet identified | — |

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

Note (PORT_S2.md): load addresses differ by scenario; S2 loads X001 at 0x060FD000, X049 at 0x060A0000 and X046 at 0x06060000 (the table above is S3's).
