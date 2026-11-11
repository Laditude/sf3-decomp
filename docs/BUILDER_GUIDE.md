# The SF3Sync builder: a guide for players

**Status: in development, not yet released.** This guide describes the builder as it is planned and is kept up to
date as it is built. Each section says what works today and what is still planned. Last updated 10 Nov 2026.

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

## What you can build

| Build | What it is | Status |
|---|---|---|
| **Definitive** (one per scenario: S1, S2, S3, Premium Disc) | the scenario on the rebuilt engine, with bug fixes and improvements you choose (below) | planned: first after the rebuilt engine is complete |
| **Complete** | all scenarios on one disc. New Game lets you play one scenario, all of them back to back, or Synchronous (switching between the heroes' stories as they happen) | planned |
| **Gaidens** | four new side stories (Prelude, Aspia, Destonia, Bulzome), playable in any order. Need Scenarios 1-3; English only | planned |
| Reference (Scenario 3) | the rebuilt engine with every change off, which plays like the original disc. It's a testing tool, not something to play | in use for testing |

Planned targets: emulators first (Beetle Saturn / Mednafen, then SSF, Kronos, Yaba Sanshiro). A real Saturn with or
without the 4 MB RAM cartridge comes next, and a native PC version is the long-term goal. The builder will show what
each choice costs, such as how many characters a save can hold, before you build.

## Options

Each change from the original game is a named option you can turn on or off. A **profile** is a saved set of
options; the builder comes with **Definitive** (the recommended fixes and improvements on) and **Reference** (all
off). Options with no effect on your chosen build aren't shown.

Options available in the source code today (all on in Definitive):

| Option | What it changes |
|---|---|
| Fix EXP tiers | EXP from damage counts first-promotion classes as first promotions (the original used Scenarios 1-2's level boundary, so some got a second promotion's bonus) |
| Fix boss rules | the bosses' special combat rules apply only to enemies, not to party members whose class shares a boss's number (David's Commando, Unoma's Hermit) |
| Premium Disc: flyers and status effects | the Premium Disc's fix: both kinds of flying unit are immune to the effect Blizzard can cause (the original spared only one kind) |
| Premium Disc: spell 68's check | the Premium Disc's fix: that spell's effect goes through the same immunity check as the others |
| Premium Disc: Confuse levels | the Premium Disc's fix: levels 3 and 4 of the Confuse family work as level 2, not level 1 |
| Fix staff sparks | the Elbesem Staff shows a staff's hit sparks, not a sword's |

Planned: the rest of the bug fixes (`BUGS_AND_FIXES.md`), the Premium Disc's other engine improvements, the
translation patcher's optional items (Difficulty Options and Sound Test, Bookcase Ordered, haggling, Reserves in
shops and towns, sprite fixes and more), widescreen, and the character randomizer.

## Ideas and requests for the builder

Features asked for, kept here until they're planned or built:

- (none yet)

## Known limits

- Unused areas the original discs left in (developer test rooms, unfinished maps) stay on the disc as they are.
  Normal play can't reach them, and they aren't tested; some crash, as they do on the original discs.
