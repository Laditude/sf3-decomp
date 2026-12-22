"""The Synchronology's phase-1 switch table (docs/SYNC_BATTLES.md "Phase 1"; the user, 23 Nov 2026: "the chronological
order switching only at scene and battle ends (fade-outs, each switch like a Continue of that scenario; whole scenes and
battles, duplicates play twice, the waterfall's two battles each fought whole) ... with a scripted chronological run
checking every switch").

    python tools/sync/switch_table.py [--book XLSX] [--json data/sync/phase1_switches.json] [--md LISTING]

Reads the chronological screenplay (Work/script/screenplay/chrono_screenplay.xlsx, tools/text/screenplay_sheet.py chrono:
the chrono cut's steps and hand-overs, each scenario's scenes with their scene changes, exits and lines, from the player's
own discs) and writes:
- the table (--json, default data/sync/phase1_switches.json): the switches in the chronological order, each a move in
  one bank (from scene -> to scene, or any move out of it) that the layer replaces by the next stretch of another bank:
  its resume point, or its first entry with its new game's start. tools/decomp/banks_build.py (BANKS_SYNC=1) writes
  each bank's own as its bank file's transitions (banks.h BankTransition), chained in this order (`after`); the shared
  story flags (set by one scenario, read by another) as every bank file's shared list; the start (the Campaign select's
  Synchronology entry: the first stretch's bank and scene). Numbers only: no text from the discs;
- the listing (--md, default Work/script/screenplay/sync_phase1_order.md): the order stretch by stretch for the user,
  with each switch's evidence (the line or exit the workbook shows) and what phases 2 and 3 refine.

Each hand-over of the chrono cut is resolved here (ANCHORS: by the hand-over's text) to the scene end nearest to it: a
line's hand-over to the end of the scene (or battle) the line is spoken in, a place's to the exit that leaves or enters
it. The plan's switches that are no hand-over of the chrono sheet (the switching point, transitions_flow_2026-11-22.md)
come after the hand-over they follow (EXTRA). A mid-scene or mid-battle cut becomes the end of that scene or battle;
its `phase2` / `phase3` mark says what the later phases cut instead. Every move is checked against the workbook: the
scene must have a scene change or exit to the target (or, for a line, the line in that scene's rows); a check that
fails stops the tool. The resume points follow from the order (each switch leaves its bank at the move's target).
The first half, up to the waterfall, follows the owner's revised table (REPLAN_TSV, 13 Dec 2026) in place of the sheet's
steps and hand-overs (REPLAN_ANCHORS); --chrono-opening keeps the sheet's."""
import os, re, sys, json, argparse, collections

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, os.path.join(ROOT, 'emu'))
from paths import WORK                                                   # noqa: E402

BOOK = os.path.join(WORK, 'script', 'screenplay', 'chrono_screenplay.xlsx')
JSON = os.path.join(ROOT, 'data', 'sync', 'phase1_switches.json')
LISTING = os.path.join(WORK, 'script', 'screenplay', 'sync_phase1_order.md')
BANK = {'S3': 0, 'S1': 1, 'S2': 2}
LEADER = {'S1': 'Synbios', 'S2': 'Medion', 'S3': 'Julian'}
# each bank's first entry: its new game's first scene (S1, S2: the bank file's new game, 38.1 and 46.1; S3: X002's new
# game, 0x2B entry 4). The Synchronology starts with the chrono cut's first step's bank (S2's intro)
FIRST = {'S1': (38, 1), 'S2': (46, 1), 'S3': (43, 4)}
ANY = 'any'
# (27 Nov 2026, phase 3) the scene number a split battle's or a held scene's cut moves to: none of the original's (S1 has
# 173 rows, S2 206), so only the cut's own move fires its switch (banks.h BANK_TR_HOLD: the leaving bank comes back at the
# switch's `hold`)
HOLD_KEY = 255

# (30 Nov 2026, sync-b3-split; the user's DECISIONS round 59) S1's battle B3 was split at the first of its two bosses to fall,
# the generals' conversation's second half played in between (switches S1 8 -> 255, S2 56 -> 255, cuts S1_B3 and
# S2_GENERALS2). (13 Dec 2026, the owner's revised table, SY1 "A)": "I think I messed up with the original implementation, I
# may need to revise this") dropped: the rest of the conversation plays whole before B3, B3 whole after it. The two cuts stay
# in CUTS (255: their C is never armed); the switches' definitions are in this file at 8201bfca

