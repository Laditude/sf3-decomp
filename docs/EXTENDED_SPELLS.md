# Extended spells on the Saturn: the plan for about 120 spells (`EXTENDED_SPELLS`)

**Status (4 Dec 2026, branch `extended-spells-plan`): plan and measurements only. No engine change.**

**The owner's question (4 Dec 2026):** "Are we able to extend spells to ~120 yet?"

**The answer in short.** Not yet: no switch reads a spell past the game's own count (74; the PD 77). But nothing blocks
it. A spell id is one byte everywhere and is good up to 127. All but one of the per-id tables are reached through a few
accessors that the decomp already has in C (`x002_spell_row`, `SPELL_ICON_OFS`, `bank_spell_msg`, `x013_fx_code`). The
data fits **with no cartridge and no resident work RAM**: the rows go in a small part of each text bank, and the names
and descriptions go in strings every bank already carries at the same ids. The work is about seven agent phases (section 9).
New spells reuse the game's own animations and behaviours. A truly new animation is new C in a new EFFECT.BIN block, an
optional later step.

**Sources.** `docs/ENGINE_NOTES.md` "Spell ids past 0x49", "Spell effects keyed by id", "Spell damage per target";
`docs/WIDE_IDS.md` section 7 (`OPT_WIDE_SPELLS`, PC only: the accessor layer reused here); `docs/EXTENDED_SPECIALS.md`
(the precedent for a Saturn id extension as a switch); `docs/PD_STANDALONE.md` 9.7 (`BANK_PD_COMBAT`: the PD's spells
74-76 already get their own rows, names and effect codes in the decomp, a small worked example of the same thing);
`docs/TEXT_BANKS.md`; `docs/RAM_SLACK.md`; the decomp's C at main b8142e8f.
**Found during the SF3X builds (deprecated; research only):** `docs/SF3X_REFERENCE.md` (sections "Spell ids past 0x49",
"Spell effects keyed by id", "SF3X build 71's behaviour ids", "Spell damage per target", "Spell presentation", "Status AI")
and `docs/PROGRESS.md` rows 70-76. Methods and pitfalls only; no SF3X code, data, patch or fix is used. Every change below
is new decomp C behind `EXTENDED_SPELLS`.

Anything not read in the code or measured is marked *(unproven)*. Line numbers are those of main b8142e8f; function names
and addresses are stable.

---

## 1. Ids: how far a byte goes

- **Stores (one byte each):** a unit record's spell slots +0x24 / +0x26 / +0x28 ({id, level}) and the weapon spell +0x2A; a class
  row's 12 learned spells (X031 / X033, row +0x2B + 3 k); an item row's use spell (+0x16); a weapon-spell row (X002 0x0602F734, +0);
  a monster row's four slots (+0x14..+0x1B). None can grow, and none needs to below 128.
- **Carriers (16 bits or more already):** `ACT_SPELL` (X013 0x06087E8A, s16), the action list, the AI's `act[]`, the menu
  words `SPELL_ID(k)`, script words. Nothing to change.
- **The 127 ceiling:** X003's text code 21 (`x003_expand` 0x060398B4, x003.c 1565) masks the id with 0x7F. The class rows'
  learned spell is read as `(s8)` in X031 / X033, so ids from 128 never match a record byte. Both are fine up to 127 and
  would need changing for 128-255 (question XS3).
- **Free ids:** S3 uses 0-73. The PD uses 74-76 (Demon Breath, Iom Beam, Poison Blow; `BANK_PD_COMBAT`). **The plan gives 74-76
  to the PD's spells in every scenario and new spells 77-127: 51 new ids** (question XS2). With 74-76 counted, that makes 128
  spells in all, above the "~120" asked for.

## 2. Every per-id table and id-limited site (Saturn, ids 74-127)

From the C of `decomp/s3` and the sweep in ENGINE_NOTES (16 Oct 2026: 1ST, X001-X049, the scene modules; nothing else points
at these tables). "Change" is what `EXTENDED_SPELLS` does there.

### 2.1 Tables indexed by the id

