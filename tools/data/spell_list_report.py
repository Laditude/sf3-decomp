"""Who uses each spell (ids 0-76), the owner's Book2 rows against the game, and what can share an id: the table behind
Work/reports/spell_list_*.xlsx (7 Dec 2026, spl31).

Reads the project's data tables at run time (Work/data/<S1|S2|S3|PD>/: spells, character_classes, monsters, battle_units,
items, weapon_spells, spell_icons) and the owner's Book2.xlsx, and writes one workbook. Nothing from the discs is kept in
the repository: the tables are read from a data folder, the workbook goes to the owner's Work\\reports.

    python tools/data/spell_list_report.py --data D:/SF3Sync/tmp/spl31/data --book2 D:/SF3Sync/tmp/spl31/Book2.xlsx \
        --out "P:/Projects/Modding - SF3 Project/Work/reports/spell_list_2026-12-07.xlsx"

Two parts are read from the decomp's C by hand and live below as tables: SCRIPTED (a battle's scene code naming a spell)
and KEYED (engine code that tests a spell id), each with the file and line it comes from. The rest is computed.
"""
import argparse
import collections
import csv
import os

SC = ['S1', 'S2', 'S3', 'PD']


def hx(s):
    s = (s or '').strip()
    if not s:
        return None
    try:
        return int(s, 16) if s.lower().startswith('0x') else int(s)
    except ValueError:
        return None


class Data:
    def __init__(self, root):
        self.root, self.cache = root, {}

    def t(self, sc, name):
        k = (sc, name)
        if k not in self.cache:
            with open(os.path.join(self.root, sc, name), newline='', encoding='utf-8') as f:
                self.cache[k] = list(csv.DictReader(f))
        return self.cache[k]

    def spells(self, sc):
        return {hx(r['id']): r for r in self.t(sc, 'spells.csv')}


