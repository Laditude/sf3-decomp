# The SF3Sync builder: a guide for players

**Status: in development, not yet released.** This guide describes the builder as it is planned and is kept up to
date as it is built. Each section says what works today and what is still planned. Last updated 2 Dec 2026: the fixes and small items merged on 1 and 2 Dec (section "Fixes, small quality-of-life items and two Framework starts"); before that, 30 Nov 2026: the Faster loads (4MB only) tweak (section "4MB only: faster loads with the RAM cartridge"); before that, 28 Nov 2026: Battle preparation, its fourth part (the storage bar, swaps in two presses, passing items between members) and your round-50 answers (Left and Right on to the next row, the member window's contents higher, its headings centred); before that, 28 Nov 2026: Battle preparation, your round-48 and 49 answers (two rows of portraits that scroll, the 2 x 8 layout, the ITEM heading from the game's text); before that, 27 Nov 2026: Battle preparation, your round-47 answers (the buttons, the game's Yes / No, the windows lower, greyed members, the story's locks; Quality of life); before that, 27 Nov 2026: Battle preparation, its third part (the member window, swapping equipment); before that, 27 Nov 2026: Battle preparation, its second part (the portraits, choosing the force); before that, 27 Nov 2026: Battle preparation, its first part; before that, 27 Nov 2026: Core > Menu's rows built in phase 2a (Instant, Mute, Text Pause, the tints, the sounds, Auto Zoom,; before that, 28 Nov 2026: Battle preparation, when it opens (only with more members than places) and blank empty places; before that, 28 Nov 2026: Battle preparation, its fourth part (the storage bar, swaps in two presses, passing items between members) and your round-50 answers (Left and Right on to the next row, the member window's contents higher, its headings centred); before that, 28 Nov 2026: Battle preparation, your round-48 and 49 answers (two rows of portraits that scroll, the 2 x 8 layout, the ITEM heading from the game's text); before that, 27 Nov 2026: Battle preparation, your round-47 answers (the buttons, the game's Yes / No, the windows lower, greyed members, the story's locks; Quality of life); before that, 27 Nov 2026: Battle preparation, its third part (the member window, swapping equipment); before that, 27 Nov 2026: Battle preparation, its second part (the portraits, choosing the force); before that, 27 Nov 2026: Battle preparation, its first part; before that, 27 Nov 2026: Core > Menu's rows built in phase 2a (Instant, Mute, Text Pause, the tints, the sounds, Auto Zoom,
user's list of 66 items added to the catalog (a Difficulty mods folder, Randomizers, Tweaks groups), and the number of
characters is no longer a setting: each character mod adds its own (up to 126).

## Terms

These words mean the same thing in the builder, the catalog, the docs and the source code (decided 13 Nov 2026).

| Term | What it is |
|---|---|
| **Template** | A preselection of mods: a starting point you pick on step 1 of the Build tab (Base, Definitive, Definitive Standalone: Scenario One ...). A template's display name, such as "Definitive Edition", can still say edition; the concept is a template. (Older names: edition, preset.) |
| **Base** | The untouched original game, rebuilt from source with nothing changed. A developer item: shown only with "Show developer items" on. (Older name: the Reference template.) |
| **Reference tables** | The comprehensive set of ids and tables every mod is keyed to (the unified tables of `UNIFICATION.md`). "Reference" is kept for this meaning only. |
| **Section** | One of the tree's top-level groups, in load order: System, Features, Gaiden, Sync, Characters, Packages, Mods, Tweaks (the templates sit above them). Each has a load-order number, shown as a small number beside it |
| **System** | (called **Core** until 10 Dec 2026) What every build has: the campaigns, the translation, unification, Synchronology and the bug fixes. On by default and **locked**: you can open it and read every item, and change an item's Options, but not switch anything off. It starts closed |
| **Features** | (new, 10 Dec 2026) **Quality of life**: on by default unless an item says otherwise, and each item can be switched off. It starts open. (The in-game Menu section was retired on 11 Dec 2026: its rows come with the Config page, see "Menu rows" below.) |
| **Extension** | A capacity extension in Core's **Extensions** section (the extended item list, the extended character list, the extended specials list, the battle numbering, the Gaiden bank). Every Extension follows the same rule (the user, 20 and 22 Nov 2026): it switches itself on, at the smallest step your chosen content needs, and says why ("on because Item Additions adds items"); you never switch one off, but an Extension with steps lets you pick a larger step in its Options, and each step shows what it costs |
| **Package** | A group of mods inside a section that belong together (Randomizers, Difficulty, Expanded Blacksmith, Item Additions, Graphics, Debug) |
| **Mod** | One change you can turn on or off: a fix, a quality-of-life change, a tweak, a campaign. |
| **Component** | A part of the project a mod is made from or relies on (an engine part, a scene file, a data file). |
| **Options** | A mod's own settings, such as a volume or a percentage. Shown as Options on the mod's page (the manifest field is still called `settings`). |
| **Switches** | The engine's compile-time on/off switches (the `OPT_` names in `decomp/include/options.h`) a mod turns on when you build it. Mod makers see them as "Build switches" (the manifest field `switches`, once `options`). Players never need them. |
| **Presets** | The files in `decomp/presets/` that list the engine switches a build turns on (`base.txt`: none; `definitive.txt`). Developer-facing. (Older name: profiles.) |

## What the builder does

Shining Force III came out in three scenarios plus a Premium Disc. SF3Sync rebuilds the game from source code: a
rewrite of the game's own program in C that behaves like the original. The builder takes **your own copies of the
discs**, combines them with that source code, and writes new disc images you can play in an emulator (and later on a
real Saturn, or as a PC version).

Nothing from Sega comes with the builder. The game's graphics, music, text and maps are read from your discs when you
build; the project only supplies its own code, tools and data.

## What you need

| You need | For |
|---|---|
| Scenario 1 (USA, MK-81383) | anything with Scenario 1's story |
| Scenario 2 (Japan, GS-9188) | anything with Scenario 2's story |
| Scenario 3 (Japan, GS-9203) | every build: the rebuilt game runs on Scenario 3's engine |
| Premium Disc (Japan, 6106979) | the Premium Disc's content |
| The SF3 Translation Project's patch folders (your own download, from the project's own download page) | the English translation's text and the engine changes it needs (the Translation entry in Core, which appears only when the folder is linked). The builder never supplies or bundles them. The builder reads the folders' data directly; the patcher program isn't needed |

Original (untranslated) Japanese discs are accepted. Without the translation patch folder linked (the Translation entry in Core) a scenario the build is in Japanese; the Build tab shows that as a plain note, not an error.

With the translation folder linked, step 1 shows **Voice language priority: Japanese / English** under that folder (Japanese is the default; it is the translation's own Option, so it is kept with your choices and in the plan). The chosen language is used and a clip missing in it falls back to the other. It replaces the two separate voice mods. The build does not use it yet (used when voice handling is built). Without the folder linked it is shown greyed, with the reason (10 Dec 2026: the choice sits top right of the "Link your discs" panel, under **Text language**).

Each disc slot takes **either the translation's English image of that disc or the original disc**. You only need the
discs for what you build. For example, a Scenario 3 build needs only Scenario 3.

When the builder runs from the project's own folder (or an export of it), an empty slot is filled with the project's
disc list for that slot (the translated images the developer's tools use). To switch that off, set the environment
variable `SF3_NO_DEV_DISCS=1` before starting the builder: only the discs you choose (or a caller passes) are then
used, and an empty slot stays empty. The same switch drops the developer's default translation Patches folder: only
the Patches folder you give is used, and none when you give none. A player's installed builder has no such list, so it
is unaffected.

For a run without the page (a script, SF3PC's installer) the environment variable `SF3_PATCH_FOLDER` names the
translation's Patches folder (or the folder above it, as the Discs tab accepts). It is used before the settings' folder,
and with `SF3_NO_DEV_DISCS=1` and no variable there is none. With an original disc in a scenario's slot and the folder
linked (by the page's setting or the variable), the build makes that disc's English files itself: the original with the
translation's own patches applied (the two items English Translation Sc1 and English Translation Sc2-PD, the folders of that disc's product code and version; nothing else of the patcher, not its artwork) into the
folder named by `SF3_VIEW_DIR` (the builder's data folder, `from_disc/views`, by default), found again on the next build. Every
edit's old bytes are checked: a Patches folder made for another disc version stops the build naming the file. Not linked, an
original Japanese disc builds in Japanese as before. `docs/TRANSLATION_CHANGES.md` section 6 has the proof.

The builder checks each disc by what it is, not by its file name: the game and scenario, the product code and
version written on the disc, and whether it's the English translation's image. Today the Discs tab only identifies
original discs; building from them comes later. The Base build reads the English translation's Scenario 3 image
(the one the project's tools use).

## Starting the builder

Run `builder.bat` (in the SF3Sync folder; it starts `sf3sync\builder.bat`). It opens the builder in your web browser
at `http://localhost:8730`. Keep its window open while you use the builder; closing it stops the builder.

**One app for the Saturn and the PC (11 Dec 2026, the owner: "one unified installer/builder, one launcher, a separate
editor suite").** When SF3PC sits beside this checkout (`..\..\SF3PC\tools\installer\pcapp`), `builder.bat` attaches
its PC side (`SF3PC_INSTALLER`, see "Attach" below), so the PC card, the Install and Profiles tabs and Launch are in
this same window. The PC setup exe starts this same server, and after an install it opens the app at Launch: the app is
also the launcher. The editors are a separate suite, not part of this app.

Server options: `--port N` (default 8730), `--no-browser`, `--open ADDRESS` (open the page at that address, e.g.
`#build/build`). Environment: `SF3PC_INSTALLER` (the folder holding pcapp), `SF3SYNC_BUILDER_DATA` (the builder's data
folder; default `Work\builder` beside a checkout, else `%APPDATA%\SF3Sync Builder`).

`--platform pc|saturn` preselects the platform for this start only: the page reads it as `start_platform` in /api/state and opens on it, whatever
the saved platform and the Saturn's saved template (a standalone) say; once the page saves a platform of its own, that one is the saved choice.
`--idle-exit MINUTES` (default off, so builder.bat behaves as before) ends the server when no page has asked for anything for that long; the page
sends a heartbeat (GET /api/ping) every 30 s, so use 2 or more (a hidden window's timers can slow to once a minute). It never ends while a build or
install job is running. To end it on purpose: `POST /api/quit` (the same token rules as every POST; answers `{ok: true}`, or `{ok: false, busy: true}`
while a job runs), or in-process `ctx.request_quit()` from pcapp (`server.request_quit(force=False)`: True when the server is ending).

The Saturn builds compile, so the plan checks the compilers first (`recipes.build_tool_dirs()`, the one place that says where they are): the SH-2
compiler always, the 68000 one when the sound driver is built. A missing one is a reason the build can't run, shown on the Build step. The PC's
launch compiles nothing, so the PC Build step shows no such reason, no output folder, and says launch.

**Hidden for the moment (the owner, 19 Dec 2026), on both platforms:** the **Characters**, **Randomizer**, **Patch an image** and **Settings** tabs and
**Test-play** (the Saturn's fifth step and the test-play buttons under the log and in the Discs tab). Their code is kept: the list is `UNFINISHED` in
`tools/builder/static/js/platform.js`, and taking a name out of it shows that section again. This guide still describes them, for then.

The builder's tabs:

| Tab | What it does today |
|---|---|
| **Build** | A wizard (see below): Link, Config, Review, Build, and on a PC card Install |
| **Randomizer** | Opens the randomizer's character importer. The form for making a randomized disc from here is planned |
| **Editors** | Not in the builder since 10 Dec 2026: the editors are their own program (scenes, audio, campaign map, maps, monsters, spell looks, weapon models). Start it as `python tools/editor/server.py --index`; it opens a page listing every editor. See `docs/EDITORS.md` |
| **Discs** | Where your four discs and the translation's patch folder are, and what each one is: the translation's image or the original disc. "Find discs" looks through a folder and tells you which images are which. Below them, **Images the builder made**, each with the test-play buttons (below) |
| **Patch an image** | Planned: change the mods on an image the builder already made. Lists the images it has made |
| **Settings** | The emulator for test-play (below) |

**The builder's wording is in one file.** Every label, button, message and help text, and the name, summary and description
of every template and mod, is in `tools/builder/text/wording.xlsx` (sheet "Wording"). Edit the Text column, save, and
refresh the builder's page: the new words show without restarting. Keep `{name}`-style marks in a text (the builder fills them
in), keep the Key column as it is, and run `python tools/builder/wording.py dump` afterwards to refresh the `wording.txt` mirror.

### The Build wizard

The Build tab is a wizard. A header shows the page's title, "Step N of M", the steps as numbered buttons you can jump between, and the language the build's text will be (**Text: English** or **Japanese**). A footer has **Previous** and **Next**. **The steps are Link > Config > Review > Build** on every card, Saturn and PC (R7, the owner, 15 Dec 2026: "we need the progression to go from Link>Config (with a button to go to Mods)>Review>Build"); a PC card has a fifth, **Install** (the owner, 19 Dec 2026: "the 'Install' tab can be a 5th stage of the Build tab stages"; a tab of its own until then, and `#install` still opens it), so a PC card counts "of 5" and a Saturn card "of 4". (The Saturn's own fifth, **Test-play**, after the build, is hidden for the moment.) **Mods is a page of the wizard, not a step**: the **Core Mods** button, the first of the Config step's buttons under the steps, opens it, and its own **Back to Config** button (in the same place) goes back. While it shows, the step buttons mark Config, the header says "Step 2 of M", and Previous / Next act as on Config (Previous to Link, Next to Review). The address names the page (`#build/link`, `#build/config`, `#build/mods`, `#build/review`, `#build/build`, `#build/play`), so a reload stays where you were; `#build/mods/<id>` opens the Mods page on that mod, and the old `#build/<id>` of a template or a mod opens the Mods page too. Every place that sent you to the Mods step (Review's changes by section, the build's pause dialog, a Config row's **Show in Mods**) opens the Mods page. The other tabs (Randomizer, Discs, Patch an image, Settings) stay in the bar above. The template choice is part of step 1 rather than a step of its own.

| Step | What it has |
|---|---|
| **1. Link** | Left: the templates as portrait cards (Base Edition, Definitive Edition (the default) and Enhanced Edition in a row; choosing one shows its four single-scenario discs beside it, see Templates; Reference (Scenario 3, formerly called Base) only with the **Developer Template** box ticked, a small box above "Text: English" at the top right of this step, the same setting as "Show developer items"), the chosen one outlined in gold, with a line saying what it needs. Since 10 Dec 2026 the cards sit in two headed sections, **Saturn** (all of them) and **PC** (Base, Definitive and Enhanced Edition); both are faded, a section lights up under the mouse and while it holds the chosen card, and the card also chooses the platform (saved as `platform`, `saturn` or `pc`; a saved choice without one is `saturn`). **Next** on a Saturn choice goes on to Config (step 2); on a PC choice with the SF3PC page modules attached (`platforms.pc.available`, see "The PC page modules") it goes to the **Install** tab while pcapp's state says `installed` is false, and to Config once it is true (IA5; the page re-reads `GET /api/pc/state` when step 1 is shown and after any `/api/pc/` answer that carries `installed`, so Next follows without a reload), and without them it fires the `sf3:pc-next` event for an outside handler, else shows a note (see "The PC page modules"). Each disc's identifier sits on its label row, beside the coloured tag. The cards carry cover art and the panels a faded painting behind them; this art is read from `<data folder>/art/` if present (the data folder is the Work folder shown under Folders; `/art/<name>` serves only images from it) and is never part of the repo or a build: without it the cards are plain and the panels have no background. Right, **Link your discs**: a path field for Scenario 1, 2, 3 and the Premium Disc (a green check when it is the right disc, a red cross when not, **Browse** beside each; the same identification as the Discs tab), the translation's patch folder (linked or not), then **Folders**: where the finished image goes, and the builder's work folder (shown, with **Show**: where it lives depends on how the builder was started). Last, **Text language**: English when the patch folder is linked or the discs are English; Japanese for original Japanese discs without it |
| **2. Config** (since 10 Dec 2026, the owner's OS3 "A)"; a step on every card since R7, 15 Dec 2026: on PC it shows the PC's own rows too, and PC also keeps it as a tab, below) | One page for the settings the image or the game can take, drawn as concept B ("Modern settings") of the 25 Nov options-menu mockup, in the game's own look when an S3 disc is linked. A top window: **Settings**, a search box and three choices, **Base**, **Definitive** and **Custom** (Custom on the far right; the highlighted box is the active one). A window of category tabs (Text & Windows, Battle, Camera & Sky, Interface, Sound, Display, Controls & Access, Preset), each with its number of rows. A window of rows under sub-headings (Messages, Windows, Channels, Map music, Speed ...): a row has its name and tags (a green **In the game's menu** when the game's own options pages hold it, orange **In development**), a dim one-line description and its control: a toggle slider On / Off (the item's switch, the same one as in Mods; for a game-menu row On means it is built into the image), a choice box or a game slider with the value. An item's Options are indented rows under it. Under the rows, **the one addition to B**: a window with the selected row's **What it does**, **During play** and **Comes from** (a link to the item in Mods). A window of key hints (Up / Down row, Left / Right change, Q / E category, / search, Y reset the row). In the header, under the steps: **Mods** (opens the Mods page, below; R7, 15 Dec 2026), **Reset this group**, **Reset all to the preset**, **Import Selection** and **Export Selection** (CF2, 12 Dec 2026). In the footer: **Show in development** and Previous / Next. See "The Config page" below |
| **The Mods page** (Mods and components; not a step since R7, 15 Dec 2026: opened from the Config step's **Core Mods** button, **Back to Config** returns) | Left, **Select a category**: All, System, Features, Gaiden, Sync, Characters, Packages, Mods, Tweaks, each with its number of mods (developer-only items are left out unless the setting is on). Centre: a search box; four **bars** for the build's memory and storage (below); then the table **Mod / Component, Selection, Status**: sections and packages open and close, each mod has a tick box. Its components (the engine switches and data files it uses) show only with "Show developer items" on (10 Dec 2026, row 8). An item still being built carries a visible **In development** label (tree and details box). A folder's Selection is how many of its mods are on (n/m); System rows show *locked* (the Extensions are hidden: see System below); a Framework item that a chosen mod needs shows *auto: on* with the reason, as an Extension does (row 6); Status is a green tick, an amber triangle for a warning or a red cross for a problem the plan found. Right, **Mod details**: name and status, whether it is on, its **Options** (editable; 10 Dec 2026: at the top of the box, before the description), description, what it changes, authors (if it has any), section and package, the scenarios it applies to and **Conflicts and dependencies**: a table of type and description (needs, can't be used with, needed by, automatic, discs, problems), each with the plain line on the row and the technical line on hover or keyboard focus. In the header, under the steps: **Back to Config**. Footer: **Deselect All** (never the locked parts of System: it does turn off the Features items), **Import Selection**, **Export Selection** (a small file with the template, mods, Options and target), **Add Custom Mod** (shows where to put your mod's folder: a guided form for making one is coming) |
| **3. Review** | The template, the changes that are on (by section), the discs, the checks with their fixes, why it can't be built yet, the limits, the hardware verdict ("Runs on a Saturn with ..." or "Emulator only, because ...") and the known issues. The detailed "what changed" report is planned (it will be written beside the image) and the step says so |
| **4. Build** | Where the image goes, the **Build** button with the reasons it can't run yet, and the build log |
| **5. Install** (PC only) | Before an install: the discs and edition it is made from, the folder, **Install**. With one: Update, Check files, shortcuts, saves brought in. Drawn by SF3PC's pcapp |
| **5. Test-play** (Saturn only, after the build; hidden for the moment) | The image you just built and the images the builder made before, each with Play, Jump to a battle or scene and Check it boots (below) |

**The bars (the Mods page)** follow every choice. *Main memory*: the memory the build uses against the spare main memory (about 20 KB). *RAM cartridge*: whether the build needs it, and how much of its 4 MB it uses on that target. *Save size*: one save against the internal memory and against the backup cartridge. *Disc image*: the image against a 74 and an 80 minute CD-R. A bar is green, **amber from 85 % of its limit** and **red over it**; hover a cell for the figures. Under them, **Built for** (no cartridge, 4 MB RAM cartridge, emulator) and **Saves to** (internal memory or backup cartridge) choose what the bars are measured against.

**Code space (the Mods page)**, under the four bars (16 Nov 2026). Each part of the game's engine (the main program 1ST, the X modules, the movie and voice libraries, and a block of the spell effects file when a choice changes it) has a fixed amount of room for its code. The project's own code leaves some of it free; fixes and mods that add code use that up. A head line says how many engine parts your choices add code to (or how many have no room), then one cell per part, like the bars above: the part (X013 Battle results), **spare used** (what your choices take of the room the project's code leaves free, "~0.3 / 2.7 KB") and the bar, green, amber from 85 % and red when it has **no room**. The four fullest parts your choices change are shown. Everything else is under **More (N)**, closed by default (20 Nov 2026, the user: "Add it to part of an expanded display, along with other items that are lower probability of being useful to a person selecting mods, but they should still flag if filled."): **Other engine parts** (the ones your choices don't change are paler) and the **Scene files** below. **Less** closes it again. Anything under More that is full is still named outside it, in a red line under the head ("Full: X1RINJIN (in More)"; a click opens More). Hover a cell for the figures: what it takes, the part's whole room for code, the largest free piece left, and which of your chosen items add code to it. An **out of date** badge means the measurements are older than the code (a developer copy of the builder); the figures may then be off, and the build still checks for itself. **Scene files** (17 Nov 2026, the user: "Sure, let's see how that looks"): a scene file (one place or event of the story) has its own room for code too. Under More, after the other engine parts, in the same cells, come the scene files your choices add code to, and only those: for most choices there are none. The Definitive preset's own fixes add code to seven (three of Scenario 1's, four of Scenario 2's); the HQ Bestiary to its 13 headquarters scene files in Scenario 3 and 13 in Scenario 2 (about 124 bytes each in Scenario 3's). Their head line says how many; More shows them all (the expanded cells scroll in their own box, so the table keeps its place). A scene file with no room is red, named in the red line outside More and in the warnings like an engine part. Screenshots: `Work/analysis/builder_scene_bars_2026-11-17/`, and with More (20 Nov 2026) `Work/analysis/builder_expanded_2026-11-20/`.

*Definitive Standalone: Scenario One and Two* lay the engine out afresh (see "How a Definitive Standalone S1 or S2 build works" under Templates), so their code space is not the packed layout's: there the X modules' cells are an estimate of that layout (the head line's tip says so), and 1ST and the spell effect blocks, which those builds still pack, are judged as above. A copy of the builder without that layout's measurement shows "checked during the build" instead of the cells. Either way the build checks each part's room for itself.

**Extensions and their steps (22 Nov 2026).** All Extensions sit in Core's Extensions section and adjust themselves to the mods you chose: nothing is on unless the content needs it. Two of them have steps:
- **Battle numbering** (`BANK_BATTLES`, `SCENARIO_BANKS.md` section 15). The four discs use 124 of the 128 battle numbers, so while the chosen content adds at most 4 battles (a mod says how many with `adds_battles`) and no Gaiden, the build keeps one numbering and the Extension is off. **Step 1** (the won-battle flags kept per scenario) switches on when any Gaiden is chosen (a Gaiden says `adds: gaidens`) or the mods add more than 4 battles; **step 2** (the rounds record per scenario too) only when a mod says `adds: rounds`. The plan names the reason ("on because step 1: Gaiden: Aspia adds a Gaiden, which needs a bank of its own") and each step shows its cost (layer memory, the save's campaign block, what a further scenario adds; step 1 is 340 bytes of layer memory smaller than the original numbering, step 2 60 bytes larger, and does not fit the Premium Disc Standalone's layer). In Options you may pick a larger step than the content needs; a smaller one is not honoured. S3's own battle-number rules (battles 90-101, above 109, 98, 108 and the won flags of battles 95 and 107) apply only in Scenario 3's bank once it is on (`SCENARIO_BANKS.md` 15.7).
- **Extended specials list** (`SPECIALS_CART`, `SPECIALS_RAM`, `SPECIALS_TABLE`, `EXTENDED_SPECIALS.md` 3.8, 3.9): the steps are labelled with their real caps: **16** (1,088 bytes) and **16, full weapon table reserved** (1,600), **63 / 75** (3,584) and **124 / 136**, **319 / 331**, **514 / 526** (the cartridge steps, 3, 7 and 11 sectors: they say "needs the 4 MB cartridge" in their name and the plan marks the build as needing it, a warning on a no-cartridge target). The first number of a pair keeps the item weapon-special table in full (256 rows, 512 bytes); the second sizes it to your items. The build picks the smallest step that holds what it has: the specials past 255 of the game's tables (Flame Prison and Demon Call in the Definitive), their weapon specials and attack animations, and the specials mods add (`adds_specials`), counted in exact bytes. A step with the full weapon table is built only when you pick it in Options (kept when it holds the content). Each step's cost line gives the work RAM, the cartridge, the save (0 bytes) and the disc file. More than 526 is a problem the plan reports. `test_specials_steps.py` shows the rule on dummy content.
- **Extended spells** (`EXTENDED_SPELLS`, `EXTENDED_SPELLS.md`; planned, 6 Dec 2026, **4MB only**; for now a mod you tick yourself, off by default, until phase 3 gives it content and it becomes an Extension that switches itself on): room for spell numbers past the original 74 (up to 127, the Premium Disc's three at 74-76), for the spells your mods add. The new spells' rows live on the 4 MB RAM cartridge, so the item needs it. Phase 3 puts the rows in: the 31 spells of your Spells sheet that are complete (ids 78-112; five ids are kept empty until their values come), with their names and a draft description; the Limits row "Extended spells (new ids)" shows how many are built of 51 and the block's size. They cannot be cast yet (their behaviour, menus and icons come with the later steps).
- **Gaiden bank** (planned: no Gaiden exists yet): one bank for all the Gaidens, on automatically only when a Gaiden is chosen, together with battle numbering step 1.
- **Save storage** (`storage-extension`, planned with the unified save; 23 Nov 2026): the unified save keeps only what play changes for each character and rebuilds the rest from the discs (names, special attacks, turns and regeneration, resistances, the elemental damage bonus, weapon types, accessory types, the other class data). A mod that changes one of these says so in its manifest (`"keeps_fields": ["resistances", ...]`) and the Extension keeps just those groups in the save, each with its bytes on the save bar ("Save storage keeps Resistances (480 bytes, for Mod X) ..."); you can also set a group to Always kept in its Options. A save that keeps a group loads only in a build that keeps it too. With every group on the Synchronology's save can pass what the file menu holds: the plan warns (`SAVE_FORMAT.md` §11.7 h). `tools/builder/test_storage_extension.py` shows the rule on dummy manifests.
A new Extension needs only its manifest in `core/extensions` (an `auto` rule: `when`, `adds`, and for steps `free`, `flags`, and a `steps` list of `{id, fits, provides}`, smallest first) and the mods' own `adds`, `adds_battles`: `tools/builder/test_extension_steps.py` shows the rule on dummy content; for specials the rule counts `adds_specials` (an `auto` rule with `"adds": "specials"`, a step's `"cartridge": true`).

**When an engine part has no room.** Core (its quality-of-life items too) and the Extensions always get their place; the builder never turns anything off for you. The plan's warning names what to turn off instead: "X013 (Battle results) has no room for all the code your choices add. Turning off one of these makes room: A, B" (any one of them is enough; the one that frees the most comes first), or "Turning off these together makes room" when no single item is enough. Only items from the optional sections (Gaiden, Sync, Characters, Packages, Mods, Tweaks) are named. Core's quality-of-life items keep their place like the bug fixes and the Extensions and are never named (the user, 16 Nov 2026: "QoL takes priority"); you can still switch them off yourself. In the Review step the warning has a **Turn off** button for the first item named, and pressing **Build** pauses on it ("Build without ..." or "Back to mods", like any warning). If Core's own changes (with the quality-of-life items you kept) alone don't fit (a problem in the project, not in your choices), the warning says so and the build goes ahead to check. The figures are an estimate; the build has the final word: if the real build finds no room in a part, it stops and names the items the same way ("... so the build stopped. Turn off one of these and build again: ... Nothing was turned off for you."). The build confirmation lists **Code space** with the verdict.

*How the estimate works (for developers).* `tools/decomp/codespace.py` builds every engine part packed (as the builder does: `hybrid.py --pack --pack-keep`) with no switch on, with each switch on alone (each value of a valued switch), and with each pair of switches that change the same function, and writes `tools/builder/data/codespace.json`, which the builder ships. (16 Dec 2026, cs10) It also builds each catalog item's switches together with those of the items it requires (followed down: `requires_groups`), in each part whose code tests one of each: code under `#if A && B` that no switch alone changes is then counted when the item is chosen. Debug Hotkeys is the case that showed it: its page and readers need the Config page and the retail debug code (`decomp/include/config_page.h` `CFG_HAS_DK`), so the estimate counted 0 bytes for it where the real fits measure 104 to 638 bytes in six parts (X018 638 on the all-in-one). Two switches are kept as a pair, three or more as a group (`groups`); `--check` calls a part out of date when its groups differ from the catalog's, and only those groups are built again. For a choice, the builder adds up each function's measured size changes, corrects them by the pairs, and runs the packed build's own placement on the result (`tools/builder/codespace.py`), so a part is judged by the same rule as the build: it has no room when a function carrying a switch's code finds no place. That takes milliseconds. Where three or more switches change one function the pairs' corrections are only added, and a function the build keeps original is compiled again in the real build (its callers change by a few bytes), so a verdict near the edge can differ from the build's; `codespace.py --verify` compares the estimate with real builds. 16 Nov 2026: nine choices (the Definitive preset, every switch, every switch but SCENARIO_BANKS, six random ones), 225 engine part builds: every verdict the same (the 13 refusals with the same functions), the free bytes exact in 222 and 4 bytes off (the estimate roomier) in 3. Run `python -I tools/decomp/codespace.py` after changing the C: it measures only the parts whose code, headers or build tools changed (`--check` lists them; about 4 minutes for everything with 12 jobs). *The relinked layout* (Definitive Standalone S1 / S2): those builds link each X module normally, every function one after the other in the module's code region, which ends early where the scenario's own code and tables follow (`banks_build.py` ROOM: X007 2,696 bytes, X013 1,920, X003 the items' text, X002 the items' rows). `tools/builder/data/codespace_relinked.json` holds per module that room and the bytes a real relink used (`python -I tools/decomp/codespace.py --relinked FOLDER SWITCH ...`, from a `banks_build.py relink` output and the switches it was built with); a choice's estimate is that plus the change of its functions' measured C bytes (the file above, SCENARIO_BANKS always on), against the room. `--relinked-check FOLDER SWITCH ...` compares it with another real relink. 16 Nov 2026, measured on the Definitive S1 set (51 switches) and checked against real relinks: SCENARIO_BANKS alone, the S2 set (52) and the older Definitive set (58), the free bytes of all 34 modules exact but one 4 bytes off; every switch on, X003 and X013 have no room in both (X013 320 bytes over in both, X003 376 really and 320 estimated) and the other modules' free bytes within 100 (the estimate roomier: many switches on one function, only the pairs corrected; SCENARIO_BANKS.md 14). A part can still fail with bytes to spare when its functions don't fit the gaps between its islands; the build then says so. *Nearly full* (x13r, 4 Dec 2026): a relinked module's bytes are summed with the relaxation (bsr for jsr) the measured layout got, but a choice that changes the module's code gets a layout of its own, and when its code doesn't fit the room unrelaxed the relink lays out sizes from a scratch link and keeps less of it (X013 with Retail debug mode, Enemy Levelling and Changing Weather: estimated 220 bytes free, 12 to 24 really, no layout). So when a choice changes a module, its code doesn't fit unrelaxed and the estimate leaves less than half the measured relaxation free (X013: 338 bytes), the plan warns "X013 (Battle results) is nearly full with your choices: the build may not find room for its code", naming what to turn off as above. It is one test on the summed estimate, so it covers any number of switches and every relinked module; it can't see a summed error bigger than that margin (three or more switches on one function, corrected by the pairs only). The measurement records each module's relaxation (`relax`, from the relink's manifest) when it is next made.

**A warning pauses the build (step 4).** There is no "ignore warnings" box. When you press **Build** and the plan has a warning, the build does not start: a dialog lists each warning with its plain line, its technical line and the mod it comes from (name, section, package). Each has **Build without <mod>**, which switches that mod off, plans again and, once no warning is left, starts the build. That is an untick like any other: it changes your saved selection, and you tick the mod again on the Mods page to bring it back. **Back to mods** leaves the dialog and opens the mod on the Mods page. A warning no mod switch can fix is shown differently: one with a fix from the plan (for example the 4 MB cartridge) has that button ("Change target"); one from a Core item (locked, so it can't be switched off) or from the target or template, with nothing to offer, is shown as information with the reason, and the build goes ahead for it. The build's own steps raise only failures, never warnings, so nothing pauses once the build has started. A warning marked `pause: false` is not paused on (R7, 15 Dec 2026): the PC's note that New game switches changed since the profile's last launch shows on the Mods page, and Launch goes ahead (in R6 the one app paused on it every time).

**The build confirmation (step 4).** After any warnings are dealt with, pressing **Build** opens a pop-up before anything runs. **What it needs** repeats the bars' figures: what the build runs on (the target), whether the 4 MB RAM cartridge is needed, the save size and where saves go (internal memory or backup cartridge), the spare RAM used and the disc space (an estimate says "about"). **Mods in use** lists the mods that are on, by section, in a box that scrolls. **Back** closes it without building; **Build** starts the build. The texts are the `ui.build.confirm.*` keys.

### Test-play

Set your emulator once in **Settings**: RetroArch with the Beetle Saturn core (the usual choice; press **Find RetroArch**
to look in its usual places, never the whole disk), Mednafen, Kronos or SSF, with the program's path (and the core's, for
RetroArch). The builder ships no emulator, BIOS or core. Command lines: `retroarch.exe -L <core> <image.cue>`, `mednafen.exe <image.cue>`
(both as the emulators document them); `kronos.exe -i <image.cue> -a` and `SSF.exe <image.cue>` are **untested** (their own
documentation lists no command line), and Settings says so.

After a build (under the log) and in the Discs tab, each image has:
- **Play**: starts your emulator with the image.
- **Jump to a battle or scene**: makes a temporary test copy with the Debug menu on, starts it, and shows a searchable
  list of scenes and battles with their names ("S1 battle 14, Barrand North Highlands") and the number to pick. The game
  can't be told which scene to start in, so you open the debug list yourself: walk on the field (or in a battle press
  Cancel for the free cursor), press Start, choose **Scn**, set the number (Left/Right by 1, L/R by 5, A to go). The
  copy is in a temporary folder, deleted when the builder closes or the next test copy is made; your image is never changed.
  Test copies are for checking and development; builds you share don't have the Debug menu unless you tick it.
  (23 Nov 2026) The test copy uses the original game's debug code, which every template but Base leaves out: for an
  image built without the Tweak **Retail debug mode** the button says so ("This image was built without the original's
  debug code ... Turn on the Tweak "Retail debug mode" and build the image again") and makes no copy.
- **Check it boots**: starts the image without a window and checks that it reaches the title screen (a few seconds).

Each image the builder writes gets a small note beside it (`<name>.sf3sync.json`) saying what went into it: the
template, target, mods and options, and the discs it came from.

## Templates

A template is a starting point, shown at the top of the tree. **The builder opens on Definitive.** Base, the original Scenario 3 rebuilt with nothing on (a plain build changes nothing), is a developer item: it shows only with "Show developer items" on. In every other template (the four single-scenario Definitive Editions, Definitive) **Core is on**: the campaigns, fixes and quality-of-life changes that suit the template, which you can't switch off (a template lists no Core item itself; it only says which it leaves out). Beyond Core, a template turns on whatever else it names, and you can switch those off. Everything except Base
is **planned** for now: you can choose it, plan with it and see its limits, but it can't be built yet.

**Building Definitive (4 Dec 2026).** Tick the **Developer Template** box (the same setting as "Show developer items"). Ten of Definitive's parts are still marked planned: the Scenario 1, 2 and Premium Disc campaigns, the title screen art, the unified save, the extended monster list, Unpromoted Classes, the extended item and specials lists, and Bestiary Trackers. Without the box the plan refuses the build for them. With it the build includes them: the plan lists them as a warning ("Developer: this build includes 10 changes still planned, not finished") and the Build button works. Every Definitive image so far was made this way (from the command line: `build.py definitive --force`). Every other choice is yours: tick or untick any mod or tweak, such as Enemy Levelling, Changing Weather and the Blacksmith. **Weapon Colours** is on by default (its data moved from X014 to X039 the same evening, so it has room).

**Presets never hide a step or force a choice (11 Dec 2026, the owner, on Base: "'Mods' shouldn't disappear if Base is chosen, the page should still be there. The point of the presets is to preselect for people and signpost them, not obligate or force them.").** Every edition keeps every step. Base starts with no mods chosen and its Mods page is there as for any edition. (The 10 Dec `skip_steps` field, read from BE1 "skips the modding stage", was removed.)

**The three editions (10 Dec 2026, the owner).** Step 1 offers **Base | Definitive | Enhanced** as three cards on the Saturn (PC too, ED1 A). Choosing one keeps its card and shows that edition's four single-scenario discs (Scenario One, Two, Three, Premium Disc) in the room of the other two cards, labelled with the edition ("Base Standalone: Scenario One"); click the chosen card again to go back to the three. The standalones are **generated** (`catalog.derive_templates`: `base-edition-s1` ... `-pd`, `enhanced-s1` ... `-pd`), each a copy of the Definitive's single-scenario template with `standalone_of` set to the edition, so the catalog check compares them as for the Definitive's own.

- **Base Edition** (`base-edition`, for purists): the four scenarios on one disc with only what the combined disc needs to run (System, Unification, Sync, Framework), the bug fixes that are about **stability** (crashes, hangs, softlocks, save corruption, data loss) and the expanded Config menu (the Options, second page and the in-game rows). **The list was decided on 11 Dec 2026** (the owner, sheets BE3 "2+3+4" and BE4 "1A, 2A"): the Synchronology is in (a campaign, not a mod); Unification's features are out except what the combined disc needs (Unified save, Jane's Premium Disc data, Premium Disc specials, Campaign select), so Leaders Speak, Premium Disc friendship rates, Soft Reset Reload and Jane's integration are out; Elbesem's Light is in, as a safety fix. Every other Core item is in the template's **`starts_off`**: it starts **off**, the page marks it **"Not in Base"**, and the player may tick any of them (presets preselect and signpost, they never hide a step or lock a choice, the owner, 11 Dec). The build record (`.sf3sync.json`, `added_beyond_template`) names the ones added. `excludes` keeps only what the combined disc cannot build (the Premium Disc's own text, and the Definitive's film exclusion). The Definitive's Core lock is unchanged. A template of its own, not a preset. The list: `Work\incoming\base_edition_2026-12-10\base_edition.xlsx` (one row per Core item, In or Out). Offered on PC as a card of its own (pcapp refuses it on a Definitive install). It has the Mods page like every edition (BE1's skip was removed on 11 Dec).
- **Enhanced Edition** (`enhanced`): a **mods preset only** (the 20 Nov rule): the Definitive plus a saved set of Mods and Config choices. `"preset_of": "definitive"` takes the Definitive's discs, scenarios, accepts, includes, excludes, targets, recipe, limits, status and save target (`catalog.derive_templates`, PRESET_TAKES); its own `defaults` are added to the Definitive's. No mods are chosen for it yet. The same in the Saturn and PC sections. `catalog.base_template(t)` and the page's `store.templateBase(id)` give the template whose build it is; rules about the edition's build (PC is available, the unified-save campaign block) test that.
- **Reference (Scenario 3)** (`base`, developer only): the template the builder used to call Base, renamed so the two do not clash; its id is unchanged.

| Template | What it is | Status |
|---|---|---|
| **Definitive Standalone**: Definitive Standalone: Scenario One, Two, Three and Premium Disc (formerly the Complete editions) | that scenario alone, as a standalone disc on the rebuilt Scenario 3 engine: **the same experience as that scenario's campaign on the Definitive disc** (the user, 16 Nov 2026), with the same fixes and quality-of-life changes on by default (you can change them), the same Extensions (Scenario One and Two: the Extended specials list, with the Definitive's numbers for Flame Prison and Demon Call, and the extended item list) and only the items that suit that scenario. The builder derives this from the Definitive (see "What a standalone has" below), so the two can't drift apart. It boots to the scenario's own title (not yet in the builds: Scenario One and Two still start from Scenario 3's title, Gabriel's room and file menu, with the opening film you chose; their own title is built for testing (`BANKS_OWN_TITLE=1`): Scenario 1's file menu after it stopped on a module loaded at the wrong address, fixed 22 Nov (proved in the emulator, not yet on a rebuilt image), and Scenario 2's dialogue windows are still drawn wrong, so the default stays: `SCENARIO_BANKS.md` 13.3), plays start to finish, ends with the COMPLETE save and the closing lines, and goes back to its own title (Definitive Standalone: Scenario Two ends there: Scenario 3 isn't on the disc). It uses Scenario 3's save layout and the 60 characters of the unified table, so it runs on a Saturn **without** the 4 MB cartridge | planned (Scenario One and Two: the builder's recipe runs from the command line for now, see "How a Definitive Standalone S1 or S2 build works" below) |
| **Definitive**: Definitive Edition | Scenarios 1, 2 and 3 and the Premium Disc on one disc, for a real Saturn too. Play goes 1 > 2 > 3 > Premium Disc (start at 1, 2 or 3), or **Synchronology** (formerly the chronological cut), which is always included (locked on). Start game on the opening menu opens the **campaign select**: Scenario 1, 2, 3, Gaiden Scenarios, Challenge Battles (the Premium Disc's battles), Options and Extras (22 Nov 2026, first version built, `OPT_CAMPAIGN_SELECT`, `docs/SCENARIO_BANKS.md` 13.13: the title loads the list from a small file of its own; the entries whose content isn't built yet, and the scenarios not on the disc, are shown in grey and say so in the info window; Scenario 3 starts S3's Gabriel's room and new game; since 23 Nov 2026 Scenario 1 and 2 start theirs on the all-in-one image, below). After the COMPLETE save at the end of Scenario 1 or 2, Gabriel asks "You must be weary... but the journey is not over. Will you continue?": Yes goes straight into the next scenario, No to the next scenario's title. At the end of Scenario 3 he asks "Will you return to the Holy Land? There is still much to see." (back to Remotest for the bonus battles). Extras (character mods, more battles, other content) are options, and the builder warns when your choices need the 4 MB cartridge or an external backup cartridge, or go past it | **can be built** (23 Nov 2026) with Scenarios 1, 2 and 3: see **How the Definitive (all-in-one) build works**; the Premium Disc's content, Challenge Battles and the Gaidens are not on it yet; the Synchronology is built in its first phase (25 Nov 2026, below) |
| **Gaidens** | four new side stories (Prelude, Aspia, Destonia, Bulzome), playable in any order. Need Scenarios 1-3; English only. In the tree: Gaidens. Chapters are chosen per Gaiden; individual battles can be left out | planned |
| **Reference** (Scenario 3; named Base until 10 Dec 2026), developer only | the original Scenario 3 rebuilt from the project's source code with every change off, which plays like the original disc. Mods can't be added to it; choose another template for those | **can be built** in the Build tab (for now from the English translation's Scenario 3 image; building from the raw original discs comes later) |

### What a standalone has

The user, 16 Nov 2026: "Use unified numbering, the idea is that the standalones are the same exact experience as that
specific campaign on the Definitive Edition Synchronology disc, and that they're all stable. We aim to get everything
compatible across all scenarios." So a Definitive Standalone is the Definitive narrowed to one scenario: its campaign
(Scenario One's standalone has the Scenario 1 campaign item), the Extensions that campaign needs (for Scenario One and
Two the Extended specials list, so Flame Prison and Demon Call keep the Definitive's numbers 256 and 257, and the
extended item list), and every fix and quality-of-life change that applies to the scenario. What applies only to another
scenario stays out (for example Scenario 3's unpromoted music fix). Nothing is listed twice by hand: the templates say
which all-in-one template they are the standalone of, and the catalog check reports any difference between a
standalone's switches and its campaign's on the Definitive. With nothing changed (16 Nov 2026): the Definitive has 58
switches; Definitive Standalone: Scenario One 52 (the 58 less Scenario 2's and 3's own fixes: Battle 27's barrels, the
Kraken's Slow, the prison glitch, Scenario 1's stats in Scenario 2, the Syntesis key, Scenario 3's unpromoted music),
Scenario Two 53 (less Scenario 1's and 3's: the Elbesem Orb, Healer XP, Julian's items, the Storich chicken, the
unpromoted music); Scenario Three 50 and the Premium Disc 43 are unchanged (their campaigns need no Extension with a
switch). Since 17 Nov 2026 the Premium Disc's standalone follows the same rule: it has its campaign item (Premium Disc
content) and the extended item list, so its items are exactly its campaign's on the Definitive (the Premium Disc's own
ids are already the unified ones, such as its Thunder Wand 0x12B).

**The Premium Disc Standalone's text** (the user, 17 Nov 2026: "player picks in builder"). Its template has one more
Core item, **Premium Disc text** (under Translation), with one Option: **English translation** (the default: it needs
the translated Premium Disc image, or the original disc with the translation's patch folder linked) or **Original
Japanese** (it needs the original Japanese Premium Disc; its text files are larger, so the disc's file table goes on
the 4 MB RAM cartridge, and the plan says the cartridge is needed and offers the cartridge target). Only this template
has the item: the Definitive Edition's text follows the translation's link as before. The template is
still planned (its build is phase 6 of `docs/PD_STANDALONE.md`), so the choice is shown and checked, not yet built.

### How a Definitive Standalone S1 or S2 build works

Definitive Standalone: Scenario One and Two have the builder's recipe (16 Nov 2026). Their templates are still marked
planned, so the Build button doesn't start them yet (what the template promises, such as booting to the scenario's own
title, isn't all done); a developer runs the same recipe from the command line:

    python -I tools/builder/build.py definitive-s1 [--disc S3=IMAGE.cue ...] [--out FOLDER] [--force]

`build.py` makes the same plan as the Build tab (your linked discs and settings, or `--disc` / `--out` for this run) and
runs the same recipe, printing the build log. `--force` builds although the plan lists problems (the planned template,
planned items); what the recipe itself needs (below) still stops it.

**What it reads.** Your Scenario 3 disc (the image is a copy of it), the scenario's own disc, and the other scenario's
disc: the shared list of the scenarios' own items (Scenario 1's twelve, Scenario 2's six) is on both images, and each
item's name and icon come from its own disc. So a Definitive S1 build needs Scenario 1, 2 and 3 linked (the plan lists
all three), and so does a Definitive S2 build. The translated image or the original disc, as you linked them: every disc
the build reads is yours, never the project's.

**What it makes from your discs (22 Nov 2026).** Until then the build took the scenario's converted content from the
developer's own `Work` folder: the scenario's port (its scenes, text, maps and models in Scenario 3's layout,
`Work/port/S1bank` or `S2bank`), the engine files and scene files of each disc (`Work/S1`, `S2`, `S3`), the analysis of
the original scene files (`Work/decomp_build/<S>/originals`) and the game's data tables (`Work/data`). Now the builder
makes all of it from the discs you linked, at the first build with them, into `<data folder>/from_disc/<key>` (the key is
the SHA-1 of each linked image's first track and what the tools are made from, so other discs or a changed tool make a
new folder; the last two are kept), and runs the build with that folder as its work folder: no tool of the build opens the
developer's `Work`. The steps, each a project tool run on your images (`tools/builder/workdisc.py`):

| Step | Tool | Makes |
|---|---|---|
| Engine and scene files | `tools/port/extract.py` for Scenarios 3, 1 and 2 | each disc's modules, scene files (X1), text banks (X5) and file list; S3's `ITEM_CG.DAT` |
| Engine address map | `tools/port/xlate.py --src <S>` | where each engine function and variable of the scenario sits in Scenario 3's engine |
| Scene layout (S1 only) | `tools/port/s1layout.py` | Scenario 1's scene files in Scenario 3's layout |
| Converted scene files | `tools/port/retarget.py --src <S>` | each scene file with its engine references pointed at Scenario 3's |
| The port | `tools/port/port_scenes.py --src <S>` | the bank's files (maps, models, text, scene files) and its tables |
| Scene originals | `scenes.originals` (`tools/decomp/scenes.py`) | the original scene files the scene builds start from |
| Data tables | `tools/data/extract.py` | every table of each linked disc and the merged tables (with the project's `data/overrides`) |

(`tools/port/port_for_banks.py` runs the first six with the arguments `tools/build_unified.py` gave the project's own
ports.) What stays the project's own, and holds no game data: the C of the engine and the scenes (`decomp/`), the tools,
the hand-made tables inside the port tools (the engine address map's manual entries, `port_scenes.py`'s per-scenario
source tables, the translation tables of `retarget.py`), `data/registry`, `data/overrides` and the Premium Disc's recipes
(`data/pd_standalone`). The first build with a pair of discs takes longer by the time of these steps (see **Time**);
later builds reuse the folder. A developer can still build on the project's `Work` folder: set `SF3_WORK_COPIES=1`.

**What it does**, in the order the log shows: a copy of the project's code for this build (so changes made meanwhile
don't mix in), the scenario layer, the engine compiled with no change (the plan the new layout follows), the engine
parts compiled with your changes, the engine laid out afresh with them (each part checked for room), Scenario 3's scene
files (the title and Gabriel's room run from them), the scenario's scene files with your changes, the scenario's bank
file with its own builds of the battle engine parts, and the image. Everything goes into the build's own work folder,
`<output folder>/build_work/<image name>/` (`copy`, `banks`, `tmp`), and the image next to your other builds, with its
build record.

**Time.** On the developer's machine (16 Nov 2026, with other builds running alongside) the first Definitive S1 build
took 43 minutes: Scenario 3's scene files about 14 of them and Scenario 1's about 18; Scenario 2's take about 10 more. What doesn't depend on your choices (the engine with no change, Scenario 3's scene files) and the
scenario's scene files with the same choices are kept in `<data folder>/banks_cache` by what they are built from, and
reused: a build with other choices takes about 25 minutes, one with the same choices about 6 (measured, 16 Nov 2026: the
engine parts with the changes and their layout, 5 minutes, then the image). The last three of each are
kept.

**The 4 MB cartridge.** The disc's file table goes in main memory after the largest text bank when there is room:
Definitive S1 and (17 Nov 2026) Definitive S2 from the English translation's images have it, so neither needs the
cartridge. Scenario 2's longest text bank (the translation's `_2T02D2`, the Juggernaut chapter's) is laid out tighter on
the disc for that (its table of letter codes ends at the last one its lines use: 1,072 bytes smaller, every line the
same), and the table then starts right after it; the build log says so ("laid out tighter ... no RAM cartridge is
needed") and makes the main program for that place. The original Japanese Scenario 3 disc's text banks are longer, so
a build on it puts the table on the 4 MB RAM cartridge: the build makes the main program for that and says so in its
log ("play it with the cartridge in"). The plan doesn't know this yet: it still says no cartridge (a known gap). The image's build record says whether
it needs the cartridge (`needs_cart`), and **Check it boots** runs with the cartridge in only then (`boot_check.py
--cart none|4mb` sets it by hand).

*Scenario Two without the cartridge* (the user, 16 Nov 2026: "the standalones should ideally be playable without a RAM
cart, so if there are stable ways to get around this then that would be ideal"): done (17 Nov 2026, option C of
`SCENARIO_BANKS.md` 14). Besides the tighter text bank, Scenario 2's files also take the places of 101 Scenario 3
sprite sheets that only Scenario 3's own scenes load, so the disc has 1,508 files and the table (room for 1,536) fits
after the bank. Checked in an emulator without the cartridge: the image reaches the title, plays from power-on through
Scenario 2's opening to its first battle and wins it, and the Juggernaut chapter's scenes show their text; Scenario
One's standalone still runs without the cartridge. The figures and the checks are in `SCENARIO_BANKS.md` 14.

**When an engine part has no room**, the build stops with the layout's own figures and the items to turn off, for
example "X013 (Battle results): its code needs 25,190 bytes where 25,072 are free. X013 (Battle results) has no room for
all the code your choices add, so the build stopped. Turn off ... and build again. Nothing was turned off for you."

### How the Definitive (all-in-one) build works

The Definitive template has the builder's recipe since 23 Nov 2026: Scenarios 1, 2 and 3 on one disc, on the rebuilt
Scenario 3 engine, without the 4 MB cartridge. The Premium Disc's content, Challenge Battles and the Gaidens are not on
it yet: the Campaign select shows them greyed out ("isn't built yet"). **The Synchronology** (25 Nov 2026) is built in its
first phase when the plan has it on, which it is in the Definitive (Core, locked): the builder passes `banks_build.py
--sync` and every stage is compiled with `-DBANK_SYNC=1`; the story then switches between the scenarios where a scene or a
battle ends (each switch like a Continue of that save), and the Campaign select's top entry starts it. Line cuts inside
scenes are phase 2 and not built. A build without it gets
`--no-sync` and no `BANK_SYNC` (a template that does not include it; `--disable chronological-cut` on the Definitive is refused, 8 Dec 2026: a locked Core item can't be switched off). From the command line:

    python -I tools/builder/build.py definitive [--disc S3=IMAGE.cue ...] [--out FOLDER] [--force]

**Checking before building (`--check`, 30 Nov 2026).** The same command with `--check` makes no image: it runs the checks a build
would stop at after minutes and prints the problems in plain words (exit code 1; none: 0). Give it the same `--disc`, `--enable`,
`--disable` and `--setting` arguments as the build:

    python -I tools/builder/build.py definitive --check [--with-port] --disc S1=... --disc S2=... --disc S3=... [--out FOLDER]

It checks: the discs and the plan (a disc missing or not recognised, a change that needs another), the free room of the drives, X003's
room for the scenarios' own items' text (from your discs: the original US Scenario 1 takes 1,600 of 1,696 bytes), and, with the
Extended specials on, the specials block made from the game's tables read from your discs and merged (the stop of an install with
the US Scenario 1: "character 4: class 0x71 carries other specials ..."). About 10 seconds on a machine that has seen the discs
before; the first time the builder identifies a disc it reads the whole image once (about 100 seconds for three). What it cannot
check without the port made from your discs (the build's first ten minutes: extracting, converting the scenes and maps, the text
banks) it lists as "not checked": the converted text banks within 64 KB, the maps and sprites loading, the directory table's room.
With a work folder from an earlier build or check for the same discs those count as passed (the port stops at the first one that
fails); `--with-port` makes the port during the check and keeps it for the build. The engine's rooms (what the chosen changes need of
each module: `build.py fitcheck`) and the image's size are not part of it. The code is `tools/builder/checkrun.py`.

**What it reads.** Your Scenario 1, 2 and 3 discs (the image is a copy of your Scenario 3 disc with the other two
scenarios' files added). The first build with your discs makes both scenarios' converted content from them into one
work folder (the same steps as a Standalone's, for Scenario 1 and for Scenario 2).

**What you get.** Power on: the films (one of the three openings, picked at random), Scenario 3's title. Start goes
to Gabriel's room (one room for every campaign, Scenario 3's picture): Scenario 1's five wake-up lines, then the menu: Begin, Load,
Erase, Copy. **Begin** first asks, when your memory holds a finished (COMPLETE) Scenario 1 or Scenario 2 game, "Would you like to
continue your previous adventure?" (18 Dec 2026): Yes lists your finished games; a finished Scenario 1 game goes on into Scenario 2,
a finished Scenario 2 game into Scenario 3, each with its heroes carried over as the scenario's own disc does, without the list. No
(or no finished game) opens the **Campaign select**: Synchronology (open when the plan has it, which it is by default), Scenario 1, 2 and 3, Gaiden Chapters,
Challenge Battles, Options and Extras (grey); a button you are still holding from Begin does not choose (the list ignores the confirm
buttons for the first second). Choose a campaign, and that campaign's own opening plays in the same room, as it would had you
chosen Begin in that scenario (its lines, the three name entries, its farewell; no campaign asks again for a finished earlier
game: that question is Begin's; a finished Scenario 3 game is not offered yet; the Synchronology uses Scenario 2's lines with your hero's name), then it fades into
that campaign: Scenario 1's in Synbios's
homeland, Scenario 2's on Medion's ship, Scenario 3's on Julian's flagship. Cancel on the list goes back to the menu. Load lists every
scenario's saves and ends with Scenario 1's two lines for every save. Quitting a scenario goes back to the title
(after that scenario's own leaving lines). Saves are each scenario's own (the unified save's SF3DEF1, 2 and 3 files). The
top window shows the chosen entry's banner, as in the mockups of 15 Nov 2026: each scenario's title screen, the Premium
Disc's title for Challenge Battles and its Mode Select picture for Extras (made from your discs when the build runs; the
Premium Disc's two only when it is linked), and the Synchronology's picture (made from the user's own art, which the
builder doesn't ship: without it the entry shows its name); Gaiden Chapters and Options show their names.

**How the disc is laid out.** Scenario 3's files stay where they are; Scenario 1's and Scenario 2's each sit in a folder
of their own on the disc (`S1`, `S2`), laid out as their Standalone discs are, so the game's file table never holds more
than one scenario's files (the table has room for 1,536; Scenario 2's folder has 1,512, Scenario 1's 1,456, Scenario 3's
1,204). When you start Scenario 1 or 2, the game reads that folder's list in about a second. Files that are the same
in two scenarios are on the disc once. The image is 638 MiB: it fits a 74-minute CD-R, just.

**Time.** About an hour the first time on the developer's machine (57 minutes, 23 Nov 2026, with both scenarios'
content already made from the discs: that adds about 6 minutes), most of it both scenarios' scene files.

Planned targets: emulators first (Beetle Saturn / Mednafen, then SSF, Kronos, Yaba Sanshiro). A real Saturn with or
without the 4 MB RAM cartridge comes next, and a native PC version is the long-term goal.

## What your build is for (the target)

In **Your build** you choose what the build is for. The limits and warnings follow it.

| Target | What it means |
|---|---|
| **No cartridge** | a Saturn without the 4 MB RAM cartridge. About 20 KB of the main memory is certainly free (an estimate) with the English translation's text; with the original Japanese text none is (measured), and one save has to fit the internal memory (29,548 bytes) |
| **4 MB RAM cartridge** | a Saturn with the cartridge in its slot. It gives lots of spare memory, but keeps no saves, so the save size limit stays |
| **Emulator** | an emulator with its cartridge option on. The limits are pushed |

**Where it saves.** Save size is a limit like memory. In **Your build**, under **Saves to**, you choose where the game
saves: the **internal memory** (one save has to fit 29,548 bytes, 510 blocks) or an **external backup cartridge** (512 KB,
an estimate). No cartridge and Emulator let you choose; the 4 MB RAM cartridge target saves to the internal memory only,
because the cartridge fills the Saturn's one slot and keeps no saves. The limits show your build's save size (the biggest
save, in a battle with 60 enemies) against the one you chose, and a **Saves to** row says whether it fits the internal
memory or needs the external cartridge. If it doesn't fit the one you chose, the builder says so and offers to switch.

The single-scenario Definitive Editions are built for No cartridge only; Definitive (all four on
one disc) lets you pick, starting on No cartridge. Figures marked "about" are estimates: the designs they come from aren't built yet. (Open, 12 Nov 2026: a
Definitive build (one scenario or all four) that keeps the original Japanese text has no room in the main memory for the list of disc
files it needs, so for now it is built for the 4 MB RAM cartridge; with the English translation's text it runs without.)

**Characters.** There is no "how many characters" setting. The cast is the original 60 plus what your chosen mods
add: each character mod adds one character (or the number it says), and the list grows to fit. **Your build** shows
what the cast costs: main memory, the size of the biggest save, whether that fits the internal memory or needs the
external backup cartridge, and whether the 4 MB RAM cartridge is needed. The engine holds up to **126** characters
(unit ids are one byte; more would need two-byte ids, a later PC change); the builder blocks a build that
goes past it. The Characters folder (Game content) holds an example mod that adds one character, so you can see the
effect. Each character has one fixed record in the save, so a save is always the same size whatever you have done; a
battle save always carries 60 enemy slots. Save sizes (a field save, then the battle save): 61 characters 10,930 and
21,490 bytes; 80 characters 14,036 and 24,596; 100 characters 17,696 and 28,256 (488 of 510 blocks: it fits the
internal memory with 1,292 bytes to spare); 126 characters 23,052 and 33,612. Up to 106 characters fit the internal
memory; **107 to 126 need the external backup cartridge**. With 100 characters about 10,240 bytes of the estimated
20,480 bytes of spare memory are used; on No cartridge the builder warns when the cast takes a quarter or more of it
and offers to switch the target to the 4 MB cartridge. The single-scenario Definitive Editions keep the original 60 and don't offer character mods.

**Special attacks past 255.** The game numbers its special attacks 0-255, and Scenario 3 and the Premium Disc use every
number, so Scenario 2's Flame Prison (Tybalt) and Scenario 1's Demon Call (the Dark Rapier) get numbers from 256 on. When
your build needs them (the Scenario 1 and 2 campaigns, or a mod that adds specials), the **Extended specials list** turns
on by itself and the image carries a small file with those specials: their power, effects and names, the names read from
your discs. The limits show **Specials past 255: W of N** with their names (Definitive: 2 of 16, Flame Prison and Demon
Call), N being the cap of the step the build is at (16, then 75, 136, 331, 526 as the content grows); a build that needs more stops with the
limit shown in red.

**Files on the disc** (the Definitive Standalone of Scenario 1 or 2). The game finds its files through a directory of
fixed size in main memory, and some choices add a file to the disc (the HQ Bestiary, the Extended specials list). The
limits show **Files on the disc: N of M** with what your choices add: Scenario 2 holds 1,536 files without the 4 MB
cartridge (1,508 with the specials list, 1,509 with the HQ Bestiary too), Scenario 1 1,621 (1,555 with both). Past it
the builder warns before you build: Scenario 2's directory would go on the cartridge and the image would need it; past
the cartridge's room too, the build stops. The build checks the real count itself.

## Will it run on a real Saturn?

There is no hardware testing behind this: the builder works it out from what your choices do to memory and storage, and
shows it in **Your build** under the limits, changing as you choose. One line says either **Runs on a Saturn with:** (no RAM
cartridge or the 4 MB one, internal or backup-cartridge saves, a 74- or 80-minute CD-R) or **Emulator only, because:** the
reasons. The **Details** fold under it gives each part:

- **Memory:** whether the build needs the 4 MB RAM cartridge. A build that changes the game and keeps the original Japanese
  text needs it.
- **Saves:** the biggest save against the internal memory, and the backup cartridge if it doesn't fit. The RAM cartridge and
  the backup cartridge need the Saturn's one cartridge slot, so a build that needs both is emulator only.
- **Disc:** the image size against a 74-minute (650 MiB) and an 80-minute (703 MiB) CD-R. Where the builder has no size of its
  own it says "about" and uses the disc budget's estimate. The all-in-one Definitive always keeps identical files once and,
  as its last step, each sprite sheet once (the party, field and leader sets and the monster figures: about 12.6 MiB less), Scenario 1's voice file cut to the nine clips it plays (4.3 MiB) and the 27 Scenario 1 and 2 sprite sets
  nothing reads (3.9 MiB); nothing on screen, in sound or in load times changes; no setting, the image's build log lists it. The
  Scenario 1 Standalone cuts the voice file too. The estimate does not count it yet. It also applies the monster and NPC art
  review (no setting): Scenario 1 and 2 monsters use Scenario 3's models, portraits and faces where you chose them, Braff, the
  Rainblood and Rogan keep their own models (about 0.5 MiB), and White Knight becomes Royal Guard (Emperor Domaric's guards)
  and White Lord (Spiriel's troops), Scenario 3's Scissor Crab boss Brute. The Scenario 1 and Scenario 2 Standalones apply
  the same review to their scenario.
- **Region:** the translation and the original Scenario 2, Scenario 3 and Premium Disc are Japanese discs.
- **What is emulator only today:** every build that uses the 4 MB cartridge, because the cartridge's set-up for real hardware
  isn't done yet, and every build for the Emulator target.

## Known issues in your build

Under **Known issues** (folded) the build lists the original game's bugs it still has, and what the mods you chose say
they bring. A bug is listed when your build holds its scenario and its fix is off or not written: kept as the original,
parked, known with no fix built yet, or fixed by an option you haven't turned on. `docs/bugs.csv` holds the list (from
`docs/BUGS_AND_FIXES.md`). The finished image's `.sf3sync.json` record keeps the same lists.

## The tree

Items are grouped into sections. Top to bottom they are also the **load order** (the small number beside each section): System, Features, Gaiden, Sync, Characters, Packages, Mods, Tweaks. The templates sit above System.

| Section | What is in it |
|---|---|
| **Templates** | the templates above (the single-scenario Definitive Editions have their own folder, "Definitive Standalone"). Base shows only with "Show developer items" on |
| **System** (1) (called Core until 10 Dec 2026) | starts **closed** and is **locked**: you can open it and read every item, and change the Options of an item that has some, but nothing in it can be switched off (except **Quality of life**, below, which is unlocked). Subsections: **Campaigns** (each linked disc appears as its campaign: Scenario 1, 2 and 3 and the Premium Disc; a disc that isn't linked on the Discs tab doesn't appear; the **Synchronology** campaign is its own entry, at the top, and only in a template with more than one campaign), **Translation** (appears only when the translation patch folder is linked: the English text and the engine changes it needs; it isn't a mod), **Unification** (10 Dec 2026, the play notes, row 1: **Title screen art**, **Campaign select** (the list Start game opens in those templates) and **Leaders Speak** (unlocked: on by default, and you can switch it off) moved here from Campaigns and Quality of life, and so did the **Silver Beak** (row 27: Scenario 1's blacksmith crafts mithril beaks, planned); Jane's Premium Disc data (1 Dec 2026: her support type, element row, combat model and sprites, which the Premium Disc Standalone takes from your Premium Disc), the Premium Disc friendship rates and specials, and a placeholder, Unification decisions, that points to `docs/UNIFICATION.md`), **Bug fixes** (engine fixes and the translation patcher's (1 Dec 2026: **PD Portraits** gives Scenario 3 the Premium Disc's final-promotion faces, Synbios, Dantares, Irene, Julian, Medion, Campbell, Edmund and Jane, with status and menu versions made from them, and **Sprite Fixes** Rogan's sprite id and Dantares' final-tier field sprite, both read from your discs when the build runs; PD Portraits needs the Premium Disc linked), and the project's own, Remove Slowdown included, which depends on measurement on a real Saturn and may become emulator-only; Healer XP is one item; **Unpromoted Classes** (unpromoted stats, art and data for characters who join already promoted) is here too, planned, and locked on like the other bug fixes), (10 Dec 2026, row 2: the Port fixes folder is gone, its one item is a bug fix; 29 Nov 2026, the user: "This is a core bugfix, just not a bugfix for the originals": mistakes of the port, not of the original games; locked on, and present in every template that has ported maps; **Map animations** puts the water, fountains and flames of Scenario 1's and 2's maps in motion again, a build step, no C; **Scenario 2 HQ bookcase** (6 Dec 2026) makes Scenario 2's HQ bookcase show Scenario 2's own records, in its own sections, with its own text and NPC portraits, all read from your Scenario 2 disc when the build runs; before, it showed item names and descriptions), **Films** (20 Nov 2026, below Bug fixes; the user: "we will need to have the FMVs as their own section underneath Bugfixes in the builder, all optional ... with the opening randomly choosing from any opening FMV that have been selected. Ending FMVs would also be optional. Only S3 ending FMV would be played during Synchronology campaign.": each disc's **opening film**, **Sega logo film** and **ending film** as an item of its own, all optional and off unless the template starts them on: a Definitive Standalone its own scenario's opening and logo (Scenario 1 also its ending films), the Scenario 3 templates Scenario 3's three; the Definitive/Synchronology template (22 Nov 2026, the user: "1-b is fine / 2 no, use 3's default") all three discs' openings (S1, S2, S3) ticked and Scenario 3's Sega logo and ending only; a film whose disc isn't linked is shown greyed out (*n/a*) and can't be ticked; the films are read from your discs when the build runs, nothing ships with the builder. The title plays one of the openings you ticked, picked at random each time, and the same for the Sega logos (played before the opening, not on the first start after power-on); with none ticked, none plays. Built on the Definitive Standalones S1 and S2; the Scenario 3 recipes place one opening and one logo (any linked disc's) and keep Scenario 3's ending film, and say so in the plan otherwise. **Scenario 1 ending films** (23 Nov 2026) puts the 32 clips Scenario 1's ending plays (END01-END33 on its disc; END23 is never played) on the Standalone S1's image, 58 MiB and 32 more entries in the disc's file directory, and its ending plays them over the credits as the original does; on in the Standalone S1, off in the Synchronology, where only Scenario 3's ending film plays) and, until 10 Dec 2026, **Quality of life** (now under Features; Unbroken Music, Resistance Icons, **Leaders Speak** (25 Nov 2026: in a conversation two heroes share, your hero's silent ". . . . . . ." lines take his words from the other scenario's version, Scenario 3's first, then 2's, then 1's; read from your discs, so the other scenario's disc must be linked, else those lines stay silent; 26 Nov 2026: where Scenario 1 asks you a Yes/No just before one of Synbios's silences, he says Scenario 2's line for the answer you gave), Enemy Status, Weapon Rank, Weapon XP, Friendship Counter, Elbesem's Light, Quiet Walcuray, Sprite Portraits, Reserves in shops and in town ...). Quality of life is **not locked**: its items are on by default (Core's default) and you can switch each one off, one by one or with Deselect All; Base keeps none. One that needs another item you haven't chosen is **off by itself** (17 Nov 2026): **Bestiary Trackers** needs the HQ Bestiary (a Tweak, off by default), so until you tick the HQ Bestiary its row says *auto: off* and why ("off: it needs HQ Bestiary, which isn't chosen"), its box can't be ticked, and nothing blocks the build; tick the HQ Bestiary and it is on again (unless you switched it off yourself). The rows are indented a little for each level of the tree |
| **Features** (2) | **Quality of life** (10 Dec 2026, rows 4 and 5; the Menu section retired 11 Dec 2026): on by default unless an item says otherwise (Battle preparation and the Turn order strip, which lead the list, **Combat fade length**, Revised Soundtrack, Sort HQ by level and the unbroken battle music are off by default, and sit at the bottom of the list; First-person view is on by default, N4, 10 Dec 2026), each item can be switched off. The Turn order strip's animation is part of the strip (row 24), no item of its own. Smart Target is on by default (row 40), now one of the Config page's own rows. The folder is **open** the first time the page shows it (RP3b, 11 Dec 2026), on both platforms, and stays as the player leaves it |
| **Gaiden** (3) | the four side stories (Prelude, Aspia, Destonia, Bulzome). Close to campaigns of their own, so they load right after Core |
| **Sync** (4) | mods only for the synchronous campaign, adding what a 1 > 2 > 3 progression can't have: **Sync battles** (optional, off by default: the battles two heroes fight at once are played from both sides), **Jane's integration** (Jane can equip Staff, Rod, Wand and Ankh at every promotion stage), and a **Characters** package, empty for now (Unpromoted Classes moved to Core, Bug fixes, 14 Nov 2026). All planned |
| **Characters** (5) | each added character is its own mod (today an example that adds one) |
| **Packages** (6) | **Randomizers** (shown in the Randomizer tab, marked [In development], from 10 Dec 2026), **Difficulty** (the harder-game mods) and **Item Additions** (the cheat-only weapons) |
| **Mods** (7) | empty for now; your own mods show here |
| **Tweaks** (8) | changes to how the game plays, all off unless you tick them. **Retail debug mode** (available, 23 Nov 2026; the user: "strip debug by default, but it would be a Tweak the user can enable if desired"): the original game has a hidden debug mode (on the original disc, B, X and Z held together on controller 2 in Gabriel's room switch it on until a reset). Every template that changes the game leaves that code out, which makes room in the engine for the fixes and quality-of-life changes; this Tweak keeps it, and since 15 Dec 2026 (the owner: "ideally can selecting it simply enable it instead of locking behind a code?") switches debug mode on from the start: it is on as soon as the game starts and again after every reset, so the B, X and Z code in Gabriel's room is no longer needed (it still works and changes nothing). What debug mode brings: Start on the field opens the debug menu in place of the options window (its Cfg is the normal options window), beeps while a battle loads, the earlier-scenario questions at a new game, and the developers' buttons (hold Z in a battle to win it, Y to lose it, Z on the field to walk through walls; the developers' load and timing numbers on the "Now Loading" screen at the start and after a reset, as a sign that debug mode is on, hidden after it; X, Y and Z together pause, and while paused L shows the numbers and R hides them again). For testers, not for playing; **Jump to a battle or scene** (Test-play) needs it. Base always has it, being the original. Then the original game's debug buttons as separate items (planned; each needs Retail debug mode's code): **Instant win** (hold Z in a battle), **Instant defeat** (hold Y), **Defeat the first target** (hold X), **Defeat the current unit** (hold Start), **Walk through walls** (hold Z on the field), **Control monsters in combat scenes** (Start on controller 2) and **Scenario 2 battle 215's cutscenes on demand** (X, Y, Z on controller 2). **Debug menu** (Tweaks > Debug, shown with Developer items; available since the R7 merge, 16 Dec 2026; needs Retail debug mode): the options get a fourth page, **Debug Hotkeys** (L from the first page, or Cfg in the debug menu and then L), with an On / Off row for each debug button: Instant Win (Z), Instant Defeat (Y), Kill Target (X), Kill Active Unit (Start), Walk Through Walls (Z on the field), Control Enemies (Start on controller 2 in a combat scene), the debug menu's button (Off: Start opens the normal options), Pause / Frame Step (X + Y + Z), Animation Cut (R held in a combat scene) and Cutscene Skip (R on, L off, in a cutscene); a **Debug Hotkeys** row on the second page turns them all off at once. Every row starts On, and each save keeps its own settings. Z, Y and X act only when held alone for about eight frames, so pressing X + Y + Z for the pause never fires one of them. **Difficulty Config** (Tweaks > Difficulty; available since 16 Dec 2026; needs the Config page): the options get a last page, **Difficulty** (after the Debug Hotkeys page when that is built), in place of the second page's Difficulty row: **AI** (Standard, Hard, Hardest and Insane as the original's difficulty, or **Custom**: Standard's enemy behaviour with the rows below applied), **All Stats** (left or right moves the next five rows 10 % down or up at once), **HP**, **MP**, **Attack**, **Defence** and **Agility** (each enemy's own value from -50 % to +100 % in steps of 10 %), **Luck** and **Move** (-5 to +5 points) and **HP Regen** and **MP Regen** (0 to +5 points back each turn). The rows change the enemies only, and only with Custom; each enemy gets them as the battle sets it up, within the game's own limits (HP 999, the other stats 250, Move 1 to 15; an enemy that can't move still can't). Each save keeps its own settings (a new game starts at 0 %, 0 and Standard); in the Synchronology one setting serves every scenario of the save. Down past the page's last row opens the sound test, as past the old Difficulty row. The project's own tweaks sit in groups: **Headquarters** (a record point, church and kiosks), **Sound** (StHA Music needs a Shining the Holy Ark (USA) disc, an optional input the disc list can't take yet; Revised Soundtrack); also Enemy Levelling, Haggle Adjustment, Restored Friendships, Unused Weapons, Consistent Equipment, Rename characters (change the names of characters other than the heroes in a table in the builder; written into the game's text when it builds, in every template), the character-control items for Kahn and Donhort, and Unhidden HP. Available since 26 Nov 2026: **Items retain value** (how much of an item's price you lose when you sell it: 25 % as the original, the default, down to 0 %, the full price back, in 5 % steps; every sale follows it: the sell menu, the old piece a shop buys back when a new one goes on, the price in the sell list; buying, the deals and the rare offers stay full price; Scenario 1's and 2's shops alike) and **Control Domaric**, **Control Domaric's Guards**, **Control Rogan**, **Control Melinda**, **Control Donhort** and **Control Kahn** (one Tweak per character, 3 Dec 2026, the user's round 84: you command those allies on their turns in the battles where they fight beside you: Scenario 2's battles 22-26 and 14-20 (Donhort), Scenario 3's battles 9-13 and Scenario 1's battle 11 (Kahn). Domaric, his Guards, Rogan and Melinda are control only: they earn no EXP, don't level up, can't trade items with your force, and nothing carries over; if Domaric or Melinda falls the battle is lost or your force withdraws, as in the original. Donhort and Kahn are characters of the game: nothing else about them changes. A mod that adds one of these characters to your force can't be used with that character's Tweak). **Haggled items become deals** is gone (26 Nov 2026): the original game already puts every rare item you refuse, or can't afford, into the shop's deals. Two packages: **Graphics** (**Widescreen**, available (26 Nov 2026, the first step, "B"): every 3D view (battle maps, combat scenes, towns, cutscenes, spell effects) sees a third more to the sides, stored squeezed for a TV or emulator set to stretch to 16:9; its setting **Menus and windows** (26 Nov 2026, "C", first part): at **Original width** (the default) the menus, windows, text and portraits stay as the original draws them, so on a 16:9 screen they look a third wider; **Narrowed** draws every window with its text, portraits, icons and the battle HUD 3/4 as wide, pulled towards the centre of the screen, so they keep their shape on a 16:9 screen (the text loses a pixel column in four, which can make thin letters and digits hard to read). Not narrowed yet: the cursors (they stay where the original puts them, beside the narrowed windows), the battle map's unit sprites, combat numbers and the backdrops; its setting **Picture width** (26 Nov 2026, "352"; the user: "Sit beside, not replace", so it sits beside the two above; its labels and help are placeholders until you word them): **320** (the default) keeps the original's picture, as above; **352 (a)** and **352 (b)** switch the Saturn to its wider 352 x 240 mode, (a) with the 3D at the original's scale, more of the scene to each side (on a 16:9 screen a little wider than it should be), (b) with the 3D in proportion on a 16:9 screen; at 352 the menus, windows and text are drawn at their original width, centred in the wider picture, so **Menus and windows** applies at 320 only. The 352 mode runs the Saturn's CPUs at 28.6 MHz instead of 26.8 (the Saturn's own clock for that mode), and its wider picture is more drawing: so some of the game's waits take a different number of frames, and the battles' random events and the enemies' choices come out differently from the original's for the same play (the rules and odds are the original's; checked 26 Nov 2026, OPEN_ISSUES O111: whether that is acceptable is still to be decided), and some screens are not yet checked at 352 (O112: the scenes' own pictures, the Premium Disc's picture viewer, the title and the Campaign select); **First-person camera**, available: in a battle X, Y and Z together switch to the view from the unit or the cursor at eye height and back, L and R turning it, the unit windows hidden, a day or night sky outdoors and a ceiling of the floor indoors) and **Debug** (developer only, shown with "Show developer items" on: the original game's debug buttons above, and the Debug menu, the options button's developers' menu with Scn, Flg, Prm, Itm, Sav, Lod, Snd, 12P and Cfg). All planned |

**The sections as the user restructured them (23 Nov 2026, the mods sheet; `DECISIONS.md` Planning, round 27).**
- **Core > Framework** (new; unlocked, off by default): what other mods are built on: New Attack Targetting (first part built, 1 Dec 2026), Rename
  characters (available, 2 Dec 2026: its way in is a window in the builder with the list of characters), Restored Friendships
  (first part built, 2 Dec 2026) and StHA Music (planned). The user: "'Framework' types should follow Extensions behaviour and automatically enable if
  required by a mod, but also be available for people who are using the editors as part of the asset library." So a Framework item
  **switches on by itself when a chosen item names it in `requires`** (Revised Soundtrack named StHA Music until 28 Nov 2026; no item does now), with the reason in the
  plan, as the Extensions do (`catalog.auto_frameworks`; the planner and the default selection); and it can also be ticked by hand,
  when nothing needs it. A template that doesn't take it blocks the build with the reason, as for an Extension.
  **Reserves always accessible** (26 Nov 2026, round 41, R12: "a Framework mod that's only switched on if any character mods have
  been added, linked to the Character extension") switches on by itself when a chosen mod adds characters (its manifest's
  `with_extension: extended-characters`: the Character extension's own rule, so both come on together; the plan says "<the mod>
  adds characters"). With it, your active force is kept to the deployment limit of the next battle the story leads to (12 when
  none is known: the early battles of each scenario take 4 to 11), the highest levels staying when it is smaller and the reserve's
  highest levels filling it when it is larger (the leader and Gracia never leave), and the HQ's Reserves screen scrolls its
  reserve a row at a time, so any number of recruits fits; the Premium Disc's Battle Mode opens with the force chosen that way.
- **Menu rows (retired as a section on 11 Dec 2026, sheet RP1b, the owner: "A), it's redundant right?")**: the rows of the in-game options menu are still
  one item each (ids and switches unchanged), but nobody picks them. The 18 rows that are the original game's options or features of the expanded config menu are
  **hidden Core** (catalog `core/config-menu`, shown as System > Config menu only in the data, never on the Mods page): each is on in every edition, and the Config page
  (`config-page`) comes on with them; the Config page still sets each row's starting value. Sky Tint and Tint Strength are on only with PD battle tints (`with_mods`, hidden,
  `default_off`). Battle Skip, Faster automatic cursor, Colour-blind colours, Quiet Walcuray, Premium Disc battle tints and Friendship Counter are features in their own right
  and moved to Quality of life; Battle Skip stays "In development" there until its checks pass. The text below (26 Nov 2026, round 33) describes the rows. The menu has three pages (R the next page, L the one before): page 1 Message
  Speed, Text Pause (27 Nov 2026), Message Shadow, Window Colour, Window Brightness, Window Transparency, Battle Guide, Battle
  Message, Battle Skip, Smart Target; page 2 Sky Tint, Tint Strength, Sound Channel, Battle Sounds, Menu Sounds, Battle Map Sounds, Battle Voices,
  Auto Zoom, Auto Camera Angle, Auto Orientate Angle, Difficulty (shown once a finished save is in memory, as in the
  original); page 3 Faster automatic cursor, Enemy movement speed, Colour-blind colours, Quiet Walcuray, Premium Disc battle
  tints (off by default, as before) and Friendship Counter, which moved here from Quality of life and Tweaks. A row whose
  item is off is not on the menu. Built since 27 Nov 2026 and on by default (round 39: "keep new rows off by default until
  built"): Message Speed's **Instant** (each window's text at once) and Sound Channel's **Mute** (all game sound off; the
  films and the sound test still heard), both part of their rows' items (round 39: "options on the same slider/row");
  **Text Pause** (Off, Story or On, default On: the pauses the writers put in a line, Story only in cutscenes); **Sky Tint**
  (0 each battle's own tint, 1-10 one of the Premium Disc's ten on every combat scene) and **Tint Strength** (0-15, 10 as on
  the disc), both needing the battle tint list (Framework); **Battle Sounds**, **Menu Sounds** and **Battle Map Sounds**
  (Off: no effects in the combat scenes; no cursor, choose, refuse and window sounds; no effects on the battle map outside
  menus and combat scenes, and no jingles); **Auto Zoom** (the battle map's zoom as a battle opens: Close, Normal, Far;
  default Normal) and **Auto Orientate Angle** (On: after a combat scene, a town's loading and a cutscene's end the view turns
  to its start angle, as Y does; Off, the default: it keeps your angle; the Battle camera memory item of Quality of life is
  now this row's Off). Battle Skip and Smart Target are still **planned** (off by default). The menu's words are in
  `wording.xlsx` (`game.options.*`).
- **Core > Quality of life** also holds HQ Bestiary and Revised Soundtrack (both **off by default**: an item's `default_off`; Revised Soundtrack is available since 28 Nov 2026: `data/music/battle_music.csv`'s `revised` songs put in each scenario's scene and front tables, scene.h `RS_PLAY` at the scene files' own requests, needs no other game's music),
  Unbroken Music (renamed from Looping Music; available since 26 Nov 2026, below) with its component **Continues through battle** and the setting
  **Continues in towns (HQ/Blacksmith/Pub/Church)** (its Volume adjustment row was Quiet Walcuray's: round 39, below), and Scenario 1 HQ
  bookcase added (planned). **Bestiary Trackers** is a component of the HQ Bestiary (`component_of`; the CSV lists it beneath). Since 16 Dec 2026
  (the owner's BT1: "Make trackers PC exclusive for now, so where ever works.") it is offered on the PC's cards only (the item's `pc_only`): a
  Saturn card lists it as unavailable, with the reason `item.bestiary-trackers.pc_only_why` (the save with it is larger than the file menu can
  hold, and X039 has no room for its save code); on the PC it is off until ticked. The PC's game save has no Trackers' block (save_unified.h
  under PLATFORM_PC, PC Native's option B: the counters go in the `.sf3sav` container's wide key), so a PC plan counts the save without it.
- **Tweaks** now hold **Ease of Use** (the character controls, Double-press to select, Haggle Adjustment, Items retain value,
  Faster loads with the RAM cartridge, Retail debug mode, Show high HP, XP Cap Removed (planned); Haggled items become deals removed
  26 Nov 2026: the game does it already; Blacksmith Selection removed 10 Dec 2026 (sheet BS22 asks whether it comes back); Turn
  order strip is in Features > Quality of life), **Immersion** (Consistent Equipment, Enemy Levelling,
  Snow freeze), **Difficulty** (Chapter death, Difficulty config, Enemy friendship, Hidden HP / MP / stats, Permadeath, Single weapon,
  Starting weapon, Turn-based combat), **Graphics** (with Changing weather) and Debug.
- **Packages** hold Randomizers, Enemy Upgrades (Enemy criticals, specials, variants), Expanded Blacksmith, Headquarters (the HQ
  accessory, church, item shop, record and weapon shop) and Item Additions (**Unused Weapons**, renamed from Missing Weapons,
  with the cheat-only weapons rolled into it: the separate item is gone).
- **Films:** only Scenario 3's Sega logo film remains (the Scenario 1 and 2 logo films and their standalone defaults are removed).
- **Extended character list** has steps (up to 80, 100, 120 characters, and the engine's 126) like the other stepped Extensions.
- **Retail debug mode** now reads the B + X + Z code on controller 1 as well as 2 (`DEBUG_PAD1`). Since 15 Dec 2026 the same switch turns
  debug mode on from the start (1ST's start-up sets it, and again after a reset), so the code is no longer needed. R7 (16 Dec 2026, the
  owner, sheet DBG1) put the load and timing numbers on screen from the start as well, as after the code (X001's start-up made the code's
  display call). Since the same evening (the owner, chat: "only show the debug numbers during the 'Now Loading' screen at the start, as
  confirmation debug mode is enabled") they show on the "Now Loading" screen at the start and after a reset, and are hidden from X001's
  start-up on (its original call), about a second before that screen ends; the pause's L and R still show and hide them.
- **Weapon XP** and **Sprite Portraits** are available (26 Nov 2026, round 37; Quality of life, on by default). Weapon XP: the
  status pages' ITEM page shows the equipped weapon type's skill as points/level under LV ("267/3"), as the 12 Nov mock-up.
  Sprite Portraits: a unit with no portrait shows its map sprite (its still pose facing right, enlarged, on the window's
  background) wherever the game draws a unit's portrait: the battle summary of a monster or boss, the member list and status
  pages, and the message window when a monster, boss or guest speaks (townspeople keep none). On the pages the sprite is
  enlarged 1.5 times in the 64 x 64 portrait; in a conversation it is drawn at its own size in a smaller window (48 x 48 inside, 63 x 63 with its
  frame, same top-left), and shrunk to fit if it is larger than that. Made in the game from the
  sprites it already loads: nothing is read from your discs for it and nothing is added to the image. Open: OPEN_ISSUES O92
  (a weapon with a two-number range meets the points) and O93 (the look, for review).
  (22 Dec 2026, the owner's EF1 "A") Sprite Portraits turns the bug fix **Sprite Resize Fix** on with it: without the fix a
  sprite that changes size (Edmund's fall at the Suspension Bridge, Scenario 1's battle 15) draws a portrait's pixels as garbage.
  In the Base edition, where the fix starts off, ticking Sprite Portraits ticks the fix and fixes it on; its row says
  *Automatic: on because Sprite Portraits needs it*. With Sprite Portraits off the fix is an ordinary choice again.
- **Unbroken Music** is available (26 Nov 2026, rounds 37-38; Quality of life, **on by default**): after a combat scene the
  battle map's music carries on from where it stopped, fading back in, instead of starting again from the top. During the
  combat scene the map music waits, paused, while the scene plays its own music as before. Its component **Continues through
  battle** (**off by default**; it needs Unbroken Music) goes further: the combat scene plays no music of its own, and the map
  music keeps playing through it at its normal volume, under the scene's sounds and voices (a level-up fanfare still pauses it
  while the fanfare plays, as fanfares do everywhere in the game). **Continues in towns** is planned: its setting changes
  nothing yet. (26 Nov 2026, round 39: the Volume adjustment row of the mods sheet was Quiet Walcuray's, so Unbroken Music
  no longer has a Volume setting.)
- **Quiet Walcuray**'s volume (26 Nov 2026, round 39) is **0 %, 25 %, 50 %, 75 % or 100 %**, **50 % by default** (until
  then mute or 10 % to 100 % in steps of 10, 30 % by default): the builder's Volume option and the Walcuray Volume row on
  page 3 of the in-game options offer the same five values; 0 % silences his hum. Combat songs the
  game has to read from the disc (a monster's theme from a group that isn't loaded) still read it as the original does, and
  the map's music is read back after the scene before it carries on, so the load times are the original's.
- **Battle preparation** (27-28 Nov 2026, four of five parts; Quality of life, **off by default**): before a battle, as it
  loads, when more of your members could fight than the battle has places for (the force and its reserve, members with HP,
  not the ones the story sends elsewhere; usually all 12 places full and at least one member waiting), a screen opens over a view from the Lookover tower (Scenario 1 the walled valley, Scenario 2 the coastal mountains,
  Scenario 3 the snowy peaks, widened to the screen with the edges stretched). The views are read from your Scenario 1 disc
  when the image is built; without it the screen is black (film clips are planned for that case). Over it the force's
  portraits, two rows of 8 at the top of the screen (Up and Down scroll a row at a time when there are more; Left and Right go on
  to the row before or after at a row's ends): the members the battle would take
  in colour, the others faded, members without HP greyed (they can't be chosen). Where the story decides who fights a
  battle or stays out of it (Scenario 1's battles 25 and 28; Scenario 2's 47, 51, 54-58, 63 and 68), those members are
  fixed, and Scenario 2's Saraband Prison has no screen. With **Which battles: Always** (12 Dec 2026) it opens before every battle: also the final ones, every floor of the Ruins, Saraband Prison (its members fixed) and when everyone has a place. C chooses a member or takes one out, B takes one out; the leader and Gracia stay in (with
  Reserves always accessible, every hero). The battle's own limit applies: one more, or Start, asks "Are you ready for
  battle?" ("You still have room in your force." added when you could take more) with the game's own Yes and No icons (from
  your Scenario 3 disc); the buttons are always C, B, A and Start, whatever the game's button settings; Yes starts the battle with your choice,
  each member on the starting cells in the order chosen. Left as it opened, the battle starts exactly as without the screen, and with no more members than places there
  is no screen and nothing extra is read (battles where the story fixes members read it and leave at once). Hold Start as the screen goes dark to skip it. Under the portraits, the member the cursor is on: name, class, level, HP,
  MP, MOV, EXP, ATK, DEF, AGL and LCK (without the maximum HP and MP), the spells, the equipment and the four items they
  carry. Under that, the headquarters storage: ten kinds of item at a time (equipment first, as the HQ lists them), each with
  how many you hold under it in small digits (nothing shown for one). Empty portrait places, empty spell, equipment and item places and the storage's empty places are blank. A opens a small cursor over the equipment and the
  items; Down from the items goes to the storage and Up comes back; L and R, or Left and Right past its ends, turn the
  storage's pages. Items move in two presses: A or C picks one (a box goes round it, or it blinks when the screen has no box
  free), then A or C on a second place swaps the two. Picking from the storage puts the cursor on the first item slot. The
  game's own rules apply: a worn slot only takes equipment the member can wear there, cursed or unremovable equipment stays
  on (a broken item can be worn, as in the field), and the storage keeps no key items, no broken items and no more than it
  holds of a kind; a worn item may also go to an empty item slot, or to the empty place after the storage's last item. To
  give an item to another member, pick it and press Up past the top row: the portrait cursor moves, the window shows each
  member, the giver's portrait stays marked, and A or C drops the item in that member's items (when they carry four, their
  items open to pick one to swap, as in the field); then you are back in the giver's items. While the cursor is on an item
  that would be put on, the stats it would change flicker between the value now (white) and the value with it on (light
  green higher, light yellow lower). B goes back a step (to the giver, then the pick dropped, then the cursor away). Item
  moves are kept even when the force is left as it was. In the Premium Disc the screen shows its picture only for now.

Each mod has a small badge: **SF3Sync** (the project's own), **Premium Disc** (a fix Sega made there, brought to the
whole game) or **Translation patcher** (an item of the SF3 Translation Project's patcher). Mods you add yourself
show **Yours**.

Planned items stay visible (the **Show planned** switch hides them); a purple dot marks them. Five patcher items
(critical hits and counters, party members and enemy weaknesses, Ratchet's healing EXP, Illusion in Scenario 2,
weapons' bonus effects) are marked **Built in**: the rebuilt engine already does what they do, so they are locked
on and greyed, with nothing to apply. A template leaves out mods that don't suit it (a single-scenario Definitive Edition shows only what fits
its scenario); a note under the tree says how many and lets you show them.

## Mods

Each change from the original game is a **mod** you can turn on or off on the Build tab (the Config step, or the Mods page it opens). Your choices are kept for
each template. Mods with no effect on your chosen build say so.

Mods available in the source code today (under Bug fixes; on by default in every template except Base, wherever they apply to the template's scenarios):

| Mod | What it changes |
|---|---|
| Fix EXP tiers | EXP from damage counts first-promotion classes as first promotions (the original used Scenarios 1-2's level boundary, so some got a second promotion's bonus) |
| Fix boss rules | the bosses' special combat rules apply only to enemies, not to party members whose class shares a boss's number (David's Commando, Unoma's Hermit) |
| No black screen in combat (stuck disc loads) | a combat scene whose disc reads got stuck behind other files' read-ahead goes on after about half a second instead of staying black for good (Scenario 1's battles showed it; on by default in every template) |
| Blaze thaws frozen feet | a Blaze hit clears the target's frozen feet and shows the thaw message, as Scenarios 1 and 2 did and Scenario 3's engine (which the Definitive S1, S2 and Premium Disc builds also use) dropped |
| Kraken Slow | the Kraken's parts that ignored Slow and Support (0 %) take them at 20 %: Scenario 2's Dark Kraken and Kraken Arm, the Premium Disc's Dark Kraken and Kraken Leg, and Scenario 3's two unused copies; no other monster changes (on by default in every template) |
| Status casters (5 Dec 2026; Core, locked on in the Definitive templates that include Scenario 3) | Scenario 3's monsters that were given a status-spell action now cast it, with Scenario 1's rule (the strongest level their MP pays for, on the first of your units in reach that isn't already affected and that the spell can land on: a unit with Luck 9 is skipped for Sleep, Charm and level 2 Confuse, and Illusion counts as Confuse for level 1; only the unit aimed at is checked, 6 Dec 2026): the Chimeras (Sleep), Zai Ninjas, Rainblood Bishops and High Shinobi (Confuse) in battles 13, 16, 17, 19, 20, 24 and 33. The original never cast them: Scenarios 2 and 3 left that rule to each battle's files and no battle supplied it. The Premium Disc's battles that have their own rule keep it. The monsters that know a status spell but were given no status action are the next row |
| Status casters, all monsters (5 Dec 2026; Core, locked on in the Definitive templates; needs Status casters) | The monsters that know Slow, Dispel, Confuse, Sleep or Charm but were given no action that casts it now do: the Masked Mages (Confuse), Master and Skull Mages (Sleep), Produn (Slow), Scenario 1's Aspinia Mage (Confuse) and the Premium Disc's Darksol (Confuse), in all four games. Each tries the Status casters rule (the strongest level their MP pays for, on the first of your units in reach that isn't already affected) whenever its last damage-spell action comes up, and casts its damage spell as before when no unit is in reach. The owner's choice: they have the spell for a reason; the battles' balance changes |
| Premium Disc: Flyers and status effects | the Premium Disc's fix: both kinds of flying unit are immune to the effect Blizzard can cause (the original spared only one kind) |
| Premium Disc: Spell 68's immunity check | the Premium Disc's fix: that spell's effect goes through the same immunity check as the others |
| Premium Disc: Confuse levels | the Premium Disc's fix: levels 3 and 4 of the Confuse family work as level 2, not level 1 |
| Sound driver: note slots | a new note takes the free sound slot released longest ago, not the lowest-numbered one, so the note that just ended keeps its fading tail: the clicks in the Gabriel's room and Synchronology songs and most busy songs (Core, like the sound driver's other fixes) |

The engine's staff-sparks change (the Elbesem Staff showing a staff's hit sparks) is not offered: the user left it out
(14 Nov 2026; the original's sparks may be intended), and the developers' Definitive preset dropped it too (16 Nov 2026).

Everything else in the tree is planned: the campaigns and other game content, character mods, Sync battles,
widescreen, the campaign select, the Gaidens, the character randomizer, and the patcher items you
asked for (each with what it changes). Also planned: the rest of the
bug fixes (`BUGS_AND_FIXES.md`) and the Premium Disc's other engine improvements.

### Rename characters (the Characters tab, 10 Dec 2026; a Framework item until then)

Open the **Characters** tab (10 Dec 2026, the play notes, row 6: "Rename Characters isn't an actual mod, it should be an optional tab"); there is nothing to switch on, the build takes the names as soon as one is set. The tab lists the playable
characters of the scenarios your build holds (each scenario's force: Scenario 1, 2, 3 and the Premium Disc, as the build includes
them; the tags on a row say which), each with its current name and a field for a new one. Names and limits are read from your
linked Scenario 3 image, so a translated disc shows the English names and an original one the half-width katakana.

The window shows what fits **before** you type, and counts live while you do:

- **Saved record and dialogue**: at most 14 characters (the character's record, which the save keeps, holds 14);
- **Menus, status pages and shops**: no wider than the widest of the game's own 60 names in your disc's font (62 pixels on the
  translation: Murasame, Thousand, Hayward), so a narrow name can have more letters and a wide one fewer;
- **The name entry**: a new game offers Synbios, Medion and Julian in its name entry, starting from the name you give here (typing
  a new one there takes 6 characters);
- **Characters**: the keyboard's letters, digits and punctuation, and the half-width katakana (a list under the limits shows what
  the font has). Any other code the font has can be written as two hex digits in braces.

A name that breaks a limit is refused with the reason beside the field and is not kept. A field left empty, or a name equal to the
current one, changes nothing: with every name as it is the disc is the same as without the item. The names are saved with your choice
(they stay when you reload the page), are listed in the build record (`.sf3sync.json`, the item's settings) and give the same disc
on a rebuild. From the command line: `build.py definitive --enable rename-characters --setting 'rename-characters.names={"0":"Nick"}'`
(the character numbers are the window's "No." column).

What changes in the game: the builder writes each name into the room text of Scenario 3 (Gabriel's room, X5DREAM), which a new game
copies into the characters' records; the menus, status pages, shops, battle messages and dialogue print the record, so every place
shows the new name. A save you already made keeps the names it was saved with. A few lines of dialogue spell a name out in words
instead of using the name code ("the Julian army", "the Thousand Year War"); those are not changed.

## Making your own mods

A mod can bring its own **Options** (settings such as a volume) and **data files** (text, names, tables, portraits, art, sprites, models,
songs, sounds, maps), each saying what it replaces or adds. It can't bring code. Put it in a folder under `mods/` in
the builder's data folder, with a `mod.json`; it shows in the tree with a "Yours" badge. The format, the check and an
example are in `BUILDER_MODS.md`.

Mod makers: each mod is a small file the builder reads. A mod's build switch names are in the collapsed "For mod
makers" section of its page.

## Ideas and requests for the builder

Features asked for, kept here until they're planned or built:

- **Naming the force in the builder or installer** (30 Nov 2026, round 61, RM1): "The 'name everyone' should have been dropped as it's now both no longer needed due to the Save changes, and also should be a builder/installer element itself". The game's own "name everyone?" prompt is gone from the one Gabriel's room; the names of the force members would be set when the image is built (or by the PC installer). Built for the builder (checked 8 Dec 2026): the **Rename characters** item above (1 Dec) sets the names of the force when the image is built, and the name entry starts from them; the PC installer's own naming step is not built.

- **Time-of-day tints** (26 Nov 2026, in chat, not now): "time tints, so normal/night/dusk/dawk, as there's a dusk tint on
  S2B7 outside Anafect and night scenes, but I don't know how this is actually done. I don't want to waste resources on
  it at the moment, battle tint is fine." A setting for the scenes' own time-of-day tints, separate from the options
  page's Sky Tint (which stays the combat scene's battle tint). How the scenes tint is not yet studied.

- **The first milestone, Definitive Edition** (11 Nov 2026): one disc with the Scenario 1, 2 and 3 campaigns, the
  Premium Disc's content, Synchronology (the heroes' stories in the order they happen), and whichever other
  patches and mods the builder offers. The item list is extended so every item of the four discs fits. *Pass 2: the
  templates are in the Build tab, marked planned; the base keeps 60 characters, and character mods add more (see
  Characters above).*
- **A mod-manager layout:** templates and other mods in a folder tree on the left; the selected one's details and
  per-mod Options on the right; tabs for the randomizer and the editors. *Built (Build, Randomizer, Editors, Discs,
  Patch an image); pass 2 put the editors inside the builder.*
- **A patcher too:** the builder also applies mods to images it has already built. *The tab describes it and lists
  the builder's images.*
- **One executable** to share, if possible, with the editors included. *Later: the builder is written so it can run
  in its own window and be packed as one program.*
- **The original discs as inputs** (11 Nov 2026): with the English font and text from the translation's data. *Pass 2:
  the Discs tab identifies original discs; building from them comes later.*
- Design in a few passes with the user (5-6 expected). *Pass 1 and pass 2 done 11 Nov 2026.*
- **Pass 3** (the user, 11 Nov 2026), *done in the catalog and the Build tab (all still planned items)*:
  - Synchronology is always included in Definitive (locked on). It takes little disc space,
    and the game's new main menu offers starting from Scenario 1, 2 or 3, or Synchronology. Sync battles
    stays optional.
  - A **Tweaks** folder for gameplay-altering content. The original debug mode's button-triggered functions are
    separate tweaks, the centaur item moved there, and the **Debug menu** is a separate mod (Developer).
  - **Save size is treated like RAM:** the builder shows the save file size the build's choices produce, and
    whether it fits the Saturn's internal memory or needs an external backup cartridge, on every target. On
    hardware both are real limits. The save target (internal memory or external cartridge) is your choice.
  - Scenario 1 weapons in Scenario 2 moved to Quality of life. (Extra characters up to 126 on PC and 100 in
    Definitive was replaced the same day: see Characters.)
  - More on the builder's UI and the Gaidens to come from the user.
- **The item list and the capacity decision** (the user, 11 Nov 2026), *done in the catalog (all planned)*: the user's list of
  66 items (bug fixes, quality of life, tweaks, randomizers, a new Difficulty mods folder) is in the catalog; items
  that matched an existing one (mostly the patcher's) took the user's name and description and kept the patcher link.
  No fixed character counts: each character mod adds one character (or the number it declares), capacity is 60 plus
  those, and the builder shows the memory, save size and save target they need; the engine's 126 is shown as a fact.
- **Mods for later** (the user, 13 Nov 2026), not planned yet:
  - **Captives:** Scenario 2's Saraband Prison mechanic (prisoners stripped of their gear, freed with a key, gear
    handed back) as its own mod for custom battles.
  - **A recruit who brings a kit:** a character whose join scene gives them their own gear. Joins otherwise keep
    using the character table, with a join hook for the mods that need one.
  - **An expanded bookcase** with new sections to sort the characters into (Universal Bookcase keeps today's
    sections). Built 6 Dec 2026 from your bookcase.xlsx: **Expanded Bookcase** (section above).
  - **Missing Weapons** as a Tweak, then a full mod for the new Shining the Holy Ark items and other new items.
- **Data layout review** (the user, 13 Nov 2026): once the bug fixes and quality-of-life questions are settled, go
  over where the data lives with the user: raw tables, the shipped unified tables, per-mod overrides, and the folders
  that overlap or are no longer used.

- **Share code** (15 Nov 2026): a short text code for a build's choices (template, items, options) to paste into a
  forum post or chat; the builder turns it back into the same selection. Holds no disc data.
- **Output formats** (15 Nov 2026): BIN/CUE (as now), ISO and CHD. For optical drive emulators, short file and
  folder names (the user: SF3Definitive, SF3Definitive1, SF3Definitive2, SF3Definitive3, SF3DefinitivePD;
  lower case if needed). Not built yet: the builder writes the long names ("SF3Sync Definitive Standalone (Scenario 1)").
- **New Game+** (15 Nov 2026, the user: can be added later): start a campaign again from a COMPLETE save, keeping
  levels and items.
- **Logs** (15 Nov 2026): each build's log is kept; no separate build history.

## Weapon models (in use for testing)

The **Weapon models** editor gives a character a weapon its own models don't have. Pick the character and its
stage: every weapon is a row. Its own weapons are already ticked. For any other, choose a character who uses that
weapon (a rig): the new model is your character's own body moving with that character's animations, and it takes
that character's three specials for the weapon, which the row lists. The closest-built characters are offered
first, and the ones checked by hand are marked. **Preview** shows the new model beside the rig and your character,
with its size against the game's limits; **Build the pack** saves the character with up to four weapons (the most
a character can hold); **Test in Beetle** films the new weapon's attack in a real battle.

Limits shown on the page: four weapons a character; a model at most 512 polygons (more crashes the battle when the
character is attacked) and about 112 KB of textures. Humans go on humans and centaurs on centaurs; flying, round
and robot characters aren't offered yet.

## Weapon Colours (4 Dec 2026; Core > Quality of life, on in the Definitive preset)

In combat scenes each weapon is drawn in the colours of the item its unit holds, as the item's icon shows them (the metal, the handle, the guard and, where the
item has them, the tip, the jewel and the pommel): two swords on the same character look different. Colours only; no weapon changes shape. The flat
(untextured) polygons of every weapon take the item's colours, and, since the second step (4 Dec), so do the weapon's own textures: the game tints
each of those textures by its part's role (blade, handle, guard, tip, jewel, pommel), keeping its brightness, in memory as the model loads (a few hundred to a few
thousand texels, a few milliseconds; Turk's anchor, which is part of his body, about 46 ms) before the picture is drawn: the textured heads and blades of axes, tomahawks, maces, blades,
wands, shells and the rest now take them too. What stays as it is: a texture the character's body draws too (copying it would
cost disc reads), a rod's or glove's jewel and plate, gems and bands, and weapons and items the model table does not know (a new character's pack). Works in
the Scenario 1 and 2 Standalones and the all-in-one too (their own items, such as the Gladius, have colours); it needs no other item. The colours of each
model are worked out from your Scenario 3 and Premium Disc discs while the image is built; nothing is read from the disc during play. Needs the Scenario 3
disc linked.

## Blacksmith (4 Dec 2026; Mods, off in every template: tick it)

Speaking to Scenario 3's blacksmiths opens a menu of four choices with the shop's icons: **Craft** (the Give icon, up) is the blacksmith as he is: hand over a
crafting material, pick the character, he makes a weapon; **Reforge** (Take, left) is the same with a crafted weapon in place of the material, and that weapon
stands for the material it was made from (price: the usual crafting price for the type of weapon the character wears, plus a quarter of the material's
purchase price); **Request** (Special Deal, down): pick a character and the blacksmith lists every craftable item that character can equip, each at the item's price
plus half the material's, bought at once with no material used; **Temper** (Repair, right; for now the owner's shortcut): a weapon the shops sell is
tempered for three quarters of its purchase price and is one weapon rank higher (C to B, B to A, A to S). Its icon has a gold sparkle at the top
left wherever it is shown (the status screens, the item and equip menus in and out of battle, the shops, the churches, headquarters, the
blacksmith, battle preparation) and its name keeps the usual colour (the owner's round 93); the worn items' "E" mark is
gone with the mod from the status screens and from the shops', churches' and headquarters' item lists and from the blacksmith's own lists (round 95 BS18, round 96 BS19). Rank S, which no weapon had, adds 6, 12 or 21 attack at weapon levels 1, 2 and 3 (it was 8, 15, 30). A tempered
weapon sells for 1.5 times the standard sale price (the Items retain value share included). Given to another member it keeps its temper. At headquarters the storage asks "It will lose some edge in storage, is that okay?":
yes stores it as an ordinary weapon, no keeps it. A quick version with no balancing yet. A finished order waiting from before is handed over first, then the menu. **Gamble** (Scenario 3's blacksmiths; the owner's spec): speak to the blacksmith from behind his counter, where the room lets you stand, and after
his greeting he offers a random mithril item for 9,500 gold ("Hey, I found this rough piece of ore ..."); from the front the same offer follows the menu at the Haggle's rate
(2 in 16, or the Haggle Adjustment's); once for each visit to the room (say no and you must leave and come back). Up to chapter 5 it is a Large or a Small Mithril item, from chapter 6
an Orichalcum or a Dark Matter item; every craftable item of that block is equally likely. The Request lists Orichalcum weapons only from Scenario 3's chapter 5 on. X1FUTTIN's blacksmith and the debug store scene have the front only. Not built yet: the
upgraded weapons list (the full Temper), and the blacksmiths of Scenarios 1 and 2 (they keep their own, old forge; the Premium Disc has no towns, so none). The labels
and the Gamble's two lines are lines the build puts into the text banks.

## Spell pack: the game's own spells (6 Dec 2026; Mods, planned, 4MB only)

The first part of the spell pack: your Spells sheet's values for spells the game already has. Confuse gets a level 3; Soul Steal,
Chaos Gate, Inferno, Thunder Breath and Acid Breath get levels 3 and 4; Fire Breath and Blizzard Breath get a level 4. A new level
shows the animation of the spell's level 2 (the two breaths' level 4 already has a look of its own). Drain gets levels 3 and 4 (your
answer to SPL8): level 3 takes HP as level 1 does, level 4 takes MP as level 2 does, each with that level's look. Soul Steal level 1 reaches only
the next square and does 8 damage, level 2 hits one target for 10; Aura level 4 costs 25 MP. Berserk and Attack become Fire, Resist
Earth, Sleep Ice, Dispel Light and Support Lightning: these spells work by luck, so the element changes nothing in play today. The
monsters cast the same spells, so the Skull Mage, the Necromancer and Marky cast the new Soul Steal levels 1 and 2. Nobody learns the
new levels 3 and 4 yet: a later part of the spell pack gives them out. Not in it yet: the starred rows of the sheet (question SPL1)
and the Poison element changes (the Poison element item). 4MB only: the builder warns when the
cartridge isn't chosen, like the other cartridge items. The values live in data/spells/spell_pack_changes.csv (only the ones that
differ from the game); tools/data/spell_pack.py makes the engine's files from it and `--sheet` compares the result with your sheet.

## Poison element (6 Dec 2026; Mods, planned: Developer Template only; 4MB only)

A part of the spell pack. The game has room for an eighth element that nothing used; this mod makes it **Poison**. Charm, Demon King,
Antidote and Acid Breath become Poison spells, for your characters and for monsters alike. A unit's Poison resistance lowers Poison
damage the way the other resistances lower theirs; it does not change the chance of being poisoned. Every class and monster gets a
Poison resistance worked out from its own: the average of its Dark, Wind and Ice resistances, rounded to the nearest percent (the
build reads them from your discs). Most values are small, from -27 to 27; a unit that resisted Dark (for Demon King) or Fire (for
Acid Breath) but not Poison takes more from those two spells than it did. A game saved before the mod gets it too: when the save
loads, each character's Poison resistance is worked out the same way. With **Resistance icons** on, the status page's MAGIC tab has an eighth column for Poison; its icon
is the game's own Poison status skull in green, sized like the other element icons (the build makes it from your Scenario 3 disc).
With the **HQ Bestiary** on, its resistance row has a Poison column too (the same icon), and a monster's record shows "Psn" beside the
other elements. The new Poison spells (Transference, Miasma, Bubonic Rot, Toxic Spray) come with the spell expansion later. Like the
whole spell pack it is for builds with the 4 MB RAM cartridge: without the cartridge target the builder warns and offers it.

## Spell looks (6 Dec 2026; Mods, planned, 4MB only)

**Spell looks (4MB only)** lets a spell show another spell's effect in other colours, sizes or places, the way your Spells sheet
describes the new spells ("recombine, recolour, rescale, and move existing animations"): Doom and Miasma as Soul Steal's effect in dark
green or green, Raise in white and gold, Berserk as Attack's effect in red, yellow and black, Sand Blast as Fire Breath's in sand and
brown, and so on. Each look is one row of a small table that travels with the effect on the disc, so a look costs no memory. Built
so far: the looks of fourteen spells (Berserk, Endure!, Barrier, Meditation; Miasma, Bubonic Rot, Doom, Raise, Resurrection,
Reanimate; Sand Blast, Storm Breath, Evil Breath, Bright Breath). It is planned: it belongs to the Extended spells (4 MB RAM
cartridge), which bring the new spells that use the looks; on its own it changes nothing you can see.

### The spell look viewer (9 Dec 2026, developers and you: the editor server's page /looks)

A page that shows the game itself drawing a look: pick a spell (the 14 built looks), who it is cast on (the caster itself or an enemy), a
colour label (the Presets tab's gradient labels; "as built" leaves the row alone) and, if you want, the battle backdrop recoloured, and press
Show it. The page returns the real Beetle Saturn core's own pictures of the effect, looped, with the original effect one button away to flip
to ("The look" / "The original effect"; space pauses). Nothing is a mock-up: the emulator plays a real battle of your Scenario 3 save, the
effect block runs as the disc has it, the look comes from the row in the block's own code, and a label is written into that row in the running
game. Not live: the emulator makes the clip first (about 5-30 seconds the first time, kept afterwards) and the page loops it. Limits: only
the built looks (blocks 1, 27 and 46); a label goes on gradient looks only (Miasma and Bubonic Rot swap colour channels); the effect codes
and the backdrop recolour are SYNTHETIC (no spell makes a look code until Extended Spells phase 4; the stage site is not built).

Setup, once (an image built with Spell Looks and a saved cast on it; both made by the developer's route, no --force):
    python -I tools/builder/build.py definitive --developer --target cart --enable spell-looks,ramcart-cache --out D:/SF3Sync/img/fxv2
    python -I emu/looks_worker.py cast "D:/SF3Sync/img/fxv2/SF3Sync Definitive.cue" "<Work>/editor_cache/looks"
The second command (about a minute and a half) plays your save SFORCE33_05 (Work/incoming/saves_2026-11-02/ExternalBackupRAM-Sc3-Ch4.bin;
`--bram` and `--file` choose another) to a party spell, twice (on the caster, on an enemy), and writes config.json next to the two states. Then
    python -I tools/editor/server.py
and open http://localhost:8723/looks (the editor's top bar has a "Spell looks" link). A state only fits the image it was made on: build a
new image, make the casts again.

## First-person view (4 Dec 2026; Features > Quality of life, available; on by default in the Definitive templates since 10 Dec 2026, N4)

Outside battle, in towns and outdoor places, hold **B** and press **Y** to look through the leader's eyes; do it again for the
normal camera. Y on its own still turns the camera back to its starting angle. Indoors (houses, halls, the headquarters, churches,
caves, castles: the list is data/first_person_view_scenes.csv, made from the game's data by tools/decomp/gen_first_person_view.py)
B and Y do nothing: walk indoors with the view on and the normal camera shows there, and the view comes back when you step
outside. The controls are the game's own: up walks the way you look, down walks back, left and right step sideways, L and R turn
the view (the 3D Control Pad's stick and triggers do the same). The leader keeps facing the way you look, so talking and examining
pick what is in front of you. Above the horizon is the first-person camera's blue sky, or its night sky in the story's night scenes
(round 92, FP8; the list is data/first_person_view_night.csv, each row with the story flag that ends the night: Quonus in Scenario 1
until battle 12 is won, Stump in Scenario 2 until the morning scene sets flag 0x871, the Scenario 3 flagship until Destonia harbour
sets flag 0xC11, Maya village until battle 0x62 is won). The view stays on while you talk to someone or examine something (FP6; the
windows and faces as usual, the person turning to you); story scenes and scripted camera moves show the normal camera and the
view comes back after them. It is off in battle, is not saved and a soft reset (A+B+C+Start) turns it off. The eye stands a little
behind the leader, so walls and crates you walk up to stay in view. A prototype: open places end in black beyond the drawn part of
the map, and a doorway seen from close by is black (nothing is built beyond a door). The owner's answers: docs/DECISIONS.md round 89
(FP1-FP5).

## Expanded Bookcase (6 Dec 2026; Features > Quality of life, available, off by default, in no preset)

The HQ bookcase (the Biographical Encyclopedia) sorts its records into the 11 tabs of your bookcase.xlsx (6 Dec 2026) instead
of the original's: Heroes, Nobility, Synbios Army, Republican Army, Medion Army, Imperial Army, Julian Army, Others, Beasts,
Vandals and Unknown. Each tab has a one-letter label, the first letter of its name (H, N, S, R, M, I, J, O, B, V, ?), and the tab cursor is wider to frame it. With Universal Bookcase on (the Definitive preset), each
tab is in alphabetical order; without it, the records keep your sheet's order. The records are the ones on your Scenario 3 disc
(read when the build runs), and who appears still follows the story. Yasha (on no column of the sheet) is at the end of Imperial
Army (your answer BK2, 7 Dec 2026). Scenario 2's HQ shows Scenario 2's own records (System > Bug fixes > Scenario 2 HQ bookcase)
in the same tabs, each where the same person is in your sheet (BK10; all 87 of Scenario 2's records have a person there; the
list is data/bookcase_sections_s2.csv); the other scenarios' HQs show Scenario 3's records, as before. The sheet's Black Knight,
Wolf Baron, Bulzome, Elise and Abdark have no record on any disc (new entries for you to write). The list is
data/bookcase_sections.csv.

## Compact films and No FMV (26 Nov 2026)

The films are about 240 MiB of the all-in-one image (Scenario 3's ending 163 MiB, each opening 23-27 MiB). The user's
decision (docs/DECISIONS.md round 35): "compact versions used only if no disc space. A 'No FMV' option can be ticked. These
should be automated but overridable".

- **Film disc space** (Films section, on by default in the templates with films): the disc the image has to fit, 80 minutes
  (703 MiB, the default) or 74 minutes (650 MiB).
- **Form** (a setting of each film that can be compacted: the three openings and the two endings; the Sega logos are under 1.5
  MiB and stay as they are): **Automatic** (the default: the disc's own film, unless the image is over the disc chosen, when the
  builder makes the largest Automatic films compact copies, largest first, until it fits, and says so in the plan), **Original**
  (never changed) or **Compact** (always). To leave one film out, untick it.
- **No FMV** (an item of its own in Films, off by default): no film is placed and none plays. The plan says so; the logo and
  opening points go straight on, and Scenario 3's ending shows its credits over black.
- A compact film is made from your own disc's film when the build runs (nothing ships): the same file layout, frame times,
  sound and picture size, re-encoded with larger blocks and more unchanged blocks, so it is smaller and a little softer
  (about 30 dB against the original; the sound is copied untouched). The copy is kept in the work folder (`films_compact`) and
  reused while the film and the encoder are the same. It needs the Python package numpy (a build without it stops with a
  message naming it). Sizes: the plan's disc line is an estimate (docs/DISC_BUDGET.md); the build's report lists each film
  and what it came to.
- Developers: `python tools/video/cinepak.py compact IN.CPK OUT.CPK` (numpy, not under -I); `python tools/video/cinepak.py
  png FILM.CPK N out.png` decodes frame N. `emu/film_play_test.py` is the Beetle check (the screen against the film's frames).
- Test images (developers): the Definitive Standalones are still planned, so `build.py definitive-s3` refuses (use
  `emu/alltest_build.py definitive OUT` with `ALLTEST_EXTRA=FILM_NONE` or `FILM_OPEN_S3=2,FILM_LOGO_S3,FILM_END_S3=2`: the
  films' placement and the ending's offsets as the Scenario 3 recipe does them). `emu/s3_ending_films.py` plays Scenario 3's
  ending in Beetle on such an image from `emu/own_start.py`'s start state (a SYNTHETIC jump to the ending scene); the compact
  ending's clips are checked against the compact file's frames.

## 4MB only: faster loads with the RAM cartridge (30 Nov 2026)

**Faster loads with the RAM cartridge (4MB only)** is a tweak (Tweaks, Ease of use; off unless you tick it). The game reads the same
files from the disc again and again: the battle map after every combat (about 400 KB, the biggest part of a combat's black
screen at its end), the combat's stage, units and attack files, and the leader's sprites and item pictures at each scene change.
With this tweak, and only when the 4 MB RAM cartridge is detected as the game starts, each file the game loads into memory is also
copied into the cartridge (3.5 MB; when it is full the oldest files make room), and the next read of it is a copy from the
cartridge, which is estimated at one to two seconds shorter for each combat after the first of a battle. Songs start at the same
points; the changed timing can make random events differ. The first read of every file is as slow as before.

- **It needs the cartridge.** The plan marks the build as needing the 4 MB RAM cartridge; with the no-cartridge target it warns that the tweak
  is made for builds with the cartridge and offers the cartridge target. A build with the tweak on a console without the cartridge (or with the 1 MB one) plays exactly as
  without it, boot included. In an emulator, turn the 4 MB RAM cartridge option on; save states made with it need it on to load.
- **Items that need the cartridge are refused without it (6 Dec 2026).** On the no-cartridge target the plan refuses (a red message with a one-click "cartridge target" fix, and Build stays off) any item that would break without the cartridge: the cartridge test block, an Extended specials list of 120 or more, and later the spell pack and the skill tree. This cache is the exception: it only does nothing without the cartridge, so it keeps its warning. One shared start-up sets the cartridge up at the boot whenever any such item is on. If such a disc is started on a Saturn (or emulator) without the cartridge anyway, it goes back to the Saturn's system menu at once, before the title, instead of crashing later in play (7 Dec 2026); the read cache alone still starts without the cartridge.
- **Not tested on real hardware.** The cartridge's set-up (its ID check, its start word and the SCU's A-bus registers, from Sega's
  Saturn Technical Bulletin 47) is written but has only run in an emulator, which needs none of it. The copy speed is unmeasured; if the
  cartridge is slow the saving is smaller.
- **Room.** It uses 0x22440000-0x227EFFFF; the cartridge's first 256 KB (0x22400000-0x2243FFFF) hold the directory table, the Extended
  specials' cartridge steps and the room kept for the spell pack, the skill tree and code (the cartridge map: `ENGINE_NOTES.md` "The cartridge map").

## Faster scene changes (2 Dec 2026)

**Faster scene changes** is a Core > Quality of life item (on in the Definitive templates, off in Base; no cartridge needed). Going through a door or onto another map,
the game reads the leader's field sprites (about 85 KB, 40 to 45 sectors) from the disc again before the picture comes back, although the memory they go to often still
holds them from the last place (in Scenario 1 play about two scene changes in five, in Scenario 3 nearly all). With this item the game keeps a note of which file it last
read there and a checksum of a sample of the bytes, and does not read the file again when the note and the sample still agree, nothing else is queued for that memory and
nothing has been read over it. Nothing you see changes but a shorter black screen at those scene changes (about 0.2 s in the measurements, 13 V-blanks in Scenario 1);
songs start at the same points; the changed timing can make random outcomes differ. It works beside the cartridge cache of "Faster loads with the RAM cartridge (4MB only)":
with both on the check comes first. The item pictures (`ITEM_CG.DAT`) are not kept: their read happens after the picture has lit, so skipping it would not shorten any black
screen. The maps, the town sets and the scene modules are not kept either: they are never the same as the last scene's (one place in memory holds one file). Engine notes:
`ENGINE_NOTES.md` "Scene re-reads skipped".

## Fixes, small quality-of-life items and two Framework starts (1-2 Dec 2026)

Everything here is built on main. Unless a line says otherwise the item is on in the Definitive templates (all-in-one and the single-scenario Definitives it
applies to) and off in Base; each item lists the scenarios it applies to in the tree, and a template leaves out the ones that don't suit it.

**Core > Bug fixes** (locked on, nothing to choose):
- **Premium Disc Yasha** (Premium Disc only). In Special Battle 2 one Yasha shares its id with Scenario 3's Fortress Gate, so the game gave it a boss's protection (no
  knockback, fewer critical hits). With the fix it fights like the other Yasha. The Premium Disc standalone and the all-in-one's Premium Disc campaign get it.
- **Growth Curves** (Scenarios 1 and 3, Premium Disc). Garosh no longer loses stats at levels 20 to 29 after his final promotion (his HP entry was wrong in the table).
  Hagane's MP curve is part of the item too, but every campaign uses Scenario 3's growth rows now, so it changes nothing.
- **PD Portraits** (Scenario 3 based builds). The final-promotion faces the Premium Disc redrew (Synbios, Dantares, Irene, Julian, Medion, Campbell, Edmund) replace
  Scenario 3's, and Jane, who has none in Scenario 3, gets one. The new face shows everywhere, not only in conversations (the status page's portrait and the menu face are made
  from the same picture; the small menu faces use a few colours). Read from your Premium Disc when the image is built.
- **Sprite Fixes** (Scenario 3 based builds). Rogan's sprites now show when he joins the force (they were registered under another character's number), and Dantares'
  field sprite after his final promotion is the Premium Disc's. Also read from your Premium Disc.

**Core > Unification:**
- **Premium Disc friendship rates**. The Premium Disc changed how fast some pairs grow closer; with this every pair uses the higher of Scenario 3's rate and the Premium
  Disc's, so no pair is slowed down (196 pairs rise). It needs the Premium Disc linked; without it Scenario 3's table stays.
- **Jane: Premium Disc data** (Premium Disc). Jane keeps her Premium Disc support type, element row, sprites and models wherever she is in the build.

**Core > Quality of life** (you can switch these off):
- **Enemy Status**. On the status screen of an enemy or boss (free look, target windows, wherever an enemy summary appears) A or C opens the in-depth pages the members
  have: current HP, MP, attack, defence, agility, move, luck, EXP and level, statuses, spells with their levels and power, resistances, what they wear and carry,
  specials, kills and defeats. A monster has no support list and no class line. Without a portrait the Sprite Portraits item's sprite is used.
- **Difficulty Always Available**. The Difficulty row of the in-game options (Standard, Hard, Harder, Insane) is shown without a finished save in memory. Only the row:
  the difficulty rules are the original's, and the sound test still waits for the finished save.
- **Reserves in shops** (Scenario 1). Members in your reserve can use Scenario 1's shops and blacksmith, as in Scenarios 2 and 3.
- **Shorter black screen at combat start**. Three waits of a few frames each, in which nothing happened, are gone before a combat's scene starts. The fades keep their length,
  every file is read as before and every song starts at the same point.
- **Faster scene changes**: described in its own section above.

**Tweaks > Ease of Use > Combat fade length** (off unless you tick it; **length**: 50 %, 60 %, 70 %, 80 %, 90 % or 100 %, 100 % being the original). The four fades around a
combat (the map fading out, the scene fading in, and the same on the way back) take that share of their length: at 50 % a combat's start has about a quarter of a second less
black screen and its end up to a third of a second less. Songs are queued at the same points as before. When a combat's files still have to come from the disc the saving is
smaller, because the read takes as long as before. The fades of scripted scenes, towns and the mode-49 fades keep their length. The changed timing can make random outcomes
(an enemy's choice, a hit roll) differ from the same moves before.

**Features > Quality of life > Sell from HQ storage** (6 Dec 2026; moved to Quality of life on 7 Dec 2026 at your round-94 answer: "it doesn't affect gameplay balance or decision making at all"; on by default like the folder's other items, in every template, not cartridge-only). Your
Skills sheet's "HQ can sell items if selecting with X". At the headquarters, choose the storage's Take: in the item list, press X on an item to sell it there. The HQ asks
"Sell the (item) for (price) gold?" (approved in round 95, HQS1 A); Yes sells one of them, No keeps it, and the list comes back (or the HQ menu, once the storage is empty). The price is a
shop's: 3/4 of the item's price, or Items retain value's share when that Tweak is on; a rare item goes into the shops' deals as in a shop sale, with the shop's coin sound. The gold is **not added while you are
in the HQ** (your round-94 answer): the sales' total waits and is paid into the party's gold when the HQ is left for another place (the next change to another scene: its door, a story scene or a battle elsewhere, the load of a save; the HQ's inner door to the back room and back is the same scene and keeps the total waiting: your round-107 answer HQI1 "A)"); the screen then fades to black and a window of up to
three lines shows "Items sold: (n) gold." (approved in round 95, HQS1 A), scrolling with Up and Down when more lines are listed, until you press A. (The window is a general list of lines: the Skill Tree's training results are
to be added to it.) The total is kept in the save, so saving inside the HQ (only the debug menu can) loses nothing; one HQ visit's sales past 65,535 gold are paid at once, before the window. Items worth nothing (the key items, the Unicorn Horns, the Dragon Talons and the like) are refused ("The (item) can't be sold."). Only the storage's
own list takes X: putting items in (a member's hands and bag) is unchanged. Scenarios 1, 2 and 3 (the Premium Disc has no storage). On the Config page it is a row of HQ/Reserves > Headquarters, after Bestiary trackers (15 Dec 2026: every Features item has a row; its help line is the item's summary).

**Core > Framework** (off unless a chosen item needs them; you can tick them by hand):
- **New Attack Targetting** (first part). Artillery ranges 4 and 5: the reach of a weapon or spell whose range byte has 4 or 5 in its high digit is the plain diamond of that
  radius (41 and 61 squares), for the player's cells, the enemy's choices, the counter reach and the spell ring. Nothing in the original game has such a range, so on its own this
  changes nothing; mods and the editors' range fields use it. The Cleave and Pierce areas of the item are still planned (the item stays marked planned).
- **Restored Friendships** (first part). Ten new support types for the friendship columns of the characters sheet: HP regen (15) and MP regen (16) at the end of a turn (1, 3, 5 or 8
  by friendship level), resistance to fire, ice, spark, wind, light or dark (17 to 22) and the grouped resistances 23 (fire, spark, light) and 24 (ice, wind, dark), counted into the spell's
  power; EXP and Gold bonuses (types 4 and 5) already worked. A character gets them through two extra columns in its row (the originals stay as the fallback). Nothing uses them until a
  character mod or the data editor sets one. Guard (type 13), the friendship tab's words for the new types and the battle-map marker are not built yet.
- **Rename characters**: described in its own section above.

**Disc layout (Definitive all-in-one).** Scenario 2's battle scenes' files now sit beside the engine's modules on the disc (moved, not copied: no file, size or number changes and no
extra space). A Scenario 2 battle's start and end, and each combat's exit, seek less: the measured black screens are about 40 V-blanks shorter at a battle's start (2,638 to 1,957 ms of seeking)
and 20 shorter at its end, Scenario 3's windows unchanged. There is nothing to choose; `BANKS_NEAR=0` in the environment restores the earlier order for developers.

**Battle preparation** pictures: in the all-in-one the builder now keeps each scenario's own picture beside the image, so a Scenario 2 battle shows Scenario 2's view and not Scenario 1's.

**Synchronology**: the switch from Scenario 2 to Scenario 1 could hang the game in two images built in the middle of 1 Dec (the table read of the bank file); it is fixed and the
night's Synchronology run plays those switches.

## The PC platform in the page, and the PC page modules (10 Dec 2026)

The builder is the one app for Saturn and PC. `store.platform` (`'saturn'` or `'pc'`, set by which section of step 1 the card was chosen in, saved with the choice) decides what the page shows. Nothing in the page branches on a template's name.

**What PC hides.** While PC is chosen, `<body>` carries the class `platform-pc` (`platform-saturn` otherwise; `pc-available` when pcapp is attached), and the page leaves out: the Saturn memory, cartridge, save and disc bars (the plan's other limits, such as characters, are drawn in their place) and the code space bars; the "Built for / Saves to" strip; the film items of the Mods tree; the hardware verdict; the "Replace the image?" question; the play buttons of the log; the Test-play step (the strip has four steps); the Work folder field; and the tabs Settings (the emulator) and Patch an image. Install and Profiles are tabs only while PC is chosen and pcapp is attached. With Saturn chosen nothing is hidden. The helpers are in `static/js/platform.js` (`isPC()`, `pcShown()`, `onPlatform()`); a module that branches imports them, and the store emits `platform` after each change so views redraw.

**Relabels.** `/api/wording` may carry `over`, an object of PC words. While the platform is `pc`, `t(key)` takes `over[key]` before the plain word; on Saturn the `over` map is never read. The page's own words are not duplicated. The Build step's title has its own PC key, `ui.steps.launch_the_game` ("Launch the Game"), so it matches the panel under it.

**The page owns the platform switch (IA3, 10 Dec 2026).** The builder's own settings hold the Saturn's selection (`selection`) and `platform` (`saturn` or `pc`), saved with every `/api/settings` call either way, so a reload opens on the platform it was left on (`app_paths.DEFAULTS['platform']`; the PC's selection itself still goes to pcapp's `save_selection`, never into `selection`). `store.setTemplate(id, platform)` does the switch (`store._switchPlatform`): entering PC keeps the Saturn's selection in the page (`store.saturnSel`), makes the template the chosen one and reads `GET /api/pc/state` (`profile.selection` with an install, else `selection`, pcapp.json's; none: the template's defaults), putting it in the page with `store.setPcSelection(sel)`; nothing is saved to the profile by the switch, and a save waiting is flushed first, on the platform it was made on; leaving PC puts the Saturn's selection back (with the template clicked) and saves `platform` only. A page opened on PC does the same read after the first load. pcapp no longer needs its own enter/leave code: for another profile's selection (Profiles, Launch) it calls `store.setPcSelection(sel)`, which does not save.

**The calls.** The page sends `platform` in the body of `/api/plan`, `/api/rename` and `/api/settings` (through `post`, not the `api.*` wrappers, which don't carry it).

**Options before building** (hidden with the two tabs since 19 Dec 2026). Characters and Randomizer are tabs, and the Build step lists both as links above the Build button (above `build.launch` on PC), with the tabs' own names and the In development tag (keys `ui.build.options_head`, `ui.build.options_lead`). On PC, Launch is only on that step.

**The PC page modules.** When `/api/state` says `platforms.pc.available`, the page imports `/pc/js/main.js` once (served from SF3PC's pcapp `static` folder). The module exports:

- `version`: the module contract's number (1);
- `mount(point, element, ctx)`: draws the named point into `element`; it may be called again for the same element (the page calls it each time the point is shown: when a step or tab opens, and when PC becomes the choice) and must then refresh it; the page empties a static point when PC is left.

`ctx` is `{ store, api, t, h, toast, icon }` (the page's own store, API calls, wording function, element builder, toast and icons), plus `point` (the name) and what the point adds. A point that holds nothing shows nothing (`.mp:empty` is hidden). The points:

| point | where | shown | extra in ctx |
|---|---|---|---|
| `tab.install` | the wizard's Install step, the PC's fifth (`#build/install`, inside a `.page`; a tab of its own until 19 Dec 2026) | PC chosen and pcapp attached | |
| `tab.profiles` | the page of the Profiles tab | the same | |

| `header.profile` | the app bar, left of the job chip | the same | |
| `link.disc-detail` | under each disc field of step 1 | the same | `slot` (`S1`, `S2`, `S3`, `PD`) |
| `step.launch` | a small Launch button beside Previous / Next on every wizard step (OS1R A, 10 Dec 2026; Launch is also on the last step as `build.launch`) | PC chosen and installed (`store.pcInstalled()`); pcapp fills it, empty without pcapp | |
| `build.launch` | in place of the Build button, Build step | PC chosen | `plan`, `running`, `clearToBuild()` (the warnings pause), `confirmBuild(plan)` (the pop-up; resolves true to go on) |
| `confirm.rows` | in place of the Saturn rows of the confirm pop-up | PC chosen | `plan` |
| `config.pc` | the Config tab and, since R7 (15 Dec 2026), the wizard's Config step on a PC card, once for each group that has PC-only rows (Mixer, Window, Image, Controls ...); what the module draws replaces the page's own rows of that group | PC chosen and pcapp attached | `group` `{id, name}`, `rows` `[{key, label, help, t, d, range, n}]`, `values` (`store.configValues`), `setValue(key, value)`; also `selected` (the key of the row the page's cursor is on) and `select(key)` (moves it; redraws the point), so the module marks its own markup. The rows a module draws are shown rows of the page (Up / Down keys and the details window, in the order the module is given them, drawn first in their group); these two are optional ctx fields, so the contract's version stays 1 |

| `config.next` | Next, at the bottom right of the Config tab (CF2, 12 Dec 2026), and since R7 (15 Dec 2026) of a PC card's Config step in place of the wizard's Next when the module's `version` is 2 or later; there `ctx.next` goes on to Review after the profile is named and its dated copy kept (a version 1 module's Next went back to Build, so the step keeps the wizard's Next with it) | PC chosen and pcapp attached; empty with a pcapp that has no such point | |

If the import fails the points stay empty and the console says why. With no pcapp (`platforms.pc.available` false) a PC card's **Next** keeps the old behaviour (the `sf3:pc-next` event, else a toast); with it, **Next** goes on to Config, installed or not (until 19 Dec 2026 it went to the Install tab while nothing was installed).

## The Config page (10 Dec 2026, the owner's OS3 "A)")

(Layout, 10 Dec 2026, replaced the same day: the group list is the mockup's 158 px, fixed, with the counts right-aligned in a column of their own (room for two digits); "Controls/Access" is the longest label. **Font and frame:** the text is the Text Font (d), "traced, grid-snapped" (the owner's FT1 answer), drawn at k whole device pixels a game pixel; theme.py makes one font for each k from 1 to 6 (outlines snapped to that scale's lines) and the page picks k = zoom x devicePixelRatio. The page adds no faint ring round the letters (d already has the game's diagonal edge dots as coverage); the shadow is the glyph moved one game pixel down and right. The frame and the slider track are enlarged by k with no smoothing and given to `border-image` as pictures with slices in their own pixels (`sf3.scaled(k)`), so no pixel is resampled (the 8-pixel slices used to be stretched 2x and blended with the transparent centre: the grey rim inside the windows). Earlier note:  the text is drawn with `text-rendering: geometricPrecision` so the game font's widths do not change at a fractional zoom; the search box sizes to its hint.)

One page, two places: step 2 of the wizard on every card (`#build/config`, `build/config.js`; on PC since R7, 15 Dec 2026), and a tab of its own while PC is chosen and pcapp is attached (`#config`, `pages/config.js`, shown like Profiles). Both mount the same component, so on a PC card the step shows the PC's own rows from `config.pc` as the tab does. Only the tab has pcapp's `config.next` (its Next asks for the profile's name and keeps a dated copy, then "Continue to Build"); the step's Next is the wizard's, on to Review.

- **The look (cfg2, 10 Dec).** Concept B, "Modern settings", of the 25 Nov mockup (`Work\sf3pc\mockups\sf3pc_options_menu.html`) is the agreed layout, drawn in the game's own windows: frame, body gradient, slider, cursor box and the text font. The art is cut from the player's own S3 disc by the theme generator (`theme.py`) and served as `GET /theme/manifest.json` and `/theme/<file>`; nothing of it is in the repo. `build/sf3theme.js` reads the manifest (frame 9-slice, body, track and knob, cursor and text colours, the "SF3 Text" font, the window hue table) and sets CSS variables; `builder.css` (`.cfgb.sf3`) draws with them. With `{"ready": false}` (no S3 disc linked, or a failed cut) the same markup keeps the builder's plain look (the class `sf3` is off). The app is drawn in game pixels and scaled by whole device pixels. **Window Colour, Brightness and Transparency** and **Message Shadow** change the page's windows live (X003's own turn of the window palette, from the manifest's index pictures, palette words and hue table); on the Saturn they are a preview kept in this browser only (the game keeps its own setting), on PC they are the row values.
- **Base | Definitive | Enhanced | Custom (the owner, 10 Dec; Enhanced added by BE2).** Four whole choices for the Config rows. **Enhanced** is the Enhanced template's own ticks (the Definitive's plus its own) and, like Definitive, the original game's values; Custom stays last and is remembered. **Base** is the original game's behaviour: the Base template's ticks (none), Quality of life off, every Option and menu value at the game's own. **Definitive** is what the chosen template starts with (what "Reset all to the preset" gives). **Custom** is the player's own selection. Clicking Base or Definitive never discards the Custom; clicking Custom restores it exactly (ticks, Options, values). Any change to a row while Base or Definitive is shown (here or in Mods, which shares the switches) makes the shown values the new Custom, replacing the old one. Locked rows (Core, framework and `with_mods` locks, U1) stay as their rules say. The PC's own rows (`sf3pc.ini` machine settings) are not part of any of them. Kept in the saved selection and in Export / Import Selection as `config_preset` (`base`, `definitive` or `custom`) and `config_custom` (a snapshot: `on`, `off`, `settings`, `values`); a selection saved before this takes Definitive if its rows are the template's, else Custom. `store.setConfigPreset`, `store.touchConfigPreset`; `test_config_preset.py`.
- **Colours (10 Dec 2026).** A group of its own, "Colours", holds only per-scenario Window Colour rows (Scenario 1, Scenario 2, Scenario 3, Premium Disc): `kind` `own` rows (the page's own, no item, both platforms) with a `gate` (the Core > Unification item `scenario-window-colours`, switch SCENARIO_COLOURS: on in the Definitive, Enhanced and the single-scenario discs, excluded from the Base edition) and a `start_switch` (PWC1, 10 Dec 2026, the owner's WC1 A and WC2 A): each scenario keeps its own Window Colour for good. The four rows (colour_s1, colour_s2, colour_s3, colour_pd, 0-23, original 12) set the colour a new game of that scenario starts with, through the valued switches `CFG_START_WIN_COLOUR_S1`, `_S2`, `_S3`, `_PD` (default 12 = the original; sent only when a value differs and the item is on). The game's own Window Colour row changes only the scenario you are in, and in the Synchronology the colour follows the scenario at each move (no row of its own). Only the colour is per scenario (WC4, more window settings, is open). Details: docs/SCENARIO_BANKS.md "Window colours per scenario".
- **The rows are data**, `tools/builder/data/config_rows.json` (`catalog.config`, read by `catalog.load_config`, which reports a bad row among the catalog's problems): `cats`, then `rows` of `{key, cat, group, kind, item?, game, ...}`. **`game` is the Saturn flag only** (a number, 0 or 1: the row has an in-game options row on the Saturn when its item is in the build). **The PC's in-game flag is derived, never stored** (the owner's PC rule of 25 Nov: the PC's in-game menu holds every option the program can change safely during play), from pcapp's plan (CONTRACT, "plan", IA2): `plan.classes = {switches: {SWITCH: "Live"|"On load"|"New game"}, items: {item_id: class of its strictest switch}, free: ["On load","Live"] | null}`. A row is in the PC's in-game menu when it is an **original option row** (`orig: 1`: Message Speed, Message Shadow, Window Colour, Brightness, Transparency, Battle Guide, Battle Message, Auto Camera, Sound Channel, Battle Voices, Difficulty; the rows of the original options menu, X018's OP_BYTE rows), or a PC's own row (`kind` `pc`), or a mod row whose item's strictest class is in `free` (`classes.free.includes(classes.items[row.item])`: every switch it sets must change during play, or it would half apply). `start_switch` never decides it (CFG_START_* are New game by nature). With `classes` null or absent the mod rows have no chip. `kind` is `menu` or `feature` (a catalog item: `item`, the same switch and the same Options as the Mods tree), `pc` (one of the PC's own settings: `pc_only`, no item, hidden on the Saturn) or `preset`. A menu row (and a PC row) holds `t` (`toggle`, `list` with `n` choices, `slider` with `range` [low, high, step, unit], `action`) and a default `d`; `placeholder_default` marks a default that the 25 Nov table itself called a placeholder (never shown as a fact; the window rows now carry the game's own 12 / 8 / 8). Every text is in wording.xlsx: `ui.config.row.<key>.label` (only where the row's name isn't its item's: `own_label`, and the PC and Preset rows), `.help`, `.choice.<n>`, `ui.config.group.<id>` and `ui.config.cat.<id>`. `test_config_rows.py` checks that every row maps to a real item, every Features item and Menu row has a row, the texts exist and the counts are the agreed mockup's (Saturn 67 rows, PC 89).
- **Where a value lives.** A tick is `store.toggle(item)`; an item's Option is `store.setSetting`; the voice language priority is the translation's Option, the same setting as the first step's header. A menu row has a starting value of its own on both platforms (CF1, 10 Dec 2026: what a new game starts with; the game's own Difficulty row, which has none, says "Set in the game"): it is kept in `store.configValues` and goes to the plan as `config_values` (below, "The Config rows' starting values"). The PC's own rows are kept in `store.configValues` too (saved in the choice as `config_values`, in Export Selection, not part of the plan). A row that has both a switch and a value (a menu row on PC) shows the switch, then "Starts as" and the value.
- **In development (U1).** An item with `status` `planned` shows the tag and can't be ticked (`store.isPlannedBlocked`) unless Developer Template is on; **Show in development** only shows or hides those rows. A PC row marked `status` `planned`, or `pc_later` (on PC), is the same.
- **Menu rows follow their mod (D8; since 11 Dec 2026 they are no choices at all).** `with_mods` on a hidden Menu row names the mods it serves: the row is on and fixed while one of them is on, and off otherwise (`store.isOwned`). Today: Sky Tint and Tint Strength (PD battle tints). Difficulty is the original game's own option, so it is always on with the Config page (its `with_mods` was dropped).
- **Template `starts_off` (11 Dec 2026, BE4).** A template can list Core items that start off and can be ticked (`store.startsOff`: such an item is neither locked nor on by default, on the Mods page, the Config page and the plan). Today only the Base edition (and its standalones) has one.
- **The PC-only rows (10 Dec 2026, PC Native's check).** `sf3pc.ini` is the source of truth for them: they are machine settings, written by pcapp, and not kept in profiles. Each row carries its ini key as data (`pc_key`, e.g. `video.scaling`), and every list or toggle row with a `pc_key` names the ini value of each choice (`pc_values`; the catalog check requires it), so pcapp can match them. A value written `"@key"` means "the value of that key": CRT's on value is `"@video.crt_level"` (the strength), so `["0", "@video.crt_level"]` writes 0 for off and the CRT Strength row's value for on. A row with no `pc_key` (Text Font, and the In development rows Sound Test, Keyboard and Controller Bindings, Mouse Control, Button Prompts) has no key in the program yet. The defaults shown are the program's real ones. `config_values` in the selection carries these values only so a selection can be exported and imported to share; it does not set the machine. pcapp reads the Menu rows' starting values from `config_values`. Frame Rate is available (it needs the enhanced 3D drawing, `[video] sgl_enhanced = 1`, and 120 needs a 120 Hz display); Widescreen stays In development on PC.
- **D (Default), the owner, 12 Dec 2026.** A row that differs from what the template starts with shows a **D** (tooltip "Default") in the last column, which every row keeps (`--rs-w`), so changing a setting never moves it; a click, or Y, puts the row back. The PC's own rows (pcapp config.js) draw the same.
- **Reset.** **Reset this group** puts the group's items' ticks and Options (and values) back to the template's own (`store.resetRows`; a change, so the rows become Custom); **Reset all to the preset** does the same for every row and every tick on the Mods tab (`store.resetTemplateQuiet`) and shows Definitive, keeping the Custom. The Preset group repeats them with the preset's name and "Bug fixes: always on".
- **The window under the list.** After the line under the row's name it shows the first paragraph of the item's description (a blank line ends a paragraph; every line of it is shown), the first `paras` of them where the row says so (Changing Weather: 2), or the row's own text, whole, where it has `more` (Voice language priority, Fast Forward Adjustment). The texts are the owner's sheets' (config_menu_items_v3.csv, config_menu_choices_v3.csv, 12 Dec 2026).
- **The banner and Next (CF2, the owner, 12 Dec 2026).** The page's four buttons (the two resets, Import Selection, Export Selection) are in the program's gold (`.btn-gold`) and spread over the banner: beside the title on the PC's tab, in a row of their own under the Saturn's steps and where there is no room beside the title, two by two in a narrow window (`.cfg-tools`; `mountConfig` returns them as `tools`). The footer keeps **Show in development**. On the PC's tab **Next** stands at the bottom right (`config.next`, drawn by pcapp): it asks whether the choice is right and for a name for the profile, keeps a dated copy of the choice either way, and goes back to the Build tab, on the step it was left on. The Preset group's "Settings file" row went: the banner has its two buttons.

## Known limits

- Unused areas the original discs left in (developer test rooms, unfinished maps) stay on the disc as they are.
  Normal play can't reach them, and they aren't tested; some crash, as they do on the original discs.
- The memory and save figures for characters and the merged campaigns are estimates until those designs are
  built (the campaign part of the save is still a guess).

### CONTENTS.txt reads the image (25 Nov 2026)

`python -I tools/builder/build_contents.py IMAGE` writes the list of every catalog item, in or off, beside the image. The
Campaign select, the Synchronology and the Scenario 1 and 2 campaigns are not read from the catalog's labels: the build
record (`image_has`), the image step's report (`build_work/.../banks/images/*/image.txt`: the Campaign select's overlay file
and the scenarios' directories) and the build's `flags.txt` files (`-DBANK_SYNC=1`) say what the image has, and a line
`WARNING: ... the plan had it on, the image lacks it` (or the other way round) opens the file when the plan and the image
disagree.

## Rogan joins Medion's force (9 Dec 2026; Characters, developer item, off by default)

`rogan-joins-medion` (Scenario 2; build switch ROGAN_JOINS; `guest_characters: {"rogan": 41}`, so Control Rogan is refused with it). Shown only with Developer items on until the owner answers RG1 (his starting gear) and RG2 (Scenario 3 from Scenario 2 saves made without it). In the chapter-5 departure from Saraband, when the ship key was taken in Scenario 1 (flag 0x518), Domaric and Rogan speak two new lines, Rogan nods, joins the force (level 5, Commander, his first promotion, Attack friendship, weapon experience Blade 250 / Sword 70 / Mace 40) and stays where he is, turned toward Medion; he is then left out of the Airo pub, the Swampland throne room and the Storich office, and is a normal member in battles 23-26 (no guest copy). The values are one row, `data/rogan_joins.csv` (edit it, then `python -I tools/decomp/gen_rogan_joins.py`); the lines are `rogan_domaric` and `rogan_reply` in `data/text/added_lines.csv` (draft). His level-up growth (9 Dec 2026, the owner: "use Spiriel's growth curves for Rogan P1/P2 and use Rock's UP curves for UP"): his Commander and General class rows' promotion bonuses and curves are Spiriel's (character 0x35); the unpromoted ones are Rock's (0x19, Warrior) but Rogan has no unpromoted class row, so nothing reads them yet. His level-5 stats (9 Dec 2026, rgn5; the owner: "set Rogan's base P1 level 1 stats, and let the game autolevel him from there"): the game makes him at class 0x35 level 1 (`rogan_joins.h` `ROGAN_MAKE_MEMBER`: X033's exports from the S2 bank's file 0x17A) and runs its own level-up routine four times; his Commander row is Spiriel's shifted by HP +6, attack +20, defence +2, agility -4 (`data/rogan_curves.csv` `target_l5 42 0 46 26 14`), so level 5 averages the Saraband guest's base stats (HP 42, attack 46 without the Bastard Sword's 14, defence 26, agility 14). Proof: `emu/rogan_joins_play.py` (the departure from a real save, every stat within its spread; the game's own "Rogan the Commander joins the force!" box). The sources are the rows of `data/rogan_curves.csv`, applied at build time (`tools/data/rogan_curves.py`). A game already past the departure does not get him. Build the owner's way: `build.py definitive --developer --enable rogan-joins-medion`.

### The Config rows' starting values (CF1, 10 Dec 2026, the owner: "A) Yes. The page's values are the starting values, and you can still change them in play as always.")

For PC Native (pcapp's m3): a menu row's value reaches the image through the plan, as a valued switch.

- **The switches.** Each menu row of `data/config_rows.json` with a `start_switch` has one valued switch `CFG_START_<ROW>=v` (decomp/include/options.h, `OPT_CFG_START_*`). Its default there is the original game's value, so a build with no choice is byte-identical. The page sends `config_values` (`{row key: value}`) in the selection of `/api/plan`; `catalog.config_start_switches(cat, on, config_values)` turns it into the switches, inside `catalog.build_switches`, so they are in the plan's `switches` list on both platforms. A switch appears only when its row's item (Core > Menu) is on and the value differs from the original's (`o` in the row); a row with no value, or a value that is no value of the row, has the row's `d`. Base = each row's `o` (the page puts them in `config_values`; the menu items are off in Base anyway), Definitive = the rows' `d` (no entry), Custom = the player's. **CF1b 1A (10 Dec): the Definitive's starting values are the original game's**: every row's `d` equals its `o` (msg_speed 2, btl_guide, btl_msg and auto_angle on), so the Definitive and Enhanced emit no `CFG_START_*` switches; only Custom changes a starting value.
- **The values** (the row's own: a list's choice number, a toggle's 0 / 1, a slider's number; a start is `CFG_START_X=0` for an off toggle, since the default is not 0):

| Row key | Switch | Original (default) | Values |
|---|---|---|---|
| msg_speed | CFG_START_MSG_SPEED | 2 (Fast) | 0 Slow, 1 Normal, 2 Fast, 3 Fastest, 4 Instant |
| msg_shadow | CFG_START_MSG_SHADOW | 1 | 0 / 1 |
| menu-text-pause | CFG_START_TEXT_PAUSE | 2 (On) | 0 Off, 1 Story, 2 On |
| win_colour | CFG_START_WIN_COLOUR | 12 | 0-23 |
| win_bright | CFG_START_WIN_BRIGHT | 8 | 0-15 |
| win_trans | CFG_START_WIN_TRANS | 8 | 0-15 |
| btl_guide | CFG_START_BTL_GUIDE | 1 | 0 / 1 |
| btl_msg | CFG_START_BTL_MSG | 1 | 0 / 1 |
| btl_skip | CFG_START_BTL_SKIP | 0 | 0 / 1 |
| smart_target | CFG_START_SMART_TARGET | 1 | 0 / 1 |
| auto_zoom | CFG_START_AUTO_ZOOM | 1 (Normal) | 0 Close, 1 Normal, 2 Far |
| auto_angle | CFG_START_AUTO_ANGLE | 1 | 0 / 1 (0 also sets flag 0x125, as the options menu does) |
| auto_orient | CFG_START_AUTO_ORIENT | 0 | 0 / 1 |
| sky_tint | CFG_START_SKY_TINT | 0 | 0-10 |
| tint_str | CFG_START_TINT_STR | 10 | 0-15 |
| snd_channel | CFG_START_SND_CHANNEL | 0 (the Saturn's own setting) | the row's choice + 1: 1 Mono, 2 Stereo, 3 Mute (the row's Stereo, the default, adds no switch) |
| snd_battle, snd_menu, snd_map | CFG_START_SND_BATTLE / _MENU / _MAP | 1 | 0 / 1 |
| snd_voice | CFG_START_SND_VOICE | 1 | 0 / 1 |
| colour_s1, colour_s2, colour_s3, colour_pd (Colours group; PWC1) | CFG_START_WIN_COLOUR_S1 / _S2 / _S3 / _PD | 12 | 0-23; used only with the item scenario-window-colours (switch SCENARIO_COLOURS=1, on in every build but the Base edition): each scenario's new game starts with its own colour and keeps it |

  Difficulty has no switch (its flags are tied to the cleared-save rule and the order fix; it starts Standard).
- **Where the C writes them.** X033 `x033_new_game` (0x0607807C), where the original writes its constants (game state +0xFC, +0x11D, +0xFB, +0xFA, +0x11B, +0xF5, +0xF6, +0xF8, +0xF9, +0xFD): with `OPT(CFG_START_*)`, so on PC they are the runtime flags of the same names. The new rows (their value + 1 in a flag-byte field or +0x118, 0 the build's default) are written only when the start differs from the row's default. A main menu's saved SF3GLOBAL options (SAVE_UNIFIED, `sg_apply`) still replace them in a new campaign.
- **What pcapp does.** It plans the PC selection itself (`plan` hook), which already carries the page's `config_values` for a PC profile (they are saved in the profile's selection); it passes the plan's `switches` that start with `CFG_START_` to the program as it does the others (their values are the numbers above; none = the program's default = the original). The sf3pc.ini machine settings (`pc_only` rows) stay separate and are not switches.

## The SF3PC attach contract (10 Dec 2026; the builder is the one app for Saturn and PC)

The builder's server and page are the one app. SF3PC supplies `pcapp` (the install, profiles, the PC plan layer, Launch); the page branches on `store.platform` (`saturn` or `pc`). The two meet only here and in SF3PC's `tools/installer/pcapp/CONTRACT.md`, which wins where a name or shape differs. Tested against a stub: `tools/builder/test_pcapp_attach.py` with `tools/builder/testdata/pcapp_stub/`.

**Templates and the theme the PC reads (10 Dec 2026).** A template may carry `preset_of` (Enhanced -> `definitive`): its build is that template's, so pcapp tests `catalog.base_template(t)` (Python) or `store.templateBase(id)` (page) wherever it tested `id == 'definitive'`. The PC section offers Definitive, Enhanced and Base. `base-edition` is not a preset; it is offered on PC as well (ED1 A, 10 Dec 2026): the PC section shows Base | Definitive | Enhanced (`store.pcOffered(id)`: the templates whose base is `definitive` or `base-edition`), and pcapp refuses to launch Base on a Definitive install, so the page only offers the card. Every edition keeps every step on PC too (presets never hide a step, 11 Dec 2026). The theme manifest's `font` gains `scales`: one traced text font per device scale (`{"1": ..., "6": ...}`, `sf3text.ttf` is 2), each grid-snapped to its scale's pixel lines (`fontttf.make_ttfs`); `font.url` is unchanged.

**Attach.** At the server's start (`server.serve()`), when the environment variable `SF3PC_INSTALLER` names a folder: it goes on `sys.path`, `pcapp` is imported and `pcapp.attach(ctx)` is called once. Any failure (no import, a version pcapp refuses with `pcapp.Refused`, no `routes`) leaves the builder exactly as without it. `/api/state` says which: `platforms.pc` is `{available: false, error: "<message>"}` (error empty when the variable is not set), or `{available: true, version: 1, ...}` plus what pcapp's `state(st)` adds.

**ctx (in)**, `types.SimpleNamespace`: `version` (`server.ATTACH_VERSION`, 1), `catalog` (the module), `get_catalog`, `make_plan(selection, settings=None)`, `RUNNER`, `wording`, `renames`, `app_paths` (the module; `app_paths.theme_dir()` with no argument is the folder of the game-look theme made from the linked S3 disc, the manifest's `dir`, or None without one), `token` (below), `shutdown` (a callable that ends the server; `/api/pc/quit` uses it).

**out**, a dict (or an object with these attributes): `routes` `{path: handler}`, `plan(p, cat, selection)`, `state(st)`, `wording()` returning `{file, over, own}`, `names(selection)`, `save_selection(sel)`, `pick(kind, start, title)`, `static` (a folder).

**What the server does with it.**
- Every request under `/api/pc/` goes to `routes[path]` as `handler(method, body, query, headers) -> (status, answer)`: `method` is `'GET'` or `'POST'`, `body` the parsed JSON (None for a GET), `query` the `parse_qs` dict, `headers` the request's headers. An unknown path is 404; an exception in a handler is a 500 with its message. The builder's own Host/Origin/JSON checks run first.
- `/pc/<path>` serves a file from `static` (read only; no folder listing; anything that resolves outside the folder is 404). The page imports `/pc/js/main.js` (see "The PC page modules").
- `/api/plan`, `/api/rename` and `/api/settings` take `platform` in the body. With `'pc'`: `/api/plan` returns `plan(None, get_catalog(), selection)` and the builder's own `make_plan` is not run (pcapp plans the selection itself); `/api/rename` returns `names(selection)`; `/api/settings` hands `selection` to `save_selection(sel)` (not saved in the builder's settings), saves the other keys itself, and adds the hook's answer as `pc` in its reply. Without `platform` or with `'saturn'` nothing of pcapp runs. With `'pc'` while not attached: 409 with the reason.
- (16 Dec 2026, BT1) While a PC hook runs (`plan`, `names`, or a route under `/api/pc/`), the server marks the thread (`server.pc_call`,
  `PC_CALL`), so a `make_plan` that pcapp calls inside it (before an install) plans for the PC: the env's `platform` is `'pc'`; every other
  `make_plan` (the page's Saturn cards, `build.py`, `fitcheck`) says `'saturn'`. `catalog.plan` lists a `pc_only` item as unavailable only on a
  `'saturn'` plan, so pcapp's own `catalog.plan` calls, which name no platform, offer it. Nothing pcapp calls changes shape (no version change).
- `/api/wording` is the builder's flat map with pcapp's `own` keys merged in and, only when attached, a top-level `over` object (builder key to PC text) which the page applies only while the platform is pc. The builder's own map is never changed.
- `/api/build` stays Saturn; the PC launches through `/api/pc/launch`.
- `/api/pick`: `pickers.pick` opens the Tk dialog; when tkinter is missing it calls the hook's `pick` (its own `RuntimeError` reaches the page as the error); with no hook the message is as before.
- pcapp wraps `wording.load`, `renames.info` and `renames.casts` for its own thread. The builder therefore calls them only through their modules (`wording.load()`, `renames.info(...)`) and never keeps a reference from before the attach.

**The token.** The server makes one random token per run and puts it in `index.html` as it serves it: `<meta name="sf3-token" content="...">`. `static/js/api.js` sends it as the header `X-SF3-Token` on every POST. The server refuses a POST without it (403) before anything runs, its own routes and `/api/pc/*` alike, and passes it as `ctx.token` so pcapp checks it again. GETs need none. Anything else that POSTs to the builder server must send the header (the page's only POSTs are in api.js; the editor server is separate and has none of this).

**The environment a host sets (11 Dec 2026, fp1; 21 Dec 2026, sat1).** The Saturn build path has no fixed machine path: every folder below comes from an environment variable, or from a default that is used only when it exists on the machine. The compilers' folders and the developer's defaults are all in `tools/build_paths.py` (docs/BUILDING.md, "Where the compilers are found"). A host (SF3PC's installer, a script) that ships the build chain sets these before starting the builder or `build.py`; the child processes inherit them.

| Variable | Meaning | Default |
|---|---|---|
| `SF3_DISCS` | JSON `{scenario tag: image's .cue or first track}`: the player's discs; nothing else is read | the builder's Discs tab, else the developer's discs |
| `SF3_PATCH_FOLDER` | the translation's `Patches` folder (English files made from an original disc) | none |
| `SF3_NO_DEV_DISCS` | `1`: none of the developer's default discs or Patches folder | unset |
| `SF3_WORK` | the Work folder (extracted data, caches, state) | the main checkout's `../../Work` |
| `SF3_PROJECT` | the project folder that holds `SF3Sync`, `Work`, `Discs` (only the developer's default disc paths use it) | the main checkout's `../..` |
| `SF3SYNC_BUILDER_DATA` | the builder's settings and user mods folder | `Work\builder`, else `%APPDATA%\SF3Sync Builder` |
| `SF3_SH2_TOOLCHAIN` | the `sh2eb-elf\bin` folder of the SH-2 compiler (`SF3_TOOLCHAIN`, the older form: the folder above `sh2eb-elf\bin`) | the install's `saturn_toolchain\sh2eb-elf\bin`, else the developer's (`build_paths.THIS_PC`) |
| `SF3_M68K_TOOLCHAIN` | the `bin` folder of the m68k compiler (the sound driver) | the install's `saturn_toolchain\m68k-elf\bin`, else the developer's |
| `SF3_MINGW_BIN` | the folder of the MinGW-w64 runtime DLLs the m68k programs need on the PATH | the install's `saturn_toolchain\mingw64\bin`, else the developer's |
| `SF3PC_INSTALLER` | (set by SF3PC's front door: the setup's `installer` folder) its parent folder's `saturn_toolchain` is the install's toolchain | unset |
| `SF3_NO_DEV_TOOLCHAIN` | `1`: the developer's compiler folders are never used, only the variables and the install's folder | unset |
| `SF3_BUILD_WORK_FAST` | a folder on a fast disk for the build's temporary work folder (empty: off) | the developer's (`build_paths.FAST_WORK`) only when its parent folder exists, else the build works in its output folder |
| `SF3_CODESPACE_TMP` | scratch for the code-room measurements | `D:/SF3Sync/tmp/codespace` only when `D:/SF3Sync` exists, else `<Work>/tmp/codespace` |
| `SF3_BUILD_CACHE`, `SF3_BUILD_CACHE_MAX_MB`, `SF3_BUILD_JOBS`, `SF3_BUILD_FRESH` | the compile cache's folder (or `off`), its size limit in MB, the worker count, `1` = no cache | `<Work>/cache/build`, 1536, 6, unset |

**The version rule.** `ctx.version` is 1. A change one side must follow (a ctx field's meaning or call shape, an out key's signature, a route's method or body) raises it; an optional ctx field, a new out key or route, or a new field in an answer does not. The SF3PC pin moves only to a decomp commit whose `ATTACH_VERSION` this pcapp knows.

### The Japanese English text font (10 Dec 2026, jf1; the owner's JF1 A and JF2 A)

**What it is.** The Japanese discs' text banks carry a Latin font of their own: upright letters (capitals 11 rows against the translation's 10), on the same 12-row cell. The choice **Text Font: Japanese English** (the Core item `text-font`, Core > Translation, setting `font` = `translation` | `japanese_english`; default `translation`, which builds exactly as before) draws the game's English in them. It is made **at build time, on your machine, from your own original Japanese Scenario 3, Scenario 2 or Premium Disc**; nothing of the disc (no glyph, no font byte, no picture) is in the repository. The choice is greyed out on the page, with the reason beside it, and the plan refuses it, while no original Japanese disc (Scenario 3, Scenario 2 or the Premium Disc as the original game, not a translated image) is linked. On the Saturn only; the PC's Text Font row (Original / Smooth / Smooth pixel) is a different thing.

**The recipe** (the owner's JF3 1A and 2A, 11 Dec 2026: variant (e)). Shapes: the Japanese glyphs. The Japanese set has no `$ * = > @ [ \ ] ^ ` { | }` and no star or arrows (0x80-0x84), only solid blocks: each such record is replaced whole by the same code's record of the bank's own English font, so the translation's `$`, the closing quote `@`, the note mark `>` and the Premium Disc's star and arrows still draw; `;` and `<` (whose Japanese glyphs overlap the next letter by 6-11 px) are taken from the English font the same way. Widths: the English advances EXACTLY, so no line is longer than in the translation's font and every line breaks where it does now (some letter pairs, most of them t + a letter, sit 0-2 px closer than the Japanese font would space them). The earlier variant (c), the advance widened where the ink would touch the next glyph (lines about 6% longer, 27-39 lines over a window), is not offered by the build; `make_block(widen=True)` and `tools/text/jpfont_overflow.py --widen` keep it for comparison. The overflow check is `tools/text/jpfont_overflow.py` (`--item-text 2` measures the item descriptions after the build's item rewording).

**How the swap is done.** The block is the bank's base font, `hdr[0]` of every X5 text bank: 224 glyphs x 26 bytes (a big-endian u16 advance, then 12 rows of u16). The game reads the shapes *and* the widths from the bank in memory at `*0x00200000` (X003 `x003_char` 0x06038970, `x003_measure` 0x06039608, and the width sums of the Bestiary, Battle Preparation, Campaign select and X032), so replacing the 5,824 bytes in every English text bank is the whole change: no code, no room, not cartridge-only. `recipes.with_jp_font` makes the Japanese block from the linked disc as a file of the build and names it in `SF3_JP_FONT`; the image steps read it: `banks_build.jp_font_banks` (the all-in-one and the Standalones: each scenario's bank files before they are hashed once each, then S3's own banks and the base's) and `decomp_image` (Scenario 3). Original Japanese banks (Japanese text) are left as they are. A build record lists the setting.

**The API** (`tools/builder/jpfont.py`; standard library only; SF3PC's installer calls the same functions):
- `jp_block_from_x5(bank)` the Japanese Latin block (224 x 26 bytes) from a Japanese text bank's bytes: Scenario 2, 3 and Premium Disc banks (26-byte records, md5 a133d33a on all three) or Scenario 1's (28-byte records, the Latin letters one row lower; the other codes become gaps).
- `jp_block_from_disc(image)` the same from a Japanese disc (a .cue, a track .bin or SF3PC's installed folder); refuses a translated disc.
- `find_japanese_disc(discs)` the first linked original Japanese disc of `{slot: discs.identify()}`: `(slot, track 1)` or None.
- `make_block(jp_block, english_font, widen=False)` -> `(block, widths)`: the 5,824-byte block for a bank whose own font is `english_font`, and its 224 advance widths (codes 0x20-0xFF).
- `apply_to_bank(bank, jp_block)` the bank with the block replaced (same length); `bank_font(bank)`; `is_text_bank`, `is_english_font`.
- `apply_to_files(files, out_dir, jp_block, base_image=None)` the build's step over a `{name: path}` map (and the base image's root banks the map doesn't replace).
- `save_block(path, block)` / `load_block(path=None)` the build's file (`SF3_JP_FONT`).
Tests: `tools/builder/test_jpfont.py` (made-up fonts only).