| Table | Module, address | Entry | How the id is read | Change |
|---|---|---|---|---|
| Spell records | X002 0x0602F16C, 74 rows (the PD 77: rows 74-76 at 0x0602FF00) | 20 B: {target, kind (+ 0x80 field use), element, formula}, then 4 levels x {range max/min nibbles, area, MP, power} | only through `x002_spell_row` (X002 export 39, ORIG 0x0602C3C0; x002.c 1108): `0x0602F16C + 20 * id`, ids past 255 read row 0. Callers: X007, X008, X011, X012, X013 (`x002_spell`), X017, X021, bestiary.c | ids 74-127 return the row in the bank's spell part (3.1). One function; every caller follows. The weapon-spell table right after the rows (0x0602F734) is why the rows can't grow in place |
| Menu icon offsets | X011 0x0606B980, X021 0x06069FF8, X026 0x0607D62C, X032 0x06090488 (identical); 75 u32 (74 and an end word nothing reads). X017 reads X011's through data word 0x06068030. PD copies: `decomp/pd/x026.c` 0x0607A3A8, `decomp/pd/x032.c` 0x06090538 | u32 offset; icon = `0x002D0000 + 0x12A48 + table[id]` in ITEM_CG.DAT, decompressed by 0x06012FF8 to its own end | `SPELL_ICON_OFS(SPELL_ICONS, id)` (wide_spells.h; x011.c 605, x017.c 404, x021.c 567, x032.c 3264); X026 indexes `SPELL_ICONS[...]` directly (x026.c 613) | each table becomes 128 entries (512 B) at the end of the module's code region. With SCENARIO_BANKS the spells' table already moves there (banks.h `BANK_X026_SPELL_ICONS`, for Extended items), so this is that move with 128 entries instead of 75. X026 goes through `SPELL_ICON_OFS` too |
| Combat effect slot | X014 0x0609B0D0, 74 s16 (the PD 78); X044 0x0607E9D4 (a dead copy: no callers) | EFFECT.BIN block | `x014_effect_slot` (ORIG 0x06098F28, x014.c 9225): `table[(u8)k % 74]`, k = the effect word from X013 | **none.** A new spell's effect word is built from its *animation spell* (2.3, 6), so its low byte is always an original id |
| Effect codes | X013 0x06087A58, 45 rows {spell, level, u16 code}; else `spell \| level << 8` | 4 B | `x013_fx_code` (ORIG 0x06086978, x013.c 590), called by `x013_spell_fx` (0x06083D14) | the pair is mapped first: id 74-127 becomes {animation spell, animation level of this level} (6) |
| Names | text bank, 0x4D2 + id (items' names follow at 0x51C) | message | `bank_spell_msg(sp)` (banks.h 193) in X003 (code 21), X013 (`x013_cast_message` 0x06083CAC); literal `0x4D2 +` in X008 (x008.c 2633), X011 (558), X017 (1044), X021 (520), X032 (3176), bestiary.c (`MSG_SPELL`) | `bank_spell_msg` maps 74-127 to the strings of 4.1; the literal sites call it (`SPELL_NAME_MSG`) |
| Descriptions | text bank, 0x35C + id (items' descriptions follow at 0x3A6) | message | literal `+ 0x35C`: X011 (733, 744), X017 (2101), X021 (695 ...), X032, bestiary.c (`MSG_SPELL_TEXT`) | `SPELL_DESC_MSG(id)`: 74-127 to the strings of 4.1 |
| Split-damage list | X013 0x060871EC, zero-ended s8 (the 12 summons, 33 Negative Flash, 45 X-Laser) | id | `x013_split_spell` (0x06083D44; one caller, `x013_spell_damage` 0x0608418C), `x013_random_summon` (0x06083D64, Fake Charm: one of the first 12) | for 74-127, a flag in the spell's extra row (3.1). The list stays for 0-73. Fake Charm keeps picking from the game's 12 |

### 2.2 Code that decides by the id (behaviour)

Each site compares the spell id with constants. For ids 74-127 the plan compares the spell's **behaviour id** instead: `SPELL_BEH(id)`,
the id itself below 74 and the extra row's "behaves as" from 74 up (5). The new spell's own record (power, MP, range, area,
element, kind, formula) is always used as it is.

| Module | Function (ORIG) | Ids compared | What it decides |
|---|---|---|---|
| X013 | `x013_cast` 0x06083D7C (x013.c 3149-3154) | 59, 70, 9 | Fake Charm casts a random summon; Blessing on another side becomes 73; Shining costs all MP |
| X013 | `x013_use_item` 0x06083F64 (3196) | 59 | the same Fake Charm swap for an item's spell |
| X013 | `x013_spell_exp` 0x060821C8 (1260) | 5 | Soul Steal's EXP |
| X013 | `x013_spell_damage` 0x0608418C (2695-2708) | split list, 44, 9 | split damage; *Orb on monster class 0x46; Shining adds the caster's MP |
| X013 | `x013_spell_hit` 0x0608443C (2728-2766) | 44, 16, 68, 36, 48, 57, 76 (PD), 1 (`FIX_BLAZE_THAW`) | *Orb, Drain, Keppyoudo, Acid Breath, the confusing breaths, Poison Blow, Blaze's thaw |
| X013 | `x013_spell_attack` 0x06084650 (2803) | 16 | Drain level 2 on a target with no MP |
| X013 | `x013_target_down` 0x060845AC (1324) | 44 | *Orb |
| X013 | `x013_heal_amount` 0x06084804 (1989-1997) | 23; 17, 18, 22, 43, 51, 70 | full heal at power 0xFF; **the cap**: any other id gets a cap of 0, so a new heal heals nothing without its behaviour |
| X013 | `x013_hp_message` 0x0608495C (1375-1382) | 23; 17, 18, 22, 51, 70 | the HP / MP change commands and messages |
| X013 | `x013_spell_status` 0x06085A18 (2049-2063) | 5, 7, 8, 10-15, 19, 20, 24, 42, 58, 76 (PD) | which status a status-kind spell applies; any other id does nothing |
| X013 | `x013_spell_other` 0x0608687C (1728-1732) | 21, 25-29 | the stat-raising and Egress-type spells |
| X013 | `x013_snow_freeze` 0x06084C5C (2385) | 68 | Snow Freeze skips Keppyoudo |
| X012 | `x012_unit_spells` 0x0607792C (2081, 2086) | 5 | Soul Steal joins the attack lists (S2 battle 69's rule too) |
| X012 | `x012_usable_items` 0x06077B30 (4120) | 5 | the same for an item's spell |
| X012 | `x012_ai_spell_score` 0x060770EC (3353) | 33, 38-41, 43, 45, 52-55, 62-65 | the AI divides power by the units hit when scoring |
| X008 | `x008_field_effect` 0x06057034 (1621-1631) | 20, 21, 24-29 | a spell's or item's effect in the field |
| X008 | `x008_magic_menu` 0x06057B78 (2052) | 21, 25 | Egress ends the menu |
| X045 | `x045_action` 0x060A02A0 (233-249) | 38-41, 52-55, 62-65, 20, exact id | the action voice row (summons; Antidote) |

**SF3X pitfalls and how the decomp avoids them:**
- *X012's `mov.w 0x04D2` words* (0x06079504, 0x06079954) are stack-frame offsets in the AI's spell code, not name bases. SF3X build 70
  patched them and every AI spell decision wrote 16 bits about 5 KB above its frame. **In the decomp X012 is C**: the names are
  `bank_spell_msg` calls and the frame offsets are the compiler's own, so there is nothing to patch. Phase 1's range search must still
  not count those offsets as name sites (they are literal 0x4D2s in the original binary).
- *X012's id sets saw the spell's own id, not the behaviour id* (SF3X build 71). Here both X012 sets are in the table above and go
  through `SPELL_BEH`.
- *X013's handlers decide by id.* SF3X build 71 swapped 0x06087E8A to the behaviour id and put the new record into the behaviour's
  record slot while a handler ran, then put both back. **The decomp does it in C:** each compare above reads `SPELL_BEH(ACT_SPELL)`
  (once per function, into a local), and `x002_spell_row(ACT_SPELL)` keeps reading the new spell's own row. No swap and no
  shared record slot, so nothing is left behind if a handler exits early, and the cast message, EXP and the level-up lines see the
  real id.
- *The cast set-up's tests* (Fake Charm, Blessing, Shining) were not reached by SF3X's behaviour ids. Here they are in the table.
- *Split damage per spell:* a flag per new spell (2.1), read by `x013_split_spell` and by X012's scoring (3353), so the AI and the
  damage agree.
- *Monsters casting status spells:* the AI's status-caster slot (kind 5) calls a battle-scene hook that only the PD's P02 / P03 supply,
  so in S2 and S3 battles monsters never cast a status spell, old or new. The plan keeps that as the game has it (question XS6). A
  new status spell given to a monster behaves exactly like the game's own status spells.

### 2.3 Sites that need nothing

Every other id reader passes or stores the id in 8-16 bits and compares it only with the record bytes, or reads the record through
`x002_spell_row`: X007 (`x007_player_turn`, `x007_entry_reach`, `x007_target_pick`), X011 / X021 (`SPELL_ID` menu words), X017's
lists, X031 / X033's learn step (signed byte, fine below 128), X014 (the effect word, the level-up message `x014_cmd_arg4`), X046 (the
debug viewer lists the original 74 effects), the scene C (ids passed as s16 / s32). WIDE_IDS.md section 7's table lists them module by
module. On the Saturn the ids stay below 128, so the PC's "stays narrow" list needs nothing here either.

## 3. Where the data goes, measured

### 3.1 What must be resident

Read in the field (menus, field use), in battle (AI, menus) and in combat (X013, X014's banner):

| Part | Per new spell | 54 rows (74-127) |
|---|---|---|
| record (X002's layout) | 20 B | 1,080 B |
| extra row: behaves as (u8), animation spell (u8), animation level per level (4 x 2 bits), flags (bit 0 split damage, bits 1-3 after-hit status from X013's own status functions, as Poison Blow's `x013_status_59(1)`), 3 B spare | 8 B | 432 B |
| header (magic, version, count) | | 16 B |
| **total** | **28 B** | **1,528 B** |

Icon offsets live in the four menu modules (3.3), names and descriptions in the text banks (4). Neither is part of this block.

### 3.2 The candidate places (current main; the Definitive's 132 switches: `tools/builder/data/codespace_relinked.json`, made 4 Dec 2026 20:11 from the weapon colours Definitive build)

| Place | Room now | Verdict |
|---|---|---|
| Work RAM-H safe area above X005's pool (0x060FC440-0x060FEC5F) | **0 B.** The allocations end at 0x060FE207; 0x060FE208-0x060FEC5F is the stack's margin (RAM_SLACK.md). The specials block (3,584 B) and the monster blocks fill the rest | no |
| X002 (resident) | 100 B spare in the relinked layout (11,648 of 11,748; 432 reserved for Extended items' rows) | no |
| X003 (resident; hosts the specials helpers and item text) | 764 B spare (relinked) | no |
| X039's dead code (resident from boot to the ending) | 3,234 B spare (relinked), in pieces: the free list above the 16 Nov code end (`x039_map.py free`) is 8,956 B in 14 parts, and today's code leaves only the top parts, the largest about 644 B *(estimate from the spare total)*. It also hosts SAVE_UNIFIED's and TURN_ORDER_STRIP's helpers | possible only split into 3+ pieces, and it takes the room later helpers need: not recommended |
| X002's S3 scene rows (0x0602F7D0-0x06030260, 2,704 B) | free only while a bank 1-3 (S1, S2, PD) is active: the PD Standalone uses 60 B of it for its rows 74-76. S3 (bank 0) reads them in the all-in-one and the S3 Standalone | no (not free in every build) |
| The scenario layer's area (0x06024620-0x0602830F) | 80 B (S1 / S2 layers: 15,520 of 15,600) | no |
| Work RAM-L | no stable range (RAM_SLACK.md) | no |
| **Each text bank (X5, loaded at 0x00200000 with every scene)** | free of the 64 KB limit in today's port output (`Work/port/*bank/mod`, 4 Dec 2026 12:47): **S1 19,604 B** (largest bank 45,932), **S2 17,396 B** (48,140), **the PD 23,556 B** (41,980); **S3 19,620 B** (X5FUTTO, 45,916 on the translated disc, before the image's item text pass) | **recommended:** 1,528 B per bank, under 9 % of the smallest free room |
| The 4 MB cartridge | megabytes | not needed (last resort only) |

**The recommendation: a spell part in every text bank.** An X5 file's header is four triplets `(pointer, 0, 0)` (TEXT_BANKS.md 3);
X003 reads only the pointers hdr[0], hdr[3], hdr[6], hdr[9]. The part goes after the block table (the file's end), and hdr[10]
(file offset 0x28) holds its address (0x00200000 + offset). `x002_spell_row` for 74-127 returns `*(u32 *)0x00200028 + 16 + 20 * (id - 74)`,
and `SPELL_EXTRA(id)` the 8-byte row after the records. A bank whose hdr[10] is 0 (switch off, or an outlier bank) reads row 0 and
"behaves as 0", i.e. nothing.
- *Why it is safe:* the text bank is resident for as long as a scene runs, which is where spells are read: field menus, battle,
  combat (the cast banner is a text-bank message, so combat already needs it). The re-read study (ENGINE_NOTES "What is re-read")
  saw the X5 change only at scene changes. A combat reloads ITEM_CG.DAT and the leader's sheet, not the X5. *(unproven: phase 1
  watches 0x00200000-0x0020FFFF in combat, the field menus, the File screen and a movie, and checks with `range_readers.py` that
  nothing reads hdr[10] / hdr[11])*.
- *Every X5 gets it*: the S3 disc's 75 banks plus X5SAMPLE (the title's bank, loaded by 1ST: X032's File screen may show members'
  spells there *(unproven)*), each ported S1 / S2 / PD bank (80 + 84 + 8 today), in every image that has the switch. The four outlier banks
  (X5OP201, X5FED89, X5NEOPRO, X5JINMEI; TEXT_BANKS.md 4) get it too. X5FED89 is the only one in the scene table (row 70); its
  shifted message tables are checked in phase 3.
- *Disc cost:* 1,528 B x about 170 banks = about 260 KB per disc image. The all-in-one has about 160 MiB of room (memory, bonus campaigns).
- *Tools:* `x5lib.X5` takes the block count from the file's length (`nb = (len - blocks_off) // 4`), so it must stop at hdr[10] when
  that is set. That is one change in `tools/text/x5lib.py`, and the encoder's round trip stays byte for byte for banks without the part.
- *What a no-cartridge build loses:* nothing. Every build (standalones, Definitive, all-in-one) carries the full 51 new spells.

### 3.3 The icons

- **Offset tables:** 128 u32 = 512 B each, 212 B more than today, at the end of the module's code region. Spare in the relinked
  layout: **X011 2,200 B, X021 1,094 B, X026 2,694 B, X032 2,990 B.** The PD Standalone's own X026 / X032 (`decomp/pd`) are not
  measured by fitcheck (the PD engine has no room reservations: `fitcheck.py`); phase 5 measures them.
- **The pictures:** S3's ITEM_CG.DAT is 96,380 B at 0x002D0000. The spell icons are its last 19,996 B (offset 0x12A48-0x17864, 74
  icons compressed, **24-494 B, mean 270 B**). The leader's field sprite sheet loads at 0x002E8000, so the file has **1,924 B of
  room on the S3 disc, 1,190 B in the all-in-one** (97,114 B with Extended items' 3 icons, 734 B). That is about **4 new icons**
  at the mean size. Any number of new spells can **reuse** an existing icon: the table entry points at that icon's bytes, at 4 B
  each and no picture cost (question XS4).

### 3.4 The code (relinked spare, the Definitive's switches; S1 / S2 / all-in-one share the layout)

| Module | Spare | What EXTENDED_SPELLS adds *(estimates; phase 2 measures)* |
|---|---|---|
| X002 | 100 B | `x002_spell_row`'s branch for 74-127: about 20 B |
| X013 | 684 B | `SPELL_BEH` in 12 functions, the split flag, the fx pair map, after-hit statuses: about 250-350 B. **The tightest.** If it doesn't fit, the accessors become one HELPER in X003's dead tail (764 B spare), as the specials did (EXTENDED_SPECIALS.md 3.5) |
| X012 | 7,606 B | 3 sites: about 40 B |
| X008 | 2,908 B | 2 sites, the name call: about 40 B |
| X011, X021, X026, X032 | 2,200 / 1,094 / 2,694 / 2,990 B | the icon table (+212 B) and the name / description calls |
| X017 | 1,204 B | name and description calls: about 20 B |
| X003 | 764 B | text code 21's `bank_spell_msg` mapping: about 16 B |
| X045 | 156 B (S3 packed estimate; not in the relinked file) | 2 sites: about 12 B |

(The plain S3 packed estimate with the same 132 switches, `codespace.py --estimate`, already reports 1ST, X002, X003, X013 and X022
over. The images use the relink, which fitcheck checks, so the relinked numbers are the ones that count.)

## 4. Text: names and descriptions

### 4.1 Message numbers that collide with nothing

0x4D2 + id runs into the item names at id 74, and 0x35C + id into the item descriptions. Appending to each bank won't work: the
next free id differs in every bank (TEXT_BANKS.md 7, "Lines at a shared id"). The plan uses **ids every bank already has at the
same place**: S3's debug scene labels **0x2B3 + scene row, 0x2B3-0x35B**. Only X018's debug scene select (the retail-debug-mode
Tweak) reads them. The PD precedent already does this: `BANK_PD_SPELL_MSG` puts the PD's three spell names at 0x2D1-0x2D3
(banks.h 190; PD_STANDALONE.md 9.7).

| Ids | Content |
|---|---|
| 0x2D1-0x2D3 | names of spells 74-76 (the PD's: today's `BANK_PD_SPELL_MSG`, now in every bank) |
| 0x2D4-0x306 | names of spells 77-127 (51) |
| 0x307-0x33C | descriptions of spells 74-127 (54) |

`SPELL_NAME_MSG(id)` = `id < 74 ? 0x4D2 + id : 0x2D1 + id - 74`, `SPELL_DESC_MSG(id)` = `id < 74 ? 0x35C + id : 0x307 + id - 74`
(both inline, banks.h, beside `bank_spell_msg`). The cost: in a retail-debug-mode build, X018's scene list shows those strings for
S3 rows 30-137. Phase 5 makes X018 print the row number there when the switch is on.

### 4.2 The room, measured (`Work/port/*bank/mod`, 4 Dec 2026; coded bytes, length bytes included)

| Bank | Spell names 0x4D2 + 0-73 | Descriptions 0x35C + 0-73 | Labels 0x2D1-0x35B (freed) |
|---|---|---|---|
| S1 `_ST02DA` (largest S1) | 569 B | 1,088 B | 1,108 B |
| S2 `_2T02D2` (largest S2) | 563 B | 1,090 B | 1,123 B |
| PD `_PT020C` (largest PD) | 566 B | 1,089 B | 1,089 B |

So a spell's name and description take about 22 B coded. 54 spells take about 1,200 B, against the 1,090-1,120 B of labels they
replace. **The text costs each bank about 100 B net**, plus the 1,528 B spell part (3.2): about 1.6 KB per bank against at least 17 KB free.
The longest description on the discs codes to 32 B. The magic menu fits about 10 characters of name before "MP"
(ENGINE_NOTES: "Underworld" fits, "Thunder God" doesn't).

### 4.3 How the text gets there

The same pass that writes item text into every bank (`tools/text/item_text.py` with `shared_lines.py`'s placeholder rule) writes
the 108 strings, re-encodes each bank with its own fonts and lays it out tight. A bank where the id does not hold a debug label
(an outlier) keeps its text and is reported. The text comes from the owner's CSV (English; the Japanese banks' base font draws ASCII).
Text code 21 (a spell named inside a message: cast lines, level-up lines) goes through `bank_spell_msg`, so it follows. No X003
opening changes, unlike the specials' mark range: these are real message ids.

## 5. Behaviour

- **The "behaves as" id:** each new spell names one of the game's spells whose id-keyed rules it follows: heal (17 Heal, 18 Aura,
  22 *Heal, 70 Blessing ...; MP heal 23), status (7 Support, 8 Slow, 10 Resist, 11 Attack, 12 Dispel, 13 Confuse, 14 Sleep, 15 Charm,
  19, 20 / 24 cure, 42, 58), Drain (16), Soul Steal (5), the "other" spells (26-29 stat, move, max, level; 21 / 25 Egress), Shining
  (9), *Orb (44), Keppyoudo (68), Acid Breath (36), the confusing breaths (48, 57), or 0 (plain damage by the record).
  `SPELL_BEH(id)` maps it at every site of 2.2.
- **The record decides the rest**, as for the game's spells: X013 picks the handler by record byte 1 & 0xF (0 attack, 1 status,
  2 heal, else other; `x013_cast` 0x06083D7C), the formula by byte 3, the element by byte 2, the targets and MP by the level rows.
  A new spell's kind should match its behaviour's (a Drain is kind 0). The Builder checks it (7).
- **Split damage:** the flag in the extra row. For the owner: a summon-type spell that hits several units splits its power among them.
- **After-hit status:** 0 none, or one of X013's own status routines after each hit (poison as Poison Blow, strong poison, paralysis,
  slow, confuse, frozen feet). It generalises the PD's case for 76 (`x013_spell_hit` 2761, `x013_spell_status` 2063), so with the switch
  on, Poison Blow is just a row with "after: strong poison".
- **AI:** X012 reads the record (kind, ranges, area, MP, power) through `x002_spell_row`, so a new spell is listed, targeted and scored
  like the game's. Its two by-id sets use `SPELL_BEH`. The heal planner and the status choice work by kind. Status spells and monsters: 2.2's last pitfall.
- **Field use:** record byte 1 bit 7 (field castable) and byte 0 (target an ally) as today. `x008_field_effect` and the Egress test use `SPELL_BEH`.
- **Weapon and item spells:** an item's +0x16 and a weapon-spell row name any id up to 127; nothing more is needed.

## 6. Animations

- **Reuse (all builds):** the extra row names an **animation spell** (0-73, or the PD's 74-76) and, for each of the new spell's
  4 levels, which of that spell's levels to show. `x013_fx_code` looks up {animation spell, animation level}, so the effect word is
  one the game already makes. X014 picks the EFFECT.BIN block from its low byte (`x014_effect_slot`), and the block's code sees a code
  it knows. X014 and X044 do not change. Any of the 74 spells' looks at any level they have can be used (40 distinct blocks: 0, 1, 6,
  8, 9, 11, 13, 18-24, 27, 28, 30, 32-35, 37-39, 42, 45-48, 55-61, 64-67).
  *Pitfall (found during the SF3X builds):* a level that the game's table lists only up to level 2 must take level 2's code, not invent
  a level-3 code the block doesn't handle. The Builder offers only levels the animation spell has (its code exists in 0x06087A58 or
  its record's level has data).
- **A truly new animation:** an effect is code. EFFECT.BIN is 69 blocks of 32 KB, loaded one at a time to 0x06048D00 by
  `x014_effect_load` (`s1st_load_part(0xBF, ..., slot * 0x8000, 0x8000)`). A block's free room today is 1,160-3,016 B (codespace's
  E units), enough for a variant (other colours or timings of the block's own effect, drawn by its own code with other parameters),
  not for a new effect. A new effect is **a new 32 KB block** appended to EFFECT.BIN. It costs disc only, not RAM (one block at a time).
  It needs new C in `decomp/s3/effect/` (`effects.py` builds the block), an effect code, and an X014 slot past the 74. That means
  `x014_effect_slot` reads a slot from the extra row instead of the code's low byte, about 20 B in X014 (5,124 B spare). This is
  optional phase 8, one effect per agent run.

## 7. The owner's data path

- **The CSV:** `data/spells/extended_spells.csv`, one row per new spell, in the columns of the owner's own sheet
  (`Work/roster/spells_expanded_v2.csv`, 77 rows today, so its layout carries over): `ID` (74-127), `Name`, `Description`,
  `SpellTarget`, `SpellType`, `Element`, `Formula`, per level `LvNDistance` (min-max), `LvNTargets` (area), `LvNCost`, `LvNDamage`
  (N = 1-4), `Behaves as`, `Split damage` (Y/N), `After hit`, `Animation (spell)`, `Animation level` per level, `Icon` (a game spell's
  name to reuse, or a PNG path). Spells are named as in `tools/data/spells.py`, the merged `Work/data/merged/spells.csv` and the
  owner's sheet ("Blaze", "Name (0xNN)" for repeated names). Who learns or sells a spell is not in this CSV: that is the class rows,
  the skill tree / spell slots work (DECISIONS round 85-86 SS1-SS13: bought spells have no level progression), shops, items and monsters.
- **The writer:** `tools/data/spells_block.py` (as `specials_block.py`) turns the CSV into the bank part and the 108 strings. It refuses a
  value out of range rather than cutting it.
- **The Builder, before the build (memory: show limits up front):** "Extended spells: N of 51 new ids (74-76 the PD's)"; "New icons: B of
  1,190 bytes (about 4)"; "Text: each bank's room after the spells, the tightest bank named"; per row the checks: name fits the magic
  menu (the font's widths, 10 characters about), description fits its window, ranges 0-3 (5 with New Attack Targeting), area 1-4, MP and
  power 0-255, kind matches the behaviour, animation level exists, icon given. Problems show on the row while editing, and the build
  button stays off while any remain.

## 8. Saves and other switches

- **Saves:** a record holding a spell 77-127, loaded in a build without the switch, reads garbage (that build's rows past 73 are the
  weapon-spell and scene rows). The save header's build flag (WIDE_MONSTER_IDS.md 4.7, already used by the specials) covers it.
- **The PD's spells 74-76:** with the switch, their rows, names and effect codes come from the bank part like the others (proposed: behaves as 34,
  0 and 0 with after-hit strong poison, to be checked against `BANK_PD_COMBAT`'s cases in phase 4; animation 74-76 keeps the PD's blocks 70, 65, 33, 71 through `BANK_PD_COMBAT`'s table). Without
  the switch, `BANK_PD_COMBAT` stays as it is.
- **The spell-slot and skill-tree work** (SS1-SS13, "spell slot phase 1" may start): it decides who can have the new spells. It doesn't
  touch the per-id tables, so the two can be built in either order. **Order recommendation** (memory: point out priority conflicts):
  build phases 1-4 here before the Spell merchant ships, so the merchant's stock can name new ids from the start.
- **The PC (`OPT_WIDE_SPELLS`):** separate. The PC reads its own tables from 74 up. The shared C keeps both: `x002_spell_row`'s PC branch
  comes first, and `SPELL_BEH` / `SPELL_NAME_MSG` get PC forms when the PC's data side asks.

## 9. Phases (each one agent; switch `EXTENDED_SPELLS`, catalog item `extended-spells`)

| Phase | Work | Done when |
|---|---|---|
| 1. Proof and site map | `tools/decomp/spell_id_sites.py` (from `special_id_sites.py`): every id site in all C and the original binaries, written to `docs/extended_spells_sites.csv`. `range_readers.py` over the 4 icon tables, the records, 0x060871EC, 0x06087A58, X5 hdr[10]/hdr[11]. Write watch of 0x00200000-0x0020FFFF in combat, field menus, the File screen and a movie (real-play states) | every hit explained; the X5 part's place proven or another place chosen |
| 2. Header and accessors | `decomp/include/registry_spells.h`: `SPELL_ROW`, `SPELL_EXTRA`, `SPELL_BEH`, `SPELL_ANIM`, `SPELL_SPLIT`, `SPELL_AFTER`, `SPELL_NAME_MSG`, `SPELL_DESC_MSG`; `x002_spell_row`'s branch; `options.h` switch and catalog item; size per module | switch off: `fitcheck S1 S2 ALL --off --ident` equal to the nightly baseline; switch on: fits |
| 3. Data and text | `spells_block.py`, `x5lib` reads past hdr[10], the bank pass (every X5 of S3, S1, S2, PD, X5SAMPLE, outliers reported), CSV checks, the Builder's limits | a test bank round-trips; the Builder shows the limits |
| 4. Behaviour | 2.2's sites with `SPELL_BEH`, the split flag, after-hit statuses, the fx pair map (X013, X012, X008, X045) | sh2emu test: every behaviour class on planted ids (SYNTHETIC) equals its game spell's result with the same record |
| 5. Menus, icons, names | icon tables of 128 in X011 / X021 / X026 / X032 (and `decomp/pd`), ITEM_CG.DAT's new icons, the name and description sites, bestiary, X018's labels | magic menu, status page, File screen, Bestiary show a new spell's icon, name and description |
| 6. Builds and play | save flag, fitcheck all targets, a Definitive build the owner's way (`build.py --developer`, no `--force`), real play: menu cast, AI cast, field use, combat look, save and load | `TESTING.txt` written; the owner's first CSV rows in a build |
| 7. The owner's spells | the CSV the owner fills (question XS1) | the owner's review |
| 8. (optional) New animations | one new EFFECT.BIN block per effect asked for | per effect |

## 10. Questions for the owner

**XS1. Which spells, and where does the list come from?**
A) You write the rows (name, description, values per level, behaves as, animation, icon) in the CSV.
B) I prefill rows from the spells S1, S2 and the PD have that S3 lacks, and you edit and add.
C) Start with a short test set (5 spells) and do the list later.
*Recommendation: A.* Which spells exist is your design (memory: design decisions are yours), and your spell sheet already has the
columns. B is only worth it if you want the other games' spells, and those should go through the Unification instead.

