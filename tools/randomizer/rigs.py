"""The rig survey: every combat model's skeleton, the roles of its parts and its proportions, for building one
character's weapon models on another character's rig (weaponmodel.py, docs/WEAPON_MODELS.md).

    python -I rigs.py IMAGE.cue OUT_DIR [--only NAME ...]     -> OUT_DIR/rigs.json and a review sheet per rig

A sub-model's skeleton is its hierarchy stream (x8model.stream_read): 0xFD opens a bone under the open one, 0xFE closes
it, each body part hangs on the bone open when it comes, the weapon on the bone that holds the weapon mount (marker
0x30). The parts lie assembled at rest (model space: x across, the model's left +x; y down, the floor about 0; z from
the front, -z, to the back). From that:
  feet     the bones of the parts that reach the floor (2: a humanoid, 4: a centaur)
  pelvis   the feet's bones' last common ancestor (a centaur's horse body)
  legs     the chains from the pelvis down to each foot: thigh, shin, foot (more bones: the extra ones named knee)
  spine    the chain from the pelvis up to the head's bone (waist, chest, neck as there are bones)
  arms     the two chains that hang off the spine below the head with the most polygons (left and right by x):
           upper arm, forearm, hand; the weapon hand the one holding the weapon mount
  extras   every other part, by where it hangs: hair (head), hips (pelvis: skirts, belts), back (spine: capes,
           quivers), arm (shields, bow limbs), leg, other
Measured at rest, each a point (x, y, z): the head's top, centre and bottom (the neck), the shoulders (the upper arms'
top ends), elbows, wrists, the chest's centre, top and bottom (the waist), the pelvis's centre, the hips (the thighs'
top ends), knees, ankles; and from them the height, head height, shoulder and hip widths, arm and leg lengths, the
torso's length, how far the torso leans forward or back over the hips (z), how far forward the legs stand (z), and how
far off the middle the head and chest sit (x). Every value in model units (Synbios is about 31 tall).

A rig is "verified" once someone has looked at its review sheet (Work/rigs/verified.json, {rig id: true}); the module
offers verified rigs first."""
import os, sys, json, struct, math
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(HERE, '..', 'data'))
import x8view
import x8model

ROLE_COLOURS = {'head': (240, 200, 160), 'chest': (70, 130, 220), 'waist': (90, 150, 230), 'neck': (110, 170, 240),
                'pelvis': (230, 200, 60), 'thigh': (60, 180, 90), 'shin': (40, 150, 70), 'foot': (20, 110, 50),
                'knee': (50, 160, 80), 'upper arm': (220, 90, 60), 'forearm': (200, 70, 50), 'hand': (170, 50, 40),
                'weapon': (230, 230, 230), 'hair': (160, 110, 60), 'hips': (200, 120, 200), 'back': (150, 80, 180),
                'arm extra': (240, 150, 120), 'leg extra': (120, 200, 160), 'other': (120, 120, 120),
                'tail': (190, 170, 120), 'horse': (230, 200, 60), 'shield': (90, 200, 220)}


def skeleton(d):
    """a sub-model's bytes -> (Model, parent bone of each bone, the bone of each part, the weapon hand's bone)"""
    M = x8view.Model(d)
    cs = x8view.chunks(d)
    m = d[cs[2]['off']:cs[2]['off'] + cs[2]['size']]
    toks, _ = x8model.stream_read(m, struct.unpack_from('>I', m, 4)[0])
    parent, owner, stack, nb, pk, mount = {}, {}, [], 0, 0, None
    for t in toks[:-1]:
        if t[0] == 'push':
            parent[nb] = stack[-1] if stack else None; stack.append(nb); nb += 1
        elif t[0] == 'pop':
            stack.pop()
        elif t[0] == 'part':
            owner[pk] = stack[-1] if stack else None; pk += 1
        elif t[1] == 0x30 and stack and mount is None:
            mount = stack[-1]
    if M.weapon_part < len(M.parts): owner[M.weapon_part] = mount
    return M, parent, owner, mount


