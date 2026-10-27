# Character randomizer

A mod for the original scenarios (S1, S2, S3, PD), with or without the translation, that replaces
the playable cast with characters drawn from pools. It is separate from SF3Sync's own builds. It
needs no engine code, because the game finds almost everything about a character through its slot
(id 0-59). The owner's scope (27 Oct 2026):

- gameplay and graphics only: no story or dialogue rewrites; but the new character's **name**
  replaces the old one wherever the game prints a character name (dialogue labels and name codes,
  status and other menus);
- one CSV per scenario for the characters (stats, curves, classes, promotions, spells, specials,
  items) and one for the pools (same scenario, Shining the Holy Ark, SF1, SF2, ...);
- leaders can be swapped too;
- at most 4 weapon types, 4 spells and 4 items per character (the engine's limits);
- the output is a mod folder for the translation wizard's Custom Mods, so players keep the
  translation and their other options.

## What a character is, per slot (S3)

| Piece | Where | How the swap moves it |
|---|---|---|
| stats, curves, spells, specials, movement, element bonus | X033 stats rows (file 0x1030, 123 bytes, `{character, class, ...}`, 0xFF ends) | rewrite the character byte: X033 0x06078594 scans for (character, class), order does not matter |
| starting class, level, kit | X033 starting rows (0x54E6, 32 bytes) | character byte |
| second promotion | X024 0x21F4 `{character, from, to, 0}` | character byte |
| dialogue portrait | KAO0nn via X022's face table (0x65B0, 300 x `{file, offset, size}`, face c + 60 t) | faces P + 60 t take S's entries |
| status / HQ / encyclopedia portrait | FACE64A/B/C slot 3 + 3 (c % 20) + t, FACE64D slot 3 + 3 c + t (0x2000 bytes each) | copy the pictures between slots |
| menu face | FACE32A-D entry 4 c + t (u32 offset into the same file) | copy the entry (same file only) |
| combat and equip-screen model | X014 0x12A00 and X044 0x6304, 12-byte rows `{X8PC file, stride, mask}` | copy the row |
| battle-map sprite and HUD figure | X007 0x8150, 60 x 28 bytes `{u16 character, u16 file (CBPnn), 6 x {sector, size / 16}}` | copy all but the character word; rewrite the set entries' sprite id in CBPss from S to P |
| field sprite | X022 0x5EE0, same layout (CBFnn) | same |
| leaders' scene-start sprites | X008 table (0x6BF4: Synbios's row points at file 0xA4, CBW00) and CBW00/07/20 | not yet |
| name (dialogue code 0x11, status and other menus) | the record's +0x00 (14 bytes), copied at a new game from string 0x13A + c of the loaded bank (X033 0x0607807C) | X5DREAM re-encoded with strings 0x13A + P = 0x13A + S (whole file); `--no-names` keeps them |
| friendship / support | X013 60-id tables | stay with the slot for now |

P = the slot, S = the character moved into it, t = promotion tier.

A sprite set starts with 0x18-byte entries `{u16 sprite id, ...}` ended by 0xFFFF, and the engine
registers a loaded set under that id. That is why a set loaded for another slot needs its id
rewritten, as the wizard's Rogan Sprite Fix does for CBP41.

## Tool

`tools/randomizer/s3_swap.py IMAGE.bin OUT_DIR P=S ... [--title T]` writes `OUT_DIR/T/metadata.json`
and `OUT_DIR/T/GS-9203/*.DFR`: DFR records against the disc it is given (the translated S3 disc),
so the wizard checks every old byte. No file changes size. It refuses the leaders (0, 7, 20) and
Jane (59) for now.

## Proof on S3 (27 Oct 2026)

Two mods, 14 DFR files and a rebuilt X5DREAM.BIN each: `Work/randomizer/swap_30_33` (Hedva and Hera) and
`Work/randomizer/swap_40_43` (Kate and Isabella). Test images `Work/images/rando/swap3033`,
`swap4043`: the translated GS-9203 V1.001 plus the mod, applied by `emu/make_image.py` the way the
wizard does (every old byte checked); baseline `Work/images/rando/base`. Runs: cold boot, new game
(`emu/story_run.py ... --vanilla --states`), through battles 1 and 2; `Work/runs/rando_*`.

