"""The Campaign select's banners (decomp/s3/campsel.c; tools/decomp/campsel_build.py appends them to the overlay's file):
each entry's 160 x 52 picture for the top window, composed at build time from the player's linked discs as the user's
final mockup round made it (15 Nov 2026, Work/analysis/mockups_2026-11-15g, campaign_select.html: make_campaign7.band7
and the earlier rounds' functions it calls). Nothing of the discs is in the repository: the pictures are read from the
images (tools/data/common.py Disc: the player's discs when SF3_DISCS names them), and the Synchronology banner from the
user's own reference art (a 160 x 52 PNG made from it, not game art). Plain Python (no numpy or Pillow: the builder runs
its tools with `python -I`); tools/data/pngio.py for the PNGs.

    python -I tools/decomp/campsel_art.py OUTDIR       every banner as a PNG (for looking at), and what was left out

The banners (the mockup's rows, "halved" = the 320 x 224 picture area-averaged to 160 x 112):
  scenario1   S1's title screen (LOGO.SPR), halved rows 7-58 (round 7: 2 px down from round 6)
  scenario2   S2's LOGO.SPR, halved rows 9-60 (round 5)        scenario3   S3's, rows 9-60 (round 5)
  challenge   the Premium Disc's LOGO.SPR, rows 3-54 (round 6)
  extras      the PD's Mode Select picture (MODESEL.SPR) with its "Mode Select" plate and its three top boxes 8 rows
              higher, the boxes rebuilt shorter in the PD's own tint over the backdrop recovered from under them, halved,
              rows 0-51 (round 7, extras7 with 3 rows of clouds under the boxes)
  synchronology  round 4's crop B of the user's World Book Cover (round 7, sync_r4): read from a prepared PNG
  gaiden, options: none (the entry's name, as the mockup)
Colours are the Saturn's 15 bits. The halved title screens are averages the mockup kept in 8 bits; here each is the
nearest 15-bit colour (the mockup PNG's own pixels where they are 15-bit already: the extras and Synchronology banners,
which the mockup made in 15 bits and which come out the same here, pixel for pixel)."""
import os, sys, struct

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
for _d in ('data', 'text'):
    _p = os.path.join(ROOT, 'tools', _d)
    if _p not in sys.path: sys.path.insert(0, _p)
import x5lib                                    # noqa: E402

W, H = 160, 52                                  # a banner
E = [(v << 3) | (v >> 2) for v in range(32)]    # a 5-bit level as 8 bits (the mockups' and the extractors' rule)
# the halved title screens' first rows (make_campaign7 ROW0_7)
LOGO_ROWS = {'scenario1': ('S1', 7), 'scenario2': ('S2', 9), 'scenario3': ('S3', 9), 'challenge': ('PD', 3)}
# (24 Nov 2026) the user's art, in the repository: assets/user_art/ (README there); every player's build shows it
SYNC_ART = os.path.join(ROOT, 'assets', 'user_art', 'campsel_synchronology.png')

# ---- the Premium Disc's Mode Select boxes (round 2, mockups_2026-11-15b/scripts/pd_backdrop.py measured them on the PD's
# MODESEL.SPR: a 1-px outline round a tinted copy of the backdrop, inside = k x backdrop + a colour running across the
# box, per channel k, c, cu, cv, cuv; least squares over the pixels 2-3 px inside and outside each box edge)
TINT = ((0.33604116583108634, 67.4350316341382, -2.285473597231242, -9.743666050068178, 1.0998546502110678),
        (0.30065271395049215, 135.7363680217287, -56.058930263668714, -74.35283647010738, 10.037619113662213),
        (0.3283797857751808, 144.94750646609373, -25.54034644081922, -40.48032388181271, 9.739074874062034))
