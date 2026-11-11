# The SF3Sync builder: a guide for players

**Status: in development, not yet released.** This guide describes the builder as it is planned and is kept up to
date as it is built. Each section says what works today and what is still planned. Last updated 11 Nov 2026: the
builder's first version (design pass 1 of several) runs.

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
| The SF3 Translation Project's patch folders (optional) | English text and art for the Japanese discs, and the translation patcher's optional items. The builder reads the folders' data directly; the patcher program isn't needed |

You only need the discs for what you build. For example, a Scenario 3 build needs only Scenario 3.

The builder checks each disc by what it is, not by its file name: the game and scenario, the product code and
version written on the disc, and whether it's the English translation's image. Today's Reference build reads the
English translation's Scenario 3 image (the one the project's tools use); later builds take the original discs plus
the translation's patch folders.

## Starting the builder

Run `builder.bat` (in the SF3Sync folder). It opens the builder in your web browser at `http://localhost:8730`. Keep
its window open while you use the builder; closing it stops the builder. Later the builder becomes one program with
its own window.

The builder has five tabs:

| Tab | What it does today |
|---|---|
| **Build** | Left: the build presets (pick one) and the mods (tick the ones you want), in folders. Middle: the chosen item: what it changes, what it needs, its own settings, what it works with. Right: your build: the limits your choices add up to (characters a save holds, disc space and more), the discs it needs, the folder the image goes to, and the Build button with the reasons it can't run yet. Bottom: the build's log. Items marked **Planned** can be ticked to plan with and to see their limits, but can't be built yet |
| **Randomizer** | Opens the randomizer's character importer. The form for making a randomized disc from here is planned |
| **Editors** | Opens the project's editors in your browser: scenes, audio, the campaign map, maps and monsters. More are planned |
| **Discs** | Where your four discs and the translation's patch folder are, and what each one is. "Find discs" looks through a folder and tells you which images are which |
| **Patch an image** | Planned: change the mods on an image the builder already made. Lists the images it has made |

Each image the builder writes gets a small note beside it (`<name>.sf3sync.json`) saying what went into it: the
preset, the mods and settings, and the discs it came from.

## What you can build

| Build | What it is | Status |
|---|---|---|
| **Definitive** (the first milestone) | one disc with the Scenario 1, 2 and 3 campaigns and the Premium Disc's content on the rebuilt engine, with the chronological cut (the heroes' stories in the order they happen), the extended item list, 100 characters with friendship, and the bug fixes and improvements you choose (below) | planned |
| **Gaidens** | four new side stories (Prelude, Aspia, Destonia, Bulzome), playable in any order. Need Scenarios 1-3; English only | planned |
| Reference (Scenario 3) | the rebuilt engine with every change off, which plays like the original disc. It's a testing tool, not something to play | **can be built** in the Build tab (from the English translation's Scenario 3 image) |

Planned targets: emulators first (Beetle Saturn / Mednafen, then SSF, Kronos, Yaba Sanshiro). A real Saturn with or
without the 4 MB RAM cartridge comes next, and a native PC version is the long-term goal. The builder will show what
each choice costs, such as how many characters a save can hold, before you build.

## Options

Each change from the original game is a **mod** you can turn on or off in the Build tab. A **preset** is a starting
point: the builder comes with **Definitive** (the recommended fixes and improvements on) and **Reference** (no
changes). Your choices are kept for each preset. Mods with no effect on your chosen build say so.

Mods available in the source code today (all on in Definitive; under Bug fixes and Premium Disc fixes):

| Option | What it changes |
|---|---|
| Fix EXP tiers | EXP from damage counts first-promotion classes as first promotions (the original used Scenarios 1-2's level boundary, so some got a second promotion's bonus) |
| Fix boss rules | the bosses' special combat rules apply only to enemies, not to party members whose class shares a boss's number (David's Commando, Unoma's Hermit) |
| Premium Disc: flyers and status effects | the Premium Disc's fix: both kinds of flying unit are immune to the effect Blizzard can cause (the original spared only one kind) |
| Premium Disc: spell 68's check | the Premium Disc's fix: that spell's effect goes through the same immunity check as the others |
| Premium Disc: Confuse levels | the Premium Disc's fix: levels 3 and 4 of the Confuse family work as level 2, not level 1 |
| Fix staff sparks | the Elbesem Staff shows a staff's hit sparks, not a sword's |

Listed in the Build tab as planned: Definitive's content (the Scenario 1 and 2 campaigns, the Premium Disc's
content, the chronological cut, the extended item list, 100 characters), widescreen, the character randomizer, and
all 54 of the translation patcher's items (English text and art, Difficulty Options and Sound Test, Bookcase Ordered,
haggling, Reserves in shops and towns, sprite fixes and more), each with what it changes and what the patcher does by
default. Also planned: the rest of the bug fixes (`BUGS_AND_FIXES.md`) and the Premium Disc's other engine
improvements.

Mod makers: each mod is a small file the builder reads; the format is `BUILDER_MODS.md`.

## Ideas and requests for the builder

Features asked for, kept here until they're planned or built:

- **The first milestone preset, Definitive Edition** (11 Nov 2026): one disc with the Scenario 1, 2 and 3 campaigns,
  the Premium Disc's content, the chronological cut (the heroes' stories in the order they happen, switching
  perspective), and whichever other patches and mods the builder offers. The item list is extended so every item of
  Scenarios 1-3 and the Premium Disc fits; the character list goes to 100, every character with friendship.
  *Pass 1: the preset and its content are in the Build tab, marked planned.*
- **A mod-manager layout:** build presets and other mods in a folder tree on the left; the selected one's details and
  per-mod options on the right; tabs for the randomizer and other functions, possibly the editors.
  *Pass 1: built (Build, Randomizer, Editors, Discs, Patch an image).*
- **A patcher too:** the builder also applies mods to images it has already built. *Pass 1: the tab describes it and
  lists the builder's images.*
- **One executable** to share, if possible. *Later: the builder is written so it can run in its own window and be
  packed as one program.*
- Design in a few passes with the user (5-6 expected). *Pass 1 done 11 Nov 2026.*

## Known limits

- Unused areas the original discs left in (developer test rooms, unfinished maps) stay on the disc as they are.
  Normal play can't reach them, and they aren't tested; some crash, as they do on the original discs.
