"""The Extended Spells' menu icons (docs/EXTENDED_SPELLS.md 3.3, phase 5; decomp/include/registry_spells.h SPL_OFS_ICONS): the table of
128 ITEM_CG offsets the menus read, and the pictures a new spell needs that the game does not have.

    python -I tools/data/spell_icons.py OUT_PREFIX [--plan FILE] [--work DIR]    OUT_PREFIX.table (512 B), .pics (the pictures), .txt (the report)
    python -I tools/data/spell_icons.py --png DIR [--plan FILE] [--work DIR]    every recipe's picture as a PNG (x1 and x8) to look at

Nothing of the discs is in the repository, so a new icon is a RECIPE applied at build time to the S3 disc's own ITEM_CG.DAT (the owner's
mockup, Work/art/spell_icon_mockup/mockup_script.py, is the reference for the looks): a game spell's picture cut, recoloured (hue /
saturation / value on selected pixels), flipped or combined, then put into SF3's form (24 x 24, the palette colours SF3's own icons use,
index 0 clear), LZSS-compressed as the game's own pictures are. The plan, data/spells/extended_spell_icons.csv, says per id:
    game N      the game's spell N's icon (no picture of its own: the table entry points at the game's bytes)
    recipe NAME one of RECIPES below (a picture appended to the file the build carries on the cartridge)
    pd N        the Premium Disc's spell N picture, from the PD disc's ITEM_CG.DAT (a copy of its bytes); the plan's `fallback` (a game spell) when
                the PD files are not there
    (empty)     no icon: the table's entry 0 (spell 0's picture), the id has no spell yet
Icons whose source is another disc the build does not take (the Holy Ark ones in the mockup) are not recipes: such a row names the closest
family icon of the game instead (the plan's note says which looks the owner's row asked for).

Table (the file the cartridge block carries at +1536): 128 u32, entry k the offset of spell k's picture from 0x002E2A48 (ITEM_CG.DAT
at 0x002D0000 + the spells' first picture 0x12A48): ids 0-73 the game's own offsets, 74-127 the plan's. A picture appended to the build's
file is written here as 0x80000000 | its offset in the pictures file; tools/decomp/cart_build.py relocates it once it knows where the file
puts the pictures (relocate(): address - 0x002E2A48, mod 2^32, so the readers' `entry + 0x12A48 + 0x2D0000` is the address itself).

Inputs: <work>/S3/ITEM_CG.DAT, X011.BIN (the game's table: data word 4 at +0x30), X003.BIN (the palette at 0x4780) and optionally
<work>/PD/ITEM_CG.DAT, X011.BIN; <work> is SF3_WORK or Work."""
import os, sys, csv, struct, argparse, colorsys, hashlib
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import lzss

REPO = os.path.normpath(os.path.join(HERE, '..', '..'))
PLAN = os.path.join(REPO, 'data', 'spells', 'extended_spell_icons.csv')
BASE = 0x002E2A48                       # registry_spells.h SPL_ICON_BASE
FIRST_SPELL_PIC = 300                   # the item icons come first (items.json: 300 items)
FLAG = 0x80000000
N_TAB, N_GAME = 128, 74
PAL_AT = 0x4780                         # X003.BIN: the shared palette, 256 x u16 (icons.py PALETTES)
X011_BASE = 0x06068000


def work():
    """the folder of the player's discs' files (SF3_WORK, else the project's Work: tools/data/common.py's rule)"""
    import common
    return os.path.dirname(common.WORK_DATA)


def to_rgb(c): return ((c & 31) << 3 | (c & 31) >> 2, (c >> 5 & 31) << 3 | (c >> 5 & 31) >> 2, (c >> 10 & 31) << 3 | (c >> 10 & 31) >> 2)


class Cg:
    """one disc's ITEM_CG.DAT with its X011's spell table"""
    def __init__(self, cg, x011, n=75):
        self.cg = cg
        self.offs, off = [], 0
        while off < len(cg):
            self.offs.append(off)
            _, off = lzss.decode(cg, off)
        w = struct.unpack_from('>I', x011, 0x30)[0]               # data word 4: the spells' icon table
        self.table = list(struct.unpack_from(f'>{n}I', x011, w - X011_BASE))
        self.first = self.offs[FIRST_SPELL_PIC]                   # the table's zero

    def picture_of(self, i):
        """the byte offset in the file of spell i's picture"""
        return self.first + self.table[i]

    def stream(self, off):
        words, end = lzss.decode(self.cg, off)
        return words, self.cg[off:end]

    def pixels(self, i):
        """spell i's 576 palette indices"""
        words, _ = self.stream(self.picture_of(i))
        return b''.join(struct.pack('>H', w) for w in words)


