# Builder mods: the manifest format

**Terms (13 Nov 2026; see `BUILDER_GUIDE.md`, Terms):** a *template* is a preselection of mods (once edition, preset); *Base* is the untouched
original (once the Reference template); a mod's own `settings` are shown as *Options*; a mod's `switches` (once `options`) are the engine's
`OPT_` build switches; *presets* are the `decomp/presets/*.txt` switch lists (once profiles). Old names are still read.

The builder (`tools/builder/`, `builder.bat`; the player's guide is `BUILDER_GUIDE.md`) shows templates and mods from a
**catalog**: one small JSON file per template or mod, in a folder tree. This is format 2 (11 Nov 2026, design pass 2;
format 1, from pass 1, is still read). The catalog is data: adding a mod, renaming a folder or changing a template's
defaults needs no code change.

Check every manifest after editing:

    python -I tools/builder/catalog.py --check      (--tree prints the tree as the app shows it)

The app reads the catalog again whenever a manifest changes, so a running builder shows edits on its next refresh.

## Where the display text lives (15 Nov 2026)

**The words the player reads are not in the catalog's JSON.** The project's own items and folders have their text in one
file, `tools/builder/text/wording.xlsx` (sheet "Wording": Key, Where, Text, Notes), together with every label, button and
message of the builder. The JSON holds the data: id, kind, status, discs, switches, requires, limits' numbers, settings'
types and defaults, and so on. `catalog.load()` fills the text in from the file before it checks the item, so the check
sees the merged item. The keys:

| Key | The text |
|---|---|
| `item.<id>.name`, `.summary`, `.description`, `.notes` | one cell each; a blank line starts a new paragraph of the description |
| `item.<id>.changes`, `.known_issues` | one line per entry |
| `item.<id>.target_notes.<target>` | a target's note (`none`, `cart`, `emulator`) |
| `item.<id>.auto_when` | an Extension's `auto.when` |
| `item.<id>.setting.<setting id>.label`, `.help`, `.choice.<value>` | an Option's label, help and each choice's label |
| `item.<id>.limit.<limit id>.label`, `.note`, `.text` | a limit's words |
| `folder.<path>.name`, `.description` | a folder's name and text; the path is its folder names from the catalog root, joined by dots (`folder.core.bug-fixes.name`) |

A script or tool that adds an item writes its text with `wording.set_text(key, where, text)` (`tools/builder/wording.py`),
not into the JSON; `catalog.py --check` reports display fields left in a project item's JSON. `python tools/builder/wording.py check`
lists keys the catalog or the code needs that the file lacks, keys nothing uses and empty texts; `python tools/builder/wording.py dump`
rewrites `tools/builder/text/wording.txt`, the sorted Key and Text mirror kept for readable git diffs (commit both after an edit).

**A player's own mod is the exception:** its `mod.json` (in the mods folder) keeps its text in itself, as the tables below show,
and it is not in the wording file. Everything below that says `name`, `summary`, `description`, `changes`, `label`,
`help` or `note` describes the field a player's mod writes; for a project item the same words are the keys above.

## Where manifests live

| Folder | What |
|---|---|
| `tools/builder/catalog/` | the project's templates and mods (shipped with the builder) |
| `<data folder>/mods/` | the player's own mods, shown with a "Yours" badge. The data folder is `Work/builder` when the builder runs from the repo, else `%APPDATA%\SF3Sync Builder` (`SF3SYNC_BUILDER_DATA` overrides it) |

Each folder under `catalog/` is a folder of the tree. A `folder.json` in it names and places it:

```json
{ "order": 10, "section": true, "collapsed": true, "locked": true }          (its name and description: folder.core.name and .description in wording.xlsx)
```

| Field | Meaning |
|---|---|
| `name` | what the tree shows (default: the folder's own name, dashes become spaces). The project's folders keep it in `wording.xlsx` (`folder.<path>.name`), not in `folder.json` |
| `order` | sorts folders (lower first, default 50). On a top-level section it is also the **load order**: sections are ranked by it |
| `section` | true on a top-level folder that is a section (Core, Gaiden, Sync, Characters, Packages, Mods, Tweaks). A section's place among the sections (1, 2, ...) is its load-order number, shown in the tree and used by the plan. A top-level folder that is not a section (Templates; `"load": false` also keeps one out) is not loaded; the check reports a mod outside a section (a player's mod outside one goes under Mods) |
| `package` | true on a folder that is a package: a group of mods that belong together inside a section (Randomizers, Difficulty, Expanded Blacksmith, Item Additions, Graphics, Debug). Shown as a "Package" badge |
| `collapsed` | the folder starts closed (Core, Bug fixes). A player's own open/closed choices are kept |
| `locked` | everything under the folder is **Core**: on in every template that can take it, and the player can't switch it off. The plan puts these items in `locked`/`core`; an item's Options can still be changed. A template excludes a Core item with `excludes` (a single-scenario Definitive Edition leaves out other scenarios' campaigns). **Per folder, the deepest `locked` wins** (14 Nov 2026): a folder under Core with `"locked": false` (Quality of life) is **optional Core**: its items are on by default (`m.optional_core`, plan `optional_core`), the player can switch each off (the selection's `disabled` list; `plan()` leaves them out; the plan's `optional_off` lists them), and `template_switches()` counts them as on. Base (accepts nothing) has none. Deselect All turns them off too |
| `developer` | true makes it a developer folder, shown only when the player turns on "Show developer items" (Debug) |
| `description` | text under the folder's name (the project's folders: `folder.<path>.description` in `wording.xlsx`) |

A folder with a `folder.json` shows even with nothing in it ("Nothing here yet": Mods, Sync / Characters). Every other `.json` file in the tree is a manifest.

The tree today, top to bottom (this is also the default load order): **Templates** (with the single-scenario Definitive Editions inside, in the folder `templates/definitive-single`), then
**Core** (1: Campaigns (the chronological cut last), Translation, Unification, Bug fixes (Unpromoted Classes among them), Quality of life (unlocked)), **Gaiden** (2),
**Sync** (3, with a Characters package), **Characters** (4), **Packages** (5: Randomizers, Difficulty, Expanded
Blacksmith, Item Additions), **Mods** (6, empty) and **Tweaks** (7: Headquarters, Sound, Graphics, Debug).
The disk folders carry the same names (`core/bug-fixes/`, `packages/expanded-blacksmith/` ...); moving a manifest
between folders changes only where it shows, never its id. Where an item comes from is not a folder: it is the
badge (`source`, below), so a Premium Disc fix sits among the bug fixes.

**Core and Extensions (13 Nov 2026; Extensions hidden 14 Nov).** Extensions stay in the catalog and the plan (and the build record) but are hidden from the Mods step's tree and counts: they switch on as needed, and the reason shows in the details of the mod that needs one and in the Review step's limits. Core's items need no listing in a template: `plan()` puts every mod in a locked
folder on when the template can take it (it is not in the template's `excludes`, its `applies_to` suits the template's
scenarios, it is linked, and the template does not accept `none`: Base turns nothing on). A Core mod for a disc
(`needs_linked: "S1"` ...) or for the translation patch folder (`needs_linked: "patch"`) shows, and is on, only
when that disc or the folder is linked on the Discs tab; the plan lists the others in `not_linked` and the tree leaves
them out. An **Extension** is a Core mod with an `auto` rule (a capacity extension, such as the extended item list): it is
never switched by the player. `plan()` turns on exactly the Extensions that something on needs and says why in `plan.auto`
(`{id: "on because Item Additions adds items"}`, shown in the tree and the details). Something needs one when it names it in
`needs_extensions`, or adds what the Extension's `auto.adds` watches (`items`, `characters`, `specials`; a mod says `adds: ["items"]`, and
`adds_characters` counts as adding characters). If a template excludes an Extension a mod needs, the plan reports a problem.

