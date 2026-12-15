"""Weapon animation recipes: a character's model for a weapon it has no model of, made from the discs at build time by
a recipe (data/weapon_models/recipes.json; docs/WEAPON_MODELS.md "Recipes"). A recipe takes a base and changes it:

  base       {"own": slot}: the character's own sub-model of that weapon slot (its skeleton and animations), or
             {"rig": key, "gear": [parts]}: the character's body fitted onto another model (weaponmodel.py), a monster's
             included; "gear" names the rig's parts that are its weapon (a monster has no weapon part list: the
             Destonia Soldier's halberd is body part 10)
  weapon     the new weapon's type name (Blade, Cestus, ...)
  weapon_from  the sub-model whose weapon part list is put in ("Medion:{t}:3": {t} the tier, the nearest the
             donor has); the host's mount (0x30) stays, its tip (0x11) and grip (0x10) markers move with the weapon;
             weapon_align "tip": the donor's tip to the host's mount (Kahn's fist weapons, mounted at his elbow);
             a list: candidates in order, the first whose weapon fits the mesh buffer and 552 polygons taken (Turk)
  weapon_scale "height": the weapon scaled about the mount by the character's height over its holder's (Turk's
             height from the convert survey, without his rider: the owner's A, 15 Dec 2026)
  convert    {"Attack close": {"from": "monster:30", "head": 19, "gear": [...], "attach": {"23": 22}}}: that
             animation converted from the source's onto the character's skeleton (retarget.by_survey: bones paired
             by survey role; head and gear for the character's survey; attach: roots carried with a bone)
  anims      {"Special 1": "Special 2", ...}: that animation plays the other's definition (its frames, distance and
             commands: hits, freezes, sounds); a definition the model lacks is added; loaded-on-demand ones share
             the chunk (x8view.fix_loadable pairs the records again)
  distance   {"Attack close": 20}: a definition's distance set
  status     complete (the owner confirmed it) / ready / draft / blocked, with notes (what the recipe can't do yet)

    python weaponanim.py OUT [--names Marky,Rock] [--film] [--tiers 1]     # packs per character and stage
The weapon part's geometry lies in the mount's frame (the grip at the origin, the blade along -z), so a weapon from
another model fits the host's hand as it fitted the donor's."""
import os, sys, json, struct, math, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(HERE, '..', 'data'))
import x8view, makepack, rigs, weaponmodel, x8model                   # noqa: E402

RECIPES = os.path.join(HERE, '..', '..', 'data', 'weapon_models', 'recipes.json')
CUE = r'P:\Projects\Modding - SF3 Project\SF3Sync\GS-9203_V1.001.cue'
WORK = r'P:/Projects/Modding - SF3 Project/Work'
STAGE = {0: 'U', 1: 'P1', 2: 'P2'}
POLYS_552 = 552          # COMBAT_POLYS_552 (the owner's WP1 A, 15 Dec 2026): a side's polygons with the switch on


def chunk(b, i):
    c = x8view.chunks(b)[i]
    return b[c['off']:c['off'] + c['size']]


def anim_id(name):
    if isinstance(name, int): return name
    return x8model.ANIM_IDS[name.lower()]


# ---- the weapon ----------------------------------------------------------------------------------------------------
def markers(b):
    """{marker: position (16.16 ints)} of a sub-model's hierarchy (the first of each)"""
    out = {}
    for tk in x8model.mesh_read(chunk(b, 2))['stream']:
        if tk[0] == 'marker': out.setdefault(tk[1], tk[2][:3])
    return out


def textures(b, numbers):
    """{texture number: (width, height, words, VDP1 CMDSIZE)} of a sub-model"""
    import wlzss
    c = x8view.chunks(b)
    words, _ = wlzss.decompress(b, c[1]['off'])
    o0 = c[0]['off']; hs = struct.unpack_from('>I', b, o0)[0]
    out = {}
    for n in numbers:
        w, h, off, size = struct.unpack_from('>HHHH', b, o0 + hs + 8 * n)
        out[n] = (w, h, (list(words[off * 4:off * 4 + w * h]) + [0] * w * h)[:w * h], size)
    return out


