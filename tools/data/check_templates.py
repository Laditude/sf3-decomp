"""Content templates for the planned mods (docs/MOD_IDEAS_2026-11-17.md; the user, 18 Nov 2026: "Templates in a dedicated
folder would be useful, designed to append to the relevant data asset file").

    python tools/data/check_templates.py --make [--force]     write the templates to Work/templates (needs openpyxl)
    python -I tools/data/check_templates.py [FILE.xlsx ...]    check filled templates (default: every one in Work/templates)
    python -I tools/data/check_templates.py --structure        the nightly check: each template's columns against the
                                                               schema and the target files, and the example rows only

One xlsx per subject, a sheet per target file. A sheet's columns are the target's: the merged tables' stored columns
(data/overrides/<table>.csv) where the rows append to an existing table, else the new file's columns as the builder will
need them (the builder support is still to build: Work/templates/README.md). The schema below is the one place that says
what each column holds; --make writes it into each workbook's "How to fill" sheet. Id lists come from the merged tables
(Work/data/merged) at run time: no game data is in this file. Rows whose note starts with EXAMPLE are checked but skipped
by the builder. Reading needs only the standard library (a run with python -I); writing needs openpyxl."""
import os, sys, re, csv, glob, json, zipfile, argparse
import xml.etree.ElementTree as ET

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.normpath(os.path.join(HERE, '..', '..'))
PROJECT = os.path.dirname(os.path.dirname(REPO))
MERGED = os.path.join(PROJECT, 'Work', 'data', 'merged')
S3DATA = os.path.join(PROJECT, 'Work', 'data', 'S3')
TEMPLATES = os.path.join(PROJECT, 'Work', 'templates')
OVERRIDES = os.path.join(REPO, 'data', 'overrides')
GAIDEN = os.path.join(REPO, 'tools', 'builder', 'catalog', 'gaiden')

SCENARIOS = ('S1', 'S2', 'S3', 'PD')
STATS = ('level', 'max_hp', 'max_mp', 'attack', 'defence', 'agility', 'move', 'luck')
# combat animation codes of the character models (ENGINE_NOTES.md "Combat animations"; SF3Lib's PCAnimationType names)
ANIMS = {0x80: 'Special1 (all S3 models)', 0x90: 'Special2 (all S3 models; the default)', 0xA0: 'Special3 (383 of 384)',
         0x30: 'AttackClose (312)', 0x60: 'AttackFar (127)', 0x70: 'Counter (334)', 0x40: 'Magic (308)', 0x50: 'Item (376)',
         0xF0: 'Extra1 (19)', 0xF1: 'Extra2 (3)'}
LEVELS = ('1', '2', '3', '4', '5', 'I')
REWARD_KINDS = {
    'item': 'an item given: ref = item id (items, or a new weapon of craftable_weapons), amount = how many',
    'gold': 'gold given: amount', 'shop_back': 'a behind-the-counter list opens: ref = its shop_call (counter_shops)',
    'craft': 'a new weapon can be forged: ref = its id in craftable_weapons', 'merchant': 'a whole merchant opens: ref = '
    'its merchant key (any Merchants sheet)', 'magic': 'one magic merchant entry: ref = its entry',
    'special': 'one specials catalogue entry: ref = its index', 'trainer': 'one weapon-type trainer entry: ref = its entry',
    'other': 'anything else: describe it in note'}
NEW_HI = {'items': 0x1FF, 'specials': 0x1FF, 'monster_types': 0xFFFF}     # the id ranges (DATA_TABLES.md §4.1)


# ---------------------------------------------------------------------------------------------------------- the schema

def C(name, kind='num', help='', req=False):
    return dict(name=name, kind=kind, help=help, req=req)


def mirror_cols(table, kinds, req=(), drop=(), extra=()):
    """the stored columns of data/overrides/<table>.csv (the merged table's, docs/DATA_TABLES.md §11), in its order"""
    with open(os.path.join(OVERRIDES, table + '.csv'), encoding='utf-8', newline='') as f:
        head = next(csv.reader(f))
    cols = [C(n, kinds.get(n, 'num'), 'as in %s.csv (DATA_TABLES.md §11 %s)' % (table, table), n in req)
            for n in head if n not in drop and n != 'note' and not re.match(r'(S1|S2|S3|PD)_id$', n)]
    return cols + list(extra) + [C('note', 'text', 'free text, ignored; EXAMPLE marks the example row')]


NOTE = C('note', 'text', 'free text, ignored by the builder; a note starting with EXAMPLE marks the example row (skipped)')
# 22 Nov 2026 (open point 2): whether an entry is on sale from the start depends on the item; some unlock with a small scene
UNLOCK = [C('unlock', 'enum:start|reward', 'start = on sale from the start; reward = hidden until a challenge reward names it '
            '(Rewards sheet of challenge_battles.xlsx); blank = start'),
          C('unlock_scene', 'text', 'a small scene when it unlocks: say what happens in a few words (the scene itself is scene '
            'work, later); blank = no scene')]
BATTLE = C('battle', 'battle', 'the battle: scenario/battle id as in the Battles sheet (S3/0x51), or a Gaiden bank/id', True)
MERCHANTS = dict(name='Merchants', target='merchants.csv (new file, shared by the three merchant kinds)', keys=['merchant'],
                 help='Where each merchant stands. The scene work (an NPC, its talk) is separate.',
                 cols=[C('merchant', 'text', 'a short key you choose (magic1, smith_aspia ...)', True),
                       C('town', 'town', 'the town scene: scenario/file as in ids_towns (S3/X1BEERIN.BIN)')] + UNLOCK + [NOTE])


