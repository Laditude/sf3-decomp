# Decisions log

The one log of the user's decisions (the stock-take's overlap 7, `Work/runs/status_2026-11-19.md`): each decision
quoted verbatim with its date and the question it answers, and what it changed. Grouped by topic, newest first within a
topic. Started 19 Nov 2026 with the quotes moved out of `ENGINE_NOTES.md`; reorganised 20 Nov 2026.

Where else decisions are recorded (these point here from now on; older entries stay where they are):
- every question sheet's answers, verbatim: `Work/incoming/open_questions_2026-11-14/answers_N.md` (rounds 15-20) and the
  archived sheets beside them (`open_questions_answers_N_archive.xlsx`, rounds 1-20);
- the builder catalog's `x-decided` fields (one per item, `tools/builder/catalog/`);
- topic docs with an answers section: `SYNC_BATTLES.md` (the Synchronology's battles and transitions, 11-19 Nov),
  `SAVE_FORMAT.md` §9 (11 Nov), `SCENARIO_BANKS.md` §13.3 and §15, `PD_STANDALONE.md` §8-10, `MOD_IDEAS_2026-11-17.md`
  §4 (18 Nov), `EXTENDED_SPECIALS.md` §8, `S2_BATTLE_RULES.md` §8 (battle 69), `BUGS_AND_FIXES.md` §9, `STRUCTURE.md` §9.

A decision marked *(follow-up on the sheet)* came with a question back; the sheet row holds the reply.

## Correctness (parity)

- **23 Nov 2026, what parity means for timing** (round 22; question: display functions that run faster in C shift
  when the AI's random draw happens (X012's move picker waits a frame every 4th candidate, 1ST's frame sync draws once
  a frame), and the original itself changes AI turns with a delay of 1.7 % of a frame: (a) parity = within the
  original's own timing spread, tested by running the original with small delays; (b) every C display function at the
  original's time; (c) remove the dependence; (d) other): "Within the timing spread, I realise now I don't know whether
  the display function differences you listed were due to timing differences also." Answered in chat: yes, every
  listed one (`sc_sky_ramp`, `sc_objs_draw`, `sc_wave_scroll`, `sc_pulse_step`, `sc_matrix_place2`) gives bit-exact
  output (funcdiff and captured calls 0 differ) and touches no unit or AI data; only when it finishes differs
  (`Work/analysis/s3_battle_diffs_2026-11-22.md`). And on linker relaxation (round 22, room row 3): "minor timing
  differences are acceptable and fall within parity". So: (a); the lockstep gets a timing-spread mode.

## Synchronology (the chronological cut)

Earlier answers: `SYNC_BATTLES.md` (11, 18 and 19 Nov 2026); the plan and script:
`Work/script/screenplay/transitions_switching_point_waterfall.xlsx`, `transitions_flow_2026-11-21.md`.

- **15 Dec 2026, round 106 (the sheet, P21b): Penn at Scenario 2's Storich: "A)".** He stands there when Scenario 1
  hatched him and did not recruit him, as the original's Scenario 2 from a Scenario 1 save. The owner asked back whether
  Medion can then recruit him: checked in the original's scene code first (phase pen7), answered before anything else.
- **15 Dec 2026, R6 (the lead, applying the owner's rule of 13 Oct 2026 in `CAMPAIGN.md`): S1's and S2's outcome flags
  come from play in the Synchronology.** The rule: "The campaign tracks event flags as one scenario: what happened in S1 or
  S2 is simply true later, with no save import", Synbios's story starting "with none". `x033_earlier_force` (X033 export
  6) had kept S3's presets of the shared outcome flags 0x412, 0x420, 0x423-0x427, 0x42A, 0x489, 0x52D and 0x88A-0x88E
  under the Synchronology too (a comment from the narrow P21 fix, not the owner's), so S1's battle 2 never showed its line
  when unit 0x8E falls. Changed (r6 28962c24, merge of r6-out 93e5ffc2): under `sync` those flags are left to their S1/S2
  scenes, each of which sets its own; S2's X1SAR_C5 choice keeps 37 / 0x8DB as before. Plain S3 and the Campaign
  select's S2 unchanged (flag areas compared).
- **14 Dec 2026, R5 playtest (P16, P17; Work/runs/playtest_issues.md): the switch emblem at two switches, and its fade-in.**
  P16: "We need to lose the first and third transition emblems - we don't need one for showing Medion on the pier, and having
  a transition fadeout during the Synbios/Medion conversation ruins the flow, it's meant to be seamless in that instance." So no
  emblem at the cut's start (EM5 A reversed) nor at the meeting's switch (S1 43 into S2 48, SYNC_CUT_S1_MEETING): x002_main's
  test. Those two are ordinary scene changes again (the leaving scene's 0.5 s fade, the loads in black, the next scene's fade
  in; the town song runs on, both scenes play 0x0D). A change with no fade at all cannot be made on the Saturn (the scene's
  modules and video memory are replaced; 6-8 s of loads); on the PC it would be PC-only work (asked separately if wanted).
  P17: "We need a fade into the transition emblem, it's a bit sudden at the moment." The emblem's fade-in 0.25 s -> 0.5 s
  (EMBLEM_IN 30, the length of the game's scene fades); its total time is unchanged (lit until 2.0 s from the start).
  Evidence: Work/runs/agents/2026-12-14_r5_emblem.md.
- **13 Dec 2026, the opening's lines in Gabriel's room** (in chat; the room played Medion's / S2's told block as a placeholder): the
  owner supplied the 11 lines: "I have some text to use for the Synchronology opening which currently has Synbios' text as a
  placeholder. I'm not sure if it requires more/new/less textboxes, but I tried to match it to the original flow." Kept in
  `data/text/room_lines.csv` (source `NEW`, the `text` column) as ids 0x9FF-0xA05 of S3's X5DREAM (`RL_SYNC`, `told_id` of the
  Synchronology in x1dream.c). Seven messages in the original flow: line 1 (Gabriel); 2-4 (Fey, three pages); 5 (Gabriel, two
  pages); 6-7 (Gabriel, two pages, 7 on its own); 8 (Gabriel); 9 (Fey); 10-11 (Gabriel, two pages): the same seven say / window
  boxes as before, no new box type, 12 pages. Lines 8 and 9 come from the S2 disc (0x454 word for word; 0x455 with the owner's comma
  after "Well", added by a code edit): no disc text is in the repository. Names and farewell stay S2's.
- **25 Nov 2026, the opening replanned** (playtest of `test_builds/2026-11-25b`): the user's table, verbatim in
  `Work/incoming/playtest_2026-11-25/opening_replan.tsv` (the switch table's source for the opening since 25 Nov,
  `SYNC_BATTLES.md` "The opening replan"), and in chat: "I've also replanned the opening to have some more transitions.
  The only complex one that isn't between a blackout is Synbios entering the conversation in the Imperial district, and
  Medion leaving it. At some point perspective needs to shift to Medion, either at the start, end, or somewhere in the
  middle of that conversation." With it (playtest P8, P9): "Opening chapter banner is for Scenario 3, not Scenario 2.
  We'll need new chapter banners at some point, for now I've updated the script accordingly." and "Joint conversations
  need to have the dialogue of both heroes." *(Open: where the perspective shifts; the Join Lvl and Force Limit columns;
  P8, the card shown is S2's own; questions on the sheet.)*
- **24 Nov 2026, phase 1's open choices** (round 31): the nine recommendations as built: "Agreed on all 4 points" and
  "Yes to all - on point 9, can you call it SF3SYNC if that's not already used." So the Synchronology's save is named
  SF3SYNC (not SF3DEFS), if free.
- **23 Nov 2026, built in three playable phases** (in chat; question: the time is in the plan's fine cuts, so build (1)
  the chronological order switching only at scene and battle ends (fade-outs, each switch like a Continue of that
  scenario; whole scenes and battles, duplicates play twice, the waterfall's two battles each fought whole), (2) the
  line cuts generated from the chronological screenplay workbook as data, (3) the split battles; with a scripted
  chronological run checking every switch; or everything as planned in one go?): "Sounds good, go for it". The plan's
  cuts stay the target (phases 2-3).
- **23 Nov 2026, the waiting battle in X039's free tail** (round 23): "No objection, sounds good unless there's anything
  else we need to prioritise that space for".
- **23 Nov 2026, Medion's arrival: the camera lead-in** (round 22; keep the glide, turn, wait and pause before 0x8FC, or
  cut them with the trap's staging?): "Keep it."
- **23 Nov 2026, the continuation record** (round 22; (a) the compact record on S3's layout or (b) the compact save
  layout; where the waiting battle waits without the cartridge; saving while a battle waits): "1 - a - the basic
  synchronology compacted save should be small enough, and any extension required to it will be noted in the builder.
  2 - will a/b safely achieve what we need? 3 - we need the save to always be availale, if the waterfall battle and
  therefore the sync mode requires a cartridge then so be it, but I hope we can circumvent this." *(follow-up on the
  sheet: (a) by X039's free tail, the record inside the save; saving always available.)*
- **22 Nov 2026, Medion's arrival** (round 19; questions: from S2 X5B210EV 0x8FC, Garzel's "What? What's this, General
  Edmund?", to 0x90C, Grantack's "...Let's launch an all out attack, Prince Medion!"; placed in part B straight after
  0x8E5, the trap's dialogue 0x8E6-0x8FB skipped but its actor-placing staging kept, the cut moved after 0x90C): "1 -
  agreed, 2 - sounds good for now."
- **20 Nov 2026, music and sound after a cut line**: "Music and sound change should also be cut if they're after the
  specified line." So when a scene is cut after a named line, music and sound-change rows after that line are cut like
  staging; rows that write saved state (flags, joins, level-ups) still play. Applied in `tools/text/screenplay_plan.py`
  (`AUDIO`).

- **20 Nov 2026, saving while a battle waits for its continuation** (the waterfall; question: go ahead with the compact
  continuation record in the save, to be confirmed by measuring it?): "I guess this needs to be optional if we can't get
  it within space limits. The split battle mechanic is one I'd like to use elsewhere, so optimizing and testing it would
  be great." So: the compact record is built and measured; if it doesn't fit a build's save, saving while a battle waits
  becomes an option (off where it doesn't fit). Split battles are a general mechanic, to be optimised and tested for
  reuse, not a waterfall special case.
- **20 Nov 2026, Medion's arrival** (it played nowhere after the 18-19 Nov answers; question: intended, or play it from
  one side?): "Medion's arrival should play from his side, but can you confirm the start and end lines of that arrival
  from his side?" *(follow-up on the sheet: S2 X5B210EV 0x8FC-0x90C proposed.)*
- **20 Nov 2026, the "What a persistent lot..." scene** (confirm it is part B at region 3, flag 0x213; the text says
  "-sweating-"): "I thought I read -fuming-, it's extremely likely to be the same line considering that's the only
  difference." Confirmed: part B.
- **20 Nov 2026, the 107 stage directions tied to skipped lines** (Medion's post-battle scene; question: mark any that
  should stay?): "Flag changes must be retained, as must anything else that changes a variable in save data." The rule
  for every skipped row: a row that writes a flag or any other saved variable stays; pure staging (camera, walks,
  gestures) goes with its line.
- **20 Nov 2026, the two chapter ends' order and saves** (questions: should S1's chapter end follow S1's scene 97
  directly; one heal/save screen or one after each text?): "Once Synbios' scene blacks out, then Medion's post-battle
  scene plays, then Synbios chapter end plays, then Medion's, the heal affects both, the save appears from Medion's
  perspective only, then we continue with Medion to Stump." So: S1 scene 97 (fade out), S2 part D (Medion's scene from
  Uryudo's line), S1's chapter-end text and flags, S2's, one heal for both forces, one save offer as Medion, then Stump.
  Matches the order applied on 19 Nov, plus the heal of Synbios's force.
- **20 Nov 2026, the ending film in the Synchronology**: "Only S3 ending FMV would be played during Synchronology
  campaign." (Part of the films answer under "Campaigns, titles and films".)

## Saves

Earlier: `SAVE_FORMAT.md` §9 (11 Nov: the compact layout is a proposal; items, ids); the 14 Nov `x-decided` (one
scenario uses S3's layout and word, built 18 Nov, `SCENARIO_BANKS.md` §13.3); round 16 (19 Nov, `answers_16.md`, "The
unified Definitive save"): a Standalone's save carries to another Standalone, original saves converted on load, the
Challenge Battles' file shared by all Definitive builds and shown as part of the save size.

- **23 Nov 2026, round 25** (verbatim in `answers_25.md`):
  - +0x19-+0x23 left out: "Agreed, we only need these for the mods that utilize them."
  - Battle saves' monsters rebuilt from the placement: "Agreed, thanks for explaining. Have we considered savings from
    applying the save-compacting logic to enemies whose traits won't change over battle, eg magic resistance?"
    (answered in chat: that is what the rebuild does; only what a battle changes is saved).
  - The carry-over: "Ah I understand, we don't want overwriting - 1a" (originals' ranges plus every character the
    earlier game had in a force).
  - S3 and an S1 COMPLETE save: "If S3 is reading a S1 save, it won't be reading an S2 save right? So the S2 flags are
    irrelevant? ... A S1 COMPLETE imported into S3 would only hold S1 data, while S2 would hold S1 and S2 data". So, as
    the original S3 does (X032 slot 26 lists the completed SFORCE31/32/33 saves, the player picks one, X002 slot 32
    imports that one): S3's new game imports one COMPLETE file, the player's pick; an S1 file brings S1's data only,
    an S2 file S1's and S2's. No combining of two files (the round-22 "second read" is dropped).
  - SF3GLOBAL: "1 - a, no, global is only set from the main menu, never in game. Actions during any campaign shouldn't
    be writing anything to global for now. 2 - a" (Sound follows the Saturn's setting until set in the main menu).
- **23 Nov 2026, the global file: options as campaign defaults** (in chat): "since we have the small file for challenge
  battles planned, can we have another small save (or roll it into challenge battles) that reflects the options
  selected in the main menu Options section, which then serve as the defaults for any campaign started?"; on one global
  file with a neutral name: "SF3GLOBAL would be sufficient". So: SF3CHAL becomes SF3GLOBAL (options block always, the
  challenge block when built); SAVE_FORMAT 11.1.3, stage i.
- **23 Nov 2026, a Storage Extension for the left-out fields** (in chat, on +0x19-+0x23): "Okay, so leave them out -
  but we might as well add an Extension for Storage, since we're operating on the floor of removing this data, but if
  any of it was affected by story events etc within a mod, that mod would need to 'Extend' the save file space. Does
  this make sense? Certain mods which affect those 'removed' areas of character storage would necessitate bringing
  them back." So: the unified save is the floor; a Storage Extension (Core's Extensions, switched on by content like
  the others) brings back the left-out field groups a chosen mod declares it changes, each group for every character,
  its bytes on the save bar and in the content mark. Save build stage h.
  Follow-up (23 Nov, in chat): "We need to spit out resistances, and elemental damage bonuses, and weapon type also"
  (split out): resistances, the element row (elemental damage bonus) and weapon types are groups of their own, not
  part of the larger class-row groups.
- **23 Nov 2026, battle saves' monster records** (round 24; (a) rebuilt from the battle's placement plus what changed,
  about 12 KB a battle save, or (b) whole as the original): "If A can be proved, that's optimal. Do we know why the
  devs wouldn't have done it like this?" So: (a) after stage g, once a test proves every monster rebuilds exactly
  (the why answered on the sheet). Class-row bytes +0x19-+0x23: the user asked what they are (answered on the sheet;
  left out unless they object).
- **23 Nov 2026, what "compacted" means** (round 23; the compact layout as the unified layout?): "Compacted would be the
  unified layout with the names for non hero characters removed, elemental damage bonus removed, etc - anything that's
  static data based on disc data. Content mods would add to the space required as should be counted and displayed on
  the builder." So: the compact layout (SAVE_FORMAT.md §3) is the unified layout: every field that is static data from
  the discs is left out and rebuilt on load; content mods add bytes, counted and shown in the builder.
- **24 Nov 2026, options on an import** (round 31, O55; O67 follows): "Use the options from the saved game, they take
  priority. Global options only apply to entirely new games." So every option on both pages comes from the imported save.
- **23 Nov 2026, the unified layout's follow-ups** (round 22): S3's new game takes S1's characters from the S2
  COMPLETE save when that game imported one, and reads an S1 COMPLETE save only when it didn't: "1 - yes"; the COMPLETE
  file offered as a save slot by the next scenario: "2 - yes".
- **23 Nov 2026, original discs and Definitive saves** (round 22): the COMPLETE save, "1a, it's not expected for players
  to try and continue a Definitive save on an original disc."; the PD's Special Battle saves on the original PD: "1 -
  refused, there's no expectation of continuing Definitive builds on original discs." (a sum of the Definitive's own).
- **23 Nov 2026, compression and the no-cartridge target** (round 22): "Uncompressed by default." and "ideally no
  cartridge, compacted (not compressed) saves. as above, all the definitives - standalone or sync with bugfixes and
  space for QoL- should be able to run without save or ram cartridges, If that can't happen we need to review."
  *(follow-up on the sheet: the compact layout as the unified layout.)*
- **23 Nov 2026, one unified save layout** (round 21; question: names by game or by build, each scenario's original
  layout as proposed in round 19): "The original word should be kept, but the original layout should be superceded by
  a unified layout, shouldn't it? Scn1 save space might as well be as big as scn3, since the two aren't able to exist
  on the same internal ram simultaneously. Using the original layout seems like an unneccessary step backwards if we
  have the infrastructure and everything else is built on the basic unified layout. What would be ideal is for a
  COMPLETE save to be loaded into the next scenario, and also be capable of being overwritten by the save function of
  the next scenario. That's not essential, as the COMPLETE save can be deleted from the next scenario and a new save
  made in its place, just a convenience feature that should be wrapped in if viable." So: every Definitive save in the
  unified layout (S3's, 60 characters) with each scenario's original word; this replaces round 19's "own layout" part.
  Names by game follow. Follow-ups on the sheet (S3 reading one COMPLETE file, the COMPLETE file as a save slot).
- **23 Nov 2026, the carry-over: unity** (round 21; question: the originals' fixed ranges, the whole force, or per
  mod): "We want a default base of unity between the 3 scenarios, all characters interchangeable, to provide the
  framework for any cross-scenario appearances in subsequent mods." So: the whole force carried, every character, with
  the unified ids.
- **23 Nov 2026, the COMPLETE saves and the original discs:** the user asked how the unified layout conflicts with
  the round-19 proposal ("I thought the save layout was still original"); answered on the sheet (with the unified
  layout an original disc can't read a Definitive save; option (c) is gone, (a) or a converted copy (b) remain).

- **22 Nov 2026, one save design** (round 19; question: one design in `SAVE_FORMAT.md` covering every build's names,
  words and layouts, conversions, the content mark, the campaign block, the continuation record and the Challenge file,
  with a byte budget per build, for one round of questions, then built): "Sounds good".
- **22 Nov 2026, each scenario's word and layout, Definitive file names** (round 19; proposal: each scenario keeps its
  original word and layout, Definitive saves get names of their own such as SF3DEF1_nn so original discs never see
  them; a Standalone whose mods need more room uses S3's layout under its Definitive name; the file menu's place
  names): "If there's no downside to the proposal for standalone integration/experience, thatat's fine. Agreed on 2.
  For 3, each scenarios own place names must show correctly". One trade-off to put in the save design: with names of
  their own, an original disc can't carry a Definitive Standalone's COMPLETE save over (the Definitive builds read both).
- **22 Nov 2026, the PD Standalone and original S3 saves** (round 19; questions: accept original S3 saves with (a) a
  check on import of each record against the build's tables and (b) a content mark in Definitive saves; keep the
  Special Battle's name SF3_PREM_nn): "Yeah, accept original saves. The check in A sounds fine, as does B. Keep the PD's
  name."
- **22 Nov 2026, report: a save in S2's Anafect chapter**: "All saves are in /work, let me know if you need any more
  info." (`Work/saves`.)
- **20 Nov 2026, Definitive saves look like original S3 saves** (question: leave it, a mark every Definitive file menu
  checks, or a file name of their own?): "I think I said that they should use the same word, but I didn't realise what
  that actually meant - each scenario save should use the original word if that doesn't affect compatibility,
  especially if doing otherwise would change how scenario progression is handled compared to original standalone."
  Revises the 14 Nov decision (S3's word for every scenario) toward each scenario's own word (S1 0xF310, S2 0xF321, S3
  0xF331, PD 0xF332) where compatibility allows. *(follow-up on the sheet: the trade-offs and a proposal.)*
- **20 Nov 2026, the PD Standalone and original S3 saves** (question: a mark to refuse original S3 saves, or accept
  them?): "If there's no downside to accepting the files, then they should be accepted - let me know if there are issues
  with that approach. The more compatbility, the better, I just don't want players loading their files and having the
  game break." *(follow-up on the sheet: the downsides.)*

## Campaigns, titles and films

Earlier: the build names and the Campaign select (11, 14 and 15 Nov; `BUILDER_GUIDE.md`, `STRUCTURE.md`, the catalog's
templates); each Standalone boots to its own title (14 Nov, `SCENARIO_BANKS.md` §13.3).

- **14 Dec 2026, R5 playtest (P28; Work/runs/playtest_issues.md): the window colour in Gabriel's room.** "the Gabriel text should
  always be System colour, until a save is chosen that belongs to a particular Hero. 'Begin' should always remain system colour
  text." With the per-scenario window colours (`SCENARIO_COLOURS`) the room showed Scenario 3's start colour (Definitive: 8,
  Julian's) from power-on, as X001's power-on new game wrote it, when no SF3GLOBAL file existed (with one, its main-menu
  Options' settings). Now S3's X1DREAM (the all-in-one's one room) puts the System settings (the main menu Options' from
  SF3GLOBAL, else the Config page's System Colour / Brightness / Transparency) into the game state and makes the windows'
  palette from them before the room fades in and at every return to its Begin / Load / Erase / Copy menu; "chosen" is read as
  loaded with Load (the save's own settings, as before: the closing lines in that scenario's colour). A new game keeps the
  System palette through the room's lines (Begin, the list, the names) and takes its scenario's start colour as the room is
  left. Two readings kept as they were, for the owner to confirm: the lines after an earlier game is carried in on Begin
  (Scenario 2's Scenario 1 record, Scenario 3's earlier game) are in the carried file's colour (a save chosen); the line after
  Continue on a completed record (0x9CA) is in that record's colour, the menu after it in the System colour. x1dream.c (`pal`,
  the block at `menu:`), `SCENARIO_BANKS.md` "Window colours per scenario".

- **23 Nov 2026, the Definitive's start and each campaign's flow** (round 27; playtest P2 and the all-in-one's file-menu
  question): "Title>'Press Start'>Pressing start takes player to a generic Gabriel's room>Campaign select list
  opens>if choosing 1/2/3 then continue into their scenarios' Gabriel scene. If choosing synchronology then load the
  synchronology Gabriel room (which should be currently S3 as a placeholder)." Each scenario's own flow: "1 - Each
  should have a unique room/name flow specific to that scenario. If each has their own as a basis, it will be easier
  to adapt them individually. So B in that case, agreed." Quitting a campaign: "2 - back to the title screen."
- **23 Nov 2026, S1's Spiriel and the unified disc's models** (round 22): Spiriel: "Use her S3 party model. She still
  has a halberd counter animation, and her S1 animation should be in the S3 animations as well (in her Halberd
  animations) but I'm not 100% confident." The unified disc: exact duplicates kept once, "1 - agree"; S1/S2 character
  models that differ from S3's: "2 - use S3 models/sprites/animations".
- **23 Nov 2026, S2's file-menu COMPLETE branch** (round 22; an unpatched S2 disc?): "Discs here - P:\Projects\Modding
  - SF3 Project\Discs" (the Japanese S2, Rev A, is there).
- **23 Nov 2026, the Campaign select's first version** (round 22): "1 - We'll keep 'Gaiden Chapters' wording, they
  refer to the same thing. 2 - ok, use placeholder for now 3 - banner art was already established, wasn't it? 4 - grey
  the unavailable for now". 5-7 blank (as built). The banners: yes, the 15 Nov mockup rounds 4-7
  (`Work/analysis/mockups_2026-11-15g`, 52-row banners); the first version used the entry's name in their place.
- **22 Nov 2026, S1's Spiriel in combat** (round 20; her S1 model or character 0x35's party model): "S1 model seems
  identical to S3 model to my eyes but I haven't compared directly, I assumed as part of the Unification we would be
  reconciling duplicate models/animations across scenarios too for some space." So: compare the two; where models or
  animations are duplicated across scenarios, the Unification keeps one copy.
- **22 Nov 2026, S1 Standalone's file menu** (round 19; (a) port it: S1's own room and look on S3's save module, (b)
  S3's file menu after S1's title): "1-a". (The interim question, S1/S2's own film before S3's title, got no answer;
  it only concerns test builds until the own titles are the default.)
- **22 Nov 2026, the Synchronology template's films** (round 19; openings: S3's only or all three; the Sega logos the
  same?): "1-b is fine 2 no, use 3's default". So: all three discs' openings selected (one picked at random each boot,
  greyed when a disc isn't linked); S3's Sega logo only.
- **22 Nov 2026, S1/S2 combat voices** (round 19; questions: a per-scenario list of the monster ids that are
  characters, the party-model swap gated the same way; S1/S2's Baby Dragon; S2's Crewart Leader): "1 Built the list,
  party model swap similarly gated 2 different dragons 3 no voice for crewart leader". So: S1's Spiriel speaks as
  Spiriel, S2's Produn as Produn, S3 and the PD as now; S1/S2's Baby Dragon is not the White Dragon (no voice, no swap);
  S2's Crewart Leader has no voice.
- **20 Nov 2026, the Definitive's title** (round 18; question: S3's title until the title-art mod, or a new Definitive
  title?): "1 - new definitive title, using the s3 title as a placeholder for the art." So: the Definitive gets its own
  title, with S3's title art standing in until the art exists.
