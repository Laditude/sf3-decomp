# Character classes in the Shining Force III engine (S3 GS-9203 V1.001): audit for 107 → ~214 classes

Read-only audit, 2026-10-12. Every address is Scenario 3 (S3, translated disc, Work\S3 modules)
unless marked PD, S1 or S2. Scripts and raw scan output are in `classes\scripts\` and
`classes\*.tsv` next to this file; Ghidra decompiles for X005–X046 are in `classes\decomp\S3\`.

## 0. Short answer

* A class is **one byte in the character record (+0x78)**. The engine has **no table indexed
  by class id**. The only per-class resource is the name text: message `0x19F + class`.
* The engine stores everything else about a class **per character**:
  * stats, growth, spells, specials, resistances, movement type and equip types come from the
    X033/X031 row for the pair (character, class);
  * portraits, map sprites, HUD faces, combat and menu models come from character × tier.
* What really limits the class count is **the id itself**:
  * **Tier comes from fixed id ranges.** Ids below 0x20 are unpromoted, 0x20–0x47 are first
    promotion (P1), and 0x48 or higher are second promotion (P2). This is tested in the tier
    function and in about 20 inline checks in the modules (plus about 21 in scene files).
  * **First promotion is the arithmetic `class + 0x20`** at about 9 live sites plus scenes.
  * **Second promotion is a table** keyed by (character, P1 class). The engine has 4 copies,
    but only 2 are live (church, debug).
  * **Names are 107 consecutive messages** (0x19F–0x209). Message 0x20A comes right after them,
    so the range can't grow in place. There are 27 live name sites.
  * **Two hard-coded class-id lists:** healers (X013 0x060825CC) and fighters who need no weapon
    (X007 0x06057C0A).
  * **Monster-id special cases also read +0x78.** Some of them also run for party units. New
    class ids from 0x6B up would land on these boss ids. Two existing classes already collide:
    0x56 Commando (David) with Abdark, and 0x6A Hermit (Unoma) with Colossus.
* An id is still one byte, so ~214 classes fit (0x6B–0xFE gives 148 new ids). The work is
  making **tier, promotion, names and flags table-driven**, as described in §6.

## 1. What "a class" consists of

| Aspect | Where it comes from | Keyed by | Notes |
|---|---|---|---|
| Identity | record +0x78 (party ids 0–59 at 0x06033BE0 + id×0xB0; SF3X ids 60–126 in cart). For enemies (0x80–0xBB at 0x060312A0) the same byte holds the **monster id** (X012 0x060753E0 stores it after copying 0x4B bytes from X019). | — | 8-bit. Saved with the whole record (save +0x35D8 party, +0x0C98 enemies). |
| Tier (U/P1/P2) | **id range**: X002 0x0602B044 (`>71 → 2, >31 → 1, else 0`) and ~20 inline checks | id | SF3Tools `Stats.cs` uses the same rule. S1/S2 use 0x20/0x40 (§5). |
| Name | X5 message `0x19F + id` (shared bank, 107 consecutive entries 0x19F–0x209; 0x20A = "Opening Movie") | id | The only class-indexed resource. |
| Stats, growth curves, spells, specials per weapon level, luck/mov/turns/regen, resistances, slow/support, magic bonus, movement type (+0x6A), 8 unknown bytes 0x6B–0x72, weapon/accessory equip types | X033 rows (file 0x1030, 0x7B bytes each; 142 rows + 0xFF terminator ending at file 0x546A), identical copy in X031 (file 0x0FF4, used in battle) | (character, class) | Linear search: X033 0x06078594 / X031 0x0604CD58 (character byte compared signed, class unsigned). 0x060785CC copies the row into the record (+0x17..+0x23, +0x4E..+0x61). |
| Starting class | X033 InitialInfo file 0x54E6 (60 × 0x20; byte +1) | character | |
| First promotion | `class + 0x20` (arithmetic) | id | Only valid for ids < 0x20. |
| Second promotion | table (char, P1 class, P2 class, 0) ×60, ended by 0xFF: X024 0x0028E1F4, copies X023 0x0607D834, X027 0x0607CDB0, X018 0x06089F00 (PD: same content at 0x0028E1FC, 0x0607D83C, 0x0607CDB8, 0x06089F00). Live readers: X024 church_promote and X018 debug only; the X023/X027 copies are read only by dead code. | (character, class) | Needs flag 0x15F and level ≥ 20 (X024). |
| Healer (heal-EXP rules) | X013 0x060825CC hard-coded list: 0x03 0x06 0x23 0x26 0x34 0x36 0x3E 0x58 0x5F 0x67 0x4B 0x50 | id | |
| Fights without a weapon | X007 0x06057C0A: class 6 (Monk) or 0x26 (Master Monk) skip the "no weapon" refusal | id | Fist Master 0x4E is not in the list. |
| Level cap / growth curve | unpromoted: cap 20 and the 1–20 curve; promoted: cap 99 (X033 0x060789BC, X031 0x0604D180, X013 0x06086818) | tier by range | |
| Weapon-EXP cap 150 | unpromoted only (X013 0x06080A8C) | tier by range | |
| Effective level (EXP, party auto-fill, church cost) | lv +10 (P1), +30 (P2) | tier by range | One kill-EXP variant uses +10/+20 with a 0x40 boundary (S1/S2 leftover, §3.3). |
| Item equip restrictions | item flag bit0 = needs promoted, bit1 = needs P2 (X002 0x0602BC84) | tier by range | |
| Graphics: portrait, map sprite, HUD face, combat model, menu model, scene actor | **character × tier** tables (§3.2) | character + tier | No class graphics at all. A character with two classes in the same tier looks the same in both. |

S3 data facts:
* 59 characters have rows. No character has two classes in the same tier.
* 83 of the 107 ids are used.
* Unused ids: 0x0A–0x0C, 0x10, 0x11, 0x13–0x1F and 0x42–0x47. Most of the unused U ids are the
  S2 characters' unpromoted classes (Steam Soldier, Werewolf, Mecha Bot…), so the merged
  campaign needs them.
* Several classes are shared by up to 5 characters (e.g. 0x21 Cavalier).

## 2. How the class byte is found

* **Byte loads of +0x78:** a scan of all S3 modules for `add #120,Rx` + `mov.b @Rx` and for
  `mov #120,r0` + `mov.b @(r0,..)` gives 97 sites (`scan2_S3.tsv`). `site_summary.tsv` lists
  the compares, constants and calls that follow each one.