def schema():
    item_kinds = {'sf3sync_id': 'new:items', 'based_on': 'ref:items', 'name': 'text', 'description': 'text',
                  'type': 'ref:weapon_types', 'use_spell': 'ref:spells'}
    mon_kinds = dict({'sf3sync_id': 'new:monster_types', 'based_on': 'ref:monster_types', 'name': 'text',
                      'sprite_index': 'text', 'model': 'text', 'drop_item': 'ref:items', 'weapon': 'ref:items',
                      'accessory': 'ref:items'},
                     **{'spell%d' % i: 'ref:spells' for i in (1, 2, 3)}, **{'item%d' % i: 'ref:items' for i in (1, 2, 3, 4)},
                     **{'special%d' % i: 'ref:specials' for i in range(1, 13)})
    spec_kinds = {'sf3sync_id': 'new:specials', 'based_on': 'ref:specials', 'name': 'text'}
    force = [BATTLE, C('mode', 'enum:challenge|innovator', 'challenge (blank) = the preset force of the battle for levels 1-5 '
                       '(levels and promotions are set per battle, not per difficulty); innovator = Innovator\'s own set force: '
                       'no transferring units, no equipment or loadout changes'),
             C('place', 'int:1:30', "the battle's n-th force place (the placement table's force slots in order)", True),
             C('character', 'ref:characters', 'character id', True), C('class', 'ref:classes', 'class id', True),
             C('level', 'int:1:99', 'level', True), C('max_hp', 'int:1:999', 'base max HP (record +0x10)', True),
             C('max_mp', 'int:0:255', 'base max MP', True)]
    force += [C(s, 'int:0:255', 'base %s (record +0x14-+0x18)' % s, True) for s in ('attack', 'defence', 'agility', 'move', 'luck')]
    for i in (1, 2, 3):
        force += [C('spell%d' % i, 'ref:spells', 'spell slot %d (record +0x24: 3 slots)' % i),
                  C('spell%d_level' % i, 'int:1:4', 'its level (at most the spell\'s levels)')]
    force += [C('weapon', 'ref:items', 'weapon worn'), C('accessory', 'ref:items', 'accessory worn')]
    force += [C('item%d' % i, 'ref:items', 'item carried %d' % i) for i in (1, 2, 3, 4)]
    for i in (1, 2, 3, 4):
        force += [C('skill%d_type' % i, 'ref:weapon_types', 'weapon skill %d: weapon type (as characters.csv)' % i),
                  C('skill%d_points' % i, 'int:0:65535', 'its points (70 / 150 / 250 per level, as characters.csv)')]
    force += [C('friendship_weight', 'int:1:100', 'friendships are set in both modes, at random, weighted by the time this '
                'character would have been in the party by this battle; blank = the builder works the weight out from the '
                'story, a number overrides it')]
    vandal = [BATTLE,
              C('role', 'enum:change|add|boss', 'change = a listed slot of the story\'s placement (its monster, stats or place); '
                'add = a new slot past the story\'s last (more enemies); boss = a new boss: a new slot whose unit_type is a '
                'new Vandal type', True),
              C('table', 'int:1:5', 'the placement table (1-4 the fronts, 5 the alternate layout), as battle_units', True),
              C('slot', 'int:0:255', "the slot: the story's slot it replaces, or a new one past the last", True),
              C('unit_type', 'unittype', 'the enemy type (monster_types id, or a new one of Vandal types); none = remove '
                'the story\'s monster from this slot', True)]
    vandal += [C(n, k, 'as in battle_units.csv') for n, k in (
        ('x', 'int:-1:255'), ('y', 'int:-1:255'), ('item', 'ref:items'), ('drop', 'num'), ('group', 'num'),
        ('character', 'ref:characters'), ('arrival', 'num'), ('arrival_mode', 'num'), ('ai_mode', 'num'), ('facing', 'num'),
        ('side', 'num'), ('returns', 'num'), ('flags', 'num'), ('param', 'num'))] + [NOTE]
    return [
        dict(file='challenge_battles.xlsx', title='Challenge Battles', refs=['characters', 'classes', 'character_classes',
             'items', 'spells', 'weapon_types', 'monster_types'],
             intro='Every battle, at 4 difficulty levels (1-4), Vandal (5: a hand-made enemy set) and Innovator (I: a turn '
                   'limit, a requirement, a set force). Progress per battle is the best level won (0-5) plus an Innovator '
                   'flag (option B); rewards are cumulative (winning level k gives every reward of levels 1 to k), '
                   'Innovator rewards are per battle.',
             rules=['Forces are preset per battle (levels and promotions), not per difficulty. Innovator has a set force: no '
                    'transferring units, no equipment or loadout changes. Friendships are set in both modes, at random, weighted '
                    'by the time the character would have been in the party.',
                    'Innovator limits: turn limits only for now, set per battle.',
                    'Difficulty is global and uses the engine\'s presets (difficulty mods that change the presets are separate).',
                    'Vandal sets are a mix: changed slots (higher stats), new specials and magic, more enemies, new bosses. The '
                    'Vandal units sheet changes listed slots and adds units; Vandal types holds the new enemy types.'],
             waiting=['Your mod brief and the full challenge battle reward list: the forces, turn limits, Vandal sets and rewards '
                      'per battle, and which merchant entries each reward unlocks (with the small unlock scenes), are filled from them.'],
             sheets=[
                 dict(name='Battles', target='challenge_battles.csv (new file)', keys=['battle'], prefill='battles',
                      help='One row per battle, prefilled with the 124 story battles. Add Gaiden battles as bank/id rows.',
                      cols=[C('battle', 'battlekey', 'scenario/battle id (S3/0x51); Gaiden: the Gaiden\'s catalog id/battle '
                              'id (gaiden-aspia/0x01). Ids 0x00-0x7F per bank', True),
                            C('scenario', 'info', 'the story bank (info)'), C('battle_id', 'info', 'the battle id (info)'),
                            C('file', 'info', 'the battle\'s scene file (info)'), C('place', 'info', 'the scene\'s place (info)'),
                            C('force_places', 'info', 'force places in its placement table (info)'),
                            C('menu_name', 'text', 'the name the Challenge menu shows (blank: the place name)'), NOTE]),
                 dict(name='Difficulty', target='challenge_difficulty.csv (new file)', keys=['level'], prefill='difficulty',
                      help='Global, one for every battle, using the engine\'s own presets (22 Nov 2026): level k plays at the '
                           'engine difficulty named here. Difficulty mods that change the presets are separate; the unlocks are '
                           'meant to be fun. Only the name is yours.',
                      cols=[C('level', 'int:1:4', 'challenge level', True), C('name', 'text', 'its name in the menu'),
                            C('engine_difficulty', 'info', 'the game\'s difficulty setting it plays at (flags 0x11C/0x11D)'),
                            C('attack_boost', 'info', 'monsters\' attack + this fraction: the engine\'s own preset (X012)'),
                            C('defence_boost', 'info', 'monsters\' defence + this fraction: the engine\'s own preset (X012)'), NOTE]),
                 dict(name='Force', target='challenge_force.csv (new file)', keys=['battle', 'mode', 'place'],
                      help='The set force of a battle: levels, promotions, stats and inventory, one row per member, preset per '
                           'battle (not per difficulty). mode innovator rows are Innovator\'s own force (no transfers, no '
                           'equipment changes); a battle with none uses its challenge force locked the same way.',
                      cols=force + [NOTE]),
                 dict(name='Innovator', target='challenge_limits.csv (new file)', keys=['battle'],
                      help='Innovator\'s limit, per battle: a turn limit only for now (22 Nov 2026). Other requirements may '
                           'come later, each its own code.',
                      cols=[BATTLE, C('turn_limit', 'int:1:100', 'rounds allowed (the round counter stops at 100)', True), NOTE]),
                 dict(name='Vandal units', target='challenge_vandal_units.csv (new file; battle_units.csv\'s columns)',
                      keys=['battle', 'table', 'slot'],
                      help='Vandal\'s set is a mix (22 Nov 2026): mostly the story\'s enemies with higher stats (a changed slot '
                           'names a Vandal type), new specials and magic (in that type), more enemies (added slots) and new boss '
                           'monsters. Slots not listed keep the story\'s placement.', cols=vandal),
                 dict(name='Vandal types', target='monster_types.csv (new rows appended)', keys=['sf3sync_id'], mirror='monster_types',
                      help='New enemy types for Vandal sets: a based_on type plus the cells that change (stats; new specials '
                           'and spells in the special and spell columns; a boss is a type with its own sprite_index and model).',
                      cols=mirror_cols('monster_types', mon_kinds, req=('sf3sync_id', 'based_on'))),
                 dict(name='Rewards', target='challenge_rewards.csv (new file)', keys=[],
                      help='What winning gives, per battle and level. Level k\'s row is given at level k and above.',
                      cols=[BATTLE, C('level', 'enum:' + '|'.join(LEVELS), 'the level that first gives it (1-4, 5 Vandal, '
                              'I Innovator)', True),
                            C('kind', 'enum:' + '|'.join(REWARD_KINDS), 'what it is (How to fill lists the kinds)', True),
                            C('ref', 'text', 'what it names, by kind'), C('amount', 'int:0:9999999', 'how many / how much'),
                            NOTE])]),
        dict(file='magic_merchant.xlsx', title='Magic merchant', refs=['spells', 'classes', 'towns'],
             intro='Spells learned from the shop directly: the bought spell replaces one of the member\'s 3 spell slots, at '
                   'that slot\'s level, and only for a slot whose spell has the same number of levels (its pool). The '
                   'level-up then raises the slot\'s own spell. Prices are set per spell and spell level.',
             waiting=['Your mod brief and the reward list: which merchants and spells exist, and which unlock by reward.'],
             rules=['Price: each spell and spell level has its own price (Spell prices sheet); the price paid is the one for the '
                    'level of the slot the spell replaces (your 22 Nov answer).',
                    'Unlocking: per entry and per merchant, start or reward, with an optional small scene.'],
             sheets=[MERCHANTS,
                     dict(name='Magic merchant', target='magic_merchant.csv (new file)', keys=['entry'],
                          help='One row per spell a merchant sells. The price is not here: each spell and spell level has its '
                               'own price on the Spell prices sheet (22 Nov 2026), the one for the level of the slot it replaces.',
                          cols=[C('entry', 'int:1:9999', 'a number you choose, unique (rewards name it)', True),
                                C('merchant', 'merchant', 'the merchant (Merchants sheet)', True),
                                C('spell', 'ref:spells', 'the spell sold (ids_spells: levels = its pool)', True),
                                C('classes', 'refs:classes', 'only these classes may buy it (space-separated); blank = any')]
                               + UNLOCK + [NOTE]),
                     dict(name='Spell prices', target='magic_merchant_prices.csv (new file)', keys=['spell', 'level'],
                          prefill='spellprices',
                          help='Prefilled with every spell and each of its levels (the rows are for reading); give the price of '
                               'the ones a merchant sells. A bought spell costs the price of the spell at the level of the slot it '
                               'replaces; every level of a sold spell needs one.',
                          cols=[C('spell', 'info', 'the spell (info)'), C('spell_name', 'info', 'name (info)'),
                                C('level', 'info', 'the spell level (info)'),
                                C('price', 'int:0:9999999', 'gold for this spell at this level'), NOTE])]),
        dict(file='specials_merchant.xlsx', title='Specials merchant', refs=['specials', 'classes', 'towns', 'anims', 'monster_types'],
             intro='A 6th special slot: the catalogue holds up to 63 specials (record +0x7F bits 2-7 index it; 0 = none), '
                   'about 10-20 per merchant. A bought special applies with any weapon. New specials: new_specials.xlsx.',
             waiting=['Your mod brief and the reward list: the catalogue, its prices, and which entries unlock by reward.'],
             rules=['No refund: replacing a special gives no gold back; the price already includes it (your 22 Nov answer).',
                    'Icons: each catalogue entry\'s icon is the scaled-down sprite of an enemy that can use the special '
                    '(icon_monster). That enemy also indicates the classes that may replace it.',
                    'Unlocking: per entry and per merchant, start or reward, with an optional small scene.'],
             sheets=[MERCHANTS,
                     dict(name='Catalogue', target='specials_merchant.csv (new file)', keys=['index'],
                          help='One row per catalogue entry.',
                          cols=[C('index', 'int:1:63', 'the catalogue index (1-63), unique', True),
                                C('merchant', 'merchant', 'the merchant selling it (Merchants sheet)', True),
                                C('special', 'ref:specials', 'the special (specials, or new_specials.xlsx)', True),
                                C('classes', 'refs:classes', 'the classes that may learn it; blank = any (the icon\'s enemy indicates '
                                  'them)'),
                                C('price', 'int:0:9999999', 'gold: the whole cost; no refund is given for a replaced special, so '
                                  'it is rolled into this'),
                                C('icon_monster', 'ref:monster_types', 'an enemy type that can use the special (it holds the '
                                  'special, or for a new special the one it is based on): its sprite, scaled down, is the icon'),
                                C('anim', 'anim', 'its combat animation code (ids_anims); blank = Special2 0x90')]
                               + UNLOCK + [NOTE])]),
        dict(file='new_specials.xlsx', title='New specials', refs=['specials', 'effects'],
             intro='New specials for the personal specials and the specials merchant: a based_on special plus the cells '
                   'that change. The effect overlay has its own column (22 Nov 2026): blank plays the based_on special\'s.',
             rules=['Effect: a new special uses its own effect column, not the based_on special\'s overlay (your 22 Nov answer).'],
             sheets=[dict(name='New specials', target='specials.csv (new rows appended; effect: a new special_effects row)',
                          keys=['sf3sync_id'], mirror='specials',
                          help='One row per new special.',
                          cols=mirror_cols('specials', spec_kinds, req=('sf3sync_id', 'based_on'), extra=[
                              C('effect', 'ref:effects', 'the effect it plays: a special_effects key (ids_effects: its effect '
                                'type and variant); blank = the based_on special\'s effect. Becomes the new special\'s own '
                                'special_effects row'),
                              C('weapon_damage', 'enum:1', 'planned: 1 = the damage is the weapon\'s flat attack (item '
                                '+6, no weapon-skill bonus) instead of power1-3; never a counter')]))]),
        dict(file='personal_specials.xlsx', title='Personal specials', refs=['specials', 'anims'],
             intro='A 5th special per character, derived (no save bytes): ready when the character\'s stat reaches the '
                   'value. +10 to the critical chance, any weapon, never a counter. Five new columns of characters.csv.',
             rules=['The condition is stated per special: each row gives its own stat, value and promotion rule (your 22 Nov '
                    'answer); the rule says whether the stat counts at any tier or only once promoted.'],
             sheets=[dict(name='Personal', target='characters.csv (5 new columns, rows keyed by sf3sync_id)',
                          keys=['sf3sync_id'], prefill='characters',
                          help='Prefilled with every character; fill the rows that get one. New characters: add their id.',
                          cols=[C('sf3sync_id', 'ref:characters', 'the character', True),
                                C('character_name', 'info', 'name (info)'),
                                C('personal_stat', 'enum:' + '|'.join(STATS), 'the base stat the rule reads'),
                                C('personal_value', 'int:0:999', 'ready when the stat is at least this'),
                                C('personal_rule', 'enum:any_tier|promoted_or_stat', 'after a promotion (the level resets to 1): '
                                  'any_tier = the stat counts in any tier; promoted_or_stat = ready once promoted, or when the '
                                  'stat reaches the value. Stated per special'),
                                C('personal_special', 'ref:specials', 'the special (specials, or new_specials.xlsx)'),
                                C('personal_anim', 'anim', 'its combat animation code; blank = Special2 0x90'), NOTE])]),
        dict(file='weapon_trainers.xlsx', title='Weapon-type trainers', refs=['character_classes', 'weapon_types',
             'specials', 'combat_models', 'towns'],
             intro='A trainer gives a character a new weapon type in an empty weapon slot, with animations built for it. One row '
                   'per class row (each tier).',
             waiting=['Your mod brief and the reward list: the trainers, the new types and which unlock by reward.'],
             rules=['Only empty slots are filled, no slot is swapped (your 22 Nov answer): the slot named must be empty in the class '
                    'row (weapon_typeN = 0).',
                    'The Hero characters (the hero list: the Heroes who use the hero weapons) get no new weapon type; every other '
                    'character gets exactly one new type.',
                    'Unlocking: per entry and per merchant, start or reward, with an optional small scene.'],
             sheets=[MERCHANTS,
                     dict(name='Trainers', target='weapon_trainers.csv (new file; applied as character_classes '
                          'weapon_typeN of an empty slot and slotN_special1-3)', keys=['entry'], help='One row per new weapon type and class row.',
                          cols=[C('entry', 'int:1:9999', 'a number you choose (rows of one swap may share it)', True),
                                C('merchant', 'merchant', 'the trainer (Merchants sheet)', True),
                                C('character', 'ref:characters', 'the character', True),
                                C('class', 'ref:classes', 'the class row (ids_character_classes)', True),
                                C('slot', 'int:1:4', 'the EMPTY weapon slot filled (weapon_type1-4 = 0 in the class row)', True),
                                C('new_type', 'ref:weapon_types', 'the weapon type it gains', True)]
                               + [C('special%d' % i, 'ref:specials', 'the special learned at skill level %d' % i) for i in (1, 2, 3)]
                               + [C('model', 'text', 'the combat model holding the type\'s animations (as combat_models.csv: '
                                    'S3/X8PC01X.BIN:3, or a new file)', True), C('price', 'int:0:9999999', 'gold')] + UNLOCK + [NOTE])]),
        dict(file='craftable_weapons.xlsx', title='Craftable weapons', refs=['items', 'weapon_types', 'blacksmith'],
             intro='New weapons the blacksmith can forge: new items rows plus the craft columns; the builder adds each '
                   'to its material\'s row for its weapon type (blacksmith_materials).',
             waiting=['Your mod brief and the reward list: the new weapons and which unlock by reward.'],
             rules=['Unlocking: per weapon, start or reward, with an optional small scene (your 22 Nov answer: it depends on the item).'],
             sheets=[dict(name='Weapons', target='items.csv (new rows appended) + blacksmith_materials (the craft columns)',
                          keys=['sf3sync_id'], mirror='items', help='One row per new weapon.',
                          cols=mirror_cols('items', item_kinds, req=('sf3sync_id', 'based_on'), extra=[
                              C('craft_material', 'ref:items', 'the material that forges it (ids_blacksmith: 0x065 0x066 '
                                '0x067 0x11E)'),
                              C('craft_weight', 'int:1:65535', 'its weight in the row (chance = weight / the row\'s sum)'),
                              C('craft_price', 'int:0:9999999', 'the smith\'s price; blank = the row\'s'),
                              C('icon_of', 'ref:items', 'the item whose icon it shows; blank = based_on\'s')] + UNLOCK))]),
        dict(file='counter_shops.xlsx', title='Behind-the-counter shops', refs=['items'],
             intro='A second inventory per shop, sold when the player talks to the keeper from behind the counter.',
             waiting=['Your mod brief and the reward list: the back lists and which unlock by reward.'],
             rules=['Unlocking: per shop list, start or reward, with an optional small scene (your 22 Nov answer).'],
             sheets=[dict(name='Back counter', target='shop_lists.csv (a new list each) + shop_back_counter.csv (new file: '
                          'shop_call -> list)', keys=['shop_call'], prefill='shops',
                          help='Prefilled with every shop call (81). Fill items for the shops that get one; blank = none.',
                          cols=[C('shop_call', 'shopcall', 'the shop call (shop_calls.csv sf3sync_id)', True),
                                C('town', 'info', 'the scene\'s place (info)'), C('kind', 'info', 'weapon or item (info)'),
                                C('front_items', 'info', 'what the front sells (info)'),
                                C('items', 'refs:items', 'the back inventory: item ids in order, space-separated')]
                               + UNLOCK + [NOTE])]),
    ]