# ---------------------------------------------------------------------------------------------------------------------
# Scripted casts: a battle's scene code builds the action {kind 1, spell, level (1-based), count, targets...} itself.
# (scenario, battle file, who, spell id, level, what, source in the decomp)
SCRIPTED = [
    ('S1', 'X1BTL123', 'unit 0x80, the Lookover Wall Golem', 0x31, '1-2', 'Tremor L2, L1, then Rockfall, in turn; the scene makes the hit list (a 5 x 9 box around it)', 'decomp/s1/scenes/x1btl123.c:1051,1068'),
    ('S1', 'X1BTL123', 'unit 0x80, the Lookover Wall Golem', 0x32, '1', 'Rockfall on one of three 3 x 25 strips north of it that holds a unit (force members first)', 'decomp/s1/scenes/x1btl123.c:1135'),
    ('S1', 'X1BTL128', 'the Titan', 0x2D, '1', 'X-Laser at a unit picked from a table', 'decomp/s1/scenes/x1btl128.c:2000'),
    ('S1', 'X1BTL128', 'the Titan', 0x2E, '1', '*Hammer', 'decomp/s1/scenes/x1btl128.c:1914'),
    ('S1', 'X1BTL128', 'the Titan', 0x2F, '1', '*Boomerang', 'decomp/s1/scenes/x1btl128.c:1966'),
    ('S2', 'X1BTL215', 'a boss (Dark Kraken)', 0x38, '1', 'Bubble Breath (id 0x38) on the unit the AI search returns', 'decomp/s2/scenes/x1btl215.c:411,423'),
    ('S2', 'X1BTL215', 'a boss (Dark Kraken)', 0x39, '1', 'Black Breath', 'decomp/s2/scenes/x1btl215.c:443,451'),
    ('S2', 'X1BTL217', 'unit 0x8F (the Elbesem Temple Core)', 0x3C, '1', 'Electric Discharge on a list the scene builds', 'decomp/s2/scenes/x1btl217.c:383'),
    ('S3', 'X1BTL303', 'the gate units (0x8B and the gates 0x8C-0x8E)', 0x3D, '1', 'Negative Bolt on the units at the chosen gate', 'decomp/s3/scenes/x1btl303.c:468'),
    ('S3', 'X1BTL303', 'unit 0x8B', 0x03, '1', 'Spark on its own gates 0x8C-0x8E', 'decomp/s3/scenes/x1btl303.c:503,516'),
    ('S3', 'X1BTL304', 'unit 0x8D', 0x3D, '2', 'Negative Bolt L2 on every unit inside five rectangles (not itself) once flag 0x316 is set', 'decomp/s3/scenes/x1btl304.c:720'),
    ('S3', 'X1BTL308', 'units 0x89-0x8D (the cannons)', 0x42, '1', 'Bombardment on the weakest hero', 'decomp/s3/scenes/x1btl308.c:458'),
    ('S3', 'X1BTL309', 'units 0x84, 0x85 (Bulzome Golems)', 0x32, '1', 'Rockfall on every unit inside a 1-wide strip (state even)', 'decomp/s3/scenes/x1btl309.c:480'),
    ('S3', 'X1BTL309', 'units 0x84, 0x85 (Bulzome Golems)', 0x31, '1', 'Tremor on the ring 1-3 cells around a post (state odd)', 'decomp/s3/scenes/x1btl309.c:485'),
    ('S3', 'X1BTL309', 'unit 0x86 (a Bulzome Golem)', 0x32, '1', 'Rockfall on every unit inside one fixed row (28,36), 10 x 1', 'decomp/s3/scenes/x1btl309.c:537'),
    ('S3', 'X1BTL321', 'unit 0x80 (the boss)', 0x45, '1', 'Blizzard on every unit under its stones, once a round', 'decomp/s3/scenes/x1btl321.c:431'),
    ('S3', 'X1BTL328', 'unit 0xB0', 0x48, '1', 'Negative Flash (the Spark-element one, 0x48) on the units in a rectangle', 'decomp/s3/scenes/x1btl328.c:1378'),
    ('S3', 'X1BTL329', 'unit 0x90 and others', 0x21, '1-2', 'Negative Flash (dark) L1 / L2 on a ring pick', 'decomp/s3/scenes/x1btl329.c:932,936'),
    ('S3', 'X1BTL329', 'unit 0x90', 0x22, '1', 'Demon Breath', 'decomp/s3/scenes/x1btl329.c:929'),
    ('S3', 'X1BTL331', 'unit 0x80 (a Bulzome Golem)', 0x31, '1', 'Tremor on every unit 1-3 cells away, on a coin toss, unless flag 0x244', 'decomp/s3/scenes/x1btl331.c:33'),
    ('S3', "the player's turn menu", 'any unit with the "special" icon 93', 0x42, '1', 'Bombardment: icon 93 builds the act {1, 66, 1} (the cannons of battle 8)', 'decomp/s3/x007.c:4152'),
    ('PD', 'X1BTLP01', 'Dark Kraken', 0x38, '1', 'Bubble Breath', 'decomp/pd/scenes/x1btlp01.c:206,218'),
    ('PD', 'X1BTLP01', 'Dark Kraken', 0x39, '1', 'Black Breath', 'decomp/pd/scenes/x1btlp01.c:238,246'),
    ('PD', 'X1BTLP06', 'a Bulzome', 0x21, '2', 'Negative Flash L2, or Demon Breath (0x22) L1, by a coin toss', 'decomp/pd/scenes/x1btlp06.c:89,93'),
    ('PD', 'X1BTLP06', 'a Bulzome', 0x22, '1', '(as above)', 'decomp/pd/scenes/x1btlp06.c:93'),
    ('PD', 'X1BTLP07', 'a boss', 0x4A, '3', "the PD's Demon Breath (id 74) L3; a second {spell, level} table at +0x128 is also read (line 204)", 'decomp/pd/scenes/x1btlp07.c:142'),
    ('PD', 'X1BTLP08', 'a boss', 0x4A, '2', 'Demon Breath (74) L2, or Iom Beam (75) L1', 'decomp/pd/scenes/x1btlp08.c:150,154'),
    ('PD', 'X1BTLP08', 'a boss', 0x4B, '1', '(as above)', 'decomp/pd/scenes/x1btlp08.c:154'),
    ('PD', 'X1BTLP09', 'Zeon', 0x4C, '1', 'Poison Blow (76) L1, or Chaos (0x25) L2', 'decomp/pd/scenes/x1btlp09.c:76,80'),
    ('PD', 'X1BTLP09', 'Zeon', 0x25, '2', '(as above)', 'decomp/pd/scenes/x1btlp09.c:80'),
    ('PD', 'X1BTLP10', 'Darksol', 0x03, '4', 'Spark L4, Chaos L2 and Confuse L3', 'decomp/pd/scenes/x1btlp10.c:103,142'),
    ('PD', 'X1BTLP10', 'Darksol', 0x25, '2', '(as above)', 'decomp/pd/scenes/x1btlp10.c:111'),
    ('PD', 'X1BTLP10', 'Darksol', 0x0D, '3', '(as above)', 'decomp/pd/scenes/x1btlp10.c:115'),
]

