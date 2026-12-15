"""rigs.py's survey of one sub-model (kept apart so the module stays readable): the skeleton walked from the feet and
the head, the parts given roles, the joints and proportions measured. See rigs.py."""
import math
from rigs import skeleton, box, top_of, bottom_of, centre_of


def survey(d, head=None, gear=(), arm_cap=None, centred_arms=False):
    """a sub-model -> its rig: {family, parts: [{part, bone, role, side, polygons, box}], chains, points, measures,
    notes}. gear: parts that belong to the weapon (rigs.weapon_gear: they change between the character's weapon
    slots), left out of the body (role "gear"); arm_cap: at most that many pieces an arm (the first pass, before the
    gear is known); centred_arms: whether a candidate centred on the middle (within 0.04 of the height of x 0) may be an
    arm. False (the default, 15 Dec 2026): a lone centred piece is hair, a hat, a beak, a crest or a back plate, not an
    arm. True: the survey before that day (rigs.CENTRED_ARMS_KEPT: where small arms held in front sit on the middle)"""
    import makepack
    M, parent, owner, mount = skeleton(d)
    P = M.parts
    # every part with points and polygons: the stream's 0x80 parts too (X014 0x060944EC: polygons a gold or silver
    # item recolours, the flag cleared otherwise; drawn at rest. Left out as "alternates", Produn's P1 hair was
    # dropped from every fitting, 27 Nov)
    real = [i for i, (pts, polys) in enumerate(P) if pts and polys]
    body = [i for i in real if i != M.weapon_part and i not in gear]
    allpts = [p for i in body for p in P[i][0]]
    (bx0, by0, bz0), (bx1, by1, bz1) = box(allpts)
    notes = []
    hp = head if head is not None else makepack.head_part(M)
    hb = owner.get(hp)
    kids, parts_of = {}, {}
    for b, q in parent.items(): kids.setdefault(q, []).append(b)
    for i in body: parts_of.setdefault(owner.get(i), []).append(i)

    def anc(b):
        out = []
        while b is not None: out.append(b); b = parent.get(b)
        return out

    # the floor: the lowest pair of mirrored chain ends (the feet), not a cloth, a string or a stray part hanging
    # below them (Hayward's)
    ends = [(i, box(P[i][0])) for i in body
            if owner.get(i) is not None and sum(1 for x in anc(owner[i]) if parts_of.get(x)) >= 2]
    w0 = (bx1 - bx0) or 1
    pairs_y = [max(ba[1][1], bb[1][1]) for k, (a, ba) in enumerate(ends) for b, bb in ends[k + 1:]
               if (ba[0][0] + ba[1][0]) * (bb[0][0] + bb[1][0]) < 0
               and abs((ba[0][0] + ba[1][0]) + (bb[0][0] + bb[1][0])) < 0.4 * w0
               and abs(ba[1][1] - bb[1][1]) < 0.03 * (by1 - by0)]
    floor = max(pairs_y) if pairs_y else by1
    if floor < by1 - 0.02 * (by1 - by0): notes.append(f'parts hang {by1 - floor:.1f} below the feet')
    height = floor - by0

    def subtree(b):
        out, todo = [], [b]
        while todo:
            x = todo.pop(); out.append(x); todo += kids.get(x, [])
        return out

    def polys_of(bones): return sum(len(P[i][1]) for b in bones for i in parts_of.get(b, []))
    def pts_of(bones): return [p for b in bones for i in parts_of.get(b, []) for p in P[i][0]]

    def lca(bs):
        common = set(anc(bs[0]))
        for x in bs[1:]: common &= set(anc(x))
        return next((x for x in anc(bs[0]) if x in common), None)

    # feet: the parts that reach the floor, each at the end of a chain of at least two parts, one per leg; a robe's
    # hem, a staff or a quiver may reach it too, so of more than four the best mirrored pair (two pairs, one in front
    # of the other: a centaur) are the legs
    cand = []
    for i in sorted(body, key=lambda i: -box(P[i][0])[1][1]):
        if box(P[i][0])[1][1] < floor - 0.08 * height: break
        b = owner.get(i)
        if b is None or hb is None or b in anc(hb) or hb in anc(b): continue
        if sum(1 for x in anc(b) if parts_of.get(x)) < 2: continue
        if any(b == f or b in anc(f) or f in anc(b) for f, _ in cand): continue
        cand.append((b, centre_of(P[i][0])))
    width = (bx1 - bx0) or 1
    feet = [b for b, _ in cand]
    if len(cand) >= 2:
        pairs = []
        for j, (a, pa) in enumerate(cand):
            for b, pb in cand[j + 1:]:
                if pa[0] * pb[0] >= 0: continue                 # one each side
                if len(anc(a)) != len(anc(b)): continue         # mirrored legs hang as deep (not a bow arm and a stray part)
                sym = abs(pa[0] + pb[0]) + abs(pa[2] - pb[2])
                if sym < 0.2 * width: pairs.append((sym, a, b, (pa[2] + pb[2]) / 2))
        def pieces(g):
            """the bones with parts a leg has to itself: up from its foot to the first bone the head or another
            floor-reaching chain hangs from too (a leg is two or more: thigh and foot at least)"""
            shared = set(anc(hb)) | {x for f, _ in cand if f != g for x in anc(f)}
            n = 0
            for x in anc(g):
                if x in shared: break
                n += 1 if parts_of.get(x) else 0
            return n
        own = {b: pieces(b) for b, _ in cand}
        # legs before one-piece pairs (Primula's wing tips reach the floor behind her, as mirrored as her legs)
        pairs.sort(key=lambda p: (min(own[p[1]], own[p[2]]) < 2, p[0]))
        feet = list(pairs[0][1:3]) if pairs else []
        if pairs:
            # a second pair a horse's length in front of or behind the first: a centaur (by the pairs' own spacing:
            # the model's depth changed with what it held, Justin's bow), if its legs part from the first pair's
            # where the first pair's own legs part, or above (a talon's spur behind a toe, Zero, Eldar, Fynnding,
            # parts from the toe at the ankle, below the hips), and each is a leg of two pieces or more
            meet = lca(feet)
            other = [p for p in pairs[1:] if not {p[1], p[2]} & set(feet) and abs(p[3] - pairs[0][3]) > 0.2 * height
                     and all(lca([f, g]) in anc(meet) for f in feet for g in p[1:3])
                     and own[p[1]] >= 2 and own[p[2]] >= 2]
            if other: feet += list(other[0][1:3])
    family = 'humanoid' if len(feet) == 2 else 'centaur' if len(feet) == 4 else 'other'
    if family != 'other' and len(cand) != len(feet):
        notes.append(f'{len(cand)} parts reach the floor; the legs taken are the mirrored ones')
    rig = dict(family=family, height=round(height, 2), floor=round(floor, 2), head_part=hp, weapon_part=M.weapon_part,
               weapon_hand=mount, bones=len(parent), polygons=M.polygons, parts=[], points={}, measures={}, notes=notes)
    role, side, mainb, free = {}, {}, {}, set()
    root = lca(feet + [hb]) if family != 'other' else None
    if family != 'other' and root is None:
        notes.append('the legs and the head hang from no common bone'); family = rig['family'] = 'other'
    if family == 'other':
        if not notes: notes.append(f'{len(cand)} parts reach the floor: not surveyed as a humanoid or centaur (roles by hand)')
    else:
        spine_path = list(reversed(anc(hb)[:anc(hb).index(root) + 1]))          # the root down to the head
        # legs: from each foot up the bones with parts, until a bone another foot or the head also hangs from
        legs, leg_tops = [], []
        for f in feet:
            ch, b = [], f
            while b is not None:
                if any(x != f and x in subtree(b) for x in feet + [hb]): break
                if parts_of.get(b): ch.append(b)
                b = parent.get(b)
            legs.append(list(reversed(ch))); leg_tops.append(b)
        for L in legs:                           # a second shin its own name (Zero's legs, a horse's hind legs)
            names = (['thigh', 'shin'] + [f'shin {k}' for k in range(2, len(L) - 1)] + ['foot']) if len(L) >= 3 else \
                ['thigh', 'foot'] if len(L) == 2 else ['foot']
            for x, n in zip(L, names): mainb[x] = n
        # the spine's bones with parts: those the feet hang from the pelvis (a centaur's horse); the rest named once
        # the arms are found (the chest is the one they hang from)
        sp = [b for b in spine_path if parts_of.get(b) and b != hb]
        low = [b for b in sp if any(f in subtree(b) for f in feet)]
        up = [b for b in sp if b not in low]
        for b in low: mainb[b] = 'horse' if family == 'centaur' else 'pelvis'
        for b in leg_tops:                       # the first bone with a part above where the legs meet
            while b is not None and not parts_of.get(b): b = parent.get(b)
            if b is not None and b not in mainb and b not in up:
                mainb[b] = 'horse' if family == 'centaur' else 'pelvis'
        mainb[hb] = 'head'
        # a centaur's horse is two bodies: the one the front legs hang from, and the hindquarters (Waltz's 0 and 22)
        horse_side = {}
        if family == 'centaur':
            zc = (bz0 + bz1) / 2
            fz = {f: centre_of(pts_of([f]))[2] for f in feet}
            for b, n in mainb.items():
                if n != 'horse': continue
                under = [f for f in feet if f in subtree(b)]
                fr = [f for f in under if fz[f] < zc]; bk = [f for f in under if fz[f] >= zc]
                horse_side[b] = 'front' if fr and not bk else 'back' if bk and not fr else ''
        # arms: off the spine, neither the head's nor a foot's, the heaviest hanging one each side
        cands = []
        for sb in spine_path:
            for k in kids.get(sb, []):
                if k in spine_path: continue
                st = subtree(k)
                if hb in st or any(f in st for f in feet): continue
                q = pts_of(st)
                if not q: continue
                (x0, y0, z0), (x1, y1, z1) = box(q)
                # and the side of its top piece (below: when the whole arm's box finds fewer than two arms)
                tb = k
                while tb is not None and not parts_of.get(tb):
                    nx = [c for c in kids.get(tb, []) if pts_of(subtree(c))]
                    tb = max(nx, key=lambda c: polys_of(subtree(c))) if nx else None
                xt = centre_of(pts_of([tb]))[0] if tb is not None else (x0 + x1) / 2
                cands.append((polys_of(st), k, (x0 + x1) / 2, y1 - y0, xt))
        def find_arms(by_top):
            out = {}
            for w, k, xm, h, xt in sorted(cands, reverse=True):
                # (15 Dec 2026) nothing centred on the middle is an arm: Pappets' hair (x 0, 101 polygons) outweighed his
                # right arm with his whip left out, taken as "right" by x 0's sign. For every rig (the review, Work/runs/agents/
                # 2026-12-15_centred_arms_review.md): Gracia's P1 hair was her right arm (her builds put it on the rig's right
                # forearm and her right arm in its chest), Robby's back plates his, monster 0's hat, monster 17's head, the
                # gunners' top bar (53 Metal Gunner, 102 Dark Gunner, 205); Harold's and Jade's rear piece their only "hand"
                if not centred_arms and abs(xt if by_top else xm) < 0.04 * height: continue
                sd = 'left' if (xt if by_top else xm) > 0 else 'right'
                if sd not in out and h > 0.12 * height: out[sd] = k
            return out
        arms, fallback = find_arms(False), False
        if len(arms) < 2:
            # each arm's side by its top piece: Kahn's left hand carries two pieces that lie by his right shoulder at
            # rest, and by the whole arm's box his left arm read as his right, his right arm lost
            two = find_arms(True)
            if len(two) == 2:
                # taken only when the two mirror each other (top pieces either side alike): Gracia's robe is no arm
                tl, tr = (top_of(pts_of([next(x for x in subtree(two[sd]) if parts_of.get(x))])) for sd in ('left', 'right'))
                if abs(tl[0] + tr[0]) < 0.1 * height and abs(tl[1] - tr[1]) < 0.1 * height: arms, fallback = two, True
        if len(arms) < 2: notes.append(f'arms found: {sorted(arms)}')
        arm_chains = {}

        def detached(a, b_):
            """bone b_'s piece lies apart from bone a's (its top over 0.15 of the height from a's box) and across the
            body from it: Kahn's two pieces on his left hand lie by his right shoulder at rest, put in place by his
            animations. (Apart alone cut real hands: Synbios', Grace's)"""
            q = top_of(pts_of([b_])); lo, hi = box(pts_of([a]))
            xa, xb = centre_of(pts_of([a]))[0], centre_of(pts_of([b_]))[0]
            across = xa * xb < 0 and min(abs(xa), abs(xb)) > 0.05 * height
            return across and math.dist(q, [min(max(v, l), h) for v, l, h in zip(q, lo, hi)]) > 0.15 * height
        for sd, k in arms.items():
            ch, b = [], k
            while b is not None and (arm_cap is None or len(ch) < arm_cap):
                if parts_of.get(b):
                    if ch and fallback and detached(ch[-1], b): break
                    ch.append(b)
                nxt = [c for c in kids.get(b, []) if pts_of(subtree(c))]
                b = max(nxt, key=lambda c: polys_of(subtree(c))) if nxt else None
            arm_chains[sd] = ch
        # an arm whose forearm is the weapon (Kahn's cestus and glove: his forearm and fist, hung from his elbow on a
        # bone of its own): fewer pieces than the other arm, the weapon's bone below its last, no pieces of its own
        weapon_forearm = None
        if mount is not None and M.weapon_part < len(P) and P[M.weapon_part][0] and len(arm_chains) == 2:
            for sd, ch in arm_chains.items():
                other = arm_chains['left' if sd == 'right' else 'right']
                if ch and len(ch) <= 2 and len(ch) < len(other) and mount not in ch and mount in subtree(ch[-1]) \
                        and not any(parts_of.get(x) for x in subtree(mount)):
                    weapon_forearm = sd
        for sd, ch in arm_chains.items():
            # the whole chain, the last piece the hand. Of four or more, the elbow is the joint (a piece's top) nearest
            # the middle of shoulder to wrist: the pieces above it a shoulder cap and the upper arm (Hayward's cap 2.1,
            # upper arm 2.5, forearm 3.2: by the pieces' order alone his upper arm was named his forearm), the pieces
            # below it the forearm and its second piece (Hagane's)
            n = len(ch)
            if n >= 4:
                tops = [top_of(pts_of([x])) for x in ch]
                e = min(range(1, n - 1), key=lambda j: abs(math.dist(tops[0], tops[j]) - math.dist(tops[j], tops[-1])))
                names = (['shoulder'] if e >= 2 else []) + [None] * max(0, e - 2) + ['upper arm'] \
                    + ['forearm'] + [f'forearm {j}' for j in range(2, n - e)] + ['hand']
                # the last two pieces SF3's two-piece hand: the back of the hand (from the wrist, at most half the
                # forearm's length) and the fist starting inside it (Synbios', Julian's, Hagane's, Murasame's,
                # Hazuki's, Spiriel's, Unoma's, Obright's left; 13 monsters'): "hand" and "hand 2", the wrist at the
                # top of the first. As a second forearm piece (15 Dec 2026) a character's forearm ended at the fist
                # and the rig's wrist bent below it: 1.6-1.8 apart over the attacks
                if names[-2] and names[-2].startswith('forearm ') and n >= 4:
                    lo, hi = box(pts_of([ch[-2]]))
                    inside = all(lo[k] - 0.05 <= tops[-1][k] <= hi[k] + 0.05 for k in range(3))
                    if inside and math.dist(tops[-2], tops[-1]) <= 0.5 * math.dist(tops[-3], tops[-2]):
                        names[-2:] = ['hand', 'hand 2']
            elif sd == weapon_forearm:              # its forearm and hand are the weapon
                names = ['shoulder', 'upper arm'] if n == 2 else ['upper arm']
            else:
                names = ['upper arm', 'forearm', 'hand'] if n == 3 else ['upper arm', 'hand'] if n == 2 else ['hand']
            for x, nm in zip(ch, names):
                if nm: mainb[x] = nm                 # a third piece above the elbow: an arm extra
        # the chest: the spine's bone with parts the arms hang from (or the lowest bone with parts above where they
        # branch); above it to the head the neck, below it the waist
        chest = None
        for k in arms.values():
            bb = next((x for x in anc(k) if x in spine_path), None)
            x = bb
            while x is not None and x not in up: x = parent.get(x) if x != root else None
            if x is None: x = next((u for u in up if bb in anc(u)), None)
            if x is not None and (chest is None or up.index(x) < up.index(chest)): chest = x
        if chest is None and up: chest = up[-1]
        for b in up:
            mainb[b] = 'chest' if b == chest else 'neck' if up.index(b) > up.index(chest) else 'waist'
        main_part = {b: max(parts_of[b], key=lambda i: len(P[i][1])) for b in mainb if parts_of.get(b)}
        region_role = {'head': 'hair', 'neck': 'hair', 'chest': 'back', 'waist': 'back', 'pelvis': 'hips', 'horse': 'tail',
                       'shoulder': 'arm extra', 'upper arm': 'arm extra', 'forearm': 'arm extra', 'hand': 'arm extra',
                       'thigh': 'leg extra', 'shin': 'leg extra', 'foot': 'leg extra'}
        region_role.update({n: ('arm extra' if n.startswith(('forearm', 'hand')) else 'leg extra') for n in mainb.values()
                            if n.startswith(('forearm ', 'shin ', 'hand '))})
        for i in body:
            b = owner.get(i)
            if b in main_part and main_part[b] == i: role[i] = mainb[b]; continue
            x = b
            while x is not None and x not in mainb: x = parent.get(x)
            if x is not None:
                role[i] = region_role.get(mainb.get(x), 'other')
            else:                     # hung from no main bone (Kate's skirt pieces, her flying arrow): by where it lies
                free.add(i)
                cy, hy = centre_of(P[i][0])[1], box(P[hp][0])[1][1]
                tall = box(P[i][0])[1][1] - box(P[i][0])[0][1] >= 0.6 * height
                role[i] = 'other' if tall else 'hair' if cy < hy else 'hips' if cy > hy + 0.3 * (floor - hy) else 'back'
        # a shield: a plate the size of a forearm or more (thin one way, broad the other two), of 12 polygons or more,
        # on the forearm's bone or a branch of it (Synbios's, on his left forearm's bone 20 beside his wrist and fist;
        # before his fists were known as his, 15 Dec 2026, the survey took it for his left hand): his own, not an arm
        # extra to fit with the arm (weaponmodel.plan). The only one on the S3 disc: the plates of 3-9 polygons there
        # are bow limbs (the Bow Knight's), a book or sleeves (the Sorcerer's, the High Priest's), Cerberus' paw
        for i in body:
            if role.get(i) != 'arm extra': continue
            x = owner.get(i)
            while x is not None and x not in mainb: x = parent.get(x)
            if x is None or not mainb[x].startswith('forearm'): continue
            (x0, y0, z0), (x1, y1, z1) = box(P[i][0]); dims = sorted((x1 - x0, y1 - y0, z1 - z0))
            if dims[2] >= 0.12 * height and dims[0] <= 0.3 * dims[2] and dims[1] >= 0.5 * dims[2] and len(P[i][1]) >= 12:
                role[i] = 'shield'
        for sd, ch in arm_chains.items():
            for b in (subtree(ch[0]) if ch else []):
                for i in parts_of.get(b, []): side[i] = sd
        for L in legs:
            if not L: continue
            tp = top_of(pts_of(L))
            sd = 'left' if tp[0] > 0 else 'right'
            if family == 'centaur': sd = ('front ' if tp[2] < (bz0 + bz1) / 2 else 'back ') + sd
            for b in subtree(L[0]):              # every piece under the leg (Zero's talons hang on bones of their own)
                for i in parts_of.get(b, []): side[i] = sd
        for b, sd in horse_side.items():
            for i in parts_of.get(b, []): side[i] = sd
            for x in subtree(b):                 # its tail with it
                for i in parts_of.get(x, []):
                    if role.get(i) == 'tail' and i not in side: side[i] = sd
        rig['chains'] = dict(root=root, spine=spine_path, legs=legs, arms=arm_chains, head=hb)

        def part_with(name, sd=None):
            c = [i for i in body if role.get(i) == name and (sd is None or side.get(i, '').endswith(sd))]
            return max(c, key=lambda i: len(P[i][1])) if c else None
        pts = rig['points']

        def put(key, q):
            if q: pts[key] = [round(v, 2) for v in q]
        put('head top', top_of(P[hp][0])); put('head centre', centre_of(P[hp][0])); put('neck', bottom_of(P[hp][0]))
        ch = part_with('chest')
        if ch is not None:
            put('chest top', top_of(P[ch][0])); put('chest centre', centre_of(P[ch][0])); put('chest bottom', bottom_of(P[ch][0]))
        wa = part_with('waist')
        if wa is not None: put('waist', centre_of(P[wa][0]))
        pv = part_with('pelvis') or part_with('horse')
        if pv is not None: put('pelvis', centre_of(P[pv][0]))
        for sd in ('left', 'right'):
            for key, name in (('shoulder', 'upper arm'), ('elbow', 'forearm'), ('elbow 2', 'forearm 2'), ('wrist', 'hand')):
                i = part_with(name, sd)
                if i is not None: put(f'{key} {sd}', top_of(P[i][0]))
        if weapon_forearm:
            # the elbow at the weapon's mount; the wrist at a seam of the weapon nearest its middle (within 0.15 of
            # its length): where a piece of its own starts (Kahn's glove: the fist from 3.8 of 7.4) or a ring of eight
            # points or more (his cestus: the forearm meets the fist at 4.25 of 8.65), else the middle. (The other
            # arm's forearm is no guide: Kahn's grows at P2, his weapon doesn't)
            el = list(M.markers[0x30][:3])
            wp, wq = P[M.weapon_part]
            far = max(wp, key=lambda p: math.dist(p, el)); L = math.dist(far, el)
            ax = [(a - b) / L for a, b in zip(far, el)]
            t_of = lambda p: sum((a - b) * c for a, b, c in zip(p, el, ax))
            prior = 0.5 * L
            ring = {}
            for p in wp: ring[round(t_of(p) * 4) / 4] = ring.get(round(t_of(p) * 4) / 4, 0) + 1
            par = list(range(len(wp)))

            def root(x):
                while par[x] != x: par[x] = par[par[x]]; x = par[x]
                return x
            for vs, *_ in wq:
                for c in vs[1:]: par[root(c)] = root(vs[0])
            same = {}
            for i, p in enumerate(wp): same.setdefault(p, []).append(i)
            for ids in same.values():
                for i in ids[1:]: par[root(i)] = root(ids[0])
            comp = {}
            for vs, *_ in wq: comp.setdefault(root(vs[0]), set()).update(vs)
            seams = [min(t_of(wp[c]) for c in cs) for cs in comp.values() if len(cs) >= 6] + [k_ for k_, n in ring.items() if n >= 8]
            seams = [x for x in seams if abs(x - prior) <= 0.15 * L]
            cut = min(seams, key=lambda x: abs(x - prior)) if seams else prior
            put(f'elbow {weapon_forearm}', el); put(f'wrist {weapon_forearm}', [a + cut * b for a, b in zip(el, ax)])
            rig['weapon_forearm'] = dict(side=weapon_forearm, cut=round(cut, 2), axis=[round(v, 4) for v in ax])
            notes.append(f'its {weapon_forearm} forearm and hand are its weapon (cut {cut:.2f} along it)')
        # the legs' joints, each piece's top; a leg's top is its hip whatever the piece is called (Primula's hind legs
        # are one part each: hip only)
        for sd in (('left', 'right') if family == 'humanoid' else ('front left', 'front right', 'back left', 'back right')):
            leg = [(k, part_with(n, sd)) for k, n in (('hip', 'thigh'), ('knee', 'shin'), ('knee 2', 'shin 2'), ('ankle', 'foot'))]
            leg = [(k, i) for k, i in leg if i is not None and side.get(i) == sd]
            for n, (key, i) in enumerate(leg): put(f'{"hip" if n == 0 else key} {sd}', top_of(P[i][0]))
        if family == 'centaur':
            for sd in ('front', 'back', ''):
                i = next((i for i in body if role.get(i) == 'horse' and side.get(i, '') == sd), None)
                if i is not None: put(f'horse {sd}'.strip(), centre_of(P[i][0]))
        ms = rig['measures']
        g = pts.get

        def mput(k, v):
            if v is not None: ms[k] = round(v, 2)

        def mid(a, b): return [(u + v) / 2 for u, v in zip(g(a), g(b))] if g(a) and g(b) else None
        mput('height', height)
        mput('head height', g('neck')[1] - g('head top')[1])
        sh, hips = mid('shoulder left', 'shoulder right'), mid('hip left', 'hip right')
        if sh:
            mput('shoulder width', abs(g('shoulder left')[0] - g('shoulder right')[0])); mput('shoulder height', floor - sh[1])
            mput('neck above shoulders', sh[1] - g('neck')[1])
        if hips:
            mput('hip width', abs(g('hip left')[0] - g('hip right')[0])); mput('hip height', floor - hips[1])
        for sd in ('left', 'right'):
            for k, a_, b_ in (('upper arm', 'shoulder', 'elbow'), ('forearm', 'elbow', 'wrist'),
                              ('thigh', 'hip', 'knee'), ('shin', 'knee', 'ankle')):
                if g(f'{a_} {sd}') and g(f'{b_} {sd}'): mput(f'{k} {sd}', math.dist(g(f'{a_} {sd}'), g(f'{b_} {sd}')))
        if sh and hips: mput('torso length', hips[1] - sh[1])
        cc = g('chest centre')
        if cc and hips:
            mput('chest over hips z', cc[2] - hips[2])          # + : the chest behind the hips (the legs forward)
            mput('chest over hips x', cc[0] - hips[0])
        if cc: mput('chest off x', cc[0])
        mput('head off x', g('head centre')[0])
        if cc: mput('head over chest z', g('head centre')[2] - cc[2])
        if sh and hips: mput('shoulders over hips z', sh[2] - hips[2])
        for sd in ('left', 'right'):                  # the whole arm, whatever its parts (a staff arm is one)
            ch = arm_chains.get(sd) or []
            q = pts_of(ch)
            if q:
                mput(f'arm {sd}', math.dist(top_of(pts_of(ch[:1])), bottom_of(q)))
        # what fitting a character onto this rig needs
        need = ['head top', 'neck', 'chest centre', 'shoulder left', 'shoulder right']
        if family == 'humanoid': need += ['hip left', 'hip right', 'knee left', 'knee right', 'ankle left', 'ankle right']
        missing = [k for k in need if k not in pts]
        rig['complete'] = not missing
        if missing: notes.append('not measured: ' + ', '.join(missing))
    for i in real:
        rig['parts'].append(dict(part=i, bone=owner.get(i),
                                 role='weapon' if i == M.weapon_part else 'gear' if i in gear else role.get(i, 'other'),
                                 side=side.get(i, ''), polygons=len(P[i][1]), free=i in free,
                                 box=[[round(v, 2) for v in c] for c in box(P[i][0])]))
    return rig