# The chrono cut's hand-overs (the workbook's Hand-over rows, by the start of their text after the arrow) resolved to a
# move in the outgoing bank: (out, from scene, to scene or ANY); `line`: a message id the workbook shows in the from
# scene's rows (a line's hand-over); `why`: the evidence; `phase2` / `phase3`: what the later phases cut instead;
# `q`: a choice the plan doesn't settle (the report's questions); `alias`: other starts of the hand-over's text (the tables'
# wordings differ; a text is also tried without its double quotes). Researched 23 Nov 2026 in the workbook (scene changes,
# exits and their flags); A-G as docs/CAMPAIGN.md "Hand-overs" (11 Oct 2026) had them.
ANCHORS = [
    dict(key='Medion leaves Saraband Docks', out='S2', move=(47, 48),
         why='the docks\' exit 2 to Saraband West District, 48.14 while flag 0x800 is clear (the first time); CAMPAIGN.md A'),
    dict(key='Synbios leaves Balsamo through the well', out='S1', move=(58, 9),
         why='Balsamo\'s exit 6 (the well, examining spot 4) to Dwarf Valley, battle B4 (row 9) while flag 0x384 is clear; '
             'CAMPAIGN.md F'),
    dict(key='Medion enters Dusty', alias=('Medion force enters Dusty',), out='S2', move=(9, 77),
         why='battle B3 (row 9) won: Dusty Village (77.1); CAMPAIGN.md G'),
    dict(key='Benetram: All right. Let us all board this train', out='S1', move=(71, 110), line=0x88B,
         why='scene 71 (S1\'s post-battle scene) ends after Benetram\'s line: the train\'s 3rd car (110.1)',
         cut=dict(name='S2_POSTBATTLE', first=0x9DA,
                  out='none: S1\'s scene 71 plays whole (the user, 18 Nov: "the entire post-battle scene until boarding the '
                      'train in S1 plays out")',
                  into='S2 83.2 (X1FED45 f_0605FDE8): the joint conversation (the lines S1\'s scene 71 has, Medion\'s "..." '
                       'beats, the lines worded differently), the nods and Medion\'s force leaving run unseen (X022\'s skip, the '
                       'display off) to the blackout before Campbell\'s 0x93B; shown from the next shot\'s fade-in (the user, '
                       'round 44): Campbell\'s 0x93B "Come to think of it..." (C 0x9DA) to 0x940 and the chapter end (0x941)'),
         phase2='built (27 Nov 2026, transitions_flow_2026-11-22 10): S2\'s post-battle scene 83.2 after this switch skips '
                'the lines before 0x93B and the staging tied to them (the user, 19 Nov: "1 - skip these", "2 - go without '
                'it")'),
    dict(key='Medion leaves Anafect', out='S2', move=(97, 13),
         why='Anafect Village\'s exit 1 to North of Anafect, battle B7 (row 13), while flag 0x3AF is clear'),
    dict(key='Synbios chapter 2 ends', out='S1', move=(72, 89), line=0x84A,
         why='scene 72 (Segale Valley Train) holds the chapter summary (0x84A-0x84C) and goes on to Quonus HQ (89.1)'),
    dict(key='Grantack: Agreed', out='S2', move=(90, 92), line=0x90A,
         why='Rhineside Plain (90): Grantack\'s "Agreed. Let\'s see what kind of accommodations we can find there", then '
             'Rhineside HQ (92.0)'),
    dict(key='Benetram: It is almost dawn', out='S1', move=(17, 92), line=0x87F,
         why='battle B12 (row 17, Quonus Mansion) won (the line is its victory\'s): Quonus Mansion (92.4)'),
    dict(key='Grantack: Well, there is little time', out='S2', move=(15, 102), line=0x907,
         why='battle B9 (row 15, Rhineside North Plain) won (the line is its victory\'s): scene 102, Medion\'s '
             'pre-battle-10 scene (102.1)'),
    # (22 Dec 2026, wfp1) the waterfall in the owner's order of 22 Dec 2026 (Work/incoming/waterfall_order_2026-12-22; the
    # spec Work/runs/agents/2026-12-22_wfo1_spec.md steps 1-14; answers_123.md WO1, WO2 A): switches 24-27 are W1-W4, the
    # ends E1 / E1' / E2' out of the chain (ENDS below). The hand-over row's line (Dantares's 0x873) now opens S1's ambush
    # tail after W4; the switch that the row stands for is W1, S1's move into battle B15
    dict(key='Dantares: The gods', out='S1', move=(78, 20), not_battles=(20,),
         also=('Campbell: I believe we can surprise them', 'Benetram: I appreciate your help'),
         why='the waterfall in the owner\'s order of 22 Dec 2026 (W1, the spec\'s step 1): S1\'s move from Barrand North '
             'Highlands (78, exit 2) into battle B15 (20.1) goes to S2 instead, at its resume point (102.1: scene 102 part A, '
             'Medion\'s pre-battle scene); S1 is left at 20.1 (B15 not begun). The game\'s own move: no cut code. The '
             'emblem shows (WO2 "A)")',
         phase2='built (27 Nov 2026, kept 22 Dec): the chapter ends in the user\'s order with one heal for both forces and one '
                'save as Medion (switches 28-30)',
         phase3='built (22 Dec 2026, wfp1): switches 24-27 are the waterfall\'s W1-W4, its ends out of the chain; a resumed '
                'battle lost plays the whole waterfall again from this switch (the retry below; phase 3 retargets it, WO3 '
                '"B)")'),
    dict(key='Campbell: We can\'t allow that sect', out='S2', move=(113, 114), line=0x980,
         why='scene 113 (Elven Forest Skywalk, after battle B12) ends after Campbell\'s line: Barrand Marshland (114.0)'),
    dict(key='Dantares: If', out='S1', move=(21, 130), line=0x85E,
         why='battle B16 (row 21, Aspia West Plain) won (the line is its text bank\'s): Storich (130.1)'),
    dict(key='Donhort: The path leads right', out='S2', move=(21, 129), line=0x91C,
         why='battle B15 (row 21, Elbesem Road) won (the line is its victory\'s): Elbesem Village (129.1)'),
    dict(key='Dantares: I understand your determination', out='S1', move=(24, 113), line=0x87D,
         why='battle B19 (row 24, Aspia East Plain) won (the line is its text bank\'s): Flagard (113.1)'),
    dict(key='Medion leaves Seagate', out='S2', move=(134, 136),
         why='aboard the Seagate (134): exit 13 to the "Halt Seagate!" scene (136.1) while flag 0x8C6 is clear, once 0x8E1 '
             'is set: the ship under way, before battle B19 (row 25)',
         q='"leaves Seagate": the chrono puts S2\'s B19 (battle 25, on the Seagate) after the hand-over; phase 1 switches when '
           'the ship sails (134 -> 136), before that battle'),
    dict(key='Synbios: ', out='S1', move=(26, 136), line=0x857,
         why='battle B21 (row 26, Flagard North Ridge) won (Dantares\'s "Perhaps Fiale was absent ..." is its text bank\'s): '
             'Lookover Village (136.1)'),
    dict(key='Campbell: That\'s right, Prince Medion', out='S2', move=(162, 161), line=0x925,
         why='Headland (162) ends after the line: Saraband at Headland (161.4); S3\'s first entry, its new game\'s start '
             '(scene 43 entry 4)'),
    dict(key='Donhort: ...I\'m aware of that, Bresby', out='S3', move=(47, 55), line=0x970,
         why='the Flagship Event (47) ends after Donhort\'s line: Destonia Plains (55.4)'),
    dict(key='Palsis: They must be setting more traps', out='S1', move=(134, 28),
         why='Synbios leaves Lookover Tower (134) for the Great Wall: its exit 3 into battle B23 (row 28), while flag 0x397 is '
             'clear; S1 comes back at 28.1, the battle\'s start, whose pre-battle cutscene (X1BTL123 f_0605E680, C 0x985 = '
             'the bank\'s 0x850) opens with Masqurin\'s "So this is the famous Great Wall..." (the user, round 42, BP10, '
             '27 Nov 2026: "S1 B22 transition should be updated to be when Synbios leaves Lookover Tower for Lookover Wall '
             '(my mistake, I selected the wrong trigger for changing perspective there), and the S1 B23 transition would '
             'start from Synbios entering the great wall with Masquirin\'s line describing the famous Great Wall": the '
             'hand-over\'s line, Palsis\'s 0x86A after B23, is not the trigger)'),
    dict(key='Bresby: You', out='S3', move=(126, 53), line=0x9F9,
         why='Destonia Castle (126): Bresby\'s line and S3\'s chapter summary (0xA09), then Destonia HQ (53.1)'),
    dict(key='Medion leaves Saraband Pier', out='S2', move=(156, 160),
         why='Saraband Pier\'s exit 2 to the Headland field (160.5) while flag 0x900 is clear (160 sets it, then battle B23, '
             'row 29)'),
    dict(key='Palsis: No matter what happens', out='S1', move=(29, 148), line=0x869,
         why='battle B24 (row 29, Malorie North Marsh) won (the line is its text bank\'s): Malorie HQ (148.1)'),
    dict(key='Bresby: Then we must head to this village', out='S3', move=(129, 56), line=0xA10,
         why='the Dragon Graveyard (129) ends after Bresby\'s line: Foothill Village (56.4)'),
    dict(key='Grantack: Now, we can pass through this cavern', out='S2', move=(167, 172), line=0x905,
         why='Swampland Cave (167, after battle B24, row 30) ends after the line and S2\'s chapter summary: Swampland '
             'Castle (172.3)'),
    dict(key='Bresby: We have finally cross', out='S3', move=(131, 70), line=0x981,
         why='the Barrier Fortress (131, after battle B8) ends after Bresby\'s line: Aspia Ramparts (70.1)'),
    dict(key='Synbios found the Statue Gem', out='S1', move=(121, 150),
         why='Aspia Castle Wall (121)\'s exits 4 and 5 into the Catacombs (150), which the Statue Gem opens: the scene end '
             'after the gem is found, before battle B27 (row 32)',
         q='where Synbios finds the gem the workbook does not show (no line or item row names it): phase 1 switches when the '
           'gem opens the Catacombs'),
    dict(key='Bresby: Now then, Aspira', out='S3', move=(135, 65), line=0x9DE,
         why='the Baersol Plains (135, after battle B11) end after Bresby\'s line: Baersol (65.1)'),
    dict(key='Domaric: Medion, we must head to Storich', out='S2', move=(175, ANY), line=0x907,
         why='the volcano\'s aftermath: battle B26 (row 32) won goes to 174.11, then the Swampland Swamp (175.6), whose '
             'scene (the code and text of 173) holds Domaric\'s line; its end, wherever it goes', lines_scene=173),
    dict(key='Julian leaves Baersol Ruins', out='S3', move=(137, 71),
         why='the Baersol Ruins (137, after battle B13) end with exit 5 to West Aspia Plains (71.4)'),
    dict(key='Synbios leaves Catacombs for Aspia Castle Bridge', out='S1', move=(150, 122),
         why='the Catacombs\' exit 6 to Aspia Castle Moat (122.1) while flag 0x584 is clear (122 sets it)'),
    dict(key='Medion leaves Storich', out='S2', move=(179, 184),
         why='Storich Village\'s exit 2 to the Tank Pursuit (184.1) while flag 0x960 is clear'),
]
# The first half (up to the hand-over "Grantack: Well, there is little time", before the waterfall): the owner's revised
# table of 13 Dec 2026 (REPLAN_TSV, verbatim: Destination Scenario, Join Lvl, Force Limit, Time, Scn1, Scn2; a row with text
# between < < or > > is a hand-over to the destination scenario; "SYNC BATTLE" in the Destination column marks a sync
# battle's step) replaces the chrono sheet's steps and hand-overs there; --chrono-opening keeps the sheet's (the table of
# 23-25 Nov). The table of 25 Nov 2026 (Work/incoming/playtest_2026-11-25/opening_replan.tsv, up to "Medion enters Dusty",
# no Time column; Work/runs/agents/2026-11-25_syncopen.md has its mapping row by row) is read by this file at 8201bfca.
# The revised table (sync_flow_2026-12-13_rev3.tsv: rev2 less the row ">Synbios force leave Dwarf Valley>", the owner's SY8
# "A)") with the owner's answers SY1-SY9 of 13 Dec (Work/incoming/lead_questions_2026-12-12; researched in the workbook and
# the scene C, Work/runs/agents/2026-12-13_flow2.md)
# (16 Dec 2026, sycl) the owner's table of 15 Dec (sync_flow_2026-12-15_rev4.tsv, verbatim): rev3 with four chapters of the
# Synchronology's own in place of the two Chapter 1 banners (its "chapter start" / "chapter end" rows: Destination the kind, Join
# Lvl the chapter's number, Scn1 its title), S2 B7's Force Limit 7 and Quonos at Dawn at 10am; it ends at S1's B14. The owner's
# SYC4 "A)" ("The 13 Dec order unchanged after Battle 14, and Chapter 4 ends at the waterfall"): rev3's rows after its B14
# (REPLAN_PREV_TSV) follow it, and chapter 4 ends at the waterfall's last switch (CHAPTER_END_PLAN)
REPLAN_TSV = os.path.join(WORK, 'runs', 'sync_flow_2026-12-15_rev4.tsv')
REPLAN_PREV_TSV = os.path.join(WORK, 'runs', 'sync_flow_2026-12-13_rev3.tsv')
REPLAN_UNTIL = 'Grantack: Well, there is little time'
# (16 Dec 2026, SYC4 "A)": "the new Chapter 4 End takes the place of both games' own ends there (heal both, one save as Medion)")
# a chapter end the table has no row for: its switch (the switch's key)
CHAPTER_END_PLAN = {4: '(the waterfall: S1 after its chapter end)'}
CHAPTERS = 4                                         # the Synchronology's chapters (the owner's 15 Dec order)
# the done bits past the table's (banks.h BANK_TRANSITIONS 128) that hold chapter n + 1's start card waiting (n = 1-3): set at
# chapter n's end, before its save, cleared once the card is shown (decomp/include/sync_chapters.h)
CHAPTER_PEND_BIT = 120
REPLAN_ANCHORS = [
    dict(key='Synbios: "We must certainly talk again', out='S1', move=(43, 6),
         why="West Saraband (43): the guard encounter (cell 2, while flag 0x432 is clear) is played from Medion's side; "
             "Synbios's side leaves at its start, before the first line (flag 0x432 set), through exit 1 into battle B1 (row 6, "
             "while flag 0x431 is clear) (the user, round 55, 28 Nov 2026: the switch inside the meeting fades out mid conversation). "
             "(13 Dec 2026, SY7: \"Synbios force should leave and then the player should see the remaining lines between Campbell "
             "and Grantack before gaining control of Medion\") as built: X1SAR_W plays Synbios's 0x945 \"...We must certainly talk "
             "again...\", S1's tail (Dantares), his force leaving once, then Campbell's 0x946 and Grantack's 0x947 \"Though the "
             "purpose of this attack is perplexing...\", Medion's walk, the move to 49.16",
         cut=dict(name='S1_MEETING', next=0x96B, first=0x9B9, set=[0x432],
                  out="S1 43 (X1SARA3 cell 2) at the cutscene's start, before the guards' first line (C message 0x96B, not "
                      "shown): flag 0x432, then the move 43 -> 6.1",
                  into="S2 48 (X1SAR_W): the meeting (cell 10's event, at once) plays whole, from its first line (C 0x9B9)"),
         phase2="built (28 Nov 2026, the user's round 55; replaces round 36's (c)): Synbios's side leaves before the meeting, "
                "Medion's side (S2's version; with Leaders Speak on, Medion's silences take S1's lines) plays all of it, the "
                "guards stopping Synbios's party included"),
    dict(key='Campbell: I am not comfortable with social formalities', out='S2', move=(49, 50), line=0x8FD, lines_scene=48,
         entry=16, unchecked='scene 49 shares X1SAR_W\'s code and rows with 48; its warp section (the file\'s warp table: '
                             'scene 49, exit 16 -> 50.16) is not in the workbook',
         why='Saraband West District after the attack (49): at the Imperial HQ\'s door (cell 12, while flag 0x802 is clear) '
             'Campbell\'s 0x8FD "Please enter, Prince Medion", a fade to black, flag 0x802, then exit 16: the Syntesis and '
             'Uryudo scene (50.16)'),
    dict(key='Synbios exits central district and enters Republic District', out='S1', move=(51, 52),
         why='Central Saraband after battle B1 (51): exit 1 to East Saraband, the Republic district (52.3)'),
    dict(key='Uryudo: Great', out='S2', move=(50, 56), line=0x91E,
         why='Syntesis and Uryudo\'s scene (50, on entering while flag 0x803 is clear) ends with Uryudo\'s 0x91E "Great... '
             'Sounds like you\'re going to get me in trouble again", a fade to black and exit 1 to the Imperial HQ (56.1)'),
    dict(key='Synbios leaves Republic District HQ', out='S1', move=(53, 52),
         why='(13 Dec 2026, SY5 "A)": the Republic\'s command building, not the force\'s HQ) Saraband Indoors 1 (53, X1S_RM04): '
             'the council\'s cutscene on entering while flag 0x434 is clear (f_0605E91C, then flag 0x434; Masqurin\'s 0x851 in '
             'East Saraband sends the party there); exit 1 back to East Saraband (52.1) is the first way out after it'),
    dict(key='Garzel and Franz leave', out='S2', move=(56, 49), line=0x906, hold=(56, 1),   # (30 Nov 2026) S2 comes back to 56.1
         why='the Imperial HQ (56): the generals\' conversation (on entering, while flag 0x801 is clear) cut at the blackout '
             'after Arrawnt\'s 0x906 "Now that the Imperial force is on the move, victory awaits!" (s1st_fade_142A8): the '
             'move its end makes (exit 1 to Saraband West District, 49.12), made there',
         cut=dict(name='S2_GENERALS', next=0x9A1, first=0x9A1, clear=[0x801, 0x875],
                  out='S2 56 (X1S2SRM1) at the blackout after Arrawnt\'s 0x906 (C 0x9A0): the move 56 -> 49.12, flags 0x801 / '
                      '0x875 left for the conversation\'s end',
                  into='S2 56 again (switch "Synbios exits Saraband Bridge", 13 Dec 2026): the conversation run unseen to that '
                       'blackout, shown from there (the ticking 0x279, 180 frames, the generals re-posed, Mageron\'s 0x907, '
                       'C 0x9A1) to its end'),
         phase2='built (26 Nov 2026): the replan\'s cut; S2 resumes at the blackout, so the ticking (time passing) plays on '
                'its return'),
    dict(key='Synbios exits Saraband Bridge', out='S1', move=(54, 8),
         why='the Docking Pier\'s exit 2 to Balsamo East Plains, battle B3 (row 8); CAMPAIGN.md D. (13 Dec 2026) After the '
             'generals\' blackout: S2 comes back for the conversation\'s rest (Mageron\'s "I am concerned about Franz..."), '
             'battle B3 is played whole after it (SY1 "A)")'),
    dict(key='Medion leaves Imperial headquarters building', out='S2', move=(56, 49),
         why='the Imperial HQ (56) after the conversation (Fiderit\'s 0x93B "Please go now, Prince Medion", flag 0x801): exit 1 '
             'to Saraband West District (49.12)'),
    dict(key='Obright joins the force', out='S1', move=(58, HOLD_KEY), hold=(58, 2),
         unchecked='a cut scene\'s hold: the move only names the switch',
         why='(13 Dec 2026, SY4: "once Obright joins the force and the cutscene ends, then fade out before player gains control '
             'of Synbios. Then instead of fading back into Scn1 on the roof where we left, it fades back to Synbios outside of '
             'the house itself") Balsamo (58, X1BALSA): cell 15 on the roof (f_0605E0BC, while flags 0x408 and 0x402 are set '
             'and 0x403 clear) runs the cutscene f_0605EECC (Obright joins, X022 join 5) and sets flag 0x403; then a fade out '
             'and the move; S1 comes back at 58.2, the street door of the building under the roof (Balsamo Indoors 1, 59: its '
             'exit 1)',
         cut=dict(name='S1_OBRIGHT',
                  out='S1 58 (X1BALSA f_0605E0BC, cell 15) after the cutscene and flag 0x403: a fade out, the move 58 -> 255',
                  into='none: S2 resumes at 49.12 (Saraband West District after the HQ)')),
    dict(key='S2 Battle 2 post-scene ends', out='S2', move=(8, 62), line=0x924, lines_scene=7,
         why='battle B2 (row 8, Balsamo East Plains) won: its after-battle scene (X1BTL202 f_0605EDFC, C 0x9B8 on) ends with '
             'the soldier\'s 0x924 "Oh no! If the Medion and Synbios armies meet, General Crewart\'s plans will be ruined.", '
             'the blackout and flag 0x11A; exit 1 to Balsamo (62.1). (The line is X5BTL202\'s, the text battles 7 and 8 share: '
             'the workbook lists its unreached lines under battle 7.) S1 resumes outside the building where Obright joined '
             '(58.2, the previous switch\'s hold)'),
    dict(key='Synbios force exit B7 map', out='S1', move=(12, 70),
         why='battle B7 (row 12, Railhead North Plain) won: Railway Switching Point (70.1), S1\'s pre-battle scene; the plan '
             'plays Medion\'s pre-battle scene before it (transitions_flow_2026-11-22, switching point 1-3). (13 Dec 2026) S2 '
             'resumes at Dusty Village (77.1): SY2, the scout\'s report of the Railhead cargo hold (X5DUSTY 0x8EC / 0x8F9) now '
             'comes after S1\'s battle B6'),
    dict(key='Syntesis: We can barely hear them', out='S2', move=(83, 11), line=0x8F8,
         why='scene 83, Medion\'s pre-battle scene, cut after Syntesis\'s 0x8F8, then its own end\'s move to battle B5 '
             '(row 11)',
         cut=dict(name='S2_SWITCHPOINT', next=0x998, set=[0x809],
                  out='S2 83 (X1FED45 f_0605E610, entry 1) after Syntesis\'s 0x8F8 (C 0x997): the scene\'s own end (the '
                      'music and a 90-frame fade out, flag 0x809, exit 1: the move 83 -> 11.1)',
                  into='none: S1 resumes at its scene 70 from its start (phase 1)'),
         phase2='built (27 Nov 2026, transitions_flow_2026-11-22 1): Medion\'s pre-battle scene ends after Syntesis\'s '
                '"We can barely hear them from here. Let\'s get a little closer"; the confrontation duplicated from S1 '
                'and the three S2-only lines 0x911-0x913 dropped (an actual cut, the user 18 Nov)'),
]
# phase 2's line cuts the scene C knows (decomp/include/sync_cuts.h: SYNC_CUT_<name> = the switch's done index; a cut no
# switch of the table makes gets 255, which banks.h's bank_cut_out never arms). A cut has an out half (`next`: the
# leaving scene stops there and makes the switch's move), an in half (`first`: the entering scene runs unseen to that
# message), or both (then the campaign's mark carries the in half's due, bank_cut_out / bank_cut_in); one half alone needs
# no mark (bank_cut_next: S2_SWITCHPOINT's out half, then S1 from its resume point; S2_POSTBATTLE's in half, the switch's
# entry into S2 after S1's whole scene)
# (22 Dec 2026, wfp1) the waterfall's cuts in the owner's new order: S2_PARTA (W2, part A's first half) and S1_EDMUND (W3,
# the ambush after Edmund's 0x872) in place of S1_FLANKED, S2_PARTC and S1_BRIDGE (part C and the bridge scene have no cut)
CUTS = ('S1_MEETING', 'S2_GENERALS', 'S2_SWITCHPOINT', 'S2_POSTBATTLE', 'S2_PARTA', 'S1_EDMUND', 'S1_CHAPTER',
        'S2_PARTD', 'S1_B3', 'S2_GENERALS2', 'S1_OBRIGHT')