# Engine code that tests a spell id (S3 X013 unless named). From decomp/s3/x013.c, x012.c, x007.c, docs/ENGINE_NOTES.md
# "Spell effects keyed by id", "Spell damage per target", "Spell ids past 0x49", docs/EXTENDED_SPELLS.md 2.2.
KEYED = {
    0x01: 'FIX_BLAZE_THAW (an option): Blaze thaws frozen feet (x013_spell_hit)',
    0x05: 'x013_spell_status case 5 (Soul Steal: the death roll, spell5_fx 0x06085280); x013_spell_exp (damage-style EXP); X012 x012_unit_spells and x012_usable_items put it in the attack lists',
    0x07: 'x013_spell_status: status 53 up (Support)',
    0x08: 'x013_spell_status: status 53 down (Slow)',
    0x09: 'x013_cast: Shining costs all the caster\'s MP; x013_spell_damage adds the caster\'s MP to the damage',
    0x0A: 'x013_spell_status: status 51 (Resist)',
    0x0B: 'x013_spell_status: status 52 (Attack)',
    0x0C: 'x013_spell_status: status 57 (Dispel)',
    0x0D: 'x013_spell_status: x013_confuse (level 1 vs higher use two luck tables)',
    0x0E: 'x013_spell_status: status 54 (Sleep)',
    0x0F: 'x013_spell_status: status 60 (Charm)',
    0x10: 'x013_spell_hit / x013_spell_attack: Drain level 1 takes HP, level 2 takes MP, levels 3-4 do not drain (the pack adds them)',
    0x11: 'x013_heal_amount cap (missing HP), x013_hp_message; X012 heals-first sort (row byte 1 = 2)',
    0x12: 'as Heal; level 4 power 255 = full heal',
    0x13: 'x013_spell_status case 19 (Chant: +0xA7 turns, +0xAC amount)',
    0x14: 'x013_spell_status case 20 (x013_cure: level 1 poison + paralysis, level 2+ the rest)',
    0x15: 'x013_spell_other case 21 (nothing in battle); x007_player_turn: Egress becomes act 97; X008 x008_magic_menu ends the menu',
    0x16: 'x013_heal_amount cap (HP), x013_hp_message',
    0x17: 'x013_heal_amount (MP: full at power 255), x013_hp_message (MP message 0x8C8)',
    0x18: 'x013_spell_status case 24 (x013_cure); X008 x008_field_effect',
    0x19: 'x013_spell_other case 25 (nothing); X008 x008_field_effect, x008_magic_menu',
    0x1A: 'x013_spell_other case 26: x013_stat_up (the level picks attack / defence / agility); X008 field effect',
    0x1B: 'x013_spell_other case 27: x013_move_luck_up (the level picks move or luck); X008 field effect',
    0x1C: 'x013_spell_other case 28: x013_max_up (the level picks max HP or max MP); X008 field effect',
    0x1D: 'x013_spell_other case 29: x013_level_up; X008 field effect',
    0x24: 'x013_spell_hit: Slow (status 53) after the damage',
    0x26: 'summon: in the divide-damage-by-targets list (0x060871EC) and X012 x012_ai_spell_score\'s set; X045 voice row by kind',
    0x27: 'summon: the divide list, X012 set, X045 voice',
    0x28: 'summon: the divide list, X012 set, X045 voice',
    0x29: 'summon: the divide list, X012 set, X045 voice',
    0x2A: 'x013_spell_status case 42 (Berserk, x013_say_8F2); X008 field effect',
    0x2B: 'x013_heal_amount cap (HP); x013_hp_message lacks it, so *Meat heals nothing (BUGS_AND_FIXES); X012 heals-first; in X012\'s divide set',
    0x2C: 'x013_spell_damage / x013_target_down: *Orb on monster class 0x46 = the target\'s HP',
    0x2D: 'in the divide list and X012\'s set (X-Laser\'s damage is split among its targets)',
    0x30: 'x013_spell_hit: Panic sets the level to 1 and confuses (id 48)',
    0x33: 'x013_heal_amount cap (HP), x013_hp_message',
    0x34: 'summon: divide list, X012 set, X045 voice',
    0x35: 'summon: divide list, X012 set, X045 voice',
    0x36: 'summon: divide list, X012 set, X045 voice',
    0x37: 'summon: divide list, X012 set, X045 voice',
    0x39: 'x013_spell_hit: Black Breath sets level 0 and confuses (id 57)',
    0x3A: 'x013_spell_status case 58 (Captured by Whip: damage, then Attack + Support)',
    0x3B: 'x013_cast / x013_use_item: Fake Charm casts a random summon of the first 12 (x013_random_summon 0x06083D64)',
    0x3E: 'summon: divide list, X012 set, X045 voice',
    0x3F: 'summon: divide list, X012 set, X045 voice',
    0x40: 'summon: divide list, X012 set, X045 voice (Penko, effect code 0x140)',
    0x41: 'summon: divide list, X012 set, X045 voice (Penn, effect code 0x040)',
    0x42: 'x007_player_turn: the menu\'s "special" icon 93 builds {1, 66, 1} (the cannons of battle 8); x007_action_subject shows spell 66 on an adjacent 0xB5; X014 x014_cast: no wait',
    0x31: 'scene hooks of X1BTL309 / X1BTL331 / S1 X1BTL123 test the range byte 9 as a marker; X013 reads the act list as given',
    0x32: 'scene hooks of X1BTL309 / S1 X1BTL123 test the range byte 8 as a marker; X014 x014_cast waits 0 frames (id 50); X014 0x0608BA8E',
    0x21: 'in the divide list (Negative Flash); X014 x014_cast waits 0 frames (id 33)',
    0x22: 'X014 x014_cast waits 0 frames (id 34)',
    0x3D: 'X014 x014_cast waits 0 frames (id 61)',
    0x44: 'x013_snow_freeze / x013_spell_hit: Ice Prison sets frozen feet (id 68); x013_snow_freeze skips it',
    0x46: 'x013_heal_amount cap (HP), x013_hp_message; x013_cast: on a target of a side other than 0 and 8 it becomes 0x49',
    0x48: 'X014 x014_cast waits 0 frames (id 72)',
    0x4C: 'PD only: x013_spell_status / x013_spell_hit case 76: strong poison after each hit (x013_status_59(1))',
}

