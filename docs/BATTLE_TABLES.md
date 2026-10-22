# SF3 (S3 engine) battle placement tables, sides, table 4 / index 5, loss conditions

Static analysis of S3 GS-9203 modules (X007 0x06054500, X012 0x06070000, X013 0x06080000,
X002 0x0602A000, X011, X019) and battle scenes (load 0x0605E000) of S3, S2 and PD.
"Confirmed" = read in code. "Data" = consistent across all files but no reader found.
"Uncertain" is marked. (Static analysis, 12 Oct 2026; summary in `ENGINE_NOTES.md`.)

## 0. Scene header pieces used here

`P = *(u32*)0x0605E024` (header slot 3). P is a struct, not just Q:

| P+ | Meaning | Reader |
|---|---|---|
| +0x00 | Q: 5 table pointers, index 1..5 (Q[4] = the "index 5" alternate) | X012 0x06075F0C/F58/F88, X019 0x060A05B8/E8/0x060A0618 |
| +0x04 | 0 in every file | none found |
| +0x08 | 5 pointers (per table) to a byte array: one flag byte per spawn point | X012 0x06075D0C |
| +0x0C | u16[16] per side: "do-not-attack" mask (bit s = side s is not a target) | X012 0x06074038 |
| +0x10 | u16[16] per side: "support" mask (sides this side heals/buffs) | X012 0x06074058 |

