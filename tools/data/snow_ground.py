"""Snow ground: the snow versions of the outdoor maps' ground, made from the player's discs at build time (16 Dec 2026).

The owner's decisions (docs/DECISIONS.md rounds 107-110 and 113): SNW1/SNW5/SDM1 a map loads its snow set in snow weather
(Changing Weather) and all of 25 December (the System date item); SNW2 B battle maps, towns and the field (their models'
textures too), not the world map; SNW6 A patchy coverage like Scenario 3's Remotest Gate (LEMON), paths partly cleared,
wood / paving / temple stone / crates dusted, sand and desert as earth, the two volcano maps no snow; SNW7 A the ground
plane's ground pictures (sky, cloud and mist unchanged); SNW8 B Scenario 3's snow colour, the awnings' stray texels fixed;
SNW9 A (16 Dec) snow4's look in Scenario 3's snow colour, "but maybe not on the grass": grass gets no snow; SN1 A (16 Dec,
answers_119.md) only textures at least half green stay without snow (GRASS_MIN): stone, earth and sand on cells the terrain
calls grass get snow like other ground, their green texels left; SN2 A (16 Dec) Snow Freeze counts only cells that show snow,
a texture at least half snow (FREEZE_COVER): the twin carries that list (FREEZE_CHUNK, at FREEZE_AT).

The look is the research samples' (WorkingFiles/decomp/snow1-snow4; snow4 approved under SNW9 A), ported here to plain
Python (the builder runs `python -I`: no numpy, no Pillow) with the same numbers and the same order of operations:
  - the colour ramp: Scenario 3's white snow (LEMON's open snow 10-13, the snow texels of its path textures 33-59, the
    snow pixels of LEMONC's ground plane), measured from the player's Scenario 3 disc (snow4 ramp4.py);
  - surface tile textures (snow2 snow2.py / snow4 snow4.py): a role per texture from the terrain of the cells using it
    (hand roles first: data/snow_ground_roles.json 'tiles'; a texture a model also uses is kept unless those model faces
    are ground), per-texel part weights (water / grass / the role's material), a baked snow mask per texel (patchy earth,
    partly cleared paths, dusting on rock, banks, rails, bridges, wood, paving, crates), 15-bit colours;
  - SNW9: a texture whose role is grass is left as it is when at least GRASS_MIN of its drawn texels are green (SN1 A), and
    the grass part of every other texture gets no snow (grass=False below; grass=True is snow4's look, kept for the proof
    that this port makes snow4's pixels);
  - the animated frames (chunk 3) of a converted texture: its role, references and seed;
  - model textures (battle maps, towns, the field; snow3 / snow4 snow4_town.py): a class per texture from the model faces that
    use it (snow2 models_inv.py: ground / foliage / roof / wall / other), hand classes first (data/snow_ground_roles.json
    'models'): roofs snowed over with their shading (the eave rows keep some colour), cloth as one material, foliage
    dusted, ground textures by their role (paving and crates dusted, rock dusted; grass and water unchanged), walls and
    the rest unchanged;
  - the ground plane (SNW7 A): its 256-colour ground palette (header +0x3C) converted colour by colour (snowcore4
    palette(): earth colours partly snow; SNW9: grass colours unchanged); planes that show sky, cloud, mist, water,
    leaves or lava are left (data/snow_ground_maps.csv 'plane').
Which maps: data/snow_ground_maps.csv (snow2's list of every outdoor scene's map, checked by eye; our own data). Nothing
from a disc is in the repository: the textures, the ramp and every measurement are read from the player's discs here.

Output per map (make_set): the snow set: {(chunk, texture id): 16-bit words}, {frame number: words}, the ground palette's
snow colours (or None) and an inventory. twin(map bytes, set) writes the set into a map file (any map file with the same
textures: the original or a build's edited one) through the map writer (tools/data/mpd.py read_map / build_map).

    python -I tools/data/snow_ground.py [--discs S1,S2,S3,PD] [--disc TAG=IMAGE ...] [--maps NAME,...] [--out DIR]
                                        [--grass] [--keep-png]
      every listed map of the discs: OUT/inventory_maps.csv (per map: textures converted / left / kept, frames, plane,
      the file's size before and as a snow twin, the room left, chunk 3's end, the snow set's bytes), OUT/inventory_
      textures.csv (per texture), OUT/summary.json; --keep-png: OUT/<disc>/<MAP>/ the converted textures as PNG (pictures)
"""
import os, sys, re, csv, json, math, struct, zlib, bisect, shutil, collections
HERE = os.path.dirname(os.path.abspath(__file__))
if HERE not in sys.path: sys.path.insert(0, HERE)
import common, mpd, pngio                                          # noqa: E402
from sprites import png_read, png_write                             # noqa: E402

REPO = common.REPO
MAPS_CSV = os.path.join(REPO, 'data', 'snow_ground_maps.csv')
ROLES_JSON = os.path.join(REPO, 'data', 'snow_ground_roles.json')
VERSION = 2                     # the look's rules: a change here makes the builder make the sets again (2: SN1 A, SN2 A)
GRASS_MIN = 0.5                 # SN1 A (the owner, 16 Dec 2026): a grass-role texture stays without snow only when its drawn texels are at least half green
FREEZE_COVER = 0.5              # SN2 A (the owner, 16 Dec 2026): Snow Freeze counts a surface texture at least half snow (its cover)
FREEZE_CHUNK = 31               # the map directory's entry (unused on every map) that holds a twin's 32-byte list of those textures:
                                # bit (t & 7) of byte t >> 3 for tile texture t (X013 x013_snow_tex reads it from the loaded twin)
FREEZE_AT = 0x1FE0              # the list's place: the header area's last 32 bytes (with_freeze; snow_ground.h SNOW_LIST_AT)
BASE = 0x00290000
MAX_FILE = 0x70000              # the map file is read whole to 0x00290000; work RAM-L ends at 0x00300000 (mpd_edit.MAX_FILE)
RUNTIME_END = 0x2C000           # chunk 3 (read at every frame step) must end below 0x002BC000, X006's first buffer
TAGS = ('S1', 'S2', 'S3', 'PD')

# ================================================================================================ numpy's arithmetic
def psum(a, lo=0, n=None):
    """numpy's pairwise sum (add.reduce of a contiguous float64 array): the same roundings"""
    if n is None: n = len(a) - lo
    if n < 8:
        r = 0.0
        for i in range(lo, lo + n): r += a[i]
        return r
    if n <= 128:
        r0, r1, r2, r3, r4, r5, r6, r7 = a[lo:lo + 8]
        end = n - n % 8
        for i in range(lo + 8, lo + end, 8):
            r0 += a[i]; r1 += a[i + 1]; r2 += a[i + 2]; r3 += a[i + 3]
            r4 += a[i + 4]; r5 += a[i + 5]; r6 += a[i + 6]; r7 += a[i + 7]
        res = ((r0 + r1) + (r2 + r3)) + ((r4 + r5) + (r6 + r7))
        for i in range(lo + end, lo + n): res += a[i]
        return res
    n2 = n // 2
    n2 -= n2 % 8
    return psum(a, lo, n2) + psum(a, lo + n2, n - n2)


def pmean(a): return psum(a) / len(a)


def clip(v, lo, hi): return lo if v < lo else hi if v > hi else v


# numpy's default_rng(seed).uniform: SeedSequence + PCG64 (stream-stable in numpy), as plain integers
_M32, _M64, _M128 = 0xFFFFFFFF, (1 << 64) - 1, (1 << 128) - 1
_PCG_MULT = 0x2360ED051FC65DA44385DF649FCCF645


def _seed_words(seed, n_words):
    ent = []
    while seed: ent.append(seed & _M32); seed >>= 32
    ent = ent or [0]
    hc = [0x43b0d7e5]
    def hashmix(v):
        v ^= hc[0]; hc[0] = (hc[0] * 0x931e8875) & _M32
        v = (v * hc[0]) & _M32
        return v ^ (v >> 16)
    def mix(x, y):
        r = (0xca01f9dd * x - 0x4973f715 * y) & _M32
        return r ^ (r >> 16)
    pool = [hashmix(ent[i] if i < len(ent) else 0) for i in range(4)]
    for s in range(4):
        for d in range(4):
            if s != d: pool[d] = mix(pool[d], hashmix(pool[s]))
    for s in range(4, len(ent)):
        for d in range(4): pool[d] = mix(pool[d], hashmix(ent[s]))
    hb, out = 0x8b51f9dd, []
    for i in range(n_words):
        v = pool[i % 4] ^ hb; hb = (hb * 0x58f38ded) & _M32
        v = (v * hb) & _M32; out.append(v ^ (v >> 16))
    return out


class Rng:
    """numpy.random.default_rng(seed) for uniform() (checked against numpy 2.4: the same doubles)"""
    def __init__(self, seed):
        s = _seed_words(seed, 8)
        v = [s[2 * k] | s[2 * k + 1] << 32 for k in range(4)]
        self.inc = (((v[2] << 64) | v[3]) << 1 | 1) & _M128
        self.state = 0
        self._step(); self.state = (self.state + ((v[0] << 64) | v[1])) & _M128; self._step()
    def _step(self): self.state = (self.state * _PCG_MULT + self.inc) & _M128
    def _next(self):
        self._step(); s = self.state
        x = ((s >> 64) ^ s) & _M64; r = s >> 122
        return ((x >> r) | (x << ((64 - r) & 63))) & _M64
    def uniform(self, lo, hi, n):
        return [lo + (hi - lo) * ((self._next() >> 11) * (1.0 / 9007199254740992.0)) for _ in range(n)]


# ================================================================================================ the look's numbers
W0, W1, W2 = 0.3, 0.59, 0.11                       # brightness
E5 = [(v << 3) | (v >> 2) for v in range(32)]      # the 5-bit levels as 8-bit
_E5F = [float(v) for v in E5]
TERRAIN_ROLE = {'grassland': 'grass', 'dark grass': 'grass', 'forest': 'grass', 'dirt': 'road', 'brown mountain': 'hill',
                'grey mountain': 'rock', 'water': 'water', 'desert': 'sand', 'sand': 'sand'}
