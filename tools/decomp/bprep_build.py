"""The battle preparation screen's file, _BPREP.BIN (switch OPT_BATTLE_PREP; decomp/include/battle_prep.h): the overlay
(decomp/s3/bprep.c compiled as the modules are, hybrid.py's flags and the build's HYBRID_EXTRA_CFLAGS, linked at 0x06078000,
its entry first), its table and the scenario's picture, made from the player's Scenario 1 disc at build time (nothing of
the disc's is in the repository).

    python -I tools/decomp/bprep_build.py --scenario S1|S2|S3|PD [--disc S1=IMAGE] [--disc PD=IMAGE] [--disc S3=IMAGE] [--out DIR] [--modules MODS]
                                          [--preview]

Round 47 (27 Nov 2026): the table (version 2) also holds the place of X021's Yes / No question icons, copied from the
player's S3 disc's X021.BIN (its word-LZSS stream at 0x0606CFA0, checked to decode to the four 32 x 24 pictures) into
the overlay's part of the file after the code (BPS5 B), and the scenario's story locks (BPS8 A, `_locks`).

The picture (the user, 27 Nov 2026, BP12 and BP14): the Lookover tower's telescope view of S1's TOMEGA.SPR (four 224 x 224
RGB555 pictures, 0x18800 bytes each: 0 the snowy peaks, 1 the walled valley, 2 the sea, 3 the coastal mountains) for the
scenario (S1 the walled valley, S2 the coastal mountains, S3 the snowy peaks), widened to 320 x 224 with the edges
stretched (each row's x through sin(1.2 t) / sin(1.2), t -1..1 across the screen: about 1.1x in the middle, more towards
the sides; the third panel of Work/reports/battle_prep_2026-11-26/background_widening_2x.png), 8 black rows above and
below (320 x 240), 256 colours (median cut on the 15-bit colours by count, then nearest colour; no dithering).
Without the S1 disc (BP13: the user's film clips are to come) the file has the overlay and no picture: the screen shows
black. The table names the picture for banks 0-2 (S3, S1, S2: one file per scenario directory, so whichever bank reads
it).

The Premium Disc Standalone (the user, round 45, BPS3 "B"): "the picture of Unoma in gabriel's room that's used as the
standard reserves screen background": the PD disc's HAJUNOMA.SPR (file 0xB4: 320 x 232 15-bit pixels, the picture the PD's
hub shows behind its member selection), its 224 shown rows (the file's last 8 are noise) with 8 black rows above and below (320 x 240), the same 256 colours; the table names it
for bank 3 and 0 (the PD Standalone's active-bank byte reads 0). From the player's PD disc (--disc PD=IMAGE, SF3_DISCS, else the project's original); none without one.

--disc S1=IMAGE: the player's S1 disc (.cue or its track); default the builder's linked discs (SF3_DISCS, as
banks_build passes them), else the project's S1 original (x5lib). --modules MODS: the image's relinked engine (its
1ST.BIN.map): every 1ST function the overlay calls must be pinned there (at its address or a jump there).
DIR (default Work/decomp_build/S3/bprep): _BPREP.BIN, bprep.map, bprep.txt (sizes), cflags.txt; --preview: preview.ppm (the
picture as shown, 320 x 240)."""
import os, re, sys, csv, json, math, struct, shutil, argparse, tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
sys.path[:0] = [HERE, os.path.join(ROOT, 'emu'), os.path.join(ROOT, 'tools', 'disc'), os.path.join(ROOT, 'tools', 'text'),
                os.path.join(ROOT, 'tools', 'video')]
import hybrid                                              # noqa: E402
from paths import WORK                                     # noqa: E402

NAME = '_BPREP.BIN'
OUT = os.path.join(WORK, 'decomp_build', 'S3', 'bprep')
SRC = os.path.join(ROOT, 'decomp', 's3', 'bprep.c')
INC = os.path.join(ROOT, 'decomp', 'include')
SECTOR = 2048
VIEWS = {'S1': 1, 'S2': 3, 'S3': 0}                       # TOMEGA.SPR's view for each scenario (BP12)
VIEW_BYTES = 0x18800
PD_PICTURE = 'HAJUNOMA.SPR'                               # the PD's picture (BPS3), 320 x 232
PD_ROWS = 232                                             # (the file's rows; the game shows the first 224, the rest is noise)
PD_SHOWN = 224
BANKS = {'S3': 0, 'S1': 1, 'S2': 2, 'PD': 3}
SCENARIOS = ('S1', 'S2', 'S3', 'PD')


