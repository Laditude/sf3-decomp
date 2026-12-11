"""Tests for theme.py (standard library only): python tools/builder/test_theme.py (prints OK).
Runs make() on the S3 disc from the environment (SF3_THEME_DISC, else SF3_DISCS' S3) and skips when there is none. The pixel
equality check against the mockup's cuts (the private art folder, SF3_THEME_MOCKUP or the project's Work/sf3pc/mockups/art) runs
when those files exist. No disc data is ever written into the repo: the output goes to a temp folder."""
import json, os, struct, sys, tempfile, zlib
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import theme, fontttf

# without a disc: nothing is ready, and the answer is the contract's "not ready"
assert theme.current('', tempfile.gettempdir()) == {'version': 1, 'ready': False}
assert theme.current(os.path.join(tempfile.gettempdir(), 'no_such_disc.cue'), tempfile.gettempdir()) == {'version': 1, 'ready': False}

# the LZSS reader: a literal word, a reference (distance 1, length 3), the end
data = struct.pack('>HHHHH', 0b0110000000000000, 0x1234, (1 << 5) | 1, 0, 0)
assert theme.lzss(data) == struct.pack('>4H', *[0x1234] * 4)

# a PNG round trip
def read_png(b):
    assert b[:8] == b'\x89PNG\r\n\x1a\n'
    p, idat, hdr = 8, b'', None
    while p < len(b):
        n, t = struct.unpack_from('>I4s', b, p)
        d = b[p + 8:p + 8 + n]
        assert zlib.crc32(t + d) & 0xFFFFFFFF == struct.unpack_from('>I', b, p + 8 + n)[0]
        if t == b'IHDR': hdr = struct.unpack('>IIBBBBB', d)
        if t == b'IDAT': idat += d
        p += 12 + n
    w, h, bd, ct = hdr[:4]
    bpp = {0: 1, 2: 3, 6: 4}[ct]
    raw = zlib.decompress(idat)
    rows, prev = [], bytearray(w * bpp)
    for y in range(h):
        f = raw[y * (w * bpp + 1)]
        line = bytearray(raw[y * (w * bpp + 1) + 1:(y + 1) * (w * bpp + 1)])
        for i in range(len(line)):
            a = line[i - bpp] if i >= bpp else 0
            up = prev[i]
            c = prev[i - bpp] if i >= bpp else 0
            if f == 1: line[i] = (line[i] + a) & 255
            elif f == 2: line[i] = (line[i] + up) & 255
            elif f == 3: line[i] = (line[i] + (a + up) // 2) & 255
            elif f == 4:
                pa, pb, pc = abs(up - c), abs(a - c), abs(a + up - 2 * c)
                line[i] = (line[i] + (a if pa <= pb and pa <= pc else up if pb <= pc else c)) & 255
        rows.append(bytes(line)); prev = line
    return w, h, ct, b''.join(rows)

px = [[(1, 2, 3, 4), (5, 6, 7, 8)]]
assert read_png(theme.png(2, 1, px, 'RGBA')) == (2, 1, 6, bytes(range(1, 9)))
assert read_png(theme.png(3, 1, [[0, 9, 255]], 'L')) == (3, 1, 0, bytes([0, 9, 255]))

# the hue rule: with the table's step 12 nothing turns, brightness adds
t = [31 - i for i in range(32)] + [0] * 32 + list(range(32))
w = 31 | 20 << 5 | 10 << 10
assert theme.turn(w, 12, 8, t) == w
assert theme.turn(w, 12, 9, t) == min(31, 31 + 1) | 21 << 5 | 11 << 10

disc = os.environ.get('SF3_THEME_DISC') or (json.loads(os.environ.get('SF3_DISCS') or '{}').get('S3'))
if not disc or not os.path.exists(disc):
    print('OK (no S3 disc in SF3_THEME_DISC / SF3_DISCS: the disc checks skipped)')
    sys.exit(0)
out = tempfile.mkdtemp(prefix='sf3theme_')
man = theme.make(disc, out)
assert man['version'] == 1 and man['ready'] is True and man['disc'] and os.path.abspath(out) == man['dir']
for k in ('font', 'frame', 'body', 'track', 'knob', 'cursor', 'text', 'window'):
    assert k in man, k
assert man['font'] == {'family': 'SF3 Text', 'url': '/theme/sf3text.ttf'}
assert man['frame']['slice'] == [8, 8, 8, 8] and man['track']['cap'] == [4, 4] and man['cursor']['gap'] == 1
assert len(man['window']['hues']) == 24 and man['window']['default'] == {'colour': 12, 'brightness': 8, 'transparency': 8}
for k in ('fill', 'outline', 'shadow', 'heading', 'tag', 'dim'):
    assert k in man['text']
assert json.load(open(os.path.join(out, 'manifest.json'))) == man
sizes = {'frame9.png': (24, 24), 'body.png': (320, 240), 'track.png': (80, 8), 'knob.png': (16, 16), 'frame9_index.png': (24, 24),
         'body_index.png': (320, 240)}
for n, s in sizes.items():
    assert read_png(open(os.path.join(out, n), 'rb').read())[:2] == s, n
tt = open(os.path.join(out, 'sf3text.ttf'), 'rb').read()
tabs = fontttf.read_tables(tt)
assert struct.unpack_from('>H', tabs['maxp'], 4)[0] > 80 and 0x41 in fontttf.read_cmap(tabs['cmap'])
# the cache: a second call answers from the folder it made
theme._memo.clear()
root = os.path.dirname(out)
m2 = theme.current(disc, os.path.join(out, 'cache'))
assert m2['ready'] and os.path.isfile(os.path.join(out, 'cache', m2['disc'], 'manifest.json'))
assert m2['disc'] == man['disc']

mock = os.environ.get('SF3_THEME_MOCKUP') or 'P:/Projects/Modding - SF3 Project/Work/sf3pc/mockups/art'
if os.path.isfile(os.path.join(mock, 'frame9.png')):
    for n in sizes:
        a = read_png(open(os.path.join(out, n), 'rb').read())
        b = read_png(open(os.path.join(mock, n), 'rb').read())
        assert a == b, 'not pixel-identical to the mockup: ' + n
    pal = json.load(open(os.path.join(mock, 'palettes.json')))
    assert man['window']['hue_table'] == pal['hue'][:96] and man['window']['frame_words'] == pal['frame']
    print('OK (disc cut, pixel-identical to the mockup)')
else:
    print('OK (disc cut; the mockup files are not here: the pixel comparison skipped)')