# ------------------------------------------------------------------------------------------------------- the tables

def read_csv(path):
    with open(path, encoding='utf-8-sig', newline='') as f:
        return list(csv.DictReader(f))


def table(name):
    return read_csv(os.path.join(MERGED, name + '.csv'))


def num(v):
    """an int from a cell ('0x54', '84', '84.0'), else None"""
    v = str(v).strip()
    if re.fullmatch(r'-?\d+(\.0+)?', v): return int(float(v))
    if re.fullmatch(r'0[xX][0-9a-fA-F]+', v): return int(v, 16)
    return None


class Tables:
    def __init__(self):
        self.t = {n: table(n) for n in ('items', 'spells', 'specials', 'classes', 'characters', 'weapon_types',
                                        'monster_types', 'character_classes', 'scenes', 'battle_units', 'shop_calls',
                                        'shop_lists', 'combat_models', 'special_effects', 'hero_list')}
        self.ids = {n: {num(r['sf3sync_id']): r for r in self.t[n]} for n in
                    ('items', 'spells', 'specials', 'classes', 'characters', 'weapon_types', 'monster_types')}
        self.ids['effects'] = {num(r['key']): r for r in self.t['special_effects']}
        self.heroes = {num(r['who']) for r in self.t['hero_list']}          # the Hero characters (X002 hero list, S3's ids)
        self.mon_specials = {k: {num(r['special%d' % i]) for i in range(1, 13) if num(r['special%d' % i] or '0')}
                             for k, r in self.ids['monster_types'].items()}
        self.slots = {}                                                      # the story's placement slots: (scenario, file, table)
        for r in self.t['battle_units']:
            self.slots.setdefault((r['scenario'], r['file'], r['table']), set()).add(num(r['slot']))
        self.cc = {tuple(num(x) for x in r['sf3sync_id'].split('/')): r for r in self.t['character_classes']}
        self.smith = read_csv(os.path.join(S3DATA, 'blacksmith_materials.csv'))
        self.battles, places = {}, {}
        for r in self.t['battle_units']:
            if num(r['unit']) == 0xFFFF:
                k = (r['scenario'], r['file'], r['table'])
                places[k] = places.get(k, 0) + 1
        for r in self.t['scenes']:
            b = num(r['battle'] or '0')
            if b:
                n = max([v for (s, f, t), v in places.items() if s == r['scenario'] and f == r['x1_name']] or [0])
                self.battles['%s/0x%02X' % (r['scenario'], b)] = dict(r, force_places=n)
        self.towns = {}
        for r in self.t['scenes']:
            if not num(r['battle'] or '0') and r['x1_name']:
                self.towns.setdefault('%s/%s' % (r['scenario'], r['x1_name']), r['place'])
        self.calls = {r['sf3sync_id']: r for r in self.t['shop_calls']}
        self.gaiden = set()
        for p in glob.glob(os.path.join(GAIDEN, '*.json')):
            try: self.gaiden.add(json.load(open(p, encoding='utf-8')).get('id'))
            except Exception: pass
        self.gaiden.discard(None)