ROLES = ('grass', 'road', 'hill', 'rock', 'water', 'sand', 'rail', 'bridge', 'keep', 'wood', 'paving', 'crate')
VOLCANO = {('S1', 'MGMA01'), ('S2', 'MGMA02')}        # SNW6 A: no snow ground (data/snow_ground_maps.csv says so too)
# snowcore4 (snow4): the colour and the coverage
T_OPEN, T_PATH, T_EARTH = 186.0, 182.0, 190.0
K_EARTH, LO_EARTH = 1.0, 150.0
K = 0.8
LO, HI = 172.0, 212.0
BLUR, BLUR_MASK = 1.0, 1.6
LIGHT_BELOW, DARK_SHIFT = 25.0, 0.0
PATH_BIAS, PATH_EDGE, PATH_SPREAD = -0.65, 3.2, 9.0
EARTH_BIAS, EARTH_SPREAD, EARTH_BLUR = 1.6, 14.0, 2.2
DUST_SHARE = {'rock': 0.45, 'water': 0.25, 'rail': 0.30, 'bridge': 0.30, 'wood': 0.30, 'paving': 0.30, 'crate': 0.30}
DUST_SLOPE = 0.015
NOISE, NOISE_CELL = 0.8, 6
FILL_FROM, FILL_TO, FILL_BIAS = 0.04, 0.12, 1.6
MIN_BLOB = 4
PLANE_GREEN, PLANE_BELOW, PLANE_SPREAD, PLANE_SOFT, PLANE_PATH, K_PLANE = 0.0, 12.0, 8.0, 2.0, -0.4, 0.35
# snow3 / snow4_town: model textures
EAVE = (0.80, 0.45)              # the share of the original colour the first two texel rows at a roof's eave keep
EAVE_MIN = 0.75                  # ... only on textures used (almost) only at the eave
FOLIAGE_DUST = 0.45
CELL = 32.0


def params():
    return dict(version=VERSION, T_OPEN=T_OPEN, T_PATH=T_PATH, T_EARTH=T_EARTH, K=K, K_EARTH=K_EARTH, LO_EARTH=LO_EARTH,
                LO=LO, HI=HI, PATH=[PATH_BIAS, PATH_EDGE, PATH_SPREAD], EARTH=[EARTH_BIAS, EARTH_SPREAD, EARTH_BLUR],
                DUST_SHARE=DUST_SHARE, NOISE=[NOISE, NOISE_CELL], FILL=[FILL_FROM, FILL_TO, FILL_BIAS], MIN_BLOB=MIN_BLOB,
                EAVE=list(EAVE), EAVE_MIN=EAVE_MIN, FOLIAGE_DUST=FOLIAGE_DUST)


def seed_of(*key): return zlib.crc32(':'.join(str(k) for k in key).encode())


def lin(x, a, b): return clip((x - a) / (b - a), 0, 1)


_MIDS = [(E5[i] + E5[i + 1]) / 2 for i in range(31)]


def q5(v):
    """the nearest 5-bit level (snowcore.quant15: argmin of |v - level|, the lower one on a tie) as its 0-31 index"""
    i = bisect.bisect_left(_MIDS, v)
    if 0 < i < 32 and abs(v - _E5F[i - 1]) <= abs(v - _E5F[min(i, 31)]): return i - 1
    return min(i, 31)


# ================================================================================================ a texture
class Tex:
    """a 16-bit texture: w, h, its words, op (drawn: bit 15), R, G, B (the 8-bit levels the PNGs hold: word 0 black), L"""
    __slots__ = ('w', 'h', 'words', 'op', 'R', 'G', 'B', 'L', 'bpp')
    def __init__(self, w, h, words, bpp=2):
        self.w, self.h, self.words, self.bpp = w, h, list(words), bpp
        self.op = [bool(v & 0x8000) for v in self.words]
        self.R = [_E5F[v & 31] if v else 0.0 for v in self.words]
        self.G = [_E5F[v >> 5 & 31] if v else 0.0 for v in self.words]
        self.B = [_E5F[v >> 10 & 31] if v else 0.0 for v in self.words]
        self.L = [r * W0 + g * W1 + b * W2 for r, g, b in zip(self.R, self.G, self.B)]


def read_tex(path):
    w, h, px = png_read(path)
    return Tex(w, h, px)


def weights1(r, g, b, role):
    """snowcore.weights for one texel: (water, grass, the rest)"""
    ww = lin(b - max(r, g), 12, 30)
    if role == 'water': ww = max(ww, lin(min(r, g, b), 190, 215))
    gn = (g - max(r, b)) / max(g, 1)
    if role == 'rock': wg = lin(gn, 0.22, 0.35) * (1 - ww)
    else: wg = lin(gn, 0.08, 0.22) * (1 - ww)
    if role == 'bridge': wg = wg * 0
    return ww, wg, clip(1 - ww - wg, 0, 1)


def weights(R, G, B, role):
    ww, wg, wr = [], [], []
    for r, g, b in zip(R, G, B):
        a, c, d = weights1(r, g, b, role); ww.append(a); wg.append(c); wr.append(d)
    return ww, wg, wr


# ================================================================================================ image tools (numpy's order)
_KERN = {}


def gauss(sigma):
    if sigma not in _KERN:
        r = max(1, int(round(2.5 * sigma)))
        k = [math.exp(-(x * x) / (2 * sigma * sigma)) for x in range(-r, r + 1)]
        s = psum(k)
        _KERN[sigma] = ([v / s for v in k], r)
    return _KERN[sigma]


def conv1(a, w, h, k, r, axis):
    """snowcore4._conv1: reflect padding (edge when the side is r or shorter), sum of k[i] x the shifted copy in order"""
    out = [0.0] * (w * h)
    nk = len(k)
    if axis == 0:
        refl = h > r
        for x in range(w):
            col = [a[y * w + x] for y in range(h)]
            p = ([col[r - j] for j in range(r)] if refl else [col[0]] * r) + col + \
                ([col[h - 2 - j] for j in range(r)] if refl else [col[-1]] * r)
            for y in range(h):
                s = k[0] * p[y]
                for i in range(1, nk): s += k[i] * p[y + i]
                out[y * w + x] = s
    else:
        refl = w > r
        for y in range(h):
            row = a[y * w:(y + 1) * w]
            p = ([row[r - j] for j in range(r)] if refl else [row[0]] * r) + row + \
                ([row[w - 2 - j] for j in range(r)] if refl else [row[-1]] * r)
            for x in range(w):
                s = k[0] * p[x]
                for i in range(1, nk): s += k[i] * p[x + i]
                out[y * w + x] = s
    return out


_DEN = {}


def _den(wt, w, h, k, r, key=None):
    if key is not None and key in _DEN: return _DEN[key]
    d = conv1(conv1(wt, w, h, k, r, 0), w, h, k, r, 1)
    if key is not None:
        if len(_DEN) > 4096: _DEN.clear()
        _DEN[key] = d
    return d


def blur(v, wt, w, h, sigma, key=None):
    """snowcore4.blur: a normalised Gaussian over the weight wt (the drawn mask, or a material's weight)"""
    k, r = gauss(sigma)
    num = conv1(conv1([x * c if c > 0 else 0.0 for x, c in zip(v, wt)], w, h, k, r, 0), w, h, k, r, 1)
    den = _den(wt, w, h, k, r, None if key is None else (key, w, h, sigma))
    return [n_ / max(d, 1e-6) if d > 1e-6 else x for n_, d, x in zip(num, den, v)]


_K3 = [1 / 3, 1 / 3, 1 / 3]


def box3(v, opf, w, h, key=None):
    num = conv1(conv1([x if o else 0.0 for x, o in zip(v, opf)], w, h, _K3, 1, 0), w, h, _K3, 1, 1)
    den = _den(opf, w, h, _K3, 1, None if key is None else (key, w, h, 'box3'))
    return [n_ / max(d, 1e-6) if d > 1e-6 else x for n_, d, x in zip(num, den, v)]


def value_noise(h, w, seed, cell):
    rng = Rng(seed)
    gh, gw = h // cell + 3, w // cell + 3
    g = rng.uniform(-1, 1, gh * gw)
    oy, ox = rng.uniform(0, cell, 2)
    def axis(n, o):
        out = []
        for i in range(n):
            t = (i + o) / cell; t0 = math.floor(t); f = t - t0
            out.append((int(t0), f * f * (3 - 2 * f)))
        return out
    ys, xs = axis(h, oy), axis(w, ox)
    res = []
    for y0, fy in ys:
        for x0, fx in xs:
            a = g[y0 * gw + x0]; b = g[y0 * gw + x0 + 1]; c = g[(y0 + 1) * gw + x0]; d = g[(y0 + 1) * gw + x0 + 1]
            top = a * (1 - fx) + b * fx; bot = c * (1 - fx) + d * fx
            res.append(top * (1 - fy) + bot * fy)
    return res


def edge_fade(h, w, n=3):
    return [clip(min(min(y, h - 1 - y), min(x, w - 1 - x)) / n, 0, 1) for y in range(h) for x in range(w)]


def components(m, w, h):
    """4-connected components of a mask: (labels, sizes, touches the border)"""
    lab = [-1] * (w * h); sizes, edge = [], []
    for sy in range(h):
        for sx in range(w):
            i0 = sy * w + sx
            if not m[i0] or lab[i0] >= 0: continue
            k = len(sizes); st = [(sy, sx)]; lab[i0] = k; n = 0; e = False
            while st:
                y, x = st.pop(); n += 1
                if y in (0, h - 1) or x in (0, w - 1): e = True
                for yy, xx in ((y - 1, x), (y + 1, x), (y, x - 1), (y, x + 1)):
                    if 0 <= yy < h and 0 <= xx < w:
                        j = yy * w + xx
                        if m[j] and lab[j] < 0: lab[j] = k; st.append((yy, xx))
            sizes.append(n); edge.append(e)
    return lab, sizes, edge


def clean(H, op, w, h, min_blob=MIN_BLOB):
    """blobs of snow or of ground smaller than min_blob texels filled in (a blob on the border counts from 2 texels)"""
    H = list(H)
    for val in (True, False):
        m = [hh == val and o for hh, o in zip(H, op)]
        lab, sz, ed = components(m, w, h)
        small = {i for i, (s, e) in enumerate(zip(sz, ed)) if s < min_blob and not (e and s >= 2)}
        if small:
            for i in range(w * h):
                if m[i] and lab[i] in small: H[i] = not val
    return H


def clean_classes(ww, wg, wr, op, w, h):
    """a texel whose material differs from all but at most one of its (5 or more) drawn neighbours takes theirs"""
    cls = []
    for a, b, c in zip(ww, wg, wr):
        cls.append(0 if a >= b and a >= c else 1 if b >= c else 2)
    ww, wg, wr = list(ww), list(wg), list(wr)
    changed = 0
    for y in range(h):
        for x in range(w):
            i = y * w + x
            if not op[i]: continue
            nb = [cls[yy * w + xx] for yy in range(max(0, y - 1), min(h, y + 2)) for xx in range(max(0, x - 1), min(w, x + 2))
                  if (yy, xx) != (y, x) and op[yy * w + xx]]
            if len(nb) < 5: continue
            if sum(1 for c in nb if c == cls[i]) <= 1:
                cnt = [nb.count(0), nb.count(1), nb.count(2)]
                maj = cnt.index(max(cnt))
                ww[i] = wg[i] = wr[i] = 0.0
                (ww, wg, wr)[maj][i] = 1.0
                changed += 1
    return ww, wg, wr, changed


