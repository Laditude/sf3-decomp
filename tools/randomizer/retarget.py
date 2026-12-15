"""An animation of one skeleton converted onto another (15 Dec 2026, the owner's A for Turk: the Minotaur's swing on
his skeleton, his own model, rider and other animations kept; docs/WEAPON_MODELS.md "Converted animations").

Points are stored in model space at rest; a bone is drawn at o + M p (jointfit.Keys.world). For each host bone paired
with a source bone (by survey role and side), the source bone's turn away from its rest (its Idle, first frame) is
put on the host bone in model space:
  D(f) = R_s(f) R_s0^-1,   M_h(f) = D(f) M_h0
and the host bone turns about its own joint (the point its keys turn it about, jointfit.solve), kept where its parent
holds it. The body's root moves by the source root's travel, scaled (the host's height over the source's). Bones not
paired keep their rest keys and follow their parents; a root riding on another bone (Turk's rider on his head, his
spare claw in his hand) is carried with it. The commands (hits, dust) come from the source's definition; distance 0
lets X014 place the sides by the model's reach at the hit (x014_place, 0x060892C8)."""
import math, struct
import x8model, x8view, makepack, jointfit

# the survey roles paired between skeletons and the joint each turns about (its prior for jointfit.solve)
JOINT = {'pelvis': 'waist', 'chest': 'chest bottom', 'head': 'neck', 'thigh': 'hip', 'shin': 'knee', 'foot': 'ankle',
         'upper arm': 'shoulder', 'forearm': 'elbow', 'hand': 'wrist'}


def timeline(K, aid):
    """(bones' keys, start frame, frames, definition index, chunk index or None) of animation aid"""
    defs = K.A['defs']
    i = next((k for k, d in enumerate(defs) if d[2] == aid), None)
    if i is None: raise ValueError(f'no animation {aid:#x}')
    s, n = defs[i][0], defs[i][1]
    if not s & 0x1000: return K.A['bones'], s, n, i, None
    fl = [k for k, d in enumerate(defs) if d[0] & 0x1000]; j = fl.index(i)
    pick = x8view.loadable_pick(x8view.Model(K.b)) or list(range(4, 4 + len(fl)))
    ci = pick[j] if pick[j] is not None else 4 + j
    return K.loads[ci]['bones'], s & 0xFFF, n, i, ci


def pairs_by_role(hrig, srig):
    """{host bone: source bone} for the roles in JOINT, each (role, side) taken once (its first part) -> (pairs,
    {host bone: (role, side)}); by_survey pairs the two bodies' roots as well"""
    def first(rig):
        out = {}
        for p in rig['parts']:
            k = (p['role'], p['side'])
            if p['role'] in JOINT and k not in out: out[k] = p['bone']
        return out
    h, s = first(hrig), first(srig)
    pairs = {h[k]: s[k] for k in h if k in s}
    return pairs, {h[k]: k for k in h if k in s}


def by_survey(host, src, aid, head=None, gear=(), attach=None):
    """convert() with the bones paired by survey role (rigs.survey; head and gear as there: the host's head part and the
    parts its body survey leaves out, Turk's rider and spare claw), the two bodies' roots paired, each joint's prior
    the survey's point for it, the root's travel scaled by the heights -> (bytes, note, the host's survey)"""
    import rigs
    hr, sr = rigs.survey(host, head=head, gear=set(gear)), rigs.survey(src)
    pairs, roles = pairs_by_role(hr, sr)
    pel = next((b for b, (r, _) in roles.items() if r == 'pelvis'), None)
    if pel is None: raise ValueError('no pelvis paired between the skeletons')
    pairs[_root(jointfit.Keys(host).parent, pel)] = _root(jointfit.Keys(src).parent, pairs[pel])
    pv = {b: hr['points'].get(f'{JOINT[r]} {sd}' if sd else JOINT[r]) or hr['points'].get(JOINT[r])
          for b, (r, sd) in roles.items()}
    out, note = convert(host, src, aid, pairs, pv, attach=attach, scale=hr['height'] / sr['height'])
    return out, note, hr


def _root(parent, b):
    while parent[b] >= 0: b = parent[b]
    return b