## A mod

```json
{
  "format": 2,
  "id": "fix-exp-tiers",
  "kind": "mod",
  "status": "available",
  "discs": ["S3"],
  "switches": ["FIX_EXP_TIERS"],
  "source": {"type": "decomp-option", "item": "FIX_EXP_TIERS"}
}
```

| Field | Type | Meaning |
|---|---|---|
| `format` | 1 or 2 | the manifest's format. Format 2 adds `files`, `built_in`, `target_notes` and the template fields below |
| `id` | text | unique: lowercase letters, digits and dashes (`tp-bookcase-ordered`) |
| `kind` | `mod` / `template` | default `mod`. A template is a preselection of mods (below). `preset` and `edition` are the old names of `template`: still read, never written |
| `name` | text | what the player sees (a project item: `item.<id>.name` in `wording.xlsx`; the example above holds no text for that reason) |
| `category` | list of text | the folder path the item shows under. Optional: by default its folders' names (a player's mod with none shows under "Player mods"). The check warns when it differs from the folders |
| `summary` | text | one line, shown under the name and as the tree's tooltip |
| `description` | text, or a list of paragraphs | the details pane's text |
| `changes` | list of text | "What it changes", in plain words |
| `status` | `available` / `planned` | available: it exists and works in the source. Planned: shown and selectable (so players can plan and see limits), but a build with it can't start |
| `built_in` | true / false | the rebuilt engine already does this. Shown as "Built in": locked on, greyed, never part of the plan. Used for the patcher items the engine makes redundant |
| `discs` | list of `S1` `S2` `S3` `PD` | discs the build needs when this is on |
| `disc_forms` | {disc: `original` / `translated` / `either`} | which form of a disc it needs (default `either`). The strictest choice wins; an original-versus-translated clash is reported |
| `applies_to` | list of discs | the scenarios whose content it changes. A template that holds none of them (a single-scenario Definitive Edition) doesn't offer it; in Definitive and Enhanced, with none of them in the build, the player is told it has no effect |
| `patch_data` | true / false | it needs the SF3 Translation Project's patch folder (Discs tab) |
| `switches` | list of names | the build switches it turns on: names `decomp/include/options.h` defines (without `OPT_`); the check refuses unknown names. They show only under "For mod makers". `options` is the old name of this field: still read as a synonym, never written |
| `off_switches` | list of names | (23 Nov 2026) build switches the build turns on while this item is **off**, in every template that takes mods (never in Base) and can take the item (`catalog.off_switches`, `build_switches`): for an item that keeps original code which every changed build otherwise leaves out. The first: the Tweak `retail-debug-mode` with `STRIP_DEBUG` (the user, 23 Nov 2026: "strip debug by default, but it would be a Tweak the user can enable if desired"). Shown under "For mod makers" as "Build switches while off"; the check refuses unknown names; code space counts them with what always keeps its place |
| `setting_switches` | object | a **valued switch** from a choice setting (15 Nov 2026): `{"speed": {"switch": "ENEMY_MOVE_SPEED", "values": {"x1": 1, "x1_5": 2, "x2": 3, "x3": 4, "instant": 5}}}` (the example item, enemy-movement-speed, has been build-time only since 30 Nov 2026, round 62 follow-up: no options page row; its values are now 1-5, 0 off)``: the setting (a `choice` of this item) names a switch of `options.h` whose value is a number the C tests (`#if OPT_ENEMY_MOVE_SPEED == 5`); `values` gives every choice a whole number. The plan's `switches` then holds `NAME=N` for the chosen value (`catalog.item_switches`); 0 is the switch's default and leaves it out, so the default build is the same as with no switch. Everything that builds with switches takes `NAME=N`: `recipes.sw_flags` (`-DOPT_NAME=N`, scenes and effect blocks), the preset file the module build reads (one `NAME=N` line), `build_modules.py --preset` / `--opt NAME=N`, `hybrid.py` `options()`; the option index and the builds look the switch up by `NAME`. The first: `enemy-movement-speed` |
| `settings` | list | the mod's own settings, shown to users as **Options** (the field keeps the name `settings` so it doesn't swap meaning with the old `options`), below |
| `requires` | list of ids | mods that must be on with it; the player gets a "Turn on" button |
| `needs_extensions` | list of ids | Extensions (Core mods with `auto`) this mod needs. The plan turns them on, with this mod as the reason. Campaigns need the extended item list this way |
| `adds` | list of `items` / `characters` / `specials` | what the mod adds. An Extension whose `auto.adds` names it turns on when this mod is on (a mod that adds items turns on the extended item list, one that adds specials past 255 the extended specials list; `adds_characters` already counts as `characters`) |
| `with_mods` | list of ids | a Menu row (Features > Menu): the mods it serves. The row is on, and fixed, while any of them is on (as a Framework item is, with the mod as the reason); with none on it is an ordinary tickable row. The Config page (`data/config_rows.json`) shows the row either way. (22 Dec 2026, EF1) Also an item that a mod turns on with it: Sprite Resize Fix names Sprite Portraits. While the mod is on the item is on and fixed (in the Base edition too, where it starts off), the reason "on because Sprite Portraits needs it"; a Core item the template already has on keeps Core's lock and reason. Unlike `requires` (a "Turn on" button), nothing is left to the player |
| `auto` | {when, adds} | marks an **Extension** (in Core only): `when` says in plain words when it is needed (shown in the details), `adds` (optional) is `items`, `characters` or `specials`. Extensions can also be needed by name through `needs_extensions` |
| `needs_linked` | `S1` `S2` `S3` `PD` / `patch` | the mod shows and is on only when that disc, or the translation patch folder, is linked (Discs tab) |
| `text_choice` | a setting id | the player picks the text of the discs in `applies_to` (17 Nov 2026, the user, for the Premium Disc Standalone: "player picks in builder"): the id of this item's `choice` setting whose choices are `translation` and `japanese`. Japanese needs the original Japanese disc and counts as Japanese text in the plan (the 4 MB cartridge, as any changed build with Japanese text); the translation needs the translated image or the patch folder. The one user: `pd-text`, included by `definitive-pd` and excluded by `definitive` and `enhanced` |
| `multi_campaign` | true / false | only in a template with more than one scenario (the chronological cut) |
| `conflicts` | list of ids | mods it can't be used with (either side may list the other); the player gets a "Turn off" button for the side they can change |
| `adds_characters` | whole number, 1 to 66 | a character mod: how many characters it adds to the force (the cast is 60 plus the chosen mods' numbers, at most 126; see Limits and targets) |
| `guest_characters` | {guest: engine id} | (26 Nov 2026, changed 3 Dec 2026, round 84 DK1) the battle guests the mod adds to the force as a character of its own: `domaric`, `rogan`, `melinda`, `donhort`, `kahn`, each the engine id (0-126, not 60) of its character. Each guest has its control Tweak (Control Domaric, Rogan, Melinda, Donhort, Kahn): the user, 3 Dec 2026: "If the player also installs the relevant character mod, that mod would need to prevent its related Tweak switch from turning on." So a mod naming a guest and that guest's Tweak can't both be on: the plan gives a problem on the Tweak ("can't be used with" the mod, with a Turn off) and the build stops. (Round 37 stays: the mod's character is a full member while the game deploys it as a guest, the build sets `GUEST_CHAR_<GUEST>` = id + 1 whenever the mod is on, whether or not the Tweak was wanted; two mods naming one guest are a conflict too.) The id is kept in the manifest for the stable mod ids; the Tweak check uses only the guest's name. Test: `tools/builder/test_guest_characters.py` (SYNTHETIC manifests) |
| `limits` | list | what it changes in the limits summary, below |
| `target_notes` | {target: text} | a warning shown when the mod is on and the build's target is that one (`none`, `cart`, `emulator`) |
| `known_issues` | list of text | plain-words issues this mod brings (a glitch, a limit it hits). The build summary lists them for every mod that is on, and the build record keeps them |
| `files` | list | data files (format 2, player mods): below |
| `notes` | text | a highlighted note |
| `source` | {type, item, default_on, badge} | where it comes from: `decomp-option` (item = the option), `translation-patcher` (item = the patcher's folder name, which the patch folder check looks for; default_on = the patcher's own default), `project`. `badge` is the small label in the tree: by default "SF3Sync", or "Translation patcher" for the patcher; the Premium Disc's fixes set "Premium Disc" |
| `developer` | true / false | a developer item (also true for everything in a developer folder). Base is one |
| `order` | number | sorts items in a folder (default 50, then by name) |
| `author`, `version` | text | for player-made mods |
| `x-...` | anything | custom fields; any other unknown field is reported. The catalog uses `x-type` (the user's grouping word for an item, such as Interface or Blacksmith), `x-patcher-items` (the patcher's names when one item stands for several) and `x-optional-disc` (an optional disc the builder's fixed disc list can't take yet) |

### Settings

Each setting: `{"id", "label", "type", "default", "help"}` and, by type:

| Type | Control | Extra fields |
|---|---|---|
| `bool` | a switch | |
| `choice` | radio buttons (up to 4 choices), else a list | `choices`: [{`value`, `label`}] |
| `int` | a number | `min`, `max` |
| `seed` | a number with a "New seed" button | `min`, `max` |
| `text` | a text field | |
| `folder` | a path with Browse | |

The player's values are saved with their choices and go into the build plan (`plan.settings[id]`); a value that
doesn't fit (a choice not listed, a number out of range) falls back to the default.

### Limits and targets

The player picks a **target** for the build: `none` (a Saturn without the 4 MB RAM cartridge), `cart` (with it) or
`emulator`. The limits summary ("Your build") starts from the template's `limits`, applies each mod's, then measures
against the target's budget. Budgets are in `catalog.py` (`TARGETS`), from `SAVE_FORMAT.md` section 0 and
`SAVES_AND_CAPACITY.md`:

| Target | Spare main memory | One save goes to |
|---|---|---|
| `none` | about 20,480 bytes (estimate: the zero-block audit) | the player's choice: internal memory (29,548 bytes) or an external backup cartridge (512 KB) |
| `cart` | the same plus the cartridge's 4,194,304 bytes | internal memory only (the cartridge keeps no saves) |
| `emulator` | as `cart` (the emulator's cartridge option on) | the player's choice, as `none` |

**Where saves go.** Save size is a limit like RAM. Each target allows some **save targets** (`SAVE_TARGETS` in
`catalog.py`): `internal` (the Saturn's internal memory, 29,548 bytes) or `external` (a backup cartridge, 512 KB,
about 524,288 bytes: an estimate). `none` and `emulator` allow both; `cart` only `internal`, because the RAM
cartridge fills the one slot and keeps no saves. The player picks one under "Saves to" (the selection's
`save_target`; a template's `save_target` is where it starts, default `internal`). The `save` limit is measured
against it, a "Saves to" row says whether the save fits internal memory or needs the external cartridge, and a save
over the chosen budget is a problem (with a "Use external backup cartridge" button where the target allows it).
The plan returns `save_target`, `save_targets`, `fits_internal` and `needs_backup`.

Limit entries:

```json
"limits": [
  {"id": "disc", "add": 110},
  {"id": "items", "text": "Every item of all four discs"}
]
```

`set` replaces the value, `add` adds to it; `max`, `text`, `note`, `unit`, `label` and `estimate` (shown as "about")
replace the entry's. The ids `ram` (spare main memory used) and `save` (bytes of the biggest save) take their `max`
from the target; the builder adds the "4 MB RAM cartridge" row itself (not used / needed / not needed). A value above
its max is an error the Build button names; a `ram` over the target's budget offers "Use 4 MB RAM cartridge".

**Characters have no fixed count.** The cast is the original 60 plus what the chosen mods add: each character mod
declares `adds_characters` (one character, or the number it brings), and the list grows to fit. The builder then
works out the characters, save and RAM entries itself with the formulas of `SAVE_FORMAT.md` section 0 (a fixed 93-byte
record per character, battle saves always carrying 60 enemy slots: field save = 3,396 + N/2 + N(N-1)/2 + 93 N, battle
save = that + 60 x 176; 100 characters: 17,696 and 28,256 bytes, 126: 23,052 and 33,612). It says plainly what the
cast costs (main memory, the biggest save, whether it fits the internal memory or needs the external backup
cartridge, whether the 4 MB RAM cartridge is needed) and warns when a no-cartridge build spends a quarter or more of
the spare memory. The engine holds up to **126** characters (unit ids are one byte; more would need two-byte ids, a
later Enhanced or PC change): the plan returns `characters` ({base, added, total, max, mods}), and a total above 126
is a blocking problem. The save entry is the biggest save; whether it fits the chosen save target is the builder's
check. Player mods can't bring calculators (no code); they use `set`, `add` and `adds_characters`.

A template's entry is `{"id", "label", "value", "max", "unit", "note"}`, `{"id", "label", "text"}` for a fact without a
number, or `"from_disc": "S3"` for the size of the player's disc in MiB. Figures from a design not yet built are
`"estimate": true`.

## A template

A template is a starting point: the mods it always includes, the ones it starts with, the target it is for, and how
it's built.

```json
{
  "format": 2, "id": "definitive-s1", "kind": "template", "name": "Definitive Standalone: Scenario One", "status": "planned",
  "discs": ["S1", "S3"], "scenarios": ["S1"], "standalone_of": "definitive", "accepts": "all",
  "excludes": ["chronological-cut", "sync-battles"], "fixed_cast": true,
  "targets": ["none"], "target": "none", "includes": [], "defaults": [],
  "recipe": "definitive-s1", "output_name": "SF3Sync Definitive Standalone (Scenario 1)",
  "limits": [{"id": "save", "label": "Save size", "value": 24344, "unit": "bytes"}]
}
```

| Field | Meaning |
|---|---|
| `includes` | mods always on with this template (locked in the tree) that are not Core. Core items are never listed: they are always on |
| `defaults` | non-Core mods on when the player first picks the template; they can turn them off. The player's choices (and target) are kept per template |
| `default` | true on the template the builder opens on (Definitive). Without one, the first template that isn't a developer item |
| `accepts` | `all` (any mod can be added) or `none` (the template keeps the original game) |
| `scenarios` | the scenarios the disc holds (default: `discs`). A mod whose `applies_to` names none of them is hidden ("doesn't suit") |
| `setting_ranges` | `{mod id: {setting: {min, max}}}`: narrows a mod's setting range for this template (no template uses it today: character capacity is no longer a setting). The plan returns it; the form and the clamp use it |
| `fixed_cast` | true on a template that keeps the original 60 characters (the single-scenario Definitive Editions): mods with `adds_characters` aren't offered |
| `save_target` | where saves go when the player hasn't chosen: `internal` (default) or `external` |
| `excludes` | mod ids this template doesn't take (a single-scenario Definitive Edition leaves out the chronological cut, the Gaidens ...). Hidden with a note, and a "Show them" link. The other scenarios' campaigns need no entry: each campaign's `applies_to` names its own scenario |
| `standalone_of` | on a single-scenario template: the all-in-one template it is the standalone of (`definitive`). The standalone is that template's campaign for its scenario (16 Nov 2026, the user: "the standalones are the same exact experience as that specific campaign on the Definitive Edition Synchronology disc"): its campaign item, the Extensions the campaign needs (`needs_extensions`), the fixes and quality of life that apply to it. Nothing is listed twice: the catalog check (`catalog.standalone_problems`) compares the template's default switches (`template_switches`, Extensions included) with its campaign's on the all-in-one template (`campaign_of`: that template narrowed to the scenario) and reports a difference |
| `targets`, `target` | the targets the template is built for (default: all three) and the one it starts on |
| `recipe` | how it's built: a name in `tools/builder/recipes.py`. A template whose recipe isn't there shows as one the builder can't make yet |
| `output_name` | the image's name (`<output folder>/<output_name>.cue`) |
| `limits` | the limits summary's starting entries |

The other mod fields (`discs`, `disc_forms`, `summary`, `description`, `changes`, `developer`) work as for a mod.

The project's templates are in `tools/builder/catalog/templates/` (once `editions/`; a folder of that old name in a player's data is still read, as Templates). The Base template is the id `base` with the recipe `s3-base` (once `reference` and `s3-reference`: both old names still work).

### The templates today

| Template | What | Target | Status |
|---|---|---|---|
| Definitive Standalone: Scenario One, Two, Three, Premium Disc (one per scenario: S1, S2, S3, PD; formerly the Complete templates `complete-s1` ... `complete-pd`) | that scenario's campaign as the Definitive has it (`standalone_of`), on the rebuilt S3 engine: its campaign item and the Extensions it needs (S1, S2: the Extended specials list with the Definitive's numbers, the extended item list), fixes and quality of life on by default, only mods that suit it; the original 60 characters and save, so it runs without the cartridge | No cartridge | planned |
| Definitive (the default) | S1-S3 and the PD on one disc, for real hardware too; the chronological cut is always in (Core); character mods are extras (up to the engine's 126), with warnings | all three, starts on No cartridge | planned |
| Enhanced | for emulators: Definitive with widescreen on to start, for the largest casts | Emulator | planned |
| Base (Scenario 3) | the engine with every change off | No cartridge | builds |

## Player mods (format 2)

A player's mod may bring **switches** (`switches`), its own **Options** (`settings`) and **data files** (`files`). It
may not bring code: no programs, scripts or source files. The check refuses a mod whose folder holds one
(`.exe .dll .bat .cmd .ps1 .vbs .js .py .sh .jar .c .h .s .asm ...`, `CODE_EXT` in `catalog.py`).

A mod with data files lives in its own folder under `<data folder>/mods/`, with the manifest named `mod.json`:

    mods/cheaper-shops/mod.json
    mods/cheaper-shops/data/prices.csv

(`Work/builder/mods/cheaper-shops` is a worked example.) Without `mod.json` a manifest can sit anywhere under `mods/`
and its `files` are found next to it.

```json
"files": [
  {"path": "data/prices.csv", "category": "tables", "action": "replaces", "what": "the shop price table (item, price)"}
]
```

| Field | Meaning |
|---|---|
| `path` | the file in the mod's folder: forward slashes, no `..`, not absolute, up to 64 MiB, not code |
| `category` | what kind of data: `text` (script and menu text), `names`, `tables` (stats, prices, items), `portraits`, `art`, `sprites`, `models`, `music`, `sounds`, `maps` |
| `action` | `replaces` (default), `adds` or `changes` (below) |
| `what` | in plain words, what it replaces, adds or changes (shown to the player) |

`changes` (16 Dec 2026, the data editor's edit sets: `docs/DATA_EDITOR.md`) is for `tables` only: the file is
`tables/<table>.csv`, override rows for one merged table (`Work/data/merged/<table>.csv`) in the form of
`data/overrides/<table>.csv`: a `sf3sync_id` column, the columns it changes (a scenario's own value as
`<column>@S1`/`@S2`/`@S3`/`@PD`), a `note`. An empty cell leaves the table's value. The check
(`catalog.table_changes_problems`, the rules of `tools/data/merge.py` `override_problems`) refuses another category,
another path, a table that isn't merged, a column the table doesn't have, a derived (info) column (other than the project's
text, `name` and `description`) and the disc's own id. The rows apply after `data/overrides`, then each mod's in load order
(`merge.apply_sets`): a cell a later mod changes again takes the later value, the build's report names whose value it
replaced, and the Mods step shows the same as a note before the build (`recipes.table_notes`). A builder older than R8 has
no `changes` and refuses such a mod (its check: "action is replaces or adds").

What a build applies (16 Dec 2026, `tools/data/table_pass.py`; `docs/DATA_TABLES.md` §6): only the cells the mods change,
over the build's own rows with `data/overrides`. Applied today: `tables/items.csv` (the item rows: X002's table, found
from the build's map, and the banks' rows 0x12C-0x13D). Not applied yet: the other tables, an item's `name` and
`description`, a scenario's own value (`<column>@S1` ...), new entries. A mod that has any of those is shown on the Mods
step with "not applied in builds yet" and the build is refused (`recipes.edit_set_issues`), as is a value outside its
column's range. An edit set's shop lists are built in too: the file `tables/shop_inventories.csv` with the action
`replaces` (`docs/DATA_EDITOR.md`, Builds).

The check (`catalog.py --check`, and the app's problem list) reports: `files` in a format 1 manifest, an unknown
category or action, a missing `what`, a path outside the folder, a file that isn't there, a file that is too big, a
code file listed or anywhere in the mod's folder. The build plan lists the files of the mods that are on
(`plan.files`); applying them to an image is part of the recipes, not built yet.

## The build plan and the build record

The server turns a selection (`{template, enabled, settings, target}`; `preset` and `edition` are read as `template`, and the id `reference` as `base`) into a plan (`catalog.plan()`): the mods on,
problems (requirements, conflicts, planned items, discs, warnings for the target), the discs and their state, the
limits, the build switches (the union of the mods' `switches`: what a preset file lists today,
`decomp/presets/*.txt`), the mods the template can't take (`unavailable`), the built-in ones, the data files, and the
reasons the Build button can't run. `on` is in load order (the section's number: Core, Gaiden, Sync, Characters, Packages,
Mods, Tweaks; the choice order within a section); `load_order` gives each mod's number, `sections` the names, `core` the Core
mods on, `auto` the Extensions that turned on with their reasons, `auto_off` (17 Nov 2026) the Core quality-of-life items that are off by themselves because a requirement isn't chosen, with the reason (`catalog.unmet_optional`: Bestiary Trackers without the HQ Bestiary, so no default plan has a blocking problem; it comes back on with the requirement; `default_on` and `template_switches` leave them out the same way), `not_linked` the Core entries whose disc or patch folder isn't linked. Problem levels are `bad` (stops the build), `warn` and `info`. A problem about a requirement or a conflict also names the other side (`other`) and carries a technical line (`tech`), which the Mods step shows on hover beside the plain text. A finished image
gets a build record beside its `.cue`, `<name>.sf3sync.json`: the template, target, mods, switches, options (the mods' `settings`) and the
identity of each disc it came from. The Discs tab recognises the builder's images by it, and Patch an image starts
from it.

**The record's `build` (26 Nov 2026, SF3PC's request 21; `recipes.build_facts`).** Where the image's code came from, so a
reader (SF3PC's `m3/tools/image_units.py`) needn't work it out from the work folder's files and banks_build's rules:
- `commit`: HEAD of the repository the builder ran from; `changed`: the tracked files under decomp/, tools/, emu/, data/
  that differ from it (the build copies the working tree; at most 50); `decomp_sha1`: the copy's decomp/ (the C compiled);
  every recipe writes these (the S3 recipes these only, for now). `commit_from` (26 Nov 2026): `git`, or for a builder run
  from an export (`git archive`, no .git) `COMMIT` (tools/builder/COMMIT, which git archive fills in: .gitattributes
  export-subst) or `.commit` (the export root's stamp, as SF3PC's nightly_pc.py writes it); git counts only when its top
  level is the builder's repository (an export inside another checkout takes its stamp);
- the scenario layer's recipes (Definitive Standalone S1 / S2, the all-in-one) and the nightly's PD Standalone add the image
  step's `image_files.json` (`banks_build.image_files`, beside its image.txt): `banks` (the work folder's banks/,
  absolute; `banks_rel` from the record's folder), `scenario`, `base_cflags` (hybrid.py's own flags), `stages` {folder
  under banks: {`flags` on top of base_cflags, `from` cflags.txt or flags.txt}} and `files` {name on the image (the
  all-in-one: `S1/<name>` in a scenario's directory): `stage`, `layout` (`relinked`: the functions laid out afresh, `map`
  gives each one's address; `packed`: the original's addresses; `linked`: an overlay's link map; `driver`: SOUND.ENV;
  `disc`: the PD's own effect blocks, re-pointed), `build` (the build's file), `changed_after` (the bank or link step's copy
  when it changed words after the build: the scenarios' module builds, X002's item rows, S1's cartridge words), `sha1`,
  `map`, `map_sha1`, `digest` (flags, layout, map)}. The port's and the disc's data files are not listed. (26 Nov 2026)
  `sha1` is of the file's bytes on the image: a file a step on the image changed after its files were written (S1's
  space step: the voice table of the five HQ scene files `_SS01CD`, `_SS01DC`, `_SS01E7`, `_SS01FB`, `_SS01FD`, 18
  bytes each; the all-in-one's space passes) has its image bytes kept as `images/<name>/after_image_step/<file>`, which
  `changed_after` names, and `image_step` says which step.
- The stages' exact flags: each stage whose flags are more than its switches writes `cflags.txt` beside its stamp: the
  relink (with X002's start scenes, BANK_TITLE_SCENE / the PD's two), cart1st / high1st (BANK_DIR_ON_CART / BANK_DIR_HIGH),
  the layer (its file ids, BANK_BOOT, BANK_BUFFER_BYTES, -mrelax), the HQ Bestiary overlay (bestiary_build.py: the switches,
  OPT_HQ_BESTIARY, the two module places; its link map is `bankfiles/bestiary/bestiary.map`), EFFECT.BIN's rebuilt blocks
  (`blocks.txt`), SOUND.ENV, the all-in-one's Campaign select and S3 switch scenes. The scene builds' flags are their
  `flags.txt` (the cached builds keep it).
- `data_words` in the relink manifest (banks_build.DATA_WORDS): words the relink lists as naming the middle of a C function
  that are data the original reads as such (1ST 0x0600AC64 in sgl_atan2's table, X013 0x06086D14 in x013_weapon_table's):
  left as they are, listed with their reader instead of under `middle`.

**Switches in a build (13 Nov 2026).** `tools/decomp/option_index.py` lists, per switch, the engine modules and, per disc,
the scene files whose C tests it (`python -I tools/decomp/option_index.py [OPTION]`; cached by the C files' hashes in
`Work/builder/option_index.json`). `catalog.py --check` reports an item whose switch no C tests ("changes nothing").
`recipes.build_with_switches` (once `build_with_options`) then rebuilds only what the chosen switches touch: the engine modules
(`build_modules.py --preset`, once `--profile`, merged over the packed ones) and, per disc, the scene files (`scenes.py build --disc D`
with `SCENES_OUT` in the job's folder, `SCENES_PACK=1`, `HYBRID_EXTRA_CFLAGS=-DOPT_<NAME>=1 ...`). A rebuilt scene
file must keep every function in C; if one stays original the build stops, naming the switch and the file. The rebuilt
files are kept in `Work/builder/scene_cache` by (the file's C, the switches it tests that are on, the headers and
scene libraries, the original), so the next build with the same choices reuses them; `decomp_image.py --scenes DIR`
lays them over the project's relinked or packed scene set. With no switch on, nothing is rebuilt and the set is the
project's. The build record lists `switches` (once `options`) and `scene_files_rebuilt`. `banks_build.py` no longer has a fixed flag
list: `--switches NAME,NAME` (once `--options`; the builder's choices) or, without it, the scenario's single-scenario Definitive template's locked mods and
defaults from the catalog (`BANKS_OPT_FLAGS` still overrides for tests); Base passes none. Only the S3 image is
written by the builder today; the other discs' scene files are rebuilt by the same function when their recipes exist.

**Hardware readiness (`plan.hardware`).** No hardware testing is possible, so the verdict comes from what the plan tracks:
the target, the memory a build needs (none, or the 4 MB cartridge: a build that keeps the original Japanese text and
changes the game needs it, Q49), the save size against the internal memory and the backup cartridge (the RAM
cartridge and a backup cartridge both need the Saturn's one slot), the image size against a 74-minute (650 MiB) and an
80-minute (703 MiB) CD-R, and the region. The image size is the plan's `disc` limit; without one, an estimate from
`docs/DISC_BUDGET.md` (the discs' files, at most 540 MiB), marked as an estimate. The result is "Runs on a Saturn with:
..." or "Emulator only, because: ...", plus a list of details, shown beside the limits. What is emulator-only today sits
in one table, `EMULATOR_ONLY` in `catalog.py` (the cartridge: its bus set-up for real hardware isn't done yet; the
emulator target): delete a row when hardware support lands.

**Code space (`plan.code_space`, 16 Nov 2026).** Each engine module (1ST, the X modules, the libraries) and each
EFFECT.BIN block a switch touches has fixed room for its C in the packed build (`hybrid.py --pack --pack-keep`).
`tools/decomp/codespace.py` measures it by building (no switch, each switch alone, each value of a valued switch, each
pair of switches that change one function) into `tools/builder/data/codespace.json`, shipped with the builder; `--check`
lists the units whose C, included headers or build tools changed since. `tools/builder/codespace.py` estimates a choice:
each function's measured size changes added up and corrected by the pairs, then hybrid.py's own placement (`pack_slots`,
--pack-keep's rule) run on them; a unit has no room when a function carrying switch code finds no place. `plan.code_space`
is `{measured, estimate, made, stale: [units], units: [{id, name, kind, touched, fits, taken, spare, room, free, largest,
fill, switches, unknown, need, stuck, by: [item ids adding code to it], advice}]}` (fullest touched first); `taken` is what
the switches take of `spare`, the free bytes with no switch on. For a unit with no room the plan adds a `warn` issue
(`codespace: <unit>`) naming what to turn off (`catalog.space_advice` / `codespace.advise`): only the optional sections'
items (any one that makes room, the largest first, else a set together); never Core's, its quality of life included (the
user, 16 Nov 2026: "QoL takes priority"; `catalog.space_groups` counts every item of the Core section, Ease of use too,
with the locked ones), the Extensions or the template's own; `item` and `fix.disable` are the first named. When Core,
the Extensions and the template's own items alone don't fit the warning says so, with no item. The build (`recipes.build_with_switches`, `build_effects`) turns
the packer's own refusal into the same advice (`recipes.no_room`, `msg.build.no_room_*`). Nothing is turned off by the
builder.

*Scene files (17 Nov 2026).* A scene file whose C tests a switch the player chooses is a unit too, `DISC/NAME` (`S3/X1ASPI_H`, kind `scene`, `code` its file name): `codespace.py` builds it packed with `scenes.py build --disc DISC` (`SCENES_PACK=1`; one run per disc and switch for all its files), with no switch and with each switch it tests (SCENARIO_BANKS alone makes no unit: it is the scenario templates' own). S1's, S2's and the PD's files exist only in the scenario builds, so their estimate has SCENARIO_BANKS on as the base (`codespace.scene_unit`): the spare is what it leaves and it alone touches nothing. `plan.code_space.units` lists a scene unit only when the choices add code to it and its disc is one of the template's scenarios, so for most choices there is none; the Mods step shows them under the engine parts ("Scene files"), in the same cells. Measured 17 Nov 2026: 33 units (the HQ Bestiary's 13 S3 and 13 S2 HQ files; FIX_ELBESEM_ORB, FIX_JULIAN_ITEMS, FIX_STORICH_CHICKEN on S1's; FIX_BATTLE27_BARRELS, FIX_PRISON_GLITCH, FIX_S1_STATS_IN_S2, FIX_SYNTESIS_KEY on S2's).

**Known issues (`plan.known_issues`).** `docs/bugs.csv` lists the original game's bugs (columns id, title, scenarios,
status `fixed-by-option` / `left` / `candidate` / `parked`, option, notes, and an anchor into `BUGS_AND_FIXES.md`; the
header of `tools/bugs_check.py` explains each). The plan lists `original`: the rows whose scenarios the build holds and whose
fix is not on (every switch of a `fixed-by-option` row must be on (the column is still called `option`); with none it is built into the engine or data;
`left`, `candidate` and `parked` rows are always present), and `mods`: the `known_issues` of the mods that are on. The build
summary shows both in a fold, and the build record carries them (`known_issues`, `hardware`). `python -I tools/bugs_check.py`
checks the CSV: every switch exists in `options.h`, every anchor finds its register row, every switch of a catalog bug-fix
item has a row, and every bug-fix item is named by a row (`catalog: <id>` in the notes).

Discs: each scenario slot takes either the translation's image or the original disc. A mod's `disc_forms` can demand
one; otherwise either does. With an original Japanese disc, the English text comes from the translation's patch folder when it is linked: `tools/disc/patch_view.py` makes the English files of the disc (the original with the translation's own patches applied) and the pipeline reads them where it would read the translated image (`x5lib.py`, `SF3_PATCH_FOLDER`; `docs/TRANSLATION_CHANGES.md` section 6).

Original (untranslated) Japanese discs are accepted in the slots. The English translation is not a mod (the user, 13 Nov
2026): it is linked or not, like a disc. Linked (the patch folder set on the Discs tab), a build takes the English text
and the engine changes the text needs, and nothing else from the patcher (none of its packaged mods, fixes or artwork);
not linked, an original Japanese disc builds in Japanese (an `info` note in the plan).

## Switches that make data in a build step (10 Dec 2026, review rev3 P3)

`catalog.BUILD_DATA_SWITCHES` (a set of switch names) lists the switches whose data a build step makes beyond the C: `POISON_ELEMENT` (the ninth
icon, the monster and X019 Poison resistance, the relink-time poison pass), `ROGAN_JOINS` (S2 X5BTL63's lines 0x9B9 / 0x9BA, his class rows, the
relink-time rogan pass), `SPECIALS_RAM` and `SPECIALS_CART` (the specials block's layout, baked at setup). It is a sibling of
`BUILD_STEP_SWITCHES` (which only exempts switches no C tests from the "tested by no C" check), and a switch may be in both. A launcher or
installer that turns one of these on for an install made without it must warn: the data is not there. The name is stable (SF3PC's launcher
reads it).