def finish_mask(score, op, w, h, never, key=None):
    H = [s > 0 and o and not nv for s, o, nv in zip(score, op, never)]
    H = clean(H, op, w, h)
    H = [hh and not nv for hh, nv in zip(H, never)]
    opf = [1.0 if o else 0.0 for o in op]
    bx = box3([1.0 if hh else 0.0 for hh in H], opf, w, h, key)
    c = [0.4 * (1.0 if hh else 0.0) + 0.6 * b for hh, b in zip(H, bx)]
    c = [0.0 if nv else v for nv, v in zip(never, c)]
    return [v if o else 0.0 for v, o in zip(c, op)], H


def ramp_colour(ramp, L, lo=LO, hi=HI):
    """snowcore4.ramp_colour: L clipped to lo..hi, the ramp read between its two nearest levels"""
    L = clip(clip(L, lo, hi), 0, 255)
    i = int(math.floor(L)); j = min(i + 1, 255); f = L - i
    a, b = ramp[i], ramp[j]
    return (a[0] * (1 - f) + b[0] * f, a[1] * (1 - f) + b[1] * f, a[2] * (1 - f) + b[2] * f)


def quantise(t, R, G, B):
    """drawn texels: the nearest 5-bit colour with bit 15; the others as they were"""
    out = []
    for o, word, r, g, b in zip(t.op, t.words, R, G, B):
        if not o: out.append(word); continue
        out.append(0x8000 | q5(clip(b, 0, 255)) << 10 | q5(clip(g, 0, 255)) << 5 | q5(clip(r, 0, 255)))
    return out


# ================================================================================================ the conversion of a ground texture
def convert(t, role, ref, ramp, seed, fill=0.0, broad=False, grass=False):
    """a ground texture (a surface tile's, a frame of one, or a model's ground texture) -> (words, info): snowcore4.convert.
    ref: the map's reference brightness per material; fill: 0-1, the share of the map's cells it fills; broad: a 'road'
    texture inside a broad dirt area (snowed as earth). grass=False (SNW9): the grass part gets no snow"""
    w, h, n = t.w, t.h, t.w * t.h
    op, L, R, G, B = t.op, t.L, t.R, t.G, t.B
    wrole = 'bridge' if role in ('wood', 'paving', 'crate') else role
    ww, wg, wr = weights(R, G, B, wrole)
    ww, wg, wr, changed = clean_classes(ww, wg, wr, op, w, h)
    opf = [1.0 if o else 0.0 for o in op]
    okey = ('op', bytes(op))
    Lb = blur(L, opf, w, h, BLUR, okey)
    Lr = blur(L, opf, w, h, 0.6, okey)
    vn = value_noise(h, w, seed, NOISE_CELL); ef = edge_fade(h, w)
    nz = [a * b * NOISE * (1 - fill) for a, b in zip(vn, ef)]
    Lop = [v for v, o in zip(L, op) if o]
    mL = float(pmean(Lop)) if Lop else 0.0
    g_glob = ref.get('green', mL)
    if grass and role in ('grass', 'road', 'hill', 'sand'):
        gw = [c if o else 0.0 for c, o in zip(wg, op)]
        Lmg = blur(L, gw, w, h, BLUR_MASK); Lrg = blur(L, gw, w, h, 0.6)
        light = [(v - (g_glob - LIGHT_BELOW)) / 6.0 for v in Lmg]
        dark_w = [c * (1.0 if v <= g_glob - LIGHT_BELOW else 0.0) for c, v in zip(wg, Lmg)]
        if 'green_dark' in ref: dmean = ref['green_dark']
        else:
            m_ = psum([d for d, o in zip(dark_w, op) if o])
            dmean = float(psum([d * v for d, v, o in zip(dark_w, Lrg, op) if o]) / m_) if m_ > 1e-6 else g_glob
        dark = [(v - (dmean - DARK_SHIFT)) / 6.0 + 0.5 * z for v, z in zip(Lrg, nz)]
        s_g = [max(a, b) for a, b in zip(light, dark)]
    elif grass:
        s_g = [3.0] * n
    else:
        s_g = [-10.0] * n                            # SNW9: no snow on grass
    if role == 'road' and not broad:
        r_glob, T_r = ref.get('road', mL), T_PATH
        bw = blur(wr, opf, w, h, BLUR_MASK, okey)
        s_r = [PATH_BIAS + PATH_EDGE * (1 - b) + (v - r_glob) / PATH_SPREAD for b, v in zip(bw, Lr)]
    elif role in ('grass', 'road', 'hill', 'sand'):
        own = ref.get(role if role in ('hill', 'sand') else 'road', mL)
        r_glob, T_r = (own if role == 'hill' else ref.get('earth', own)), T_EARTH
        be = blur(L, opf, w, h, EARTH_BLUR, okey)
        c0 = EARTH_BIAS + FILL_BIAS * fill
        s_r = [c0 + (v - r_glob) / EARTH_SPREAD + 0.5 * z for v, z in zip(be, nz)]
    else:
        r_glob, T_r = mL, T_OPEN
        s_r = [-10.0] * n
    score = [-10.0 if a > 0.5 else (sg if g_ >= r_ else sr) for a, g_, r_, sg, sr in zip(ww, wg, wr, s_g, s_r)]
    never = [a > 0.5 for a in ww]
    c, H = finish_mask(score, op, w, h, never, okey)
    c = [v * (1 - a) for v, a in zip(c, ww)]
    earthy = role in ('grass', 'hill', 'sand') or (role == 'road' and broad)
    oR, oG, oB, dust = [], [], [], []
    dshare = DUST_SHARE.get(role)
    for i in range(n):
        lb = Lb[i]
        if earthy:
            ls = wg[i] * clip(T_OPEN + K * (lb - g_glob), LO, HI) + (wr[i] + ww[i]) * (T_r + K_EARTH * (lb - r_glob))
            sr, sg, sb = ramp_colour(ramp, ls, LO_EARTH)
        else:
            ls = wg[i] * (T_OPEN + K * (lb - g_glob)) + (wr[i] + ww[i]) * (T_r + K * (lb - r_glob))
            sr, sg, sb = ramp_colour(ramp, ls)
        ci = c[i]
        r, g, b = R[i], G[i], B[i]
        orr = r * (1 - ci) + sr * ci; og = g * (1 - ci) + sg * ci; ob = b * (1 - ci) + sb * ci
        if dshare is not None:
            share = clip(dshare + DUST_SLOPE * (L[i] - mL), 0.1, 0.8)
            dr, dg, db = ramp_colour(ramp, T_OPEN + K * (lb - mL))
            m_ = wr[i] * (1 - ci)
            orr = orr + m_ * ((r * (1 - share) + dr * share) - r)
            og = og + m_ * ((g * (1 - share) + dg * share) - g)
            ob = ob + m_ * ((b * (1 - share) + db * share) - b)
            dust.append(share * wr[i] * (1 - ci))
        else:
            dust.append(0.0)
        oR.append(orr); oG.append(og); oB.append(ob)
    words = quantise(t, oR, oG, oB)
    sel = [i for i in range(n) if op[i]]
    nn = max(len(sel), 1)
    sw = lambda v: psum([v[i] for i in sel])
    info = dict(cover=float(pmean([c[i] for i in sel])) if sel else 0.0,
                cover_green=float(psum([c[i] * wg[i] for i in sel]) / max(sw(wg), 1e-9)),
                cover_rest=float(psum([c[i] * wr[i] for i in sel]) / max(sw(wr), 1e-9)),
                green=float(sw(wg) / nn), rest=float(sw(wr) / nn), water=float(sw(ww) / nn),
                transparent=float(1 - len(sel) / n), isolated_fixed=changed, fill=round(float(fill), 3),
                dust=float(pmean([dust[i] for i in sel])) if sel else 0.0)
    return words, info


def roof(t, ramp, keep=None):
    """snow3 / snow4_town: snow over the whole texture, its shading kept (T_OPEN + K x (texel - the texture's mean));
    keep: per texel the share of the original colour kept (the eave rows)"""
    Lop = [v for v, o in zip(t.L, t.op) if o]
    mL = pmean(Lop) if Lop else 0
    oR, oG, oB = [], [], []
    for i, v in enumerate(t.L):
        sr, sg, sb = ramp_colour(ramp, T_OPEN + K * (v - mL))
        if keep is not None:
            kk = keep[i]
            sr = sr * (1 - kk) + t.R[i] * kk; sg = sg * (1 - kk) + t.G[i] * kk; sb = sb * (1 - kk) + t.B[i] * kk
        oR.append(sr); oG.append(sg); oB.append(sb)
    return quantise(t, oR, oG, oB)


def dust_all(t, ramp, base=FOLIAGE_DUST):
    """snow3 / snow4_town foliage: every drawn texel dusted (45 % + 1.5 % a level above the texture's mean, 10-80 %)"""
    Lop = [v for v, o in zip(t.L, t.op) if o]
    mL = pmean(Lop) if Lop else 0
    oR, oG, oB = [], [], []
    for i, v in enumerate(t.L):
        sr, sg, sb = ramp_colour(ramp, T_OPEN + K * (v - mL))
        s = clip(base + DUST_SLOPE * (v - mL), 0.1, 0.8)
        oR.append(t.R[i] * (1 - s) + sr * s); oG.append(t.G[i] * (1 - s) + sg * s); oB.append(t.B[i] * (1 - s) + sb * s)
    return quantise(t, oR, oG, oB)


def eave_keep(w, h, edge):
    keep = [0.0] * (w * h)
    for r, s in enumerate(EAVE):
        for y in range(h):
            for x in range(w):
                if (edge == 0 and x == r) or (edge == 1 and x == w - 1 - r) or (edge == 2 and y == r) or \
                   (edge == 3 and y == h - 1 - r):
                    keep[y * w + x] = s
    return keep


