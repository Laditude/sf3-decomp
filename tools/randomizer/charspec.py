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
FRAME_SIZES = [(40, 40), (48, 40), (40, 32), (48, 48), (56, 40), (48, 32)]   # the party sets', commonest first
MAX_FRAME = 64           # a frame's width a multiple of 8 (VDP1), both sides up to this (townspeople: 40 x 48 too)
MAX_WEAPONS = 4
MAX_ATTACK_ANIMS = 8     # attack-chunk animations per model (X014; no S3 model has more)
MAX_BODY_POLYGONS = 512  # no disc model has more; a note, not a limit (larger ones ran in emulators)

# options that make conditional items required (attacks follow each weapon type, below)
OPTIONS = [
    ('leader', 'Can lead (6-direction field set)'),
    ('flies', 'Flies (Flying map frames)'),
    ('magic', 'Casts spells (Magic)'),
    ('counter', 'Can counter-attack (Counter)'),
]
OLD_OPTIONS = ('melee', 'ranged', 'weapon_special')   # earlier manifests: read, ignored
DEFAULT_OPTIONS = {'counter': True}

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

# Map sprite sets. The disc's layouts vary by character (S3's party sets: battle figures of 30, 42, 47, 48, 54 or 72
# frames, field sets of 32 to 66; the standing frame at pose 2, 4 or 5), so a set is checked by its structure: every
# pose in every direction of the set, one frame size, and a pose family its kind needs (names start with them;
# Synival's definitions call a flyer's moving poses Flying). The order the converter writes the frames in is the host
# set's, which set.json in the folder records: {"host": {...}, "frames": ["Walking 1_SSE", ...]}.
# key, label, required ('yes', 'no' or an option), direction counts allowed (None: any), families (one needed), note.
# Battle figures take 4 directions too: the party's are 6 on the disc, the monsters' (which the drafts on monster
# bodies copy) 4, and a set's entry records its count (a party member's 4-direction figure draws on S3's first
# battle map, Beetle 27 Oct 2026).
MOVING = ('Walking', 'Flying', 'Moving')   # Synival's names for a set's moving poses (Moving: the cannon carts)
SPRITE_SETS = [
    ('field', 'Field set (towns, cutscenes)', 'yes', (4,), MOVING,
     'The host\'s town set in 4 directions (44 frames for most people). The small field set is cut from it.'),
    ('field6', 'Field set in 6 directions (leaders)', 'leader', (6,), MOVING,
     'The same adding S and N (66 frames for most): needed to take a leader\'s slot (Synbios, Julian, Medion, Jade, '
     'Leon); it stands in for the 4-direction set.'),
    ('battle', 'Battle map figure', 'yes', (6, 4), ('Idle (Battle)',) + MOVING,
     'The host\'s battle-map figure: 6 directions for the party (48 frames for most; flyers 30), 4 in the monsters\' '
     'layouts. The small set is cut from it.'),
    ('story', 'Story poses', 'no', None, (),
     'Extra cutscene poses, any names (Kneeling 1, OnGround 1, GettingUpFromKneeling 1-2, ...). Used where a slot\'s '
     'scenes show them; otherwise the scene gets the nearest standard pose.'),
]
SET_ALIASES = {'flying': 'battle'}   # earlier packs put a flyer's battle figure in sprites/flying/
# The viewer plays a family's frames in number order; idles go back and forth (the disc's 1, 2, 3, 2).
PLAY = [('Walking', False), ('Flying', False), ('Moving', False), ('Idle (Battle)', True), ('Idle (Field)', True), ('Idle', True),
        ('Nodding', True), ('ShakingHead', False)]

# Attack animations by weapon type (the modelling side's count over S3's 384 party sub-models, 27 Oct 2026):
# Attack close in all but the Shell, Bow, Crossbow and Shuriken users; Attack at range in those and in the Spear,
# Tomahawk, Dagger and Anchor ones. A model needs the attack its weapon swings; other weapons count as close.
RANGED_ONLY = ('shell', 'bow', 'crossbow', 'shuriken')
ALSO_RANGED = ('spear', 'tomahawk', 'dagger', 'anchor')


