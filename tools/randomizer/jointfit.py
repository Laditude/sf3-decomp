"""Joints for weaponmodel's fitting: a character's limbs kept on its body through the rig's animations.

The owner, 14 Dec 2026, on Synbios fitted to the archer and Cestus rigs: "Synbios's limbs are somewhat disjointed from
his body in the archery poses, and in the claw poses they're very detatched", then "I can still see some empty space
between Synbios shoulders and arms". Measured, three causes:
  - the rig survey's joint points are not where the rig's keys turn its bones: every key of a bone is a turn about
    one point j (T = j - R S j, the bone's parts lying in the bind's model space), and the survey's points sat
    0.3-1.7 from it (Hera's hips 1.72, Garosh's shoulders 0.6-1.3). A piece placed with its top on the survey's
    point turns about a point beside it and swings away from the piece above (1-2.5 at his joints over an attack);
  - the character's own survey points are off the same way: Synbios's shoulders sit at the top of his pauldrons
    (y -20.8) where his own keys turn his arms 0.9-1.85 lower and further in, so his arms hung from the pauldrons'
    tops and swung out from his chest like a door on a top hinge;
  - the fitting moves his limbs across to his own chest's width (dx) and his pelvis and legs front to back under it
    (dz), off the rig's joints, so the rig's turns there pulled them away too.
The fix, in the fitting (weaponmodel.build) for humanoids:
  joints()     both rigs' joint points (shoulder, elbow, wrist, hip, knee; not the ankles: a foot's keys carry its own
               moves, the feet stay flat by the survey) taken from the bones' keys: the point every key turns the bone
               about (least squares over every timeline). Along a direction no key turns about, the keys can't place
               it: the character's point there comes from its other side mirrored when its left and right pieces
               mirror each other (Synbios's sword arm swings only about x; his survey's left wrist lay down at his
               shield, y -7.48), else from the survey's point. A solve outside its piece's box (by 1.5) is
               distrusted (a bone that slides) and the survey's point kept.
  conjugate()  the keys of every bone of a moved limb (and the pelvis) turned about the joint moved by the same
               offset D its pieces were: T' = T + (I - R S) D; the rig's motion, about his shoulder or hip.
  pin()        his waist (chest piece on the pelvis piece), neck (head on chest) and shoulders (upper arm on chest:
               a rig's own shoulder bone, Garosh's pauldrons, slid his upper arms off his chest) meeting at every key
               frame: the bone keeps its turn, its position follows the piece it hangs from. Closing his waist
               lowers his upper body where the fitting stood it above his pelvis (up to 1.8 on Hera's rig).
Measured after over every key frame (Synbios on Garosh, Kate, Hera, Frank): shoulders 0.00-0.06, elbows, hips and
knees 0.06-0.58 (were 0.4-3.4). Plain Python (the builder has no numpy). docs/WEAPON_MODELS.md "Joints";
test_jointfit.py."""
import math, struct
import x8view, makepack, rigs, x8model                # rigs puts tools/data (x8model) on the path

SOLVED = {'shoulder': 'upper arm', 'elbow': 'forearm', 'elbow 2': 'forearm 2', 'wrist': 'hand', 'hip': 'thigh',
          'knee': 'shin', 'knee 2': 'shin 2'}       # each joint: the piece that turns about it at its top
# the holds per key, against a key's own weight (2 sin(turn / 2))^2: 0.1-0.5 for 20-40 degree turns. 0.3 at first
# pulled every solve 20-40% back to the survey's point (the test's (2.5, -19.2) came out (2.84, -19.66)); these
# decide only the directions the keys hardly place, the mirror before the survey
HOLD, MIRROR = 0.05, 0.1                  # the survey point's hold, the other side's mirrored (the character's)
MIRRORED = 0.5                            # a left and right piece whose boxes mirror this closely: a body built alike
MARGIN = 1.5                              # a solved joint further outside its piece's box: a bone that slides, distrusted