Scene stubs (12-byte header slots, `D001402B 00090009 target`) used below: slot 4 0x0605E030
(init), 5 0x0605E03C (battle start, nonzero = end battle with that result), 6 0x0605E048 (before a
unit's turn, nonzero = end), 8 0x0605E060 (after every action, nonzero = end), 9 0x0605E06C
(victory), 10 0x0605E078 (defeat), 11 0x0605E084 (egress / result 62), 26 0x0605E138 (before
deployment; 0 = skip default deployment), 27 0x0605E144 (after deployment), 31 0x0605E174 (per frame
of X012 unit turn), slot 32 0x0605E180 = data (4 map-object tables, by active force), 41 0x0605E1EC
(unit-list override), 43 0x0605E204 (monster -> alternate slot index), 44 0x0605E210 (unit-id remap
for slot lookup).

## 1. Placement table and the 52-byte slot

### Alignment (confirmed)
Table = fixed 0x1022-byte block (tables are exactly 0x1022 apart in multi-table files):

| Off | Size | Content | Evidence |
|---|---|---|---|
| +0x000 | s16 | slot count n | every reader (`mov.w @T`) |
| +0x002 | s16 | region count (max 16) | 0x06076D90 loops `k < T+2`; 0x06076130 checks it |
| +0x004 | s16 | target-point count (max 32) | data (303: 10 points) |
| +0x006 | s16 | path count (max 32) | data (303: 3 paths) |
| +0x008 | s16 | spawn-point count (max 72) | 0x06075D0C loop bound |
| +0x00A | 52 x 0x34 | **slots** (slot i at T+0x0A+0x34*i) | 0x06075818 returns T+52i+10 as the slot pointer |
| +0xA9A | 16 x 18 | regions (S1's 72-slot table: +0xEAA, points +0xFCA, paths +0x104A; S1 X012 0x06075C78, 0x060738CA, 0x06073904): u8 type (3 = triangle, else quad as two triangles), u8, 4 x (s16 x, s16 y) | 0x06076130 (offsets 0xA9A..0xAAA) |
| +0xBBA | 32 x 4 | AI target points (s16 x, s16 y); AI target byte 50+k | 0x06073ACC (0xBBA/0xBBC) |
| +0xC3A | 32 x 22 | paths: s16 (1), s16 (-1), s16 npoints, 4 x (x,y); AI target byte 192+k | 0x06073BDC reads 0xC40+22k+4j |
| +0xEFA | 72 x 4 | spawn/reinforcement points (x,y) | 0x06075D0C (0xEFA/0xEFC) |
| +0x101A | 8 | unknown (zero) | – |

So "id = s16 at table+10+52i" is right: the table has a 10-byte header. SF3Tools agrees on the
header/slots/regions/points but places its "CustomMovement" 4 bytes later (0xC3E); code supports
0xC3A (S1 / BTL99 use a 72-slot "large" table instead).

### Slot fields (offsets from slot start)

| Off | Type | Meaning | Evidence |
|---|---|---|---|
| +0 | s16 | id: -1 force-member position, -2 placeholder (never compared), -3 override slot (char id at +12, or n-th monster), 0x5B guest character (char id at +12), 0x5F forced side 9, else monster record id | X012 0x06074CD0, 0x06074EC0, 0x06075C1C |
| +2,+4 | s16 | x, y (x = -1: slot unused) | -> unit+0x7C/+0x7E |
| +6 | s16 | held/drop item; if nonzero X002 0x0602A204 gives it, unit+0x4A = it | 0x060750E0 |
| +8 | s16 | -> unit+0x4C (SF3Tools: +8 drop disabled, +9 drop rate) | 0x06075108 |
| +10 | s16 | SF3Tools "joinID"; no reader found | uncertain |
| +12 | u8 | character id for 0x5B / -3 slots | 0x060758A0, 0x06075134 |
| +13 | u8 | low 7 bits: group. 0/1 = active at start; >=2 = reserve: unit+0x98 = table|0x80 (hidden, no turns, not counted for victory) until a script spawns it | 0x06075208 |
| +14 | u8 | unknown | – |
| +15 | u8 | low nibble = initial AI mode -> unit+0x74 (15 = default) | 0x06075236, 0x06075D78 |
| +16 | u8 | bits 5-7 facing (unit+0x80 = n*0x2000); bit 4 (0x10) = skipped by the default-target search 0x06075A3C/0x06075A7C (SF3Tools "IsBoss") | 0x06074E0A, 0x0607517A |
| +17 | u8 | **side** -> unit+0x97 (0 => unit+0x96 = 1, i.e. AI-controlled ally) | 0x060751BE |
| +18 | u8 | always 01; unknown | – |
| +19..+34 | 4 x 4 | AI triggers k: [cond (0xFF none; low 7 bits region index, bit 7 variant), flags (low nibble action, 0x10 = switch mode), param, next mode] | 0x06076740, 0x060768D0, 0x06073F0C/F30 |
| +35..+46 | 4 x 3 | AI orders for modes 0..3: [target, p1, p2] | 0x06073954 (+35+3m), 0x0607397C (+36+3m) |
| +47 | u8 | unknown | – |
| +48 | u16 | flags. 0x40 = inert (skips turn, not counted for victory); 0x100 = 0x5B guest keeps its position (skipped if dead); 0x1000 = no full heal on deploy (0x060754F8); 0x8 = no moves until the event flag in +50 is set (below); other AI bits tested in X012: 0x1,0x2,0x80,0x200,0x400,0x800,0x2000,0x4000 (meaning not decoded) | X007 0x0605A4A4/0x0605A55C, X012 0x06075160/0x060751EC; X012 export 34 |
| +50 | s16 | target unit for AI target byte 2 (S3 301: 0x1F = Gracia); with flag 0x8 in +48, the event flag that wakes the unit | 0x06073B44, export 44; S2 0x06075EDC |

AI target byte (0x06073A20 / 0x06073ACC): 0 and 1 = points at 0x0607BAE8/0x0607BAEC, 2 = unit in
slot+50, 3..49 = character id, 50..82 = target point (t-50) of the **active** table, 128..160 = monster
unit, 192..224 = path (t-192), 0xFF = none. Mode 15 (0x060739A4): an ally (side 0) goes for the first
live unflagged hostile monster; an enemy goes to point 0x0607BAEC.

The two points are set at the start of each AI unit's own turn (X012 0x06070688; S1 0x060705D4, S2
0x06070604; code, 22 Oct 2026): point 0 = the force leader's cell, point 1 = **the unit's focus**, the
opponent it picks then (0x060782DC; S1 0x06077AE0, read in S1 and checked in sh2emu on S1 battle 7). The
focus is the reachable opponent with the highest score, ties to the lower id:
- the unit's walking cost to the opponent's cell (a fill from the unit, about 60 per plain cell);
- if any opponent costs under 144: (576 - 4 x cost) / 32 for those (0 for the rest); otherwise 256 - cost / 64;
- plus 24 minus the opponent's class's place in the unit's preference list (record +0x51 picks one of the
  lists at S1 0x0607B7AC; a class missing from the list scores 24); +32 for an opponent whose +0x97 is 7.
