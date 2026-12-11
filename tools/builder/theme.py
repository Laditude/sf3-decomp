"""The theme generator: the game's window art and its upscaled text font, made from the player's own S3 disc (standard library only).

    python -I tools/builder/theme.py DISC [OUT_DIR]      prints the manifest

make(disc_path, out_dir) -> manifest dict. NOTHING CUT FROM A DISC IS EVER IN THE REPO: this file is the code that cuts it. The
files are made on the player's machine from the player's own disc into <builder data folder>/theme/<hash>/ (app_paths.theme_dir),
and the builder's server hands them to the page (/theme/manifest.json, /theme/<file>).

Where each piece is on the disc (all measured 10 Dec 2026 and proved pixel for pixel against the Beetle state the mockup was cut from):
  X4SF3WK.BIN   the chapter file the options window's art is in. Loaded at 0x002E0000 (X003 x003_graphics_load 0x06036DB0, which
                its header words steer): word 0 -> the windows' palette (LZSS, 0x120 words; the first 0x100 = colour RAM 0x700-0x7FF),
                word 1 -> the window body's cells (LZSS, to VDP2 0x42000), word 2 -> the body's map (LZSS; + 0x7100 a cell, to VDP2
                0x5A000), word 3 -> the window part tables, whose last word (+0x124) points to 0x600 bytes: 32 colours (colour RAM
                0x0E0-0x0FF) then the frame's tiles (to VDP1 0x0BD00; the tiles from +0x40)
  X003.BIN      (loaded at 0x06036800) the text palette 0x4780 (0x1C0 bytes = colour RAM 0x000-0x0DF: the text colours and the slider's)
                and the window colour hue table 0x4B0C (96 bytes, 0x0603B30C)
  X018.BIN      (0x06088000) the slider's track (80 x 8) at 0x0608A512 and knob (16 x 16) at 0x0608A454, LZSS, 8-bit pixels
  X5*.BIN       the text font (the base font of the banks, 224 glyphs x 26 bytes at +0x30), for fontttf.py
Displayed colours are Beetle's: a sprite colour (v << 3) x 31/32, a background (VDP2) colour v << 3.
"""
import os, sys, struct, zlib, hashlib, json

HERE = os.path.dirname(os.path.abspath(__file__))
VERSION = 1
GENERATOR = 2                    # bump when the cut or the font changes: the cache is keyed by it too (2: a font for each device scale, see FONT_SCALES)
# (10 Dec 2026) the page draws one game pixel as k whole device pixels (k = 1 ... 6: build/config.js layout()). The font's outlines are grid-snapped to
# the lines of THAT scale (fontttf.make_ttfs), one file each: sf3text.ttf is k = 2, the others sf3text_k<k>.ttf
FONT_SCALES = (1, 2, 3, 4, 5, 6)
font_file = lambda k: 'sf3text.ttf' if k == 2 else 'sf3text_k%d.ttf' % k
HUES = 24


# ---- the disc ---------------------------------------------------------------------------------------------------------
def track1(path):
    """the first data track of a disc image: a .cue's first FILE, else PATH itself"""
    if not path.lower().endswith('.cue'):
        return path
    import re
    base = os.path.dirname(os.path.abspath(path))
    with open(path, encoding='utf-8', errors='replace') as f:
        for ln in f:
            m = re.match(r'\s*FILE\s+"([^"]+)"', ln) or re.match(r'\s*FILE\s+(\S+)', ln)
            if m:
                return os.path.join(base, m.group(1))
    raise ValueError(path + ': a .cue that names no file')


def _iso(path):
    for d in (os.path.join(HERE, '..', 'disc'), HERE):
        if os.path.isfile(os.path.join(d, 'iso.py')):
            sys.path.insert(0, d)
            try:
                from iso import Iso
            finally:
                sys.path.pop(0)
            return Iso(track1(path))
    raise ImportError('tools/disc/iso.py not found')