# Item-only and scene-only spells' header groups that could share one id (see the report): id sets, what each level would be
MERGES = [
    ('M1', 'Egress + *Egress', [0x15, 0x19], 'frees 0x19', 'data only',
     'Angel Wing\'s use spell 0x19 becomes 0x15 level 1. Same kind (3), target (0) and handlers: x013_spell_other cases 21 and 25 both do nothing; X008 treats 21 and 25 alike. Item use charges no MP, so Egress\'s 8 MP is not charged to the item. Item and player cast share the look (the item\'s generic look 38 becomes Egress\'s).'),
    ('M2', 'Antidote + *Cure', [0x14, 0x18], 'frees 0x18', 'data only',
     'The two Antidote Herbs\' use spell 0x18 becomes 0x14 level 1 / 2. Same kind (129), target (2) and handler (x013_spell_status cases 20 and 24 both call x013_cure, which tests the level 0 vs higher). Differences that vanish: element (Light vs Earth: not read by a cure), formula byte, effect slot (the item\'s generic look 38 becomes Antidote\'s slot 0), range (Antidote has range 1 / 2, *Cure 1 / 1).'),
    ('M3', 'Electric Discharge + Negative Bolt', [0x3C, 0x3D], 'frees 0x3D', 'data + 2 scene constants',
     'Same header (target 3, kind 0, Spark, fixed damage) and the same effect slot 48. Negative Bolt\'s two levels carry the same numbers as Electric Discharge\'s levels 1-2 (range 5 / 6, area 5 / 6, power 10). The two scenes that name 61 (X1BTL303, X1BTL304) and Walcuray\'s monster slot (S3, PD) take 60; the cast banner then reads "Electric Discharge".'),
    ('M4', 'Bubble Breath (0x23)', [0x23], 'frees 0x23', 'none (reclaim)',
     'No force member, monster, item, weapon spell or scene uses id 0x23 on any of the four discs (the monsters that breathe Bubble Breath use 0x38). It can be given to a new spell as it stands.'),
    ('M5', 'The stat items: *Raise 1, *Raise 2, *Raise 3, *Level', [0x1A, 0x1B, 0x1C, 0x1D], 'frees 2 (8 effects in 2 ids of 4 levels)', 'data + small code (X013, X008)',
     'Same header (target 2, kind 131, Earth, fixed, effect slot 38). Today the id picks the handler (x013_spell_other 26-29) and the level picks the stat inside it (attack / defence / agility; move / luck; max HP / max MP). The new rule is "(id, level) picks the handler": a 4-entry map in x013_spell_other, the same map in X008 x008_field_effect, and the two message bases (0x8DB + level, 0x8DE + level) made per effect. Items: 8 use rows change (data).'),
    ('M6', 'The restores: *Restore + *Meat', [0x17, 0x2B], 'frees 0x2B', 'data + small code (X013)',
     '*Restore (MP at levels 1-3) and *Meat (HP, one level) share the header, but the cap in x013_heal_amount and the message in x013_hp_message are keyed by id (23 = MP, 22 / 43 / ... = HP). With (id, level) as the key *Meat becomes level 4 of *Restore. *Heal cannot join: it already uses all four levels.'),
    ('M7', 'The fixed-damage earth scenes: *Hammer, *Boomerang, Bombardment, Tremor', [0x2E, 0x2F, 0x42, 0x31], 'frees 3', 'data + fx-table rows + scene constants',
     'Same header (target 1, kind 0, Earth, fixed damage). One level each (Tremor\'s two levels hold the same numbers), so 4 levels in one id. Each level keeps its own look through four rows of the effect-code table (x013_fx_code 0x06086978: {id, level} -> a code whose low byte names the original spell, so the block is the original\'s: 35, 8, 64, 18). References to rewrite: S1 X1BTL128 (45-47), S1 X1BTL123 / S3 X1BTL309 / X1BTL331 (49), S3 X1BTL308 and x007 icon 93 (66), the Titan, Golem, Bulzome Golem and Cannon monster slots (data). The banner shows one name for all four unless the level picks the name (code).'),
    ('M8', 'The dark scene breaths: Demon Breath, Chaos, Panic, Black Breath', [0x22, 0x25, 0x30, 0x39], 'frees 3', 'data + small code + fx rows + scene constants',
     'Same header (target 1, kind 0, Dark, breath formula). Four levels in one id, effect blocks per level through fx rows (60, 56, 42, 9). Panic (48 -> level 1 confusion) and Black Breath (57 -> level 0 confusion) are keyed by id in x013_spell_hit; they become "(id, level)". X-Laser (0x2D) has the same header but is in the divide-damage list (a per-id flag), so it would need that list keyed by level too: left out. The PD\'s 0x4A-0x4C stay.'),
    ('M9', 'Berserk + Captured by Whip', [0x2A, 0x3A], 'frees 1', 'data + small code (X013 x013_spell_status)',
     'Both are kind 1 (status), target 2, Earth; cases 42 and 58 of x013_spell_status become (id, level) cases. The two scripts that use the Whip (items 0xFA) and the two Berserk items are item uses (levels explicit).'),
]
NOT_MERGEABLE = [
    ('Blessing 0x46 and 0x49', 'one spell by design: the cast set-up turns 0x46 into 0x49 on an enemy target (x013_cast), the second id exists only for that (kind: heal vs attack). Both are in use.'),
    ('Summons by element (Phoenix + Hell Dragon, Tiamat + Chaos Gate)', 'the header fits, but the summons sit in the divide-by-targets list, Fake Charm picks one of the first 12 by id, and X045 keys the cast voices by id, so a stacked id changes three more things; also the owner\'s Book2 lists all twelve as spells with their own icons.'),
    ('Fire / Blizzard / Thunder / Acid Breath and the others', 'the breath rows have their level counts used in Book2 (all four levels), so there is no room to stack another breath.'),
    ('Spells that a monster casts from its own slots through the AI', 'the AI casts every level from 1 to the monster\'s level that its MP pays (x012_castable 0x0607349C), so a stacked id given to a monster would also cast the lower levels, which are other spells. Only scene-scripted and item-driven casts name the level themselves.'),
]