# --------------------------------------------------------------------------------------------- reading an xlsx (stdlib)

def _colno(ref):
    n = 0
    for c in re.match(r'[A-Z]+', ref).group(0): n = n * 26 + ord(c) - 64
    return n - 1


def read_xlsx(path):
    """{sheet: [[cell text, ...], ...]} with the standard library only"""
    m = '{http://schemas.openxmlformats.org/spreadsheetml/2006/main}'
    r_ns = '{http://schemas.openxmlformats.org/officeDocument/2006/relationships}'
    out = {}
    with zipfile.ZipFile(path) as z:
        shared = []
        if 'xl/sharedStrings.xml' in z.namelist():
            for si in ET.fromstring(z.read('xl/sharedStrings.xml')).iter(m + 'si'):
                shared.append(''.join(t.text or '' for t in si.iter(m + 't')))
        rels = {r.get('Id'): r.get('Target') for r in ET.fromstring(z.read('xl/_rels/workbook.xml.rels'))}
        for sh in ET.fromstring(z.read('xl/workbook.xml')).iter(m + 'sheet'):
            target = rels[sh.get(r_ns + 'id')].lstrip('/')
            target = target if target.startswith('xl/') else 'xl/' + target
            rows = []
            for row in ET.fromstring(z.read(target)).iter(m + 'row'):
                cells = {}
                for c in row.iter(m + 'c'):
                    t, v = c.get('t'), c.find(m + 'v')
                    if t == 'inlineStr': val = ''.join(x.text or '' for x in c.iter(m + 't'))
                    elif v is None: val = ''
                    elif t == 's': val = shared[int(v.text)]
                    else: val = v.text or ''
                    if re.fullmatch(r'-?\d+\.0+', val): val = val.split('.')[0]
                    cells[_colno(c.get('r'))] = val.strip()
                n = int(row.get('r')) - 1
                while len(rows) < n: rows.append([])
                rows.append([cells.get(i, '') for i in range(max(cells) + 1)] if cells else [])
            out[sh.get('name')] = rows
    return out


# ------------------------------------------------------------------------------------------------------------ checking