* **Tier function:** 2 literal references to 0x0602B044 and 20 to export 0x0602A1BC.
* **Name literal 0x19F:** 30 hits (27 live).
* **Biased accessors (offset + 0x80):** X026 0x06078070 reads the class through `r5 = -8` at
  0x060798BE (Reserves panel). X012 0x0607AE34 and its getters 0x0607AE50–0x0607AEC4 are never
  called with -8.
* **Scene files (X1*.BIN):** 233 class/monster-id reads (`scenescan3.py`, §3.12).
* Other `add #120` hits are a stack frame (`add #120,r15`) or other structures (X014/X044 model
  structs, X009/X049 movie). PD gives 92 sites, the same set less X026/X044 (§5).

## 3. Site catalogue

Column "side": **party** = can run for party units (class semantics); **enemy** = guarded by
`id > 59`, `id > 127` or `id & 0x80`; **any** = runs for whatever unit it's given.

### 3.1 X002 (resident)

| Address | Function (export) | Use | Evidence |
|---|---|---|---|
| 0x0602B044 | tier (export 0x0602A1BC; X002's own call at 0x0602B9DA) | class → 0/1/2 | `add #120,r1; mov.b @r1,r1; extu.b; mov #71,r1; cmp/gt; … mov #31,r1; cmp/gt; movt r0` |
| 0x0602A7F8 | effective level (export 0x0602A3A8) | lv + 10 if class > 0x1F, + 20 more if > 0x47 (id < 60 only) | 0x0602A81A `mov #31`, 0x0602A822 `mov #71`. Used by party auto-fill 0x0602A840 (via 0x0602A896, 0x0602A8DA). |
| 0x0602BC84 | equip check (export 0x0602A1F8, 22 external callers in X007/X008/X023/X026/X027/X035) | item flag bit0 needs class > 0x1F (else -5), bit1 needs > 0x47 (else -6); also sex flags | 0x0602BD38 `mov #31`, 0x0602BD48 `mov #71` |
| 0x0602B918 | portrait id (export 0x0602A324) | `char + tier*60` (uses tier fn at 0x0602B9DA) | |

### 3.2 Tier-function callers (character × tier resources)

All of these become correct once the tier function is correct.

| Module | Call site | What it selects |
|---|---|---|
| X002 | 0x0602B9DA | portrait = char + tier×60 |
| X005 | 0x0603D1B2 | sprite-set cache: reload when the tier changed |
| X007 | 0x06054B28 | battle preload, party sprite/face table 0x0605C650 (28-byte rows, per tier sector/size) |
| X007 | 0x06054CFC | HUD face (x007_hud_face hook), same table |
| X007 | 0x060566AE | byte table 0x0605D714[(force nibble & 3)×3 + tier] (party; char 58 special-cased); enemies use the monster pair list 0x0605D6D4 (default 5) |
| X008 | 0x06055A04 | field sprite (same 28-byte layout) |
| X008 | 0x0605AFAE | face per tier |
| X012 | 0x06077D28, 0x06077D54 | effective level +10/+30 for two units (battle-script compare) |
| X014 | 0x06098AE2 | combat model `char*16 + tier*4 + weapon slot` (x014_model hook) |
| X017 | 0x0608D6F6 | status face per tier |
| X022 | 0x06071DB0 | scene actor sprite table 0x06075EE0 (28-byte rows) |
| X025 | 0x06078192, 0x06078B28 | HQ advisor: entry condition `tier > 1`; figure table 0x06079894 per char × tier |
| X026 | 0x060783A4, 0x06078440, 0x06079BDA, 0x06079C46, 0x0607A456, 0x0607A4CC | Reserves faces per tier |
| X044 | 0x0607CB32 | menu model `char*16 + tier*4 + slot` (x044_model hook) |
| scenes | 22 X1 files reference 0x0602A1BC | per-scene sprite/portrait choices |

### 3.3 Inline id-range checks (bypass the tier function)

These must all be changed for new U/P1 ids, because any id > 0x47 is treated as P2.

| Module | Address | Function | Rule | Live? |
|---|---|---|---|---|
| X002 | 0x0602A81A/22 | 0x0602A7F8 | effective level +10 / +30 | yes |
| X002 | 0x0602BD38/48 | 0x0602BC84 | promoted / P2 item flags | yes |
| X007 | 0x0605B598 | 0x0605B2AC (battle equip window) | if class ≤ 0x1F: class += 0x20, re-test equip, class −= 0x20 ("usable after promotion") | yes |
| X008 | 0x0605A9D0 | 0x0605A6E4 (field equip window) | same as X007 | yes |
| X013 | 0x06080AEE | 0x06080A8C | weapon-EXP cap 150 if class < 0x20 | yes |
| X013 | 0x06082046/4E (+0x0608206A) | 0x06081FA8 (damage EXP) | effective level +10/+30 for attacker and party target | yes |
| X013 | 0x060822B6/C4 | 0x06082268 (kill EXP) | **+10 if > 0x1F, +10 more if > 0x3F**: S1/S2 boundary left in S3. P1 classes 0x40–0x47 count as P2, and P2 gets only +20. | yes (called 0x060837F6, 0x0608384A, 0x0608475A) |
| X013 | 0x06086834 | 0x06086818 | battle level-up: none if unpromoted and level 20, or level 99 | yes |
| X018 | 0x060887D6 | 0x060883DC (debug Prm) | promote: ≤0x1F → +0x20, else table 0x06089F00 | debug |
| X023 | 0x0607B80E | 0x0607B7C0 (shop member window) | if ≤0x1F and lv ≥ 10, show name of class+0x20 | yes |
| X024 | 0x0028D64A/50 | 0x0028D628 church_promote (export 0x0028C054; SF3X hook 9) | ≥0x48 → -1; <0x20: lv ≥ 10 → class+0x20; else flag 0x15F, table, lv ≥ 20 | yes |
| X026 | 0x0607B846 | 0x0607B7F4 (window) | shows name of class+0x20 when **lv ≥ 10, with no unpromoted test** (quirk) | yes |
| X027 | 0x06079EDA | 0x06079E8C (blacksmith member window) | like X023 | yes |
| X027 | 0x0607B92E/46 | 0x0607B80C | temporary +0x20 / −0x20 around the equip check | yes |
| X027 | 0x0607C0B6 | 0x0607BC98 (mithril forge) | `class > 72` (0x48): off-by-one P2 test | yes |
| X031 | 0x0604D1D6, 0x0604D32C | 0x0604D180 (battle level-up) | cap 20 if < 0x20; unpromoted vs promoted growth function | yes |
| X033 | 0x06078A12, 0x06078B68 | 0x060789BC (level-up; SF3X runs it from the cart copy) | same as X031 | yes |
| X024 | 0x0028D6E8 | 0x0028D6DC | "next class" (≤0x1F → +0x20, else table) | **dead** (no reference) |
| X023 | 0x0607CA26 / 0x0607CAA4 | 0x0607CA1C / 0x0607CA7C | next class, promotion preview (calls 0x0607803C, which is X023 data, not X033) | **dead** |
| X026 | 0x0607C9B6 | 0x0607C8F8 | promotion preview | **dead** |
| X027 | 0x0607B0F2 / 0x0607B170 | 0x0607B0E8 / 0x0607B148 | next class, promotion preview | **dead** |

The dead functions are shared promotion-window code compiled into each shop module; nothing
calls them (`live.py`). Their space can be reused for patch stubs.

### 3.4 First promotion = class + 0x20

Live sites:
* X024 0x0028D668 (`add #32`);
* X023 0x0607B83A, X026 0x0607B872 and X027 0x06079F06 (next-class name; never drawn: panel mode 6,
  which no caller passes, CLASSES.md);
* X007 0x0605B5A2/0x0605B5B0, X008 0x0605A9DA/0x0605A9E8 and X027 0x0607B92E/0x0607B946
  (temporary promotion);
* X018 0x060887DC (debug);
* scenes: X1BTLAHL 0x2308 auto-promotes with `class + 32` (X033 0x0607800C), and X1LECHA has
  promotion logic (§3.12).

How promotion is applied:
1. The church scene files (X1*_C, 16 files) call X024's exports. `church_promote` returns the
   new class.
2. The scene then calls X033 export 1 `0x0607800C → 0x060785CC` (set class).
3. 0x060785CC finds the (char, new class) row, writes +0x78, sets level 0 and copies the row's
   class-dependent bytes into the record. It then calls 0x060789BC (level-up) for the
   level-1 gains.
4. X024 0x0028D748 shows the gains from X033 export 5 `0x0607803C → 0x06078F20`, which works
   them out from the target row's "promote" curve bytes.

### 3.5 Class names

Source: X5 bank message `0x19F + id`. It is laid out the same in every scenario's shared bank
(S1 starts at 0x19C, §4).
* The text is fetched by X003 0x060392F0 (message open: block pointer `id>>8`, then it skips
  `id&0xFF` length-prefixed Huffman strings). There is **no bounds check**.
* The print functions are X003 exports 0x060368D8 (draw message at x,y) and 0x0603695C
  (message width). Text code 0x13 prints `0x19F + param[3]`.
* Translation limit: 14 characters, proportional font. "Pegasus Knight" is the longest S3 name.

| Module | Literal at | Function / screen |
|---|---|---|
| X003 | 0x06039AC8 (code 0x06039A8E) | text control code 0x13: class name from text parameter 3 |
| X007 | 0x0605B34E | 0x0605B2AC battle equip window (class + level) |
| X008 | 0x06058CE4 | 0x06058BB0 field member list |
| X008 | 0x0605A786 | 0x0605A6E4 field equip window |
| X011 | 0x0606A35A, 0x0606A5D4 | battle unit info window (name + width) |
| X015 | 0x0609F2D8 | battle unit window |
| X017 | 0x06088FEC, 0x060895D2, 0x0608B61E, 0x0608D39C | status screens (0x06088CB4 list, 0x060894E8 header, 0x0608B570, 0x0608D324) |
| X018 | 0x0608850A, 0x0608866E | debug character lists |
| X023 | 0x0607B7FA | 0x0607B7C0 shop member window (+ next class; panel mode 6, never drawn) |
| X024 | 0x0028CBC2, 0x0028D812 | church member window, promotion result |
| X025 | 0x06078814 | HQ advisor list |
| X026 | 0x060798C8, 0x0607B82E | Reserves panel (x026_panel hook area), window |
| X027 | 0x06079EC6 | blacksmith member window |
| X032 | 0x0608B9D0, 0x0608BA30, 0x0608BA94 | save-slot detail (the slot summary stores `class<<8 \| char` halfwords, built at X032 0x06088544) |
| X035 | 0x060885F2 | member list (GUILD/LEMON/MAYA module) |
| dead | X023 0x0607CB46, X026 0x0607C9B8, X027 0x0607B212 | unreferenced functions |

Text parameter 3 is set from a unit's class at:
* X022 0x06070902 and 0x060709B0/0x060709D2 (`jsr 0x06036914` with r5 = 3);
* scenes X1LECHA 0x4B0E and X1LEMO3J 0x366.

(Build 81: these keep the game's +0x78; SF3X's text-parameter setter shows every class parameter by
the character of the same message, CLASSES.md "Class names in messages". The church scenes pass the
decision's class and the record's +0x78 the same way.)

PD adds X017 0x0608D3FE and X044 0x06078B3A (Character Viewer).

### 3.6 Hard-coded class-id lists

* **Healer list, X013 0x060825CC.** 12 `cmp/eq #imm,r0`: 3, 6, 0x23, 0x26, 0x34, 0x36, 0x3E,
  0x58, 0x5F, 0x67, 0x4B, 0x50. Callers:
  * 0x06081F0C (heal EXP: factor 20 instead of 5);
  * 0x06084A38 (heal EXP clamped to 10..20 for healers, else at least 1);
  * 0x060823C4 (healer EXP, no literal reference found).
  * PD: identical list at 0x060825EC.
* **No-weapon exemption, X007 0x06057C0A** (in the battle command handler 0x06057418):
  `cmp/eq #6 / #38` (Monk, Master Monk). PD: 0x06057B9E. S1/S2 have the same check.

### 3.7 X033/X031 rows and record setup

| Module | Address | Role |
|---|---|---|
| X033 | 0x06078594 | row search (literal 0x060785C8 → 0x06079030). **SF3X replaces it with a jump stub to `sf3x_stats_find`.** |
| X031 | 0x0604CD58 | the same (literal 0x0604CD8C → 0x0604D7F4). Also stubbed by SF3X. |
| X033 | 0x060785CC (export 0x0607800C) / X031 0x0604CD90 | set class: writes +0x78 (0x060785F0 / 0x0604CDB4) and copies the row into the record |
| X033 | 0x060789BC / X031 0x0604D180 | level-up (range checks, §3.3) |
| X033 | 0x06078E0C / X031 0x0604D5D0 | weapon-level step: searches the row for the current class, specials at row +0x4E.. |
| X033 | 0x06078F20 (export 0x0607803C) / X031 0x0604D6E4 | promotion gains for (char, class) |
| X033 | 0x0607807C | new game: InitialInfo → set class / level |

Callers of the X033 exports:
* set class: X018 0x06088854 (debug), X046 0x06040226 (test driver) and 41 scene files
  (joins, churches, auto-promote);
* promotion gains: X024 0x0028D778 (the X023/X026/X027 "callers" are dead code).

### 3.8 Monster-id checks that read +0x78 (collision risk for new ids)

| Address | Ids (monster) | Side | Effect |
|---|---|---|---|
| X013 0x0608030C (x013_snapshot) 0x06080432 | 0x56 Abdark, 0x6A Colossus, 0xA4 Kraken Head (+ flag 0x135) for the current unit *0x06087E98 | **any** | Boss rule. **Already collides with class 0x56 Commando (David) and 0x6A Hermit (Unoma).** |
| X013 0x0608030C loop 0x060805D4 | 0x91 Bulzome 1, 0xA6 Bulzome 2, 0xA2 Ice Crystal, 0xB9 Castle Gate, 0xBB Staff of Bulzome, 0xA4 (flag 0) | **any (loops ids 0–59 and 0x80–0xBB)** | sets record +0x9A \|= 0xF0 |
| X013 0x06083AAC (0x06083B9A) | 0x56, 0x6A, 0xA4 | any | sets 0x60 |
| X013 0x060834A4 (0x060834E4), 0x060845AC (0x060845D0) | 0x76 Melinda | any | defeat message choice |
| X013 0x0608418C, 0x0608443C, 0x060845AC | 0x46 Kyon-Shi on battle 0x2C | any | battle-44 rule (0x46 is the unused class "1-230") |
| X013 0x0608009C (0x060800EA, 0x060801B2) | 0xB5 Cannon (battle 0x67), 0x6C Fiale | any | |
| X007 0x060572EC | 0xB5, 0xA3, 0x9E, 0xBB, … | enemy (`id > 127`) | safe |
| X007 0x06059A64 | 0x77 Heretic Golem | enemy (`id & 0x80`) | safe |
| X007 0x06054CE0 / 0x06054E44 → X005 0x060413FC | monster → figure remap (pairs at 0x06041824) | enemy | safe |
| X008 0x0605AEF8, X017 0x0608D640 (face_select) | monster → NPC face group (0x0605C374, 999-separated) | enemy (`id > 59`) | safe |
| X014 0x06098AC8, X044 0x0607CB18 | monster model | enemy | safe |
| X019 0x060A02B6, 0x060A0B8E | 0xB7, 0xBC | enemy (0x80+i) | safe |
| X045 0x060A016C, 0x060A0262 | 0x90, 0x70, 0x80, 0xA7, 0x9C | enemy (`id & 0x80`) | safe |
| X003 text code 0x12 | monster name `0x648 + id` | enemy (`id ≥ 60`) | safe |
| scenes | X1BTL301–3xx `== 0x5F` on unit 0x80; X1BTL309–313 `== 0x76` (literal unit ids); X1BTL308/321 | mostly enemy | check per scene |

**Ids to keep out of new-class allocation, or guard those checks with `id ≥ 0x80`:**
0x6C, 0x76, 0x91, 0xA2, 0xA4, 0xA6, 0xB5, 0xB9, 0xBB. 0x46 is already in range and unused, so
keep it unused.

### 3.9 Save data and copies of the class byte

* **Save:** whole records, so the class byte is included (save +0x35D8 party, +0x0C98 enemy
  block; SF3X extension records in the cart block). It is 8-bit, so no format change is needed.
* **X032 slot summary:** at 0x06088544 it stores leader class at +0x46 and members as
  `(class<<8)|char` (0x06088862). Also 8-bit, fine.
* **X013 snapshot (24-byte entries):** does **not** copy the class. No other class copy was
  found; battle units are the records themselves.
* **Temporary writes:** X007, X008 and X027 do ±0x20 around the equip checks (§3.3).
* **Other writes:** X044 0x0607DA5C (viewer loop), X046 (test driver), X012 0x060753E2 (enemy
  monster id).

### 3.10 Graphics

Graphics are never looked up by class. Everything is per character × tier:
* 0x0605C650 / 0x06075EE0 (28-byte rows);
* 0x0605D714;
* portrait `char + tier*60`;
* X014/X044 model `char*16 + tier*4 + slot`;
* X025 0x06079894;
* X026 FACE32 per tier.

Enemies use the monster id (figure table 0x0605CCE0 via X005 0x060413FC, NPC-face lists,
monster models).

### 3.11 Tables whose size depends on the class count

* **Only the name messages:** 107 entries at 0x19F–0x209. Any id ≥ 0x6B prints a battle-map
  or place name (0x20A+).
* The code has no 107/0x6B loop bound or table. A search for `#106`/`#107` found only
  coordinates and counts.
* The second-promotion tables are per character (60 rows), not per class.
* The X033/X031 rows are a variable-length list.

### 3.12 Scene files (X1*.BIN, S3 disc)

233 class/monster reads near GETCHAR (`scenescan3.py`):
* **162 + 38 enemy-only:** local monster routines plus `== const`.
* **21 range checks in 18 files:**
  * 16 church scenes compute raise cost `(level + 10 if class > 0x1F) × 20`, capped at 9999
    (e.g. X1ASPI_C 0x3A0);
  * X1JASN00 0xD14–0xD7C: per-character promoted variants;
  * X1LECHA 0x43D8/0x490A/0x4918: promotion eligibility, `> 71`, flag 0x15F;
  * X1BTLAHL 0x22E4: auto-promote `+32` via X033 set class.
* **Text parameter 3 = class:** X1LECHA 0x4B0E, X1LEMO3J 0x366.
* **Other references:** 41 scene files call X033 set class; 16 church scenes call X024; 22 call
  the tier function.

### 3.13 SF3X code that hard-codes the class rules

* `sf3x.c` `class_tier()` (0x20/0x48) is used by `sf3x_stats_find` (the tier-row fallback for
  extension characters).
* `cart.c` `class_for_tier()` uses the same ranges.
* `church.c` `x024_promote` (`cls >= 0x48`, `cls + 0x20`, table 0x0028E1F4).
* `battle.c:213` treats `r[0x78] == 0 && …` as an empty record (class 0 Swordsman).
* `events.c:34` "defeated" rule matches +0x78.
* `sf3x_face_select` matches +0x78 against monster lists.

## 4. Other scenarios

* **PD:** the same engine for classes.
  * Same tier function (PD X002 0x0602B050, 71/31), same 0x19F names, same healer list (X013
    0x060825EC), same monk check (X007 0x06057B9E), same promotion-table copies.
  * 92 class-read sites instead of 97: PD's X026/X044 are different modules (Battle-mode select,
    Character Viewer). It adds class-name sites X017 0x0608D3FE and X044 0x06078B3A.
