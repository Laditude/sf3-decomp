"""The Synchronology's switch emblem's file, _EMBLEM.BIN (switch OPT_SYNC_EMBLEM; decomp/include/sync_emblem.h): the overlay
(decomp/s3/emblem.c compiled as the modules are, hybrid.py's flags and the build's HYBRID_EXTRA_CFLAGS, linked at 0x06078000,
its entry first), its table, the three emblems and the tune, made from the player's discs at build time: only the film frames'
numbers and the processing's parameters are in the repository.

    python -I tools/decomp/emblem_build.py [--disc S1=IMAGE] [--disc S3=IMAGE] [--disc PD=IMAGE] [--out DIR] [--modules MODS]
                                           [--preview] [--pc-out FILE]

The pictures (the owner, 13 Dec 2026, EM7 B / EM8 A; the approved picture Work/runs/emblem_transition_mockup_v2.png): video
frames 617 (the Republic's clover coin, Scenario 1), 648 (the Imperial triangle shield, Scenario 2) and 480 (Julian's three
orbs, Scenario 3) of Scenario 1's opening film F3.CPK (the Premium Disc's F31OP.CPK is the same file), as the frames are
numbered in bprep_build.FILM_FRAMES (the n-th video frame of the film's first clip). The coins are the frames as they are;
the orbs are cut to their lit box (pixels whose brightest channel is above 24), scaled by 0.81 with Pillow's Lanczos filter
(written out here: 8-bit fixed point, the horizontal pass first) and put on black with their centre on the Republic coin's
lit box's centre. Each is 256 colours (bprep_build.quantise: median cut by count on the 15-bit colours, black colour 0) of
its 320 x 224 frame, with 8 black rows above and below (320 x 240).

The tune (EM1, EM2 A, EM9 C; the lead's round 3, Work/tmp/emblem/dong3.py): the first 4.0 s of Scenario 3's opening film
F33OP.CPK (its 8-bit stereo, 22,050 Hz: each audio chunk the left samples, then the right), mono (L + R) / 2; split by FFT
at zero phase into a low band (weight 1 below 200 Hz, 0 above 300 Hz, a raised cosine between) and the rest; the low band
held to 1.95 s, then cos^2 to 0 at 3.7 s; the two summed; an FFT low-pass at 5,000 Hz; every second sample (11,025 Hz); a
0.4 s cos^2 fade at the end; rounded (half to even) to 8 bits: 44,100 samples. It goes in a tone bank of its own (one voice,
one layer: the S3 disc's first plain one-shot 8-bit voice of SOUND.DAT's tone bank 1 as the pattern, with its tables; its
sample this one, base note 84 so key 60 plays it at 11,025 Hz) and a one-note sequence bank (tone bank 2, program 0, key 60,
velocity 127, the note held past the sample's end, the song's end after it).

The PC's pictures (EM10 B, 13 Dec 2026: "frames averaged lanczos 4x"; the emblem2 log's round 3 (b), Work/tmp/emblem/up.py):
for each emblem the full-colour average of its still frames (Republic 617-628, Imperial 640-654, the orbs 475-484: the runs
round the chosen frame where neighbouring frames differ by less than 2 of 255 on average), rounded to 8 bits, enlarged 4x
with Lanczos to 1280 x 896 (the orbs cut to their lit box in the average and resized once by 0.81 x 4, their centre at the
Republic frame's lit box's centre: round((x + 0.5) * 4 - w / 2)); no other filter. They go in a file of their own,
emblem_4x.bin ('EM4X', u16 version 1, u16 count, u16 width, u16 height, big-endian; then each picture's RGB rows, in the
order republic, imperial, orbs), which SF3PC's install puts beside its layout and its window draws (sync_emblem.h); never in
_EMBLEM.BIN, so a Saturn image never carries them. --pc-out FILE writes it; the builder's runs write DIR/emblem_4x.bin when
EMBLEM_PC=1 (SF3PC's installer sets it).

Standard library only (the builder runs this under python -I): tools/video/cinepak_lite.py decodes the frames; the FFT is a
plain mixed-radix one (88,200 = 2^3 3^2 5^2 7^2 points). The pictures and the tune are kept in SF3_WORK/tmp/emblem_cache
under a key of the source files, this tool and sync_emblem.h, so the builder's several calls make them once.

--disc S1|S3|PD=IMAGE: the player's discs (.cue or the track); default the builder's linked discs (SF3_DISCS), else the
project's originals (x5lib). The pictures come from the S1 disc, else the PD's; the tune from the S3 disc, else the PD's
film with the S3 disc's SOUND.DAT. --modules MODS: the image's relinked engine (its 1ST.BIN.map): every 1ST function the
overlay calls must be pinned there.
DIR (default Work/decomp_build/S3/emblem): _EMBLEM.BIN, emblem.map, emblem.txt (sizes), cflags.txt; --preview: the pictures as
shown (preview_<name>.ppm, 320 x 240) and the tune as played (preview_tune.wav, 16-bit: the 8-bit values x 256)."""
import os, re, sys, json, math, cmath, struct, shutil, hashlib, argparse, tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
sys.path[:0] = [HERE, os.path.join(ROOT, 'emu'), os.path.join(ROOT, 'tools', 'disc'), os.path.join(ROOT, 'tools', 'text'),
                os.path.join(ROOT, 'tools', 'video')]
import hybrid                                              # noqa: E402
import bprep_build as bp                                   # noqa: E402
from paths import WORK                                     # noqa: E402

NAME = '_EMBLEM.BIN'
OUT = os.path.join(WORK, 'decomp_build', 'S3', 'emblem')
SRC = os.path.join(ROOT, 'decomp', 's3', 'emblem.c')
INC = os.path.join(ROOT, 'decomp', 'include')
HDR = os.path.join(INC, 'sync_emblem.h')
SECTOR = 2048


def header():
    """the constants of sync_emblem.h this tool shares with the C"""
    t = open(HDR, encoding='utf-8').read()
    out = {}
    for k in ('EMBLEM_BASE', 'EMBLEM_CODE_BYTES', 'EMBLEM_MAGIC', 'EMBLEM_VERSION', 'EMBLEM_BANKS', 'EMBLEM_NONE', 'EMBLEM_BUF',
              'EMBLEM_PIC_W', 'EMBLEM_PIC_H', 'EMBLEM_PIC_COLOURS', 'EMBLEM_PIC_STRIDE', 'EMBLEM_TON_MAX', 'EMBLEM_SEQ_MAX'):
        out[k] = int(re.search(r'#define\s+' + k + r'\s+(0x[0-9A-Fa-f]+|\d+)', t).group(1).rstrip('u'), 0)
    m = re.search(r'#define\s+EMBLEM_TABLE_OFS\s+\(EMBLEM_CODE_BYTES - (0x[0-9A-Fa-f]+)\)', t)
    out['EMBLEM_TABLE_OFS'] = out['EMBLEM_CODE_BYTES'] - int(m.group(1), 16)
    return out