CUTS_H = os.path.join(ROOT, 'decomp', 'include', 'sync_cuts.h')
# (27 Nov 2026, sync5) the waterfall's retry (the user, round 45 "b)": a resumed waterfall battle lost plays "The whole
# waterfall again from the first cut (both battles and their switches)"): the switches from FALL_FIRST's (S1's cut at
# "flanked") to FALL_LAST's (S1 after its chapter end) are its group. The losing battle's defeat hook (X1BTL115 slot 10, X1BTL210
# slot 10: decomp/include/sync_fall.h) clears their done bits, the records and the arming byte, sets S2's resume point back
# to the group's first entry into S2 (102.1) and the cut mark that makes X1EV210 clear part A-C's flags there, and heals
# the waiting force. S1's loss (B15 resumed) retries by S1's own way back to the battle; S2's (B10 resumed) needs a switch to
# S1, the retry switch RETRY below: its move is B10's defeat exit, it is armed by the defeat hook alone (its `after` a bit
# no switch sets, FALL_ARM; its own done bit cleared by the hook), and it is kept out of the chain (the JSON's `retry`)
FALL_FIRST, FALL_LAST = 'Dantares: The gods', '(the waterfall: S1 after its chapter end)'
# (28 Nov 2026, sync6; the user, round 48 WF4 "B)": "No: keep battle 10 won and retry only battle 15's parts") the switch of
# battle B10's win: a B15 lost after it (in its third part) keeps it: sync_fall.h clears no done bit then (no cut armed: B15
# is fought whole, scene 97's cut and S2's part D follow as in the waterfall), only the records, and keeps S2's resume point
# (22 Dec 2026, wfp1) in the new order: the end E1 (B10 won while B15 waits), whose done bit E1' shares
FALL_WON = '(the waterfall: S2 battle B10 won first)'
# (22 Dec 2026, wfp3: the owner's WO3 "B)", answers_123.md: "a leader falls while both battles are on -> both battles start
# again from the start of the alternation, both forces healed") the retry retargeted: no done bit is cleared; Synbios's battle
# comes back from the restart copy (split.h SPLIT_RST: B15 right after the ambush's tail), Medion's from its start (16.0,
# the hold below, W4's target); the restart's mark is the retry's own (SYNC_FALL_RETRY + 1), which B15's slot 16 takes
RETRY = dict(key='(the waterfall: S2 battle B10 lost after it was resumed)', out='S2', move=(16, 93), into='S1', hold=(16, 0),
             why='S2 battle B10 lost while both battles are on (switch 27 done, neither end; the owner\'s WO3 B): its defeat '
                 'exit 2 to Rhineside Church (93.1) goes to S1 instead, at its resume point (20.1: battle B15 from the restart '
                 'copy, right after the ambush\'s tail), and S2 comes back at 16.0 (battle B10 from its start) at B15\'s first '
                 'round end; armed by X1BTL210\'s defeat hook only')
# (22 Dec 2026, wfp3: the owner's WO9 "A)") an old save's (R7, or R8 before its switch 24) Medion's pre-battle scene shown whole
# after the ambush: a done bit no switch has (past the alternation's, below the chapters'), which B15's slot 16 sets with W1 and
# W2 at such a save's battle and X1EV210's part A takes (sync_cuts.h SYNC_OLD_PARTA)
OLD_PARTA_BIT = 63
# (22 Dec 2026, wfp1; the spec's step 13, "the end in either order") the waterfall's ends, out of the chain: the battle won
# first ends the waterfall's two-battle stretch. E1 (B10 won first: S2 16 -> 103 into S1 at its resume point, B15 from its
# record) and E1' (B15 won first: S1 20 -> 97 into S2 at its resume point, 16.0: B10) share one done bit (END_BIT), so the
# one that fires disarms the other; E2' (B10 won after B15: S2 16 -> 103 into S1 at 97.1) is armed by that bit, its own the
# next. Each is armed only once W4 (ENDS_AFTER) has fired. Phase 1 has no round-end alternation: after W4 S1 plays B15 to
# its end, so only E1' then E2' are reached (E1 needs phase 2). The bits are past the table, the retry and the merge (and
# past sync-leader-fall's 56-58)
ENDS_AFTER = '(the waterfall: S2 into battle B10)'
END_BIT = 59
ENDS = [
    dict(key='(the waterfall: S2 battle B10 won first)', name='E1', out='S2', move=(16, 103), into='S1', done=END_BIT,
         why='S2 battle B10 won while S1\'s B15 waits in its record (phase 2: the alternation; the spec\'s step 13): its exit '
             '1 to scene 103 goes to S1 instead, at its resume point (20.1: B15 from its record, played to its end with no '
             'switch); S2 resumes at 103.1 (passed over in the Synchronology, then part D) after scene 97\'s cut (switch 28). '
             'Today\'s switch 27 of the old order'),
    dict(key='(the waterfall: S1 battle B15 won first)', name='E1\'', out='S1', move=(20, 97), into='S2', done=END_BIT,
         why='S1 battle B15 won before B10 (the only end phase 1 reaches: no alternation, S1 plays B15 to its end after '
             'W4): its exit 1 to scene 97 "Over the border" goes to S2 instead, at its resume point (16.0: battle B10 from '
             'its start, part B and part C as the Synchronology plays them); S1 is left at 97.1 (scene 97 not played)'),
    dict(key='(the waterfall: S2 battle B10 won after B15)', name='E2\'', out='S2', move=(16, 103), into='S1', done=END_BIT + 1,
         after_bit=END_BIT,
         why='S2 battle B10 won after E1\': its exit 1 to scene 103 goes to S1 instead, at its resume point (97.1: scene 97 '
             'to its cut before S1\'s chapter end, switch 28); S2 resumes at 103.1'),
]
# (22 Dec 2026, wfp2: the waterfall's phase 2; the owner's order, "from this point, alternate between S1 and S2 at the end of
# every round"; the spec's step 9) the alternation: two switches out of the chain, one out of each battle at its round's end
# (X007's x007_split_alt (X039's x039_split_alt until 22 Dec 2026), at `loop:` with the turn list done, moves to scene HOLD_KEY with the record armed:
# X007 ends the battle, 61, and keeps it), into the other bank at its resume point, the leaving bank held at its battle
# (BANK_TR_HOLD: it comes back from its record at the next round's start). Armed once W4 (ENDS_AFTER) has fired, like the ends;
# X039 clears both done bits (one byte: ALT_BYTE) before each move, so each fires every round; once one battle is won
# (END_BIT, E1 or E1') X039 makes no move and the other battle plays alone to its end. `battle`: the battle's id (game state
# +0x18's low byte, the record's +4), which X039 tests with the bank
ALT_BITS = (61, 62)
ALTS = [
    dict(key='(the waterfall: S1 battle B15 at a round\'s end)', name='A1', out='S1', move=(20, HOLD_KEY), into='S2',
         done=ALT_BITS[0], hold=(20, 1), battle=0x0F, unchecked='a split battle\'s round-end cut: the move only names the switch',
         why='S1 battle B15 (row 20) at the end of a round while B10 has not been won (W4 done, END_BIT not): B15 waits in its '
             'record (taken at the round\'s end: the next round\'s turn order is made at its resume), S2 at its resume point '
             '(16.0 after W4: B10 fresh, its intro first; later 16.0 held: B10 from its record); S1 held at 20.1'),
    dict(key='(the waterfall: S2 battle B10 at a round\'s end)', name='A2', out='S2', move=(16, HOLD_KEY), into='S1',
         done=ALT_BITS[1], hold=(16, 0), battle=0x32, unchecked='a split battle\'s round-end cut: the move only names the switch',
         why='S2 battle B10 (row 16) at the end of a round while B15 has not been won: B10 waits in its record (in the second '
             'place while B15\'s is in the home; X039 moves it to the home as B15\'s is applied), S1 at its resume point (20.1, '
             'held: B15 from its record); S2 held at 16.0'),
]
CHRONO_OPENING = [
    dict(key='Synbios enters Imperial district', out='S1', move=(41, 43),
         why='Central Saraband\'s exit 2 to West Saraband, the Imperial district (43.1); CAMPAIGN.md B'),
    dict(key='Medion approaches soldiers', out='S2', move=(48, 49), unchecked='its scene change is computed (exit 16)', entry=16,
         why='X1SAR_W sets flag 0x800 and changes to 49.16 after Medion is turned away at the command centre; CAMPAIGN.md C',
         phase2='the hand-over is after Grantack\'s "We should return to the Imperial headquarters" (the scene plays whole)'),
    dict(key='Synbios leaves Saraband Bridge', out='S1', move=(54, 8),
         why='the Docking Pier\'s exit 2 to Balsamo East Plains, battle B3 (row 8); CAMPAIGN.md D'),
    dict(key='Medion leaves Saraband Imperial District', out='S2', move=(51, 49),
         why='the West HQ\'s exit 1 to Saraband West District (49.13), after the generals\' conversation; CAMPAIGN.md E'),
]
# (13 Dec 2026) the chrono sheet's hand-overs from "Medion enters Dusty" to the switching point, which the revised table
# replaces: --chrono-opening only (their anchors and the switching point's switches as phase 1-2 had them)
CHRONO_SHEET = [
    dict(key='Synbios leaves Railhead', out='S1', move=(102, 12),
         why='Railhead\'s exit 1 to Railhead North Plain, battle B7 (row 12), while flag 0x387 is clear'),
    dict(key='Medion exits mountain pass', out='S2', move=(10, 83),
         why='battle B4 (row 10, Dusty Mountain Trail) won: the Switching Point (83.1)',
         phase2='the switching point (transitions_flow_2026-11-22): the plan starts with S2 scene 83 up to Syntesis\'s '
                '"We can barely hear them..."; phase 1 plays 83 whole after S1\'s battle B7 (below)'),
]
# the replan's battle steps ("B3" in a scenario's column): that scenario's battle row (the chrono's numbering, checked
# against the workbook's Battle rows): S1's B1-B15 rows 6-20, S2's B1-B10 rows 7-16
REPLAN_BATTLES = {'S1': {n: n + 5 for n in range(1, 16)}, 'S2': {n: n + 6 for n in range(1, 11)}}


def read_replan(path):
    """the replan's rows as the workbook's: Step (with its battle), Hand-over and Note rows; Join Lvl / Force Limit / Time
    kept on the steps (the Time column, 13 Dec 2026, also on a hand-over). The columns by the header's names (Scn1 first of
    the scenarios' three; the table of 25 Nov has no Time). -> [dict]"""
    import csv
    rows = list(csv.reader(open(path, encoding='utf-8-sig', newline=''), delimiter='\t'))
    head = [norm(c) for c in rows[0]]
    s0 = head.index('Scn1') if 'Scn1' in head else 3
    tcol = head.index('Time') if 'Time' in head else None
    out = []
    for i, r in enumerate(rows[2:], start=3):
        r = r + [''] * (s0 + 3 - len(r))
        cells = [(c, norm(t)) for c, t in enumerate(r[s0:s0 + 3]) if norm(t)]
        if not cells: continue
        col, text = cells[0]
        dest, join, limit = norm(r[0]), norm(r[1]), norm(r[2])
        time_ = norm(r[tcol]) if tcol is not None else ''
        sync = bool(re.match(r'SYNC BATTLE\b', dest, re.I))   # "SYNC BATTLE" (or "SYNC BATTLE 1"): a sync battle's step
        m = re.match(r'^[<>](.*)[<>]$', text)                # (one row opens with < and closes with >)
        ch = re.fullmatch(r'chapter (start|end)', dest, re.I)
        if ch:                                          # (rev4) a chapter's start or end: its number in the Join Lvl column
            if col != 0 or not join.isdigit(): sys.exit(f'switch_table: replan row {i}: a chapter row\'s number {join!r} / column {col}')
            out.append(dict(r=f'replan row {i}', type='Chapter', kind=ch.group(1).lower(), n=int(join), text=text,
                            title=re.sub(r'^Chapter \d+ (Start|End)\s*[-:]?\s*', '', text).strip().strip('"')))
        elif m:
            if sync or not re.fullmatch(r'\d?', dest): sys.exit(f'switch_table: replan row {i}: a hand-over\'s Destination {dest!r}')
            out.append(dict(r=f'replan row {i}', type='Hand-over', dest=dest, text=m.group(1).strip(), time=time_))
        elif re.match(r'Scn\d .*banner', text, re.I):
            out.append(dict(r=f'replan row {i}', type='Note', text=f'the replan: {text}', banner=text, dest=dest))
        else:
            disc = f'S{col + 1}'
            if not sync and dest and dest != str(col + 1):  # (a step's Destination: its own scenario, the switch into it)
                sys.exit(f'switch_table: replan row {i}: Destination {dest} on a step of {disc}')
            b = re.fullmatch(r'B(\d+)', text)
            out.append(dict(r=f'replan row {i}', type='Step', disc=disc, name=text + (' [sync battle]' if sync else ''),
                            join=join, limit=limit, time=time_,
                            text=f'Scenario {col + 1} ({LEADER[disc]}): {text}' + (' [sync battle]' if sync else ''),
                            battle=REPLAN_BATTLES[disc][int(b.group(1))] if b else None))
    for j, x in enumerate(out):                         # a hand-over's scenario: its Destination, else the next step's
        if x['type'] == 'Hand-over':
            nxt = next((y['disc'] for y in out[j + 1:] if y['type'] == 'Step'), None)
            x['into'] = f'S{x["dest"]}' if x['dest'] else nxt
            x['inferred'] = not x['dest']
            if x['into'] != nxt: sys.exit(f'switch_table: replan {x["r"]}: to {x["into"]}, but the next step is {nxt}\'s')
            x['text'] = f'HAND-OVER to Scenario {x["into"][1]}: {x["text"]}'
    return out