**XS2. Ids 74-76: the PD's spells in every scenario?**
A) Yes. Demon Breath, Iom Beam and Poison Blow are 74-76 everywhere, and new spells start at 77 (51 new).
B) No. They stay PD-only, and new spells start at 74 (54 new), but in the all-in-one the PD's bank would clash with them.
*Recommendation: A.* One numbering for every scenario. The all-in-one can't give one id two meanings.

**XS3. The ceiling: 127 or 255?**
A) 127. One byte with text code 21's 0x7F mask: 51 new spells, 128 in all.
B) 255. Text code 21 and the class rows' signed read change too, and the parts grow (about 5 KB per bank).
*Recommendation: A.* It meets "~120" with room to spare, and B can be added later without redoing A.

**XS4. Icons for the new spells?**
A) New spells reuse the game's spell icons (any number), plus up to about 4 new icons that fit in ITEM_CG.DAT's room.
B) Every new spell its own new icon, which needs the 4 MB cartridge (a cartridge-only variant).
*Recommendation: A.* Every build keeps the spells. A spell family usually shares one icon in the game already.

**XS5. New animations?**
A) Reuse only for now: any game spell's look at any level it has.
B) Plan new effects too, each one new C in a new EFFECT.BIN block, one at a time when you ask for one.
*Recommendation: A* for the first build. B stays open as phase 8 per effect.

**XS6. Monsters and status spells.** In S2 and S3 battles monsters never cast status spells. The AI slot for them needs a rule that
only the PD's battles supply. That holds for new status spells too.
A) Keep the game's behaviour.
B) A separate catalog item later, "Monsters cast status spells", for old and new spells alike.
*Recommendation: A* for this Extension (keep to spec). B is its own question when you want it.