def attack_codes(weapon):
    """the attack codes a model of this weapon type needs"""
    w = weapon.lower()
    return [0x60] if any(k in w for k in RANGED_ONLY) else [0x30]


# code, name, required ('yes', 'no', 'weapon' or an option)
MODEL_ANIMS = [
    (0x00, 'Idle', 'yes'), (0x10, 'Hurt', 'yes'), (0x20, 'Block / dodge', 'yes'), (0x30, 'Attack close', 'weapon'),
    (0x40, 'Magic', 'magic'), (0x50, 'Item', 'yes'), (0x60, 'Attack at range', 'weapon'), (0x70, 'Counter', 'counter'),
    (0x80, 'Special 1', 'yes'), (0x90, 'Special 2', 'yes'), (0xA0, 'Special 3', 'yes'),
    (0xF0, 'Weapon special', 'no'), (0xF1, 'Extra', 'no'), (0xE0, 'Death', 'no'),
]
MODEL_NOTE = ('One X8PC sub-model (.x8), the weapon in its mesh and every animation inside: at most {mesh} bytes of mesh '
              '(Medion\'s is the largest original, 0x7EBC; 0x80B8 crashed) and {attacks} attack animations. Body '
              'polygons above {body} (more than any disc model) are noted, not refused: the frame holds 1500 for both '
              'fighters and the stage.')


def required(rule, options):
    return rule == 'yes' or (rule not in ('yes', 'no', 'weapon') and bool(options.get(rule)))


def model_codes(weapon, options):
    """the animation codes a model of this weapon type needs, with the character's options"""
    return sorted({c for c, _, rule in MODEL_ANIMS if required(rule, options)} | set(attack_codes(weapon)))


def stage_art(meta, stage):
    """the stage whose art a stage uses: its own when the pack has it, else the nearest one below (the owner, 27 Oct:
    P2 reuses P1's art until it has its own)"""
    have = meta.get('stages', [])
    order = [s for s, _ in STAGES]
    for s in reversed(order[:order.index(stage) + 1]):
        if s in have: return s
    return next((s for s in order if s in have), None)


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
        for key, label, rule, dirs, fams, note in SPRITE_SETS:
            how = (' Every pose in ' + ' or '.join(f'{n} directions ({", ".join(DIRECTIONS[n])})' for n in dirs)
                   + '; poses named ' + ' or '.join(fams) + ' needed.' if dirs else '')
            req = required(rule, opts) and not (key == 'field' and files.get(f'{st}/sprites/field6'))
            out.append(dict(id=f'{st}/sprites/{key}', group=f'{sname} / Map sprites', label=label, kind='frames',
                            required=req, size=None, set=key,
                            note=f'{note} A folder of PNGs named "<pose> <n>_<direction>.png", all one size (the '
                                 f'host\'s: the party sets use {sizes}), and set.json with the host set and its frame '
                                 f'order.{how}'))
        for w, wname in enumerate(meta.get('weapons', ['Weapon 1'])[:MAX_WEAPONS]):
            out.append(dict(id=f'{st}/model{w + 1}/model', group=f'{sname} / Combat models', label=wname, kind='x8',
                            required=True, size=None, weapon=w,
                            note=MODEL_NOTE.format(mesh='0x8000', body=MAX_BODY_POLYGONS, attacks=MAX_ATTACK_ANIMS)))
    return out


def default_meta():
    """variant_of: the roster name of the character this pack is another look of (a branch promotion, a look for
    certain criticals, a helmetless one); such packs are not drawn on their own. variant: its label."""
    return {'name': '', 'pool': POOLS[0], 'csv_key': '', 'variant_of': '', 'variant': '', 'stages': ['U', 'P1', 'P2'],
            'weapons': ['Weapon 1'], 'options': dict(DEFAULT_OPTIONS), 'notes': ''}