def _ortho(M):
    """M's columns made unit length and square to each other (Gram-Schmidt) -> (rotation, column lengths)"""
    c = [[M[i][j] for i in range(3)] for j in range(3)]
    n = [math.sqrt(sum(v * v for v in col)) or 1.0 for col in c]
    u0 = [v / n[0] for v in c[0]]
    d = sum(a * b for a, b in zip(c[1], u0)); u1 = [a - d * b for a, b in zip(c[1], u0)]
    l1 = math.sqrt(sum(v * v for v in u1)) or 1.0; u1 = [v / l1 for v in u1]
    u2 = [u0[1] * u1[2] - u0[2] * u1[1], u0[2] * u1[0] - u0[0] * u1[2], u0[0] * u1[1] - u0[1] * u1[0]]
    if sum(a * b for a, b in zip(u2, c[2])) < 0: u2 = [-v for v in u2]; n[2] = -n[2]
    return [[u0[i], u1[i], u2[i]] for i in range(3)], n


def _quat(R):
    """a rotation (rows) -> quaternion (x, y, z, w)"""
    t = R[0][0] + R[1][1] + R[2][2]
    if t > 0:
        s = math.sqrt(t + 1.0) * 2
        q = ((R[2][1] - R[1][2]) / s, (R[0][2] - R[2][0]) / s, (R[1][0] - R[0][1]) / s, 0.25 * s)
    elif R[0][0] > R[1][1] and R[0][0] > R[2][2]:
        s = math.sqrt(1.0 + R[0][0] - R[1][1] - R[2][2]) * 2
        q = (0.25 * s, (R[0][1] + R[1][0]) / s, (R[0][2] + R[2][0]) / s, (R[2][1] - R[1][2]) / s)
    elif R[1][1] > R[2][2]:
        s = math.sqrt(1.0 + R[1][1] - R[0][0] - R[2][2]) * 2
        q = ((R[0][1] + R[1][0]) / s, 0.25 * s, (R[1][2] + R[2][1]) / s, (R[0][2] - R[2][0]) / s)
    else:
        s = math.sqrt(1.0 + R[2][2] - R[0][0] - R[1][1]) * 2
        q = ((R[0][2] + R[2][0]) / s, (R[1][2] + R[2][1]) / s, 0.25 * s, (R[1][0] - R[0][1]) / s)
    return jointfit.qnorm(q)


def _t(M): return [[M[j][i] for j in range(3)] for i in range(3)]