An opponent standing on a cell the unit can't walk onto is never its focus. S1 and S2 read target bytes
1..49 differently: S1 treats all of them as point 1; S2 is as above.

### AI orders (code, 19 Oct 2026; X012 decompiled with Ghidra, tools/ghidra ExportDecomp)

A monster's AI is a small state machine on its slot:
- **Mode** (slot +15 low nibble, copied to unit +0x74 low nibble at deployment; X012 export 37 sets it): 0-3
  follow that mode's order, 15 attacks freely (0x060739A4 picks its target). A mode whose order target is 0xFF
  counts as 15.
- **Order** for mode m (+35+3m): [target, p1, p2].
  - target: the target byte above (a point of the table, a monster unit, a path, a character...).
  - p1 high nibble: the next mode when the order is done. p1 bits 2-3 (0x0C): when it is done: 0 never (the
    unit keeps to its target), 8 on arrival at the point or the end of the path (0x0607AB88), 4 when the
    guarded monster has fallen (0x06075FD4). p1 bit 1 (0x02): march (0x06079F74: it heads for the target cell
    itself and doesn't take the fighting route).
  - p2: how far from the target it may stand to fight (0x06079D34 / 0x06079E04, steps, not straight
    lines): 0 no limit, 1 within 2 cells (within 4 once its HP is below full), 2 within 4 cells; 3 any cell
    it could walk to from the target's cell in one move (its move x 64, its terrain costs, opponents
    blocking), 4 the same with twice its move (0x06079EB8). S3 slots don't use 3 and 4; S1's do (focus
    orders `01 F0 03`). For the unit's own cell (the zone check, S1 0x060796DC) a p2 of 0 counts as 2.
  - The limit is tested on one cell per target: the reachable attack cell that costs the unit least
    (0x060727D8, first found on ties). A target whose cheapest attack cell is outside is dropped, even if
    another attack cell is inside.
  - At the start of its turn a unit outside its zone (S1 0x060798A8) doesn't look for targets: it walks
    towards the order's target (S1 0x0607997C) and then attacks only what it can reach from the cell it
    stopped on (0x06076E50), or does nothing (action 99). Mode 15 is always inside. In sh2emu on S1
    battle 7 (state 56 with the party moved), a soldier with `01 F0 03` and the force leader 9 cells
    away walked past Masqurin when she lost the focus to him, and hit Obright, who stood on its route.
  - The order only accepts cells near its target: a target farther than one move away doesn't draw the unit
    across the map (Beetle: a march to a point 7 cells away left it standing). S3 marches to points within a
    move (301 slot 17: 1A then 2A).
- **Triggers** (+19+4k, k = 0-3): [region | 0x80, 0x10, param, mode]. While a live side-0 unit stands in the
  region (0x06076740, region_check), the trigger fires once (bit 7: again each time the region is entered
  anew) and switches the unit to `mode` (0x060768D0, when byte 1 has 0x10). Regions are the table's (+0xA9A),
  type 4 a quad of four corners. Action 1 (byte 1 low nibble) is followed from ai_decide (export 22)
  with the param as the mode.