def read_sources(disc_path):
    """the files the theme is cut from: {name: bytes}; the first X5 bank stands for the font"""
    iso = _iso(disc_path)
    want = ('X4SF3WK.BIN', 'X003.BIN', 'X018.BIN')
    out, x5 = {}, None
    for f in iso.walk():
        n = f['name']
        if n in want:
            out[n] = iso.read(f['lba'], f['size'])
        elif x5 is None and n.startswith('X5') and n.endswith('.BIN'):
            x5 = iso.read(f['lba'], f['size'])
    miss = [n for n in want if n not in out]
    if miss or x5 is None:
        raise ValueError('not an SF3 scenario 3 disc: missing ' + ', '.join(miss + ([] if x5 else ['X5*.BIN'])))
    out['X5'] = x5
    return out


def source_hash(src):
    h = hashlib.sha1(b'sf3theme%d' % GENERATOR)
    for k in sorted(src):
        h.update(k.encode()); h.update(hashlib.sha1(src[k]).digest())
    return h.hexdigest()[:16]


def base_font(x5):
    """the 224 x 26-byte base font of an X5 bank (the S2/S3 layout: a header of 12 words, the first 0x00200030)"""
    if struct.unpack_from('>I', x5, 0)[0] != 0x00200030:
        raise ValueError('the font bank is not the S2/S3 layout')
    return x5[0x30:0x30 + 224 * 26]


# ---- SF3's word LZSS (1ST 0x06012FF8; tools/port/wlzss.py) --------------------------------------------------------------
def lzss(data, off=0):
    """16-bit big-endian words: a control word, then 16 items from its top bit: 0 a literal word, 1 a reference word
    (distance << 5 | length - 2) copying length (2..33) words from distance words back; reference 0 ends. -> bytes"""
    out = []
    p = off
    while True:
        (ctl,) = struct.unpack_from('>H', data, p); p += 2
        for k in range(16):
            (v,) = struct.unpack_from('>H', data, p); p += 2
            if not ctl >> (15 - k) & 1:
                out.append(v)
            elif v == 0:
                return struct.pack('>%dH' % len(out), *out)
            else:
                d, n = v >> 5, (v & 31) + 2
                if d > len(out):
                    raise ValueError('LZSS reference before the start')
                for _ in range(n):
                    out.append(out[-d])


# ---- colours ------------------------------------------------------------------------------------------------------------
def sprite_rgb(w):
    return tuple(((w >> k & 31) << 3) * 31 >> 5 for k in (0, 5, 10))


def layer_rgb(w):
    return tuple((w >> k & 31) << 3 for k in (0, 5, 10))


def hex_rgb(c):
    return '#%02x%02x%02x' % c


def turn(w, hue, bright, t):
    """X003 x003_window_colours 0x06036B40 on one colour word: the hue step (0-23, 12 = no turn) of the table t (96) and the
    brightness - 8 added"""
    k = (hue + 12) % 24 * 4
    t0, t1, t2 = t[k % 96], t[(k + 32) % 96], t[(k + 64) % 96]
    add = bright - 8
    r, g, b = w & 31, w >> 5 & 31, w >> 10 & 31
    x = (t0 * r + t2 * g + t1 * b) // 31 + add
    y = (t1 * r + t0 * g + t2 * b) // 31 + add
    z = (t2 * r + t1 * g + t0 * b) // 31 + add
    cl = lambda v: 0 if v < 0 else 31 if v > 31 else v
    return cl(z) << 10 | cl(y) << 5 | cl(x)


# ---- PNG (zlib + struct) -------------------------------------------------------------------------------------------------
def png(w, h, rows, mode):
    """mode 'L' (a byte a pixel), 'RGB' or 'RGBA' (tuples); rows: h lists of w values"""
    ct, bpp = {'L': (0, 1), 'RGB': (2, 3), 'RGBA': (6, 4)}[mode]
    raw = bytearray()
    for r in rows:
        raw.append(0)
        if bpp == 1:
            raw += bytes(r)
        else:
            for px in r:
                raw += bytes(px)

    def chunk(t, d):
        c = struct.pack('>I', len(d)) + t + d
        return c + struct.pack('>I', zlib.crc32(t + d) & 0xFFFFFFFF)
    return b'\x89PNG\r\n\x1a\n' + chunk(b'IHDR', struct.pack('>IIBBBBB', w, h, 8, ct, 0, 0, 0)) \
        + chunk(b'IDAT', zlib.compress(bytes(raw), 9)) + chunk(b'IEND', b'')


