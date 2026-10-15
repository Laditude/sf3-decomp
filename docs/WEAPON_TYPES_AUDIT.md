# Weapon types in the SF3 engine: audit (S3 GS-9203 V1.001, PD cross-checked)

Read-only audit. Addresses are S3 runtime addresses unless marked PD. Module bases: X002 0x0602A000
(resident), X012 0x06070000, X013 0x06080000, X014 / X017 0x06088000, X023 / X026 / X027 / X033 / X044
0x06078000, X031 0x0604C800, X046 0x06040000. Evidence comes from the Ghidra decompiles (scratch
`decomp\S3\`, `Work\decomp\full\S3\`) and was re-checked against the disassembly and the literal pools
(scripts in `py\`). The original item table is audited here. SF3X moves the items into its own table,
but the field layout is the same (`build_sf3x.py` FIELDS: `weapon_eq_type` = +0x02). The item id mask
in `item_ptr` is 0x1FF, so ids up to 511 fit.

---

## 0. Answer in brief

* In this document a weapon **type** is the byte at item +0x02 (u8). Except in one place, the engine
  never groups types into families. Rules either compare one exact type id or read per-item fields.
* **Family = type id / 10 (decimal) is mostly refuted.** The decades are a real naming and layout
  convention, and the engine relies on it in exactly one place: X002 0x0602BE40 computes `type/10`
  (literal 0xCCCCCCCD) and only uses it to sort items into "not equippable" (0), "weapon"
  (1..9, ids 10..99) or "accessory" (≥10, ids 100..255). Nothing else divides a type by 10, and no
  range check groups the types of one decade. All 0x66666667 sites are number printing.
* The family-like combat behaviour does exist: the weapon triangle sword > axe > lance > sword,
  bows against flyers, and rod/ankh/wand/"vandal" against listed monster classes. It is keyed on
  **item fields +0x0A / +0x0C (effective type 1..8 and power)**, not on the type id
  (X013 0x06081754). In the shipped data those fields follow the families for swords, spears, axes
  and bows, but not for claws, staves, natural weapons or whips (§2.3).
* **Mid tier (type)** controls: the equip permission list per class row; which of the 4 weapon slots
  is used (combat model, specials row, weapon-level entry); the type name text; the hit-spark and
  hit-sound class (a hard-coded list); blacksmith rows; sort order.
* **Bottom tier (item)** controls: range, attack, ranks, effectiveness (triangle), stat bonuses,
  weapon spell, weapon special, and requirements (promotion, hero, sex).
* A new type that **reuses an existing slot's model and animations** needs data only, as long as
  each character uses at most 4 distinct weapon types over the whole game. **New behaviour**
  (hit class, new triangle relations, families as a real concept) needs small hooks in the SF3X
  cartridge. **New visuals** need X8PC sub-model blocks; a new mesh or new animations need X8PC
  model-format work that is not done yet.

## SF3X support (build 69)

* `patches/sf3x/weapon_types.json` registers new types: id, name (up to 14 characters), hit class.
  Cane 0x40 and Orb 0x41 (staves decade) so far.
* **Names:** X017's status-page base literal (0x0608BECC, 0x81B) points at virtual messages
  0x1800 + type. `src/sf3x.c virtual_name` returns the data file's name for a registered type
  (names block range 5) and the game's message 0x81B + type otherwise, in every bank.
* **Hit class:** `cart/weapons.c x014_hit_class` replaces X014 0x060907B0 through its pool word
  0x06090958. It uses the data file's 256-byte table (+0xE0) for a type it lists and the game's 13
  compares otherwise, so Elbesem Staff, Horn, Talon or Shuriken can be fixed by listing them.
* **Fifth weapon type (§3.5 hazard):** `cart/weapons.c x002_weapon_entry` wraps X002 0x0602C008
  (export stub literal 0x0602A284, pool words 0x0602AEEC and 0x0602C090). When all four entries
  belong to other types it returns a spare entry (cart scratch 0x02560D28: the type, level 0) instead
  of NULL. The type then works at weapon level 0, and the experience it earns is not kept.
* **Not yet:** class rows that list the new types (stats rows +0x73..+0x76, both copies). The
  roster work (the character sheet: growths, resistances, support type) edits the same rows.
  Blacksmith rows (§3.7) and new meshes (§6(c)) aren't covered either.

---

## 1. Three-tier model (family / type / item): verdict and evidence

### 1.1 How "family" could be derived, and how the code actually does it

| Candidate derivation | Where the code uses it | What it decides |
|---|---|---|
| `type / 10` (decimal decade) | **only X002 0x0602BE40** (`weapon_or_accessory`, export 62, stub 0x0602A318): `type*0xCCCCCCCD>>35` → 0 → −1, 1..9 → 0 (weapon slot +0x2C), ≥10 → 1 (accessory slot +0x2E). Called from equip 0x0602BE80 (pointer at 0x0602BF08), X007/X008/X023/X026/X027/X035 | weapon vs accessory vs not equippable |
| range `(type−10) < 0x5A` (10..99) | X023 0x0607BC80, X026 0x0607BC90, X027 0x0607A34C, X035 0x06088408 / 0x06088558 | show the "Range" line in shop, storage, blacksmith and guild lists |
| range `(type−2) ≤ 0x75` (2..0x77) | X012 0x0607337C | whether an equipped item supplies attack range (otherwise range 1–1) |
| `type ≤ 9` | X002 0x0602BC84 (equip check returns −1), X007 0x060570E4 (`< 10`, item use) | not equipment |
| `type == 1` | X023 0x0607928C / 0x06079B64 / 0x0607A004, X026 0x0607A70C | consumable "item" |
| `type == 0x81` | X002 0x0602BC84 (word 0x0602BD5E = 0x81); X027 word 0x0607BE3E = 0x81 ("AllMighty" rows) | accessory anyone may equip, bypassing the class list |
| item effective type (+0x0A, +0x0C) 1..8 | X013 0x06081754 (export 5) | weapon triangle and effectiveness (damage, special/crit chance) |

So the engine has **no family table and no family field**. The decade convention matters only for
the weapon/accessory split. Triangle-like behaviour is item data.

### 1.2 Each rule and the tier it is keyed on

| Rule | Tier key | Evidence |
|---|---|---|
| weapon vs accessory vs not equippable | family-ish (`type/10`) | X002 0x0602BE40 |
| type name in menus ("Sword Lv 2") | type (message 0x81B + type) | X017 0x0608BDA0 (0x0608BE66: `mov.l #0x81B`, `add type`) |
| who can equip | type, per class row (char × tier) | stats rows +0x73..+0x7A → record +0x5A..+0x61 (X033 0x060785CC); checked by X002 0x0602BC84 |
| equip requirements (promotion, 2nd promotion, hero, male, female) | item (+0x04 bits 1/2/4/8/0x10) | X002 0x0602BC84; hero list 0x0602D544 (0xFF-terminated) via 0x0602BC60 |
| weapon slot (combat model, specials row) | type (position in record +0x5A..+0x5D) | X002 0x0602B79C (export 60) |
| weapon level / exp / specials learned | type (4 entries per character) | X002 0x0602C008, 0x0602AB00; X033 0x06078E0C |
| attack bonus from weapon level | item AttackRank (+0x08) × that type's level | X002 0x0602AB00 → table 0x0602D39C |
| magic bonus from weapon level | item SpellRank (+0x09) × that type's level | X013 0x06081A54 → table 0x06086D04 |
| weapon spell on hit (stat type 0x11) | item, chance by that type's level | X002 0x0602AB00 → table 0x0602F734 |
| weapon-granted special (stat type 0x12) | item | X002 0x0602AB00 → record +0xAE |
| attack range, ranged/throw camera | item (+0x05: high nibble max, low nibble min) | X012 0x0607337C; X014 0x06090824 / 0x0608DC84 |
| triangle / effectiveness damage bonus | item (+0x0A/+0x0B, +0x0C/+0x0D) | X013 0x06081754, added in 0x06081E0C |
| special (crit) chance ±20 from effectiveness | item | X013 0x06082CE4 (attack), 0x06082DDC (counter) |
| hit sparks and hit sound | type (hard-coded list) | X014 0x060907B0 → 0x060908B4 → 0x06090990 |
| blacksmith results | type (+ material item) | X027 0x0607BC98, tables 0x0607CEE4 / 0x0607D830 |
| sort order in HQ storage | type (raw id ascending) | X026 0x0607CC54 |
| combat model / equip-screen model | character × tier × slot | X014 0x06098AC8 + table 0x0609AA00; X044 0x0607CB18 + table 0x0607E304 |
| AI | none by type (uses range, item flags +0x03, spell +0x16) | X012 0x06077B30, 0x060721C0, 0x060722F0; no item-type reads in X015 |
| double attack, crit modifiers by weapon type | **not found** (X013 reads items only at 0x060816E0, 0x06081A54, 0x06083F64; none reads +0x02) | — |

### 1.3 Weapon triangle: what it does exactly (X013 0x06081754, PD 0x06081774)

`eff(attacker, defender)` collects the attacker's four (effective type, power) pairs: weapon
+0x0A/+0x0B and +0x0C/+0x0D, then the same from the accessory (copied by 0x060816E0). It also
collects the defender's four effective types. The highest power among the attacker's entries that
apply is returned:

| Attacker effective type (SF3Tools EffectiveTypes.xml) | Applies when |
|---|---|
| 1 Sword | a defender entry is 3 |
| 2 Lance | a defender entry is 1 |
| 3 Axe/Mace | a defender entry is 2 |
| 4 Bow | defender movement type (+0x51) is 5 or 6 (flying) |
| 5 Magic/Rod | defender id ≥ 0x80 and class (+0x78) in list 0x06086C98 |
| 6 Holy/Ankh | defender id ≥ 0x80 and class in list 0x06086CB8 |
| 7 Demon/Wand | defender id ≥ 0x80 and class in list 0x06086CDC |
| 8 Vandal | defender id ≥ 0x80 and class in list 0x06086CF8 |
| 9 and up | never (falls through, no bonus) |

The bonus is **added flat to the damage** (0x06081E0C ends `return max(1, base) + eff`; also stored at
0x06087EAB). It also adds +20 to the special/crit trigger chance when the attacker is effective, and
−20 when the defender is effective against the attacker (0x06082CE4 and 0x06082DDC; SPECIALS.md row
C calls this "±20 friendship", but these calls are to 0x06081754). The defender's "family" in the
triangle therefore comes from the **effective types of the defender's equipped items**, not from its
weapon type.

Shipped data (S3 item table): every Dagger, Sword, Rapier, Blade, Katana and Wing uses eff 1; every
Lance, Spear and Halberd eff 2; every Axe, Tomahawk, Mace and Anchor eff 3; every Bow, Crossbow,
Shell **and Shuriken** eff 4; Rods 5, Wands 7, Ankhs mostly 6, Elbesem Staff 6; claws, gloves,
knuckles and beaks mostly 0; Horn 2; Talon 5; Whip 5. So "family" for combat purposes is a
designer convention on items, and it already cuts across decades (Shuriken is in the bow decade,
Rod/Wand/Ankh share a decade but use 5/7/6).

### 1.4 Free id space

The type is a u8 everywhere (item +0x02, stats rows, record +0x5A.., weapon-level entries). Usable
weapon ids are **0x0A..0x63 (10..99)**. Names exist only for **0x00..0x81** (130 messages starting
at 0x81B; the slots for unused ids hold "?").

| Decade (decimal) | Hex range | In use | Free weapon ids |
|---|---|---|---|
| 1 blades | 0x0A–0x13 | 0A–0F | 0x10–0x13 (4) |
| 2 polearms | 0x14–0x1D | 14–16 | 0x17–0x1D (7) |
| 3 axes/maces | 0x1E–0x27 | 1E–21 | 0x22–0x27 (6) |
| 4 — | 0x28–0x31 | none (message 0x843 for type 0x28 reads "Size": leftover) | 0x28–0x31 (10): **a whole unused decade** |
| 5 fist | 0x32–0x3B | 32–34 | 0x35–0x3B (7) |
| 6 staves | 0x3C–0x45 | 3C–3F | 0x40–0x45 (6) |
| 7 missiles | 0x46–0x4F | 46–48, 4A | 0x49, 0x4B–0x4F (6) |
| 8 natural | 0x50–0x59 | 50–52 | 0x53–0x59 (7) |
| 9 whip | 0x5A–0x63 | 5A | 0x5B–0x63 (9) |
| 10–12 accessories | 0x64–0x81 | 0x78 (in Masqurin's list, no items), 7A–7C, 81 | — (accessory ids, not usable for weapons) |

Total: **62 free weapon type ids**, 10 per decade at most. Decades are not a hard limit, because
nothing but the weapon/accessory split reads them. All S1/S2/S3/PD item tables use subsets of the
same ids (S1 has no Elbesem Staff, Horn, Talon or Whip), so the merged campaign has no conflicts.

### 1.5 What adding to each tier needs

* **New item (bottom tier):** data only. Set item +0x02 to an existing or new type; set range,
  attack, ranks, effective types, stats and requirements. Icons are per item. No code reads the type
  for icons: X011/X021 never read item +0x02, and SF3X's ICON_TABLES are per item.
* **New type (mid tier):** a free id from §1.4, a name in message 0x81B+id (in every X5 bank, §3.1),
  the id placed in class rows (stats +0x73..+0x76 for a real slot), blacksmith rows, and optionally an
  entry in the hit-class list (code). The details are in §6(a).
* **New family (top tier):** the engine has no such object. To get family behaviour:
  * Purely cosmetic families (grouping and sorting): put the types in the free decade 0x28–0x31, or
    in free ids of an existing decade. Sorting is by raw id (X026), so a decade groups items
    automatically.
  * Family combat rules: items can already pick any existing effective type 1..8. A new triangle
    relation, a new effective type (9+), or family-wide crit bonuses need a hook on X013 0x06081754
    (call sites below) driven by a cartridge table `type → family`, `family → (beats, bonus)`.
    A family-wide hit-spark or sound class needs a hook on X014 0x060907B0.
  * More than 9 weapon decades is impossible without patching 0x0602BE40 and the five 10..99
    display checks. It is also unnecessary, since 62 ids are free.
  * **Recommendation:** make family an explicit SF3X table (type → family id) rather than relying on
    `/10`, so families are not tied to id arithmetic. Hook points: 0x06081754 (export 5; callers
    0x06081E80 through pool 0x06081F00, 0x06082D48 through 0x06082DCC, 0x06082EB6 through
    0x06082F54, X007 0x06058B70 through stub 0x0608003C) and 0x060907B0 (caller 0x060908F6 through
    pool 0x06090958).

---

## 2. Data layouts involved

### 2.1 Item (X002 0x0602D54C, 0x18-byte rows, `item_ptr` = X002 0x0602BC48, export 37, stub 0x0602A1EC; id & 0x1FF)

+0 price u16 · **+2 type** · +3 flags · +4 requirements (1 promoted, 2 2nd promotion, 4 hero, 8 male,
0x10 female) · **+5 range (hi = max, lo = min)** · +6 ATK · +7 DEF · +8 AttackRank · +9 SpellRank ·
+0x0A/+0x0B effective type 1 / power · +0x0C/+0x0D effective type 2 / power · +0x0E..+0x15 four
(stat type, value) pairs (0x11 = weapon spell row in 0x0602F734, 0x12 = weapon special) · +0x16/+0x17
use-spell / level.

Ranges in S3 data: melee 0x11; Dagger, Spear and Tomahawk 0x21 (one Tomahawk 0x31); Anchor 0x21;
bows, crossbows, shells and shuriken 0x32 or 0x22.

### 2.2 Character record (X002, `get_char_record` 0x0602A3F8)

+0x0F sex · +0x2C equipped weapon (u16 item) · +0x2E equipped accessory · +0x30.. inventory · +0x2A/+0x2B
weapon spell / chance · **+0x38..+0x43 specials (4 slots × 3)** · **+0x5A..+0x5D usable weapon types,
+0x5E..+0x61 usable accessory types** · **+0x62 + 4i (i < 4): weapon-level entry {u8 type, u8 level,
u16 exp}** · +0x78 class · +0xAE weapon-granted special.

### 2.3 Class rows (X033 0x06079030 and an identical copy in X031 0x0604D7F4; 143 × 0x7B; SF3Tools Stats.cs)

+0 character, +1 class, **+0x4E..+0x59 specials (slot × 3)**, +0x6A movement, **+0x73..+0x76 weapon
types (slot 0..3), +0x77..+0x7A accessory types**. X033 0x060785CC (set class) copies +0x73..+0x7A into
record +0x5A..+0x61 (8 bytes).

Initial info (X033 0x0607D4E6, X031 0x06051CAA; 0x20-byte rows): +0x10 four {type, level, exp} entries
that seed record +0x62 (copied by 0x0601E580).

Weapon sets in the 142 class rows (S3): Rod/Wand/Ankh 23, Bow/Crossbow/Shell 19, Lance/Spear/Halberd 13,
Claw/Glove/Knuckle 12, Axe/Tomahawk/Mace 10, Sword/Rapier/Blade/Dagger 9, Katana/Shuriken 9,
Sword/Rapier/Wing 8, Beak 8, Anchor/Shell 6, plus cross-family sets such as Dagger/Spear/Tomahawk,
Rapier/Halberd/Mace and Sword/Blade/Mace. **Only the Synbios / Julian / Medion rows use all 4 slots.**

---

## 3. Every table and rule keyed by weapon type

### 3.1 Names

* Message **0x81B + type**, 130 entries (types 0x00..0x81, end at 0x89C), in the X5 text banks
  (`py\typenames_S3.txt`, decoded from X5ASBRK3.BIN). The block sits at the same index in **71 of the
  75 S3 X5 banks** (2304 or 2560 strings). Two banks have a different layout, and two are too short.
  A new name has to go into every bank, through the translation and text pipeline.
* Used by X017 0x0608BDA0 (status page: weapon type name and level of the current weapon's entry).
  The literal 0x81B at 0x0608BECC is added to the entry's type byte.
* Base per disc (same code pattern `mov.b @r8+,r4; extu.b; add r1,r4`): **S1 0x6ED, S2 0x782,
  S3 0x81B, PD 0x70C** (PD X017 0x0608BE74).
* Other 0x81B literals (X002 0x0602B710, X031 0x0604CC74, X033 0x060784B0) are **flag** ids passed to
  the flag functions 0x0602A090/9C/A8. They have nothing to do with names.

### 3.2 Equip checks

* **X002 0x0602BC84** (`can_equip(char, item)`, export 38, stub 0x0602A1F8): type ≤ 9 → −1. If
  type ≠ 0x81, the type must be found in record **+0x5A..+0x61 (all 8 entries)**, otherwise −2. Then
  requirements: bit 4 hero (0x0602BC60: char in list 0x0602D544) → −3; bits 8/0x10 sex → −4;
  bit 1 class > 0x1F → −5; bit 2 class > 0x47 → −6.
* **X002 0x0602BE80** (equip, export 41): runs `can_equip`, then `weapon_or_accessory` (0x0602BE40)
  picks +0x2C or +0x2E.
* Consequence: a weapon type listed in an **accessory entry** (+0x5E..+0x61) can be equipped as a
  weapon (the check scans all 8 entries, and `/10` sends it to the weapon slot).

### 3.3 Range and the ranged/melee split (item tier)

* X012 0x0607337C (PD ≈0x06073380): the first equipped item with type 2..0x77 gives min = lo nibble
  and max = hi nibble, otherwise 1/1. Used by map targeting and AI.
* X014 0x06090824 (PD 0x06090854): range class 2 if min ≥ 2 (bows), 1 if max ≥ 2 (thrown/reach),
  else 0. X014 0x0608DC84 (PD 0x0608DD54): "ranged scene" = class 2, or class 1 when the action code
  is 0x60, the distance is > 19, or 0x0609D160 ≠ 0.
* The range line is shown for types 10..99 (§1.1).

### 3.4 Hit sparks and hit sound (type tier, hard-coded)

* **X014 0x060907B0** (PD 0x060907E0, same 13 compares): the equipped weapon type of the scene unit.
  * Class **2 (blunt)**: 0x00 (none), 0x20 Mace, 0x32 Claw, 0x33 Glove, 0x34 Knuckle, 0x3C Rod,
    0x3D Wand, 0x3E Ankh, 0x46 Bow, 0x47 Crossbow, 0x21 Anchor, 0x5A Whip, 0x50 Beak.
  * Class **3**: 0x48 Shell.
  * Class **1 (edge)**: everything else, which includes every unknown or new type, and also
    **0x3F Elbesem Staff, 0x4A Shuriken, 0x51 Horn, 0x52 Talon** (Elbesem Staff probably by oversight).
* 0x060908B4 stores the class at 0x0609D118 (scene struct 0x0609D0E0 + 0x38) and the hit sound
  **0x218** (classes 1 and 2) or **0x223** (class 3) at 0x0609D36A.
* 0x06090990 draws the sparks: 1 → slash particles, 2 → particles plus rings, 3 → explosion. These
  are overridden for animation codes 0x40/0x50 and for some status flags.
* S1/S2 X014 contain no such compare chain (a different combat build, not audited).

### 3.5 Weapon level, exp, specials (type tier, per character)

* **0x0602C008** (export 49): finds the entry in record +0x62 whose type equals the equipped weapon's
  type, or claims the first empty one (4 entries). It returns **NULL when all 4 belong to other
  types**. 0x0602AB00 (stat recompute) claims an entry in the same way at its end.
* Exp: X013 0x06080A8C → 0x0602C060 adds exp, capped at 0x270F. There is a separate cap for
  unpromoted characters (0x06080B38).
* Level-up: X033 **0x06078E0C**. When exp ≥ thresholds **70 / 150 / 250 / 9999** (0x06079020), the
  level goes up by one. Then the class row slot whose type (+0x73..+0x76) equals that type is found,
  and special +0x4E + 3·slot + (level−1) is copied into record +0x38 + 3·slot + (level−1). If the type
  is in no slot, the level still rises but no special is learned. X031 0x0604D5D0 is the same code.
* Effects of weapon level:
  * AT bonus `table[AttackRank*4 + level]` at **0x0602D39C** (rows 0/0/0/0, 0/3/6/9, 0/4/7/11,
    0/5/9/15, 0/8/15/30).
  * Magic bonus `table[level*5 + SpellRank]` at **0x06086D04** (X013 0x06081A54).
  * Number of specials available = level (X013 0x060839D4).
  * Weapon spell chance by level (0x0602F734, 31 rows of {spell, chance lv0..3}).
  * Special roll `12 − 3·level` (X013 0x0608434C).
* **Hazard:** a character with 4 entries already used who equips a 5th type gets NULL from
  0x0602C008. 0x0602AB00 (at 0x0602AD82), X013 0x060839D4 and X017 0x0608BDA0 then read
  `*(NULL+1)`, a BIOS ROM byte: garbage weapon level, specials and AT bonus. In shipped S3 data the
  Synbios, Julian and Medion initial entries already hold Sword/Rapier/Blade/Dagger.

### 3.6 Slot selection (see §4)

X002 0x0602B79C (export 60, stub 0x0602A300) is used by X013 0x060839D4 (specials), X014 0x06098AC8
(combat model), X044 0x0607CB18 (equip-screen model) and X046 0x06041820 (test driver specials).

### 3.7 Blacksmith (X027, type tier)

* **Two identical 58-row copies, 0x28 bytes each:** 0x0607CEE4 and 0x0607D830 (PD: first copy at
  0x0607CEEC; second copy not located). Each row: material item u16, weapon type u16, 8 × {item u16, weight u16}, +0x24 u32.
  * Materials: Large Mithril 0x65 (types 0x0A..0x5A, one row each, 25 types),
    Small Mithril 0x66 → 0x81, Dark Matter 0x67 (7 types), Orihalcon 0x11E (25 types).
* 0x0607B4A4 searches the first copy for the material (index into 0x0607CEE0, terminator −1).
  0x0607BC98 then works on the second copy from that index. It prefers a row whose type equals the
  equipped weapon or accessory type ("Now EQ Ok"), otherwise any type in record +0x5A..+0x61
  ("EQ List Ok"); 0x81 rows are "AllMighty". Candidates are filtered with `can_equip`, with a fallback
  that accepts −5/−6 for non-P2 characters.
* Both copies run to the end of the module (0x0607E174), so there is **no slack** for new rows.
  Adding rows means relocating the table (cartridge) and repointing 0x0607B4F0, 0x0607BE58,
  0x0607BF6C, 0x0607C184 and 0x0607C190, or replacing rows.

### 3.8 Sorting, shops, menus, icons, AI

* X026 0x0607CC54 merge-sorts HQ storage by raw type byte (ascending).
* Shops (X023) group items by `weapon_or_accessory` (0x0602BE40 in 5 functions) and show range for
  types 10..99. There is no per-type category table.
* Icons are per item; no type read exists in X011/X021.
* AI: no reads of the type. X015 has no item reads. X012 uses range and item flags.

### 3.9 Debug and test

X046 0x06041414 (combat-scene test driver) picks the first item id whose type equals class row
+0x73 + slot. X018 0x060883DC (debug class/level/skill editor) shows weapon level per type.

---

## 4. From weapon type to slot, model, animation and specials

1. **Slot** = index of the equipped weapon's type in record **+0x5A..+0x5D** (0x0602B79C). The result
   is **0 when the type is not among the first 4**, when no weapon is equipped, or when id ≥ 0x80.
2. **Model** = `char*16 + tier*4 + slot`. Tier comes from 0x0602B044 (class < 0x20 → 0, < 0x48 → 1,
   else 2). Ids > 0x3B → 0 (SF3X hook `x014_model`). Enemies (bit 0x80) use their own path.
3. **Model table** X014 **0x0609AA00** (PD 0x0609AAB4), with an identical copy in **X044 0x0607E304**
   (used at 0x0607CC8E). Rows are 12 bytes per character: {GFS index 0x317+char → X8PCnnX.BIN,
   sub-model stride, 16-bit mask (bit tier*4+slot)}.
   * 0x06098C58: sub-model index = number of mask bits below that bit, or **0 when the bit is not set**.
     The fallback is therefore the file's first sub-model: usually the unpromoted slot-0 look.
   * 0x06094854 reads the file at `stride * index`, so X8PCnnX files are concatenations of
     fixed-stride X8PC blocks.
   * 0x06098C24 falls back to row 0 when the mask is 0.
   * S3 has 59 valid rows (0..58). Row 59 (Jane) is garbage in S3 and valid in PD (mask 0x0100).
4. **Animations** come from the sub-model's own list, keyed by code: 0x30 melee, 0x60 ranged,
   0x70 counter, 0x80/0x90/0xA0 for the special's position in the 3-special row, 0xF0 weapon-granted
   (SPECIALS.md; X014 0x060963B8). The weapon mesh is baked into each sub-model.
5. **Specials** offered = record +0x38 + 3·slot, first *level* entries, where level is that type's
   weapon level (X013 0x060839D4), plus the weapon-granted special at +0xAE.

**Type not in any of the 4 slots** (for example listed only in an accessory entry): the weapon can
still be equipped. It uses the slot-0 model and the slot-0 specials, limited by its own weapon level,
and never learns specials. It still claims a weapon-level entry, or gets NULL (hazard, §3.5).

**Scope of each piece of data:**

| Data | Scope |
|---|---|
| usable types, slot order, specials | per class row (character × tier) |
| model availability | per character × tier × slot |
| weapon levels | per character, keyed by type, kept across class changes |
| name, hit class / sound, blacksmith rows, sort position | global per type |
| range, power, triangle, ranks, bonuses, requirements | per item |

---

## 5. Constants, comparisons and limits that constrain new type ids

* u8 everywhere. Weapons must be **0x0A..0x63** (0x0602BE40). The display checks assume 10..99.
  X012 counts 2..0x77 as range-giving.
* 0x00 none, 0x01 consumable, 0x02..0x09 never equippable, **0x81 reserved** (universal accessory).
* Names exist only for ids ≤ 0x81.
* 4 weapon types per class row (slot index searches 4; level-up searches 4). 8 equip entries in total.
* **4 weapon-level entries per character, lifetime, first-come.**
* Hit class: a fixed list of 13 exact compares (no table).
* Blacksmith: 58 rows × 2 copies, full module.
* Model mask: 16 bits per character (3 tiers × 4 slots used). The table has 59 rows in S3.
* False positives from the earlier constant scan (`py\cmpscan_S3.txt`):
  * X002 0x0602A7F8, 0x0602B044, X013 0x06081FA8 / 0x06082268 / 0x06086818, X024 0x0028D628 compare
    **class** (+0x78) against 0x1F/0x3F/0x47.
  * X013 0x06084804 / 0x0608495C / 0x06085A18 compare spell or effect ids.
  * X014 0x0608B984 / 0x0608EAC8 / 0x0609204C / 0x06094A10 compare action, animation or model ids.
  * X003, X006, X007 0x0605A1D0 and X008 hits are unrelated.
  * The only real type compare chain is X014 0x060907B0.

---

## 6. What a new weapon type needs, end to end

### (a) A new type that reuses an existing slot's model and animations (data only, feasible now)

1. Choose a free id (§1.4). The decade only affects sorting and naming.
2. **Name:** message 0x81B+id in every X5 bank (71 banks in S3; PD base 0x70C).
3. **Items:** set +0x02 = id and the per-item behaviour fields (range, ATK, ranks, effective types,
   stats, requirements).
4. **Equip:** in **both** class-row copies (X033 0x06079030 and X031 0x0604D7F4), put the id in
   +0x73+k for the class rows that should use it, where slot *k* already has a model for that
   character and tier (X014/X044 mask bit set):
   * It either *replaces* the slot's old type for that class, or shares the slot with it. Sharing is
     only possible through the accessory-entry trick below, because each slot holds one type.
   * For characters with a free 4th slot and no model bit, the model falls back to sub-model 0
     (wrong tier and weapon look).
   * Alternative: put the id into a free **accessory** entry (+0x77..+0x7A). The weapon becomes
     equippable, uses the slot-0 model and specials, and learns no specials.
5. **Weapon levels:** keep each character's lifetime set of distinct weapon types at most 4, or
   replace a type in the initial info (X033 0x0607D4E6, X031 0x06051CAA). Otherwise the NULL hazard
   in §3.5 applies.
6. **Specials:** the slot's row in class rows +0x4E+3k (reused or edited).
7. **Blacksmith:** add or replace rows in both X027 copies (no slack), or accept that mithril cannot
   produce the type.
8. Nothing else is needed: shops, menus, AI, sorting and the equip screen follow automatically.
   Hit sparks will be "edge" unless step (b) is done.

### (b) New behaviour (range, rules)

* Range, power, crit/stat bonuses, weapon spell and weapon special: **item data, no code.**
* Hit spark and sound class: **small code hook** on X014 0x060907B0. Replace it with a cartridge
  table lookup by type, through literal 0x06090958 at call site 0x060908F6. The same hook would fix
  the Elbesem Staff, Horn, Talon and Shuriken classes.
* Triangle and effectiveness for new families, new effective types (≥ 9), or family-wide crit
  bonuses: **hook X013 0x06081754** (export 5 and the three internal call sites) with a table-driven
  version. Damage (+flat) and ±20 special chance follow automatically.
* More than 4 weapon types per character: widen record +0x62 entries into the SF3X extension block,
  patch 0x0602C008, the tail of 0x0602AB00, X033 0x06078E0C and X031 0x0604D5D0, and add NULL guards
  in X013 0x060839D4 and X017 0x0608BDA0. Moderate work.
* More than 4 weapon slots per class: not feasible cheaply. The model id packs the slot into 2 bits,
  and the mask is 4 bits per tier.

### (c) New visuals

* **Re-use** another slot's sub-model: set the mask bit and point the sub-model at a copied block.
  Data only, but each X8PC block costs disc space (stride 0x1F800..0x5A000, about 126..369 KB).
* **Recolour per weapon type:** the SF3X recolour hooks already sit on the texture load
  (X014 0x06094CF8 → `x014_tex`, X044 0x06079098 → `x044_tex`). A rule keyed on the unit's equipped
  weapon type would give a distinct weapon colour with the same mesh. Cartridge code, feasible now,
  if the weapon's texels can be told apart from the body's.
* **New mesh or animations:** these need X8PC chunk 2+ (model and animation) format work. Only the
  texture chunks are decoded (`tools\recolour\x8.py`). MODELS.md has notes on animation tables:
  attack flag 0x1000, at most about 8 attack animations per model. **Not feasible yet.**
* New hit-spark styles: X014 0x06090990 code. New special visuals: EFFECT.BIN overlays (SPECIALS.md §2).

### PD / S1 / S2

* PD's engine matches S3 for everything audited; shifted addresses are in §7. Elbesem Staff, Horn,
  Talon and Whip exist in PD as in S3.
* S1/S2 use the same type ids, and their X002 has the same `/10` classifier (S1 0x0602B79C region,
  S2 0x0602B9CC) and slot-claim code. Their X014 has no hit-class chain and was not audited. Their
  name bases are 0x6ED / 0x782.

---

## 7. Address map S3 → PD (found by byte signature)

X002: 0x0602AB00→0x0602AB0C, 0x0602B044→0x0602B050, 0x0602B79C→0x0602B744, 0x0602BC48→0x0602BC00,
0x0602BC84→0x0602BC3C, 0x0602BE40→0x0602BDF8, 0x0602BE80→0x0602BE38, 0x0602C008→0x0602BFC0,
0x0602C060→0x0602C018, rank table 0x0602D39C→0x0602D44C, weapon spells 0x0602F734→0x0602F820.

X013: 0x060816E0→0x06081700, 0x06081754→0x06081774, 0x06081A54→0x06081A74, 0x06081E0C→0x06081E2C,
0x060839D4→0x060839F4, 0x06080A8C→0x06080AAC, magic table 0x06086D04→0x06086BE0, class lists
0x06086C98→0x06086B74 (+same deltas).

X014: 0x060907B0→0x060907E0, 0x06090824→0x06090854, 0x060908B4→0x060908E4, 0x06090990→0x060909C0,
0x06098AC8→0x06098D0C, 0x06098C24→0x06098E34, 0x06098C58→0x06098E68, model table 0x0609AA00→0x0609AAB4,
0x0608DC84→0x0608DD54.

X017 0x0608BDA0→0x0608BDA8 (name base 0x70C), 0x0608D420→0x0608D428. X027 0x0607BC98→0x0607BCA0,
0x0607B4A4→0x0607B4AC, table 1 0x0607CEE4→0x0607CEEC. X033 0x06078E0C→0x06078E48,
0x060785CC→0x06078608, thresholds 0x06079020→0x060791F4. X023 0x0607BC80→0x0607BC88.

---

## 8. Side findings (bugs and quirks)

* Elbesem Staff (0x3F) gets edge sparks and sound; the chain stops at 0x3E.
* NULL weapon-level entry reads when a character exceeds 4 weapon types (§3.5).
* S3 model table row 59 (Jane) is garbage data rather than zero, so 0x06098C24 does not fall back
  (PD fixed it). This is probably what the Jane Sprite Fix patch addresses.
* Effectiveness gives ±20 special chance (X013 0x06082CE4 / 0x06082DDC). SPECIALS.md row C attributes
  ±20 to friendship; worth re-checking there.

## 9. Scratch files

`py\items_S3.txt` (types, ranges, effective types per item) · `py\typenames_S3.txt` · `py\smith_S3.txt` ·
`py\stats_S3_X033.txt` / `_X031.txt` / `stats_PD_X033.txt` · `py\modeltab_S3.txt` / `_PD.txt` ·
`py\item_type_readers.txt`, `xref_items.txt`, `cmpscan_S3.txt` · helpers `py\wlib.py`, `litval.py`,
`cgrep.py`, `x5names.py`, `cross.py` · decompiles `decomp\S3\<module>\`.
