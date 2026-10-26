# Roadmap: the five phases and where the work stands

Since 26 Oct 2026 the project's base is a functional decomp: `STRUCTURE.md` is the top-level plan
(builds, Gaidens, tools, order of work). The content phases below continue on top of it.

The owner's plan (14 Oct 2026), with an assessment of builds 1-52 against it.

1. **One disc, one engine.** All scenarios boot from a single disc and run on the latest engine,
   with the bug fixes applied, the translation required, and a merged asset library. No new
   content, but unpromoted tables for the pre-promoted characters are filled in.
2. **New-game modes.** Randomiser, unpromoted, min/max growths, force swap.
3. **Expanded lists and content.** Characters, items, spells, supports, classes, towns, battles,
   specials.
4. **New chapters.** Two chapters each for Synbios and Medion that take them to the Holy Lands, and
   Gaiden chapters for each scenario (early, mid and late game; some unlocked by events or tasks).
5. **The synchronous campaign.** All scenarios and Gaidens in chronological order, with the
   perspective swapping between events.

## Where the work stands

| Phase | Done | Missing |
|---|---|---|
| 1 | S3 engine with the PD's fixes (builds 13, 42, 52) and the wizard's bug fixes (45-49); S2, PD and S1 content ported into scenario banks (22-31: field scenes, all 36 S1 battles, S2 battles and rules); merged items (512), roster ids (126), portraits, models, monsters, music; combat scenery; S1/S2 items, shops and Titan (39-40); ruins checked (50) | **A way into S1, S2 and the PD from a new game** (every portal is a test portal); each scenario played start to end (only smoke and AI-vs-AI tests so far); S1/S2/PD openings and endings (placeholders, not wired); the unpromoted tables (waiting for the owner's CSV); the PD changes that need an on-screen A/B (8-13) |
| 2 | Nothing; the force context (27) and the new-game data are the groundwork | All of it |
| 3 | Capacity only: 126 characters, 512 items, 512 faces, classes past 107, specials to 0x1FF, scenes past 169, files past 1300, 48 new music ids | The content itself; spells levels 3-4 (the owner has a full level 1-4 table) |
| 4 | The event compiler (27) and the Masked Mage scene (44) show it can be done | All of it |
| 5 | Scenario banks and portals (23), hand-overs and detours (41, 44), shared story outcomes (48), campaign rows 1-20 mapped | Hand-overs past row 20, sync battles, Gaidens |

## Assessment

- **The goals have run together.** Phase 5 groundwork (hand-overs, detours, shared outcomes, the
  Masked Mage join) and phase 3 capacity (roster, items, faces, music) were built before phase 1's
  deliverable exists: a disc where each scenario can be started and finished. Much of that work
  was needed anyway: phase 1's "merged asset library" needs the 512 items and the merged roster.
  But phase 1 still has no front door.
- **What phase 1 needs, in order:**
  1. **Scenario select at new game** (done, build 53: `NEW_GAME.md`): S1, S2, S3 or PD, each starting in its own bank with its own
     opening scene and its own force, through a non-test portal. The campaign's hand-overs stay off
     in this mode. A "campaign" choice can come later (phase 5).
  2. **Each scenario playable end to end** (in progress, build 54). Per scenario, a checklist of
     every story scene and battle in order (CAMPAIGN.md has the order), run headlessly where
     possible and then by hand. Fix what blocks progress. Headless: `emu/story_run.py` (cold boot,
     dialogue, exits, AI battles with forced wins; it can't talk to NPCs or judge text and
     portraits). By hand: the owner's S1 play found the NPC text, NPC portrait and battle-1 load bugs.
  3. **Openings, endings and transitions** inside each scenario: S1's ending clips are a
     placeholder; S2's ending is ported (build 64: X1ENDING, X1HNEND, Gabriel's COMPLETE scene);
     S1/S2 openings aren't reachable.
  4. **Saves:** a save made in any bank loads back into that bank; a completed S1 save started with
     Continue begins S2 with S1's carry-over, and a completed S2 save S3, as on the discs (the owner,
     14 Oct 2026; X1DREAM's import path asks "continue your previous adventure?"). **S1 -> S2 done in
     build 62**, save slots name their scenario and place (build 61); **S2 -> S3 done in build 64**;
     both also straight on from Gabriel's question after the COMPLETE save (builds 63-64).
  5. **Unpromoted tables** from the owner's CSV.
  6. The rest of the bug-fix register and the PD A/B items (8-13).
- **Then phase 2** sits on top of the scenario select: the modes are new-game options.
- **Keep, don't extend:** the hand-over, detour and shared-flag code (phase 5) and the Holy Ark
  music (phase 3) stay in. Phase 1 builds turn the campaign hand-overs off.
- **Side work that should wait:** new special effects, the UI redesign, new characters' joins and
  HQ actors. All of these are phase 3-5.
