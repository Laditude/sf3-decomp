"""A character's combat model for a weapon it has no animations for: its own parts on another model's rig (the rig's
animations, attacks and specials for that weapon), placed by the rig survey (rigs.py). docs/WEAPON_MODELS.md.

    plan(donor, donor_rig, host, host_rig, host_others)  -> which of the character's parts go into which rig parts,
                                                            which rig parts stay (its weapon gear) or fold away
    build(donor, host, plan)                             -> (the new sub-model, a report: polygons, sizes, problems)

The placing (humanoids; the lessons of Medion on Kate's rig, 13 Nov 2026):
  - the upper body (chest, waist, neck, head and every extra hanging from them) on the rig's shoulder line, centred
    (x 0), scaled by the two heights' ratio: placed by one shoulder it stood off the middle, and placed by its waist
    or by Kate's head it stood too high or sank;
  - each arm and leg piece on the rig's own joint (its top end: shoulder, elbow, wrist; hip, knee, ankle), scaled to
    the rig's length of that segment, so the rig's animation bends it where the rig bends; both models' joints taken
    from their keys (the point each bone turns about), not the survey's, and the rig's keys turned about the joints
    the fitting moved, the waist, neck and shoulders held together (jointfit.py, 14 Dec 2026: Synbios's limbs came
    away from his body on the archer and Cestus rigs);
  - the pelvis and the legs moved front to back to stand under the character's own chest as on its own model (Kate's
    legs stand 1.5 forward of her chest; Medion's top half looked behind his legs);
  - the character's extras (hair, pauldrons, belts) merged into the rig part of the piece they hang from; the rig's
    own body extras (hair, skirt) folded to one point, its weapon gear (the parts that differ between its weapon
    slots: bow limbs, arrows) and its weapon kept.
Centaur on centaur: the same skeleton, every part as it lies (Dantares on the Bow Knight)."""
import os, sys, struct, math, json
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import x8view, makepack, rigs, x8model, jointfit

MAIN = ('head', 'neck', 'chest', 'waist', 'pelvis', 'horse', 'shoulder', 'upper arm', 'forearm', 'hand', 'thigh', 'shin',
        'foot')
LIMB_TOP = {'shoulder': 'shoulder', 'upper arm': 'shoulder', 'forearm': 'elbow', 'forearm 2': 'elbow 2', 'hand': 'wrist',
            'thigh': 'hip', 'shin': 'knee', 'shin 2': 'knee 2', 'foot': 'ankle'}
# each limb's pieces top to bottom, and its joints: a piece is turned along its joint to the next joint both models have
ARM = ('shoulder', 'upper arm', 'forearm', 'forearm 2', 'hand', 'hand 2')
LEG = ('thigh', 'shin', 'shin 2', 'foot')
JOINTS = {'arm': ('shoulder', 'elbow', 'elbow 2', 'wrist'), 'leg': ('hip', 'knee', 'knee 2', 'ankle')}
TURN_AS = {'shoulder': 'upper arm', 'hand': 'forearm'}      # pieces with no segment of their own turn with this one
LIMITS = dict(polygons=512, mesh=x8view.MESH_MAX, textures=makepack.TEX_SIDE)   # the defender limit; the buffers


def base_role(role):
    """'shin 2' -> 'shin', 'forearm 2' -> 'forearm', 'hand 2' -> 'hand' (extra segments go with the main one; a
    two-piece hand's fist with the back of the hand)"""
    return role.split(' ')[0] if role.startswith(('shin ', 'forearm ', 'hand ')) else role


def is_main(role): return base_role(role) in MAIN


def group(rig):
    """the family rigs are offered within: the body (humanoid, centaur) and whether it flies (its class's movement
    type, rigs.py): flyers are their own, as centaurs are (the owner, 14 Nov): 'flyer' (Zero, Eldar, Fynnding,
    Primula, Thousand), 'flying centaur' (Honesty, the pegasi)"""
    f = rig['family']
    if rig.get('flies') and f == 'humanoid': return 'flyer'
    if rig.get('flies') and f == 'centaur': return 'flying centaur'
    return f


def _key(p):
    """a part's role and side ('' for the middle; a centaur's legs 'front left'; its horse bodies 'front', 'back')"""
    return p['role'], p['side']


def gear_parts(host, others):
    """the rig's weapon gear (rigs.weapon_gear): kept for older callers"""
    return rigs.weapon_gear(host, others)


