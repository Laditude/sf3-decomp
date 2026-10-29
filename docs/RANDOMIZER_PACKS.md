# Character packs: where to put what you have made

For the modelling side. First version 27 Oct 2026; revised the same day after the first 99 packs and
the owner's decisions on names, stages and variants (changes are listed at the end). A **pack** is one
folder holding everything made for one new character. The randomizer's importer reads packs, checks
them, shows them, and later converts them into the game. Packs may be partial: put in whatever
exists now, and the importer lists what is still missing. Blinking and talking portraits are not
needed yet.

Tools: `tools/randomizer/importer.py`, with `charspec.py` and `x8view.py` beside it (`viewer.py` for
the window). They are plain Python 3, and Pillow is needed only for the window.

## 1. One folder per character

```
<packs>/
  Arthur (stha)/
  Eric/
  Mae/
  Mae (no helmet)/
  Yasha (fire)/
  ...
```

- **Name the folder after the character's name in the owner's roster, spelt as there.** Those names are
  unique ("Arthur (stha)", "Yasha (fire)", "Steele" rather than "Steel"), and the name is the
  character's key (`csv_key`).
- **The owner's decisions (27 Oct):**
  - The centaur Arthur of SF1 is SF3's own Arthur. A pack of his SF1 look is a variant of "Arthur"
    (see below); Arthur (stha) is a different character.
  - Eric, Karna, Tyrin and Randolf are the same mercenaries as in SF2: their packs use those roster
    names as they are.
  - Characters from SF1 and SF2 have two stages, `U` and `P1`. On S3, P2 uses P1's art until it has
    its own; the importer says so ("P2 uses P1").