H = header()

# ---- what the owner chose (13 Dec 2026): only numbers --------------------------------------------------------------
PICTURES = (('republic', 617, 1.0), ('imperial', 648, 1.0), ('orbs', 480, 0.81))   # (name, video frame, scale)
BANK_PIC = (2, 0, 1)                    # bank 0 (S3): the orbs, bank 1 (S1): the Republic, bank 2 (S2): the Imperial shield
CENTRE_ON = 'republic'                  # a scaled emblem's centre: this frame's lit box's
LIT = 24                                # a pixel is lit when its brightest channel is above this
FILM_PICS = {'S1': 'F3.CPK', 'PD': 'F31OP.CPK'}
FILM_TUNE = {'S3': 'F33OP.CPK', 'PD': 'F33OP.CPK'}
TUNE = dict(seconds=4.0, rate=22050, low_full=200.0, low_none=300.0, hold=1.95, gone=3.7, lowpass=5000.0, end_fade=0.4)
NOTE_KEY, NOTE_BASE, NOTE_GATE, SONG_TICKS = 60, 84, 408, 420     # key 60 at base 84: 11,025 Hz; ticks at 48 a beat, 96 a second
SONG_RES, SONG_US = 48, 500000
PC_STILLS = {'republic': (617, 628), 'imperial': (640, 654), 'orbs': (475, 484)}     # (EM10 B) the still runs averaged
PC_UP = 4
PC_MAGIC, PC_VERSION = b'EM4X', 1