- **Dormant units and region flags** (S1 and S2, code and Beetle, 22 Oct 2026): a unit with flag 0x8 in slot +48
  has a move budget of 0 (S2 move_range_from 0x06073474) until the event flag in slot +50 is set: it still
  attacks whatever it can reach from its own cell, but walks to nobody. The event flag
  in slot +50 is set. Those flags are usually the region flags, "a player's unit has stood in region r":
  0x200 + r while force 1 is active (S1), 0x210 + r for force 2 (S2), 0x250 / 0x260 + r for 3 / 4. X012 export
  39 (S1 0x060767B4, S2 0x06076DC8) sets that flag for every region r of the active table with a live side-0
  unit in it, and the battle manager runs it between turns, so a character that ends its move in the region
  wakes the unit before its next turn (S2 battle 24: Medion on 34,16 sets 0x212 and the Aspinia Soldier 0x85
  walks over and attacks; without the flag it stays put; S1 battle 10's Assassins 0x82/0x84 and Dark Mage 0x83
  wait for 0x200, region 0). The flags stay set. X012's battle-flag accessor
  (S1 0x06076910, S2 0x06076F2C) has four groups: 0x200 + n, 0x210 + n (regions), 0x250 + n, 0x260 + n.
  Event flags: S1 at 0x0602F3F0, S2 at 0x06030670 (byte n >> 3, bit n & 7; S2 X002 test 0x0602A474 / set
  0x0602A4B4 behind stubs 0x0602A090 / 0x0602A09C; S1 stubs 0x06028890 / 0x0602889C).
- S3's usual pairs: F0 2 / F0 1 (keep to its own place, a point at its own cell) with a trigger "a hero in the
  lower half -> mode 1" (no order: attack): the harbour guards of 301; 80 F0 2 (keep by monster 0x80, its
  boss); 1A / 2A (march to a point, then orders 1 / 2); F2 (march to the point and stay).
- A battle's own hooks can drive units on top of this: header slot 19 (an AI hook per unit) in 301 switches
  0x80 and 0x83 to mode 1 once 0x81 or 0x82 has fallen and keeps 0x84 waiting (action 99) while flag 0x11F
  is clear.

Reserves (slot +13 group >= 2) start with unit +0x98 = table | 0x80 and +0x99 = 1 (Beetle, test_aibattle):
hidden, no turns, not counted for victory. A compiled battle brings one in with `[Name arrives]` (screenplay
sp_bring_in: +0x98 = the active group as X1BTL303 picks it, +0x99 = 1, +0xA5 = 1, then X007 export 16, the appear
effect), on its own slot's cell: S3's export 25 needs spawn points, which most battles lack. scene.json slots and
"add" entries: `"reserve": true` (group 2).

Compiled battles set it per slot: scene.json battle "slots" {"t:s": {"ai": ...}} (and "add" entries): a preset
(attack, hold = own place F0 1, guard = F0 2, wait N = hold and a region of N cells around it switching to
mode 1, guard 0x80 = that monster F4 2, go X,Y = march F A 2 to a point within its move, patrol X,Y [X,Y X,Y] =
two paths of the table there and back, orders 0 [path, 1A, 1] and 1 [reverse path, 0A, 1] as S3 303 chains its
paths, plus a trigger to mode 2 for a hero within 3 cells of the route; paths: 22 bytes {1, -1, count, 4 points}) or {"mode", "orders":
[[target, p1, p2]], "triggers": [{"region": "X0,Y0 X1,Y1" or an index, "mode", "repeat"}], "flags", "boss"};
points and regions are added to the table (tools/scenes/build_scenes.py apply_ai). Battle scripts switch a
unit's mode: `[Boss attacks]` (15), `[Boss takes orders 1]` (sf3.h unit_ai_mode: record +0x77, since X012
isn't loaded during a battle cutscene).

### Slot flags (+48) and the slot param (+50) (code, 19 Oct 2026)

X012 reads +48 through export 34 (unit_slot_flags, 0x06075ECC) and +50 through export 44 (0x06075EEC). Record
bytes below are the unit's (getter 0x0607AE64(unit, k) reads record + 0x80 + k).

