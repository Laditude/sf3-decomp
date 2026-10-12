# Special attacks (S3 engine)

What defines a special attack, how it is chosen, how its picture is made, and what adding new ones
needs. S3 addresses (X013 at 0x06080000, X014 at 0x06088000); PD addresses where checked.
Sources: disassembly of `Work\S3`, SF3Tools (`Rika\SF3Tools_v2024-11-10`). Marked **verified** where
re-read from the binary for this document.

## 1. Data that defines a special

| # | Where | Size | Fields | Used by |
|---|---|---|---|---|
| A | **X013 0x06086D18** (PD 0x06086BF4) — verified | 256 × 4 bytes | b0 trigger mask (bit 0 attack, bit 1 counter); b1 min power, or **100 = fixed-power mode**; b2 mid power, or the **element** in fixed mode; b3 max power, or the **fixed power** | power 0x060829F0; candidate list 0x060839D4. Literals 0x06082B0C, 0x06083AA8 (verified). SF3Tools: Unknown1 / DamageCalc / ExtraPow / Pow |
| B | X013 status lists from 0x0608711C: 0-terminated byte lists of special ids | — | drain 0x0608711C; death, 1 roll 0x06087128; death, 2 rolls 0x06087140; (unused copy 0x06087148); freeze 0x06087150; sleep 0x06087158; slow 0x06087160; paralyse 0x0608716C; charm 0x06087180; confuse 0x06087188; illusion 0x0608719C; antimagic 0x060871AC; poison 0x060871B4; unknown (empty) 0x060871BC; penetrate armour 0x060871C0 (+30% of target DEF); banned for some monster classes 0x060871C8 | membership test 0x06082608; status applied in 0x06083590, **first match only** (order: slow, sleep, confuse, illusion, antimagic, paralyse, poison, charm, ?, freeze) |
| C | X013 0x060871DC / 0x060871E4 | 2 × 8 | trigger % by number of eligible specials (3/20/30/40/50), attack and counter; plus attacker +0xAA, **+20 if the attacker's weapon is effective against the defender, −20 the other way round** (X013 0x06081754, called both ways, verified), then support/friendship bonuses (0x060863E4, types 2 and 8) and status modifiers, capped at 100 (0x06082CE4) | SF3Tools "Critrate" |
| D | X013 0x060827A2… (immediates) | — | which candidate fires: 2 → 40/60, 3 → 30/30/40, 4 → 20/20/25/35 (later slots favoured) | SF3Tools "SpecialChance" |
| E | **X013 0x06087B0C** (PD 0x060879F8, identical) — verified | 216 × {u16 id, u16 descriptor} | bits 0–7 **effect type** (0–36), bits 8–11 **variant** (0–10 used); missing id = no effect overlay | linear search 0x060869CC (count 0xD7/0xD8 in code); literal 0x06086A08 (verified); result to X014 0x0609D36C |
| F | **X014 0x0609B164** (PD 0x0609B24C) | 37 × s16 | effect type → EFFECT.BIN slot (69 slots of 0x8000, shared with spells; spells use 0x0609B0D0) | 0x06098F28: `(desc & 0xFF) % 37` |
| G | character record (X002) | bytes | +0x38..0x43: 4 weapon slots × 3 special ids (from X033 stat rows +0x4E..0x59); +0xAE weapon-granted special (item stat type 0x12); +0x62+4i weapon level (specials unlocked per slot). Monsters use only +0x38..0x3B | 0x060839D4 (also X013 export 10; X017 lists specials with it) |
| H | names: X5 message **0x71B + id** | 256 slots | 0x71C Critical Hit … 0x818 Hell Napalm; 0x81B starts the next table | X003 text code 7, X017, X046 |
| I | X045 (file 0x1E3) export 0, table 0x060A0660 | — | keyed by (combat model, special, animation code); probably the battle cry (inferred) | X014 0x0608A1B8 |

**Ids in use (verified):** 251 of 256. Free: **0x12, 0x13, 0xFE** (0x00 = none, 0xFF = end mark).
Trigger masks: 250 attack-only, 1 counter (id 2), 85 in fixed-power mode.