# ---- quaternions and keys ------------------------------------------------------------------------------------------
def qmul(a, b):
    ax, ay, az, aw = a; bx, by, bz, bw = b
    return (aw * bx + ax * bw + ay * bz - az * by, aw * by - ax * bz + ay * bw + az * bx,
            aw * bz + ax * by - ay * bx + az * bw, aw * bw - ax * bx - ay * by - az * bz)


def qrot(q, v):
    x, y, z, w = q; vx, vy, vz = v
    cx, cy, cz = y * vz - z * vy, z * vx - x * vz, x * vy - y * vx
    cx2, cy2, cz2 = y * cz - z * cy, z * cx - x * cz, x * cy - y * cx
    return (vx + 2 * (w * cx + cx2), vy + 2 * (w * cy + cy2), vz + 2 * (w * cz + cz2))


def qnorm(q):
    n = math.sqrt(sum(c * c for c in q)) or 1.0
    return tuple(c / n for c in q)


def sample(keys, f, default):
    """a channel's value at frame f: straight between keys, held past the ends (as X014 plays them)"""
    if not keys: return default
    if f <= keys[0][0]: return keys[0][1]
    for (f0, v0), (f1, v1) in zip(keys, keys[1:]):
        if f0 <= f <= f1:
            t = (f - f0) / max(1, f1 - f0)
            return tuple(a + (b - a) * t for a, b in zip(v0, v1))
    return keys[-1][1]


def key_at(bn, f, rs):
    """(T, q, S) of a bone's keys at frame f, in units"""
    T = tuple(v / 65536 for v in sample(bn['pos'], f, (0, 0, 0)))
    q = qnorm(tuple(v / rs for v in sample(bn['rot'], f, (0, 0, 0, rs))))
    S = tuple(v / 65536 for v in sample(bn['scale'], f, (65536,) * 3))
    return T, q, S


def frames_of(*bones):
    return sorted({f for bn in bones for c in x8model.CH for f, _ in bn[c]})


def _rs_matrix(q, S):
    """R S as rows"""
    cols = [qrot(q, tuple(S[k] if i == k else 0.0 for i in range(3))) for k in range(3)]
    return [[cols[k][i] for k in range(3)] for i in range(3)]


class Keys:
    """a sub-model's skeleton and key timelines: the resident keys (chunk 3) and each on-demand chunk's"""
    def __init__(self, b):
        self.b = b
        _, parent, self.owner, self.mount = rigs.skeleton(b)
        self.parent = [parent[k] if parent[k] is not None else -1 for k in range(len(parent))]
        self.A = x8model.anim_read(_chunk(b, 3))
        self.rs = 16384.0 if self.A['rot_bytes'] == 2 else 65536.0
        M = x8view.Model(b)
        fl = [i for i, d in enumerate(self.A['defs']) if d[0] & 0x1000]
        pick = x8view.loadable_pick(M) or list(range(4, 4 + len(fl)))
        cs = x8view.chunks(b)
        self.loads = {}                       # chunk index -> its loadable keys
        for ci in sorted({c for c in pick if c is not None}):
            s = x8view.unpack_anim(b[cs[ci]['off']:cs[ci]['off'] + cs[ci]['size']])
            self.loads[ci] = x8model.loadable_read(struct.pack(f'>{len(s)}H', *s), self.A['rot_bytes'])

    def timelines(self):
        return [self.A['bones']] + [L['bones'] for L in self.loads.values()]

    def write(self):
        """the sub-model with every timeline written back -> bytes"""
        import weaponanim
        out = makepack.replace_chunk(self.b, 3, x8model.anim_write(dict(self.A, gaps={}, tail=None)))
        for ci, L in self.loads.items():
            u = x8model.loadable_write(dict(L, gaps={}, tail=None))
            out = makepack.replace_chunk(out, ci, x8model.pack(list(struct.unpack(f'>{len(u) // 2}H', u))))
        out, _ = x8view.fix_loadable(out)
        return weaponanim.in_order(out)

    def chain(self, bone):
        out = []
        while bone >= 0: out.append(bone); bone = self.parent[bone]
        return out

    def world(self, bones, f, need):
        """{bone: (origin, 3x3 matrix)} in model space for the bones in need and their ancestors: full matrices, as the
        engine's stack composes them (a stretched parent, Kahn's root at (1, 1.25, 1.4) in a squash, shears a turned
        child: a (position, quaternion, scale) triple per bone went wrong there by 2-4.5)"""
        out = {}
        def w(k):
            if k in out: return out[k]
            T, q, S = key_at(bones[k], f, self.rs)
            L = _rs_matrix(q, S)
            par = self.parent[k]
            if par < 0: out[k] = (T, L); return out[k]
            o, M = w(par)
            out[k] = (tuple(o[i] + sum(M[i][j] * T[j] for j in range(3)) for i in range(3)), _mm(M, L))
            return out[k]
        for k in need: w(k)
        return out