def add_textures(b, tex):
    """b with the textures {number: (w, h, words, size)} appended -> (bytes, {number: its number in b})"""
    import wlzss
    c = x8view.chunks(b); o0 = c[0]['off']
    words = list(wlzss.decompress(b, c[1]['off'])[0])
    hs, cnt, _ = struct.unpack_from('>III', b, o0)
    entries = [b[o0 + hs + 8 * k:o0 + hs + 8 * k + 8] for k in range(cnt)]
    remap = {}
    for n, (w, h, px, size) in tex.items():
        while len(words) % 4: words.append(0)
        remap[n] = len(entries)
        entries.append(struct.pack('>HHHH', w, h, len(words) // 4, size)); words += px
    c0 = bytearray(b[o0:o0 + hs]) + b''.join(entries)
    struct.pack_into('>II', c0, 4, len(entries), 2 * len(words))
    out = makepack.replace_chunk(b, 0, bytes(c0))
    return makepack.replace_chunk(out, 1, wlzss.compress(words)), remap


def swap_weapon(host, donor, align='mount'):
    """the host with the donor's weapon part list (geometry and textures) in place of its own (part list 1, drawn at
    the mount); the tip and grip markers moved with it -> (bytes, note). Part lists past 1 (Robby's, a monk's
    unarmed arm) stay. align 'tip': the donor's tip goes to the host's mount (a fist weapon from Kahn, whose mount is
    at his elbow and whose weapon is his forearm and fist, the tip at the fist, onto a hand that holds a grip).
    align 'elbow': a forearm weapon onto a forearm weapon, each mount bone's turning point (its elbow) to the other's,
    the host's mount moved there (Hera's Cestus onto Frank, whose mount is 3.84 down his forearm: at his mount it
    began 3.2 below his elbow). align 'fist': the host's weapon kept and the donor's weapon put in its fist (hold_weapon:
    Robby's gauntlet, 15 Dec 2026)"""
    if align == 'fist': return hold_weapon(host, donor)
    H, D = x8model.mesh_read(chunk(host, 2)), x8model.mesh_read(chunk(donor, 2))
    if len(H['lists']) == 1 and any(tk[0] == 'marker' and tk[1] == 0x30 for tk in H['stream']):
        H['lists'].append([])      # a mount and no weapon list (Turk: his anchor is his claw, body parts): one added
    if len(H['lists']) < 2 or len(D['lists']) < 2 or not D['lists'][1]:
        raise ValueError('host or donor has no weapon part list')
    used = sorted({a[2] for p in D['lists'][1] for a in p['attrs'] if a[6] & 0xF == 2})
    out, remap = add_textures(host, textures(donor, used))
    hm = {tk[1]: tk[2][:3] for tk in reversed(H['stream']) if tk[0] == 'marker'}
    dm = {tk[1]: tk[2][:3] for tk in reversed(D['stream']) if tk[0] == 'marker'}
    if align == 'tip' and 0x11 not in dm: raise ValueError('the donor has no tip to align by')
    off = [dm[0x30][j] - dm[0x11][j] for j in range(3)] if align == 'tip' else [0, 0, 0]   # the mount frame shifted
    if align == 'elbow':
        import jointfit
        def elbow(b, m):
            K = jointfit.Keys(b)
            return jointfit.solve(K, K.mount, [v / 65536 for v in m])[0] if K.mount is not None else [v / 65536 for v in m]
        he, de = elbow(host, hm[0x30]), elbow(donor, dm[0x30])
        off = [dm[0x30][j] - round(de[j] * 65536) for j in range(3)]           # the donor's weapon about its elbow
        for tk in H['stream']:
            if tk[0] == 'marker' and tk[1] == 0x30: tk[2][:3] = [round(v * 65536) for v in he]
        hm[0x30] = [round(v * 65536) for v in he]
    parts = []
    for p in D['lists'][1]:
        parts.append(dict(p, points=[tuple(v[j] + off[j] for j in range(3)) for v in p['points']],
                          attrs=[(a[0], a[1], remap[a[2]] if a[6] & 0xF == 2 else a[2], *a[3:]) for a in p['attrs']]))
    H['lists'][1] = parts
    moved = []
    if 0x30 in hm and 0x30 in dm:
        for tk in H['stream']:
            if tk[0] == 'marker' and tk[1] in (0x10, 0x11) and tk[1] in dm:
                tk[2][:3] = [hm[0x30][j] + dm[tk[1]][j] - dm[0x30][j] + off[j] for j in range(3)]
                moved.append({0x10: 'grip', 0x11: 'tip'}[tk[1]])
    m = x8model.mesh_write(dict(H, gaps={}, tail=None))
    if len(m) > x8view.MESH_MAX: raise ValueError(f'mesh {len(m):#x} bytes with the new weapon, over {x8view.MESH_MAX:#x}')
    out = makepack.replace_chunk(out, 2, m)
    if len(H['lists']) == 2: out = makepack.compact_textures(out)        # the old weapon's textures out
    return out, 'weapon swapped' + (' at the elbow' if align == 'elbow' else '') + (f' ({", ".join(moved)} moved)' if moved else '')


def gauntlet_fist(b):
    """a weapon worn on the forearm (Robby's gauntlet, the weapon part list's one part on the mount bone) -> (the mount,
    the elbow, the fist) in the mount frame: the elbow is the mount bone's turning point (jointfit.solve); the fist is
    the middle of the fifth of the gauntlet's points furthest from it"""
    import math, jointfit
    H = x8model.mesh_read(chunk(b, 2))
    if len(H['lists']) < 2 or len(H['lists'][1]) != 1: raise ValueError('no one-part weapon to hold another in')
    mk = {tk[1]: [v / 65536 for v in tk[2][:3]] for tk in H['stream'] if tk[0] == 'marker'}
    K = jointfit.Keys(b)
    elbow = jointfit.solve(K, K.mount, mk[0x30])[0]
    pts = [[v / 65536 + mk[0x30][j] for j, v in enumerate(p)] for p in H['lists'][1][0]['points']]
    far = sorted(pts, key=lambda p: -math.dist(p, elbow))[:max(4, len(pts) // 5)]
    return mk[0x30], elbow, [sum(p[j] for p in far) / len(far) for j in range(3)]


def hold_weapon(host, donor):
    """(15 Dec 2026, the owner's A for Robby) the host's weapon (a gauntlet) kept and the donor's weapon part list merged
    into it, the donor's mount (its grip) at the gauntlet's fist: the weapon turns with the gauntlet in the host's own
    animations (Robby's spinning arm in Attack close and his specials). The tip marker moves to the new weapon's tip ->
    (bytes, note)"""
    H, D = x8model.mesh_read(chunk(host, 2)), x8model.mesh_read(chunk(donor, 2))
    if len(D['lists']) < 2 or not D['lists'][1]: raise ValueError('the donor has no weapon part list')
    mount, _, fist = gauntlet_fist(host)
    used = sorted({a[2] for p in D['lists'][1] for a in p['attrs'] if a[6] & 0xF == 2})
    out, remap = add_textures(host, textures(donor, used))
    off = [round((fist[j] - mount[j]) * 65536) for j in range(3)]
    g = H['lists'][1][0]
    for p in D['lists'][1]:
        base = len(g['points'])
        g['points'] += [tuple(v[j] + off[j] for j in range(3)) for v in p['points']]
        g['normals'] += p['normals']
        g['polys'] += [(*q[:3], *(i + base for i in q[3:])) for q in p['polys']]
        g['attrs'] += [(a[0], a[1], remap[a[2]] if a[6] & 0xF == 2 else a[2], *a[3:]) for a in p['attrs']]
    dm = {tk[1]: tk[2][:3] for tk in D['stream'] if tk[0] == 'marker'}
    moved = []
    for tk in H['stream']:
        if tk[0] == 'marker' and tk[1] == 0x11 and 0x11 in dm and 0x30 in dm:
            tk[2][:3] = [round(mount[j] * 65536) + off[j] + dm[0x11][j] - dm[0x30][j] for j in range(3)]
            moved.append('tip')
    m = x8model.mesh_write(dict(H, gaps={}, tail=None))
    if len(m) > x8view.MESH_MAX: raise ValueError(f'mesh {len(m):#x} bytes with the new weapon, over {x8view.MESH_MAX:#x}')
    out = makepack.replace_chunk(out, 2, m)
    return out, 'weapon held in the fist' + (f' ({", ".join(moved)} moved)' if moved else '')


# ---- the animations ------------------------------------------------------------------------------------------------
def remap(b, mapping=None, distance=None):
    """mapping {target: source}: the target plays the source's definition; distance {animation: value} -> (bytes,
    notes). The loadable entries are paired again afterwards (fix_loadable)"""
    A = x8model.anim_read(chunk(b, 3))
    defs = [list(d) for d in A['defs']]
    by = {d[2]: d for d in defs}
    notes = []
    for tgt, src in (mapping or {}).items():
        t, s = anim_id(tgt), anim_id(src)
        if s not in by: raise ValueError(f'no {src} to copy')
        new = [by[s][0], by[s][1], t, by[s][3], list(by[s][4])]
        if t in by:
            defs[defs.index(by[t])] = new; notes.append(f'{tgt} plays {src}')
        else:
            defs.append(new); notes.append(f'{tgt} added, playing {src}')
        by[t] = new
    for name, v in (distance or {}).items():
        t = anim_id(name)
        if t not in by: raise ValueError(f'no {name} for its distance')
        by[t][3] = int(v); notes.append(f'{name} distance {v}')
    if not notes: return b, notes
    defs.sort(key=lambda d: d[2])
    A = dict(A, defs=[tuple(d) for d in defs], gaps={}, tail=None)
    out = makepack.replace_chunk(b, 3, x8model.anim_write(A))
    out, note = x8view.fix_loadable(out)
    if note: notes.append(note)
    return in_order(out), notes


def in_order(b):
    """the chunks laid out in their header order when a pairing left one out of it (makepack.replace_chunk lays them
    in order; entries sharing a chunk get a copy each, as on the disc). Harold's charge, its chunk added at the end of
    the file but paired to entry 4 ahead of the others, drew no tank and hung the combat (27 Nov); every disc model
    has its chunks in order"""
    offs = [c['off'] for c in x8view.chunks(b)]
    if all(x <= y for x, y in zip(offs, offs[1:])): return b
    return makepack.replace_chunk(b, 0, chunk(b, 0))


# ---- a new motion --------------------------------------------------------------------------------------------------
def add_chunk(b, body):
    """the sub-model with one more chunk at its end (its room rounded up to 0x800) -> bytes"""
    cs = x8view.chunks(b)
    last = cs[-1]
    off = last['off'] + last['room'] if last['room'] else (last['off'] + last['size'] + 0x7FF) & ~0x7FF
    room = (len(body) + 0x7FF) & ~0x7FF
    head = bytearray(b[:0x800])
    struct.pack_into('>IIII', head, 16 * len(cs), off, len(body), room, 0)
    struct.pack_into('>I', head, 16 * (len(cs) + 1), 0xFFFFFFFF)
    rest = bytearray(b[0x800:off]); rest += bytes(off - 0x800 - len(rest))
    return bytes(head) + bytes(rest) + body


def pose_keys(b, aid=0x00):
    """each bone's first keys of an animation (default Idle) -> [{pos, rot, scale}] (16.16 / s16 values)"""
    A = x8model.anim_read(chunk(b, 3))
    d = next(x for x in A['defs'] if x[2] == aid)
    if d[0] & 0x1000: raise ValueError('the pose source must be a resident animation')
    s = d[0]
    out = []
    for bn in A['bones']:
        out.append({c: (min((k for k in bn[c] if k[0] >= s), key=lambda k: k[0], default=(None, None))[1]
                        or (bn[c][0][1] if bn[c] else None)) for c in x8model.CH})
    return out, A['rot_bytes']


def add_motion(b, aid, spec):
    """a new animation (aid) loaded on demand: every bone held in a pose (spec "pose": an animation, Idle by default)
    but spec "bone", whose position (an offset from its rest place, 16.16 in the files; here in units) follows spec
    "path" [[frame, x, y, z], ...] (straight between keys); spec "hits", "dust" (frames), "distance", "frames",
    "start" (a frame number no other definition of the model uses) -> (bytes, note). Harold's charge: his hull (bone
    1, the parent of all his parts but the projectile bone 0) forward along -z and back"""
    pose, rb = pose_keys(b, anim_id(spec.get('pose', 'Idle')))
    S, N = spec.get('start', 1000), spec['frames']
    bones = []
    for i, p in enumerate(pose):
        bn = {}
        for c in x8model.CH:
            v = p[c] if p[c] is not None else ((0, 0, 0, 16384) if c == 'rot' else (0, 0, 0) if c == 'pos' else (65536,) * 3)
            bn[c] = [(S, tuple(v)), (S + N - 1, tuple(v))]
        if i == spec['bone']:
            base = bn['pos'][0][1]
            bn['pos'] = [(S + f, tuple(base[j] + round(q * 65536) for j, q in enumerate(xyz))) for f, *xyz in spec['path']]
            if bn['pos'][-1][0] != S + N - 1: bn['pos'].append((S + N - 1, bn['pos'][-1][1]))
        bones.append(bn)
    u = x8model.loadable_write(dict(bones=bones, rot_bytes=rb, gaps={}, tail=None))
    words = list(struct.unpack(f'>{len(u) // 2}H', u))
    packed = x8model.pack(words)
    out = add_chunk(b, packed)
    A = x8model.anim_read(chunk(out, 3))
    cmds = sorted([(S + f, 0x06) for f in spec.get('hits', [])] + [(S + f, 0x07) for f in spec.get('dust', [])])
    defs = [d for d in A['defs'] if d[2] != aid] + [(S | 0x1000, N, aid, spec.get('distance', 0), cmds)]
    defs.sort(key=lambda d: d[2])
    out = makepack.replace_chunk(out, 3, x8model.anim_write(dict(A, defs=defs, gaps={}, tail=None)))
    out, note = x8view.fix_loadable(out)
    return in_order(out), f'{x8model.ANIM_NAMES.get(aid, hex(aid))} made: bone {spec["bone"]} along {spec["path"]}' + (f'; {note}' if note else '')


# ---- a recipe ------------------------------------------------------------------------------------------------------
def scale_weapon(b, k):
    """the weapon part list (list 1) scaled by k about the mount (its frame's origin), the grip and tip markers with it"""
    H = x8model.mesh_read(chunk(b, 2))
    H['lists'][1] = [dict(p, points=[tuple(round(v * k) for v in q) for q in p['points']]) for p in H['lists'][1]]
    mk = {tk[1]: tk[2][:3] for tk in H['stream'] if tk[0] == 'marker'}
    for tk in H['stream']:
        if tk[0] == 'marker' and tk[1] in (0x10, 0x11):
            tk[2][:3] = [round(mk[0x30][j] + (tk[2][j] - mk[0x30][j]) * k) for j in range(3)]
    m = x8model.mesh_write(dict(H, gaps={}, tail=None))
    if len(m) > x8view.MESH_MAX: raise ValueError(f'mesh {len(m):#x} bytes with the weapon scaled, over {x8view.MESH_MAX:#x}')
    return makepack.replace_chunk(b, 2, m)


def nearest(R, pattern, tier):
    """'Medion:{t}:3' at the tier, else the donor's nearest tier"""
    for d in sorted((0, 1, 2), key=lambda x: (abs(x - tier), -x)):
        k = pattern.replace('{t}', str(d))
        if k in R: return k
    raise KeyError(pattern)


def tiers_of(R, recipe):
    b = recipe['base']
    name = recipe['name']
    have = sorted({e['tier'] for e in R.values() if e.get('name') == name and e['kind'] == 'character'})
    if 'rig' in b and '{t}' in b['rig']:
        have = [t for t in have if any(b['rig'].replace('{t}', str(t)) == k for k in R)] or have
    return have


def build(disc, t, R, recipe, tier):
    """-> (sub-model bytes, report)"""
    name, b = recipe['name'], recipe['base']
    rep = dict(name=name, tier=tier, weapon=recipe['weapon'], notes=[])
    if 'own' in b:
        key = f'{name}:{tier}:{b["own"]}'
        data = rigs.model_of(disc, t, R[key]); rep['base'] = key
    else:
        key = nearest(R, b['rig'], tier) if '{t}' in b['rig'] else b['rig']
        me = R[f'{name}:{tier}:1']
        donor = rigs.model_of(disc, t, me)
        host_e = R[key]; host = rigs.model_of(disc, t, host_e)
        others = []
        if host_e['kind'] == 'character':
            others = [rigs.model_of(disc, t, e) for k, e in R.items()
                      if e.get('name') == host_e['name'] and e.get('tier') == host_e['tier'] and k != key]
            hrig = host_e['rig']
        else:                                     # a monster: its weapon named by the recipe, the rig surveyed without it
            hrig = rigs.survey(host, gear=set(b.get('gear', [])))
            hrig['flies'] = host_e['rig'].get('flies', False)
        host, hrig = weaponmodel.prepare_rig(host, hrig)          # a rig with no pelvis part gets one (Kate's)
        pl = weaponmodel.plan(donor, me['rig'], host, hrig, others, forearm=weaponmodel.forearm_of(host_e))
        data, brep = weaponmodel.build(donor, me['rig'], host, hrig, pl)
        rep['base'] = key; rep['notes'] += pl['notes'] + brep.get('notes', [])
    height = R[key]['rig']['height']
    for an, spec in (recipe.get('convert') or {}).items():
        import retarget
        data, note, hr = retarget.by_survey(data, rigs.model_of(disc, t, R[spec['from']]), anim_id(an),
                                            head=spec.get('head'), gear=spec.get('gear', ()),
                                            attach={int(k): v for k, v in (spec.get('attach') or {}).items()})
        height = hr['height']; rep['notes'].append(f'{an} from {spec["from"]}: {note}')
    if recipe.get('weapon_from'):
        cands = recipe['weapon_from'] if isinstance(recipe['weapon_from'], list) else [recipe['weapon_from']]
        passed = []
        for pat in cands:
            wk = nearest(R, pat, tier)
            try:
                out, note = swap_weapon(data, rigs.model_of(disc, t, R[wk]), recipe.get('weapon_align', 'mount'))
                if len(cands) > 1 and x8view.Model(out).polygons > POLYS_552:
                    raise ValueError(f'{x8view.Model(out).polygons} polygons, over {POLYS_552}')
            except ValueError as e:
                if len(cands) == 1: raise
                passed.append(f'{wk} ({e})'); continue
            break
        else:
            raise ValueError(f'no {recipe["weapon"]} fits: ' + '; '.join(passed))
        if recipe.get('weapon_scale') == 'height':
            k = height / R[wk]['rig']['height']
            out = scale_weapon(out, k); note += f', scaled x{k:.2f} (the height {height:.1f} over {wk}\'s)'
        data = out
        rep['weapon_from'] = wk; rep['notes'].append(note)
        if passed: rep['notes'].append(f'passed over (do not fit): {", ".join(p.split(" (")[0] for p in passed)}')
    for name, spec in (recipe.get('new_anims') or {}).items():
        data, note = add_motion(data, anim_id(name), spec)
        rep['notes'].append(note)
    data, notes = remap(data, recipe.get('anims'), recipe.get('distance'))
    rep['notes'] += notes
    M = x8view.Model(data)
    rep.update(polygons=M.polygons, mesh=M.mesh_bytes, textures=M.tex_bytes, problems=list(M.problems()),
               animations=[x8model.ANIM_NAMES.get(a['code'], hex(a['code'])) for a in M.anims])
    if M.polygons > weaponmodel.LIMITS['polygons']:
        rep['problems'].append(f'{M.polygons} polygons: over the defender limit 512 (crashes when attacked)')
    if M.tex_bytes > weaponmodel.LIMITS['textures']:
        rep['problems'].append(f'textures {M.tex_bytes:#x}: over {weaponmodel.LIMITS["textures"]:#x}')
    return data, rep


def write_pack(disc, t, game, R, recipe, tier, data, out_dir):
    """a pack of the character at that stage with the new model as its weapon slot 1 -> the pack's folder"""
    name = recipe['name']; me = R[f'{name}:{tier}:1']; st = STAGE[tier]
    pack = os.path.join(out_dir, f'{name}_{st}', name)
    p = os.path.join(pack, st, 'model1'); os.makedirs(p, exist_ok=True)
    open(os.path.join(p, 'model.x8'), 'wb').write(data)
    for kind in ('battle', 'field'):
        makepack.write_set(disc, t, me['character'], tier, kind, os.path.join(pack, st, 'sprites', kind), [])
    codes = {a['code'] for a in x8view.Model(data).anims}
    meta = dict(name=name, pool='Shining Force III', csv_key=name, stages=[st], weapons=[recipe['weapon']],
                options=dict(leader=False, flies=False, melee=0x30 in codes, ranged=0x60 in codes, magic=0x40 in codes,
                             counter=True, weapon_special=0xF0 in codes),
                notes=f'Weapon animation recipe (weaponanim.py): {recipe["weapon"]}, {recipe.get("status", "draft")}')
    json.dump({'format': 'sf3-randomizer-character/2', 'meta': meta, 'files': {}},
              open(os.path.join(pack, 'character.json'), 'w', encoding='utf-8'), indent=2)
    return pack


def main():
    import randomize, cast, scenario
    from s3_swap import Disc
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('out'); ap.add_argument('--names'); ap.add_argument('--tiers'); ap.add_argument('--recipes', default=RECIPES)
    ap.add_argument('--no-packs', action='store_true', help='build and check only (the report), no pack written')
    a = ap.parse_args()
    d = Disc(randomize.track1(CUE)); t = cast.Tables(d); game = scenario.Game(d)
    R = json.load(open(os.path.join(WORK, 'rigs', 'rigs.json'), encoding='utf-8'))
    recipes = json.load(open(a.recipes, encoding='utf-8'))['recipes']
    names = set(a.names.split(',')) if a.names else None
    tiers = {int(x) for x in a.tiers.split(',')} if a.tiers else None
    os.makedirs(a.out, exist_ok=True)
    reports = []
    for rc in recipes:
        if names and rc['name'] not in names: continue
        if rc.get('status') == 'pending': continue          # waits for a converter (a monster source)
        for tier in tiers_of(R, rc):
            if tiers and tier not in tiers: continue
            try:
                data, rep = build(d, t, R, rc, tier)
                if not a.no_packs:          # a generated recipe's pack under its weapon (several per character)
                    rep['pack'] = write_pack(d, t, game, R, rc, tier, data,
                                             os.path.join(a.out, rc['weapon']) if rc.get('batch') else a.out)
            except Exception as e:
                rep = dict(name=rc['name'], tier=tier, weapon=rc['weapon'], error=f'{type(e).__name__}: {e}')
            rep['status'] = rc.get('status', 'draft')
            reports.append(rep)
            print(json.dumps({k: rep.get(k) for k in ('name', 'weapon', 'tier', 'polygons', 'problems', 'error', 'notes')}))
    path = os.path.join(a.out, 'report.json')
    if names or tiers:                     # a partial run keeps the other entries of an earlier one
        key = lambda r: (r['name'], r.get('weapon'), r['tier'])
        done = {key(r) for r in reports}
        try: reports = [r for r in json.load(open(path, encoding='utf-8')) if key(r) not in done] + reports
        except (OSError, ValueError): pass
    json.dump(reports, open(path, 'w', encoding='utf-8'), indent=1)


if __name__ == '__main__':
    main()