def box(pts):
    xs, ys, zs = zip(*pts)
    return (min(xs), min(ys), min(zs)), (max(xs), max(ys), max(zs))


def top_of(pts):
    (x0, y0, z0), (x1, y1, z1) = box(pts); return ((x0 + x1) / 2, y0, (z0 + z1) / 2)


def bottom_of(pts):
    (x0, y0, z0), (x1, y1, z1) = box(pts); return ((x0 + x1) / 2, y1, (z0 + z1) / 2)


def centre_of(pts):
    (x0, y0, z0), (x1, y1, z1) = box(pts); return ((x0 + x1) / 2, (y0 + y1) / 2, (z0 + z1) / 2)


def survey(d, head=None, gear=(), arm_cap=None, centred_arms=False):
    """a sub-model -> its rig (rigsurvey_core.survey: the skeleton walked from the feet and the head)"""
    import rigsurvey_core
    return rigsurvey_core.survey(d, head, gear, arm_cap, centred_arms)


def changed_parts(d, others):
    """the parts of d missing (by geometry) from any of the same character's other weapon slots: the slots number
    their parts differently, and a part can be in one other slot and not another (Kate's bow limbs: in her shell
    slot, not her crossbow slot)"""
    M = x8view.Model(d)
    sets = [{(tuple(pts), len(polys)) for pts, polys in x8view.Model(o).parts if pts} for o in others]
    return {i for i, (pts, polys) in enumerate(M.parts) if pts and any((tuple(pts), len(polys)) not in s for s in sets)}


def reshaped(d, others, parts):
    """of parts, those with a part of the same place and size in every other weapon slot (centres within 0.03 of the
    model's height, each side within 30%): the body cut again per weapon, not the weapon's. A fist shaped to each
    grip: Synbios', Julian's, Masqurin's, Edmund's, Syntesis', Honesty's, Hayward's right; Grace's robe, Obright's
    left hand. As gear (to 15 Dec 2026) they were left out of the body: Synbios fitted to another rig had no fists,
    his shield was taken for his left hand, and Hayward's right arm ended a piece early (his cap, upper arm and
    forearm read as upper arm, forearm and hand: every joint one up)"""
    M = x8view.Model(d)
    allpts = [p for pts, polys in M.parts if pts and polys for p in pts]
    if not allpts: return set()
    tol = 0.03 * (box(allpts)[1][1] - box(allpts)[0][1])
    slots = [[box(pts) for pts, polys in x8view.Model(o).parts if pts and polys] for o in others]

    def alike(a, b):
        ca, cb = ([(u + v) / 2 for u, v in zip(*x)] for x in (a, b))
        return math.dist(ca, cb) < tol and all(abs((a[1][k] - a[0][k]) - (b[1][k] - b[0][k]))
                                               < max(0.3 * max(a[1][k] - a[0][k], b[1][k] - b[0][k]), tol) for k in range(3))
    return {i for i in parts if M.parts[i][0] and all(any(alike(box(M.parts[i][0]), b) for b in bs) for bs in slots)}


WHIP_PIECES = 6        # pieces past the arm's mirrored end that make a whip (Pappets: 12; no other cast member or monster over 4)


