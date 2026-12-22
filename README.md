# SF3 Decomp

A functional C decompilation of Shining Force III for the Sega Saturn: Scenarios 1, 2 and 3 and the Premium Disc. Also the
Builder, which turns a player's own discs into playable disc images: the Definitive all-in-one campaign, the standalone
scenarios, and optional mods.

"Functional" means the C rebuilds the game's behaviour. The compiled code does not have to match the original byte for
byte. Every change is proven against the original game: function-by-function comparisons, lockstep runs and real play.
See `decomp/README.md`.

This repository holds the game's C for both platforms. The Saturn builds and the PC version (SF3PC) compile
the same source. PC-only code sits in its own files behind `PLATFORM_PC` and never goes into a Saturn image. SF3PC builds
from a pinned commit of this repository.

## No game data

Nothing from the discs is in this repository: no disc images, extracted files, graphics, music, text or saves. Every
build reads the player's own discs. `.gitignore` keeps disc images, extracted files, saves and test fixtures out.

## Layout

| Path | Contents |
|---|---|
| `decomp/` | The C. `s1/`, `s2/`, `s3/`, `pd/`: each disc's engine modules and scene files. `include/`: `sf3.h` and `options.h`, the build switches. `drv68k/`: the 68000 sound driver. `presets/`: which switches a build turns on. |
| `tools/builder/` | The Builder: a local web page (`builder.bat`) with the mod catalog and templates, and `build.py` for the command line. |
| `tools/decomp/` | From C to disc files: `hybrid.py`, `relink.py`, `relink_modules.py`, `banks_build.py`, `fitcheck.py`. |
| `tools/` | Everything else. `disc` (ISO, layout, disc builder), `sh2` (disassembler), `port` (S1, S2 and Premium Disc content on the Scenario 3 engine), `music`, `text`, save tools, `editor`, `randomizer`, `jobq.py` (the job queue). |
| `emu/` | The test harness: emulator drivers, comparisons with the original, real-play checks. |
| `docs/` | Design, decisions and engine notes (below). |
| `data/`, `scenes/`, `roster/`, `assets/` | The project's own tables, scene sources, roster survey, and art made for the project. |

## Start here

- `decomp/README.md`: how a function is decompiled and proven, and how far each part of the disc is in C.
- `docs/BUILDER_GUIDE.md`: using the Builder.
- `docs/BUILDING.md`: how a disc image is made.
- `docs/ENGINE_NOTES.md`: what the engine does, finding by finding.
- `docs/DECISIONS.md`: the owner's decisions, dated.
- `docs/ROADMAP.md`, `docs/OPEN_ISSUES.md`: where the work stands.
- `docs/PC_NATIVE.md`: the PC side.

## Building

- **The Builder:** run `builder.bat` (Python 3), open http://localhost:8730, link your discs, and pick a template.
- **Command line:** `python -I tools/builder/build.py definitive --out FOLDER [--enable ITEM ...]`.
- **Room check before a merge:** `python -I tools/builder/build.py fitcheck ALL S1 S2 --off --ident`. It checks that every
  module and scene file fits, compares the output with the accepted baseline, and compiles the C for the PC.
- **Toolchain:** two compilers build the disc, and Ghidra 12 is used for drafts only. `tools/build_paths.py` is the one
  place a build looks them up, set by set: the set's environment variable, else the `saturn_toolchain` folder of an install
  (SF3PC's setup), else the developer's folders. `python -I tools/build_paths.py` says which folder each set comes from.
  - **SH-2 GCC 14.2.0 with binutils 2.43 (`sh2eb-elf`)** compiles the game's engine and scene code. It is built
    from the GNU release archives by `tools/build_toolchain_sh2.sh` (22 Dec 2026; it replaced willll's prebuilt
    Saturn-SDK-GCC-SH2 with byte-identical output). `SF3_SH2_TOOLCHAIN` names its `bin` folder.
  - **m68k GCC 14.2.0 with binutils 2.43 (`m68k-elf`)** compiles the sound driver (SOUND.ENV). It is built from the GNU
    release archives by `tools/drv68k/build_toolchain.sh` (MSYS2's mingw64 shell), which strips its host programs. `SF3_M68K_TOOLCHAIN` names its `bin`
    folder, and `SF3_MINGW_BIN` the folder of the MinGW-w64 runtime DLLs its programs load.
  - The files a Saturn build uses from each set are listed in `tools/saturn_toolchain.json`; `python -I tools/build_paths.py
    copy DEST` copies them into an install's layout.
  - A build that only writes data (`--data-only`, see `docs/BUILDING.md`) needs neither compiler.

## Licence

This project's own work, its tools, data and own C code, is licensed under the GNU General Public License version 3
(`LICENSE`). The licence does not cover the game: the C code decompiled from Shining Force III, the game and everything on
its discs belong to their owners. The translation belongs to the Shining Force III Translation Project. This is a fan
project. It is not made, supported or approved by SEGA.

## Related repositories

- **SF3-Tools** (private for now; to become public): the Builder and the decomp tool, exported from here only after leak
  checks and a code review.
- **sf3pc:** the PC engine and installer.