def header():
    """the constants of battle_prep.h this tool shares with the C"""
    t = open(os.path.join(INC, 'battle_prep.h'), encoding='utf-8').read()
    out = {}
    for k in ('BPREP_FILM_WHEN', 'BPREP_FILM_PICK', 'BPREP_PIC_STRIDE', 'BPREP_BASE', 'BPREP_CODE_BYTES', 'BPREP_MAGIC', 'BPREP_VERSION', 'BPREP_PICS_MAX', 'BPREP_NONE',
              'BPREP_BUF', 'BPREP_PIC_W', 'BPREP_PIC_H', 'BPREP_PIC_COLOURS', 'BPREP_LOCKS_MAX', 'BPREP_FILM_MAP_MAX', 'BPREP_LOCK_SKIP',
              'BPREP_LOCK_OUT', 'BPREP_LOCK_IN', 'BPREP_LOCK_GUEST', 'BPREP_FLAG_ANY', 'BPREP_FLAG_SET'):
        out[k] = int(re.search(r'#define\s+' + k + r'\s+(0x[0-9A-Fa-f]+|\d+)', t).group(1).rstrip('u'), 0)
    out['BPREP_TABLE_OFS'] = out['BPREP_CODE_BYTES'] - 0x100
    return out


H = header()


def bprep_locked():
    """battle_prep.h's BPREP_LOCKED(bank, b) as a Python function (X002's test for a battle with locks)"""
    h = open(os.path.join(INC, 'battle_prep.h'), encoding='utf-8').read()
    m = re.search(r'#define\s+BPREP_LOCKED\(bank, b\)((?:[^\n]*\\\n)*[^\n]*)', h)
    body = m.group(1).replace('\\\n', ' ').replace('&&', ' and ').replace('||', ' or ')
    return eval('lambda bank, b: ' + body)


# ---- the picture -------------------------------------------------------------------------------------------------

def s1_disc(given=None, slot='S1'):
    """the SLOT's disc track (S1 for the tower views, PD for the PD's picture): GIVEN (.cue or track), else the builder's
    SF3_DISCS, else the project's original; None if none is there"""
    p = given or (json.loads(os.environ.get('SF3_DISCS') or '{}').get(slot))
    if not p:
        import x5lib
        p = x5lib.DISCS[x5lib.original(slot)]
    if p and p.lower().endswith('.cue'):
        import build_disc
        p = build_disc.parse_cue(p)[0]['file']
    return p if p and os.path.exists(p) else None


def tomega(track, name='TOMEGA.SPR'):
    """a file's bytes from the disc (TOMEGA.SPR from S1's; None: the disc has no such file)"""
    from iso import Iso
    iso = Iso(track)
    e = next((f for f in iso.walk() if f['name'] == name), None)
    return iso.read(e['lba'], e['size']) if e else None


def widened(tom, view):
    """the view widened to 320 x 224 (BP14, the stretched edges) inside 320 x 240 black: rows of 15-bit colours"""
    src = struct.unpack_from('>50176H', tom, view * VIEW_BYTES)
    w, h = H['BPREP_PIC_W'], H['BPREP_PIC_H']
    top = (h - 224) // 2
    cols = [min(223, max(0, int(112 + 112 * math.sin(1.2 * ((x + 0.5 - 160) / 160)) / math.sin(1.2)))) for x in range(w)]
    rows = [[0] * w for _ in range(h)]
    for y in range(224):
        line = src[y * 224:(y + 1) * 224]
        rows[top + y] = [line[u] & 0x7FFF for u in cols]
    return rows


def rgb(c):
    return (c & 31, c >> 5 & 31, c >> 10 & 31)


def median_cut(hist, n):
    """up to N colours (15-bit) for the histogram {colour: count}: boxes split at the weighted median of their widest
    channel, the most populous box first; each box's colour its weighted mean"""
    boxes = [list(hist.items())]
    while len(boxes) < n:
        boxes.sort(key=lambda b: sum(c for _, c in b))
        for i in range(len(boxes) - 1, -1, -1):
            if len(boxes[i]) > 1: break
        else:
            break
        b = boxes.pop(i)
        ch = max(range(3), key=lambda k: max(rgb(c)[k] for c, _ in b) - min(rgb(c)[k] for c, _ in b))
        b.sort(key=lambda e: rgb(e[0])[ch])
        half, acc, cut = sum(c for _, c in b) / 2, 0, 1
        for j, (_, cnt) in enumerate(b):
            acc += cnt
            if acc >= half:
                cut = max(1, min(len(b) - 1, j + 1))
                break
        boxes += [b[:cut], b[cut:]]
    pal = []
    for b in boxes:
        t = sum(c for _, c in b)
        m = [round(sum(rgb(col)[k] * c for col, c in b) / t) for k in range(3)]
        pal.append(m[0] | m[1] << 5 | m[2] << 10)
    return pal