# ---- the cut --------------------------------------------------------------------------------------------------------------
def cut(src):
    """everything the page needs, from the source files: a dict of plain values"""
    k4, x3, x18 = src['X4SF3WK.BIN'], src['X003.BIN'], src['X018.BIN']
    ptr = lambda i: struct.unpack_from('>I', k4, 4 * i)[0] - 0x2E0000
    be = lambda b, o, n: list(struct.unpack_from('>%dH' % n, b, o))
    # the window palette (colour RAM 0x700-0x7FF) and the frame's 32 colours + tiles
    winpal = be(lzss(k4, ptr(0)), 0, 0x100)
    tab = ptr(3)
    blk = struct.unpack_from('>I', k4, tab + 0x124)[0] - 0x2E0000
    framepal = be(k4, blk, 32)
    tiles = k4[blk + 0x40:blk + 0x600]
    # text colours, slider colours: colour RAM 0x000-0x0DF
    textpal = be(x3, 0x4780, 0xE0)
    hue = list(x3[0x4B0C:0x4B0C + 96])
    # the frame: 8 tiles of 8 x 8, 4 bits a pixel, VDP1 0x0BD40 TL, TR, BL, BR, 0x0BDC0 top, 0x0BDE0 bottom, 0x0BE00 left, 0x0BE20 right
    nine = [[0] * 24 for _ in range(24)]
    for off, (tx, ty) in ((0x00, (0, 0)), (0x20, (16, 0)), (0x40, (0, 16)), (0x60, (16, 16)), (0x80, (8, 0)), (0xA0, (8, 16)),
                          (0xC0, (0, 8)), (0xE0, (16, 8))):
        for y in range(8):
            for x in range(8):
                b = tiles[off + (y * 8 + x) // 2]
                nine[ty + y][tx + x] = b & 15 if x & 1 else b >> 4
    # the body: NBG1's map (64 words a row, 40 x 30 used) over the cells (8 x 8, 8 bits, 0x20-byte steps from VDP2 0x42000)
    cells = lzss(k4, ptr(1))
    mp = lzss(k4, ptr(2))
    body = [[0] * 320 for _ in range(240)]
    for my in range(30):
        for mx in range(40):
            pn = (struct.unpack_from('>H', mp, (my * 64 + mx) * 2)[0] + 0x7100) & 0xFFFF
            if pn >> 12 != 7:
                raise ValueError('the window body map is not what the game loads')
            base = (pn & 0xFFF) * 0x20 - 0x100 * 0x20
            for y in range(8):
                body[my * 8 + y][mx * 8:mx * 8 + 8] = cells[base + y * 8:base + y * 8 + 8]
    # the slider (X018 loaded at 0x06088000), 8 bits a pixel
    track = lzss(x18, 0x0608A512 - 0x06088000)[:640]
    knob = lzss(x18, 0x0608A454 - 0x06088000)[:256]
    return dict(winpal=winpal, framepal=framepal, textpal=textpal, hue=hue, frame=nine, body=body, track=track, knob=knob)


def _slider_word(c, v):
    return c['textpal'][v] if v < 0xE0 else c['framepal'][v - 0xE0] if v < 0x100 else 0


def make(disc_path, out_dir, src=None):
    """cut the theme from the S3 disc into out_dir; the manifest (also written there as manifest.json)"""
    src = src or read_sources(disc_path)
    c = cut(src)
    os.makedirs(out_dir, exist_ok=True)
    fp = c['framepal']
    rows = [[sprite_rgb(fp[p]) + (255,) if p else (0, 0, 0, 0) for p in r] for r in c['frame']]
    files = {'frame9.png': png(24, 24, rows, 'RGBA'), 'frame9_index.png': png(24, 24, c['frame'], 'L')}
    bp = c['winpal']
    files['body.png'] = png(320, 240, [[layer_rgb(bp[p]) for p in r] for r in c['body']], 'RGB')
    files['body_index.png'] = png(320, 240, c['body'], 'L')
    for name, data, w, h in (('track', c['track'], 80, 8), ('knob', c['knob'], 16, 16)):
        rows = [[sprite_rgb(_slider_word(c, data[y * w + x])) + (255,) if data[y * w + x] else (0, 0, 0, 0) for x in range(w)]
                for y in range(h)]
        files[name + '.png'] = png(w, h, rows, 'RGBA')
    import fontttf
    for k, data in fontttf.make_ttfs(base_font(src['X5']), FONT_SCALES).items():
        files[font_file(k)] = data
    for n, d in files.items():
        tmp = os.path.join(out_dir, n + '.tmp')
        with open(tmp, 'wb') as f:
            f.write(d)
        os.replace(tmp, os.path.join(out_dir, n))
    tp = c['textpal']
    text = lambda i: hex_rgb(sprite_rgb(tp[i]))
    fill = sprite_rgb(tp[7])
    man = {
        'version': VERSION, 'ready': True, 'disc': source_hash(src), 'dir': os.path.abspath(out_dir),
        'font': {'family': 'SF3 Text', 'url': '/theme/sf3text.ttf', 'scales': {str(k): '/theme/' + font_file(k) for k in FONT_SCALES}},
        'frame': {'url': '/theme/frame9.png', 'slice': [8, 8, 8, 8], 'index_url': '/theme/frame9_index.png'},
        'body': {'url': '/theme/body.png', 'index_url': '/theme/body_index.png'},
        'track': {'url': '/theme/track.png', 'cap': [4, 4]},
        'knob': {'url': '/theme/knob.png'},
        # X003 x003_box 0x0603A5AC: the box under the window is 0xF39C (a grey of 28 x 8 = 224) half-transparent, the two outlines
        # a pixel apart are the cursor's text colour 6
        'cursor': {'fill': 'rgba(%d,%d,%d,0.5)' % layer_rgb(0xF39C), 'line': text(6), 'gap': 1},
        'text': {'fill': text(7), 'outline': 'rgba(%d,%d,%d,0.21875)' % fill, 'shadow': text(8), 'heading': text(6),
                 'tag': text(5), 'dim': text(15)},
        'window': {'hues': [hex_rgb(sprite_rgb(turn(fp[9], h, 8, c['hue']))) for h in range(HUES)],
                   'brightness_step': 1, 'default': {'colour': 12, 'brightness': 8, 'transparency': 8},
                   # for a page that turns the art itself (the game's own rule, x003_window_colours): the table, the 15-bit colour
                   # words of the frame (16) and body (the used ones) as the disc has them, 'sprite' for the frame, 'layer' body
                   'hue_table': c['hue'], 'frame_words': fp[:16], 'body_words': bp[:0x100]},
    }
    tmp = os.path.join(out_dir, 'manifest.json.tmp')
    with open(tmp, 'w', encoding='utf-8', newline='\n') as f:
        json.dump(man, f)
    os.replace(tmp, os.path.join(out_dir, 'manifest.json'))
    return man


# ---- the cache the server uses ---------------------------------------------------------------------------------------------
_memo = {}


def current(disc_path, theme_root):
    """the manifest for the disc (made once, then read from <theme_root>/<hash>/); {'version': 1, 'ready': False} with no S3 disc
    or when the cut fails (the page then keeps the plain builder look)"""
    off = {'version': VERSION, 'ready': False}
    if not disc_path:
        return off
    try:
        t = track1(disc_path)
        key = (os.path.normcase(os.path.abspath(t)), os.path.getmtime(t), os.path.getsize(t))
    except (OSError, ValueError):
        return off
    if key in _memo:
        return _memo[key]
    try:
        src = read_sources(disc_path)
        d = os.path.join(theme_root, source_hash(src))
        mf = os.path.join(d, 'manifest.json')
        man = None
        if os.path.isfile(mf):
            try:
                man = json.load(open(mf, encoding='utf-8'))
                if not (man.get('ready') and all(os.path.isfile(os.path.join(d, os.path.basename(u))) for u in
                                                 (man['font']['url'], man['frame']['url'], man['body']['url'], man['track']['url'],
                                                  man['knob']['url']))):
                    man = None
                else:
                    man['dir'] = os.path.abspath(d)
            except (OSError, ValueError, KeyError):
                man = None
        man = man or make(disc_path, d, src)
    except Exception as ex:
        sys.stderr.write('theme: %s\n' % ex)
        man = off
    _memo[key] = man
    return man


if __name__ == '__main__':
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    out = sys.argv[2] if len(sys.argv) > 2 else os.path.join(os.getcwd(), 'theme_out')
    print(json.dumps({k: v for k, v in make(sys.argv[1], out).items() if k != 'window'}, indent=1))
