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
- **"Next class" lines** (shop X023 0x0607B7C0, Reserves X026 0x0607B7F4, blacksmith X027
  0x06079E8C) name `0xB00 + class shown + 0x20` (code, 20 Oct 2026):
  * shop and blacksmith show it only when the class shown is below 0x20 and the level is 10 or
    more, else "Can't Promote" (message 0x6A). So a character whose unpromoted tier has a new name
    is shown "Can't Promote", and one whose first promotion has a new name gets the game's name
    for it.
  * Reserves tests only the level (above 9), as in the original game: a promoted character gets
    the name of the class 0x20 after theirs (another game class, or from 0x4B on one of SF3X's new
    names, which start at 0x6B; in the original game, location names), and one with a new name
    gets an unrelated new class's name. Not yet seen in game. Its low-level message 0xA7F is past
    the end of X5ASPI_H (2510 strings), one of the HQ text banks; what it shows is not checked.
  * The fix: one cart function giving the next class shown for a record (class + 0x20 through the
    class block, nothing from tier 1 on), called by the three windows. `BUGS_AND_FIXES.md` §1.
- **Promotion paths** stay the game's (U → +0x20, second promotion by the per-character table);
  only the names shown change. S1/S2 second promotions (0x40–0x45 there) need new shown classes
  over S3 game classes when ported.

## Rules for changing classes (review checklist)

- **Set a class only through set class** (X033 export 1, 0x060785CC; the SDK's `set_class`, the
  cart's `create_char_cls`). It copies the stats row, adds the promotion bonuses, refills HP/MP
  and keeps +0x72 in step. Writing +0x78 by hand skips all of that. Our cart code and scenes only
  read +0x78 (checked 20 Oct 2026).
- **Every class a character can hold needs its own stats row** (character, game class). A missing
  row fails quietly: an S3 character's search finds none, and an extension character's takes its
  base's row of the same tier (`sf3x_stats_find`), so it grows and learns spells as that class.
  `tools_roster.py --check` follows every character's promotions by the church's rules and reports
  such classes; `emu/church_check.py` runs the church's own decision for every character in
  sh2emu and compares (20 Oct 2026: 121 characters, 276 calls, no differences, no missing rows).
- **The name shown follows the tier, not the class.** `class_shown` (`cart/cart.c`) picks the class
  block's entry for (character, tier). A scene that sets a class off the character's own path
  gets the tier's name, whatever the class is.
- **Data kept in several copies:** stats rows in X033 (field), X031 (battle) and X046 (combat-scene
  test driver); the second-promotion table in X024 (church) and X018 (debug), read live, plus
  X023 and X027, read only by dead code. Patch every copy (as the Garosh fix does) or point the
  readers at one.
- **Jane (59) has no stats rows in Scenario 3** (X033 has rows for 0-58), so she cannot be
  created or promoted in the merged game; the sheet gives her three tiers. The PD's X033 has one
  row (59, class 0x6B, a 108th class) and S3's promotion table a row 59: 0x42 → 0x6B. Porting the
  PD row puts game class 0x6B in +0x78, past the game's 107 names, where SF3X's first new class
  name sits; her class block entries would have to name her tiers (the sheet's three do).
