# EXP, level-up and promotion in the SF3 engines (static analysis, 12 Oct 2026)

All addresses S3 (GS-9203) unless marked S1/S2. "Record" = the 0xB0 unit record returned by X002
export 8 `0x0602A084` (→ 0x0602A3F8). SF3Tools (Rika) has no model of the RAM record; offsets below
come from the code.

## 0. Record fields used here

| Offset | Field | Evidence |
|---|---|---|
| +0x10 (u16) | max HP (cap 999) | X002 export 53 0x0602C4F4 |
| +0x12 (u8) | max MP (cap 250) | X002 export 54 0x0602C53C |
| +0x13 (u8) | **level** | X033 0x060789E2, X013 0x06086840, X024 0x0028D658 |
| +0x14/+0x15/+0x16 | AT / DF / AGI (cap 250; level-up gains go here) | X002 exports 55–57; X033 0x06078A9E.. |
| +0x17/+0x18 | two more base stats (exports 58/59; set_class fills them only if 0) | names uncertain (MOV/LUCK?) |
| +0x24..+0x29 | 3 spell slots {id, level} | X033 0x06078C40.. |
| +0x78 (u8) | game class | known |
| +0x7A (u16) | per-unit counter bumped by kills (X013 0x06080806) | meaning uncertain |
| +0x82 / +0x84 | current HP / MP | |
| **+0x95 (u8)** | **EXP (0..99; ≥100 = level-up pending)** | X033 0x06078D2C, X031 0x0604D4F0, X014 0x0608D38A |
| +0x97 (u8) | side (0 = player side) | X013 0x06081438 |

## 1. Who earns EXP in battle

### S3 engine
* Every EXP calculator in X013 starts with `0x06081474(actor)`:
  `return getChar(id) != NULL && id <= 59` (0x06081482 `mov #59`, 0x06081484 `cmp/gt`).
  Callers: damage EXP 0x06081FA8 (0x06082004), heal EXP 0x06081F0C (0x06081F22), 0x0608212C,
  0x060821C8, kill/counter path 0x06083836, and the final emitter 0x060807F4.
* **Only the id range decides.** Nothing checks the side byte +0x97, the force nibble, or player
  vs AI control. (X013 has a side function 0x06081438, but the EXP path does not use it.) So in S3
  any unit 0–59 earns EXP, also an AI ally or even an enemy-side character; monsters (0x80+) never do.
* Flow: the X013 calculators add into the word 0x06087E80. 0x060807C6 scales it by the EXP support
  bonus (0x060863E4(actor, 4)), then emits script command `33, 9, EXP, gold` (0x06081560 at
  0x06080856) into the combat script (pointer 0x06087E74). On a counter, 0x06087EA1 routes it to
  the defender.
* X014 plays the script. The table at 0x0609A254 maps opcode 9 to **0x0608D2A0**:
  * it loads X031 (file 0x1DD) to 0x0604C800 and adds gold;
  * if EXP > 0 it shows 0x91C "Gains N experience points", then **record+0x95 += EXP**
    (0x0608D38A). The record is the scene actor `*(0x06099E3C)+0x44`, or `*(0x06099E40)` when the
    actor id > 60 and byte 0x0609D166 is set (counter case);
  * it calls 0x0608D4F4(id).
* **0x0608D4F4** calls X031 export 0 (0x0604C800 → **0x0604D4F0**): if EXP > 99 it runs the level-up
  0x0604D180; then EXP = (EXP−100)·7/10, or 99 if the level is capped. **The level-up is applied
  first.** Then 0x0608D520 tests `force_nibble_get(id*4)` (X002 0x0602A0FC). **If the nibble is 0,
  it skips the whole level-up screen** (0x91F level, 0x924–0x928 stat gains, spell lines).
* **AI-controlled allies** go through exactly the same path. They earn EXP and the "Gains N EXP"
  line shows. They level up, and the level-up screen shows only if they belong to a force
  (nibble ≠ 0). Characters without a force level up silently.
* SF3X already widens the gate (build_sf3x.py BATTLE_WIDEN: 0x06081482, 0x06082062, X014
  0x0608D2E4/0x0608D36E/0x0608D3C6). It does not widen X013 0x06086826 (`mov #60` in 0x06086818).

### S1 / S2 engines (differ from S3)
* S2 X013 0x060814D0 (damage-EXP call 0x060821E0) and S1 X013 0x06081334 are the side function:
  it returns 0 only if `id <= 127 && record+0x97 == 0`, and EXP is given only for 0. So in S1/S2
  **EXP needs a character on the player side**; control does not matter. That is how S1
  characters (ids < 60, side 0, AI-controlled) earn EXP in S2's battles.
* S2 X014 0x0608D1E0 has the same rule as S3: level-up first (0x0608D1F2), screen only if the
  force nibble ≠ 0 (0x0608D20C). Which nibble the S1 characters have in S2's final battle:
  **not checked (uncertain).**

### Correction to the brief
X013 **0x06086818 is not the battle level-up.** It handles action effect 21. It refuses if the
target id > 60, the target is unpromoted at level 20, or the target is level 99; otherwise it
queues script opcode 3. X014's opcode 3 handler (0x0608D868) sets record+0x95 = 100 and calls
0x0608D4F4: a forced level-up with its screen. Which item or spell uses effect 21: uncertain.

## 2. EXP / level / class functions and how to reach them