def book2(path):
    import openpyxl
    wb = openpyxl.load_workbook(path, data_only=True)
    out = []
    for r in wb['Spells'].iter_rows(min_row=2, values_only=True):
        if r[1]:
            out.append(dict(element=r[0], name=str(r[1]).strip(), dist=list(r[2:6]), area=list(r[6:10]), dmg=list(r[10:14]),
                            cost=list(r[14:18]), behaviour=r[18], icon=r[19], anim=r[20]))
    return out


def num(v):
    try:
        return int(v)
    except (TypeError, ValueError):
        return None


class Model:
    def __init__(self, D):
        self.D = D
        self.sp = {sc: D.spells(sc) for sc in SC}
        self.row = {}
        for i in range(77):
            self.row[i] = self.sp['S3'].get(i) or self.sp['PD'].get(i)
        self.name = {i: self.row[i]['name'] for i in self.row}
        self.icons = {sc: {hx(r['spell']): r['icon'] for r in D.t(sc, 'spell_icons.csv')} for sc in ('S3', 'PD')}
        # the force's learned spells
        self.force = collections.defaultdict(lambda: collections.defaultdict(list))
        for sc in SC:
            for r in D.t(sc, 'character_classes.csv'):
                for k in range(1, 13):
                    s = hx(r['learn%d_spell' % k])
                    if s:
                        self.force[s][sc].append((r['character_name'], r['class_name'], hx(r['tier']), hx(r['learn%d_level' % k]), hx(r['learn%d_spell_level' % k])))
        # monsters (and where they stand)
        self.mon = collections.defaultdict(lambda: collections.defaultdict(list))
        for sc in SC:
            where = collections.defaultdict(set)
            for r in D.t(sc, 'battle_units.csv'):
                u = hx(r['unit'])
                if u is not None and u != 0xFFFF:
                    where[u].add(r['file'].replace('X1BTL', '').replace('.BIN', ''))
            for r in D.t(sc, 'monsters.csv'):
                mid = hx(r['id'])
                kinds = '/'.join(r['ai_slot%d' % k] for k in range(1, 7))
                for k in (1, 2, 3):
                    s = hx(r['spell%d' % k])
                    if s:
                        self.mon[s][sc].append((mid, r['name'], 'spell slot %d' % k, hx(r['spell%d_level' % k]), kinds, sorted(where.get(mid, []))))
                s = hx(r['weapon_spell'])
                if s:
                    self.mon[s][sc].append((mid, r['name'], 'weapon spell', hx(r['weapon_spell_level']), kinds, sorted(where.get(mid, []))))
        # items: use effects and weapon-spell rows
        self.items = collections.defaultdict(lambda: collections.defaultdict(list))
        for sc in SC:
            ws = {hx(r['row']): r for r in D.t(sc, 'weapon_spells.csv')}
            for r in D.t(sc, 'items.csv'):
                s = hx(r['use_spell'])
                if s:
                    self.items[s][sc].append((r['name'], 'use effect', 'level %s' % r['use_level']))
                for k in range(1, 5):
                    n = r['mod%d_name' % k]
                    if n.startswith('weapon spell'):
                        row = hx(r['mod%d_value' % k])
                        w = ws.get(row)
                        if w and hx(w['spell']):
                            self.items[hx(w['spell'])][sc].append((r['name'], 'weapon spell (row %d)' % row,
                                                                   'level by weapon skill ' + '/'.join(w['level_skill%d' % j] for j in range(4))))
        self.scr = collections.defaultdict(list)
        for t in SCRIPTED:
            self.scr[t[3]].append(t)

    # ---- text for one spell
    def force_text(self, i, sc):
        by = collections.OrderedDict()
        for ch, cls, tier, at, sl in self.force[i][sc]:
            by.setdefault(ch, []).append('L%s@%s' % (sl, at))
        return '; '.join('%s (%s)' % (c, ' '.join(sorted(set(v)))) for c, v in by.items())

    def mon_text(self, i, sc):
        by = collections.OrderedDict()
        for mid, nm, slot, lv, kinds, wh in self.mon[i][sc]:
            by.setdefault(nm, []).append('L%s' % lv if slot != 'weapon spell' else 'weapon L%s' % lv)
        return '; '.join('%s (up to %s)' % (c, ', '.join(sorted(set(v)))) for c, v in by.items())

    def item_text(self, i):
        names = collections.OrderedDict()
        for sc in SC:
            for nm, how, lv in self.items[i][sc]:
                names.setdefault((nm, how, lv), []).append(sc)
        return '; '.join('%s [%s, %s] %s' % (n, h, l, ''.join(x[1] for x in scs) if len(scs) < 4 else 'all') for (n, h, l), scs in names.items())

    def players(self, i):
        return [sc for sc in SC if self.force[i][sc]]

    def user_class(self, i):
        has = []
        if any(self.force[i][sc] for sc in SC):
            has.append('force')
        if any(self.mon[i][sc] for sc in SC):
            has.append('monsters')
        if any(self.items[i][sc] for sc in SC):
            has.append('items')
        if self.scr[i]:
            has.append('scenes')
        if i in KEYED and i in (0x15, 0x42, 0x3B, 0x46):
            has.append('engine')
        return has