def prepare_rig(host, hrig):
    """-> (host, hrig): a humanoid rig with no pelvis part gets one, on the bone its legs hang from, for the
    character's pelvis (the plan gives it the pelvis like any rig's). Kate's legs hang from bone 19, which carries no
    part (her skirt panels hang on bones of their own below it, each swinging): the character's pelvis went into her
    waist, which turns with her chest, and stood up to 2.2 off its thighs over her animations (Synbios, 14 Dec 2026).
    Kate's tiers 1-2 and Pappets' are the only such rigs. The new part is one point at the hips' middle and one
    polygon until the fitting fills it; every part after it in the hierarchy is numbered one higher"""
    import copy
    if hrig.get('family') != 'humanoid' or any(p['role'] == 'pelvis' for p in hrig['parts']): return host, hrig
    legs = [L for L in (hrig.get('chains') or {}).get('legs', []) if L]
    pts = hrig['points']
    if len(legs) != 2 or 'hip left' not in pts or 'hip right' not in pts: return host, hrig
    _, parent, _, _ = rigs.skeleton(host)

    def anc(b):
        out = []
        while b is not None: out.append(b); b = parent.get(b)
        return out
    up = set(anc(parent.get(legs[1][0])))
    bone = next((b for b in anc(parent.get(legs[0][0])) if b in up), None)
    if bone is None: return host, hrig
    X = x8model.mesh_read(_chunk_of(host, 2))
    toks, pushes, k, at = X['stream'], -1, 0, None
    for j, t in enumerate(toks):
        if t[0] == 'push':
            pushes += 1
            if pushes == bone: at = j + 1; break
        elif t[0] == 'part': k += 1
    if at is None: return host, hrig
    mid = [(a + b) / 2 for a, b in zip(pts['hip left'], pts['hip right'])]
    like = X['lists'][0][next(p['part'] for p in hrig['parts'] if p['role'] == 'thigh')]
    X['lists'][0].insert(k, dict(points=[tuple(round(v * 65536) for v in mid)], normals=[(0, 0, 0)],
                                 polys=[(0, 0, 0, 0, 0, 0, 0)], attrs=[like['attrs'][0]]))
    toks.insert(at, ('part', 0x00))
    host = makepack.replace_chunk(host, 2, x8model.mesh_write(X))
    hrig = copy.deepcopy(hrig)
    for p in hrig['parts']:
        if p['part'] >= k: p['part'] += 1
    for f in ('head_part', 'weapon_part'):
        if hrig.get(f) is not None and hrig[f] >= k: hrig[f] += 1
    hrig['parts'].insert(k, dict(part=k, bone=bone, role='pelvis', side='', polygons=1, free=False,
                                 box=[[round(v, 2) for v in mid]] * 2, added=True))
    hrig['points']['pelvis'] = [round(v, 2) for v in mid]
    hrig['notes'] = hrig.get('notes', []) + [f'a pelvis part added on bone {bone} (its legs\' bone, no part of its own)']
    return host, hrig


def _chunk_of(d, i):
    c = x8view.chunks(d)[i]
    return d[c['off']:c['off'] + c['size']]


# rig characters whose forearm weapon goes on another character whole, the character's forearm on that side left out
# (the owner, 15 Dec 2026: Hera's Cestus is a leather sleeve and a glove 3.1 long; cut at the wrist, Synbios' forearm
# and the glove read as two forearms). Kahn's are cut at the wrist, the character's forearm above his fist (the
# owner's way for David and Produn on Kahn, 27 Nov)
WHOLE_FOREARM = ('Hera',)


def forearm_of(host_e):
    """'whole' or 'cut': how a rig's forearm weapon goes on another character (WHOLE_FOREARM)"""
    return 'whole' if host_e.get('name') in WHOLE_FOREARM else 'cut'