class Check:
    def __init__(self, tb, structure_only=False):
        self.tb, self.structure_only, self.problems = tb, structure_only, []
        self.new = {'items': set(), 'specials': set(), 'monster_types': set()}
        self.keys = {'merchant': set(), 'magic': set(), 'special': set(), 'trainer': set(), 'shop_back': set(),
                     'battle': set(tb.battles)}
        self.rewards, self.rewards_n = set(), 0            # (kind, ref) the Rewards sheet names; how many real rows it has
        self.prices = set()                                # (spell, level) with a price
        self.new_base = {}                                 # a new special's based_on
        self.trainer_types = {}                            # character -> the new types its Trainers rows give

    def bad(self, where, msg): self.problems.append('%s: %s' % (where, msg))

    def sheets(self, files):
        """[(workbook schema, sheet schema, header, [(row number, {col: value})])] of the files given"""
        out, by_file = [], {w['file']: w for w in schema()}
        for path in files:
            w = by_file.get(os.path.basename(path))
            if not w:
                self.bad(os.path.basename(path), 'not a template this tool knows'); continue
            data = read_xlsx(path)
            for s in w['sheets']:
                where = '%s [%s]' % (w['file'], s['name'])
                if s['name'] not in data:
                    self.bad(where, 'sheet missing'); continue
                rows = data[s['name']]
                head = rows[0] if rows else []
                want = [c['name'] for c in s['cols']]
                if head[:len(want)] != want:
                    self.bad(where, 'columns differ from the schema: %s' % (', '.join(sorted(set(want) ^ set(head))) or 'order'))
                    continue
                recs = []
                for i, r in enumerate(rows[1:], 2):
                    rec = {c: (r[j] if j < len(r) else '') for j, c in enumerate(want)}
                    if not any(v for k, v in rec.items() if k != 'note' and _kind(s, k) != 'info'): continue
                    if self.structure_only and not rec.get('note', '').upper().startswith('EXAMPLE'): continue
                    recs.append((i, rec))
                out.append((w, s, head, recs))
        return out

    def run(self, files):
        got = self.sheets(files)
        for w, s, head, recs in got:                 # pass 1: the new ids and keys other sheets refer to
            for i, r in recs:
                for c in s['cols']:
                    if c['kind'].startswith('new:') and num(r[c['name']]) is not None:
                        self.new[c['kind'][4:]].add(num(r[c['name']]))
                if s['name'] == 'Merchants' and r['merchant']: self.keys['merchant'].add(r['merchant'])
                if s['name'] == 'Magic merchant': self.keys['magic'].add(num(r['entry']))
                if s['name'] == 'Catalogue': self.keys['special'].add(num(r['index']))
                if s['name'] == 'Trainers': self.keys['trainer'].add(num(r['entry']))
                if s['name'] == 'Back counter' and r['items']: self.keys['shop_back'].add(r['shop_call'])
                if s['name'] == 'Battles' and r['battle']: self.keys['battle'].add(r['battle'])
                if s['name'] == 'Rewards' and not r['note'].upper().startswith('EXAMPLE'):
                    self.rewards_n += 1
                    self.rewards.add((r['kind'], r['ref'] if r['kind'] in ('merchant', 'shop_back') else num(r['ref'])))
                if s['name'] == 'Spell prices' and r['price'] != '' and num(r['spell']) is not None:
                    self.prices.add((num(r['spell']), num(r['level'])))
                if s['name'] == 'New specials' and num(r['sf3sync_id']) is not None: self.new_base[num(r['sf3sync_id'])] = num(r['based_on'])
                if s['name'] == 'Trainers' and num(r['character']) is not None and num(r['new_type']) is not None:
                    self.trainer_types.setdefault(num(r['character']), set()).add(num(r['new_type']))
        for w, s, head, recs in got:
            if s.get('mirror'): self.mirror(w, s)
            seen = {}
            for i, r in recs:
                where = '%s [%s] row %d' % (w['file'], s['name'], i)
                for c in s['cols']: self.cell(where, c, r.get(c['name'], ''))
                if s['keys']:
                    k = tuple(r[x] for x in s['keys'])
                    if k in seen: self.bad(where, 'the same %s as row %d' % ('/'.join(s['keys']), seen[k]))
                    seen[k] = i
                self.rules(where, s['name'], r)
            if s['name'] == 'Trainers':
                for ch, ts in self.trainer_types.items():
                    if len(ts) > 1:
                        self.bad('%s [Trainers]' % w['file'], 'character %s gets %d new types (one new type each)' % (h(ch), len(ts)))
            if s['name'] == 'Catalogue':
                per = {}
                for i, r in recs: per[r['merchant']] = per.get(r['merchant'], 0) + 1
                for m, n in per.items():
                    if n > 20: self.bad('%s [Catalogue]' % w['file'], 'merchant %s sells %d specials (you said 20 at most)' % (m, n))
        return self.problems

    def mirror(self, w, s):
        """the sheet's columns are still the target's (data/overrides/<table>.csv)"""
        with open(os.path.join(OVERRIDES, s['mirror'] + '.csv'), encoding='utf-8', newline='') as f:
            head = set(next(csv.reader(f)))
        extra = {c['name'] for c in s['cols']} - head
        allowed = {'weapon_damage', 'craft_material', 'craft_weight', 'craft_price', 'icon_of', 'effect', 'unlock', 'unlock_scene'}
        if extra - allowed:
            self.bad('%s [%s]' % (w['file'], s['name']), 'columns no longer in %s.csv: %s' % (s['mirror'], ', '.join(sorted(extra - allowed))))

    def ref(self, tname, v):
        n = num(v)
        return n is not None and (n in self.tb.ids[tname] or n in self.new.get(tname, ()))

    def cell(self, where, c, v):
        k, name = c['kind'], c['name']
        if v == '':
            if c['req']: self.bad(where, '%s is required' % name)
            return
        if k in ('text', 'info'): return
        if k == 'num':
            if num(v) is None: self.bad(where, '%s: %r is not a number' % (name, v))
        elif k.startswith('int:'):
            lo, hi = (int(x) for x in k[4:].split(':'))
            if num(v) is None or not lo <= num(v) <= hi: self.bad(where, '%s: %r is not %d-%d' % (name, v, lo, hi))
        elif k == 'frac':
            if not re.fullmatch(r'0|\d+/\d+', v): self.bad(where, '%s: %r is not a fraction (0, 1/4 ...)' % (name, v))
        elif k.startswith('enum:'):
            if v not in k[5:].split('|'): self.bad(where, '%s: %r is not one of %s' % (name, v, k[5:].replace('|', ' ')))
        elif k == 'levels':
            for x in v.split():
                if x not in LEVELS: self.bad(where, '%s: %r is not one of %s' % (name, x, ' '.join(LEVELS)))
        elif k == 'anim':
            if num(v) not in ANIMS: self.bad(where, '%s: %r is not an animation code (ids_anims)' % (name, v))
        elif k.startswith('ref:'):
            if not self.ref(k[4:], v): self.bad(where, '%s: %r is not an id of %s' % (name, v, k[4:]))
        elif k.startswith('refs:'):
            for x in v.split():
                if not self.ref(k[5:], x): self.bad(where, '%s: %r is not an id of %s' % (name, x, k[5:]))
        elif k.startswith('new:'):
            t = k[4:]
            lo, hi = first_free(self.tb, t), NEW_HI[t]
            n = num(v)
            if n is None: self.bad(where, '%s: %r is not an id' % (name, v))
            elif n in self.tb.ids[t]: self.bad(where, '%s: %s is an existing %s id: this sheet only appends (free from 0x%X)' % (name, v, t, lo))
            elif not 0 <= n <= hi: self.bad(where, '%s: %s is past the last %s id 0x%X' % (name, v, t, hi))
        elif k == 'unittype':
            if v.lower() != 'none' and not self.ref('monster_types', v): self.bad(where, '%s: %r is not an enemy type' % (name, v))
        elif k == 'battle':
            if v not in self.keys['battle']: self.bad(where, '%s: %r is not in the Battles sheet' % (name, v))
        elif k == 'battlekey':
            m = re.fullmatch(r'([A-Za-z0-9_-]+)/0x([0-9A-Fa-f]{1,2})', v)
            if not m or int(m.group(2), 16) > 0x7F: self.bad(where, '%s: %r is not bank/0xNN (00-7F)' % (name, v))
            elif m.group(1) not in SCENARIOS and m.group(1) not in self.tb.gaiden:
                self.bad(where, '%s: bank %r is neither S1 S2 S3 PD nor a Gaiden id (%s)' % (name, m.group(1), ' '.join(sorted(self.tb.gaiden))))
        elif k == 'merchant':
            if v not in self.keys['merchant']: self.bad(where, '%s: %r is not in a Merchants sheet' % (name, v))
        elif k == 'town':
            if v not in self.tb.towns: self.bad(where, '%s: %r is not a scene of ids_towns' % (name, v))
        elif k == 'shopcall':
            if v not in self.tb.calls: self.bad(where, '%s: %r is not a shop call' % (name, v))

    UNLOCKED = {'Merchants': lambda r: ('merchant', r['merchant']), 'Magic merchant': lambda r: ('magic', num(r['entry'])),
                'Catalogue': lambda r: ('special', num(r['index'])), 'Trainers': lambda r: ('trainer', num(r['entry'])),
                'Weapons': lambda r: ('craft', num(r['sf3sync_id'])), 'Back counter': lambda r: ('shop_back', r['shop_call'])}

    def rules(self, where, sheet, r):
        """the few rules across columns"""
        tb = self.tb
        if sheet in self.UNLOCKED and not r.get('note', '').upper().startswith('EXAMPLE'):
            unlock = r.get('unlock') or 'start'
            if r.get('unlock_scene') and unlock != 'reward': self.bad(where, 'unlock_scene needs unlock = reward')
            if self.rewards_n:
                named = self.UNLOCKED[sheet](r) in self.rewards
                if unlock == 'reward' and not named: self.bad(where, 'unlock is reward but no Rewards row names this entry')
                if named and unlock != 'reward': self.bad(where, 'a Rewards row names this entry: set unlock to reward')
        if sheet == 'Force':
            ch, cl = num(r['character']), num(r['class'])
            if ch in tb.ids['characters'] and cl in tb.ids['classes'] and (ch, cl) not in tb.cc:
                self.bad(where, 'character %s has no class row %s (character_classes)' % (r['character'], r['class']))
            for i in (1, 2, 3):
                s, l = num(r['spell%d' % i]), num(r['spell%d_level' % i])
                if s in tb.ids['spells'] and l and l > num(tb.ids['spells'][s]['levels'] or '0'):
                    self.bad(where, 'spell%d: %s has %s levels' % (i, r['spell%d' % i], tb.ids['spells'][s]['levels']))
                if (s is None) != (l is None): self.bad(where, 'spell%d and spell%d_level go together' % (i, i))
            b = tb.battles.get(r['battle'])
            if b and num(r['place']) and num(r['place']) > b['force_places']:
                self.bad(where, 'place %s: the battle has %d force places' % (r['place'], b['force_places']))
        elif sheet == 'Vandal units':
            b = tb.battles.get(r['battle'])
            have = tb.slots.get((b['scenario'], b['x1_name'], r['table']), set()) if b else None
            slot = num(r['slot'])
            if have is not None and slot is not None:
                if r['role'] == 'change' and slot not in have:
                    self.bad(where, 'role change: slot %s is not in the story\'s table %s (it has %s-%s): use add' % (
                        r['slot'], r['table'], min(have or {0}), max(have or {0})))
                if r['role'] in ('add', 'boss') and slot in have:
                    self.bad(where, 'role %s: slot %s is in the story\'s table %s already: use change, or a slot past %d' % (
                        r['role'], r['slot'], r['table'], max(have)))
            if r['role'] in ('add', 'boss') and r['unit_type'].lower() == 'none': self.bad(where, 'role %s needs an enemy type' % r['role'])
            if r['role'] == 'boss' and num(r['unit_type']) not in self.new['monster_types']:
                self.bad(where, 'role boss: unit_type %s must be a new type of the Vandal types sheet' % r['unit_type'])
        elif sheet == 'Magic merchant':
            sp = tb.ids['spells'].get(num(r['spell']))
            if sp and not r['note'].upper().startswith('EXAMPLE') and not self.structure_only:
                for lv in range(1, (num(sp['levels'] or '0') or 1) + 1):
                    if (num(r['spell']), lv) not in self.prices:
                        self.bad(where, 'spell %s level %d has no price (Spell prices sheet)' % (r['spell'], lv))
        elif sheet == 'Catalogue':
            if r['icon_monster']:
                spc = num(r['special'])
                base = spc if spc in tb.ids['specials'] else self.new_base.get(spc)
                held = tb.mon_specials.get(num(r['icon_monster']), set())
                if base is not None and spc not in held and base not in held:
                    self.bad(where, 'icon_monster %s cannot use special %s (it holds %s)' % (
                        r['icon_monster'], r['special'], ' '.join(h(x, 3) for x in sorted(held)) or 'none'))
        elif sheet == 'Rewards':
            k, ref = r['kind'], r['ref']
            if k == 'item' and not self.ref('items', ref): self.bad(where, 'ref %r is not an item id' % ref)
            elif k == 'craft' and num(ref) not in self.new['items']: self.bad(where, 'ref %r is not a weapon of craftable_weapons' % ref)
            elif k in ('magic', 'special', 'trainer') and num(ref) not in self.keys[k]: self.bad(where, 'ref %r is not a %s entry' % (ref, k))
            elif k in ('merchant', 'shop_back') and ref not in self.keys[k]: self.bad(where, 'ref %r is not a %s key' % (ref, k))
            if k in ('item', 'gold') and not r['amount']: self.bad(where, 'amount is required for %s' % k)
        elif sheet == 'Personal':
            filled = [r[c] for c in ('personal_stat', 'personal_value', 'personal_special', 'personal_rule')]
            if any(filled) and not all(filled):
                self.bad(where, 'personal_stat, personal_value, personal_special and personal_rule go together (the condition is stated per special)')
        elif sheet == 'Trainers':
            ch, cl = num(r['character']), num(r['class'])
            if ch in tb.ids['characters'] and cl in tb.ids['classes'] and (ch, cl) not in tb.cc:
                self.bad(where, 'character %s has no class row %s' % (r['character'], r['class']))
            t = tb.ids['weapon_types'].get(num(r['new_type']))
            if t and t['kind'] != 'weapon': self.bad(where, 'new_type %s is not a weapon type' % r['new_type'])
            if ch in tb.heroes: self.bad(where, 'character %s is a Hero: Heroes get no new weapon type' % r['character'])
            row = tb.cc.get((ch, cl))
            if row and num(r['slot']):
                held = [num(row['weapon_type%d' % i] or '0') for i in (1, 2, 3, 4)]
                if held[num(r['slot']) - 1]:
                    self.bad(where, 'slot %s of this class row holds type %s: only empty slots are filled (empty: %s)' % (
                        r['slot'], h(held[num(r['slot']) - 1]), ' '.join(str(i + 1) for i, x in enumerate(held) if not x) or 'none'))
                if num(r['new_type']) in held: self.bad(where, 'new_type %s is one of the class row\'s types already' % r['new_type'])
        elif sheet == 'Weapons':
            t = tb.ids['weapon_types'].get(num(r['type']))
            if r['type'] and (not t or t['kind'] != 'weapon'): self.bad(where, 'type %s is not a weapon type' % r['type'])
            if r['craft_material']:
                rows = [s for s in tb.smith if num(s['material']) == num(r['craft_material'])]
                if not rows: self.bad(where, 'craft_material %s forges nothing (ids_blacksmith)' % r['craft_material'])
                elif t:
                    row = [s for s in rows if num(s['weapon_type']) == num(r['type'])]
                    if not row: self.bad(where, 'material %s has no row for type %s: a new row is needed' % (r['craft_material'], r['type']))
                    elif len(row[0]['weapons'].split()) >= 8: self.bad(where, 'the row for type %s holds 8 weapons already' % r['type'])
                if not r['craft_weight']: self.bad(where, 'craft_weight is required with craft_material')