- **Join:** on a new game slot 30 is created with Hera's class 0x26 and 55 HP and slot 33 with
  Hedva's 0x0F and 19 HP, the exact mirror of the original run; every other record is identical.
  Kate's slot joins at Isabella's level 7 with her 36 HP (Kate: level 5, 32 HP).
- **Conversation:** Kate's line in the opening (X1HNSNOP, message 0x967) shows Isabella's dialogue
  portrait under the label "Isabella:", and Isabella's field sprite stands on deck in Kate's place
  (`Work/runs/rando_talk_compare.png`: original, swap without names, swap with names).
- **Names** (image `swap4043n`): after the new game slot 40's record is named "Isabella" and slot
  43's "Kate"; the dialogue label and the battle display follow.
- **Battle:** battle 1 played AI against AI from the same state on both images (scratch
  battleshots.py): Kate's slot shows Isabella's map sprite and her combat model, which attacks
  with her staff, under "Isabella LV7" (`Work/runs/rando_battle_compare.png`); 19 combats, no fault.
- **Promotion** (game code in sh2emu, scratch promo_test.py, on a vanilla S3 state): with the mod,
  slot 30 at class 0x26 level 20 promotes to 0x50 with Hera's growth row; slot 33 at 0x2F level 20
  to 0x57 with Hedva's. The original files give exactly the mirror image.

Not checked yet: the church screen itself, the status and equip screens (FACE64, FACE32, X044 model)
and the mod run through the real wizard's Custom Mods (`priority` 900 is a guess: the wizard's
order of priorities is not known here). Hedva and Hera are not deployed in S3's first two battles
(their line-ups are scripted) and speak in only four lines, hence the second pair.

## Character importer

`randomizer_importer.bat` (`tools/randomizer/importer.py`, the list in `charspec.py`): one window
per new character. It lists every source file by promotion stage (Unpromoted, Promotion 1,
Promotion 2), weapon version (at most 4) and animation, with a Browse button for each, checks them,
and saves `character.json` for the converter. Docs list: `RANDOMIZER_FILES.csv` (117 entries, 48
required, for three stages and one weapon version).

- Per stage: portrait 64 x 64 (≤ 256 colours), optional eye frames (3) and mouth frames (6) with
  their position, optional 32 x 32 menu face; map sprite strips (frames across, one row per
  direction SSE, ESE, ENE, NNE, plus S and N with 6 directions; 40 x 40 by default) for Idle 3,
  Walking 5, Nodding 2, Shaking head 2, On the ground 1, optional Getting up 2, Idle in towns 3 and
  Flying 5 (required for flyers), or one whole sheet with its `.SF3Sprite`; per weapon version a
  combat model (X8PC block or .glb/.gltf/.fbx/.obj) and its animations by engine code: Idle, Hurt,
  Block, Attack close (0x30), Attack at range (0x60), Magic (0x40), Item (0x50), Counter (0x70),
  Specials 1-3 (0x80/0x90/0xA0), Weapon special (0xF0), Extra 2 (0xF1), Death (0xE0). An animation
  can be its own file, inside the model file, or "same as" another (new models reuse the attack for
  the specials).
- Options make entries required: flies, close / ranged attacks, magic, counter, weapon special.
- Checks: file exists and has the right type; PNG sizes; portrait colours; strip size = frames x
  directions; eye/mouth frames all one size; x,y inside the portrait; "same as" points at a real
  file. `importer.py --check character.json` prints the same report (exit 1 on problems).
- Auto-fill: a folder laid out as `<stage>/<group>/<item>.<ext>` (the entry ids, e.g.
  `P1/sprite/walking.png`, `P2/model1/anim/attack_close.glb`) fills every entry at once; Export
  checklist writes that list for the artists.
- Tested with a pack built from S3 art plus three planted mistakes (eye frames of two sizes, a
  walking strip one row short, a 60 x 60 portrait): all three reported, nothing else.