def plan(donor, drig, host, hrig, host_others=(), keep_gear=True, forearm='cut'):
    """-> {assign: {host part: [donor parts]}, fold: [host parts], keep: [host parts], forearm, notes}. The survey
    marks each model's weapon gear ("gear": parts that change between its character's weapon slots, held): the
    rig's stays, the character's is left out (its bow is not the new weapon). forearm (a rig whose forearm and fist
    are its weapon): 'cut' the weapon at the wrist, the character's forearm above its fist; 'whole' the weapon as it
    is, the character's forearm there left out (forearm_of)"""
    notes = []
    if group(drig) != group(hrig) or drig['family'] == 'other':
        raise ValueError(f'a {group(drig)} character on a {group(hrig)} rig: not offered')
    dparts, hparts = drig['parts'], hrig['parts']
    hmain = {_key(p): p['part'] for p in hparts if is_main(p['role'])}
    dmain = {_key(p): p['part'] for p in dparts if is_main(p['role'])}
    assign = {}
    for k, hp in hmain.items():
        if k in dmain: assign[hp] = [dmain[k]]
    # a one-piece hand on a rig's two-piece hand (back of the hand, then the fist; rigsurvey_core): on the fist where
    # the fist's bone carries the weapon (the grip stays in the hand: Synbios' fist moves 0.67 against the back of
    # his hand), else on the back of the hand, whose bone turns at the wrist (on his shield arm's fist, Hayward's
    # left wrist stood 1.34 open, on the back of the hand 0.22); its top at the rig's wrist either way
    _, hparent, howner, hmount = rigs.skeleton(host)
    def carries(b):
        x = hmount
        while x is not None:
            if x == b: return True
            x = hparent.get(x)
        return False
    for sd in ('left', 'right'):
        h1, h2 = hmain.get(('hand', sd)), hmain.get(('hand 2', sd))
        if h1 is None or h2 is None or ('hand 2', sd) in dmain or ('hand', sd) not in dmain: continue
        b1, b2 = howner.get(h1), howner.get(h2)
        on = h2 if carries(b2) else h1
        assign.pop(h1, None); assign[on] = [dmain[('hand', sd)]]
    # the character's main pieces the rig lacks merge into the nearest the rig has: no waist into the chest, a
    # second shin into the shin, a shoulder pad into the upper arm, the hindquarters into the one horse body
    near = {'neck': ['head', 'chest'], 'waist': ['chest', 'pelvis'], 'pelvis': ['waist', 'chest'], 'chest': ['waist'],
            'forearm': ['upper arm', 'hand'], 'hand': ['forearm'], 'shoulder': ['upper arm'], 'upper arm': ['shoulder'],
            'thigh': ['shin', 'foot'], 'shin': ['thigh', 'foot'], 'foot': ['shin']}   # Primula's hind legs: one part
    # a rig whose forearm and fist on one side are its weapon (Kahn): the character's forearm there goes in with the
    # weapon's fist (build: weapon_forearm), its hand there and their extras left out
    wf = (hrig.get('weapon_forearm') or {}).get('side')
    on_wf = lambda role, side: wf and side == wf and base_role(role) in ('forearm', 'hand')
    if wf and forearm == 'whole':
        notes.append(f'its {wf} forearm and hand left out (the rig\'s {wf} forearm and fist are its weapon, kept whole)')
    elif wf: notes.append(f'its {wf} forearm goes in with the rig\'s fist (the rig\'s {wf} forearm is its weapon); '
                          f'its {wf} hand left out')
    for k, dp in dmain.items():
        if k in hmain: continue
        role, side = k
        if on_wf(role, side): continue
        tries = [(n, side) for n in ([base_role(role)] if base_role(role) != role else [])
                 + near.get(role, near.get(base_role(role), []))]
        if role == 'horse': tries += [('horse', x) for x in ('', 'front', 'back') if x != side]
        tgt = next((hmain[t] for t in tries if t in hmain), None)
        if tgt is not None: assign.setdefault(tgt, []).append(dp)
        else: notes.append(f'its {side} {role} has no place on this rig: left out'.replace('  ', ' '))
    # the character's extras: into the rig part its region's piece went to (its own weapon gear left out)
    region_main = {'hair': 'head', 'back': 'chest', 'hips': 'pelvis', 'tail': 'horse'}
    limbs = ('shoulder', 'upper arm', 'forearm', 'hand', 'thigh', 'shin', 'foot')
    dropped = 0
    # a part lying mostly below the feet at rest is put in place by its own bone's animation (Hayward's and Bernard's
    # quiver hangs 7 below their feet until their animation lifts it to the back): the rig's animation won't, so it
    # would hang through the floor. One or two such parts; more is a hem the survey's feet stand above (Gracia's robe)
    feet_y = [p['box'][1][1] for p in dparts if base_role(p['role']) == 'foot']
    floor = max(feet_y) if feet_y else None
    low = [p['part'] for p in dparts if floor is not None and not is_main(p['role']) and p['role'] not in ('weapon', 'gear')
           and p['box'][1][1] - floor > (p['box'][1][1] - p['box'][0][1]) / 2]
    if len(low) > 2: low = []
    shields = []
    for p in dparts:
        if is_main(p['role']) or p['role'] == 'weapon' or p['part'] in low: continue
        if p['role'] == 'gear': dropped += 1; continue
        if p['role'] == 'shield': shields.append(p['part']); continue    # the owner's look (Synbios on bows, Cesti)
        if p['role'] in ('arm extra', 'leg extra'):
            c = [q for q in dparts if base_role(q['role']) in limbs and q['side'] == p['side']]
            ctr = [(a + b) / 2 for a, b in zip(*p['box'])]
            m = min(c, key=lambda q: math.dist(ctr, [(a + b) / 2 for a, b in zip(*q['box'])]), default=None)
            if m and on_wf(m['role'], m['side']): continue
            k = _key(m) if m else None
            if k and k not in hmain: k = next(((n, k[1]) for n in [base_role(k[0])] + near.get(k[0], []) if (n, k[1]) in hmain), k)
        else:
            want = region_main.get(p['role'])
            k = (want, p['side'] if want == 'horse' else '') if want else None
            if want == 'horse' and k not in hmain: k = next((('horse', x) for x in ('', 'front', 'back') if ('horse', x) in hmain), k)
            if k not in hmain and want == 'pelvis': k = ('chest', '')
        tgt = hmain.get(k) if k else None
        # a rig piece the character has nothing of its own for carries the extras alone (Kate's skirt on Zero's
        # pelvis: her waist went into his chest)
        if tgt is not None: assign.setdefault(tgt, []).append(p['part'])
        else: notes.append(f'its part {p["part"]} ({p["role"]}) has no place: left out')
    if dropped: notes.append(f'its own weapon gear left out ({dropped} parts)')
    if shields: notes.append(f'its shield left out (part {", ".join(map(str, shields))})')
    if low: notes.append(f'its parts {", ".join(map(str, low))} lie below its feet until its own animation lifts '
                         f'them: left out')
    keep, fold = [], []
    for p in hparts:
        i = p['part']
        if i in assign: continue
        if p['role'] == 'weapon' or (keep_gear and (p['role'] == 'gear' or p.get('ammo'))): keep.append(i)
        else: fold.append(i)
    store = [p['part'] for p in hparts if p.get('ammo') and p['part'] not in assign]
    if store and keep_gear: notes.append(f'the rig\'s store kept (part {", ".join(map(str, store))}: its shot draws from it)')
    return dict(assign=assign, fold=fold, keep=keep, family=hrig['family'], forearm=forearm, notes=notes)


def _rotation(u, v):
    """the 3 x 3 rotation turning direction u onto direction v"""
    nu, nv = math.sqrt(sum(x * x for x in u)) or 1, math.sqrt(sum(x * x for x in v)) or 1
    a = [x / nu for x in u]; b = [x / nv for x in v]
    c = sum(x * y for x, y in zip(a, b))
    w = [a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]]
    sn = math.sqrt(sum(x * x for x in w))
    if sn < 1e-9:
        return [[1, 0, 0], [0, 1, 0], [0, 0, 1]] if c > 0 else [[-1, 0, 0], [0, -1, 0], [0, 0, 1]]
    k = [x / sn for x in w]
    K = [[0, -k[2], k[1]], [k[2], 0, -k[0]], [-k[1], k[0], 0]]
    K2 = [[sum(K[i][m] * K[m][j] for m in range(3)) for j in range(3)] for i in range(3)]
    return [[(1 if i == j else 0) + sn * K[i][j] + (1 - c) * K2[i][j] for j in range(3)] for i in range(3)]


def _apply(R, p): return tuple(sum(R[i][j] * p[j] for j in range(3)) for i in range(3))