def _kind(s, name):
    return next((c['kind'] for c in s['cols'] if c['name'] == name), 'text')


# ------------------------------------------------------------------------------------------------------------ writing

def h(n, w=2): return '0x%0*X' % (w, n)


def first_free(tb, t):
    return max(tb.ids[t]) + 1                                       # after the highest: gaps may be reserved


def ref_tabs(tb):
    """reference sheets: {name: (header, rows)} from the merged tables"""
    cc = [[r['sf3sync_id'], r['character_name'], r['class_name'], r['tier']] + [r['weapon_type%d' % i] for i in (1, 2, 3, 4)]
          + [r['slot%d_names' % i] for i in (1, 2, 3, 4)] for r in tb.t['character_classes']]
    return {
        'characters': (['sf3sync_id', 'name', 'start_class', 'classes'],
                       [[r['sf3sync_id'], r['name'], r['start_class'], r['classes']] for r in tb.t['characters']]),
        'classes': (['sf3sync_id', 'name', 'tier'], [[r['sf3sync_id'], r['name'], r['tier']] for r in tb.t['classes']]),
        'character_classes': (['character/class', 'character', 'class', 'tier', 'weapon_type1', 'weapon_type2', 'weapon_type3',
                               'weapon_type4', 'slot1 specials', 'slot2 specials', 'slot3 specials', 'slot4 specials'], cc),
        'items': (['sf3sync_id', 'name', 'type', 'type_name', 'price', 'attack', 'defence'],
                  [[r['sf3sync_id'], r['name'], r['type'], r['type_name'], r['price'], r['attack'], r['defence']] for r in tb.t['items']]),
        'spells': (['sf3sync_id', 'name', 'levels (its pool)'], [[r['sf3sync_id'], r['name'], r['levels']] for r in tb.t['spells']]),
        'specials': (['sf3sync_id', 'name', 'mode', 'trigger', 'power1', 'power2', 'power3'],
                     [[r['sf3sync_id'], r['name'], r['mode'], r['trigger'], r['power1'], r['power2'], r['power3']] for r in tb.t['specials']]),
        'effects': (['key (a special id)', 'name', 'effect_type', 'variant'],
                    [[r['key'], r['name'], r['effect_type'], r['variant']] for r in tb.t['special_effects']]),
        'weapon_types': (['sf3sync_id', 'name', 'kind'], [[r['sf3sync_id'], r['name'], r['kind']] for r in tb.t['weapon_types']]),
        'monster_types': (['sf3sync_id', 'name', 'level', 'max_hp', 'attack', 'defence', 'agility'],
                          [[r['sf3sync_id'], r['name'], r['level'], r['max_hp'], r['attack'], r['defence'], r['agility']] for r in tb.t['monster_types']]),
        'combat_models': (['character/tier/slot', 'character', 'model'],
                          [[r['sf3sync_id'], r['character_name'], r['model']] for r in tb.t['combat_models']]),
        'towns': (['town (scenario/file)', 'place'], [[k, v] for k, v in tb.towns.items()]),
        'anims': (['code', 'animation (models that have it)'], [[h(k), v] for k, v in ANIMS.items()]),
        'blacksmith': (['row', 'material', 'material_name', 'weapon_type', 'type_name', 'weapons', 'weapon_names', 'weights', 'price'],
                       [[r['row'], r['material'], r['material_name'], r['weapon_type'], r['type_name'], r['weapons'],
                         r['weapon_names'], r['weights'], r['price']] for r in tb.smith]),
    }


