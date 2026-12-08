# Extended spells on the Saturn: the plan for about 120 spells (`EXTENDED_SPELLS`)

**Status (7 Dec 2026): plan, phase 1's proofs (section 11), phase 2 (section 12: the header, the accessors, `x002_spell_row`'s branch, the switch and its catalog item) and phase 3 (section 13: the owner's rows, the block's writer, the bank text, the Builder's limits; branch `extended-spells-3`). The rows exist in the cartridge. Phase 4 (section 14, branch `extended-spells-4`): behaviour, split flag, after-hit statuses, AI and field use read the spell block. Phase 5 (section 15, branch `extended-spells-5`): the menu icon table on the cartridge, the icon pictures as recipes, the name and description sites, X018's labels.**
**Round 93 (6 Dec 2026) changed the place:** "I think the skill tree + spell expansion should require RAM cart": the rows are one block in the cartridge map's `SPELL_ROWS` range (0x22420000, 4 KB; `decomp/include/cart_map.h`), not in 1ST's gaps, and the Extended Spells are cartridge-only (the catalog item `extended-spells` is "4MB only"). Section 3.2's search for a resident place, and the `x002_spell_row` comments in 2.1 and 3.1 that name 1ST's gaps, are superseded by section 12.
**Phase 1 changed the plan:** the rows can't go in the text banks (3.2: the GFS directory in work RAM-L caps the banks at
47,104 B in the Definitive all-in-one and the S1 / S2 Standalones, and 24 banks would be short). They go in a resident place
chosen in phase 2 (3.2). The names and descriptions stay in the banks, on all 169 debug scene labels (4.1).

**The owner's question (4 Dec 2026):** "Are we able to extend spells to ~120 yet?"

**The answer in short.** Not yet: no switch reads a spell past the game's own count (74; the PD 77). But nothing blocks
it. A spell id is one byte everywhere and is good up to 127. All but one of the per-id tables are reached through a few
accessors that the decomp already has in C (`x002_spell_row`, `SPELL_ICON_OFS`, `bank_spell_msg`, `x013_fx_code`). The
names and descriptions go in strings every bank already carries at the same ids (the debug scene labels). The rows
(1,528 B) need a resident place; phase 1 disproved the text banks for that (3.2, 11). The work is about seven agent phases (section 9).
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
| Spell records | X002 0x0602F16C, 74 rows (the PD 77: rows 74-76 at 0x0602FF00) | 20 B: {target, kind (+ 0x80 field use), element, formula}, then 4 levels x {range max/min nibbles, area, MP, power} | only through `x002_spell_row` (X002 export 39, ORIG 0x0602C3C0; x002.c 1108): `0x0602F16C + 20 * id`, ids past 255 read row 0. Callers: X007, X008, X011, X012, X013 (`x002_spell`), X017, X021, bestiary.c | ids 74-127 return the row in the resident spell block (3.1, 3.2). One function; every caller follows. The weapon-spell table right after the rows (0x0602F734) is why the rows can't grow in place |
| Menu icon offsets | X011 0x0606B980, X021 0x06069FF8, X026 0x0607D62C, X032 0x06090488 (identical); 75 u32 (74 and an end word nothing reads). X017 reads X011's through data word 0x06068030. PD copies: `decomp/pd/x026.c` 0x0607A3A8, `decomp/pd/x032.c` 0x06090538 | u32 offset; icon = `0x002D0000 + 0x12A48 + table[id]` in ITEM_CG.DAT, decompressed by 0x06012FF8 to its own end | `SPELL_ICON_OFS(SPELL_ICONS, id)` (wide_spells.h; x011.c 605, x017.c 404, x021.c 567, x032.c 3264); X026 indexes `SPELL_ICONS[...]` directly (x026.c 613). **Phase 1:** eight more readers index the table through data word 0x06068030 (the pointer to X011's or X021's table, whichever sits at 0x06068000) and are not in WIDE_IDS: X023 `x023_icons4_draw` 0x0607892C (x023.c 304), X024 `x024_icons4_draw` (224), X027 `x027_icons4_draw` (332), X008 `x008_list_draw` 0x0605A06C (3080), bprep.c `icons_load` (984) / `icons_draw` (1080), the shop scenes S3 `x1shop_t.c` f_060614D8 (423) and S2 `x1shop_t.c` f_0606265C (179), S1 `lib_scnpipe_s1.c` s1_rinoin_06062238 (7503) | each table becomes 128 entries (512 B) at the end of the module's code region. With SCENARIO_BANKS the spells' table already moves there (banks.h `BANK_X026_SPELL_ICONS`, for Extended items), so this is that move with 128 entries instead of 75. X026 goes through `SPELL_ICON_OFS` too. The 0x06068030 readers follow as long as X011's and X021's data word 4 points at the 128-entry table. On the PC (`OPT_WIDE_SPELLS`) they read past entry 74 without `SPELL_ICON_OFS`: a PC gap, for the PC's side |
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
| X045 | `x045_special` 0x060A0468 (export 1, the cast voice; x045.c 226-252; phase 1 corrected the name from `x045_action`) | 38-41, 52-55, 62-65, 20, exact id | the voice row in 0x060A1068 (206 rows of {s16 unit, u8 kind, u8 level + 1 or 99, clip}), keyed by the **unit**: kind 0xBE / 0xBF / 0xC0 match by the record's kind byte (new spells follow), 0xC1 the summons by id, 99 any spell, else the exact id. A new id gets no exact-id voice unless `SPELL_BEH` keys it. Callers: X013's cast, X046 `x046_effect_fire` (debug viewer) |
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
module. On the Saturn the ids stay below 128, so the PC's "stays narrow" list needs nothing here either. Phase 1 adds one that
WIDE_IDS does not name: bskip.c `bsk_levelup` passes the id as message argument type 4 (the level-up line), a carrier. (WIDE_IDS
section 7 gives a class row's learned spell at +0x2A + 3 k; wide_spells.h and the C read +0x2B + 3 k, which is right.)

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
| **Each text bank (X5, loaded at 0x00200000 with every scene)** | free of the 64 KB limit in today's port output (`Work/port/*bank/mod`, 4 Dec 2026 12:47): **S1 19,604 B** (largest bank 45,932), **S2 17,396 B** (48,140), **the PD 23,556 B** (41,980); **S3 19,620 B** (X5FUTTO, 45,916 on the translated disc, before the image's item text pass) | ~~recommended~~ **disproved in phase 1 (11.3):** the 64 KB limit is not the bank's limit in every build. With `OPT_SCENARIO_BANKS` the GFS directory table moves into work RAM-L right after the bank (banks.h: `BANK_DIR_RAML` 0x0020B400, `BANK_DIR_HIGH` 0x0020B800; the cart's 0x22400000 only with a cart). The Definitive all-in-one is built with `BANK_DIR_HIGH` and no cart, so its banks end by 0x0020B800: **47,104 B**. Measured in that image (256 banks): S2 `_2T02D2` 47,068 B (36 B free), X5FUTTO 46,476, X5LEMOIN / X5OHRAL 46,460. With the 1,528 B part and the text (4.2) **24 banks are short**, and `x5lib` compaction frees nothing |
| **1ST (resident from boot)** | 4,080 B free in the relinked layout (`codespace_relinked.json`, 4 Dec), but in the gaps between 142 pinned functions ("0 bytes free at the end", the relink map) | **first candidate for phase 2:** the records (1,080 B) and the extra rows (432 B) as two blocks the relink places in the gaps; phase 2 proves the gaps are not read (memory: free-space evidence) and that both fit |
| The 4 MB cartridge | megabytes | not needed (last resort only) |