def _transform(drig, hrig):
    """-> function part -> (point function, rotation or None) for the placing in the module's notes"""
    dp, hp = drig['points'], hrig['points']
    centaur = drig['family'] == 'centaur'
    H = hrig['measures']['height']
    s = H / drig['measures']['height']
    if centaur:
        # one skeleton (the knights' horse: Dantares on the Bow Knight, joints within 0.10 of the height of each
        # other's): as they lie. Another (Honesty's, four monsters', 0.13 and more off) is fitted joint by joint like a
        # humanoid: as they lay, legs came apart when the other skeleton's animation bent them (Campbell on Primula)
        common = [k for k in dp if k in hp and k.split(' ')[0] in ('shoulder', 'hip', 'knee', 'ankle', 'horse')]
        if common and max(math.dist(dp[k], hp[k]) for k in common) < 0.12 * H:
            return lambda part: ((lambda p: p), None)
    mid = lambda P, a, b: [(u + v) / 2 for u, v in zip(P[a], P[b])]
    dsh, hsh = mid(dp, 'shoulder left', 'shoulder right'), mid(hp, 'shoulder left', 'shoulder right')
    hsh[0] = 0.0
    # across, the body's middle by the survey's points (its geometry, alike both sides): joints solved from the keys
    # (jointfit) can lie unevenly (a sword arm that turns about one axis only), and Medion's head on Kate's rig
    # stood 0.44 off the middle by them (15 Dec 2026)
    sp = drig.get('survey_points', dp)
    dsh[0] = mid(sp, 'shoulder left', 'shoulder right')[0]
    roles = {p['part']: p for p in drig['parts']}

    def upper(p):
        return (hsh[0] + s * (p[0] - dsh[0]), hsh[1] + s * (p[1] - dsh[1]), hsh[2] + s * (p[2] - dsh[2]))

    def moved(a, b, k=s, R=None, shift=0.0, u=None):
        """donor point a onto rig point b, turned by R about a, scaled by k; with u (the rig's bone direction) only
        along u by k, across it by the body's scale s: a limb piece takes the rig's length and keeps its own
        thickness (scaled whole, Hedva's forearms on Hagane's long ones came out thicker than her upper arms)"""
        if R is None:
            return lambda p: (b[0] + k * (p[0] - a[0]), b[1] + k * (p[1] - a[1]), b[2] + shift + k * (p[2] - a[2]))
        def f(p):
            q = _apply(R, (p[0] - a[0], p[1] - a[1], p[2] - a[2]))
            if u is None: return (b[0] + k * q[0], b[1] + k * q[1], b[2] + shift + k * q[2])
            t = q[0] * u[0] + q[1] * u[1] + q[2] * u[2]
            return tuple(b[i] + s * (q[i] - t * u[i]) + k * t * u[i] + (shift if i == 2 else 0.0) for i in range(3))
        return f

    if centaur:
        # the horse by the middle of its halves (a rig's halves may not be the character's)
        hc = lambda P: [sum(v) / len(v) for v in zip(*[P[k] for k in ('horse front', 'horse back', 'horse') if k in P])] \
            if any(k in P for k in ('horse front', 'horse back', 'horse')) else P.get('pelvis')
        da, ha = hc(dp), hc(hp)
        body = moved(da, ha) if da and ha else upper
        dz = 0.0
    else:
        dhip, hhip = mid(dp, 'hip left', 'hip right'), mid(hp, 'hip left', 'hip right')
        dhip[0] = mid(sp, 'hip left', 'hip right')[0]
        # the legs and pelvis moved front to back so the hips stand under the chest as on the character's own model
        dz = (hsh[2] + s * (dhip[2] - dsh[2])) - hhip[2]
        body = moved(dhip, (0.0, hhip[1], hhip[2]), shift=dz)

    def turn(joint, side, kind):
        """(the turn, the stretch, the rig's direction) from a joint to the next joint both models have: the
        character's direction turned onto the rig's, its length stretched to the rig's (between half and twice the
        body's scale: a piece kept shorter than the rig's left a gap at the next joint)"""
        J = JOINTS[kind]
        da, ha = dp.get(f'{joint} {side}'), hp.get(f'{joint} {side}')
        nxt = next((j for j in J[J.index(joint) + 1:] if f'{j} {side}' in dp and f'{j} {side}' in hp), None)
        if not (da and ha and nxt): return None, s, None
        db, hb = dp[f'{nxt} {side}'], hp[f'{nxt} {side}']
        v = [hb[i] - ha[i] for i in range(3)]
        R = _rotation([db[i] - da[i] for i in range(3)], v)
        L = math.dist(ha, hb)
        k = L / (math.dist(da, db) or 1)
        return R, min(max(k, 0.5 * s), 2.0 * s), ([x / L for x in v] if L else None)

    def dx(kind, side):
        """how far across a limb moves from the rig's joints to hang where the character's own chest or hips put it:
        Hedva's shoulders 3.8 apart on Hagane's 6.2 hung her arms off her chest; Hayward's 9.2 on Synbios' 6.7 sank
        his upper arms into his. Across only: a swing forward or back turns about that axis, so the joint holds"""
        top = 'shoulder' if kind == 'arm' else 'hip'
        a, b = dp.get(f'{top} {side}'), hp.get(f'{top} {side}')
        if not a or not b: return 0.0
        return (upper if kind == 'arm' else body)(a)[0] - b[0]

    def limb(role, side):
        kind = 'arm' if role in ARM else 'leg'
        chain = ARM if kind == 'arm' else LEG
        top = LIMB_TOP[role]
        a, b = dp.get(f'{top} {side}'), hp.get(f'{top} {side}')
        if b: b = (b[0] + dx(kind, side), b[1], b[2])
        if not a or not b:
            # the rig has no joint here (a one-part hind leg, an arm without an elbow): with the piece above, or the
            # body at the top of the limb
            above = next((r for r in reversed(chain[:chain.index(role)]) if LIMB_TOP[r] != top), None)
            if above: return limb(above, side)
            return (upper if kind == 'arm' else body), None
        if role == 'foot': R, k, u = None, s, None           # the feet stay flat on the floor
        elif role in TURN_AS:                                # a hand turns as its forearm, a shoulder cap as the arm,
            J = JOINTS[kind]                                 # neither stretched
            prev = next((j for j in reversed(J[:J.index(top)]) if f'{j} {side}' in dp and f'{j} {side}' in hp), None)
            R, k, u = turn(prev if role == 'hand' and prev else top, side, kind)
            k, u = s, None
        else: R, k, u = turn(top, side, kind)
        return moved(a, b, k, R, dz if kind == 'leg' else 0.0, u), R

    def f(part):
        r = roles.get(part)
        if r is None: return upper, None
        role, side = (r['role'] if r['role'] in LIMB_TOP else base_role(r['role'])), r['side']
        if role in LIMB_TOP and side: return limb(role, side)
        if role in ('arm extra', 'leg extra') and side:
            # an extra moves with the limb piece it lies nearest
            c = [q for q in drig['parts'] if q['role'] in LIMB_TOP and q['side'] == side]
            ctr = [(x + y) / 2 for x, y in zip(*r['box'])]
            m = min(c, key=lambda q: math.dist(ctr, [(x + y) / 2 for x, y in zip(*q['box'])]), default=None)
            if m: return limb(m['role'], side)
        if role in ('horse', 'tail') or (role in ('pelvis', 'hips') and not centaur): return body, None
        return upper, None
    f.dx = dx                      # the build moves the rig's kept weapon and gear with the arm that holds them
    f.dz = dz                      # and turns the moved legs' and pelvis's keys about the moved joints (jointfit)
    return f


