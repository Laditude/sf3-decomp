# Making a town

A walk through the scene editor for a town of your own (a Gaiden chapter's, or a new stop in a scenario): its
rooms, people, shops, church and doors, and how to test it. Each step points at the part of
`SCENE_EDITOR.md` that has the detail. Everything here was checked in Beetle (build 80, 19 Oct 2026).

## 1. The rooms

A town in SF3 is several scenes: the streets, the houses and shops, the church, maybe an HQ. Each of yours is a
compiled scene on one of the game's rooms (its map, walls and doors); the map can be repainted (`Painting the map`).

- **New scene** (header): pick the bank (S3, S1, S2, PD, or a Gaiden bank 4 / 5) and the room. A scene number
  comes with it (S3 190 and up; S1 173+, S2 206+, PD 64+).
- **Shops and the blacksmith** work on any room. A **church** or an **HQ** needs one of the game's church or HQ
  rooms as its base (S3's churches: 44, 54, 58, 63, 68, 82, 87, 91, 97, 105, 115, 119): their counters keep working.
- **The room's own start event** runs before yours. On a story room it may be an arrival cutscene (X1AIRO's plays
  while flag 0x8F0 is clear); **Check all** says which rooms do. Untick Settings' "the room's own start event
  first" to leave it out.

## 2. People

- **+ Actor** puts someone on the map: a room person's sprite or a character. Their **idle** (inspector): stands,
  wanders, paces between two cells, looks around (`Room people's idle behaviour`).
- What they say: `talk to Elder:` in the script, then lines (`Elder: Welcome to Airo.`). Conditions from the **If...**
  button: a story flag, who is in the force, what someone carries, a counter (`Colours, counters, the force, items`).
- People who appear only at some point: an actor's condition (shown while a flag is set or clear), or
  `[Elder appears at 12,8]` in an event.

## 3. Shops, the blacksmith, the church

- A shopkeeper: `talk to Merchant:` then `[Merchant opens the weapon shop 6]` (weapons 1-20, items 101-120: the
  bank's lists), or a list of your own: `[Merchant opens an item shop: Medical Herb, Antidote Herb, greeting "Fresh
  today!"]`. The game's shop lines come with it (`Shops`).
- A smith: `[Smith opens the forge, face 0x118]` (rare materials such as mithril into equipment).
- A church: a scene on a church room; its counter runs the church. From your own priest: `talk to Priest:` then
  `[room event examine 1]` (the **Room...** button lists the room's events).
- Reading how the game does it: **Game scenes** opens any game room read only; under its events, `-> in a script:`
  lines give the direction that does the same.

## 4. Doors

- **Settings > doors**: each exit cell of the map and the scene and entry it leads to. "until flag": the door
  leads somewhere else first, until that flag is set (a cutscene the first time the player leaves).
- Arrival points (where the player stands coming in): drag them on the map, **+ Arrival** adds one.
- The **campaign map** shows the town among the game's scenes: what leads in and out, and each scene's story flags
  with the scenes that set them.

## 5. Story

- Flags: name them in the **Flags** list (S3's free range for scenes: 0xF88-0xFBF); `[set flag F]` in an event.
- A counter (a number 0-255 in 8 flags): `counter Visits = 0xF98`, `[add 1 to Visits]`, `if Visits is 3:`.
- Joining the force: `[Kate joins]`; leaving it: `[Kate leaves the force]`; items: `[give Medical Herb to Kate]`.
- Cutscenes: walking, paths, gestures, the camera (pans, the rig), captions, portraits, colour (`The action bar`,
  `Directing the camera`, `Paths, gestures, placing at once`).

## 6. Testing

- The **timeline** plays the event in the editor; the **assume** box picks which branch (flags, the force, items,
  counters).
- **Run in game** builds the test image and plays the scene in the emulator with the same assumptions ("as
  assumed") and, if you give one, a **force** of your choosing. The flags and counters the script uses show live
  under the picture.
- **Check all** (header) before a build: missing scenes behind doors, flags tested but never set, rooms that play
  a cutscene first, objects on blocked cells.
- **Ctrl+K** finds any direction by a word ("shop", "heals", "camera").
