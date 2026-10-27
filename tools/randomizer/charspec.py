"""What a randomizer character pack holds: every source file (and the few values) the converter needs
to put a new character into a slot, per promotion stage. The importer (importer.py) lists these and
keeps the paths in a manifest (character.json); docs/RANDOMIZER.md explains where each piece goes.

Engine facts behind the list (S3; S1/S2/PD pack the same pieces differently):
- portrait: KAO dialogue faces are 64 x 64, 8-bit with a 256-colour palette, plus up to 3 eye and 6
  mouth frames (still faces have none); the status/HQ portrait (FACE64, 15-bit) is the same picture,
  the menu face (FACE32) a 32 x 32 one;
- map sprites (CBPnn battle map + HUD figure, CBFnn field, CBW leaders) come from sf3sprites-style
  frames: typically 40 x 40 (48 x 40 for large bodies), 4 drawn directions SSE, ESE, ENE, NNE (6 adds
  S and N; the rest are mirrored); S3's characters have Idle 3 frames, Walking 5 (or 4), Nodding 2,
  ShakingHead 2, OnGround 1, GettingUpFromGround 2, Flying 5 for flyers;
- combat model (X8PCnnX): per stage and weapon version (the weapon is part of the mesh, at most 4
  weapon types), with animations keyed by code. Every S3 character model has Idle, Hurt, Block, Item
  and Special1-3; AttackClose 312 of 384 models, Magic 308, Counter 334, AttackFar 127, Extra1 19
  (weapon-granted special), Extra2 3, Death none (SF3Lib PCAnimationType names).
"""

STAGES = [('U', 'Unpromoted'), ('P1', 'Promotion 1'), ('P2', 'Promotion 2')]
STAGES_BY_SCENARIO = {'S1': ['U', 'P1'], 'S2': ['U', 'P1'], 'S3': ['U', 'P1', 'P2'], 'PD': ['U', 'P1', 'P2']}
POOLS = ['Same scenario', 'Shining the Holy Ark', 'Shining Force 1', 'Shining Force 2', 'Shining Force Gaiden',
         'Shining Wisdom', 'Shining in the Darkness', 'Original', 'Other']
DIRECTIONS = {4: ['SSE', 'ESE', 'ENE', 'NNE'], 6: ['SSE', 'ESE', 'ENE', 'NNE', 'S', 'N']}
MAX_WEAPONS = 4

# options that make conditional items required
OPTIONS = [
    ('flies', 'Flies (needs the Flying map animation)'),
    ('melee', 'Attacks at close range (AttackClose)'),
    ('ranged', 'Attacks at range, e.g. bows (AttackFar)'),
    ('magic', 'Casts spells (Magic)'),
    ('counter', 'Can counter-attack (Counter)'),
    ('weapon_special', 'Has a weapon-granted special (Extra1)'),
]
DEFAULT_OPTIONS = {'melee': True, 'counter': True}

# kinds: png (with size checks), sprite_def (.SF3Sprite), model, anim (file, or "in model" / "same as"),
# xy (a value: x,y on the portrait)
PNG = ('.png',)
MODEL_EXT = ('.bin', '.glb', '.gltf', '.fbx', '.obj', '.dae')
ANIM_EXT = MODEL_EXT + ('.anim', '.bvh')

PORTRAIT = [
    # key, label, kind, required, size (w, h) or None, note
    ('portrait', 'Portrait', 'png', True, (64, 64), '64 x 64, at most 256 colours. Dialogue and status portrait.'),
    ('eyes_xy', 'Eye frames position (x,y on the portrait)', 'xy', False, None, 'Needed only with eye frames.'),
    ('eyes_1', 'Eye frame 1 (half closed)', 'png', False, None, 'Blink frames: all the same size, e.g. 32 x 12.'),
    ('eyes_2', 'Eye frame 2 (closed)', 'png', False, None, ''),
    ('eyes_3', 'Eye frame 3', 'png', False, None, 'Optional third blink frame.'),
    ('mouth_xy', 'Mouth frames position (x,y on the portrait)', 'xy', False, None, 'Needed only with mouth frames.'),
] + [(f'mouth_{k}', f'Mouth frame {k}', 'png', False, None, 'Talking frames: all the same size, e.g. 24 x 10.' if k == 1 else '')
     for k in range(1, 7)] + [
    ('menu_face', 'Menu face', 'png', False, (32, 32), '32 x 32. Made from the portrait when missing.'),
]

# key, label, frames, required ('yes', 'no', or an option name), note
SPRITE_ANIMS = [
    ('idle', 'Idle', 3, 'yes', 'Standing; also the fallback for any pose a cutscene asks for.'),
    ('walking', 'Walking', 5, 'yes', '4 frames also work.'),
    ('nodding', 'Nodding', 2, 'yes', ''),
    ('shaking_head', 'Shaking head', 2, 'yes', ''),
    ('on_ground', 'On the ground (knocked down)', 1, 'yes', ''),
    ('getting_up', 'Getting up from the ground', 2, 'no', ''),
    ('idle_field', 'Idle in towns (if different)', 3, 'no', 'Idle is used when missing.'),
    ('flying', 'Flying', 5, 'flies', 'Flyers only.'),
]
SPRITE_SHEET = [
    ('sheet_png', 'Whole sprite sheet (instead of the strips)', 'png', False, None,
     'Optional: one sheet laid out as an sf3sprites .SF3Sprite describes it.'),
    ('sheet_def', 'Sprite definition for the whole sheet (.SF3Sprite)', 'sprite_def', False, None,
     'Copy a similar character\'s definition from sf3sprites/resources/sprites and edit it.'),
]