* **S1 / S2:** the same structure (class reads in X002/X007/X008/X013/X017/X023/X024/X026/X031/
  X033/X035), but a **different tier layout**.
  * Tier function (S1 X002 export 33 → 0x06029730, S2 → 0x0602AF8C): `> 63 → 2, > 31 → 1`,
    so **P2 starts at 0x40**.
  * Names (S2 0x19F, S1 0x19C):
    * U and P1 ids match S3 where defined;
    * S1 0x0A–0x1F and 0x2D–0x3F and S2 0x14–0x1F and 0x35–0x3F are "Reserve";
    * **P2 ids 0x40–0x45 are S1/S2-only classes:** Light Apostle, Paladin, Berserker, Paladin,
      Sorcerer, Summoner. 0x46/0x47 are test entries.
    * These collide with S3 P1 ids 0x40–0x45 (Ogre Rider, Master, Rider, …), so S1/S2 P2 classes
      need new ids when ported.
  * Healer lists are inline in S1/S2 X013 (3, 6, 0x0A, 0x23, 0x26, 0x2A and a 4-entry variant).
  * There is no second-promotion table in S1/S2.
* **SF3Tools:** `CharacterClasses.xml` lists 0x00–0x6A for all scenarios. That is correct for
  S3/PD, but S1/S2 differ from 0x40 up.