def put_parts(host, donor, hp, dps, xf_of):
    """host's part hp replaced by the donor's parts dps merged into one (each through xf_of(part)), their textures
    put in -> (bytes, new texture numbers)"""
    import wlzss
    dc = x8view.chunks(donor)
    dm = donor[dc[2]['off']:dc[2]['off'] + dc[2]['size']]
    drecs, dwr = makepack.part_records(dm)
    allrec = [r for _, r in drecs] + ([struct.unpack_from('>6I', dm, dwr)] if dwr is not None else [])
    pts, nrm, polys, attrs, base = [], [], bytearray(), bytearray(), 0
    for dp in dps:
        pt, npt, pl, npl, at, vn = allrec[dp]
        f, R = xf_of(dp)
        for k in range(npt):
            p = tuple(v / 65536 for v in struct.unpack_from('>3i', dm, pt + 12 * k))
            pts.append(struct.pack('>3i', *(round(v * 65536) for v in f(p))))
            if vn and R is not None:             # the vertex normal turned with the piece
                n = _apply(R, struct.unpack_from('>3h', dm, vn + 6 * k))
                nrm.append(struct.pack('>3h', *(max(-32768, min(32767, round(x))) for x in n)))
            else:
                nrm.append(dm[vn + 6 * k:vn + 6 * k + 6] if vn else b'\0\0\x10\0\0\0')
        for k in range(npl):
            q = bytearray(dm[pl + 20 * k:pl + 20 * k + 20])
            if R is not None:                    # and the face normal
                n = _apply(R, struct.unpack_from('>3i', q, 0))
                struct.pack_into('>3i', q, 0, *(round(x) for x in n))
            v = struct.unpack_from('>4H', q, 12)
            struct.pack_into('>4H', q, 12, *(x + base for x in v))
            polys += q
        attrs += dm[at:at + 12 * npl]
        base += npt
    npl_all = len(polys) // 20
    dwords, _ = wlzss.decompress(donor, dc[1]['off'])
    do0 = dc[0]['off']
    dhs, _, _ = struct.unpack_from('>III', donor, do0)
    used = sorted({struct.unpack_from('>H', attrs, 12 * k + 2)[0] for k in range(npl_all)
                   if struct.unpack_from('>H', attrs, 12 * k + 10)[0] & 0xF == 2})
    textures = []
    for tx in used:
        w, h, off, size = struct.unpack_from('>HHHH', donor, do0 + dhs + 8 * tx)
        px = (list(dwords[off * 4:off * 4 + w * h]) + [0] * w * h)[:w * h]
        textures.append((w, h, px, size))
    local = {tx: n for n, tx in enumerate(used)}
    for k in range(npl_all):
        if struct.unpack_from('>H', attrs, 12 * k + 10)[0] & 0xF == 2:
            struct.pack_into('>H', attrs, 12 * k + 2, local[struct.unpack_from('>H', attrs, 12 * k + 2)[0]])
    return makepack.put_head(host, hp, (), base, npl_all, (b''.join(pts), b''.join(nrm), bytes(polys), bytes(attrs)), textures)


def _shift_kept(out, host, hrig, keep, xf_of):
    """the rig's kept parts (its weapon, its gear) that hang on an arm moved across with that arm (the fitting's dx):
    else Hedva's arms, moved in onto her chest, would leave Hagane's shuriken in the air beside her hand"""
    dx = getattr(xf_of, 'dx', None)
    if dx is None or not keep: return out
    _, parent, owner, _ = rigs.skeleton(host)
    arm_bone = {owner.get(p['part']): p['side'] for p in hrig['parts'] if p['role'] in ARM and p['side'] in ('left', 'right')}
    for i in keep:
        b, sd = owner.get(i), None
        while b is not None and sd is None:
            sd = arm_bone.get(b); b = parent.get(b)
        d = dx('arm', sd) if sd else 0.0
        if abs(d) < 0.02: continue
        out, _ = put_parts(out, host, i, [i], lambda part, d=d: ((lambda p: (p[0] + d, p[1], p[2])), None))
    return out