def palette(pal, cnt, ref, ramp, grass=False):
    """the ground plane's 256 colours -> snow colours (snowcore4.palette: a soft share per colour, the earth about 30 %
    snow at the paths' brightness, more on lighter earth; water kept). grass=False (SNW9): grass colours keep theirs.
    -> (RGB floats per entry, share per entry, info)"""
    out, share = [], []
    num = dict(c=0.0, cg=0.0, wg=0.0, cr=0.0, wr=0.0)
    tot = psum(cnt) or 1
    sh = lambda s: clip(0.5 + s / PLANE_SOFT, 0, 1)
    for (r, g, b), k in zip(pal, cnt):
        L = r * W0 + g * W1 + b * W2
        ww, wg, wr = weights1(r, g, b, 'grass')
        s_g = PLANE_GREEN + (L - (ref['green'] - PLANE_BELOW)) / PLANE_SPREAD
        s_r = PLANE_PATH + (L - ref['road']) / PATH_SPREAD
        c = ((wg * sh(s_g) if grass else wg * 0.0) + wr * sh(s_r)) * (1 - ww)
        ls = wg * (T_OPEN + K_PLANE * (L - ref['green'])) + (wr + ww) * (T_PATH + K_PLANE * (L - ref['road']))
        sr, sg, sb = ramp_colour(ramp, ls)
        out.append((r * (1 - c) + sr * c, g * (1 - c) + sg * c, b * (1 - c) + sb * c)); share.append(c)
        wt = k / tot
        num['c'] += c * wt; num['cg'] += c * wg * wt; num['wg'] += wg * wt; num['cr'] += c * wr * wt; num['wr'] += wr * wt
    info = dict(cover=num['c'], cover_green=num['cg'] / max(num['wg'], 1e-9), cover_path=num['cr'] / max(num['wr'], 1e-9))
    return out, share, info


# ================================================================================================ a map, read from its file
def primary_chunks(tag, flags):
    """the texture chunks the surface tiles' ids name: 6-10; on S1 with header flag 0x0080 (Z_AS) 6-9 (chunk 10 holds the
    Titan model's own textures)"""
    return range(6, 10) if tag == 'S1' and flags & 0x0080 else range(6, 11)


class MapFiles:
    """one map read with the map writer's reader (tools/data/mpd.py read_map) into a scratch folder: its cells, tiles,
    textures, frames, planes and models (glTF), and the manifest that writes it back"""
    def __init__(self, tag, name, b, scratch):
        self.tag, self.name, self.base, self.b = tag, name, name[:-4], b
        self.root = os.path.join(scratch, tag, 'maps')
        self.dir = os.path.join(self.root, self.base)
        if os.path.isdir(self.dir): shutil.rmtree(self.dir)
        os.makedirs(self.root, exist_ok=True)
        st = collections.Counter(); st['notes'] = []; rows = []
        self.man = mpd.read_map(tag, name, b, self.root, st, rows)
        self.settings = rows[0] if rows else None
        self.flags = int(self.settings['flags'], 16) if self.settings else 0
        self.prim = primary_chunks(tag, self.flags)
        self._tex = None
    def remove(self):
        shutil.rmtree(self.dir, ignore_errors=True)
    def tex_files(self):
        """{(chunk, id): file name} of every texture PNG"""
        out = {}
        p = os.path.join(self.dir, 'textures')
        if os.path.isdir(p):
            for f in os.listdir(p):
                m = re.match(r'(\d+)_(\d+)\.png$', f)
                if m: out[(int(m[1]), int(m[2]))] = f
        return out
    def chunk_bpp(self):
        """{(chunk, id): bytes a pixel} from the manifest"""
        out = {}
        for k, e in enumerate(self.man.get('chunks', [])):
            if e.get('kind') == 'textures':
                for tid, w, h, bpp in e['textures']: out[(k, tid)] = bpp
        return out
    def surface(self):
        """snowcore.load_map: the primary textures {id: (file, Tex)}, 8-bit ids, use per id (tiles), terrain per id"""
        if self._tex is None:
            files, bpp = self.tex_files(), self.chunk_bpp()
            tex, pal8 = {}, set()
            for (c, k), f in sorted(files.items(), key=lambda kv: kv[1]):
                if c not in self.prim: continue
                if bpp.get((c, k)) == 1: pal8.add(k); continue
                tex[k] = (f, read_tex(os.path.join(self.dir, 'textures', f)))
            use = collections.Counter(); ter = collections.defaultdict(collections.Counter)
            cp, tp = os.path.join(self.dir, 'cells.csv'), os.path.join(self.dir, 'tiles.csv')
            if os.path.exists(cp) and os.path.exists(tp):
                cells = {(r['x'], r['z']): r for r in csv.DictReader(open(cp, encoding='utf-8'))}
                for r in csv.DictReader(open(tp, encoding='utf-8')):
                    k = int(r['texture'])
                    if k == 255: continue
                    c = cells[(r['x'], r['z'])]
                    use[k] += 1
                    if c['terrain'] != '0': ter[k][c['terrain_name']] += 1
            self._tex = (tex, use, ter, pal8)
        return self._tex
    def frames(self):
        """[(frame number, texture id, w, h, bpp)] from the manifest (chunk 3 and the animation table)"""
        fr = [c for c in self.man.get('chunks', []) if c.get('kind') == 'frames']
        if not fr or 'anims' not in self.man: return []
        at_tex = {}
        for a in self.man['anims']['table']:
            for off, _ in a['frames']: at_tex.setdefault(off, a['tex'])
        return [(n, at_tex.get(f['at']), f['w'], f['h'], f['bpp']) for n, f in enumerate(fr[0]['frames'])]
    def frame(self, n): return read_tex(os.path.join(self.dir, 'frames', f'{n:03d}.png'))
    def cells_tiles(self):
        cp, tp = os.path.join(self.dir, 'cells.csv'), os.path.join(self.dir, 'tiles.csv')
        cells = {(int(r['x']), int(r['z'])): r for r in csv.DictReader(open(cp, encoding='utf-8'))}
        tiles = {(int(r['x']), int(r['z'])): int(r['texture']) for r in csv.DictReader(open(tp, encoding='utf-8'))}
        return cells, tiles
    def plane(self):
        """the ground plane (view.Scene.plane): (palette [(r, g, b)] x 256, pixel count per palette index over the plane's
        picture as its tile maps lay it out), or None"""
        pp = os.path.join(self.dir, 'planes')
        if not os.path.exists(os.path.join(pp, '14.png')): return None
        ims = [pngio.read(os.path.join(pp, f'{c}.png')) for c in (14, 15) if os.path.exists(os.path.join(pp, f'{c}.png'))]
        pal = [tuple(c) for c in ims[0][3]][:256]
        pal += [(0, 0, 0)] * (256 - len(pal))
        maps = []
        for c in (16, 19):
            f = os.path.join(pp, f'tilemap_{c:02d}.csv')
            if os.path.exists(f):
                rows = list(csv.reader(open(f, encoding='utf-8')))[1:]
                maps += [[int(x) for x in r] for r in rows]
        cnt = [0] * 256
        if not maps:
            for W_, H_, px, _ in ims:
                for v in px: cnt[v] += 1
            return pal, cnt
        hist = []                                                  # per 8 x 8 tile: its index histogram
        for W_, H_, px, _ in ims:
            rows = H_ // 8
            for r in range(rows):
                for c in range(64):
                    hh = collections.Counter()
                    for y in range(8):
                        o = (r * 8 + y) * W_ + c * 8
                        hh.update(px[o:o + 8])
                    hist.append(hh)
        for row in maps:
            for v in row:
                if v < len(hist):
                    for i, k in hist[v].items(): cnt[i] += k
        return pal, cnt
    def plane_palette_owner(self):
        """the plane chunks that carry the ground palette (pal1)"""
        return [k for k, e in enumerate(self.man.get('chunks', [])) if e.get('kind') == 'plane' and e.get('palette') == 'pal1']


# ------------------------------------------------------------------------------------------------ the models (glTF)
_CT = {5120: ('b', 1), 5121: ('B', 1), 5122: ('h', 2), 5123: ('H', 2), 5125: ('I', 4), 5126: ('f', 4)}
_NC = {'SCALAR': 1, 'VEC2': 2, 'VEC3': 3, 'VEC4': 4, 'MAT4': 16}


def _accessor(g, binary, i):
    a = g['accessors'][i]; bv = g['bufferViews'][a['bufferView']]
    fmt, sz = _CT[a['componentType']]; n = _NC[a['type']]
    off = bv.get('byteOffset', 0) + a.get('byteOffset', 0)
    stride = bv.get('byteStride', 0) or sz * n
    return [struct.unpack_from('<' + fmt * n, binary, off + k * stride) for k in range(a['count'])]


def _mat_mul(A, B):
    return [[sum(A[i][k] * B[k][j] for k in range(4)) for j in range(4)] for i in range(4)]


def _node_matrix(nd):
    if 'matrix' in nd:
        m = nd['matrix']; return [[m[c * 4 + r] for c in range(4)] for r in range(4)]
    t = nd.get('translation', [0, 0, 0]); s = nd.get('scale', [1, 1, 1])
    x, y, z, w = nd.get('rotation', [0, 0, 0, 1])
    Rm = [[1 - 2 * (y * y + z * z), 2 * (x * y - z * w), 2 * (x * z + y * w)],
          [2 * (x * y + z * w), 1 - 2 * (x * x + z * z), 2 * (y * z - x * w)],
          [2 * (x * z - y * w), 2 * (y * z + x * w), 1 - 2 * (x * x + y * y)]]
    return [[Rm[r][0] * s[0], Rm[r][1] * s[1], Rm[r][2] * s[2], t[r]] for r in range(3)] + [[0, 0, 0, 1]]


def _apply(M, p):
    x, y, z = p
    return (M[0][0] * x + M[0][1] * y + M[0][2] * z + M[0][3], M[1][0] * x + M[1][1] * y + M[1][2] * z + M[1][3],
            M[2][0] * x + M[2][1] * y + M[2][2] * z + M[2][3])