## 5. Bugs and quirks found on the way

* **Kill EXP (X013 0x06082268)** uses the S1/S2 boundary 0x40 and only +20 for P2. Keep it for
  vanilla balance or fix it to use the tier. **Fixed in SF3X build 42** (> 0x47, +30 in all, as
  damage EXP).
* **David (Commando 0x56) and Unoma (Hermit 0x6A)** match the Abdark/Colossus boss checks in
  X013 0x0608030C/0x06083AAC when they are the current unit. **Fixed in SF3X build 42:** both
  compares test the unit id first (enemies only). Remapping the class ids instead was rejected: a
  class id is used by stats rows, promotions, names, equip lists and saves, while these two checks
  are meant for monsters, whose +0x78 holds the monster id.
* **The X026 window 0x0607B7F4** shows "class+0x20" for any character of level ≥ 10, even
  promoted ones.
* **The X027 forge test** is `class > 0x48`, not ≥ 0x48.
* **Fist Master (0x4E)** is not in the no-weapon list, while Monk and Master Monk are.

## 6. What doubling the class list needs, and a plan for SF3X

### 6.1 Requirements

1. **Ids:** keep 0x00–0x6A as they are (saves, rows, scenes and SF3Tools data stay valid).
   * Give new classes 0x6B–0xFE, skipping the reserved monster ids in §3.8.
   * That leaves about 139 usable ids, enough for ~107 new ones including the S1/S2 P2 classes.