| Bit | Where | What it does | S3 / PD use |
|---|---|---|---|
| 0x0001 | 0x060782DC (a strategy over the attack targets) | skips that strategy (returns at once) | 321, 328 (tokens) |
| 0x0002 | move_range_from 0x06073560 | the move budget is 0: the unit never leaves its cell, it acts from it. **Beetle**: scenes/test_aiflags, 0x81 stayed on 35,28 for five rounds | 321 (28 slots: 0xA2) |
| 0x0004 | target choice 0x06079988 | of the units it can attack this turn, the one in record +0xAF (whoever hit it last). **Beetle** (from a saved state, test_aiflags): +0xAF = character 1 beside it at 27,31 -> it hit character 1 instead of walking to character 0 | - |
| 0x0008 | move_range_from | no moves while the flag numbered +50 is clear. **Beetle**: test_aiflags, 0x82 stayed on 33,30 through rounds 1-3 and walked in once round 3 set flag 0xFBA | 302, 308, 311 (+50 = 0xC41) |
| 0x0010 | target choice 0x06079988 | of the units it can attack this turn, the unit +50 (a character id or monster unit); it doesn't go out of its way for it. **Beetle**: +50 = 1 with character 1 attackable -> character 1, not character 0 (whom it hits otherwise); with character 1 out of reach no change (the earlier tests) | 307 (+50 = 0x30), 319 (0x1F, Gracia) |
| 0x0040 | X007, scripts | inert: skips turns, not counted for victory | 35 slots |
| 0x0080 | leash 0x06079D34 | a p2 = 1 order keeps 2 cells even when hurt (else 4) | 304 |
| 0x0200 | strategy chain 0x06077DA8 | the flags word **equal** to 0x200 picks strategy order 3 (below) | 301 (with 0x400) |
| 0x0400 | target choice 0x06079988 | as 0x04, or if +0xAF is -1 the unit +50 (the chooser in sh2emu: 0x400 with +0xAF = 3 -> 3) | 301 (+50 = 0x1F) |
| 0x0400 | 0x06070688 | where the camera looks during the unit's turn | 301 |
| 0x0800 | ai_follow_order 0x060781CC | skips its call of 0x06074348 | 315 |
| 0x1000 | 0x060754F8 | no full heal on deploy | – |
| 0x2000 | planner 0x0607A284 | its planned path is cut to nothing while the flag numbered +50 is clear: only when the planner moves it (a free attacker's turn went through the weapon strategy and ignored it; 0x08 holds any move) | - |
| 0x4000 | planner 0x0607A284 | its path is cut at a random step (0x0607A570(3)) while flag 0x13B is clear: the planner only, as 0x2000 | - |

An order on a character instead (test_aiflags, 0x85: mode 0, [character 0x1F, F0, 3]; Beetle, 19 Oct 2026): 0x85
held in round 2 (where it had attacked before), then moved beside the cell Gracia's record gives (25,28 next to
25,27) and hit character 4, who stood there; Gracia's record never moved or lost HP all battle (301 may not field
her). So an order steers where a unit goes; which unit it hits stays the general choice.

**How a free attacker picks its target** (19 Oct 2026: a state saved before 0x85's turn in test_aiflags, replayed
with one change at a time, and the same turn run in sh2emu: X012 export 6 into X007's grids 0x060B9000 / 0x060BA000 /
0x060B6000, then ai_decide (export 22), frame wait stubbed): its personality-0 order runs its own action list
(+0x54 bytes all 0: the weapon strategy 0x06078D48; returning 0 from it, or from the list 0x06077EB4, left the monster
without an attack; the planner 0x0607AEC8 / 0x0607A284 made no difference). The weapon strategy lists the units it can
attack this turn with a score each (0x06077470: [0, 1] scores [5, 4] with character 1 at 27,31; [0] alone when
character 1 stood out of reach), and the chooser 0x06079988 takes the slot's preference (0x04, 0x400, 0x10) when that
unit is in the list, else the best score. Hero cells for these tests were moved in the records (+0x7C/+0x7E): the AI
reads them (character 0 moved away -> it went for character 3).