# the plan's switches that are no hand-over row of the chrono sheet: (after the anchor whose key ..., the switch); with
# `at_step` (13 Dec 2026) not right after the anchor but after the replan's step whose label starts so (the sync battle's
# two battles: each won where its step is, so the stretches hold their own steps)
EXTRA = {
    # (27 Nov 2026, phase 3; 22 Dec 2026, wfp1: the owner's new order) the waterfall's switches after the first (W1, S1's
    # move into battle B15, the anchor 'Dantares: The gods')
    'Dantares: The gods': [
        # (22 Dec 2026, wfp1) W2-W4 of the owner's new order (the spec's steps 2-7; answers_123.md)
        dict(key='(the waterfall: S2 part A to Medion\'s silence)', out='S2', move=(102, HOLD_KEY), line=0x8D2, hold=(102, 1),
             unchecked='a held scene\'s cut: the move only names the switch',
             why='W2 (the spec\'s steps 2-3): S2 scene 102 part A (X1EV210 f_0605E134), Medion\'s pre-battle scene, from Zero\'s '
                 '0x8CC to Medion\'s 0x8D2 ". . . . . . .!" and its 16-frame wait, Edmund (actor 0x4D) not in it and Zero\'s '
                 '0x8D0 left out (the counter kept); cut before Synbios is placed: S1 then plays battle B15 from its start '
                 '(20.1, its pre-battle scene whole) to the ambush; S2 comes back to part A (hold 102.1)',
             cut=dict(name='S2_PARTA', next=0x96D, first=0x96D,
                      out='S2 102 part A (X1EV210 f_0605E134) after Medion\'s 0x8D2 (C 0x96C) and its 16-frame wait, before '
                          'Synbios is placed: a fade to black, the move (flag 0x854 and the exit left for the return)',
                      into='S2 102.1 part A again after switch 26 (W3): unseen from its start to the cut point (the mark of '
                           'S1_EDMUND tells it), then a fade in: Synbios placed and walking in, Zero\'s 0x8D3 (C 0x96D) to '
                           'Campbell\'s 0x8E2, then part A\'s own exit into battle B10 (switch 27, W4)')),
        dict(key='(the waterfall: S1 after Edmund\'s "To arms")', out='S1', move=(20, HOLD_KEY), line=0x872, hold=(20, 1),
             battles=(20,), unchecked='a split battle\'s cut (phase 3): the move only names the switch',
             why='W3 (the spec\'s step 4): S1 battle B15 (row 20) from its start; the reinforcements (slot 17) bring the ambush '
                 '(X1BTL115 f_0605E7D4) from Garzel\'s 0x85F through the surrender question to Edmund\'s 0x872 "If you won\'t '
                 'listen to reason, you leave me no choice. To arms, my men! Advance on the enemy!", cut there: the battle '
                 'waits in its continuation record (split.h), S1 comes back to it (hold 20.1)',
             cut=dict(name='S1_EDMUND', next=0x9A8, first=0x9A8,
                      out='S1 20 (X1BTL115 f_0605E7D4, the ambush) after Edmund\'s 0x872 (C 0x9A7): a fade to black, the record '
                          'armed: X007 ends the battle (61) and keeps it; the mark set (the tail due)',
                      into='S1 20.1 after switch 27 (W4): B15 from its record; before the waiting unit\'s turn the ambush\'s '
                           'tail from Dantares\'s 0x873 (C 0x9A8) to Benetram\'s 0x881 (C 0x9B6), shown, then the arrived '
                           'units 0x94-0x99 walk to their places; S2\'s part A second half knows itself by this mark')),
        dict(key=ENDS_AFTER, out='S2', move=(102, 16),
             why='W4 (the spec\'s steps 6-7): S2 scene 102 part A\'s second half ends with its own exit 1 into battle B10 '
                 '(16.0, flag 0x854 set; the spec says 16.1: the workbook and the dispatcher give entry 0): S1 instead, at its resume point (20.1, held: B15 from its record, the ambush\'s '
                 'tail first); S2 is left at 16.0 (B10 not begun: it starts fresh when S2 comes back). Phase 1 (no '
                 'alternation): S1 plays B15 to its end (the bridge scene whole on Synbios\'s own trigger, no cut), then the '
                 'end E1\' (B15 won first), B10 whole in S2, E2\''),
        # (27 Nov 2026, sync5) the chapter ends in the user's order (20 Nov: "Once Synbios' scene blacks out, then Medion's
        # post-battle scene plays, then Synbios chapter end plays, then Medion's, the heal affects both, the save appears
        # from Medion's perspective only, then we continue with Medion to Stump"): each scenario's chapter end plays in its
        # own bank (its text, card and jingle), so S1's comes back once for it (switches 28-30, one switch before)
        dict(key='(the waterfall: S1 after Over the border)', out='S1', move=(97, HOLD_KEY), line=0x8AB, hold=(97, 1),
             after_as='Dantares: The gods',
             unchecked='a held scene\'s cut: the move only names the switch',
             why='S1 at scene 97 "Over the border" (X1END3), after battle B15 won (by its exit, or by E2\' after B10 won '
                 'second), to its blackout after Kahn\'s 0x8AB, before S1\'s chapter end (the spec\'s step 14; WO8 "A)": as '
                 'today); S1 comes back to 97 for its chapter end (hold 97.1). (28 Nov 2026) Armed from the waterfall\'s first '
                 'switch on (after_as; the user, round 48 WF2 "B) for now": the fallback also plays S1\'s chapter end after '
                 'Medion\'s scene, one save, as Medion): a battle B15 won before W1 (an old waterfall\'s save, WO9; WO7 is not '
                 'handled) cuts scene 97 here too, and S2 enters at its resume point (102.1: part A, battle B10 whole, part D, '
                 'the waterfall\'s switches 29-30 after)',
             cut=dict(name='S1_CHAPTER', next=0x9E1,
                      out='S1 97 (X1END3 f_0605E5B8) at the blackout after Kahn\'s 0x8AB (C 0x9E0), before S1\'s chapter end '
                          '(flags 0x113 / 0x10F, the summary 0x8AC-0x8AE, the chapter-3 card): the move',
                      into='S1 97.1 again after switch 29: the chapter end alone (both cutscenes passed over), S1\'s force '
                           'healed as flag 0x119 would heal it, no save offer (the user: "the save appears from Medion\'s '
                           'perspective only"), then its exit 1 to Aspia HQ (switch 30)'),
             phase2='built (27 Nov 2026): scene 97 cut before S1\'s chapter end, which plays after S2\'s part D'),
        dict(key='(the waterfall: S2 after part D)', out='S2', move=(102, HOLD_KEY), line=0x93D, hold=(102, 1),
             unchecked='a held scene\'s cut: the move only names the switch',
             why='S2 at 103.1: scene 103 passed over (its force changes made), then scene 102 part D (X1EV210 f_0605F7C8: '
                 'from Uryudo\'s 0x933 "Once the Synbios army crosses that suspension bridge..." to Campbell\'s 0x93D, the '
                 'walk-off and its blackout), cut before S2\'s chapter end (step 16); S2 comes back to part D for it (hold 102.1)',
             cut=dict(name='S2_PARTD', next=0x9D8, first=0x9D8,
                      out='S2 102 part D (X1EV210 f_0605F7C8) at the blackout after Campbell\'s 0x93D (C 0x9D7), before S2\'s '
                          'chapter end: the move and the mark (flag 0x858 and the exit left for the return)',
                      into='S2 102.1 again after switch 30: part D\'s chapter end alone (flags 0x113 / 0x10F, the summary '
                           '0x93E (C 0x9D8), the chapter-2 card, flag 0x119: the heal and the save offer as Medion, flag '
                           '0x859), then its exit 2 to Stump Village Entrance (105.1)')),
        dict(key='(the waterfall: S1 after its chapter end)', out='S1', move=(97, 128),
             why='S1 97.1 after switch 29: S1\'s chapter end (step 17), then its exit 1 to Aspia HQ (128.1), S1\'s resume point; '
                 'S2 resumes at part D\'s chapter end. (28 Nov 2026) In the chain again: the fallback (a battle B15 won before '
                 'its ambush; the user, round 45 "a)", round 48 WF2 "B)") takes switch 28 early instead, so this move always '
                 'follows switch 29'),
    ],
    # (13 Dec 2026) the revised table's sync battle (rows "SYNC BATTLE 1": S1's B8, then S2's B5, each whole, as built)
    'Syntesis: We can barely hear them': [
        dict(key='(the switching point: S1 battle B8 won)', out='S1', move=(13, 71), at_step='S1 B8 [sync battle]',
             why='battle B8 (row 13) won: S1\'s post-battle scene 71 (switching point 4-5)'),
        dict(key='(the switching point: S2 battle B5 won)', out='S2', move=(11, 83), at_step='S2 B5 [sync battle]',
             why='battle B5 (row 11) won: Medion\'s post-battle scene 83 entry 2 (switching point 6-7)'),
    ],
}
# (13 Dec 2026) --chrono-opening: the switching point as the chrono sheet's hand-over "Medion exits mountain pass" had it
CHRONO_EXTRA = {
    'Medion exits mountain pass': [
        dict(key='(the switching point: S1 before its pre-battle scene)', out='S1', move=(12, 70),
             why='battle B7 (row 12, Railhead North Plain) won: Railway Switching Point (70.1), S1\'s pre-battle scene; the '
                 'plan plays Medion\'s pre-battle scene before it (transitions_flow_2026-11-22, switching point 1-3)'),
        dict(key='(the switching point: S2 into battle B5)', out='S2', move=(83, 11), line=0x8F8,  # (the revised table's anchor)
             why='scene 83, Medion\'s pre-battle scene, cut after Syntesis\'s 0x8F8, then its own end\'s move to battle B5 '
                 '(row 11)',
             cut=dict(name='S2_SWITCHPOINT', next=0x998, set=[0x809],
                      out='S2 83 (X1FED45 f_0605E610, entry 1) after Syntesis\'s 0x8F8 (C 0x997): the scene\'s own end (the '
                          'music and a 90-frame fade out, flag 0x809, exit 1: the move 83 -> 11.1)',
                      into='none: S1 resumes at its scene 70 from its start (phase 1)'),
             phase2='built (27 Nov 2026, transitions_flow_2026-11-22 1): Medion\'s pre-battle scene ends after Syntesis\'s '
                    '"We can barely hear them from here. Let\'s get a little closer"; the confrontation duplicated from S1 '
                    'and the three S2-only lines 0x911-0x913 dropped (an actual cut, the user 18 Nov)'),
        dict(key='(the switching point: S1 battle B8 won)', out='S1', move=(13, 71),
             why='battle B8 (row 13) won: S1\'s post-battle scene 71 (switching point 4-5)'),
        dict(key='(the switching point: S2 battle B5 won)', out='S2', move=(11, 83),
             why='battle B5 (row 11) won: Medion\'s post-battle scene 83 entry 2 (switching point 6-7)'),
    ],
}
# a scenario change between two steps with no hand-over row (the endings): the move that ends the outgoing stretch
STEP_PAIRS = {
    ('S1', 'Ending', 'S2', 'B28'): dict(key='(S1\'s ending, then S2)', out='S1', move=(122, 4),
        why='S1\'s ending: Aspia Castle Moat (122) -> the ending film (5) -> Aspia Roof (125) -> 122, then exit 6 to the '
            'room after the ending (4.3, X1DREAM: the COMPLETE save and "Will you continue?", which the switch skips)',
        q='the decision "only S3\'s ending film in the Synchronology": S1\'s ending scene 5 plays no film (its clip table is cut, as built)'),
    ('S2', 'Ending', 'S3', 'Aspia'): dict(key='(S2\'s ending, then S3)', out='S2', move=(194, 4),
        why='S2\'s ending: battle B29 (row 35) won -> 191 -> 192 -> 193 -> the ending film (6) -> the Epilogue (194), then the '
            'room after the ending (4.9, X1DREAM), which the switch skips',
        q='as S1\'s: S2\'s ending (scene 6) plays no film (clip table cut, banks_build.end_table_cut_s2, 4 Dec); S2\'s "B30" of the chrono (battle 36, the Ruins) is not on '
          'the story\'s way and is not played'),
}
OFF_WAY = {('S1', 35), ('S2', 36)}                   # the chrono's S1 and S2 "B30" (NOT_PLAYED): no stretch's battle
NOT_PLAYED = ('the chrono\'s three-front final battle (S1 BX, S2 BX, S3 B30 as one sync battle): the BX battles are new '
              'battles not built; phase 1 plays S3\'s B30 and B31 as S3 does', 'S1\'s "B30" of the chrono (battle 35, unused '
              'battles of S1\'s disc) and S2\'s (battle 36): not on the story\'s way')


