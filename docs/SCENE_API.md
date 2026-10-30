# Scene API: engine functions S3 scene files call

Research notes for the SF3Sync scene SDK (C, sh-gcc), 12 Oct 2026. Shining Force III Scenario 3, GS-9203 V1.001
(the US translation's base). Static analysis: module disassembly plus a census of the calls made by all 168 S3 scene files
(X1BTL99 excluded). Nothing was run in the emulator. Each row is marked **code** (read in the disassembly),
**usage** (inferred from call sites) or **guess**.

## How scene code calls the engine

- **Calls go through jump-table stubs.** Every module starts with 12-byte stubs (`mov.l @(1),r0; jmp @r0; nop; nop;
  .long target`), and slot k is at base + 12k. Scenes always call the stub address, never the target, so an SDK should
  call stubs too. Some tables also hold data entries (pointer, 0, 0):
  - X002: slots 7, 8, 9, 33, 72, 76, 77;
  - X005: slots 24, 25, 27, 32;
  - X012: slot 5.
- **Calling convention: Hitachi/GCC SH.** Arguments go in r4–r7, then on the stack at @r15, @(4,r15)…; the result
  comes back in r0. r8–r14 are callee-saved. Scenes load each stub address as a 32-bit literal and `jsr` to it.
- **Units and angles.**
  - Positions are 16.16 fixed point: x = obj+12, y (height) = obj+16, z = obj+20.
  - A map cell is 32 units (0x200000) on the battle grid (see X022 slot 96).
  - Angles are u16, 0x10000 = 360°. The camera calls take degrees as 16.16 instead (0x5A0000 = 90°).
- **Actor ids** (resolved by X008 slot 1 in the field, X007 slot 1 in battle):
  - 0–59: characters (unit record = X002 slot 11);
  - 60: the force leader's portrait (X002 slot 67);
  - 61 and up: the scene's own actors, placed from a table by X022 slot 8/9;
  - 0x80–0xBB: monster units in battle, in placement order.
- **Message ids.** Each scene has its own X5 bank. Ids below the bank's dialogue start are shared system messages
  (X5JINMEI, e.g. 0x38 "joins the force!").
- **Overlay context** (same address, different module):
  - Field/town scenes run with X022 at 0x06070000.
  - Battle scenes run with X012 there, and get X022 only inside a cutscene bracket. Three things open one:
    - X002 slot 68, closed by slot 69;
    - X007 export 17 (0x060545CC), which hides the battle HUD, calls scene stub 16 and then X002 slot 68 (battle
      intros);
    - a direct `1ST 0x060124BC(0x1D7, 0)` load, undone by `(0x1CE, 0)`.
  - Calling an X022 slot outside that bracket in a battle runs X012's function at the same slot.
  - With all three switches followed through the scene call graph, battle scenes make 5,291 X022 calls, only 176
    X012 calls and 99 of unknown context.
  - At 0x06054500 the field has X008 and battles have X007; only slots 1, 4 and 5 mean the same in both.
  - X023/X025/X026/X027/X033/X044 share 0x06078000, and X014/X017/X018/X032/X035 share 0x06088000. Scenes load the
    one they need with 1ST 0x060124BC(file id, dest) and call it right away.
  - X033 overlaps X012, so in battle it is only usable inside a cutscene.

## Census (calls from scene files)

| Module | Most-called slots (calls) |
|---|---|
| X022 | 0 (5680), 36 (3327), 19 (3297), 40 (2151), 28 (2125), 32 (1799), 42 (1572), 33 (1264), 37 (1097), 30 (1001), 44 (923), 35 (824), 34 (703), 29 (630), 83 (599), 95 (506), 84 (470), 43 (453), 53 (410), 49 (301), 62 (284), 69 (280), 54 (279), 38 (217), 24 (204), 71 (202), 55 (196), 67 (195), 8 (190), 61 (176), 63 (164), 4 (144), 18 (139), 51 (133), 58 (113), 93 (109) |
| X002 | 12 (1426), 13 (1390), 11 (1280), 68 (1204), 69 (1184), 14 (586), 80 (221), 79 (216), 70 (134), 20 (115), 21 (101), 16 (94), 17 (84), 41 (66), 36 (61), 43 (51), 73 (49), 37 (45), 65 (42), 1 (41) |
| X003 | 23 (837), 14 (499), 39 (448), 22 (51), 18 (37), 4 (35), 2 (19), 19 (16) |
| X005 | 4 (373), 22 (335), 5 (284), 28 (188), 20 (173), 11 (171), 36 (68), 1 (60), 2 (47), 9 (26) |
| X006 | 29 (188), 27 (164), 16 (84), 15 (84), 6 (66), 3 (50), 26 (48) |
| X008 / X007 (0x06054500) | 1 (147), 18 (70), 12 (64), 2 (38), 5 (23), 20 (21), 11 (16): the battle-scene sites reach X007 |
| X012 (true battle context) | 44 (≈37), 54 (23), 37 (23), 56 (22), 55 (15), 33 (13), 1 (11), 74 (10), 2 (10), 34 (9), 43 (8), 3 (7), 25 (7), 62 (7), 52 (6), 39 (5), 11 (4) |
| others | X024 3/4 (96 each), 1/2/7 (32); X033 0/1/2; X017/X032/X035 slot 0 (54); X039 0/2 (voice streams); X045: no scene calls |
| 1ST (direct) | 0x060142E8 (4381), 0x06014354 (2664), 0x06005530 (1790), 0x06015650 (1412), 0x060128E8 (1387), 0x06009BCC, 0x06010C64, 0x06015620, 0x06009ADC, 0x0601431C, 0x0600CC60, 0x06014090, 0x0600E59C, 0x0600A6AC, 0x06010D14, 0x06009A64, 0x060111C0 (559) … |

## A typical event (X1ASPI_H 0x0605E15C, decoded)

```c
X002_begin_cutscene();                  // X002 slot 68 (loads/initialises X022 if needed)
actor_face(45, 7);                      // X022 slot 42: NPC 45 turns to Julian
MSG = 0x9A9;                            // *(u32*)0x06023B04: "Currently, {n} dragon(s) will join…"
msg_param(count_dragons(3), 5);         // X003 slot 23 (value, parameter 5 = {0016})
say_keep(45, 128);                      // X022 slot 18: 0x9A9
say_keep(45, 128);                      //               0x9AA "Do you know how I recruit dragons?"
if (ask_yes_no(7, 0) != 0) {            // X022 slot 93: 0 = Yes
    say_keep(45, 128); say_keep(45, 128); say_keep(45, 128);
    say(45, 128);                       // X022 slot 19: last line closes the portrait
} else {
    MSG = 0x96E; say_keep(45, 128);
}
X002_end_cutscene();                    // X002 slot 69
```

Walking someone somewhere is
`actor_set_anim(a,2); actor_walk_to(a,x,z); actor_wait_move(a); actor_set_anim(a,1);` (X022 slots 36, 33, 34, 36).
Scripted moves are `actor_run_script(a, script); actor_wait_script(a);` (slots 30, 32).
A gesture is `actor_set_anim(a,3 or 4); actor_wait_anim(a);` (slots 36, 37).


## SDK categories (where each job lives)

"X022 n" = X022 slot n (field, or battle inside a cutscene bracket); "X012 n" = battle outside a bracket;
"1ST 0x…" = direct call. Details are in the module sections below.

| Category | Calls |
|---|---|
| **Cutscene bracket** | X002 68 begin / 69 end (in battle: loads X022 / reloads X012). X022 8 `cutscene_start(table)` = wipe sprites, place actors from a table, begin. In battle, X007 export 17 (0x060545CC) hides the HUD and then calls X002 68. |
| **Dialogue** | Message id → `*(u32*)0x06023B04`, then X022 18 `say_keep` / 19 `say` (one call per message, auto-increment); 24/25 explicit face; 26/27 at a screen position. Text arguments: X003 23 `msg_arg_set(value, type)` (1 unit name, 2 item, 3 class, 4 spell, 5 number, 6 location…). System boxes: X003 14 `msg_window(id, x, y, flags)`, close with X003 39. Inside windows: X003 2/4 open/close, 18 print message, 19 print number. |
| **Choices** | X022 93 `ask_yes_no(actor, pos)` in the field/cutscenes (0 = Yes). X024 4 `ask_yes_no(msg, menu)` in churches (needs X024 loaded). Name entry: X017 0. Shops: X023 1/2; blacksmith X027 0; HQ: X025 0, X026 1; save: X032 9. |
| **Portraits** | X022 16 preload, 20/21 open/close, 23 forget; by face id 99–105. Actor → face: X002 67. |
| **Actors** | Place: X022 8/9 (24-byte ActorPlace lists); raw: X005 2 `obj_create(0x1000\|sprite, x, y, z)` + `*X008_5(id) = obj`. Look up: X022 28 (or X008 1). Move: X022 33/34 (walk_to + wait), 35 teleport/hide, 29 speed, 30/32 run script + wait, 83/84 scripted with target/argument, 66–69 and 87–92 raw objects. Face: X022 42 turn toward (blocking), 43 face each other, 44 turn to angle. Animate: X022 36 (1 idle, 2 walk, 3 nod, 4 shake), 37/38 wait. Effects: X022 39 hop, 40 squash-stretch, 95 emote balloon, 45 poof exit, 46–48 tint. Remove: X005 12 + clear `*X008_5(id)`. Object script language: X005 section 2. |
| **Camera** | X022 49 follow actor, 53 move/snap, 54 wait, 51/52 speed, 56–58 rotate/yaw, 61–65 eye/target rig, 55 camera object + 69 timed move; distance at *(X005 data slot 32)+4; shake X005 36. |
| **Screen / fades / waits** | X022 0 `wait(frames)`; 1ST 0x060111C0 wait n frames. Fades: 1ST 0x0601423C fade to black, 0x06014260 fade in, 0x06014284 white (args: `*(0x06023AF0)` mask, `*(0x06023AF4)` frames), 0x06014090 wait. Tints: X022 71/70, flash X022 73 + 74. Lighting/sky: X006 25/27/24/30. |
| **Flags and variables** | X002 12/13/14/15 test/set/clear/toggle (bit array 0x06030FA0, 4,096 flags). Byte variables at flag ids: X002 16/17/18/19. Per-scenario bytes: X002 79/80. Battle won: flag 0x380 + battle id. |
| **Inventory / gold** | X002 43 give to character (−1 full), 44 give to the force, 46 remove, 45 equip, 41 item data, 73/75 depot add/remove. With message and jingle: X022 13 (force) / 14 (character). Gold = game state +0x0C (s32, clamp 999,999; no function). |
| **Force** | X002 23 join, 27 set force / leave (0), 25/24 bench/unbench, 26 resize party, 20 list members, 21/22 raw nibble (r4 = 4 × id). With the "joins the force!" message and jingle: X022 11/12. Leader/scenario: X002 83, game state +0x100..+0x102. Stats: X002 55–63, 36 recalc, 65 heal force; X033 1 set class, 2 level to N (overlay). |
| **Battle control** | X012 25 move a unit to group/table (bring in reserves, second front) + X007 export 16 appear effect; X012 37 AI mode, 62 AI points, 44/34 slot param/flags, 33 region check, 73 tile free, 11/12 terrain/height, 54–56 occupancy, 1–3/52/74 ranges. Unit records: X002 11. Results are returned by header stubs 5/6/8 (1 victory, 2 defeat, 62 retreat). Scene hook stubs X012 calls: X012 section 4. In a cutscene: X022 96 writes an actor's position back to its unit record. |
| **Scene change / warp** | Write an exit id to `*(u32*)(*(u32*)0x0602A06C + 4)` (X002 data slot 9; 0x309 = title). X002 70 only prefetches the destination. X002 2 resolves an exit to scene/entry. X002 1 reloads the current scene's files (93 = reload the X5 text bank after an overlay used 0x200000). |
| **Sound / music** | 1ST 0x060128E8 `sound_cmd(id)`: ≤ 0xFF music (0 stop, 0xF0 fade out), 0x100–0x1FF jingles (0x107 join, 0x108 item), 0x200+ effects. 1ST 0x0601276C waits for a jingle. X002 3 plays the scene's own track. Script opcode 30 plays a sound from an object script. |
| **Files** | 1ST 0x060124BC load (async; dest 0 = prefetch), 0x060120D8 wait, 0x060124F4 load and wait. Module file ids: X017 0x1D3, X022 0x1D7, X023 0x1D8, X024 0x1D9, X025 0x1DA, X026 0x1DB, X027 0x1DC, X032 0x1DE, X033 0x1DF, X039 0x1E1 (voice streams: X039 0/2; movies are X009 and X049), X012 0x1CE. Character sprites: X022 4; X008 20 (after a class change). |
| **Tasks / misc** | 1ST 0x06010C64 `task_add(fn, prio)` / 0x06010D14 `task_remove(fn)` (per-frame callbacks), 0x0600E820 rand16, 0x060137BC rand_n(n). Debug prints (0x060142E8/0x06014354/0x0601431C) only print in debug mode. |


## X022: field/cutscene script library (0x06070000, 107 slots)

Loaded in towns and the field, and in battles only between X002 slot 68 (begin cutscene) and slot 69 (end cutscene).
Slot k is called through the stub at 0x06070000 + 12k (`((void(*)())(0x06070000 + 12*k))(...)`).
"Actor" = an actor id resolved through X008 slot 1 (0x0605450C, actor lookup): 0–59 characters, 61+ the scene's
NPC/cutscene actors (placed by slot 8/9 tables), 0x80+ monsters in battle. A missing actor makes most slots do
nothing (slot 28 returns a dummy object and prints a debug message). Coordinates are 16.16 fixed point
(`fix`): x = obj+12, y (height) = obj+16, z = obj+20; 0x10000000 parks an actor off the map. Angles are u16,
0x10000 = 360°, so 0x4000 is 90°. "async" = starts something and returns at once; "blocks" = waits frames.
Counts are call sites in the 168 S3 scene files (`n`, scenes `s`).

### Dialogue, portraits and choices

The message to show is a global: `*(u32 *)0x06023B04` (= 0x06023AF0 + 0x14). Scenes store the first id of a
conversation there (1,010 stores), then each say call prints it with X003 slot 14 and adds 1. The block at
0x06023AF0 holds: +0 fade screen mask (115 set at cutscene start), +4 fade length (30 frames), +8 skip flag
(nonzero: waits and messages are skipped; cleared at cutscene start, no scene sets it), +0x14 current message.
The speaker argument `who` is: an actor id (bits 0–11), plus 0x1000 to force the window right of the actor or
0x2000 to the left; -1 means no speaker (window centred, no portrait); 0x800 | face shows portrait `face` with no actor.
The portrait comes from X002 slot 67 (actor → face id: 0x800|n → n; 60 → the scenario leader's face; 61+ →
the NPC sprite's face from table 0x0602D3B0). `pflags` sets the portrait's eyes and mouth (ENGINE_NOTES "The
cutscene library, X022"): 0x80 blinking eyes (128, at 2,326 of 3,297 sites), 0x100 blinking from half-shut eyes,
0x200 eyes shut, 0x400 open eyes drawn with their transparent pixels; 0x1000 mouth shut (0x2000 undoes it); 0x800
a kind-2 window.

| Slot | Address | Proposed name | C prototype | Behaviour | Conf. | Example (n/s) |
|---|---|---|---|---|---|---|
| 17 | 0x06070E48 | msg_set | `void msg_set(u32 id)` | *(0x06023B04) = id. Scenes usually store it themselves. | code | unused (scenes write the global) |
| 19 | 0x0607101C | say | `void say(s32 who, u32 pflags)` | Slot 18, then closes the speaker's portrait (slot 21). The main "character speaks one message" call. The window sits next to the speaker's projected screen position, clamped to the screen; size from X003 slot 30 (measure). | code | X1ASBRK3@0605F534(52,128) (3297/139) |
| 18 | 0x06070E54 | say_keep | `void say_keep(s32 who, u32 pflags)` | Opens the speaker's portrait (slot 20) and prints the current message (X003 slot 14, r7=1), msg++; leaves the portrait open, so a run of `say_keep…say` keeps one portrait up. Skips everything except msg++ while the skip flag is set. | code | X1ASPI_H@0605E18C(45,128) (139/42) |
| 24 | 0x06071040 | say_face | `void say_face(s32 who, u32 pflags, u32 face)` | Like slot 19 with an explicit face id (r6: 230, 50, 208, 180…) instead of the actor's own; closes it after. | code | X1PARIN@0605F528(62,128,230) (204/30) |
| 25 | 0x06071060 | say_face_keep | `void say_face_keep(s32 who, u32 pflags, u32 face)` | Slot 24 without closing. | code | – |
| 26 | 0x06071270 | say_at | `void say_at(u32 face, u32 pflags, s32 dx, s32 dy)` | Message plus portrait `face` at screen offset (dx, dy) from the centre (160,120); closes the portrait after. | code | X1BTL315@0605E51E(180,128,180,180) (24/2) |
| 27 | 0x06071290 | say_at_keep | same | Slot 26 without closing. | code | – |
| 93 | 0x06070BC0 | ask_yes_no | `int ask_yes_no(s32 actor, s32 pos)` | Waits for the pad (0x060214AC) to be released, opens the Yes/No window (X021 export 0, 0x0606809C), placed by the leader's screen position when pos = 0 (pos -1 → 0, other = explicit placement), closes it (X003 slot 39), then `actor` nods (anim 3) for Yes or shakes its head (anim 4) and waits. **Returns 0 = Yes, nonzero = No** (X1ASPI_H: nonzero → explanation, 0 → "you know"). | code+usage | X1ASPI_H@0605E19A(7,0) (109/55) |
| 16 | 0x06070CC8 | portrait_preload | `void portrait_preload(s32 actor)` | Starts an asynchronous CD load of the actor's face (slot 99) unless cached or skipping. Avoids a pause at the next say. | code | X1BORO@0605E34A(64) (91/18) |
| 20 | 0x06070D08 | portrait_open | `void portrait_open(s32 actor, s32 x, s32 y, u32 pflags)` | Opens the actor's portrait window at screen (x, y) (42,52 = top-left), loading it if needed (slot 100). | code | X1ASPI_C@0605EE7C(31,42,52,880) (95/29) |
| 21 | 0x06070D88 | portrait_close | `void portrait_close(s32 actor)` | Closes the actor's portrait window (0x06074170). | code | X1ASPI_C@0605EF42(31) (48/16) |
| 22 | 0x06070E24 | portrait_set | `void portrait_set(s32 actor, u32 pflags)` | Sets the eye and mouth modes (the pflags bits above) of the open portraits of the actor's face (0x06074D4C). | code | unused |
| 23 | 0x06070DA8 | portrait_forget | `void portrait_forget(s32 actor)` | Drops the actor's face from the two-entry cache at 0x06023B08 and frees it (0x060741DC). | code | X1ASPI_C@0605EF48(31) (32/16) |
| 98 | 0x06074C44 | face_status | `int face_status(u32 face)` | 1 loaded; 0 not; -2 not, and three portraits are open; -1 no such face; -3 face > 299. Scenes test for -1. | code | X1DESUTO@0605E65C(210) (4/2) |
| 99 | 0x06074CC0 | face_prefetch | `void face_prefetch(u32 face)` | Read-ahead (1ST 0x060124DC, address 0) of the face's file part listed in table 0x060765B0 (12 bytes per face), unless it is loaded or three portraits are open; a second argument some scenes pass is ignored. | code | X1DESUTO@0605EE70(210,3) |
| 100 | 0x06074BB4 | face_load | `void face_load(u32 face)` | Synchronous load of the face's file part into 0x060B9000 (1ST 0x06012510); nothing if it is loaded or three portraits are open. | code | X1BEERIN@0605E2F4(118) (8/8) |
| 101 | 0x0607387C | portrait_open_face | `int portrait_open_face(u32 face, s32 x, s32 y, int mode, u32 pflags /*stack*/)` | Opens a portrait window by face id (what slots 20/24/26 use), and makes it the current portrait. 0; -1 (no free portrait, no face, its window already open, no window or sprite command free); -2 (no VRAM room: `mode` 1-3 says how frames of open portraits are dropped to make it, 0 none). It unpacks whatever 0x060B9000 holds. It doesn't load the face: S3 calls slot 100 first for a room person's face (Beetle, 19 Oct 2026: face 0x118 opened unloaded before X027 overwrote RAM and hung the game; a force member's face, already in memory, opens without it). | code | X1BEERIN@0605E304(118,42,52,1) (8/8) |
| 102 | 0x06074170 | portrait_close_face | `void portrait_close_face(u32 face)` | Closes the window of the face's portrait (X003 slot 4) and waits a frame; the face stays loaded. | code | internal |
| 103 | 0x060741DC | face_free | `void face_free(u32 face)` | Unloads the face's portrait (its window, sprite handles) and closes up the list. | code | internal |
| 104 | 0x06074358 | portraits_close_all | `void portraits_close_all(void)` | Used by slot 2. | code | internal |
| 105 | 0x06074B74 | portrait_select | `int portrait_select(u32 face)` | Makes the face's portrait the current one (the one whose mouth moves): 0, or -1 if it has none. | code | internal |
| 106 | 0x06075130 | face_test | `void face_test(void)` | Debug face tester driven by the pad; never returns (ENGINE_NOTES). | code | – |

### Force, items (with the standard message and jingle)

| Slot | Address | Proposed name | C prototype | Behaviour | Conf. | Example (n/s) |
|---|---|---|---|---|---|---|
| 11 | 0x060708C4 | join_force | `void join_force(u32 chr, u32 flags)` | Joins `chr` (X002 slot 23); with flags & 0x100 it instead sets the character's force nibble to the active force (X002 slot 22, game state +0x102). Sets message parameters (class name: X003 slot 23(class,3); name: slot 23(chr,1)), shows system message 0x38 + (flags & 15) "{name} the {class} joins the force!" (X003 slot 14 at 0xA0,0x78), plays jingle 0x107 (0x103 if flags & 0x80) through 1ST 0x060128E8, waits for 1ST 0x0601276C (end of jingle?), 2 frames, closes the window (X003 slot 39). | code | X1BTL315@0605E5DE(53,1) (18/14) |
| 12 | 0x06070990 | join_force2 | `void join_force2(u32 chr1, u32 chr2)` | Joins one or two characters; message 0x38 (one) or 0x3A (two); jingle 0x107. | code | unused |
| 13 | 0x06070A4C | give_item_force | `int give_item_force(u32 item, s32 msg)` | X002 slot 44 finds a member with room and adds `item`; -1 if nobody has room (returns -1, no message). msg 0: "{leader} receives the {item}" (0x3B), plus "…hands are full, so he gives {member} the {item}" (0x3C) when the receiver is not the leader; msg -1: silent; other: that message id. Jingle 0x108. Returns the receiver's character id. | code | X1ASBRK3@0605EA84(121,0) (2/2) |
| 14 | 0x06070B14 | give_item_to | `int give_item_to(u32 item, s32 msg, u32 chr)` | X002 slot 43(chr, item); -1 if full. msg 0: "{chr} finds the {item}" (0x3D); -1 silent; else custom id. Jingle 0x108. Returns chr or -1. | code | X1BTL330@0605E4E4(0x11E,0,…) (30/10) |

### Actors (by actor id)

| Slot | Address | Proposed name | C prototype | Behaviour | Conf. | Example (n/s) |
|---|---|---|---|---|---|---|
| 8 | 0x06070814 | cutscene_start | `void cutscene_start(const ActorPlace *table)` | Frees every sprite object (slot 94), 1ST 0x060120D8, then X008 slot 3 (field_actors_init): clears the actor table, puts the leader back at its saved position (not in battle), places the table's actors as ids 61, 62… and rebuilds the camera rig. Waits 1 frame, snaps the camera rig onto the leader (game state +0x100), then **calls X002 slot 68 (begin cutscene)**. The usual first call of a staged event. Table: 24-byte records `{s16 code (-1 ends; ≤59 = that character); s16 cond (-1 always, 0x1000\|f flag set, f flag clear); u32 *script; fix x, y, z; s16 angle}`. | code | X1BARRIE@0605E6BA(0x060631C8) (190/140) |
| 9 | 0x06070898 | actors_add | `void actors_add(const ActorPlace *table)` | X008 slot 4 (next free id in 61..90) + slot 2 (place the table from that id) without clearing; existing actors with the same id are moved. | code | X1ASBRK3@0605E4BE(0x06062B98) (79/48) |
| 28 | 0x060714D8 | actor_get | `Obj *actor_get(s32 actor)` | Object pointer (X008 slot 1); missing: debug print and a dummy object 0x060773C0. Scenes then read obj+12/16/20 (position) or obj+8 (angle). | code | X1BARRIE@0605E6F6(31) (2125/163) |
| 29 | 0x06071518 | actor_set_speed | `void actor_set_speed(s32 actor, fix speed, fix accel)` | obj+52 = speed, obj+56 = second rate used by the move code (X005 slot 4). Typical (0x20000, 0x10000), (0x40000, 0x20000). | code (meaning: usage) | X1ASBRK3@0605E246(7,0x20000,0x10000) (630/86) |
| 33 | 0x060715B8 | actor_walk_to | `void actor_walk_to(s32 actor, fix x, fix z)` | async: obj+99 = 0, X005 slot 4(obj, x, obj.y, z) sets the move target. Usually after `actor_set_anim(a,2)`, followed by slot 34. | code | X1PARIN@0605EFFA(31,0x3D00000,0x5100000) (1264/131) |
| 34 | 0x060715F0 | actor_wait_move | `void actor_wait_move(s32 actor)` | blocks until the move target is reached (X005 slot 20, ≤300 frames). Usually followed by `actor_set_anim(a,1)`. | code | X1ASBRK3@0605F5AA(52) (703/128) |
| 35 | 0x06071610 | actor_set_pos | `void actor_set_pos(s32 actor, fix x, fix z)` | Teleport: resets the script (X005 slot 22), zero velocity, sets x and z, clears the move target's x and y (its x twice, so z stays: a wait_move afterwards runs to its limit if a move was under way; 68, 82, 92 the same). (0x10000000, 0x10000000) hides the actor off the map (461 sites). | code | X1DESUTO@0605F7C8(62,0x1B00000,0x12C0000) (824/126) |
| 30 | 0x0607153C | actor_run_script | `void actor_run_script(s32 actor, const s32 *script)` | async: obj+98 \|= 1, X005 slot 5 starts an object script (word code in scene data: paths, gestures). | code | X1BARRIE@0605E910(7,0x06062E3C) (1001/81) |
| 31 | 0x0607156C | actor_stop | `void actor_stop(s32 actor)` | obj+98 \|= 1, X005 slot 22: back to the idle script. | code | X1ATBTL2@0605E2C4(62) (27/9) |
| 32 | 0x06071598 | actor_wait_script | `void actor_wait_script(s32 actor)` | blocks until the script reaches its end opcode (16) (X005 slot 28, ≤300 frames). Used after slots 30, 40, 83, 84. | code | X1DESUTO@0605F58A(40) (1799/77) |
| 83 | 0x06071978 | actor_run_script_tgt | `void actor_run_script_tgt(s32 actor, u32 target_flags, const s32 *script)` | obj+108 = actor (target & 0xFF); unless flags & 0x10000: obj+104 = 40, copy target's speed (accel × 2), obj+97 = 0; then run script. Party members walking after the leader: (31, 0x10007, script). | code | X1BORO@0605F632(7,0x10031,0x060641C8) (599/34) |
| 84 | 0x060719E0 | actor_run_script_arg | `void actor_run_script_arg(s32 actor, s16 arg, const s32 *script)` | obj+104 = arg (an angle: 0, ±0x4000, 0x8000…), then run script. | code | X1BORO@0605E52C(31,0,0x060641DC) (470/29) |
| 36 | 0x0607165C | actor_set_anim | `void actor_set_anim(s32 actor, int anim)` | X005 slot 6: `anim & 0x7F` indexes the sprite sheet's animation table (0x80 keeps the frame counter). The pattern is consistent across scenes. **1** is the default idle (stepping in place); actor placement sets it, and scenes restore it after walking. **2** is set before every walk (777 × directly before slot 33). **3** (nod, the Yes reaction in slot 93) and **4** (head shake, the No reaction) are one-shots followed by slot 37. 0 is a still pose (124 scenes set actor 62 to 0 right after cutscene_start); 5–9 are rare, sheet-specific poses. | code+usage | X1DESUTO@0605F954(62,5) (3327/144) |
| 37 | 0x06071680 | actor_wait_anim | `void actor_wait_anim(s32 actor)` | blocks until the sprite's animation state byte changes (≤90 frames): wait for a one-shot to end. | code | X1DESUTO@0605F994(62) (1097/81) |
| 38 | 0x060716E0 | actor_wait_anim_id | `void actor_wait_anim_id(s32 actor, int anim)` | blocks while the current animation == anim (≤90 frames). | code | X1PARIN@0605EE60(43,3) (217/27) |
| 39 | 0x06071748 | actor_hop | `void actor_hop(s32 actor, int h)` | obj+0x5D \|= 2, vertical velocity obj+0x2C = −5.0 × h (h 1–3): a jump. | code | X1ASBRK3@0605EFF2(14,1) (69/25) |
| 40 | 0x06071778 | actor_boing | `void actor_boing(s32 actor, int n)` | Runs a built-in script (0x06075CDC + (3−n)×128) of SET/ADD on scale x/y (script fields 9/10) with WAITs: n (1–3) damped **squash-and-stretch** cycles, the springy "reaction" effect. async; follow with slot 32. | code | X1ASBRK3@0605F546(52,3) (2151/93) |
| 41 | 0x060718FC | actor_sprite_mode | `void actor_sprite_mode(s32 actor, int m)` | m 0/1/2 rewrites two words of the sprite's animation header (+4 = 0x428/0x42C/0x42A, +28 = −1/0x1798). Visual meaning unknown. | code (meaning: unknown) | X1BORO@0605EA58(66,1) (60/23) |
| 42 | 0x060717B8 | actor_turn_toward | `void actor_turn_toward(s32 actor, s32 other)` | X005 slot 18: **blocks** (≤60 frames) while `actor` turns toward `other` (≤0x1000 per frame). | code | X1PARIN@0605EDB4(7,56) (1572/133) |
| 43 | 0x060717F0 | actors_face_each_other | `void actors_face_each_other(s32 a, s32 b)` | X005 slot 17: **blocks** (≤60 frames) while both turn toward each other. | code | X1PARIN@0605EE06(31,7) (453/111) |
| 44 | 0x06071828 | actor_turn_to | `void actor_turn_to(s32 actor, u16 angle)` | blocks: turns obj+8 toward the angle by at most 0x1000 per frame. 0, 0x4000, 0x8000, 0xC000 = the four directions. | code | X1ASBRK3@0605F56A(52,0x5000) (923/97) |
| 95 | 0x06072C3C | actor_emote | `void actor_emote(s32 actor, int icon)` | Spawns a balloon object (sprite 0x1187, X005 slot 2) at the actor; animation = icon & 15, the balloon follows the actor (obj+108) and removes itself (script 0x06076578). icon 0 (257 sites), 8, 7, 5, 6, 9, 4, 11, 10; seen in the game: 0 "!" (surprise), 1 a sword, 2 a shield, 3 a flag, 4 a heart, 5 "..." (silence), 6 a light bulb (an idea), 7 "?", 8 a sweat drop, 9 an anger mark, 10 an angry face, 11 a blushing face; 12-15 repeat 0. async. | code+usage | X1PARIN@0605EE68(56,7) (506/103) |
| 45 | 0x0607188C | actor_vanish_fx | `void actor_vanish_fx(s32 actor)` | Spawns an effect object (sprite 0x1186) at the actor (script 0x06075E60) and gives the actor script 0x06075E74, which parks it off the map. A "poof" exit. | code+guess | X1BARRIE@0605F266(62) (26/19) |
| 46 | 0x06071ABC | tint_begin | `void tint_begin(void)` | Allocates a gouraud table (1ST 0x06013C38/0x06013A80; 32 entries × 4 colours, working copy 0x06077590 filled with 0x4210), clears the actor list 0x06077540 to −1 and starts task 0x06071A8C, which copies the colours to the table every frame. | code | X1BTL305@0605FB84 (8/7) |
| 47 | 0x06071B80 | actor_tint | `void actor_tint(s32 actor, int on, u16 c0, u16 c1, u16 c2 /*stack*/, u16 c3 /*stack*/)` | **on=0 adds** the actor: takes a free entry of the 32 (actor ids at 0x06077540, −1 free; "CHAR GRD OVER" error when full), turns on its sprite's gouraud colours from the table (0x06071CA8), colours 0x4210; **on=1 sets** the four corner colours (RGB555 gouraud: 16 a channel = as it is; 0x2108 darker, 0 black) of an actor already added (nothing otherwise). No call removes one: set 0x4210, or tint_end. | usage | X1BTL305@0605FC88(128,1,0x2108,0x2108) (21/7) |
| 48 | 0x06071C4C | tint_end | `void tint_end(void)` | Stops the task, frees the table and turns gouraud off for every added actor (0x06071CA8(actor, 0)). | code | X1BTL305@0605FF24 (8/7) |
| 94 | 0x060707CC | sprites_free_all | `void sprites_free_all(void)` | X005 slot 12 (obj_free) on every live sprite object (kind 1) in the 80-object pool: wipes all actors. Used by slot 8 and once per battle cutscene. The actor table entries are not cleared (slot 8 re-initialises it). | code | X1BTL305@0605EDEC (17/17, battle) |
| 96 | 0x06071A10 | unit_sync_grid | `void unit_sync_grid(u32 unit)` | Battle: writes the unit record's map cell (+0x7C x, +0x7E y, +0x7D height from the 0x060B6000 map) from its actor's position. Use after moving a unit in a cutscene. | code | X1BTL304@0605E3EC(128) (30/14, battle only) |

### Raw objects, map objects

| Slot | Address | Proposed name | C prototype | Behaviour | Conf. | Example (n/s) |
|---|---|---|---|---|---|---|
| 86 | 0x06072AD4 | mapobj_get | `Obj *mapobj_get(u16 id)` | A new object for map (MPD) model id (X006 slot 5) with the idle script 0x06076574; the debug text calls it a spotlight. None free: debug print, dummy 0x060774AC. | code | X1JASN00@0605E1AC(0x2198) (8/5) |
| 66 | 0x060726BC | obj_move_to | `void obj_move_to(Obj *o, fix x, fix y, fix z)` | async move (X005 slot 4). | code | X1IWAOKA@0605EDCC (3/3) |
| 67 | 0x060726E0 | obj_wait_move | `void obj_wait_move(Obj *o)` | blocks until the target is cleared (≤900 frames), then zeroes the velocity. | code | X1BARRIE@0605E97C (195/25) |
| 68 | 0x06072764 | obj_set_pos3 | `void obj_set_pos3(Obj *o, fix x, fix y, fix z)` | Teleport with y (like slot 35, the target's z is left set). | code | X1BARRIE@0605ED04 (38/9) |
| 69 | 0x060727B0 | obj_move_frames | `void obj_move_frames(Obj *o, fix x, fix y, fix z, int frames /*stack*/)` | async: speed = distance / frames, then move. With slot 55's camera object or camera-rig objects this is the usual timed camera pan. | code | X1BARRIE@0605E976(cam,0x3F00000,0xFF540000,0x5210000) (280/26) |
| 87–92 | 0x06072B1C… | obj_run_script / obj_stop / obj_wait_script / obj_walk_to(o,x,z) / obj_wait_move2 / obj_set_pos(o,x,z) | `(Obj *o, …)` | Raw-pointer versions of slots 30, 31, 32, 33, 34, 35. | code | X1BTL305@0605FC66 (87: 11/3) |
| 75–82 | 0x0607287C… | sobj_get / sobj_set_speed / sobj_run_script / sobj_stop / sobj_wait_script / sobj_walk_to / sobj_wait_move / sobj_set_pos | `(s32 id, …)` | Same set for scene-defined objects: id < 0x4000 via the scene header stub at 0x0605E048, ≥ 0x4000 via 0x0605E054 (id − 0x4000). | code | unused |

### Camera

The camera is an X005 object (*(0x0607752C), from X005 slot 29 at cutscene start); its view angles are the
s16 pair at *(X005 data slot 32 = 0x0603CA80) (+0 pitch, +2 yaw, ×360/0x10000) and scenes write the
camera distance directly to view+4 (199 sites, e.g. 0xFE980000 = −360.0).

| Slot | Address | Proposed name | C prototype | Behaviour | Conf. | Example (n/s) |
|---|---|---|---|---|---|---|
| 49 | 0x06071E68 | camera_follow | `void camera_follow(s32 actor, int smooth)` | Camera runs its follow script with target = actor; smooth = 0 snaps to the actor. | code | X1ASBRK3@0605E7A6(79,1) (301/89) |
| 50 | 0x06071EBC | camera_follow_sobj | `void camera_follow_sobj(s32 id, int smooth)` | Same for a scene object (see 75–82). | code | unused |
| 59 | 0x0607233C | camera_follow_obj | `void camera_follow_obj(Obj *o, int smooth)` | Same for a raw object. | code | X1RYUTA@06060EFE (2/1) |
| 51 | 0x06071F2C | camera_set_speed | `void camera_set_speed(fix speed, fix accel)` | camera +52/+56. | code | X1ASBRK3@0605EE7E(0x20000,0x10000) (133/50) |
| 52 | 0x06071F3C | camera_reset_speed | `void camera_reset_speed(void)` | Restores the values saved at cutscene start. | code | X1BTL303@0605ECB6 (1/1) |
| 53 | 0x06071F5C | camera_move | `void camera_move(fix x, fix y, fix z, int glide)` | Stops the camera script; −1 keeps a coordinate; glide = 0 snaps, 1 starts a move (X005 slot 4). | code | X1BARRIE@0605E6C6(0x3F00000,−1,0x2700000,0) (410/98) |
| 54 | 0x06071FEC | camera_wait | `void camera_wait(void)` | blocks until the camera arrives (X005 slot 20). | code | X1ASBRK3@0605EEC0 (279/70) |
| 55 | 0x06072008 | camera_obj | `Obj *camera_obj(void)` | Returns the camera object (for slots 66–69). | code | X1ASBRK3@0605EDA4 (196/78) |
| 56 | 0x06072014 | camera_rotate | `void camera_rotate(fix d_pitch, fix d_yaw, int frames, s8 mode)` | async: rotates the view angles by the given degrees (16.16: 0x5A0000 = 90°) over `frames`, speeding up for the first half and slowing down for the second, with a per-frame task (0x06072110); mode 1 also rolls the view with the yaw's speed and marks X006's sky to be redrawn. | code | X1ASBRK3@0605EEAA(0,−200°,200,0) (72/25) |
| 57 | 0x06072274 | camera_wait_rotate | `void camera_wait_rotate(void)` | blocks until the rotation ends (≤150 frames). | code | X1DST_C@0605E5A4 (2/1) |
| 58 | 0x060722B0 | camera_yaw_to | `void camera_yaw_to(fix deg, int frames)` | Turns the yaw to an absolute angle (0, 90°, 180°, 270° …) by the shortest way (slot 56). | code | X1ASBRK3@0605F304(0x140000,40) (113/41) |
| 61 | 0x060725C0 | camrig_start | `void camrig_start(void)` | Starts a per-frame task that aims the camera from an "eye" object at a "target" object. | code | X1AHIRU@06060592 (176/131) |
| 62 | 0x0607260C | camrig_bind | `void camrig_bind(Obj *eye, Obj *target, int init)` | Sets the two objects; init = 1 places them at the current camera eye (0x06023AE0) and target (0x06023AD0). Then move them with slots 66–69. | code | X1AHIRU@0606059C(eye,tgt,0) (284/130) |
| 63 | 0x0607268C | camrig_stop | `void camrig_stop(void)` | Stops the task. | code | X1AHIRU@060605F6 (164/129) |
| 64 / 65 | 0x060726A4 / 0x060726B0 | camrig_hold / camrig_release | `void (void)` | Flag 0x060776A4 = 1 / 0: while set, the objects copy the camera instead of driving it. | code | X1BORO@0605F3D4 (37/17, 33/17) |

### Screen colour, waits

| Slot | Address | Proposed name | C prototype | Behaviour | Conf. | Example (n/s) |
|---|---|---|---|---|---|---|
| 0 | 0x0607053C | wait | `void wait(int frames)` | 1ST 0x060111C0 (wait n frames) unless the skip flag (0x06023AF8) is set. Values 10, 20, 30, 15, 60… | code | X1ASBRK3@0605F5FA(60) (5680/147) |
| 71 | 0x0607141C | fade_color | `void fade_color(s16 r, s16 g, s16 b)` | Colour-offset fade toward (r,g,b) (−255..255) with the default mask/length (0x06023AF0/0x06023AF4) via 1ST 0x0601417C (fade_start); async, wait with 1ST 0x06014090. (0,0,0) normal, (255,255,255) white, (31,31,31), negatives darken. | code | X1DESUTO@0605FAF6(64,−32,0) (202/42) |
| 70 | 0x060713F4 | fade_color_ex | `void fade_color_ex(u32 mask, int frames, s16 r, s16 g, s16 b /*stack*/)` | Same with explicit mask and length (fade_color passes 0x06023AF0 / 0x06023AF4). The fade tables in 1ST: fade in 0x06021958 (999, 999, 999 = the base), to black 0x0602195E (−255 ×3), to white 0x06021964 (255 ×3). | code | unused (SDK screen_tint) |
| 74 | 0x06071494 | flash_wait | `void flash_wait(void)` | blocks until the slot-73 colour sequence ends (*(0x06021944), the sequence pointer, is 0). Ordinary fades are waited for with 1ST 0x06014090. | code | X1BTL305@0605F17E (7/2) |
| 73 | 0x06071460 | flash | `void flash(int speed)` | Sets a step in the colour sequence table 0x06075CC8 (speed/4 + 1) and starts it (1ST 0x060141A4): a flash. | code (partial) | X1BTL305@0605F126(1) (11/4) |
| 72 | 0x0607144C | set_color_base | `void set_color_base(s16 r, s16 g, s16 b)` | The fade-in target: writes the colour at 0x0602194C. 1ST's fade_start (0x060140D0) takes 999 in a channel as this base, and fade in (0x06014260) fades to (999, 999, 999), so a room set to a colour fades in to it. x022_begin (every cutscene_begin) and a 1ST init (0x06010B4C) set (0, 0, 0). | code | unused (SDK screen_tint) |

### Set-up and loading (mostly internal)

| Slot | Address | Proposed name | C prototype | Behaviour | Conf. | Example (n/s) |
|---|---|---|---|---|---|---|
| 1 | 0x0607055C | x022_begin | `void x022_begin(void)` | Run by X002 slot 68: clears flag 0x138 (if it was clear: 1ST 0x060120D8, 0x06011F7C and clears flag 0x107), sets flag 0x116, fade block (mask 115, 30 frames, skip 0), resets portraits (slot 97), saves the camera object/script/speeds, starts task 0x06070504, clears flag 0x132, slot 72(0,0,0), copies the view angles. | code | not called by scenes |
| 2 | 0x060706A8 | x022_end | `void x022_end(void)` | Run by X002 slot 69: stops the task, clears flag 0x10D, closes portraits, restores the camera, clears flag 0x116, marks the face cache 0x060B9000 empty, X003 slot 24. | code | not called by scenes |
| 3 | 0x06070740 | load_file | `void load_file(u32 file_id)` | 1ST 0x060124BC(id, 0). | code | unused |
| 4 | 0x06071D78 | load_char_sprites | `void load_char_sprites(const u16 *list, void *dest)` | List of {char id, variant} pairs ended by −1: loads each character's sprite set (table 0x06075EE0, 60 × 28 bytes, row chosen by X002 slot 37(char) and variant & 1) to low RAM at dest (0x2D0000, 0x245000…), with a bounds check (debug message on overflow). | code | X1AS_MEE@0605E15C(0x06061948,0x240000) (144/78) |
| 5 | 0x06070754 | load_sprite_sheet | `void load_sprite_sheet(u32 file_id)` | Loads the file to 0x00210000 (1ST 0x060124F4) and registers sheets at 0x002E8000 and 0x00210000 (X005 slot 9). | code | unused |
| 6 / 7 | 0x06070788 / 0x0607079C | – | `void (void)` | X002 slot 1(11) / X002 slot 1(12) (+ re-register sheets). | code | X1MAYA2 (1 each) |
| 10 | 0x060708B8 | set_talk | `void (TalkEntry *t)` | *(0x06023AB0) = t: the current talk table (X008 reads it on every A press). HQs, inns and bars switch tables by story stage with it; the header's slot 1 table is only the first (S1 X1JIN01's is empty). The port renumbers every table passed here (`port_scenes.talk_tables`). | code | X1ASPI_H@0605E32C(0x060622B0) (27/23) |
| 15, 60, 85 | – | – | – | `rts` (empty). | code | – |
| 97 | 0x06072CA8 | portraits_reset | `void (void)` | Clears the portrait tables (slot 1; the face tester). | code | internal |


## X012: the battle library battle scripts call (S3, 0x06070000)

Static analysis, 12 Oct 2026. Shining Force III Scenario 3 (GS-9203 V1.001). X012 is file 0x1CE. It is loaded at
0x06070000 for the whole battle and has 75 jump-table slots (slot k at 0x06070000 + 12k; slot 5 is a data entry).
The confidence column uses these values: `code` means read in the disassembly, `usage` means inferred from call
sites, and `guess` means not confirmed. "gist" means the body was skimmed rather than fully traced.

### 1. First: almost none of the census's "X012" calls are X012 calls

The census attributed overlay context through X002 slot 68/69 only. Battle scenes also load X022 in two other ways:

- **X007 export 17 (0x060545CC → 0x060569F8), "begin battle cutscene".** It hides the battle UI and objects and builds
  a cutscene camera object (0x0605DC8C). It calls scene stub 16 (0x0605E0C0) and then X002 slot 68, which loads
  X022 because flag 0x103 is set. Battle intros use it: the init stub 4 runs the intro, for example
  X1BTL305 0x0605E294 → 0x0605E584. Seven scenes call it.
- **Direct loads.** 1ST `gfs_load(0x1D7, 0)` loads X022 (17 sites) and `gfs_load(0x1CE, 0)` loads X012 (7 sites).
  The intros end with `gfs_load(0x1CE,0)` and then X002 slot 69.

`census2.py` adds these switches, and `census3.py` then marks the functions that call wait(n) or say(actor, 128)
as cutscene code. With both, the battle-scene calls into 0x06070000 split as follows:

| | original census | corrected |
|---|---|---|
| X022 context | 3,777 | **5,291** |
| X012 context | 1,294 | **176** |
| unknown | 495 | 99 (61 of them X012-like: AI hooks, after-action code) |

So the counts in the task (slot 0 ×259, 36 ×157, 28 ×146, 19 ×143, 40 ×116, 42 ×101 …) are X022 calls:
wait, actor_set_anim, actor_get, say, actor_bounce, actor_face, and so on. The real X012 traffic from scenes is
small, and it is nearly all AI and battle control:

| slot | real X012 calls (known + likely) | | slot | real X012 calls |
|---|---|---|---|---|
| 54 occ_clear | 21 + 2 | | 1 range_clear | 10 + 1 |
| 37 set AI mode | 20 + 3 | | 74 block hostiles | 10 |
| 56 occ_get | 19 + 3 | | 2 / 3 range cell clear/set | 8+2 / 2+5 |
| 55 occ_build | 14 + 1 | | 25 move unit to group | 7 |
| 44 slot param | 4 + 33 | | 34 slot flags | 7 + 2 |
| 33 region check | 7 + 6 | | 52 move range | 6 |
| 43 point in triangle | 7 + 1 | | 39 AI approach/attack | 5 |
| 62 AI points | 7 | | 11 terrain | 4 |
| singles | 18, 20, 35*, 45, 49, 51, 58, 59, 61, 64, 65, 66, 67, 68, 73 ×2 | | | |

(\*) Slot 35 has one call, and it is probably a scene bug. X1BTL308@0605E284 calls 0x060701A4(0x94, 0x10000000,
0x10000000): that is X022 actor_set_pos (move the actor off-screen). But the cutscene helper it just called
(0x06061930) has already reloaded X012 (begin 0x06061A1A, end 0x06061B3C). So X012's AI strategy slot 35 runs,
with 0x10000000 as its map pointers. It only runs when unit 0x94 is dead but still flagged on the field; this was
not tested.

The unknown-context calls of slots 28 (×20, X1BTL330–339 0x0605ECD0, a per-frame task reading obj+12/+20) and 62
(×18, args (?,?,0)) match X022 actor_get and camrig_bind. They are cutscene code reached through task or function
pointers.

### 2. X012 slot k is not X022 slot k

X012's low slots have nothing in common with X022's. X022 is the actor/camera/text library. X012 holds map grids,
pathfinding, targeting, AI and deployment. **No X012 slot shows text, moves the camera, fades or waits on a
timer.** The battle loop (X007) and the scene's own hooks run unit animation, not X012.

| slot | X022 (cutscene) | X012 (battle) |
|---|---|---|
| 0 | wait(frames) | movement-cost flood fill (x, y, mp, attr, out, mode) |
| 1 / 2 | x022_begin / x022_end | clear 64×64 range map / clear one cell |
| 3 / 4 | load_file / load_char_sprites | set range cell / range map from cost map |
| 8 | cutscene_start(actor table) | **battle deployment** (X007 only) |
| 11 | join_force | map terrain nibble |
| 16, 18, 19 | portrait_preload, say_keep, say | weapon targets, spell targets, item targets |
| 28–35 | actor_get … actor_set_pos | pathfinding (23/28–31), region test (33), slot flags (34), AI strategy (35) |
| 36–44 | anim, face, turn | placement-slot AI data: triggers, mode, masks, point-in-triangle, slot param |
| 49–59 | camera | AI strategies, occupancy map, weapon range |
| 62–69 | camera rig, obj moves | AI points, move range, home table, region mask, target candidates |
| 70–74 | fades, flash | monster init, clear status, tile free, block hostiles |

**Context rules for the SDK:**

- In a battle, an X022 call outside a cutscene bracket runs the X012 function in the same slot. That usually means
  wild pointer writes (the X1BTL308 case above). The SDK should make the two libraries different C types or headers.
- To talk or animate during a battle, open a bracket with X007 export 17 (battle-aware: hides the HUD and calls
  stub 16), or with X002 slot 68. Close it with X002 slot 69, which reloads X012 when flag 0x103 is set.
- X012 calls are valid anywhere in battle outside the bracket. That covers every header stub except the intro part
  of stub 4, and every AI hook stub (§4).
- X012 calls are never valid in towns, and in battle they are not valid inside a bracket.
- X033 (0x06078000) overlaps X012's upper half, so it can only be used inside a bracket.

### 3. Data the exports work on

- **Unit record** (X002 slot 11, 0xB0 bytes). X012 reaches the fields through 0x0607AE34(unit, off), which returns
  `&rec[0x80+off]`; it has a byte getter (0x0607AE64), a signed word getter (0x0607AE78) and a long getter
  (0x0607AEB4).
  - **+0x74 u32 AI word** (set at deploy and by slot 25):
    - bits 0–3: AI mode (slot 37). Modes 0–3 select order set m (slot +35+3m); 15 is the default (attack the
      nearest).
    - bits 4 and 5: their setters (0x06073D04, 0x06073D5C) OR the value in and then clear the bit, so they can't
      be set (a bug in the original).
    - bits 8–11: mask of fired region triggers (slots 41, 42, 68).
    - bits 12–14: an AI counter (0x06078858 steps it; past 5 it restarts at 0 for kinds 3 and 5, else at 7).
    - bit 15 and bits 16–17: further AI fields (bits 16–17 index the table's points for target bytes 192–224).
    - bits 24–31: written by slot 72; 0xFF at deploy (AI target/state, `guess`).
  - +0x88: movement points.
  - +0x2C: equipment list (slot 59).
  - +0x9B..+0xA9: status bytes (slot 71).
  - +0xA5: "skip next turn".
- **Placement slot**: 52 bytes, found by 0x06075818(unit) for the active table (see `BATTLE_TABLES.md` §1).
  - +2/+4: home position.
  - +15: initial AI mode.
  - +16: bit 0x10 = boss.
  - +19..+34: 4 triggers {cond/region, action|flags, param, next mode}.
  - +35..+46: orders.
  - +48: u16 flags (slot 34).
  - +50: s16 param (slot 44).
- **Grids are 64×64, indexed y*64+x.**
  - 0x060B6000: u16 attribute map, passed as `attr`. Low nibble = terrain type (slot 11), high byte = height
    (slot 12), bit 0x80 = blocked (slot 74 sets it).
  - 0x060B9000: u8 range/highlight map, passed as `range` (slots 1–4, 6, 7, 13–15).
  - 0x060BA000: u16 movement-cost map, passed as `cost` (slots 0 and 6).
  - *(0x0607B9F0): u8 occupancy map, unit id or 0xFF (slots 54–56).
  - 0x0607BB00: path work buffer.
  - 0x060C8000: turn-order list (slot 24).
- **Globals.**
  - 0x0607BAE8/0x0607BAEC: two AI points {s16 x, s16 y}, AI target bytes 0 and 1 (slot 62).
  - 0x0607FF30: the next monster unit id at deploy.
  - 0x0607BAE0: "range already computed" state.
- **AI decision signature** shared by slots 22, 32, 35, 39, 45, 48–51, 53, 60, 61, 63 and the scene AI hooks:
  `int f(s16 unit, u16 *cost, u16 *attr, AiAction *act, void *turnctx, int mode)` (the last two on the stack).
  - It returns 1 when it has chosen an action.
  - `act->cmd` (s16 +0): 99 = wait/end; others seen 4, 10.
  - `act->tgt` (s16 +8): -1 = none.
  - X007 calls slot 22 with (unit, 0x060BA000, 0x060B6000, act, local).
  - Example: the X1BTL311 stub-19 hook at 0x0606144C calls slot 39 with mode 2, and otherwise sets cmd 99.

### 4. Scene hook stubs X012 calls (the SDK must supply them; default `return 0`)

| stub (addr) | called from (X012) | role |
|---|---|---|
| 19 (0x0605E0E4) | 0x060787A0 | per-unit AI override `(unit, cost, attr, act, ctx)`; 1 = handled. X1BTL311 0x0606144C |
| 20 (0x0605E0F0), 34 (0x0605E198) | the monsters' action slots 0x06077EB4 (kinds 3 and 5) | custom strategies (20: boss specials; 34: status spells), AI signature; 1 = acted |
| 22 (0x0605E108) | slot 24 | arrival kinds 4 and 5 `(unit, slot, cost, attr)`: 0 not now, else the placement size |
| 25 (0x0605E12C) | slot 10, 0x06076058 | placement filter `(unit, x, y)`; 1 = allowed |
| 26, 27 | slot 8 | before deployment (0 = skip the default) / after deployment |
| 29 (0x0605E15C), 30 (0x0605E168) | range collector 0x06071AEC, slot 18 | targeting overrides (-1 = default): 29 `(unit, x, y, h, far, near, list, range, type, attr)`, 30 `(unit, area, out, type, attr)` |
| 31 (0x0605E174) | slot 24 | round hook `(turnlist, cost, attr)`; nonzero aborts |
| 33 (0x0605E18C) | 0x060780DE | AI strategy |
| 35 (0x0605E1A4) | slots 52, 6 and 0x060737E0 / 0x06073868 (phase 1 before, 0 after) | move-range hook `(unit, attr, phase)` |
| 36 (0x0605E1B0), 39 (0x0605E1D4) | 0x06079988, 0x060782DC | 36 adjusts the AI's target scores `(unit, cands, scores, n, cost)`; 39 ranks a tied target `(unit, target)`, a byte, the lowest kept (r4–r5 in every S3 battle) |
| 37 (0x0605E1BC), 40 (0x0605E1E0) | slot 65, 0x06077258 | 37 a unit's terrain costs `(unit, table)` (receives the cost table 0x0607FF10); 40 a score bonus `(attacker, victim)`, a byte (r4–r5 in every S3 battle) |
| 41 (0x0605E1EC) | 0x060747EC | unit-list override `(out, side, front)`; -1 = default (reads r4–r6 at most in every S3 battle) |
| 43 (0x0605E204), 44 (0x0605E210) | 0x06075C1C, 0x06075818 | monster → alternate slot; unit-id remap (identity in most scenes) |

In S3 battle files, stubs 37–40, 42 and 44 point at shared helper code compiled into each scene; for example,
X1BTL303 0x06061FB0 uses slots 1, 54, 55, 56, 2 and 3.

### 5. Export table

Types: `s16 unit` = unit id (0–59 characters, 0x80–0xBB monsters). `fix` = 16.16 fixed point. Grids are as in §3.
X012 has no coordinate arguments in fixed point: map coordinates are cells (0–63).

#### Battle control (what battle scripts call)

| slot | address | proposed name | C prototype | behaviour | conf | example |
|---|---|---|---|---|---|---|
| 25 | 0x06075D0C | unit_move_to_group | `int unit_move_to_group(s16 unit, u8 group, s16 spawnsel)` | Moves a unit to table `group` (1–4). A monster (side ≠ 0) first gets its slot in that table (its own, or the table's -3 slot, 0x06075C1C; none → 0), its AI word reset to the slot's mode (+15) and its region mask (slot 68); more than 60 live monsters → 0. Then the first of the table's spawn points (count +8, cells +0xEFA) that `spawnsel` accepts (> 0: the flag byte's low nibble equals it, or bit 5 set; then bit 6 for side 0, bit 7 for others; ≤ 0 = any) and no other unit holds (slot 58): +0x7C/+0x7E (+0x7D = 0), +0x98 = group, +0x99 = 1, +0xA5 = 1, returns 1. 0 if no point or no spawn table. Synchronous, no map object; scenes follow it with X007 export 16 (appear effect). This also brings in reserves. | code (decomp) | X1BTL303@0605E3F2 |
| 37 | 0x06073CB0 | unit_set_ai_mode | `void unit_set_ai_mode(s16 unit, int mode)` | +0x74 low nibble = mode (0–3 order sets, 15 default). Seen with 1, 15, 0, 2. | code | X1BTL301@060621A6 (unit, 1) |
| 62 | 0x060707F4 | ai_set_point | `void ai_set_point(int k, s16 x, s16 y)` | The global AI point k (0/1) at 0x0607BAE8+4k; AI target bytes 0/1 refer to it. | code | X1BTL311@060618E4 |
| 44 | 0x06075EEC | unit_slot_param | `s16 unit_slot_param(s16 unit)` | Placement slot +50 (0 if no slot). The AI uses it as a target unit (target byte 2). S3 battle scripts use it as a per-monster **event flag** set when the unit dies (X1BTL301 0x0605E410: dead monsters with record id 95 → set flag). | code | X1BTL301@0605E43C |
| 34 | 0x06075ECC | unit_slot_flags | `u16 unit_slot_flags(s16 unit)` | Placement slot +48 (0 if none). Scripts test 0x40 (inert, not counted for victory) when counting live enemies. X007 also calls it. | code | X1BTL308@0605E2CA |
| 33 | 0x06076130 | region_check | `int region_check(int region, s16 *ally_ids, s16 *ally_n, s16 *other_ids, s16 *other_n /*stack*/)` | Region `region` of the active table (+0xA9A + 18 region: kind byte 3 a triangle, anything else a quad tested as the triangles 1-2-4 and 3-2-4; a unit on an edge is inside). Returns 1 if a live side-0 unit stands in it (guests, code-91 slots, left out while flag 0x139 is set); region -1 or ≥ the count (+2) → 0. The counts are cleared first; the lists get the side-0 units (r5, r6) and, when r7 ≠ 0, the live units of sides 1, 4, 5 and 6 (r7, stack). | code (decomp) | X1BTL316@060611B8 (3,0,0,0) |
| 43 | 0x0607653C | point_in_triangle | `int point_in_triangle(s16 px, s16 py, s16 x1, s16 y1, s16 x2 /*stack*/, s16 y2, s16 x3, s16 y3)` | Cell-coordinate point test used by regions: per edge, the point on the third corner's side (0x06076654 follows the line along its longer axis); a point on an edge counts. | code (decomp) | X1BTL304@060628C8 |
| 73 | 0x060753FC | tile_is_free | `int tile_is_free(s16 x, s16 y)` | 1 if no live unit of the current front stands on (x,y): the force members on it (X002 slot 20 mode 3), then monsters 0x80–0xBB. Large units count only their own cell here (slot 58 counts a 3×3 unit's nine). | code (decomp) | X1BTL308@06060D28 (35,38) |
| 11 | 0x06074388 | map_terrain | `int map_terrain(const u16 *attr, s16 x, s16 y)` | attr[y*64+x] & 15. X013 uses it too. X1BTL319 tests 2/4/7 on 0x060B6000 to set flags. | code | X1BTL319@0606117A |
| 12 | 0x06074370 | map_height | `int map_height(const u16 *attr, s16 x, s16 y)` | High byte of the attr cell (height). | code | – |
| 57 | 0x06075A7C | unit_is_boss | `int unit_is_boss(s16 unit)` | Side ≠ 0 and slot+16 & 0x10. X007 also calls it. | code | – |
| 27 | 0x06075A3C | find_boss | `s16 find_boss(void)` | The first monster 0x80–0xBB with unit_is_boss, else 0x80. | code | – |
| 46 | 0x060757FC | unit_has_slot | `int unit_has_slot(s16 unit)` | 1 if the unit has a placement slot in the active table. | code | – |
| 66 | 0x06075AC0 | unit_home_table | `int unit_home_table(s16 unit)` | Table 1–4 the unit was placed from (0x5B guests by char id); -1 if none. | code | X1BTL317@060628C4 |
| 67 | 0x06075B6C | table_first_monster | `s16 table_first_monster(int table)` | 0x80 + the monsters of the tables before `table` (0x5B slots excluded). | code | X1BTL317@060628CC |
| 68 | 0x06076E30 | unit_update_region_mask | `u32 *unit_update_region_mask(s16 unit)` | For each set slot trigger with a region condition (bit 7 clear) whose region flag is set (0x06076F10, slot 26's flags) sets that bit of +0x74 bits 8–11 (slot 42). | code (decomp) | X1BTL317@06062A14 |
| 40 | 0x06076EC4 | unit_has_held_triggers | `int unit_has_held_triggers(s16 unit)` | 1 if a set trigger's condition has bit 7 **set**: a region trigger that holds only while a unit is inside it (0x06076740 clears it on leaving; bit 7 clear fires once). | code (decomp) | – |
| 36 | 0x06073F0C | ai_trigger_action | `int ai_trigger_action(s16 unit, int k)` | slot+20+4k & 15. | code | – |
| 38 | 0x06073F30 | ai_trigger_param | `int ai_trigger_param(s16 unit, int k)` | slot+21+4k. | code | – |
| 41 | 0x06073D98 | unit_get_trigger_mask | `int unit_get_trigger_mask(s16 unit)` | +0x74 bits 8–11. | code | – |
| 42 | 0x06073DB0 | unit_set_trigger_mask | `void unit_set_trigger_mask(s16 unit, int m)` | Sets +0x74 bits 8–11. | code | – |
| 72 | 0x06073E64 | unit_set_ai_byte3 | `void unit_set_ai_byte3(s16 unit, int v)` | +0x74 bits 24–31 (0xFF at deploy; set by the AI strategies after choosing a move). | code (meaning guess) | – |
| 71 | 0x0607595C | unit_clear_status | `void unit_clear_status(s16 unit)` | Zeroes +0x9B..+0xA4 and +0xA6..+0xA9 (status effects); +0xA5 is kept. | code | – |
| 70 | 0x0607534C | monster_init | `void monster_init(s16 unit, int monster_id)` | Clears the 0xB0 record and copies the first 75 bytes of monster row *0x060A0000 + id×76 (X019/X045) to +0x10; +0 = 6, +0x78 = id, +0xAF = 0xFF. Units < 0x80 are ignored. Used by deployment. | code (decomp) | – |
| 69 | 0x06074920 | list_candidates | `int list_candidates(s16 unit, s16 *out, int mode)` | Live, on-field units of the current front by side (0x060747EC per side, which stub 41 can override): mode 2 = the sides this unit attacks (every side but its own, side 3 and those in the scene's P+0x0C mask for its side), otherwise its own side plus those in the P+0x10 mask. Charm (+0xA4) swaps the two (2 → 1, anything else → 2); Confuse (+0x9F) or berserk (+0xA8) lists every side but 3. Returns the count; each side's list is -1 terminated. | code (decomp) | – |

#### Engine-side battle flow (called by X007, rarely useful to scripts)

| slot | address | proposed name | C prototype | behaviour | conf | example |
|---|---|---|---|---|---|---|
| 8 | 0x06074BF8 | battle_deploy | `int battle_deploy(void)` | Unless the scene's stub 26 returns 0: the next monster id (0x0607FF30) = 0x80, characters 0–59 off the field (+0x98, +0x99 0, +0xAF 0xFF), then each table 1–4 that exists: its force members (0x06074CD0), its monsters and guests (0x06074EC0: records from the monster rows, worn items' row +6/+7 taken off attack and defence, raised by the difficulty flags 0x11D/0x11C; +0x98 the table, + 0x80 for arrival kinds above 1, which aren't on the field yet), X019's two passes (0x060A000C, 0x060A0018); then stub 27, whose result is returned. Called by X007 once after stub 4. The census's 7 "slot 8" sites are X022 cutscene_start. | code (decomp) | X007 0x0605A288 |
| 9 | 0x060759EC | battle_tables_mask | `u8 battle_tables_mask(void)` | Bit k set for each non-null table k = 1–4. | code | – |
| 24 | 0x06076968 | round_begin | `int round_begin(s16 *list /*0x060C8000*/, u16 *cost, u16 *attr)` | The reinforcements at a round's start (flag 0x247 set meanwhile): slot 26, a frame's wait, the scene's stub 31 (nonzero: returned at once); AI points 0 and 1 to the leader's cell. Each monster of the active table with a slot, by its arrival kind (slot byte 13 & 0x7F): 1 a fallen monster whose countdown (record +0, 6 at placement) runs out while it has returned fewer times (+0x47 bits 0–1) than slot byte 18 allows; 2 one not on the field yet (+0x98 above 4) once its region triggers fire; 3 like 1 on the field, like 2 off it; 4 and 5 when stub 22 gives a placement size. Once one arrives only its slot group (+10) follows. Each is placed by slot 10 and listed (−1 ended). Returns the group (−1 for none), 0 when nobody arrived. | code (decomp) | – |
| 26 | 0x06076D90 | region_triggers_round | `int region_triggers_round(void)` | For each region of the active table with a live side-0 unit in it (slot 33) sets flag 0x200 + k (group 2: 0x210, 3: 0x250, 4: 0x260; game state +0x101; 0x06076F10). Battle 90 skips it once game state +0x11F bit 0 is set. Returns 1 (0 without a table). | code (decomp) | – |
| 22 | 0x06070384 | ai_decide | `int ai_decide(s16 unit, u16 *cost, u16 *attr, AiAction *act, void *ctx)` | A unit's AI turn (flag 0x13B cleared first). A unit with +0x97, triggers and no slot flag 4: fired region triggers switch its mode (0x060768D0); with trigger 0 set and none fired yet, action 1 takes the mode its param names, else a held region trigger the slot's mode byte 15 (neither: the turn ends), and the unit approaches its target (slot 39; failing, the turn ends). A monster counts its turns (record +1); with +0x98 4, its first turn and +0x45 bit 0 the turn ends. Then the mode after a kill, the AI points (0x06070688) and its class's strategies (0x06077DA8); with no plan act and ctx are reset, and a confused unit (+0x9F) does command 4 with random(5) (+10 with +0x97, +5 for +0x0F 2). Returns 0, or 10 when the turn ends (act cmd 99). | code (decomp) | X007 |
| 10 | 0x060755A0 | unit_place | `int unit_place(s16 unit, u16 *cost, u16 *attr, s16 size)` | A unit placed from its slot (none: 0). Slot byte 13 bit 7: near its mode's target (byte 14 >> 5; battle 99 the slot's cell), with its move range there (0x4000 points), a random free cell within size (flag 0x13A) or the best cell up to 25 away (slot 64, near = size; 0 in battle 90) that stub 25 allows. Otherwise, or when none, the slot's cell if free (slot 73), else 0. Sets the cell, facing, AI word (slot byte 15 & 15), AI counter (6 for weights row 5, random(6) for row 3), stats, +0x98 its table, +0x99 1, AI byte 3 0xFF. Returns 1. | code (decomp) | slot 24 |
| 5 | 0x0607FF10 (data) | – | – | A data entry: the address of X012's BSS move-cost table (built by 0x06070844, passed to stub 37). | code | – |

#### Grids, ranges and paths (AI hooks use these)

| slot | address | proposed name | C prototype | behaviour | conf | example |
|---|---|---|---|---|---|---|
| 0 | 0x06070AD8 | cost_fill | `int cost_fill(s16 x, s16 y, int mp, const u16 *attr, u16 *cost_out /*stack*/, int mode /*stack*/)` | Movement-cost flood fill from (x,y) up to mp (64 per cell of movement): a Dijkstra over a bucket queue; straight steps cost the terrain cost (0x0607FF10, which stub 37 can change) × a height factor (0x0607FB00) >> 13, diagonals ×362/256 and only next to an open straight neighbour. Mode 1 is the flying factors (movement types 5 and 6). 0xFFFF = unreachable; attr bit 0x80 blocks. Returns mp. Only X012 calls it. **Not wait().** Detail: `ENGINE_NOTES.md` "The battle library, X012". | code (decomp) | – |
| 6 | 0x06070F20 | unit_move_range_maps | `int unit_move_range_maps(s16 unit, u8 *range, u16 *cost, const u16 *attr)` | The unit's cost map without slot limits (0x06073740), the cells under a large unit set to cost 0 (+0x45 bit 2: 3×3; bit 5: the radius-2 diamond), then slot 4. X007 calls it with (unit, 0x060B9000, 0x060BA000, 0x060B6000). | code (decomp) | – |
| 52 | 0x060736A0 | unit_move_range | `int unit_move_range(s16 unit, u16 *cost, u16 *attr)` | Stub 35 (phase 1), block hostiles (slot 74), slot 65 from the unit's cell with +0x88 × 64 movement and the slot limits (flags 1), unblock, stub 35 (phase 0; its result is returned). The second argument is the **cost** map. Sets 0x0607BAE0 = 2. | code (decomp) | X1BTL309@0606147C |
| 65 | 0x06073560 | move_range_from | `int move_range_from(s16 unit, s16 x, s16 y, u16 *cost, const u16 *attr /*stack*/, int mp64 /*stack*/, int flags /*stack*/)` | The cost map from a given cell (slot 0). mp is 0 when flags = 1 and the slot has flag 2, or flag 8 while the slot param's event flag is clear; when +0xA9 is set; or for unit 31 in battle 100. Off the map only clears the cost map. The unit's own large-unit cells are unblocked, stub 37 gets the cost table, then slot 0 (mode 1 for movement types 5–6, +0x51). | code (decomp) | X1BTL328@06063434 |
| 74 | 0x06074468 | block_hostiles | `int block_hostiles(u16 *attr, s16 unit, int on)` | Sets (on = 1) or clears the blocked bit on the cells of every unit of the sides the unit is hostile to (all but its own and those in the scene's P+0x0C mask; side 9 always, side 3 too) and on the large monsters' other cells (+0x45 bit 2: 3×3, bit 4: 5×5, bit 5: diamond). Flag 0x246 is set while running; returns X002 slot 14's result. Scenes bracket their own range checks with it. | code (decomp) | X1BTL309@06061472 (attr, 0x84, 1) |
| 1 | 0x06070E3C | range_clear | `void range_clear(u8 *range)` | All 64×64 cells = 0xFF (via slot 2). | code | X1BTL303@06061FFC |
| 2 | 0x06070E84 | range_cell_clear | `void range_cell_clear(u8 *range, s16 x, s16 y)` | range[y*64+x] = 0xFF. | code | X1BTL303@06061D46 (map,26,40) |
| 3 | 0x06070E98 | range_cell_set | `void range_cell_set(u8 *range, s16 x, s16 y)` | range[y*64+x] = 1. | code | X1BTL302@06061132 |
| 4 | 0x06070EAC | range_from_cost | `void range_from_cost(u8 *range, const u16 *cost)` | Clear, then 1 where cost ≠ 0xFFFF. (The census's slot 4 sites are X022 load_char_sprites.) | code | – |
| 54 | 0x06072FBC | occ_clear | `void occ_clear(void)` | Occupancy map *(0x0607B9F0) = 0xFF. | code | X1BTL303@06062002 |
| 55 | 0x06072FF8 | occ_build | `int occ_build(s16 unit, int mode)` | Paints unit ids into the occupancy map: mode 3 = every side except 3 (returns 10); mode 2 = the sides the unit attacks (not its own, 3 or the P+0x0C ones); else its own side plus the P+0x10 ones (battle 101: not side 9 for unit 0x80). Large units (+0x45 bit 2: 3×3, bit 5: diamond) cover more cells. | code (decomp) | X1BTL309@06061454 (u,3) |
| 56 | 0x060731D4 | occ_get | `int occ_get(s16 x, s16 y)` | The unit id at (x,y), or 0xFF (also 0xFF off map). | code | X1BTL309@0606145C (29,43) |
| 23 | 0x0607134C | path_search | `int path_search(s16 x, s16 y, s16 *dirs, const u16 *cost, const u16 *attr /*stack*/)` | Walks back from (x,y) through a cost map (slot 0's) to its start: each step to the neighbour whose cost plus the step onto the current cell equals the current cost, the lowest winning (+x, −x, −y, +y, then diagonals next to an open straight one). Writes the direction codes (0–7) of the steps back, -1 ended; returns the count. -1 = unreachable (dirs[0] = -1) or stuck. | code (decomp) | – |
| 28 | 0x06071130 | unit_path_to | `int unit_path_to(s16 unit, s16 x, s16 y, s16 *xy_out, const u16 *cost /*stack*/, const u16 *attr /*stack*/)` | Waypoints between the unit's cell and (x,y) as (x,y) pairs, -1 -1 ended (a point where the direction changes and the last cell); (-1,-1) = none. | code (decomp) | – |
| 29 | 0x060711B0 | unit_path_to_partial | same as 28 | Every cell along the path (0x06071A18, not waypoints), cut after 1–3 cells (random(140): <50 / <90 / else) and then past any terrain-10 cells. Returns the terrain where it stopped. | code (decomp) | – |
| 30 | 0x060712B8 | path_dirs | `int path_dirs(int unused, s16 x, s16 y, s16 *dirs, const u16 *cost, const u16 *attr)` | Slot 23 into `dirs`, then reversed and turned (0x06071868) into the walking order. | code (decomp) | – |
| 31 | 0x060712FC | path_xy | `int path_xy(s16 x, s16 y, s16 *xy_out, const u16 *cost, const u16 *attr)` | Slot 23 into 0x0607BB00, then converted to waypoints from (x,y). | code (decomp) | – |
| 59 | 0x0607337C | unit_weapon_range | `int unit_weapon_range(s16 unit, s16 *far, s16 *near)` | The first worn item (+0x2C weapon, +0x2E accessory) of item type 2–119: far = row +5 high nibble, near = low nibble (returned). None: 1 and 1 (returns 2). | code (decomp) | X1BTL309@0606117E |
| 13 | 0x06071FA8 | mark_weapon_range | `int mark_weapon_range(s16 unit, s16 *list, u8 *range, const u16 *attr)` | Marks the weapon reach around the unit (the range collector 0x06071AEC: the far diamond less the near−1 one, cells on the map with terrain and within height) and lists the enemies in it into `list` (-1 ended, the unit itself last; may be 0). Returns the count. X007: (u, 0, 0x060B9000, 0x060B6000). | code (decomp) | – |
| 14 | 0x06072088 | mark_spell_range | `int mark_spell_range(s16 unit, int spell, int level, s16 *list, u8 *range /*stack*/, const u16 *attr /*stack*/)` | The same for a spell's reach (its level's range byte) and side type (row byte 0); a heal (row byte 1 = 2) lists the wounded first, lowest HP first. | code (decomp) | – |
| 15 | 0x060721C0 | mark_item_range | `int mark_item_range(s16 unit, int item, s16 *list, u8 *range, const u16 *attr /*stack*/)` | Item → spell (+0x16) and level (+0x17), then slot 14. | code (decomp) | – |
| 7 | 0x06071098 | attack_overlay | `void attack_overlay(s16 unit, u8 *range, const u16 *attr)` | For each reachable cell, marks the weapon reach (slot 17 shapes). | code (gist) | – |
| 17 | 0x0607233C | mark_diamond | `int mark_diamond(s16 x, s16 y, s16 h, s16 radius, int unused, u8 *range /*stack*/, const u16 *attr /*stack*/)` | Marks the radius-0–3 diamond (0x0607B97C: 1/5/13/29 cells {dx, dy, largest height difference}) around (x,y): cells on the map with terrain and within height of h; 0xFF cells become 2. | code (decomp) | – |
| 16 | 0x06072214 | list_adjacent | `int list_adjacent(s16 unit, s16 *out, u8 *range, const u16 *attr)` | The force members (ids ≤ 0x7F) next to the unit (radius 1, its own and allied sides), the unit left out; -1 terminated; returns the count. Not weapon targets (the earlier name). | code (decomp) | – |
| 18 | 0x06072438 | list_spell_targets | `int list_spell_targets(s16 unit, int spell, int level, s16 *out, const u16 *attr /*stack*/)` | The units a spell's area catches around the unit it is aimed at (the level's area byte, row +5 + 4(level−1)): area 4 every unit of that unit's own and allied sides (slot 69; spell type 3, row +0: every side but 3); areas 1–3 the shape table 0x0607B9D8 (one cell, plus, radius-2 diamond) within height, through the occupancy of the same sides. Into out: the aimed-at unit first, -1 ended. Returns the count; area > 4 → 0. Stub 30 can override (-1 = default). | code (decomp) | X1BTL329@06061844 |
| 19 | 0x060722F0 | list_item_targets | `int list_item_targets(s16 unit, int item, s16 *out, const u16 *attr)` | Item's spell (+0x16) and level (+0x17), then slot 18. **Not say().** | code (decomp) | – |
| 20 | 0x0607277C | best_attack_cell | `int best_attack_cell(s16 unit, s16 x, s16 y, s16 far, s16 near /*stack*/, s16 *xo, s16 *yo, const u16 *cost, const u16 *attr)` | The AI's attack position for a target at (x,y): of the far-diamond cells around it not inside the near−1 one (on the map, not terrain 10, within height), the reachable one with the lowest cost that no other unit holds (slot 58), into *xo, *yo (-1 -1 none). Returns its cost, -1 none. | code (decomp) | X1BTL309@060611CA |
| 21 | 0x06072984 | weapon_reach_ring | `int weapon_reach_ring(s16 a, s16 b)` | The radius (near..far of a's weapon, slot 59) at which a's weapon reaches b, by the diamonds and the height difference on 0x060B6000 (not inside the near−1 diamond); a large target (+0x45 bit 2) gives far untested; -1 out of reach. Used by X013 (×3). | code (decomp) | – |
| 47 | 0x06074078 | list_targets_for | `int list_targets_for(s16 unit, int spell /*-1 weapon*/, int level, u16 *cost, const u16 *attr /*stack*/, s16 *out /*stack*/, s16 *costs /*stack*/)` | The units the action could be used on: slot 69's candidates (mode 1 for spell type 2, 3 for type 3, else 2; the unit itself only in mode 1) with an attack position in reach (slot 20) that passes the slot's mode test (0x06079D34); each position's cost into costs when given. Returns the count. | code (decomp) | – |
| 58 | 0x06072C30 | cell_taken | `int cell_taken(s16 unit, s16 x, s16 y, int front)` | 1 if a live unit of any side (0–9) on the front, other than `unit`, stands on (x,y); a 3×3 unit (+0x45 bit 2) on any of its cells. Flag 0x246 is set while each side is listed. | code (decomp) | X1BTL328@06063404 |
| 64 | 0x06072CCC | best_ring_cell | `int best_ring_cell(s16 unit, s16 x, s16 y, s16 far, s16 near /*stack*/, s16 *xo, s16 *yo, const u16 *cost, const u16 *attr)` | Slot 20 over a plain ring (|dx|+|dy| from near to far), not terrain 10, no height test. | code (decomp) | X1BTL328@0606344C |

#### AI strategies (signature from §3)

| slot | address | proposed name | behaviour | conf | example |
|---|---|---|---|---|---|
| 39 | 0x0607A13C | ai_approach_attack | (AI signature, then `int mode`) The target of its mode (none: 0); nothing when slot 63 says it is there (1), else slot 45 toward the target's cell. A unit with +0x45 bit 6 that did nothing tries again with flag 0x13B set. Scene AI hooks call it with mode 2. | code (decomp) | X1BTL311@06061480 |
| 45 | 0x0607A284 | ai_move_and_act | (AI signature, then `s16 tx, s16 ty, s16 ux, s16 uy, int how, int mode`) Walks the path's direction codes (slot 30) from (ux, uy) toward (tx, ty); with no path +0x45 bit 6 gives up, bit 0 moves the order on, else a ring cell around the target (mode params 1–2) or the default target. Slot flag 0x4000 cuts the walk to 1–3 steps (not under flag 0x13B), 0x2000 to 1 while the slot param's flag is clear. At each step (how 0, mode not 2) an attack from it or the two cells beside it (slot 60, level margin 10): found, the path there (slot 28), 1. Else the best cell near the last one reached (slot 20, or 64 for how 2), the path there, slot 63, then an event cell next to it (+0x45 bit 0: act {98, x, y}) or an attack from there (slot 60); none: act cmd 99. how 1 skips the walk. | code (decomp) | X1BTL328@06063216 |
| 63 | 0x06079F74 | ai_target_reached | `int ai_target_reached(s16 unit, s16 x, s16 y, u16 *cost, u16 *attr, int mode)`: has the unit at (x, y) reached its order's target (mode 15: yes). A point when (x, y) is it; a route when it is its current point and none remains; a unit when near it (radius 2); otherwise the slot's mode param picks the test (0x06079D34). Reached: AI bit 15 set and the order moved on (0x0607AB88), 1; else bit 15 cleared, 0. | code (decomp) | – |
| 51 | 0x060781CC | ai_follow_order | With an order (a mode other than 15 whose target isn't 0xFF): slot 39 toward its target, 1 when that acted; a target of points then ends the turn unless the slot has flag 0x800. Otherwise a cell to wander to (0x060782DC: the candidates weighted by closeness and the scene's stub 39 rank; 1–3 cells from one, the move range's best cell there passing the mode's test) and the path there; 0 when none. | code (decomp) | X1BTL331@06060BA6 |
| 32 | 0x0607AC74 | ai_return_home | Slot 53 with mode 1. | code (decomp) | – |
| 53 | 0x0607AC90 | ai_return_home_ex | (AI signature, then `int mode`) On its home table's front: unless already within 4 cells of its slot's cell (+2/+4; 0x0607AD54), slot 45 toward that cell (with the mode); 0 off its home front or when there. | code (decomp) | – |
| 35 | 0x06079520 | ai_strategy_item | The worn items with a spell (0x06077B30 kind 0): each item's targets scored (0x06077470); the first item with the best top score picks its target (0x06079988): act = {3, its worn index, −, n, targets} (flag 0x246 set meanwhile), the attack position (slot 20) and path (slot 28), AI byte 3 the target, 0x0607BAFC its score. 0 when confused (+0x9F) or nothing usable. | code (decomp) | (X1BTL308 bug site) |
| 48 | 0x06078B20 | ai_move_to_attack | The unit's move range (unless made already), the reach of the action in act (0 the weapon, 1 spell act[1] at level act[2], 2 a carried item, 3 a worn one), the attack position for act[4] (slot 20) and the path there (slot 28 into ctx); 0 without one. | code (decomp) | – |
| 49 | 0x06078F10 | ai_strategy_magic | (AI signature, then `int mode`: 0 attack spells at the highest castable level, 1 type-1, others type-2 spells) Each spell's targets scored; of the spells with the best top score, above 14 (a kill) the cheapest at its level, else the strongest, and spell 5 by chance; its target (0x06079988); the level lowered to the lowest that still finishes the target (kept when even level 1 does); act = {1, id, level, n, targets}, position and path, AI byte 3 the target, 0x0607BAFA the score. | code (decomp) | X1BTL329@060613C0 |
| 50 | 0x0607AEC8 | ai_strategy_heal | Its heal spells (kind 2, the highest castable level) and its side's badly hurt units (0x06074B20): per unit and spell the lowest level that brings it to 7/8 of its max HP (else the highest) with a cell passing the mode's test; that unit's plan the spell covering the most badly hurt; of several units the most voted (0x0607B6D4). act = {1, id, level, n, targets}, position and path. 0 when berserk or nothing to heal. | code (decomp) | – |
| 60 | 0x0607751C | ai_attack_from | `int ai_attack_from(s16 unit, s16 x, s16 y, AiAction *act, int unused /*stack*/, const u16 *attr, int margin)`: from (x, y) the first unit in weapon reach whose level is within margin of the unit's (below 0: any; 0x06077CF4) as {0, −, −, 1, that unit}; else castable attack spells, then type-1 spells: the first unit in reach whose level differs by more than margin, as {1, id, level, n, targets}. 0 when confused, berserk, charmed, on side 3 or nothing. | code (decomp) | – |
| 61 | 0x06078D48 | ai_strategy_weapon | The targets in weapon reach scored (0x06077470), the best picked (0x06079988): act = {0, −, −, 1, target, −1}, the attack position (slot 20) and path (slot 28), AI byte 3 the target, 0x0607BAF8 the score. 0 with no target or position. | code (decomp) | X1BTL328@060631B0 |

### 6. Notes for the SDK

- The battle-script API proper is small: the "Battle control" table plus occupancy (54/55/56), ranges (1–3, 52, 74)
  and AI points (62). Everything that looks like "dialogue in battle" is X022 inside a cutscene bracket. That
  belongs in the X022 header together with X007 export 17 (begin battle cutscene) and X002 slots 68/69.
- None of these exports block. Slot 24 is the exception: it waits 1 frame, and only the engine calls it.
- AI hook stubs (19, 20, 33, 34 …) run inside the X007 turn with X012 resident. They must not call X022, wait or
  print text.
- Map coordinates are cells (0–63). Unit ids are as in the census. Monster numbers shift when placement tables
  change.
- Census helpers: `census2.py`/`census3.py` (corrected overlay context, `census3.pkl`), `report2.py 'X012'` /
  `'X012?unk'`, `fn2.py` (tags X012 slot targets), `skim.py`.


## Scene API research: X002, X003, small overlays, 1ST

Shining Force III Scenario 3 (GS-9203 V1.001), static analysis only, 12 Oct 2026.
Confidence: **code** = read in the disassembly; **usage** = inferred from call sites (census of the
168 S3 scene files); **guess**. Examples are `SCENE@PC(r4,r5,r6,r7)` with `?` = not a constant.

### Conventions for a C SDK

- SH-2 GCC ABI: arguments r4–r7, a 5th/6th argument at `@(0,r15)`/`@(4,r15)` at the call, return in
  r0, r8–r14 callee-saved. Scenes always `jsr` the **jump-table stub** (module base + 12·slot), never
  the target, so the SDK should do the same (SF3X hooks targets, not stubs).
  - X002 base 0x0602A000, X003 0x06036800, X024 0x0028C000, X023/X025/X026/X027/X033/X044 0x06078000,
    X017/X032/X035 0x06088000, X039 0x060C0100, X045 0x060A0000.
  - Slot address = base + 12·k (data slots count too). Example: flag_test = `0x0602A090`.
- Overlays are loaded by the scene with 1ST `0x060124BC(file_id, dest)` (asynchronous) and
  `0x060120D8()` (wait), or `0x060124F4` (load and wait). Ids: X017 0x1D3, X023 0x1D8, X024 0x1D9,
  X025 0x1DA, X026 0x1DB, X027 0x1DC, X032 0x1DE, X033 0x1DF, X039 0x1E1, X045 0x1E3.
  Which overlay a census slot belongs to (per scene): see the X023/X025/X026/X027/X033 section.
- Game state: `*(u32*)0x0602A054` (X002 data slot 7) = 0x06030C50.

#### Game-state fields used by scenes (additions to ENGINE_NOTES)

| Offset | Meaning | Conf. |
|---|---|---|
| +0x04 (u32) | play time in frames (save pack copies 0x060214CC, cap 0x0CDFE5C4) | code |
| **+0x0C (s32)** | **gold**. No X002 function: scenes add and clamp to 0..999,999 themselves (X1ASPI_C 0x0605E06C); the church gold window prints it | code |
| +0x10 / +0x12 (u16) | scene / entry (written by warp resolve, slot 2) | code |
| +0x14 (u16) | save-point scene: churches copy +0x10 here before saving (X1ASPI_C 0x0605E226) | code |
| +0x18 | battle id | doc |
| +0xF4 (&3) | index for X002 slot 6's per-chapter file table 0x060303CC | code |
| +0x100 / +0x101 / +0x102 | leader / scenario / active force (slot 83 sets all three) | code |

#### Character record fields used by these exports

| Offset | Meaning | Conf. |
|---|---|---|
| +0x2C / +0x2E (u16) | equipped weapon / accessory item word | code |
| +0x30..+0x37 (u16 ×4) | inventory; item word bits 0–8 = item id, 0x4000 = flag set/cleared by slots 47/48 (probably "broken") | code / guess |
| +0x5A..+0x5D | allowed weapon types (slots 42, 64) | code |
| +0x62.. (4 × 4 bytes) | weapon-skill entries {type, level, …} (slot 53, stat recompute) | code |
| +0x82 / +0x84 | current HP / MP (slots 55/56, 65) | code |
| +0x9B..+0xAF | status effects, cleared by slot 65 | code |

Item table 0x0602D54C, 24 bytes per item (≤ 0x1FF): +0 u16 price, +2 type (type/10: 0 = not
equipment, 1–9 = weapon, ≥10 = accessory, slot 66), +3 flags (0x10 rare: counted by "deals", slot 50),
+4 equip restrictions (1 promoted, 2 second promotion, 4/8/16 special checks), +6/+7 AT/DF bonus,
+22 spell/use byte (slot 49).

### X002 (game state, base 0x0602A000)

Census counts are calls from scene files. Slots with no count are not called by scenes but are listed
when they are useful for an SDK.

| Slot | Target | Proposed name | C prototype | Behaviour | Conf. | Example |
|---|---|---|---|---|---|---|
| 0 | 0602C7E4 | (engine main loop) | – | not for scenes | guess | – |
| 1 (41) | 0602CE78 | scene_load_files | `int scene_load_files(int mode)` | Loads files of the **current** scene row (game state +0x10): 0 prefetch X1/X5/CHR (dest 0) and set flag 0x107; 1 prefetch MPD; **2 MPD (row+10) → 0x00290000**; 3 X1 → 0x0605E000, X5 → 0x00200000, CHR → 0x00210000 (skipped when already resident), set flag 0x107; 11 prefetch CHR; **12 CHR → 0x00210000**; **93 X5 → 0x00200000** (reload the text bank after an overlay used 0x200000); 99 file 0xE5 → 0x002D0000. Queued loads: follow with 1ST 060120D8. Returns 0 | code | X1ASPI_H@0605E0F2(93) |
| 2 | 0602C6F8 | warp_resolve | `int warp_resolve(int exit_id)` | Looks the exit up in the scene's warp table (header +0x18), writes +0x10/+0x12, returns the scene or 999. 0x309 = scene 1 entry 2 | code | – |
| 3 (13) | 0602D120 | play_scene_music | `void play_scene_music(void)` | sound_cmd(scene row +8) then the sound pump 0x0601293C | code | X1ASBRK3@0605F1A8 |
| 4 | 0602D02C | prefetch_mpd | `void (void)` | prefetches the row's MPD and file 0xE5 | code | – |
| 6 (1) | 0602D068 | chapter_file_id | `int (void)` | `*(0x060303CC + 4·(gs+0xF4 & 3))`, a file id X002 loads to 0x2E0000 | code | X1OPMOV@0605E22A |
| 7 | data | game_state ptr | `*(u32*)0x0602A054` = 0x06030C50 | | code | |
| 8 | data | system bytes | 0x0602D38C; +12 = 99 at boot, X032 tests it (save slot in use?) | | guess | |
| 9 | data | field state | 0x060304B0; **+4 (u32) = exit request**: X008 ends the field loop with that exit id when non-zero and clears it. Church "quit" writes 0x309 | | code | X1ASPI_C 0x0605E292 |
| 10 | 0602BBB4 | new_game | `int new_game(void)` | clears the game state, flags, depot, deals, every unit record and the friendship points, builds the rare-item index, runs X033's export 0 (the force created), then scene 0x2B entry 4; returns X033's result | code (decomp) | – |
| **11** (1280) | 0602A3F8 | get_unit_record | `u8 *get_unit(int id)` | 0–59 characters (0x06033BE0 + 0xB0·id), 0x7F temp record 0x06030EF0, 0x80–0xBB monsters; other ids print a debug error | code | X1ASPI_C@0605F08C(12) |
| **12** (1426) | 0602A4BC | flag_test | `int flag_test(int id)` | 0/1, id & 0xFFF in the bit array 0x06030FA0 | code | X1AHIRU@0605EAEC(0x113) |
| **13** (1390) | 0602A4FC | flag_set | `void flag_set(int id)` | | code | X1ASBRK3@0605E210(0x138) |
| **14** (586) | 0602A530 | flag_clear | `void flag_clear(int id)` | | code | X1ASBRK3@0605E478(0x12F) |
| 15 | 0602A568 | flag_toggle | `int (int id)` | returns the new bit | code | – |
| 16 (94) | 0602A5A8 | flagbyte_get | `u8 flagbyte_get(int id)` | the whole byte holding flag id (byte (id&0xFFF)>>3): scenes keep 8-bit variables at flag ids 0xCE0, 0x2E0, 0x2E8, 0xD00, 0x2C0… | code | X1BTL318@06060B98(0x2E0) |
| 17 (84) | 0602A5C4 | flagbyte_set | `void flagbyte_set(int id, u8 v)` | | code | X1BTL327@06061CC4(0xD08,20) |
| 18 / 19 | 0602A5DC / 0602A608 | flagbyte_inc / dec | `u8 (int id)` | +1 (saturates at 255) / −1 (stops at 0), returns the new value | code | – |
| **20** (115) | 0602A9AC | force_list | `int force_list(int mode, u16 *out)` | Characters 0–59 with force nibble f: mode 0 f&7 = active force (+0x102); **1 battle party** (not reserve); 2 reserve; 3 record +0x98 = +0x101 (deployed group); 4 on the battlefield (+0x99); 5 any force; ≥6: force (mode&7), not reserve. Writes ids, −1-terminated, if out ≠ NULL; returns the count. 60-entry lists: buffer ≥ 122 bytes | code | X1LEMIN1@0606002E(0,0) |
| 21 (101) | 0602A630 | force_nibble_get | `int (int nib)` | **r4 = 4 × character id** (the nibble's flag id). Bits 0–2 force (1 Synbios, 2 Medion, 3 Julian, 4 fourth group), **bit 3 = reserve** | code | X1ASPI_H@0605E774(56 = char 14) |
| 22 (5) | 0602A678 | force_nibble_set | `void (int nib, int value)` | r4 = 4 × id | code | X1BTL315@0605E28C(212,0) |
| 23 (2) | 0602A6D0 | force_join | `void force_join(int char_id)` | nibble = active force (+0x102); | 8 (reserve) when the battle party already has 12 | code | X1DORA@060603F2(47) |
| 24 | 0602A730 | force_unbench | `void (int char_id)` | if in reserve: when the party has 12, benches the weakest (slot 26 with 11), then clears bit 3 | code | – |
| 25 | 0602A784 | force_bench | `void (int char_id)` | sets bit 3 | code | – |
| 26 | 0602A7B4 | force_party_resize | `void (int n)` | 0x0602A840: benches the lowest effective level (never the leader or Gracia 31) until the battle party has n (X026 uses 12). S3 also unbenched the highest when fewer than n were active; SF3X build 42 turns that off (no auto-fill) | code | – |
| 27 (3) | 0602A7C8 | force_set | `void force_set(int char_id, int force)` | keeps the reserve bit; force 0 = leave | code | X1BTL307@0605E392(48,0) |
| 28 | 0602B074 | friendship_get | `int (int a, int b)` | 0 if same or different forces, −1 if an id > 59 | code | – |
| 29 | 0602B0F0 | friendship_add | `int friendship_add(int a, int b, int delta)` | the pair's points + delta, clamped -100..100; returns them (0 for a == b, -1 past id 59) | code (decomp) | – |
| 30–32 | 0602B304 / 0602B374 / 0602B3D4 | save / load / carry_over | `int (u8 *buf)` | 30 a save into buf (play time, version, the leader's position); 31 a save loaded (monster records cleared; +0xFD from the Saturn's sound setting); 32 an earlier scenario's save carried over (versions F310 / F320 / F330: ENGINE_NOTES "The data library, X002") | code (decomp) | – |
| 33 | data | char_records | 0x06033BE0 | | code | |
| 34 / 35 | 0602A46C / 0602A494 | record_backup / record_restore | `void (int id)` | copy the record to / from the temp record 0x06030EF0 (id 0x7F) | code | – |
| 36 (61) | 0602AB00 | unit_recalc | `void unit_recalc(int id)` | recomputes AT/DF/AGI/… from base stats, equipment, weapon skill, specials. Battle scenes call it on monsters (0x8A, 0x8B…) after changing them | code | X1BTL303@0606193C(0x8A) |
| 37 (45) | 0602B044 | promotion_tier | `int (int char_id)` | class > 71 → 2, > 31 → 1, else 0 | code | X1ASBRK3@0605E4C4(14) |
| 38 | 0602B788 | get_leader | `int (void)` | game state +0x100 | code | – |
| 39 | 0602C3C0 | spell_data | `u8 *(int spell)` | 0x0602F16C + 20·spell | code | – |
| 40 | 0602C3E0 | learn_spell | `int learn_spell(s16 char_id, s16 spell)` | a known spell a level up (to 3, 0-based), else the first free of the 3 slots (+0x24) at level 0; returns the slot or -1 | code (decomp) | – |
| 41 (66) | 0602BC48 | item_data | `u8 *item_data(int item)` | 0x0602D54C + 24·(item & 0x1FF); scenes read the price `*(u16*)` | code | X1ASPI_C@0605E84E |
| 42 | 0602BC84 | can_equip | `int (int char_id, int item)` | 0 OK; −1 not equipment; −2 weapon type; −3/−4 item restrictions; −5 needs promotion; −6 needs 2nd promotion | code | – |
| **43** (51) | 0602BD6C | give_item | `int give_item(int char_id, int item)` | first empty inventory slot (+0x30); returns 0–3 or **−1 = full** | code | X1ASPI_C@0605F268 |
| 44 | 0602BDA4 | give_item_force | `int (int item)` | tries the leader, then the battle party, then reserve; returns the receiving char id or −1 | code | – |
| 45 (16) | 0602BE80 | equip | `int equip(int char_id, int inv_slot)` | moves inventory slot → weapon/accessory slot (swaps if occupied), recalc; −1 if not equippable | code | X1ASPI_C@0605F25C(?,3) |
| 46 (3) | 0602BF18 | remove_item | `int remove_item(int char_id, int inv_slot)` | clears and compacts the inventory, recalc, returns 0 | code | X1SHOP_T@06061EB2(0) |
| 47 / 48 | 0602BF84 / 0602BFB4 | item_crack / item_repair | `int (int char_id, int inv_slot)` | sets / clears 0x4000 (cracked) in the carried item's word (−1 if empty) | code (decomp) | – |
| 49 | 0602BFE4 | item_spell_type | `int (int item)` | the type (spell row byte 0: 1 attack, 2 heal) of the spell the item casts (row +22) | code (decomp) | – |
| 50–52 | 0602C220 / 0602C270 / 0602C2C4 | deals_add / count / remove | `(int item[, int mode])` | counters 0x06030DF0 (data slot 77); add counts only rare items (flags 0x10) | code | – |
| 53 | 0602C008 | weapon_skill_entry | `u8 *(int char_id)` | entry at +0x62 matching the equipped weapon's type, or 0 | code | – |
| 55 | 0602C450 | add_hp | `int (int char_id, int delta)` | current HP clamped 0..max HP; returns new value | code | – |
| 56 | 0602C4A0 | add_mp | same | current MP 0..max MP | code | – |
| 57 / 58 | 0602C4F4 / 0602C53C | add_max_hp / add_max_mp | same | caps 999 / 250 | code | – |
| 59 / 60 / 61 | 0602C584 / 0602C5CC / 0602C614 | add_at / add_df / add_agi | same | cap 250 | code | – |
| 62 / 63 | 0602C65C / 0602C6A4 | add_move / add_+0x18 | same | move (+0x17) / +0x18, 0..9 | code (decomp) | – |
| 64 | 0602B79C | weapon_type_index | `int (int char_id)` | which of the character's weapon types (+0x5A..+0x5D) the worn weapon is, 0-3 (0 for none, no match or an id above 127) | code (decomp) | – |
| 65 (42) | 0602B7FC | force_heal | `int force_heal(int index)` | for the active force (mode 0 list) entry *index* or all (−1): HP/MP to max if alive (dead stay at 0), clears statuses, recalc; returns the count. Used after battles | code | X1BTL301@0605E270(−1) |
| 66 | 0602BE40 | item_equip_kind | `int (int item)` | −1 none, 0 weapon, 1 accessory | code | – |
| 67 | 0602B918 | portrait_id | `int portrait_id(int id)` | 0x800 \| n gives n; a character id + 60 x class tier; 60 (the leader) by the active group; a monster through its model (0x0602D3B0); -1 otherwise | code (decomp) | – |
| **68** (1204) | 0602BA24 | cutscene_begin | `void cutscene_begin(void)` | if flag 0x103 (in battle): load X022 (0x1D7 → 0x06070000, waits); then X022 slot 1 (0x0607000C). Takes no arguments (r4 is overwritten with 0x103 first) | code | X1AHIRU@0606053A |
| **69** (1184) | 0602BA60 | cutscene_end | `void cutscene_end(void)` | X022 slot 2, then in battle reload X012 (0x1CE) | code | X1AHIRU@060605FC |
| 70 (134) | 0602D15C | prefetch_exit | `void prefetch_exit(int exit_id)` | resolves the exit, prefetches the destination's files (slot 1 mode 0), restores +0x10/+0x12. Does **not** warp | code | X1ASBRK3@0605E21C(6) |
| 71 (1) | 0602D1D0 | opening | `int (void)` | the movie player (0x1CC) to 0x06037000; unless the debug byte 0x060214D0, movies 0x1AD (not the first time) and 0xC8 between fades; file 0x191 to VDP2, the opening task, sound 39, the scene file loaded | code (decomp) | X1OPMOV@0605E1AE |
| 72 | data | 0x06030BD0 | | used by X007 only | code | |
| 73 (49) | 0602C2F8 | depot_add | `void depot_add(int item)` | counter +1 in 0x060311A0. Battles 330–339 put item 0x11E there when the unit's bag is full ("…sent to storage" message, then slot 73) | code | X1BTL330@0605E538(0x11E) |
| 74 | 0602C32C | depot_count | `int (int item, int mode)` | mode 0 any, 1 only if flags & 0x30 | code | – |
| 75 (1) | 0602C38C | depot_remove | `void (int item)` | −1 | code | X1SHOP_T@06061E52 |
| 76 / 77 | data | counters | 0x060311A0 depot, 0x06030DF0 deals (packed; get 0x0602C140(tbl,item), set 0x0602C1A0(tbl,item,v); items ≤ 299) | | code | |
| 78 | 0602A7F8 | effective_level | `int (int char_id)` | level +10 if promoted, +20 more if 2nd promotion (chars ≤ 59) | code | – |
| 79 (216) | 0602BACC | scenario_var_get | `u8 (int n)` | flag byte at base + 8n, base = {0, 0, 0x180, 0xE80}[+0x102 & 3]: per-scenario byte variables | code | X1ASPI_H@06060416 |
| 80 (221) | 0602BAF0 | scenario_var_set | `void (int n, u8 v)` | | code | X1DST_J@0605E2DA(0,135) |
| 81 | 0602A958 | list_allied_monsters | `int (u16 *out)` | monsters 0x80–0xBB with side 0 | code | – |
| 82 (20) | 0602C6EC | scene_cache_invalidate | `void (void)` | `*(0x0603664C) = −1`: the X1 file is reloaded next time | code | X1ASPI_H@0605EA8E |
| 83 (15) | 0602BB1C | set_scenario | `void set_scenario(int n)` | n = 0 cycles +0x101 1→2→3; else +0x101 = n; n = 1/2/3 also sets leader 0/20/7 and +0x102 = n | code | X1BTL328@0605E9B0(3) |

Most-used flag ids (census): test 0x113, 0x110, 0x13E, 0x11E, 0x103 (in battle), 0x114, 0x22D;
set 0x138, 0x137, 0x22E, 0x201; clear 0x141, 0x13A, 0x135, 0x139. Engine meanings known: 0x103 in
battle, 0x107 scene files resident, 0x109 set around saving, 0x15F second promotions allowed, 0x160
new game initialised (X033 slot 6), 0x210 tested by the blacksmith, 0x22D multi-front, 0x380 + id
battle won. The 0x110–0x141 system flags need X005/X008 analysis.

### X003 (text and windows, base 0x06036800)

All 43 exports are in C (`decomp/s3/x003.c`, 29 Oct 2026); ENGINE_NOTES "Text and windows (X003)" has the
structures. Counts in brackets: calls from scenes.

| Slot | Target | Proposed name | C prototype | Behaviour | Conf. | Example |
|---|---|---|---|---|---|---|
| 0 | 06036A70 | text_init | `void text_init(int small)` | The text system reset (windows, the element pool, the styles, the text cells; small: half the pool and cell area), then its two tasks: the windows' drawing (0x060379D8) and the text shading (0x06039F7C). X026 calls it with 0 | code (decomp) | – |
| 1 | 06036DB0 | text_graphics_load | `void text_graphics_load(void)` | From the file loaded at 0x002E0000: the window palette (slot 41), the font to VDP2 0x25E42000, the frame cells to 0x25E5A000, the frame part tables to 0x0603C1D0, 0x600 bytes to VDP1 0x25C0BD00 | code (decomp) | – |
| 2 (19) | 06036FBC | window_open_se | `void *window_open_se(int x, int y, int w, int h, int kind /*stack*/)` | sound 0x203, then slot 3 | code (decomp) | X1ASPI_C@0605E0C2(?,?,84,28) |
| 3 (1) | 06037000 | window_open | same | One of 12 windows (56 bytes at 0x0603BEC0) centred on (x, y), w x h, with its opening animation; kind bit 0: no frame. Returns the window or 0 | code (decomp) | X1LECHA@06062988(160,172,236,?) |
| 4 (35) | 06037324 | window_close_se | `void window_close_se(void *win)` | sound 0x203, then slot 5 | code (decomp) | X1ASPI_C@0605E0AE |
| 5 (1) | 06037348 | window_close | `void window_close(void *win)` | The closing animation; its elements and cursors freed | code (decomp) | X1LECHA@06062B42 |
| 6 (3) | 060373C8 | window_clear | `void window_clear(void *win)` | The text removed (elements of type 0 and 1), the frame kept | code (decomp) | X1SHOP_T@06061C4C |
| 7 | 06037408 | window_remove_tag | `void window_remove_tag(void *win, int tag)` | The elements tagged tag (element +10) removed | code (decomp) | – |
| 8 / 9 (1+1) | 06037448 / 060374B4 | window_remove_rect / window_move_rect | `(win, x0, y0, x1, y1 /*stack*/[, dx, dy])` | The elements inside (x0 + 2, y0 + 2)-(x1 - 2, y1 - 2) removed / moved by (dx, dy) | code (decomp) | X1LECHA@060629EE |
| 10 / 11 (3+2) | 0603757C / 0603752C | element_alloc / element_attach | `void *()`, `(win, elem, type)` | A 48-byte element from the free list, cleared (none free: the first one never attached is freed first; 0 when none) / added after the window's last element. Low-level, used by X1SHOP_T only | code (decomp) | X1SHOP_T@060613C4 |
| 12 / 13 | 06037608 / 06037518 | element_remove / window_tail_fix | `(link, elem)`, `(win)` | An element unlinked from after link and freed / the window's last-element link found again | code (decomp) | – |
| **14** (499) | 06039E04 | **msg_window** | `void msg_window(int msg_id, int x, int y, int flags)` | Expands message msg_id (text args, slot 23), opens a window sized to the text and prints it, one window per part (parts split by a wait code), the typing handed to a text stream. **flags**: bit 0 wait until the text is fully typed; bit 7 (x,y) = top-left (else centre, clamped to 312×232); bits 8–11 window kind. Clears the text args afterwards. Close with slot 39 or 4. With bit 0, a message ending with code 0x02 waits for a button; 0x1E (the game's window messages) returns once typed (Beetle, test_story). Typical: (msg, 87, 20, 0x81) top message box; (0x914 "{leader} finds {n} gold coins", 160, 144, 1) | code (decomp) | X1ASCASL@0605FD7A(0x914,160,144,1) |
| 15 | 06038F88 | print_codes | `void print_codes(short *codes, void *win, int x, int y)` | A string of codes (0: the code buffer) from (x, y): characters above 30, 3 a new line, 7 the style reset, 8-10 colour, style, size from the next code | code (decomp) | – |
| 16 / 17 | 06039078 / 06038F48 | print_string / print_digits | `void (char *s, void *win, int x, int y)` | An ASCII string, as codes / a string of ASCII digits as digit elements 8 pixels apart | code (decomp) | – |
| 18 (37) | 060390B0 | print_msg | `void print_msg(int msg_id, void *win, int x, int y)` | expands msg_id and prints it inside an open window (y = −1: top border line) | code (decomp) | X1ASPI_C@0605E0D2(0xA14 "GOLD",?,0,−1) |
| 19 (16) | 06039200 | print_number | `void print_number(int value, int digits, void *win, int x, int y /*stack*/)` | In characters | code (decomp) | X1ASPI_C@0605E0F2(gold,6,win,8; y 15) |
| 20 / 21 | 060391D0 / 06039230 | print_number_digits / print_number_wide | same | In digit elements / in full-width digits, the last `digits` (1-8) of eight | code (decomp) | – |
| 22 (51) | 060397D4 | msg_args_clear | `void (void)` | clears the 8 text arguments | code (decomp) | X1BTL330@0605E4EE |
| **23** (837) | 060397F8 | **msg_arg_set** | `void msg_arg_set(int value, int type)` | stores into the first free of 8 slots (0x0603C620 values, 0x0603C658 types). The expander takes the argument **by type**: 1 unit name (char ≤ 59 or monster), 2 item, 3 class, 4 spell, 5 number, 6 location, 7 special, 8 friendship level (codes 0x12–0x19, TEXT_BANKS.md) | code (decomp) | X1BTL330@0605E4F6(0x11E,2) |
| 24 (4) | 060388FC | text_style_reset | `void (void)` | colour 7, size 16, no fixed advance, scale 1.0, no turn | code (decomp) | X1LECHA@0606299C |
| 25-28 | 0603893C, 06038948, 06038954, 06038960 | text_colour / text_style / text_size / text_advance | `void (int)` | The text colour; the style flags (bit 0 bold, 4 shaken, 8 spun); the size (16 normal); a fixed advance (0: each character's own width) | code (decomp) | – |
| 29 / 30 | 06039D0C / 06039D44 | msg_width / msg_measure | `int (int msg)`, `void (int msg, int *w, int *h)` | A message's width as laid out / its size at the window scale it sets (its arguments kept for the message itself) | code (decomp) | – |
| 31 | 06039C94 | msg_to_buffer | `void msg_to_buffer(int msg, unsigned short *buf)` | Decoded (the second decoder) into codes, 0-ended; used by X033 for default names (TEXT_BANKS) | code (decomp) | – |
| 32 / 33 / 34 (1 each) | 0603A854 / 0603A8EC / 0603A958 | cursor_new / cursor_move / cursor_free | `void *(win, int kind, int a, int b)`, `(c, int x, int y, int z)`, `(c)` | One of 4 cursors (32 bytes at 0x0603C870): kind 0 a box a × b, 1 the 3D hand turned by a; moved to (x, y) in its window (at once the first time, then in 3 steps), z its colour or scale. X024 creates (win, 0, 78, 15) and frees with 34 | code (decomp) | X1LECHA@060629B4 |
| 35 | 06038970 | text_char | `int text_char(void *win, int code, int x, int y)` | One character as an element of the window (its 16 × 16 texture drawn with outline / shadow); returns its advance, -1 with no element free | code (decomp) | – |
| 36 / 37 / 38 | 0603ABF0 / 0603ABFC / 0603AC64 | palette_undim_reset / palette_dim / palette_undim | `void (void)` | The window palette counted as not dimmed / dimmed once (kept, halved to colour RAM; the cursor's colour 1) / restored (colour 0) | code (decomp) | – |
| **39** (448) | 06037698 | **windows_close_all** | `void (void)` | closes every open window marked auto-close (byte +55): message boxes from slot 14 | code (decomp) | X1ASPI_C@0605EC32 |
| 40 | 0603ACC8 | debug_menu | `void (void)` | A debug menu of nine tests (their names at 0x0603B608): up / down, confirm runs one (an overlay's entry, some after loading files), cancel leaves | code (decomp) | – |
| 41 | 06036B40 | window_palette | `void window_palette(void *file)` | The windows' palette from the file at 0x002E0000, turned by the hue GS+0xF5 and lightened by GS+0xF6 − 8, to colour RAM 0x25F00E00 and 0x25F001C0 | code (decomp) | – |
| 42 | 06036EB0 | cursor_colour | `void cursor_colour(int k)` | The cursor's colour word (0x240F, or 0x2407 for 0) | code (decomp) | – |

Gold window recipe (every church): `w = X003_2(x, y, 84, 28, 0); X003_18(GOLD_label, w, 0, −1);
X003_18(G_label, w, 72, 15); X003_19(gs->gold, 6, w, 8, 15)` (label ids are per bank: 0xA14/0xA15 in
X1ASPI_C, 0x972/0x973 in BEER_C).

### Overlays at 0x06078000 (per scene, which module the census slot is)

The census groups `X023/X026/X033/X044#1` (63 calls) split into X033 1 (35), X026 1 (16) and X023 1
(11); `#0` (25) into X025 0 (16) and X027 0 (8); `#2` (14) into X023 2 (13) and X033 2 (1). Assigned
by the overlay each calling function loads (`q_ovl2.py 06078000`).


| Scene family | Overlay loaded | Slots called |
|---|---|---|
| `*_C` churches (16) + X1LECHA/LECHA2, X1HOWIN, X1FNKA01/6 | X033 (with X024 at 0x0028C000, X032+X017 at 0x06088000, file 0xE5 → 0x2D0000) | X033 1 |
| `*_J`/`*_H` HQs | X025 then X026 | X025 0, X026 1(0) |
| `*IN`, `*RM*`, `*_I`, X1SC3000, X1SHOP_T | X023 + X027 | X023 1, 2; X027 0 |
| X1GL_J | X033 | X033 2(43,11) |
| X1BTLAHL | X033 | X033 1(31,0x58), (7,0x20), (7,0x48) |

#### X023 shops (file 0x1D8)

| Slot | Target | Name | Prototype | Behaviour | Conf. | Example |
|---|---|---|---|---|---|---|
| 0 | 06078D14 | shop_menu | `int shop_menu(void)` | The shop's icon menu (X021 exports 17, 16; X023's images 0x06078024, messages 0x4A-0x4D): 0 buy, 1 sell, 2 repair, 3 the deals, -1 closed. The shop calls it through this slot; scenes don't | code (decomp) | – |
| 1 (11) | 06078E40 | weapon_shop | `void weapon_shop(int keeper, int shop_id, int msg_greet, int msg_common)` | mode 0 (0x0607F1CC), runs the shop 0x0607919C(shop_id, msg). shop ids 4–13 | code / usage (X1SHOP_T greeting 0x970 "crafted by first class artisans") | X1BEERIN@0605E21C(86,6,0x9C1,0x9B8) |
| 2 (13) | 06078E8C | item_shop | same | mode 1, shop ids 101–113 | code / usage (0x99D "supplies for a long journey") | X1BEERIN@0605E28C(87,106,0x9EE,0x9B8) |

r4 is the shopkeeper's actor (stored at 0x0607E4D4; the shop opens its portrait with X022 20 (keeper, 42, 52,
0x880); a repair closes it with X022 21 for the hammer and reopens it at x 44). r6 is the shop's first line and r7
the base of 9 labels (empty, NUMBER, G, GOLD, G, EQUIP, ITEMS, CAN'T BE SOLD, NOT BROKEN), shared by a town's shops:
each kind of shop prints 45 lines from r6 on (Beerin: labels 0x9B8, weapons 0x9C1-0x9ED, items 0x9EE-0xA1A). S3's
rooms set flag 0x137, load the module (0x060124BC(0x1D8, 0x06078000), 0x060120D8), turn the keeper to the leader
(X022 42), call the shop and turn the keeper back (X022 44). The SDK has `x023_load`, `weapon_shop`, `item_shop` and
`X023_SHOP_LISTS` (the literal 0x0607AF70: a scene may point it at a copy of the 41 list pointers with one list of
its own; screenplay `sp_shop`, Beetle 19 Oct 2026). The C (decomp/s3/x023.c) keeps that word where it is (`KEEP`).
What the lines say: ENGINE_NOTES "The shops, X023".

#### X025 / X026 / X027

| Module | Slot | Target | Name | Prototype | Behaviour | Conf. | Example |
|---|---|---|---|---|---|---|---|
| X025 (0x1DA) | 0 (16) | 06078058 | bookcase | `void bookcase(void)` | The HQ's bookcase (the advisor's records): the entries whose conditions hold (characters joined or promoted, story flags; all under flag 0x170) in sections; up/down the list, right/R and left/L the sections, cancel closes; each entry's portrait, details and text (messages 0x425-0x6AD + n, from the HQ text: scenes first load file 0x300 → 0x200000, then reload their own X5 with X002 slot 1(93)). ENGINE_NOTES "The HQ bookcase, X025" | code (decomp) | X1ASPI_H@0605E0EC |
| X026 (0x1DB) | 0 | 0607A580 | party_screen | `void party_screen(void)` | X003 0(0), X002 26(12), then the screen: the party (3 x 4) and the reserve (3 x 3); confirm picks a member, a second cursor the other list's, confirm swaps them (X002 25, 24); the hero's and Gracia's cells refuse (sound 0x202); cancel leaves. ENGINE_NOTES "The HQ ... X026" | code (decomp) | X1ASPI_H@0605E682 |
| X026 | 1 (16) | 0607A5A8 | hq_menu | `int hq_menu(void)` | The HQ's icon menu (X021 16, 17; messages 0x42-0x45, X026's images): 0, -1 leave, 1 deposit, 2 withdraw, 3 the party screen. Scenes pass 0, not read | code (decomp) | X1ASPI_H@0605E60A(0) |
| X026 | 2 | 0607A70C | depot_withdraw | `int depot_withdraw(int msg, int label)` | The depot's items (pages of 7) to a member; msg the first line, label the first label. -1 for an empty depot (line msg + 42) | code (decomp) | X1ASPI_H@0605E652(msg+7, 0x976) |
| X026 | 3 | 0607ABC4 | depot_deposit | `int depot_deposit(int msg, int label)` | A member's items into the depot (key items, cursed or locked equipment in the hands, broken items, a full kind refused) | code (decomp) | X1ASPI_H@0605E644(msg+1, 0x976) |
| X027 (0x1DC) | 0 (8) | 0607B608 | blacksmith | `int blacksmith(int msg)` | The blacksmith (msg the first of its messages: 12 labels, then the lines from msg + 12). No order (story flag bytes 0x600/0x610 hold its weapon): a member's material (items 101, 102, 103, 286), a member to forge for, a weapon picked at random from the material's row for that member, the price paid; the order kept, flags 0x210 and 0x310 set. With an order and flag 0x210 set (any scene change clears it): not ready; clear: handed to a member, put on if wanted, the order cleared. Returns 0. ENGINE_NOTES "The blacksmith, X027" | code (decomp) | X1BEERIN@0605E312(0x983) |

#### X033 (file 0x1DF; EXP_PROMOTION.md has the detail; X031's twin, decomp/s3/x033.c)

| Slot | Target | Name | Prototype | Behaviour | Conf. | Example |
|---|---|---|---|---|---|---|
| 0 | 0607807C | new_game | `void new_game(void)` | the 60 names from messages 0x13A + id; the starting force (table 0x0607D4E6: class, level, the record's +15, +44, +48, four weapon types and their points, the skills raised, HP and MP full); the game state's defaults (gold 500, the button map, options, sound mode from the Saturn's setting); joins 7, 31, 32, 40, 42, leader 7 | code | X002 export 10 |
| 1 (35) | 060785CC | set_class | `int set_class(int char_id, int cls)` | the class's row copied, level and EXP 0, level 1 gained (a promotion's bonuses for a character with HP), HP and MP full; −1 when the character has no row for the class | code | X1BTLAHL@0605FA40(31,0x58) |
| 2 (1) | 06078D90 | level_to | `void level_to(int char_id, int level)` | levels gained up to `level`, then the stats recomputed | code | X1GL_J@0605EC4C(43,11) |
| 3 | 06078054 → 06078D2C | apply_pending_exp | `s16 *apply_pending_exp(int char_id)` | EXP past 99: a level (the result block 0x0607DC68: level, spell slot, five gains), 7/10 of the EXP past 100 kept; at the cap EXP 99; 0 when no level | code | – |
| 4 | 06078068 → 06078DD8 | weapon_exp | `s16 *weapon_exp(int char_id)` | the equipped weapon's type's skill raised when its points reach the step (70, 150, 250): the block 0x0607DC78 (type, level, skill), or 0 | code | – |
| 5 | 06078F20 | promotion_preview | `s16 *promotion_preview(int char_id, int cls)` | the class's promotion bonuses, up to the caps (block 0x0607DC80); church only (via X024 5) | code | – |
| 6 | 06078354 | earlier_force | `void earlier_force(void)` | flag 0x160 clear: scenario 1's members (0-3, 5, 8-10, 18, 19) joined and its story flags; 0x161 clear: scenario 2's (20-23, 27, 29, and 36 or 37 by flag 0x412) and its flags | code | – |

#### X024 church (0x0028C000, file 0x1D9, 16 church scenes run one template; decomp/s3/x024.c)

| Slot | Target | Name | Prototype | Behaviour | Conf. | Example |
|---|---|---|---|---|---|---|
| 0 (14) | 0028C590 | church_menu | `int church_menu(void)` | The church's icon menu (X021 exports 17, 16; images 0x0028DA9C → 0x060BE000, messages 0x66-0x69): the icon picked, -1 closed | code (decomp) | X1ASPI_C@0605F0B6 |
| 1 (32) | 0028CD8C | church_list_init | `void (int quiet)` | the windows' state cleared, the force listed (X002 20 mode 0) into 0x28E680, X017 6, the icon records; unless quiet, X022 20 opens the portrait of the actor at 0x0028E56C (which X024 never sets) | code (decomp) | X1ASPI_C@0605EBF2(1) |
| 2 (32) | 0028C72C | church_select_member | `int (int mode, int cursor, int item)` | X023's member list (pad 0x060214B4): the list, the face, a panel by mode (1 the items, 6 the class and its promotion, others none); the list index or −1 | code (decomp) | X1ASPI_C@0605E6EC(1,0) |
| 3 (96) | 0028CE64 | church_close | `void (int all)` | the member list's windows closed (X003 4/34); with all the face too | code (decomp) | X1ASPI_C@0605EC44(0) |
| **4** (96) | 0028D2F8 | **ask_yes_no** | `int ask_yes_no(int msg_id, int menu)` | X003 14(msg, 87, 20, 0x81) + X021 slot 14 YES/NO icon menu (1, menu) + X003 39. **Returns 0 = yes**, non-zero = no/cancel. menu 100/105/115 seen | code / usage | X1ASPI_C@0605E212(msg,115) |
| 5 (16) | 0028D748 | church_promote_ui | `int (int index)` | X023's promotion panel for list entry index: the new class from export 7 (its answer unchecked), X033 5's gains for it, the stats now and after; returns 0 | code (decomp) | X1ASPI_C@0605ED1E |
| 6 (16) | 0028CD78 | church_set_msgs | `void (int labels, int msg)` | the label and line bases (0x0028E540, 0x0028E74C; the scenes pass the same id) | code (decomp) | X1ASPI_C@0605E592(0xA11,0xA11) |
| 7 (32) | 0028D628 | church_can_promote | `int (int char_id, int *new_class)` | *new_class = the class, then: 0 OK (class + 32 from level 10 up to class 31; the second-promotion row for character and class 32-71 from level 20), −1 above class 71 or no row, −2 level too low, −3 flag 0x15F clear (EXP_PROMOTION.md) | code (decomp) | X1ASPI_C@0605EC5E |

Church save flow (X1ASPI_C 0x0605E1F8): ask_yes_no(save?) → windows_close_all → gs+0x14 = gs+0x10
→ wait loads → flag 0x109 set → **X032 slot 9** (save) → flag 0x109 clear → ask_yes_no(continue?);
"no" writes 0x309 to field state +4 (data slot 9), music 0xF0, X022 0(30) → back to the title.

#### 0x06088000 overlays, X039, X045

| Module | Slot | Target | Name | Prototype | Behaviour | Conf. | Example |
|---|---|---|---|---|---|---|---|
| X017 (0x1D3) | 0-7 | 06088248… | member list, status pages, portraits | see 4.4 | – | code (decomp) | – |
| X032 (0x1DE) | 0 (54) | 06089414 | name_entry | `s32 name_entry(s32 char_id)` | the name-entry screen (X1DREAM: ids 1–57 after 0x99E "name the rest of your companions?"); 3 when backed out of an empty name | code (decomp) | X1DREAM@0605E608(1) |
| X032 | 1 | 0608974C | names_new_game | `s32 (void)` | the new game's names (characters 0, 20, 7); -1 backed out | code | – |
| X032 | 3 (1) | 06089084 | file_icons | `s32 file_icons(s32 pos)` | Gabriel's icon menu from icon pos: Begin 0, Continue 1, Copy 2, Delete 3, -1 back | code | X1DREAM@0605EF24 |
| X032 | 5 | 0608BEEC | ask_yes_no | `s32 (void)` | X021's yes/no question (0 yes, 1 no or cancelled) | code | – |
| X032 | 6 | 0608A7CC | file_menu | `s32 file_menu(s32 mode, s32 k)` | the file list for icon k (mode 0 load, 1 save; k 9 the previous scenario's complete files for a carry-over); 0 done, -1 back | code | X1DREAM |
| X032 | 9 (16) | 0608A340 | save_game | `s8 save_game(void)` | church save dialog (X017 5, backup RAM write): "save here?" over the save slot, else the file list; result in r0 (signed byte: 0 saved, -1 back) | code (decomp) | X1ASPI_C@0605E244 |
| X032 | 10, 11, 17, 24, 26 (1 each) | 0608A55C… | save/load helpers | file counts (10, 26), the backup library set up (11), the list (17), the scenario digit (24); ENGINE_NOTES "The saves, X032" | code (decomp) | X1DREAM@0605EF0E(1) |
| X039 (0x1E1) | 0 (8) | 060C0140 | voice_start | `int voice_start(int file_id, int start)` | waits for loads, opens a PCM voice stream (VOICEEG.DAT 0x1C0: clips at sectors 0, 39, 82, 111, 198) and starts it at sector *start*; −1 if one is already running. Not a movie player (movies: X009, X049; ENGINE_NOTES.md) | code | X1EPILOG@0605E68A(0x1C0,39) |
| X039 | 1 | 060C02D8 | voice_stop | `void (void)` | | code | – |
| X039 | 2 (8) | 060C0350 | voice_wait | `void (void)` | waits until the stream ends | code | X1EPILOG@0605E696 |
| X039 | 3 | 060C03AC | voice_status | `int (void)` | | code | – |
| X045 (0x1E3) | 0 / 1 | 060A02A0 / 060A0468 | model helper | | **no scene call sites** (X011/X014/X021/X046 only) | census | – |

### 1ST (direct calls)

Counts = scene call sites. SGL names are by behaviour (matrix stack at gbr+28, divider at 0xFFFFFF00).

| Address | Count | Name | Prototype | Behaviour | Conf. |
|---|---|---|---|---|---|
| 060142E8 | 4381 | debug_print | `(char *s, int x, int y)` | prints only if debug byte 0x06023A1E is set: SDK can drop these | code |
| 06014354 | 2664 | debug_print_dec | `(int v, int x, int y)` | same, decimal | code |
| 0601431C | 924 | debug_print_hex | `(int v, int x, int y)` | same, hex | code |
| 06005530 | 1790 | slDivFX | `FIXED (FIXED a, FIXED b)` | (b << 16) / a with the SH-2 divider | code |
| 06015620 / 06015650 / 06015676 | 931 / 1412 / 489 | slPushMatrix / slPopMatrix / slPushUnitMatrix | `int (void)` | 40-deep stack | code |
| 060156F0 | 532 | slScale | `(FIXED sx, sy, sz)` | 1.0 skipped | code |
| 06015740 | 354 | sprite draw command | `(void *spr, ...)` | slDispSprite-like | guess |
| 060128E8 | 1387 | **sound_cmd** | `void sound_cmd(int id)` | queue: ≤ 0xFF music (0 stop, 0xF0 fade out, 0xFB stop slot 2…), 0x100–0x1FF jingle, 0x200–0x295 effect (MUSIC_AUDIT.md) | code |
| 06009BCC | 985 | slCalcPoint | `(FIXED x, y, z, FIXED out[3])` | current matrix × point | code |
| 06009A64 / 06009ADC / 06009B54 | 574 / 925 / 540 | slRotX / slRotY / slRotZ | `(ANGLE a)` | | code |
| 0600CC60 / 0600A274 | 791 / 356 | slLoadMatrix / slGetMatrix | `(MATRIX m)` | | code |
| 06010C64 | 981 | task_add | `void task_add(void (*fn)(), int prio)` | 20 per-frame callbacks at 0x06024340 {fn, −1, prio}; re-adding updates; prio 0x100 usual | code |
| 06010D14 | 615 | task_remove | `void task_remove(void (*fn)())` | | code |
| 06014090 | 737 | **fade_wait** | `void (void)` | waits while the fade counter 0x06021940 ≠ 0 (max 300 frames) | code |
| 0600E59C | 733 | set_sys_byte | `(int idx, int v)` | `*(u8*)(0x060FFDC8 + idx) = v`, idx −7..5: VDP2 priority-style shadow bytes | guess |
| 0600A6AC | 640 | slMulFX | `FIXED (FIXED a, FIXED b)` | | code |
| 060111C0 | 559 | **wait_frames** | `void (int n)` | | code (doc) |
| 06016E04 | 478 | **dma_copy** | `void (void *dst, void *src, int bytes)` | SCU DMA (D0R = src, D0W = dst); palettes to colour RAM 0x25F00800 (0x200 bytes), VRAM 0x25E20000 | code |
| 060055BC | 441 | slTranslate | `(FIXED x, y, z)` | | code |
| **06014260** | 381 | **fade_in** | `void (int layers, int frames)` | colour offset back to 0; scenes pass `*(0x06023AF0)`, `*(0x06023AF4)` (layer mask, frames; 115 = 0x73) | code |
| **0601423C** | 219 | **fade_to_black** | `void (int layers, int frames)` | target −255 | code |
| 06014284 / 060142A8 | 19 / – | fade_to_white / fade_dim | `(layers, frames)` | +255 / −64 | code |
| 0601420C / 060140D0 | – | fade_to_level / fade_start | `(layers, frames, level)` / `(layers, frames, s16 rgb[3])` | 999 = keep component | code |
| 0600C91C | 379 | slCheckOnScreen-like | `int (FIXED *pos, FIXED size)` | ≥ 0 visible | guess |
| **0600E820** | 375 | **rand16** | `int (void)` | LCG ×0x41C64E6D + 0x3039, returns the top 16 bits | code |
| **060137BC** | 62 | **rand_n** | `int rand_n(int n)` | 0..n−1 (0 if n ≤ 0) | code |
| 0600A6F0 | 332 | slAtan | `ANGLE (FIXED x, FIXED y)` | | code |
| 06013C38 | 316 | vdp1_slot_find_free | `int (void)` | first free of 0x280 VDP1 character slots | code |
| 06013A80 | 316 | vdp1_slot_alloc | `int (int slot, int w, int h, int mode, ...stack)` | registers a w×h texture | guess |
| 06013C7C | 308 | text_cell_addr | `void *(int x, int y)` | 0x25E58000 + y·128 + 2x (debug text layer) | code |
| **060120D8** | 303 | **load_wait** | `int (void)` | waits until the 16-entry load queue 0x06024400 is empty | code |
| 0600FAE8 | 289 | SGL matrix helper | | | guess |
| 0600CB34 | 238 | SGL number → text cells | | | guess |
| 06020E14 | 229 | __sdivsi3 | `int (int a, int b)` | | code |
| **060124BC** | 202 | **file_load** | `void file_load(int file_id, void *dest)` | queued (async) GFS read; dest 0 = prefetch only (guess) | code |
| 060124F4 | 42 | file_load_wait | `int (int file_id, void *dest)` | load + load_wait | code |
| 060124DC / 06012510 | – / 107 | file_load_ex / + wait | `(id, dest, r6, r7)` | extra size/offset words | guess |
| 06009BF8 | 207 | slLookAt | `(FIXED cam[3], FIXED target[3], ANGLE)` | scenes pass 0x06023AE0 / 0x06023AD0 (scene camera globals) | guess |
| 0601276C | 151 | jingle_wait | `void (void)` | waits for the jingle timer 0x06028318 (≤ 300 frames; a button press ends it after 30) | code |
| 06016ED4 | 121 | cpu_copy | `(src, dst, n)` | ENGINE_NOTES | doc |

Other useful globals: pad input 0x060214AC (scenes test `& 0x800`), 0x06023AF0 scene-system
block (+0 fade layers, +4 fade frames, +0x14 current message id for X022 talk), 0x060214CC frame
counter.

### Notes for the SDK

- **Messages:** set arguments with X003 23 (type 1 unit, 2 item, 5 number…), then X003 14(msg, x, y,
  flags) for a system box, or the X022 talk path (current-message global) for cutscene dialogue; close
  with X003 39.
- **Choices:** in the field and in cutscenes use X022 slot 93 (`ask_yes_no(actor, pos)`, 0 = yes, 109
  sites). Churches use X024 4 (needs X024 at 0x0028C000). The X021 slot 14 icon menu (0x060680A8) is the
  generic icon menu behind it (X021 is resident in the field).
- **Items:** X002 43 (to a character, −1 = full), 44 (whole force), 73 (to the depot when full),
  45 equip, 46 remove. **Gold:** read/write game state +0x0C, clamp to 999,999.
- **Force:** 23 join, 27 set/leave, 25/24 bench/unbench, 20 list, 21/22 raw nibble (4 × id).
- **Scene change:** write an exit id to `(*(u32*)0x0602A06C)+4`; X002 70 only prefetches.
- **Music:** 1ST 060128E8 (≤ 0xFF music, 0xF0 fade out) or X002 3 for the scene's own track.
- **Fades:** 06014260 / 0601423C with `*(0x06023AF0)`, `*(0x06023AF4)`, then 06014090.


## X005 / X006 / X008 scene API (Shining Force III Scenario 3)

Static analysis of the S3 disc modules (`Work/S3/X005.BIN` base 0x0603C900, `X006.BIN` 0x06043D00,
`X008.BIN` 0x06054500, `X007.BIN` 0x06054500). Jump-table slot k sits at base + 12k. Call counts are
from the census of the 168 S3 scene files (`report.py`).

Confidence: **code** = read in the disassembly; **usage** = inferred from call sites; **guess**.
All coordinates are 16.16 fixed point (`fixed`). Angles are u16 (0x10000 = 360°, 0x4000 = 90°, 0xB6 ≈ 1°).

### 0. Important caveats

- **0x06054500 holds X008 in the field and X007 in battle.** The census tags battle-scene calls as
  "X008", but they reach X007's table. Only slots 1, 4, 5 (actor table) have the same meaning in both.
  Slots 16, 17, 18 and 20 differ completely (section 4.2).
- **X005 is always resident**, and X006 (map) is too. X005 calls X008/X007 slot 14 (collision) from
  its script opcodes 8 and 24, so field scripts need the 0x06054500 overlay loaded.
- Blocking calls (X005 slots 17–20 and 28) loop on `wait_frames(1)` (1ST 0x060111C0). Call them from a
  scene task or script thread, never from a V-blank or task callback.
- The X005 interpreter writes resolved jump labels back into the script (op 13/14/15/12). **Scripts
  must be in RAM** and must not be shared between objects while they hold unresolved labels.

### 1. X005: objects, sprites, camera

Object pool: 80 objects × 0x74 bytes at 0x060FA000 (data slot 27). A slot is free when `+0 script == 0`.
The per-frame task 0x0603E2C8 (priority 0x10A) runs each live object: callback `+0x70`, then its
script (unless `+0x63` is set), then movement toward `+0x3C..+0x44`. The draw task is 0x0603DEFC
(priority 0x100). Global flag 0x10F turns off all object drawing.

From the decomp (`decomp/s3/x005.c`, 29 Oct 2026): all 40 slots, the 47 script ops and the 39 field accessors
are in C; the C names are the proposed names with `x005_` (ops `x005_op_*`, accessors `x005_field_<offset>`),
and every row below was checked against it.

#### 1.1 Export table

| slot | address | proposed name | C prototype | behaviour | conf | example |
|---|---|---|---|---|---|---|
| 0 | 0603D7CC | x005_init | `void x005_init(void)` | Clears the pool (0x910 longs), camera target = NULL, default camera angles (pitch 0xEC00) and distance (-512.0), shake off. Starts tasks 0x0603E2C8 (scripts) and 0x0603DEFC (draw), loads the shadow texture. Called by the X007 and X008 init code. | code | X008 0x060553A2 |
| 1 | 0603D158 | sprite_get_entry | `SpriteDir *sprite_get_entry(int sprite_id)` | Returns `0x060429E0[0x06042AF0[id]]`, the directory entry, or NULL (slot 63) if the id is not registered. Scenes test r0 to check that a sheet is loaded. | code | X1ASPI_H@0605E51E |
| 2 | 0603D964 | obj_create | `Obj *obj_create(int code, fixed x, fixed y, fixed z)` | Allocates an object (slot 11). `code = kind<<12 \| sprite_id`. Kind 1 creates a sprite instance (0x0603CB08), sets +0x58, +0x5C = 1 and anim 0. Sprite ids 0xC7, 0x11F, 0x166, 0x17D and 0x181 become kind 4 (no sprite, +0x18 = 16.0). Sprite id 0x127 becomes kind 8. Other kinds get no sprite. Then: position (slot 3), script = END (0x0604156C), scale 1.0, +0x34 = 4.0, +0x38 = 2.0, +0x4C = 2.0, +0x48 = 0x4000, +0x5D = 3, +0x62 = 1, angle +8 = 0x8000. +0x18 = half the sprite height (entry byte +9). Returns NULL when the pool is full; if sprite creation fails, prints a debug error and plays sound 0x202. Codes seen: 0x1186, 0x1196, 0x112C… | code | X1BTLAHL@0605FAB2(0x1196,0x100000,0,0x10000) |
| 3 | 0603EBAC | obj_set_pos | `void obj_set_pos(Obj*, fixed x, fixed y, fixed z)` | Writes +0x0C/+0x10/+0x14, cancels the move target (+0x3C..+0x44 = 0x80000000) and zeroes +0x28..+0x30. Scenes don't call it directly; X022 does. | code | X022 |
| 4 | 0603EBD0 | obj_move_to | `void obj_move_to(Obj*, fixed x, fixed y, fixed z)` | **Non-blocking.** Sets the move target. Within 1.0 of it, the object snaps there at once. Sets the axis byte +0x5E (16/17/18 = the dominant axis). When +0x60 is 0 the target is adjusted using +0x34/+0x38, probably for easing. The interpreter task moves the object each frame at speed +0x34. Pair it with slot 20. | code | X1BTL304@0605F556(o,0x4100000,0xFE580000,0x3900000) |
| 5 | 0603DBD4 | obj_set_script | `void obj_set_script(Obj*, u32 *script)` | +0 = script, pc +4 = 0. Clears +0x63 (pause), +0x64 (loop counter), +0x5F (condition) and the sprite's frame byte +0x43. Ignores a NULL object. In debug mode it reports scripts above `*(0x060214A8)`. | code | X1ASPI_H@0605EBA2(o,0x06062EEC) |
| 6 | 0603DC4C | obj_set_anim | `void obj_set_anim(Obj*, int anim)` | Kind 1 only: 0x0603D5BC(sprite, anim). `anim & 0x7F` indexes the sprite's animation table. Bit 0x80 keeps the frame counter. Returns 0, or -1 for a missing animation. Scenes use 0 = stand and 1 = walk. | code | X1BTL316@0605EC8E(o,1) |
| 7 | 0603DC74 | obj_set_sprite | `void obj_set_sprite(Obj*, int sprite_id)` | Kind 1 only. If id ≥ 0, sets sprite+0x22 = id. Then 0x0603D534 rebinds the frame and animation tables and w/h from the directory. All 21 scene calls pass -1: they rebind after reloading a sheet, for example the new class sprite after a church promotion. | code | X1ASPI_C@0605F208(o,-1) |
| 8 | 0603D194 | sprite_register_entry | `void sprite_register_entry(SpriteDir *e, u8 *sheet)` | Assigns a slot (0x06042AF0[id] → 0x060429E0[slot] = e). Relocates the null-terminated pointer lists at +0x10 and +0x14 by `sheet`, once (skipped if already > 0x1FFFFF). An entry with variant byte +0x0A and id ≤ 59 registers only if X002#37(id) == variant. X002#37 returns the promotion tier from class byte +0x78: 0 if ≤ 31, 1 if 32–71, 2 if > 71. | code | (slot 9) |
| 9 | 0603D258 | sprite_register_sheet | `void sprite_register_sheet(u8 *sheet)` | Walks 24-byte directory entries until id == -1 and calls slot 8 for each. Bases seen: 0x00210000 (scene CHR), 0x00240000, 0x002E8000 (character reload, X008#20). | code | X1DLMA_J@0605E494(0x210000) |
| 10 | 0603D28C | sprite_unregister_sheet | `void sprite_unregister_sheet(u8 *sheet)` | Frees the slot of every id in the sheet (id 0 skipped): the id is set to 63, then its slot cleared. | code | — |
| 11 | 0603D8E0 | obj_alloc | `Obj *obj_alloc(void)` | Returns the first free object, or NULL. **No initialisation**: freed objects are zeroed, so the caller fills every field. Every scene calls this once, from a scene-local spawner (e.g. X1AHIRU 0x0605E3C0) that builds its scene objects field by field. | code | X1AHIRU@0605E446 |
| 12 | 0603D904 | obj_free | `void obj_free(Obj*)` | Kind 1: frees the sprite instance (0x0603CC10). Then zeroes all 0x74 bytes. **Does not clear the X008/X007 actor-table entry**; scenes do that through X008#5. | code | X1BTL316@0605EAFE |
| 13 | 060413D4 | camera_set_target | `void camera_set_target(Obj*)` | 0x06041880 = obj. X008#3 points it at the camera-follow object. | code | X008 0x0605629C |
| 14 | 0603D8A8 | camera_set_bounds | `void camera_set_bounds(const s16 b[4])` | 0x060418B0[i] = b[i] << 16. Script op 11 (follow) clamps to it. Order xmin, zmin, xmax, zmax. | code | X1BTL328@06060A72 |
| 15 | 0603D8C4 | player_set_bounds | `void player_set_bounds(const s16 b[4])` | 0x06041890[i] = b[i] << 16. Script op 25 clamps to it. | code / guess | X1BTL328@06060A7E |
| 16 | 060409A4 | obj_set_callback | `void obj_set_callback(Obj*, void (*fn)(void))` | +0x70 = fn, called every frame before the script. The current object is `*(Obj**)0x06042AE4`. | code | — |
| 17 | 060409B4 | obj_face_each_other | `void obj_face_each_other(Obj *a, Obj *b)` | **Blocking**, at most 60 frames. Turns a toward b and b toward a (angle +8) by at most ±0x1000 per frame. | code | — |
| 18 | 06040A68 | obj_turn_toward | `void obj_turn_toward(Obj *a, Obj *target)` | Blocking, at most 60 frames. Turns only a. | code | — |
| 19 | 06040AE8 | obj_turn_screen | `void obj_turn_screen(Obj*, s16 rel)` | Blocking. Target angle = camera yaw (0x060418C2) + rel + 0x8000, so the turn is relative to the screen. | code | — |
| 20 | 0603E244 | obj_wait_move | `void obj_wait_move(Obj*)` | Blocks, at most 300 frames, until the move target is cleared. If +0x5D ≠ 0, only X and Z are checked. | code | X1AHIRU@0605F206 |
| 21 | 0603DCA8 | obj_script_player | `void obj_script_player(Obj*)` | set_script(0x06041570 = `[24, 0,1, 12,0xFFFF,0]`): pad-controlled walking. | code | — |
| 22 | 0603DCC0 | obj_stop | `void obj_stop(Obj*)` | set_script(0x060415A8 = `[16]`). Stops the script but **not** a pending move. Scenes clear +0x3C..+0x44 themselves (X1AHIRU 0x0605F220). | code | X1AHIRU@0605F14E |
| 23 | 0603DCD8 | obj_script_follow | `void obj_script_follow(Obj*)` | set_script(0x0604158C = `[11, 0,1, 12,0xFFFF,0]`): follows +0x6C (camera rig). | code | — |
| 24 | data 060418C0 | camera_angles | `struct { s16 pitch, yaw, roll; }` | Defaults: pitch 0xEC00 (≈ -28°), yaw 0. X008#3 sets yaw = gamestate+0x116 + 0x800. | code | — |
| 25 | data 060418A0 | camera_dist | `fixed[2]` | Both -512.0 at init. +0 is the distance, +4 its target: the camera update eases +0 toward +4 (by the camera block's +0x10); with flag 0x10C +4 is the camera block's distance. | code | — |
| 26 | 0603FB04 | input_poll_action | `int input_poll_action(void)` | Tests the pad edge word 0x060214B0 against the user-mapped button masks at gamestate +0x108/+0x104/+0x110. Sets X002#9 struct +8/+12/+16. Returns 1 if any matched. Used by script op 26 and inside op 24. | code | — |
| 27 | data 060FA000 | obj_pool | `Obj[80]` | The object pool. | code | X006, X008 |
| 28 | 0603DCF0 | obj_wait_script | `void obj_wait_script(Obj*)` | Blocks, at most 300 frames, until `script[pc] == 16` (END reached). | code | X1AHIRU@0605F186 |
| 29 | 060413E0 | camera_get_target | `Obj *camera_get_target(void)` | Returns `*(Obj**)0x06041880`. X022 changes the rig's follow speed (+0x34/+0x38) and followed object (+0x6C). | code | X1HNSNOP@060604E2 |
| 30 | 06041280 | debug_camera_begin | `void debug_camera_begin(void)` | Sets flags 0x108 and 0x10C, clears 0x10D. Writes the active camera block (*slot 32): pitch/dist 0xEC00/-512.0, or the saved values if flag 0x137 is set; speeds 4; +0x14 = 0x2000; +0x18 = -384.0. 11 town scenes call it from a flag-0x100 free-camera debug task (pad rotates the camera). | code / guess | X1BORO@060621B4 |
| 31 | 0604131C | debug_camera_end | `void debug_camera_end(void)` | Restores flag 0x125 from gamestate+0x11B. Clears flags 0x108, 0x10C, 0x10D, 0x133 and 0x134. If flag 0x137 is clear, gamestate+0x11E = 0. Speeds 2. | code / guess | X1BORO@060621DC |
| 32 | data → 06043300 | camera_params | `CamParams*` | Active camera block: +0 s16 pitch, +2 s16 yaw, +4 fixed distance, +8/+0x0C/+0x10 int speeds, +0x14 s16 (0x2000), +0x18 fixed (-384.0). | code / guess | X022 0x06072088 |
| 33 | 0603D124 | sprite_table_reset | `void sprite_table_reset(void)` | Clears the 64 slots and sets all 1024 ids to 63 (free). | code | X008 init |
| 34, 35, 37, 38 | 060413F0/F4/EC/F8 | stub | `void f(void)` | Empty (`rts`). | code | — |
| 36 | 06040B60 | camera_shake | `void camera_shake(fixed amplitude, int n)` | n ≠ 0: random camera jitter of `amplitude` world units each frame (camera update 0x06041150). The ramp counter at 0x0604331C counts down, but it interpolates between two equal values, so the amplitude never decays. n = 0 turns the shake off. Scenes use e.g. (0x30000, 8) and later (0, 8). | code | X1BTL305@0605FCC2(0x30000,8) |
| 39 | 060413FC | monster_sprite_alias | `int monster_sprite_alias(int id)` | Looks up byte pairs at 0x06041824 (0xFF ends the list). Returns the alias, or the id unchanged. | code | X007 0x06054E44 |

#### 1.2 Object layout (`Obj`, 0x74 bytes)

Offsets are confirmed by obj_create, the interpreter and the script field table (op 21/22/23 index k).

| off | k | type | meaning |
|---|---|---|---|
| 0x00 | 0 | u32* | script (0 = free slot) |
| 0x04 | 1 | s16 | pc (word index) |
| 0x06 | 2 | s16 | model index (kind 6, X006#5) |
| 0x08 | 3 | u16 | facing angle (0x8000 default) |
| 0x0A | 4 | s16 | ? |
| 0x0C/0x10/0x14 | 5/6/7 | fixed | x / y / z |
| 0x18 | 8 | fixed | height / radius (sprite h/2, 16.0 for kind 4, 48.0 for kind 6) |
| 0x1C/0x20/0x24 | 9/10/11 | fixed | scale x/y/z (1.0) |
| 0x28/0x2C/0x30 | 12/13/14 | fixed | velocity / step (zeroed by set_pos) |
| 0x34 | 15 | fixed | move speed (4.0; camera rig 8.0) |
| 0x38 | 16 | fixed | second speed / acceleration (2.0) |
| 0x3C/0x40/0x44 | 17/18/19 | fixed | move target x/y/z (0x80000000 = none) |
| 0x48 | 20 | u32 | 0x4000 (?) |
| 0x4C | 21 | fixed | 2.0 (?) |
| 0x50, 0x54 | 22, 23 | u32 | ? (0x54 = 0 at create) |
| 0x58 | 24 | Sprite* | sprite instance (kind 1) |
| 0x5C | 25 | u8 | kind in low nibble (the draw task 0x0603DEFC): 0 = not drawn, 1 = sprite (0x0603DD30), 2 = model (+0x58, turned by +0x0A/+8/+6), 4 and 7 = X006#31 (mode 0 / 1), 5 = own draw function (+0x58), 6 = map model light (X006 0x060461A4, not drawn), 8 = X006#32. Bit 0x40 = no shadow; bit 0x80 = a ground quad drawn first (0x0603D664). |
| 0x5D | 26 | u8 | flags: ≠ 0 means arrival ignores Y (3 by default; the camera rig adds 0x10) |
| 0x5E | 27 | u8 | movement axis code (16/17/18) |
| 0x5F | 28 | u8 | condition flag (set by ops 17–20, 23; tested by 14/15) |
| 0x60 | 29 | u8 | 0 = eased move target |
| 0x61 | 30 | u8 | 1 if flag 0x22E is set, else 3 (X008 placement) |
| 0x62 | 31 | u8 | 1 |
| 0x63 | 32 | u8 | script paused if ≠ 0 |
| 0x64 | 33 | s16 | loop counter (op 12) |
| 0x66 | 34 | s16 | wait counter (op 0) |
| 0x68/0x6A | 35/36 | s16 | home x / z (integer; op 8 wander centre) |
| 0x6C | 37 | Obj* | parent / followed object |
| 0x70 | 38 | fn* | per-frame callback (slot 16) |

**SpriteDir** (24-byte sheet directory entry): +0 s16 id (-1 ends the list), +2 s16 w, +4 s16 h, +6/+7 u8,
+9 u8 height, +0x0A u8 class variant, +0x0C u32, +0x10 frame-list pointer, +0x14 animation-list pointer.
The last two are sheet-relative until registered. Sprite instance (0x44 bytes, 0x0603CB08): +0x20 VDP1
handle, +0x22 sprite id, +0x24 current animation, +0x28/+0x2A frame counters, +0x2C animation table,
+0x30 frame table, +0x34/+0x36 w/h, +0x3C current animation number.

### 2. X005 object script VM (interpreter 0x0603E2C8, handlers 0x060415F4[64])

A script is an array of u32 words; pc indexes words. Each frame the interpreter keeps dispatching
opcodes until one yields (writes 0 to 0x06042AE0). A word **> 63 is skipped** (pc += 1), which is how
labels work. Handlers read their operands through `*(u32**)0x060429D0`.

Jump targets (ops 12–15): an operand with bit 31 clear is a word index. With bit 31 set, the
interpreter searches the first 1024 script words for `operand & 0xBFFFFFFF`. It **overwrites the
operand** with index+1 and jumps to the word after the label (or overwrites it with 0 if not found).
So a label is the word `0x80000000|id`, and a jump to it is `0x80000000|id` or `0xC0000000|id`.

| op | words | name | semantics | conf |
|---|---|---|---|---|
| 0 | 2 | WAIT n | wait counter = n-1, pc += 2, yield (n frames) | code |
| 1 | 1 | WAIT_MOVE | if move done: pc += 1 and continue, else yield | code |
| 2 | 4 | SETPOS x,y,z | X005#3 | code |
| 3 | 4 | MOVETO x,y,z | X005#4 (absolute) | code |
| 4 | 4 | MOVEBY dx,dy,dz | move to current position + d | code |
| 5 | 4 | MOVELOCAL dx,dy,dz | d rotated by RotY(0x4000 - facing), then move-to | code |
| 6 | 3 | MOVEFWD dang,dist | move dist in direction facing + dang | code |
| 7 | 3 | MOVEDIR ang,dist | move dist in absolute direction ang | code |
| 8 | 4 | WANDER base,rand,radius | random walk: random heading, step base + rand·r. Checks collision (0x0603EDAC, X008/X007#14). Turns back toward home (+0x68/+0x6A) outside radius. Skipped in battle (flag 0x103). | code |
| 9 | 4 | WANDER2 a,b,c | random-heading walk variant (rand, 0x0603EDAC) | code |
| 10 | 1 | KEEP_DIST | push/follow the parent (+0x6C) using both radii (+0x18 × +0x1C) | code |
| 11 | 1 | FOLLOW | move toward the parent's position, clamped to the camera bounds (X005#14). This is the camera rig. | code |
| 12 | 3 | LOOP n,target | n = 0xFFFF loops forever. Otherwise ++counter(+0x64); while < n jump, else counter = 0 and pc += 3. | code |
| 13 | 2 | GOTO target | | code |
| 14 | 2 | IF target | jump if cond (+0x5F) ≠ 0, else pc += 2 | code |
| 15 | 2 | IFNOT target | jump if cond == 0 | code |
| 16 | 1 | END | script = 0x06041730 (`[16,…]`), pc = 0, yield. X005#28 waits for this. Also the default for unused opcodes 32, 33 and 35–46. | code |
| 17 | 2 | TESTFLAG f | cond = X002#12(f) | code |
| 18 | 2 | TESTSET f | cond = flag f, then set f | code |
| 19 | 2 | TESTCLR f | cond = flag f, then clear f | code |
| 20 | 2 | TOGGLE f | cond = flag f, then flip f | code |
| 21 | 3 | SET k,v | field[k] = v (table 0x06041780, k = 0..38, offsets in §1.2) | code |
| 22 | 3 | ADD k,v | field[k] += v | code |
| 23 | 3 | CMP k,v | cond = (field[k] == v) | code |
| 24 | 1 | PLAYER | one frame of pad control (0x06023AC1/C3 directions, camera-relative, 8.0/3.0 speed, walk animation via X005#6, collision 0x06041744, X005#26) | code |
| 25 | 1 | PLAYER2 | pad control variant: avoids actors (X008#1 up to id 0xBF), clamps to X005#15 bounds | code |
| 26 | 1 | POLL | X005#26 | code |
| 27 | 1 | DELETE | X005#12 on self, yield | code |
| 28 | 2 | ANIM a | X005#6(self, a & 0xFF) | code |
| 29 | 2 | NOP2 | skip one operand | code |
| 30 | 2 | SOUND id | sound_cmd(id) (1ST 0x060128E8) | code |
| 31 | 2 | JUMPSCRIPT p | script = p, pc = 0 (chain) | code |
| 34 | 2 | CALL fn | `r = fn(self)`. r ≠ 0: yield and call again next frame (wait until 0). r = 0: pc += 2, unless fn changed pc. | code |
| > 63 | 1 | label / no-op | pc += 1 | code |

Examples. X022 0x06075CDC `[22,9,-0x2000, 22,10,0x1000, 0,1, …]` squashes and stretches the scale
each frame. X022 0x06075E74 `[21,5,0x10000000, 21,7,0x10000000, 21,17,0x80000000, …, 30,547, 16]` parks
the actor far away, clears the target, plays sound 547 and ends. X022 0x06076578 `[21,31,2, 21,25,65,
34,0x06072BD8, 0,1, 12,30,0, 27]` is CALL, WAIT 1, LOOP 30× and then DELETE (kind 65 = sprite | 0x40).

### 3. X006: map / field engine

Map header pointer: `*(u8**)0x06048700` (MPD, S3 24-word layout). Block grid pointer: 0x060489AC.
Tile-attribute (walk) map: 0x002CE200.

From the decomp (`decomp/s3/x006.c`, 29 Oct 2026, all 86 functions; ENGINE_NOTES "The map, X006"): the rows
below were checked against it and corrected.

| slot | address | proposed name | C prototype | behaviour | conf | example |
|---|---|---|---|---|---|---|
| 0 | 06043EC4 | map_init | `void map_init(void)` | The map set up (0x06044040: the 3D window, the header and the file table at 0x00292000, hooks cleared, the light, the screens, the texture handles, the scenery, the height map, the polygon map, the walls, X005's bounds), then the per-frame task 0x06043EEC (priority 0x105). | code | X007 0x06056A26 |
| 1 | 06043EEC | map_frame | `void map_frame(void)` | Calls 0x06044E44: texture animations, the camera and light, the polygon map and scenery (hooks 1, 2, 0, 7), the view window and streaming, the colours, the flag groups, the sky, the flashes. | code | — |
| 2 | 06043F00 | map_load_default | `void (void)` | gfs_load2(file 0xD8, 0x00290000) | code / guess | — |
| 3 | 060444AC | map_set_hooks | `void map_set_hooks(const struct{int idx; void(*fn)(void);} *l)` | 0x060486D0[idx] = fn until idx == -1. Hook 0 replaces the scenery draw (0x06044BE0), 1 the polygon map's blocks (0x06047C5C), 2 its one-quad models (0x060481F0), 6 the light and sky in 0x06045B28; 5 runs before the light is put, 3 after it, 7 after the scenery each frame. | code | X1AHIRU@0605E174({3,0x0605E070},{-1}) |
| 4 | 060444D0 | — | `s16 f(void)` | returns *(s16*)0x060486F4, the count of map texture handles laid out at init | code | — |
| 5 | 06046150 | obj_create_map_model | `Obj *obj_create_map_model(u16 model)` | X005#11, then kind 6 (a point light: its colour +6 lights the polygon map's cells within +0x18 x scale, 0x060461A4), +6 = model, +0x18 = 48.0, scale 1, speeds 4.0/2.0, script 0 | code | — |
| 6 | 060463B8 | map_request_refresh | `void map_request_refresh(s8 mode)` | 0x0604897C = 0x80\|mode, 0x0604898C = 2, waits 1–2 frames, 0x060489B0 = 1. Scenes use mode 4 after editing tiles; X007 uses 2. | code | X1BTL301@06061974(4) |
| 7 | 06043EB0 | map_get_coll | `void *f(void)` | 0x06048710 (three words: points, walls, the cells' lists; from the three words before the scenery) when the map has walls, else NULL (X008#14) | code | — |
| 8 | 06048448 | map_get_attr_map | `u8 *f(void)` | 0x002CE200 if header flag 2, else NULL | code | — |
| 9 | 06048464 | — | `void f(int i, s16 out[2])` | copies 2 × s16 from 0x06002000 + 8i | code | — |
| 10 | 0604850C | — | `u32 f(void)` | header +0x5C | code | — |
| 11 | 0604716C | map_gouraud_build | `void (void)` | The map's Gouraud colours: the light's direction from its angles (light +0x20/+0x22), each of the 64 x 64 cells' corners shaded (light against the corner) through the light table, turned with the tile. Also called by the streaming set-up and each frame with flag 0x111 (the scenes' debug map editor). | code | X1BORO@06060398 |
| 12 | 0604648C | map_get_block | `u8 *map_get_block(s16 bx, s16 bz)` | The cell's polygon attributes (SGL ATTR, 12 bytes) in its block's model, or NULL outside the 8 x 8-block view window | code | X1BTL301@0605EF04 |
| 13 | 060445A8 | light_set_level | `void (int level)` | recomputes the 32 light-table entries from header+4 colours via 0x060467F0 | code / guess | — |
| 14 | 06048190 | map_stream_busy | `int (void)` | sum of 3 streaming status bytes; decrements 0x060489A8 | code | X1BORO@06060478 |
| 15 | 060481C4 | map_rebuild_blocks | `void (void)` | 0x06047D38 (the 150 one-quad models at 0x002BC000 reset) + 0x06047EF8 (rebuilt from the grid's tiles with bit 15) | code | X1BORO@0605E26C |
| 16 | 060481E0 | map_invalidate_stream | `void (void)` | 0x0604896C = 999, forcing visible blocks to re-stream next frame | code | X1BORO@0605E266 |
| 17 | 06048644 | — | `u16 f(void)` | *(0x060489E8): shade colour 4 of the light pulse (set each frame) | code | X1BTL303@0605E89A |
| 18 | 06048650 | map_refresh_state | `s8 f(void)` | *(0x0604897C) | code | X1DORA@06060E18 |
| 19 | 06044604 | texanim_pause | `s16 f(int idx, int pause)` | sets (pause ≠ 0) or clears bit 0x8000 of texture-animation state[idx] (0x06048750). Returns the old state, or -1 if idx ≥ count. | code | X1D_FACT@0605EF5A(1,1) |
| 20 | 06044640 | texanim_set_frame | `void f(int idx, s16 frame)` | state[idx] = frame; texture id from the header+0x18 animation list → 0x060487C0[idx] | code | X1D_PORT@0605E846(i,4) |
| 21 | 0604537C | — | `s16 f(void)` | header +0x54 | code | — |
| 22 | 0604538C | map_set_visible_rect | `void f(u8 on, s16 xmin, s16 zmin, s16 xmax, s16 zmax /*stack*/)` | With on = 1, objects drawn by slot 31 are culled outside the rectangle (integer world units). Interior rooms call it every frame. | code | X1BEERIN@0605EC52(1,…) |
| 23 | 060453C8 | — | `void f(s16)` | slot 22's rectangle on, m whole units either side of the point 620 units from the camera toward where it looks (ground plane) | code | — |
| 24 | 0604452C | gouraud_set | `void gouraud_set(int idx, u16 rgb555)` | DMA 4 copies to VDP1 VRAM 0x25C7FF00 + 8·idx (Gouraud table) | code | X1BTL302@0605E4B8 |
| 25 | 060454B4 | light_tint | `void light_tint(s16 dr, s16 dg, s16 db)` | adds the offsets to all 32 light-table entries (light+0x26), then uploads (0x0604456C) | code | X1LEMO_C@0605F85A(-8,-8,-8) |
| 26 | 0604847C | map_rebuild_attrs | `void (void)` | rebuilds the 0x002CE200 tile-attribute map from the block grid | code | X1BTL301@0606196E |
| 27 | 06045D28 | light_set_vector | `void light_set_vector(fixed x, fixed y, fixed z)` | light+0/+4/+8. Initial value from header +0x4C/+0x4E/+0x50. Applied each frame in 0x06045B28 (translate, RotY(+0x0C), light). | code (meaning: usage) | X1AHIRU@0605E088 |
| 28 | 06045E20 | — | `void (void)` | *(s8*)0x0604874C = -1: the sky redrawn next frame | code | — |
| 29 | 06045E2C | light_get | `Light *light_get(void)` | 0x060488B0: +0 fixed[3] vector, +0x0C s16 angle (hdr +0x52), +0x1C/+0x1E s16 (hdr +0x56/+0x58), +0x20/+0x22 s16, +0x26 u16[32] RGB555 light table. Almost every scene's built-in light debug editor ("R G B", "Pnts/TPol/DPol") stores the pointer at init. | code | X1AHIRU@0605F92C |
| 30 | 06045E38 | map_reload_backdrop | `void (void)` | Rebuilds the sky/back colour gradient from header +0x1C (colour pair and line range) into CRAM 0x25F00600 and the line-colour table at VRAM 0x25E59C00. If the spec is -1, DMAs the 512-byte palette (hdr +0x44) to CRAM+0x600. Use it after a scene has overwritten CRAM. | code | X1BARRIE@06060F54 |
| 31 | 06044A1C | map_draw_obj | `void (Obj*, s8)` | Draws a map object (X005 kinds 4 and 7): the header's two-part model +0x24 (mode 1: +0x28), radius 32.0, only inside slot 22's rectangle while it's on | code | — |
| 32 | 06044B90 | map_draw_obj2 | `void (Obj*)` | The header's model +0x2C at the object's place, turned by its +6/+8/+10, radius 32.0 (X005 kind 8) | code | — |
| 33 | 0604851C | — | `void *f(void)` | *(0x060489F4): the VDP1 address of texture handle 0x101 (the polygon map's colour data) | code | X1BORO@06060488 |

Map-edit sequence used by 27 scenes to open doors or gates or change terrain (X1BTL301 0x06061800):
copy tile words into the block grid (0x060A0000 or the MPD at 0x00292000+0x10), fill 0x060B9000[4096] with
0xFF, then call X006#26, then X006#6(4), then X006#16, then X006#15.

### 4. X008: field actors (0x06054500, field only)

Actor table: 0x0605C5B0, 192 × Obj*. Ids 0–59 are force characters (7 = Julian), 61–90 scene actors
(X008#3 places the scene list from 61), 71+ HQ placements, 128+ monsters (battle).

#### 4.1 Export table (field)

All 22 slots, from the decomp (`decomp/s3/x008.c`, 29 Oct 2026; behaviour in ENGINE_NOTES "The field, X008"). Slots
1-13 and 16-18 are X007's twins (the same code at other addresses, 4.2).

| slot | address | name (decomp; earlier name) | C prototype | behaviour | conf | example |
|---|---|---|---|---|---|---|
| 0 | 06055380 | field (field_init) | `int field(void)` | The field: set-up (the scene's files, X005, the leader's sprite, text, X006, regions, the scene's statics as the fifth list, the entry, the actors, the scene's slots 0 and 5, the map objects), then the loop until a region is acted on (exits, step-on events, A, the menu, the options). Returns the scene's exit (X002's main loop takes it) | code (decomp) | — |
| 1 | 06056360 | unit_obj (actor_get) | `Obj *unit_obj(unsigned id)` | table[id], or NULL for id > 191 | code (decomp) | X1BEER@0605F734(7) |
| 2 | 06055FE8 | statics_place (actors_place) | `void statics_place(const ActorPlace *l, int first_id)` | 24-byte records: `{s16 code (-1 ends); s16 cond; u32 *script; fixed x,y,z; s16 angle}`. cond: -1 = always; 0x1000\|f = needs flag f set; f = needs f clear. code ≤ 59: actor id = code (character). Otherwise actor id = first_id++ (up to 90). If the actor exists it is moved (X005#3); otherwise created with X005#2(code\|0x1000). Then: anim 1, random frame phase, angle, script, home (+0x68/+0x6A) = start position, +0x61 = 1 if flag 0x22E is set, else 3. The list is remembered in 0x06023AA0[4]. A record whose condition fails still takes its id (S1's engine: it doesn't; SF3X build 66 filters the S1 bank's lists, `ENGINE_NOTES.md`). | code (decomp) | X1ASPI_H@0605E598(l,71) |
| 3 | 060561E8 | map_enter (field_actors_init) | `void map_enter(const ActorPlace *l)` | Clears the actor table and the 4 list slots. Unless flag 0x103 is set, places the leader (gamestate +0x100) at the saved position (gs +0x1C/+0x20/+0x24, angle +0x28). Then statics_place(l, 61), wait 1 frame. Creates the camera rig: X005#2(0, leader pos), +0x6C = leader, speeds 8.0/4.0, +0x5D \|= 0x10, script follow. Then X005#13(rig) and camera yaw = gs+0x116 + 0x800. Not called by scenes (export 0 calls it). | code (decomp) | — |
| 4 | 06056304 | object_id_alloc (actor_alloc_id) | `int (void)` | highest used id in 61..90, plus 1; -1 if 90 is taken | code (decomp) | (battle: X007) |
| 5 | 06056334 | unit_obj_slot (actor_slot) | `Obj **unit_obj_slot(int id)` | &table[id] | code (decomp) | X1ASPI_H@0605EC5A(71) |
| 6 | 0605AD84 | object_clear92 (fx_hide) | `int (int k)` | map object k's (0x0605CCA0) byte +92 cleared; returns 4k | code (decomp) | — |
| 7 | 0605ACCC | lid_shut (fx_play_a) | `int (int k)` | map object k (a chest) shut: the lid's angle +6 from 0x2400 down to 0 with a bounce (0x0605B330), a frame each, sound 0x20E at the ninth | code (decomp) | — |
| 8 | 0605AD30 | lid_open (fx_play_b) | `int (int k)` | opened: sound 0x20D, the lid's angle from 0x400 up to 0x2800 (0x0605B350). Examining a chest opens it and shuts it again when nobody has room | code (decomp) | — |
| 9 | 0605A48C | value_change | `void (list, int new, int old, int row, int e, int y)` | a value's change in a window's list: the new value (3 digits) at x 82 (182 with e == 0), y + 15 row, and an up (1) or down (2) icon (slot 10) unless equal | code (decomp) | — |
| 10 | 0605A510 | icon_show | `int (list, int k, int x, int y, int slot)` | icon k (0-3, slot 11) at (x, y) in a window's sprite list, its command kept in 0x0605CC70[slot]; -1 when X003 has no command free. Called by X024 (church) | code (decomp) | X024 |
| 11 | 0605A5D8 | icons_load | `int (void)` | loads texture descriptor 0x0605B2DC ("T_") to 0x060BF000 and makes four 8×8-cell texts (handles 0x0605CC90, layouts 0x0605CC60); 0 | code (decomp) | X1ASPI_C@0605ED12 |
| 12 | 0605A5A8 | texts_free | `int (void)` | releases the 4 texts (0x060139F8); 0 | code (decomp) | X1ASPI_C@0605EC9A |
| 13 | 0605A50C | zero | `int (void)` | returns 0 | code (decomp) | — |
| 14 | 0605477C | wall_hit (map_collide) | `int (Obj *o, vec *p)` | a step of o to p against the walls of o's 128-unit cell (X006#7): within 16 units across a wall and between its ends, or within 16 of an end: the wall's angle + 0x10000; else 0. Used by X005 ops 8 and 24 | code (decomp) | X005 0x0603F492 |
| 15 | 06059A40 | who_for_item | `int (int u, int kind, int a)` | a member picked for an item (from u on) with each member's item window (slot 16): the list scrolls, cancel (GS +0x106 or button 0x80) -1, confirm the member; -1 when u isn't a member | code (decomp) | — |
| 16 | 0605A6E4 | item_info (status_window_open) | `int (int unit, int kind)` | an item's info window (0x0605B2D8) for a unit: class and level; when it may equip it, attack, defence, agility, +0x89, +0x88 and their changes worn (slot 9); else why not (not equipment, how many carried, none, once promoted). Returns X002#42's answer | code (decomp) | — |
| 17 | 0605AA54 | window_close (status_window_close) | `void (void)` | X003#4 on 0x0605B2D8 and the texts freed (slot 12), when open | code (decomp) | — |
| 18 | 0605A454 | item_count (char_count_item) | `int (int char_id, int item)` | Counts the character's 4 halfwords at record+0x30 (low 9 bits) equal to `item`. The 19 HQ-scene calls pass only r4 and ignore r0, so in the field they **do nothing**. They look like a leftover of X007#18 (delete unit object). | code (decomp) | X1ASPI_H@0606068A |
| 19 | 06057674 | field_levelup | `int (int unit)` | a unit's pending EXP applied with the field's level-up messages (X033 at 0x06078000): level, a spell learned or raised, HP, MP, attack, defence, agility, a button; 1 when no level was gained, else 0 | code (decomp) | — |
| 20 | 060559E4 | char_sprite (char_load_sprite) | `void (int char_id, int async)` | Table 0x0605B0F4 (60 × 28 bytes) indexed by char and promotion tier (X002#37) gives (sector, size/16). Loads that sheet to 0x002E8000: async through the face queue (0x06012238), whose callback 0x060559D0 calls X005#9 to register the sheet, or sync (0x060124DC). A character past the 60 rows reads past the table. Church scenes then call X005#7(obj,-1). | code (decomp) | X1ASPI_C@0605F1FA(c,1) |
| 21 | 06055F30 | place_names (place_names_start) | `void (void)` | starts the guide (task 0x06055BB4: the scene header +0x60's places, 12-byte entries ended by -1/-2; the button GS +0x10E shows the next not done, with an arrow model pointing at it); the place GS +0x119 was at shown again at once | code (decomp) | X1DLMANT@0605E094 |

Scene-local wrappers (each scene has a copy, X1AHIRU 0x0605F0F0–0x0605F290) take an NPC id (≤ 0x3FFF:
scene NPC table lookup 0x0605EE14; otherwise id-0x4000 through 0x0605EE6C) and call X005 #5, #22,
#28, #4 (y = current y), #20, or "warp" (#22, then set x/z and clear the target).

#### 4.2 Battle scenes: the same addresses reach X007

All 28 of X007's slots, from the decomp (`decomp/s3/x007.c`, 28 Oct 2026; behaviour in ENGINE_NOTES "The battle
module, X007"). Slot 19 is empty (data). "Unit" is a character 0-59 or a monster 128-187; the object table
(0x0605DCD0) holds 192 entries, 61-90 for map objects.

| slot | X007 target | name | C prototype | meaning | conf | example |
|---|---|---|---|---|---|---|
| 0 | 0605A1D0 | battle | `int battle(void)` | The whole battle (X002's main loop calls it): start, rounds, turns, the end. Returns 1 won, 2 lost, 62 left, 61 resume later (flag 0x109), 0x309 quit from the map menu, or a battle file slot's answer | code (decomp) | — |
| 1 | 0605B9F4 | unit_obj | `Obj *unit_obj(u32 id)` | The object of id (≤ 191), else 0 | code (decomp) | X1BTL303@0605E648(138) |
| 2 | 0605B67C | statics_place | `void statics_place(const Static *l, int id)` | 24-byte entries ended by code -1 (code, flag: -1 none, bit 12 shown while set else while clear; script; x, y, z; angle), the list kept in 0x06023AA0's first free word. Codes 0-59 are the characters themselves; codes up to 0x2705 take ids from `id` on (up to 90). Animation 1, angle, script, cell, +97 1 under flag 0x22E else 3 | code (decomp) | — |
| 3 | 0605B87C | map_enter | `void map_enter(const Static *l)` | The map's objects placed around the leader: the lists and unit objects cleared, the leader (unless flag 0x103) at GS +28.. with angle GS +40, then `l` from id 61, a frame, the camera object following the leader, camera angle GS +0x116 + 0x800 | code (decomp) | — |
| 4 | 0605B998 | object_id_alloc | `int object_id_alloc(void)` | One past the highest map id in use (61-90; 61 when none), -1 when 90 is taken | code (decomp) | X1BTL316@0605E922 |
| 5 | 0605B9C8 | unit_obj_slot | `Obj **unit_obj_slot(int id)` | &table[id] | code (decomp) | X1BTL316@0605EB04 |
| 6 | 06055448 | object_clear92 | `int object_clear92(int k)` | Map object k's byte +92 cleared (when it exists) | code (decomp) | — |
| 7 | 06055390 | lid_shut | `int lid_shut(int k)` | Map object k (a chest) shuts: its lid's angle +6 from 0x2400 down to 0 with a bounce, 16 steps, a frame each, sound 0x20E at the ninth (29 Oct 2026: called open before, the tables say otherwise) | code (decomp) | — |
| 8 | 060553F4 | lid_open | `int lid_open(int k)` | Opens it: sound 0x20D, its lid's angle from 0x400 up to 0x2800, 16 steps (examining a chest opens it, and shuts it again when nobody has room) | code (decomp) | — |
| 9 | 0605B054 | value_change | `void value_change(list, int new, int old, int row, int col, int y)` | A stat's new value (3 digits) in a window list with an up (1) or down (2) icon (slot 10) | code (decomp) | — |
| 10 | 0605B0D8 | icon_show | `int icon_show(list, int k, int x, int y, int slot)` | Icon k (0-3, slot 11) at (x, y) in a window's sprite list; -1 when X003 has no command free | code (decomp) | — |
| 11 | 0605B1A0 | icons_load | `int icons_load(void)` | The four 8 x 8 icons decompressed to 0x060BF000 and laid out | code (decomp) | — |
| 12 | 0605B170 | texts_free | `int texts_free(void)` | Their four text handles freed | code (decomp) | — |
| 13 | 0605B0D4 | — | `int f(void)` | Returns 0 | code (decomp) | — |
| 14 | 06055558 | ground_obj_create | `Obj *ground_obj_create(Obj *o, int n)` | A ground marker at o (size n: 0x1400 n - 0x400), stopped, with its draw and ground-height callbacks | code (decomp) | — |
| 15 | 06059998 | units_list | `int units_list(s16 *out)` | The units with HP on the active front (monsters not of side 9) into out (-1 ended; may be 0); their count | code (decomp) | — |
| 16 | 06056620 | unit_vanish | `int unit_vanish(int id)` | The unit shrinks and spins for 3 frames, its object is freed (slot 18), then X003#23(id, 1). The object must exist | code (decomp) | X1BTL303@0605E3FE |
| 17 | 060569F8 | map_reset | `int map_reset(void)` | The map set up again (callbacks cleared, X005#33/#0, sheets, X003#0, X006#0, the battle file's slot 0, X006#6(2), the camera object, slot 16), then X002 slot 68 (begin cutscene): its result | code (decomp) | X1BTL305@0605E596 |
| 18 | 06055070 | unit_obj_free | `void unit_obj_free(u32 id)` | Ids 0-59 and 128-187: X005#12, then the entry cleared | code (decomp) | X1BTL328@060608A6(174) |
| 19 | — | — | — | Data (0x0605DC00), not a stub | code | — |
| 20 | 06054E14 | unit_sprite_refresh | `int unit_sprite_refresh(int id)` | Every sheet registered again (slot 24), then X005#7(obj, -1) | code (decomp) | X1BTL321@0605E634 |
| 21 | 060563DC | unit_appear | `void unit_appear(int id)` | The unit appears on its cell: a ground marker comes down to it, it grows and spins in (16 frames), sound 0x22F, message 0x97C | code (decomp) | — |
| 22 | 060565F8 | objects_spawn | `int objects_spawn(const s16 *list)` | Slot 21 for each id of a -1-ended list | code (decomp) | — |
| 23 | 0605C4D4 | bosses_down | `int bosses_down(void)` | Bosses (X012 export 57) among 0x80-0xBB: -1 none, 0 one still has HP, 1 all down | code (decomp) | — |
| 24 | 06054DB4 | sheets_register | `int sheets_register(void)` | Every loaded sprite sheet registered again (characters', others', the scene's at 0x00210000) | code (decomp) | — |
| 25 | 060572EC | action_subject | `int action_subject(int unit, const s16 *act)` | The unit an action is shown on (monster 0xB5 next to a spell-66 caster; for 0xA3 the first 0x9E; for 0xBB the first 87), else unit | code (decomp) | — |
| 26 | 060550BC | unit_obj_replace | `void unit_obj_replace(u32 id, Obj *o)` | The unit's object freed and o put in its place (nothing when the entry is empty) | code (decomp) | — |

#### 4.3 X011, the battle menus (0x06068000; X021 has the address in the field)

All of X011's slots, from the decomp (`decomp/s3/x011.c`, 28 Oct 2026; behaviour in ENGINE_NOTES "The battle menus,
X011"). Slots 0-7 and 24 are data words (image and table addresses; ENGINE_NOTES lists them). A battle file wanting
the yes/no question or a status window calls 13 or 19/20; the menus belong to X007's player turn. In the field X021
has the same yes/no question at slots 13 and 14 (X022's ask_yes_no, the churches); shops and churches also call its
15-17, not checked against X011's.

| slot | X011 target | name | C prototype | meaning | conf | example |
|---|---|---|---|---|---|---|
| 8 | 06069790 | spell_pick | `int spell_pick(int unit, int *level, void (*cb)(int))` | The spell menu, then the level (cb gets entry, then (level << 8) + entry). Returns the entry (spells with row byte 3 left out, the rest packed), -1 cancelled | code (decomp) | X007 pool 0x06057D20 |
| 9 | 060698D8 | item_pick | `int item_pick(int unit, void (*cb)(int), int y)` | The item menu on the unit's four items, the description window at y (0: 0xA0). Returns the slot, -1 cancelled or no items (message 0x953) | code (decomp) | X007 (6 sites) |
| 10 | 0606AF64 | menu10 | `int menu10(void)` | An icon menu (messages 0x3E-0x41, images unpacked from X011's own variables at 0x0606F430). Returns the icon, -1 | code (decomp) | no caller |
| 11 | 0606B040 | item_menu | `int item_menu(void)` | Use, give, equip, drop (messages 0x56-0x59). Returns the icon, -1 | code (decomp) | X007 pool 0x06057E34 |
| 12 | 0606B134 | answer | `int answer(void)` | The yes/no question at its usual place (slot 14 (0, 0)) | code (decomp) | X002 pool 0x0602CC0C, X007 |
| 13 | 0606B148 | answer_at | `int answer_at(int pos)` | The yes/no question (slot 14 (0, pos)) | code (decomp) | 33 battle files, X1BTL306 pool 0x06062270 |
| 14 | 0606B15C | question | `int question(int mode, int pos)` | Yes (x 107) and no (0xD6) icons and a label at y 212 - 168 pos (mode 0) or pos; left and right choose. Returns 0 yes, 1 no or cancelled, -1 no sprite command free | code (decomp) | — |
| 15 | 06068F38 | icon_compose | `u8 *icon_compose(const u8 *a, const u8 *b, int mode)` | A 24 x 24 icon into 0x0606F1B0: mode 0 b over a (b's 0 transparent), 1 a alone | code (decomp) | — |
| 16 | 06068144 | icon_menu | `int icon_menu(Menu *m, int start, void (*cb)(int))` | The four-icon menu on a record that slot 17 made (layout by its kind +0xDC: 0 commands, 1 spells, 2 items, 3 items without descriptions). Returns the icon, -1 cancelled or no window | code (decomp) | — |
| 17 | 06068B60 | menu_open | `int menu_open(Menu *m)` | A menu record's layout, icon images and sprite commands. -1 when X003 had no command free | code (decomp) | — |
| 18 | 060695AC | battle_menu | `int battle_menu(int unit, int start, int special, void (*cb)(int))` | Attack, magic, item, special (special 1-4 sets the fourth icon and message 0x52-0x55), starting on icon start; unit unused. Returns the icon, -1 cancelled | code (decomp) | X007 pool 0x06057BF0 |
| 19 | 06069B60 | status_open | `int status_open(int unit, int side)` | The unit's status window: side 0 top right with the land effect window, 1 bottom left. Returns 0 | code (decomp) | X1BTL303 pool 0x0605E630, X007 |
| 20 | 06069EDC | status_close | `int status_close(int side)` | Closes it (side 0 also the land effect window), a frame. Returns 0 | code (decomp) | X1BTL303 pool 0x0605E618, X007 |
| 21 | 060699E8 | map_menu | `int map_menu(void)` | The battle map's menu (messages 0x46-0x49). Returns the icon, -1 | code (decomp) | X007 pool 0x060595BC |
| 22 | 0606AD28 | status_list | `int status_list(int unit, s8 *out, int mode)` | The unit's status icons (1 Sleep .. 10 frozen) into out, 3 at most; mode 1 stops at the first (returns 1). Else 0 | code (decomp) | — |
| 23 | 06069ACC | status_test | `void status_test(void)` | A test of the status windows on characters 0 and 1 (changes their HP and MP); never returns | code (decomp) | no caller |
| 25 | 0606B8B4 | land_open | `int land_open(int unit, int x, int y)` | The land effect window (26 x 34) and its task. Returns the task's | code (decomp) | — |
| 26 | 0606B928 | land_close | `void land_close(void)` | Closes it and removes the task | code (decomp) | — |
| 27 | 06059950 | unit_terrain | `int unit_terrain(int unit)` | The terrain under a unit (attribute map 0x060B6000, low nibble); 0 for -1 | code (decomp) | — |

#### 4.4 X017, the member list and status pages (0x06088000, file 0x1D3; X014, X018, X032, X035 share the address)

All of X017's slots, from the decomp (`decomp/s3/x017.c`, 28 Oct 2026; behaviour in ENGINE_NOTES "The member list and
status pages, X017"). X008 (the field menu) and X007 (the battle map menu, the free-look cursor) call 0, 1 and 3;
X008 also 5.

| slot | X017 target | name | C prototype | meaning | conf | example |
|---|---|---|---|---|---|---|
| 0 | 06088248 | member_list | `int member_list(int unit)` | The member list (gold, worn items, spells, items, portrait; three list pages) starting on unit. Returns the member confirmed, -1 cancelled or unit not listed, 0 when a window can't be made | code (decomp) | X007 0x060594CC (Member), X008 return 0x060556C0 |
| 1 | 0608AA88 | status_page | `int status_page(int unit)` | A member's status pages (statuses and stats, spells, class and items, friendship); 8 / 0x80 show the member before / after. Returns 1 confirmed, -1 cancelled or no window, 0 | code (decomp) | X007 0x060594CC, X008 return 0x060556CC |
| 2 | 06088850 | unit_view | `int unit_view(int unit)` | Any unit's summary (a monster too; "BOSS"). Returns 1 confirmed, -1 cancelled or no window | code (decomp) | — |
| 3 | 06088C4C | unit_pages | `int unit_pages(int unit)` | The summary, then for a character of the force the status pages, until the summary is cancelled. Returns 0 | code (decomp) | X007 0x06058EB8 (free look) |
| 4 | 060881A8 | test | `void test(void)` | Character 0's summary forever | code (decomp) | no caller |
| 5 | 0608A16C | marks | `int marks(Win w, Spr *rec, int n, int x, int y, int mode)` | Four 16 x 8 marks 17 apart in four sprite records, the first n filled (mode 0 show, 1 again). Returns 0 | code (decomp) | X008 return 0x06059202 |
| 6 | 0608D5C8 | face_clear | `int face_clear(void)` | The portrait buffer (0x060BA000) filled with 0x9000. Returns 0 | code (decomp) | X024 (churches) |
| 7 | 0608D690 | face_draw | `int face_draw(Win w, Spr *rec, int face, int x, int y, int mode)` | A 64 x 64 portrait: face 0-59 a character's (by tier), 0x80 \| n FACE64M slot n; mode 0 makes the sprite, 1 reuses it. Returns 0, -1 for another mode | code (decomp) | X024 (churches) |

#### 4.5 X021, the field menus (0x06068000, file 0x1D6; X011 has the address in battle)

All of X021's slots, from the decomp (`decomp/s3/x021.c`, 28 Oct 2026; ENGINE_NOTES "The field menus, X021"). The same
menus as X011's slots 8-17 (4.3), slot 18 its command menu. Slots 0-7 are data words (as X011's). Callers: X008 (the
field: 8-12, 15), X022 and 70 scene files (13), shops, churches, the HQ and X035 (14-17).

| slot | X021 target | name | C prototype | meaning | conf | example |
|---|---|---|---|---|---|---|
| 8 | 06069708 | spell_pick | `int spell_pick(int unit, int *level, void (*cb)(int))` | As X011's; -1 at once when the first spell slot is empty | code (decomp) | X008 |
| 9 | 06069870 | item_pick | `int item_pick(int unit, void (*cb)(int), int y)` | As X011's, without the "no items" message; description window at y (0: 0x9D) | code (decomp) | X008 |
| 10 | 0606954C | main_menu | `int main_menu(void)` | The field's main menu (messages 0x3E-0x41). Returns the icon, -1 | code (decomp) | X008 0x06055780 |
| 11 | 06069628 | item_menu | `int item_menu(void)` | Use, give, equip, drop (0x56-0x59) | code (decomp) | X008 |
| 12 | 06069980 | answer | `int answer(void)` | The yes/no question at its usual place | code (decomp) | X002, X008, X1DREAM |
| 13 | 06069994 | answer_at | `int answer_at(int pos)` | The yes/no question at pos | code (decomp) | X022 0x06070CB4, 70 scene files |
| 14 | 060699A8 | question | `int question(int mode, int pos)` | As X011's | code (decomp) | X023, X024, X026, X027 |
| 15 | 06068ED8 | icon_compose | `u8 *icon_compose(const u8 *a, const u8 *b, int mode)` | As X011's | code (decomp) | X008, X023, X024, X027, X1SHOP_T |
| 16 | 060680E4 | icon_menu | `int icon_menu(Menu *m, int start, void (*cb)(int))` | As X011's | code (decomp) | X023, X024, X026, X035 |
| 17 | 06068B00 | menu_open | `int menu_open(Menu *m)` | As X011's | code (decomp) | X023, X024, X026, X035 |
| 18 | 06069EF0 | command_menu | `int command_menu(void)` | X011's map menu with messages 0x42-0x45 | code (decomp) | — |

#### 4.6 X014, the combat scenes (0x06088000, file 0x1D0; X017, X018, X032, X035 share the address)

All of X014's slots, from the decomp (`decomp/s3/x014.c`, 28 Oct 2026; behaviour in ENGINE_NOTES "Combat scenes,
X014"). Slots 0-91 and 133 are exports (`mov.l @(8,pc),r0; jmp @r0`), 92-132 data words. X007 calls 33 (the
scene) and, ahead of it, 38, 60, 73, 74 and 77; the rest are X014's own and the effect sections' (EFFECT.BIN code at
0x06048D00 calls back into the slots). A Model is a side's 448-byte record (*0x06099E3C, *0x06099E40).

| slot | X014 target | name | C prototype | meaning | conf | example |
|---|---|---|---|---|---|---|
| 0 | 06094854 | preload | `int preload(int model)` | A model file queued (an entry of its pack up to 0x1FFF, else its own file). Returns the queue's result, -1 for none | code (decomp) | X007 |
| 1 | 060953AC | anim_preload | `void anim_preload(Model *m, int id)` | The model's loadable animations before id read into its buffer now | code (decomp) | — |
| 2 | 06095424 | anim_load | `void anim_load(Model *m, int id)` | A loadable animation queued (0x060A0000, unpacked by the scene's task) | code (decomp) | — |
| 3 | 06098288 | model_free | `void model_free(Model *m)` | The model's effects ended, its parts freed | code (decomp) | X014 |
| 4 | 060940C8 | model_pos | `void model_pos(Model *m, int x, int y, int z)` | Position (+0x20) | code (decomp) | — |
| 5 | 060940E8 | model_turn | `void model_turn(Model *m, int x, int y, int z)` | Rotation, 16-bit angles (+0x38) | code (decomp) | — |
| 6 | 060940D8 | model_scale | `void model_scale(Model *m, int x, int y, int z)` | Scale (+0x2C) | code (decomp) | — |
| 7 | 060982E8 | model_parts | `void model_parts(Model *m, void (*fn)(Part *))` | fn on every part | code (decomp) | — |
| 8 | 0609834C | model_items | `void model_items(Model *m, void (*fn)(Item *))` | fn on every part's items | code (decomp) | — |
| 9 | 06098410 | model_items_placed | `void model_items_placed(Model *m, void (*fn)(Item *))` | The same with each part's placement on the matrix (the model's too) | code (decomp) | — |
| 10 | 06098448 | model_items_local | `void model_items_local(Model *m, void (*fn)(Item *))` | The same without the model's own placement | code (decomp) | — |
| 11 | 06095C40 | model_render | `void model_render(Model *m, Vec *light)` | The model drawn under light (colour table, parts, shadow, landing dust, glow ribbons) | code (decomp) | — |
| 12 | 06096134 | model_light | `void model_light(Model *m, int k)` | Its parts' light table k (-1: its own, +0x118) | code (decomp) | — |
| 13 | 06096200 | model_attr | `void model_attr(Model *m, const Attr *a)` | Every polygon given the attributes a (a colour 0x7FFF kept) | code (decomp) | — |
| 14 | 06096310 | model_textures | `void model_textures(Model *m)` | Textured polygons moved to the model's texture slots | code (decomp) | — |
| 15 | 060968EC | model_anim | `void model_anim(Model *m)` | The animation's frame (events, ends, holds) | code (decomp) | X014 |
| 16 | 06096C3C | anim_wait | `void anim_wait(Model *m)` | Frames waited while it plays (120 at most) | code (decomp) | — |
| 17 | 06096E6C | anim_start | `void anim_start(Model *m, int id)` | Animation id from its first frame | code (decomp) | — |
| 18 | 06096FB8 | anim_play | `void anim_play(Model *m, int id)` | The same, a loadable one loaded first | code (decomp) | — |
| 19 | 06097490 | anim_seek | `void anim_seek(Model *m, int id, int frame)` | Animation id from frame | code (decomp) | — |
| 20 | 060975C8 | anim_speed | `void anim_speed(Model *m, int v)` | Speed, 16.16 (not below 0) | code (decomp) | — |
| 21 | 060975DC | anim_dir | `void anim_dir(Model *m, int d)` | Direction 1 or -1 | code (decomp) | — |
| 22 | 0609566C | model_move | `void model_move(void *src, void *dst)` | Model data moved (0x800 bytes), its addresses with it | code (decomp) | — |
| 23 | 0609572C | model_rebase | `void model_rebase(Model *m, void *base)` | Its data said to be at base (the parts' lists moved by the difference x 24) | code (decomp) | — |
| 24 | 060963B8 | anim_find | `AnimEntry *anim_find(Model *m, int id)` | An animation's entry, 0 for none | code (decomp) | — |
| 25 | 060963A0 | anim_first | `int anim_first(AnimEntry *e)` | Its first frame in the tracks | code (decomp) | — |
| 26 | 06093BB4 | model_mid | `void model_mid(Model *m, Vec *out)` | Its point 1, else 9 | code (decomp) | — |
| 27 | 06093A60 | model_pt | `void model_pt(Model *m, int k, Vec *out)` | Point k (9, 1, 32, 16, 17, 48 as last drawn) | code (decomp) | — |
| 28 | 060939AC | model_point | `void model_point(Model *m, int k, Vec *out)` | Point k searched in the parts | code (decomp) | — |
| 29 | 06094080 | model_centre | `void model_centre(Model *m, Vec *out)` | Point 1 (else 9) as placed | code (decomp) | — |
| 30 | 06098AA8 | ramp_of | `u16 *ramp_of(int k)` | Colour ramp k (0x0609A91C) | code (decomp) | — |
| 31 | 06098AB8 | ramp_set | `void ramp_set(int k, u16 *r)` | Colour ramp k set | code (decomp) | — |
| 32 | 06095950 | part_draw | `void part_draw(Part *p)` | A part tree drawn (the model *0x0609CFCC) | code (decomp) | — |
| 33 | 06089A4C | scene | `void scene(int unit0, int unit1, int a, int b)` | The combat scene (ENGINE_NOTES "Combat scenes, X014") | code (decomp) | X007 0x0605A9AC |
| 34 | 060892C8 | place | `void place(int a, int b)` | The sides' models placed | code (decomp) | — |
| 35 | 060896BC | effect_load | `int effect_load(int id)` | A spell's or special's EFFECT.BIN section loaded to 0x06048D00 | code (decomp) | — |
| 36 | 060896F4 | side_new | `void side_new(int side, int unit, int model, int pose, int d)` | A side's model loaded | code (decomp) | — |
| 37 | 06089758 | side_free | `void side_free(int side)` | A side's model freed | code (decomp) | — |
| 38 | 0608F48C | stage_queue | `void stage_queue(int a, int b)` | The stages' files queued | code (decomp) | X007 |
| 39 | 0608F4C0 | stages_load | `void stages_load(int a, int b)` | The stages loaded | code (decomp) | — |
| 40 | 0608F1A8 | set_D2B8 | `void set_D2B8(int v)` | The scenery's colour ramp number | code (decomp) | — |
| 41 | 06095760 | quat_matrix | `void quat_matrix(const int *q, int *m)` | A quaternion as a 3 x 4 matrix | code (decomp) | — |
| 42 | 0608BC94 | effect_done | `void effect_done(void)` | The effect section ended | code (decomp) | — |
| 43 | 06094660 | file_size | `int file_size(int file)` | A file's size in bytes (0 for -1) | code (decomp) | — |
| 44 | 0609412C | part_count | `int part_count(Model *m, int k)` | Its parts numbered k | code (decomp) | — |
| 45 | 0608DCD8 | cam_angle | `int cam_angle(int mode, int a)` | A camera angle | code (decomp) | — |
| 46 | 0609768C | event_frame | `int event_frame(Model *m, int id, int kind, int n)` | Event n of kind in animation id: its frame | code (decomp) | — |
| 47 | 0609776C | event_count | `int event_count(Model *m, int id, int kind)` | Events of kind | code (decomp) | — |
| 48 | 060977E8 | hit_count | `int hit_count(Model *m, int id)` | Hits (events of kind 6) | code (decomp) | — |
| 49 | 0608A540 | hit_flash | `void hit_flash(int side, int a, int b, int c)` | A hit's colour flash | code (decomp) | — |
| 50 | 0608A6C0 | flash_end | `void flash_end(int n, int stop)` | The flash ended | code (decomp) | — |
| 51 | 0608A710 | flash_on | `int flash_on(void)` | A flash running | code (decomp) | — |
| 52 | 0608A8D4 | zoom_to | `void zoom_to(int to, int rate)` | The zoom moved | code (decomp) | — |
| 53 | 0608DEFC | cam_path | `void cam_path(int c, void (*fn)(void))` | A camera path | code (decomp) | — |
| 54 | 0608DB30 | cam_point | `int cam_point(Model *m, Vec *out, int mode)` | A camera point on a model | code (decomp) | — |
| 55 | 06092A44 | streak_new | `void *streak_new(const Vec *a, const Vec *b, int colour, int delay)` | A streak effect from a to b | code (decomp) | — |
| 56 | 06089908 | anim_pick | `int anim_pick(Model *m, int anim, int arg)` | An action's animation | code (decomp) | — |
| 57 | 0609851C | fx_attach | `Fx *fx_attach(Model *m, void (*step)(Fx *, Model *))` | A per-frame effect on a model (32 records, "PC_FUNC"); the running one when it has it | code (decomp) | — |
| 58 | 0609855C | fx_end | `void fx_end(Fx *f)` | An effect ended | code (decomp) | — |
| 59 | 06098568 | fx_end_all | `void fx_end_all(Model *m, void (*step)(Fx *, Model *))` | A model's effects with that step (0: all) ended | code (decomp) | — |
| 60 | 06090468 | stage_of | `Scenery *stage_of(int map)` | A map's scenery record (0x06099EDC) | code (decomp) | X007 |
| 61 | 06090464 | const_2D | `int const_2D(void)` | Returns 0x2D | code (decomp) | — |
| 62 | 0609050C | backdrop_entry | `int backdrop_entry(int map)` | Its BTLENKEI.DAT entry | code (decomp) | — |
| 63 | 06090524 | backdrop_queue | `int backdrop_queue(int n)` | BTLENKEI.DAT entry n queued | code (decomp) | — |
| 64 | 06090550 | backdrop_load | `void backdrop_load(void)` | The backdrop unpacked into VDP2 RAM | code (decomp) | — |
| 65 | 06090788 | backdrop_layer | `void backdrop_layer(void)` | Its layer set up | code (decomp) | — |
| 66 | 06088C88 | debug_level | `void debug_level(int n)` | The debug display's level | code (decomp) | — |
| 67 | 0608AB70 | fade | `void fade(int n)` | Colour fade | code (decomp) | — |
| 68 | 0608A9FC | fade_back | `void fade_back(int n)` | Fade back | code (decomp) | — |
| 69 | 060901BC | scenery_init | `void scenery_init(int map)` | The scenery's colours, light and sky | code (decomp) | — |
| 70 | 0609155C | quad_draw | `void quad_draw(const Vec q[4], void *sprite)` | A quad drawn with a sprite record | code (decomp) | — |
| 71 | 0609160C | billboard | `void billboard(const Vec *p, void *sprite, int angle, int w, int h)` | A camera-facing quad | code (decomp) | — |
| 72 | 06091794 | spreff_new | `void *spreff_new(void (*step)(void *))` | A sprite effect (170 records, "SPREFF") | code (decomp) | — |
| 73 | 06098AC8 | model_of_unit | `int model_of_unit(int unit)` | A unit's model: a character's id x 16 + tier x 4 + X002 export 64; a monster's 0x2000 + kind's (0x06099DE0), four swapped for files | code (decomp) | X007 |
| 74 | 06098CC4 | model_file | `int model_file(int model)` | A model's file (0x396 for a missing one; -1 with debug flag 0x120) | code (decomp) | X007 |
| 75 | 06098D34 | const_3B0 | `int const_3B0(void)` | Returns 0x3B0 | code (decomp) | — |
| 76 | 06098D3C | monster_models | `int monster_models(void)` | Returns 0xD2 | code (decomp) | — |
| 77 | 060904AC | stage_file | `int stage_file(int map, int k)` | A side's stage file (0x2BB for a dummy) | code (decomp) | X007 |
| 78 | 06098F28 | effect_slot | `int effect_slot(int id)` | A spell's or special's EFFECT.BIN slot (ENGINE_NOTES) | code (decomp) | — |
| 79 | 06098F94 | const_74 | `int const_74(void)` | Returns 74 | code (decomp) | — |
| 80 | 06098E3C | miss_kind | `int miss_kind(int unit)` | A target's miss kind (0, 1 dust, 2 spray) | code (decomp) | — |
| 81 | 06098BB4 | weapon_pose | `int weapon_pose(int model, int item)` | A model's pose for a weapon (table 0x0609A9E0) | code (decomp) | — |
| 82 | 0608B108 | effect_run | `int effect_run(void)` | The effect section's entry | code (decomp) | — |
| 83 | 0608B128 | effect_end | `void effect_end(void)` | Its clean-up | code (decomp) | — |
| 84 | 0608F160 | stages_flag | `void stages_flag(void)` | The stages' flag | code (decomp) | — |
| 85 | 06098F98 | effect_slot_is38 | `int effect_slot_is38(int id)` | Slot 38 | code (decomp) | — |
| 86 | 06098C24 | pack | `const Pack *pack(int n)` | A model pack's record {file, entry size, entries' mask} | code (decomp) | — |
| 87 | 06099734 | fit_clear | `void fit_clear(void)` | The camera fit's points cleared | code (decomp) | — |
| 88 | 06099740 | fit_add | `void fit_add(const Vec *p, int r)` | A point and radius added (8 at most) | code (decomp) | — |
| 89 | 06099784 | fit_angles | `void fit_angles(int x, int y)` | Its view angles | code (decomp) | — |
| 90 | 0609979C | cam_fit | `void cam_fit(int back)` | The camera fitted round the points: position 0x0609D4E0, target 0x0609D4D0 | code (decomp) | — |
| 91 | 06099798 | nothing | `void nothing(void)` | — | code (decomp) | — |
| 133 | 06091FAC | ember_new | `void *ember_new(const Vec *p)` | An ember sprite effect at p | code (decomp) | — |

### 5. Notes for the SDK

- Spawning an NPC: `o = obj_create(0x1000|sprite, x, y, z); obj_set_anim(o, 1); o->angle = a;
  obj_set_script(o, script); *actor_slot(id) = o;`. Alternatively, use X008#2 with a placement list
  (handles flags and ids).
- Moving: `obj_move_to(o,x,y,z); obj_wait_move(o);`, or script `[3,x,y,z, 1, 16]` followed by
  `obj_wait_script(o)`.
- Removing an actor: `obj_free(o); *actor_slot(id) = 0;`. Hiding without freeing: set the low nibble of
  +0x5C to 0 (as X008#6 does).
- Map edits: §3 sequence. Lighting: X006 #27, #24, #25, #13. Sky: X006#30. Shake: X005#36.

## Open questions

- (answered 18 Oct 2026, Beetle, `scenes/test_emotes`) The emote balloons (X022 slot 95): 0 "!" (surprise), 1 a sword, 2 a shield, 3 a flag, 4 a heart, 5 "..." (silence), 6 a light bulb (an idea), 7 "?", 8 a sweat drop, 9 an anger mark, 10 an angry face, 11 a blushing face; 12-15 repeat 0.
- The meaning of the portrait flags (0x80/0x800, usually 128) and of X022 slot 41's three sprite modes is not known.
- X022 slot 10 (`*(0x06023AB0) = p`, 27 sites, a scene table) has no known reader yet.
- Several X012 AI-strategy slots and slots 10, 20, 21, 47, 58 and 64 are marked guess.
- Two likely scene bugs:
  - X1BTL308@0605E284 calls X022 actor_set_pos after X012 has been reloaded, so X012 slot 35 runs instead.
  - HQ scenes call X008 slot 18 (count items) with one argument and ignore the result, probably a leftover call to
    X007's delete-unit.
- Tools (scratchpad `sceneapi/`):
  - `census.py` / `report.py MOD [slots]` give the call-site census;
  - `census2.py` / `census3.py` / `report2.py` give the corrected battle context;
  - `fn.py MOD ADDR` prints an annotated function;
  - `seq.py X022#n r5` shows which calls come before and after a slot;
  - `jt.py MOD` dumps a jump table;
  - `*.lst` are full module listings.
