# Builder capabilities: designs

Eight capabilities proposed on 13 Nov 2026, in the order the user asked to design them. Nothing here is built yet. Each section gives:
- what the capability is for;
- what exists today;
- the design;
- what the player sees;
- the questions only the user can answer.

The mod format itself (keys, local ids, the load order, manifest.csv, requirements.csv) waits for the data layout review (`Work/runs/overnight_2026-11-12.md` item 10). Capabilities 3, 4 and 6 read that format, so they are built after the review.

## 1. Rebuild scene-level switches

**For:** most bug fixes and many mods change scene code (S1 X1BTL114, X1RINJIN, X1STRI_H ...). Today the builder can't turn those on.

**Today:**
- `recipes.switch_modules` (once `option_modules`) rebuilds only engine modules (X0xx, 1ST). It refuses a switch that scene C uses: "doesn't rebuild for switches yet".
- The single-scenario Definitive builds go through `banks_build.py`, which has a fixed `OPT_FLAGS` list, so they get the bug fixes whatever the player picked.

**Design:**
- **Switch index.** `tools/decomp/option_index.py` scans `decomp/` for `OPT_<name>` and writes, for each switch, the engine modules and, per disc, the scene files whose C tests it. The index is cached by the C files' hashes.
  - The catalog check uses the index: an item whose switch tests nothing is reported ("changes nothing").
- **Scene rebuild.** For each disc in the build, rebuild only the scene files that test a switch that is on. This uses `scenes.py build` with `SCENES_OUT` set to the job's folder, `SCENES_PACK=1`, and `HYBRID_EXTRA_CFLAGS` built from the selection. The rebuilt files are merged over the project's packed scenes, the way the rebuilt modules are merged today.
- **One source of switches.** `banks_build.py` takes its flags from the build plan; the constant goes. Base gets none. The fixes on today are Core (always on in a template that takes them), as the catalog now says; `template_switches` includes them.
- **Cache.** A rebuilt file is kept under the key (file hash, the switches it tests that are on). The next build with the same choices reuses it.
- **Checks.**
  - A rebuilt file must still pack with every function in C. If a switch makes a function too big for its slot, the plan names the switch and the file, and the build stops.
  - With every switch off, a file is byte-identical to the project's (already the rule).
- **Player sees:** nothing new. The fixes simply work when ticked, with "Rebuilding 3 scene files for 2 changes" in the build log.

**Built (13 Nov 2026):** `tools/decomp/option_index.py`; the catalog check's "changes nothing" problem; `recipes.build_scene_switches` / `build_with_switches` (once `build_scene_options` / `build_with_options`) (cache `Work/builder/scene_cache`, "Rebuilding N <disc> scene files for M changes" in the log, a `Failed` naming the switch and file when a function stays original); `decomp_image.py --scenes`; `banks_build.py --switches` (once `--options`) (default: the single-scenario Definitive template's catalog defaults). With the three S1 scene options on, only X1BTL114, X1RINJIN, X1STRI_H, X1JIN01 and X1OBAJIN change, byte-identical to a direct `scenes.py build`; about 20 s the first time, instant from the cache. See BUILDER_MODS.md, "The build plan and the build record".

**Questions:** none; this is development. **Agreed (the user, 13 Nov 2026).**

## 2. Test-play

**For:** checking a build or a mod quickly without burning a disc or playing up to the right place.

**Today:** the project runs the Beetle core headless for tests (`emu/libretro_host.py`). There is no button for the player.

**Design:**
- **A Play button** on a finished image (Build tab, Discs tab). It starts the player's own emulator with the image. The player sets the emulator's path once in Settings. The builder ships no emulator or BIOS.
- **Jump to.** "Jump to a battle or scene" makes a test copy of the image with the Debug menu mod on, and starts that. The game's debug scene list then opens any scene or battle directly. The player's real image is never changed.
  - The list shows the builder's own names for scenes and battles (from `scenes.csv`), so the player picks "S1 battle 14, Barrand North Highlands" rather than a number.
- **Quick check.** For a mod with data changes, an optional headless boot-to-title check: the image boots and reaches the title screen. It is reported as a pass or a fail, so a broken image is caught before the player plays it.

**Questions:**
- Which emulator do you play on? (Mednafen, RetroArch with Beetle, Kronos, SSF.) This decides how "Jump to" starts it.
- Should the test copy go next to the real image or in a temporary folder that is cleared?