def pd_rows(spr):
    """the PD's picture (320 x 232 15-bit words, bit 15 the opaque flag; its first 224 rows, as the hub shows it) inside
    320 x 240 black"""
    w, h = H['BPREP_PIC_W'], H['BPREP_PIC_H']
    src = struct.unpack_from('>%dH' % (w * PD_ROWS), spr, 0)
    top = (h - PD_SHOWN) // 2
    rows = [[0] * w for _ in range(h)]
    for y in range(PD_SHOWN): rows[top + y] = [c & 0x7FFF for c in src[y * w:(y + 1) * w]]
    return rows


def quantise(rows):
    """(palette of 256 15-bit colours, rows of indices): black is colour 0"""
    hist = {}
    for r in rows:
        for c in r: hist[c] = hist.get(c, 0) + 1
    n = H['BPREP_PIC_COLOURS']
    pal = sorted(set(median_cut(hist, n)))
    if 0 in pal: pal.remove(0)
    pal = ([0] + pal)[:n]
    pal += [0] * (n - len(pal))
    prgb = [rgb(p) for p in pal]
    near = {}
    for c in hist:
        r, g, b = rgb(c)
        near[c] = min(range(n), key=lambda k: (prgb[k][0] - r) ** 2 + (prgb[k][1] - g) ** 2 + (prgb[k][2] - b) ** 2)
    return pal, [[near[c] for c in r] for r in rows]


def picture(tom, view):
    """the picture's bytes in the file: 256 big-endian 15-bit colours, then the rows (VIEW None: TOM is the PD's picture)"""
    pal, idx = quantise(pd_rows(tom) if view is None else widened(tom, view))
    return struct.pack('>256H', *pal) + bytes(i for r in idx for i in r), pal, idx


def preview(path, pal, idx):
    w, h = H['BPREP_PIC_W'], H['BPREP_PIC_H']
    with open(path, 'wb') as f:
        f.write(b'P6 %d %d 255\n' % (w, h))
        f.write(bytes(v for r in idx for i in r for v in (x << 3 | x >> 2 for x in rgb(pal[i]))))


# ---- the film backgrounds (2 Dec 2026, BP20 / BP21; the user's "apply the rounding effect, like Lookover views, and then
# stretch to get similar proportions to Gabriel's room background"): without the Scenario 1 disc each scenario's file holds
# stills from the scenario's own intro film (S1 F3.CPK, S2 F32OP.CPK, S3 F33OP.CPK; the PD has all three as F31OP, F32OP and
# F33OP), cut here from the player's disc, each whole 320 x 224 frame under the Lookover views' round telescope frame (measured
# from TOMEGA.SPR: a circle centred in the 224 x 224 view, full brightness to radius 95, fading to black by 110), stretched as
# the S1-S3 backgrounds are (the x of each row through sin(1.2 t) / sin(1.2)). Only the frames' numbers are in the repository

FILM_FRAMES = {                       # the n-th video frame of the film's first clip, in play order (ids only)
    'S1': (294, 471, 480, 534, 584, 617, 648, 709, 806, 870, 972, 1076, 1163, 1225, 1402, 1520),
    'S2': (339, 370, 404, 469, 562, 586, 620, 638, 701, 707, 756, 784, 827, 867, 901, 1064, 1120, 1188, 1328),
    'S3': (220, 243, 261, 290, 456),
}
FILM_IDS = {'S1': 1, 'S2': 41, 'S3': 81}      # the first battle id of each scenario's own numbering (the film frame map covers BPREP_FILM_MAP_MAX ids from it)
PICKS_CSV = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'builder', 'data', 'bprep_film_picks.csv')


def film_picks(scenario):
    """BP21: the player's frame choices {battle id: index into FILM_FRAMES[scenario]} from the CSV (env BPREP_FILM_PICKS, else
    tools/builder/data/bprep_film_picks.csv when it exists; columns scenario, battle_id, frame (the film frame number); written by
    tools/decomp/bprep_film_sheet.py export from the filled bp21 sheet). An empty frame, or no file, leaves the default (A: the id
    modulo the count). A row naming a frame that is not one of the scenario's, or an id outside the scenario's map, stops the build."""
    path = os.environ.get('BPREP_FILM_PICKS') or PICKS_CSV
    if not os.path.isfile(path): return {}
    frames, out = list(sorted(FILM_FRAMES[scenario])), {}
    for row in csv.DictReader(open(path, encoding='utf-8-sig', newline='')):
        if row.get('scenario', '').strip().upper() != scenario or not (row.get('frame') or '').strip(): continue
        b, f = int(row['battle_id'], 0), int(row['frame'])
        if not 0 <= b - FILM_IDS[scenario] < H['BPREP_FILM_MAP_MAX']: sys.exit(f'{path}: battle id {b} is outside the film frame map ({scenario})')
        if f not in frames: sys.exit(f'{path}: frame {f} is not one of the {scenario} film frames {frames}')
        out[b] = frames.index(f)
    return out