def _mm(A, B):
    return [[sum(A[i][k] * B[k][j] for k in range(3)) for j in range(3)] for i in range(3)]


def _mv(A, v):
    return tuple(sum(A[i][j] * v[j] for j in range(3)) for i in range(3))


def _inv3(A):
    a, b, c = A[0]; d, e, f = A[1]; g, h, i = A[2]
    det = a * (e * i - f * h) - b * (d * i - f * g) + c * (d * h - e * g)
    if abs(det) < 1e-12: return None
    return [[(e * i - f * h) / det, (c * h - b * i) / det, (b * f - c * e) / det],
            [(f * g - d * i) / det, (a * i - c * g) / det, (c * d - a * f) / det],
            [(d * h - e * g) / det, (b * g - a * h) / det, (a * e - b * d) / det]]


def _chunk(b, i):
    c = x8view.chunks(b)[i]
    return b[c['off']:c['off'] + c['size']]


def apply(W, v):
    """a bind-space point carried by a bone's world (origin, matrix)"""
    o, M = W
    return tuple(a + b for a, b in zip(o, _mv(M, v)))


# ---- solving a joint ------------------------------------------------------------------------------------------------
def _solve(N, r):
    """N x = r by elimination (N symmetric, positive with the holds)"""
    n = len(r)
    M = [list(N[i]) + [r[i]] for i in range(n)]
    for c in range(n):
        p = max(range(c, n), key=lambda i: abs(M[i][c]))
        M[c], M[p] = M[p], M[c]
        if abs(M[c][c]) < 1e-12: continue
        for i in range(n):
            if i != c and M[i][c]:
                k = M[i][c] / M[c][c]
                M[i] = [a - k * b for a, b in zip(M[i], M[c])]
    return [M[i][n] / M[i][i] if abs(M[i][i]) > 1e-12 else 0.0 for i in range(n)]


def _normal(K, bone):
    """(sum A'A, sum A't, key count) of a bone's keys over every timeline, A = I - R S, t = T"""
    N = [[0.0] * 3 for _ in range(3)]; r = [0.0] * 3; n = 0
    for bones in K.timelines():
        bn = bones[bone]
        for f in frames_of(bn):
            T, q, S = key_at(bn, f, K.rs)
            RS = _rs_matrix(q, S)
            A = [[(1.0 if i == j else 0.0) - RS[i][j] for j in range(3)] for i in range(3)]
            for i in range(3):
                for j in range(3):
                    N[i][j] += sum(A[k][i] * A[k][j] for k in range(3))
                r[i] += sum(A[k][i] * T[k] for k in range(3))
            n += 1
    return N, r, n


def solve(K, bone, prior, hold=HOLD):
    """the point the bone's keys turn it about, held toward prior (a weak hold where the keys turn it well; where
    they hardly turn it, the prior stays) -> (point, key count)"""
    N, r, n = _normal(K, bone)
    w = hold * hold * max(n, 1)
    N = [[N[i][j] + (w if i == j else 0.0) for j in range(3)] for i in range(3)]
    return _solve(N, [r[i] + w * prior[i] for i in range(3)]), n