def fmt_level(r, lv):
    rng = (hx(r['L%d_range_max' % lv]) or 0, hx(r['L%d_range_min' % lv]) or 0)
    return 'range %d-%d area %s MP %s power %s' % (rng[1], rng[0], r['L%d_area' % lv], r['L%d_mp' % lv], r['L%d_power' % lv])


def book2_rows(M, B):
    byname = {}
    for i in sorted(M.name):
        byname.setdefault(M.name[i], i)
    ids = {'Blessing': 0x46, 'Rockfall*': 0x32, 'Blizzard*': 0x45}
    out = []
    for n, b in enumerate(B, 1):
        nm = b['name']
        i = ids.get(nm, byname.get(nm))
        d = dict(n=n, name=nm, element=b['element'], id=i)
        if i is None:
            d.update(kind='new', diff='new spell', strict='-', rec='-')
            out.append(d)
            continue
        r = M.row[i]
        gl = int(r['levels'])
        diffs = []
        for lv in range(1, 5):
            rng = (hx(r['L%d_range_max' % lv]) or 0, hx(r['L%d_range_min' % lv]) or 0)
            g = dict(dist=rng[0] * 10 + rng[1], area=hx(r['L%d_area' % lv]), cost=hx(r['L%d_mp' % lv]), dmg=hx(r['L%d_power' % lv]))
            s = dict(dist=num(b['dist'][lv - 1]), area=num(b['area'][lv - 1]), cost=num(b['cost'][lv - 1]), dmg=num(b['dmg'][lv - 1]))
            if lv > gl:
                if any(s[k] for k in ('dist', 'cost', 'dmg')):
                    diffs.append('L%d added' % lv)
                continue
            dd = [k for k in ('dist', 'area', 'cost', 'dmg') if s[k] != g[k]]
            if dd:
                diffs.append('L%d %s' % (lv, ', '.join('%s %s -> %s' % (k, g[k], s[k]) for k in dd)))
        pl = M.players(i)
        d['diff'] = '; '.join(diffs) or 'same as the game'
        d['force'] = ''.join(x[1] for x in pl) or 'none'
        d['mon'] = ''.join(sc[1] for sc in SC if M.mon[i][sc]) or 'none'
        d['item'] = ''.join(sc[1] for sc in SC if M.items[i][sc]) or 'none'
        d['scr'] = len(M.scr[i])
        d['kind'] = 'force-learned' if pl else 'not learned by the force'
        d['strict'] = 'yes' if not pl else 'no'
        only_added = bool(diffs) and all(x.endswith('added') for x in diffs)
        if nm.endswith('*'):
            d['rec'] = 'yes (marked by you)'
        elif nm == 'Soul Steal':
            d['rec'] = 'yes: L1 and L2 change reach, area and damage (SPL0: more than added levels)'
        elif nm == 'Aura':
            d['rec'] = 'no: one MP value (SPL0: a small adjustment)'
        elif not pl and (not diffs or only_added):
            d['rec'] = 'no for now; yes the day its values change (enemies, items or scenes use the game row)'
        else:
            d['rec'] = 'no'
        out.append(d)
    return out