2. **Tier must come from a table**, not from ranges. Any id > 0x47 is P2 in every unpatched
   check, so new U and P1 classes break without changes.
3. **First promotion** must come from data (per class default + per character override)
   instead of `+0x20`.
4. **Second promotion:** one table keyed (character, class) instead of the 4 copies.
5. **Names:** a source for ids ≥ 0x6B. That means relocating the 27 + 1 name sites and the
   text-code 0x13 base.
6. **Flags:** healer and no-weapon fighter from the table instead of id lists.
7. **Rows:** X033/X031 rows for every (character, new class) a character can take. Rows are
   per character, so classes stay "per character" in their stats. A shared class needs one
   row per character, as in vanilla.
8. **Graphics:** nothing is needed unless a character gets two classes in the same tier and
   should look different. That needs a (character, class) → look override in the existing
   character × tier lookups. SF3X's per-tier look machinery is the natural place.
9. **Monster-id collisions:** reserve the ids, or add `id ≥ 0x80` guards to the X013 checks.

### 6.2 Data (SF3X data file → cart)

* `CLASS_INFO[256]`, about 8–16 bytes each:
  * tier (0/1/2);
  * **tier representative** (0x00, 0x20 or 0x48; used by the patched inline checks, §6.3);
  * flags (healer, no-weapon, promotable, valid);
  * default first-promotion target (0xFF = none);
  * name index;
  * optional look override.