class Img:
    """a 24 x 24 RGBA picture (no imaging library: the build runs isolated, on a player's machine)"""
    def __init__(self, data=None):
        self.data = list(data) if data is not None else [(0, 0, 0, 0)] * 576

    def getpixel(self, xy): return self.data[xy[1] * 24 + xy[0]]
    def putpixel(self, xy, p): self.data[xy[1] * 24 + xy[0]] = p
    def copy(self): return Img(self.data)
    def getdata(self): return self.data


class Src:
    """the S3 sources a recipe reads: the pictures as RGBA, the palette, the colours the game's icons use"""
    def __init__(self, cg, pal):
        self.cg = cg
        self.c15 = list(struct.unpack_from('>256H', pal, PAL_AT))
        self.pal5 = [(v & 31, (v >> 5) & 31, (v >> 10) & 31) for v in self.c15]
        self.view = [x for c in self.c15 for x in to_rgb(c)]
        used = set()
        for o in cg.offs:
            words, _ = lzss.decode(cg.cg, o)
            for w in words: used |= {w >> 8, w & 255}
        self.cand = sorted(i for i in used if i)

    def sf3(self, spell):
        """a game spell's icon as 24 x 24 RGBA, the background clear"""
        px = self.cg.pixels(spell)
        bg = self.c15[0] & 0x7FFF
        return Img([(0, 0, 0, 0) if (self.c15[i] & 0x7FFF) == bg else to_rgb(self.c15[i]) + (255,) for i in px])


# ---- operations (the mockup's own) ----
def hsv(p):
    h, s, v = colorsys.rgb_to_hsv(p[0] / 255, p[1] / 255, p[2] / 255)
    return h * 360, s, v


def rc(im, sel, fn, box=None):
    """recolour: the pixels where sel(h, s, v, x, y) (inside box x0, y0, x1, y1) get fn(h, s, v) -> (h, s, v)"""
    im = im.copy()
    for y in range(24):
        for x in range(24):
            p = im.getpixel((x, y))
            if p[3] < 128 or (box and not (box[0] <= x < box[2] and box[1] <= y < box[3])): continue
            h, s, v = hsv(p)
            if sel(h, s, v, x, y):
                h, s, v = fn(h, s, v)
                r, g, b = colorsys.hsv_to_rgb((h % 360) / 360, max(0, min(1, s)), max(0, min(1, v)))
                im.putpixel((x, y), (round(r * 255), round(g * 255), round(b * 255), 255))
    return im


def erase(im, sel=lambda h, s, v, x, y: True, box=None):
    im = im.copy()
    for y in range(24):
        for x in range(24):
            p = im.getpixel((x, y))
            if p[3] < 128 or (box and not (box[0] <= x < box[2] and box[1] <= y < box[3])): continue
            if sel(*hsv(p), x, y): im.putpixel((x, y), (0, 0, 0, 0))
    return im


def keep(im, box):
    return erase(im, lambda h, s, v, x, y: not (box[0] <= x < box[2] and box[1] <= y < box[3]))


WARM = lambda h, s, v, x, y: s > 0.25 and (h < 70 or h > 330)
RED = lambda h, s, v, x, y: s > 0.3 and (h < 18 or h > 330)
GREY = lambda h, s, v, x, y: s < 0.18
BLUE = lambda h, s, v, x, y: s > 0.12 and 190 <= h < 290
to = lambda H, S=None, sm=1.0, vm=1.0: (lambda h, s, v: (H, s * sm if S is None else S, v * vm))
to_grey = lambda vm=1.0, S=0.0: (lambda h, s, v: (h, S, v * vm))
WING = lambda h, s, v, x, y: s < 0.2 and (x <= 6 or x >= 17)


# the recipes: name -> function(src) -> RGBA image (the owner's mockup, the rows whose source is SF3 alone)
def _doom(g):
    AU = g.sf3(18)                                                    # Aura
    return rc(rc(erase(AU, lambda h, s, v, x, y: y < 2 and s > 0.3 and 35 <= h < 70),
                 lambda h, s, v, x, y: s > 0.3 and 35 <= h < 70, to_grey(0.25)),
              lambda h, s, v, x, y: 6 < x < 17 and BLUE(h, s, v, x, y), to(0, 0.75, 0.9))


def _endure(g):
    AU = g.sf3(18)
    return rc(rc(rc(AU, lambda h, s, v, x, y: s > 0.3 and 35 <= h < 70, to_grey(1.05)), WING, to(45, 0.7)),
              lambda h, s, v, x, y: 6 < x < 17 and BLUE(h, s, v, x, y), to(120, 0.35))