def solve_pair(K, bl, br, Sl, Sr, hold=HOLD, mirror=MIRROR):
    """a left and right joint together, each held toward its survey point and both toward each other mirrored in x
    (more strongly): a direction one side's keys can't place takes the other side's -> (left, right)"""
    Nl, rl, nl = _normal(K, bl); Nr, rr, nr = _normal(K, br)
    wl, wr, wm = hold * hold * max(nl, 1), hold * hold * max(nr, 1), mirror * mirror * max(nl + nr, 1)
    Mx = (-1.0, 1.0, 1.0)
    N = [[0.0] * 6 for _ in range(6)]
    for i in range(3):
        for j in range(3):
            N[i][j] = Nl[i][j]; N[3 + i][3 + j] = Nr[i][j]
        N[i][i] += wl + wm; N[3 + i][3 + i] += wr + wm
        N[i][3 + i] -= wm * Mx[i]; N[3 + i][i] -= wm * Mx[i]
    r = [rl[i] + wl * Sl[i] for i in range(3)] + [rr[i] + wr * Sr[i] for i in range(3)]
    x = _solve(N, r)
    return x[:3], x[3:]


def humanoid(rig): return rig.get('family') == 'humanoid'


def joints(b, rig, mirror=False):
    """-> (a copy of the rig survey with its joint points on its bones' turning points, {joint: (survey, solved)})"""
    import copy
    K = Keys(b)
    out = copy.deepcopy(rig); P = rig['points']; moved = {}
    out.setdefault('survey_points', copy.deepcopy(P))     # the body's middle across comes from these (_transform)
    piece = {}
    for p in rig['parts']:                     # the first piece of each role and side (a hand's second piece hangs on it)
        if p['role'] in SOLVED.values() and p.get('side') in ('left', 'right'):
            piece.setdefault((p['role'], p['side']), p)
    for joint, role in SOLVED.items():
        names = {sd: f'{joint} {sd}' for sd in ('left', 'right')}
        have = {sd: piece[(role, sd)] for sd, nm in names.items() if (role, sd) in piece and nm in P}
        if not have: continue
        if mirror and len(have) == 2 and mirrored(have['left']['box'], have['right']['box']):
            Jl, Jr = solve_pair(K, have['left']['bone'], have['right']['bone'], P[names['left']], P[names['right']])
            sol = {'left': Jl, 'right': Jr}
        else:
            sol = {sd: solve(K, p['bone'], P[names[sd]])[0] for sd, p in have.items()}
        for sd, J in sol.items():
            (x0, y0, z0), (x1, y1, z1) = have[sd]['box']
            if not all(lo - MARGIN <= v <= hi + MARGIN for v, lo, hi in zip(J, (x0, y0, z0), (x1, y1, z1))):
                continue                                         # a bone that slides more than it turns
            S = P[names[sd]]
            out['points'][names[sd]] = [float(x) for x in J]
            moved[names[sd]] = ([round(x, 2) for x in S], [round(x, 2) for x in J])
    # a rig whose forearm and fist on one side are its weapon has no forearm piece there: the elbow is the mount
    # bone's turning point. The survey's elbow is the mount, at the elbow on Hera's and Kahn's (0.12, 0.25 off) but
    # 3.84 down Frank's forearm (his glove reaches up past it to the elbow): fitted there, a character's upper arm
    # ran to the mount and the weapon swung 1.6-1.8 clear of it (15 Dec 2026)
    wf = (rig.get('weapon_forearm') or {}).get('side')
    ua = piece.get(('upper arm', wf))
    if wf and ua and f'elbow {wf}' in P and K.mount is not None:
        S = P[f'elbow {wf}']
        J, _ = solve(K, K.mount, S)
        (x0, y0, z0), (x1, y1, z1) = ua['box']
        if all(lo - MARGIN <= v <= hi + MARGIN for v, lo, hi in zip(J, (x0, y0, z0), (x1, y1, z1))):
            out['points'][f'elbow {wf}'] = [float(x) for x in J]
            moved[f'elbow {wf}'] = ([round(x, 2) for x in S], [round(x, 2) for x in J])
    return out, moved


def mirrored(bl, br):
    """a left and a right piece's boxes ((min), (max)) mirror each other in x within MIRRORED"""
    (lx0, ly0, lz0), (lx1, ly1, lz1) = bl
    (rx0, ry0, rz0), (rx1, ry1, rz1) = br
    return all(abs(v) < MIRRORED for v in (lx0 + rx1, lx1 + rx0, ly0 - ry0, ly1 - ry1, lz0 - rz0, lz1 - rz1))