def build(a):
    import openpyxl
    from openpyxl.styles import Alignment, Font, PatternFill
    from openpyxl.utils import get_column_letter
    D = Data(a.data)
    M = Model(D)
    B = book2(a.book2)
    br = book2_rows(M, B)
    wb = openpyxl.Workbook()

    def sheet(title, head, rows, widths=None):
        ws = wb.create_sheet(title)
        ws.append(head)
        for r in rows:
            ws.append(list(r))
        for c in ws[1]:
            c.font = Font(bold=True)
            c.fill = PatternFill('solid', fgColor='DDDDDD')
            c.alignment = Alignment(wrap_text=True, vertical='top')
        for row in ws.iter_rows(min_row=2):
            for c in row:
                c.alignment = Alignment(wrap_text=True, vertical='top')
        for k in range(1, len(head) + 1):
            w = (widths or {}).get(k) or 16
            ws.column_dimensions[get_column_letter(k)].width = w
        ws.freeze_panes = 'C2' if len(head) > 3 else 'A2'
        return ws

    wb.remove(wb.active)
    # README
    ws = wb.create_sheet('Read me')
    for line in [
        'Spell list, 7 Dec 2026 (spl31). Every spell id 0-76 (the PD\'s 74-76 included) and who uses it in the four games.',
        'Sheets: Spells (one row per id), Book2 rows (your rows against the game: who needs a *), Force learns (every learn entry),',
        'Monsters, Items, Scripted casts (battle scene code), Engine keyed (code that tests an id), Merges (what could share an id).',
        'Levels are 1-based here. "Learned at" is the character level in the class row (X031 / X033 learn entries); a class row is a character x class.',
        'Monsters: "up to Ln" = the monster holds the spell at level n and the AI also casts the lower levels its MP pays. AI kinds = the six action-slot kinds of the monster',
        '(0 attack, 1 magic, 2 breath, 3 scene-scripted, 4 item, 5 status).',
        'S1 and S2 use other spells at four ids (0x09 Pacify, 0x10 Tsunami, 0x21 Wind Wing, 0x2B Holy Cane); nothing in their data uses those four.',
        'Scripted casts and engine-keyed ids were read from the decomp C by hand (the file and line are in the sheets); a scene that names a spell through a data table may be missed.',
        'Source of every other cell: the project data tables (Work/data/<disc>/*.csv) read by tools/data/spell_list_report.py. Nothing here is stored in the repository.']:
        ws.append([line])
    ws.column_dimensions['A'].width = 160

    # Spells
    head = ['Id', 'Id (dec)', 'Name', 'In S1 / S2 / S3 / PD', 'Element', 'Target byte', 'Kind byte', 'Formula', 'Levels', 'Level 1', 'Level 2', 'Level 3', 'Level 4',
            'Effect slot (S3)', 'Icon (S3 / PD)', 'Used by', 'Force S1', 'Force S2', 'Force S3', 'Force PD', 'Monsters S1', 'Monsters S2', 'Monsters S3', 'Monsters PD',
            'Items (use effect / weapon spell)', 'Scripted casts', 'Engine code that tests this id', 'Book2 row (name)', 'Book2 vs game', 'Needs a *?', 'Merge set']
    rows = []
    bn = {d['id']: d for d in br if d['id'] is not None and d['name'] != 'Blessing'}
    bn[0x46] = next((d for d in br if d['name'] == 'Blessing'), None)
    merge_of = {}
    for m in MERGES:
        for i in m[2]:
            merge_of[i] = m[0]
    for i in range(77):
        r = M.row[i]
        pres = ''.join(('Y' if i in M.sp[sc] else '-') for sc in SC)
        pres = ' / '.join(pres)
        lv = [fmt_level(r, k) if k <= int(r['levels']) else '' for k in range(1, 5)]
        scr = ' | '.join('%s %s %s L%s: %s [%s]' % (t[0], t[1], t[2], t[4], t[5], t[6]) for t in M.scr[i])
        b = bn.get(i)
        who = M.user_class(i)
        icon = M.icons['S3'].get(i) or M.icons['PD'].get(i) or ''
        needs = ('strict: %s; recommended: %s' % (b['strict'], b['rec'])) if b else ''
        rows.append(['0x%02X' % i, i, M.name[i], pres, r['element_name'], r['target'], r['kind'], r['formula'], r['levels'], *lv, r['effect_slot'], icon,
                     ', '.join(who) or 'nothing', M.force_text(i, 'S1'), M.force_text(i, 'S2'), M.force_text(i, 'S3'), M.force_text(i, 'PD'),
                     M.mon_text(i, 'S1'), M.mon_text(i, 'S2'), M.mon_text(i, 'S3'), M.mon_text(i, 'PD'), M.item_text(i), scr, KEYED.get(i, ''),
                     b['name'] if b else '', b['diff'] if b else '', needs, merge_of.get(i, '')])
    sheet('Spells', head, rows, {1: 7, 3: 18, 4: 12, 10: 28, 11: 28, 12: 28, 13: 28, 16: 20, 17: 26, 18: 26, 19: 30, 20: 30, 21: 26, 22: 26, 23: 30, 24: 30, 25: 40, 26: 50, 27: 50, 28: 18, 29: 30, 30: 24, 31: 10})

    # Book2
    rows = []
    for d in br:
        i = d['id']
        if i is None:
            rows.append([d['n'], d['name'], d['element'], '(new)', '', '', '', '', '', 'new id from 77', ''])
            continue
        rows.append([d['n'], d['name'], d['element'], '0x%02X' % i, d['kind'], d['strict'], d['force'], d['mon'], d['item'], d['diff'], d['rec']])
    sheet('Book2 rows', ['Book2 row', 'Name', 'Element', 'Game id', 'In the game', 'Monster / item / scene-only in the game (strict reading: needs a *)', 'Force learns it in (1 2 3 D = PD)', 'Monsters have it (1 2 3 D)', 'Items have it (1 2 3 D)', 'Your values against the game', 'Recommended: a new id (*)?'],
          rows, {2: 20, 5: 24, 6: 26, 10: 60, 11: 52})

    # Force learns
    rows = []
    for i in range(77):
        for sc in SC:
            for ch, cls, tier, at, sl in M.force[i][sc]:
                rows.append([sc, '0x%02X' % i, M.name[i], ch, cls, tier, at, sl])
    sheet('Force learns', ['Scenario', 'Spell id', 'Spell', 'Character', 'Class', 'Tier', 'Learned at character level', 'Spell level'], rows, {3: 18, 4: 16, 5: 18})

    # Monsters
    rows = []
    for i in range(77):
        for sc in SC:
            for mid, nm, slot, lv, kinds, wh in M.mon[i][sc]:
                rows.append([sc, '0x%02X' % i, M.name[i], '0x%02X' % mid, nm, slot, lv, kinds, ', '.join(wh)])
    sheet('Monsters', ['Scenario', 'Spell id', 'Spell', 'Monster id', 'Monster', 'Where', 'Level (holds up to)', 'AI kinds (6 slots)', 'Battles it stands in (X1BTL numbers)'], rows, {3: 18, 5: 20, 9: 40})

    # Items
    rows = []
    for i in range(77):
        for sc in SC:
            for nm, how, lv in M.items[i][sc]:
                rows.append([sc, '0x%02X' % i, M.name[i], nm, how, lv])
    sheet('Items', ['Scenario', 'Spell id', 'Spell', 'Item', 'How', 'Level'], rows, {3: 18, 4: 24, 5: 22, 6: 36})

    # Scripted
    rows = [[t[0], t[1], t[2], '0x%02X' % t[3], M.name[t[3]], t[4], t[5], t[6]] for t in SCRIPTED]
    sheet('Scripted casts', ['Scenario', 'Battle file / place', 'Who', 'Spell id', 'Spell', 'Level', 'What the scene does', 'Source (decomp)'], rows, {2: 18, 3: 36, 7: 70, 8: 40})

    # Engine keyed
    rows = [['0x%02X' % i, M.name[i], KEYED[i]] for i in sorted(KEYED)]
    rows.append(['(list)', 'Divide-damage list 0x060871EC', 'the 12 summons (38-41, 52-55, 62-65 decimal = 0x26-0x29, 0x34-0x37, 0x3E-0x41), Negative Flash 33 (0x21) and X-Laser 45 (0x2D); X012 x012_ai_spell_score scores them with the same set (plus *Meat 43)'])
    sheet('Engine keyed', ['Id', 'Spell', 'Code that tests this id'], rows, {2: 22, 3: 140})

    # Merges
    rows = []
    for m in MERGES:
        rows.append([m[0], m[1], ', '.join('%s %s' % ('0x%02X' % i, M.name[i]) for i in m[2]), m[3], m[4], m[5]])
    for t, why in NOT_MERGEABLE:
        rows.append(['-', 'Not mergeable: ' + t, '', '', '', why])
    sheet('Merges', ['Set', 'What', 'Ids', 'Ids freed', 'Cost', 'How and what it touches'], rows, {2: 40, 3: 40, 4: 20, 5: 24, 6: 120})
    wb.save(a.out)
    return M, br


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--data', required=True)
    ap.add_argument('--book2', required=True)
    ap.add_argument('--out', required=True)
    a = ap.parse_args()
    M, br = build(a)
    print('wrote', a.out, '(%d spells, %d Book2 rows)' % (len(M.name), len(br)))


if __name__ == '__main__':
    main()