def norm(t):
    return re.sub(r'\s+', ' ', str(t or '').replace('…', '...')).strip()


def read_book(path):
    """the workbook's rows that matter, in order: steps, hand-overs, notes, scenes and battles, their scene changes, exits,
    lines and flag rows: [dict]"""
    from openpyxl import load_workbook
    ws = load_workbook(path, read_only=True)['Chrono screenplay']
    keep = {'Step', 'Hand-over', 'Note', 'Scene', 'Battle', 'Transition', 'Line', 'Section'}
    out = []
    for i, r in enumerate(ws.iter_rows(min_row=2, values_only=True), start=2):
        t = r[1]
        if t in keep or r[16]:
            out.append(dict(r=i, type=t, place=r[0], who=r[2], text=norm(r[3]), id=r[6], disc=r[7], scene=r[8],
                            event=r[9], call=r[10], msg=r[13], flags=r[16], target=r[17], src=r[22]))
    return out


def blocks_of(rows):
    """{(disc, scene): [rows]}: each scene's or battle's rows (a scene shows once, at its first visit)"""
    out, cur = collections.defaultdict(list), None
    for x in rows:
        if x['type'] in ('Scene', 'Battle'):
            cur = (x['disc'], x['scene'])
        elif x['type'] in ('Step', 'Hand-over', 'Section', 'Note'):
            cur = None
            continue
        if cur: out[cur].append(x)
    return out


def targets(x):
    """a scene change's or exit's targets [(scene, entry)]"""
    return [(int(a), int(b)) for a, b in re.findall(r'(\d+)\.(\d+)', str(x['target'] or ''))]


def check(a, blocks):
    """the anchor's move against the workbook: (the entry the move asks for, the evidence rows); exits on a failure"""
    out, frm, to = a['out'], a['move'][0], a['move'][1]
    rows = blocks.get((out, frm))
    if not rows: sys.exit(f'switch_table: {a["key"]}: no scene {out} {frm} in the workbook')
    head = rows[0]
    ev = [f'{out} {"battle" if head["type"] == "Battle" else "scene"} {frm}: {head["place"]}']
    if a.get('line') is not None:
        lb = blocks.get((out, a.get('lines_scene', frm)), [])
        hit = [x for x in lb if x['type'] == 'Line' and x['msg'] and int(str(x['msg']), 16) == a['line']]
        if not hit: sys.exit(f'switch_table: {a["key"]}: message {a["line"]:#x} is not in {out} {a.get("lines_scene", frm)}\'s rows')
        ev.append(f'line {a["line"]:#x} ({hit[0]["event"]}): {hit[0]["who"] or "(no one)"}')
    entry = None
    if to == ANY:
        ev.append('any move out of it: ' + ', '.join(sorted({f'{s}.{e}' for x in rows if x['type'] == 'Transition'
                                                            for s, e in targets(x)})))
    elif a.get('unchecked'):
        ev.append(f'not in the workbook ({a["unchecked"]})')
        entry = a.get('entry')
    else:
        hits = [(x, e) for x in rows if x['type'] == 'Transition' for s, e in targets(x) if s == to]
        if not hits: sys.exit(f'switch_table: {a["key"]}: {out} {frm} has no scene change or exit to {to}')
        entry = hits[0][1]
        ev.append(f'workbook row {hits[0][0]["r"]}: {hits[0][0]["text"][:110]}')
    return entry, ev


# docs/CAMPAIGN.md "Shared story outcomes" (from every flag call of the four discs' scene files): flag -> the scenario that
# sets it. The workbook misses some writers (code it shows as raw memory writes or in battle slots), so these are added
CAMPAIGN_SHARED = {0x405: 'S1', 0x412: 'S1', 0x413: 'S1', 0x420: 'S1', 0x421: 'S1', 0x422: 'S1', 0x423: 'S1', 0x424: 'S1',
                   0x425: 'S1', 0x426: 'S1', 0x427: 'S1', 0x42A: 'S1', 0x42E: 'S1', 0x45E: None, 0x461: None, 0x462: None,
                   0x463: 'S1', 0x46D: 'S1', 0x46F: 'S1', 0x489: 'S1', 0x518: None, 0x52D: 'S1', 0x81B: 'S2',
                   0x831: 'S2', 0x859: 'S2', 0x88A: 'S2', 0x88B: 'S2', 0x88C: 'S2', 0x88D: 'S2', 0x88E: 'S2', 0x8F2: 'S2',
                   0x8F3: 'S2', 0x944: 'S2'}
ORDER = {'S1': 1, 'S2': 2, 'S3': 3}


def shared_flags(rows):
    """the story flags (0x400-0xFFF) one scenario sets or clears and a later one reads (docs/CAMPAIGN.md "Shared story
    outcomes": each has one owner; the originals pass them on by their imports): the workbook's (the questionnaires and
    imports, X1DREAM, left out) and CAMPAIGN.md's, less any flag two scenarios write (its meaning may differ: 0x46F, set by
    S1 and by S2's HQ talk). -> (the list, {flag: (writers, readers)})"""
    wr, rd = collections.defaultdict(set), collections.defaultdict(set)
    for x in rows:
        if not x['flags'] or x['disc'] not in BANK or ':X1DREAM:' in str(x['id']): continue
        ids = [int(f, 16) for f in re.findall(r'0x[0-9A-Fa-f]+', str(x['flags']))]
        write = x['type'] == 'Direction' or str(x['call']) in ('x002_flag_set', 'x002_flag_clear')
        for f in ids:
            if 0x400 <= f <= 0xFFF: (wr if write else rd)[f].add(x['disc'])
    for f, s in CAMPAIGN_SHARED.items():
        if s: wr[f].add(s)
    out = set(f for f in wr if len(wr[f]) == 1 and any(ORDER[r] > ORDER[min(wr[f])] for r in rd[f]))
    out |= set(f for f in CAMPAIGN_SHARED if len(wr[f]) <= 1)
    return sorted(out), {f: (sorted(wr[f]), sorted(rd[f])) for f in out | set(CAMPAIGN_SHARED)}


