# Character packs: where to put what you have made

For the modelling side, 27 Oct 2026. A **pack** is one folder holding everything made for one new
character. The randomizer's importer reads packs, checks them, shows them, and later converts them
into the game. Packs may be partial: put in whatever exists now, and the importer lists what is
still missing. Blinking and talking portraits are not needed yet.

Tools: `tools/randomizer/importer.py`, with `charspec.py` and `x8view.py` beside it (`viewer.py` for
the window). They are plain Python 3, and Pillow is needed only for the window.

## 1. One folder per character

```
<packs>/
  Arthur/
  Arthur (stha)/
  Yasha (fire)/
  ...
```

- **Name the folder after the character's name in the owner's roster, spelt as there.** Those names are
  unique ("Arthur", "Arthur (stha)", "Yasha (fire)", "Steele" rather than "Steel"), and the folder
  name is the character's key.
- Start each folder with:

  ```
  python importer.py --init "<packs>/Arthur" --name Arthur --weapons Sword --options melee,counter,magic
  ```

  It writes `character.json` (section 4) and the empty folders for each stage and weapon.

## 2. Layout inside a pack

```
Arthur/
  character.json
  U/                       stage = tier: U unpromoted (tier 0), P1 first promotion (1), P2 second (2)
    sprites/field/         the field set, one PNG per frame
    sprites/field6/        a 6-direction field set (66 frames), if made
    sprites/battle/        the battle-map figure (48 frames)
    sprites/flying/        flying frames, for flyers
    sprites/story/         any other poses (OnGround, Kneeling, SittingAndEating, ...)
    model1/model.x8        the combat model for weapon slot 0
    model2/model.x8        weapon slot 1, and so on up to model4
    portrait/              the owner supplies the portraits: leave empty
  P1/  (the same)
  P2/  (the same)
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
- List the weapon types in weapon-slot order in `weapons` (`--weapons Sword,Spear`: model1 is the
  Sword). Until the owner confirms the class lines, name them after what your models hold.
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

Which host set goes into which folder, per tier:

| Host set on the disc | Frames | Folder |
|---|---|---|
| CBF field set, variant 1 | 44 (11 poses x 4 directions) | `sprites/field/` |
| A 66-frame field set (CBF or the leaders' CBW) | 66 (11 x 6) | `sprites/field6/` |
| CBP battle-map figure, variant 1 | 48 (8 poses x 6) | `sprites/battle/` |
| Flying set | 30 (Flying 1-5 x 6) or 12 (Flying 1, 3, 5 x 4) | `sprites/flying/` |
| Any other set or pose | any | `sprites/story/`, same naming |
| Variant 0 small sets | 12 or 18 | leave out (we cut them from the full sets) |

The field set may use either naming in the definitions:
- Walking 1-5, Idle (Field) 1-2, Nodding 1-2, ShakingHead 1-2 (Arthur's);
- Walking 1-4, Idle (Field) 1-3, Nodding 1-2, ShakingHead 1-2 (Julian's; Idle 1-3 is also accepted).

The battle figure is Walking 1-5 and Idle (Battle) 1-3. In Julian's naming that is Walking 1-4,
Idle (Field) 1 and Idle (Battle) 1-3.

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
    "name": "Arthur",
    "pool": "Same scenario",
    "csv_key": "Arthur",
    "stages": ["U", "P1", "P2"],
    "weapons": ["Sword"],
    "options": {"leader": false, "flies": false, "melee": true, "ranged": false,
                "magic": true, "counter": true, "weapon_special": false},
    "notes": "Body: Julian; head: Synbios."
  },
  "files": {}
}
```

| Field | Meaning |
|---|---|
| `name` | The name shown in game: at most 14 plain ASCII characters. |
| `csv_key` | The roster name, the same as the folder name. |
| `pool` | Where the character comes from (free text; the randomizer draws by pool). The roster's Player characters: Same scenario. Its Story characters: Shining Force III story. Others, for example: Shining the Holy Ark, Shining Force 1, Shining Force 2, Original. The owner settles the rest. |
| `stages` | The stages the character has: `U`, `P1`, `P2`. |
| `weapons` | Weapon types in weapon-slot order, at most 4. |
| `options` | What the importer then requires. `leader`: a 6-direction field set. `flies`: flying frames. The rest: model animation codes, `melee` 0x30, `ranged` 0x60, `magic` 0x40, `counter` 0x70, `weapon_special` 0xF0. Idle, Hurt, Block, Item and Specials 1-3 are always required. |
| `notes` | Anything worth knowing: the body and head donors, the host, open points. |
| `files` | Leave empty: `--autofill` fills it from the folders. |

If a value is not settled yet (the class lines are coming), set what your builds have. The owner will
correct it.

## 5. Checking

```
python importer.py --status "<packs>"
python importer.py --autofill "<packs>/Arthur/character.json"
```

- **`--status`** prints one line per pack. Example:

  ```
  Arthur: partial, 4 of 12 required; missing portrait (U P1 P2), sprites/field (U P1 P2), sprites/battle (P1 P2)
  ```

  - Wrong files are listed under "problems": a frame of the wrong size, a missing frame, a model
    over a limit or without an animation it needs.
  - Portraits always show as missing until the owner adds them.
- **`--autofill`** writes the found files into `character.json` and prints the full check.
- **`importer.py <pack>/character.json`** opens the window. It shows the portraits, plays the sprite
  sets, and turns the models.

Models are checked against these limits:
- at most 0x8000 bytes of mesh, 0x18000 of animations and 0x2C000 of decoded textures;
- at most 512 body polygons and 8 attack animations;
- the animation codes the options need.

## 6. Distribution

Packs are built from the disc, so they stay on the machines of people who own it. Never put them in
a public repository or release. What ships is your build scripts and our tools.