OUTLINE = (82, 8, 140)
BOXES = ((24, 32, 103, 119), (120, 32, 199, 119), (216, 32, 295, 119))   # the top row (outline x0, y0, x1, y1)
TITLE = (92, 8, 230, 31)                       # the "Mode Select" plate's rectangle (x0, y0, x1, y1), exclusive ends
PLATE_UP = 8                                    # full-size rows: 4 in the halved banner (round 5)
BOX_BOTTOM = 97                                 # the rebuilt boxes' bottom outline: 3 banner rows of clouds under them


def spr_planes(b, w=320):
    """a raw 15-bit picture (big-endian words, bits 14-10 blue, 9-5 green, 4-0 red) as three planes of 8-bit floats"""
    n = len(b) // 2
    px = struct.unpack('>%dH' % n, b[:2 * n])
    return [[float(E[v & 31]) for v in px], [float(E[v >> 5 & 31]) for v in px], [float(E[v >> 10 & 31]) for v in px]]


def halve(planes, w, h):
    """area-averaged to half size (each 2 x 2 block's mean), per plane"""
    out = []
    for p in planes:
        q = []
        for y in range(0, h, 2):
            r0, r1 = y * w, (y + 1) * w
            for x in range(0, w, 2):
                q.append((p[r0 + x] + p[r0 + x + 1] + p[r1 + x] + p[r1 + x + 1]) / 4)
        out.append(q)
    return out


def nearest5(v):
    """the 5-bit level whose 8-bit value is nearest v (ties: the lower)"""
    q = int(v) >> 3
    best = min((abs(E[k] - v), k) for k in (q - 1, q, q + 1) if 0 <= k <= 31)
    return best[1]


def round_shift(v):
    """the mockup's own 15-bit rule for its made pictures: the 8-bit value rounded (half to even), then >> 3"""
    return int(round(v)) >> 3


# ---- the diffusion fill and masks of the mockup's PD pages (make_pd_menu.py fill / grow / is_text), on planes
def fill(planes, mask, w, h, it=500):
    """masked pixels set to the mean of the others, then it rounds of each becoming the mean of its four neighbours
    (Jacobi, the picture's edge repeated), as numpy's version: the same float steps in the same order"""
    idx = [i for i in range(w * h) if mask[i]]
    out = []
    for p in planes:
        f = list(p)
        rest = [f[i] for i in range(w * h) if not mask[i]]
        s = 0.0
        for v in rest: s += v
        m = s / len(rest)
        for i in idx: f[i] = m
        nbs = []
        for i in idx:
            y, x = divmod(i, w)
            nbs.append((max(y - 1, 0) * w + x, min(y + 1, h - 1) * w + x, y * w + max(x - 1, 0), y * w + min(x + 1, w - 1)))
        for _ in range(it):
            new = [(f[u] + f[d] + f[l] + f[r]) / 4 for u, d, l, r in nbs]
            for i, v in zip(idx, new): f[i] = v
        out.append(f)
    return out


def grow(mask, w, h, n=2):
    """the mask grown by n pixels (4-neighbours; np.roll's wrap at the edges)"""
    for _ in range(n):
        m = list(mask)
        for i in range(w * h):
            if mask[i]: continue
            y, x = divmod(i, w)
            if mask[((y - 1) % h) * w + x] or mask[((y + 1) % h) * w + x] or mask[y * w + (x - 1) % w] or \
                    mask[y * w + (x + 1) % w]:
                m[i] = True
        mask = m
    return mask


def is_text(planes, i):
    """a label's pixel (white or near-black)"""
    c = (planes[0][i], planes[1][i], planes[2][i])
    mx, mn = max(c), min(c)
    return (mx > 200 and mx - mn < 40) or mx < 50


def tint(c, u, v):
    k, c0, cu, cv, cuv = TINT[c]
    return c0 + cu * u + cv * v + cuv * u * v