def _teleport(g):
    EG = g.sf3(21)                                                    # Egress
    return rc(rc(rc(EG, BLUE, to(45, 0.8, 1.05), (0, 0, 13, 24)),
                 lambda h, s, v, x, y: s > 0.25 and 20 <= h < 70, to_grey(1.0), (13, 0, 24, 15)),
              GREY, lambda h, s, v: (28, 0.55, v * 0.85), (9, 14, 24, 24))


def _gravity(g):
    CG = g.sf3(71)                                                    # Chaos Gate
    return rc(CG, lambda h, s, v, x, y: s > 0.12 or v < 0.5,
              lambda h, s, v: (h, 0.0, 0.12 + v * 0.25) if (h >= 180 or h < 15 or 70 <= h < 170) else (h, 0.0, 0.7 + v * 0.3))


def _storm_breath(g):
    HD = g.sf3(55)                                                    # Hell Dragon
    return rc(rc(HD, WARM, to_grey(0.9)), lambda h, s, v, x, y: v < 0.3 or BLUE(h, s, v, x, y), lambda h, s, v: (32, 0.35, 0.35 + v * 0.6))


def _megadrain(g):
    D = g.sf3(16)                                                     # Drain
    return rc(rc(D, RED, to(45, 0.85, 1.2)), GREY, lambda h, s, v: (345 if v < 0.55 else 330, 0.75 if v < 0.55 else 0.4, min(1, v * 1.3)))


def _bolt(g):
    return keep(g.sf3(3), (8, 0, 17, 19))                             # Spark, the central bolt only


RECIPES = {'doom': _doom, 'endure': _endure, 'teleport': _teleport, 'gravity': _gravity, 'storm_breath': _storm_breath,
           'megadrain': _megadrain, 'bolt': _bolt}


# ---- SF3's form ----
def _d(src, i, k): return 3 * (src.pal5[i][0] - k[0]) ** 2 + 4 * (src.pal5[i][1] - k[1]) ** 2 + 2 * (src.pal5[i][2] - k[2]) ** 2
def _lum(c): return 0.299 * c[0] + 0.587 * c[1] + 0.114 * c[2]


def to_indices(src, im, T=110):
    """RGBA -> 576 palette indices, as the mockup's to_sf3_steps: a source shade whose nearest entry is taken by another shade takes the
    best free entry on the same side in brightness, if within T of its nearest; index 0 clear"""
    from collections import Counter
    flat = list(im.getdata())
    cnt = Counter((p[0] >> 3, p[1] >> 3, p[2] >> 3) for p in flat if p[3] >= 128)
    owner, pick = {}, {}
    for k, _ in cnt.most_common():
        ranked = sorted(src.cand, key=lambda i: _d(src, i, k))
        best = ranked[0]
        if best not in owner:
            owner[best] = k; pick[k] = best; continue
        o = owner[best]
        side = (_lum(k) > _lum(o)) - (_lum(k) < _lum(o))
        lim = _d(src, best, k) + T
        alt = next((i for i in ranked if i not in owner and _d(src, i, k) <= lim and side * (_lum(src.pal5[i]) - _lum(src.pal5[best])) > 0), None)
        if alt is None: pick[k] = best
        else: owner[alt] = k; pick[k] = alt
    return bytes(0 if p[3] < 128 else pick[(p[0] >> 3, p[1] >> 3, p[2] >> 3)] for p in flat)


def encode(px):
    return lzss.encode(list(struct.unpack('>288H', px)))


def read_plan(path=PLAN):
    with open(path, encoding='utf-8-sig', newline='') as f:
        return {int(r['id']): r for r in csv.DictReader(f)}