def prefill(tb, kind):
    if kind == 'battles':
        return [dict(battle=k, scenario=r['scenario'], battle_id=k.split('/')[1], file=r['x1_name'], place=r['place'],
                     force_places=str(r['force_places'])) for k, r in tb.battles.items()]
    if kind == 'difficulty':
        boosts = [('0', '0'), ('1/4', '0'), ('1/2', '1/4'), ('1/2', '1/2')]
        return [dict(level=str(i + 1), engine_difficulty=str(i), attack_boost=a, defence_boost=d,
                     note="the engine's own boosts for difficulty %d (X012 placement)" % i) for i, (a, d) in enumerate(boosts)]
    if kind == 'spellprices':
        return [dict(spell=r['sf3sync_id'], spell_name=r['name'], level=str(lv)) for r in tb.t['spells']
                for lv in range(1, (num(r['levels'] or '0') or 1) + 1)]
    if kind == 'characters':
        return [dict(sf3sync_id=r['sf3sync_id'], character_name=r['name']) for r in tb.t['characters']]
    if kind == 'shops':
        lists = {r['sf3sync_id']: r for r in tb.t['shop_lists']}
        out = []
        for r in tb.t['shop_calls']:
            lst = lists.get('%s/%s' % (r['scenario'], r['list']), {})
            out.append(dict(shop_call=r['sf3sync_id'], town=tb.towns.get('%s/%s' % (r['scenario'], r['file']), ''),
                            kind=r['kind'], front_items=lst.get('item_names', '')))
        return out
    return []


EX = 'EXAMPLE (real game data; the builder skips this row): '


def examples(tb):
    """one example row per sheet, from the merged tables: {(file, sheet): (row dict, match)}; match = the key of a
    prefilled row to fill instead of adding one"""
    out = {}
    syn = tb.t['characters'][0]
    cl = num(syn['start_class'])
    row = tb.cc[(num(syn['sf3sync_id']), cl)]
    battle = next(k for k in tb.battles if k.startswith('S3/'))
    f = dict(battle=battle, place='1', character=syn['sf3sync_id'], **{'class': syn['start_class']}, level=syn['start_level'],
             max_hp=row['hp_curve1'], max_mp=row['mp_curve1'], attack=row['attack_curve1'], defence=row['defence_curve1'],
             agility=row['agility_curve1'], move=row['move'], luck=row['luck'], weapon=syn['weapon'], accessory=syn['accessory'],
             note=EX + 'the character as it joins: its start row (class, level, gear, skills) and the class row base stats '
             '(<stat>_curve1, move, luck)')
    if num(row['learn1_level'] or '0') and num(row['learn1_level']) <= num(syn['start_level']):
        f.update(spell1=row['learn1_spell'], spell1_level=row['learn1_spell_level'])
    for i in (1, 2, 3, 4):
        if num(syn['item%d' % i]): f['item%d' % i] = syn['item%d' % i]
        if num(syn['skill%d_type' % i]): f.update({'skill%d_type' % i: syn['skill%d_type' % i], 'skill%d_points' % i: syn['skill%d_points' % i]})
    out[('challenge_battles.xlsx', 'Force')] = (f, None)
    out[('challenge_battles.xlsx', 'Innovator')] = (dict(battle=battle, turn_limit='100', note=EX + "100 is the round counter's own limit"), None)
    b = tb.battles[battle]
    unit = next(u for u in tb.t['battle_units'] if u['scenario'] == 'S3' and u['file'] == b['x1_name'] and num(u['unit']) < 0xFFFD)
    mt = next(m for m in tb.t['monster_types'] if num(m['S3_id'] or '-1') == num(unit['unit']))
    out[('challenge_battles.xlsx', 'Vandal units')] = (dict(
        {k: unit[k] for k in ('table', 'slot', 'x', 'y', 'item', 'drop', 'group', 'character', 'arrival', 'arrival_mode',
                              'ai_mode', 'facing', 'side', 'returns', 'flags', 'param')},
        battle=battle, role='change', unit_type=mt['sf3sync_id'], note=EX + "the battle's first monster placement, unchanged"), None)
    new_m = h(first_free(tb, 'monster_types'), 3)
    vt = {k: mt[k] for k in mt if k not in ('sf3sync_id', 'name', 'based_on')}
    vt.update(sf3sync_id=new_m, based_on=mt['sf3sync_id'], note=EX + 'a copy of that enemy type (change the cells you want; '
              'name blank keeps the based_on name)')
    out[('challenge_battles.xlsx', 'Vandal types')] = (vt, None)
    herb = tb.t['shop_lists'][0]['items'].split()[0]
    out[('challenge_battles.xlsx', 'Rewards')] = (dict(battle=battle, level='1', kind='item', ref=h(num(herb), 3), amount='1',
                                                       note=EX + 'the first item of S3 shop list 0 (the reward itself is a sample)'), None)
    town = '%s/%s' % (tb.t['shop_calls'][0]['scenario'], tb.t['shop_calls'][0]['file'])
    for wb in ('magic_merchant.xlsx', 'specials_merchant.xlsx', 'weapon_trainers.xlsx'):
        out[(wb, 'Merchants')] = (dict(merchant='example', town=town, note=EX + 'a town with a shop call'), None)
    spell = next(r for r in tb.t['spells'] if num(r['levels']) == 4)
    out[('magic_merchant.xlsx', 'Magic merchant')] = (dict(entry='1', merchant='example', spell=spell['sf3sync_id'],
                                                           note=EX + 'a 4-level spell; its prices go on Spell prices'), None)
    sp = row['slot1_special1']
    icon = next((m['sf3sync_id'] for m in tb.t['monster_types'] if num(sp) in tb.mon_specials.get(num(m['sf3sync_id']), ())), '')
    out[('specials_merchant.xlsx', 'Catalogue')] = (dict(index='1', merchant='example', special=sp, classes=syn['start_class'],
                                                         icon_monster=icon, note=EX + "the first special of the class row's weapon "
                                                         'slot 1; its icon is the first enemy type that holds it'), None)
    srow = tb.ids['specials'][num(sp)]
    ns = {k: srow[k] for k in srow if k not in ('sf3sync_id', 'name', 'based_on')}
    ns.update(sf3sync_id=h(first_free(tb, 'specials'), 3), based_on=sp, note=EX + 'a copy of that special (name blank keeps its name)')
    out[('new_specials.xlsx', 'New specials')] = (ns, None)
    out[('personal_specials.xlsx', 'Personal')] = (dict(personal_stat='level', personal_value='20', personal_special=sp,
                                                        personal_rule='any_tier', personal_anim='0x90', note=EX + "ids from the game: the class's first "
                                                        'slot-1 special; the stat and value are a sample'), syn['sf3sync_id'])
    # a trainer: a character (not a Hero) with an empty weapon slot gains a type another class row has, with that row's specials
    src = next(r for r in tb.t['character_classes'] if num(r['weapon_type1']) and tb.ids['weapon_types'][num(r['weapon_type1'])]['kind'] == 'weapon'
               and num(r['weapon_type1']) >= 0x46)
    dst = next(r for r in tb.t['character_classes'] if num(r['tier']) == 0 and num(r['character']) not in tb.heroes
               and num(r['character']) != num(src['character']) and not num(r['weapon_type4'] or '0')
               and num(src['weapon_type1']) not in [num(r['weapon_type%d' % i] or '0') for i in (1, 2, 3, 4)])
    model = next((m['model'] for m in tb.t['combat_models'] if m['sf3sync_id'] == '%s/0/0' % src['character']), '')
    out[('weapon_trainers.xlsx', 'Trainers')] = (dict(entry='1', merchant='example', character=dst['character'], **{'class': dst['class']},
        slot='4', new_type=src['weapon_type1'], special1=src['slot1_special1'], special2=src['slot1_special2'],
        special3=src['slot1_special3'], model=model, note=EX + "the empty 4th weapon slot gains another class row's slot-1 type, with "
        "that row's specials; the model is that row's character's (a recycled model, to show the format)"), None)
    smith = tb.smith[0]
    wid = smith['weapons'].split()[0]
    it = tb.ids['items'][num(wid)]
    with open(os.path.join(OVERRIDES, 'items.csv'), encoding='utf-8', newline='') as fh:
        icols = next(csv.reader(fh))
    wp = {k: it[k] for k in icols if k in it and k not in ('sf3sync_id', 'name', 'description', 'based_on')}
    wp.update(sf3sync_id=h(first_free(tb, 'items'), 3), based_on=it['sf3sync_id'], craft_material=h(num(smith['material']), 3),
              craft_weight=smith['weights'].split()[0], note=EX + "a copy of the first weapon of the blacksmith's first row, "
              'with its weight (name blank keeps the based_on name)')
    out[('craftable_weapons.xlsx', 'Weapons')] = (wp, None)
    call = next(r for r in tb.t['shop_calls'] if r['scenario'] == 'S3')
    lst = next(r for r in tb.t['shop_lists'] if r['sf3sync_id'] == 'S3/%s' % call['list'])
    out[('counter_shops.xlsx', 'Back counter')] = (dict(items=lst['items'], note=EX + 'the front list repeated'), call['sf3sync_id'])
    return out