def whip_tail(rig):
    """(15 Dec 2026) the parts of a weapon built into an arm's bone chain: a whip or chain whose segments hang from the
    hand on bones of their own. On an arm chain, the pieces after the last one the other arm mirrors (same place across
    the middle, same size: rigs.reshaped's tolerance), when there are WHIP_PIECES or more of them. Pappets (the Beast
    Tamer, one weapon slot) carries his whip so: his right arm is bones 10-13 (shoulder, upper arm, forearm, hand, his
    left arm's mirror) and bones 15-26 the handle and 11 segments reaching 40 units ahead; with one slot there is no
    other slot to tell the whip apart by (weapon_gear), so the survey read it as his arm ("upper arm", "forearm 2-6",
    "hand" at z -41) and every rig placed his arm along the whip (the owner saw him "severely wrong" in the 552 films).
    A hand that merely differs (a fist cut to a grip, an open hand) is one or two pieces: not a whip"""
    arms = (rig.get('chains') or {}).get('arms') or {}
    if rig.get('family') not in ('humanoid', 'centaur') or not isinstance(arms, dict) or not {'left', 'right'} <= set(arms):
        return set()
    tol = 0.03 * (rig.get('height') or 0)
    by_bone = {}
    for p in rig['parts']: by_bone.setdefault(p['bone'], []).append(p)

    def mirror(b): (x0, y0, z0), (x1, y1, z1) = b; return ((-x1, y0, z0), (-x0, y1, z1))

    def alike(a, b):
        ca, cb = ([(u + v) / 2 for u, v in zip(*x)] for x in (a, b))
        return math.dist(ca, cb) < tol and all(abs((a[1][k] - a[0][k]) - (b[1][k] - b[0][k]))
                                               < max(0.3 * max(a[1][k] - a[0][k], b[1][k] - b[0][k]), tol) for k in range(3))
    out = set()
    for side, other in (('right', 'left'), ('left', 'right')):
        mine = [p for b in arms[side] for p in by_bone.get(b, []) if p['role'] not in ('gear', 'weapon')]
        twin = [p for b in arms[other] for p in by_bone.get(b, []) if p['role'] not in ('gear', 'weapon')]
        hit = [any(alike(mirror(p['box']), q['box']) for q in twin) for p in mine]
        if not any(hit): continue
        tail = mine[max(i for i, h in enumerate(hit) if h) + 1:]
        if len(tail) >= WHIP_PIECES: out |= {p['part'] for p in tail}
    return out


CENTRED_ARMS_KEPT = {
    # (15 Dec 2026, the centred-arm review) surveyed as before that day (centred_arms=True): where the rule is worse
    'monster:52',                  # Mega Loader: its arms reach in to the middle; a rear piece became its hand
    'monster:192', 'monster:198',  # Tiamat, Baby Dragon: small front arms held in front; the right one dropped, the right wing taken
    # until the owner answers the sheet's "Harold: Anchor" (the Modelling tab): his rig as it was
    'Harold:1:1', 'Harold:1:2', 'Harold:1:3', 'Harold:2:1', 'Harold:2:2', 'Harold:2:3',
}


def body_survey(d, others, centred_arms=False):
    """a cast sub-model's rig as all_rigs surveys it: its weapon gear left out (weapon_gear, from its character's other
    weapon slots), and then a whip in an arm's bone chain (whip_tail, 15 Dec 2026: Pappets)"""
    gear = weapon_gear(d, others, centred_arms)
    rig = survey(d, gear=gear, centred_arms=centred_arms)
    whip = whip_tail(rig)
    if whip:
        rig = survey(d, gear=set(gear) | whip)     # his hair, centred, is no arm
        rig.setdefault('notes', []).append(f'a whip in the arm chain left out as gear (parts {", ".join(map(str, sorted(whip)))})')
    return rig