FILM_FILES = {'S1': ('F3.CPK', 'F31OP.CPK'), 'S2': ('F32OP.CPK', 'F32OP.CPK'), 'S3': ('F33OP.CPK', 'F33OP.CPK')}   # (own disc, PD)
FILM_K = 1.2
FILM_FADE = {95: 1.0, 96: 0.94, 97: 0.92, 98: 0.88, 99: 0.80, 100: 0.72, 101: 0.63, 102: 0.53, 103: 0.41, 104: 0.32,
             105: 0.23, 106: 0.14, 107: 0.09, 108: 0.04, 109: 0.01, 110: 0.0}   # the frame's brightness by radius


def film_discs(scenario, discs=None):
    """[(label, track)] the scenario's film may come from: its own disc, then the PD's (empty: none is there)"""
    out = []
    for label in (scenario, 'PD'):
        given = (discs or {}).get(label)
        tr = disc_track(label, given) if given or not os.environ.get('SF3_DISCS') else None     # (the builder's: only its linked discs)
        if tr: out.append((label if label == 'PD' else 'own', tr))
    return out


def film_pictures(scenario, tracks):
    """([(blob, pal, idx)], the disc label) for the scenario's frames, cut from the first of TRACKS ([(label, track)]: the
    scenario's own disc ('own'), then the PD's) that has its film; ([], None) when none does. Standard library only
    (tools/decomp/bprep_film.py, tools/video/cinepak_lite.py: runs under the builder's python -I)"""
    import bprep_film
    data, label = bprep_film.cut(scenario, tracks)
    if not data: return [], None
    data = b''.join(data)
    n = H['BPREP_PIC_COLOURS']
    size = 2 * n + H['BPREP_PIC_W'] * H['BPREP_PIC_H']
    res = []
    for k in range(len(data) // size):
        blob = data[k * size:(k + 1) * size]
        pal = list(struct.unpack('>%dH' % n, blob[:2 * n]))
        w = H['BPREP_PIC_W']
        body = blob[2 * n:]
        res.append((blob, pal, [list(body[y * w:(y + 1) * w]) for y in range(H['BPREP_PIC_H'])]))
    return res, label



# ---- the Yes / No icons (round 47, BPS5 B) ---------------------------------------------------------------------------

YN_OFFSET = 0x0606CFA0 - 0x06068000                        # X021.BIN: the question's word-LZSS stream (x021_question)
YN_DECODED = 0xC00                                         # four 32 x 24 8-bit pictures: yes, yes lit, no, no lit


def disc_track(tag, given=None):
    """a disc's track: GIVEN (.cue or track), else the builder's SF3_DISCS[tag], else the project's original; None if none"""
    p = given or (json.loads(os.environ.get('SF3_DISCS') or '{}').get(tag))
    if not p:
        import x5lib
        p = x5lib.DISCS[x5lib.original(tag)]
    if p and p.lower().endswith('.cue'):
        import build_disc
        p = build_disc.parse_cue(p)[0]['file']
    return p if p and os.path.exists(p) else None


def yes_no_icons(track):
    """X021's Yes / No question icons from the player's S3 disc: the stream as the disc holds it (checked: it decodes to the
    four pictures), or None"""
    if not track: return None
    from iso import Iso
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'data'))
    import lzss
    iso = Iso(track)
    e = next((f for f in iso.walk() if f['name'] == 'X021.BIN'), None)
    if not e: return None
    d = iso.read(e['lba'], e['size'])
    try:
        w, end = lzss.decode(d, YN_OFFSET)
    except ValueError:
        return None
    return d[YN_OFFSET:end] if len(w) * 2 == YN_DECODED else None


# ---- the story's locks (round 47, BPS8 A, "those battles listed are good catches, they need to be accounted for": the
# list Work/tmp/bprep2/out/bp2_list.md): (battle id in the scenario's own numbering, kind, character, limit or 0, flag).
# S1 25 (X1BTL125's slot 18 forces Dantares, Masqurin, Grace and fits the party to 11, Murasame the 12th); S1 28
# (X1BTL128's slot 26 sends Fynnding to the second front); S2 47 Zero (slot 4), 51 David (slot 4), 54-58 Donhort (slot 27),
# 61 no screen (Saraband Prison: X1SAR_E5 moved ten members to force 3), 63 Medion, Campbell, Syntesis, Uryudo and Garosh
# (flag 0x412 clear) or Jade (set) (slot 18), 68 David to the second front (slot 18). S2 47's Zero is a guest (28 Nov,
# bprep3b: with the screen skipped the game deploys the table's 7 and its own code puts Zero at (31, 22) as an 8th)