- **20 Nov 2026, the Synchronology in the Campaign select** (its own entry after Scenario 3 or first, or a choice
  inside Scenario 1?): "2 Its own entry, at the top."
- **20 Nov 2026, the Campaign select's top window** (the chosen campaign's art and title, with the 2-line info window
  describing it?): "3 yes, as it is currently".
- **20 Nov 2026, the Synchronology's place** (round 18; (a) a campaign on the Definitive disc, (b) its own disc, (c)
  both): "1 - a campaign on the Definitive disc. That's its purpose, let me know if you need me to cover the
  scope/intention again. Since all assets and all scenes etc are on the same disc for the 1/2/3/PD all in one, and the
  synchronology (to my knowledge) doesn't take up much more memory or space, it appears to be optimal to include." (a).
- **20 Nov 2026, Enhanced** ((a) its own build, (b) Definitive options marked 'emulator only', (c) the PC version's
  name only): "2 - don't overthink Enhanced, it's just going to be additional preselected mods that would incidetnally
  likely require an emulator, but that's not known yet. It's just a preselection of mods otherwise." So: Enhanced is a
  preset (a preselection of mods) on the Definitive, not a build type of its own; whether it needs an emulator follows
  from the mods it selects. Revises the 11 Nov "Enhanced = an emulator build" (`STRUCTURE.md`).
- **20 Nov 2026, the Standalones' opening films and logo** (options: (a) the scenario's own film and logo, (b) S3's, (c)
  no film): "1a - we will need to have the FMVs as their own section underneath Bugfixes in the builder, all optional
  (or invalid if a single disc is linked and the FMV doesn't belong to that disc), with the opening randomly choosing
  from any opening FMV that have been selected. Ending FMVs would also be optional. Only S3 ending FMV would be played
  during Synchronology campaign." So: each Standalone plays its own film and logo (placed under S3's file ids on its
  image, no engine change); the builder gets a films section below Bug fixes: every opening and ending film an option,
  greyed out when its disc isn't linked; at boot the opening is picked at random among the selected openings.
- **20 Nov 2026, S1/S2 combat voices for monsters that share an id with an S3 character** (options: no voice, keep the
  borrowed voices, or other voices per monster): "We can't have mixed up voices, all voices need to be tied their
  relevant character. What issues are there with approaching it directly?" So: no S1/S2 monster keeps an S3 character's
  voice unless it is that character. *(follow-up on the sheet: the direct approach and its issues.)*
- **20 Nov 2026, report: S2's Anafect chapter** (the save asked for "the Storich ruins through Anafect"): "I don't have
  one on me, will find one. The Storich Ruins through to Anafect isn't a route - there are ruins outside Anafect, but
  Storich isn't until the final chapter for Medion. Unless I'm misunderstanding" Right: the X5BTL227 rows are all in
  Medion's Anafect chapter; the scene table's place names for its three battles were wrong (sheet row).

## Premium Disc engine differences

The list and addresses: `Work/analysis/pd_engine_differences_2026-11-17.md`. The question for each: the PD's behaviour
or S3's in the Premium Disc Standalone and the PD content of the Definitive. Earlier: 17 Nov answers (Mode Select,
"only Definitive Saves", the PD's own screens; `PD_STANDALONE.md` §8-9); 19 Nov difference 2 "Add as bugfix unless it
causes issues in PD" (`FIX_TEXT_LAYER_ROWS`, catalog `pd-text-layer-rows`).

- **23 Nov 2026, Jane at the PD start** (round 22): "Jane 0x6B at lvl 10" (as built).
- **22 Nov 2026, difference 43 follow-up** (round 20; the class when a second promotion has a choice; Jane; a switch or
  always): "Use the default promotion path / Jane level 10 also / As a switch". So: a switch (on in the PD templates)
  sets every start row to the character's second promotion on the default path, level 10, Jane included.
- **22 Nov 2026, difference 11, shadows on water (terrain 9)** (round 19; (a) S3's everywhere, the PD's only on the
  PD's own map): "1a - agreed. I don't need to see a comparison, it's fine".
- **22 Nov 2026, difference 13, the map's backdrop sequence** (round 19; keep S3's, the map editor setting bit 4):
  "Keep S3's".
- **22 Nov 2026, difference 31, per-battle tints** (round 19; a tint list keyed by scenario and battle, S3's SD_30
  green its first entry, the PD's ten available to any battle; the PD's ten on its own battles off or applied): "If we
  can retain all S3 visuals then build the tint list as described. Have tints as an option for PD." So: the list is
  built with every S3 look kept; the PD's ten on the PD's battles are an option.
- **22 Nov 2026, difference 34, per-combatant cases** (round 19): "Since these are all things that affect a single
  battle, and Jane needs her S3 aura, Yasha needs to be able to fall/have a shadow, and the Kraken/tentacles need to be
  retain their PD traits in the PD while S2's retains its S2 traits." So: Jane's aura as S3; the Fortress Gate's case
  only for S3's gate (Yasha keeps a shadow and falls); the Kraken spacing by scenario (the PD's in PD content, S2's in
  S2's).
- **22 Nov 2026, difference 43, starting levels** (round 19): "The PD levels should be rebalanced, so if we can change
  the table to have all at P2/level 10 then that would reflect what people usually finish the main game at. 3 - yes, if
  I use that term relating to classes I'm usually referring to second promotion" ("Innovator" = second promotion).
  *(follow-up on the sheet: the class choice, Jane, a switch.)*
- **20 Nov 2026, a principle (with difference 29):** "This is important, the PD may have dropped many small things due
  to its limited scope, despite being mostly a copy of s3." Where the PD dropped something S3 had, S3's stays.
- **20 Nov 2026, difference 1, a jingle over the music** (S3 ducks and fades back; the PD pauses and resumes): "PD's
  behaviour".
- **20 Nov 2026, difference 7, importing an earlier scenario's save** (the PD's way: copy only, no story set-up, for
  the PD Standalone?): "1 yes".
- **20 Nov 2026, difference 11, shadows hidden on tile attribute 9:** "Are terrain types another thing that need to be
  extended to take into account certain differences? If attribute 9 is something else in the other discs compred to
  PD, this should be restricted to the PD content (unless it appears to be a bug, not sure how the tiles visually
  compare or compare in data terms" *(follow-up on the sheet.)*
- **20 Nov 2026, difference 14, battle music by whose turn it is:** "S3's, character music needs to remain distinct".
- **20 Nov 2026, difference 16, small menu images redrawn every pass:** "Seems like it would just take up cpu to do
  this? Being drawn once doesn't seem to cause issues in other scenarios. Unless you can conceive of an issue or
  benefit, stick with the s3 behaviour". S3's.
- **20 Nov 2026, difference 21, Chant (spell 19):** "It's an unused spell, though it will be fixed and refined in a
  spell mod. For now it's not a concern." S3's as built; Chant goes to the spell mod.
- **20 Nov 2026, difference 27, big bosses' spacing:** "S3/standard behaviour, not PD. I believe this is only because of
  the way the PD battle map is structured."
- **20 Nov 2026, difference 28, big bosses' fixed combat camera:** "S3's, we want all camera angles available as the
  models look fine from all to my eyes".
- **20 Nov 2026, difference 29, falling weather particles (PARIN, BTLA8, KUNIEI):** "Keep falling weather particles."
- **20 Nov 2026, difference 30, SD_30's green tint:** "Keep the s3 behaviour".
- **20 Nov 2026, difference 31, the PD's per-battle tint table:** "I want to have all tints available for use in all
  scenarios, if the table is able to take them all. So the PD added tints per battle but they weren't read by the
  game?" *(follow-up on the sheet.)*
- **20 Nov 2026, difference 33, the colour gradients:** "Keep S3 gradient".
- **20 Nov 2026, difference 35, four enemies with party models (White Dragon, Edmund, Marky, Produn):** "All these
  appear as enemies and join the force at some point. Their party models should be used." S3's.
- **20 Nov 2026, difference 36, Thanatos's combat animation:** "Use S3's Thanatos".
- **20 Nov 2026, difference 41, talking portraits open at once:** "3 on S3 is better than the 2 allowed on PD, go with
  S3".
- **20 Nov 2026, difference 43, starting levels:** "Who are character 4 and 6? The levels on the PD should remain level
  10 Innovator/P2 class for all" *(follow-up on the sheet: the PD's table as read.)*
- Asked back, no decision yet: differences 13 (background effect script) and 34 (Jane's aura, the Fortress Gate).

## Bug fixes

Each fix's history: its catalog item (`x-decided`, `x-built`) and `BUGS_AND_FIXES.md` §9.

- **23 Nov 2026, carried items shifted by one** (in chat; the original's X1DREAM reads item k's carried count from
  byte k-1 when S2 or S3 imports a finished game): "Carried item counts - That should be a named bugfix if it's germane
  to the original." So: a named bug fix in the catalog (off in Base, on in the Definitive builds).

- **23 Nov 2026, the file menu's list with more than 20 files** (round 22; cap the list at the room there is): "1 go
  with recommendation". A bug fix, part of the save design's build.
- **20 Nov 2026, the Saraband Prison fix's message** (question: approve the draft "Items that couldn't be carried /
  were stored at headquarters", use the game's own line, or give your wording?): "\"It has been stored in headquarters\"
  would suffice". The message (`data/text/added_lines.csv`, row `prison_hq`) becomes that one line.
- **16 Nov 2026, the Saraband Prison glitch (FIX_PRISON_GLITCH).** "Overflow to HQ also": the victory slot's merge
  (0x0605F1CC) also sets the flag of each prisoner it gives things back to, so his stash goes to HQ
  (`BUGS_AND_FIXES.md` section 9; catalog `prison-glitch-fix`).
- **12-13 Nov 2026, Freeze on terrain 10 (FIX_FREEZE_FEET).** 12 Nov: "Restore it anyway - terrain 10 is fine for this
  purpose": the option restoring S1's and S2's Freeze case was built. 13 Nov: "we don't associate freeze and terrain
  10 any more, that was a mistake": the option was removed from code, catalog and presets, and the planned tweak Snow
  Freeze replaces it. The research stays in `ENGINE_NOTES.md` ("Spell effects keyed by id"); the option's history is
  in `BUGS_AND_FIXES.md` section 9.
- **12 Nov 2026, Ice Prison's freeze.** The user's belief that "the function is forced somewhere" was right: both ways
  into the frozen-feet status pass it unconditionally (`ENGINE_NOTES.md`, "How Ice Prison (Keppyoudo, spell 68)
  freezes feet in S3").

## Builder

- **27 Nov 2026, in chat: the translation linked as a patch folder only** (OPEN_ISSUES O158; the sheet's row): "Case 2
  could cause issues, it's not essential but could we solve it instead by silently running the patcher as the first
  thing a build/install does, or replicate the 19 changes ourselves considering we know what the output needs to look
  like, without using the patcher?" Taken: replicate them (our own English layout values in the site list, used when
  the translation is linked through the patch folder alone; translated images, when linked, still give their own).
  Running the patcher was not taken (an external program run at every build/install, its own output format).
- **27 Nov 2026, in chat: the translation's engine values** (sheet row "Translation link"; options (a) the builder reads
  them from the player's translated discs at build time and gives them to the C as a generated list, nothing kept in the
  project, the PC installer the same; (b) our own English layout values behind a switch): "A) for the translated disc".
  So (a). With SF3PC's constraint (`TRANSLATION_CHANGES.md` "SF3PC's constraint"): one (site id, value) format, a
  generated header on the Saturn, a runtime table filled from the install under PLATFORM_PC, the original's values the
  default.
- **20 Nov 2026, scene-file code-space bars** (question: show bars for the 7 scene files the Definitive's own fixes
  fill too, or only those your extra choices touch?): "Add it to part of an expanded display, along with other items
  that are lower probability of being useful to a person selecting mods, but they should still flag if filled." So: an
  expanded (collapsed by default) part of the limits display holds the scene-file bars and other rarely needed limits;
  any of them that fills up is flagged in the main view.
- **20 Nov 2026, a films section below Bug fixes:** see "Campaigns, titles and films".
- **1 Dec 2026, the mod layer's ids** (the user to SF3PC, relayed by PC Native; `Work/sf3pc/promotions_proposal.md`,
  "The agreed data design this follows"; the mod layer itself stays after the foundations): "Real IDs would be just the
  0x00 right, and local IDs can be anything except for 0x prefix"; "users can enter whatever ID they want, I'll warn them
  about excel formatting". The parent column is always filled, with "SF3" written out: "I want "SF3" there so users can
  filter and sort more easily, and not conflate mods where a parent name has accidentally be deleted or is yet to be
  written." So a blank parent is reported. Follow-ups when the layer is built: eight merged tables still write decimal
  sf3sync_ids (element_bonus, effect_types, hero_list, special_chance, friendship_levels, weapon_ranks,
  support_bonuses, monster_portraits) and must write 0x; DATA_TABLES.md's decimal-ids-accepted rule ends for id
  columns; "/" joins several-part keys, so a local id can't hold one. Still to confirm with the user: a mod's own new
  ids carry the mod's name as parent; a parent column for the row's own id (to change another mod's entry).

## Extensions and Tweaks

- **14 Dec 2026, in chat (~04:00): larger shop inventories** (to the lead): "I don't think we planned a shop inventory
  extension at any point. This is a requirement, I need to be able to allocate larger custom inventories. Can this be
  developed and tested now?" So: the Extension Extended shop lists (catalog `extended-shop-lists`, planned until its
  tests pass; branch r4-shops): the owner's workbook (`Work/shops/SF3_shop_inventories_v2.xlsx`, made by
  `make_shop_inventories.py`; the first one is read too) through the builder setting shop_inventories; 5,440 bytes a
  bank, at most 63 items a list (`ENGINE_NOTES.md` "The shops, X023", the lists' room). Open on the question sheet: the
  per-list maximum, the deals and rare items from the workbook, the PC's way to pass the workbook.
- **23 Nov 2026, the retail debug menu** (round 22): "1 - strip debug by default, but it would be a Tweak the user can
  enable if desired."
- **22 Nov 2026, the Definitive's battle numbering** (round 20; off while the chosen content fits one numbering,
  per-scenario won flags switched on automatically when it doesn't, value 2 only if a mod needs it): "Yes, this
  behaviour should be characteristic of any module of the Extension type." So: every Extension switches itself on (at
  the smallest step) only when the chosen content needs it.