**Phase 1's result (5 Dec 2026): the bank part below does not fit the builds with the GFS directory in work RAM-L (the
Definitive all-in-one, the S1 / S2 Standalones); kept for the record.** The rows go in a resident place: 1ST's gaps first (above),
then X039's pieces (two blocks of 1,080 and 432 B instead of one), then X003's tail (764 B spare) for the extra rows only. A
smaller extra row (4 B: behaves as, animation spell, 4 x 2 bits of animation level, flags with the after-hit status in 3 bits)
brings the total to 1,296 B. Phase 2 measures and picks; `x002_spell_row` and `SPELL_EXTRA` hide the place, so nothing else
changes. Only if no resident place holds them is a cart-only variant an option, and that is the owner's call (11.6).

*The disproved place, as planned:* an X5 file's header is four triplets `(pointer, 0, 0)` (TEXT_BANKS.md 3);
X003 reads only the pointers hdr[0], hdr[3], hdr[6], hdr[9]. The part goes after the block table (the file's end), and hdr[10]
(file offset 0x28) holds its address (0x00200000 + offset). `x002_spell_row` for 74-127 returns `*(u32 *)0x00200028 + 16 + 20 * (id - 74)`,
and `SPELL_EXTRA(id)` the 8-byte row after the records. A bank whose hdr[10] is 0 (switch off, or an outlier bank) reads row 0 and
"behaves as 0", i.e. nothing.
- *Why it is safe:* the text bank is resident for as long as a scene runs, which is where spells are read: field menus, battle,
  combat (the cast banner is a text-bank message, so combat already needs it). The re-read study (ENGINE_NOTES "What is re-read")
  saw the X5 change only at scene changes. A combat reloads ITEM_CG.DAT and the leader's sheet, not the X5. *(phase 1 proved
  this part, 11.3: the bank stays intact at every spell read watched and nothing reads hdr[10] / hdr[11]; the room is what fails)*.
- *Every X5 gets it*: the S3 disc's 75 banks plus X5SAMPLE (the title's bank, loaded by 1ST: X032's File screen may show members'
  spells there *(unproven)*), each ported S1 / S2 / PD bank (80 + 84 + 8 today), in every image that has the switch. The four outlier banks
  (X5OP201, X5FED89, X5NEOPRO, X5JINMEI; TEXT_BANKS.md 4) get it too. X5FED89 is the only one in the scene table (row 70); its
  shifted message tables are checked in phase 3.
- *Disc cost:* 1,528 B x about 170 banks = about 260 KB per disc image. The all-in-one has about 160 MiB of room (memory, bonus campaigns).
- *Tools:* `x5lib.X5` takes the block count from the file's length (`nb = (len - blocks_off) // 4`), so it must stop at hdr[10] when
  that is set. That is one change in `tools/text/x5lib.py`, and the encoder's round trip stays byte for byte for banks without the part.
- *What a no-cartridge build loses:* nothing, as long as phase 2 finds the resident place. Every build (standalones, Definitive,
  all-in-one) then carries the full 51 new spells.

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