def _locks():
    S, O, I, A, F, G = (H['BPREP_LOCK_SKIP'], H['BPREP_LOCK_OUT'], H['BPREP_LOCK_IN'], H['BPREP_FLAG_ANY'],
                        H['BPREP_FLAG_SET'], H['BPREP_LOCK_GUEST'])
    return {
        'S1': [(25, I, 1, 11, A), (25, I, 2, 11, A), (25, I, 3, 11, A), (28, O, 19, 0, A)],
        'S2': [(47, G, 27, 0, A), (51, I, 29, 0, A)] + [(b, I, 32, 0, A) for b in range(54, 59)]
              + [(61, S, 0, 0, A)] + [(63, I, c, 0, A) for c in (20, 21, 22, 23)]
              + [(63, I, 36, 0, 0x412), (63, I, 37, 0, 0x412 | F), (68, O, 29, 0, A)],
        'S3': [],
    }


# ---- the overlay -------------------------------------------------------------------------------------------------

def pinned_1st(mods):
    """the 1ST addresses the relinked 1ST in MODS keeps callable at their own address (its .map's pinned list, the
    functions left where they were and the pins reached through a jump at their address, "jump at ADDR"), or None when
    MODS has no 1ST map"""
    p = os.path.join(mods, '1ST.BIN.map')
    if not os.path.isfile(p): return None
    t = open(p, encoding='utf-8').read()
    m = re.search(r'\d+ pinned \(([0-9A-F ]+)\)', t)
    out = {int(a, 16) for a in m.group(1).split()} if m else set()
    out |= {int(a, 16) for a, b in re.findall(r'^([0-9A-F]{8}) -> ([0-9A-F]{8})', t, re.M) if a == b}
    out |= {int(a, 16) for a in re.findall(r'^jump at ([0-9A-F]{8})', t, re.M)}
    return out


def recorded_map(out):
    """(data-only) the layout record's text of OUT/bprep.map (dataonly.py: SF3_LAYOUT; OUT relative to BANKS_DIR)"""
    import gzip
    p = os.environ.get('SF3_LAYOUT')
    rel = os.path.relpath(os.path.abspath(out), os.path.abspath(os.environ['BANKS_DIR'])).replace(os.sep, '/') + '/bprep.map'
    with (gzip.open if p.endswith('.gz') else open)(p, 'rt', encoding='utf-8') as f: rec = json.load(f)
    if rel not in rec['files']: sys.exit(f'data-only: the layout record has no {rel}')
    return rec['files'][rel]


def compiled_calls(calls):
    """(17 Dec 2026, the lead) the 1ST addresses in CALLS that the overlay's compile keeps: the source preprocessed with the
    compile's flags (as overlay() compiles it), an address kept when its literal is in that text. A call in a block the
    flags leave out isn't compiled, so 1ST need not keep it: bprep.c's snow ground load (SNOW_ON_GROUND, 1ST 060181C0) in
    an image without Changing Weather, where the source scan stopped the owner's plan's build"""
    flags = list(hybrid.CFLAGS)
    if '-DOPT_BATTLE_PREP=1' not in flags: flags.append('-DOPT_BATTLE_PREP=1')
    return calls_compiled(SRC, flags, calls)


def calls_compiled(src, flags, calls, inc=INC):
    """(18 Dec 2026, the lead) the addresses in CALLS whose literal is in SRC as the compiler sees it (preprocessed with FLAGS,
    the compile's own): the overlays' 1ST pin check (bprep_build, bskip_build, cart_build) counts only calls that are compiled.
    A literal is matched by value, so 0x60181C0 and 0x060181C0 are the same address"""
    t = hybrid.run([hybrid.tool('gcc'), *flags, '-I', inc, '-E', '-P', src])
    seen = {int(x, 16) for x in re.findall(r'0[xX]([0-9A-Fa-f]+)', t)}
    return [a for a in calls if a in seen]