def build(rows, replan=None):
    """replan: read_replan's rows, which replace the sheet's steps and hand-overs up to its hand-over REPLAN_UNTIL"""
    blocks = blocks_of(rows)
    order = [x for x in rows if x['type'] in ('Step', 'Hand-over', 'Note')]
    anchors = ANCHORS + (REPLAN_ANCHORS if replan else CHRONO_OPENING + CHRONO_SHEET)
    extra = EXTRA if replan else dict(EXTRA, **CHRONO_EXTRA)
    if replan:
        end = next(i for i, x in enumerate(order) if x['type'] == 'Hand-over' and REPLAN_UNTIL in x['text'])
        rend = next(i for i, x in enumerate(replan) if x['type'] == 'Hand-over' and REPLAN_UNTIL in x['text'])
        tail_sheet = [x['text'] for x in order[end + 1:end + 1 + len(replan) - rend - 1]]
        tail_plan = [x['text'] for x in replan[rend + 1:]]
        if tail_sheet != tail_plan:
            sys.exit(f'switch_table: the replan\'s steps after "{REPLAN_UNTIL}" {tail_plan} are not the sheet\'s {tail_sheet}')
        for x in replan:                                 # the replan's battles are the workbook's
            if x.get('battle') and (x['disc'], x['battle']) not in blocks:
                sys.exit(f'switch_table: replan {x["r"]}: no battle {x["disc"]} {x["battle"]} in the workbook')
        tail = [dict(x, join=y.get('join'), limit=y.get('limit'), time=y.get('time'))
                for x, y in zip(order[end + 1:], replan[rend + 1:])]
        order = replan[:rend + 1] + tail + order[end + 1 + len(tail):]
    used, out, notes = set(), [], []
    cur, prev_step = None, None
    pending_notes = []

    def add(a, why_from=None, time_at=None):
        entry, ev = check(a, blocks)
        # (22 Dec 2026, wfp1) a stretch's battles: `not_battles` leaves some to a later switch (W1: battle B15 is fought after
        # it), `battles` names them for a switch with no steps of its own (W3: B15)
        bt = [b for d, b in battles_since if d == a['out'] and (d, b) not in OFF_WAY and b not in a.get('not_battles', ())]
        if a.get('battles') is not None: bt = list(a['battles'])
        sw = dict(seq=len(out), out=a['out'], frm=a['move'][0], to=a['move'][1], entry=entry, key=a['key'], why=a['why'],
                  evidence=ev, phase2=a.get('phase2'), phase3=a.get('phase3'), q=a.get('q'), handover=why_from,
                  cut=a.get('cut'), into_at=a.get('into_at'), hold=a.get('hold'), after_as=a.get('after_as'),
                  steps=list(steps_since),
                  notes=list(pending_notes),
                  join=[int(j) for j in joins_since if str(j).isdigit()],
                  times=list(times_since), time_at=time_at,
                  battles=bt)
        out.append(sw)
        steps_since.clear(); pending_notes.clear(); battles_since.clear(); joins_since.clear(); times_since.clear()

    # a battle step's battle: the first Battle row of its scenario after the step (the sheet puts it right after)
    step_battle, last_step = {}, None
    for x in rows:
        if x['type'] == 'Step': last_step = x
        elif x['type'] in ('Hand-over', 'Section'): last_step = None
        elif x['type'] == 'Battle' and last_step is not None and re.search(r': B\d+', last_step['text']) \
                and x['disc'] == 'S' + re.match(r'Scenario (\d)', last_step['text']).group(1):
            step_battle.setdefault(last_step['r'], x['scene']); last_step = None
    steps_since, battles_since, joins_since, times_since = [], [], [], []
    live = None                                          # the scenario playing (the replan's folded steps)
    at_steps = []                                        # (13 Dec 2026) EXTRA switches waiting for their step (at_step)

    def matches(body, keys):
        """the hand-over's text starts with one of the anchor's keys (as written, or without its double quotes)"""
        return any(t.startswith(k) for t in (body, body.replace('"', '')) for k in keys)

    chapters, last_ho = [], None                         # (rev4) the chapter rows: (row, the switch of the hand-over before it)
    for xi, x in enumerate(order):
        if x['type'] == 'Chapter':
            prev = next((y for y in reversed(order[:xi]) if y['type'] != 'Chapter'), None)
            if x['kind'] == 'end' and (prev is None or prev['type'] != 'Hand-over' or last_ho is None):
                sys.exit(f'switch_table: {x["r"]}: a chapter end not right after a hand-over')
            if x['kind'] == 'start' and prev is not None and not (order[xi - 1]['type'] == 'Chapter'
                                                                  and order[xi - 1]['kind'] == 'end'
                                                                  and order[xi - 1]['n'] == x['n'] - 1):
                sys.exit(f'switch_table: {x["r"]}: a chapter start neither first nor right after the previous chapter\'s end')
            chapters.append((x, None if prev is None else last_ho))
            continue
        if x['type'] == 'Note':
            pending_notes.append(x['text']); continue
        if x['type'] == 'Step':
            m = re.match(r'Scenario (\d) \((\w+)\): (.*?)(\s+\[sync battle\])?$', x['text'])
            disc, name = f'S{m.group(1)}', m.group(3)
            live = live or disc
            label = f'{disc} {name}' + (' [sync battle]' if m.group(4) else '') + \
                (f' [Join Lvl {x["join"]}]' if x.get('join') else '') + (f' [Force Limit {x["limit"]}]' if x.get('limit') else '') + \
                (f' [Time {x["time"]}]' if x.get('time') else '')
            if str(x['r']).startswith('replan') and disc != live:   # a replan step between two hand-overs phase 1 folds: its
                prev = next(s for s in reversed(out) if s['out'] == disc)   # scenario's stretch before them plays it
                prev['steps'].append(label + ' (folded: phase 1 plays it in this stretch)')
                continue
            if cur and disc != cur and prev_step is not None:
                pair = (cur, prev_step, disc, name)
                if pair in STEP_PAIRS: add(STEP_PAIRS[pair], why_from=f'(steps: {cur} {prev_step} then {disc} {name})')
            cur, prev_step = disc, name
            steps_since.append(label)
            if x.get('join'): joins_since.append(x['join'])
            if x.get('time'): times_since.append(x['time'])
            if x['r'] in step_battle: battles_since.append((disc, step_battle[x['r']]))
            elif x.get('battle'): battles_since.append((disc, x['battle']))
            if at_steps and label.startswith(at_steps[0]['at_step']):   # (an EXTRA switch at this step: its scenario
                add(at_steps.pop(0), why_from='(the plan)')               # leaves here, the next step's plays on)
                live = next(('S' + re.match(r'Scenario (\d)', y['text']).group(1) for y in order[xi + 1:]
                             if y['type'] == 'Step'), live)
            continue
        if at_steps: sys.exit(f'switch_table: no step {at_steps[0]["at_step"]!r} for {at_steps[0]["key"]} before row {x["r"]}')
        body = re.sub(r'^HAND-OVER to [^:]*: ', '', x['text']).strip('<> ')
        # (13 Dec 2026) the anchor whose key is the longest that matches: 'Synbios: ' (S1's B21) is the start of the meeting's too
        hits = [a for a in anchors if matches(body, (a['key'],) + tuple(a.get('alias', ())))]
        a = max(hits, key=lambda a: len(a['key'])) if hits else None
        if a is None:
            hit = [b for b in anchors if matches(body, b.get('also', ()))]
            if hit: notes.append((x['r'], body, hit[0]['key'])); continue
            sys.exit(f'switch_table: the hand-over at row {x["r"]} has no anchor: {body[:80]}')
        if a['key'] in used: sys.exit(f'switch_table: two hand-overs for {a["key"]}')
        used.add(a['key'])
        add(a, why_from=body + (' (the replan names no Destination: the next step\'s scenario)' if x.get('inferred') else ''),
            time_at=x.get('time') or None)
        last_ho = out[-1]['seq']
        live = 'S' + re.match(r'HAND-OVER to Scenario (\d)', x['text']).group(1)
        for e in extra.get(a['key'], []):
            if e.get('at_step'): at_steps.append(e)
            else: add(e, why_from='(the plan)')
    if at_steps: sys.exit(f'switch_table: no step {at_steps[0]["at_step"]!r} for {at_steps[0]["key"]}')
    missing = [a['key'] for a in anchors if a['key'] not in used]
    if missing: sys.exit(f'switch_table: anchors no hand-over used: {missing}')
    tail = list(steps_since)
    # the targets: each bank's first entry its new game's start, else where the bank was left (the move's target)
    start = order and next(x for x in order if x['type'] == 'Step')
    first_bank = 'S' + re.match(r'Scenario (\d)', start['text']).group(1)
    resume, entered = {}, {first_bank}
    live = first_bank
    # (22 Dec 2026, wfp1) the waterfall's ends (ENDS): out of the chain, their done bits their own
    ends_ = []
    by_end = {}
    for e in ENDS:
        entry, ev = check(e, blocks)
        x = dict(seq=e['done'], name=e['name'], key=e['key'], out=e['out'], frm=e['move'][0], to=e['move'][1], entry=entry,
                 into=e['into'], target='resume', at=None, why=e['why'], evidence=ev, after_bit=e.get('after_bit'))
        ends_.append(x); by_end[e['name']] = x
    # (22 Dec 2026, wfp2) the alternation (ALTS): out of the chain like the ends, armed with them
    alts_ = []
    for e in ALTS:
        entry, ev = check(e, blocks)
        alts_.append(dict(seq=e['done'], name=e['name'], key=e['key'], out=e['out'], frm=e['move'][0], to=e['move'][1],
                          entry=entry, into=e['into'], target='resume', at=None, hold=e['hold'], battle=e['battle'],
                          why=e['why'], evidence=ev))
    for sw in out:
        if sw['out'] != live: sys.exit(f'switch_table: switch {sw["seq"]} ({sw["key"]}) leaves {sw["out"]} while {live} plays')
        resume[sw['out']] = tuple(sw['hold']) if sw.get('hold') else (sw['to'], sw['entry'])   # (phase 3: hold)
        nxt = next((s['out'] for s in out[sw['seq'] + 1:]), None)
        if nxt is None:                                    # the last switch: the bank its stretch's steps name
            nxt = next(t.split()[0] for t in tail if not t.startswith(sw['out']))
        sw['into'] = nxt
        if sw.get('into_at') and nxt in entered:          # (phase 2) a set place: a cut scene's other half
            sw['target'] = 'scene'
            sw['at'] = tuple(sw['into_at'])
        elif nxt in entered:
            sw['target'] = 'resume'
            sw['at'] = resume.get(nxt)
        else:
            sw['target'] = 'new game'
            sw['at'] = FIRST[nxt]
            entered.add(nxt)
        live = nxt
        if sw['key'] == ENDS_AFTER:                       # (22 Dec 2026, wfp1) the ends after W4: E1 (B10 first) into S1's
            held_at = {'S1': resume.get('S1'), 'S2': (sw['to'], sw['entry'])}   # (wfp2: the alternation's, below)
            by_end['E1']['at'] = resume.get(by_end['E1']['into'])   # held B15; phase 1's order E1' then E2' goes on the
            for nm in ('E1\'', 'E2\''):                   # resume model, so the next switch's target is E2''s
                e = by_end[nm]
                if e['out'] != live: sys.exit(f'switch_table: {e["key"]} leaves {e["out"]} while {live} plays')
                e['at'] = resume.get(e['into'])
                resume[e['out']] = (e['to'], e['entry'])
                live = e['into']
            for e in ends_:
                e['after'] = (e['after_bit'] + 1) if e['after_bit'] is not None else sw['seq'] + 1
            # (22 Dec 2026, wfp2) the alternation: armed by W4 too; each leaves its bank held at its battle, which is the
            # bank's battle after W4 (S1: W3's hold, B15; S2: W4's move, B10) and the end leaving that bank leaves from
            for a_ in alts_:
                a_['after'] = sw['seq'] + 1
                if tuple(a_['hold']) != tuple(held_at[a_['out']] or ()):
                    sys.exit(f'switch_table: {a_["key"]}: hold {a_["hold"]} is not {a_["out"]}\'s battle after W4 {held_at[a_["out"]]}')
                if any(e['out'] == a_['out'] and e['frm'] != a_['frm'] for e in ends_):
                    sys.exit(f'switch_table: {a_["key"]}: its battle row {a_["frm"]} is not the one {a_["out"]}\'s ends leave')
        # (30 Nov 2026) the bank build's rule (banks_build.sync_blocks) at the table's own build: one scene/entry pair per
        # record, so a switch with a hold cannot also name a set place (into_at) for the bank it enters
        if sw.get('hold') and sw['target'] != 'resume':
            sys.exit(f'switch_table: switch {sw["seq"] + 1} ({sw["key"]}): "hold" needs the target "resume", not "{sw["target"]}" '
                     f'(the record has one scene/entry pair: give the previous switch of {sw["into"]} a hold instead of into_at)')
    by_key = {s['key']: s for s in out}
    for s in out:                                        # (27 Nov 2026) an earlier arming: the named switch's own `after`
        if s.get('after_as') and s['after_as'] not in by_key: sys.exit(f'switch_table: {s["key"]}: no switch {s["after_as"]}')
    if any('after' not in e for e in ends_): sys.exit(f'switch_table: no switch {ENDS_AFTER} for the waterfall\'s ends')
    if min(e['seq'] for e in ends_) <= len(out) + 2: sys.exit('switch_table: an end\'s done bit inside the table, retry or merge')
    by_key.update({e['key']: e for e in ends_})
    # (22 Dec 2026, wfp2) the alternation's bits: past the ends', below the chapters' pending bits, both in one done byte (X039
    # clears them with one write: sync_cuts.h SYNC_ALT_MASK)
    if any('after' not in a_ for a_ in alts_): sys.exit(f'switch_table: no switch {ENDS_AFTER} for the alternation')
    ab = sorted(a_['seq'] for a_ in alts_)
    if ab[0] <= max(e['seq'] for e in ends_) or ab[-1] >= CHAPTER_PEND_BIT or len(set(ab)) != len(ab):
        sys.exit(f'switch_table: the alternation\'s done bits {ab} are not past the ends\' and below the chapters\'')
    if len({b >> 3 for b in ab}) != 1: sys.exit(f'switch_table: the alternation\'s done bits {ab} are not in one byte')
    by_key.update({a_['key']: a_ for a_ in alts_})
    # (27 Nov 2026) the waterfall's retry switch: after the table's switches, out of the chain (the JSON's `retry`)
    entry, ev = check(RETRY, blocks)
    first, last = by_key[FALL_FIRST]['seq'], by_key[FALL_LAST]['seq']
    n = len(out)
    retry = dict(seq=n, arm=n + 1, out=RETRY['out'], frm=RETRY['move'][0], to=RETRY['move'][1], entry=entry, into=RETRY['into'],
                 hold=RETRY['hold'], key=RETRY['key'], why=RETRY['why'], evidence=ev, first=first, last=last,
                 won=by_key[FALL_WON]['seq'], both=by_key[ENDS_AFTER]['seq'], ends=sorted({e['seq'] for e in ends_}))
    # (22 Dec 2026, wfp1) B10's win: inside the group (the old order) or the shared end bit (E1, the new order's)
    if not (first < retry['won'] < last or retry['won'] in retry['ends']):
        sys.exit('switch_table: battle B10\'s win is neither inside the waterfall\'s group nor one of its ends')
    if not first < retry['both'] < last: sys.exit(f'switch_table: {ENDS_AFTER} is not inside the waterfall\'s group')
    if retry['into'] != out[first]['out']: sys.exit('switch_table: the retry must go to the bank of the waterfall\'s first cut')
    shared, why = shared_flags(rows)
    return dict(switches=out, collapsed=notes, tail=tail, start=first_bank, shared=shared, shared_why=why, retry=retry,
                ends=ends_, alternation=alts_, chapters=chapter_table(chapters, out, by_key) if replan else [])


def chapter_table(rows, out, by_key):
    """(16 Dec 2026, rev4) the Synchronology's chapters: [{n, title, start (the switch seq its start card follows; None: the
    cut's start), end (the switch seq its end follows)}]: each start row's and end row's switch (the hand-over's before it), a
    chapter end with no row from CHAPTER_END_PLAN; every chapter 1..CHAPTERS once, in order, ends after starts"""
    ch = {n: dict(n=n, title=None, start=None, end=None) for n in range(1, CHAPTERS + 1)}
    seen = set()
    for x, sw in rows:
        if x['n'] not in ch or (x['kind'], x['n']) in seen: sys.exit(f'switch_table: {x["r"]}: chapter {x["n"]} {x["kind"]} again or unknown')
        seen.add((x['kind'], x['n']))
        if x['kind'] == 'start':
            ch[x['n']]['title'] = x['title']
            ch[x['n']]['start'] = sw
        else:
            ch[x['n']]['end'] = sw
    for n, key in CHAPTER_END_PLAN.items():
        if ('end', n) in seen: sys.exit(f'switch_table: chapter {n}\'s end is in the table and in CHAPTER_END_PLAN')
        if key not in by_key: sys.exit(f'switch_table: chapter {n}\'s end: no switch {key}')
        ch[n]['end'] = by_key[key]['seq']
        seen.add(('end', n))
    for n in ch:
        if ('start', n) not in seen or ('end', n) not in seen: sys.exit(f'switch_table: chapter {n} has no start or no end')
        if ch[n]['start'] is not None and not ch[n]['start'] < ch[n]['end']: sys.exit(f'switch_table: chapter {n} ends before it starts')
        if n > 1 and ch[n]['start'] != ch[n - 1]['end']: sys.exit(f'switch_table: chapter {n} does not start where chapter {n - 1} ends')
    if ch[1]['start'] is not None: sys.exit('switch_table: chapter 1 does not start at the cut\'s start')
    if max(c['end'] for c in ch.values()) >= CHAPTER_PEND_BIT: sys.exit('switch_table: a chapter\'s switch reaches the pending bits')
    return [ch[n] for n in sorted(ch)]