* `PROMOTE[]`: rows (character, from class, to class, minimum level, flag id), ended by 0xFF.
  It replaces both `+0x20` and the 0x0028E1F4 copies, and allows branches if wanted.
* `CLASS_NAMES`: either new X5 messages (option N1) or cart strings (option N2).
* `ROWS_EXT`: extra 0x7B-byte X033 rows. `sf3x_stats_find(ch, cls, tab)` is already the single
  entry point for X033 and X031, so it can search `ROWS_EXT` first, then `tab`. Alternatively
  the build writes one merged row table into the cart and the stub's table argument points
  there; the X033 cart copy has a relocation list already.
* Tooling: generate it from the project's CSV/JSON (`tools/classes/dump_classes.py` already
  dumps classes, rows and promotions) and extend `CharacterClasses.xml` for SF3Tools.

### 6.3 Code changes (S3 addresses)

1. **Tier function:** rewrite X002 0x0602B044 in place (0x2C bytes is enough for
   `GETCHAR → +0x78 → mov.b @(r0, CLASS_TIER)`). Without the cart, keep the old ranges.
   This fixes all §3.2 callers.
2. **Inline range checks (§3.3 live rows, about 20 sites).** Three ways to do it:
   * **(a) Tier representative.** At each site, replace the loaded class by `TIERREP[class]`
     (0x00/0x20/0x48). The existing `>0x1F/>0x47` compares then work unchanged.
     * Each site needs an extra table-indexed load. That means a hook stub per site (the jump
       stubs SF3X already uses), or a C replacement of the small functions:
       0x0602A7F8, 0x06080A8C, 0x06082268, 0x06086818, the X007/X008/X027 equip-preview
       blocks and the X023/X026/X027 windows.
     * The large functions (0x06081FA8, 0x0602BC84, the X033/X031 level-up) need in-place stubs.
       The X033 one is easy because SF3X runs X033 from the cart copy and can patch that copy.
     * The dead functions in X023/X024/X026/X027 give free space for stubs in those modules.
   * **(b) Shadow byte.** Keep `TIERREP[class]` in a spare record byte and change only each
     site's `add #120` to `add #k` (1 byte per site, no new code).
     * It must be updated wherever the class changes: X033 0x060785CC, X031 0x0604CD90, the
       ±0x20 sites (replaced anyway), save unpack (SF3X `sf3x_hook_unpack`) and SF3X
       `create_char_cls`.
     * It needs a byte proven unused. +0x7B had no access in my heuristic scan, but that is
       **not verified**, because indexed and loop accesses are invisible to it.
   * **(c) Re-band the ids.** Make U 0x00–0x3F, P1 0x40–0x7F and P2 0x80–0xFE by patching
     every `#31`→`#63` and `#71`→`#127`, and `+32`→`+64`.
     * Small patches, but every existing id, row, InitialInfo entry, promotion table, healer
       list, monk check, scene constant and save would have to be renumbered.
     * It also lands party ids on every monster id. **Not recommended.**

   Recommendation: (a). Use C replacements where the function is small and hooks elsewhere.
   Also patch the scene-file range checks in scenes the project keeps, and make new or ported
   scenes call the tier function.