- **22 Nov 2026, Gaiden banks** (round 19; questions: an Extension with steps 1-3; the Definitive's battle-numbering
  setting; the gate on S3's battle-id rules now or later): "1 - Yes, as extension - no use their being included unless
  Gaidens are selected so they'd be an automatic extension. We'd only need 1 bank to cover all Gaidens. 2 - If we only
  need 1 bank for the Definitive, that would be useful in saving space I assume? If everything can be fit on a single
  bank, then sure, otherwise split them per scenario (unless I've misunderstood) 3 - if we know the gaiden will need it,
  worth resolving now". So: one Gaiden bank, automatic when Gaidens are chosen; the gate on S3's battle-id rules built
  now (a Gaiden bank needs it). *(2: follow-up on the sheet.)*
- **22 Nov 2026, battles, Gaidens and challenges as one design** (round 19; key everything on (bank, battle id); one
  design document before building any of them): "Yes to both".
- **20 Nov 2026, one rule for Extensions** (round 18; question: an Extension switches on at the smallest step the
  chosen content needs, the player may pick a bigger one, every step shows its cost the same way, cartridge-only steps
  say so, and the larger specials lists become steps of the specials Extension rather than a Tweak; agree?): "Agree, all
  extensions should be in the Extensions section of Core where they automatically adjust based on the mods installed."
  So: every Extension sits in Core's Extensions section and follows the mods chosen.
- **20 Nov 2026, the larger extended-specials list** (options: (a) with the RAM cartridge only, (b) names loaded when
  needed, (c) shorter name storage): "RAM only versions are fine, 75 is enough for the basic extension. 120, 300 and 512
  (or closest too) would be roughly the goal, but stray from those if it's more efficient.." So: the basic Extension
  stays at 75 named specials past 255 (no cartridge); larger steps of about 120, 300 and 512 come as cartridge-only
  builds, sized to what packs efficiently. Earlier: catalog `extended-specials` (16 Nov: "512 should be fine but higher
  is good").
- **20 Nov 2026, Gaiden banks** (per-scenario battle numbering; question: a bank each, one "Gaidens" bank, or a few?):
  "All Gaidens can be grouped into one bank, but 3 banks would be the maximum I'd feasibly need - what do we lose/miss
  the opportunity for by increasing to 3, and what advantage is there per bank added? Can we come back to this once I
  understand a bit more" One bank is acceptable, three the most; not settled. *(follow-up on the sheet.)* Earlier: 19 Nov
  "Build now for testing" and the breakpoint rule (`SCENARIO_BANKS.md` §15, `EXTENSION_LIMITS.md`).

## Mods (specials and shops)

- **15 Dec 2026, round 106 (the sheet): the spells and looks answers.** SPL42 "A)": a Dash recast keeps the higher
  bonus and adds the turns, held to 5. SPL44 "A)": a Stop recast sets the turns left to the new cast's. SPL43: "New icons
  would be good, but ideally sourced from StHA/Shining Wisdom if there are any available there" (read as icons for all
  three of Endure!, Meditation and Doom's countdown; pictures first). SPL45 (the Dash/Barrier lines): "Hold on these for
  now, spellpack is still WIP". XI5L: "Yes, fine" (the gold Temper sparkle; merged ddda0ce2). HE1, a mod, planned after
  the foundations: "The flash/sparks when a blow is struck. Lowest > highest = teal/yellow/orange/red/purple. All attacks
  that produce damage/contact sparks." WP1: "A), if stable" (552 polygons a side, only with the stability checks).
- **26 Nov 2026, in chat: the monster/NPC art review and widescreen** (sheets in `Work/reports/monster_npc_art_2026-11-26/`):
  - "For the graphics - those portrait differences are imperceptible" (the two S1 portraits of group 2: share S3's).
  - Models (models_group3_01: S3/PD reference on the left, the other disc on the right): "White Knight is two different units,
    which should be termed Royal Guard (left) and White Lord (right) in the unified build." (left = S3's X8PC711, right = the
    PD's X8PC805: two monsters with their own names.) "The S3 mercenary and Cerberus appear to have slightly more detailed
    shading and are preferred. The Giga Breaker on the left is much more detailed than the right and should be default."
    (S3's X8PC733.) "The Wolf Baron and Mega Loader appear to be the same except for the area of the sceen certain parts have
    been rendered." (treated as the same: S3's.) Note for the build: S1's monsters keep their attack animations in X8AN files
    and some bone counts differ (Mercenary 20 vs 19), so a model swap takes S3's animations with it.
  - Later the same day: "The rest of the models look identical to me, use S3. Hermit Crab s3." (models sheet 01's Assassin,
    Hydra, Wyvern, Harpy, Succubus, Sniper: S3's; the Hermit Crab's S2 sprite sets: S3's.)
  - The remaining sheets (in chat, verbatim): "Sheet 1 - use S3 for all except Braff, his S1 appearance represents a P1 form
    and his S3 appearance a P2 form, they are distinct. Sheet 2 - sniper, megaloader, blue dragon (again?) Zephyrus, and
    tentacle legs/arms should use S3 models. The left Scissor Crab model is S3B5 boss, Brute, while the right is an actual
    Scissor Crab. The Rainblood have cloaked appearance in S2 but lose their cloaks and reveal their bodies in S3
    appearances, they're distinct." "For the portrait sheet, use S3 for all except the purple/black masked monks seem to be
    mixed up, either purple is fine for purple as is either black fine for black." "Group 3 sprites - it appears many of
    these are slightly different animations and should be retained individually ... The Sailor/Key was odd though, as the
    sailor appears as a key in S2. Then from about 140 onwards they appear to be often distinct sprites that aren't the
    same. Better be safe than sorry ... let's not take risks there." "Narrowed widows should be shrunk towards the centre"
    So (the user's "Sheet 1" = models_group3_02, "Sheet 2" = models_group3_03):
    - S3's models: Imperial Mage, Master Mage, Thief, Aspinia Mage, Dark Mage, Queen Worm, Fiale, Blue Dragon (S1 and S2),
      Hydra (S2), Taros, Succubus (S2), Sniper (S2), Mega Loader (S2), Zephyrus, Kraken Arm and Leg (the PD's).
    - Kept distinct: Braff (his S1 look = his first-promotion form, S3's = his second; S2's kept too until said otherwise);
      the Rainblood (S2 cloaked, S3 uncloaked: Bishop, Queen, King, Pawn, Knight, Rook); Scissor Crab split into two
      monsters: S3's X8PC904 = "Brute" (S3 battle 5's boss), S2's X8PC851 = "Scissor Crab". Rogan (models sheet 04) not
      mentioned: kept.
    - Portraits (group 3): S3's for all except the masked monks, whose purple/black pairing is mixed up: each keeps its own.
    - Sprites (group 3): all kept as each scenario has them (different animations, distinct sprites; the Sailor shown as a
      Key in S2 noted).
    - Widescreen C: the narrowed 2D shrunk towards the centre.
    - The pairing used for the sheets was wrong in places (monks, Sailor/Key, Scissor Crab/Brute, White Knight): the build
      uses explicit per-item lists from these decisions, not the automatic pairing.
  - Widescreen: "The Widescreen, B is acceptable but if C can be done this would be ideal." So: C (3D wider, 2D drawn narrower)
    if feasible, B (2D stretched) as the fallback.
- **26 Nov 2026, in chat: widescreen C's text.** "None of the texts are comfortably legible, legibility is of course
  essential - are there any other methods we can consider? I saw another widescreen project that pushed to 352x256 and has
  legible text, is it just a matter of reconsidering proportions?" So: the narrowed-font options are rejected; a 352-wide
  mode is being studied (Work/runs/agents/2026-11-26_wide352.md); C phase 2 waits.
- **27 Nov 2026, in chat: the Blacksmith mod (finalised spec).** "I think I've finalised the basic blacksmith mod, which
  would simply be a mod in and of iteself rather than part of a package at this point." The spec, verbatim, is in
  Work/incoming/blacksmith_2026-11-27/blacksmith_mod.tsv: menu choices Craft (Give icon, standard), Reforge (Take icon, a
  crafted weapon as the material; cost = the standard crafting price for the character's equipped weapon type + 1/4 of the
  material's purchase price), Request (Special Deal icon, every craftable item the character can equip for sale at the
  weapon's purchase price + 1/2 the material's purchase price, no material used), Temper (Repair icon, an upgraded version
  for 1/2 the weapon's purchase price, a sparkle on the icon, with increased stats, resistance, a new special, a spell on
  use/equip or another trait); behind the counter, Gamble (at a Haggle's rate from the front, 100 % from behind: a random
  mithril item of that mithril's pool for 9,500, with the blacksmith's line quoted in the spec). A mod, so built after the
  foundations (23-24 Nov rule); questions on the sheet now.
- **30 Nov 2026, round 60** (chat). "So loading times for starting battles aren't too big an issue, it's more combat scenes as they're so frequent." (combat scenes' loads first). "It's also worth considering that we can just add a '4MB only' variation of mods that would make use of the extra RAM in any notable way" (4 MB RAM cartridge variants of mods are acceptable, e.g. the cartridge as a load cache).
- **30 Nov 2026, round 61** (sheet, verbatim in `answers_61.md`). RM1 (how S2's questionnaire ends): "The 'name everyone' should have been dropped as it's now both no longer needed due to the Save changes, and also should be a builder/installer element itself as I previously mentioned" (no "name everyone?" prompt in any scenario's one-room flow; naming the force is a builder/installer item, in BUILDER_GUIDE.md's ideas; the gold bonuses unchanged). SB1 (the six lines 0x92D-0x932 between Crewart's exit and Fiderit's line): "I made a mistake, the cutoff point should be after those 6 lines." (the camp scene's part played after the first S1 B3 boss runs through Campbell's answer; Fiderit's line opens the part after the second). S1O2: "A)" (the S1 campaign and the Synchronology both start at X1OP102's district flyover).
- **30 Nov 2026, round 62** (chat, after X007 was 10 bytes short for Retail debug mode with the Synchronology): "Remove the enemy move speed, it's not worth that size - move speed can remain fixed, the default pace is fine" (the enemy movement speed item and switch ENEMY_MOVE_SPEED are removed; enemies always move at the original pace; the options page loses the row, the save keeps the byte reserved). The same day: "I was unaware about the space cost of the speedup being an in-game setting - it could still be allowed as a build-time mod." (ENEMY_MOVE_SPEED returns as a build-time mod only: off in every preset, no options page row).
- **1 Dec 2026, round 63** (sheet, verbatim in `answers_63.md`). BF1 "A)": X014's off-by-one (the >512-polygon defender crash) is fixed as a Core bug fix, tested on the Saturn first. IO1 "D)" (read as the D: drive; confirmed on the sheet before anything moves). WI1-WI3 (PC limits): "PC shouldn't be constrained by the Saturn ... There shouldn't be any expansion designs for the PC that are attempted to be passed over to Saturn from this point. When I speak to the PC fork, I am speaking only to the PC fork ... The two are distinct projects now, that's why they're forked ... the PC fork only needs to speak to the Saturn decomp and work with it, it shouldn't be telling it make new features that have only been shared with the PC fork. Please ask more clarifying questions until we're confident that you understand the distinction and we've delineated the projects." WI2: the disc-image builder and the PC installer are not one interface. WI3: "come back to this, other questions in this sheet, and also include any other assumptions you've made". Done: the Saturn session paused all PC-driven work (the wide ids / PC sizes plan: wide-ids-5 and wide-ids-8a unmerged, phases 8b and 10-13 not started); delineation questions on the sheet.
- **1 Dec 2026, round 64** (sheet, verbatim in `answers_64.md`). IO1: "I meant D:, yes" (the builds' temporary working files on D:, everything else on P:). The Saturn session and SF3PC (SP1-SP8): shared labour for different ends, PC work stays PC-only, "anything you learn that may be useful for the Saturn can be utilized" (SP1 A); PC-only code "should be removed and only used by the SF3 PC repo" (SP2); the user may not know whether a PC suggestion is viable and stable on the Saturn, "and that's something that should be asked" (SP2); the nightly keeps its PC step (SP4 B); SF3PC may send notices, questions, shared bugs and PC work requests, "assuming the scope is defined" (SP5 A); the mixed assumptions withdrawn (SP6 A); SF3PC reviews the PC caps (SP7 A, asking whether sizes are set at install rather than at run time); "The PC structure has no need at all to be bound by the Saturn structure beyond what's required for operation, the whole purpose of a PC port is to have complete freedom with modding tools and changes" (SP8). Scope (SC1-SC5): four repositories, "have them all as folders now, I'll push to repos soon" (SC1 A); nothing renamed or split until the organisation is confirmed (SC4, 2 Dec); SC2, SC3, SC5 explained in more detail for the user's review on 2 Dec.
- **2 Dec 2026, round 81** (sheet, verbatim in `answers_81.md`). SC6 "A)": five repositories (SF3 Decomp private; the decomp tool public; the builder with the mods public, compiled pieces; SF3PC-decomp private; SF3PC public); the split plan for the user's review first. LT2 "A)": no preset sets the combat fade length (100% unless the player picks another). CM1 "A), it's considered a correction": Premium Disc specials in Core > Unification, on and locked. Smart Target (CM2, ST1-ST3): "These could just as well be called 'S1 targeting' and 'S3 targeting', that's the goal. We don't need to change anything about how the targeting works." and ST2 "B), it should just be the default S3 targeting, switched on by default." -> the option is the original S3 targeting (On, default) vs the original S1 targeting (Off); the weakest-first branch is held. SK1 "A) for now, but try in one scrolling window of 3 lines." PP1 "A)" (all eight PD faces). RF1 "A), and also let's change the HP/MP regen to 1/2/4/6 instead" (I draft the per-character list; regen 1/2/4/6). RF2 "A)" (the Coloured Friendships shield stands in). RF3 "A)" (every kind of elemental damage). RF4 "B) - message "[Guard] is guarding [targeted defender]"". RF5 "B)" (no counter, no EXP for the guard). RF6 "A) good point, also Berserk" (no guard when asleep, paralysed, frozen, charmed, berserk). RF7 "A), special attacks as well though" (normal and special attacks on that one unit; not spells). XS1 "B)" (Demon Call and Flame Prison animations from S1's and S2's own discs). BP21 "A)" (frames in order per scenario) with a spreadsheet template for assigning them. US1, US2, BP20: the user's questions, answered as follow-ups.
- **2 Dec 2026, round 82** (sheet, verbatim in `answers_82.md`). SK2 "B)": a Battle Skip window closes by itself after the Message Speed wait, a button sooner. SK3: "Level ups should just be displayed in the same way that the post-battle messages are, not treated any differently - the goal is no fade if this switch is on, right? Unless that's unstable." -> no fade, level-up lines in the same windows, if stable. Cleave and Pierce: NA1 A (light up every unit in the area), NA2 "B), we'll have options for off/A/B" (one scene per unit hit; setting Off / A / B), NA3 B (straight lines only: Cleave targets orthogonally adjacent units, diagonals only caught; Pierce targets along orthogonal lines), NA4 A (enemies only), NA5 A (only the aimed unit counters), NA6 A (EXP per unit hit within the per-action limit), NA7 A (height rule continued, as built), NA8 A (AI aims at single units; plan area aiming and other AI enhancements). New planned items, the user's words: Friendly Fire (Difficulty Tweak: allies in range hit, optionally targetable; "no XP is provided for attacks reducing HP of units on the same team, unless they have a Berserk or Charm condition - not from friendly targeting"), XP Cap Removed (Ease of Use: one mode for all EXP gains, one that keeps spells and healing at the standard limits), AI enhancements. US2: "Forget my idea about splitting battle save, if we can get the save file to 201 that's great" (A: rebuild with the check). US3 "B) would be ideal for smoothness" (offer to write the unified save over the original when there is no room). BP20 "B)" (the user's film pipeline for all 40 frames). SC7 "A)" (leak checks and the public builder before the PC cut; a critical review asked for, given in chat). SC8 "A)" (the user's own art in the public builder, only ticked files). ST4: "please revert the naming of smart targeting. Option B)" -> the row keeps "Smart Target" Off / On (On = S3 targeting, the default in every build). US1: follow-up 2 on the sheet. Sheet rows that share context state it once (the user: "90% of the text from previous cells is repeated").
- **3 Dec 2026, the repository layout** (the owner on the SF3PC sheet, round 13, S5 "A)"; recorded in SF3PC docs/DECISIONS.md round 13; it also answers this sheet's SC6 and replaces the five repositories and the separate SF3PC-decomp): three repositories, "Three repositories instead of five": SF3 Decomp (private; SF3Sync renamed on GitHub only, the folder keeps its name; all the game code for both platforms, the PC's own code in its own files and behind the PC switch, never built into the Saturn's images); SF3 Tools (public: the builder and the decomp tool as two folders, one export, one leak check); SF3PC (public: the engine and the installer). The PC builds from a pinned commit of SF3 Decomp, moved only when the owner chooses, after the PC checks pass. Conditions on the Saturn side (agreed with PC Native): a PLATFORM_PC compile step in the pre-merge checks; a format version word in BankFile and the save container with the next change to either. SP2 ("PC-only code out of the Saturn decomp") is superseded: own files + PLATFORM_PC.
- **3 Dec 2026, round 83** (sheet, verbatim in `answers_83.md`). Cleave and Pierce: CP1 "This wouldn't be weapon type, it would only be specific weapons that have this property. If you add that column/allowance to the data csvs then that should be fine." and CP2 "it's going to be extremely specific to individual weapons that I will assign" -> a per-weapon data column, assigned by the owner, no rule by type or reach; CP3 "B)" (each unit hit rolls its own critical and weapon special); CP4 "A), but is there any other wording we could use that might cover both outcomes? Also, sometimes units block instead of dodge." ("no effect" for now, wording options to come); CP5 "Use the physical attack height limit, fine if that's the same as spells". US1: the owner's model is one import source per scenario start (1>3: Scenario 1's data, Scenario 3's assumed Scenario 2 data); follow-up 3 on the sheet. Overnight (the owner): no P:-heavy work before 11:30 on 3 Dec; temp, outputs, images and new worktrees on the SSD (D:\SF3Sync).
- **3 Dec 2026, round 84** (sheet, verbatim in `answers_84.md`). Cleave and Pierce: CP4 "B)" (each other unit hit has its own blocks / dodges line); CP6 "A)" (height gap from the aimed unit); CP7: "Regular combat scene takes place with target of the cleave/pierce, that scene ends and fade back to battle map, where - provided the target didn't counter which should prevent the cleave/pierce effect but no the standard damage - a notification comes up with \"{extra target 1 name} took x {standard damage calculation, no crits, can dodge, can't counter} {cleave/pierce} damage from {attacker}!\" and then any additional targets listed" (later: cleave/pierce weapons may use only special animations with a sustain pose). DK1: "There should be an individual tweak for all of the mentioned characters. If the player also installs the relevant character mod, that mod would need to prevent its related Tweak switch from turning on." Single Weapon SW2 "B)" (the weapon skill entry follows the replaced weapon). Difficulty Config DC1 "A)" (per save), DC2 "A)" (stat rows with Custom only). Battle Skip SK4 "A)" (n x the Message Speed wait). Unified save US5 "B)" (a list of the originals to choose from), US6 "B) \"Not enough room in storage.\", \"Which save do you want to overwrite?\", \"This save will be permanently lost\"." Town music: TM1 "0x1D and 0x1E are the Smithy and Tavern music respectively, anywhere that plays them would comprise this list."; TM2 "B)" (S1/S2 scenes and the Premium Disc now); TM3 "a game loaded within a church would play the church music as normal unless disabled by the mod settings, in which case it would play the town music."; TM4 "A)". Blacksmith BK1: "The blacksmith mod menu I submitted on the 27th is definitive, the old one is deprecated. The Blacksmith Selection Ease of Use mod is a distinct mod that a) in default, replaces the standard blacksmith behaviour with the equippable-type vendor menu allowing the player to select the item to craft for that character, b) with the Extended Blacksmith mod, it applies that same method when players select the Craft menu." Campaigns CA1 "A)" (offered in every template whose disc carries the scenario; O86). Haggle HG1: the Premium Disc too ("in case the PD is modded to include them eventually"). Extended Items: XI2 "A)" (full descriptions), XI3 "A) - though only rare equipment shouldn't stack. Rare items like mithrils, and rare consumables like potions, healing rain etc can stack.", XI4 "A)" (the 512 step before the weapons work); XI1 asked back (limits with / without the cartridge, new items with their own icons; tempered items reuse an icon with a sparkle at the top left). Growth Randomizer: GR1 "B), except for MP which wouldn't get any growth if the character has no MP." (pooled), GR2 "A) but remove the final bracket from this equation for each promo tier, as the final bracket growths should not be subject to this rule.", GR3 "A) - is this within promotion tier or within growth bracket? I thought I said the latter. We could do both." (a setting, bracket or tier). Show High HP HP2: the bands follow the owner's 13 Nov list top first (grey > white > teal > purple > orange > brown > pink > blue > green > yellow; today's five lower colours kept in order, grey the top as usual): "retaining the original colours for the original bands, in the same order, with the new colours I listed in the order I listed for the additional bands" (to confirm with a picture). PT1, GR4 asked back.
- **3 Dec 2026, chat (after round 84).** Goal: "the overall goal is to include SW and StHA (parts if not whole, possibly modified) to be included as a bonus in the all-in-one disc as a special edition package with preset switches and mods to fit the Saturn + 4MB limit, ie basically include them as optional core campaigns on the builder if the user has the discs." Status window tabs: "expand to Status and Magic instead of shortening, and also do All Caps" / "STAT and MAG are fine if that's too long" (capitals; full words fit only with 9-dot gaps: sheet SS3). PD content in the all-in-one: "PD films and gallery would be optional, but Gallery would behave like a switch and be on by default, but turn off if space ran out. The PD battles are rolled into Challenge Battles, and the monster sprites/models not already in the game would be part of the Unification I guess, and the music is already in the Unification so I guess we're covered." Disc space: "I'd much rather just pursue quick wins instead of going into great depths on this one" (the S1 zone copies stay, per round 58 LD1; no full unread-file census). New ideas to plan (Work\incoming\ideas_2026-12-03): spell slot expansion (8, Holy Ark style), a skill tree (1 point a level), class perks, "it's now time to start work on the Spell and Special merchants if we have enough shop space to do so" (sheet SS1-SS13); Mercenary mode: "I'm only interested in a feasibility study at the moment".
- **3 Dec 2026, round 85** (sheet, verbatim in `answers_85.md`). Unified save: US1 "A) sounds more stable, go for it" (1>3 takes Scenario 1's characters and outcome flags; where S1 and S2 share a flag, Scenario 3 keeps its assumed Scenario 2 value); US7 "B)" (offer every original when deleting them together makes room; pick one, the list comes again). Premium Disc text PT1 "A)" (a linked translated Premium Disc image). Growth Randomizer: GR4 "A) is fine for now" (level cap 3-10, default 7; promotion cap 10-30, default 15); GR5 "B) but only first 5 brackets, the last bracket is treated separately" (follow-up on the sheet); GR6 "B)" (MP's promotion bonus re-dealt among characters with MP). Show High HP HP2 "A) yeah, this looks good". Single Weapon SW3: "The single weapon should always get the same number of points as the weapon type with the most points." Extended Items: XI1 "B) would be required for the Unification right, because of the icons/items like Spark Blade and the rapier that's only in S2, so if any extension requires the 4MB cartridge that's fine." (its last sentence cut off: follow-up); XI5: the sparkle is the Confuse icon's top-left one, same place, "coloured gold instead of silvery blue" (drawn at run time). Unbroken Music TM5 "A) - assuming this only covers buildings within towns". Control Tweaks CT1 "A), the drop is received by the Guest and can be freely given to a full force member if the player decides to use Give to do so."; CT2 "A)". Cleave and Pierce CP8 "B)" (a second EXP line on the map after the notices, a level-up window there). Spell slots: SS1 "A)" (every box a castable spell); SS2 "A)" (the hidden Merchant slot) with "the brought spells with have their own learn table that's generic to that spell" (vs SS10: follow-up); SS3 "A), it looks good" (STATUS MAGIC ITEM FRIEND SKILL, 9-dot gaps); SS4 "A), they're invisible unless selected, at which point they become visible. To highlight this is intentional, their background box should be silvery instead of the goldish background box at present"; SS5 "A)"; SS6 mockups first. Skill tree: SS7 the gem design (4 gems beside each skill icon; levelled orange, multi-choice one colour per option; stat and element colours; "can we plan to add the 8th unused element type, being Poison?"; "5 branches of 3 steps (3 promo tiers) each with 4 levels or multichoices"); SS8 "A), spend by talking to advisor and leaving conversation" (a members list and the tree window; names, trees, descriptions, colours and effects "will be supplied later"); SS9 "A) - they stay until promotion at which point they reset and players can reallocate their gained points (no points can be spent in current promotion tier until all points from previous promotion levels are allocated)"; SS10 "B)" (personal slots beyond today's, the record grows into the 201-block save's room; "Spell level progression for merchant spells wouldn't exist"; sold or replaced spells go back to the merchant's stock). Class perks: SS11 "A)" with "I don't want to commit to anything, just to know if anything I mention is expensive, like the summoning of tamed monsters for example."; SS12 "I'll refine these on a spreadsheet". SS13 "A) is fine" (spell slot phase 1, no visible change, may start).
- **4 Dec 2026, round 86** (sheet, verbatim in `answers_86.md`). Extended Items XI1 "A)" (the Unification's new items fit the version without the cartridge; later extensions may need it). Spell slots SS2 "A)" (a bought spell has no level progression). SS6, the owner's layout: "If the resistance icons/numbers can be moved down a few pixels, is there room for 2 columns of 4 spell icons, with the red spell gems stacked to the side indicating how many levels the spell has/how many of those levels the character has attained?" and "the two leftmost spells on the battle spell selection grid shouldn't be hidden until selected, they should simply only display if they're there" (revises SS4; mockups N4/N5). Cleave and Pierce CP9: "Let's just say the Cleave doesn't gain XP from additional damage from the cleave, just for the damage done to the target" (read: no EXP and no weapon skill points from the other units' hits; gold from monsters they defeat stays); CP10 "A)" (the map's windows close as Battle Skip's).
- **4 Dec 2026, round 87** (sheet, verbatim in `answers_87.md`). Coloured weapon models WC1 "A), we're aiming for beta release, stuff like this is better caught by beta testers than scanned over. I've had a look at all the weapon designs and approved them." (on in the Definitive and Enhanced presets). Synchronology: SY1 "Not 100% sure on this - A) for now unless you can see an issue" (S1's chapter end after Medion's part D); SY2 "A) - I guess it's basically envisioned as \"If one hero loses and the other succeeds, the battle for the remaining hero plays out as it originally would with no cuts, before the sequence picks back up once that battle is complete.\"" (B15 whole after a retry, as built); SY3 "A)" ("Sync. <n>" in the save list); SY4 "The same merge point as with the original games, which is after arriving in Remotest (not sure exactly when it's triggered, but after defeating Medion and before gaining control in Remotest I believe." (the forces' gold and storage merge there). Class perks PK1 "B), providing soon" (the owner's perk spreadsheet first). SY5 (chat): "SY5 - As built, agreed" (at the Remotest merge, what goes over gold 999,999 or an item's 9 is lost).
- **4 Dec 2026, round 88** (sheet, verbatim in `answers_88.md`). Blacksmith BS5: "For now, can we shortcut this with tempered weapons gaining 1 weapon rank and leaving it there until refined? This can utilize the unused 4th rank tier, but the 4th rank bonus should be changed to +6/12/21 for weapon xp level 1/2/3." (Temper for now: +1 weapon rank until refined; the 4th rank's attack bonus +6 / +12 / +21 at weapon XP levels 1 / 2 / 3; replaces the tempered weapons list for now.) Growth Randomizer GR5 "A" (the last bracket keeps its original growth). Skill tree: ST1 "A) for now, yeah" (Friendship, Magic, Physical, O-Q, I / J / K); ST2 "A) - and if the next tier skill hasn't been unlocked", plus "Add a mod option to have all visible from start, but default that to off.", choice crystals shown only once picked and hidden until the parent skill is selected, the default orange gem colour light grey for now; ST3 "B) Promo tier only if the preceding tier skill was multichoice, but if it was a levelled skill then promo tier+lvl 4 preceding tier steps are required"; ST4 "a)" (1 point a level-up); ST5 "Actually, cancel this mechanic - skill points shouldn't reset. Instead I'll give 'Reset Skills' as an HQ skill to some people."; ST6 "I've reconsidered - the multi-choice skills should cost 1 point each and all options can be selected in any order, unlike progressive skills which must be levelled up and follow a (revised) 1/1/2/2, 1/2/2/3, 2/2/3/4 order."; ST7 waits for the owner's updated file; ST8 "B), don't restrict to HQ actually, just as long as the player has control/can access menu and isn't in combat." Status window SS6: new mockups asked (the original gems stacked as N4 without their black border, the pixel sizes, a vertical stack with the lower level on top).
- **4 Dec 2026, chat, the MAGIC page's gems (SS6)**: "The new gems with white borders are good, commit." The level gems are the game's own (16 x 8 texture), drawn 1:1 with the black inner border removed: 13 x 6, four stacked touching = 24 dots, the icon's height, nothing squeezed (mockups N6 / N7, `Work/analysis/mockups_2026-12-04`). The stack's order (N6 as N4, or N7 lowest level on top) and how unreached / missing levels look (SS6b) stay on the sheet.
- **4 Dec 2026, round 89** (sheet, verbatim in `answers_89.md`). MAGIC page SS6: "Lowest level on the bottom" (N6). SS6b: "Can we only show unearned spell levels that are available within the current promotion tier?" (a level not earned yet is drawn, red at 40 % with a grey border, only when it can be earned in the current promotion tier; later tiers' levels and levels the spell lacks are not drawn). First-person view (`FIRST_PERSON_VIEW`): FP1 "A), we'll use interiors and skyboxes from StHA once the decomp is complete" (towns and outdoor maps only for now); FP2 "A)" (the battle first person's sky on outdoor maps); FP3 "B)" (first person stays on while talking); FP4 "Off by default"; FP5 "A)" (eye 32 units up).
- **5 Dec 2026, round 90** (sheet, verbatim in `answers_90.md`). Skill tree: SK1 "A)" (a step costs its own tier's row); SK2 "A)" (one pool, any open step any time); SK3 "A) - mod option switch to have characters join with all earned points per their level unassigned (it would be +9 at P1 and +19 for P2 ), and random assignments (can this be all 4 levels of one progression skill at random, then a random distribution of points elsewhere? Otherwise just random is fine)" (late joiners and old saves: level - 1 in the current class, +9 at P1, +19 at P2; a setting Unassigned / Random; the default is a follow-up); SK4 "A)" (no SKILL tab in battle); SK5 "A)"; SK6 "A), but it can only be done once per battle - all HQ abilities have this provisio, they can only be refreshed by completing the next battle" (every HQ ability, Reset Skills included, is used once and refreshed by completing the next battle); SK7 "B)"; SK8 "A) would be ideal if we can ask the player to confirm their choice on trying to exit the status screen?" (buy at once; on leaving the status screen the game asks to keep this visit's purchases); SK9 "Skill Tree would be a mod unto itself. Off by default, in the mods section." Extended Spells: XS1 "A)" (the owner writes the new spells in the CSV); XS2 "a)" (74-76 the PD's spells everywhere, new from 77); XS3 "A)" (127); XS4 "A), can we have recolours at negligible cost?" (the game's icons + about 4 new); XS5 "A)" (existing animations for now; recolour / invert / reorient asked); XS6: "It should be added as a bugfix (it has some gameplay implicaitons but the monsters have these spells for a reason and should use them)" (monsters with status spells cast them in every scenario: a bug-fix item; the owner saw a masked monk mage cast Confuse in S3 battle 3 in a test build).
- **5 Dec 2026, round 91** (sheet, verbatim in `answers_91.md`). Skill tree SK3 follow-up: "B)" (the join setting defaults to Random). New Attack Targeting, a new request: "Can we also add a range for Cleave that hits an additional row deep? These new targeting properties will go on weapons added in a pack later, and also on some new spells. If it's no trouble - also a 4-deep Pierce, and a range that encompasses the 8 tiles around the caster/user, but no other tiles?" (Cleave 3x2, Pierce 1x4, the 8 squares around the user; for a later weapon pack and new spells).
- **5 Dec 2026, round 92** (sheet, verbatim in `answers_92.md`). Status casters XS6b: "A) - yes, all enemies that have status magic have it for a reason and should be able to cast it. This will affect balancing but that's acceptable" (a second bug-fix switch: monsters that know a status spell but have no status action get the rule in place of one damage-magic action). Blacksmith Temper: BS11 "B)" (all 102 temperable now; the full version makes new items only for the 31 ordinary shop weapons, the 71 rare ones keep the +1 rank) and "Tempered weapons should sell for 1.5 their standard sale price"; BS12 "A)" (attack rank only); BS13 "B) - accept it, with a message (displayed when the Broken refusal message would be played) 'It will lose some edge in storage, is that okay?'" (yes: stored untempered); BS14 "I think the E can go, actually" (the worn items' E mark goes, the sparkle top left everywhere) and "there's some incongruity between the usage of Lv and L to denote level. Can this be checked, and if safe unified to be L everywhere as a bugfix?"; BS15 "B) - for the moment, this is a quick and simple implementation with no balancing. It needs to be finetuned later." Spell slots SS14: the accessory spell's level by character level, "lv10 UP unlocks accessory breakpoint 2, lv 10 P1 unlocks breakpoint 3, and L20 P1 unlocks breakpoint 4"; the weapon-spell table to be extended to ~126 rows later. First-person view: FP6 "A)" (examining keeps first person; text boxes must not cover the speaker's face: to check); FP7 "A)"; FP8 "B)" (night: S1 Quonos from chapter 3's start until Vandal is defeated; S2 from entering Stump village until sleeping in HQ; S3 battle 1 until the scene entering Destonia harbour, and the prologue's pan up; S3 Maya village from the force's arrival until its battle is won); FP9 "A)". Data review: "if we know what needs to be added, can these just be added to the data template and override csvs?" (a question, not a decision; checked 5 Dec, drv: the filled craft columns are disc-derived values that nothing reads, and the forge data already has one source, blacksmith_materials.csv -> X027's table; the characters columns are obsolete (data/restored_friendships); the empty ones belong with their features: back on the sheet).
- **5 Dec 2026, round 93** (sheet and chat, verbatim in `answers_93.md`). Blacksmith: BS14 "A)" (the worn items' "E" goes only with the Blacksmith); BS16 "Don't show text in green if we have the sparkle, default colour is fine. And we need the sparkle everywhere, that's part of the point isn't it? It gets drawn over the icon everywhere to indicate it's different." (no green name on any screen; the sparkle over a tempered weapon's icon wherever it is drawn: shops, HQ, the Give panel; to build). Level label BS17: "let's just drop this and retain the notes on where it needs to be done" (the class page's "LV" is the translation's message 0xB0; left). Spell slots SS14: the owner's terms, "The 1st/2nd/3rd breakpoints refer to the 2nd/3rd/4th entries of the weapon spell progression" (follow-up on the sheet: the built table, entry 2 at level 10 unpromoted, 3 at level 10 P1, 4 at level 20 P1 and for P2). Chat: "I think the skill tree + spell expansion should require RAM cart, trying to make them fit otherwise will be excruciating" (the Skill Tree and the spell expansion, Extended Spells with its new icons, are cartridge-only: XS4's "about 4 new icons" limit no longer binds them); spell icon mockup: Disappear = "the angel without the wings as the hollow person outline". Friendship icons (a sheet note): magic attack from the Anti-Spell / Dispel icon's staff without the cross and the green hat, magic defence the green hat (mocked up with the spell icons).
- **6 Dec 2026, inputs** (chat and a sheet note). The owner's spells and skills workbook (`Work/incoming/spells_skills_2026-12-06/Book2.xlsx`: 74 spells with four levels of distance, targets, damage and cost, behaviour, icon and animation; the Skills sheet for the skill tree): "Okay, I've updated the spells and skills. Can you start development of the functions required and prepare questions for anything that needs addressing?" (plan `Work/runs/agents/2026-12-06_sspl_plan.md`; questions SPL / SKL on the sheet; its animation rule: "the palettes and effects should all exist in spells and specials already, we want to recombine, recolour, rescale, and move existing animations, backgrounds, and effects around."). The bookcase's new sections (`bookcase.xlsx`, 11 columns): "I also have the bookcase sections suggested here, the headers are just labels and should be replaced by whatever appropriately fits in the space." A sheet note (5 Dec, after round 93): "Graphics tweak idea - in Jubei's Instant Kill special, enemies fall apart into their polygons. The tweak makes that the default behaviour for all defeated enemies (replacing the fade out)." (row GT1; to look into).
- **6 Dec 2026, chat** (Shining Wisdom and Holy Ark inside SF3): "part of the plan is to add modules for StHA and SW maps and music that uses the SF3 3d combat models scaled/lit appropriately to replicate the visual of StHA and SW attacks. The SW engine would be mostly used for minigames and one-offs, while the StHA engine would be used for dungeon segments that would appear as part of the HQ skill and be loaded into between main story battles (or via Challenge Battle). We won't need the movies from either, and only the language files for the selected user language will be required, but music and enemies/maps will be needed, so hopefully the space impact should be quite small but not sure how small". (The Skill Tree's dungeon skills run on this; the space estimate was asked of the StHA / SW decomp session.)
- **6 Dec 2026, chat** (the parts' RAM and who plays them): "the RAM should only need dungeon-relevant flags, not any story or STHA/Mars related character flags (though a temporary inventory would be needed for incursions into the SW world for SF3 characters who only have 3 inventory slots), they would be using the forces (1 at a time in SW engine, several at a time in StHA engine). The idea is that the player can access these at their leisure outside of battles (during exploration only) and so RAM should be freed up enough to allow for characters in the existing force to travel to these new environments with their different enemies nad perspectives." Asked: "With separate, new modules for the SthA/SW engine integration, this shouldn't impact loading times much right?" (answered in chat: normal SF3 loads unchanged; entering or leaving a part costs a scene-change-sized load).
- **6 Dec 2026, chat** (Expanded Bookcase, BK1 follow-up): "For the bookcase - I don't care about the section labels, if that's the issue. That's why I was apathetic about it in the message communicating it. I just want the order to be changed - is there an issue with that? Any single letter can be used for the header part." (The tabs' labels become one letter each, the original's room; the section order stays as built. bkx2 had found that 3-letter labels run X003's 256 text elements out on 43 of 102 pages.)
- **7 Dec 2026, round 94** (sheet, verbatim in `answers_94.md`; the partial answers acted on 6 Dec 20:45 are part of it). *Spell pack:* SPL0 guideline "Spells that have the same names (except Breath spells, whose original existing users should only know the levels they know in the game originally ...) between my sheet and the original spells should be treated as different spells if there's anything more than additional levels added/small adjustments ... I don't want to change attacks existing enemies have as a general guideline (there will be exceptions)" (Aura L4 MP up is meant; the two cases monsters feel, Soul Steal L1-L2 and Acid Breath to Poison, are SPL32); SPL1 A ("all the 'player cast' spells will need to differ from scripted versions"; idea: item / scene spells sharing ids, levels doing different things: researched with the spell list, SPL31, which SKL20 waits on); SPL2 Rockfall* a Pierce, or the S3 battle 9 golems' rolling boulders if usable (being checked); SPL3 B Doom: a failed luck death check falls after 4/3/3/2 turns (new countdown status); SPL4 A; SPL5 enemies: the HP / MP taken go to the caster; allies: MP for caster HP "1:2" (follow-up); SPL7 A (falls at the start of its next turn unless healed); SPL8 A; SPL9 Poison res = avg(Dark, Wind, Ice) for all units; SPL10 A; SPL11 the areas stay 2/2/3/4 turns with looks (Miasma poisoned-coloured cells with bubbles, Nightfall black, Snowstorm snow on the cells and falling over them, Thunderstrike wind / rain); SPL12 Snowstorm damages only the target on the cast and its square enables Frozen Feet for ice attacks, Thunderstrike 3/5/7/10 a turn and none on the cast (follow-up); SPL13 A (Stun = Paralysis); SPL14 Miasma 2/2/3/3 turns; SPL15 A (Disappear comes with the next update); SPL16 A, the cursor may go on an occupied cell but the cast can't be confirmed; SPL17 A; SPL18 A; SPL19 slips, the owner corrects; SPL20 A; SPL21 B "for now, but if we need to build it anyway (it will be really useful), then if there's no reason not to start, we can commence" (shared-cell plan started); SPL22 A; SPL23 "No stacking for elemental resist spells"; SPL24 A; SPL25 Megadrain: enemies' drained HP and MP shared among the allies in the area (follow-up); SPL26 A; SPL28 A (Holy Ark pictures from the player's own disc for now; later "a full installer that packages everything", needing the rest of S3's disc decompiled); SPL30 A. *Skill Tree:* SKL1 A (base; final file later); SKL2 A in essence, mixed cells held; SKL3 Restored Friendships' resistance types dropped, elemental resistance joins the existing friendship effect (if viable) and SKL4 "merge the existing friendship #2 into friendship #1, make each combo a new packaged type and then free up the #2 slot for the Skill tree friendship" (both being checked); SKL5 A; SKL6 Retaliation = the Critical / Counter friendship progression; SKL7 the friendship Charge becomes Guard; SKL8 A; SKL9 Hiker brown mountain, Sandrunner desert, Icewalker renamed Rover on dark grass, "Hill" = height differences; SKL10-12 the owner asked for a full explanation of movement costs and height (being written); SKL13 Overhead: not targetable by melee; own attacks no crit, -75/50/25 % at L1-3, L4 can crit at -25 %; healing / AI must pick both the flyer and the unit below (Burrowed too); SKL15 Train: placeholder "Do you want me to train anyone before our next battle?", trains up to the average (+1/2/3/4 over it by level), 1/2/3/4 points a session stacking between trainers, averages along promote-at-10-then-20, results in a 3-line scrolling window while leaving the HQ, every HQ ability once per battle and run after the character's own HQ talk (smiths: a menu of researched options; Promotion and Dungeoneering ask); SKL16 Recall Monster: a Bestiary-like list of earlier chapters' non-human monsters, one joins for 2x its kill gold; S1: Frank gets Pappets' capture rules and pool; SKL17 A plus the promotion bonus raised to the average +1/2/3/4, never lowered; SKL18 Melt Down returns the mithril free, Repair = the merchant's, "The blacksmith mod can be distinct, but its components would be used for the Skill Tree mod"; SKL19 B; SKL21 A; SKL23 one member from a list, "Who do you want me to bless?"; SKL24-29 A; SKL30 B (as written); SKL31 growth +15/25/40/60 %; SKL32 A; SKL33 A, and 0-MP spells / Magic 3 specials given to the force are once per kill (start unusable, each kill refreshes); SKL34 keep Egress, a new personal spell; SKL35 A (4 levels per spell aimed); SKL36 the four elements by the owner's rule, unlocked once and changeable or removable between battles for free (follow-up); SKL37 A; SKL38 A if anyone besides the heroes has four types. *Bookcase:* BK3 Domino goes after Toby and Duncan in their column; BK4 A; BK5 the owner's order is join / encounter order; BK7 A (the owner writes the five records; their action point on the sheet); BK8 "we need Scn2 to show the Scn2 information" (built by bks2). *Other:* XS7 skip a primary target that already has the status or is immune, still cast if only secondary targets are immune; a majority rule only for the hardest AI (built by sct1); SWM1 A (each part's own jingles); HQ selling (HQS1): "I said this should be a Quality of Life item, no? It doesn't affect gameplay balance or decision making at all" (moves to Core > Quality of life, on by default) and "The gold shouldn't be added until leaving HQ, changes to gold should be shown when leaving the HQ alongside the training stat updates"; HQS2-HQS4 A.
- **7 Dec 2026, round 95** (sheet and chat, verbatim in `answers_95.md`). Spell pack: SPL5 A (allies: 1 caster HP per 2 MP, never below 1 HP); SPL12 1 A, 2 A (Thunderstrike: every unit ending its turn in the square takes 3/5/7/10, the 20 % Paralysis rolled each time; Snowstorm's part still open); SPL25 A (Megadrain: shared evenly among the allies in the area, each up to max); SPL32 "1B, 2A - I'll adjust enemies who have lvl 2 cap spells that have been adjusted to have level 4 cap" (Soul Steal L1-L2 the owner's values for everyone, an exception to SPL0; Acid Breath Poison for its monsters); SPL33 "I'll add them later, focus on what's complete for the moment and keep a note of what's not complete or appears imbalanced for me to review." (`Work/reports/spell_pack_review_notes.md`); PSN1 1 A, 2 A (the Poison icon from the status skull in the element frame; a Psn Bestiary column); FX1 "1A for now, I need to see how they look and can tweak them after a playthrough. 2 - can I see a mockup of both?" (Berserk as built and with the stage colours changed). Skill Tree: SKL15 1 A (train towards the curve's value, promote at 10 then 20; "All" still open); SKL36 A (four highest resistances, picked / changed / removed on the Skill Tree screen between battles, free); SKL40 B (new characters get a tree when their rows come). Shared cells: SH1 A (a second confirm opens the unit below), SH2 A (a mound / hole mark), SH3 A (any attack from 2+ cells reaches Overhead), SH4 "A), but also no ally can target them either so they cannot be healed while underground." Status casters: XS8 1 A, 2 A, and "we need to add a Difficulty Tweak for enemies reading post-friendship values over natural values" (XS9, being checked). Blacksmith: BS18 A (the "E" goes on the slot pickers too). Bookcase: BK2 A (Yasha in Imperial Army); BK6 A (Jane before Dark Priest); BK10 1 B (Scenario 2 uses the owner's 11 tabs now, each S2 record where the same person is in S3, the rest in Others), 2 A (faces as built). HQ selling: HQS1 A (the two lines and "Items sold: (n) gold." as drafted). Chat: "I updated the sheet, continue working overnight on whatever is established and add questions as they come, I'll address in the morning."
- **7 Dec 2026, chat.**
  - "Difficulty tweaks are lowest priority, spells and skills are top priority."
  - CRT1 (a disc built for the 4 MB cartridge started without it: it boots, then crashes at the first read of the cartridge, e.g. a special's name; skn1): "CRT1 B as recommended". At start-up, when the cartridge set-up fails and any cartridge-only item is on, the game goes back to the Saturn's system menu before the title, as a disc with its file list on the cartridge (BANK_DIR_ON_CART) already does. One check in 1ST; nothing changes with the cartridge in.
- **7 Dec 2026, round 96** (sheet and chat, verbatim in `answers_96.md`). Spell slots: SS14 the owner's clarification (entries 1-4 = weapon rank 0-3; for an accessory rank 0 is level 1 unpromoted and level 10 unpromoted is the first breakpoint) matches the built table (entry 2 at 10 unpromoted, 3 at 10 after the first promotion, 4 at 20 after it). Spell pack: SPL31 A (no merges now); SPL34 "I'll give them shorter names in the spell update"; SPL35 "I'll add 2 levels to it." (Doom 4 levels); SPL36 A (Teleport's reach in the row, per level); LMA3 A (an area's damage is a fixed number); LMA1 "it needs to look seamless ... rather than the floor tiles themselves being recoloured to the target colour" (a second mock first; the lasting areas wait for the look); LMA2 reworded with context. Spell looks: FX1 "a schema and glossary for spell animations, particles, effects, etc (and for specials too so we can mix between), for all the graphical aspects that can be combined and recoloured, and the available colours (32?), so we have brief but descriptive label presets in a spreadsheet" (being made; Berserk's backdrop waits for it). Skill Tree: SKL15 A ("All" trains HP, MP, attack, defence, agility); SKL3 A (the friend's resistance 2/4/6/8 by column C's step level); SKL3b Gracia's column D is Channel (the owner's sheet). Shared cells: SH5 A (own burrowed units listed, burrowed enemies skipped). HQ selling: HQS2 A (as built). Blacksmith: BS19 A (the blacksmith's own pickers drop the "E" too). Status casters: XS9 "Would B work, but only observing the highest and lowest res, and none other?" (yes; kept as the recommended option). Chat: "In the Skill window, the 'Name', 'Level', and 'Points' should be on line 1, removed and replaced with Class on line 2, and line 3 of a window underneath the portrait." (read as: the head line shows only the class; a 3-line window under the portrait shows name, level, points; to confirm), and the owner is revising the Skill Tree sheet.
- **7 Dec 2026, round 96, a late find** (answered on the sheet in round 96 but missed when that round was processed; found by the 8 Dec follow-up audit, row U3, in the sheet saved 8 Dec 07:47). Lasting areas: LMA8 "A)" (areas in a suspended battle: yes, an area on the map is there when the saved battle loads, with its turns left; the offered reason was that otherwise a suspended battle plays out differently from an unbroken one). Consequence for the build: the save needs a block for the areas (kind, centre, turns left), shared with the Skill Tree's timed effects (the sheet's own note); nothing built yet, the lasting areas wait for LMA1's look (round 96) and for the "turns" answer.
- **16 Dec 2026, chat** (18:2x, R7's acceptance). *Retail debug mode:* "are we able to only show the debug numbers during the 'Now Loading' screen at the start, as confirmation debug mode is enabled? They're not useful elsewhere" and "if you can figure out how it's disabled, can you just implement as a hotfix and let me test instead of taking hours?" (replaces DBG1 A's "from the start": the numbers show on "Now Loading" at power-on and after a reset, hidden from X001's start-up on, its original call, about a second before that screen ends; the pause's L and R unchanged; helper hf1, branch debug-numbers-loading, a hotfix for R7. The other way, numbers to the screen's last frame through a call in X002, fits the real build but makes the builder's code-room estimate pause a Definitive build with Retail debug mode; it is the lead's to offer).
- **16 Dec 2026, round 113** (sheet saved 00:53, verbatim in `answers_113.md`). *Retail debug mode:* DBG1 "A)" (the load and timing numbers on screen from the start, as after the Gabriel's-room code; helper dbg9 on debug-numbers-r7 for R7). *Snow ground:* SNW9 "A) - yes, but maybe not on the grass as the patches are uniform and look wrong." (Scenario 3's snow colour as in the revised sample; grass textures get no snow; after R7). *Synchronology chapters* (the owner's 15 Dec order, `Work/runs/sync_flow_2026-12-15_rev4.tsv`; after R7): SYC1 "A)" (all four cards in Scenario 1's style; Chapters 1-2 its own cards; new cards in the same parchment and lettering for Chapter 3 "Uninvited Guests" and Chapter 4 "The Plans of Traitors", a sample for approval first); SYC2 "B)" (the games' own chapter ends inside a new chapter are left out entirely at their places; heal and save only at the new chapter ends; their flags still set); SYC3 "A) - but can we have the text from all chapter ends prior to our inserted chapter end, and just run them back to back?" (at a new chapter end: the summaries of the left-out game chapter ends inside that chapter, back to back in story order, then the card with "End" and the jingle, then both forces healed and one save from the force that plays next); SYC4 "A)" (the 13 Dec order unchanged after Battle 14; Chapter 4 ends at the waterfall, the new end replacing both games' ends there: heal both, one save as Medion); SYC5 "A), for pacing reasons." (Quonos at Dawn stays at 10am).
- **15 Dec 2026, round 110** (sheet saved 21:01, verbatim in `answers_110.md`). *Snow ground:* SNW5 "A)" (25 December is snow weather all day on every outdoor map); SNW6 "A), though if you can have some textures be patchier with snow not entirely covering it, like Scn3 Remotest, that would be ideal. Coverage shouldn't be uniform, paths should be partially cleared per remotest."; SNW7 "A)" (the ground plane takes snow); SNW8 "B) - the snow can be a little more like the S3 snow and less intense/saturated, though this is fine - although the awnings in the flagard photo have some random pixels." (a revised sample for approval); SDM1 "A)" (a "System date" item in Mods; the first effect is the 25 December snow; other dates later). *Retail debug mode* (chat): "ideally can selecting it simply enable it instead of locking behind a code?" (built on debug-on-r7: on from power-on when the Tweak is ticked).
- **15 Dec 2026, rounds 107-109** (sheet and chat, verbatim in `answers_107.md`, `answers_108.md`, `answers_109.md`). *HQ selling:* HQI1 "A)": the sale total is paid only when you leave the HQ for another place; the HQ's inner door shows nothing (built on hq-sell-r7). *Spells:* SPL43b (icons for Endure!, Meditation, Doom's countdown) stays open: "I'll think further on this.", then "I'll let you know later once I've seen all the options". *Question file:* "A, one file for all questions between all agents, different sheets" (tabs Questions, PC, Modelling, Holy Ark, Shining Wisdom; the lock dir between agents). *Snow ground* (the owner's chat question "Are you able to use the existing snow tiles to create snow tiles for all outdoor terrain tiles?"): SNW4 the sample look "Looks great, good as shown." (WorkingFiles/decomp/snow1); SNW1 "A), and if the system date is set to December 25th (We need to add a mod covering system date mods (as this was a classic quirk of the Saturn)" (snow ground in Changing Weather's snow weather and on 25 December; follow-ups SNW5, SDM1); SNW2 "B)" (battle maps, towns and the field, with their models' textures; not the world map); SNW3 "B)" (in snow weather every snowed-over cell counts for Snow Freeze, replacing the 13 Nov rule).
- **14 Dec 2026, round 103** (chat and sheet, recorded 16:14, verbatim in `answers_103.md`). *Config page:* CG4 "Those pictures are approved, thanks" (A: the Config page pictures in Work\runs\config_groups approved as shown, Characters and Mods before Preset); CG2 "A), I'll revise this later once we have more added" (A: the Config categories keep the names Characters and Mods; the owner revises them later); CG3 "A)" (Double-press to select gets a Config row in Controls > Buttons, beside B enters doors, and so leaves the Mods tree; Tweaks > Ease of Use keeps only the RAM cartridge item).
- **15 Dec 2026, chat** (P17, the switch emblem's fade). The owner, on the second review page (Work/runs/emblem_fade/emblem_fade_gong_r2.html):
  "A2 for emblems, that's perfect." Earlier: "Can we time the emblem to fade in at the same rate as the gong buildup? And then
  fade in at the rate it currently does? We're not straining to save time on the transitions" and, on round 1, "Julian's looks
  great on A, even to the hit, while Republic and Imperial appear in full too early ... They need to have a slower bloom."
  Built (7f740f80): the fade-in lasts the dong's build-up, 114 V-blanks (1.9 s), along a script per picture (emblem.c
  fade_in_rows: Julian's orbs even, the Republic coin and the Imperial shield following the orbs' visible share), fully lit
  on the dong's impact; lit until 3.3 s; 0.5 s out. A button ends it from the fade-in's end (EM4 A), now 1.9 s. Checked on
  r6c_sat (D:/SF3PC/scratch/r6/emb3/results.md): the Republic coin's offset equals the script on every V-blank, fully lit
  from +113, the dong's peak at +113/+114.
- **14 Dec 2026, round 105** (sheet saved 23:44, verbatim in `answers_105.md`). *R5 playtest:* P27 "A), though would it
  not be better to just crop it instead?" (a fix in the game's code for the Saturn and the PC: after S3's title picture
  LOGO.SPR loads, its column 0 takes column 1's colours; the crop question answered in chat: a crop is PC-only and narrows
  the picture). P18 "A)" (a fix switch, on in Definitive: a window sound already waiting in the queue is not queued
  again). P23 "B) it's fine" (followers keep the original's missing wall test). P22a "A)" (the Expanded Bookcase gets a
  Config row in HQ/Reserves > Headquarters after Universal Bookcase). P28a "A)" (Gabriel's room leaves the System colour
  only for a save loaded with Load, for the carried save's lines after Begin, and for Continue's line on a completed save,
  the menu after it System again). P21a (a question back, "What does the chicken have to do with the docks?") and P21b
  ("A), but also you say "always, as Scenario 2" - it should only be in Scn2 if the event in Rhineside is completed where
  the chicken is given feed and follows Medion to HQ.") stay open until the Chicken's flags are checked. *Weapon types up
  to 8:* WT1 "A). This would be a RAM cart/PC only if necessary function, only used when adding the skill tree mod (which
  is going to impact quite a lot, so will definitely need 4MB if not PC only)."; WT2 "This is going to depend on the
  skills they choose in the skill tree, the weapons that fill those slots will be determined by that."; WT3, WT4 "Based
  on skill trees, will be sent when complete. Still in development"; WT5 "The models are being built. Characters will
  only gain access to weapons for which they have a model built and tested."; WT6 A (a model per promotion tier); WT7 A
  (an automatic Extension); WT8 "A), we want to leave non-cart for other smaller additions, and have the skill tree
  related items specific to Cart."; WT9 A; WT10 "How would this happen? It shouldn't happen, 8 would be the maximum a
  character could unlock with skill tree." (read as A: the builder refuses more than 8); WT11 A; WT12 "We're just doing
  tests at the moment so this doesn't really matter, I still need to develop the skill tree mod before extended weapon
  types would be implemented." So the weapon-types engine work waits for the owner's skill tree mod; nothing is built now.
- **14 Dec 2026, round 104** (sheet, verbatim in `answers_104.md`). CG1 "C)": Faster loads with the RAM cartridge stay a
  choice on the Config page, unticked, until a test on a real Saturn with a 4 MB cartridge is possible (round 102's "A)"
  ticked it only after such a test).
- **14 Dec 2026, round 102** (sheet saved 15:37, verbatim in `answers_102.md`). *Scripts:* DC2r A (scene scripts in the Scene Editor's script form, tables as CSV; both in the one-program mock-up after R5). *Switch emblem:* EM14 A (the dong fades out over about 0.3 s when the next scene's music starts while it rings; Saturn only; the Saturn emblem check runs again). *Names shown once:* IO4 A (starts ticked in the Definitive, Enhanced and every single-scenario disc, Base's included; also in the Base edition's own defaults, which its single discs must match). *Extended shop lists:* SH1 "B) would be fine, but if there's no issue with A then we might as well go for that extra capacity just in case." (A: 63 items, 9 rows, as built); SH2 A ("the workbook isn't in use, I'm going to wait for this until we have it in an editor. Any new items will be 'linked' to existing items so they appear/leave the shop at the same time, and deals will be one of the last things to be balanced once all items are added"); SH3 A (the buy screen stays as it is); SH4 A (it switches itself on whenever a workbook is given, the Extensions rule); SH5 parked with the workbook ("Not sure this still needs an answer considering what's said above"); SH6 B ("as the workbook isn't in use": Temper goes by the original lists); SH7 left blank on purpose ("Left as I think this may be redundant"). *Death Fade:* DF6 A (starts off in Base Edition). *Gabriel's room dots:* DR1 "Looks good, A) as default bugfix" (available, ticked wherever the other bug fixes are). *R5:* R5-1 A (R5 may be built with the not-built items listed in its TESTING.txt) and a request: "can you give me an image showing all the tints that could be used to represent passage of time, using a standard plains battle to demo?" *Names in saves:* JN1 C ("Don't change anything for how this works unless it's going to cause instability, names should persist across versions": a stored name is shown as stored). *Publishing:* PV1 A (the first name replaced with "the owner" in the files and the commit messages, in the published history too; the publish script checks for it); CI1 A (no automatic checks on GitHub for now). *Paths:* RV1 A (after R5 the drive paths go behind one setting; the editor server stays as it is). *RAM cartridge loads:* CG1 A (ticked in System after one test on a real Saturn with a 4 MB cartridge; not moved yet; follow-up: how the owner can run a test image).
- **14 Dec 2026, round 101** (sheet saved 14:55 and chat, verbatim in `answers_101.md`). *Config groups:* CM1 "We can keep that [the Mods page] for System/Bugfixes/Unification/Sync mods, but everything else should be in the config" with the owner's Config Group table: Rogan joins Medion's force in Characters > Scenario 2 ("Set at install (made from the discs)"); Blacksmith in Mods > Shopkeepers; Enemy Criticals, Hidden HP and Enemy Levelling in Difficulty > Combat; Control Domaric, Domaric's Guards, Donhort, Kahn, Melinda and Rogan in Characters > NPCs, Control Rogan "mutually exclusive with Rogan character mod" (a conflict both ways); Items retain value in Ease of Use > Shopkeepers; Retail debug mode in Difficulty > System (rows in `tools/builder/data/config_rows.json`); the RAM cartridge item stays where it is until CG1; the 16 System items stay on the Mods page; mods still in development join the Config page when built. *Switch emblem:* EM15 "the Emblem should start ticked in Definitive, it's a Sync mod and should go there" (sync-emblem in the Definitive's defaults, in the Sync section). *Lasting areas:* LMA5r A (the Miasma floor uses T909, Scenario 2's SWND mottled ground, with a light purple tint). *Debug hotkeys:* DH1r A (battle 215's cutscene buttons and the hero rename on Continue get no Debug Hotkeys rows). *Sheets:* QS1 "The 'older sheet' is the one I'm using regularly, can you add questions to that instead of elsewhere" (one question sheet, open_questions.xlsx).
- **10 Dec 2026, round 100** (sheet saved 03:10 and chat, verbatim in `answers_100.md`). *Skill tree:* SKL12 A (Climber's drop limit scales like the climb: +50 % of the base 17 per tier, 25 / 34 / 42 / 51); SKL11 still open. *Spell looks:* FX4 A (Blizzard's look uses block 36, Ice Arrow / Ice Breaker); FX2 a follow-up ("The backdrop is a distict element of the animation, isn't it? Presumably it should recolour it, but I'm not certain what this means."); FX5 "I have no preference. Let me know if this is a convention established by the engine or not." (follow the engine's order if it has one; report). *Battle preparation:* BPR6 A (the setting drops "none": default and "skip" remain). *Translation:* TR1 A (with the Patches folder linked, a build also applies the English Artwork items). *Rogan:* RG1 C (the Bastard Sword and a Healing Drop); RG2 B (Scenario 3 adds him from a Scenario 2 save that shows he was saved but has no Rogan: a level-5 Commander with his joining stats and weapon skills, in Medion's force at the start). *Extended characters:* EC1 B (study freeing work RAM for a small step without the cartridge, about 70 characters, before deciding); EC2 "Tybalt, Varlant, Garzel" (the first real characters); EC3 "Don't worry about this, art will be created at the time the character mod is created." (no stand-in looks; the made-up test character of development builds keeps borrowing disc art); EC4 A (every pair with a new character starts at 0, one rate in the character's file). *Chat:* "conduct a code review with PC Native agent" (the shared C and tools since the PC's pin pc-pin-2, 6697646e); "Can you also move any activities away from P: overnight" (10 Dec: no disk-heavy job starts before 08:00 until the builds' inputs live on D:).
- **9 Dec 2026, round 99** (sheet and chat, verbatim in `answers_99.md`). *Skill tree:* SKL10 A ("Flat ground is 2, right? ... these ones won't - they're targeted at units who have a 4+ movement cost for that terrain so half steps won't bring it further down than 2"); SKL11 waits for the owner's CSV; SKL12 the owner's shape (climb limit +50 % of the base per tier, 300 % at the top; slopes: the extra cost above a flat step -20 % per tier, -80 % at the top; the drop limit asked). *Lasting areas:* LMA1 B with the rule "if the caster falls or is delayed then the spell still ends when it would have been their turn"; LMA2 C ("newer clouds take precedence, no stacking. Also to note, Miasma should show purple, not green - Thunderstorm should I guess then be grey"); LMA4 A; LMA5 B (a snow texture per cell) and a poison/swamp floor texture for Miasma asked for ("Even the sea texture shaded purple would be a sufficient placeholder"); LMA6 "A) for regular AI but B) for Insane" (AI smartness levels later: "the default Insane AI should now be considered a mid-level AI"); LMA7 "A) but with the snow by default"; LMA9 B; LMA10 A. *Spell pack:* SPL37 "A) unless mentioned specifically"; SPL38 the row's flag alone ("all the ones submitted so far have been standard formula"); SPL39 A ("these extensions don't add content, they're part of the framework"). *Spell looks:* FX2 open; the owner asked for the interpreted animations on the template sheet and "a tool that will allow me to view just how that combination looks in real time". *Extensions:* XS10 fix ("The scn1 dark rapier is unused but would need to operate correctly and show the right special in all scenarios"); XS11 A; XI6 A and the rule "the default behaviour for all extensions should only be to activate if required based on the content of mods that would require expanded lists". *Unified save:* US8 A. *Blacksmith Gamble:* BS20 A; BS21 B ("every craftable item equally as likely"). *Battle preparation:* BPR1 A; BPR2 B (finals always skip the screen); BPR3 A; BPR4 A plus "if the remaining amount of units not picked for first front exceed the deployment limit of the second front, then confirming the first front should render all the first front characters unselectable and faded, and prompt the player to choose the second front"; BPR5: every deployment slot (36 in S3's penultimate battle) gets a place in the pick list. *Debug hotkeys:* DH1 B (rows for the animation cut and the cutscene skip; "show me everything that's currently on that list"). BTR1 A, PSN1 A. *Rogan (chat):* "use Spiriel's growth curves for Rogan P1/P2 and use Rock's UP curves for UP."
- **9 Dec 2026, round 98** (sheet and chat, verbatim in `answers_98.md`). *Skill tree:* SKL4 "A), abbreviations for space MDef = magic defence, Mag = magic, Cntr = counter, Crit = critical" (the five friendship pairs merged into packaged types, slot 2 for column D; those short forms where space is short). *Spell pack:* SPL2 adds "rockfall distance would be set per spell level, specified in the long description" (the line's length per level from the long description). *Rogan (chat), a character mod:* "There's one character mod I'd like to add now - Rogan. For him to join Medion's force after they leave Saraband in chapter 5 with Domaric provided he's saved by acquiring the ship key in S1." (the two new lines, his nod, the join, his staying facing Medion, and a flag hiding him in the Airo pub, Swampland throne room and Storich imperial office: verbatim in `answers_98.md`); "He should join with the stats he has at that point in Saraband, at level 5 promoted, with the same allocation of weapon experience across his equippable weapons ... as Garosh has across his arrow/quarrel/shell (blade should be highest for Rogan as Arrow is for Garosh). ... Friendship type should be Attack."; "His specials would be the default Mace/Blade/Sword specials for humans."; "1: A), 2: A), 3) A)" (weapon experience Blade 250, Sword 70, Mace 40, the game's values; he stays in the force into Scenario 3; in battles 223-226 a normal member, his guest copy gone).
- **8 Dec 2026, round 97** (sheet, partial: the owner is still answering; verbatim in `answers_97.md`). *The whole disc in C:* DC1 A (our own short assembly for the register-bound entry points: the second CPU's handlers, the compiler's shift and divide helpers, the interrupt stubs; everything else C); DC2 "If we generate the maths tables, and have csv for the non-maths, that should cover everything right?" (read as: the maths tables generated by our own script and checked against the disc; every other table read from the player's disc into CSV at build time, never in the repository; pictures, models, sound and text are not tables and stay files read from the disc); DC3 A (dead code out of builds, documented as dead); DC4 B (IP.BIN decompiled: the header as a data file, the boot program as C; the security code stays the player's disc bytes); DC5 A (developer-only scene files count as C with structural checks); DC6 A (the C effects and the C sound driver by default in base and Definitive once the running checks pass); DC7 a question back ("How far did we get with the whole game link? I thought that was complete"), answered in chat; then "Go with B on the relink" (chat): the whole-game link for every build, replacing the pinned 1ST addresses, after the C effects become the default (DC6). *Spell pack:* SPL2 "A) - we basically want Pierce distances that go up to 9, so we have the choice - rockfall distance would be set per spell level." (a line area shape from the caster, its length per spell level up to 9, Pierce distances up to 9 too); SPL12 B (Snowstorm's square also rolls Frozen Feet, 20 %, on a unit ending its turn inside); SPL40 A (the 22 stand-in icons stay until the Holy Ark project); SPL41 A (the owner shortens the long names; the builder refuses a spell name that does not fit the magic menu panel); LMA8 A (repeat of round 96). *Spell looks:* FX1 "A), is this an overengineered solution or the optimal way of adding spells?" (A; the question answered in chat: a shared palette hook to be tested before more per-block hooks). *Status casters:* XS9 B (the AI weighs only the target's highest and lowest resistance; after the status-caster fix, with the Difficulty tweaks). The GitHub decomp repository is public by the owner's choice ("Keep it public: I did it", chat), renamed sf3-decomp.
- **4 Dec 2026, chat.** After the PC hung at midnight (three sessions' heavy jobs at once; commit 44 GB on 32 GB of RAM paging to P:): "The midnight simultaneous starting seems like an obvious issue to be aware of with automation, please can we account for such things in future, the outcome could have damaged components." Rules now: every session gates heavy starts on memory (RAM >= 4 GB, commit headroom >= 8 GB after the job), idle disks (>= 30 %) and 60 s after any session's heavy start (D:/SharedGate/last_heavy_start); one heavy process at a time per session; inputs and scratch on the SSD; the pagefile moved to D:. New mod: "Can you also bring in the coloured weapon models as a QoL mod?" (phase 1 colours only, per the owner's 1 Dec "colours first, shapes later"; presets: sheet WC1).
- **30 Nov 2026, round 59** (chat). Building direction: "load times>ram>storage>disc space now that fidelity is established", and a review of anything counterproductive to that; the S1 battle 1 music stop was "a prominent example" of a general slowness of music and loading ("it worked otherwise normally ... a notably long wait"). The load-time package goes before PCR40 B and the PC requests ("1) fine"). LD3: the battle preparation screen's code and picture as one file beside the battle files ("We can go with your recommendation"). ST1: "Just go with one, or if it's trivial then do both and provide the option" (per-song levels matched to StHA's). The StHA sound bank: no full-quality bank swap ("load times can't be impacted like that for the sake of new music"). S1O1 reading confirmed (Synchronology only: S1's opening from the Republic district flyover; the S1 campaign keeps the monk start). New, the Synchronology: "the second half of the imperial camp scene (after Franz and Garzel have left and the screen has darkened) up until Crewart leaves the HQ after blushing, slotted in after Synbios's force defeats either 1 of the 2 bosses in S1B3, and then resuming at Fiderit saying \"It must be hard for you, Prince Medion. But do not lose hope.\" once Synbios kills the 2nd boss to finish his fight". (Amended by round 61 SB1: the cut point is after the six lines 0x92D-0x932, before Fiderit's 0x933.)
- **29 Nov 2026, round 58** (verbatim in `answers_58.md`; chat). IN9 "A)" (Begin: Medion; Load: the leader of the save's current part). ST1 "A) if no other fixes can be made" (a level fix; per-song matching asked in chat). ST2 "Don't worry, this part is fine, leave it." LD1 "A), load time savings are far more valuable than disc space." (the scenario zones). LD2: "I don't want any changes to the general behaviour of when songs play ... The long load times of 4.5-5.4 must be addressed, we must prioritise load time above disc, save, and ram space. Timing issues are absolutely fine if it's just advancing RNG and not actually changing anything important". LD3: explain with one recommendation ("I read every lettered option you write as mutually exclusive"). LD4 "A), different outcomes are absolutely fine, the RNG being different is absolutely not an issue ... the important thing is why they're happening" (cache the re-read files). Chat: "Don't repeat Synbios' reply"; the fountain is in the Republic district and the Central district, "a square about 4-5 tiles across in the center of the central district".
- **29 Nov 2026, round 57** (verbatim in `answers_57.md`). The one Gabriel's room: IN9 "Ideally the name of the leader who was just playing, if a scene needs to be made for each leader then so be it." (a follow-up on the sheet: Begin vs Load); IN10 "A), and for S2 use D)" (S2 and S3 ask the questionnaire only when no complete earlier save was imported, a yes/no prompt first; S2 uses S3's wording for the S1 questions); IN12 "Go for a 40 rather than 60, and A)" (the confirm pause 40 game waits; a still-held button chooses after it). Sprite portraits: SP2 "B)" (the conversation window 48 x 48 inside). Music clicks: CK1 "A)" (a driver fix: the free slot released longest ago), CK2 "A)" (Core, with the other driver fixes), CK3 "A)" (program 2's attack left). The Synchronology's Imperial district meeting: SY1 "A)" (S1's tail added to Medion's version: Synbios's reply, Dantares's line, the party leaving toward the battle), SY2 "A)" (S2's camera after the party's beats), SY3 "A)" (tune only if it looks off), SY4 "B)" (the Synchronology fills Synbios's lines in that meeting whatever Leaders Speak is set to). S1O1: "Referring to Sychronology only - when Medion leaves the pier, the S1 opening that plays afterwards should skip the flyover overworld bit and start at the flyover of Saraband's Republic district showing the actor movements." RD1: "A) if that's worth the effort and we have some leads as to where to gain space, otherwise B)". MA1: "This is a core bugfix, just not a bugfix for the originals" (Core, listed as a fix of the port).
- **29 Nov 2026, round 56** (chat). Order of work after the current merges (one-room-fit, battle-prep-6, sync-opening-7, s1-opening-1, load times): PCR40 B with SF3PC request 43 (`build.py definitive --check`), then SF3PC's wide ids (request 19, PLATFORM_PC Extension switches; the owner: "Wide ids in v1 if possible"), then the held items (WF8, IN5's complete-S3-save restart, the pd1 fixes): "That order's fine, carry on, except 4 before 3". Also in chat: the load times "only started after everything was relinked, so it may be worth reviewing the relinking logic for any flaws or optimizations"; the StHA music "all sound quite muted" (a measurement first).
- **28 Nov 2026, round 55** (chat; verbatim in `answers_55.md`). Sprite Portraits (SP1): "I mean the enemy sprite portraits in conversation specifically - the sprite's default size, C looks good. The window for them during conversation (and only in this context) needs to be smaller." (the message window's sprite portrait at 1x; X017's pages keep 1.5x; the window's size: mockup, SP2). The Synchronology's Imperial district meeting (replaces round 36's "c would be ideal, but A is fine"): "Would it not be better to basically paste the actions/text of the Synbios S1 script into Medion's so that transition isn't necessary?" (built as the 25 Nov study's option (d): Synbios's side leaves before the meeting, Medion's version plays it whole; Leaders Speak gives Synbios his lines). Bug reports: the fountain in central Saraband does not flow in the Synchronology; longer loads, notably after winning S1 B1, where the music stops.
- **28 Nov 2026, round 54** (chat, after the 2026-11-28c test build; verbatim in `answers_54.md`). Battle preparation (adds to BP6): "the battle screen should only load when there are more members in the force than there are deployment slots, usually meaning that all 12 slots of the force are filled and there's at least 1 viable unit in reserve." The one Gabriel's room: "it should only ask for Synbios/Medion/Julian names" (no Gracia name entry). Bug reports in the same message: clicking in the music (0x26, 0x31) and placeholder icons in the battle preparation screen's empty cells. S1's opening (a later message): "we need to remove the S1 intro with the camera moving towards Saraband, and start it with the scene in Saraband itself of the masked monk approaching the flower girl, before Masqurin and Grace attempt to see inside the conference."
- **28 Nov 2026, round 53** (chat; verbatim in `answers_53.md`). The one Gabriel's room after its build (16c2678b): the Synchronology offers no earlier-game import: "1) Agreed" (IN11 A). The S2 import's carried S1 heroes kept through the bank portal's new game (`bank_new_game`, `CAMPSEL_IMPORT`): "... just continue with 'as built' for now as it's a late-stage issue".
- **28 Nov 2026, round 52** (verbatim in `answers_52.md`). Revised Soundtrack: RS1 "A) - StHA will be a separate mod that I'll assign later. Before that, we need to get the music sounding right with the soundbank able to be activated as part of the Framework for StHA music." (no requirement on StHA Music). The one Gabriel's room (supersedes 23 Nov's own room per scenario): IN1 "A)" (S1's five wake-up lines 0x833-0x837 before the menu) and "Can you also add a pause (the same length as the text skip pause) to the selection activation in the campaign window (not affected by text pause skip mod), so a player holding down A/C doesn't automatically go to the default option when the window loads?"; IN2 "A) each scenario opening would play out as it would has the player selected 'Begin' in that scenario. PD isn't a campaign, we just need the content for Extras and Challenge Battles."; IN3 "A) - can it display the {hero} instead of {medion}? The three name entries run, yes." (S2's lines for the Synchronology, the hero's name code in place of Medion's); IN4 "b), use the Synbios' S1 lines for all." (Load closes with S1's pair for every save); IN5 "1), 'Begin' should check for a COMPLETE save from S1/2/3 and ask if the player wants to continue. A complete S3 save load would take the player back to S1 with all of their units at their endgame stats."; IN6 "S2/3 need a questionnaire (unsure if one is written for S2), the PD questionnaire is unnecessary as the player can use their current save rosters on the PD battles, which precludes any need for setting sync flags."; IN7 "Back to the Menu B)"; IN8 "A) as part of the Unification" (S3's room for every campaign).
- **28 Nov 2026, round 51** (verbatim in `answers_51.md`). Battle preparation, step 4's questions: BPS20 "A)" (the empty cell after storage takes any item), BPS21 "A)" (a full bag opens an exchange), BPS22 "A)" (the member window follows the cursor while passing), BPS23 "A)" (no page marks on the bar); BPS24 "Looks ok, needs to be on the bottom right corner of the icon." (the game's small digits, placed at each icon's bottom-right corner); BPS25 "It looks too tight, we might as well just remove the Magic/Equip/Item headers and realign the magic/item icons to fit the space" (the MAGIC / EQUIP / ITEM headers go; the icon columns are laid out again in the freed space).
- **28 Nov 2026, round 50** (verbatim in `answers_50.md`). Battle preparation: BPS17 "I guess in this case, trying to select David (as with trying to select Fynnding in S1) at this point would give the error sound and after the team for the main battle is chosen, the reserves would fill up to their battle's deployment slot max." (S2 68 / S1 25: the member the story sends elsewhere can't be chosen, the error sound; the battle's own fill then tops the force up to its deployment maximum after the screen) and "the text/items in the stat window are still shifted down some pixels, they need to be moved back up a few pixels. [...] The Magic/Equip/Item texts also seem left aligned, they should be centered."; BPS18 "A)" (the story's formation in S2 63); BPS19 "B)" (Right past a row's end to the next row's first member, Left to the previous row's last, scrolling). Synchronology: WF7 "I think 'As Built' for now, but this will likely be revised after playtesting."; WF8 "if either Medion or Synbios fall, the other's battle should play out until the final blow to the boss and subsequent fade, and then pick up with the resurrected hero in the most recent church, who can then go and complete their battle as normal [...] So if either leader dies, but the other completes their battle, the completed battle is flagged and the incomplete battle starts from the beginning in its original form, with no cuts. Is that viable?" (replaces sync6's retry: a leader's fall ends the waterfall's cuts; to be assessed and built). Battle map music: MU2 follow-up "I thought I added these already. I have the backup csv either way, so just go with A for now and build, will adjust later." (the 10 second areas keep their own songs). Builder: PCR40 "The original US S1 is going to be extremely common for users, so it's essential we have compatibility for it. [...] Dropping shared strings that S1 never uses seems optimal [...] if it can be done reliably and the scan is exhaustively thorough, would that resolve matters?" (B: drop the shared strings S1 never uses, by an exhaustive reference scan, proven by measurement; O171).
- **28 Nov 2026, round 49** (verbatim in `answers_49.md`). Battle preparation BPS16 follow-up: "A), and if there's only
  1 of an item in HQ then don't show a number." (step 4's storage bar under the member window, as in the 2 x 8 mockup;
  a count of 1 shows no number). Battle map music: MU1 "A)" (Dormant Cave keeps 0x3F, as round 43); MU2 "B) - I thought
  this was what I was filling out the revisions for, the music for areas that weren't covered initially?" (the 11 second
  areas play their battle's revised song: data/music/battle_music.csv; 10 more second areas in battles whose song the
  user kept are asked as a follow-up).
- **27 Nov 2026, round 48** (verbatim in `answers_48.md`). Battle preparation screen, step 3: BPS9 "If a selected-item
  icon border can't be drawn (is there any room for it if the two page arrows disappear during this function?) then a
  blinking item icon (same 22 frame beat) for the selected item would be acceptable. It would drop into the selected
  characters inventory, the 'giver' character would remain selected until the user presses B." (two presses: pick an
  item, marked by a border if a cursor is free, else blinking on the 22-frame beat; it drops into the chosen
  character's bag; the giver stays selected until B). BPS10 "I'm not sure I understand the question - when an equipped
  item is selected, it can be swapped with any item in an item/HQ slot provided that item can be equipped by the
  selected character. Are you suggesting that a worn item wouldn't be able to get put in a personal bag with empty slots
  for some reason? Why is this being treated abnormally?" (read as: a worn item can go to any bag or HQ slot, an empty
  one included; a swap needs the incoming item to be wearable; explained in chat). BPS11 "A) yes" (light green, light
  yellow). BPS12 "A)" (one 22-frame pulse). BPS13 "a)" (the curse sound only). BPS14 "B)" (ITEM from the bank's text).
  BPS15 "This wont look right while keeping room for the HQ inventory bar at the bottom. The top of the window can't
  clip. There's no space that can be gained apart from cutting the 3rd row of characters. And have vertical scrolling of
  characters on this screen, not horizontal." (the grid becomes 2 rows of 8 portraits with vertical scrolling). BPS16
  "Show me a mockup with the 2x8 character portraits revision mentioned in another point and I'll decide" (mockup
  Work/tmp/bprep_mockup/mockup_2x8.png; the follow-up row is on the sheet).
  Synchronology waterfall: WF1 "A for now, the chapter cards will get overhauled as a whole for Synchronology, and the
  chapter advance is uncommon so some delay is fine there." WF2 "B) for now" (the fallback also plays S1's chapter end
  after Medion's scene: one save, as Medion). WF3 "A)". WF4 "B)" (a retry keeps a won battle 10; only battle 15's parts
  again). WF5 "A)". WF6 "B) for now, will see how it looks" (part B's trap: a fade out and in, not a cut to black).
  Battle map music: the user's list `Work/incoming/music_2026-11-27/battle map music revised.csv` ("updated 'revised
  music' track list for the missing/dungeons"): 95 of 119 battles as data/music/battle_music.csv has them; S1 B17 0x20
  and S2 B11 0x25 confirmed; S3 B24 "0x33 inside cave, 0x30 outside" against round 43's M7 (question MU1); the 11 second
  areas it doesn't cover keep the original's songs (question MU2).
- **27 Nov 2026, round 47** (verbatim in `answers_47.md`). Battle preparation screen, step 2: BPS4 "The behaviour I
  listed is the desired behaviour, I've defined what the buttons should do in this scope and I don't understand the
  question." (read as: always the buttons the user listed, Saturn C, B and A (and Start for the prompt), not the game's
  button settings; explained in chat). BPS5 "B) - though the windows look too high up, the force selection window
  border is clipping through the top. Lowering everything by 16-20 pixels or so might be best." (the game's Yes / No
  icons, copied from the player's disc when the image is built; the whole screen 16-20 pixels lower). BPS6 "It should
  show when you could select more members but shouldn't, as an extra line on the 'Are you ready for battle?' text."
  (shown when more could be chosen, as an extra line of the prompt's text). BPS7 "Members with 0HP should be greyed.
  Members who are viable selections but not selected are faded." (two looks: greyed for no HP, faded for choosable but
  not chosen). BPS8 "A) - those battles listed are good catches, they need to be accounted for." (all the story's
  locks as listed: the kept-out ones faded and refused, the forced ones chosen and locked, S2 battle 61 skipped).
  Reserves always accessible (PD): RA6 follow-up 1 "B)" (Advice shows the hero's advice even when the hero is not in
  the team, as the original does). RA6 follow-up 2 "B) play the sad jingle that plays when a monster recruit is
  rejected from the force." (a leader who is not one of the four key characters falls: that jingle).