class Models:
    """the map's placed models from its glTF: per instance the world matrix and its textured triangles
    (texture key, 3 world points, 3 uv); texture key 'p:<id>' (chunks 6-10), 'c21:<id>', 'c10:<id>'"""
    def __init__(self, mf):
        self.inst, self.ground = [], None
        gp = os.path.join(mf.dir, mf.base + '.gltf')
        if not os.path.exists(gp): return
        g = json.load(open(gp, encoding='utf-8'))
        binary = open(os.path.join(mf.dir, g['buffers'][0]['uri']), 'rb').read()
        parent = {}
        for i, nd in enumerate(g['nodes']):
            for c in nd.get('children', []): parent[c] = i
        def world(i):
            M = _node_matrix(g['nodes'][i])
            while i in parent: i = parent[i]; M = _mat_mul(_node_matrix(g['nodes'][i]), M)
            return M
        for i, nd in enumerate(g['nodes']):
            if 'mesh' not in nd: continue
            mesh = g['meshes'][nd['mesh']]
            if mesh['name'].startswith('surface'):
                M = world(i)
                P = [_apply(M, p) for pr in mesh['primitives'] for p in _accessor(g, binary, pr['attributes']['POSITION'])]
                G = [[None] * 65 for _ in range(65)]
                for x, y, z in P:
                    gx = int(clip(round(x / CELL), 0, 64)); gz = int(clip(round(-z / CELL), 0, 64))
                    if G[gz][gx] is None or not (G[gz][gx] >= y): G[gz][gx] = y
                lo = min(v for r in G for v in r if v is not None)
                self.ground = [[lo if v is None else v for v in r] for r in G]
                continue
            if not mesh['name'].startswith('chunk'): continue
            M = world(i)
            tris = []
            for pr in mesh['primitives']:
                if 'material' not in pr: continue
                mn = g['materials'][pr['material']]['name']
                mm = re.match(r'texture (\d+)( two-sided)?( \((c\d+)\))?$', mn)
                if not mm: continue
                key = f'{mm[4]}:{mm[1]}' if mm[4] else f'p:{mm[1]}'
                P = [_apply(M, p) for p in _accessor(g, binary, pr['attributes']['POSITION'])]
                UV = _accessor(g, binary, pr['attributes']['TEXCOORD_0']) if 'TEXCOORD_0' in pr['attributes'] else [(0, 0)] * len(P)
                idx = [v[0] for v in _accessor(g, binary, pr['indices'])] if 'indices' in pr else list(range(len(P)))
                for k in range(0, len(idx) - 2, 3):
                    a, b, c = idx[k], idx[k + 1], idx[k + 2]
                    tris.append((key, (P[a], P[b], P[c]), (UV[a], UV[b], UV[c])))
            self.inst.append(tris)

    def inventory(self, tex_of):
        """snow2 models_inv.inventory: per texture key its faces' shares (up-facing, standing, sloped), height above the
        ground in cells, area in cells, and from the texture its mean colour, green share, see-through share; its class"""
        acc = collections.defaultdict(lambda: [0.0] * 5)
        tris = [t for inst in self.inst for t in inst]
        if not tris: return {}
        geo = []
        for key, (A, B, C), _ in tris:
            u = (B[0] - A[0], B[1] - A[1], B[2] - A[2]); v = (C[0] - A[0], C[1] - A[1], C[2] - A[2])
            nrm = (u[1] * v[2] - u[2] * v[1], u[2] * v[0] - u[0] * v[2], u[0] * v[1] - u[1] * v[0])
            ln = math.sqrt(nrm[0] ** 2 + nrm[1] ** 2 + nrm[2] ** 2)
            geo.append((key, ln / 2, abs(nrm[1]) / max(ln, 1e-9), tuple((A[j] + B[j] + C[j]) / 3 for j in range(3)),
                        tuple(min(A[j], B[j], C[j]) for j in range(3)), tuple(max(A[j], B[j], C[j]) for j in range(3))))
        ground = self.ground
        if ground is None:                       # no surface tiles: the lowest up-facing model face within 2 cells
            G = [[math.inf] * 65 for _ in range(65)]
            for key, area, ny, cen, lo, hi in geo:
                if ny < 0.7: continue
                x0, x1 = int(clip(math.ceil(lo[0] / CELL), 0, 64)), int(clip(math.floor(hi[0] / CELL), 0, 64))
                z0, z1 = int(clip(math.ceil(-hi[2] / CELL), 0, 64)), int(clip(math.floor(-lo[2] / CELL), 0, 64))
                if x1 < x0: x0 = x1 = int(clip(round(cen[0] / CELL), 0, 64))
                if z1 < z0: z0 = z1 = int(clip(round(-cen[2] / CELL), 0, 64))
                for zz in range(z0, z1 + 1):
                    row = G[zz]
                    for xx in range(x0, x1 + 1):
                        if cen[1] < row[xx]: row[xx] = cen[1]
            fin = [v for r in G for v in r if v != math.inf]
            if fin:
                lo_all = min(fin)
                ground = [[min((G[zz][xx] for zz in range(max(0, z - 2), min(65, z + 3)) for xx in range(max(0, x - 2), min(65, x + 3))),
                               default=math.inf) for x in range(65)] for z in range(65)]
                ground = [[lo_all if v == math.inf else v for v in r] for r in ground]
        base = min(min(A[1], B[1], C[1]) for _, (A, B, C), _ in tris)
        for key, area, ny, cen, lo, hi in geo:
            if ground is not None:
                gx = int(clip(round(cen[0] / CELL), 0, 64)); gz = int(clip(round(-cen[2] / CELL), 0, 64))
                hgt = (cen[1] - ground[gz][gx]) / CELL
            else:
                hgt = (cen[1] - base) / CELL
            a = acc[key]
            a[0] += area; a[1] += area * (ny >= 0.7); a[2] += area * (ny < 0.3); a[3] += area * (ny >= 0.3); a[4] += area * hgt
        out = {}
        for key, v in acc.items():
            a = max(v[0], 1e-9)
            s = dict(up=round(v[1] / a, 3), standing=round(v[2] / a, 3), up_or_sloped=round(v[3] / a, 3),
                     height=round(v[4] / a, 2), area_cells=round(v[0] / CELL / CELL, 2))
            t = tex_of(key)
            if t is not None:
                sel = [i for i, o in enumerate(t.words) if o & 0x8000]
                if sel:
                    m = [pmean([t.R[i] for i in sel]), pmean([t.G[i] for i in sel]), pmean([t.B[i] for i in sel])]
                    s.update(rgb=[round(x) for x in m], green=round((m[1] - max(m[0], m[2])) / max(m[1], 1), 3),
                             seethrough=round(1 - len(sel) / len(t.words), 3))
                else: s.update(rgb=[0, 0, 0], green=0.0, seethrough=1.0)
            else: s.update(rgb=None, green=0.0, seethrough=0.0)
            s['class'] = classify(s)
            out[key] = s
        return out

    def eave_edges(self, keys):
        """snow3.eave_edges: per roof texture (the texture edge at the eave by its sloped faces' uphill direction, the
        share of its faces at the eave: within 2 units of the instance's lowest roof point)"""
        votes = {k: [0.0] * 4 for k in keys}; n_sl = {k: 0 for k in keys}; n_ev = {k: 0 for k in keys}
        for inst in self.inst:
            per = [(k, P, UV) for k, P, UV in inst if k in votes]
            if not per: continue
            ymin = min(min(p[1] for p in P) for _, P, _ in per)
            for k, P, UV in per:
                ys = [p[1] for p in P]; lo, hi = min(ys), max(ys)
                n_sl[k] += 1
                if hi - lo < 1: continue
                n_ev[k] += abs(lo - ymin) < 2
                ab = _solve_uv(UV, ys)
                if ab is None: continue
                a, b = ab
                u = [P[1][j] - P[0][j] for j in range(3)]; v = [P[2][j] - P[0][j] for j in range(3)]
                cr = (u[1] * v[2] - u[2] * v[1], u[2] * v[0] - u[0] * v[2], u[0] * v[1] - u[1] * v[0])
                area = math.sqrt(sum(x * x for x in cr)) / 2
                if abs(a) >= abs(b): votes[k][0 if a > 0 else 1] += area
                else: votes[k][2 if b > 0 else 3] += area
        return {k: ((v.index(max(v)) if sum(v) else None), (n_ev[k] / n_sl[k] if n_sl[k] else 0.0)) for k, v in votes.items()}


def _solve_uv(UV, ys):
    """the plane y = a u + b v + c through the triangle's three points (None when its uv are degenerate)"""
    (u0, v0), (u1, v1), (u2, v2) = UV
    det = u0 * (v1 - v2) - v0 * (u1 - u2) + (u1 * v2 - u2 * v1)
    if abs(det) < 1e-9: return None
    y0, y1, y2 = ys
    a = (y0 * (v1 - v2) - v0 * (y1 - y2) + (y1 * v2 - y2 * v1)) / det
    b = (u0 * (y1 - y2) - y0 * (u1 - u2) + (u1 * y2 - u2 * y1)) / det
    return a, b


def classify(s):
    """snow2 models_inv.classify (a rough guide; hand classes override it)"""
    if s['up'] >= 0.6 and s['height'] < 1.0: return 'ground'
    if (s['green'] >= 0.08 and s['seethrough'] >= 0.05) or s['green'] >= 0.25: return 'foliage'
    if s['up_or_sloped'] >= 0.6 and s['height'] >= 1.0: return 'roof'
    if s['standing'] >= 0.6: return 'wall'
    return 'other'


# ================================================================================================ the map's roles and references
def refs(tex, use, role):
    """snowcore.refs: the reference brightness of each material over the map's tile texels, weighted by cell use"""
    acc = collections.OrderedDict()
    def add(key, a, b):
        v = acc.setdefault(key, [0.0, 0.0]); v[0] += a; v[1] += b
    for k, n in use.items():
        if k not in tex or role.get(k) == 'keep': continue
        t = tex[k][1]
        sel = [i for i, o in enumerate(t.op) if o]
        if not sel: continue
        R = [t.R[i] for i in sel]; G = [t.G[i] for i in sel]; B = [t.B[i] for i in sel]; L = [t.L[i] for i in sel]
        ww, wg, wr = weights(R, G, B, role[k])
        wn = n / len(L)
        add('green', psum([a * b for a, b in zip(wg, L)]) * wn, psum(wg) * wn)
        add({'grass': 'road', 'road': 'road'}.get(role[k], role[k]), psum([a * b for a, b in zip(wr, L)]) * wn, psum(wr) * wn)
    return {k: v[0] / v[1] for k, v in acc.items() if v[1] > 0}


def earth_ref(tex, use, role):
    s = n = 0.0
    for k, c in use.items():
        if k not in tex or role.get(k) not in ('grass', 'road', 'sand'): continue
        t = tex[k][1]
        sel = [i for i, o in enumerate(t.op) if o]
        if not sel: continue
        R = [t.R[i] for i in sel]; G = [t.G[i] for i in sel]; B = [t.B[i] for i in sel]
        ww, wg, wr = weights(R, G, B, role[k])
        wn = c / len(sel)
        s += psum([a * t.L[i] for a, i in zip(wr, sel)]) * wn; n += psum(wr) * wn
    return s / n if n else None


def dark_ref(tex, use, role, g_glob):
    s = n = 0.0
    for k, c in use.items():
        if k not in tex or role.get(k) not in ('grass', 'road', 'hill', 'sand'): continue
        t = tex[k][1]
        if not any(t.op): continue
        ww, wg, wr = weights(t.R, t.G, t.B, role[k])
        gw = [g if o else 0.0 for g, o in zip(wg, t.op)]
        Lm = blur(t.L, gw, t.w, t.h, BLUR_MASK); Lr = blur(t.L, gw, t.w, t.h, 0.6)
        d = [g * (1.0 if m <= g_glob - LIGHT_BELOW else 0.0) * (1.0 if o else 0.0) for g, m, o in zip(wg, Lm, t.op)]
        wn = c / sum(t.op)
        s += psum([a * b for a, b in zip(d, Lr)]) * wn; n += psum(d) * wn
    return s / n if n else None