def overlay(out, mods=None):
    """the overlay's bytes (its code area, to BPREP_TABLE_OFS) and its report line"""
    if os.environ.get('SF3_DATA_ONLY') == '1':             # (dataonly.py; 12 Dec 2026, the PC has the screen) no compile: zeros for the code
        nm = recorded_map(out)
        open(os.path.join(out, 'bprep.map'), 'w', encoding='utf-8', newline='\n').write(nm)
        end = next(int(p[0], 16) for p in (ln.split() for ln in nm.splitlines()) if len(p) == 3 and p[2] == '_bprep_file_end')
        return bytes(end - H['BPREP_BASE']), f'overlay: a stand-in, {end - H["BPREP_BASE"]} bytes of zeros (data-only)'
    calls = sorted({int(a, 16) for a in re.findall(r'FN1ST\((0x[0-9A-Fa-f]+)\)', open(SRC, encoding='utf-8').read())})
    pins = pinned_1st(mods) if mods else None
    if pins is not None:
        calls = compiled_calls(calls)
        lost = [a for a in calls if a not in pins]
        if lost: sys.exit('the overlay calls 1ST functions the image\'s 1ST doesn\'t keep at their address: '
                          + ' '.join(f'{a:08X}' for a in lost))
    base = H['BPREP_BASE']
    tmp = os.path.join(WORK, 'tmp')
    os.makedirs(tmp, exist_ok=True)
    work = tempfile.mkdtemp(prefix='bprep_', dir=tmp)
    try:
        obj, so, s, ld, elf, binf = (os.path.join(work, n) for n in ('bprep.o', 'head.o', 'head.s', 'bprep.ld', 'bprep.elf', 'bprep.bin'))
        flags = list(hybrid.CFLAGS)
        if '-DOPT_BATTLE_PREP=1' not in flags: flags.append('-DOPT_BATTLE_PREP=1')
        hybrid.run([hybrid.tool('gcc'), *flags, '-I', INC, '-c', SRC, '-o', obj])
        open(s, 'w', encoding='utf-8', newline='\n').write('\n'.join([
            '\t.section .head,"ax"', '\t.align 2', '\t.global _bprep_entry', '_bprep_entry:',
            '\tmov.l\t1f,r0', '\tjmp\t@r0', '\tnop', '\t.align 2', '1:\t.long\t_bprep_main', '']))
        hybrid.run([hybrid.tool('as'), '-big', '-o', so, s])
        lds = [f'PROVIDE({k} = 0x{v:08X});' for k, v in hybrid.LIBGCC.items()]
        lds += ['SECTIONS {', f'  . = 0x{base:08X};', '  .head : { KEEP(*(.head)) }', '  .text : { *(.text*) }',
                '  .rodata : { *(.rodata*) }', '  .data : { *(.data*) }', '  _bprep_file_end = .;',
                f'  . = 0x{base + H["BPREP_CODE_BYTES"]:08X};',
                '  .bss (NOLOAD) : { _bprep_bss = .; *(.bss*) *(COMMON) . = ALIGN(4); _bprep_bss_end = .; }',
                '  /DISCARD/ : { *(.comment) *(.note*) *(.eh_frame*) }', '}']
        open(ld, 'w', encoding='utf-8', newline='\n').write('\n'.join(lds) + '\n')
        hybrid.run([hybrid.tool('ld'), '-EB', '-T', ld, '-o', elf, so, obj])
        nm = hybrid.run([hybrid.tool('nm'), '-n', elf])
        und = re.findall(r'^\s+U\s+(\S+)$', nm, re.M)
        if und: sys.exit(f'the overlay names undefined symbols: {und}')
        hybrid.run([hybrid.tool('objcopy'), '-O', 'binary', '-R', '.bss', elf, binf])
        syms = {p[2]: int(p[0], 16) for p in (ln.split() for ln in nm.splitlines()) if len(p) == 3}
        open(os.path.join(out, 'bprep.map'), 'w', encoding='utf-8', newline='\n').write(nm)
        data = open(binf, 'rb').read()
    finally:
        shutil.rmtree(work, ignore_errors=True)
    if syms.get('_bprep_entry') != base: sys.exit('the entry is not at the overlay\'s start')
    if len(data) != syms['_bprep_file_end'] - base: sys.exit('the overlay is not its sections laid out')
    if len(data) > H['BPREP_TABLE_OFS']:
        sys.exit(f'the overlay is {len(data)} bytes: past its table at +0x{H["BPREP_TABLE_OFS"]:X} (raise BPREP_CODE_BYTES)')
    if syms['_bprep_bss_end'] > H['BPREP_BUF']:
        sys.exit(f'the overlay\'s state ends at {syms["_bprep_bss_end"]:08X}, past its picture buffer {H["BPREP_BUF"]:08X}')
    return data, (f'overlay {len(data)} of {H["BPREP_TABLE_OFS"]} bytes at {base:08X} ({H["BPREP_TABLE_OFS"] - len(data)} free), '
                  f'state {syms["_bprep_bss_end"] - syms["_bprep_bss"]} bytes from {syms["_bprep_bss"]:08X}; 1ST calls '
                  + ' '.join(f'{a:08X}' for a in calls) + ('' if pins is None else ' (pinned in the image\'s 1ST)'))