- **Variants** are other looks of a character: a branch promotion (Chester's Pegasus Knight), a look
  for certain criticals, a helmetless Paladin.
  - Give each its own folder named `<roster name> (<variant>)`, and set `variant_of` to the
    character's roster name and `variant` to the label.
  - The randomizer never draws a variant as a character of its own.
- Start each folder with `--init`:

  ```
  python importer.py --init "<packs>/Eric" --name Eric --stages U,P1 --weapons Lance --options counter
  python importer.py --init "<packs>/Mae (no helmet)" --name Mae --stages U,P1 --weapons Lance --variant-of Mae --variant "no helmet"
  ```

  It writes `character.json` (section 4) and the empty folders for each stage and weapon.

## 2. Layout inside a pack

```
Eric/
  character.json
  U/                       stage = tier: U unpromoted (tier 0), P1 first promotion (1), P2 second (2)
    sprites/field/         the field (town) set, one PNG per frame, plus set.json
    sprites/field6/        a 6-direction field set, if made (leaders)
    sprites/battle/        the battle-map figure (a flyer's too), plus set.json
    sprites/story/         any other poses (OnGround, Kneeling, SittingAndEating, ...)
    model1/model.x8        the combat model for weapon slot 0
    model2/model.x8        weapon slot 1, and so on up to model4
    portrait/              the owner supplies the portraits: leave empty
  P1/  (the same)
```

## 3. Mapping your files onto it

**Combat models.**
- Use standalone sub-models, one X8PC per file (`export_all.py` already writes these), each named
  `model.x8`.
- X014 mask slot n = tier × 4 + weapon slot. It goes to `<stage of tier n // 4>/model<n % 4 + 1>/model.x8`:

| Mask slot | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| Folder | U/model1 | U/model2 | U/model3 | U/model4 | P1/model1 | P1/model2 | P1/model3 | P1/model4 | P2/model1 | P2/model2 | P2/model3 | P2/model4 |

- From a packed `X8PC_<NAME>.BIN`, sub-model k is the k-th set bit of the mask (lowest first).
- **Weapons.** List the weapon types in weapon-slot order in `weapons` (`--weapons Sword,Spear`:
  model1 is the Sword).
  - Use the real weapon type, not "monster attack": the attack a model needs follows it.
  - Bow, Crossbow, Shuriken and Shell users need Attack at range (0x60); every other weapon needs
    Attack close (0x30). These are the counts over S3's models.
  - Until the owner confirms the class lines, name the weapons after what your models hold.
- Where a stage has no model for a slot, leave the folder empty; the importer lists it as missing.

**Map sprites.**
- One PNG per frame, named `<frame group> <n>_<direction>.png`, for example `Walking 3_SSE.png`
  or `Idle (Battle) 2_NNE.png`.
  - The frame group names are those of the host's `.SF3Sprite` definition.
  - Directions are SSE, ESE, ENE, NNE, plus S and N in 6-direction sets. The game mirrors the rest.
- Format: RGBA, alpha 0 or 255, quantised as you already do.
- All frames in one folder are one size, the host set's size: 40 x 40, 48 x 40, 40 x 32, 48 x 48,
  56 x 40 or 48 x 32. Different folders may differ: S3's character 51 has a 48 x 40 battle figure
  and a 40 x 40 field set.
- **Any host layout is fine.** The disc's party sets have many layouts: battle figures of 30, 42, 47,
  48, 54 or 72 frames, field sets of 32 to 66, and the standing pose at different places. The
  importer checks only the structure:
  - every pose and number in every direction of the set;
  - a field set in 4 directions (field6 in 6);
  - a battle figure in 6, or in 4 as in the monsters' layouts;
  - a moving pose: Walking or Flying (battle figures also take Idle (Battle)).

  A 4-direction battle figure on a party member draws on the battle map (tried on S3's first battle
  with SF1 Arthur's Imperial Knight-layout figure in Gracia's slot).
- **set.json.** Each set folder needs a `set.json` naming the host set whose layout the frames
  copy, with the frames in that set's frame-table order. The converter writes the frames in this
  order behind the host set's own animation scripts.

  ```json
  {"host": {"disc": "S3", "kind": "party", "character": 21, "tier": 0, "set": "battle"},
   "frames": ["Walking 1_SSE", "Walking 1_ESE", "Walking 1_ENE", "Walking 1_NNE", "Walking 1_S", "Walking 1_N", "..."]}
  ```

  - `kind` is `party` or `monster`.
  - For a party host, `set` is `battle` (X007 variant 1), `field` (X022 variant 1) or `leader` (X008
    CBW variant 1).
  - For a monster host, give `"monster": m`, the monster's index as in your notes ("Imperial Knight
    (monster 4)"). The host is then its HUD figure in ENEMY.CHP (28 frames in 4 directions for the
    Imperial Knight), and the small set comes from its map set in ENEMYS.CHP.
  - For a party host, the frame list can be left to us when the frames carry the pose names of
    the host's sprite definition (`Walking 1`, `Idle (Field) 1` ...: Synival's names, which the
    drafts use). `tools/randomizer/setjson.py` derives the order from the host set's own animation
    scripts, so only the host (character, tier, set) is needed. Max's U sets fit Synbios tier 0;
    his P1 set uses Walking 1-5, the layout of Synbios's tier 2. `setjson.py --batch` does this for
    every folder and picks a host itself (the one your notes name when it fits). It needs the names of
    one definition, at that definition's frame size: Campbell's are Idle 1-3 and Walking 1-3, not
    Synbios's Idle (Battle) 1-3 and Walking 1-4. Its report lists the folders no host fits and why.
  - A host of any tier works for any stage: the converter gives each set the tier marker of the
    slot it goes into (a set keeping its host's marker doesn't show at another tier).
  - Build each pose once. The small set (12 frames) always takes the full set's frames for its
    poses, so separate small-set frames are not used.
  - The list must name every frame in the folder exactly once, in the host set's frame-table order.

Which host set goes into which folder, per tier:

| Host set on the disc | Folder |
|---|---|
| The field set (CBF, variant 1) | `sprites/field/` |
| A 6-direction field set (66 frames for most: CBF tier 2 of a leader, or the leaders' CBW) | `sprites/field6/` |
| The battle-map figure (CBP variant 1), or a monster's map set; a flyer's flying set | `sprites/battle/` |
| Any other set or pose | `sprites/story/`, same naming |
| Variant 0 small sets (12 or 18 frames) | leave out: we derive them from the full sets |

**Leave out:**
- portraits (the owner's);
- blink and talk sheets (later);
- spritesheets and `.SF3Sprite` files (frames only);
- packed multi-model `.BIN` files (standalone sub-models only);
- anything from the disc not made for this character.

## 4. character.json

`--init` writes it. To fill one in by hand, use this shape (example values):

```json
{
  "format": "sf3-randomizer-character/2",
  "meta": {
    "name": "Mae",
    "pool": "Shining Force 1",
    "csv_key": "Mae",
    "variant_of": "Mae",
    "variant": "no helmet",
    "stages": ["U", "P1"],
    "weapons": ["Lance"],
    "options": {"leader": false, "flies": false, "magic": false, "counter": true},
    "notes": "Body: Arthur tier 1; head: Spiriel's, hair trimmed."
  },
  "files": {}
}
```

| Field | Meaning |
|---|---|
| `name` | The name shown in game: at most 14 plain ASCII characters. |
| `csv_key` | The roster name: the folder name, or for a variant the character's own. |
| `variant_of`, `variant` | Empty for a character; for a variant, the roster name of the character it is a look of, and its label. |
| `pool` | Where the character comes from (free text; the randomizer draws by pool). The roster's Player characters: Same scenario. Its Story characters: Shining Force III story. Others, for example: Shining the Holy Ark, Shining Force 1, Shining Force 2, Original. The owner settles the rest. |
| `stages` | The stages the pack has art for: `U`, `P1`, `P2`. A stage left out uses the nearest one below. |
| `weapons` | Weapon types in weapon-slot order, at most 4: they decide each model's attack (section 3). |
| `options` | `leader`: a 6-direction field set is needed. `flies`: a flyer (its sets use Flying poses). `magic`: every model needs Magic (0x40). `counter`: every model needs Counter (0x70). Idle, Hurt, Block, Item and Specials 1-3 are always required. Older keys (`melee`, `ranged`, `weapon_special`) are ignored. |
| `notes` | Anything worth knowing: the body and head donors, the host, open points. |
| `files` | Leave empty: `--autofill` fills it from the folders. |

If a value is not settled yet (the class lines are coming), set what your builds have. The owner will
correct it.

## 5. Checking

```
python importer.py --status "<packs>"
python importer.py --autofill "<packs>/Eric/character.json"
```

- **`--status`** prints one line per pack, then a count of complete sets without `set.json`.
  Example:

  ```
  Mae (no helmet): partial, 2 of 8 required [variant of Mae: no helmet] (P2 uses P1); missing portrait (U P1), sprites/field (U P1)
  ```

  - Wrong files are listed under "problems": a frame of the wrong size, a missing frame, a model
    over a limit or without an animation it needs.
  - Portraits always show as missing until the owner adds them.
- **`--autofill`** writes the found files into `character.json` and prints the full check.
- **`importer.py <pack>/character.json`** opens the window. It shows the portraits, plays the sprite
  sets, and turns the models.

Models are checked against these limits:
- at most 0x8000 bytes of mesh, 0x18000 of animations and 0x2C000 of decoded textures;
- at most 8 attack animations;
- more than 512 body polygons (more than any disc model) is noted, not refused: such models ran in
  the emulator, and what binds is the frame's 1,500 polygons for both fighters and the stage;
- the animation codes the weapon and options need.

## 6. Distribution

Packs are built from the disc, so they stay on the machines of people who own it. Never put them in
a public repository or release. What ships is your build scripts and our tools.

## Changes in this revision

- **Names:**
  - SF1's Arthur is SF3's Arthur, so his pack becomes a variant of "Arthur".
  - Eric, Karna, Tyrin and Randolf keep their roster names.
- **Variants:** `variant_of` and `variant` replace separate characters.
- **Stages:** SF1/SF2 characters have U and P1; P2 uses P1's art.
- **Sprites:**
  - Any host layout is accepted, and battle figures may have 4 directions.
  - The `flying/` folder is gone: a flyer's battle figure goes in `battle/`. The importer still
    reads `flying/` as `battle/`.
  - Each set needs `set.json` (its host and frame order).
- **Weapons and options:**
  - Attacks follow each model's weapon type.
  - The `melee`, `ranged` and `weapon_special` options are gone.