def extras(modesel):
    """make_campaign7.extras7(space=3) on the PD's MODESEL.SPR: 5-bit (r, g, b) rows of the 160 x 52 banner"""
    w, h = 320, 224
    A = spr_planes(modesel, w)
    # the plate: its rectangle filled from round it (800 rounds), its own pixels those far from that fill, grown by one
    tx0, ty0, tx1, ty1 = TITLE
    mt = [False] * (w * h)
    for y in range(ty0, ty1):
        for x in range(tx0, tx1): mt[y * w + x] = True
    Bk = fill(A, mt, w, h, 800)
    far = [mt[i] and sum(abs(A[c][i] - Bk[c][i]) for c in range(3)) > 40 for i in range(w * h)]
    plate = [a and b for a, b in zip(grow(far, w, h, 1), mt)]
    # the backdrop under the top boxes: backdrop = (inside - colour) / k; the outlines and the names filled from round them
    B = [list(p) for p in A]
    for c in range(3):
        for i in range(w * h):
            if mt[i]: B[c][i] = Bk[c][i]
    m = [False] * (w * h)
    for x0, y0, x1, y1 in BOXES:
        for y in range(y0 + 1, y1):
            for x in range(x0 + 1, x1):
                u, v = (x - x0) / (x1 - x0), (y - y0) / (y1 - y0)
                for c in range(3):
                    B[c][y * w + x] = (A[c][y * w + x] - tint(c, u, v)) / TINT[c][0]
        sub = [False] * (w * h)
        for y in range(94, y1):
            for x in range(x0 + 1, x1): sub[y * w + x] = True
        txt = [sub[i] and is_text(A, i) for i in range(w * h)]
        g = grow(txt, w, h)
        for i in range(w * h):
            if g[i] and sub[i]: m[i] = True
        for x in range(x0, x1 + 1): m[y0 * w + x] = m[y1 * w + x] = True
        for y in range(y0, y1 + 1): m[y * w + x0] = m[y * w + x1] = True
    B = [[min(max(v, 0.0), 255.0) for v in p] for p in B]
    B = [[min(max(v, 0.0), 255.0) for v in p] for p in fill(B, m, w, h)]
    # the boxes rebuilt 8 rows higher and shorter, in the PD's tint, with their outline
    O = [list(p) for p in B]
    for x0, y0, x1, y1 in BOXES:
        y0, y1 = y0 - PLATE_UP, BOX_BOTTOM
        for y in range(y0 + 1, y1):
            for x in range(x0 + 1, x1):
                u, v = (x - x0) / (x1 - x0), (y - y0) / (y1 - y0)
                for c in range(3):
                    O[c][y * w + x] = TINT[c][0] * B[c][y * w + x] + tint(c, u, v)
        for c in range(3):
            for x in range(x0, x1 + 1): O[c][y0 * w + x] = O[c][y1 * w + x] = OUTLINE[c]
            for y in range(y0, y1 + 1): O[c][y * w + x0] = O[c][y * w + x1] = OUTLINE[c]
    # the plate's pixels 8 rows higher
    for i in range(w * h):
        if plate[i]:
            for c in range(3): O[c][i - PLATE_UP * w] = A[c][i]
    O = [[min(max(v, 0.0), 255.0) for v in p] for p in O]
    hv = halve(O, w, h)
    return [[tuple(round_shift(hv[c][y * 160 + x]) for c in range(3)) for x in range(W)] for y in range(H)]


def logo(spr, row0):
    """a title screen halved, its rows row0 .. row0 + 51, each pixel the nearest 15-bit colour"""
    hv = halve(spr_planes(spr), 320, 224)
    return [[tuple(nearest5(hv[c][y * 160 + x]) for c in range(3)) for x in range(W)] for y in range(row0, row0 + H)]


def from_png(path):
    """a prepared 160 x 52 banner (8-bit PNG) in 5 bits (its pixels taken down: >> 3, exact for 15-bit pictures)"""
    import pngio
    w, h, px, pal = pngio.read(path)
    if (w, h) != (W, H): raise ValueError(f'{path}: {w} x {h}, a banner is {W} x {H}')
    if pal: px = [pal[i] for i in px]
    return [[tuple(px[y * w + x][c] >> 3 for c in range(3)) for x in range(W)] for y in range(H)]