**Damage.** Random mode: `r = rand(8) + rand(8)` (0–14); power interpolated min→mid for r ≤ 7,
mid→max above. Fixed mode: `pow × (100 − target resistance[element]) / 100`, resistance at target
+0x8D+element, clamped ±100. The special's power is **added flat** to the normal ±15% damage
(0x06082BE4).

**Ids with hard-coded behaviour:** 1 Critical Hit and 2 Counter (defaults when nothing qualifies);
0x0F forced while +0xA8 (berserk) is set; 0x09 always poisons; 0x0D damage = target HP; 0x11 damage
= HP − 1; ids ≤ 2 use the normal animations.

## 2. How the picture is made

- **Animation comes from the weapon slot, not the special.** 0x06083AAC finds which slot holds
  the special: weapon-level slot 0/1/2 → animation code 0x80/0x90/0xA0; weapon-granted → 0xF0; no
  special → 0x30 melee, 0x60 ranged (distance > 1), 0x70 counter (monsters' 4th special also gets
  0x80: slot % 3). The combat model is `character × 16 + tier × 4 + weapon slot` (X014 0x06098AC8,
  SF3X hook `x014_model`); each X8PC model file has its own animation list keyed by these codes
  (0x060963B8), each animation a list of {frame, event}.
- **Effect:** descriptor → effect slot (table F) → 0x060896BC loads one 32 KB EFFECT.BIN overlay to
  0x06048D00 and runs it. Particles, background darkening, colours and the fire/ice/chromatic
  model overlays are **code inside that overlay**, which calls X014 exports (e.g. 0x0608A8D4,
  apparently a screen colour transition). The overlay reads the variant itself (slot 44 decodes
  `(desc >> 8) & 0xF`), so a variant is a per-overlay colour/behaviour switch.
- **Why projectile specials clash with some animations.** X014 0x0608BBB8 starts the overlay at the
  attack animation's first event-6 frame (capped at 45; 30 if none). Overlays query the attacker's
  animation under the same code: 0x06088240 counts type-6 (hit) events, 0x06088234 tests for event
  types 4/5. Slot 44 (type 0: Sonic Wave v0, Dimension v3, Twin Wave, Force Edge, Prism Ray…) takes
  a fallback path when the animation has neither event 4 nor 5. Silent Kill is type 13 variant 1
  (slot 39, shared with Laser Edge and Das Ende). A projectile special in a slot whose animation is
  a dash or multi-hit therefore fires at the wrong moment or the wrong number of times. An editor
  can warn about this by reading the animation's event list for each character that has the
  special in that slot.

## 3. Editor record (one window per special)