3. **First promotion:**
   * replace `cls + 0x20` with `promote_target(char, cls)` in SF3X `x024_promote` (church), the
     X023 0x0607B7C0, X026 0x0607B7F4 and X027 0x06079E8C windows, X007 0x0605B594, X008
     0x0605A9CC, X027 0x0607B92A and X018 0x060887D0 (debug).
   * The temporary-promotion sites change the class, call 0x0602BC84, then restore it. Keep that
     pattern but use the target class.
   * Scene X1BTLAHL needs the same change.
4. **Second promotion:** only two live readers of the table exist:
   * X024 church_promote (literal 0x0028D6D4; already replaced by `church.c`);
   * X018 debug promote (literal 0x060888EC).

   The other copies are read only by dead functions: X023 literal 0x0607CA68, X024 0x0028D734,
   X027 0x0607B134. The X027 forge 0x0607BC98 loads 0x0607D834 (literal 0x0607C190), which is
   X027's own data, not the promotion table. Point the two live literals, or `church.c`, at one
   cart table.
5. **Names:**
   * **N1, data only.** If the project rebuilds the X5 banks (planned for S1/S2 text), append
     256 class-name messages in the shared range and change the 27 live `0x19F` literals plus
     X003 0x06039AC8 to the new base. This needs no runtime code. The cost is the X5 rebuild
     and the bank space: shared banks are 1792–2560 strings, and the block table grows by 1
     per 256.
   * **N2, runtime.** Change the literals to a virtual base (e.g. 0x4000) and hook X003 message
     open 0x060392F0 (or the draw/width exports 0x060368D8/0x0603695C) to supply cart strings
     for 0x4000+id.
     * The decoder is Huffman per file, so raw strings need a hook in the character fetch
       0x060398B4 (or a raw-string print path like the one used for record names).
     * More code, but no X5 rebuild.
   * Either way, check the 14-character width in each window.
