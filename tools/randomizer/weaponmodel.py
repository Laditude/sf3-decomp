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
    the rig's length of that segment, so the rig's animation bends it where the rig bends;
  - the pelvis and the legs moved front to back to stand under the character's own chest as on its own model (Kate's
    legs stand 1.5 forward of her chest; Medion's top half looked behind his legs);
  - the character's extras (hair, pauldrons, belts) merged into the rig part of the piece they hang from; the rig's
    own body extras (hair, skirt) folded to one point, its weapon gear (the parts that differ between its weapon
    slots: bow limbs, arrows) and its weapon kept.
Centaur on centaur: the same skeleton, every part as it lies (Dantares on the Bow Knight)."""
import os, sys, struct, math, json
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import x8view, makepack, rigs

MAIN = ('head', 'neck', 'chest', 'waist', 'pelvis', 'horse', 'upper arm', 'forearm', 'hand', 'thigh', 'shin', 'foot')
UPPER = ('head', 'neck', 'chest', 'waist', 'hair', 'back')            # placed with the shoulder line
LIMB_TOP = {'upper arm': 'shoulder', 'forearm': 'elbow', 'hand': 'wrist', 'thigh': 'hip', 'shin': 'knee', 'foot': 'ankle'}
SEGMENT = {'upper arm': ('shoulder', 'elbow'), 'forearm': ('elbow', 'wrist'), 'thigh': ('hip', 'knee'),
           'shin': ('knee', 'ankle')}
LIMITS = dict(polygons=512, mesh=x8view.MESH_MAX, textures=makepack.TEX_SIDE)   # the defender limit; the buffers


def _key(p):
    """a part's role and side ('' for the middle; a centaur's legs 'front left' ...)"""
    return p['role'], p['side']


def gear_parts(host, others):
    """the rig's parts that belong to its weapon: those not drawn the same in its other weapon slots (bow limbs,
    arrows, a quiver that changes) -> set of part numbers"""
    H = x8view.Model(host)
    if not others: return set()
    # by geometry (the slots number their parts differently: Kate's bow slot has one more); a part missing from ANY
    # other slot changes with the weapon (Kate's bow limbs are in her shell slot too, not in her crossbow slot)
    sets = [{(tuple(pts), len(polys)) for pts, polys in x8view.Model(o).parts if pts} for o in others]
    return {i for i, (pts, polys) in enumerate(H.parts) if pts and any((tuple(pts), len(polys)) not in s for s in sets)}


def plan(donor, drig, host, hrig, host_others=(), keep_gear=True):
    """-> {assign: {host part: [donor parts]}, fold: [host parts], keep: [host parts], mode, notes}"""
    notes = []
    if drig['family'] != hrig['family'] or drig['family'] == 'other':
        raise ValueError(f'a {drig["family"]} character on a {hrig["family"]} rig: not offered')
    dparts, hparts = drig['parts'], hrig['parts']
    hmain = {_key(p): p['part'] for p in hparts if p['role'] in MAIN}
    dmain = {_key(p): p['part'] for p in dparts if p['role'] in MAIN}
    assign = {}
    for k, hp in hmain.items():
        if k in dmain: assign[hp] = [dmain[k]]
    # the character's main pieces the rig lacks merge into the nearest the rig has (no waist: into the chest)
    near = {'neck': ['head', 'chest'], 'waist': ['chest', 'pelvis'], 'pelvis': ['waist', 'chest'],
            'chest': ['waist'], 'forearm': ['upper arm', 'hand'], 'hand': ['forearm']}
    for k, dp in dmain.items():
        if k in hmain: continue
        tgt = next((hmain[(n, k[1])] for n in near.get(k[0], []) if (n, k[1]) in hmain), None)
        if tgt is not None: assign.setdefault(tgt, []).append(dp)
        else: notes.append(f'its {k[1]} {k[0]} has no place on this rig: left out'.replace('  ', ' '))
    # the character's extras: into the rig part its region's main piece went to
    region_main = {'hair': 'head', 'back': 'chest', 'hips': 'pelvis', 'tail': 'horse'}
    for p in dparts:
        if p['role'] in MAIN or p['role'] == 'weapon': continue
        if p['role'] in ('arm extra', 'leg extra'):
            # the limb piece it lies nearest, same side
            c = [q for q in dparts if q['role'] in ('upper arm', 'forearm', 'hand', 'thigh', 'shin', 'foot')
                 and q['side'] == p['side']]
            ctr = [(a + b) / 2 for a, b in zip(*p['box'])]
            m = min(c, key=lambda q: math.dist(ctr, [(a + b) / 2 for a, b in zip(*q['box'])]), default=None)
            k = _key(m) if m else None
        else:
            want = region_main.get(p['role'])
            k = (want, '') if want else None
            if k not in hmain and want == 'pelvis': k = ('chest', '')
        tgt = hmain.get(k) if k else None
        if tgt is not None and tgt in assign: assign[tgt].append(p['part'])
        else: notes.append(f'its part {p["part"]} ({p["role"]}) has no place: left out')
    gear = gear_parts(host, host_others) if keep_gear else set()
    keep, fold = [], []
    for p in hparts:
        i = p['part']
        if i in assign: continue
        # the weapon's own pieces: on the arm (bow limbs, a string) or hung from no body bone (Kate's flying arrow);
        # what changes between weapon slots on the back or the hips folds (Zero's wings, a quiver)
        held = p['role'] in ('arm extra', 'other') or p.get('free')
        if p['role'] == 'weapon' or (i in gear and held): keep.append(i)
        else: fold.append(i)
    return dict(assign=assign, fold=fold, keep=keep, family=hrig['family'], notes=notes)


def _transform(drig, hrig):
    """{donor part: function (x, y, z) -> (x, y, z)} for the placing in the module's notes"""
    dp, hp = drig['points'], hrig['points']
    if drig['family'] == 'centaur':
        return lambda part: (lambda p: p)
    s = hrig['measures']['height'] / drig['measures']['height']
    mid = lambda P, a, b: [(u + v) / 2 for u, v in zip(P[a], P[b])]
    dsh, hsh = mid(dp, 'shoulder left', 'shoulder right'), mid(hp, 'shoulder left', 'shoulder right')
    dhip, hhip = mid(dp, 'hip left', 'hip right'), mid(hp, 'hip left', 'hip right')
    hsh[0] = 0.0
    # the legs and pelvis moved front to back so the hips stand under the chest as on the character's own model
    dz = (hsh[2] + s * (dhip[2] - dsh[2])) - hhip[2]
    roles = {p['part']: p for p in drig['parts']}

    def upper(p):
        return (hsh[0] + s * (p[0] - dsh[0]), hsh[1] + s * (p[1] - dsh[1]), hsh[2] + s * (p[2] - dsh[2]))

    def limb(role, side):
        top = LIMB_TOP[role]
        a, b = dp.get(f'{top} {side}'), hp.get(f'{top} {side}')
        if not a or not b: return upper
        k = s
        if role in SEGMENT:
            e0, e1 = SEGMENT[role]
            da, db = dp.get(f'{e1} {side}'), hp.get(f'{e1} {side}')
            if da and db:
                k = math.dist(b, db) / (math.dist(a, da) or 1)
                k = min(max(k, 0.8 * s), 1.25 * s)             # a segment no more than a quarter off the body's scale
        shift = dz if role in ('thigh', 'shin', 'foot') else 0.0
        return lambda p: (b[0] + k * (p[0] - a[0]), b[1] + k * (p[1] - a[1]), b[2] + shift + k * (p[2] - a[2]))

    def pelvis(p):
        return (s * (p[0] - dhip[0]), hhip[1] + s * (p[1] - dhip[1]), hhip[2] + dz + s * (p[2] - dhip[2]))

    def f(part):
        r = roles.get(part)
        if r is None: return upper
        role, side = r['role'], r['side']
        if role in LIMB_TOP and side: return limb(role, side)
        if role in ('pelvis', 'hips'): return pelvis
        return upper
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
        f = xf_of(dp)
        for k in range(npt):
            p = tuple(v / 65536 for v in struct.unpack_from('>3i', dm, pt + 12 * k))
            pts.append(struct.pack('>3i', *(round(v * 65536) for v in f(p))))
            nrm.append(dm[vn + 6 * k:vn + 6 * k + 6] if vn else b'\0\0\x10\0\0\0')
        for k in range(npl):
            q = bytearray(dm[pl + 20 * k:pl + 20 * k + 20])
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