def how_to(ws, w, styles, tb):
    bold, wrap = styles
    lines = [(w['title'], True), (w['intro'], False), ('', False)]
    if w.get('rules'):
        lines += [('Rules from your 22 Nov 2026 answers', True)] + [('- ' + x, False) for x in w['rules']] + [('', False)]
    if w.get('waiting'):
        lines += [('WAITING (still open, not decided)', True)] + [('- ' + x, False) for x in w['waiting']] + [('', False)]
    lines += [('How the rows are used', True),
             ('Each sheet below is one target file. Its rows are appended to that file by the builder (support still to '
              'build: Work/templates/README.md). Rows keyed by an existing id change that entry; the sheets that add new '
              'entries (new ids) only append.', False),
             ('Ids are hex (0x54) or decimal; lists are space-separated. Blank = none / the default. The ids_ sheets list '
              'the merged tables\' ids (Work/data/merged). A row whose note starts with EXAMPLE is checked but skipped: delete it, or clear its note to keep it.', False),
             ('Check a filled file (from the repository folder): python -I tools/data/check_templates.py "%s"'
              % os.path.join(TEMPLATES, w['file']), False), ('', False)]
    r = 1
    for text, b in lines:
        ws.cell(r, 1, text)
        if b: ws.cell(r, 1).font = bold
        ws.cell(r, 1).alignment = wrap
        r += 1
    for s in w['sheets']:
        ws.cell(r, 1, 'Sheet "%s" -> %s' % (s['name'], s['target'])).font = bold
        r += 1
        ws.cell(r, 1, s['help']).alignment = wrap
        r += 1
        for j, t in enumerate(('column', 'meaning', 'allowed values', 'required')):
            ws.cell(r, 1 + j, t).font = bold
        r += 1
        for c in s['cols']:
            ws.cell(r, 1, c['name']); ws.cell(r, 2, c['help']).alignment = wrap
            ws.cell(r, 3, allowed(c['kind'], tb)).alignment = wrap; ws.cell(r, 4, 'yes' if c['req'] else '')
            r += 1
        if s['name'] == 'Rewards':
            for k, v in REWARD_KINDS.items():
                ws.cell(r, 1, 'kind ' + k); ws.cell(r, 2, v).alignment = wrap
                r += 1
        r += 1
    ws.column_dimensions['A'].width = 34
    ws.column_dimensions['B'].width = 90
    ws.column_dimensions['C'].width = 46
    ws.column_dimensions['D'].width = 9


def allowed(k, tb):
    if k.startswith('int:'): return '%s to %s' % tuple(k[4:].split(':'))
    if k.startswith('enum:'): return ' '.join(k[5:].split('|'))
    if k.startswith('ref:'): return 'a %s id (ids_%s)' % (k[4:], k[4:])
    if k.startswith('refs:'): return '%s ids, space-separated (ids_%s)' % (k[5:], k[5:])
    if k.startswith('new:'):
        return 'a new %s id, not an existing one: free from 0x%X (up to 0x%X)' % (k[4:], first_free(tb, k[4:]), NEW_HI[k[4:]])
    return {'num': 'a number (hex or decimal)', 'text': 'text', 'info': '(prefilled, for reading)', 'frac': '0, 1/4, 1/2 ...',
            'levels': ' '.join(LEVELS), 'anim': 'an animation code (ids_anims)', 'battle': 'a battle key of the Battles sheet',
            'battlekey': 'bank/0xNN', 'merchant': 'a merchant key of the Merchants sheet', 'town': 'scenario/file (ids_towns)',
            'shopcall': 'a shop call key (prefilled)', 'unittype': 'an enemy type id or none'}.get(k, k)


def make(force=False):
    import openpyxl
    from openpyxl.styles import Font, PatternFill, Alignment
    from openpyxl.worksheet.datavalidation import DataValidation
    from openpyxl.utils import get_column_letter
    tb = Tables()
    os.makedirs(TEMPLATES, exist_ok=True)
    refs, ex = ref_tabs(tb), examples(tb)
    bold, wrap = Font(bold=True), Alignment(wrap_text=True, vertical='top')
    head_fill, ex_fill, info_fill = PatternFill('solid', fgColor='D9E1F2'), PatternFill('solid', fgColor='FFF2CC'), PatternFill('solid', fgColor='EDEDED')
    made = []
    for w in schema():
        path = os.path.join(TEMPLATES, w['file'])
        if os.path.exists(path) and not force:
            print('kept (exists; --force to rewrite): %s' % path); continue
        wb = openpyxl.Workbook()
        how_to(wb.active, w, (bold, wrap), tb)
        wb.active.title = 'How to fill'
        for s in w['sheets']:
            ws = wb.create_sheet(s['name'])
            names = [c['name'] for c in s['cols']]
            for j, n in enumerate(names, 1):
                c = ws.cell(1, j, n)
                c.font, c.fill = bold, head_fill
                ws.column_dimensions[get_column_letter(j)].width = max(10, min(40, len(n) + 4))
            rows = prefill(tb, s.get('prefill'))
            e, match = ex.get((w['file'], s['name']), (None, None))
            ex_row = None
            if e is not None and match is not None:
                for i, r in enumerate(rows):
                    if match in r.values(): r.update(e); ex_row = i
            elif e is not None:
                rows.insert(0, e); ex_row = 0
            for i, r in enumerate(rows):
                for j, n in enumerate(names, 1):
                    c = ws.cell(i + 2, j, str(r.get(n, '')) if r.get(n, '') != '' else None)
                    if i == ex_row: c.fill = ex_fill
                    elif s['cols'][j - 1]['kind'] == 'info': c.fill = info_fill
            last = max(len(rows) + 1, 300)
            for j, col in enumerate(s['cols'], 1):
                L = get_column_letter(j)
                for i in range(2, last + 1): ws['%s%d' % (L, i)].number_format = '@'
                if col['kind'].startswith('enum:'):
                    dv = DataValidation(type='list', formula1='"%s"' % ','.join(col['kind'][5:].split('|')), allow_blank=True)
                    ws.add_data_validation(dv); dv.add('%s2:%s%d' % (L, L, last))
            ws.freeze_panes = 'B2'
        for name in w['refs']:
            head, rows = refs[name]
            ws = wb.create_sheet('ids_' + name)
            for j, n in enumerate(head, 1):
                c = ws.cell(1, j, n); c.font, c.fill = bold, head_fill
                ws.column_dimensions[get_column_letter(j)].width = 14 if j == 1 else 24
            for i, r in enumerate(rows, 2):
                for j, v in enumerate(r, 1): ws.cell(i, j, v)
            ws.freeze_panes = 'A2'
        wb.save(path)
        made.append(path)
        print('wrote %s' % path)
    return made


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('files', nargs='*', help='filled templates (default: every one in Work/templates)')
    ap.add_argument('--make', action='store_true', help='write the templates to Work/templates')
    ap.add_argument('--force', action='store_true', help='with --make: rewrite existing templates')
    ap.add_argument('--structure', action='store_true', help='check the columns and the example rows only (nightly)')
    a = ap.parse_args()
    if a.make:
        make(a.force); return 0
    files = a.files or sorted(glob.glob(os.path.join(TEMPLATES, '*.xlsx')))
    files = [f for f in files if not os.path.basename(f).startswith('~$')]
    if not files:
        print('no templates in %s (python tools/data/check_templates.py --make)' % TEMPLATES); return 0
    problems = Check(Tables(), a.structure).run(files)
    for p in problems: print(p)
    print('%d problem(s) in %d template(s)%s' % (len(problems), len(files), ' (structure and examples only)' if a.structure else ''))
    return 1 if problems else 0


if __name__ == '__main__':
    sys.exit(main())