- **27 Nov 2026, round 46** (verbatim in `answers_46.md`): BPS1 "I mean 16 frames, the option A as it was then" (the
  battle preparation screen's fades stay 16 frames each way). Blacksmith BS8: "1. if it's a crafting table per block,
  I'll define what's given. 2 - yes" (Gamble: one table, a row per scenario, blacksmith and chapter block; the user fills
  what each block gives).
- **27 Nov 2026, round 45** (24 answers verbatim, each with its row's assumption and options, in `answers_45.md`). Short form:
  - Blacksmith mod BS1-BS10 (a mod: built after the foundations): BS1 Gamble "round the back" is fine; "Premium disc has
    no exploration or town. It shouldn't get anything like that". BS2 reforge: "Equipped yes, cursed yes, broken no (must
    be repaired), and equipped+cursed no (must be priest cured)." BS3 Request by the character's equippable weapon types
    across all crafting lists; "Orchalcum only in Scn3 chapter 5 onwards." BS4 only basic shop weapons are tempered, each
    swapped for a new version (about 70-80), "generally all of them will receive +1/+1 to their rank, some gain weak
    specials or improved stats". BS5 the user provides the list ("tempered" note column); tempered weapons in green text
    on the status screen plus a sparkle from the Confuse icon at the icon's top left. BS6 no trait replacement (separate
    weapons). BS7 "75% of the purchase price of the weapon." BS8 Gamble's materials by scenario and chapter (follow-up on
    the sheet: S1/S2 chapter 6), once per visit (decline: re-enter the room), the front uses the Haggle Adjustment
    setting. BS9 "A)" (delivered first as today, then the menu). BS10 the Ease of Use item applies to the original and the
    new menu (Craft opens Request's menu once a material and character are chosen, at the mod's prices).
  - Reserves: RA4 "As built" (3 wide; reserves-3-grid4 not wanted). RA6 "1A, 2B": in the PD only the leader's fall loses;
    the opening line left out when the hero is not in the team. RA7 "b)": the fit keeps only the leader and Gracia.
  - Options: OP1 "A)" (Fastest's 10 frames), OP2 "A)" (every speed), OP3 town jingles with Battle Map Sounds, OP4 "Yes,
    the Y button angle" and "As built", OP5 built rows on by default; Text Pause's help line "Text box remains longer".
  - Synchronology waterfall: scene 103 dropped with its two force changes kept, unseen ("a)"; "The Zero/Eldar patch is
    just going to be a way of swapping them so that Eldar takes Zero's role in the story while Zero stays with Synbios.");
    B15 won before the ambush: "a)" (fall back to phase 1's order); a resumed battle lost: "b)" (the whole waterfall again
    from the first cut).
  - Battle preparation: BPS1 "1" (follow-up on the sheet), BPS2 "b)" (time on the screen moves the rolls: no seed
    restore), BPS3 "B) the picture of Unoma in gabriel's room that's used as the standard reserves screen background"
    (the PD's background).
- **27 Nov 2026, round 44** (verbatim in `answers_44.md`):
  - Royal Guard / White Lord pictures and the PD's name: "1 - yes / 2 - yes" (the pictures show the units meant; the PD
    Standalone also calls 0x69 "White Lord").
  - The switching point, where Medion's post-battle scene starts showing: "In S2 There's a blackout between the nod and force
    leaving, and Cambpells' line "Come to think of it". The cut should come in after that blackout where the scene holding
    Campbell's line starts."
- **27 Nov 2026, round 43** (verbatim with each row's assumption and options in `answers_43.md`):
  - Art, the Standalones and the names: "Yes, they should all be drawing from the same pool of definitive models. Add PD's white
    lord to the all in one - except I thought White Lords (Spiriel troops with red sword and white armour) already were. The
    terminology is a bit messy. Can we stick with Royal Guard = Emperor Domaric's guard unit in S2 that never appears as an
    enemy, and White Lords are Spiriel's force unit that appears as an enemy in S1?" (the art pass's renames to be checked
    against this).
  - Reserves RA5: "a) for the HQ reserves is fine, the HQ reserves might have more than 9 in reserves so scrolling like PD is
    okay. Only the pre-battle transfer screen has the styling and fucntions discussed recently. HQ reserves appears as
    original, just with scrolling with L/R".
  - Battle music: M5 "Yeah, 0x11 replaces 0x2F" (S2 B18's second floor); M6 "Can you send an updated version of the csv I sent
    you with the music on, showing the choices confirmed so far, with the thief ruins also + any additional I've missed from
    the 28 battles with no area? Just show all the battles that were previously submitted + those 28."; M7 "I mistook the map
    for something else. 0x3F should stay for this map, but this means I might have miscounted the other maps. I should be
    able to resolve this with the csv requested."; M8 "S3 battle 28 keeps same songs (but still add the distinct battles to
    the csv as rows), others I need to consider, just mark them with an additional column containing ! For any that are in
    contention"; M9 "Play 0x09 after he arrives, and also add this (and any other examples where this happens in battle) to
    the sheet".
  - Weapons (the modelling session's row), David's cestus: "is it not optimal to locate the part of Kahn's fist that
    comrpises the Cestus model, and then remove the right hand of the target and replace with the cestus aligned at the
    wrist?" (passed to the modelling session).
- **27 Nov 2026, round 42** (34 answers verbatim, each with its row's assumption and options, in `answers_42.md`). Short form:
  - Revised Soundtrack: M1 the "battle" row = the battle map's own background track (combat-scene music is per character,
    not part of it); M2 "A)"; M3 the user sends a before/after allocation CSV for a moddable template (on the sheet as
    waiting).
  - Sort HQ by Level: "Sort by effective level, off by default in Definitive." Turn strip animations: "On by default as a
    component of the turn strip itself." Enhanced's widescreen: "B for now as default". 352's timing: "a)" (accepted: a
    battle at 352 can take another course; same rules and odds).
  - Reserves always accessible: RA1 "a)" (trim only); RA2 "Keep the PD picker rule, unless that rule is to always have at
    least one hero - there should really be no rule for the PD, any team should be viable and the highest ID member would be
    the leader for those battles."; RA3 "a)" (each force fitted by level); RA4 "Try A for now, but can you keep this open and
    show me the mockups for comparison." (4 wide at the 34-pixel spacing); RA5 "Would it not be optimal to do it the way the
    PD does?" (follow-up on the sheet).
  - Battle preparation screen (BP1-BP22): BP1 a; BP2 b, "the portraits should be faded, not greyed, they still need their
    colour"; BP3 A (opens with the party you'd enter with); BP4/BP5 Start brings "Are you ready for battle?" Yes/No, with
    "You still have room in your force." appended when under the limit, and an over-selection also brings the prompt (no
    error sound); BP6 before every battle except the S1 and S2 final battles and S3's tri-force (Julian's penultimate and
    final), holding Start skips; BP7 the ruins/trials dungeons only at their start, and a setting: skip the two-part battles /
    skip none / default skip only the final ones; BP8 second fronts in main/secondary (or 1/2/3) order; BP9 forces in sequence;
    BP10 the S1 B22 Synchronology transition moves to Synbios leaving Lookover Tower for Lookover Wall, and the S1 B23 one
    starts at Synbios entering the Great Wall with Masqurin's line (switch-table changes); BP11 the new design for the PD too,
    asked before each battle (Start skips); BP12 one view per scenario for now (S1 walled valley, S2 coastal mountains, S3
    snowy peaks), the backdrop choice per battle to be customisable later (PD images may join); BP13 FMV clips later (on the
    sheet as waiting); BP14 the third mockup (stretched edges), the HQ storage numbers about 66 % size; BP15 the middle box up a
    few pixels to align with the accessory icon's bottom; BP16 L/R turn storage pages only when a character's inventory is
    open (A), else L/R work as usual; a 4th row sits right of row 1 (Right scrolls to page 2); BP17 only the equipment stat
    change shown, flickering about twice a second on the common beat, white original, light green improved, light yellow
    lowered; BP18 A; BP19 B (pass items between members); BP20 A; BP21 A (HQ Reserves layout kept for now); BP22 the pick
    order decides the starting cells: "Yes, this would be an interesting thing to implement."
  - Art: the S1/S2 Standalones' art pass and PD's White Lord asked (on the sheet).
