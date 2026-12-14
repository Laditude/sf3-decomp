# Extensions: the standard process, and a survey of candidates

14 Nov 2026 (the user: "take this opportunity to consider other extensions, ensure the process is documented").

An **Extension** is a Core mod with an `auto` rule (`docs/BUILDER_MODS.md`): a capacity extension the player never switches by
hand. The plan turns it on when something needs it, through `needs_extensions` or `auto.adds`, and says why
("on because Item Additions adds items"). Existing: Extended item list (`extended-items`), Extended characters
(`extended-characters`). Planned: Extended monster list (`wide-monster-ids`, plan in `WIDE_MONSTER_IDS.md`), Extended specials list
(`extended-specials`, plan in `EXTENDED_SPECIALS.md`, 16 Nov 2026). Built for testing (19 Nov 2026, no catalog item yet):
per-bank battle numbering (`OPT_BANK_BATTLES`, `SCENARIO_BANKS.md` §15). Every table's limit, what extending it costs
and its breakpoint variants: `EXTENSION_LIMITS.md` (19 Nov 2026).

Marking: *(unproven)* means not read in the code or measured. Part 2 is survey depth: limits are quoted from the docs named,
sizes are estimates.

---

## Part 1. The standard process

Use `WIDE_MONSTER_IDS.md` as the worked example for each step.

1. **Map every site and table.**
   - Every reader and writer of the id or count, across the engine modules, 1ST, EFFECT.BIN and the scene C of all four
     discs; each classified (read as an index, compare to a constant, copy, write, pass to a call) with file, function and
     address.
   - Every table indexed by it (location, entry size, index, growth).
   - Tools: `tools/decomp/call_args.py` and `option_index.py` for who calls what and which switch tests what, a literal-offset
     scan with base tracing for fields (`tools/decomp/monster_id_sites.py` is the worked one: it regenerates the CSV from the C
     plus a hand-kept overrides file), `grep` for constants. Put the list in a CSV beside the doc
     (`docs/wide_monster_ids_sites.csv`: file, line, function, address, kind, verdict, reach).
   - Verify every ambiguous hit (a `+0x78` may belong to another structure). Close what the scan cannot see by scanning the
     original binary of **every** function, not a list of "left original" ones (that list could not be reproduced for the
     monster ids: `monster_id_sites.py bin`), and read the computed offsets and the calls through tables.
   - Precedent: `REGISTRY_SITES.md` (items, characters).
2. **Prove the storage choice from the code, not a census.**
   - A spare byte is "free" only if a search of every reader and writer finds none, including halfword and word accesses that
     cover it and whole-record operations. A byte that something zeroes is not free (the +0xAD case).
   - Prefer the option that leaves legacy readers valid (a legacy alias byte) over one that makes them alias.
   - Never grow a record or table whose stride other code assumes.
3. **Assess save, RAM and disc impact against the measured limits.**
   - Save: `SAVE_FORMAT.md` (internal memory 29,548 B = 510 blocks, the worst battle save, the compact layout's formulas) and
     `SAVES_AND_CAPACITY.md`. State bytes per save type and the effect on old saves.
   - RAM: the load map (`sf3-load-map` / `docs/MODULES.md`): what lives at the table's address in the state that uses it.
   - Disc: `DISC_BUDGET.md` (540 MiB game data of about 703 MiB) and the CD loads per battle.
4. **List the risks and their planning-stage mitigations.** Typical: constants in scenes, saves from before the patch, fixed
   overlays, CD loading, AI and scripts that name the thing, editors and mods, sentinels (0xFF, 0, 999, -1), hot paths.
5. **Build in small phases behind a switch.** A build switch `OPT_<NAME>` (default 0, in `decomp/include/options.h`, found by
   `option_index.py`); accessors that expand to the original expression with the switch off; each phase one commit,
   revertible; **switch off is byte-identical** to the previous build.
6. **Test each phase.** funcdiff (switch off byte-identical, per module and per scene library), lockstep
   (`emu/lockstep.py`, `scene_lockstep.py --freeze-rng`), headless battle runs and bootstep states, save round trips (old
   save in the new build; new save in the old build); real-play states are the headline, synthetic states are labelled.
7. **Wire it into the catalog as an auto Extension.** A JSON in `tools/builder/catalog/core/extensions/` with `auto.when`
   (plain words) and `auto.adds` (`items`, `characters`, ... or a new kind) so the plan turns it on; mods that need it list it
   in `needs_extensions`. Add its limit to the Review step's limits list (the user's rule: show limits up front). A template
   that excludes a needed Extension is reported as a problem.