def weapon_forearm(host, donor, drig, hrig, xf_of):
    """the rig's weapon is its forearm and fist on one side (Kahn's cestus and glove: the survey's "weapon_forearm",
    its cut the wrist along the weapon): each weapon part list cut at the wrist, the fist kept, the character's own
    forearm on that side put in above it, fitted from the rig's elbow (the mount) to its wrist; the character's hand
    there is left out (plan). The owner's way (27 Nov 2026): Kahn's fist in place of the character's hand"""
    from weaponanim import textures, add_textures, chunk
    wf = hrig['weapon_forearm']; sd, cut, ax = wf['side'], wf['cut'], wf['axis']
    fa = [p['part'] for p in drig['parts'] if p['side'] == sd and base_role(p['role']) == 'forearm']
    D = x8model.mesh_read(chunk(donor, 2))
    fa = [i for i in fa if i < len(D['lists'][0])]
    used = sorted({a[2] for i in fa for a in D['lists'][0][i]['attrs'] if a[6] & 0xF == 2})
    out, remap = add_textures(host, textures(donor, used))
    H = x8model.mesh_read(chunk(out, 2))
    mk = next(tk[2] for tk in H['stream'] if tk[0] == 'marker' and tk[1] == 0x30)
    if list(mk[3:]) != [0, 0, 0, 65536, 65536, 65536, 65536]:
        raise ValueError('the weapon mount is turned or scaled: its forearm not fitted')
    pts, nrm, polys, attrs = [], [], [], []
    dx = xf_of.dx('arm', sd)
    for i in fa:
        p = D['lists'][0][i]
        f, R = xf_of(i)
        base = len(pts)
        for q, n in zip(p['points'], p['normals']):
            m = f(tuple(v / 65536 for v in q))
            m = (m[0] - dx, m[1], m[2])      # the fitting moves the whole weapon across with the arm
            pts.append(tuple(round(m[j] * 65536) - mk[j] for j in range(3)))
            nrm.append(tuple(max(-32768, min(32767, round(x))) for x in _apply(R, n)) if R is not None else tuple(n))
        for poly, a in zip(p['polys'], p['attrs']):
            nn = _apply(R, poly[:3]) if R is not None else poly[:3]
            polys.append((*(round(x) for x in nn), *(c + base for c in poly[3:7])))
            attrs.append((a[0], a[1], remap[a[2]] if a[6] & 0xF == 2 else a[2], *a[3:]))
    t_of = lambda v: sum(v[j] / 65536 * ax[j] for j in range(3))
    for li in range(1, len(H['lists'])):
        parts = []
        for p in H['lists'][li]:
            keep = [k for k, poly in enumerate(p['polys']) if sum(t_of(p['points'][c]) for c in poly[3:7]) / 4 >= cut - 0.75]
            vs = sorted({c for k in keep for c in p['polys'][k][3:7]})
            at = {c: n for n, c in enumerate(vs)}
            fp = [p['points'][c] for c in vs] + pts
            fn = [p['normals'][c] for c in vs] + nrm
            fq = [(*p['polys'][k][:3], *(at[c] for c in p['polys'][k][3:7])) for k in keep] \
                + [(*q[:3], *(c + len(vs) for c in q[3:7])) for q in polys]
            fa_ = [p['attrs'][k] for k in keep] + attrs
            parts.append(dict(p, points=fp, normals=fn, polys=fq, attrs=fa_))
        H['lists'][li] = parts
    m = x8model.mesh_write(dict(H, gaps={}, tail=None))
    if len(m) > x8view.MESH_MAX: raise ValueError(f'mesh {len(m):#x} bytes with the forearm in, over {x8view.MESH_MAX:#x}')
    return makepack.replace_chunk(out, 2, m)


def rest_places(donor, drig, pl):
    """(15 Dec 2026, Gracia's hair strand) a character part merged into a rig part while on a bone of its own lies, in
    the file, in its own bone's frame; merged, it is drawn in the main part's bone frame, so it sat where it would if
    the two bones were one (Gracia's strand 8.8 behind her head, 2.4 in her animations; Frank's tail on the floor
    beside him). -> {character part: (A, t)}: the part as it sits at the character's rest (Idle, first frame) in its
    main part's frame, p -> A p + t (A with the bone's scale: Frank's tail is drawn at 0.6 at rest, Kahn's big fist
    small). Parts hidden at rest (determinant under 0.01) and parts that would move less than 0.25 units (not seen;
    left so those builds stay as they were) stay as they were"""
    K = jointfit.Keys(donor)
    defs = K.A['defs']
    i = next((k for k, d in enumerate(defs) if d[2] == x8model.ANIM_IDS['idle']), None)
    if i is None: return {}
    keys = K.A['bones']
    if defs[i][0] & 0x1000:                       # loaded on demand: its own keys
        fl = [k for k, d in enumerate(defs) if d[0] & 0x1000]; j = fl.index(i)
        pick = x8view.loadable_pick(x8view.Model(donor)) or list(range(4, 4 + len(fl)))
        keys = K.loads.get(pick[j] if pick[j] is not None else 4 + j, {}).get('bones', keys)
    W = K.world(keys, defs[i][0] & 0xFFF, range(len(keys)))
    part = {p['part']: p for p in drig['parts']}
    pts = x8view.Model(donor).parts
    out = {}
    for hp, dps in pl['assign'].items():
        main = next((dp for dp in dps if dp in part and is_main(part[dp]['role'])), None)
        if main is None or part[main]['bone'] not in W: continue
        om, Mm = W[part[main]['bone']]
        Mi = jointfit._inv3(Mm)
        if Mi is None: continue
        for dp in dps:
            b = part.get(dp, {}).get('bone')
            if dp == main or b is None or b == part[main]['bone'] or b not in W: continue
            op, Mp = W[b]
            A = jointfit._mm(Mi, Mp)
            if abs(_det(A)) < 0.01: continue
            t = jointfit._mv(Mi, tuple(a - c for a, c in zip(op, om)))
            if max((math.dist(q, tuple(a + c for a, c in zip(_apply(A, q), t))) for q in pts[dp][0]), default=0) < 0.25: continue
            out[dp] = (A, t)
    return out