6. **Healer list:** rewrite X013 0x060825CC in place (0x3C bytes) as a `CLASS_INFO` flag
   lookup. Patch the no-weapon test at X007 0x06057C0E–0x06057C18 (`cmp/eq #6/#38`) with a hook
   to a flag lookup (or add Fist Master if that was the intent).
7. **Kill EXP and the forge off-by-one:** decide whether to fix them while patching.
8. **Monster checks (§3.8):** reserve the listed ids. Optionally add `id ≥ 0x80` guards in X013
   0x0608030C (both checks), 0x06083AAC, 0x060834A4, 0x060845AC, 0x0608418C, 0x0608443C and
   0x0608009C; this also fixes the David/Unoma overlap.
9. **SF3X:** replace `class_tier()` / `class_for_tier()` / `church.c` constants with
   `CLASS_INFO`. `sf3x_face_select`, the events "defeated" rule and `battle.c` need no change.
10. **S1/S2 port:** S1/S2 ids are the same as S3 below 0x40; P2 0x40–0x45 get new ids. Scene
    files carry their own class constants and range checks (P2 boundary 0x40).

### 6.4 Keeping tier derivation correct for new ids

* With option (a), tier is defined in exactly one place (`CLASS_INFO`). The tier function and
  every patched inline site read it.
* A missed site fails safe-ish: new U/P1 ids look like P2 (worse EXP and equipment rules, no
  crash).
* A debug check can list, for every class, tier-function result vs `CLASS_INFO`. A headless
  test can promote a U→P1→P2 chain of new classes and compare level caps, EXP and church
  results.
* Without the cart, the game keeps vanilla ranges, and new ids never appear because only cart
  data creates them.

### 6.5 Rows for new classes

* Rows are per (character, class). Supply them in the data file (`ROWS_EXT`), generated from a
  per-character class plan. For example a new "Gunner P2" for Frank needs a row (Frank, newid)
  with curves, spells, specials, resistances, movement type and equip types, like a vanilla row.
* For SF3X extension characters, `sf3x_stats_find` already falls back to the base character's
  row for the same tier. Keep that fallback so a new class without a dedicated row still works.
* InitialInfo (start class) stays per character. SF3X `characters_ext.json` already has a
  start-class field.

### 6.6 Risks and unknowns

* **Scene files are compiled code.** 18 files hold range checks and 41 set classes. Ported or
  new scenes must use the engine helpers. Church raise cost uses only +10 for any promoted tier.
* **Other data-driven reads.** Generic field getters in X012 and X026 take an offset at run
  time. No S3 module passes -8 (the class) to them, but scene scripts were not traced through
  those exports.
* **Dead-code assumptions** rest on the absence of literal or bsr references in the same
  module. A computed call can't be ruled out.
* **The shadow-byte option** needs proof that a record byte is unused.
* **Names option N1** depends on the X5 encoder and bank-size limits. N2 depends on hooking the
  X003 text fetch safely, which is used everywhere.
* **Graphics per class** (if wanted) needs new (character, class) look rows and art.
* **The kill-EXP 0x40 boundary** shows that S3 code still holds S1/S2-era constants. Watch for
  similar leftovers when porting S1/S2 code.

### 6.7 Suggested order

1. Data model and tool:
   * extend `dump_classes.py` into a CSV/JSON → data-file builder (`CLASS_INFO`, `PROMOTE`,
     `ROWS_EXT`, names);
   * extend SF3Tools XML;
   * reserve the ids from §3.8.
2. Tier function in place, plus the healer function in place. These are trivial and cover 22
   callers.
3. Rewrite the small range-check functions in C, then add hook stubs for 0x06081FA8, 0x0602BC84
   and X033/X031 level-up. Update SF3X C helpers.
4. First and second promotion through `promote_target()` (church hook, windows,
   equip-preview sites, debug).
5. Names (N1 if the X5 rebuild is happening, otherwise N2).
6. Monster-id guards in X013.
7. Headless tests (church chain on new classes, EXP and level caps, equip previews, save/load
   round trip).
8. Optional: per-class looks.

## Appendix: files

* `scripts\scan2.py` → `scan2_S3.tsv` / `scan2_PD.tsv`: byte accesses to +0x78 with GETCHAR
  provenance.
* `scripts\summarize.py` → `site_summary.tsv`: constants, compares and calls after each read.
* `scripts\litsearch.py`, `immsearch.py`: literal/immediate search.
* `scripts\live.py`: function start + references (dead-code check).
* `scripts\scenescan*.py`: X1 scene files.
* `scripts\x5names.py`: X5 message dump (class names).
* `scripts\othersc.py`: S1/S2 X002.
* `decomp\S3\<module>`: Ghidra decompiles (X004–X046, read-only export from Work\ghidra).