8. **Document it.** The plan doc (this process's output), the site CSV, the changed tables in `DATA_TABLES.md`, the
   builder's user-facing text in `BUILDER_GUIDE.md`, findings in `ENGINE_NOTES.md`, and a row in the table below.

Rules from the project that apply to every Extension: every gameplay-affecting choice is the user's to make
(asked, specifically); no SF3X or patcher content; the safe route stays available (an Extension must not be required by the
Reference build).

---

## Part 2. Survey of candidate Extensions

Size: small (a field or a few tables), medium (tens of sites, a table move), large (hundreds of sites or a format).
Limits are from the cited docs; *(unproven)* where I did not read the code for this survey.

| Candidate | Current limit and cause | Where it lives | Who needs it | Size | Main risk |
|---|---|---|---|---|---|
| **Characters and force lists** | 60 characters in S3's original layout (ids 0-59, 60 = leader alias/turn mark, 127 scratch). The registry plan: 61-100 (`CHAR_COUNT_MAX` 100, engine maximum 126); tiers 60 / 80 / 104 / 126 for the force lists. Causes: record array 60 x 0xB0 at 0x06033BE0, friendship triangle 1,770 B, force nibbles in the event flags (bytes 0-0x1D), the save's 60 slots, X002 `x002_record` bounds | `REGISTRY.md`, `REGISTRY_SITES.md` section 2, `registry_chars.h`; X002 0x0602A3F8, friendship 0x0602B074 | Extra characters (roster spreadsheet), Randomizer pools, S1+S2+S3+PD merged roster | large (in progress as `extended-characters`) | Save size: 126 characters need the backup cartridge for battle saves (SAVE_FORMAT.md 0). Force-list UI counts (up to 12 or 14 active) |
| **Items** | 9-bit item word (id 0-0x1FF, 0x4000 cracked); S3 has 300 used, merged 318 + rare items; depot and deals 256 B each hold nibbles for ids 0-149 and **byte counters for 150-255** (original); the merged form is nibbles + `ITEM_RARE_MAX` = 32 counters (318 nibbles padded). Beyond 0x1FF the flag bits move | `registry_items.h`, `REGISTRY_SITES.md` section 1 (about 130 sites: X002 `item_row` 0x0602BC48 ... X035), monster drops (3 words per record) | Item Additions (mods that add items), campaigns (S1/S2 items), Randomizer | medium-large (`extended-items`, planned) | The 99-counter slots: only 32 rare items can hold counts past the nibble (15) so a mod that adds many stackable items hits `ITEM_RARE_MAX` before 0x1FF; shop tables sized 41 lists |
| **Spells and spell levels** | Spell ids are one byte (0-255; text code 0x15 masks with 0x7F, *(unproven)* for the width at each site); a record holds 3 spells {id, level} (+0x24-+0x29) and the S3 table has 3 levels; the 4-level plan (spell-levels-plan: S3 table base, Drain decision, buff and area options). Causes: record fields, the level lookup in X013, `x014_effect_slot` | X013 spell rules, X014 0x06098F28 (74 + 37 effect slots), EFFECT.BIN | Spell Levels mod, Item Additions (item spells), Class mods | medium | S1 remap caution (S1's spell tables differ); the effect slot table is `id % 74` style; a level 4 needs a new row per spell |
| **Specials** | **Planned: `EXTENDED_SPECIALS.md` (16 Nov 2026).** Special ids: 1 byte in the record (+0x38-+0x43, +0xAE), the class rows (+78-+89), the monster stats rows (+0x28-+0x2B) and item modifier kind 18; the merge needs 0x100 (S2's Flame Prison: Tybalt) and 0x101 (S1's Demon Call: the Dark Rapier) | record +0x38-+0x43 and +0xAE, high bits in the free +0x7F; X013 table A, 16 lists, table E; X014 attack animations; names 0x71B + id | merged S1/S2 specials, new specials by mods | medium (two reader functions, four writers, 29 table sites: `extended_specials_sites.csv`) | a reader left unconverted aliases (0x101 acts as 0x01); X045's voice codes 0x3DD-0x3E5 |
| **Classes and promotion tiers** | Class ids 0-0xFF; **tier is derived from the id** by thresholds (+0x78 above 31 -> tier 1, above 71 -> tier 2; promotions add 32): sites in X002 (`x002_class_tier`), X007, X013 (`lv + 10 / + 20`), X023-X027, X031/X033, scene libraries (about 60 sites: the group A/B of `WIDE_MONSTER_IDS.md` 1.3). The merged table states `tier` and `promotes_to` instead of the id rule | CLASSES.md, `x033_set_class`, class rows (S3's 0x5C-0x7A bytes) | Class mods, extra characters with new classes, Gaidens | medium-large | The id rule is everywhere; a table-driven tier means converting about 60 sites plus every scene check `< 0x20 / 0x48`. The same byte holds a monster id: the wide monster id's legacy byte shares the risk |
| **Friendship tables** | One byte per pair, the triangle `FRIEND_INDEX(a,b)` for slots a<b: 1,770 B at 60 characters, 4,950 B at 100, 7,875 at 126 (`registry_chars.h`); X002 0x0602B074 | the save (SAVE_FORMAT.md: nibbles + triangle), X002, X008/X017 pages | Extended characters | small if sized with the roster; medium for the save | Save budget: at 126 characters the friendship is the largest block |
| **Monster ids** (wide ids) | 1 byte at record +0x78 (class and monster id share it), 212 monsters in S3 | `WIDE_MONSTER_IDS.md` | Merged monsters (467 types), Randomizer, new monsters | large (planned) | Aliasing of constants; the stats table does not fit WRAM (section 2 of that plan) |
| **Monster portraits and face groups** | FACE64M slots `0x80 or slot` = 128 slots; the monster list groups ids per slot with a 999 sentinel (X017 0x0608E8C8, X008 0x0605C374); character faces 0-119, NPC faces 120-299 by bank (SCENARIO_BANKS.md) | X017, X008, X032 (S1), FACE64M.DAT | new monsters and NPCs, Head Style work, merged banks | small-medium | The two copies (X008, X017) must change together; the 0x80 flag leaves 7 bits (128 slots) *(unproven past this)*; 999 sentinel |
| **Text banks and message ids** | Message ids 16-bit; bases added by X003's expander 0x060398B4: 0x648 monster names (0x648-0x71A), 0x71B specials (256), 0x13A characters, 0x19F class names, 0x51C, 0x4D2, 0x20A, 0x185; every X5 file carries a shared bank (TEXT_BANKS.md); a merged item list needs a 512-entry block in every bank | X003, X5 files, `docs/TEXT_BANKS.md` | every id Extension (names), Item Additions, translators' banks | medium | No gap after a range: ranges are packed (0x71A -> 0x71B). New ranges must be added to every bank (about 170 X5 files per disc) and to the translation patch's text. Free ranges *(unproven)* |
| **Effect blocks and slots** | EFFECT.BIN: 69 blocks of 32 KB at 0x06048D00, one loaded at a time; `x014_effect_slot` maps spells to 74 slots (table 0x0609B0D0, s16) and specials (0x8000 flag) to 37 (0x0609B164); `id & 0xFF` wrap | X014 0x06098F28, EFFECT.BIN (98.9% in C, 5,587 / 5,710 functions) | new spells/specials with new effects, spell levels | medium (a block is code: a new effect = new C) | A block must fit 32 KB and the RAM window; 123 binary-by-design functions; the byte-wrapped id |
| **Combat stages** | X014's scenery table: 16-byte records (0x06099EDC, 736 B = 46 maps), per-terrain stage lists (8), BTLENKEI.DAT backgrounds (51 on the PD), X2ST stage files (X2ST401-410 PD; S1's 31, S2's own) | X014, `docs/SCENARIO_BANKS.md` 13.2 | new battles on new maps (Gaidens, Camelot Remix), merged banks | small-medium (data) | The table is inside X014's data, in place; per-bank swaps exist (SF3X history); stage file count and CD seek |
| **Map and scene counts** | 169 scene files (S3), 196 (S2), 159 (S1), 28 (PD); scene id and battle id spaces: won flag `0x380 + battle id`, event flags 512 B (4,096 flags: `x002` 0x06030FA0 + 0x1AC in saves), the warp tables per scene; the scene area 0x0605E000 (one scene loaded at a time) | X002 flags, scene tables (`SCENE_API.md`), DATA_TABLES | new battles, towns (MAKING_A_TOWN.md), merged campaigns (flags per bank: `SCENARIO_BANKS.md`) | medium | Flag space: 4,096 flags shared; the merge already needs per-bank flags (3 banks) and bigger saves (`26,456 B` estimate) |
| **Sound and music ids** | SEQ/TON ids (recipes -> ids 0x80+ in the audio editor), music ids in the scene tables (`MUSIC_IDS.csv`), the sound driver on the 68000 with its own area map, battle music by monster pairs | X007 pairs 0x0605D6D4, sound command table, SOUND.ENV (`sound-driver-decomp.md`) | new music, merged S1/S2 music (already on the PD), battle music per monster | small (data) / large (driver change) | The 68K driver's sample RAM and the SEQ table sizes are fixed by the driver *(unproven for new ids)* |
| **Battle limits** (units, reserves, skills) | 60 monster records, 52-byte placement slots (52 per table, tables 1-4), 60 enemy slots in saves, 12 active force members, `x012_ids[74]` arrays | X012, BATTLE_TABLES.md | big battles, Camelot Remix, Gaidens | medium | The record array is fixed (0x060312A0 region); saves assume 60 |
| **Shops and lists** | 41 shop lists (id % 100, +20 from 100). **Built 14 Dec 2026 (Extended shop lists, planned):** the lists through X023's pointer tables in the disc's place (0x0607CED8-0x0607D718) and after X023's variables (0x0607F300-0x06080000, the file made longer): 5,440 bytes a bank, at most 63 items a list (a builder rule; the buy screen pages any number of rows of 7) | X023; `tools/data/shop_inventory.py`; ENGINE_NOTES "The shops, X023" | the owner's larger custom inventories (his workbook, the builder setting shop_inventories) | small, data only (no switch) | X013 at 0x06080000 must stay resident: the file never passes it |

### Notes by candidate

- **Characters, items, specials, friendship** are one family: the registry (`REGISTRY.md`) and the compact save
  (`SAVE_FORMAT.md`) are their shared design; do them in that order: registry headers first, then switch-off accessors
  (as for wide monster ids), then the save.
- **Class tiers** and **monster ids** share the +0x78 byte; plan them together (the legacy byte of
  `WIDE_MONSTER_IDS.md` 3.3 is what keeps class code working).
- **Text banks** are the common blocker: every id Extension adds names; allocate message ranges once, centrally
  (a `registry_text.h`), before the second Extension that needs them.
- Order by what is already needed: items (campaigns need the extended list), characters (roster), then monsters (merged
  banks), then classes/spells (mods).

### What a new Extension's plan must contain (checklist)

Mirror of Part 1: the site CSV; the storage proof; the three impact numbers (save bytes, RAM address and size, disc MiB);
the risk list; the phase table with the switch name and the tests; the catalog JSON (`auto.when`, `auto.adds` or
`needs_extensions` from the mods that need it); the doc and the BUILDER_GUIDE text.