def build(plan, s3, pd=None, src=None):
    """(table: [128 ints], pics: bytes, report: [lines], problems: [str]). S3, PD: Cg objects (PD or None)"""
    bad, rep = [], []
    table = [s3.table[i] if i < N_GAME else 0 for i in range(N_TAB)]
    table[74:N_TAB] = [0] * (N_TAB - 74)
    pics, made, cost = bytearray(), {}, {}
    for i in range(74, N_TAB):
        r = plan.get(i)
        if not r or not (r['source'] or '').strip(): continue
        kind, val = r['source'].strip(), (r['value'] or '').strip()
        try:
            if kind == 'game':
                g = int(val)
                if not 0 <= g < N_GAME: raise ValueError(f'game spell {g} is not 0-73')
                table[i] = s3.table[g]
                rep.append(f'{i} {r["name"]}: the game\'s spell {g} icon (no picture)')
            elif kind == 'pd':
                p = int(val)
                if pd is None:
                    g = int(r['fallback'])
                    table[i] = s3.table[g]
                    rep.append(f'{i} {r["name"]}: the PD files are not there: the game\'s spell {g} icon')
                else:
                    off = pd.picture_of(p)
                    _, raw = pd.stream(off)
                    key = hashlib.sha1(raw).hexdigest()
                    # an S3 picture with the same bytes is used as it is, else the PD's copy goes on the cartridge
                    same = next((o for o in s3.offs[FIRST_SPELL_PIC:] if s3.stream(o)[1] == raw), None)
                    if same is not None: table[i] = same - s3.first
                    else:
                        if key not in made: made[key] = len(pics); pics += raw + bytes(-len(raw) % 4)
                        table[i] = FLAG | made[key]
                    rep.append(f'{i} {r["name"]}: the PD\'s spell {p} picture ({len(raw)} bytes' + (', the same as an S3 picture' if same is not None else ', on the cartridge') + ')')
            elif kind == 'recipe':
                if val not in RECIPES: raise ValueError(f'no recipe "{val}" (one of {", ".join(RECIPES)})')
                im = RECIPES[val](src)
                px = to_indices(src, im)
                raw = encode(px)
                # a read-back: the stream decodes to the pixels
                back = lzss.decode(raw, 0)[0]
                if struct.pack(f'>{len(back)}H', *back) != px: raise ValueError('the compressed picture does not decode to its pixels')
                if len(raw) >= 2048: raise ValueError(f'the picture is {len(raw)} bytes')
                key = hashlib.sha1(raw).hexdigest()
                if key not in made: made[key] = len(pics); pics += raw + bytes(-len(raw) % 4)
                table[i] = FLAG | made[key]
                cost[i] = len(raw)
                rep.append(f'{i} {r["name"]}: recipe {val}: {len(raw)} bytes on the cartridge ({4} in the table already; 0 in ITEM_CG.DAT)')
            else:
                raise ValueError(f'source "{kind}" is not game, recipe or pd')
        except (ValueError, KeyError) as e:
            bad.append(f'{i} {r["name"]}: {e}')
    return table, bytes(pics), rep, bad


def relocate(table, pics_addr):
    """the file's table (u32 list) with each appended picture's marker replaced by its entry for a picture at PICS_ADDR + its offset"""
    return [((pics_addr + (e & ~FLAG) - BASE) & 0xFFFFFFFF) if e & FLAG else e for e in table]


def sources(wd=None):
    wd = wd or work()
    def rd(*p):
        with open(os.path.join(wd, *p), 'rb') as f: return f.read()
    s3 = Cg(rd('S3', 'ITEM_CG.DAT'), rd('S3', 'X011.BIN'))
    pd = None
    try: pd = Cg(rd('PD', 'ITEM_CG.DAT'), rd('PD', 'X011.BIN'), 78)
    except OSError: pass
    return s3, pd, Src(s3, rd('S3', 'X003.BIN'))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('out', nargs='?')
    ap.add_argument('--plan', default=PLAN)
    ap.add_argument('--work')
    ap.add_argument('--png')
    a = ap.parse_args()
    s3, pd, src = sources(a.work)
    table, pics, rep, bad = build(read_plan(a.plan), s3, pd, src)
    for b in bad: print('PROBLEM:', b)
    print('\n'.join(rep))
    print(f'{len(pics)} bytes of pictures; the table has {sum(1 for e in table[74:] if e & FLAG)} of them')
    if bad: return 1
    if a.png:
        import pngio
        os.makedirs(a.png, exist_ok=True)
        rgb = [to_rgb(c) for c in src.c15]
        for i, r in read_plan(a.plan).items():
            if (r['source'] or '').strip() != 'recipe': continue
            px = to_indices(src, RECIPES[r['value'].strip()](src))
            fn = f'{i}_{r["name"].replace("*", "").replace("!", "").replace(" ", "_")}'
            pngio.write(os.path.join(a.png, fn + '.png'), 24, 24, list(px), rgb)
            big = [px[(y // 8) * 24 + x // 8] for y in range(192) for x in range(192)]
            pngio.write(os.path.join(a.png, fn + '_x8.png'), 192, 192, big, rgb)
    if a.out:
        open(a.out + '.table', 'wb').write(struct.pack('>128I', *table))
        open(a.out + '.pics', 'wb').write(pics)
        open(a.out + '.txt', 'w', encoding='utf-8', newline='\n').write('\n'.join(rep) + '\n')
    return 0


if __name__ == '__main__':
    sys.exit(main())
