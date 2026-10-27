"""What a randomizer character pack holds: every source file (and the few values) the converter needs
to put a new character into a slot, per promotion stage. The importer (importer.py) lists these, shows
them (viewer.py) and keeps the paths in a manifest (character.json); docs/RANDOMIZER.md explains where
each piece goes.

The layout follows the disc (S3, measured by the modelling side and by us, 27 Oct 2026; S1/S2/PD pack
the same pieces differently):
- portrait: KAO dialogue faces are 64 x 64, 8-bit with one 256-colour palette. Blinking and talking
  come from a sheet of 6 x 2 cells of the face's size: row 0 the base, blink base, blink 1 and 3,
  blink 2; row 1 talk 1-5 and talk base (still faces have none). The status portrait (FACE64,
  15-bit) is the same picture, the menu face (FACE32) a 32 x 32 one.
- map sprites: one PNG a frame, `<pose> <n>_<direction>.png`, a folder a set. The field set (CBF:
  towns, cutscenes) is 11 poses in 4 directions, Walking 1-5, Idle (Field) 1-2, Nodding 1-2,
  ShakingHead 1-2 (or, as Julian's is named, Walking 1-4 and Idle (Field) 1-3); the leaders' (Synbios,
  Julian, Medion, Jade, Leon) also come in 6 directions. The battle map figure (CBP) is Walking 1-5
  and Idle (Battle) 1-3 in 6 directions; the 12-frame small battle set (Idle (Battle) 1-3 in 4) and
  the small field set are cut from these. Flyers: Flying 1-5 in 6 directions, or Flying 1, 3, 5 in
  4. Directions SSE, ESE, ENE, NNE, then S and N (the rest are mirrored). A set's frames are all one
  size, which may differ between a character's sets (S3's character 51: field 40 x 40, battle
  figure 48 x 40). SF3's own frames use a median of 372 colours each, so there is no colour cap:
  what counts is the encoded size (a set written into a room sheet must fit the bytes of the set it
  replaces, or loses poses).
- combat model: one X8PC sub-model (x8view.py) per stage and weapon type, its animations inside; at
  most 4 weapon types. Every S3 model has Idle, Hurt, Block, Item and Specials 1-3; the rest follow
  the weapon and class (codes as SF3Lib's PCAnimationType).
"""

STAGES = [('U', 'Unpromoted'), ('P1', 'Promotion 1'), ('P2', 'Promotion 2')]
STAGES_BY_SCENARIO = {'S1': ['U', 'P1'], 'S2': ['U', 'P1'], 'S3': ['U', 'P1', 'P2'], 'PD': ['U', 'P1', 'P2']}
POOLS = ['Same scenario', 'Shining Force III story', 'Shining the Holy Ark', 'Shining Force 1', 'Shining Force 2',
         'Shining Force Gaiden', 'Shining Wisdom', 'Shining in the Darkness', 'Original', 'Other']   # suggestions: free text
DIRECTIONS = {4: ['SSE', 'ESE', 'ENE', 'NNE'], 6: ['SSE', 'ESE', 'ENE', 'NNE', 'S', 'N']}
FRAME_SIZES = [(40, 40), (48, 40), (40, 32), (48, 48), (56, 40), (48, 32)]   # the disc's, commonest first
MAX_WEAPONS = 4
MAX_ATTACK_ANIMS = 8     # attack-chunk animations per model (X014; no S3 model has more)
MAX_BODY_POLYGONS = 512  # no disc model has more

# options that make conditional items required
OPTIONS = [
    ('leader', 'Can lead (6-direction field set)'),
    ('flies', 'Flies (Flying map frames)'),
    ('melee', 'Attacks at close range (Attack close)'),
    ('ranged', 'Attacks at range, e.g. bows (Attack at range)'),
    ('magic', 'Casts spells (Magic)'),
    ('counter', 'Can counter-attack (Counter)'),
    ('weapon_special', 'Has a weapon-granted special'),
]
DEFAULT_OPTIONS = {'melee': True, 'counter': True}

PNG = ('.png',)
MODEL_EXT = ('.x8', '.bin')