def road_width(mf, role):
    """per 'road' texture: (the share of its cells in a broad area of bare ground, broad?) (snow4.road_width)"""
    cells, tiles = mf.cells_tiles()
    dirt = {xz for xz, k in tiles.items() if k != 255 and (role.get(k) in ('road', 'sand') or
                                                           cells[xz]['terrain_name'] in ('dirt', 'desert', 'sand'))}
    inner = {(x, z) for (x, z) in dirt if all((x + dx, z + dz) in dirt for dx in (-1, 0, 1) for dz in (-1, 0, 1))}
    acc = {}
    for (x, z), k in tiles.items():
        if role.get(k) != 'road': continue
        b = any((x + dx, z + dz) in inner for dx in range(-2, 3) for dz in range(-2, 3))
        a = acc.setdefault(k, [0, 0]); a[0] += b; a[1] += 1
    return {k: (round(n / c, 2), n / c >= 0.5) for k, (n, c) in acc.items()}


def model_is_ground(k, cells, minv):
    s = minv.get(f'p:{k}')
    if not s: return False, 'no model faces found'
    up = s['area_cells'] * s['up']; side = s['area_cells'] - up
    return side <= 0.1 * (cells + up), (f"model faces {s['area_cells']:.1f} cells, {s['up'] * 100:.0f} % up-facing, "
                                        f"{s['height']:.1f} cells above the ground")


def roles_of(use, ter, tex, hand, shared, pal8, minv):
    """snowcore.roles: hand roles first; a texture a model also uses is kept unless those faces are ground; 8-bit kept;
    the terrain of the cells using it; no-entry cells only: by its colours"""
    out, why, pre = {}, {}, {}
    for k in use:
        if str(k) in hand:
            out[k] = hand[str(k)]['role']; why[k] = 'hand: ' + hand[str(k)]['reason']; continue
        if k in shared:
            ok, how = model_is_ground(k, use[k], minv)
            if not ok:
                out[k] = 'keep'; why[k] = 'also on a model, not ground (' + how + ')'; continue
            pre[k] = 'also on a model, ground faces (' + how + '); '
        if k in pal8:
            out[k] = 'keep'; why[k] = '8-bit texture (palette): not a surface colour format'; continue
        if ter[k]:
            out[k] = TERRAIN_ROLE.get(ter[k].most_common(1)[0][0], 'grass')
            why[k] = pre.get(k, '') + 'terrain ' + ter[k].most_common(1)[0][0]; continue
        if k not in tex: out[k] = 'keep'; why[k] = 'missing'; continue
        t = tex[k][1]
        sel = [i for i, o in enumerate(t.op) if o]
        R = [t.R[i] for i in sel]; G = [t.G[i] for i in sel]; B = [t.B[i] for i in sel]
        ww, wg, wr = weights(R, G, B, 'water')
        sat = pmean([(max(r, g, b) - min(r, g, b)) / max(max(r, g, b), 1) for r, g, b in zip(R, G, B)]) if sel else 0.0
        out[k] = 'grass' if not sel else 'water' if pmean(ww) >= 0.05 else 'rock' if sat < 0.15 else 'grass'
        why[k] = pre.get(k, '') + 'no-entry cells only: by its colours'
    return out, why


def town_refs(plane, ground):
    """snow3.town_refs: the reference brightness of grass and earth over the plane's pixels (the map area, 64 x 64) and
    the ground model textures of role grass or road by their up-facing area. plane: (palette rows used, counts)"""
    acc = {'green': [0.0, 0.0], 'road': [0.0, 0.0]}
    def add(rgb, role, area, wts=None):
        L = [r * W0 + g * W1 + b * W2 for r, g, b in rgb]
        ww, wg, wr = weights([c[0] for c in rgb], [c[1] for c in rgb], [c[2] for c in rgb], role)
        if wts is None: nn = [area / len(L)] * len(L)
        else:
            s = psum(wts); nn = [area * x / s for x in wts]
        acc['green'][0] += psum([a * b * c for a, b, c in zip(wg, L, nn)]); acc['green'][1] += psum([a * c for a, c in zip(wg, nn)])
        acc['road'][0] += psum([a * b * c for a, b, c in zip(wr, L, nn)]); acc['road'][1] += psum([a * c for a, c in zip(wr, nn)])
    if plane is not None and plane[0]:
        add(plane[0], 'grass', 64 * 64, plane[1])
    for t, role, area in ground:
        sel = [i for i, o in enumerate(t.op) if o]
        if sel: add([(t.R[i], t.G[i], t.B[i]) for i in sel], role, area)
    return {k: v[0] / v[1] for k, v in acc.items() if v[1] > 0}


# ================================================================================================ the ramp (from Scenario 3)
def _is_snow(r, g, b):
    return (r * W0 + g * W1 + b * W2) > 140 and b >= r + 4 and (max(r, g, b) - min(r, g, b)) < 60


def make_ramp(s3_disc, scratch):
    """snow4 ramp4.build: the colour of Scenario 3's white snow by brightness (LEMON's open snow 10-13, the snow texels of
    its path textures 33-59, LEMONC's ground plane's snow pixels; each source weighs the same), its chroma smoothed over
    +-10 levels and held at the ends; rounded to 2 decimals as ramp4.json. -> 256 (r, g, b)"""
    src = []
    mf = MapFiles('S3', 'LEMON.MPD', s3_disc.read('LEMON.MPD'), scratch)
    try:
        tex, use, ter, pal8 = mf.surface()
        def texels(k):
            t = tex[k][1]
            return [(t.R[i], t.G[i], t.B[i]) for i, o in enumerate(t.op) if o]
        src.append((sum((texels(k) for k in (10, 11, 12, 13)), []), None))
        px = sum((texels(k) for k in sorted(use) if 33 <= k <= 59), [])
        src.append(([p for p in px if _is_snow(*p)], None))
    finally: mf.remove()
    mf = MapFiles('S3', 'LEMONC.MPD', s3_disc.read('LEMONC.MPD'), scratch)
    try:
        pal, cnt = mf.plane()
        cnt = [float(c) for c in cnt]; cnt[0] = 0.0
        sel = [i for i in range(256) if _is_snow(*pal[i]) and cnt[i] > 0]
        src.append(([tuple(float(x) for x in pal[i]) for i in sel], [cnt[i] for i in sel]))
    finally: mf.remove()
    px, wt = [], []
    for p, c in src:
        w = [1.0] * len(p) if c is None else list(c)
        s = psum(w); px += p; wt += [x / s for x in w]
    lum = [r * W0 + g * W1 + b * W2 for r, g, b in px]
    ramp, have = [[0.0, 0.0, 0.0] for _ in range(256)], [False] * 256
    for L in range(256):
        sel = [i for i, v in enumerate(lum) if abs(v - L) <= 4]
        ws = psum([wt[i] for i in sel]) if sel else 0.0
        if ws > 0.01:
            ramp[L] = [psum([px[i][j] * wt[i] for i in sel]) / ws for j in range(3)]; have[L] = True
    lo = have.index(True); hi = 255 - have[::-1].index(True)
    chroma = [[c[j] - (c[0] * W0 + c[1] * W1 + c[2] * W2) for j in range(3)] for c in ramp]
    sm = [[0.0, 0.0, 0.0] for _ in range(256)]
    for L in range(lo, hi + 1):
        a, b = max(lo, L - 10), min(hi, L + 10)
        sm[L] = [pmean([chroma[i][j] for i in range(a, b + 1)]) for j in range(3)]
    for L in range(lo): sm[L] = list(sm[lo])
    for L in range(hi + 1, 256): sm[L] = list(sm[hi])
    return [tuple(round(float(clip(L + sm[L][j], 0, 255)), 2) for j in range(3)) for L in range(256)]


# ================================================================================================ the list and the hand data
def map_list(path=MAPS_CSV):
    """{(disc, MAP): row} of data/snow_ground_maps.csv"""
    return {(r['disc'], r['map']): r for r in csv.DictReader(open(path, encoding='utf-8'))}


def hand_data(path=ROLES_JSON):
    return json.load(open(path, encoding='utf-8'))


def _hand(hd, part, tag, m):
    return {k: v for k, v in hd.get(part, {}).get(tag, {}).get(m, {}).items() if not k.startswith('_')}


# ================================================================================================ one map's snow set
def make_set(disc, row, ramp, scratch, hd=None, grass=False, keep_png=None, grass_min=GRASS_MIN):
    """the snow set of one map (row: its data/snow_ground_maps.csv row) -> dict(textures={(chunk, id): words},
    frames={n: words}, plane=[(r, g, b)] x 256 or None, info=..., rows=[per texture]). keep_png: a folder for the
    converted textures as PNG (pictures). grass_min (SN1, 16 Dec 2026): a share (GRASS_MIN 0.5, the owner's SN1 A), only
    grass-role textures whose drawn texels are at least that green are left (the others are snowed, their green texels
    left); None, every texture whose role is grass is left as it is (SNW9 as first briefed). The set's 'freeze': the tile
    textures at least FREEZE_COVER snow (SN2 A)"""
    tag, m = row['disc'], row['map']
    hd = hd if hd is not None else hand_data()
    mf = MapFiles(tag, m + '.MPD', disc.read(m + '.MPD'), scratch)
    try:
        return _make_set(mf, row, ramp, hd, grass, keep_png, grass_min)
    finally:
        mf.remove()


