# SF3Sync

Shining Force III Scenarios 1, 2 and 3 as one continuous Saturn campaign. It runs on the
Scenario 3 / Premium Disc engine, and the perspective moves between Synbios, Medion and Julian's
forces every few battles, with some battles fought by more than one force (see `docs/CAMPAIGN.md`).

**No game data in this repository.** Players supply their own discs. The build reads them and the
patches carry only this project's code and data. `.gitignore` keeps disc images, extracted files,
save files and test fixtures out.

## Layout

| Path | Contents |
|---|---|
| `docs/` | Campaign order, disc budget, S3 vs PD engine comparison, bugs and fixes register |
| `patches/sf3x/` | SF3X, the Scenario 3 engine extension (builds 1–10). Start with its `README.md`, `ROSTER.md` |
| `tools/disc/` | `iso.py` (ISO9660 reader for Saturn track images), `survey.py` (file list, duplicates, budget) |
| `tools/sh2/` | `disasm.py` (SH-2 disassembler, module bases, functions), `moddiff.py`, `engine_diff.py` |
| `tools/` | Dialogue decoder (`x5decode.py`), save and RAM tools, recolouring, scene survey, `sh2emu.py` |
| `emu/` | Test harness: SF3X checks in `sh2emu.py` and Mednafen drivers (`emu/med/`) |
| `roster/` | Roster survey scripts |

## Quick start

```
python tools/disc/survey.py survey.json S1=<S1>.bin S2=<S2>.bin S3=<S3>.bin PD=<PD>.bin
python tools/sh2/engine_diff.py <S3 Track 1>.bin <PD Track 1>.bin --detail diff.txt
python tools/sh2/disasm.py X026.BIN 06078000 06078000 06078200
```

Python 3.10+. The SF3X build (`patches/sf3x/build.bat`) uses the precompiled code in
`patches/sf3x/bin/`. Rebuilding that code needs an SH-2 GCC (`patches/sf3x/src/Makefile`).

## Status

- SF3X build 10 is the latest source. The patch wizard currently has build 8 installed.
- Started 11 Oct 2026 as a copy of the claude.ai work folder `sf3x_project_2026-10-11`. That
  folder stays as it was.