# (the user, 24 Nov 2026, DECISIONS round 28 "2 compensate yes"; OPEN_ISSUES O23) the engine's VDP2 colour calculation shows
# every RGB sprite at 31/32: a level v is on the screen as (v << 3) * 31 >> 5. The file's levels are raised so that the
# screen shows the mockup's colour E[v] as nearly as 5 bits allow: the level whose dimmed value is nearest (the top levels
# cannot reach: 31 shows 240, the mockup's 255)
DIM = lambda v: (v << 3) * 31 >> 5
COMP = [min(range(32), key=lambda u: abs(DIM(u) - E[v])) for v in range(32)]


def words(rows):
    """a banner as the Saturn's RGB words (bit 15 set, blue high), big-endian, each level compensated for the 31/32"""
    return b''.join(struct.pack('>H', 0x8000 | COMP[b] << 10 | COMP[g] << 5 | COMP[r]) for row in rows for r, g, b in row)


def banners(sync_art=SYNC_ART, report=None, logos=None):
    """{entry: 5-bit rows} of every banner that can be made here: the title screens and the PD's pictures from the
    linked discs (an entry whose disc isn't there is left out, its name shown instead), the Synchronology banner from
    SYNC_ART when that file is there. REPORT (a list) gets a line per entry. LOGOS ({disc tag: path}): a title picture the
    build changed, read in place of that disc's LOGO.SPR (15 Dec 2026, R6 P27: S3's with FIX_TITLE_COLUMN, banks_build.py
    title_logo_root)"""
    import common
    rep = report if report is not None else []
    out, discs = {}, {}

    def disc(tag):
        if tag not in discs:
            try:
                discs[tag] = common.Disc(tag)
            except (OSError, ValueError, KeyError) as e:
                discs[tag] = None
                rep.append(f'{tag}: no disc ({e.__class__.__name__}: {e})')
        return discs[tag]
    for entry, (tag, row0) in LOGO_ROWS.items():
        if tag in (logos or {}):
            with open(logos[tag], 'rb') as f: out[entry] = logo(f.read(), row0)
            rep.append(f'{entry}: {tag} LOGO.SPR as the build changed it ({logos[tag]}), halved, rows {row0}-{row0 + H - 1}')
            continue
        d = disc(tag)
        if d is None or not d.has('LOGO.SPR'):
            rep.append(f'{entry}: no banner ({tag} LOGO.SPR not read): the name')
            continue
        out[entry] = logo(d.read('LOGO.SPR'), row0)
        rep.append(f'{entry}: {tag} LOGO.SPR halved, rows {row0}-{row0 + H - 1}')
    d = disc('PD')
    if d is not None and d.has('MODESEL.SPR'):
        out['extras'] = extras(d.read('MODESEL.SPR'))
        rep.append('extras: PD MODESEL.SPR, the plate and the boxes 8 rows up, the boxes rebuilt, halved, rows 0-51')
    else:
        rep.append('extras: no banner (PD MODESEL.SPR not read): the name')
    if sync_art and os.path.isfile(sync_art):
        out['synchronology'] = from_png(sync_art)
        rep.append(f'synchronology: {sync_art} (the user\'s reference art)')
    else:
        rep.append(f'synchronology: no banner ({sync_art or "none given"} not there): the name')
    return out


def main():
    import argparse, pngio
    ap = argparse.ArgumentParser()
    ap.add_argument('out')
    ap.add_argument('--sync-art', default=SYNC_ART)
    o = ap.parse_args()
    os.makedirs(o.out, exist_ok=True)
    rep = []
    for entry, rows in banners(o.sync_art, rep).items():
        pngio.write(os.path.join(o.out, entry + '.png'), W, H, [tuple(E[v] for v in p) for row in rows for p in row])
    print('\n'.join(rep))


if __name__ == '__main__':
    main()