**Testing a turn** (the method, 19 Oct 2026; `emu/ai_state.py` saves and replays, `emu/ai_turn.py` runs a turn in sh2emu): play the battle AI against AI to just before a unit's turn and save the
state; replay it with one change in memory (slot +48/+50 at the address 0x06075818(unit) returns, a unit's +0xAF, a
hero's record cell +0x7C/+0x7E) and watch the unit's cell, its +0x74 target byte and the heroes' HP; or run the turn
alone in sh2emu (beetle.load of the state; stub 0x060111C0; X012 export 6 (unit, 0x060B9000, 0x060BA000,
0x060B6000), then export 22 (unit, 0x060BA000, 0x060B6000, act, stack: frame with act at +0xC8)), tracing which
strategies run. X012 must be resident at 0x06070000 (export 22's stub word at 0x06070110 = 0x06070384): it was at
frame 4600 of test_aiflags and not in the saves taken in round 4 (10060-10178). Still to check this way: 0x2000 /
0x4000 on a turn the planner moves. Tried at frame 4600: 0x82 (no flags) ran order target, weapon, planner, follow
and waited (action 0x63); 0x85 with an order to keep to Julian (`ORDER=7,0xF0,3 emu/ai_turn.py 0x85 ...`) went order
target -> approach (0x0607A13C) -> move_and_act (0x0607A284), the planner that tests 0x2000 / 0x4000, but planned no
move (work RAM after the turn equal with and without 0x2000 but for the poked slot bytes): a waiting unit gives the
bits nothing to cut. Next: a turn where the planner moves a unit (a march order to a point within its move, `go X,Y`,
or a later frame with X012 resident), then 0x80, 0x200, 0x01, 0x800.

Record +0xAF is -1 for characters at deployment; in test_aiflags it became 0 on 0x84 and 0x85 when character
0 attacked 0x85, and 0x85 (301's slot 17: 0x600, +50 = Gracia) then went for character 0: "whoever hit it last"
(or the group's last attacker) fits. 301's three slots with 0x600 go for whoever hit them, else Gracia.

**Strategy orders** (0x06077DA8): a monster's record +0x52 (0 for characters; flags 0x200 force 3) picks one of
four lists at 0x0607BAA4, each the same six strategies in another order: the battle's per-unit hook (header
stub 0x0605E0E4) first; then the order's target (0x06078104, approach and attack: ai_approach_attack), the
monster's own action list (0x06077EB4: six action bytes from record +0x54, picked through +0x53: weapon,
spells, items...),
the planner (0x0607AEC8), the scene's strategy stub (0x0605E18C); ai_follow_order last. Orders 0: target, own
list, planner, stub; 1: target, planner, own list, stub; 2: target, stub, planner, own list; 3: own list,
planner, stub, target.

Compiled battles (scene.json slots and "add" entries; tools/scenes/build_scenes.py apply_ai_extras): `"still":
true` (0x02), `"until_flag": "0xFBA"` (0x08, +50 = the flag); `"favours": "0x1F"` (0x10, +50 = the unit: of the units it can attack this turn, that one), `"revenge": true` (0x04). An
"ai" preset (a word) clears the base slot's steering bits (0x669E) first, so 301's "whoever hit it last, else
Gracia" doesn't ride along under "attack"; 0x40, 0x100, 0x800 and 0x1000 stay.

### Deployment (confirmed): X012 export 8 = 0x06074BF8
1. Stub 26 (0x0605E138) may veto. 2. `mask` = non-null tables 1..4 (0x060759EC, via F88).
3. next monster unit id 0x0607FF30 = 0x80; characters 0..59: +0x98 = +0x99 = 0, +0xAF = -1.
4. For **every** non-null table f = 1..4 (not just the active one):
   - 0x06074CD0(f): characters whose force nibble (X002 0x0602A0FC & 7) == f fill the -1 slots
     in order: +0x7C/+0x7E pos, +0x74 = 15, +0x98 = f, +0x99 = 1, +0x97 = 0, facing. Extras are
     benched (X002 0x0602A12C).
   - 0x06074EC0(f): slots with id >= 0 and x != -1 become monster units 0x80, 0x81... in order
     (0x5B slots reuse the character unit). Monster stats scaled by difficulty flags 0x11D/0x11C.
   - X019 0x060A000C / 0x060A0018 (f).
5. Stub 27. Monster unit ids for table f start after all earlier tables' monsters (0x06075B6C;
   0x5B slots don't consume ids).

## 2. Sides and who fights whom

Three unit bytes:
- **+0x97 side** (slot+17). +0x96 = AI-controlled flag (set for side-0 monsters).
- **+0x98 group** = table index the unit belongs to (1..5), |0x80 for reserve units.
- **+0x99** = on the battlefield.

Control (X007 0x0605A792): player-controlled iff side is 0 or 7 and +0x96, +0x9F, +0xA4, +0xA8 are 0
(the last three look like status effects); flag 0x12E makes every unit player-controlled (debug).
Otherwise X007 AI path 0x06058528 -> X012 export 22 0x06070384 / export 24 0x06076968.

Only units with +0x98 == gs+0x101 get map objects (X007 0x06054FCC) and take turns (X007 0x0605A50E).

**Targeting (confirmed, X012 0x06074920 -> 0x060747EC):** candidate lists are built per side.
Attack mode: every side s != own, s != 3, with bit s clear in `P+0x0C[own]`. Support mode: own side
plus sides with bit s set in `P+0x10[own]`. Confused/charmed units (+0x9F or +0xA8) take all sides
except 3; +0xA4 swaps the modes. Side 3 is never a target (staged NPCs). X012 0x06072FF8 builds the
same per-side threat maps (battle 101: unit 0x80 ignores side 9).

**So yes: two AI sides can fight each other with per-battle masks, no code change.** Typical S3
masks: side 1,4,5,6 ignore side 9; S2 examples:
- 218: side 1 (Basanda, masked knights) and side 4 (Rainblood chess pieces) attack each other and
  the player; side 5 (2 "Water" objects, flag 0x40) ignored by both.
- 222 (table 4), 223-226: side 6 (Domaric, Rogan, White Knights) = AI allies: 0 and 6 exclude each
  other and support each other. In 222, side 1 also excludes 5 and 6 (one-way), side 5 allies side 1.
- 216: side 7 villagers (player-controllable side, attack nobody: mask 0xFFFF).
- 219, 228: side 4 with mask 0xFFFF = non-combatants.
- 202: Fiale/Basanda/monks as side 3 + flag 0x40 = inert cutscene actors.

Victory (X007 0x0605A470): all monsters 0x80..0xBB with HP > 0, side not in {0,3,6,7,8,9},
slot flag 0x40 clear and group 1..127 dead -> result 1. Groups of other tables count too.

**Spiriel vs Kaiser Guard:** by SF3Tools' S2 names, Spiriel (0x54), Franz (0x64) and White Lord
(0x69) are in no S2 placement table, and Kaiser Guard (0x09) only in 207 as an ordinary side-1 enemy
(207 has all-zero masks). No S2 scene calls X012 export 70 (spawn by record id). So that fight
seems to be a cutscene (actor script), not a battle side (uncertain). The engine mechanism for such a
fight is the side byte plus the P+0x0C/P+0x10 masks (as in 218/222), not separate tables.

## 3. Table 4 and the 5th entry

- **Index 5:** X012 0x06075F58 maps the first non-null table to 5 when flag 0x244 is set
  (copy at X019 0x060A05E8). Only S3 X1BTL311 has Q[4]: tables 3 and 5 are two layouts of the same
  battle (T5 drops 0x5B guests and the side 3/6 units). Whoever sets 0x244 picks the variant.
- **Battle id > 109:** F88 returns only the table of gs+0x102 (one layout per force: the 330-339 /
  PD P05 files with tables 1-3; id mapping not checked).
- **Table 4 = a second army or front in the same battle**, alternating by round:
  - Deployed at start with the rest (characters with force nibble 4 fill its -1 slots, its monsters
    get +0x98 = 4) but hidden and idle while gs+0x101 != 4.
  - X007 0x06056D68, called when a new round starts: once the scene sets flag 0x22D (S3 303 sets it
    in its after-action stub), each round sets gs+0x101 to 4 or back to gs+0x102 (gs+0x103 = 1/2), or
    rotates forces 1->2->3 through X002 export 83 0x0602BB1C (gs+0x103 = 3, used by S3 328/329).
    It skips a group with no live units, then fades and reloads objects/camera.
  - While 4 is active, unit AI data comes from table 4: 0x06075818 -> 0x06075C1C takes the -3 slot
    with the char id (characters), or the n-th -3 slot for the n-th monster of its home table (or
    stub 43's choice).
  - Scenes move units between groups with X012 export 25 (0x06075D0C): unit -> free spawn point of
    the target table filtered by P+0x08 flags (low nibble group, 0x20 any, 0x40 side-0 units, 0x80
    others). It sets +0x98 = group, +0x99 = 1, +0xA5 = 1 (waits a turn) and reloads the AI mode.
    S3 303 0x0605E3C0 does this. The same call brings reserve (group >= 2) units in.
  - Scenes test gs+0x101 == 4 to patch map tiles (S3 310 0x0605E8B8, S2 203 0x0605F078) and
    objects (header slot 32 per active force).
  - Region triggers set flags 0x200/0x210/0x250/0x260 + k for active force 1/2/3/4
    (0x06076F10, checked each round by export 26 0x06076D90).
  - gs+0x103 writers not found in battle scenes or modules (probably set before the battle;
    uncertain).

## 4. Loss / defeat conditions

Result codes from the X007 turn loop: 1 victory, 2 defeat, 62 (0x3E) egress-like retreat
(stub 11), 61 (sets flag 0x109), 0x309 from the player menu (0x3E7).

Hard-coded in X007:
1. 0x0605A40A: unit gs+0x100 (force leader) HP <= 0 at a turn start -> 2.
2. 0x0605A42A: unit 31 (Gracia) HP <= 0 -> 2 (S3-only; S2's X007 lacks it).
3. **0x0605ACA8, after every action:** unit 0 (Synbios), 20 (Medion), 31 (Gracia) or 7 (Julian)
   at HP <= 0 -> result 2 **regardless of force or deployment**, with a cut-in id (0x6B, 0xC39,
   0x1BC1, 0x48A; 0x1C98 if unit 40 is in group 3, 20% chance; 0x2FD6 if flag 0xFC0 and not 0xCF1)
   played through X039 0x060C0100 only when gs+0xFA != 0. So all four records must keep HP > 0 in
   every bank (S2/PD/S1 battles in the merged game).
4. On defeat (0x0605AEB4) units 0, 20, 7 and 31 are set back to HP 1.

X012: no loss condition found; it only supplies the victory exclusion (export 34 flag 0x40).
X013 0x060834A4 / 0x060845AC: record id 118 (Melinda) and unit+0x46 == 1 only pick the
defeated/retreat message (0x8BD/0x8C4/0x8C5); no result change.

Scene-forced results: stub 5 (start), 6 (before each turn) and 8 (after each action) return the
battle result directly. Examples (first function body only, so possibly incomplete):
- **S3 309 (Melinda):** stub 8 0x0605EB80: if unit 0x90 (17th monster = slot 28, record 118, side 0
  AI ally) has record 118 and HP 0 -> flag 0xC1F, dialogue 0x991/0x992, return 62 (egress-like loss).
  310, 311 and 312 also return 62.
- S2 223 (0x0605E1FC): unit 0x93 (Domaric, side 6) dead -> dialogue, return 2. 224-226 and 206
  return 2 the same way; 228's turn stub returns 2.
- Return 1 (scripted victory): S3 304, 306, 313, 320, 321, 325, 327, 328; S2 206, 215, 219, 222,
  228, 230.

There is no data table of required units. "Required" is (a) the hard-coded ids above, (b) scene
stubs checking fixed unit numbers (so unit numbering = placement order matters when editing tables),
(c) for victory, side/flag 0x40/group exclusions.

## Porting notes
- The side + mask model is enough for third parties; separate tables are only for alternating
  fronts (table 4), per-force layouts (id > 109) or alternate layouts (flag 0x244).
- Scenes reference monster units by number (0x80 + placement order across tables 1..4, 0x5B
  excluded). Adding or removing slots shifts the numbers.
- Check 3 in section 4 makes the S2/PD/S1 banks lose if a missing protagonist's record has
  HP 0. The existing `x007_unit_req` hook covers only the unit-31 check (2).