PORTRAIT = [
    # key, label, required, size (w, h), note
    ('portrait', 'Portrait', True, (64, 64), '64 x 64, at most 256 colours: the dialogue and status portrait.'),
    ('face_sheet', 'Blink and talk sheet', False, (384, 128),
     '6 x 2 cells of 64 x 64, all in the portrait\'s 256 colours. Row 0: base, blink base, blink 1 and 3, blink 2 '
     '(the last two cells unused); row 1: talk 1-5, talk base. Still faces have none.'),
    ('menu_face', 'Menu face', False, (32, 32), '32 x 32. Made from the portrait when missing.'),
]
FACE_CELLS = {'base': (0, 0), 'blink_base': (0, 1), 'blink_1': (0, 2), 'blink_2': (0, 3),
              **{f'talk_{k}': (1, k - 1) for k in range(1, 6)}, 'talk_base': (1, 5)}


def form(dirs, order):
    """(directions, [(pose, frame numbers)], order): order lists "<pose> <n>" in the disc's frame order (a set's
    frames are pose after pose, each pose a frame per direction)"""
    names = [o.rsplit(' ', 1) for o in order]
    ps = {}
    for p, n in names: ps.setdefault(p, []).append(int(n))
    return dirs, [(p, tuple(sorted(ns))) for p, ns in ps.items()], [(p, int(n)) for p, n in names]


# The field set's 11 poses as the disc stores them (X022 field rows, variant 1; the scripts read on CBF07): the walk
# plays poses 0, 2, 3, 4, 2, 1 (pose 2 is the standing frame), the idle 2, 5, 6, 5, nodding 7-8, shaking 9-10.
# Synival's sprite definitions name them two ways: the standing frame as Walking 2 (Arthur's, 43 sets) or as
# Idle (Field) 1 (Julian's, 27 sets); townspeople's sets say Idle for Idle (Field).
FIELD_B = ['Walking 1', 'Walking 5', 'Walking 2', 'Walking 3', 'Walking 4', 'Idle (Field) 1', 'Idle (Field) 2']
FIELD_A = ['Walking 1', 'Walking 4', 'Idle (Field) 1', 'Walking 2', 'Walking 3', 'Idle (Field) 2', 'Idle (Field) 3']
FIELD_C = [o.replace('Idle (Field)', 'Idle') for o in FIELD_A]
NOD_SHAKE = ['Nodding 1', 'Nodding 2', 'ShakingHead 1', 'ShakingHead 2']
FIELD_ORDERS = [FIELD_B + NOD_SHAKE, FIELD_A + NOD_SHAKE, FIELD_C + NOD_SHAKE]
# The battle figure (X007 rows, variant 1): the same five walking poses, then Idle (Battle) 1-3.
BATTLE_ORDERS = [FIELD_B[:5] + ['Idle (Battle) 1', 'Idle (Battle) 2', 'Idle (Battle) 3'],
                 FIELD_A[:5] + ['Idle (Battle) 1', 'Idle (Battle) 2', 'Idle (Battle) 3']]
# key, label, required ('yes', 'no' or an option), forms, note. A set is complete when one form has every frame;
# the first form is the one to make.
SPRITE_SETS = [
    ('field', 'Field set (towns, cutscenes)', 'yes', [form(4, o) for o in FIELD_ORDERS],
     '11 poses in 4 directions (44 frames). The small field set is cut from it.'),
    ('field6', 'Field set in 6 directions (leaders)', 'leader', [form(6, o) for o in FIELD_ORDERS],
     'The field set adding S and N (66 frames): needed to take a leader\'s slot (Synbios, Julian, Medion, Jade, Leon).'),
    ('battle', 'Battle map figure', 'yes', [form(6, o) for o in BATTLE_ORDERS],
     '8 poses in 6 directions (48 frames). The small battle set (the idles in 4 directions) is cut from it.'),
    ('flying', 'Flying', 'flies', [form(6, [f'Flying {n}' for n in range(1, 6)]), form(4, ['Flying 1', 'Flying 3', 'Flying 5'])],
     'Flying 1-5 in 6 directions, or Flying 1, 3 and 5 in 4; the hover bob is part of the frames.'),
    ('story', 'Story poses', 'no', [],
     'Extra cutscene poses, any names (Kneeling 1, OnGround 1, GettingUpFromKneeling 1-2, ...), up to 6 directions. '
     'Used where a slot\'s scenes show them; otherwise the scene gets the nearest standard pose.'),
]