- **26 Nov 2026, in chat: a new QoL idea, force selection before every battle** (the user's screenshots in
  Work/reference/battle_prep_2026-11-26/: two Lookover tower viewing-platform views and the HQ party screen). Verbatim:
  "I've had a QoL idea that might circumvent the transfer minutiae or at least provide an alternative if the current
  solution is viable. Could we add a force-selection within the blackout of a battle loading? The 4 images from lookover
  tower viewing platform (example screenshot attached) would be good backgrounds for this (they could be warped similarly to
  the Gabriel room background to extend to the sides more, if that's simple for you to do). The user would have a single
  window, ideally 8 portraits across but 7 is acceptable as the window could be tightened slightly and the max MP/HP values
  (the slash and numbers after it) could be dropped. Ideally, the user presses C on a portrait to select that character for
  deployment, B or C again to cancel them, receiving a negative sound effect if they try to add members beyond the limit.
  Portraits are greyed by default and coloured when selected for deployment. The extra space created by removed max HP/MP
  values should give enough room for all the other stats/magic/items to slide to the left, allowing room for the 4
  inventory icons to be displayed to the right of the equipment (header : ITEM). From there, the user can press A to open a
  new cursor box over their items, a smaller version of the character select one, and be able to swap their equipment with
  valid items in their inventory (eg Dantares swap a lance for a spear in his inventory, but not a healing herb). If we can
  add this as well the windows move up a few pixels, making room for a bar underneath - which displays the headquarters
  storage for the force and allows the user to swap items into their inventory (viable equipment can be put straight into
  equipment slots). Same principle as transferring characters in HQ - select item 1 (with A or C), select item 2, the items
  swap. Press down from the character inventory to go to HQ inventory. HQ inventory cannot be swapped, selecting something
  in HQ inventory will auto-put the cursor on the first item slot of the items (right of the weapon slot), while selecting
  an item/equipment in the inventory allows the user navigate to the HQ storage bar. The storage bar should be page scrolled
  with L and R, or by the user pressing left or right at the far left or far right end of the bar. This should happen before
  every battle." (Study and mockup first; Reserves always accessible continues as built.)
- **26 Nov 2026, round 41** (verbatim with each row's assumption and options in `answers_41.md`):
  - Reserves always accessible (questions in Work/runs/agents/2026-11-26_reserves_study.md): R1 "A)"; R2 "We just need a way
    of keeping the active force size to the deployment limit of the next battle. If this can be determined, that would be
    ideal, going with option A." (the next battle the story's flags lead to, 12 when none is known); R3 "The leader shouldn't
    be moved to reserves automatically. If the force is over the limit, characters are kept in party based on highest
    level."; R4 "Fill automatically as the HQ does now, A"; R5 "A, leaders and Gracia"; R6 "Keep the ID order for now, but add
    a new QoL, 'Sort HQ by Level' which applies the highest>lowest level order or the lowest to highest. If this choice can be
    added as an ingame switch when the mod is enabled, that's ideal"; R7 "A)"; R8 "A)"; R9 "A)"; R10 "B)" (S1, S2 and S3 share
    the new rule and screen, and the PD's picker also takes the new reserve/limit logic); R11 "B) would be ideal, is it viable
    to extend the reserve width from 3 to 4 portraits by extending the main windows and recentering, and portraits to the left
    and right taking a couple of pixels space more either side? Any potential there? This also reminded me, in the turn
    counter strip, the 'selection' square around a sprite on the strip when you have them selected should be animated the
    same as the transfer select icon. The four-corners on the active party member in the strip should be flashing at the same
    rate as those surrounding their sprite tile on the map."; R12 "Maybe it should be a Framework mod that's only switched on
    if any character mods have been added, linked to the Character extension? A player wouldn't otherwise have more
    characters than they can deploy."; R13 "A)".
    So: two new QoL items, "Sort HQ by Level" (an in-game choice, highest-first or lowest-first) and the turn strip's
    selection animations; the 4-wide reserve grid to be studied; the item moves to Framework, on with any character mod.
  - Revised Soundtrack M4 follow-up (StHA music packaging): "Actually, let's leave this for now. It's not worth doing until
    the music from StHA can be accurately replicated in SF3."
  - Art, the dialogue faces: "1 - S3's face / 2 - no, they look good" (the four applied pairs stay S3's).
- **26 Nov 2026, in chat: a new core (unification) item, Reserves always accessible.** "I just remembered, a core mod we
  need (unification) is 'Reserves always accessible', with the active force limit being the same as the deployment limit
  of the upcoming battle, and the reserve force being all other recruits. This is needed to allow players with character
  mods to be able to pick their force freely from recruits, plus it's also a QoL thing." (Beside the existing Reserves
  Available in Town / in Shops items; a study and questions follow.)
- **26 Nov 2026, round 40: the QoL items and options rows not yet built** (verbatim, with each row's assumption and the
  chosen options, in `answers_40.md`; the questions in Work/runs/agents/2026-11-26_qol_questions_round40.md):
  - Bestiary Trackers: BT1 "b - other way around." (Damage Dealt = by your units); BT2 "as assumed, yes, but overkill also
    counts. Only attacks by force members who are part of the roster count."; BT3 "A)"; BT4 "a)"; BT5 "A) separate per
    scenario".
  - Difficulty Always Available: D1 "B)". Enemy Status: ES1 "When a target's status window has been opened, eg in free
    cursor mode an enemy is selected and the player presses C to show their movement range, or A to bring up their status
    display, then A again to open up the advanced status display which has their item/special and magic sections as per the
    character unit advanced status screens."; ES2 "only bestiary shows the drop, the in-battle tab doesn't need to, so A)".
  - Reserves in shops: "All scenarios should have 'reserves in shops' behaviour with the switch on".
  - Revised Soundtrack M4: "A reserve track from SF3 is used. Though I think we can make a concession here and package the
    music instead of requiring the disc, since it's only icons and sounds taken from the StHA disc." (packaging conflicts
    with the no-disc-content rule: follow-up on the sheet). M1-M3 open.
  - Instant text I1: "Can we add the 'Text Pause' as a config setting that is Off/Story/On, with 'On' being default and
    'Story' being cutscenes only." (a new options row). Mute Mu1: "Doesn't include film sound or sound test." Sounds: S1
    "A)", S2 "B)".
  - Smart Target T1: "I suggested S1 default but we don't have the engine decomped so don't know what the default is, but I
    know it has to do with the 'cardinal direction' that pressing Y aligns to, and some maps you press left and selection
    goes left, others you press left and it goes right. I never figured it out. If that can be approximated or rendered
    considered as the default, (ie, when Y has been pressed, Left means Left) that would be ideal"; T2 "a)".
  - Tints: K1 "As assumed except B, 0 is no sky tint at all, a battle tint would still be used (if I'm understanding this
    correctly)"; K2 "Just values, a)". Auto Zoom Z1 "a)".
  - Battle Skip: B1 "b)"; B2 "b), but A) is acceptable in interim"; B3 "No sounds from the combat scene play, not level up
    jingle either".
  - Difficulty Config: C1 "a), only custom"; C2 "A)"; C3 "A) is correct".
  - Debug hotkeys: H1 "a) correct, there needs to be a forgiving window"; H2 "a). And to clarify there's no master code
    activation required, debug is either modded in or its not, and if modded in its override to turn on/off is found in the
    config."