| Function | Address | Notes |
|---|---|---|
| Level-up (stat growth, spells) | X033 **0x060789BC** (field), X031 0x0604D180 (battle copy) | Refuses if class ≤ 0x1F and level ≥ 20, or level ≥ 99. Level +1, row from 0x06078594; level 1 with maxHP 0 = initial stats, level 1 with maxHP ≠ 0 = promotion bonus (row +0x02/0x0A/0x12/0x1A/0x22), otherwise growth curve 0x06078874 (unpromoted) / 0x0607871C. Learns spells from row +0x2A. Calls X002 export 32 0x0602A1B0 (stat recompute). Returns the gains buffer 0x0607DC68 or 0. |
| EXP → level (silent) | **X033 export 3 0x06078024** → 0x06078D2C; X031 export 0 0x0604C800 → 0x0604D4F0 | Same carry rule (·7/10, cap 99). |
| Level to N (silent) | **X033 export 2 0x06078018** → 0x06078D90(char, level); X031 0x0604D554 | Loops the level-up, then recompute. |
| Set class / promote | **X033 export 1 0x0607800C** → 0x060785CC(char, class); X031 0x0604CD90 (internal) | See §3. |
| Promotion gains preview | X033 export 5 0x0607803C → 0x06078F20 | Church display only. |
| Church decision | X024 export 7 0x0028C054 → 0x0028D628(char, &cls) | 0 OK; −1 top tier; −2 level too low (<10 / <20); −3 flag 0x15F clear. First promotion = class+0x20. Second promotion = table 0x0028E1F4 {char, from, to, pad}, 0xFF-terminated. **No state change.** |
| Field EXP check + level-up screen | **X008 export 19 0x060545E4** → 0x06057674 | Calls X033 export 3 and prints 0x8CE etc. X008 0x0605748C = forced level-up (EXP = 100) in the field. |
| Battle EXP add + screen | X014 0x0608D2A0 / 0x0608D4F4 | Only while a combat cut-in runs. |

* **There is no "add EXP" export.** Every caller writes +0x95 itself.
* Scene access: scenes load X033 (file **0x1DF**) to **0x06078000** with 0x060124BC or 0x060124F4,
  then call its exports directly. 41 scene files do this: every join (`*_J`: set_class →
  exp_check → level_to) and every church (`*_C`). In battle, X033 overlaps X012
  (0x06070000–0x0607BAD8), so it fits only inside a cutscene (X022 is loaded after 0x0602A330).
  S2 X1BTL219 works that way.
* **S3 scenes writing +0x95:** only **X1BTLAHL** (Aspia Meeting Room). It has no EXP reward from
  refugees. (A scan of all S3 X1 files for record writes to +0x95/+0x13/+0x78/+0x72; the +0x13
  and +0x78 writes in BTL329–339 are enemy level and morph changes.)
* **Refugee and villager rewards are S1/S2 scenes** ("Railway Switching Point" and "Elbesem Plains"
  are S2 locations 0x1F0 and 0x1FB):
  * **S2 X1BTL56** 0x0605ECE2 (the field scene after Elbesem Plains, X1BTL216):
    * lost = byte 0x8B0 ≠ 0 plus flags 0x88A–0x88D, which X1BTL216 sets when villagers die;
    * if lost ≤ 4, 0x0605F8B8(5 − lost) loads X033 (S2 file 0x17A), shows 0x904 "The {army}
      gains N XP" with N = 10·(5 − lost), then 0x0605F864(id, N) for ids 20..33;
    * 0x0605F864: if `nibble&7 ≠ 0` and HP > 0, then +0x95 += N, then 0x060548E4 (field level-up
      screen).
  * **S2 X1BTL219** 0x06060E64 (bank X5BTL218, 0x945 "The {army} receives N XP"):
    * 0x06060DF0 adds N if the nibble == 2 and HP > 0;
    * the battle-side level-up screen is its own 0x060610A8, which calls X033 export 3.
  * **S1 X1TWN108** (after S1 B8, the switching-point battle):
    * 0x0605F3DC loads X033 and sets text parameter 5 to 100;
    * for ids 1–7 with `nibble&7 ≠ 0` and HP > 0: +0x95 += 100, then 0x060560F0 (S1 level-up
      screen);
    * it reads the refugee-death flags 0x423–0x427 and picks message 0x862/0x864/0x866 ("Each
      member of the force received N EXP" is 0x862).
    * Whether the 100 depends on survivors: **uncertain**.
  * S2 X1BTL205 (the switching point, S2 side) has no EXP code.

## 3. Silent promotion

Yes, the game already does it: **S3 X1BTLAHL 0x0605F9E4** and **0x060602D2**.
* It loads X033.
* `while level <= 19: +0x95 = 100; X033 export 3`, then `set_class(31, 0x58)`.
* For char 7: L10 → `set_class(7, 0x20)` → L20 → `set_class(7, 0x48)`.
* There is no church menu and no screen.

What **set_class 0x060785CC** does:
* +0x78 = class; **+0x13 level = 0; +0x95 EXP = 0**;
* copies class-row data: +0x19..+0x23, +0x4E..+0x59 (specials), +0x50, weapon and accessory types
  +0x5A..+0x61; +0x17/+0x18 only if 0;
* runs the level-up 0→1, which for an existing character adds the promotion bonuses, learns
  spells up to that level and recomputes stats;
* sets HP = max HP and MP = max MP.

Tier rules (effective level +10/+30, equipment, EXP caps) all follow +0x78. Weapon-level entries
(+0x62..) are kept.

To do it:
1. Load X033 (0x1DF → 0x06078000) if it is not resident (a cutscene in battle).
2. Optionally level the character up (export 2 or 3; the unpromoted cap is 20).
3. Pick the class: class+0x20, or the X024 0x0028E1F4 table. X024 is resident only in church
   scenes, so copy the row.
4. Call export 1.
5. With SF3X, set-class already writes **+0x72** (CLASSES.md). Vanilla never reads +0x72. Writing
   +0x78 by hand skips everything above and +0x72. Don't.
6. Church flag 0x15F matters only for the church menu.