# ---- (16 Dec 2026, sycl) the Synchronology's chapters (decomp/include/sync_chapters.h): only numbers ------------------------
# The cards (the owner's SYC1 "A)": all four in Scenario 1's card style): chapter -> the stile of Scenario 1's STTL1.SPR (1-7,
# 288 x 96, 16-bit, at n * 0xD800; the "End" mark, 48 x 48, its first 0x1200 bytes). Chapters 1 and 2 are S1's own cards
# ("Nightmare in the Floating City of Saraband", "Cross-Continental Railway"). Chapters 3 ("Uninvited Guests") and 4 ("The Plans
# of Traitors") are the new cards made from the same file at build time by tools/sync/chapter_cards.py (helper sycc), with the
# drawn capital U (the owner's SYC6 "A)", 16 Dec): CARD_NEW. With CARD_NEW empty they show S1's own stiles of CARD_STILES.
CARD_STILES = {1: 1, 2: 2, 3: 3, 4: 4}
CARD_NEW = (3, 4)
CARD_U = 'drawn'
STTL = 'STTL1.SPR'
STILE_W, STILE_H, STILE_BYTES = 288, 96, 0xD800
MARK_W, MARK_H, MARK_BYTES = 48, 48, 0x1200
# where the games' card puts them (lib_town3.c sc_title_card: VDP1 quads centred on (0, -16) and (0, 64) from the 320 x 224
# screen's centre (160, 112)), in the 320 x 240 picture (8 black rows above the 224)
STILE_AT = (160 - STILE_W // 2, 112 - 16 - STILE_H // 2 + 8)
MARK_AT = (160 - MARK_W // 2, 112 + 64 - MARK_H // 2 + 8)
# The summaries (the owner's SYC3: "can we have the text from all chapter ends prior to our inserted chapter end, and just run
# them back to back?"): each chapter's games' own chapter ends inside it, in story order, as (disc, text bank, the disc's
# message id): S1's chapter 1 end (X1BTL105, battle B5), S2's chapter 1 end (X1FED45, 83.2), S1's chapter 2 end (X1END2,
# scene 72), S1's chapter 3 end (X1END3, scene 97, its bank X5BTL115's), S2's chapter 2 end (X1EV210 part D). The C ids the
# scenes show are these plus the port's shift (S1 0x135: C 0x99A-0x99C, 0x97F-0x981, 0x9E1-0x9E3; S2 C 0x9E0, 0x9D8)
SUMMARIES = {1: (),
             2: (('S1', 'X5BTL105', 0x865), ('S1', 'X5BTL105', 0x866), ('S1', 'X5BTL105', 0x867)),
             3: (('S2', 'X5BTL205', 0x941), ('S1', 'X5END2', 0x84A), ('S1', 'X5END2', 0x84B), ('S1', 'X5END2', 0x84C)),
             4: (('S1', 'X5BTL115', 0x8AC), ('S1', 'X5BTL115', 0x8AD), ('S1', 'X5BTL115', 0x8AE), ('S2', 'X5B210EV', 0x93E))}
CHAPTERS = 4


# ---- the pictures ---------------------------------------------------------------------------------------------------

def lit_box(rows):
    """(x0, x1, y0, y1) of the pixels whose brightest channel is above LIT (inclusive)"""
    xs, ys = [], []
    for y, r in enumerate(rows):
        for x, p in enumerate(r):
            if max(p) > LIT: xs.append(x); ys.append(y)
    return min(xs), max(xs), min(ys), max(ys)


def _sinc(x):
    if x == 0.0: return 1.0
    x = x * math.pi
    return math.sin(x) / x


def _lanczos(x):
    return _sinc(x) * _sinc(x / 3) if -3.0 <= x < 3.0 else 0.0


def _coeffs(n_in, n_out):
    """Pillow's precompute_coeffs (the box the whole input) and normalize_coeffs_8bpc: [(first input, [fixed-point weights])]"""
    scale = n_in / n_out
    fs = max(scale, 1.0)
    support, ss = 3.0 * fs, 1.0 / fs
    out = []
    for xx in range(n_out):
        centre = (xx + 0.5) * scale
        lo = max(int(centre - support + 0.5), 0)
        hi = min(int(centre + support + 0.5), n_in) - lo
        k = [_lanczos((x + lo - centre + 0.5) * ss) for x in range(hi)]
        ww = 0.0
        for v in k: ww += v
        if ww != 0.0: k = [v / ww for v in k]
        out.append((lo, [int(-0.5 + v * (1 << 22)) if v < 0 else int(0.5 + v * (1 << 22)) for v in k]))
    return out


def _clip8(v):
    v >>= 22
    return 0 if v < 0 else 255 if v > 255 else v


def lanczos(rows, w, h):
    """rows of (r, g, b) resized to w x h as Pillow's Image.resize(LANCZOS) does it for an RGB picture"""
    cx, cy = _coeffs(len(rows[0]), w), _coeffs(len(rows), h)
    mid = []
    for r in rows:
        line = []
        for lo, k in cx:
            s = [1 << 21] * 3
            for i, kv in enumerate(k):
                p = r[lo + i]
                s[0] += p[0] * kv; s[1] += p[1] * kv; s[2] += p[2] * kv
            line.append((_clip8(s[0]), _clip8(s[1]), _clip8(s[2])))
        mid.append(line)
    out = []
    for lo, k in cy:
        line = []
        for x in range(w):
            s = [1 << 21] * 3
            for i, kv in enumerate(k):
                p = mid[lo + i][x]
                s[0] += p[0] * kv; s[1] += p[1] * kv; s[2] += p[2] * kv
            line.append((_clip8(s[0]), _clip8(s[1]), _clip8(s[2])))
        out.append(line)
    return out


def pictures(track, label):
    """[(name, blob, pal, idx)] from the film on TRACK (FILM_PICS[label]), or [] when the disc has no such film"""
    import cinepak_lite
    raw = bp.tomega(track, FILM_PICS[label])
    if not raw: return []
    f = cinepak_lite.split_clips(raw)[0][1]
    want = sorted({n for _, n, _ in PICTURES})
    if len(f.video()) <= want[-1]: sys.exit(f'{label} disc: its {FILM_PICS[label]} has too few frames')
    frames = cinepak_lite.frames_at(f, want)
    fw, fh = len(frames[want[0]][0]), len(frames[want[0]])
    if (fw, fh) != (H['EMBLEM_PIC_W'], 224): sys.exit(f'{label} disc: {FILM_PICS[label]} is {fw} x {fh}, not 320 x 224')
    cn = dict((n, f_) for n, f_, _ in PICTURES)[CENTRE_ON]
    x0, x1, y0, y1 = lit_box(frames[cn])
    tx, ty = (x0 + x1) / 2, (y0 + y1) / 2
    out = []
    for name, n, scale in PICTURES:
        fr = frames[n]
        if scale != 1.0:
            a0, a1, b0, b1 = lit_box(fr)
            crop = [r[a0:a1 + 1] for r in fr[b0:b1 + 1]]
            nw, nh = round(len(crop[0]) * scale), round(len(crop) * scale)
            sc = lanczos(crop, nw, nh)
            px, py = round(tx - (nw - 1) / 2), round(ty - (nh - 1) / 2)
            fr = [[(0, 0, 0)] * fw for _ in range(fh)]
            for y in range(nh):
                if 0 <= py + y < fh:
                    for x in range(nw):
                        if 0 <= px + x < fw: fr[py + y][px + x] = sc[y][x]
        rows = [[(p[0] >> 3) | (p[1] >> 3) << 5 | (p[2] >> 3) << 10 for p in r] for r in fr]
        pal, idx = bp.quantise(rows)
        pad = (H['EMBLEM_PIC_H'] - fh) // 2
        idx = [[0] * fw for _ in range(pad)] + idx + [[0] * fw for _ in range(H['EMBLEM_PIC_H'] - fh - pad)]
        blob = struct.pack('>%dH' % H['EMBLEM_PIC_COLOURS'], *pal) + bytes(i for r in idx for i in r)
        out.append((name, blob, pal, idx))
    return out


def preview(path, pal, idx):
    with open(path, 'wb') as f:
        f.write(b'P6 %d %d 255\n' % (len(idx[0]), len(idx)))
        f.write(bytes(v for r in idx for i in r for v in (x << 3 | x >> 2 for x in bp.rgb(pal[i]))))


def pc_pictures(track, label):
    """(w, h, [RGB bytes]) of the PC's 4x pictures from the film on TRACK, in PICTURES' order; None when the disc has no such film"""
    import cinepak_lite
    raw = bp.tomega(track, FILM_PICS[label])
    if not raw: return None
    f = cinepak_lite.split_clips(raw)[0][1]
    want = sorted({n for a, b in PC_STILLS.values() for n in range(a, b + 1)} | {dict((n, f_) for n, f_, _ in PICTURES)[CENTRE_ON]})
    if len(f.video()) <= want[-1]: sys.exit(f'{label} disc: its {FILM_PICS[label]} has too few frames')
    frames = cinepak_lite.frames_at(f, want)
    fw, fh = len(frames[want[0]][0]), len(frames[want[0]])
    x0, x1, y0, y1 = lit_box(frames[dict((n, f_) for n, f_, _ in PICTURES)[CENTRE_ON]])
    tx, ty = (x0 + x1) / 2, (y0 + y1) / 2
    W, Hh = fw * PC_UP, fh * PC_UP
    out = []
    for name, _, scale in PICTURES:
        a, b = PC_STILLS[name]
        k = b - a + 1
        avg = []
        for y in range(fh):
            line = []
            for x in range(fw):
                r = g = bl = 0
                for n in range(a, b + 1):
                    p = frames[n][y][x]
                    r += p[0]; g += p[1]; bl += p[2]
                line.append((min(255, max(0, round(r / k))), min(255, max(0, round(g / k))), min(255, max(0, round(bl / k)))))
            avg.append(line)
        if scale == 1.0:
            big = lanczos(avg, W, Hh)
        else:
            a0, a1, b0, b1 = lit_box(avg)
            crop = [r[a0:a1 + 1] for r in avg[b0:b1 + 1]]
            nw, nh = round(len(crop[0]) * scale * PC_UP), round(len(crop) * scale * PC_UP)
            sc = lanczos(crop, nw, nh)
            px, py = round((tx + .5) * PC_UP - nw / 2), round((ty + .5) * PC_UP - nh / 2)
            big = [[(0, 0, 0)] * W for _ in range(Hh)]
            for y in range(nh):
                if 0 <= py + y < Hh:
                    for x in range(nw):
                        if 0 <= px + x < W: big[py + y][px + x] = sc[y][x]
        out.append(bytes(v for r in big for p in r for v in p))
    return W, Hh, out


def pc_file(path, discs=None):
    """the PC's emblem_4x.bin at PATH from the S1 disc's film (else the PD's), through the cache -> its report line"""
    src = next(((lb, tr) for lb, tr in ((lb, _disc(lb, discs)) for lb in ('S1', 'PD')) if tr and bp.tomega(tr, FILM_PICS[lb])), None)
    if not src:
        if os.path.exists(path): os.remove(path)
        return 'the PC\'s 4x pictures: none (no Scenario 1 or Premium Disc with the S1 opening film)'
    key = _sha(open(__file__, 'rb').read(), open(os.path.join(ROOT, 'tools', 'video', 'cinepak_lite.py'), 'rb').read(),
               _sha(bp.tomega(src[1], FILM_PICS[src[0]])), 'pc')
    cdir = os.environ.get('EMBLEM_CACHE') or os.path.join(WORK, 'tmp', 'emblem_cache')
    cp = os.path.join(cdir, key + '_4x.bin')
    if not os.path.isfile(cp):
        w, h, pics = pc_pictures(src[1], src[0])
        os.makedirs(cdir, exist_ok=True)
        with open(cp + '.part', 'wb') as f:
            f.write(PC_MAGIC + struct.pack('>HHHH', PC_VERSION, len(pics), w, h) + b''.join(pics))
        os.replace(cp + '.part', cp)
    os.makedirs(os.path.dirname(os.path.abspath(path)), exist_ok=True)
    shutil.copyfile(cp, path)
    w, h = struct.unpack_from('>HH', open(cp, 'rb').read(12), 8)
    return (f'the PC\'s 4x pictures: {path} ({os.path.getsize(path)} bytes, {w} x {h}, the still frames of {FILM_PICS[src[0]]} '
            f'from the {src[0]} disc averaged and enlarged {PC_UP}x; EM10 B)')


# ---- the tune -------------------------------------------------------------------------------------------------------

class FFT:
    """a plain mixed-radix FFT of N points (exp(-2 pi i k n / N), no scaling)"""
    def __init__(self, n):
        self.n, self.f, m, p = n, [], n, 2
        while m > 1:
            while m % p == 0: self.f.append(p); m //= p
            p += 1
        self.w = [complex(math.cos(2 * math.pi * k / n), -math.sin(2 * math.pi * k / n)) for k in range(n)]
        self.mat = {p: [[self.w[(n // p) * (r * q % p)] for r in range(p)] for q in range(p)] for p in set(self.f)}

    def __call__(self, x):
        return self._go(list(x), 0)

    def _go(self, x, d):
        n = len(x)
        if n == 1: return x
        p = self.f[d]
        m, s, w = n // p, self.n // n, self.w
        sub = [self._go(x[r::p], d + 1) for r in range(p)]
        out = [0j] * n
        if p == 2:
            a, b = sub
            for k in range(m):
                t = b[k] * w[k * s]
                out[k] = a[k] + t; out[k + m] = a[k] - t
            return out
        mat = self.mat[p]
        for k in range(m):
            t = [sub[0][k]] + [sub[r][k] * w[r * k * s] for r in range(1, p)]
            for q in range(p):
                row, acc = mat[q], t[0]
                for r in range(1, p): acc += t[r] * row[r]
                out[k + q * m] = acc
        return out


def rfft(fft, x):
    return fft(complex(v) for v in x)[:fft.n // 2 + 1]


def irfft(fft, y):
    """numpy.fft.irfft(y, n): the halves' imaginary parts at 0 and n/2 dropped, scaled 1/n"""
    n = fft.n
    y = list(y)
    y[0] = complex(y[0].real, 0.0); y[n // 2] = complex(y[n // 2].real, 0.0)
    full = [v.conjugate() for v in y] + [y[k] for k in range(n - n // 2 - 1, 0, -1)]
    return [v.real / n for v in fft(full)]


def film_audio(raw):
    """(rate, left, right) of a FILM's 8-bit audio (signed; a stereo chunk is its left samples, then its right)"""
    import cinepak_lite
    f = cinepak_lite.split_clips(raw)[0][1]
    ch, bits, comp = f.fdsc[21], f.fdsc[22], f.fdsc[23]
    rate = struct.unpack_from('>H', f.fdsc, 24)[0]
    if bits != 8 or comp != 0: sys.exit(f'the film\'s audio is not plain 8-bit ({bits} bits, compression {comp})')
    left, right = [], []
    for s in f.samples:
        if s[2] != 0xFFFFFFFF: continue
        d = struct.unpack(f'{s[1]}b', f.data[s[0]:s[0] + s[1]])
        if ch == 2:
            h = len(d) // 2
            left += d[:h]; right += d[h:]
        else:
            left += d; right += d
    return rate, left, right


def tune_samples(raw):
    """the clip as the owner approved it (dong3.py, round 3): 8-bit values at 11,025 Hz"""
    T = TUNE
    rate, left, right = film_audio(raw)
    if rate != T['rate']: sys.exit(f'the film\'s audio is {rate} Hz, not {T["rate"]}')
    n = int(T['seconds'] * rate)
    if len(left) < n: sys.exit(f'the film\'s audio is shorter than {T["seconds"]} s')
    m = [(left[i] + right[i]) / 2 for i in range(n)]
    fft = FFT(n)
    val = 1.0 / (n * (1 / rate))
    freq = [k * val for k in range(n // 2 + 1)]
    F = rfft(fft, m)
    w = [min(1.0, max(0.0, (T['low_none'] - f) / (T['low_none'] - T['low_full']))) for f in freq]
    w = [0.5 - 0.5 * math.cos(math.pi * v) for v in w]
    low = irfft(fft, [a * b for a, b in zip(F, w)])
    high = [a - b for a, b in zip(m, low)]
    x = []
    for i in range(n):
        t = i / rate
        g = 1.0 if t < T['hold'] else 0.0 if t > T['gone'] else math.cos((t - T['hold']) / (T['gone'] - T['hold']) * math.pi / 2) ** 2
        x.append(high[i] + low[i] * g)
    Fx = rfft(fft, x)
    Fx = [0j if f > T['lowpass'] else v for v, f in zip(Fx, freq)]
    lp = irfft(fft, Fx)[::2]
    k = int(T['end_fade'] * rate // 2)
    step = (math.pi / 2) / (k - 1)
    ge = [1.0] * (len(lp) - k) + [math.cos(i * step if i < k - 1 else math.pi / 2) ** 2 for i in range(k)]
    return [max(-128, min(127, round(a * b))) for a, b in zip(lp, ge)]


def tone_pattern(track):
    """(tables, voice header, layer, voice number) of the S3 disc's first plain one-shot 8-bit voice in SOUND.DAT's tone bank 1
    (one layer, no driver flags, no loop), or None"""
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'music'))
    import seq as S
    env, dat = bp.tomega(track, 'SOUND.ENV'), bp.tomega(track, 'SOUND.DAT')
    if not env or not dat: return None
    m, at = env[0x7E00:], None
    for i in range(0, len(m) - 7, 8):
        if m[i] == 0xFF: break
        if m[i] >> 4 == 0 and m[i] & 15 == 1:
            at = (int.from_bytes(m[i + 1:i + 4], 'big') - 0x4E040, int.from_bytes(m[i + 5:i + 8], 'big'))
    if not at or at[0] < 0: return None
    ton = dat[at[0]:at[0] + at[1]]
    t = S.parse_ton(ton)
    for k, v in enumerate(t['voices']):
        if len(v['layers']) != 1: continue
        L = v['layers'][0]
        r0 = S.be16(L['raw'], 2)
        if L['pcm8'] and L['lpctl'] == 0 and r0 >> 13 == 0 and L['raw'][0x18] >> 5 == 7:
            return t['tables'], t['toff'], bytes(v['hdr']), bytes(L['raw']), k
    return None


def tone_bank(samples, pattern):
    """the tune's TON: the pattern's tables, one voice of one layer over every key, its sample 8-bit from SA"""
    tables, toff, hdr, raw, _ = pattern
    head = 2 * 5
    pos = head + len(tables) + 4 + 0x20
    pos += pos & 1
    r = bytearray(raw)
    r[0], r[1] = 0, 127
    r0 = (struct.unpack_from('>H', r, 2)[0] & ~0x7F) | 0x10 | (pos >> 16 & 0xF)
    struct.pack_into('>HHHH', r, 2, r0, pos & 0xFFFF, 0, len(samples) - 1)
    r[0x19], r[0x1A] = NOTE_BASE, 0
    h = bytearray(hdr); h[2] = 0
    out = b''.join(struct.pack('>H', head + o) for o in toff) + struct.pack('>H', head + len(tables)) + tables + bytes(h) + bytes(r)
    out += bytes(pos - len(out)) + bytes(v & 0xFF for v in samples)
    return out + bytes(-len(out) % 4)


def seq_bank():
    """the tune's one-song SEQ bank: tone bank 2, program 0, key NOTE_KEY at velocity 127 from the song's start, held NOTE_GATE
    ticks, the end at SONG_TICKS. An event's step is the wait before it: the driver sends an event when its own step has run
    out (decomp/drv68k lv2_a.c player_tick, lv3.c player_start), so the note has step 0 and the time to the end is on the two
    bank selects after it (14 Dec 2026, round 3's emulator run: with the note's step 255 the dong came 2.66 s late, after the
    picture, or not at all when the next scene's song came first)"""
    gate = NOTE_GATE
    if gate >= 0x200 or SONG_TICKS - 255 > 255: sys.exit('the note\'s gate or the song\'s length needs prefixes')
    data = bytes([0xB0, 0x20, 2, 0, 0xC0, 0, 0, 0x00 | (0x40 if gate & 0x100 else 0), NOTE_KEY, 127, gate & 0xFF, 0,
                  0xB0, 0x20, 2, 255, 0xB0, 0x20, 2, SONG_TICKS - 255, 0x83])
    song = struct.pack('>HHHH', SONG_RES, 1, 16, 8) + struct.pack('>II', 0, SONG_US) + data
    out = struct.pack('>HI', 1, 6) + song
    return out + bytes(-len(out) % 4)


def wav(path, samples, rate=11025):
    import wave
    with wave.open(path, 'wb') as w:
        w.setnchannels(1); w.setsampwidth(2); w.setframerate(rate)
        w.writeframes(b''.join(struct.pack('<h', v * 256) for v in samples))


# ---- the overlay ----------------------------------------------------------------------------------------------------

def recorded_map(out):
    """(data-only) the layout record's text of OUT/emblem.map (dataonly.py: SF3_LAYOUT; OUT relative to BANKS_DIR)"""
    import gzip
    p = os.environ.get('SF3_LAYOUT')
    rel = os.path.relpath(os.path.abspath(out), os.path.abspath(os.environ['BANKS_DIR'])).replace(os.sep, '/') + '/emblem.map'
    with (gzip.open if p.endswith('.gz') else open)(p, 'rt', encoding='utf-8') as f: rec = json.load(f)
    if rel not in rec['files']: sys.exit(f'data-only: the layout record has no {rel}')
    return rec['files'][rel]


def overlay(out, mods=None):
    """the overlay's bytes (its code area, to EMBLEM_TABLE_OFS) and its report line"""
    base = H['EMBLEM_BASE']
    if os.environ.get('SF3_DATA_ONLY') == '1':             # (dataonly.py: the PC runs its own unit) no compile: zeros for the code
        nm = recorded_map(out)
        open(os.path.join(out, 'emblem.map'), 'w', encoding='utf-8', newline='\n').write(nm)
        end = next(int(p[0], 16) for p in (ln.split() for ln in nm.splitlines()) if len(p) == 3 and p[2] == '_emblem_file_end')
        return bytes(end - base), f'overlay: a stand-in, {end - base} bytes of zeros (data-only)'
    calls = sorted({int(a, 16) for a in re.findall(r'FN1ST\((0x[0-9A-Fa-f]+)\)', open(SRC, encoding='utf-8').read())})
    pins = bp.pinned_1st(mods) if mods else None
    if pins is not None:
        lost = [a for a in calls if a not in pins]
        if lost: sys.exit('the overlay calls 1ST functions the image\'s 1ST doesn\'t keep at their address: '
                          + ' '.join(f'{a:08X}' for a in lost))
    tmp = os.path.join(WORK, 'tmp')
    os.makedirs(tmp, exist_ok=True)
    work = tempfile.mkdtemp(prefix='emblem_', dir=tmp)
    try:
        obj, so, s, ld, elf, binf = (os.path.join(work, n) for n in ('emblem.o', 'head.o', 'head.s', 'emblem.ld', 'emblem.elf', 'emblem.bin'))
        flags = list(hybrid.CFLAGS)
        if '-DOPT_SYNC_EMBLEM=1' not in flags: flags.append('-DOPT_SYNC_EMBLEM=1')
        hybrid.run([hybrid.tool('gcc'), *flags, '-I', INC, '-c', SRC, '-o', obj])
        open(s, 'w', encoding='utf-8', newline='\n').write('\n'.join([
            '\t.section .head,"ax"', '\t.align 2', '\t.global _emblem_entry', '_emblem_entry:',
            '\tmov.l\t1f,r0', '\tjmp\t@r0', '\tnop', '\t.align 2', '1:\t.long\t_emb_main', '']))
        hybrid.run([hybrid.tool('as'), '-big', '-o', so, s])
        lds = [f'PROVIDE({k} = 0x{v:08X});' for k, v in hybrid.LIBGCC.items()]
        lds += ['SECTIONS {', f'  . = 0x{base:08X};', '  .head : { KEEP(*(.head)) }', '  .text : { *(.text*) }',
                '  .rodata : { *(.rodata*) }', '  .data : { *(.data*) }', '  _emblem_file_end = .;',
                f'  . = 0x{base + H["EMBLEM_CODE_BYTES"]:08X};',
                '  .bss (NOLOAD) : { _emblem_bss = .; *(.bss*) *(COMMON) . = ALIGN(4); _emblem_bss_end = .; }',
                '  /DISCARD/ : { *(.comment) *(.note*) *(.eh_frame*) }', '}']
        open(ld, 'w', encoding='utf-8', newline='\n').write('\n'.join(lds) + '\n')
        hybrid.run([hybrid.tool('ld'), '-EB', '-T', ld, '-o', elf, so, obj])
        nm = hybrid.run([hybrid.tool('nm'), '-n', elf])
        und = re.findall(r'^\s+U\s+(\S+)$', nm, re.M)
        if und: sys.exit(f'the overlay names undefined symbols: {und}')
        hybrid.run([hybrid.tool('objcopy'), '-O', 'binary', '-R', '.bss', elf, binf])
        syms = {p[2]: int(p[0], 16) for p in (ln.split() for ln in nm.splitlines()) if len(p) == 3}
        open(os.path.join(out, 'emblem.map'), 'w', encoding='utf-8', newline='\n').write(nm)
        data = open(binf, 'rb').read()
    finally:
        shutil.rmtree(work, ignore_errors=True)
    if syms.get('_emblem_entry') != base: sys.exit('the entry is not at the overlay\'s start')
    if len(data) != syms['_emblem_file_end'] - base: sys.exit('the overlay is not its sections laid out')
    if len(data) > H['EMBLEM_TABLE_OFS']:
        sys.exit(f'the overlay is {len(data)} bytes: past its table at +0x{H["EMBLEM_TABLE_OFS"]:X} (raise EMBLEM_CODE_BYTES)')
    if syms['_emblem_bss_end'] > H['EMBLEM_BUF']:
        sys.exit(f'the overlay\'s state ends at {syms["_emblem_bss_end"]:08X}, past its picture buffer {H["EMBLEM_BUF"]:08X}')
    return data, (f'overlay {len(data)} of {H["EMBLEM_TABLE_OFS"]} bytes at {base:08X} ({H["EMBLEM_TABLE_OFS"] - len(data)} free), '
                  f'state {syms["_emblem_bss_end"] - syms["_emblem_bss"]} bytes from {syms["_emblem_bss"]:08X}; 1ST calls '
                  + ' '.join(f'{a:08X}' for a in calls) + ('' if pins is None else ' (pinned in the image\'s 1ST)'))


# ---- the data, made once ----------------------------------------------------------------------------------------------

def _disc(label, discs):
    given = (discs or {}).get(label)
    return bp.disc_track(label, given) if given or not os.environ.get('SF3_DISCS') else bp.disc_track(label)


def _sha(*parts):
    h = hashlib.sha1()
    for p in parts: h.update(p if isinstance(p, bytes) else str(p).encode('utf-8'))
    return h.hexdigest()


def data_part(discs=None):
    """{pics: [(name, blob, pal, idx)], pic_src, tune: (ton, seq, samples, voice) or None, tune_src}: from the cache when the
    same sources, this tool and the header made it before"""
    pic_src = next(((lb, tr) for lb, tr in ((lb, _disc(lb, discs)) for lb in ('S1', 'PD')) if tr and bp.tomega(tr, FILM_PICS[lb])), None)
    s3 = _disc('S3', discs)
    tune_src = next(((lb, tr) for lb, tr in ((lb, s3 if lb == 'S3' else _disc(lb, discs)) for lb in ('S3', 'PD'))
                     if tr and bp.tomega(tr, FILM_TUNE[lb])), None)
    src = [open(__file__, 'rb').read(), open(HDR, 'rb').read(), open(os.path.join(HERE, 'bprep_build.py'), 'rb').read(),
           open(os.path.join(ROOT, 'tools', 'video', 'cinepak_lite.py'), 'rb').read()]
    films = []
    if pic_src: films.append(_sha(bp.tomega(pic_src[1], FILM_PICS[pic_src[0]])))
    if tune_src:
        films.append(_sha(bp.tomega(tune_src[1], FILM_TUNE[tune_src[0]])))
        if s3: films += [_sha(bp.tomega(s3, 'SOUND.ENV') or b''), _sha(bp.tomega(s3, 'SOUND.DAT') or b'')]
    key = _sha(*src, *films, bool(pic_src), bool(tune_src))
    cdir = os.environ.get('EMBLEM_CACHE') or os.path.join(WORK, 'tmp', 'emblem_cache')
    cp = os.path.join(cdir, key + '.json')
    if os.path.isfile(cp):
        c = json.load(open(cp, encoding='utf-8'))
        pics = [(n, bytes.fromhex(b), p, i) for n, b, p, i in c['pics']]
        tune = (bytes.fromhex(c['tune'][0]), bytes.fromhex(c['tune'][1]), c['tune'][2], c['tune'][3]) if c['tune'] else None
        return dict(pics=pics, pic_src=c['pic_src'], tune=tune, tune_src=c['tune_src'], cached=True)
    pics = pictures(pic_src[1], pic_src[0]) if pic_src else []
    tune, pattern = None, tone_pattern(s3) if s3 and tune_src else None
    if tune_src and pattern:
        samples = tune_samples(bp.tomega(tune_src[1], FILM_TUNE[tune_src[0]]))
        tune = (tone_bank(samples, pattern), seq_bank(), samples, pattern[4])
    res = dict(pics=pics, pic_src=(pic_src[0], os.path.basename(pic_src[1])) if pic_src else None, tune=tune,
               tune_src=(tune_src[0], os.path.basename(tune_src[1])) if tune_src and pattern else None, cached=False)
    os.makedirs(cdir, exist_ok=True)
    with open(cp + '.part', 'w', encoding='utf-8') as f:
        json.dump(dict(pics=[(n, b.hex(), p, i) for n, b, p, i in pics], pic_src=res['pic_src'],
                       tune=(tune[0].hex(), tune[1].hex(), tune[2], tune[3]) if tune else None, tune_src=res['tune_src']), f)
    os.replace(cp + '.part', cp)
    return res


def chapter_cards(track):
    """({chapter: (blob, pal, idx)}, (mark indices rows), report) from Scenario 1's STTL1.SPR on TRACK: each chapter's stile on
    black where the games' card puts it, 256 colours (colour 0 black; colours 1.. the "End" mark's own, the same in every card,
    so the overlay puts the mark's indices in; the stile's by median cut into the rest); ({}, None, why) without the file"""
    raw = bp.tomega(track, STTL) if track else None
    if not raw or len(raw) < (max(CARD_STILES.values()) + 1) * STILE_BYTES:
        return {}, None, f'chapter cards: none (no Scenario 1 disc with {STTL})'
    mark = struct.unpack_from('>%dH' % (MARK_W * MARK_H), raw, 0)
    mcols = sorted({c & 0x7FFF for c in mark if c} - {0})
    if len(mcols) > 64: sys.exit(f'{STTL}: the End mark has {len(mcols)} colours')
    n = H['EMBLEM_PIC_COLOURS']
    new = {}
    if CARD_NEW:
        sys.path.insert(0, os.path.join(ROOT, 'tools', 'sync'))
        import chapter_cards as cc
        try:
            new = cc.make_cards(raw, CARD_U)
        except ValueError as e:                            # (the builder takes only the US S1 disc: tools/builder/discs.py)
            sys.exit(f'chapter cards: {e}')
        if any(ch not in new or len(new[ch]) != STILE_BYTES for ch in CARD_NEW): sys.exit('chapter cards: chapter_cards.py made no card')
    out = {}
    for ch, st in sorted(CARD_STILES.items()):
        src = new[ch] if ch in CARD_NEW else raw[st * STILE_BYTES:(st + 1) * STILE_BYTES]
        px = struct.unpack_from('>%dH' % (STILE_W * STILE_H), src, 0)
        hist = {}
        for c in px:
            if c: hist[c & 0x7FFF] = hist.get(c & 0x7FFF, 0) + 1
        sp = sorted(set(bp.median_cut(hist, n - 1 - len(mcols))) - {0})
        pal = [0] + mcols + sp
        pal += [0] * (n - len(pal))
        prgb = [bp.rgb(p) for p in pal]
        near = {}
        for c in hist:
            r, g, b = bp.rgb(c)
            near[c] = min(range(1 + len(mcols), 1 + len(mcols) + len(sp)),
                          key=lambda k: (prgb[k][0] - r) ** 2 + (prgb[k][1] - g) ** 2 + (prgb[k][2] - b) ** 2)
        w, h = H['EMBLEM_PIC_W'], H['EMBLEM_PIC_H']
        idx = [[0] * w for _ in range(h)]
        x0, y0 = STILE_AT
        for y in range(STILE_H):
            for x in range(STILE_W):
                c = px[y * STILE_W + x]
                if c: idx[y0 + y][x0 + x] = near[c & 0x7FFF]
        blob = struct.pack('>%dH' % n, *pal) + bytes(i for r in idx for i in r)
        out[ch] = (blob, pal, idx)
    midx = [[(1 + mcols.index(c & 0x7FFF)) if c & 0x7FFF else 0 for c in mark[y * MARK_W:(y + 1) * MARK_W]]   # (black: the
            for y in range(MARK_H)]                                                                            # picture's own)
    return out, midx, (f'chapter cards: ' + ', '.join(f'{c}: the new card (chapter_cards.py, U {CARD_U})' if c in CARD_NEW else
                                                      f'{c}: Scenario 1\'s {STTL} stile {s}' for c, s in sorted(CARD_STILES.items()))
                       + f'; the End mark of S1\'s {STTL} ({len(mcols)} colours), at {STILE_AT} and {MARK_AT}')


def chapter_block(midx):
    """the chapter block (sync_chapters.h) and its report: the summaries' codes from the player's discs (their character
    names as the unified roster has them: leaders_speak.Discs.unified, as tools/text/sync_lines.py takes another disc's
    line), the "End" mark's indices"""
    import x5lib, leaders_speak as ls
    discs = ls.Discs()
    msgs, first = [], [0]
    for ch in range(1, CHAPTERS + 1):
        for tag, bank, mid in SUMMARIES[ch]:
            src = discs.bank(tag, bank + '.BIN')
            if src is None or mid >= len(src):
                sys.exit(f'chapter summaries: no {tag} disc with {bank} 0x{mid:X} ({discs.missing.get(tag)})')
            line = discs.unified(tag, src[mid])
            if not ls.is_latin(line): sys.exit(f'chapter summaries: {tag} {bank} 0x{mid:X} is not Latin text (a Japanese source)')
            line = list(line[:line.index(0)] if 0 in line else line) + [0]
            msgs.append(line)
        first.append(len(msgs))
    w, h = (MARK_W, MARK_H) if midx else (0, 0)
    head = 2 * (CHAPTERS + 5 + len(msgs))
    mark = bytes(i for r in (midx or []) for i in r)
    at = head + len(mark) + (len(mark) & 1)
    offs, codes = [], b''
    for m in msgs:
        offs.append(at + len(codes))
        codes += struct.pack('>%dH' % len(m), *m)
    blk = struct.pack('>%dH' % (CHAPTERS + 5 + len(msgs)), *first, MARK_AT[0], MARK_AT[1], w, h, *offs) + mark \
        + bytes(len(mark) & 1) + codes
    if any(o > 0xFFFF for o in offs) or len(blk) > 0x6000: sys.exit(f'the chapter block is {len(blk)} bytes')
    return blk, (f'chapter summaries: ' + '; '.join(f'chapter {ch}: ' + (', '.join(f'{t} {b} 0x{i:X}' for t, b, i in SUMMARIES[ch]) or 'none')
                                                    for ch in range(1, CHAPTERS + 1)) + f' ({len(blk)} bytes with the End mark)')


def table(pics, tune_at, tune, cards=(), chap=(0, 0)):
    """the table (EmblemTable)"""
    none = H['EMBLEM_NONE']
    n = len(pics)
    bank = [BANK_PIC[b] if n == len(PICTURES) else none for b in range(H['EMBLEM_BANKS'])] + [none]
    t = struct.pack('>IHBB4B', H['EMBLEM_MAGIC'], H['EMBLEM_VERSION'], n, 0, *bank)
    for k in range(H['EMBLEM_BANKS']):
        t += struct.pack('>II', *(pics[k] if k < n else (0, 0)))
    ton_at, seq_at = tune_at
    ton, seq, samples = tune if tune else (b'', b'', [])
    frames = -(-len(samples) * 60 // 11025)
    t += struct.pack('>IIHHHH', ton_at if tune else 0, seq_at if tune else 0, len(ton), len(seq), frames, 0)
    cards = list(cards) + [(0, 0)] * (CHAPTERS - len(cards))          # (version 2: the chapters' cards and block)
    for o, b in cards: t += struct.pack('>II', o, b)
    t += struct.pack('>II', *chap)
    if len(t) > H['EMBLEM_CODE_BYTES'] - H['EMBLEM_TABLE_OFS']: sys.exit('the table is past its room')
    return t


def build(out, mods=None, want_preview=False, discs=None, pc_out=None):
    """DISCS {S1|S3|PD: image}: where the pictures and the tune come from (else SF3_DISCS, else the project's originals)"""
    os.makedirs(out, exist_ok=True)
    code, rep = overlay(out, mods)
    lines = [rep]
    d = data_part(discs)
    pics = [b for _, b, _, _ in d['pics']]
    if pics:
        used = [len(set(i for r in idx for i in r)) for _, _, _, idx in d['pics']]
        lines.append(f'pictures: frames {", ".join(str(f) for _, f, _ in PICTURES)} of {FILM_PICS[d["pic_src"][0]]} from the '
                     f'{d["pic_src"][0]} disc ({d["pic_src"][1]}), the orbs scaled {PICTURES[2][2]}; {min(used)}-{max(used)} colours, '
                     f'{len(pics[0])} bytes each ({H["EMBLEM_PIC_STRIDE"]} in the file)')
        if want_preview:
            for name, _, pal, idx in d['pics']: preview(os.path.join(out, f'preview_{name}.ppm'), pal, idx)
    else:
        lines.append('pictures: none (no Scenario 1 or Premium Disc with the S1 opening film): no emblem is shown')
    if d['tune']:
        ton, seq, samples, voice = d['tune']
        if len(ton) > H['EMBLEM_TON_MAX'] or len(seq) > H['EMBLEM_SEQ_MAX']: sys.exit(f'the tune\'s banks are too large ({len(ton)}, {len(seq)})')
        lines.append(f'tune: {len(samples)} samples (11,025 Hz, 8-bit, peak {max(abs(v) for v in samples)}) from '
                     f'{FILM_TUNE[d["tune_src"][0]]} of the {d["tune_src"][0]} disc ({d["tune_src"][1]}); its TON {len(ton)} bytes '
                     f'(the S3 disc\'s tone bank 1 voice {voice} as the pattern), SEQ {len(seq)} bytes')
        if want_preview: wav(os.path.join(out, 'preview_tune.wav'), samples)
    else:
        lines.append('tune: none (no S3 disc with F33OP.CPK and SOUND.DAT): the emblem shows without its sound')
    if d.get('cached'): lines.append('(the pictures and the tune from the cache)')
    s1 = _disc('S1', discs)                                # (16 Dec 2026) the chapters' cards and summaries
    cards, midx, crep = chapter_cards(s1)
    lines.append(crep)
    blk, brep = chapter_block(midx)
    lines.append(brep)
    if want_preview:
        for ch, (_, pal, idx) in cards.items():
            preview(os.path.join(out, f'preview_card{ch}.ppm'), pal, idx)
            if midx:
                e = [list(r) for r in idx]
                for y, r in enumerate(midx):
                    for x, v in enumerate(r):
                        if v: e[MARK_AT[1] + y][MARK_AT[0] + x] = v
                preview(os.path.join(out, f'preview_card{ch}_end.ppm'), pal, e)
    at = H['EMBLEM_CODE_BYTES']
    poffs = []
    for p in pics:
        poffs.append((at, len(p))); at += H['EMBLEM_PIC_STRIDE']
    tune_at = (0, 0)
    if d['tune']:
        ton_at = at; at += -(-len(d['tune'][0]) // SECTOR) * SECTOR
        tune_at = (ton_at, at); at += -(-len(d['tune'][1]) // SECTOR) * SECTOR
    coffs = []
    for ch in range(1, CHAPTERS + 1):
        if ch in cards:
            coffs.append((at, len(cards[ch][0]))); at += H['EMBLEM_PIC_STRIDE']
        else:
            coffs.append((0, 0))
    chap = (at, len(blk))
    at += -(-len(blk) // SECTOR) * SECTOR
    t = table(poffs, tune_at, d['tune'][:3] if d['tune'] else None, coffs, chap)
    head = code + bytes(H['EMBLEM_TABLE_OFS'] - len(code)) + t
    data = bytearray(head + bytes(H['EMBLEM_CODE_BYTES'] - len(head)))
    for (o, _), p in zip(poffs, pics):
        data += bytes(o - len(data)) + p
    if d['tune']:
        data += bytes(tune_at[0] - len(data)) + d['tune'][0]
        data += bytes(tune_at[1] - len(data)) + d['tune'][1]
    for ch, (o, _) in zip(range(1, CHAPTERS + 1), coffs):
        if o: data += bytes(o - len(data)) + cards[ch][0]
    data += bytes(chap[0] - len(data)) + blk
    data += bytes(-len(data) % SECTOR)
    open(os.path.join(out, NAME), 'wb').write(data)
    lines.append(f'{NAME}: {len(data)} bytes ({len(data) // SECTOR} sectors), {len(pics)} picture(s), '
                 + ('a tune' if d['tune'] else 'no tune') + f', {len(cards)} chapter card(s), the chapter block')
    if pc_out is None and os.environ.get('EMBLEM_PC') == '1': pc_out = os.path.join(out, 'emblem_4x.bin')
    if pc_out: lines.append(pc_file(pc_out, discs))
    extra = os.environ.get('HYBRID_EXTRA_CFLAGS', '').split()
    open(os.path.join(out, 'cflags.txt'), 'w', encoding='utf-8', newline='\n').write(
        ' '.join(extra + ([] if '-DOPT_SYNC_EMBLEM=1' in extra else ['-DOPT_SYNC_EMBLEM=1'])) + '\n')
    open(os.path.join(out, 'emblem.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')
    print('\n'.join(lines))
    return os.path.join(out, NAME)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--disc', action='append', default=[], metavar='S1|S3|PD=IMAGE')
    ap.add_argument('--out', default=OUT)
    ap.add_argument('--modules', help='the image\'s relinked engine (1ST.BIN.map: the pins)')
    ap.add_argument('--preview', action='store_true')
    ap.add_argument('--pc-out', metavar='FILE', help='the PC\'s 4x pictures (emblem_4x.bin) to FILE as well')
    a = ap.parse_args()
    discs = {d.partition('=')[0]: d.partition('=')[2] for d in a.disc}
    build(a.out, a.modules, a.preview, discs, a.pc_out)


if __name__ == '__main__':
    main()
