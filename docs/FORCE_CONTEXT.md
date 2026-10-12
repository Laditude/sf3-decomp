# Force context (design draft, 12 Oct 2026)

The unified campaign switches who the player controls many times: the three main forces, battles
where forces fight side by side or against each other, and short episodes led by someone else (for
example an optional battle as Varlant's or Spiriel's army while Synbios is in Balsamo). This
document lists what S3's engine already does, verified in the code and in the owner's saves, and what
SF3X adds so that scenes and battles can switch forces freely. Engine detail: `ENGINE_NOTES.md`,
`BATTLE_TABLES.md`, `EXP_PROMOTION.md`.

## 1. What the engine already has

**Which force is played** — three game-state bytes, saved with the game:

| Byte | Meaning |
|---|---|
| +0x100 | leader (character id): the battle is lost when this unit falls |
| +0x101 | the scenario / force the engine runs as (1 Synbios, 2 Medion, 3 Julian); a battle shows and moves only the units of this force's placement table |
| +0x102 | the controlled force (equal to +0x101 except in special cases) |
| +0x103 | front mode in battle: 0 none, 1/2 alternate with a second front (table 4), 3 rotate forces 1–3 each round (penultimate battle), 4 seen in Julian vs Medion (to study) |

S3's own scenes switch these: the Remotest leader switch sets leader 0 and scenario 1 when Synbios
is chosen (the engine then runs as Scenario 1), the dream sequences step through 1, 2 and 3, and
the penultimate battle rotates all three bytes with the active force.

**Who is in which force** — a 4-bit value per character (flags 0x000–0x0EF for ids 0–59, the cart
for 60–126): 1, 2 or 3 for the three forces, 4 for a fourth group, 0 for none. Late S3 saves hold
all three forces at once.

**Battles** — every battle file carries up to four placement tables, one per force (S2 battles use
2, S3's 3, the PD's 1, S3's multi-force battles 1+2+3) plus an optional second front (4). Each
unit slot has a side; per-battle masks say which sides attack or support which, so AI armies can
fight each other without code. Units can be held in reserve and brought in by script.

**Loss conditions** — hard-coded: the leader; Gracia (S3's engine only); and after every action
Synbios, Medion, Gracia or Julian at 0 HP, deployed or not. Everything else (Melinda in S3 battle 9,
Domaric in S2) is scripted per battle.

**EXP** — on S3's engine every character id 0–59 earns EXP for its actions, whatever its side or
whether the player controls it, so AI-controlled characters level up in the background; the
level-up screen shows only for characters in a force. Scenes can level characters and promote them
silently (S3 does it for Julian and Gracia).

## 2. What SF3X adds

1. **One roster across scenario banks.** Force membership is part of the event flags, which the
   banks currently keep per scenario. The campaign needs S3's model: one roster, three forces, each
   scenario's battles deploying their own force. `campaign.json` will list the membership flags as
   shared.
2. **Context switch and restore.** A small cart API that scenes call:
   - `ctx_push()` saves the four bytes and every character's force value (in the persistent block,
     saved with the game, a few levels deep);
   - `ctx_set(leader, force)` and `ctx_join(id, force)` set up the episode;
   - `ctx_pop()` restores everything afterwards.
   This covers the Remotest-style switch, episodes with another leader, and battles where a
   temporary force fights.
3. **Required units per battle.** The four hard-coded protagonists and the leader rule become a
   per-battle list (default: today's rule in S3's battles; the leader only in S1/S2 battles), so an
   episode led by Varlant is lost when Varlant falls and not because Julian's record says 0 HP.
4. **Temporary forces.** Characters who lead or fill an episode (Varlant, Spiriel, Franz, the
   White Lords, a boss before he joins) are SF3X extension characters (ids 60–126, monster looks
   allowed, `ROSTER.md`). An episode puts them in a force (a free number, or 4) for its battles and
   `ctx_pop()` takes them out again. Their records keep their level and EXP between appearances, so
   recurring characters grow in the background, as S1's characters do in S2's final battle.
5. **Silent EXP, level and promotion.** Scene API wrappers: give EXP to a character or a force,
   level up to N, promote (S3's set-class path, which also updates SF3X's class display), all
   without screens unless asked. This also gives a lever against characters falling behind or
   running ahead.
6. **Choices that start battles.** Belongs to the scene compiler (`SCENE_COMPILER.md`, to come): a
   scene asks "Watch Varlant?", and on yes pushes the context, sets the force and starts the battle;
   the battle's end scene pops it.

## 3. To check before building

- What +0x103 = 4 does in the Julian vs Medion battle (the owner's save): how the other force's
  characters become opponents.
- How the three-force battle hands the turn from force to force (the rotation code and the
  writer of +0x103).
- Whether menus and HQ scenes list only the active force's members (expected).
- Bench vs active: where "active" lives besides the force value (the force list call has modes).

## 4. Decisions for the owner (none blocking)

- One shared roster across all scenarios (S3's own model). Recommended; it is what makes the
  three-force battles and the switches work.
- Which ids the temporary characters get, and their looks (the graphics fallback rule applies).