def table(pics, scenario, yn=(0, 0), film=False):
    """the table (BprepTable): the scenario's picture for banks 0-2, none for the PD's; the Yes / No icons' place in the
    overlay's part; the scenario's locks"""
    n = len(pics)
    first = H['BPREP_CODE_BYTES']
    offs, at = [], first
    for p in pics:
        offs.append((at, len(p)))
        at += (len(p) + SECTOR - 1) // SECTOR * SECTOR
    if film and any(b - a != H['BPREP_PIC_STRIDE'] for (a, _), (b, _) in zip(offs, offs[1:])):
        sys.exit('the film pictures are not a stride apart')      # (version 3: one entry, the first frame; the rest at the stride)
    none = H['BPREP_NONE']
    # (the PD Standalone's active bank byte, banks.h BANK_ACTIVE, reads 0 as it boots into bank 3: the table names the picture
    # for both; there is no other bank on that disc)
    bank = [0 if n else none, none, none, 0 if n else none] if scenario == 'PD' else [0 if n else none] * 3 + [none]
    first = FILM_IDS.get(scenario, 0)
    t = struct.pack('>IHBB4BBBBB', H['BPREP_MAGIC'], H['BPREP_VERSION'], 1 if film else n, 0, *bank, n if film else 0,
                    first if film else 0, H['BPREP_FILM_MAP_MAX'] if film else 0, 0)
    for k in range(H['BPREP_PICS_MAX']):
        t += struct.pack('>II', *(offs[k] if k < (1 if film else n) else (0, 0)))
    locks = _locks().get(scenario, [])
    listed = bprep_locked()
    missing = sorted({b for b, *_ in locks if not listed(BANKS[scenario], b)})
    if missing: sys.exit(f'locks for battles {missing} ({scenario}) are not in battle_prep.h BPREP_LOCKED: X002 would not read the overlay there')
    if len(locks) > H['BPREP_LOCKS_MAX']: sys.exit(f'{len(locks)} locks: more than the table holds')
    t += struct.pack('>HHBB', yn[0], yn[1], len(locks), 0)
    for b, kind, cid, lim, flag in locks:
        t += struct.pack('>BBBBH', b, kind, cid, lim, flag)
    t += bytes(6 * (H['BPREP_LOCKS_MAX'] - len(locks)))          # (the lock array's unused entries)
    fmap, picks = [255 if film else 0] * H['BPREP_FILM_MAP_MAX'], film_picks(scenario) if film else {}
    for b, i in picks.items(): fmap[b - first] = i
    t += bytes(fmap)                                            # BP21: the frame of each battle id (255: the default, id modulo n)
    if len(t) > 0x100: sys.exit('the table is past its 0x100 bytes')
    return t, offs