def _det(A):
    return (A[0][0] * (A[1][1] * A[2][2] - A[1][2] * A[2][1]) - A[0][1] * (A[1][0] * A[2][2] - A[1][2] * A[2][0])
            + A[0][2] * (A[1][0] * A[2][1] - A[1][1] * A[2][0]))


def _placed(xf_of, places):
    """xf_of with the rest places first: points p -> f(A p + t), normals turned by A's rotation, then R"""
    if not places: return xf_of
    def f(dp):
        g, R = xf_of(dp)
        if dp not in places: return g, R
        A, t = places[dp]
        n = [math.sqrt(sum(A[i][j] ** 2 for i in range(3))) or 1 for j in range(3)]
        Ar = [[A[i][j] / n[j] for j in range(3)] for i in range(3)]
        return (lambda p: g(tuple(a + c for a, c in zip(_apply(A, p), t)))), (Ar if R is None else jointfit._mm(R, Ar))
    return f


def build(donor, drig, host, hrig, pl, joints=True, rest=True):
    """-> (sub-model bytes, report {polygons, mesh, textures, problems, folded, joints}). When the mesh would pass
    its 0x8000 buffer, the kept gear farthest from the weapon is folded too, one part at a time (Kate's quiver for
    Medion). joints (humanoids): both models' joints from their keys, the moved limbs' keys turned about their moved
    joints and the trunk held together (jointfit.py); joints=False builds as before 14 Dec 2026, for comparing. rest
    (humanoid characters): parts merged from bones of their own placed as at the character's rest (rest_places);
    rest=False builds as before 15 Dec 2026"""
    fitting = joints and jointfit.humanoid(drig) and jointfit.humanoid(hrig)
    places = rest_places(donor, drig, pl) if rest and jointfit.humanoid(drig) else {}
    jrep = {}
    if fitting:
        drig, jrep['character_joints'] = jointfit.joints(donor, drig, mirror=True)
        hrig, jrep['rig_joints'] = jointfit.joints(host, hrig)
    xf_of = _transform(drig, hrig)
    if hrig.get('weapon_forearm') and pl.get('forearm', 'cut') == 'cut':                    # before the fitting
        host = weapon_forearm(host, donor, drig, hrig, xf_of)
    fold, folded = list(pl['fold']), []
    hparts = {p['part']: p for p in hrig['parts']}
    wpn = next((p for p in hrig['parts'] if p['role'] == 'weapon'), None)
    wc = [(a + b) / 2 for a, b in zip(*wpn['box'])] if wpn else [0, 0, 0]
    while True:
        try:
            out = makepack.fold_parts(host, sorted(set(fold) | set(pl['assign'])))   # small first: the mesh stays in its buffer
            for hp, dps in sorted(pl['assign'].items()):
                out, _ = put_parts(out, donor, hp, dps, _placed(xf_of, places))
            out = _shift_kept(out, host, hrig, [i for i in pl['keep'] if i not in fold], xf_of)
            break
        except ValueError as e:
            if 'mesh' not in str(e): raise
            spare = [i for i in pl['keep'] if i not in fold and hparts.get(i, {}).get('role') != 'weapon']
            if not spare: raise
            far = max(spare, key=lambda i: math.dist(wc, [(a + b) / 2 for a, b in zip(*hparts[i]['box'])]))
            fold.append(far); folded.append(far)
    if fitting:
        out, r = jointfit.fit(out, pl, drig, hrig, xf_of)
        jrep.update(r)
    out = makepack.compact_textures(out)
    M = x8view.Model(out)
    rep = dict(polygons=M.polygons, mesh=M.mesh_bytes, textures=M.tex_bytes, problems=list(M.problems()),
               folded=[f'{hparts[i]["role"]} (part {i})' for i in folded], joints=jrep)
    if folded: rep['notes'] = [f'folded to fit the mesh buffer: {", ".join(rep["folded"])}']
    if M.polygons > LIMITS['polygons']: rep['problems'].append(f'{M.polygons} polygons: over the defender limit 512 (crashes when attacked)')
    if M.tex_bytes > LIMITS['textures']: rep['problems'].append(f'textures {M.tex_bytes:#x} bytes: over {LIMITS["textures"]:#x} (drawn wrong)')
    return out, rep


# ---- the module: a character's weapon grid, candidates ranked, a pack written ------------------------------------
STAGE_OF = {0: 'U', 1: 'P1', 2: 'P2'}
PROPORTIONS = ('head height', 'shoulder width', 'torso length', 'hip height', 'upper arm left', 'forearm left',
               'thigh left', 'shin left', 'chest over hips z')


def verified(work):
    """Work/rigs/verified.json: {rig id: true} once someone has checked the rig's review sheet"""
    try: return json.load(open(os.path.join(work, 'rigs', 'verified.json'), encoding='utf-8'))
    except (OSError, ValueError): return {}


def set_verified(work, key, ok):
    v = verified(work)
    if ok: v[key] = True
    else: v.pop(key, None)
    os.makedirs(os.path.join(work, 'rigs'), exist_ok=True)
    json.dump(v, open(os.path.join(work, 'rigs', 'verified.json'), 'w', encoding='utf-8'), indent=1)
    return v


def overrides(work):
    """Work/rigs/overrides.json: {rig id: {"weapon_type": id}}: monster rigs given a weapon (they have no class row);
    the enemy Bow Knight's (monster 7) bow is known"""
    out = {'monster:7': {'weapon_type': 0x46, 'note': 'the enemy Bow Knight (S1 chapter 6): its bow'}}
    try: out.update(json.load(open(os.path.join(work, 'rigs', 'overrides.json'), encoding='utf-8')))
    except (OSError, ValueError): pass
    return out