- **26 Nov 2026, in chat: widescreen C.** "Option C looks wrong without the font, we'll keep to what we have now." So: no
  further work on C (phase 2 and a narrow font not pursued); C stays as built (phase 1, the widescreen item's "windows"
  setting, off by default).
- **26 Nov 2026, in chat: widescreen 352 (after the 352 study, Work/reports/widescreen_352_2026-11-26/).** "1: Can we do both
  A and B as options? 2. Recentered looks good 3. Sit beside, not replace" So: a 352-pixel mode with both variants as
  options, (a) the 3D at the original scale (more scene, 1.21x wide on 16:9) and (b) the 3D at x 0.825 (in proportion on
  16:9); the 2D re-centred in the 352 frame; 352 sits beside B and C in the builder (none replaced).
- **26 Nov 2026, in chat: Menu Sounds (answers round 39's follow-up).** "Menu Sounds should stay On/Off, the description will
  be fine as a placeholder." So: Menu Sounds On/Off, help line "Adjust menu volume" as a placeholder.
- **26 Nov 2026, in chat: Sky Tint (answers round 39's follow-up).** "Ah, yeah I guess on the tints that's a separate
  thing - time tints, so normal/night/dusk/dawk, as there's a dusk tint on S2B7 outside Anafect and night scenes, but I
  don't know how this is actually done. I don't want to waste resources on it at the moment, battle tint is fine." So:
  Sky Tint stays the combat scene's battle tint (0 = each battle's own, 1-10 = one of the PD's ten), Tint Strength scales
  it; page 3's Battle Tints row is unchanged; time-of-day tints are an idea for later (BUILDER_GUIDE Ideas), not now.
- **26 Nov 2026, round 39** (verbatim in `answers_39.md`):
  - Options pages: "Options 1/2/3/4 etc are fine. Keep the placeholders for help lines. Menu sounds, "Adjust menu volume""
    (page titles Options 1, Options 2, ...; follow-up on the sheet: Menu Sounds On/Off or a volume). Tint Strength "shown as
    0-15". Sky Tint: "'sky tint' was just my wording for the general tint that would be applied. I assumed it would be
    consistent between town/battle/combat scene while set?" (follow-up on the sheet). Defaults: "Smart target ON, autozoom
    normal, difficulty always enabled and doesn't need finished save, and keep new rows off by default until built".
    Instant and Mute: "they should be options on the same slider/row" (no items of their own); the debug master row on the
    "2nd page"; its settings "per save".
  - Unbroken Music's Volume row: "a)" = it was Quiet Walcuray's: Walcuray's setting becomes 0/25/50/75/100, default 50, and
    Unbroken Music loses the row.
  - Leaders Speak's three choice-dependent Synbios lines: "a)" = add the scene code: Synbios says Scenario 2's line that
    matches the answer (X1BTL115, X1TWN108, X1TWN08B).
  - Compact films: "1) Keep at today's level for now, 2) they can be black".
  - The party packs' animation pool: "The space savings seem minimal and the time cost stacks up too much, C can be the
    option but keep at end of list" (option c, padding only, 6.4 MiB, no speed change: last in the space work).
  - Weapons (the weapons session's rows): Garosh "Can they instead play Garosh's normal magic/item animation, but with his
    bow replaced by a halberd and his normal skeleton?"; Leon "Use the draft"; models "Marky, Campbell, Robby, and Uryudo can
    be confirmed and marked complete, the rest need work but this is low priority and modelling questions will be handled
    wtihin the modeller chat."
- **26 Nov 2026, round 38** (verbatim in `answers_38.md`):
  - Tint Strength: "Yes, then also the 0-10 for tint type as the separate settings. Ruins of the wise should follow." So:
    Tint Strength 0-15 (0 none, 1-15 = 10 %-150 %, 10 the disc's), Sky Tint 0-10 (the tint type) a separate row; the Ruins
    of the Wise green follows the strength.
  - Unbroken Music: "Keep it even if redundant with that mod." (the Volume setting stays); defaults: "2:A" (Unbroken Music
    on, its battle component off).
  - Difficulty Config: "Enemies only / Percentages / Flat points / AI: Four presets, then 'Custom' as the fifth option that
    uses Standard as a base with the pasted modifiers." So: the page affects enemies only; HP/MP/Atk/Def/Agi as per cent of
    each enemy's value; HP/MP Regen in flat points per turn; the AI row: Standard, Hard, Hardest, Insane (the engine's own
    levels as they are) and Custom = Standard's AI with the page's modifier rows (read: the modifier rows apply in Custom).
- **26 Nov 2026, round 37** (planned QoL items and tweaks; verbatim with the chosen options' text in `answers_37.md`; the
  questions in `Work/runs/agents/2026-11-26_qol_questions.md`):
  - Unbroken Music: "a) but the map music plays at the same volume during the battle scene as it does outside of it." (the
    combat scene plays no music of its own; the Volume setting and the defaults: follow-up on the sheet).
  - Weapon XP: "A)" (build as mocked up). Bestiary Trackers: "A)" (per save, four counters, once the Synchronology's save
    size is final). Sprite Portraits: "A)" (everywhere a unit's portrait is drawn, dialogue included; townspeople excepted).
  - Items retain value: "A)" (the setting is the part lost when selling: 25 % as the original down to 0 %, 5 % steps; buying
    prices unchanged). Haggled items become deals: "A)" (removed from the catalog: the game already does it).
  - Control Domaric, his Guards, Rogan and Melinda: "A), unless the character (Domaric/Melinda/Rogan) has been added by a
    mod, in which case they're treated as a full party member for their temporary stint."
  - Debug tweaks: "is it viable to add a debug menu window in the config covering all the hotkeys (first person camera mode
    too) and allowing them to be turned on/off indivdually? Then if the debug menu is installed, that's on. There could also
    be a single override in the main config menu which turns debug hotkeys on/off, when the mod is installed." (Viable: a
    debug-hotkeys page on the options menu, shown when a debug item is installed; part of the options pages work.)
  - Widescreen: "Can I see mockups of B? That would be ideal, but A is okay." (B: the Saturn's 3D views wider, 2D stretched.)
  - Smart Target: "On - weakest first, Off - lowest ID first?" (to check: whether S3's own first candidate is already the
    lowest id).
  - Tint Strength: "For tint strength, can we do 0-15, each representing 10% to 150% max?" (reading on the sheet).
  - Auto Orientate and camera memory: "A)" (one rule: On = after every blackout the view turns to its start angle; Off =
    keeps your angle, camera memory's behaviour extended to cutscene ends). Battle Skip with Battle Message off: "A)"
    (Battle Message keeps its meaning; level-ups, items and defeats still show).
  - PC, a save whose mod is missing: "A)" (loads with a warning and an offer to turn the mods on; that mod's content hidden,
    not deleted, back when the mod returns).
  - Difficulty Config (in chat, the page's contents, verbatim rows): "AI | Standard/Insane | Include any other variations";
    "All Stats | A - and a + button on the left and right, pressing either results in all stats being affected by -10 or
    +10. | Increments of 10, applies to HP/MP/Atk/Def/Agi"; "HP | Set from -50 to +100 | Increments of 10." (MP, Attack,
    Defence, Agility the same); "Luck | Set from -5 to +5 | Increments of 1." (Move the same); "HP Regen | Set from 0 to +5
    | Increments of 1." (MP Regen the same). Details (enemies only? per cent or points; regen units; the AI row) on the sheet.
- **26 Nov 2026, round 36** (verbatim in `answers_36.md`):
  - Join Lvl: "It's the level a force member joins at if they join at that point, so the gaps aren't noteworthy as the
    important thing is the first appearance of n+1". Force Limit: not answered (left as the user's to fill).
  - The Imperial district meeting's perspective: "c would be ideal, but A is fine." (c: at the end, as the replan; a: at
    Grantack's shout.)
  - "Both bosses are killed": "It should happen after the blackout following the death of the second boss."
  - The row without a destination: "Correct, I'll fix that." (a switch to Scenario 2.)
  - Space, order of work: "Go with B" (the data-only passes now, before the PD joins; engine-change ones at the end).
  - Party models: "1 my mistake, the rest of S2 as well keep their S3 models. Penn's S3 model should be right everywhere if
    we're using S3 as a base."
  - Leaders Speak: "On by default. None where the silence is meant."
  - In chat: "seems like a good time to work on PC fork so if you can do that groundwork it should expedite the PC build."
- **25 Nov 2026, round 35** (verbatim in `answers_35.md`):
  - Weapon text: "No space everywhere." (no space before "+N").
  - Party models: "1a) for all S1 party members, except Penn (the model loses the beak in S3/PD, which I think is because he
    can equip different looking beaks but I may be wrong. Either way, probably best to use his S3 models. For Garosh, use
    his S1 monster as his unpromoted and his S3 promoted/innovator art/models etc." So: S1's party members keep S3's models
    (Penn read as S3 too; confirming on the sheet with S2's members); Garosh: S1 monster look unpromoted, S3's promoted and
    Innovator looks.
  - Space: the order of work answered with questions (follow-up row with the numbers); how the steps appear: "Stick with
    A" (fixed build steps, no switch); scope of S3 models/sprites/animations: "a - yes, provided this has 0 impact on
    gameplay experience and isn't noticable by players."; cartridge: "a is fine."; ILLUST.ILD: "Later, if there's room
    after Sync/PD"; sprite packs: "I guess this should then be a fallback, unless the load time increase is imperceptible
    (maybe 0.3s or less?) but any increase is bad - could this be an Extension style switch (or one of a combination of
    them if similar effects are found elsewhere with the unification) that warns with a popup asking the player if they
    want to sacrifice loading times slightly to fit more on their memory, then activates or stays inactive depending on
    their choice?"; monster/NPC art: "Use S3's only where it has no perceptible difference to the human eye, if they're
    not identical than create overview sheet/s for review"; films: "b - compact versions used only if no disc space. A 'No
    FMV' option can be ticked. These should be automated but overridable".
  - In chat: P8 "Good point on the banner, I think it is 'the 3rd prince', my bad." (closed). P9: "this should be a QoL
    patch: Leaders Speak, which uses the known text (seen when playing from other perspective) and fills in the ..... when
    you're controlling their leader. Prioritise Scn3>2>1 in case of conflicts." (also answers the waterfall rows on
    Medion's arrival, Garzel's trap and "Over the border").
- **25 Nov 2026, the PC native version (in chat, verbatim):**
  - "Repo will be called SF3PC, I've created it at - https://github.com/Laditude/SF3PC" (public; Apache-2.0 LICENSE and a
    README; cloned to `P:\Projects\Modding - SF3 Project\SF3PC`; nothing pushed without the user's OK).
  - "Windows first, Linux/Steamdeck compatibility ideal, MacOS last".
  - "v1 scope, S1/2/3/PD running on S3 engine on PC, is that viable? The Definitive and Sync stuff can come later once
    we've determined how best to integrate it".
  - "Faithful graphics for default with standard enhancement options"; "a modern renderer is high priority. Optional
    upscaling would also be useful."
  - "There's no reason to limit PC, so let's not entertain that idea unless you have a compelling reason" (PC-only content
    is the point: "It seemed evident to me that the advantage of PC is PC-only content.").
  - "Agreed on the one source of truth, the C will still be undergoing work and most of the initial mods will be built for
    it and need compatibility conversion I assume."
  - Parity on PC: "AI outcomes can drift, that's acceptable. Any sort of unexpected behaviour would be out of parity, and
    we've proved the C works so wouldn't this give us flexibility in our own PC development options?" (asked: the
    definition of "timing artefacts").
  - Distribution: "We'll handle distribution in the standard way in that case." and "Presumably no issue with a binary
    release of the PC installer if it just loads the discs? Why do others usually distribute source?"
  - The mod system: "We'll need to consider the mod system in a bit more detail, right? I don't know at what level these
    mods will be implemented or how we're planning on doing it for PC."
- **25 Nov 2026, in chat (playtest of 2026-11-25b; notes and the opening replan in `Work/incoming/playtest_2026-11-25/`):**
  - Garosh: "for Garosh, since his S1/S2 appearance differs, it's interpreted that his S1 appearance is unpromoted as his S2
    is his promoted appearance." So: his S1 look is his unpromoted appearance, his S2 look his promoted one.
  - A project goal restated: "one of the project goals was to unify all the data to recover space, but from the earlier
    modelling conversation it seems like that's not been handled by the Sync/unification mods aspect of the builder
    project." Review of SF3X's notes and a duplicate-content measurement asked for, with questions
    (`Work/runs/agents/2026-11-25_unify_review.md`).
  - The Synchronology's opening replanned by the user (`opening_replan.tsv`): "The only complex one that isn't between a
    blackout is Synbios entering the conversation in the Imperial district, and Medion leaving it. At some point
    perspective needs to shift to Medion, either at the start, end, or somewhere in the middle of that conversation."
- **24 Nov 2026, round 34** (verbatim in `answers_34.md`):
  - Specials past 255, the basic step: "Basic step of 16 sounds good, use sensible steps up to a maximum anywhere around
    500". Weapon-table reserve: "Can do 63 and 75? Offer whatever increments are safe and might be useful, if there's no
    harm in offering extra incremenents and all the mods are measured for impact so it can autocalculate, that should be
    fine right?" So: a RAM-only basic step of 16 named specials (1,088 B, or 1,600 B with the full weapon table), RAM
    steps 63 / 75, the cartridge steps 124 / 136, 319 / 331, 514 / 526; each step with and without the full weapon table,
    labelled with its real cap; the builder picks the smallest step that fits the chosen content (as today). Built after
    the relayout (engine side: the block size per step).
  - Earth icon (in chat): "I like the E1 rotsprite, use that for now." So: candidate E1 (RotSprite: the crystal alone
    turned 30 degrees, the Negate at 45) is the Earth icon. The Negate tile is the user's supplied input (another game's
    art: kept out of the repo like the translation's art; the repo holds the recipe, the build reads the tile).
  - **13 Dec 2026 (supersedes E1 for every build)**: "the brown Mithril is good as an Earth standin for now" (the owner): candidate C1,
    S3's Mithril item icon (item 101) in earth browns, read from the player's S3 disc by tools/text/earth_icon.py; E1 runs only
    with the earth_tile setting. A stand-in: a final Earth icon may replace it.
- **24 Nov 2026, round 33** (verbatim in `answers_33.md`):
  - Options pages: "Just use whatever order is convenient for now. Once we're close to release, I'll settle on the items
    to go in the menu, and their order. For now, these items should become Core/Menu mods instead of whatever they are
    currently." Labels: "2 yes" (the user's labels and help lines on the native rows too). So: a catalog subcategory
    Core > Menu holding every options row's item; page 3 in any convenient order.
  - Sky Tint: "1 a seems perfect. And then if we have strength options, might as well add another line that allows us to
    set tint strength from 0-10." So: Sky Tint 0 = each battle's own tint, 1-10 = one of the PD's ten on every battle;
    a new row Tint Strength 0-10.
  - Smart Target: "This option was basically envisioned as original S1 targeting behaviour vs intelligent S2/3 targeting
    behaviour. If it's just 'weakest first' that's fine." (S1 picks by map orientation, "something like eastmost unit
    first from north to south"; S2/S3 heals start on the weakest ally.) So: Off = S1's order, On = weakest first.
  - Battle Skip: "A message window would need to show the battle info after combat is confirmed, instead of loading the
    battle scene." The earlier method is in `SF3X_REFERENCE.md` "Battle Scenes off" (methods only, own code; its
    note: a level-up's random gains can differ because the scene draws random numbers first).
  - Sounds: "Battle sounds cover any sound effects that occur during a battle scene, Menu sounds cover any sounds from
    menu navigation or selection, and Battle Map sounds should be a separate, new setting."
  - Auto Orientate: "I was imagining that this would run the same function that happens when you press 'Y' every time
    you go through a loading blackout, eg in towns and between combat scenes."
  - In chat: weapon descriptions "How about 'Crit/Cntr+5', and for the Beak \"Use: ???\"?"; Earth icon: "how about taking
    the Negate icon, making only the cloudly blue bits earth brown, then tilting it 45 degrees, aligning it inside the
    brown coloured ice crystal, and then turning the crystal another 30 degrees the same way?"
  - Measured for the sheet (`Work/runs/agents/2026-11-24_specials_weapon_measure.md`): specials past 255 cost 42 B each
    on a 416 B fixed part (4 = 584 B ... 75 = 3,566 B); the weapon table's cap is 256 rows (512 B), costing 12 named
    specials a step (75/63, 136/124, 331/319, 526/514). Follow-ups on the sheet.
- **24 Nov 2026, the options pages (in chat, verbatim):** "Are we able to organise the options like so? Many of these
  options are native and some have been covered already. If they're toggle-able in game without causing issue, they
  should be added to this list and extra option windows considered."
  Page 1: Message Speed (Slow/Normal/Fast/Fastest/Instant, "Adjust message speed."), Message Shadow (On/Off, "Text
  shadow on/off."), Window Colour (0-23, "Adjust window colour."), Window Brightness (0-15, "Adjust window
  brightness."), Window Transparency (0-15, "Adjust window transparency."), Battle Guide (On/Off, "Battle auto
  select."), Battle Message (On/Off, "Skips battle notifications."), Battle Skip (On/Off, "Skips battle scenes."),
  Smart Target (On/Off, "Targets weakest unit.").
  Page 2: Sky Tint (0-10, "Adjust screen tint."), Sound Channel (Mono/Stereo/Mute, "Selects or mutes sound channel."),
  Battle Sounds (On/Off, "Mutes combat sounds."), Menu Sounds (On/Off, "Mutes menu/notification/selection sounds."),
  Battle Voices (On/Off, "Mutes voices."), Auto Zoom (Close/Normal/Far, "Auto-zoom level."), Auto Camera Angle
  (On/Off, "Auto-camera adjustment."), Auto Orientate Angle (On/Off, "Auto-orientates camera."), Difficulty
  (Standard/Hard/Hardest/Insane).
  So: this layout replaces the native page and today's second page; the remaining in-game settings go on a page 3.
  Open on the sheet (Options menu rows): page 3's order, the user's labels on the native rows, Sky Tint's values, Smart
  Target's "weakest", Battle Skip's scope, the sound split, Auto Orientate. Built in the QoL stage, after the relayout
  (X018 relinked) and the qol4 page work merge.
- **24 Nov 2026, round 32** (verbatim in `answers_32.md`): content mark "1a" (a bit only for content a build without
  that mod can't read); cursed weapons: the name in purple; weapon text: drop "Resist"/"res" (the icons say it), "#HP"
  without the space, "Special Attack"/"Sp Atk" -> "S.Atk", " if used" items prefixed "Use: ", " regen" -> "/turn",
  the Whip's (Attack/Support/-HP) -> "Use: Training L3" (a Training spell later in the spell pack); Earth icon:
  composites from existing art proposed, or StHA's "Negate" icon recoloured brown (reference
  `Work/reference/user_art/earth_icon_base_blue.png`, `icon_strip_ref.png`, 21st icon); S2's largest text bank: accept,
  noted open; options page: "More Options" fine, row order later, L/R ok, colour-blind row gets Off, placeholder
  names until the user's, cursor Normal/Fast ok; challenge friendships capped at 44 (no Soulmate at the start).
  In chat: no more tokens on the build tooling itself until next week where it detracts from the actual work; CPU work
  continues.
- **24 Nov 2026, round 31** (verbatim in `answers_31.md`; summary):
  - Challenge suspend save in a small format of its own: "Yeah, sounds good." (Saving inside a challenge: the same.)
  - Trainer's new weapon type: starting weapon XP = the most recent completed battle number x 7 when the trainer is used
    (trainers are one-offs; 5 battles completed -> 35 WXP).
  - Personal special conditions: the two kinds for now ("'UP#' or 'P1#' etc if it's a level tier value"); a story flag
    later, friendship maybe later; never tied to weapon XP level.
  - Specials past 255 in the basic step: (a) for now; the smallest useful step to be measured (Flame Prison and Demon
    Call passed 254).
  - Challenge friendships: rolled on each attempt for non-Innovator battles ("all Innovator parameters are handcrafted");
    2 points per pair x the difficulty preset x the battle number; past 12 deployed, an extra point per pair counted
    backwards by character id (slots 12 and 11 +1, 11 and 10 +2, ...); Soulmates at the start still to consider.
  - Innovator's turn limit: the battle goes on but the win does not count; at the last turn's end a textbox with the
    "recruitment refused" sound (Pappets' rejected monsters): "The Spirits have lost interest in your struggle. They
    seek a true Innovator!"; limits not shown in battle, shown in the Advice function.
  - Vandal and Innovator difficulty: no raise by default; the four presets for Vandal too.
  - Challenge menu: (b) a battle once won in a story save, plus an Ease of Use mod enabling all from the start (if (b) is
    viable as the default).
  - Merchant specials' eligible classes: the user adds them to the spreadsheet.
  - Larger specials lists: the real caps as labels, and real caps for other items' steps too; the full weapon table
    reserved (its size and 136 / 331 / 526 as steps to be measured).
- **24 Nov 2026, round 30** (verbatim in `answers_30.md`; mod questions back on the sheet):
  - Rare inventories: "Ah, \"rare inventories\" refers to the inventory of rare items held by a merchant. Items flagged as
    Rare which are dropped or sold go to said inventory." (The engine's own deals system: SHOPS_DESIGN.md 3.3.)
  - Challenge forces: "Ah, I meant \"Challenge battles for the 4 difficulty presets all allow the user to customise their
    force based on the entire roster." (Only Innovator has a fixed force.)
- **20 Nov 2026, specials as one design** (round 18; question: design the specials as one system, slots 1-6, weights,
  storage, ids, names, merchants and trainers, in one document before building the personal or merchant special?):
  "Yes, if this is going to cause no issues in builds that don't use either personal or merchant specials, then
  proceed. We need to add special data to the save region if any of the mods requiring this function are enabled." So:
  one specials design; builds without those mods unchanged (switch off, as every mod); the specials data goes into the
  save only when a mod that needs it is on (part of the save design).
- **20 Nov 2026, shops and merchants as one design** (round 18): "As in a unified schema for shops? That sounds good.
  The basis of most of them is the same inventory selection, just the means of getting there and how it interacts are
  different." So: one shop schema, the inventory selection shared, each kind differing in how it is reached and how it
  interacts.
- **23 Nov 2026, specials and shops answers** (round 21):
  - The pick weights with fewer than four ready beside an extra special: "Let's go with 1: 85/15 or 70/15/15 2:
    35/50/15 or 25/45/15/15 3: 20/30/35/15 or 15/25/30/15/15 Does that fill out the chances? Commit if so." Every row
    sums to 100 (`SPECIALS_DESIGN.md` 2.2).
  - The critical and counter chance: "The personal special adds 10% up to a maximum of 50%, same wth counter. The
    merchant special is the same." (2.3)
  - A merchant special after a promotion off its class list: "1a" (kept and usable).
  - Merchants and trainers: "No new actors, existing only."
  - Unlock scenes: "1a, but it wouldn't necessarily be the merchant who unlocks it. An existing NPC would be coopted
    for these scenes."
  - The magic merchant and an empty slot: "1a" (replacement only).
  - The trainer's new weapon type: "1 - fixed, until we have more animations." A challenge in progress: "would it be
    possible to have a custom save format that only accounts for the characters in the battle? If not, then the player
    should be able to save even if it means creating a min-421 block." (parked follow-up)
  - "Rare inventories": the user asked for more context (parked with it).

## Mods (templates)

- **22 Nov 2026, the templates' open points** (round 20): "Some of these questions/possible followups be answered when
  I've sent the mod brief and full challenge battle reward list. 1 - no refund, just rolled into cost 2 - depends on the
  item, some come with small scenes. 3 - the forces would be preset levels/promotions per battle (not per difficulty).
  Innovator would have a set force with no ability to transfer units or change equipment/loadout. Friendships would be
  set in both modes (randomised with weight based on time a character would have been in the party) 4 - just turn
  limits for now, will be set per battle 5 - global, using the engine presets. while difficulty mods will be available
  which change presets, that's okay, the unlocks are meant to be fun 6 - a mix, it will be mostly the same enemies with
  higher stats, new specials and magic, more of them, alongside new boss monsters 7 - will be stated per special 8 -
  this would only be for filling empty slots, for now we wouldn't be swapping slots, so the Hero characters wouldn't get
  a new weapon type, but everyone else gets 1 new weapon type for which animations will be built. 9 - special icons
  will be based on the sprites of enemies who can use them, which indicates the eligible classes who can replace it.
  10 - new would use own effect column". The mod brief and the reward list are to come (sheet row).
- **23 Nov 2026, challenge forces** (round 21): "Force members aren't set, only levels and equipment. Any members from
  any force, and any new characters unlocked, can be chosen for transfer. Players have the option of going straight
  into the battle, or going to HQ." ... "It's literally only Innovator that has absolutely everything set, force,
  equipment, friendships, etc." (the answer ends "Challenge battles ]", possibly cut off).
- **22 Nov 2026, the magic merchant's prices** (round 19; flat, or by the slot's spell level?): "Prices by the slots'
  spell level, each spell/spell level has a price." The other points stay open on the sheet.
- **20 Nov 2026, the templates' ten open points:** "Will get to these when we've sorted all the extensions and QoL
  stuff, so keep on sheet at bottom." Deferred; the row stays last on the sheet. Earlier: `MOD_IDEAS_2026-11-17.md` §4.
- **11 Dec 2026, page chain 4 (sheets RP1b, BE3, BE4, RP3b).** The Menu section is retired ("A), it's redundant right?"): its rows come with the
  Config page (hidden Core), Sky Tint and Tint Strength with PD battle tints, and the features in their own right moved to Quality of life. The Base list
  is decided ("2+3+4": Synchronology in, Unification's features out bar what the disc needs, Elbesem's Light in); what Base leaves out starts off and can be
  ticked ("1A, 2A": presets preselect, never hide or lock; the Definitive's Core lock stays); Quality of life is open by default ("Core QoL should be
  expanded by default"). PC Native R4: loading a profile switches the card to its template.

## Platforms (native PC)

The plan: `PC_NATIVE.md`. Earlier: 12 Nov (faithful first, Enhanced later with Godot), 17 Nov (leave it until the mods
and QoL are in).

- **22 Nov 2026, the follow-ups** (round 19; picks proposed: SDL3, a software renderer for the faithful build and SDL3's
  GPU API for the upscaling options, clang/LLVM; the PC-only parts in C or C++; the sound synthesiser staged; macOS by
  route B later or not at all): "Agreed on libraries. 3 - doing the PC only parts in C++ seems like a better idea even
  if it takes longer. 5 - sounds good. covering MacOS is important but it can come later, windows is priority". So:
  SDL3, the software renderer then SDL3 GPU, clang/LLVM; the platform layer, renderer, synthesiser and dispatch in C++
  (the game's C stays C); the SCSP synthesiser slots first, the effect DSP later, replacement songs as a later builder
  option; Windows first, macOS later through route B.
- **22 Nov 2026, our route and the C's quality** (round 19; question: our C compiled for PC, made complete and
  well-behaved as the spike requires, readability improved module by module): "Yeah, continue with our route".

- **20 Nov 2026, the plan's six questions:**
  1. Platforms: "Windows/Linux priority is fine, Mac would be nice if not there's a viable alterantive to making it
     compatible."
  2. Libraries (SDL3, OpenGL, clang/LLVM): "Yeah, can we consider the virtues of each in this project and possibly a
     choice between all?" *(follow-up on the sheet.)*
  3. Route (the C compiled for PC, Saturn memory kept as it is, one compiler pass; our recompiler as the fallback):
     "Recommendation sounds fine, would this be avoided/anything be lost if we did this in C++?" Route A accepted, B the
     fallback. *(C++: follow-up on the sheet.)*
  4. The faithful build's picture: "faithful - own resolution scaled up first, options for upscaling in a Graphics
     section of the mod builder (probably near the bottom)".
  5. Sound: "ideally 5, but if we can convert the music to another more universal format, is that necessary?" The
     faithful synthesiser preferred. *(follow-up on the sheet.)*
  6. When: "do it after the budget has reset on Monday." The spike (P0) starts after the weekly reset (Monday 23 Nov).
- **20 Nov 2026, the other Saturn recompilation projects** (question: keep our route, or recompile our built images?):
  "1 - if we keep our route and make sure the C is as good as it can get? Can you give me more info on this/what
  changes/what outcomes?" *(follow-up on the sheet.)*

## Planning

- **15 Dec 2026, round 106 (the sheet): releases and order.** AG2: "A), though if HQ selling can be included in R6 that
  would be ideal" (the eight unmerged branches in R7 first; HQ selling in R6 asked in chat). R6A "A)": R6 is handed over
  with the code-room bars gap in its TESTING notes. R6B "B)": the acceptance check at a time the owner gives. LT1 "A)":
  "Faster start-up" with the bug fixes, always on; "Quicker file hand-over" left out (measured: 3 of 91 hand-overs one
  frame sooner, no time a player sees). P30 "B) - and don't have these ticked in base": a held button moves a finished
  page on as soon as it is complete, a Quality of life item off in Base. PDX1 "A), it serves a purpose": the
  Definitive's Extras keep the PD's Scenario III backup data panel.
- **24 Nov 2026, the resistance display's layout** (in chat): "I believe the solution is to replace the 'Magic
  Resistance' text line with an icon line, leaving more room for the values for all 7 elements on the lower line (and
  leaving room for the 8th which I think would be a Poison element as part of the spell pack mod, but that's down the
  line)." So (Resistance Icons): the heading line becomes the row of element icons, the values for all 7 elements on the
  line below, with room for an 8th.
- **24 Nov 2026, mod questions back on the sheet** (in chat): "Feel free to add the modding questions back into the open
  questions sheet now the development questions are answered."
- **24 Nov 2026, S1's element icons as the unified ones** (in chat, with a screenshot of S1's status window, "MAGIC
  RESISTANCE" with six element icons, saved as `Work/reference/user_art/s1_status_element_icons_ref.png`): "For the
  elemental icons, these are from the Scn1 status window - can we use these as default elemental icons for the purpose
  of unit resistance displays and item descriptions? This is one of the few things from S1 that should determine the
  unification." So: S1's status-window element icons, read from the player's S1 disc at build time, are the default
  element icons everywhere (resistance displays, item descriptions).
- **24 Nov 2026, round 29 and the in-game config window** (verbatim in `answers_29.md`):
  - In chat, on the tint list as a Framework mod: "this entirely depends on whether they can be safely adjusted in game.
    If so, they would go on a secondary config window accessible by pressing L or R on the standard config window. This
    would also be the case for any other QoL items that can be adjusted in game and whose settings don't need to be
    determined at a build level, such as the cursor speed and enemy movement speed." So: a second config page (L / R on
    the options menu) for every QoL setting that can safely change in play; build-level only for the rest.
  - Friendship Counter: "1 - can we have both as mutually exclusive? 2 - yes, order from lvl0 - white, teal, default
    blue, hot pink, multicolour scrolling for Soulmate (same effect as is used when the Soulmate status is attained in
    the battle message window)".
  - Weapon Rank, long descriptions: "If we can substitue the names of Elements for Elemental icons, and reword all
    descriptions with Critical as Crit and Counter as Cntr, Attack/Defence/Agility as Atk, Def, and Agi, that would also
    help. For Cursed weapons, if we remove 'Cursed' from the description and instead 1) try the cursed status icon
    appearing after the \"- \" (dash and space) in the description, 2) try with the weapon name being coloured purple."
  - Scenario 1 bookcase: "Yes, for now open up S3's records as placeholder. They likely won't populate properly due to
    differing flags, but that's fine for now."
- **24 Nov 2026, round 28** (verbatim in `answers_28.md`):
  - Extended items' steps: "Steps 512 and 1024 are fine, skip 600".
  - Retail debug mode without the Secret File condition: "Yes, A." (B+X+Z always works with the Tweak on.)
  - HQ Bestiary: "On by default."
  - Unbroken Music, Continues in towns: "Default off for all 4".
  - Battle tint list (adjustable in game?): "If it can't, then just have it as a Framework mod." (It is chosen at build
    time, so: Core > Framework.)
  - The Campaign select: the user's World Book Cover banner may ship: "1 - yes"; the 31/32 brightness compensated in the
    banners: "2 compensate yes".
  - The lighter QoL items: bookcase ordered "1 - build now, just use the standard bookcase for S3 in S1 for now."; weapon
    rank C / B / A: "2 - yes, 0 would be dash."; friendship counter: "3 - this was mocked up a while ago, I believe it
    just shows the friendship number nex to the name on the friendship list in status."
- **23 Nov 2026, the planned QoL items** (round 27; before, alongside or after the Synchronology's phases 2-3?): "If
  some of the lighter ones can be built for now - I'll supply an updated list of mods along with them now,
  restructuring a couple of things." The user's edited mods CSV (`Work/incoming/open_questions_2026-11-14/
  mods_2026-11-23_user_edit.csv`): category moves (a new Core > Framework group that switches on like the Extensions
  when a mod needs it and stays available to editor users; Tweaks > Ease of Use, Immersion, Graphics; HQ items to
  Packages; difficulty items to Tweaks; Enemy Upgrades), renames (Looping Music -> Unbroken Music with a component and
  settings; Missing Weapons -> Unused Weapons; the example shop mod -> Items retain value, default 25), new planned
  items (New Attack Targetting, S1 HQ bookcase), Extension steps (characters 80/100/120; items up to about 1,024, 600
  acceptable), only S3's SEGA logo film, rename-characters as a builder window, Retail debug mode's combination on
  controller 1, GameShark weapons rolled into Unused Weapons.
- **23 Nov 2026, the further improvements go last** (the list of 23 Nov: a checking build with random-input runs, an
  unwritten-memory audit, a second test target, save robustness, disc layout by use, hot functions for speed, a slack
  census of RAM / VRAM / sound RAM, chunk dedupe for disc room, text capacity, a coverage map, a code review): "Can these
  items all go at the end of the current priority list, after the sychronology and reconstructed modules, and also the
  QoL etc updates and any other in-progress or established items?" Other emulators are in
  `P:\Projects\Modding - SF3 Project\Emulators` (SSF R18-R28, Mednafen 1.29, Yabause 0.9.15, RetroArch) for the
  second test target; the user runs the hardware tests and reports. On the slack census: "be wary as we wrote off the
  larger section before but this obviously turned out to include those 4 tables" (X039's read-only tables, found 23 Nov).
- **23 Nov 2026, lay out every file from scratch** (OPEN_ISSUES O17; the side session's proposal: no function kept as the
  original's code for lack of a slot, every module and scene file relinked with only what is addressed from outside
  pinned): "If it's more stable and gives us more flexibility, that's great. Let's do that before planned QoL items, I'm
  going over those now." So: after the room-dividend pass (O1-O3), before the planned QoL items.
- **22 Nov 2026, the order of work** (round 19; the 19 Nov stock-take's order: correctness, the save design, finish the
  Standalones, the PD's combat scenes, the all-in-one, the mods once their designs are settled, PC native; the PC spike
  after Monday alongside): "Sounds good".
- **22 Nov 2026, where decisions live:** "Decisions.md can remain a log of all decisions taken."
- **23 Nov 2026, repos** (round 22): "1 a is fine" (one source repo, the builder a packaged release); "2 fresh repo from
  a cleaned snapshot". 3-5 (when public, licence, content repo) still on the sheet.
- **23 Nov 2026, repos, the rest** (round 23): when to go public: "3 - as soon as the decomp tool is stable and a code
  review has been conducted."; licence: "4 - b" (GPL-3.0); a separate content repo for non-programmers: "5 - yes".
- **21 Dec 2026, the licence** (chat, after the differences between the Apache License 2.0 and the GPL-3.0 were set out):
  "yes, delete r5ref and update the README licence. GPL license it is then." Changed: `LICENSE` (the GPL-3.0 text) and
  README.md's Licence section added here; SF3PC's R8 README and notes (public branch installer-r8, f9cb66b) say the GPL-3.0
  covers this project's own work and sf3pc64.exe as a whole, the Apache License 2.0 SF3PC's own work, neither the game.
- **23 Nov 2026, where to draw the no-cartridge line** (round 22): "1 - we're only optimizing for the sync/unity +
  bugfixes + qol, not any of the content expansion mods, that's just a nice-to-have if we can get them. 2 - ideally no
  cartridge, compacted (not compressed) saves. as above, all the definitives - standalone or sync with bugfixes and
  space for QoL- should be able to run without save or ram cartridges, If that can't happen we need to review. 3 -
  minor timing differences are acceptable and fall within parity" (linker relaxation allowed).
- **23 Nov 2026, no mod questions until the foundations are done** (round 21): "please can you not bloat the
  questions with mod-related stuff while we're working on structural/sync things. Please can you store any questions
  you have that would be precluded by this and revise the open questions based on that? I don't want to get
  distracted by the finer points of mods/expanded features until the decompilation is complete, synchronology is
  complete, and all the fundamental things are sorted." And in chat: "I think we might be moving off course with the
  minutiae about mods for the moment. These may be useful questions but until the engine/sync/unity stuff is
  finished, they're a distraction." So: 16 mod rows parked in
  `Work/incoming/open_questions_2026-11-14/parked_mod_questions.xlsx`; the sheet holds engine, sync, unity and
  save-structure rows only; no mod design or build work until then.

## Documents and publishing

- **19 Nov 2026, publishing `ENGINE_NOTES.md`.** The answers to the review's seven questions:
  1. "call it test saves": the user's first name in "<name>'s saves / states" became "the test saves", in the repo copy
     too.
  2. "yeah that's fine": local and private paths and test file names are replaced in the community copy
     (`tools/docs_public.py`).
  3. "cut anything sf3x related, that's deprecated (and move it to another document for you to reference if
     required)": the SF3X notes moved to `SF3X_REFERENCE.md` (internal, not for publishing); the engine facts they found
     stay.
  4. "described generically, though do we need anything about the patcher? I thought this was our own engine notes":
     the notes keep only what is about the engine; the translated discs' engine changes are named generically, the
     patcher's named patches moved to `SF3X_REFERENCE.md`.
  5. "stay": the quoted game lines stay.
  6. "yes": project-internal material moved out (testing to `decomp/README.md`, tools to `tools/README.md`, packing to
     `BUILDING.md`, option designs to `BUGS_AND_FIXES.md`, compiler notes to `SCENE_COMPILER.md`, run logs to
     `S2_BATTLE_RULES.md` and `tools/README.md`, decisions here).
  7. "yes": the credits to Synival, SF3Tools and SF3Lib stay.

## Reports (observations, not decisions)

- **3 Nov 2026, debug mode's text skip.** With debug mode on, R skips all conversation text and L turns that off again;
  in battles it can crash while animations are processed. Kept in `ENGINE_NOTES.md` (scene files, "Pad") as an
  observation, not yet traced in the code.
- **26 Oct 2026, the game dropping to about 1 fps** after half an hour at 2x. Traced to the emulator session, not the
  game (`tools/README.md`, run notes).