# ---- the fitting's offsets, turned about ----------------------------------------------------------------------------
def offsets(K, hrig, xf_of):
    """{bone: D}: the offset the fitting gave the pieces on each bone: an arm's bones across (dx), a leg's across and
    front to back (dx, dz), the pelvis front to back (dz)"""
    from weaponmodel import ARM
    kids = {}
    for b, par in enumerate(K.parent): kids.setdefault(par, []).append(b)
    sub = lambda b: [b] + [x for k in kids.get(b, []) for x in sub(k)]
    dz = getattr(xf_of, 'dz', 0.0)
    D = {}
    for side in ('left', 'right'):
        arm = [p['bone'] for p in hrig['parts'] if p['role'] in ARM and p.get('side') == side]
        top = min(arm, key=lambda b: len(K.chain(b)), default=None)    # the arm's highest bone (a shoulder cap's)
        if top is not None:
            for b in sub(top): D[b] = (xf_of.dx('arm', side), 0.0, 0.0)
        leg = [p['bone'] for p in hrig['parts'] if p['role'] == 'thigh' and p.get('side') == side]
        if leg:
            for b in sub(leg[0]): D[b] = (xf_of.dx('leg', side), 0.0, dz)
    for p in hrig['parts']:
        if p['role'] in ('pelvis', 'hips') and p['bone'] not in D: D[p['bone']] = (0.0, 0.0, dz)
    return {b: d for b, d in D.items() if math.hypot(*d) > 0.01}


def conjugate(K, D):
    """every timeline's keys of each bone in D turned about its joint moved by D[bone]: T' = T + (I - R S) D"""
    for bones in K.timelines():
        for bone, d in D.items():
            bn = bones[bone]
            new = []
            for f in frames_of(bn):
                T, q, S = key_at(bn, f, K.rs)
                RS = _rs_matrix(q, S)
                new.append((f, tuple(int(round((T[i] + d[i] - sum(RS[i][j] * d[j] for j in range(3))) * 65536))
                                     for i in range(3))))
            if new: bn['pos'][:] = new


# ---- the trunk's joints held ----------------------------------------------------------------------------------------
def trunk_pins(pl, drig, hrig, xf_of, D):
    """[(name, bone, anchor bone, point on the bone's piece, point on the anchor's piece)]: his waist, neck and
    shoulders, from the plan's placing (host part <- his parts)"""
    bone_of_host = {p['part']: p['bone'] for p in hrig['parts']}
    on = {}
    for h, ds in pl['assign'].items():
        for x in ds: on[x] = bone_of_host.get(h)
    part = {}
    for p in drig['parts']: part.setdefault((p['role'], p.get('side') or ''), p['part'])
    box = {p['part']: p['box'] for p in drig['parts']}
    ctr = lambda bx: [(u + v) / 2 for u, v in zip(*bx)]
    ch, pv, hd = part.get(('chest', '')), part.get(('pelvis', '')), part.get(('head', ''))
    pins = []
    if ch is not None and pv is not None and on.get(ch) is not None and on.get(pv) is not None and on[ch] != on[pv]:
        w = ctr(box[ch]); w[1] = (box[ch][1][1] + box[pv][0][1]) / 2         # chest's bottom and pelvis's top
        pins.append(('waist', on[ch], on[pv], xf_of(ch)[0](w), xf_of(pv)[0](w)))
    if hd is not None and ch is not None and on.get(hd) is not None and on.get(ch) is not None and on[hd] != on[ch]:
        n = ctr(box[hd]); n[1] = box[hd][1][1]
        pins.append(('neck', on[hd], on[ch], xf_of(hd)[0](n), xf_of(ch)[0](n)))
    for side in ('right', 'left'):
        ua = part.get(('upper arm', side))
        if ua is None or on.get(ua) is None or ch is None or on.get(ch) is None: continue
        if f'shoulder {side}' not in hrig['points']: continue
        d = D.get(on[ua], (0.0, 0.0, 0.0))
        P = tuple(a + b for a, b in zip(hrig['points'][f'shoulder {side}'], d))
        pins.append((f'shoulder {side}', on[ua], on[ch], P, P))
    return pins