def write_json(t, path):
    sws = []
    by_key = {s['key']: s for s in t['switches']}
    ends = {c['end']: c['n'] for c in t.get('chapters', [])}
    starts = {c['start']: c['n'] for c in t.get('chapters', []) if c['start'] is not None}
    for s in t['switches']:
        sws.append(dict(seq=s['seq'], out=s['out'], bank_out=BANK[s['out']], **{'from': s['frm']},
                        to=s['to'] if s['to'] != ANY else 'any', entry=s['entry'], into=s['into'], bank_into=BANK[s['into']],
                        target=s['target'], at=list(s['at']) if s['at'] and s['at'][1] is not None else
                        ([s['at'][0], None] if s['at'] else None),
                        after=by_key[s['after_as']]['seq'] if s.get('after_as') else s['seq'] if s['seq'] else 0,
                        battles=s['battles'],
                        **{k: True for k in ('phase2', 'phase3') if s.get(k)},
                        **({'cut': dict(name=s['cut']['name'],
                                        **{k: f'0x{s["cut"][k]:03X}' for k in ('next', 'first') if s['cut'].get(k) is not None},
                                        **{k: [f'0x{f:03X}' for f in s['cut'][k]] for k in ('set', 'clear') if s['cut'].get(k)})}
                           if s.get('cut') else {}),
                        **({'join_lvl': s['join']} if s.get('join') else {}),
                        **({'times': s['times']} if s.get('times') else {}),
                        **({'time_at': s['time_at']} if s.get('time_at') else {}),
                        **({'hold': list(s['hold'])} if s.get('hold') else {}),
                        **({'armed_with': by_key[s['after_as']]['seq'] + 1} if s.get('after_as') else {}),
                        **({'chapter_end': ends[s['seq']]} if s['seq'] in ends else {}),
                        **({'chapter_start': starts[s['seq']]} if s['seq'] in starts else {})))
    r = t['retry']
    retry = [dict(seq=r['seq'], out=r['out'], bank_out=BANK[r['out']], **{'from': r['frm']}, to=r['to'], entry=r['entry'],
                  into=r['into'], bank_into=BANK[r['into']], target='resume', at=None, after=r['arm'] + 1, battles=[],
                  hold=list(r['hold']), group=[r['first'], r['last']], won=r['won'], both=r['both'], ends=r['ends'])]
    # (22 Dec 2026, wfp1) the waterfall's ends (ENDS): out of the chain, done bit seq (E1 and E1' share one), after: the bit
    # after - 1 that arms each (W4's, or the shared end bit for E2')
    ends = [dict(seq=e['seq'], name=e['name'], key=e['key'], out=e['out'], bank_out=BANK[e['out']], **{'from': e['frm']},
                 to=e['to'], entry=e['entry'], into=e['into'], bank_into=BANK[e['into']], target='resume',
                 at=list(e['at']) if e['at'] else None, after=e['after'], battles=[e['frm']])
            for e in t.get('ends', [])]
    # (22 Dec 2026, wfp2) the waterfall's alternation (ALTS): out of the chain, done bit seq (X039 clears both before each move),
    # armed by bit after - 1 (W4's), hold: where the leaving bank comes back (its battle, from its record); battle: its id
    alts = [dict(seq=a_['seq'], name=a_['name'], key=a_['key'], out=a_['out'], bank_out=BANK[a_['out']], **{'from': a_['frm']},
                 to=a_['to'], entry=a_['entry'], into=a_['into'], bank_into=BANK[a_['into']], target='resume', at=None,
                 after=a_['after'], hold=list(a_['hold']), battle=a_['battle'], battles=[a_['frm']])
            for a_ in t.get('alternation', [])]
    j = dict(format=1, about='The Synchronology phase 1: the chronological order of whole scenes and battles across S1, S2 '
                             'and S3, switching at scene and battle ends (tools/sync/switch_table.py from the chrono '
                             'screenplay; docs/SYNC_BATTLES.md "Phase 1"). Each switch: the move in bank_out (from -> to, '
                             '"any": any move out of from) that goes to bank_into instead, at its resume point or its first '
                             'entry (target "new game", at its new game\'s scene and entry), or (target "scene", phase 2) '
                             'at that scene and entry; after: the switch (seq + 1) that must have fired first; phase2 / '
                             'phase3: a cut the later phases make inside that scene or battle; cut (phase 2, built): the '
                             'line cut the scene C makes (decomp/include/sync_cuts.h), next: the leaving scene\'s message '
                             'counter at the switch (its first line not shown), first: the counter where the other half is '
                             'shown from (a cut with one of the two has that half alone, and no mark), set / clear: story '
                             'flags the leaving bank holds then (its skipped tail\'s saved '
                             'writes made, or its end\'s left for later); join_lvl: the replan\'s Join Lvl of the stretch\'s '
                             'steps (the level a member who '
                             'joins from then on joins at; data, nothing reads it yet); times (13 Dec 2026): the table\'s '
                             'Time of the stretch\'s steps, time_at: the switch row\'s own (data, '
                             'nothing reads them yet); hold (phase 3, 27 Nov 2026): the leaving bank '
                             'resumes there, not at the move\'s target (banks.h BANK_TR_HOLD: a split battle comes back '
                             'from its record, a cut scene to its other half; the move\'s target 255 only names the switch); '
                             'armed_with (27 Nov 2026): the switch whose `after` this one takes, armed that early (a battle '
                             'won before its cut falls back on it); retry (27 Nov 2026): switches out of the chain, done bit '
                             'seq, armed only by the bit after - 1 that a scene sets (the waterfall\'s: S2\'s battle B10 lost '
                             'after it was resumed; group: the first and last switch its defeat hook plays again, '
                             'decomp/include/sync_fall.h); ends (22 Dec 2026, the waterfall in the owner\'s new order): '
                             'switches out of the chain, done bit seq (two ends share one: the first to fire disarms the '
                             'other), armed by bit after - 1, each a battle won first or second (battles: its row); '
                             'alternation (22 Dec 2026, phase 2 of the owner\'s new order): switches out of the chain, one out '
                             'of each of the waterfall\'s two battles at a round\'s end (X039 x039_split_alt makes the move to '
                             '255 and clears both done bits first, so each fires every round), armed by bit after - 1 (W4\'s), '
                             'hold: the leaving bank\'s battle, battle: its id; '
                             'chapter_end / chapter_start (16 Dec 2026, the owner\'s 15 Dec order): '
                             'the Synchronology\'s chapter that ends at this switch (its summaries, card, jingle, both forces '
                             'healed, one save from the bank it enters) and the one whose card shows after it; chapters: each '
                             'chapter\'s title, the switch its start card follows (null: the cut\'s start) and the switch it '
                             'ends at (decomp/include/sync_chapters.h)',
             start=dict(bank=BANK[t['start']], scenario=t['start'], scene=FIRST[t['start']][0], entry=FIRST[t['start']][1]),
             first=dict((s, dict(bank=BANK[s], scene=v[0], entry=v[1])) for s, v in FIRST.items()),
             shared_flags=[f'0x{f:03X}' for f in t['shared']], switches=sws, retry=retry, ends=ends, alternation=alts,
             merges=merges(len(t['switches'])),
             old_parta=OLD_PARTA_BIT if alts else None,    # (22 Dec 2026, wfp3: WO9 A) sync_cuts.h SYNC_OLD_PARTA (no switch's bit)
             **({'chapters': [dict(n=c['n'], title=c['title'], start=c['start'], end=c['end']) for c in t['chapters']]}
                if t.get('chapters') else {}))
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, 'w', encoding='utf-8', newline='\n') as f:
        json.dump(j, f, indent=1)
        f.write('\n')


# (4 Dec 2026, SY4) the forces' gold and storage merge: not a switch but a detour that keeps its scene and entry (banks.h
# BANK_STORE_MERGE_ALL, BANK_TR_KEEP): S3's move 30 -> 150, Remotest Gate (X1BTL327, Medion's fall) to X1LEMON (Remotest, whichever
# entry the battle's flag picks: 5 with 0x311, else 6), once the chain's last switch has fired (`after`: its seq + 1); every
# force's store joins Julian's (force 3, S3's own: the live one at that point), forces 1 and 2 in that order. `seq` is its done
# bit: (13 Dec 2026) from the table's size, past the retry's done bit (n) and its arming bit (n + 1), which the fixed 56 of
# 55 switches was (harmless there: S2, the retry's bank, is not played after its ending)
def merges(n):
    """the merges for a table of n switches"""
    return [dict(seq=n + 2, out='S3', bank_out=0, **{'from': 30}, to=150, entry='keep', action='merge_all', force=3, after=n)]


def write_md(t, path):
    L = ['# The Synchronology, phase 1: the chronological order (generated)', '',
         'Generated by `tools/sync/switch_table.py` from `chrono_screenplay.xlsx` (the chrono cut\'s steps and hand-overs) and '
         'the switching-point plan (`transitions_flow_2026-11-22.md`). Phase 1 (the user, 23 Nov 2026): every switch at a '
         'scene\'s or battle\'s end, whole scenes and battles, duplicates play twice. A hand-over in the middle of a scene '
         'or battle switches at its end here; **phase 2** marks the line cuts the plan makes there, **phase 3** the split '
         'battles. Each switch is a move in the outgoing scenario\'s scene table (scene -> scene); the scenario it goes to '
         'resumes where it was left, or starts (its first entry: its new game\'s members, gold and first scene).', '',
         f'Start: the Campaign select\'s Synchronology entry runs {t["start"]}\'s new game ({LEADER[t["start"]]}, scene '
         f'{FIRST[t["start"]][0]} entry {FIRST[t["start"]][1]}).', '']
    if t.get('replan'):
        L += [f'The first half up to "{REPLAN_UNTIL}" is the owner\'s revised table (13 Dec 2026; its 15 Dec revision, `Work/{t["replan"]}`: its '
              'steps and hand-overs in place of the chrono sheet\'s; [Join Lvl n], [Force Limit n] and [Time] as its columns have '
              'them: data, the build reads none of them; the battles deploy by their own tables: the owner\'s SY9 "A)", 13 Dec 2026, '
              'where the table\'s Force Limit is not the game\'s, S1 B12 11 (the game 12), the game\'s holds; the 15 Dec '
              'revision gives S2 B7 7, the game\'s own).', '']
    if t.get('chapters'):
        L += ['The Synchronology\'s chapters (the owner\'s 15 Dec order, `Work/runs/sync_flow_2026-12-15_rev4.tsv`; SYC1-SYC5 of 16 '
              'Dec 2026): ' + '; '.join(f'Chapter {c["n"]} "{c["title"]}" from ' + ('the cut\'s start' if c['start'] is None else
                                                                                f'switch {c["start"] + 1}')
                                       + f' to switch {c["end"] + 1}' for c in t['chapters'])
              + '. At a chapter\'s end: the summaries of the games\' own chapter ends inside it, back to back in story order, '
              'the chapter\'s card with "End" and its jingle, both forces healed, one save from the bank the switch enters; '
              'then the next chapter\'s card after the switch emblem. The games\' own chapter ends inside a chapter show nothing '
              '(their flags still set); decomp/include/sync_chapters.h.', '']
    for s in t['switches']:
        to = 'any scene' if s['to'] == ANY else f'{s["to"]}' + (f'.{s["entry"]}' if s['entry'] is not None else '')
        at = s['at']
        if s['target'] == 'new game':
            tgt = f'its first entry: {s["into"]}\'s new game, scene {at[0]} entry {at[1]}'
        elif s['target'] == 'scene':
            tgt = f'{s["into"]} goes to scene {at[0]} entry {at[1]} (a line cut\'s other half, phase 2)'
        elif at[0] == ANY:
            left = [x for x in t['switches'] if x['seq'] < s['seq'] and x['out'] == s['into']][-1]
            tgt = f'{s["into"]} resumes where its move out of scene {left["frm"]} went'
        else:
            tgt = f'{s["into"]} resumes at scene {at[0]}' + (f' entry {at[1]}' if at[1] is not None else '')
        L.append(f'## {s["seq"] + 1}. {s["out"]} -> {s["into"]}: {s["key"] if s["key"].startswith("(") else s["handover"]}')
        L.append('')
        for c in t.get('chapters', []):
            if c['end'] == s['seq']: L.append(f'- **Chapter {c["n"]} ends here** (its end plays at this switch).')
            if c['start'] == s['seq']: L.append(f'- **Chapter {c["n"]} "{c["title"]}" starts after it** (its card after the emblem).')
        if s['seq'] == 0 and t.get('chapters'):
            L.append(f'- (Chapter 1 "{t["chapters"][0]["title"]}" started at the cut\'s start: its card before S2\'s intro.)')
        if s['steps']: L.append(f'- The stretch before it (the chrono\'s steps): {", ".join(s["steps"])}.')
        for n in s['notes']: L.append(f'- Chrono note: {n}')
        L.append(f'- **Switch:** {s["out"]} {s["frm"]} -> {to}; then {tgt}.' +
                 (f' {s["out"]} comes back at scene {s["hold"][0]} entry {s["hold"][1]} (held: phase 3).' if s.get('hold') else ''))
        L.append(f'- Why here: {s["why"]}.')
        L.append(f'- Workbook: {"; ".join(s["evidence"])}.')
        if s.get('phase2'): L.append(f'- Phase 2: {s["phase2"]}.')
        if s.get('cut'):
            c = s['cut']
            L.append(f'- **Line cut** `SYNC_CUT_{c["name"]}`: out: {c["out"]}; in: {c["into"]}.')
        if s.get('join'): L.append(f'- Join Lvl of the stretch\'s steps: {", ".join(map(str, s["join"]))}.')
        if s.get('times') or s.get('time_at'):
            L.append(f'- Time: {", ".join(s.get("times") or []) or "-"}' + (f'; the switch at {s["time_at"]}' if s.get('time_at') else '') + '.')
        if s.get('phase3'): L.append(f'- Phase 3: {s["phase3"]}.')
        if s.get('after_as'):
            k_ = next(x['seq'] for x in t['switches'] if x['key'] == s['after_as'])
            L.append(f'- **Armed early:** from switch {k_ + 1}\'s arming on (its `after`), not only after switch {s["seq"]}: '
                     'the fallback of a battle won before its cut.')
        if s.get('q'): L.append(f'- Question: {s["q"]}.')
        L.append('')
    if t.get('ends'):                                    # (22 Dec 2026, wfp1) the waterfall's ends, out of the chain
        L += ['## The waterfall\'s ends (22 Dec 2026, the owner\'s new order)', '',
              'Out of the chain: the battle won first ends the two-battle stretch (the spec\'s step 13). E1 and E1\' share one '
              'done bit, so the one that fires disarms the other; each needs switch '
              f'{t["retry"]["both"] + 1} (W4). Phase 1 has no alternation: only E1\' then E2\' are reached.', '']
        for e in t['ends']:
            L += [f'- **{e["name"]}** (done bit {e["seq"]}, armed by bit {e["after"] - 1}): {e["out"]} {e["frm"]} -> {e["to"]}.'
                  f'{e["entry"]}; then {e["into"]} resumes at scene {e["at"][0]} entry {e["at"][1]} (in phase 1\'s order). '
                  f'{e["why"]}. Workbook: {"; ".join(e["evidence"])}.']
        L.append('')
    if t.get('alternation'):                             # (22 Dec 2026, wfp2) the alternation, out of the chain
        L += ['## The waterfall\'s alternation (22 Dec 2026, phase 2 of the owner\'s new order)', '',
              'Out of the chain: from switch ' f'{t["retry"]["both"] + 1} (W4) on, the two battles alternate at the end of every '
              'round, B15\'s first (its ambush round). At a round\'s end (the turn list done) X039\'s x039_split_alt arms the '
              'record and moves to scene 255; X007 ends the battle (61) and keeps it; the layer\'s switch below enters the other '
              'bank at its resume point and holds the leaving bank at its battle. X039 clears both bits before each move, so '
              'each switch fires every round; not on a battle\'s first pass (round 0) nor on the first pass after a resume '
              '(flag 0x109: slot 6 runs for the new round\'s first unit instead, flag 0x147), and not once one battle is won (E1 '
              f'or E1\', bit {t["ends"][0]["seq"]}): the other then plays alone to its end.', '']
        for a_ in t['alternation']:
            L += [f'- **{a_["name"]}** (done bit {a_["seq"]}, armed by bit {a_["after"] - 1}): {a_["out"]} {a_["frm"]} -> '
                  f'{a_["to"]} (battle id {a_["battle"]:#04x}\'s round end); then {a_["into"]} resumes where it was left; '
                  f'{a_["out"]} comes back at scene {a_["hold"][0]} entry {a_["hold"][1]} (held). {a_["why"]}. Workbook: '
                  f'{"; ".join(a_["evidence"])}.']
        L.append('')
    r = t['retry']
    L += ['## The waterfall\'s retry (27 Nov 2026)', '',
          f'- A battle of the waterfall lost after its record was applied: switches {r["first"] + 1}-{r["last"] + 1} are played '
          'again from the first (their done bits, the records and the arming byte cleared, S2 back at '
          f'{r["hold"][0]}.{r["hold"][1]} with scene 102\'s part A-C flags cleared, the waiting force healed; '
          'decomp/include/sync_fall.h). S1\'s B15 lost: S1 goes its own way back to the battle.',
          f'- (28 Nov 2026) After switch {r["won"] + 1} (battle B10 won) a lost B15 keeps it: no done bit cleared (B15 fought '
          'whole, no cut armed), only the records; S2 keeps its resume point (the user, round 48 WF4 "B)").',
          f'- **Retry switch** (out of the chain, its done bit {r["seq"]}, armed by bit {r["arm"]}, which no switch sets): '
          f'{r["out"]} {r["frm"]} -> {r["to"]}.{r["entry"]}; then {r["into"]} resumes where it was left. {r["out"]} comes back at '
          f'scene {r["hold"][0]} entry {r["hold"][1]} (held).',
          f'- Why: {r["why"]}.', f'- Workbook: {"; ".join(r["evidence"])}.', '']
    L += [f'## After the last switch', '', f'- {", ".join(t["tail"])}: S3 plays to its own end.', '']
    if t['collapsed']:
        L += ['## Hand-overs phase 1 folds into another switch', '']
        L += [f'- {r if str(r).startswith("replan") else f"row {r}"}: "{b[:90]}": inside the switch "{k}" ' +
              ('(the generals\' conversation: phase 2)' if str(r).startswith('replan') else '(the waterfall: phase 3)')
              for r, b, k in t['collapsed']]
        L.append('')
    L += ['## Not played in phase 1', ''] + [f'- {n}' for n in NOT_PLAYED] + ['']
    L += ['## The story flags the scenarios share', '',
          f'{len(t["shared"])} flags of 0x400-0xFFF that one scenario sets or clears and another reads (the questionnaires '
          'and imports left out): every bank file lists them, so a switch keeps their live value. ' +
          ', '.join(f'0x{f:03X}' for f in t['shared']) + '.', '',
          'Each flag\'s writers and readers (the workbook\'s rows, and docs/CAMPAIGN.md\'s writers): ' +
          '; '.join(f'0x{f:03X} {",".join(w) or "?"} -> {",".join(r) or "?"}' + ('' if f in t['shared'] else ' (not shared: two writers)')
                    for f, (w, r) in sorted(t['shared_why'].items())) + '.', '']
    os.makedirs(os.path.dirname(path), exist_ok=True)
    open(path, 'w', encoding='utf-8', newline='\n').write('\n'.join(L))


