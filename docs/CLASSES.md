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
(X032: the summary stores the shown class), debug lists (X018 ×2), text code 0x13 (X003). Names inside
messages go through X003's nested reader (0x06039494/0x060394F4), hooked since build 19 (builds 15–18
crashed on such messages). Checked in Beetle: Julian's battle HUD reads "Julian Swordmaster L5" on the
test roster; other units keep the game's names.

**Class names in messages** (build 81). A message names a class through text parameter kind 3 (text
code 0x13), with the character as kind 1. X003 queues parameters (0x060397F8: value, kind; 8 slots at
0x0603C620 values / 0x0603C658 kinds) and a text code takes the first of its kind. Every caller passes
the game class: X022 (its join message and two more sites), X1LECHA, X1LEMO3J (builds 15-80 patched
these five sites to +0x72; now the game's +0x78 again) and the church scenes. SF3X's setter (`src/sf3x.c sf3x_text_param`, through
X003's export stub literal 0x0603691C) gives each class the class shown for the character of the same
message, queued before it (church scenes, X1LECHA) or after it (joins, X1LEMO3J). Checked in Beetle:
test_joins shows "Dongo the Bulzome Monk", "Varlant the Knight" and the other four as the roster has
them; the church says "Taros can be promoted to Taros" and "Sentinel Taros shall be elevated to
Taros!" (before: "to Hero").

## Not done yet

- **Stats rows by shown class.** Rows are still found by (character, game class). A new class
  with its own growth/spells/equipment needs a row keyed by the shown class (`sf3x_stats_find`
  can look up the shown class first; the rows would come from the data file).
- **The church's "next class"** (fixed in build 81, checked in Beetle on scenes/test_church with Taros,
  74): its Promote list (X024 0x0028CB88) and preview window (0x0028D748) named the class the decision
  returns, a game class ("Sentinel → Hero"; his first promotion is shown as "Taros"). Both now call
  `cart/church.c x024_promote_shown` (the class shown); the preview's stat gains (X033 export 5) go
  through `x024_gains`, which still passes the game class. The promotion itself (the scene's set class
  with the decision's class) is unchanged: game class 0x20, class shown 0x8C, level 1, HP 16 → 21 as
  previewed.
- **The shop, Reserves and blacksmith "next class" lines: never shown, nothing to fix** (code, 20 Oct
  2026). The member windows of
  the shop (X023 0x0607B7C0), Reserves (X026 0x0607B7F4) and blacksmith (X027 0x06079E8C) have a
  class line: the class shown, then an arrow and message `0xB00 + class shown + 0x20` (shop and
  blacksmith only for a class shown below 0x20 at level 10 or more, else "Can't Promote"; Reserves
  for any level above 9). With SF3X's class names that line would be wrong. But each window draws
  it only for panel mode 6, and every call passes another mode: the shop's member list is called
  with 0-3, the Reserves list with 0-1, the blacksmith's with 0 and 4 (every reference to the lists,
  their panel dispatchers and the class-line functions checked). A fix (three hooks to one cart
  function) was written and taken out again.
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
  sh2emu and compares (20 Oct 2026: 121 characters, no differences, no missing rows; since build 81
  it also checks the class the Promote list and preview show, 431 calls).
- **The name shown follows the tier, not the class.** `class_shown` (`cart/cart.c`) picks the class
  block's entry for (character, tier). A scene that sets a class off the character's own path
  gets the tier's name, whatever the class is.
- **Pass game classes to messages.** A class name in a message is text parameter kind 3 holding the
  game class (+0x78, a promotion target), with the character as kind 1 in the same message; SF3X
  shows it by the character. A value that is already a class shown would be mapped twice.
- **Data kept in several copies:** stats rows in X033 (field), X031 (battle) and X046 (combat-scene
  test driver); the second-promotion table in X024 (church) and X018 (debug), read live, plus
  X023 and X027, read only by dead code. Patch every copy (as the Garosh fix does) or point the
  readers at one.
- **Jane (59)** (build 81, the owner: she joins the merged game). S3's X033 had no stats row and no
  starting row for her (rows for 0-58, though its tables keep room for one more of each); the PD's
  X033 has one of each, which `tools/fixes` pd_jane copies into X033, X031 and X046 from the
  player's PD disc: stats row (59, game class 0x6B, the PD's 108th) and starting row (level 14,
  weapon 0x12B, Royal Tiara). Class 0x6B's name is the sheet's for her final tier, "Double Gene":
  `tools_roster.py` gives a game class the build adds that id (GAME_CLASSES_PAST) and moves the new
  class name that held it to the top ("Soldier", 0x6B → 0xB8; the others keep theirs). The PD's
  weapon 0x12B, the Thunder Wand, fills a slot S3 leaves empty and keeps its id: the PD bank's port
  carries its row, name and description (`tools/port/items.py filled_slots`), and the data file's
  item names now start at 299. S3's second-promotion row 59: 0x42 → 0x6B stays (0x42 has no row for
  her). Her first two tiers (the sheet's Cursed Child and Darklight) need stats rows from the owner's sheet,
  which neither disc has. Checked in Beetle: a PD new game makes her (class 0x6B shown "Double Gene",
  level 14, 0x12B "Thunder Wand", 0x69) and adds her to the 12-member party, as the PD does.