def weapon_gear(d, others, centred_arms=False):
    """the parts that belong to the weapon: changed between the character's weapon slots (not merely reshaped: a fist
    cut to each grip is the body's), and held (on an arm, past its first three pieces, or hung from no body bone:
    bow limbs, a flying arrow). What changes on the back or hips (a quiver) is the body's, unless the model holds
    nothing: then its weapon is its own back (Zero's wings)"""
    if not others: return set()
    first = survey(d, arm_cap=3, centred_arms=centred_arms)
    if first['family'] not in ('humanoid', 'centaur'): return set()       # nothing placed: nothing told apart
    ch = changed_parts(d, others)
    ch_held = ch - reshaped(d, others, ch)
    g = {p['part'] for p in first['parts']
         if p['part'] in ch_held and p['role'] != 'weapon' and (p['role'] in ('arm extra', 'other') or p.get('free'))}
    if len(g) > 0.4 * len(first['parts']): return set()                  # never most of the body (Rogan's third slot)
    M = x8view.Model(d)
    if not g and (M.weapon_part is None or M.weapon_part >= len(M.parts) or not M.parts[M.weapon_part][0]):
        # no weapon part and nothing held: the weapon is the body's own. Zero's Wing slot: his wings, two of the four
        # pieces changed from his other slots: all four stay
        back = {p['part'] for p in first['parts'] if p['role'] == 'back'}
        if back & ch: g = back
    return g


# ---- the review sheet ---------------------------------------------------------------------------------------------
def draw(d, rig, size=300, yaws=(0.0, 1.5708)):
    """the model's parts filled in their roles' colours (shaded by facing), the measured points marked, front and
    side views (as the game draws them: +x on the right); -> PIL image"""
    from PIL import Image, ImageDraw
    M = x8view.Model(d)
    roles = {p['part']: p['role'] for p in rig['parts']}
    pts_all = [p for i, (pts, _) in enumerate(M.parts) if i in roles for p in pts]
    if not pts_all: return Image.new('RGB', (size * len(yaws), size))
    (x0, y0, z0), (x1, y1, z1) = box(pts_all)
    span = max(x1 - x0, y1 - y0, z1 - z0) or 1
    sc = 0.88 * size / span
    out = Image.new('RGB', (size * len(yaws), size), (34, 34, 42))
    dr = ImageDraw.Draw(out)
    cx, cz, cy = (x0 + x1) / 2, (z0 + z1) / 2, (y0 + y1) / 2
    for k, yaw in enumerate(yaws):
        c, s = math.cos(yaw), math.sin(yaw)
        def proj(p):
            x, z = (p[0] - cx) * c - (p[2] - cz) * s, (p[0] - cx) * s + (p[2] - cz) * c
            return (size * k + size / 2 + sc * x, size / 2 + sc * (p[1] - cy)), z
        faces = []
        for i, (pts, polys) in enumerate(M.parts):
            if i not in roles: continue
            col = ROLE_COLOURS.get(roles[i], (120, 120, 120))
            for vs, dirr, tx, cl in polys:
                if max(vs) >= len(pts): continue
                q = [proj(pts[v]) for v in vs]
                a, b, e = (pts[vs[0]], pts[vs[1]], pts[vs[2]])
                n = [(b[1] - a[1]) * (e[2] - a[2]) - (b[2] - a[2]) * (e[1] - a[1]),
                     (b[2] - a[2]) * (e[0] - a[0]) - (b[0] - a[0]) * (e[2] - a[2]),
                     (b[0] - a[0]) * (e[1] - a[1]) - (b[1] - a[1]) * (e[0] - a[0])]
                L = math.sqrt(sum(v * v for v in n)) or 1
                lit = 0.55 + 0.45 * abs((n[0] * s - n[2] * c) / L)
                faces.append((sum(z for _, z in q) / len(q), [p for p, _ in q], tuple(int(v * lit) for v in col)))
        for _, q, col in sorted(faces, key=lambda f: -f[0]):
            dr.polygon(q, fill=col)
        for key, p in rig['points'].items():
            (u, v), _ = proj(p)
            dr.ellipse((u - 3, v - 3, u + 3, v + 3), fill=(255, 255, 255), outline=(0, 0, 0))
    return out