# key, label, required ('yes', 'no', or an option name), code, note
MODEL_ANIMS = [
    ('idle', 'Idle', 'yes', 0x00, ''),
    ('hurt', 'Hurt (taking a hit)', 'yes', 0x10, ''),
    ('block', 'Block / dodge', 'yes', 0x20, ''),
    ('attack_close', 'Attack, close range', 'melee', 0x30, ''),
    ('attack_far', 'Attack, at range', 'ranged', 0x60, 'Bows, or a weapon that reaches 2 cells.'),
    ('magic', 'Cast a spell', 'magic', 0x40, ''),
    ('item', 'Use an item', 'yes', 0x50, ''),
    ('counter', 'Counter-attack', 'counter', 0x70, ''),
    ('special_1', 'Special attack 1', 'yes', 0x80, '"Same as" an attack is fine (new models reuse the attack).'),
    ('special_2', 'Special attack 2', 'yes', 0x90, ''),
    ('special_3', 'Special attack 3', 'yes', 0xA0, ''),
    ('extra_1', 'Weapon special', 'weapon_special', 0xF0, 'The special a weapon grants.'),
    ('extra_2', 'Extra 2', 'no', 0xF1, 'Two S3 characters have one.'),
    ('death', 'Death', 'no', 0xE0, 'No S3 character model has one.'),
]
MAX_ATTACK_ANIMS = 8     # attack animations per model (X014)


def required(rule, options):
    return rule == 'yes' or (rule not in ('yes', 'no') and bool(options.get(rule)))


def items(meta, files=None):
    """every entry of a pack as dicts {id, group, label, kind, required, size, frames, note}, in display
    order, for the stages, weapon versions and options in meta; with files (the manifest's), a stage
    whose whole sheet and definition are both set needs no strips"""
    opts = meta.get('options', {})
    files = files or {}
    dirs = meta.get('directions', 4)
    fw, fh = meta.get('frame_size', (40, 40))
    out = []
    for st in meta.get('stages', ['U', 'P1', 'P2']):
        sname = dict(STAGES)[st]
        for key, label, kind, req, size, note in PORTRAIT:
            out.append(dict(id=f'{st}/portrait/{key}', group=f'{sname} / Portrait', label=label, kind=kind,
                            required=req, size=size, frames=None, note=note))
        sheet = bool(files.get(f'{st}/sprite/sheet_png')) and bool(files.get(f'{st}/sprite/sheet_def'))
        for key, label, frames, rule, note in SPRITE_ANIMS:
            out.append(dict(id=f'{st}/sprite/{key}', group=f'{sname} / Map sprite',
                            label=f'{label} ({frames} frame{"s" if frames != 1 else ""})',
                            kind='png', required=required(rule, opts) and not sheet, size=None, frames=frames,
                            note=(note + ' ' if note else '') + f'Strip: {frames} frames of {fw} x {fh} left to right, '
                            f'one row per direction ({", ".join(DIRECTIONS[dirs])}).'))
        for key, label, kind, req, size, note in SPRITE_SHEET:
            out.append(dict(id=f'{st}/sprite/{key}', group=f'{sname} / Map sprite', label=label, kind=kind,
                            required=req, size=size, frames=None, note=note))
        for w, wname in enumerate(meta.get('weapons', ['Weapon 1'])[:MAX_WEAPONS]):
            g = f'{sname} / Combat model: {wname}'
            out.append(dict(id=f'{st}/model{w + 1}/model', group=g, label='Model (mesh, rig, textures)', kind='model',
                            required=True, size=None, frames=None,
                            note='A finished X8PC block (.BIN), or a source model (.glb/.gltf/.fbx/.obj) with the weapon in hand.'))
            out.append(dict(id=f'{st}/model{w + 1}/textures', group=g, label='Texture folder or file (if separate)',
                            kind='any', required=False, size=None, frames=None, note=''))
            for key, label, rule, code, note in MODEL_ANIMS:
                out.append(dict(id=f'{st}/model{w + 1}/anim/{key}', group=g, label=f'{label} [{code:#04x}]', kind='anim',
                                required=required(rule, opts), size=None, frames=None,
                                note=(note + ' ' if note else '') + 'A file, "in model" (inside the model file) or "same as" another animation.'))
    return out


def default_meta():
    return {'name': '', 'pool': POOLS[0], 'csv_key': '', 'stages': ['U', 'P1', 'P2'], 'directions': 4,
            'frame_size': [40, 40], 'weapons': ['Weapon 1'], 'options': dict(DEFAULT_OPTIONS), 'notes': ''}
