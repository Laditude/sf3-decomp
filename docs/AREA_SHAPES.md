# Spell and item area shapes (S3 engine): how they work and how to add new ones

Static analysis, 16 Oct 2026 (S3 addresses). Not implemented yet; this is the plan.

## What the data says

Each spell level (X002 spell record, `0x0602F16C + 20 x spell`, 4 bytes per level at +4) has:

| Byte | Meaning |
|---|---|
| range | high nibble = maximum distance, low nibble = minimum (0-15 each). `0x21` = 1-2, `0x41` = 1-4, `0x43` = 3-4 only, `0x10` = self or adjacent |
| area | the shape the target cursor covers: 1, 2, 3 or 4 (below) |
| MP | cost |
| power | damage or heal amount |

(1 Dec 2026: max range 4 and 5 are built behind OPT_NEW_ATTACK_TARGETING, ENGINE_NOTES "New attack targeting".)

Ranges need no code: any min/max pair works through the same marker (`0x060733FC` splits the nibbles;
X012 slot 14 `mark_spell_range`). Weapons use the same encoding in item byte +5. Bows already use a
minimum of 2 (`0x32`). Long ranges exist in the data (Tremor `0x99`).

## The shape tables

**Spell targets** (X012 slot 18 `list_spell_targets`, 0x06072438): the area byte indexes the table at
**0x0607B9D8**, 8-byte entries `{u32 pointer, u8 count, 3 x 0}`. Each square is 3 bytes
`{s8 dx, s8 dy, u8 dh}`. `dh` is the largest height difference from the centre square at which that
square is still included, as in slot 17's table.

| Area | Squares | Shape |
|---|---|---|
| 1 | 1 | the target square |
| 2 | 5 | plus (dh 18) |
| 3 | 13 | diamond, radius 2 (dh 38-47) |
| 4 | — | everyone on the targeted side: count 0, handled in code |
| 5+ | — | **rejected**: `cmp/gt` against 4 at 0x06072494 returns no targets |

**AI and overlays** (X012 slots 17 `mark_shape`, 20 `best_area_cell`, 21, and the weapon-reach
overlay): a second table at **0x0607B97C**, same format, 4 entries: 1, 5 and 13 squares as above,
plus a rounded radius-3 shape (29 squares). The same table is the **range search**, indexed by a
spell's max range (range collector 0x06071AEC, AI square search 0x0607277C): max range 0-3 works, 4
finds no squares (entry 4 is empty) and 5+ reads other data. Ranges above 3 need a bigger cart table
and the table's 9 pool words in X012 repointed (0x06071DF4, 0x06071E04, 0x06071F44, 0x06072420,
0x06072434, 0x06072968, 0x06072974, 0x06072B40, 0x06072B44). `best_area_cell` takes the shape index from its caller
(the AI strategies), so the AI plans area spells with this table.

## Adding a shape (for example radius 3, a line, a ring or a 3x3 square)

1. **Data:** put the new shapes in a cart-side table in the same format. Keep entries 1-4 as they are;
   new shapes start at 5.
2. **Targeting:** point `list_spell_targets` at the cart table. It reads the entry through the pool
   words at 0x06072708 (0x0607B9D8) and 0x06072714 (0x0607B9DC). Raise the area limit (the `mov #4` /
   `cmp/gt` at 0x06072494) while keeping the area-4 "everyone" branch. This is a pool-word patch plus
   one immediate, or a small hook through `hooklist.py`.
3. **AI:** give `best_area_cell` the same shapes (the 0x0607B97C table and its pool words at
   0x06071DF4, 0x06072420, 0x06072968, 0x06072B40, plus the +4 copies), and check how each strategy
   turns a spell's area into the index it passes. Without this, enemy casters aim new shapes with the
   wrong footprint. The player's spells don't need it.
4. **Ring or minimum-distance shapes** ("hits 2-3 squares away but not the centre"): leave out
   `(0, 0)`. The cursor still has to land somewhere: the range nibbles decide where it can go, and the
   shape decides what it hits.
5. **Animations:** spell effects come from per-spell EFFECT.BIN overlays and play on the target list.
   Big or odd shapes need a look in the emulator; an effect drawn for a 13-square spell may not cover
   29 squares.
6. **Tests:** a `test_states.py` case that calls `list_spell_targets` on a known map position with
   each new area value and checks the unit list. Then a Beetle cast for the visuals.

Rough size: one pool-word redirect and one limit change for player spells; about four more pool words
and one strategy check for the AI. Data-only after that.

## Related

- `ENGINE_NOTES.md`: "Spell range and area", "Spell levels 3-4", "Spell records".
- `SCENE_API.md`: X012 slots 13-21.