def build(donor, drig, host, hrig, pl):
    """-> (sub-model bytes, report {polygons, mesh, textures, problems, folded}). When the mesh would pass its 0x8000
    buffer, the kept gear farthest from the weapon is folded too, one part at a time (Kate's quiver for Medion)"""
    xf_of = _transform(drig, hrig)
    fold, folded = list(pl['fold']), []
    hparts = {p['part']: p for p in hrig['parts']}
    wpn = next((p for p in hrig['parts'] if p['role'] == 'weapon'), None)
    wc = [(a + b) / 2 for a, b in zip(*wpn['box'])] if wpn else [0, 0, 0]
    while True:
        try:
            out = makepack.fold_parts(host, sorted(set(fold) | set(pl['assign'])))   # small first: the mesh stays in its buffer
            for hp, dps in sorted(pl['assign'].items()):
                out, _ = put_parts(out, donor, hp, dps, xf_of)
            break
        except ValueError as e:
            if 'mesh' not in str(e): raise
            spare = [i for i in pl['keep'] if i not in fold and hparts.get(i, {}).get('role') != 'weapon']
            if not spare: raise
            far = max(spare, key=lambda i: math.dist(wc, [(a + b) / 2 for a, b in zip(*hparts[i]['box'])]))
            fold.append(far); folded.append(far)
    out = makepack.compact_textures(out)
    M = x8view.Model(out)
    rep = dict(polygons=M.polygons, mesh=M.mesh_bytes, textures=M.tex_bytes, problems=list(M.problems()),
               folded=[f'{hparts[i]["role"]} (part {i})' for i in folded])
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
    fam, drig = me['rig']['family'], me['rig']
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
            if w != wt or e['rig']['family'] != fam or fam == 'other' or e.get('name') == name: continue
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
    pl = plan(donor, me['rig'], host, host_e['rig'], others)
    out, rep = build(donor, me['rig'], host, host_e['rig'], pl)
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