| Field | Stored in |
|---|---|
| id, name | message 0x71B + id |
| triggers: attack, counter | A b0 |
| power: range (min / mid / max) or fixed (power + element) | A b1–b3 |
| drain; death (1 or 2 rolls); penetrate armour; monster-class ban | list membership (B) |
| status (one; several allowed with a warning that only the first applies) | list membership (B) |
| effect type 0–36 + variant 0–15, or none | E |
| EFFECT.BIN slot (warn: shared by every special of that type) | F |
| battle cry entries (optional) | I |
| read-only: used by (characters' weapon slots, weapon items, monsters); animation-event check per user; hard-coded-id notes | derived |

Particles, background and colours are **not data**: they are chosen by picking an effect type and
variant. New looks need new or modified EFFECT.BIN overlays (SH-2 code), which is a later stage.

## 4. Adding specials

1. **Now, no engine change:** edit the 251 existing specials and reuse ids nothing references.
   Scan of S3 data (X033 stat rows +0x4E..0x59, 143 rows; X002 items with stat type 0x12, 300
   items; X019 monsters +40..+49): **240 of the 251 are referenced** — 99 by weapons only, 93 by
   characters only, 24 by monsters only, 24 shared. Never referenced: 0x05, 0x06, 0x07, 0x0C, 0x0D,
   0x0E, 0x0F, 0x85, 0xB1, 0xB2, 0xB7 (0x0D and 0x0F have hard-coded behaviour; the low ids may
   too). With the three free ids that leaves **about 9 usable ids**, so new specials in any number
   need step 2. S1/S2/PD specials missing from S3 need ids as well.
2. **More than 256 specials (16-bit ids).** Much of the code is already 16-bit (current specials
   at 0x06087EB4/0x06087EB6, u32 candidate buffer with `shll2` indexing, u16 descriptor key, X014
   0x0609D142/0x0609D0BA). What breaks:
   - byte storage: record +0x38..0x43 and +0xAE, X033/X031 rows, item stat values, monster
     records, and the 0-terminated status lists;
   - table A cannot grow in place (status lists follow it): move it to the cartridge and repoint
     the literals at 0x06082B0C and 0x06083AA8;
   - names: 256 message slots from 0x71B (X003, X017, X046 add the base);
   - table E's count (0xD8) is in code; every special with a visual needs an entry;
   - effect types: 37 (modulus and X014's table); variants are 4 bits.
   Plan: SF3X cartridge tables (A, B as bit flags per id, E, names) keyed by u16, hooks on the
   handful of functions above, and wider fields in the character record's SF3X extension block.
3. **New effect looks:** EFFECT.BIN overlay work (decompile an overlay, then parameterise it).

## 5. Open questions

- What the unknown-status list (0x060871BC) applies; the death-roll chance (table 0x06087268).
- Whether all overlays use the variant consistently; exact meaning of animation events 4 and 5.
- What the X045 table really is; why table E has key 0x103; how monster records fill +0x38..0x3B.
- PD addresses beyond tables A, E and F not cross-checked.

## 6. SF3X build 16: specials 0x100..0x1FF

**Data:** `patches/sf3x/specials_ext.json` → data file +0x38 (`cart/specials.c`):
- `specials`: name (1–14 ASCII), triggers (attack/counter), power `[min, mid, max]` or
  `{"fixed": n, "element": e}` (elements: 0 earth/none, 1 fire, 2 ice, 3 spark, 4 wind, 5 light,
  6 dark), `status` list (first that applies wins, as the game), `drain`, `death` (1/2 rolls),
  `penetrate`, `monster_ban`, `effect` `[type 0..36, variant 0..15]` (an existing overlay) or null.
- Overrides (no record storage needed): `characters` (character + game class → 4 weapon slots × 3
  specials), `items` (a weapon's special), `monsters` (monster id → 4 specials). Specials by name or
  game id. `"test": true` entries are test-roster only (current placeholder: "Test Wave" on Julian).

**Hooks (X013; ids below 0x100 go to the originals):** candidate list 0x060839D4 (also X013 export
10, used by X017's status list), slot/animation 0x06083AAC, power 0x060829F0, status-list test
0x06082608, effect descriptor 0x060869CC. Names: message 0xC00 + id (X003 text code 7, X017 status
list, X046), served like class names.

**Checked:** sh2emu on state 5 — units without overrides get exactly the original candidate lists;
Julian's list has 0x100; fixed power 40 vs 15% resistance → 34; descriptor 0x8300; sleep flag set,
poison not; names "Test Wave" and the game's "Thunder Shock" (0x1C) through the new base. Beetle: the
game chose special 0x100 for a monster with an override (trigger forced to 100%) through the hooks.
X014's per-special animation table (0x06098D50, 121 entries) compares the full id, so new ids fall
back to the default animation; X045's battle-cry lookup is keyed the same way.

**Crash found and fixed (build 19):** the combat-scene crash first seen with a monster was not a
model limitation. A battle message that embeds a special's name (text code 7, e.g. "<unit>'s
<special>!") goes through X003's *nested* message reader (0x06039494 / 0x060394F4), which builds
15/16 had not hooked: with the name base moved to 0xC00 it read past the text bank. Build 19
hooks both readers (`sf3x_msg_open2`, `sf3x_msg_byte2`); class names in messages (text code 0x13,
e.g. promotion messages) had the same problem and are fixed with it. `sp_slot` still gives a
monster the normal attack animation where its own slot held no special, since a monster's model
only has the special animations of the specials it really has; since build 21 characters with a
monster's look (whose combat model is the monster's) always use the normal attack animation for
specials. Effect overlays that wait for an animation event the animation lacks (projectile types:
Sonic Wave, Dimension, ...) still stall the combat scene: the editor must test or flag those pairs.

**Not yet seen live:** a party character firing a new special in Beetle (the test battle had no
target in Julian's reach). Do this with one of the saves you're collecting, or a debug battle.