def pin(K, pins):
    """pins in order, each bone's keys rewritten in every timeline so its point p meets the anchor's point q at every
    key frame of the bones involved: the bone keeps its turn, its position T' = M^-1 (anchor's q - o) - R S p, (o, M)
    the parent's world"""
    done = []
    for name, bone, anchor, p, q in pins:
        if bone in K.chain(anchor): continue            # the anchor hangs from the bone: nothing to pin to
        par = K.parent[bone]
        if par < 0: continue
        inv = set(K.chain(bone)) | set(K.chain(anchor))
        for bones in K.timelines():
            frames = frames_of(*(bones[x] for x in inv))
            new = []
            for f in frames:
                W = K.world(bones, f, [anchor, par])
                y = apply(W[anchor], q)
                o, M = W[par]
                Mi = _inv3(M)
                T0, qq, Sb = key_at(bones[bone], f, K.rs)
                if Mi is None:                                   # a parent scaled to nothing (a vanish): as it was
                    new.append((f, tuple(int(round(v * 65536)) for v in T0))); continue
                x = _mv(Mi, tuple(a - b for a, b in zip(y, o)))
                rp = _mv(_rs_matrix(qq, Sb), p)
                new.append((f, tuple(int(round((x[i] - rp[i]) * 65536)) for i in range(3))))
            if new: bones[bone]['pos'][:] = new
        done.append(name)
    return done


def fit(b, pl, drig, hrig, xf_of):
    """the fitted model's keys: moved limbs turned about their moved joints, trunk pinned -> (bytes, report)"""
    K = Keys(b)
    D = offsets(K, hrig, xf_of)
    conjugate(K, D)
    pins = trunk_pins(pl, drig, hrig, xf_of, D)
    done = pin(K, pins)
    return K.write(), dict(turned_about_moved_joints=len(D), pinned=done)


# ---- a check ---------------------------------------------------------------------------------------------------------
def gaps(b, pl, drig, hrig, xf_of, frames_per=None):
    """the largest distance over every timeline's key frames between each placed joint as the piece below carries it
    and as the piece above carries it -> {joint: gap} (a check for reviews; the fitting doesn't need it)"""
    from weaponmodel import LIMB_TOP, ARM
    K = Keys(b)
    bone_of_host = {p['part']: p['bone'] for p in hrig['parts']}
    on = {}
    for h, ds in pl['assign'].items():
        for x in ds: on[x] = bone_of_host.get(h)
    roles = {(p['role'], p.get('side') or ''): p['part'] for p in drig['parts']}
    above = {'upper arm': 'chest', 'forearm': 'upper arm', 'hand': 'forearm', 'thigh': 'pelvis', 'shin': 'thigh',
             'foot': 'shin'}
    dz = getattr(xf_of, 'dz', 0.0)
    pairs = []
    for (role, side), dp in roles.items():
        if role not in above or not side: continue
        up = roles.get((above[role], side if above[role] not in ('chest', 'pelvis') else ''))
        jn = f'{LIMB_TOP[role]} {side}'
        if up is None or on.get(dp) is None or on.get(up) is None or on[dp] == on[up] or jn not in hrig['points']: continue
        kind = 'arm' if role in ARM else 'leg'
        P = list(hrig['points'][jn]); P[0] += xf_of.dx(kind, side)
        if kind == 'leg': P[2] += dz
        pairs.append((jn, on[dp], on[up], tuple(P)))
    out = {}
    for bones in K.timelines():
        fr = frames_of(*bones)
        if frames_per: fr = fr[::max(1, len(fr) // frames_per)]
        for f in fr:
            W = K.world(bones, f, sorted({x for _, a, b_, _ in pairs for x in (a, b_)}))
            for jn, a, b_, P in pairs:
                out[jn] = max(out.get(jn, 0.0), math.dist(apply(W[a], P), apply(W[b_], P)))
    return {k: round(v, 2) for k, v in sorted(out.items())}
