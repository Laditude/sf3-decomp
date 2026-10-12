# Classes beyond the game's 107 (SF3X build 15)

Background and every class-id site: `CLASSES_AUDIT.md`.

## How it works

- **Record +0x78** keeps the **game's class** (0x00–0x6A). Every rule reads it: promotion tier
  (the 0x20/0x48 ranges), healer EXP list, Monk no-weapon rule, level caps, EXP, church costs,
  scene scripts, boss checks. None of that changes.
- **Record +0x72** holds the **class shown**. The game never uses bytes 0x72–0x76: with marker
  values written there, Beetle produced identical frames and kept the markers through a battle
  (attacks, magic, a defeat, the church) and 3000 frames of menus and HQ on three other states.
- The **class-name displays** read +0x72 and ask for message `0xB00 + class` instead of
  `0x19F + class`. The WRAM hook on X003's message reader turns that into the game's own name
  (`0x19F + class`) for 0x00–0x6A, or reads the name from the data file for an extra class.
  Without the cartridge, +0x72 equals +0x78 and every name is the game's.
- +0x72 is set whenever a class is set (X033/X031 set class: joins, promotions, new game), after
  a save is read, and when SF3X sets up an extension character.
- Data: `patches/sf3x/classes_ext.json` → data file +0x34 (class block: class shown per character
  id and promotion tier; names of extra classes).

So a new class is a **name for a character at a promotion tier**. Its behaviour is the game class
underneath, which you choose by the character's game data (the class in their stat rows /
promotion table): e.g. a new healer class sits on a healer game class (Priest/Cleric/Bishop…), a
new no-weapon fighter on Monk/Master Monk.

## Adding classes

```json
{
  "classes": [ {"name": "Swordmaster"}, {"name": "Oracle", "id": "0x70"} ],
  "characters": [ {"character": "Julian", "tiers": [null, "Swordmaster", null]},
                  {"character": "Masked Mage", "tiers": ["Oracle", "Oracle", "Oracle"]} ]
}
```

- Names: 1–14 ASCII characters (the status windows' width). Ids from 0x6B in order unless given;
  **0x6B–0xFF available (149)**, so the list can more than double. Monster-id collisions don't
  apply: monster checks read +0x78 only.
- `characters`: S3 names (0–59) or extension-character names/ids (61–126). A tier entry is a new
  class name, a game class id (`"0x21"`), or `null` (the game's).
- `"test": true` on a class or assignment: test-roster builds only.
- Since 12 Oct 2026 both lists come from the roster sheet (`patches/sf3x/roster.csv` →
  `tools_roster.py`): 167 class names on the sheet, 82 of them game classes, 83 new (0x6B–0xBD), so
  66 ids remain. Names over 14 characters go through the script's `SHORT` table (provisional).

## Patched displays (all verified against the S3 binaries; DFR old bytes checked at build)

Battle HUD/unit windows (X011 ×2, X015), battle and field equip windows (X007, X008 ×2), field
member list (X008), status screens (X017 ×4), shop/church/blacksmith/Reserves member windows
(X023, X024 ×2, X026 ×2, X027), HQ advisor list (X025), member list (X035), save-slot summary
(X032: the summary stores the shown class), debug lists (X018 ×2), text code 0x13 (X003) and its
callers (X022 ×3, scenes X1LECHA, X1LEMO3J). Names inside messages go through X003's nested reader
(0x06039494/0x060394F4), hooked since build 19 (builds 15–18 crashed on such messages). Checked in Beetle: Julian's battle HUD reads
"Julian Swordmaster L5" on the test roster; other units keep the game's names.

## Not done yet

- **Stats rows by shown class.** Rows are still found by (character, game class). A new class
  with its own growth/spells/equipment needs a row keyed by the shown class (`sf3x_stats_find`
  can look up the shown class first; the rows would come from the data file).
- **"Next class" lines** in the shop/church/blacksmith windows add 0x20 to the class read, so a
  character with a new class gets no next-class line (game classes behave as before).
- **Promotion paths** stay the game's (U → +0x20, second promotion by the per-character table);
  only the names shown change. S1/S2 second promotions (0x40–0x45 there) need new shown classes
  over S3 game classes when ported.
- Kill-EXP still uses the S1/S2 0x40 boundary (game bug, CLASSES_AUDIT §5).
