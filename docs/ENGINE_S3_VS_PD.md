# Scenario 3 vs Premium Disc engine

Status 11 Oct 2026. Original discs: Scenario 3 GS-9203 V1.001, Premium Disc 6106979 V1.000.
Reproduce with:

    python tools/sh2/engine_diff.py "<S3 Track 1>.bin" "<PD Track 1>.bin" --detail docs/engine_s3_vs_pd_detail.txt --json docs/engine_s3_vs_pd.json

## Method

`tools/sh2/disasm.py` finds each module's load address (every module starts with a jump table of
`mov.l @(PC),r0 / jmp @r0` stubs; the base is the one that puts every exported target on a
function prologue) and its functions (exports, calls, code pointers). `moddiff.py` pairs functions
by a signature that masks addresses that move between builds. `engine_diff.py` then removes
renumbering: a literal that names the same file on both discs (file id = root-directory
position), or the same message in the shared text bank (the PD's bank is shifted by -271 to -277
against S3's) is not a change. Every module's load address agrees with the addresses SF3X already
used.

## Result

| Module | Base | Functions S3 / PD | Identical | Real changes (value + structural) | S3 only | PD only |
|---|---|---|---|---|---|---|
| 1ST.BIN | 06004000 | 408 / 408 | 405 | 1 (0601293C, 1.4 KB) | | |
| X001 | 060F6000 | 2 / 2 | 0 | 1 | | |
| X002 game state | 0602A000 | 82 / 81 | 68 | 8 | 2 | 1 |
| X005 | 0603C900 | 79 / 79 | 77 | 2 | | |
| X006 | 06043D00 | 74 / 74 | 72 | 1 | | |
| X007 battle units | 06054500 | 97 / 96 | 82 | 2 | 1 | |
| X008 | 06054500 | 86 / 86 | 65 | 2 | | |
| X011, X017, X018, X023, X024, X027 | various | | | 1 each (one shared 208-byte routine, 92% similar) | | |
| X012 battle set-up | 06070000 | 181 / 181 | 178 | 3 | | |
| X013 battle results | 06080000 | 125 / 126 | 78 | 6 | 1 | 2 |
| X014 combat | 06088000 | 329 / 325 | 294 | 14 | 10 | 6 |
| X022 script library | 06070000 | 112 / 112 | 107 | 5 | | |
| X032 save / load | 06088000 | 100 / 102 | 86 | 10 | 2 | 4 |
| X033 stats | 06078000 | 13 / 14 | 12 | 1 | | 1 |
| X046 | 06040000 | 34 / 34 | 28 | 1 | | |
| **X026** | 06078000 | **54 / 26** | 6 | 3 | **45** | **17** |
| **X044** | 06078000 | **81 / 27** | 2 | 1 | **78** | **24** |
| X003, X004, X009, X015, X016, X019, X021, X031, X035, X039, X048, X049 | | | all | renumbering only | | |

Leaving out X026 and X044, the PD changes about 60 functions, removes about 15 and adds about 15.
The changes are concentrated in battle (X013, X014), save/load (X032, which reads S3 saves on the
PD), game state (X002) and the script library (X022). The full list is in
`engine_s3_vs_pd_detail.txt`.

## What the differences do (known so far)

### X026: the Reserves screen does not exist on the PD

- **Scenario 3:** X026 is loaded only by the HQ scenes (`X1ASPI_H`, `X1DST_J`, `X1MAYA_J`, … every
  `_J`/`_H` HQ, plus `X1SHOP_T`). It is the advisor's Reserves / party screen. It also loads the
  message ids of the options menu (sound, camera angle, battle messages, message speed, window
  colour, save memory), so it probably holds that menu too (to confirm).
- **Premium Disc:** X026 is a different screen. It is loaded by the battle engine (X014, five
  places), by save/load (X032) and by `X1BTLPRE`, the Battle Mode pre-battle scene. Only 9 of S3's
  54 functions survive. It still loads the options-menu message ids, but not S3's Reserves logic: none of
  the functions SF3X hooks (party lists, faces, A/B actions, info panel, cursor/paging) exist, and
  it barely calls the character/force routines in X002 that S3's screen is built on.
- **Consequence:** a build on the PD's modules as they are has no Reserves screen. S3's X026 is an
  overlay at 0x06078000, so it can be loaded on a PD-based engine as long as its file ids and
  message ids are re-pointed (needed for every module on a merged disc anyway).
- **Confirmed by the owner's screenshot:** the PD's X026 is Battle Mode's member selection. The
  chosen members are on the left, a 3×3 portrait grid on the right scrolls through all 60
  characters, and the selected character's stats, magic and equipment are below. This is a
  reference for the new selection UI.
- **Decision (the owner, 11 Oct 2026):** use S3's Reserves screen and S3's equip screen.

### X044: the equip-screen model became the Character Viewer

- **Scenario 3:** loaded by the item/equip menus (X011, X021), X046 and two scenes. It is the 3D
  model on the equip screen (SF3X build 5 hooks it).
- **Premium Disc:** loaded by X014, X046 and `X1KANSHO` (the gallery). 78 of 81 functions are
  gone, so this is the Character Viewer, and the PD's equip menus no longer show the model.
- **Consequence:** as with X026, keep S3's X044 for the campaign.

### Known from the community patches

- **Thanatos:** the PD changed his combat animation (X014; the "Thanatos Animation" patch restores
  S3's).
- **Dantares' Paladin sprite:** fixed on the PD (the S3 patch copies the PD sprite).
- **Bugs still present on the PD:** Garosh's levelling, Irene's healer XP and Kraken
  Support/Slow (each patch targets PD as well as S3 or S2).
- **The PD's own 60-character limit:** in X002 ("60 Character Limit" patch). SF3X replaces this
  mechanism.

### Combat-scene lighting (X014)

Traced from the community S1 lighting patch (an S1 `X014.BIN.DFR` "Palette changes from Scn1 -> PD";
it applies to S1's X014 after "Mod Essentials" frees space).

- **Shading palette and ramp tables:** the data the patch writes into S1 is already in the X014 of
  S2, S3 and the PD. S1 is the odd one out, and S1 content running on the S3 engine gets the newer
  lighting without any change.
- **Per-battle colour tint (PD only):** the PD added a table at X014 0x0609A258 (read via 0x06090194)
  of `battle id, R, G, B` in 16.16 fixed point, for battles 401–410 (its Special Battles; e.g. 407
  is R 1.0, G 0.5, B 0.5). S3 has no such table. The S1 patch adds its own per-id tint table
  (RGB555) for S1.
- **Light position:** the function at S3 0x0608AC48 (PD 0x0608AD14) differs only in one call that
  the PD dropped (`0x0608ABF4()`, then `1ST:0x06014354(result, 10, 9)`). The S1 patch also no-ops
  S1's light-position call, and removes a 150% light-vector boost (S1 0x06094480, a function that
  is identical in S3 and the PD).
- **For the campaign:** port the PD's tint mechanism, give every battle its own tint, and decide on
  the light-position call after comparing it on screen.

### Not yet identified

- **Camera.** The ten maps both discs share (S3CHUR, S3HONJ, FIELD, …) are byte-identical, so any
  camera difference is in code (candidates: 1ST.BIN 0601293C, X005 0603E2C8, X006, X046 06040060).
- **What each changed battle function does** (X013/X014 balance or fixes). Every change is listed
  at instruction level in `engine_s3_vs_pd_hunks.txt` (52 changed functions, plus those added and
  removed). Next step: name them in Ghidra and check them in an emulator.

## Base decision: Scenario 3, with the PD's changes ported in

| | S3 base + PD changes | PD base + S3 pieces |
|---|---|---|
| Campaign features (HQ, Reserves, equip model, church, shops, chapter flow, force switching, multi-force battle) | All present and in use by 169 S3 scenes | Reserves and equip model replaced; 16 other S3 functions removed (X014 10, X002 2, X032 2, X007 1, X013 1); each must be restored |
| PD improvements | 52 changed + ~15 added functions, each ported once understood | Included, but PD-only special cases come too (tints keyed to battles 401–410, the Thanatos animation the community reverts) |
| SF3X (builds 1–10) | Unchanged | Of the build-8 patch sites: 80 move mechanically, 43 data/free-space sites to re-check, 22 to redo (15 in X026/X044 functions the PD removed, 7 in changed functions) |
| Community patches | Mostly written for S3 | Fewer exist for PD |
| Porting S1/S2 scenes | Same structure as S3's scenes | Same, plus PD's changed HQ/save flow |

**Recommendation: build on S3.** The PD's gains are a short, enumerated list, and every one has to
be understood before it is adopted either way. The PD's losses (Reserves, equip model, campaign
save flow) are the parts the campaign needs most. Nothing from the PD gets missed by accident:
`engine_diff.py` lists every function it changed.