def sheet(entries, path, size=300):
    """entries [(label, bytes, rig)] -> one PNG: each rig's front and side views, its measures beside them"""
    from PIL import Image, ImageDraw
    W = size * 2 + 420
    rows = []
    for label, d, rig in entries:
        im = Image.new('RGB', (W, size), (24, 24, 30))
        im.paste(draw(d, rig, size), (0, 0))
        t = ImageDraw.Draw(im)
        t.text((size * 2 + 10, 6), f'{label}: {rig["family"]}, {rig.get("polygons", "?")} polygons', fill=(255, 255, 255))
        ms = list(rig['measures'].items()) + [('note', n) for n in rig['notes']]
        half = (len(ms) + 1) // 2
        for j, (k, v) in enumerate(ms):
            t.text((size * 2 + 10 + 205 * (j // half), 22 + 13 * (j % half)), f'{k}: {v}',
                   fill=(255, 160, 120) if k == 'note' else (200, 200, 210))
        y = size - 14 * ((len(ROLE_COLOURS) + 2) // 3) - 4
        for j, (r, col) in enumerate(ROLE_COLOURS.items()):
            t.rectangle((size * 2 + 10 + 135 * (j % 3), y + 14 * (j // 3), size * 2 + 20 + 135 * (j % 3), y + 14 * (j // 3) + 10), fill=col)
            t.text((size * 2 + 24 + 135 * (j % 3), y + 14 * (j // 3)), r, fill=(180, 180, 190))
        rows.append(im)
    out = Image.new('RGB', (W, size * len(rows)))
    for k, im in enumerate(rows): out.paste(im, (0, size * k))
    out.save(path)


# ---- every model on a disc ----------------------------------------------------------------------------------------
TYPE_NAMES, SPECIAL_NAMES = 0x81B, 0x71B          # S3's text: weapon types, specials (+ id)
RANGED = (70, 71, 72, 73, 74)                       # Arrow, Quarrel, Shell, ..., Shuriken: shot from a store


def ammo(d, others, rig):
    """a ranged slot's store: its back or hips pieces that only this slot has (changed from the character's other
    slots, not reshaped): the four archers' quivers (Garosh's, Hayward's and Bernard's hang below their feet until
    their animation lifts them to the back), Jubei's shuriken pouch. The shot draws from it, so on another character
    the rig keeps it (weaponmodel.plan; the owner approved Synbios on the archer rigs with their quivers, 14 Dec
    2026). Kept to ranged slots: in the others, such pieces are clothing cut per slot (Rogan's skirt strips) or a
    flyer's folded wings"""
    ch = changed_parts(d, others)
    ch -= reshaped(d, others, ch)
    return {p['part'] for p in rig['parts'] if p['part'] in ch and p['role'] in ('back', 'hips')}
FLYING = 5               # movement type: a class row's +0x6A, a monster record's +0x41 (roster.MOVES, s3_enemies)
ANIMS = {0x00: 'Idle', 0x10: 'Hurt', 0x20: 'Block', 0x30: 'Attack close', 0x40: 'Magic', 0x50: 'Item',
         0x60: 'Attack at range', 0x70: 'Counter', 0x80: 'Special 1', 0x90: 'Special 2', 0xA0: 'Special 3',
         0xE0: 'Death', 0xF0: 'Weapon special', 0xF1: 'Extra'}       # x8model.ANIM_NAMES


def all_rigs(disc, t, game, only=None):
    """{rig id: {kind, name, character or monster, tier, slot, weapon type, specials, animations, rig}}: every cast
    character's sub-models (tier x weapon slot) and every monster's model"""
    import makepack, cast, s3_enemies
    out = {}
    names = {c: game.text(t.c['name_base'] + c) for c in t.cast()}
    for c in t.cast():
        n = names[c]
        if only and n not in only: continue
        for tier in (0, 1, 2):
            try: subs = makepack.sub_models(disc, t, c, tier)
            except Exception: continue
            if not subs: continue
            row = next((r for r in t.stats(c) if cast.tier_of(r[1]) == tier), None)
            for w, d in subs.items():
                try:
                    others = [o for x, o in subs.items() if x != w]
                    rig = body_survey(d, others, f'{n}:{tier}:{w + 1}' in CENTRED_ARMS_KEPT)
                    if row and row[0x73 + w] in RANGED:
                        store = ammo(d, others, rig)
                        for p in rig['parts']:
                            if p['part'] in store: p['ammo'] = True
                except Exception as e: rig = dict(family='error', notes=[str(e)], parts=[], points={}, measures={})
                M = x8view.Model(d)
                rig['flies'] = bool(row) and row[0x6A] == FLYING    # its class's movement type
                wt = row[0x73 + w] if row else None
                sps = [row[0x4E + 3 * w + k] for k in range(3)] if row else []
                out[f'{n}:{tier}:{w + 1}'] = dict(
                    kind='character', name=n, character=c, tier=tier, slot=w + 1, class_name=game.text(0x19F + row[1]) if row else '',
                    weapon_type=wt, weapon_name=game.text(TYPE_NAMES + wt) if wt else '',
                    specials=[dict(id=x, name=game.text(SPECIAL_NAMES + x)) for x in sps if x],
                    animations=[ANIMS.get(a['code'], f'0x{a["code"]:02X}') for a in M.anims], rig=rig)
    mons = s3_enemies.Monsters(game)
    for m in range(256):
        fn = f'X8PC{700 + m:03d}.BIN'
        if fn not in disc.files: continue
        try: name = mons.name(m) or f'monster {m}'
        except Exception: name = f'monster {m}'
        if only and name not in only: continue
        try:
            d = disc.read(fn); cs = x8view.chunks(d); d = bytes(d[:max(c_['off'] + c_['size'] for c_ in cs)])
            rig = survey(d, centred_arms=f'monster:{m}' in CENTRED_ARMS_KEPT); M = x8view.Model(d)
        except Exception as e:
            continue
        try: rig['flies'] = mons.move(m) == FLYING                  # its record's movement type (+0x41)
        except Exception: rig['flies'] = False
        out[f'monster:{m}'] = dict(kind='monster', name=name, monster=m, tier=None, slot=1, weapon_type=None,
                                   weapon_name='', specials=[], rig=rig,
                                   animations=[ANIMS.get(a['code'], f'0x{a["code"]:02X}') for a in M.anims])
    return out


def model_of(disc, t, entry):
    import makepack
    if entry['kind'] == 'monster':
        d = disc.read(f'X8PC{700 + entry["monster"]:03d}.BIN'); cs = x8view.chunks(d)
        return bytes(d[:max(c['off'] + c['size'] for c in cs)])
    return makepack.sub_models(disc, t, entry['character'], entry['tier'])[entry['slot'] - 1]


def main():
    import argparse, randomize, cast, scenario
    from s3_swap import Disc
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('image'); ap.add_argument('out'); ap.add_argument('--only', nargs='*')
    ap.add_argument('--sheets', action='store_true', help='a review sheet per family as well')
    a = ap.parse_args()
    disc = Disc(randomize.track1(a.image)); t = cast.Tables(disc); game = scenario.Game(disc)
    rigs = all_rigs(disc, t, game, set(a.only) if a.only else None)
    os.makedirs(a.out, exist_ok=True)
    json.dump(rigs, open(os.path.join(a.out, 'rigs.json'), 'w', encoding='utf-8'), indent=1)
    fam = {}
    for k, e in rigs.items(): fam.setdefault(e['rig']['family'], []).append(k)
    print({f: len(v) for f, v in fam.items()})
    if a.sheets:
        for f, keys in fam.items():
            for j in range(0, len(keys), 12):
                ents = [(k, model_of(disc, t, rigs[k]), rigs[k]['rig']) for k in keys[j:j + 12]]
                sheet(ents, os.path.join(a.out, f'review_{f}_{j // 12 + 1:02d}.png'))


if __name__ == '__main__':
    main()