def build(scenario, out, disc=None, mods=None, want_preview=False, s3disc=None, discs=None):
    """DISCS {S2|S3|PD: image}: where the film frames come from (else SF3_DISCS, else the project's originals)"""
    os.makedirs(out, exist_ok=True)
    code, rep = overlay(out, mods)
    pd = scenario == 'PD'
    if os.environ.get('BPREP_NO_S1') == '1': disc = False         # (developers: build as without the Scenario 1 disc)
    track = None if disc is False else s1_disc(disc, 'PD' if pd else 'S1')
    tom = tomega(track, PD_PICTURE if pd else 'TOMEGA.SPR') if track else None
    pics, lines, is_film = [], [rep], False
    if pd and tom and len(tom) >= 2 * H['BPREP_PIC_W'] * PD_ROWS:
        blob, pal, idx = picture(tom, None)
        pics.append(blob)
        used = len(set(i for r in idx for i in r))
        lines.append(f'picture: {PD_PICTURE} (PD) from {os.path.basename(track)}, in {H["BPREP_PIC_W"]} x {H["BPREP_PIC_H"]}, '
                     f'{used} colours, {len(blob)} bytes')
        if want_preview: preview(os.path.join(out, 'preview.ppm'), pal, idx)
    elif not pd and tom and len(tom) >= 4 * VIEW_BYTES and H['BPREP_FILM_WHEN'] != 1:
        blob, pal, idx = picture(tom, VIEWS[scenario])
        pics.append(blob)
        used = len(set(i for r in idx for i in r))
        lines.append(f'picture: TOMEGA.SPR view {VIEWS[scenario]} ({scenario}) from {os.path.basename(track)}, widened to '
                     f'{H["BPREP_PIC_W"]} x {H["BPREP_PIC_H"]}, {used} colours, {len(blob)} bytes')
        if want_preview: preview(os.path.join(out, 'preview.ppm'), pal, idx)
    elif not pd and FILM_FRAMES.get(scenario) and film_discs(scenario, discs):
        film, src = film_pictures(scenario, film_discs(scenario, discs))
        film = film if H['BPREP_FILM_PICK'] != 1 else film[:1]       # (BP21 B: one fixed frame, the first)
        if film:
            pics, is_film = [b for b, _, _ in film], True
            used = [len(set(i for r in idx for i in r)) for _, _, idx in film]
            lines.append(f'picture: {len(film)} frame(s) of the {scenario} intro film from the {src} disc, 320 x 224 under the round frame '
                         f'in {H["BPREP_PIC_W"]} x {H["BPREP_PIC_H"]}, {min(used)}-{max(used)} colours, {len(pics[0])} bytes each '
                         f'({H["BPREP_PIC_STRIDE"]} on the disc), {len(pics) * H["BPREP_PIC_STRIDE"]} bytes in all (BP20 / BP21)')
            if want_preview:
                for k, (_, pal, idx) in enumerate(film): preview(os.path.join(out, f'preview{k:02d}.ppm'), pal, idx)
    if not pics:
        lines.append('picture: none (no PD disc with ' + PD_PICTURE + ': the screen shows black)' if pd else
                     'picture: none (no Scenario 1 disc with TOMEGA.SPR: the screen shows black; BP13)')
    yn = yes_no_icons(disc_track('S3', s3disc))
    yn_at = (len(code) + 3) & ~3
    if yn and yn_at + len(yn) > H['BPREP_TABLE_OFS']:
        sys.exit(f'the overlay ({len(code)} bytes) and the Yes / No icons ({len(yn)}) pass the table at +0x{H["BPREP_TABLE_OFS"]:X}')
    lines.append(f'Yes / No icons: {len(yn)} bytes from the S3 disc\'s X021.BIN at +0x{yn_at:X}' if yn else
                 'Yes / No icons: none (no S3 disc with X021.BIN\'s question icons): the prompt shows no icons')
    lines.append(f'locks: {len(_locks().get(scenario, []))} ({scenario})')
    t, offs = table(pics, scenario, (yn_at, len(yn)) if yn else (0, 0), is_film)
    code = code + bytes(yn_at - len(code)) + yn if yn else code
    head = code + bytes(H['BPREP_TABLE_OFS'] - len(code)) + t
    head += bytes(H['BPREP_CODE_BYTES'] - len(head))
    data = bytearray(head)
    for (at, _), p in zip(offs, pics):
        data += bytes(at - len(data)) + p
    data += bytes(-len(data) % SECTOR)
    open(os.path.join(out, NAME), 'wb').write(data)
    lines.append(f'{NAME}: {len(data)} bytes ({len(data) // SECTOR} sectors), {len(pics)} picture(s)')
    extra = os.environ.get('HYBRID_EXTRA_CFLAGS', '').split()
    open(os.path.join(out, 'cflags.txt'), 'w', encoding='utf-8', newline='\n').write(
        ' '.join(extra + ([] if '-DOPT_BATTLE_PREP=1' in extra else ['-DOPT_BATTLE_PREP=1'])) + '\n')
    open(os.path.join(out, 'bprep.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')
    print('\n'.join(lines))
    return os.path.join(out, NAME)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--scenario', required=True, choices=SCENARIOS)
    ap.add_argument('--disc', action='append', default=[], metavar='S1|PD|S3=IMAGE', help='S1=IMAGE (the views), PD=IMAGE (the PD picture), S3=IMAGE (the Yes / No icons)')
    ap.add_argument('--out', default=OUT)
    ap.add_argument('--modules', help='the image\'s relinked engine (1ST.BIN.map: the pins)')
    ap.add_argument('--film-from', action='append', default=[], metavar='S2|S3|PD=IMAGE', help='the disc a scenario film frames are cut from (else SF3_DISCS)')
    ap.add_argument('--no-disc', action='store_true', help='no Scenario 1 disc (the builder\'s: none linked): no picture')
    ap.add_argument('--preview', action='store_true')
    a = ap.parse_args()
    disc = next((d.partition('=')[2] for d in a.disc if d.partition('=')[0] == ('PD' if a.scenario == 'PD' else 'S1')), None)
    s3 = next((d.partition('=')[2] for d in a.disc if d.partition('=')[0] == 'S3'), None)
    film = {d.partition('=')[0]: d.partition('=')[2] for d in a.film_from}
    build(a.scenario, a.out, False if a.no_disc else disc, a.modules, a.preview, s3, film)


if __name__ == '__main__':
    main()