def _make_set(mf, row, ramp, hd, grass, keep_png, grass_min=GRASS_MIN):
    tag, m = mf.tag, mf.base
    cat, kind = row['category'], row['kind']
    out = dict(disc=tag, map=m, textures={}, frames={}, plane=None, rows=[], info={}, freeze=set())
    files = mf.tex_files()
    models = Models(mf)
    texcache = {}
    bpp = mf.chunk_bpp()
    def tex_of(key):
        coll, tid = key.split(':'); tid = int(tid)
        if key in texcache: return texcache[key]
        f = None
        if coll == 'p': f = next((files[(c, tid)] for c in mf.prim if (c, tid) in files), None)
        else: f = files.get((int(coll[1:]), tid))
        ck = next((c for c in (mf.prim if coll == 'p' else [int(coll[1:])]) if (c, tid) in files), None)
        texcache[key] = None if f is None or bpp.get((ck, tid)) == 1 else read_tex(os.path.join(mf.dir, 'textures', f))
        return texcache[key]
    minv = models.inventory(tex_of)
    chunk_of = lambda k: next(c for c in mf.prim if (c, k) in files)
    def put(chunk, tid, words, t):
        out['textures'][(chunk, tid)] = words
        if keep_png:
            os.makedirs(keep_png, exist_ok=True)
            png_write(os.path.join(keep_png, f'{chunk:02d}_{tid:03d}.png'), t.w, t.h, words)
    # --- surface tiles
    tile_ids = set()
    ref = {}
    if cat == 'tiles':
        hand = _hand(hd, 'tiles', tag, m)
        for k, v in hand.items():
            if v['role'] not in ROLES: raise ValueError(f'{tag} {m} texture {k}: role {v["role"]}')
        tex, use, ter, pal8 = mf.surface()
        tile_ids = set(use)
        mtex = {int(k.split(':')[1]) for k in minv if k.startswith('p:')}
        shared = {k for k in use if k in mtex}
        role, why = roles_of(use, ter, tex, hand, shared, pal8, minv)
        ref = refs(tex, use, role)
        er = earth_ref(tex, use, role)
        if er is not None: ref['earth'] = er
        if grass and 'green' in ref:
            dr = dark_ref(tex, use, role, ref['green'])
            if dr is not None: ref['green_dark'] = dr
        total = sum(use.values())
        broad = road_width(mf, role)
        fill_of = lambda k: clip((use[k] / total - FILL_FROM) / (FILL_TO - FILL_FROM), 0, 1)
        done = {}
        for k in sorted(use):
            base = dict(texture=f'{k}', source='tile', role=role.get(k, ''), cells=use[k], why=why.get(k, ''),
                        terrain=ter[k].most_common(1)[0][0] if ter[k] else 'no entry')
            if k not in tex:
                out['rows'].append(dict(base, did='kept (8-bit or missing)')); continue
            f, t = tex[k]
            if role[k] == 'keep':
                out['rows'].append(dict(base, did='kept: ' + why[k])); continue
            if role[k] == 'grass' and not grass:
                sel = [i for i, o in enumerate(t.op) if o]
                wg = weights([t.R[i] for i in sel], [t.G[i] for i in sel], [t.B[i] for i in sel], 'grass')[1] if sel else [0.0]
                if grass_min is None or pmean(wg) >= grass_min:
                    out['rows'].append(dict(base, did='left: grass (SNW9)', green=round(pmean(wg), 3))); continue
            words, inf = convert(t, role[k], ref, ramp, seed_of(tag, m, k), fill_of(k), broad.get(k, (0, False))[1], grass)
            done[k] = role[k]                                # its frames follow it (snow2: every converted texture)
            if words == t.words:
                out['rows'].append(dict(base, did='unchanged by the rules', cover=0.0)); continue
            put(chunk_of(k), k, words, t)
            out['rows'].append(dict(base, did='snow', cover=round(inf['cover'], 3), dust=round(inf['dust'], 3),
                                    broad='yes' if broad.get(k, (0, False))[1] else ''))
            if inf['cover'] >= FREEZE_COVER: out['freeze'].add(k)   # SN2 A: a cell showing this texture shows snow
        for n, tid, w, h, bpp in mf.frames():
            if bpp != 2 or tid is None or tid not in done: continue
            t = mf.frame(n)
            words, inf = convert(t, role[tid], ref, ramp, seed_of(tag, m, tid), fill_of(tid), broad.get(tid, (0, False))[1], grass)
            if words != t.words: out['frames'][n] = words
    # --- model textures: SNW2 B, battle maps, towns and the field "(their models' textures too)"; the ground of a map
    # drawn by models. (The samples showed models on a town only, S1 RINO: battle maps' models are a new view to show)
    if cat in ('models', 'tiles'):
        hand = _hand(hd, 'models', tag, m)
        cl = {}
        for key, s in minv.items():
            coll, tid = key.split(':'); tid = int(tid)
            if coll == 'c10': continue                       # S1's Titan (Z_AS): a battle map's model
            if coll == 'p' and tid in tile_ids: continue      # a tile texture: the tile rules above
            if tex_of(key) is None: continue
            cls, mrole, why = s['class'], None, 'faces: ' + s['class']
            hk = key[2:] if coll == 'p' else key
            if hk in hand:
                cls, mrole, why = hand[hk]['cls'], hand[hk].get('role'), 'hand: ' + hand[hk]['reason']
            if cls == 'ground' and mrole is None:
                t = tex_of(key)
                sel = [i for i, o in enumerate(t.op) if o]
                ww, wg, wr = weights([t.R[i] for i in sel], [t.G[i] for i in sel], [t.B[i] for i in sel], 'grass')
                mrole = 'grass' if sel and pmean(wg) >= 0.5 else 'water' if sel and pmean(ww) >= 0.5 else 'paving'
                why += f'; by its colours: {mrole}'
            cl[key] = dict(cls=cls, role=mrole, why=why, area=s['area_cells'], up=s['up'])
        plane = mf.plane() if row.get('plane') == 'ground' else None
        pl_used = None
        if plane is not None:
            pal, cnt = plane
            cntf = [float(c) for c in cnt]; cntf[0] = 0.0
            used = [i for i in range(1, 256) if cntf[i] > 0]
            pl_used = ([tuple(float(x) for x in pal[i]) for i in used], [cntf[i] for i in used])
        tref = town_refs(pl_used, [(tex_of(k), c['role'], c['area'] * c['up']) for k, c in cl.items()
                                   if c['cls'] == 'ground' and c['role'] in ('grass', 'road')])
        mref = dict(tref)
        if cat == 'tiles': mref.update(ref)          # a map with surface tiles: their references first (snow2's shared textures)
        roofs = [k for k, c in cl.items() if c['cls'] == 'roof']
        edges = models.eave_edges(roofs)
        for key in sorted(cl, key=lambda k: (k.split(':')[0], int(k.split(':')[1]))):
            c = cl[key]; t = tex_of(key)
            coll, tid = key.split(':'); tid = int(tid)
            chunk = chunk_of(tid) if coll == 'p' else int(coll[1:])
            base = dict(texture=key[2:] if coll == 'p' else key, source='model', role=c['role'] or c['cls'],
                        cells=c['area'], why=c['why'], terrain='')
            if c['cls'] == 'roof':
                e, share = edges[key]
                band = e if (e is not None and share >= EAVE_MIN) else None
                words = roof(t, ramp, eave_keep(t.w, t.h, band) if band is not None else None)
                did = 'snow on top (roof)' + ('; eave rows keep some colour' if band is not None else '')
            elif c['cls'] == 'cloth':
                words = roof(t, ramp); did = 'snow on top (one material)'
            elif c['cls'] == 'foliage':
                words = dust_all(t, ramp); did = 'dusted (foliage 45 %)'
            elif c['cls'] == 'ground':
                if c['role'] == 'grass' and not grass:
                    out['rows'].append(dict(base, did='left: grass (SNW9)')); continue
                if c['role'] in ('water', 'keep'):
                    out['rows'].append(dict(base, did='left: ' + c['role'])); continue
                words, inf = convert(t, c['role'], mref, ramp, seed_of(tag, m, tid), 0.0, False, grass)
                did = {'paving': 'dusted (paving 30 %)', 'crate': 'dusted (crates 30 %)', 'rock': 'dusted (rock 45 %)',
                       'wood': 'dusted (wood 30 %)'}.get(c['role'], 'snow (' + c['role'] + ')')
            else:
                out['rows'].append(dict(base, did='left: ' + c['cls'])); continue
            if words == t.words:
                out['rows'].append(dict(base, did='unchanged by the rules')); continue
            put(chunk, tid, words, t)
            out['rows'].append(dict(base, did=did))
        ref = ref or mref
        if plane is not None and 'green' in tref and 'road' in tref:
            pal, cnt = plane
            cntf = [float(c) for c in cnt]; cntf[0] = 0.0
            spal, share, pinf = palette([tuple(float(x) for x in p) for p in pal], cntf, tref, ramp, grass)
            sp = [tuple(E5[q5(clip(v, 0, 255))] for v in col) for col in spal]
            sp[0] = tuple(pal[0])
            if sp != [tuple(p) for p in pal]: out['plane'] = sp
            out['info']['plane'] = dict(cover=round(pinf['cover'], 3), cover_path=round(pinf['cover_path'], 3))
    out['info']['refs'] = {k: round(v, 2) for k, v in ref.items()}
    return out


# ================================================================================================ the snow twin of a map file
def port_models_undo(tag, b):
    """(17 Dec 2026, snow6) a ported S1 map's chunk directory as the map reader takes it -> (bytes, the chunk model_chunk moved:
    1, 19 or None). tools/port/mpd.py model_chunk gives S1's streaming maps a chunk 20 entry over the chunk S1's X006 copies to
    0x060A0000 (chunk 1, which keeps its address with size 0; or chunk 19, then listed twice), no data moved; the reader wants
    the chunks back to back from 0x2100, so it refused the build's own (ported) bytes of 25 of S1's maps with a set (S1 BTL06
    among them: the Base edition image, 17 Dec 03:03, had no twin for them). Undone for the reader, done again on the twin
    (port_models_redo)"""
    if tag != 'S1': return b, None
    ent = lambda k: struct.unpack_from('>II', b, 0x2000 + 8 * k)
    a20, s20 = ent(20)
    if not s20: return b, None
    d = bytearray(b)
    if ent(1) == (a20, 0): k = 1; struct.pack_into('>II', d, 0x2000 + 8, a20, s20)
    elif ent(19) == (a20, s20): k = 19
    else: return b, None
    struct.pack_into('>II', d, 0x2000 + 8 * 20, 0, 0)
    return bytes(d), k


def port_models_redo(t, k):
    """the twin T with model_chunk's directory again (K: port_models_undo's chunk): chunk 20 = chunk K's entry, chunk 1 at its
    address with size 0 (K 1). Chunk 1 is the first chunk, so it keeps its place; chunk 19 may move with the textures before it"""
    if not k: return t
    a, s = struct.unpack_from('>II', t, 0x2000 + 8 * k)
    if not s or any(t[0x2000 + 8 * 20:0x2000 + 8 * 21]): raise ValueError(f'chunk {k} or 20 of the twin is not as the port left it')
    t = bytearray(t)
    struct.pack_into('>II', t, 0x2000 + 8 * 20, a, s)
    if k == 1: struct.pack_into('>II', t, 0x2000 + 8, a, 0)
    return bytes(t)


def twin(tag, name, b, sset, scratch):
    """a map file with the snow set in place (its texture chunks, chunk 3's frames, the ground palette), written by the map
    writer: works on any map file whose textures and frames are the set's (the disc's, or a build's edited copy; a ported S1
    map through port_models_undo / port_models_redo)"""
    b, moved = port_models_undo(tag, b)
    mf = MapFiles(tag, name, b, scratch)
    try:
        files = mf.tex_files()
        for (c, tid), words in sset['textures'].items():
            f = files.get((c, tid))
            if f is None: raise ValueError(f'{name}: no texture {c}_{tid}')
            w, h, px = png_read(os.path.join(mf.dir, 'textures', f))
            if len(px) != len(words): raise ValueError(f'{name}: texture {c}_{tid} is {w} x {h}, the set has {len(words)} texels')
            png_write(os.path.join(mf.dir, 'textures', f), w, h, words)
        fr = [e for e in mf.man.get('chunks', []) if e.get('kind') == 'frames']
        for n, words in sset['frames'].items():
            p = os.path.join(mf.dir, 'frames', f'{n:03d}.png')
            w, h, px = png_read(p)
            if len(px) != len(words): raise ValueError(f'{name}: frame {n} differs in size')
            png_write(p, w, h, words)
        if sset.get('plane'):
            for k in mf.plane_palette_owner():
                p = os.path.join(mf.dir, 'planes', f'{k:02d}.png')
                W_, H_, px, pal = pngio.read(p)
                pngio.write(p, W_, H_, px, [tuple(int(v) for v in c) for c in sset['plane']])
        return with_freeze(port_models_redo(mpd.build_map(mf.man, mf.root, mf.settings), moved), sset.get('freeze') or ())
    finally:
        mf.remove()