def write_cuts(t, path):
    """decomp/include/sync_cuts.h: each phase-2 line cut's switch (its done index) for the scene C (banks.h bank_cut_out)"""
    by = {s['cut']['name']: s for s in t['switches'] if s.get('cut')}
    bad = sorted(set(by) - set(CUTS))
    if bad: sys.exit(f'switch_table: cuts {bad} are not in CUTS (the scene C knows none such)')
    L = ['/* Generated by tools/sync/switch_table.py from data/sync/phase1_switches.json: do not edit. The Synchronology\'s',
         ' * phase-2 line cuts (docs/SYNC_BATTLES.md "Phase 2"): each cut\'s switch, its done index (the table\'s seq), for',
         ' * the scene C\'s banks.h bank_cut_out / bank_cut_in; 255: no switch of the table makes it (never armed) */',
         '#ifndef SYNC_CUTS_H', '#define SYNC_CUTS_H']
    for n in CUTS:
        s = by.get(n)
        L.append(f'#define SYNC_CUT_{n:<16} {s["seq"] if s else 255:3d}' +
                 (f'   /* switch {s["seq"] + 1}: {s["out"]} {s["frm"]} -> {s["to"]}, into {s["into"]} */' if s else '   /* not in the table */'))
    # (28 Nov 2026) a cut armed early (its switch's after_as): the done bit that arms it, for banks.h's bank_cut_armed
    by_key = {s['key']: s for s in t['switches']}
    for n in CUTS:
        s = by.get(n)
        if s and s.get('after_as'):
            a_ = by_key[s['after_as']]['seq']
            L.append(f'#define SYNC_ARM_{n:<16} {a_ - 1:3d}   /* its arming bit: switch {a_}\'s, as switch {a_ + 1} (armed with it) */')
    # (27 Nov 2026) the waterfall's retry (decomp/include/sync_fall.h): its group of switches, the retry switch's done bit and
    # the bit that arms it (its after - 1, set by no switch), S2's resume point at the group's first entry into S2
    r = t['retry']
    L += ['/* (27 Nov 2026) the waterfall\'s retry (sync_fall.h); (22 Dec 2026, wfp3) a restart from the alternation\'s start */',
          f'#define SYNC_FALL_FIRST       {r["first"]:3d}   /* switch {r["first"] + 1}: the waterfall\'s first switch */',
          f'#define SYNC_FALL_LAST        {r["last"]:3d}   /* switch {r["last"] + 1}: its last switch */',
          f'#define SYNC_FALL_RETRY       {r["seq"]:3d}   /* the retry switch: {r["out"]} {r["frm"]} -> {r["to"]}, into {r["into"]} */',
          f'#define SYNC_FALL_ARM         {r["arm"]:3d}   /* its arming bit (the defeat hook\'s) */',
          f'#define SYNC_FALL_WON         {r["won"]:3d}   /* battle B10 won first (the end E1\'s bit: a retry after it keeps it) */',
          f'#define SYNC_FALL_BOTH        {r["both"]:3d}   /* switch {r["both"] + 1} (W4): both battles on from here (B15 from its record) */',
          f'#define SYNC_FALL_END1        {r["ends"][0]:3d}   /* the ends\' bits (out of the chain): E1 / E1\' (one bit), E2\' */',
          f'#define SYNC_FALL_END2        {r["ends"][1]:3d}',
          f'#define SYNC_FALL_S2_SCENE    {r["hold"][0]:3d}   /* {r["out"]}\'s place after a restart (WO3 B): battle B10\'s start */',
          f'#define SYNC_FALL_S2_ENTRY    {r["hold"][1]:3d}']
    if t.get('alternation'):                             # (22 Dec 2026, wfp2) the alternation (x007.c x007_split_alt)
        al = {a_['name']: a_ for a_ in t['alternation']}
        bt = sorted(a_['seq'] for a_ in t['alternation'])
        L += ['/* (22 Dec 2026) the waterfall\'s alternation (x007.c x007_split_alt): at a round\'s end in battle SYNC_ALT_Sn_BATTLE of',
              ' * bank Sn the move to 255 fires switch SYNC_ALT_Sn (out of the chain, armed by SYNC_FALL_BOTH); both bits cleared',
              ' * before each move (done byte SYNC_ALT_S1 >> 3, mask SYNC_ALT_MASK) */']
        for nm, sn in (('A1', 'S1'), ('A2', 'S2')):
            a_ = al[nm]
            if a_['out'] != sn: sys.exit(f'switch_table: the alternation {nm} leaves {a_["out"]}, not {sn}')
            L += [f'#define SYNC_ALT_{sn}           {a_["seq"]:3d}   /* {a_["out"]} {a_["frm"]} -> {a_["to"]}, into {a_["into"]} (held {a_["hold"][0]}.{a_["hold"][1]}) */',
                  f'#define SYNC_ALT_{sn}_BATTLE    0x{a_["battle"]:02X}   /* its battle\'s id (game state +0x18\'s low byte) */']
        L.append(f'#define SYNC_ALT_MASK      0x{sum(1 << (b & 7) for b in bt):02X}')
    # (22 Dec 2026, wfp3: WO3 B) the retry holds S2 at battle B10's start: W4's target (B10 from its start)
    w4 = t['switches'][r['both']]
    if (r['hold'][0], r['hold'][1]) != (w4['to'], w4['entry']):
        sys.exit(f'switch_table: the retry\'s hold {r["hold"]} is not W4\'s target {w4["to"]}.{w4["entry"]} (battle B10\'s start)')
    used = {s_['seq'] for s_ in t['switches']} | {r['seq'], r['arm']} | {e['seq'] for e in t.get('ends', [])} \
        | {a_['seq'] for a_ in t.get('alternation', [])} | {len(t['switches']) + 2}
    if OLD_PARTA_BIT in used or not max(used) < OLD_PARTA_BIT < CHAPTER_PEND_BIT:
        sys.exit(f'switch_table: the old saves\' part A bit {OLD_PARTA_BIT} is a switch\'s or not past them and below the chapters\'')
    L += ['/* (22 Dec 2026, wfp3: WO9 A) an old save\'s Medion\'s pre-battle scene shown whole after the ambush (no switch\'s bit) */',
          f'#define SYNC_OLD_PARTA        {OLD_PARTA_BIT:3d}']
    e1_ = next(e for e in t['ends'] if e['name'] == 'E1')
    L += [f'#define SYNC_FALL_E1_SCENE    {e1_["to"]:3d}   /* E1\'s target (B10 won first: S2 left at {e1_["to"]}.{e1_["entry"]}), the old saves\' rule */']
    if t.get('chapters'):                                # (16 Dec 2026) the chapters (decomp/include/sync_chapters.h)
        L += ['/* (16 Dec 2026) the Synchronology\'s chapters (the owner\'s 15 Dec order): chapter n ends at switch SYNC_CHAPTER_END_n',
              ' * (its done index); chapter n + 1\'s start card waits in done bit SYNC_CHAPTER_PEND + n - 1 (n = 1-3), past the table\'s */',
              f'#define SYNC_CHAPTERS         {len(t["chapters"]):3d}']
        for c in t['chapters']:
            s = t['switches'][c['end']]
            L.append(f'#define SYNC_CHAPTER_END_{c["n"]}    {c["end"]:3d}   /* switch {c["end"] + 1}: {s["out"]} {s["frm"]} -> '
                     f'{"any" if s["to"] == ANY else s["to"]}, into {s["into"]} */')
        L.append(f'#define SYNC_CHAPTER_PEND     {CHAPTER_PEND_BIT:3d}')
    L += ['#endif', '']
    open(path, 'w', encoding='utf-8', newline='\n').write('\n'.join(L))


def after_prev(rp, path):
    """(16 Dec 2026, SYC4 "A)": "The 13 Dec order unchanged after Battle 14") the table's rows, then the 13 Dec table's
    (REPLAN_PREV_TSV) after the step the table ends with (the same step there, matched by its text, Join Lvl, Force Limit and
    Time); the table as it is when it ends with the 13 Dec table's last step or names REPLAN_PREV_TSV itself"""
    if os.path.normcase(os.path.abspath(path)) == os.path.normcase(os.path.abspath(REPLAN_PREV_TSV)): return rp
    prev = read_replan(REPLAN_PREV_TSV)
    last = [x for x in rp if x['type'] != 'Chapter'][-1]
    key = lambda x: (x['type'], x['text'], x.get('join'), x.get('limit'), x.get('time'))
    at = [i for i, x in enumerate(prev) if key(x) == key(last)]
    if len(at) != 1: sys.exit(f'switch_table: the table\'s last row ({last["text"]}) is not once in {REPLAN_PREV_TSV}')
    return rp + [dict(x, r=x['r'].replace('replan row', 'replan (13 Dec) row')) for x in prev[at[0] + 1:]]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--book', default=BOOK); ap.add_argument('--json', default=JSON); ap.add_argument('--md', default=LISTING)
    ap.add_argument('--cuts', default=CUTS_H, help='the line cuts\' header for the scene C (not with --chrono-opening)')
    ap.add_argument('--replan', default=REPLAN_TSV, help='the opening\'s replan (TSV)')
    ap.add_argument('--chrono-opening', action='store_true', help='the chrono sheet\'s own opening (the table of 23-25 Nov)')
    a = ap.parse_args()
    rp = None if a.chrono_opening else after_prev(read_replan(a.replan), a.replan)
    t = build(read_book(a.book), rp)
    if rp:
        t['replan'] = os.path.relpath(a.replan, WORK).replace(os.sep, '/')
    write_json(t, a.json)
    write_md(t, a.md)
    if not a.chrono_opening: write_cuts(t, a.cuts)
    print(f'{len(t["switches"])} switches, {len(t["shared"])} shared flags; first bank {t["start"]}; {a.json}; {a.md}')


if __name__ == '__main__':
    main()
