# Building SF3Sync

How a disc image is made today (rewritten 11 Dec 2026: the SF3X-era `tools/build_unified.py` flow is gone from this page).

## Why a builder, not a patch-wizard patch

The SF3Translation patch wizard applies a patch to **one** disc, file by file. SF3Sync does not fit that model: it takes
data from several discs (S1, S2 and the Premium Disc are ported into the S3 engine), it recompiles the game's code from
the decomp's C, and it repacks the disc. A byte-level patch of the finished image would carry the other discs' data, which
is not distributed. So SF3Sync is a **builder**: the player supplies their own discs and the builder writes a new image.
Nothing of the translation patcher goes into a build (docs/BUGS_AND_FIXES.md section 3).

## What you need

| | Notes |
|---|---|
| Python 3.10 or later | The builder and every build tool run on it. **openpyxl** is needed (the builder's wording and the sheets are `.xlsx`). **numpy** and **Pillow** are needed only when a build includes compact films (`tools/video/cinepak.py`). Nothing else is installed with pip. |
| The player's discs | Scenario 1, 2, 3 and the Premium Disc, each a `.cue` with its tracks or a single-track `.bin`; which ones a build reads depends on the template (a standalone reads one). The English text comes from the translation's `Patches` folder (`SF3_PATCH_FOLDER`) or from discs that are already translated; an original Japanese disc without it builds Japanese. |
| The SH-2 compiler | GCC 14.2.0 and binutils 2.43 for `sh-elf` (programs `sh2eb-elf-*`), built from the GNU release archives by `tools/build_toolchain_sh2.sh` (MSYS2 mingw64 shell; 22 Dec 2026: it replaced a prebuilt download, `sh-gcc-14.2.0`, and every decomp object and the owner's Definitive image came out byte-identical). Point `SF3_SH2_TOOLCHAIN` at its `bin` folder. Compiles the engine and scenes. |
| The m68k compiler | GCC 14.2.0 and binutils 2.43 for `m68k-elf`, built from the GNU release archives by `tools/drv68k/build_toolchain.sh` (MSYS2 mingw64 shell), which strips the host programs and DLLs it installs (`--strip` strips an installed one; 22 Dec 2026: the set's 13 files 872 MB -> 57 MB, the sound driver byte-identical). Point `SF3_M68K_TOOLCHAIN` at its `bin` folder and `SF3_MINGW_BIN` at the folder of the MinGW-w64 runtime DLLs it loads. Compiles the sound driver (SOUND.ENV) when the plan has a sound fix (`FIX_SND_` switches). |
| A work folder | `SF3_WORK`, else `Work` beside the main checkout's parent folders. Receives what is extracted from the discs and the build cache (`<Work>/cache/build`, 1.5 GB at most). |
| An output folder | The finished image and its record. |

Neither compiler is needed for `--data-only` builds (SF3PC's: no code is compiled; see `tools/builder/build.py`).

**Where the compilers are found (21 Dec 2026, sat1).** `tools/build_paths.py` is the one place: no other file of a build names
a folder of a machine. For each set (sh2, m68k, mingw) the first of these that names it wins: (1) its variable
(`SF3_SH2_TOOLCHAIN`, or the older `SF3_TOOLCHAIN` naming the folder above `sh2eb-elf\bin`; `SF3_M68K_TOOLCHAIN`;
`SF3_MINGW_BIN`), used as it is even when the folder has no compiler; (2) the `saturn_toolchain` folder of an install, the
folder beside the one `SF3PC_INSTALLER` names (`saturn_toolchain\sh2eb-elf\bin`, `saturn_toolchain\m68k-elf\bin`,
`saturn_toolchain\mingw64\bin`), when it holds the set's program; (3) the developer's folders (`build_paths.THIS_PC`),
when they hold it, unless `SF3_NO_DEV_TOOLCHAIN=1`. A set found nowhere gets a name that is no folder, so the Build step
reports the compiler missing and no program is taken from the PATH. `python -I tools/build_paths.py [--json]` prints each
set's folder and where it came from.

**The toolchain set** (`tools/saturn_toolchain.json`): the files a Saturn image build reads from each set, found by a build
that saw only a copy of the folders (the files' last-access times), each with its size and SHA-1. `python -I
tools/build_paths.py copy DEST` copies them into DEST in the install's layout and checks each file.
The developer's SH-2 folder (`build_paths.THIS_PC`) is the set `tools/build_toolchain_sh2.sh` built (`P:\sf3-toolchain\sh2eb-elf-14.2.0`); the m68k folder is the stripped copy of those files (`P:\sf3-toolchain\m68k-elf-14.2.0-stripped`),
so `copy --from-this-pc` takes the stripped programs. Sizes (raw, zipped with deflate 9): sh2 (20 files) 42,581,900 / 19,167,688 (the prebuilt set's 15 files were 52,040,269 / 17,629,083);
m68k 57,078,292 / 25,052,385
(unstripped 871,913,055 / 286,966,404); mingw 6,596,775 / 3,167,955; all 42 files 106,256,967 / 47,388,762.
The full list of environment variables a host sets is in docs/BUILDER_GUIDE.md ("The SF3PC attach contract", "The
environment a host sets"). No fixed drive letter is needed: the optional fast scratch disk (`SF3_BUILD_WORK_FAST`, default
the developer's `build_paths.FAST_WORK`, and the code-room scratch `D:/SF3Sync/tmp/codespace`) is used only when its parent
folder exists, and a machine without it builds in the output folder and `<Work>/tmp`.

## Building

**The builder page.** Run `builder.bat` (or `python tools/builder/server.py`), open http://localhost:8730, link your discs
on step 1, pick a template and the mods on the following steps, and press Build. The page and the command line run the same
plan and recipe.

**The command line.**

```
python -I tools/builder/build.py TEMPLATE --disc S3=PATH_TO_S3.cue [--disc S1=... --disc S2=... --disc PD=...] --out FOLDER [--enable ITEM ...] [--disable ITEM ...]
```

`TEMPLATE` is `definitive` (the all-in-one, S1-S3 + Premium Disc), `base` (Scenario 3 on the decomp engine) or, as the
standalone cards become available, `definitive-s1`, `definitive-s2`, `definitive-s3`, `definitive-pd`. `--developer` (the
page's Developer Template box) lets a build include planned templates and items; `--force` passes over a plan's problems and
is for development only. `build.py TEMPLATE --check` runs the cheap checks (discs, room, tables) without building.
`build.py fitcheck ALL S1 S2 --off --ident` is the room check before a merge (see below). Run `python -I tools/builder/build.py -h`
for the rest.

The result is `NAME.cue` with its tracks in the output folder, with a `.build.json` record beside it. In Beetle Saturn set
Cartridge = Extended RAM (4 MB); a real Saturn needs the 4 MB RAM cart for the larger builds.

## Parallel compiles in an image build (24 Nov 2026)

An image build (`tools/builder/build.py`, the page's Build button) compiles its engine modules and scene files in a
pool of worker processes. `SF3_BUILD_JOBS` sets the count (default 6; `1` is the old one-at-a-time behaviour, in the
build's own process, no pool). `SF3_BUILD_FRESH=1` makes a build neither read nor keep the builder's `banks_cache`
(for timing and identity runs). What runs in parallel (`tools/decomp/parjobs.py`):

| Step | Tool | How |
|---|---|---|
| the engine modules, packed (`new modules`, `new modules --opt`) | `build_modules.py` | one `hybrid.py` process per module, in threads |
| the modules linked normally (`relink`) | `relink_modules.relink_all` | one worker process per module, each reading the packed build once |
| a disc's scene files (`new S3`, `new S1 --opt`, `new S2 --opt`) | `scenes.py build` | one worker process per file; each worker loads the disc's analysis and library once |
| the scene files linked normally (`relink.py --all`) | `relink.py` | one worker process per file |

Each compile makes its own temporary folder (`tempfile.mkdtemp`) and writes its own output files, so workers share
nothing but the read-only analysis. The results are collected in item order: every printed line, manifest and the
scene summary come out as the sequential run makes them, and the images are byte-identical for any worker count
(ENGINEERING_LOG, 24 Nov 2026). The disc image write, the layer, the bank files and the scan stay single-threaded.

## The build cache (25 Nov 2026)

`tools/decomp/buildcache.py` keeps the results of the compile and link steps by a SHA-1 of exactly what they are made from, so a
build that differs from an earlier one in a module, a scene file or a tool only redoes that part. It is on by default and shared
by every build and worktree on the machine.

**What is kept** (one file a result, under `<cache>/v1/<kind>/<ab>/<key>.sfc`):

| kind | made by | the key |
|---|---|---|
| `hybrid` | `hybrid.build`: an engine module's packed build (`build_modules.py`), a scene file's packed build (`scenes.py build`), an EFFECT.BIN block, the PD's modules: the compile, the placement and packing, the output file, its `.ovl`, the report and what it prints | the C as the compiler sees it (`gcc -E -P` with the build's flags: the file and every header it really includes, the `-D` switches), the raw source and its `"..."` includes (the ENTRY/KEEP/MIDDLE marks are read from that text), the original's bytes, the base and overflow addresses, the symbols given to the link script, `--pack` / `--pack-keep`, the switches, `HYBRID_KEEP`, the tools |
| `relink` | `relink.relink`: a scene file linked normally (`relink.py --all`, S3's files whose packed build kept functions) | the packed build's generated source and report (the build folder's name masked), the original, the analysis' symbols and function map, the preprocessed source, the tools |
| `cc` | `relink_modules.relink`: the compile (and the `sh_noalign` pass) of a module linked normally | the preprocessed source, the flags (not the `-I` / `-include` paths), the tools |

The tools are hashed by content (`hybrid.py`, `disasm.py`, `option_index.py`, `buildcache.py`, plus `relink.py` for `relink` and
`sh_noalign.py` for `cc`: the files they import, found as `tools/cachestamp.py` finds them) and so are the toolchain's executables
(size and time). Nothing else is read: the folder a build runs in, the worktree and the output path are not part of a key, so a
second worktree, a build copy and the builder's own run all find each other's results. An unrelated edit that changes the
preprocessed text (a new prototype in `sf3.h`, a comment in the file's own C) is a miss, never a wrong hit; a header's new
`#define` or `OPT_` switch that no code of the file uses changes nothing.

**Where:** `SF3_BUILD_CACHE=<folder>`, else `Work/cache/build` (`SF3_WORK`, or the project's Work folder found from the repository;
the builder's own folder for a player's build). `python -I tools/decomp/buildcache.py where | stats | prune | clear`.
**Off:** `SF3_BUILD_CACHE=off` (or `0`, `no`, `none`), and `SF3_BUILD_FRESH=1` (the timing and identity runs: no banks cache, no
build cache). `SF3_BUILD_CACHE_LOG=<file>` appends a line a hit, miss and store (the seconds a hit saved).
**Safe to share:** a result is written to a temporary name in the same folder and renamed, so two builds writing at once never
leave a half file; a file carries the SHA-1 of its body and a damaged one is a miss; a result that exists is not rewritten. A
build from tools that have no `buildcache.py` (an older frozen copy) ignores the folder and is unaffected.
**Size:** at most `SF3_BUILD_CACHE_MAX_MB` (default 1536). At most once in six hours the first process to store a result starts a prune in a
detached process of its own, so no build step waits for it; one prune runs at a time (`.prune.lock`)
(`prune`: the least recently used files go first; a hit refreshes a file's time). To clear it: `buildcache.py clear` or delete the
folder.

**The disc image write** (`patches/sf3x/iso_patch.py build_sector`, used by `build_disc.py`): EDC four bytes a step and ECC for
all 86 P and 52 Q columns at once (a column's k-th byte of every column is one slice or one `itemgetter`; `a = F[a ^ t]` is a
`translate` of the XOR of two big integers), standard library only: 0.62 ms to 0.22 ms a sector, the same bytes
(`build_sector_ref` is the byte-at-a-time original; 600 random sectors compared). `build_disc.py` prints how many sectors it
built and how long they took.

## Checking a build

The sf3x step writes `Work\build\sf3x` (the patched modules, their `.DFR` edits and the data file);
since build 81 it also removes an older build's files for a module it no longer edits. These read
that folder:

- `python -I emu/test_states.py`: the main regression suite (sh2emu on the owner's Beetle save states,
  the build written into them).
- `python emu/test_all.py`: the older sandbox tests (harness.py / sf3xenv.py; `emu/paths.py` maps
  their RAM-dump states onto Beetle states, `Work\states\church.state` among them, with X002/X003
  put back as the disc has them, a blank cartridge, debug mode off, the data file's directory size
  fixed and the test-roster switch off). Rewritten 20 Oct 2026 (build 81) so they don't depend on
  the roster: a test defines the characters it needs (build 3-10's Masked Mage, Wolf Baron, Blue and
  Red Monks) at ids the roster leaves free and sets its forces itself (`emu/roster_fixture.py`), and
  the battle-2 recruit check follows whatever rule characters_ext.json has. 14 files, 218 checks,
  all pass.
- `python emu/church_check.py`: the church's promotion decision and the class shown, for every
  character, against `patches/sf3x/tools_roster.py --check`'s model.

## Does the engine still fit? `build.py fitcheck` (25 Nov 2026, O73)

An image build used to find an engine module without room 20 minutes in (O73: X003). Before merging any C or text change:

    python -I tools/builder/build.py fitcheck [S1 S2 ALL] [--off] [--ident] [--parallel N] [--enable ITEM[,ITEM]]

It runs the image build's engine steps without the images (banks_build.py `copy`, `layer`, `new modules`, `new modules --opt`,
`relink`) for each target with its template's default switches (the Definitive preset; ALL is the all-in-one) and prints one
line a module that is over (unit, bytes over, the limit address), then the tightest modules' spare bytes (X003's always).
Exit code 1 when a module doesn't fit. About 7 minutes for S2 alone, targets two at a time, in `Work/tmp/fitcheck/<target>/`.
`--off` also lays the engine out with no switch; `--ident` compares the switches-off packed modules with the nightly's
`ident` baseline (a parity break shows now); `--enable retail-debug-mode` adds catalog items to the template's defaults (the
Tweak that keeps the debug code, 25 Nov 2026: O83). X003 and X018 are always listed; a module with an extension (EXT
below) counts it as spare whether this build used it or not. The image build itself runs the relink right after the engine compile (before
S3's scene files, 10 minutes later) and checks the free space of its drives before any work. X003's items' text is a hole
in X003's layout (`relink_modules.HOLE`, 0x620 bytes at BANK_ITEM_TEXT_AT 0x0603A684): the code goes around it.
The nightly's `branches` step lists, for each unmerged branch with a worktree under `Work/tmp/*/wt`, the commits it is
behind main, whether it merges cleanly (`git merge-tree`) and whether the merge result still fits (a temporary worktree).

## PLATFORM_PC and OPT() (25 Nov 2026, branch pc-compat)

The same C is compiled for the PC native version (SF3PC, a separate repo) with `-DPLATFORM_PC`. With it unset (every
Saturn build) the output is byte-identical to before; `build.py fitcheck S1 S2 ALL --off --ident` and the nightly `ident`
step prove it.

- **`OPT(X)`** (decomp/include/options.h): a build switch as an expression, `if (OPT(FIX_EXP_TIERS)) ...` (no `OPT_`
  prefix). On the Saturn it is the constant `OPT_X` (every switch there has a 0 or a value, so `if` works as `#if` did
  and GCC drops the dead branch: X013's kill EXP is written this way and its bytes did not change). Under `PLATFORM_PC`
  it reads `sf3_opt_X`, an `s32` the PC platform defines for each switch (a runtime flag). New switch code uses
  `if (OPT(X))` wherever the code allows; the existing `#if OPT_X` blocks stay until a later conversion.
- **`PLATFORM_PC` alternatives** for the SH-only constructs (each Saturn text unchanged): `SF3_SR_GET(v)` /
  `SF3_SR_SET(v)` (stc/ldc sr), `SF3_CALLER_R13(v)` (effects 31 and 34's caller r13), `SF3_TRAPA(n)` (effect 2's
  trapa #9), all in sf3.h, the platform providing `sf3_pc_sr_get/set`, `sf3_pc_caller_r13`, `sf3_pc_trap`; X012's
  `STACK_*` (no-ops) and `CALL5_PUSHED` / `CALL6_PUSHED` (ordinary calls) and its member-turn asm blocks; the 1ST shift
  helpers (`s1st_asr8/14/21`, S1 X1TANIDA's, as plain `>>`); pd/x044's `___ashiftrt_r4_9`; X012's turn-strip exception
  table (a const array from `TS_EXCEPTION_KEYS` / `TS_EXCEPTION_BYTES`, written by gen_turn_strip.py beside the asm
  string). A new SH-only construct needs the same pairing (docs: Work/runs/agent_rules_2026-11-23.md).

## The overnight regression run (17 Nov 2026)

One entry point, `tools/nightly.py`, queues the long checks through `tools/jobq.py` and writes one summary:

    python -I tools/nightly.py queue            (add --quick for the 30-minute short run, --only / --skip STEP,..)
    python -I tools/jobq.py run                 (starts the jobs as the CPU allows; leave it running)
    python -I tools/nightly.py summary          -> Work/nightly/<date>/SUMMARY.md

SUMMARY.md opens with the verdict line, then one row a check (PASS / FAIL / SKIP / NOT RUN and a one-line reason), then
the last log lines of each failure. It covers: the fast checks (build_tools_test, builder test_codespace, catalog and
wording checks, codespace --check); the planted and unit tests (prison_stash_test both ways, the extended specials and
wide ids tests, emu/fixbatch_test.py's cases poison snapshot guests queue hud); the extended specials' and wide ids'
lockstep battle tests (`ext_specials_battle_test` on the user's battle states 4, 6, 9; `wide_ids_battle_test` and
`wide_ids_look_battle_test` on a monster-bank test disc the step makes in its own folder); the switch-off identity of the
35 packed modules, and the Base build's equivalence lockstep against the original disc (`emu/base_lockstep.py`: those
switch-off modules in the user's real-play states, battles 4, 6, 9, 15 and towns 11, 13, 22: the same logic, timing may
differ); the Definitive Standalone S1 and S2 builder builds (`tools/builder/build.py definitive-s1|s2 --force`), the
Premium Disc Standalone (`banks_build.py --scenario PD`, its steps as docs/PD_STANDALONE.md 9.4, then `boot_check.py
--scene 27`) and the S3 Definitive build (`emu/alltest_build.py definitive`) each with `boot_check.py`; one AI-led battle
per standalone (`emu/standalone_battle.py`: S1's battle 1, requested from its first field: a synthetic entry; S2's battle
201); `emu/story_run.py` on the S3 image for 60,000 frames and `story_run.py --standalone` on the S1 and S2 Standalones
for 300,000 frames each (story battles reached, faults, stalls); and the all-switches battle sweep (`emu/alltest_build.py
all|base --own-start` images from the working tree, `emu/alldrive.py --request` over every S3 battle row in three parts
on each, from the image's own start state (`emu/own_start.py`: a field of its new game after battle 301, so the resident
1ST and X001-X006 are the image's and their switches run; the original disc's debug-menu state when it can't be made),
`emu/alltest_summary.py`). Every job writes only into
`Work/nightly/<date>/` (TMP included); `tools/nightly.py`'s docstring lists the steps, their CPU slots and what is left out.
Tests that only print what differs between off and on (fixbatch_test) and the switch-off hashes are compared with a
baseline (`Work/nightly/baseline/`, written by the first run): after an intended change of the switch-off build or of
those outputs, `python -I tools/nightly.py accept` takes the last run's as the new baseline.

## Rerunning the whole scene lockstep (19 Nov 2026)

`emu/lockstep.py` is in verify_cache's lockstep key, so a change to it makes every file's cached result stale and the
next run plays all of them. The full rerun, one job a disc (jobq names `lockreg-S3`, `-S1`, `-S2`, `-PD`, 3 slots each):

    python -I tools/jobq.py add lockreg-S3 --slots 3 -- python -I emu/verify_cache.py lockstep --disc S3 --jobs 3 -- --freeze-rng

Results are where scene_lockstep writes them (`Work/decomp_build/<disc>/scenes/lockstep/<FILE>.txt`, the cache
`verify_cache/lockstep.json`, the old log kept as `verify_cache/lockstep/<FILE>.prev.txt` when it changed); each job's log is
`Work/jobq/lockreg-<disc>.log` (CHANGED / WORSE lines with `was:`). Summary of the verdicts against the previous cached
results (files with logic differences, logs changed, states newly differing; exit 1 on a new difference):

    python -I tools/lockstep_summary.py [--disc S3,S1,S2,PD]

## Making it standalone (proposed)

1. **One entry point:** `sf3sync.py build --s1 S1.bin --s2 S2.bin --s3 S3.bin --pd PD.bin
   [--stha StHA.bin] [--wizard Patches] --out SF3Sync.cue`. It replaces the hard-coded paths in
   `x5lib.DISCS` and the work folder (a temporary folder by default), and runs the same steps in
   play mode.
2. **Check inputs first:** each disc's product code and version from its header, the files the
   build reads (with sizes or hashes), and the wizard patches it needs. Report what's wrong before
   doing anything.
3. **Release package:** the repository's code and data (SF3X `bin/`, JSON configs, scene sources),
   plus a packaged executable (PyInstaller) so players don't need Python. Optional extras can ship
   as files the build adds: the owner's decision (14 Oct 2026) is that converted minor assets, such as
   the converted Holy Ark music or PD portraits, may ship in releases. Converting doesn't change
   who owns them, so that is a release-policy choice. The repository itself stays free of game
   data.
4. **Versioning:** the image names its build (SF3X build number and the repository commit) in a
   file on the disc, and the title screen can show it.

## The engine laid out from scratch (24 Nov 2026, OPEN_ISSUES O17)

Every image's engine (1ST and the 34 modules) is linked as normal code, not packed into the original's slots: no
function stays as the original's code for want of room. The SGL and library routines that have no C stay where they
are (islands).

- **The layout** (`tools/decomp/relink_modules.py`, F2b since 11 Nov 2026): a module's C functions go one after another
  (or biggest first into the free parts, `layout_fit`). These keep their addresses:
  - what another file addresses: export stubs (rewritten), the PINs from the reference scan (`scan`: other files' C,
    data and original code naming a function's start; Work/analysis/relayout_pins_2026-11-24.md counts them);
  - data islands, X039's reservations (`x039_map.json`), the overlays' shared parts (`hybrid.pack_parts`).
- **Jump pins** (new, 24 Nov 2026): a pin whose C can't stay at its address keeps only a jump there, and its code goes
  wherever the layout puts the rest. That is when the C is larger than the room up to the next pin, island or
  overwritten part, or needs an alignment the address lacks. The jump is `hybrid.pack_stub`: `bra; nop` within 4 KB,
  else `mov.l/jmp` through r0, as in the packed builds. A pin with room for a bra only gets its code placed within the
  bra's reach. Only pins that would otherwise stop the relink become jumps, so every module that relinked before is laid
  out exactly as before.
  - 1ST needs this: of its 228 pins, 139 stay in place and 88 go through a jump (7 of them a bra; 984 bytes in all).
    It ends with 7,208 bytes free, switch-off and relaxed.
  - The original EFFECT.BIN's 7,851 words naming 1ST all name pinned or jumped functions. A scan of every other S3
    file found 5 words naming a moved one: the developer-test scene X1BTL99, which no row loads, and image bytes in
    ITEM_CG.DAT.
- **Where**: the builder's S3 recipes (`s3-base`, `definitive-s3`, `recipes.relink_engine`): the switch-off packed
  build of the same C first (the build folder's `split`: Work/decomp_build/S3/modules_packed was 9 Nov 2026's), then
  `relink_modules.py build --relax` with the switches. The same runs in `emu/alltest_build.py` (the nightly's S3 images)
  and in `banks_build.py relink` (the Standalones and the all-in-one; 1ST too since 24 Nov 2026, and the
  `cart1st` / `high1st` 1ST builds). S1's transplanted code names S3's 1ST through its map, as it names the modules
  (`s1_transplant`). The nightly's `ident` hashes the relinked switch-off engine as `engine/`, and `lockstep` plays it.
- **Scene files grown past their end** (`relink.py` GROW, 24 Nov 2026): 7 battle files have C larger than their whole
  code region: S1 X1BTL02, 101, 103, 107 and 109, S2 X1BTL209 and S3 X1BTL91. Each has one script function 25-45%
  bigger than the original's.
  - What doesn't fit goes after the file's end (from the next 16-byte boundary).
  - The file's own variables, which start right at its end, move up by as much (whole 0x100 steps). That covers their
    symbols, the C's numbers for them and the file's words naming them. The data stays put.
  - Anything the file names from its end up to 0x06068000 counts as its own: X011 and X021 load there, and the
    largest scene file, X1BTL328, ends at 0x06067894.
  - The file is bigger on the disc: build_disc moves it to the track's end when its sectors don't hold it.
  - Growth: X1BTL02 5,888 bytes (variables +6,144), X1BTL101 380 (+512), 103 692 (+768), 107 316 (+512), 109 188 (+256),
    X1BTL209 452 (+512), X1BTL91 1,052 (+1,280).
  - `decomp_image.py` relinks any project packed file that keeps functions original (the S3 path). `banks_build.py new
    S3` relinks S3's such files for the Standalones' and the all-in-one's S3 places (`s3_scene`).
  - **Testing a grown file from a saved state:** the state's cached GFS directory holds the old size, so GFS loads only
    that much. Point the hybrid run at its disc first (`state_patch.gfs_dir_writes`;
    Work/tmp/relayout/scripts/lockstep_gfs.py wraps lockstep.py so). A run from power-on reads the disc's own
    directory.
- **What relink.py and relink_modules.py need from the C:** a number naming a place in the file's own code (a call or a
  table of function addresses) is written `FN(0x...)` (sf3.h: the number in a packed build, a symbol in a linked one).
  A bare number stops the relink ("the C names N places in the code by number: symbols first") and the image keeps the
  packed build, functions kept original included (25 Nov 2026: S3 X1BTL313 on the all-in-one).
- **Holes:** X003's items' text (`relink_modules.HOLE`, O73) is fixed bytes to the from-scratch layout like an island, so
  jump pins, layouts and the word pass go around it; merged 25 Nov 2026 with every image at 0 functions kept original
  (Work/runs/agents/2026-11-25_relayout_merge.md).
- **Extensions** (`relink_modules.EXT`, 25 Nov 2026, O83): a module whose code fits no layout of its region gets room past its
  file and BSS, laid out with the rest; the data and BSS between are kept like an island and the file runs to the last code
  placed there. Only X018 has one (0x0608AEC0-0x0608C000, 4,416 bytes: ENGINE_NOTES "X018's room"), used by the all-in-one
  with the retail debug mode (a 14,060-byte X018). Every build whose region holds its code is laid out as before. The image
  steps take the longer file (decomp_image.py checks the manifest's `ext`; build_disc moves a file past its sectors). A
  saved state keeps GFS's directory: point it at the image (`state_patch.gfs_dir_writes`) before testing a grown file.

## Packing and install notes (moved from ENGINE_NOTES, 19 Nov 2026)

How the packed builds place code that does not fit its slot, and how a packed module goes into a live state;
moved from `ENGINE_NOTES.md` (engine facts only since 19 Nov 2026).

### FIX_CD_STALL in the packed 1ST (12 Nov 2026)

- The packed 1ST has no room for it in the job's slot (732 bytes,
  the C 696, the largest free part 308): it sits after `s1st_sound_pump` in that function's slot (272 bytes free),
  a static function in the same `.orig` section, kept second by `no_reorder`; the job only calls it.

### tex_alloc in the packed 1ST (FIX_SLOWDOWN, 15 Nov 2026)

- 1ST's C of tex_alloc (280 bytes) is longer than its slot (228) and the packed build's largest free part is 60 bytes, so it stays the original's code with the switch off; the 264-byte search is placed (0x0601DB9C) with it on, as the code is a macro that `hybrid.py --pack-keep`'s check for option code in a kept function does not see. In a live state only 1ST's tex_alloc can be installed (`slowdown_probe.py run --install-default 1ST:06004000:HYBRID.BIN`, a default build with the cartridge overflow, every other function `HYBRID_KEEP`): a whole packed 1ST written into a running state freezes it.

### Installing packed X005 into unified131's battle states (15 Nov 2026)

- **Installing packed X005 into unified131's battle states**: unified131's X005 and X006 differ from S3's in one pointer each (X005 +0x74 -> 0x060F95E4, X006 +0x4E0 -> 0x060F9640: hooks of the S1 port); a stale master-stack word into x005_instance_draw keeps lockstep.install from writing that slot, and a half-written module stops the game; those two pointers copied into a packed X006 (code there) end in SGL's ADDRESS ERROR loop (1ST 0x0601058E; the faulting PC and SR in the exception frame on the master stack). Writing every byte the build changes at once works.

### x005_camera_update stayed the original's in packed builds (15-23 Nov 2026)

- (code) **x005_camera_update (0x06040BFC) stayed the original's code in every packed build** (its C was 1,672 bytes, its
  slot 1,668): a switch's code there couldn't ship packed. Since 23 Nov 2026 (room-dividend pass) its C is 1,660 bytes
  (`optimize("no-ivopts")`: the height-map walk's step computed each pass, as the original does) and it packs as C.

### x006_map_init packs only by trading slots (16-17 Nov 2026)

- (packing) **x006_map_init (0x06044040, C 1,136 bytes, slot 1,132) packs only by trading slots with x006_map_colours**,
  which must then fit map_init's slot less the jump, 1,120 bytes: the Definitive build's map_colours with the switch was
  exactly 1,120 (16 Nov), 1,096 since the shading step's choice moved into x006_ring_step (17 Nov). Anything more in
  map_colours keeps map_init original (and map_init carries OPT_SCENARIO_BANKS code).

### Relinked modules and a bank's battle block (16 Nov 2026)

- **Relinked modules move internal functions**: the scenario builds' relinked modules (relink_modules.py, Definitive S1 /
  S2) put every function at a new address and keep only the export stubs: a caller of a function no export reaches
  must take its place from the build's map (X003's glyph maker 0x06038CA8 is at 0x060385E4 on the 14 Nov S2 image,
  0x060385E0 in the 15 Nov relink; X017's icon 0x0608A28C at 0x0608A0F4). The original's place there is the middle of
  another function: the Bestiary hit an illegal instruction (vector 4, 1ST's handler loop at 0x0601B3B2). Data past a
  module's code region (X003's window slots 0x0603BEC0, X013's lists 0x06086C98, X017's 0x0608E8C8) stays. Packed
  builds keep both functions in place (their manifest lists each function's address).
- **X039's code region keeps its islands, its pins and a reservation** (23 Nov 2026): the relinked X039's "free space
  after the code" (the map's head line) still holds four of X039's data islands (the PCM player's tables at
  0x060C4AB8, 0x060C54F8, 0x060C5954, 0x060C5CEC) and TURN_ORDER_STRIP's pin `x039_ts_show` 0x060C4C20, and its last
  1,604 bytes (0x060C6D4C-0x060C7390) are reserved for the continuation record: `relink_modules.py` ends X039's code
  below them. Anything placed there goes into `tools/decomp/x039_map.json` first (`x039_map.py check`, run by
  `build_tools_test.py`; `x039_map.py free CODE_END` lists the free pieces; `Work/analysis/x039_scrutiny_2026-11-23.md`).
- **A bank's battle block is not in memory in the field**: X008 has 0x06054500 there (banks.h), so a field reader of the
  bank's alias pairs reads them from the bank's X007 file (its sectors 15-16: the block at file offset 0x7F00).

### Linker relaxation in the relinked builds (23 Nov 2026)

- **What it is**: the user, round 22: "minor timing differences are acceptable and fall within parity". The relinked
  (switch-on) builds compile the modules' C with `-mrelax` and link with `ld --relax`: a call `mov.l @(d,pc),rN; jsr @rN`
  to a function within `bsr`'s reach (+-4 KB) becomes `bsr`, and its pool word goes when nothing else loads it (2 to 6
  bytes a call; a converted call skips an instruction and a literal read, so it runs a few cycles sooner). The compiled
  instructions are the same with and without `-mrelax` (it only adds the assembler's marks); only ld changes them.
- **Two of ld's SH relaxations are kept out** (`tools/decomp/sh_noalign.py`, run on the object before the links; both
  found by base_lockstep's state 4, where X005 and X012 relaxed ran into an illegal instruction, 1ST's handler
  `s1st_exc_general` 0x06010610, within 16-55 frames): ld's load alignment (`sh_elf_align_loads`), which swaps
  neighbouring instructions it judges independent so that loads fall on 4-byte boundaries (it reordered the code in
  hundreds of places; the object's R_SH_CODE, R_SH_DATA and R_SH_LABEL marks, which only that pass reads, become
  R_SH_NONE), and relaxation inside a function with a switch table: GCC's tables (`mova`, `mov.b`/`mov.w @(r0,rN)`,
  `braf`) hold the distances to the cases as numbers the assembler fixed (these objects have no R_SH_SWITCH
  relocations), so a call relaxed between the table and a case moved the case and the jump landed off it (X012
  0x0607134C's table unchanged while 2 bytes before its cases were deleted). A section with a `braf` keeps its calls
  (its R_SH_USES become R_SH_NONE): 4 of X012's functions, X045's two with calls, and others (about 1.1 KB of the 12.9 KB
  the unguarded relaxation took).
- **The layout**: `tools/decomp/relink_modules.py` (`RELAX`; `build --relax`) lays a module out with the unrelaxed
  section sizes, links, lays it out again with the sizes that link measured, and links again until no section of a
  link is bigger than its place (2 or 3 layouts for each of the 34 modules; `RELAX_TRIES` 12, then a RelinkError). Those
  links run with `--no-check-sections` (the sizes are checked instead). The `.map` head line and the manifest
  (`relaxed`, `unrelaxed`) say what it saved; `banks_build.py image` reports it (`relax_line`).
- **Where**: `banks_build.py relink` (the Definitive Standalones S1, S2 and PD, the builder's recipes), on by default;
  `BANKS_RELAX=0` links unrelaxed (for a bisect). Nothing else: the packed and slotted builds, the switch-off identity
  build (the nightly's `ident`), the scene relinks (`relink.py`) and the whole-game link are unchanged.
- **The scenario layer too** (23 Nov 2026; `banks_build.py layer`, `layer_relax_on`): `banks.c` compiled with `-mrelax`, `sh_noalign.relax_safe` on
  the object, `ld --relax`; the 12-byte stubs are assembled apart and not relaxed (their addresses are the other builds'
  map). Controls: `BANKS_RELAX=0` (as the modules) or `BANKS_LAYER_RELAX=0` (the layer alone). Measured, .text before ->
  after: S1, S2 Standalones and the Definitive-style S1 (default switches) 5,840 -> 5,488 (Definitive-style 5,856 -> 5,504),
  PD Standalone 5,848 -> 5,496: **352 bytes freed** in each (layer 15,536 -> 15,184 of 15,600; room 64 -> 416). The
  stubs stay 540, .rodata 20, .bss 9,128. The campaign block moves down 0x160 (banks_map.h names it).
  Proved (nightly steps run from the worktree as date 2026-11-23lr): img_s1 and img_s2 built with the relaxed layer (S1 15,200
  bytes with the image's switches), boot_check --scene 2 --cart none PASS on both; play_s1 / play_s2 (battle from power-on,
  AI-led) PASS; emu/banks_s1test.py boot (scenes 2-5 reached, in a bank from frame 3,542); img_pd PASS; bank_battles: off / 1 / 2
  layers (S1, S2) each `bank_battles_test` 22 checks PASS, S2 with BANK_BATTLES=2 battle won from power-on. The step's "off
  identity" checks differ by 16 bytes from the images' layers with or without relaxation (the image's switches add
  BANK_BOOT_WORD since the SAVE_UNIFIED boot-word change; the step builds with `--switches ''`): not from this.
- **Measured** on the switch-off C relinked without ROOM (`Work/tmp/roomlevers/lock`, 23 Nov 2026): 11,808 bytes over the
  34 modules: X014 1,588, X012 1,108, X039 1,004, X049 1,004, X009 992, X013 668, X008 640, X032 544, X044 524, X026 380,
  X002 340, X007 324, X011 296, X023 280, X006 276, X003 256, X005 228, X017 224, X027 216, X021 200, X022 132, X015 84,
  X031 and X033 76, X024 72, X019 68, X016 60, X048 40, X018 32, X025 28, X035 20, X046 20, X001 8, X045 0 (its calls
  are in its two functions with switch tables, `x045_action` 0x060A02A0 and 0x060A0468).
  In the Definitive Standalone S1 build (the builder's definitive-s1, 63 switches with STRIP_DEBUG, banks_build's ROOM;
  23 Nov 2026, on main 6abee12): 11,480 bytes of code (X014 1,556, X049 1,004, X009 992, X012 976, X039 928, X013 692,
  X008 632, X032 544, X044 524 ...; X002 348, X003 244, X007 220, X001 8, X045 8). Free in the modules that were tight
  (22 Nov: X045 12, X002 160, X001 180, X003 260, X013 386, X007 666), relaxed and stripped: X045 20, X002 552, X001 188,
  X003 1,132, X013 1,538, X007 1,202 (`tools/builder/data/codespace_relinked.json`).
- **Parity** (base_lockstep, the user's states, the 34 modules relinked from the switch-off C installed whole into the
  running original, 12,000 frames a state, the seed frozen; 23 Nov 2026): relaxed, 7 states and 0 with different logic
  (13 identical; 4, 6, 9, 15, 11, 22 the same values apart from speed), as the unrelaxed relink (the same verdicts on every state); relaxed
  with STRIP_DEBUG the same (7 states, 0 with different logic, 13 identical). Before the two guards, relaxed X005 and X012 each stopped state 4 (in 55 and 16
  frames); a section-by-section bisect (Work/tmp/roomlevers/usesbisect.py) found no single bad call, which led to the
  switch tables.