def freeze_bits(ids):
    """the 32-byte list of tile textures that count for Snow Freeze (SN2 A): bit (t & 7) of byte t >> 3"""
    b = bytearray(32)
    for t in ids:
        if not 0 <= int(t) <= 255: raise ValueError(f'texture {t}: not a tile texture')
        b[int(t) >> 3] |= 1 << (int(t) & 7)
    return bytes(b)


def with_freeze(t, ids):
    """a twin with its Snow Freeze list (SN2 A): the 32 bytes at FREEZE_AT, the header area's last 32 (zero on every map with a set:
    2,992 zero bytes or more end each one's header area), and directory entry FREEZE_CHUNK pointing at them (snow_ground.h
    SNOW_LIST_AT). (17 Dec 2026: first after the last chunk, the file's end; in Beetle X006 zeroed it about 44 frames after every map
    load, its buffers starting at 0x002BC000 (RUNTIME_END), so X013 never found it. The header area stayed as loaded while the map
    was in: snow6's list_diag2.py, 3,242 frames over 2 loads.) No list (no texture at least half snow): unchanged"""
    if not ids: return t
    a, n = struct.unpack_from('>II', t, 0x2000 + 8 * FREEZE_CHUNK)
    if a or n: raise ValueError(f'the map already uses directory entry {FREEZE_CHUNK}')
    if any(t[FREEZE_AT:FREEZE_AT + 32]): raise ValueError(f'the map\'s header area is not zero at {FREEZE_AT:#x}-{FREEZE_AT + 32:#x}')
    t = bytearray(t)
    struct.pack_into('>II', t, 0x2000 + 8 * FREEZE_CHUNK, BASE + FREEZE_AT, 32)
    t[FREEZE_AT:FREEZE_AT + 32] = freeze_bits(ids)
    return bytes(t)


def without_freeze(t):
    """a twin without its Snow Freeze list: the map writer's own bytes (tools/data/mpd.py read_map reads only those)"""
    a, n = struct.unpack_from('>II', t, 0x2000 + 8 * FREEZE_CHUNK)
    if (a, n) != (BASE + FREEZE_AT, 32): return t
    t = bytearray(t)
    t[FREEZE_AT:FREEZE_AT + 32] = bytes(32)
    struct.pack_into('>II', t, 0x2000 + 8 * FREEZE_CHUNK, 0, 0)
    return bytes(t)


def freeze_of(t):
    """the tile textures a twin's list holds (empty: none, or not a twin)"""
    a, n = struct.unpack_from('>II', t, 0x2000 + 8 * FREEZE_CHUNK)
    if n != 32: return set()
    b = t[a - BASE:a - BASE + 32]
    return {k for k in range(256) if b[k >> 3] >> (k & 7) & 1}


def chunk_table(b):
    """[(offset, size)] of a map file's 32 directory entries"""
    return [(struct.unpack_from('>I', b, 0x2000 + 8 * k)[0] - BASE, struct.unpack_from('>I', b, 0x2004 + 8 * k)[0]) for k in range(32)]


def sizes(b, t):
    """the room a snow twin needs: its length against MAX_FILE, chunk 3's end against RUNTIME_END, and the snow set's own
    bytes (the chunks that differ, each on 4 bytes, plus the 512-byte palette when it changed)"""
    a, z = chunk_table(b), chunk_table(t)
    changed = [k for k in range(32) if b[a[k][0]:a[k][0] + a[k][1]] != t[z[k][0]:z[k][0] + z[k][1]]]
    end3 = lambda tb: tb[3][0] + tb[3][1] if tb[3][1] else 0
    head_changed = b[:0x2000] != t[:0x2000]
    # chunk 3's end: below RUNTIME_END, or no later than the original's (5 Saraband town maps' own chunk 3 ends past it)
    return dict(file=len(b), twin=len(t), room=MAX_FILE - len(t), chunk3_end=end3(a), chunk3_end_twin=end3(z),
                changed_chunks=changed, set_bytes=sum((z[k][1] + 3) & ~3 for k in changed) + (512 if head_changed else 0),
                fits=len(t) <= MAX_FILE and end3(z) <= max(RUNTIME_END, end3(a)))


# ================================================================================================ every map of the discs
def run(discs, out, maps=None, grass=False, keep_png=False, scratch=None, log=print, on_set=None):
    """discs: {tag: common.Disc}; the ramp from discs['S3']. Writes the inventory into out; -> summary dict.
    on_set(tag, map, set): called with each map's snow set (the builder keeps it)"""
    scratch = scratch or os.path.join(out, '_scratch')
    os.makedirs(out, exist_ok=True)
    if 'S3' not in discs: raise ValueError('the snow colour is measured on the Scenario 3 disc: link it')
    ramp = make_ramp(discs['S3'], scratch)
    hd = hand_data()
    ml = map_list()
    mrows, trows = [], []
    summary = collections.OrderedDict()
    for (tag, m), row in ml.items():
        if tag not in discs or (maps and m not in maps): continue
        s = summary.setdefault(tag, collections.Counter())
        s['maps listed'] += 1
        cat = row['category']
        if cat not in ('tiles', 'models'):
            s['maps ' + cat] += 1
            mrows.append(dict(disc=tag, map=m, kind=row['kind'], category=cat, result='no snow set: ' + row['reason']))
            continue
        d = discs[tag]
        if not d.has(m + '.MPD'):
            mrows.append(dict(disc=tag, map=m, kind=row['kind'], category=cat, result='not on this disc')); continue
        sset = make_set(d, row, ramp, scratch, hd, grass, os.path.join(out, tag, m) if keep_png else None)
        if on_set is not None and (sset['textures'] or sset['frames'] or sset['plane']): on_set(tag, m, sset)
        b = d.read(m + '.MPD')
        t = twin(tag, m + '.MPD', b, sset, scratch) if (sset['textures'] or sset['frames'] or sset['plane']) else b
        sz = sizes(b, t)
        cnt = collections.Counter(r['did'].split(':')[0].split(' (')[0] for r in sset['rows'])
        mrows.append(dict(disc=tag, map=m, kind=row['kind'], category=cat, plane_kind=row.get('plane', ''),
                          textures_snow=len(sset['textures']), textures_left_grass=sum(1 for r in sset['rows'] if 'grass (SNW9)' in r['did']),
                          textures_kept=sum(1 for r in sset['rows'] if r['did'].startswith(('kept', 'left', 'unchanged'))) -
                          sum(1 for r in sset['rows'] if 'grass (SNW9)' in r['did']),
                          frames_snow=len(sset['frames']), freeze_textures=len(sset['freeze']),
                          plane=('snow palette' if sset['plane'] else 'unchanged'),
                          file=sz['file'], twin=sz['twin'], room=sz['room'], chunk3_end=sz['chunk3_end'],
                          chunk3_end_twin=sz['chunk3_end_twin'], set_bytes=sz['set_bytes'], fits='yes' if sz['fits'] else 'NO',
                          result='snow set' if (sset['textures'] or sset['frames'] or sset['plane']) else
                          'no change: grass, water or kept textures only'))
        for r in sset['rows']:
            trows.append(dict(disc=tag, map=m, **{k: r.get(k, '') for k in ('texture', 'source', 'role', 'cells', 'terrain',
                                                                              'did', 'cover', 'dust', 'broad', 'green', 'why')},
                              snowed_over='yes' if isinstance(r.get('cover'), float) and r['cover'] >= 0.5 else ''))
        s['maps with a snow set' if mrows[-1]['result'] == 'snow set' else 'maps with no change'] += 1
        s['textures snow'] += len(sset['textures']); s['frames snow'] += len(sset['frames'])
        s['textures for Snow Freeze (SN2)'] += len(sset['freeze'])
        s['planes snow'] += bool(sset['plane'])
        s['textures left (grass)'] += mrows[-1]['textures_left_grass']
        s['textures kept'] += mrows[-1]['textures_kept']
        s['set bytes'] += sz['set_bytes']; s['maps over a limit'] += not sz['fits']
        if mrows[-1]['result'] == 'snow set': s['twin bytes'] += sz['twin']; s['twin sectors'] += (sz['twin'] + 2047) // 2048
        log(f'{tag} {m}: {len(sset["textures"])} textures, {len(sset["frames"])} frames, plane '
            f'{"snow" if sset["plane"] else "unchanged"}; file {sz["file"]} -> {sz["twin"]} ({sz["room"]} left), set {sz["set_bytes"]} B')
    def wcsv(p, rows):
        keys = []
        for r in rows:
            for k in r:
                if k not in keys: keys.append(k)
        with open(p, 'w', newline='', encoding='utf-8') as f:
            w = csv.DictWriter(f, keys); w.writeheader(); w.writerows(rows)
    wcsv(os.path.join(out, 'inventory_maps.csv'), mrows)
    wcsv(os.path.join(out, 'inventory_textures.csv'), trows)
    summ = {t: dict(v) for t, v in summary.items()}
    json.dump(dict(params=params(), grass=grass, grass_min=GRASS_MIN, freeze_cover=FREEZE_COVER, summary=summ),
              open(os.path.join(out, 'summary.json'), 'w'), indent=1)
    shutil.rmtree(scratch, ignore_errors=True)
    return summ


def main():
    import argparse
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('--discs', default=','.join(TAGS))
    ap.add_argument('--disc', action='append', default=[], metavar='TAG=IMAGE')
    ap.add_argument('--maps', default='')
    ap.add_argument('--out', required=True)
    ap.add_argument('--grass', action='store_true', help="snow4's look (snow on grass too): for the proof only")
    ap.add_argument('--keep-png', action='store_true')
    a = ap.parse_args()
    paths = dict(x.split('=', 1) for x in a.disc)
    discs = {t: common.Disc(t, paths.get(t)) for t in a.discs.split(',') if t}
    s = run(discs, a.out, set(x for x in a.maps.split(',') if x) or None, a.grass, a.keep_png)
    print(json.dumps(s, indent=1))


if __name__ == '__main__':
    main()