def convert(host, src, aid, pairs, pivots, attach=None, scale=1.0, distance=0, floor=True):
    """host's animation aid replaced by src's aid converted onto host's skeleton.
    pairs {host bone: source bone}; pivots {host bone: model-space point near its joint (the solve's prior)};
    attach {host root bone: host bone it rides on}; scale: the root's travel factor; floor: the body lifted on the
    frames where a piece would go lower than the lowest at rest (the Minotaur's legs bend backwards: Turk's went
    5.9 under the floor at the strike) -> (bytes, note)"""
    Kh, Ks = jointfit.Keys(host), jointfit.Keys(src)
    hp, sp = Kh.parent, Ks.parent
    nb = len(hp)
    hidle, hs, _, _, _ = timeline(Kh, 0x00)
    sidle, ss, _, _, _ = timeline(Ks, 0x00)
    skeys, s0, N, _, _ = timeline(Ks, aid)
    _, h0, _, di, ci = timeline(Kh, aid)
    sdef = Ks.A['defs'][next(k for k, d in enumerate(Ks.A['defs']) if d[2] == aid)]
    attach = attach or {}
    # parents first; a riding root's bones after the rest (it follows a bone of the other chains)
    order = sorted(range(nb), key=lambda b: (_root(hp, b) in attach, len(Kh.chain(b))))
    W0 = Kh.world(hidle, hs, range(nb))
    L0 = {b: jointfit.key_at(hidle[b], hs, Kh.rs) for b in range(nb)}
    Lm0 = {b: (L0[b][0], jointfit._rs_matrix(L0[b][1], L0[b][2])) for b in range(nb)}
    J = {b: jointfit.solve(Kh, b, pivots[b])[0] for b in pairs if hp[b] >= 0}
    Q = {b: jointfit.apply(Lm0[b], J[b]) for b in J}          # the joint in its parent's frame, at rest
    S0 = Ks.world(sidle, ss, set(pairs.values()))
    R0 = {s: _ortho(S0[s][1])[0] for s in S0}
    keys = {b: dict(pos=[], rot=[], scale=[]) for b in range(nb)}
    moving = set(pairs) | set(attach)          # the bones whose own keys change; the others keep their rest keys
    prevq = {}
    root = next(b for b in pairs if hp[b] < 0)
    pts = x8view.Model(host).parts
    body = [(pi, Kh.owner[pi]) for pi in range(len(pts)) if Kh.owner[pi] is not None and _root(hp, Kh.owner[pi]) == root]
    low = lambda W: max(jointfit.apply(W[bo], p)[1] for pi, bo in body for p in pts[pi][0])
    floor_y = low(W0) if floor else None
    lifted = 0.0
    for f in range(N):
        Sf = Ks.world(skeys, s0 + f, set(pairs.values()))
        W = {}
        for b in order:
            par = hp[b]
            if b in pairs:
                s = pairs[b]
                D = jointfit._mm(_ortho(Sf[s][1])[0], _t(R0[s]))
                M = jointfit._mm(D, W0[b][1])
                if par < 0:
                    o = tuple(W0[b][0][i] + scale * (Sf[s][0][i] - S0[s][0][i]) for i in range(3))
                else:
                    pv = jointfit.apply(W[par], Q[b])
                    o = tuple(pv[i] - jointfit._mv(M, J[b])[i] for i in range(3))
                W[b] = (o, M)
            elif b in attach:
                a = attach[b]
                Ra = jointfit._mm(W[a][1], jointfit._inv3(W0[a][1]))
                W[b] = (tuple(W[a][0][i] + jointfit._mv(Ra, tuple(W0[b][0][k] - W0[a][0][k] for k in range(3)))[i] for i in range(3)),
                        jointfit._mm(Ra, W0[b][1]))
            elif par < 0:
                W[b] = Lm0[b]
            else:
                W[b] = (jointfit.apply(W[par], Lm0[b][0]), jointfit._mm(W[par][1], Lm0[b][1]))
        if floor:
            dy = low(W) - floor_y
            if dy > 0:
                lifted = max(lifted, dy)
                for b in W:
                    if _root(hp, b) == root or _root(hp, b) in attach: W[b] = ((W[b][0][0], W[b][0][1] - dy, W[b][0][2]), W[b][1])
        for b in range(nb):
            fr = h0 + f
            if b not in moving:
                if f in (0, N - 1):
                    T, q, S = L0[b]
                    keys[b]['pos'].append((fr, tuple(round(v * 65536) for v in T)))
                    keys[b]['rot'].append((fr, tuple(round(v * Kh.rs) for v in q)))
                    keys[b]['scale'].append((fr, tuple(round(v * 65536) for v in S)))
                continue
            par = hp[b]
            if par < 0: T, Ml = W[b]
            else:
                Pi = jointfit._inv3(W[par][1])
                Ml = jointfit._mm(Pi, W[b][1])
                T = jointfit._mv(Pi, tuple(W[b][0][i] - W[par][0][i] for i in range(3)))
            R, n = _ortho(Ml)
            q = _quat(R)
            if b in prevq and sum(x * y for x, y in zip(q, prevq[b])) < 0: q = tuple(-v for v in q)
            prevq[b] = q
            keys[b]['pos'].append((fr, tuple(round(v * 65536) for v in T)))
            keys[b]['rot'].append((fr, tuple(round(v * Kh.rs) for v in q)))
            keys[b]['scale'].append((fr, tuple(round(v * 65536) for v in n)))
    bones = [keys[b] for b in range(nb)]
    u = x8model.loadable_write(dict(bones=bones, rot_bytes=Kh.A['rot_bytes'], gaps={}, tail=None))
    packed = x8model.pack(list(struct.unpack(f'>{len(u) // 2}H', u)))
    if ci is None: raise ValueError('the host animation is resident; only on-demand ones are replaced')
    out = makepack.replace_chunk(host, ci, packed)
    A = x8model.anim_read(_chunk(out, 3))
    defs = [list(d) for d in A['defs']]
    cmds = sorted((h0 + (fr - s0), c) for fr, c in sdef[4])
    defs[di] = [h0 | 0x1000, N, aid, distance, cmds]
    out = makepack.replace_chunk(out, 3, x8model.anim_write(dict(A, defs=[tuple(d) for d in defs], gaps={}, tail=None)))
    out, note = x8view.fix_loadable(out)
    import weaponanim
    return weaponanim.in_order(out), (f'{x8model.ANIM_NAMES.get(aid, hex(aid))} converted: {len(pairs)} bones paired, '
                                      f'{N} frames, hits {[fr for fr, c in cmds if c == 6]}'
                                      + (f', lifted up to {lifted:.1f} to the floor' if lifted else '') + (f'; {note}' if note else ''))


def _chunk(b, i):
    c = x8view.chunks(b)[i]
    return b[c['off']:c['off'] + c['size']]
