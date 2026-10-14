# SF3Sync

Shining Force III Scenarios 1, 2 and 3 as one continuous Saturn campaign. It runs on the
Scenario 3 / Premium Disc engine, and the perspective moves between Synbios, Medion and Julian's
forces every few battles, with some battles fought by more than one force (see `docs/CAMPAIGN.md`).

**No game data in this repository.** Players supply their own discs. The build reads them and the
patches carry only this project's code and data. `.gitignore` keeps disc images, extracted files,
save files and test fixtures out.

**Apply SF3Sync on its own.** No other patches can be applied together with this patch unless
this README names them. Fixes from other patch sets that the campaign needs are built into SF3Sync
itself (`docs/BUGS_AND_FIXES.md`). Named exceptions: the SF3Translation English translation the
Scenario 3 base disc carries, and the patch wizard's "Enable Debug Mode" (testing only). The build
(`tools/fixes/build_fixes.py`) makes its fixes from the player's own discs, and takes one wizard patch
as it is from the player's wizard install (Edmund Redemption Scene; `--wizard`).

**Shining the Holy Ark's music (optional).** With the player's Shining the Holy Ark disc, the build
adds its 48 songs as new music ids 0x48-0x77 (sound test and future scenes; `tools/music/stha.py`,
`docs/MUSIC_AUDIT.md` 4.4). Without that disc the step is skipped and nothing else changes.
`docs/MUSIC_IDS.csv` lists every music id (source, length, where the scenes and battles use it);
`emu/render_music.py` renders them from a built image to WAV files for listening.

**Building and plans:** `docs/BUILDING.md` (how the disc is built, and the standalone builder
SF3Sync should become), `docs/ROADMAP.md` (the five phases and where the work stands).

## Layout

| Path | Contents |
|---|---|
| `docs/` | Campaign order, disc budget, S3 vs PD engine comparison, bugs and fixes register |
| `patches/sf3x/` | SF3X, the Scenario 3 engine extension (builds 1–10). Start with its `README.md`, `ROSTER.md` |
| `tools/disc/` | `iso.py` (ISO9660 reader), `survey.py` (file list, duplicates, budget), `build_disc.py` (disc builder: replace/add files, shared sectors, file ids kept) |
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
`patches/sf3x/bin/`. To rebuild that code (from PowerShell; the toolchain lives in
`P:\Projects\Modding - SF3 Project\Toolchain`, see below):

```
powershell -ExecutionPolicy Bypass -File patches/sf3x/make_code.ps1            # into bin/
powershell -ExecutionPolicy Bypass -File patches/sf3x/make_code.ps1 -Out <dir>  # elsewhere
```

## Toolchain (installed 11 Oct 2026, portable, no system changes)

| Tool | Folder under `Toolchain\` | Source |
|---|---|---|
| SH-2 GCC 14.2.0 (`sh2eb-elf-*`) + make 4.4.1 | `sh-gcc-14.2.0` | github.com/willll/Saturn-SDK-GCC-SH2, release gcc_14.2.0_2 |
| Temurin JDK 21.0.12.1 | `jdk-21.0.12.1+1` | github.com/adoptium/temurin21-binaries |
| Ghidra 12.1.4 | `ghidra_12.1.4_PUBLIC` | github.com/NationalSecurityAgency/ghidra |

`bin/` was compiled with an earlier GCC. GCC 14.2 builds the same sources: assembly and the X002
in-place functions come out byte-identical, the compiled C differs slightly, so new builds need
testing in the game.

## Status

- SF3X build 51 is the latest source (`docs/PROGRESS.md`); test images are built with
  `tools/build_unified.py`. The patch wizard's `Custom Mods` hold build 23 (four variants).
- Started 11 Oct 2026 as a copy of the claude.ai work folder `sf3x_project_2026-10-11`. That
  folder stays as it was.
