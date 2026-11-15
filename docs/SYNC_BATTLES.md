# Sync battles: design draft (11 Nov 2026, for the user's review)

The chronological cut (`Work/incoming/chrono_2026-11-11/chrono cut.xlsx`, `CAMPAIGN.md`) has three battles where the
forces fight together:

| Sync battle | Scenarios' battles | From the draft |
|---|---|---|
| 1 | S1 B8 + S2 B5 | "Perspective switches per turn." |
| 2 | S1 B15 + S2 B10 | Dantares: flanked; Campbell: Medion surprises them; Benetram thanks Medion; "when the player regains control of Synbios, perspective switches after each turn" |
| 3 | S3 B30 + a new battle for Synbios (BX) + one for Medion (BX), then S3 B31 | three forces |

## What the engine already does (decomp, S3's engine)

- **One placement table per force:** every battle file has up to four placement tables. Deployment fills **every**
  table at once: each force's characters fill its own empty slots, by their force number. S3's multi-force battles
  use tables 1, 2 and 3 together (`BATTLE_TABLES.md` "Deployment").
- **Switching who is controlled:** game state +0x101 (the force the engine runs as, which decides whose units are
  shown and moved) and +0x102 (the controlled force) can change mid-battle. Front mode +0x103 = 3 rotates forces
  1 → 2 → 3 at the start of each round (S3 battles 328 and 329, through X002 export 83). Mode 1/2 alternates a
  second army each round (table 4, S3 battle 303). Both fade and reload the camera on the switch.
- **Loss conditions:** Synbios, Medion, Gracia or Julian at 0 HP loses the battle, deployed or not. Other losses
  are scripted per battle.
- **Experience:** every character earns EXP for its own actions, whichever force it belongs to.
- **Saves:** a save holds every character's force number, so both forces' members and their state live in one
  save (late S3 saves already hold all three forces).

So a sync battle needs no new deployment or save machinery. The open questions are the rules of play.

## Proposed structure

- **One battle file per sync battle, based on one of the two original battles** (its map, enemies and script),
  with a placement table for each force: table 1 Synbios, table 2 Medion (table 3 Julian for battle 3). The other
  scenario's battle is not played; the sync battle replaces both in the chronological cut. In single-campaign play
  (Definitive with one scenario, or one campaign of Definitive with all four) the original battles stay as they are.
- **Switching:** the engine's own mode (forces take turns by round, with a short fade and camera move to the
  active force) costs no new engine code and matches S3's penultimate battle. Switching on *every unit's turn*
  (whoever acts, their force's portraits and camera) is possible but needs new engine code and is harder on the
  player's view; I suggest the round-based switch unless you want the other.
- **Arrivals:** battle 2's script (Medion flanking the enemy) fits the existing reserve units: Medion's force is
  deployed but held back, then brought in by the script at the moment of Dantares's and Campbell's lines, after
  which switching starts ("when the player regains control of Synbios").
- **Deployment counts:** each force deploys its own table's slots (12 each in S3's battles). Two full forces is 24
  characters plus the enemies; S3's three-force battles show the engine and its sprite memory handle that. The
  count per force is a battle-file choice.
- **After the battle:** each force keeps its own EXP, items and level-ups (they are per character). Gold and the
  battle's item rewards go to the force whose scenario the story continues in.

## Questions for you

1. Switch per round (engine-native, as S3's penultimate battle) or on every unit's turn?
2. Which original battle is the base for battles 1 and 2 (map and enemies): Synbios's or Medion's? Or a mix
   (one map, both enemy sets)?
3. Battle 2: Medion's force arrives mid-battle by script, as above?
4. How many of each force deploy (for example 8 + 8, or each force's usual 12)?
5. Battle 3: what are the two new BX battles: separate fights just before S3 B30, or parts of one three-front
   battle? They need maps, enemies and scripts.
6. Who gets the battle's gold and item rewards?

## The user's answers (11 Nov 2026)

- Sync battles are **optional** in the chronological cut; the standard cut runs without them (the editable order is
  `Work/incoming/chrono_2026-11-11/chrono_cut_template.xlsx`).
- Switching: per round and/or at trigger points set per sync battle (battle 2: Medion's pre-battle dialogue and first
  turn start when Edmund's reinforcements appear). Never per unit's turn.
- Each scenario's battle plays out in full, on its own map, as in the original scenario. So a sync battle alternates
  between two battles (two maps), unlike S3's penultimate battle (one map, three forces): switching between maps
  mid-battle, with each battle's state kept, is the new engine work this needs.
- Forces must be able to arrive mid-battle by script. Deployment is standard, as in S3's pre-final battle.
- Battle 3 ("BX") is the user's name for the three-part final battle; its conventions are the template for sync battles.
- Gold and items go to the force that won them.
- Measured 11 Nov: the paired battles take place at the same locations but on different maps. Railway Switching
  Point: S1 `_SM011C` 253 KB, S2 `_2M001B` 133 KB. Suspension Bridge: S1 `_SM0144` 301 KB, S2 `_2M0158` 179 KB.
  Options in the reply to the user: switch battlefields through the mid-battle save and resume path, a merged
  map, or one scenario's map with both forces.