# The disc's animation scripts for these sets (CBF07 / CBP07, variant 1) as (index into the form's order, ticks), for
# the viewer; flying is the frames in order (its script not read).
WALK = [(0, 5), (2, 5), (3, 5), (4, 5), (2, 5), (1, 5)]
SET_ANIMS = {
    'field': [('Walking', WALK), ('Idle', [(2, 6), (5, 4), (6, 4), (5, 4)]), ('Nodding', [(2, 6), (7, 4), (8, 4), (7, 4)]),
              ('Shaking head', [(2, 2), (9, 4), (2, 4), (10, 4), (2, 6), (9, 4), (2, 4), (10, 4)])],
    'battle': [('Walking', WALK), ('Idle', [(5, 6), (6, 4), (7, 4), (6, 4)])],
    'flying': [('Flying', [(k, 5) for k in range(5)])],
}
SET_ANIMS['field6'] = SET_ANIMS['field']

# code, name, required ('yes', 'no' or an option)
MODEL_ANIMS = [
    (0x00, 'Idle', 'yes'), (0x10, 'Hurt', 'yes'), (0x20, 'Block / dodge', 'yes'), (0x30, 'Attack close', 'melee'),
    (0x40, 'Magic', 'magic'), (0x50, 'Item', 'yes'), (0x60, 'Attack at range', 'ranged'), (0x70, 'Counter', 'counter'),
    (0x80, 'Special 1', 'yes'), (0x90, 'Special 2', 'yes'), (0xA0, 'Special 3', 'yes'),
    (0xF0, 'Weapon special', 'weapon_special'), (0xF1, 'Extra', 'no'), (0xE0, 'Death', 'no'),
]
MODEL_NOTE = ('One X8PC sub-model (.x8), the weapon in its mesh and every animation inside: at most {mesh} bytes of mesh '
              '(Medion\'s is the largest original, 0x7EBC; 0x80B8 crashed), {body} body polygons, {attacks} attack '
              'animations.')


def required(rule, options):
    return rule == 'yes' or (rule not in ('yes', 'no') and bool(options.get(rule)))


def form_text(form):
    dirs, ps = form[:2]
    def nums(t):
        return f'{t[0]}-{t[-1]}' if t == tuple(range(t[0], t[-1] + 1)) and len(t) > 1 else ', '.join(map(str, t))
    return (', '.join(f'{name} {nums(t)}' for name, t in ps) + f' in {dirs} directions ({", ".join(DIRECTIONS[dirs])}): '
            f'{sum(len(t) for _, t in ps) * dirs} frames')


def items(meta, files=None):
    """every entry of a pack as dicts {id, group, label, kind, required, size, note, set / weapon}, in display
    order, for the stages, weapon types and options in meta. Kinds: png, frames (a folder of frames), x8.
    With files (the manifest's), a stage with a 6-direction field set needs no 4-direction one."""
    opts = meta.get('options', {})
    files = files or {}
    sizes = ', '.join(f'{w} x {h}' for w, h in FRAME_SIZES)
    out = []
    for st in meta.get('stages', ['U', 'P1', 'P2']):
        sname = dict(STAGES)[st]
        for key, label, req, size, note in PORTRAIT:
            out.append(dict(id=f'{st}/portrait/{key}', group=f'{sname} / Portrait', label=label, kind='png',
                            required=req, size=size, note=note))
        for key, label, rule, forms, note in SPRITE_SETS:
            how = (' Frames: ' + form_text(forms[0]) + (f'; or {form_text(forms[1])}' if len(forms) > 1 else '') + '.'
                   if forms else '')
            req = required(rule, opts) and not (key == 'field' and files.get(f'{st}/sprites/field6'))
            out.append(dict(id=f'{st}/sprites/{key}', group=f'{sname} / Map sprites', label=label, kind='frames',
                            required=req, size=None, set=key,
                            note=f'{note} A folder of PNGs named "<pose> <n>_<direction>.png", all one size, one '
                                 f'of the disc\'s ({sizes}).{how}'))
        for w, wname in enumerate(meta.get('weapons', ['Weapon 1'])[:MAX_WEAPONS]):
            out.append(dict(id=f'{st}/model{w + 1}/model', group=f'{sname} / Combat models', label=wname, kind='x8',
                            required=True, size=None, weapon=w,
                            note=MODEL_NOTE.format(mesh='0x8000', body=MAX_BODY_POLYGONS, attacks=MAX_ATTACK_ANIMS)))
    return out


def default_meta():
    return {'name': '', 'pool': POOLS[0], 'csv_key': '', 'stages': ['U', 'P1', 'P2'],
            'weapons': ['Weapon 1'], 'options': dict(DEFAULT_OPTIONS), 'notes': ''}