def score(drig, hrig):
    """how far apart two rigs' proportions are (0 the same; each measure against its height, summed x 10)"""
    dm, hm = drig['measures'], hrig['measures']
    if not dm.get('height') or not hm.get('height'): return 9.0
    tot, n = 0.0, 0
    for k in PROPORTIONS:
        if k in dm and k in hm:
            tot += abs(dm[k] / dm['height'] - hm[k] / hm['height']); n += 1
    return round(tot / n * 10, 2) if n else 9.0


def grid(R, name, tier, game, work):
    """a character's weapon grid at a tier: every weapon type a row; its own (the class row's slots) filled in, the
    others with the rigs that hold that weapon (same family), verified, complete and closest in proportions first;
    each with its specials and animations -> {character, family, rows: [{type, name, own, candidates}], slots}"""
    me = R.get(f'{name}:{tier}:1')
    if not me: raise ValueError(f'{name} has no model at tier {tier}')
    fam, drig = group(me['rig']), me['rig']
    ver, ovr = verified(work), overrides(work)
    own = {e['weapon_type']: (k, e) for k, e in R.items()
           if e.get('name') == name and e.get('tier') == tier and e['kind'] == 'character' and e.get('weapon_type')}
    types = sorted({e['weapon_type'] for e in R.values() if e.get('weapon_type')} | {v['weapon_type'] for v in ovr.values()})
    rows = []
    for wt in types:
        row = dict(type=wt, name=game.text(0x81B + wt), own=None, candidates=[])
        if wt in own:
            k, e = own[wt]
            row['own'] = dict(rig=k, slot=e['slot'], specials=e['specials'], animations=e['animations'])
        for k, e in R.items():
            w = ovr.get(k, {}).get('weapon_type', e.get('weapon_type'))
            if w != wt or group(e['rig']) != fam or fam == 'other' or e.get('name') == name: continue
            row['candidates'].append(dict(rig=k, name=e['name'], class_name=e.get('class_name', ''), tier=e.get('tier'),
                                          slot=e['slot'], specials=e['specials'], animations=e['animations'],
                                          polygons=e['rig'].get('polygons'), complete=e['rig'].get('complete', False),
                                          verified=bool(ver.get(k)), score=score(drig, e['rig']),
                                          note=ovr.get(k, {}).get('note', '')))
        row['candidates'].sort(key=lambda c: (not c['verified'], not c['complete'], c['score']))
        rows.append(row)
    return dict(character=name, tier=tier, family=fam, rig=f'{name}:{tier}:1', rows=rows, slots=4,
                own_slots=len(own), measures=drig['measures'], complete=drig.get('complete', False))


def generate(disc, t, R, name, tier, rig_key):
    """the character's model on that rig -> (bytes, report)"""
    me = R[f'{name}:{tier}:1']
    donor = rigs.model_of(disc, t, me)
    host_e = R[rig_key]
    host = rigs.model_of(disc, t, host_e)
    others = []
    if host_e['kind'] == 'character':          # the rig character's other weapon slots tell its weapon gear apart
        for k, e in R.items():
            if e.get('name') == host_e['name'] and e.get('tier') == host_e['tier'] and k != rig_key:
                others.append(rigs.model_of(disc, t, e))
    host, hrig = prepare_rig(host, host_e['rig'])
    pl = plan(donor, me['rig'], host, hrig, others, forearm=forearm_of(host_e))
    out, rep = build(donor, me['rig'], host, hrig, pl)
    rep.update(plan_notes=pl['notes'], rig=rig_key, specials=host_e['specials'])
    return out, rep


def make_pack(disc, t, game, R, name, tier, picks, out_dir):
    """a pack of the character at that tier (its stage U, P1 or P2) with a model per pick, in order (weapon slots 1-4):
    {"type": id, "own": slot} keeps its own model, {"type": id, "rig": key} builds one on that rig; its sprites its
    own -> (the pack's folder, [report per pick])"""
    if len(picks) > 4: raise ValueError('a character has 4 weapon slots')
    me = R[f'{name}:{tier}:1']
    c, st = me['character'], STAGE_OF[tier]
    pack = os.path.join(out_dir, name)
    os.makedirs(pack, exist_ok=True)
    reports, weapons, ranged = [], [], False
    for k, pk in enumerate(picks, 1):
        if pk.get('own'):
            data = makepack.sub_models(disc, t, c, tier)[pk['own'] - 1]
            rep, anims = dict(own=pk['own']), R[f'{name}:{tier}:{pk["own"]}']['animations']
        else:
            data, rep = generate(disc, t, R, name, tier, pk['rig'])
            anims = R[pk['rig']]['animations']
        ranged = ranged or 'Attack at range' in anims
        p = os.path.join(pack, st, f'model{k}'); os.makedirs(p, exist_ok=True)
        open(os.path.join(p, 'model.x8'), 'wb').write(data)
        weapons.append(game.text(0x81B + pk['type']))
        rep['type'] = weapons[-1]; reports.append(rep)
    for kind in ('battle', 'field'):
        makepack.write_set(disc, t, c, tier, kind, os.path.join(pack, st, 'sprites', kind), [])
    desc = '; '.join(f'{r["type"]}: ' + (f'its own slot {r["own"]}' if r.get('own') else f'on {r["rig"]}') for r in reports)
    meta = dict(name=name, pool='Shining Force III', csv_key=name, stages=[st], weapons=weapons,
                options=dict(leader=False, flies=False, melee=not ranged, ranged=ranged, magic=False, counter=True,
                             weapon_special=False), notes='Weapon models (weaponmodel.py): ' + desc)
    json.dump({'format': 'sf3-randomizer-character/2', 'meta': meta, 'files': {}},
              open(os.path.join(pack, 'character.json'), 'w', encoding='utf-8'), indent=2)
    return pack, reports