**Phase 1 (11.4):** the ids hold the labels in every regular bank of every disc (S3 71 + S3JP 71, the port's S1 80, S2 84, PD 8);
X018 is their only reader; the cost is only the retail-debug scene list. **Change:** the room (4.2) needs **all 169 labels**
(0x2B3-0x35B) emptied, not only the 108 reused: the 61 not reused become empty strings, and X018 prints the row number for every
S3 row (it already does for the S1 and S2 rows with `BANK_ALL`). The four outlier banks keep their own strings there.

### 4.2 The room, measured (`Work/port/*bank/mod`, 4 Dec 2026; coded bytes, length bytes included)

| Bank | Spell names 0x4D2 + 0-73 | Descriptions 0x35C + 0-73 | Labels 0x2D1-0x35B (freed) |
|---|---|---|---|
| S1 `_ST02DA` (largest S1) | 569 B | 1,088 B | 1,108 B |
| S2 `_2T02D2` (largest S2) | 563 B | 1,090 B | 1,123 B |
| PD `_PT020C` (largest PD) | 566 B | 1,089 B | 1,089 B |

So a spell's name and description take about 22 B coded. 54 spells take about 1,200 B, against the 1,090-1,120 B of labels they
replace. ~~The text costs each bank about 100 B net, plus the 1,528 B spell part (3.2): about 1.6 KB per bank against at least 17 KB free.~~
**Phase 1, measured in the Definitive all-in-one (bank limit 47,104 B, 3.2):** the text is about 1,209 B (22.4 B a spell); the labels
code to 860-878 B at 0x2D1-0x33C and 1,338-1,379 B for all 169. Reusing only 0x2D1-0x33C leaves one bank short (`_2T02D2`, -295 B);
with all 169 emptied no bank is short (`_2T02D2` keeps 206 B). So with all labels emptied the text frees about 130-170 B per bank
(reusing only 0x2D1-0x33C would cost about 330-350 B), and the rows go elsewhere (3.2).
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
- **Looks (switch `SPELL_LOOKS`, built 6 Dec 2026, fx1; docs/ENGINE_NOTES.md "Spell looks"):** bits 12-14 of the effect code pick a
  row of the block's look table (`decomp/s3/effect/fx_looks.h`): the block's own effect recoloured (a four-stop gradient by
  brightness, a channel swap, a rainbow by palette place; invert, brightness), and scaled, mirrored or moved. Phase 4 feeds it:
  `x013_fx_code` ORs `look << 12` (the spare byte of `SPELL_EXTRA`, per level) into the code it builds from {animation spell,
  animation level}. A block without the switch, or a special (bit 15), plays the base look. Rows exist for blocks 1, 27 and 46
  (14 spells); the table of the 24 planned variants (block, change, room, fits) is in the fx1 handover
  (`Work/runs/agents/2026-12-06_fx1_handover.md`).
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
- **The writer:** `tools/data/spells_block.py` (as `specials_block.py`) turns the CSV into the resident spell block and the 108 strings. It refuses a
  value out of range rather than cutting it.
- **The Builder, before the build (memory: show limits up front):** "Extended spells: N of 51 new ids (74-76 the PD's)"; "New icons: B of
  1,190 bytes (about 4)"; "Text: each bank's room after the spells, the tightest bank named"; per row the checks: name fits the magic
  menu (the font's widths, 10 characters about), description fits its window, ranges 0-3 (5 with New Attack Targeting), area 1-4, MP and
  power 0-255, kind matches the behaviour, animation level exists, icon given. Problems show on the row while editing, and the build
  button stays off while any remain.

## 8. Saves and other switches

- **Saves:** a record holding a spell 77-127, loaded in a build without the switch, reads garbage (that build's rows past 73 are the
  weapon-spell and scene rows). The save header's build flag (WIDE_MONSTER_IDS.md 4.7, already used by the specials) covers it.
- **The PD's spells 74-76:** with the switch, their rows, names and effect codes come from the spell block like the others (proposed: behaves as 34,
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
| 1. Proof and site map | `tools/decomp/spell_id_sites.py` (from `special_id_sites.py`): every id site in all C and the original binaries, written to `docs/extended_spells_sites.csv`. `range_readers.py` over the 4 icon tables, the records, 0x060871EC, 0x06087A58, X5 hdr[10]/hdr[11]. Write watch of 0x00200000-0x0020FFFF in combat, field menus, the File screen and a movie (real-play states) | every hit explained; the X5 part's place proven or another place chosen. **Done 5 Dec 2026 (11):** the X5 place disproved for the rows; 1ST's gaps first, measured in phase 2 |
| 2. Header and accessors (**done 6 Dec 2026, section 12**) | the rows' place (round 93: the cartridge map's `SPELL_ROWS`; no free-space read check needed: the range was proven unused by cart1); `decomp/include/registry_spells.h`: `SPELL_ROW`, `SPELL_EXTRA`, `SPELL_BEH`, `SPELL_ANIM`, `SPELL_SPLIT`, `SPELL_AFTER`, `SPELL_NAME_MSG`, `SPELL_DESC_MSG`; `x002_spell_row`'s branch; `options.h` switch and catalog item; size per module | switch off: `fitcheck S1 S2 ALL --off --ident` equal to the nightly baseline; switch on: fits |
| 3. Data and text (**done 7 Dec 2026, section 13**) | `spells_block.py` (the rows into the resident place; no bank part, so `x5lib` is unchanged), the bank pass with all 169 labels emptied (every X5 of S3, S1, S2, PD, X5SAMPLE, outliers reported), CSV checks, the Builder's limits | a test bank round-trips; the Builder shows the limits |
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

## 11. Phase 1 proofs (5 Dec 2026, agent xsp1)

No engine change. Tools: `tools/decomp/spell_id_sites.py`, `tools/text/x5_label_ids.py`, `emu/xsp_bank_watch.py` (this branch);
`tools/decomp/range_readers.py`, `tools/text/x5refs.py`. Outputs in `D:\SF3Sync\runs\xsp1` (rr/, watch/, watch_boot/, watch_aio/,
labels.txt, refs/).

### 11.1 The site map: 474 sites, `docs/extended_spells_sites.csv`

`python -I tools/decomp/spell_id_sites.py csv` (and `check` for the summary) reads all decomp C (engine, headers, scenes, scene
libraries of S1 / S2 / S3 / PD) for every read of a spell id or a per-spell table: **474 sites** (table 206, store 101, carrier 99,
compare 68; S3 410, PD 25, S2 8, S1 1, shared headers 30). Each row has the file, line, function, ORIG address, what is read, the
action for `EXTENDED_SPELLS` and whether the plan names it. The behaviour compares are 57 rows in 20 functions: every function of
2.2 is found. **Sites the plan and WIDE_IDS section 7 missed** (now in 2.1 to 2.3):
- the eight readers of the spell icon table through data word 0x06068030 (X023, X024, X027 `*_icons4_draw`, X008 `x008_list_draw`,
  bprep.c `icons_load` / `icons_draw`, the S3 / S2 shop scenes, S1's Rinoin scene). They follow the table if word 4 points at the
  128-entry table; on the PC they are an `OPT_WIDE_SPELLS` gap (they index past 74 without `SPELL_ICON_OFS`);
- X045's site is `x045_special` 0x060A0468 (export 1, the cast voice), not `x045_action`; its table 0x060A1068 is keyed by the unit,
  with the spell in a byte (2.2); X046 `x046_effect_fire` calls it (debug viewer);
- bskip.c `bsk_levelup` passes the id as message argument type 4 (a carrier);
- WIDE_IDS gives the class row's spell at +0x2A + 3 k; it is +0x2B + 3 k (+0x2A is the level; x031.c 400-404).

### 11.2 range_readers over every per-id table: nothing reads past the game's count

`range_readers.py` over the records (0x0602F16C-0x0602F734), after them (to 0x0602F7D0), the PD rows (0x0602FF00), the six icon
tables, data word 0x06068030, the split list, the effect codes, X014's and X044's effect slots, X045's voice table and X5 hdr[9]-[11]
(0x00200028-0x0020002F), on the C and on the original binaries (S1, S2, S3, PD). Every hit is explained:
- **C side:** the only code readers are the accessors 2.1 names (`x002_spell_row`, `x002_recompute`'s weapon-spell table, the icon
  builders through `SPELL_ICONS` / `SPELL_ICON_OFS`, the 0x06068030 readers, `x013_split_spell` / `x013_random_summon`,
  `x013_fx_code`, `x014_effect_slot` / `x014_fx_fill`, `x044_effect_slot` / `x044_fx_fill`, `x045_special`). The other hits are
  comments, tool tables, or other modules' own addresses in the same overlay (X023's `SHOP_LISTS` 0x0607AF70 / 0x0607D718, X044's
  0x0607D644 callback, X019's crit table, X014's scene words).
- **Binary side:** the S1 / S2 literals into these ranges are those games' own module layouts (their X002 / X014 / X023 / X032 are
  not S3's); the PD / S1 / S2 / S3 X008, X017, X023, X024, X027 and shop-scene words point at 0x06068030 (the readers above); the
  0x060A130A word in X002's `x002_opening` is another module at 0x060A0000 during the opening, not X045.
- **X5 hdr[10] / hdr[11]:** no C reads them; the binary words in that range are data in battle scenes' pools, one 16-bit constant
  pair in X008 `x008_talk_target` (its C reads no bank) and one in EFFECT.BIN block 34. The watch (11.3) saw no read at all.
- **Counts:** the records are read through `x002_spell_row` only (74 rows, PD 77); the icon tables at entries 0-73 (74 is the unread
  end word); `x013_fx_code` loops its 45 rows; the effect slots `% 74` / `% 78`; `x045_special` loops its 206 voice rows. No reader
  goes past the count.

### 11.3 The write watch: the bank is intact where spells are read; nothing reads hdr[10] / hdr[11]; the room fails

`emu/xsp_bank_watch.py` on the tracing core (S3 disc, real-play states, SYNTHETIC driving where noted): every write into
0x00200000-0x0020FFFF, x002_spell_row and X003's message opens (0x060392F0 / 0x06039494), at each spell read the bank compared
byte for byte with its X5 file, and every read of 0x00200028-0x0020002F (read log and the master / slave / DMA read bitmaps).

| Run | Spell reads (row / name / description) | Bank checks, intact | Writes into the bank area | hdr[10] / [11] reads |
|---|---|---|---|---|
| state 4, battle, 9,000 frames (AI-led force, combat scenes) | 114 / 6 / 0 | 22 of 22 (X5BTL399) | none | 0 |
| state 6, battle | 18 / 0 / 0 | 6 of 6 | one: the scene change to (44, 2) at frame 8294, 1ST's loader (0x0601D7F0) at 8325-8332 | 0 |
| state 15, battle | 106 / 6 / 0 | 18 of 18 | none | 0 |
| state 12, field, MAGIC page | 20 / 38 / 24 | 17 of 17 (X5FNKA01) | none | 0 |
| state 22, field, MAGIC page | 15 / 29 / 18 | 16 of 16 (X5FUTTO) | none | 0 |
| power-on: film, title, File screen (file list), file loaded | none (the file list shows the leader, level, scene and faces only) | - | BIOS clear, 1ST's clear at 681, the film's bank at 969, the title's at 1068; none in the film or the File screen | 0 |
| power-on of the Definitive all-in-one, 2,400 frames | none | - | **the GFS directory written at 0x0020B800-0x0020F06F from frame 752** (1ST's GFS, 0x0601F89C-0x0601F8AC) | 0 |

X003 reads only hdr[9] (0x00200024, from 0x06039318 / 0x060394B6; the all-in-one's relinked X003 from 0x06039750). So the plan's
"resident while spells are read" and "nothing reads hdr[10]" both hold. **But the room fails:** the all-in-one run shows the directory
right after the bank, as banks.h's `BANK_DIR_HIGH` says, so the banks end by 0x0020B800 (47,104 B; 3.2). Measured in that image's 256
banks, the 1,528 B part plus the text leaves 24 banks short. The rows move to a resident place (3.2); the text stays in the banks (4).

*X5FED89* (scene row 70, Guarder Island) is an older layout: ids equal the other banks up to 0x209, then its tables sit lower
(locations -2, labels about -29, spell descriptions -54, item descriptions -57, spell and item names, monsters, specials, weapon
types and field messages -57 to -60: Blaze's name at 0x49A, Heal's at 0x4AA). The original game already shows other strings for
spell and item names there, so new spells are no worse in that scene. Its 0x2D1-0x33C hold location labels, which phase 3's pass
leaves (outlier, reported).

### 11.4 The debug scene labels (0x2B3-0x35B; the plan takes 0x2D1-0x33C)

- **Same ids everywhere:** `tools/text/x5_label_ids.py`: every regular bank holds S3's labels at 0x2D1-0x33C (BTL327 ... BORO): S3
  translated 71 banks, S3JP 71, the port's S1 80, S2 84 and PD 8 (the PD's 0x2D1-0x2D3 are its spell names, `BANK_PD_SPELL_MSG`).
  The outliers are X5FED89, X5NEOPRO and X5OP201 (other strings) and X5JINMEI (47 the same and 61 empty in the translated disc, all
  the same in S3JP).
- **Readers:** in the C only x018.c 735, `x003_text_at(scene + 0x2B3, win, 8, 2)` in `x018_scenes` (ORIG 0x06088FE0, rows 0-0xA8,
  retail-debug-mode); with `BANK_ALL` only bank 0 (S3) shows them, S1 / S2 rows already print "S1 row" / "S2 row". `x5refs.py S3 S2 S1
  PD --all`: S3's 719 literals in 0x2B3-0x35B are none of them a message id (no curmsg store, no argument of X003's 0x060368A8 /
  0x060368D8 or X022's 0x060700E4): flags (0x0602A090 ...), file loads (0x060124BC), 0x309 (the exit to the title, lib_town1.c 196),
  battle flags. None in S1, S2 or the PD either.
- **Cost:** only the retail-debug scene list. One tool note: `tools/port/port_scenes.py` (`unused_groups` / `shrink_shared`) already
  empties the 169 labels in a ported bank over 64 KB (builds from the original Japanese discs only); no bank in today's all-in-one has
  them emptied. **Change (4.1, 4.2):** all 169 labels are emptied, not 108, or `_2T02D2` is 295 B short in the all-in-one.

### 11.5 Plan changes

1. 3.2: the rows (records + extra rows) leave the text banks; a resident place is chosen in phase 2 (1ST's gaps first, then X039's
   pieces, X003's tail; a 4 B extra row makes 1,296 B). `x5lib` needs no change. Phases 2 and 3 are updated.
2. 4.1 / 4.2: all 169 debug scene labels emptied; X018 prints row numbers for every S3 row in retail-debug builds.
3. 2.1 / 2.2 / 2.3: the 0x06068030 icon readers, `x045_special` for `x045_action`, `bsk_levelup`, the class row offset.

### 11.6 For the owner

Nothing to decide now: the place of the rows is engineering, and the cost of the labels falls only on the retail-debug scene
list. If phase 2 finds no resident place for 1,296-1,528 B, the fallback is a cart-only variant of the switch, and that would be
a question (which builds carry the new spells).

## 12. Phase 2 (6 Dec 2026, agent xs3): the header, the accessors, the cartridge branch

Branch `extended-spells-2` (from cart1's `cart-map`: the map). Round 93 made the Extended Spells cartridge-only, so the rows' place is the map's `SPELL_ROWS`
(0x22420000, 4,096 bytes), not 1ST's gaps (3.2): the 1,528-byte block of 3.1 fits with room.

**The block** (registry_spells.h; ENGINE_NOTES "The cartridge map", "Extended spells: the rows"): +0 u32 magic 'SPL1', +6 u16 N (rows present), +16 the 54 records (20 B, X002's
layout), +1096 the 54 extra rows (8 B: behaves as, animation spell, animation levels as 4 x 2 bits, flags = bit 0 split damage and bits 1-3 the after-hit status, 4 spare bytes).
Reads go through the cache-through address. An id with no row (no cartridge, no magic, id past N) answers spell 0's row and "behaves as 0, looks as 0, no flags".

**The accessors** (every one is the original's expression with the switch off): `SPELL_IS_EXT`, `SPELL_ROW`, `SPELL_EXTRA`, `SPELL_BEH`, `SPELL_ANIM`, `SPELL_ANIM_LV`, `SPELL_SPLIT`,
`SPELL_AFTER`, `SPELL_NAME_MSG`, `SPELL_DESC_MSG` (the message formulas of 4.1). `x002_spell_row` branches to the block for ids 74-127 (after the PC's wide branch and the PD
Standalone's own rows 74-76). The call sites of 2.2 are phase 4, the name and description sites phase 5; `bank_spell_msg` is unchanged.

**The catalog item** `extended-spells` (`catalog/mods/`, planned, `cart_only`, in no preset) is a mod for now: an Extension (Core, `auto`) is on by default whenever the content needs it, and with no content yet it must stay off (an Extension item with no `auto` rule was on in every Definitive plan). Phase 3 turns it into the Extension with an `adds: spells` rule.

**What is not in phase 2** (kept to the brief): no spell data (the owner's values come with phase 3's writer), no loader of the block (phase 3: one builder file, loaded in `x002_main`
next to the specials block), no behaviour, text or icon. A phase-2 image therefore has no block and every id past 73 does nothing.

**Size per module** (fitcheck, switch on; X002 is the only module that changes): see the handover `Work/runs/agents/2026-12-06_xs3_handover.md`.

## 13. Phase 3 (7 Dec 2026, agent xs4): the data, the writer, the text, the limits

Branch `extended-spells-3` (from `cart-all` 512e4323, main 937faf1a merged in).

**The owner's rows** (`data/spells/extended_spells.csv`; the owner's Book2.xlsx Spells sheet of 6 Dec 15:07, rounds 94-95): one row per id 77-127 in the sheet's order of the rows that are not the game's own (36 ids: 77-112, Rockfall* first, Dash last). Their values are the owner's own columns (Distance as the sheet writes it, Targets, Damage, Cost, name); ours are the target, kind, element, formula, behaves-as, animation spell and levels, and a one-line draft description (the sheet has design text, not menu text: **drafts, the owner's to rewrite**). 31 are `complete`; five keep their id and stay empty until the owner's values come (`waiting`): Rockfall* 77, Transference 83, Stop 85, Burrow 88 (its Distance / Targets / Cost cells equal Stop's, which the owner said has mistakes), Detection 107. ids 113-127 are free for the roughly 40 more rows. Where a row needs an engine family that is not built (revive, countdown statuses, lasting areas, per-level statuses) it carries `needs` and behaves as 0: it exists and does nothing until phase 4.

**The writer** (`tools/data/spells_block.py`): CSV -> the block of section 12's layout, padded to the one sector (2,048 B; the range holds 4,096), plus `--text` (names and descriptions for the bank pass), `--check`, `--limits`, `--show`. Ids 74-76 (the Premium Disc's) come from the merged spells table at build time (our numbering 0x4A-0x4C; nothing of the game's rows is in the repo), with the plan's extra rows of section 8. The extra row's four spare bytes are now the after-hit status per level (Toxic Spray: weak / weak / strong / strong); the flags' status serves when they are 0. It refuses: an id outside 77-127 or twice; a value out of range; a reach past 3; a nearest past the reach; an area outside 1-4 on a used level; a kind that does not match its behaves-as; an animation spell or level the game's spell lacks; a character outside plain ASCII. It warns, and the build goes on: a name wider than the magic menu holds (72 px fits, 78 px does not: "Underworld", "Thunder God"), a description past 300 px.

**Where the block rides.** Not a file of its own: EXTENDED_SPELLS already brings `_CART.BIN` (options.h turns CART_CODE on), so `cart_build.py --spells` appends the block after the code (whole sectors) and writes its offset in the code block's header word +12 (cart_map.h, it was 0). `x002_main` copies it into `SPELL_ROWS` right after `CART_CODE_LOAD` (`SPELL_ROWS_INSTALL`, registry_spells.h: 512 words, cache-through, nothing without the cartridge, the code magic or an offset). The code block's own load also lays the tail after the code; it is never read there. No new file id, no new GFS entry. The catalog item names CART_CODE too, as the Skill Tree does.

**The text** (`tools/text/spell_text.py`, token `spells` in `item_text.py`'s text step, the same pass as the item text): in a regular bank the 169 debug scene labels (0x2B3-0x35B) are emptied, then the names of 74-127 go at 0x2D1 + id - 74 and the descriptions at 0x307 + id - 74; a bank that does not hold the labels (first row OPMOVIE, last TESTRYUTA) is left as it is: S3's X5FED89, X5NEOPRO, X5OP201 and X5JINMEI (X5JINMEI's table has other text there). Measured on S3's 75 banks: every regular bank gets smaller by 112-224 bytes with the 34 texts of today.

**The Builder's limits:** the row "Extended spells (new ids)": built of 51, the ids kept for the owner's values, the block's bytes; the file's problems are listed and stop the build (`catalog.spells_limit`).

**Proof:** `tools/data/test_spells_block.py` (round trip: every value read back from the bytes as registry_spells.h reads it; 14 refusals; the PD rows from a planted merged table, SYNTHETIC); `tools/text/test_spell_text.py` (a real S3 bank round-trips: labels empty, the text in, everything else equal, within 47,104 B); `tools/decomp/ext_spells_probe.py` part 4 (the install on a planted code block, SYNTHETIC). Real play and the images are the checks listed in the handover.

## 14. Phase 4 (7 Dec 2026, agent xs5): behaviour

**What is built** (all behind `OPT_EXTENDED_SPELLS`; with the switch off the code is the original's):
- **The accessor.** `spell_x(id, f)` in `decomp/include/registry_spells.h` reads the block's extra row (+1096 + 8 * (id - 74)): f 0-7 the raw byte, 8-11 the animation level for level f-8, 12-15 the after-hit status for level f-12 (the level's byte, else the flags' status). Ids outside 74-127 behave as themselves (f 0 and 1 return the id, 8-11 return the level), ids without a row return 0. It avoids libgcc (three conditional `>>= 2` steps on a `u32`; no variable shifts, no jump table). Macros `SPX_BEH`, `SPX_ANIM`, `SPX_ANIM_LV`, `SPX_SPLIT`, `SPX_AFTER` give `OPT ? SPELL_X(...) : original expression`.
- **One helper for every module.** `x003_spell_x` at 0x06038850 (X003's dead tail, as the specials' helper; about 184 B of C), reached by `CALLF(SPELL_X_AT, ...)` on the Saturn, inline on the PC.
- **X013 (battle).** Every compare of the cast spell's id that chooses a behaviour reads the behaviour id (the BEH macros): the experience, target-down, HP message, other, heal amount, status, snow-freeze, damage, hit, attack, cast and use-item paths. `x013_split_spell` is the game's list on the behaviour id OR the row's split flag. `x013_action` stores the animation spell and the level's animation level into 0x060885C4 and 0x060885D0, the cells X014 (its copy 0x0609D160) and X045's specials read, so those two need no change. `x013_fx_code` maps ids from `SPELL_NEW_FIRST` through the look (voice and camera follow the animation spell).
- **After-hit status.** `x013_spell_hit` reads `SPX_AFTER(spell, level)` and runs the game's own routine: 1 poison (weak), 2 poison (strong), 3 paralysis, 4 slow, 5 confusion (level 0), 6 frozen feet; the PD's case for 76 stays for the switch-off build (`!OPT && spell == 76`), with the switch on it is row data (its after-hit status).
- **AI and field.** X012 `x012_unit_spells` and `x012_usable_items` test the behaviour id for 5, and `x012_ai_spell_score` takes the split list on the behaviour id OR the flag. X008 `x008_field_effect` picks the effect by the behaviour id (the handlers get the spell's own number), and `x008_magic_menu`'s Egress test reads it.

**Not covered by phase 4** (rows carry `needs`, behave as 0): Thunderstrike's lasting square, countdown statuses (Doom, Endure), revive, Burrow, Teleport, Second Wind, lasting areas and per-turn effects: the game has no routine to point a behaviour id at.

**Proofs.** `emu/ext_spells_behaviour_test.py` (sh2emu, SYNTHETIC planted ids 77+; each plants a game spell's own 20-byte record with behaves-as and look of that spell, and compares the whole write set of `x013_action` with the game spell's run, every level, target set and random value 0 / 99; the spell-name message word is read as the game's). Cases: cast (39 behaviour classes + 7 controls with behaves-as 0 that must differ), fx, split, after, ai, field. `tools/decomp/ext_spells_probe.py` checks the SPX expressions equal the originals with the switch off and the accessor against a model. See the handover for the run results.

**Quirk for tests.** The battle state's X002 holds part of the decomp's own C, so a switch-on X002 must replace its whole code region (0x0602A3F8 to 0x0602D38C) plus its overflow, not a diff against the disc file.

## 15. Phase 5 (7 Dec 2026, agent xs6): menus, icons, names

**Plain words.** A new spell now has a picture in every menu that draws one, and its name and description come from the new text messages. The picture is either a game icon the owner's row names (Dash = the winged clock, Blizzard* = the ice crystals) or a new picture made by a recipe, and the new pictures cost nothing on the disc: they sit on the cartridge, built at build time from the disc's own picture file. A recolour costs 90 to 446 bytes of cartridge (seven recipes, 2,440 bytes together), and no CPU. The 22 spells whose picture comes from another disc (the Holy Ark) are not drawn: they show the game icon their row names, or the nearest family icon (a stand-in, listed in the handover).

**The decision that differs from the plan (3.3).** The plan put 128-entry tables into X011, X021, X026 and X032. The built version keeps one table of 128 entries in the cartridge's spell block (+1536, ending the 2,048-byte sector exactly; the u16 at +4 is 1 when the table is there). Why: the extended spells exist only on the cartridge; no module's code grows (the four modules' spare room stays); X032 has no relocation path for a moved table; and the switch-off build keeps the original 75-entry tables untouched (`--ident`). Every reader goes through one helper.

**What is built** (behind `OPT_EXTENDED_SPELLS`; with the switch off every site is the original's expression):
- **The table.** `registry_spells.h`: `SPL_OFS_ICON_FLAG` 4, `SPL_OFS_ICONS` 1536, `SPL_ICON_N` 128, `SPL_ICON_BASE` 0x002E2A48 (= 0x2D0000 + 0x12A48). `spell_icon_table(game)` returns the block's table when the cartridge answers and the flag is 1, else `game`. On the Saturn `SPELL_ICON_TAB(game)` calls the helper `x003_spell_icons` at 0x06038898 (48 B in X003's dead tail, next to `x003_spell_x` at 0x06038850); on the PC it is inline. An entry is the picture's offset from 0x002E2A48 as the readers add it (`entry + 0x12A48 + 0x2D0000`, 32-bit): a game picture keeps the disc's own offset, a cartridge picture is `address - 0x2E2A48` (mod 2^32).
- **The eight readers of 0x06068030 and the four tables.** X011 (0x0606B980), X021 (0x06069FF8), X026 (0x0607D62C), X032 (0x06090488), X017 `x017_icon` (0x0608A28C; also the Bestiary's and the status page's icons), X008 (the list draw), X023, X024, X027 (the shops' lists) and `bprep.c` read the table through `SPELL_ICON_TAB`. The scenes' shop code (`x1shop_t.c` in S2 / S3, `lib_scnpipe_s1.c`) uses `SPELL_ICON_TAB_ADDR`.
- **Names and descriptions.** `bank_spell_msg` (banks.h) maps ids from 74 to 0x2D1 + id - 74 under the switch (X003's text code 21, X013's cast message). `SPELL_MENU_NAME_MSG(id)` (switch off: the original `0x4D2 + id`) at X011 `x011_spell_mp`, X021, X032, X017 `x017_spells_view`, X008's magic menu and the Bestiary (`bestiary.c`); `SPELL_DESC_MSG` (0x35C + id below 74, 0x307 + id - 74) at X011 / X021 / X032 `x0xx_desc`, X017 and the Bestiary.
- **The pictures** (`tools/data/spell_icons.py`, `data/spells/extended_spell_icons.csv`): per id a source (`pd`, `game` + the game spell, `recipe` + a recipe name). A recipe is the owner's mockup operations (`rc`, `erase`, `keep`) on a game icon, then the shared palette's nearest indices (the mockup's `to_sf3_steps`), word-LZSS encoded. `tools/data/spells_block.py` writes the table, `cart_build.py --spell-icons` appends the relocated block and the pictures to `_CART.BIN` (inside the CART_CODE range), `banks_build.py` and the Builder's `recipes.py` pass them. Nothing of the disc is in the repository: the build reads the S3 disc's own ITEM_CG.DAT, X011.BIN and X003.BIN.
- **X018.** The debug scene list's labels were text from the 169 emptied bank messages; with the switch on it prints "S3 row" and the row number instead.

**Recolour cost (the owner's XS4 A).** Cartridge bytes per recipe: Doom 442, Endure! 434, Teleport 248, Gravity 446, Storm Breath 352, Megadrain 428, Bolt 90; total 2,440 B (2,448 padded to 4). ITEM_CG.DAT: 0 B. The table: 512 B for 128 entries, already inside the block's single sector. A game icon reused costs 0 B of picture. The cartridge's code block has room (112 KB range), so the answer to "recolours at negligible cost" is yes: about 350 B each on average.

**The File screen.** X032's spell mode (`M_W(m, 0xDC) == 1`) cannot be reached: the four places that write `m + 0xDC` all write 0 (the file menu's kind). X032 is a copy of the icon menu library; its sites were changed for parity with X011 / X021, and nothing draws a spell there. The "done when" wording for the File screen is therefore satisfied by the code reading the same macros, not by a picture.

**Not built, to decide.** `decomp/pd/*` (the Premium Disc Standalone): its engine has its own base (0x12A32), tables of 77 and 78 entries and its own message ids (0x3C0 / 0x247), so it needs its own table build and text pass; the shared switch is not enabled there.

**Proofs.** `tools/data/test_spell_icons.py` (the reader's arithmetic on the planted cartridge layout: 24 game icons and 7 recipes read back, the recipes equal to the mockup pixel for pixel, ids 0-73 unchanged); `tools/data/test_spells_block.py`; `tools/decomp/ext_spells_probe.py` (the helper, the flag cases, the switch-off equality); `emu/ext_spells_menu_test.py` (sh2emu on a real battle state, SYNTHETIC planted block and pictures and unit slots: x017_icon for the 105 ids with a picture hands the decompressor the stream whose decoded 576 bytes equal the plan's picture, and for the game's ids the switch-on module equals the disc's; x017_spells_view for a unit holding four planted spells (78, 81, 87, 112) draws four icons and the four names, messages 0x2D5, 0x2D8, 0x2DE, 0x2F7; x011_spell_mp and x011_desc for every id give SPELL_NAME_MSG and SPELL_DESC_MSG). Real play: `emu/ext_spells_menu_play.py` (queued, see the handover).

**15.1 The Definitive image's S1 scene build (8 Dec 2026, agent xs6c).** `xs6b_img` (Definitive + extended-spells + skill-tree) stopped at `scenes.py build --disc S1`: `X1BTL115` (older, see below) and `X1S_RM23` not built, `sh2eb-elf-ld` reporting overlapping `.orig.*` sections of X1S_RM23 (the sections after source line ~6692 had contiguous load addresses, not their own). What was found, and what was not:
- The brief's guess (the changed LIB function `s1_rinoin_06062238` is in X1S_RM23) is wrong: the scene files that carry it on S1 are X1RINOIN, X1SHOP_T and X1DREAM (`scenes.py --disc S1 where s1_rinoin_06062238` and the fitcheck's new list), not X1S_RM23. X1S_RM23's source differs from main's image build by one line, the `#include "registry_spells.h"` that `lib_scnpipe_s1.c` now puts in every S1 scene file; the preprocessed text differs only by unused `static inline` functions, and the C section sizes of its 47 functions are the same with and without the include and with and without the two switches (compiled by hand with the image's 136 switches).
- X1S_RM23 built and packed correctly alone, in-process, with the image's flags (6 functions moved, none kept), and as a listed file in fitcheck runs of S1 and ALL (`--scene S1:X1S_RM23`: FIT, 572 bytes of the slots free). The failure has so far appeared only in the whole-disc worker-pool build of the image.
- Fitcheck gap (closed): a switch tested inside a LIB block reached only the lib file in `option_index` ("scene libraries"). `option_index.lib_funcs()` now names the LIB functions that test a switch, `fitcheck.scene_files` asks `scenes.py --disc D where NAME` for each and builds those files too (S1 X1DREAM, X1RINOIN, X1SHOP_T for EXTENDED_SPELLS). `fitcheck --scene DISC:NAME,...` adds files by hand and `--scene S1:*` builds a disc's whole scene set as the image does. The listing alone would not have caught X1S_RM23.
- `tools/decomp/scenes.py` is a root of the port cache's stamp (`cachestamp.KINDS['port']`): any edit of it makes `Work/port/S1bank` etc. stale and every fitcheck copy step stops with "STALE CACHE". Change tooling around it, not in it.
- X1BTL115 (main's image too): `0605E7D4` carries `OPT_LEADERS_SPEAK` and, through `bank_cut_next`, `OPT_SCENARIO_BANKS` (the Synchronology's cut). Its C is larger than its slot and finds no place, so the packed file is refused; the image takes the file `relink.py` makes (banks_build prints "not packable with the switches (relink builds them)"), so the option code is NOT lost. It is only unmet when two files fail at once: banks_build accepts the refusal only when it is the one file not built.