**Decided (the user, 13 Nov 2026):** the user plays on Beetle in RetroArch; support it first, the others (Mednafen, Kronos, SSF) as well. Test copies are for us (development and checking); the shipped builds are meant to be stable. Test copies go to a temporary folder that is cleared when the test session ends.

**Built (13 Nov 2026):** `tools/builder/testplay.py` (emulator kinds and command lines, RetroArch detection, test copy via `build_disc` with the debug byte switched on in 1ST, scene list from `Work/data/<disc>/scenes.csv`), `boot_check.py` (headless Beetle host; reaches the title in about 4 s), Settings tab, Play / Jump to / Check it boots buttons (Build log, Discs tab), tests in `test_testplay.py`. Kronos and SSF command lines are untested. Jump to can't start in a chosen scene (the game has no start-up parameter; patching the boot scene was left alone), so it shows the number to pick in Scn. The debug byte is set by `mov #1` in 1ST's start-up (the rebuilt 1ST: one instruction, which also fills the cleared RAM with 1 as the patcher's change does).

## 3. "What changed" report

**For:**
- knowing exactly what a build changes against the Reference tables;
- a changelog when sharing;
- checking a mod does what it says.

**Today:** each build writes a build record, `<name>.sf3sync.json`, with the template, mods, switches and options (the mods' `settings`), but no values.

**Design:**
- **Written at each build,** beside the image:
  - `<name>.changes.html`: grouped by layer in load order. The unification layer comes first, then the bug fixes, then each mod.
  - `<name>.changes.csv`: every changed cell.
- **Each group shows:**
  - its options, in plain words from the catalog;
  - its data changes, cell by cell: table, entry name, column, Reference table value, new value;
  - added entries;
  - replaced files;
  - a count of text changes.
- **Conflicts settled by load order** show which mod won and what the loser wanted.
- **Plain words for tables** come from a column dictionary taken from `DATA_TABLES.md`. For example, "Steel Sword: attack 12 → 14", not "items.csv 0x00B attack".
- **Later:** "Compare two builds" diffs two build records.

**Questions:**
- By default, a short summary per mod with the cell lists folded away, or everything open?

**Decided (the user, 13 Nov 2026):** a report with the details collapsed, in a tree of folders split by mod; plus an archive per build of CSVs of every change, and the selected mods, components and options, as a backup.

## 4. Mod checks before building

**For:** catching a broken or stale mod before a long build, with every problem in plain and technical words.

**Today:** `catalog.py --check` and the build plan's problems cover:
- manifest fields;
- missing files;
- refused code files;
- requirements and conflicts between catalog items;
- planned items;
- targets.

Each problem is `bad` (stops the build), `warn` or `info`.

**Design (added checks):**
- **Layout.** A mod's CSV header is checked against its table's columns, and every key column must be present.
- **Values.** Each value must fit its column: byte columns 0-255, ids that exist, choices from the column's list.
- **Overwrites.** Each overwrite of an existing id is listed: the pale orange of the editor, as a report for CSV-only mods.
- **Broken references.** After the merge, references must point at something: a shop item, a drop or a starting kit naming an id nobody defines.
- **Requirements.** Each mod's requirements.csv is checked against the mods that are on, per submod.
- **Out of date.** Each overridden cell's recorded original is compared with the current Reference tables. A mismatch is listed as "made against an older Reference" (tables).
- **Limits.** Table sizes are checked (items, characters up to 126, the forge's 8 items per row and fixed row count), and text lengths against window widths.
- **Every problem has two lines:** a plain one ("The Big Swords mod changes Steel Sword's attack, and so does Balance Pack; Balance Pack is later in the order, so its value is used") and a technical one (`items.csv 0x00B attack: big-swords 14, balance-pack 13 → 13`).

**Questions:**
- Should a `warn` (for example an out-of-date mod) stop the build until you tick "build anyway", or only show?

**Decided (the user, 13 Nov 2026):** a warning pauses the build, describes the issue and names the mod, and offers to restart the build with that mod switched off.

**Built (14 Nov 2026):** `static/js/build/pause.js`; the Build button on step 4 calls `clearToBuild()` first. Every `warn` in the plan is listed (plain line, technical line, mod with section and package) with "Build without <mod>" (an untick: it changes the saved selection, and the dialog says so; the plan is worked out again with `store.planNow()` and the dialog shows again while warnings remain) and "Back to mods" (step 2 with the mod selected); no "build anyway". Core is locked, so a warning from a Core item (today Remove Slowdown on every target but the emulator) can't be fixed by a switch: it is shown as information, and when nothing else is left the build goes ahead after one dialog with the reason. A warning from the target or template with a plan fix (the 4 MB cartridge, the save target) gets a "Change target" button. The plan's `warn` problems now all carry a technical line. During a build: `recipes.py` raises only `Failed` (a failure), never a warning, so there is nothing to pause on yet; add it when a recipe has one. Tested in the browser with Sync battles on (target none) and a stubbed `api.build`; no real build was started because no disc is linked here.

## 5. Randomizer seeds

**For:** sharing a randomised game, and checking two players have the same one.

**Today:** randomizer items have `seed` settings, a number with a "New seed" button.

**Design:**
- **A seed string,** such as `SF3R-7KQ2-M9XD`, encodes the randomizers that are on, their settings, the seed number and the builder's version. The same string on the same version gives the same game. Pasting a string sets everything.
- **A spoiler log** (`<name>.spoiler.html` and `.csv`): per randomizer, what went where. It is written beside the image and hidden behind "Show spoilers".
- **A check picture:** a few item icons picked from the result, shown after the build. Two players compare them to confirm they have the same game, as other randomizers do.

**Questions:**
- Spoiler log: always written (hidden until asked), or only when ticked?
- Do you want the check picture?

**Decided (the user, 13 Nov 2026):** seeds as designed. The spoiler log is asked for in a pop-up when the player confirms the build, only when randomizer components are on.

## 6. Share and install mods

**For:** passing mods around as one file.

**Today:** player mods are folders under `<data folder>/mods/`. The check already refuses code.

**Design:**
- **Pack:** a mod folder becomes one file (a zip with its own extension) holding the manifest, requirements, data and art. Code is refused, as now.
- **Install:** pick a file. The builder shows:
  - the manifest: name, author, version, what it changes;
  - what it needs;
  - the Reference tables' version it was made for, with the out-of-date check;
  - the files.

  After a confirmation, it unpacks into `mods/`.
- **Update:** a newer version of the same mod id replaces the older one and keeps the player's settings.
- **No network features.** Sharing happens outside the builder.

**Questions:**
- The file extension (for example `.sf3mod`)?
- Can an installed mod replace one that ships with the builder, or only add new ones?

**Decided (the user, 13 Nov 2026):** the extension is `.sf3`; an installed mod can only add, never replace a shipped one. An updater may come later (no server yet): not designed now.

## 7. Hardware readiness

**For:** knowing before burning whether a build runs on a real Saturn, and with what.

**Today:**
- The target choice (`none`, `cart`, `emulator`).
- The limits summary: memory, save size and save target.
- Mods' `target_notes`.

**Design:** a verdict per build: "Runs on a Saturn with: ..." or "Emulator only, because: ...". It checks:
- the image size against a 74- and 80-minute CD-R;
- the RAM cartridge needed (none, 1 MB or 4 MB; for example Japanese-text multi-scenario builds need 4 MB);
- the save size against internal memory and a backup cartridge;
- the boot region;
- features that are emulator-only today. The cartridge's bus set-up for real hardware is still to do, so cartridge builds say "not yet on hardware" until it is.

**Questions:**
- Do you test on hardware, and how: CD-R, or an optical drive emulator (Fenrir, Rhea/Phoebe, Satiator)? With which cartridge?

**Decided (the user, 13 Nov 2026):** no hardware testing is possible; the verdict comes from the builder's own tracking of what the mod choices do to memory and storage (the limits summary), shown live as mods are chosen.

## 8. Known issues per build

**For:** honest notes with each build: which original bugs it still has, and any issues its mods bring.

**Today:** `BUGS_AND_FIXES.md` is prose tables.

**Design:**
- **A bug list as data** (`docs/bugs.csv`), with these fields:
  - id;
  - title in plain words;
  - scenarios;
  - status: fixed by a switch, left, or a candidate;
  - the switch that fixes it;
  - a link to the BUGS_AND_FIXES row.
- **In the build summary:**
  - the original bugs still present, because their fix is off or not written;
  - the issues each mod declares in its manifest (`known_issues`);
  - the decomp's own known differences, if any affect play (none known today).

**Questions:** none. **Agreed (the user, 13 Nov 2026).**

## Order of building

1. Capability 1. Every scene fix needs it.
2. Then 2, 7 and 8. They don't depend on the mod format.
3. Then, after the data layout review: 4, 3, 6 and 5.
