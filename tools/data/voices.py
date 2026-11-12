"""Voice clips (VOICE.DAT on every disc, VOICEEG.DAT on S3 and the PD): one WAV per clip plus a machine manifest per file;
the writer rebuilds every file byte for byte (docs/DATA_FORMATS.md §6h). Also the tables that name clips, as data
tables (docs/DATA_TABLES.md §9g): the debug sound test's clip list (X018) and the combat voices (X045, S3 and PD).

    python -I tools/data/voices.py [--discs S1,S2,S3,PD] [--out DIR]      # extract + round trip
    python -I tools/data/voices.py --build DIR/<disc>/sound OUTDIR         # rebuild the voice files
    python -I tools/data/voices.py --tables [TAG ...]                      # the tables' round trip

The file (X039, Sega's PCM voice library, streams a clip from its start sector: export 0 (file id, sector)): clips
back to back, each on a sector (0x800 bytes):
  the header sector  {u32 frames, u32 channels (1), u32 bits (8), 80-bit extended sample rate}, zeros to 0x800 (X039's
                     header parse: channels 1-2, 8 or 16 bits, the rate's integer part)
  the samples        signed 8-bit PCM, mono, zero-filled to the sector's end
  a gap              zero sectors before the next clip: 1 after every clip but one (S2, S3, PD VOICE.DAT clip 6: 0)
The rate: 22,050 Hz but for two clips (S2, S3, PD VOICE.DAT 6 and 55: 22,254.545 Hz, the 80-bit value kept). The
file's first clip starts at sector 0: its header is the file's only header. Clips S1 134, S2 313, S3 / PD 547, VOICEEG 7.

The editable form, DIR/<disc>/sound/ (DIR = Work/data; game data, never into the repo):
  voices/<STEM>/<nnn>.wav     each clip in file order: mono 8-bit, the header's rate (its integer part)
  voices/manifests/<FILE>.json  the machine file: per clip its frames, gap sectors and checksum, the exact 80-bit rate
                              where it is not an integer, any non-zero bytes after the samples (none on the discs)
The writer lays the clips out again from the WAVs (a new WAV number goes after the others; a missing one drops its
clip): a clip may grow or shrink, the clips after it move by whole sectors; the tables below follow (their clip column
names the clip, not the sector). It takes mono 8-bit WAVs only (every clip on the discs is; X039 also takes 2
channels and 16 bits, their layout in the stream is not verified)."""
import os, sys, struct, argparse, hashlib, shutil
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import common, manifest, wavio                                      # noqa: E402
from common import Col, Table, Patch, number, TAGS                  # noqa: E402
from mpd import b64, unb64                                          # noqa: E402

SECTOR = 0x800
FILES = ('VOICE.DAT', 'VOICEEG.DAT')
SIG = struct.pack('>II', 1, 8)                                      # a header's channels and bits (+4)


def stem(name): return name.rsplit('.', 1)[0]


# ------------------------------------------------------------------------------------------------ the 80-bit rate
def rate_int(ext):
    """the integer part of an 80-bit extended number (X039 takes the same)"""
    e, m = struct.unpack('>HQ', ext)
    sh = 16383 + 63 - (e & 0x7FFF)
    return m >> sh if 0 <= sh < 64 else 0


def rate_ext(rate):
    """an integer rate as an 80-bit extended number"""
    if rate <= 0: raise ValueError(f'sample rate {rate}')
    n = rate.bit_length()
    return struct.pack('>HQ', 16383 + n - 1, rate << (64 - n))


# ------------------------------------------------------------------------------------------------ reading
def is_header(b, o):
    return b[o + 4:o + 12] == SIG and struct.unpack_from('>I', b, o)[0] <= len(b) - o - SECTOR


def parse(b):
    """[dict(start, frames, ext, pcm, gap, fill, tail)] in file order; the clips must tile the file"""
    if len(b) % SECTOR: raise ValueError(f'{len(b)} bytes: not whole sectors')
    nsec = len(b) // SECTOR
    clips, s = [], 0
    while s < nsec:
        o = s * SECTOR
        if not is_header(b, o): raise ValueError(f'sector {s}: no clip header')
        frames = struct.unpack_from('>I', b, o)[0]
        data = (frames + SECTOR - 1) // SECTOR
        nxt = s + 1 + data
        while nxt < nsec and not is_header(b, nxt * SECTOR): nxt += 1
        after = b[o + SECTOR + frames:nxt * SECTOR]
        clips.append(dict(start=s, frames=frames, ext=b[o + 12:o + 22], pcm=b[o + SECTOR:o + SECTOR + frames],
                          gap=nxt - s - 1 - data, fill=after if any(after) else None,
                          tail=b[o + 22:o + SECTOR] if any(b[o + 22:o + SECTOR]) else None))
        s = nxt
    return clips


def starts(b):
    """the clips' start sectors (header by header, without copying the samples)"""
    out, s, nsec = [], 0, len(b) // SECTOR
    while s < nsec:
        o = s * SECTOR
        if not is_header(b, o): raise ValueError(f'sector {s}: no clip header')
        out.append(s)
        s += 1 + (struct.unpack_from('>I', b, o)[0] + SECTOR - 1) // SECTOR
        while s < nsec and not is_header(b, s * SECTOR): s += 1
    return out


def extract_file(name, b, outdir):
    clips = parse(b)
    wdir = os.path.join(outdir, 'voices', stem(name))
    os.makedirs(wdir, exist_ok=True)
    ms = []
    for n, c in enumerate(clips):
        rate = rate_int(c['ext'])
        wavio.write(os.path.join(wdir, f'{n:03d}.wav'), c['pcm'], 8, rate)
        e = dict(n=n, frames=c['frames'], gap=c['gap'], sha1=hashlib.sha1(c['pcm']).hexdigest())
        if c['ext'] != rate_ext(rate): e['rate80'] = c['ext'].hex()
        if c['fill']: e['fill'] = b64(c['fill'])
        if c['tail']: e['tail'] = b64(c['tail'])
        ms.append(e)
    m = dict(format='voice', file=name, size=len(b), sha1=hashlib.sha1(b).hexdigest(), clips=ms)
    return m, clips


# ------------------------------------------------------------------------------------------------ writing
def build_file(m, srcdir):
    name = m['file']
    wdir = os.path.join(srcdir, 'voices', stem(name))
    known = {c['n']: c for c in m['clips']}
    extra = sorted(int(f[:-4]) for f in os.listdir(wdir) if f.endswith('.wav') and f[:-4].isdigit()
                   and int(f[:-4]) not in known) if os.path.isdir(wdir) else []
    out = bytearray()
    for n in [c['n'] for c in m['clips']] + extra:
        p = os.path.join(wdir, f'{n:03d}.wav')
        if not os.path.exists(p): continue
        w = wavio.read(p)
        if w['bits'] != 8: raise ValueError(f'{p}: {w["bits"]}-bit; the voice files hold mono 8-bit clips')
        c = known.get(n, {})
        ext = bytes.fromhex(c['rate80']) if 'rate80' in c and rate_int(bytes.fromhex(c['rate80'])) == w['rate'] \
            else rate_ext(w['rate'])
        tail = unb64(c['tail']) if 'tail' in c else bytes(SECTOR - 22)
        out += struct.pack('>III', w['frames'], 1, 8) + ext + tail
        out += w['pcm']
        if 'fill' in c and c['frames'] == w['frames']:
            out += unb64(c['fill'])                                 # the bytes after the samples as they were
        else:
            out += bytes(-len(out) % SECTOR) + bytes(SECTOR * c.get('gap', 1))
        if len(out) % SECTOR: raise ValueError(f'{name} clip {n}: does not end on a sector')
    return bytes(out)


def build(srcdir, names=None):
    """{file name: bytes} of every voice file with a manifest in srcdir/voices/manifests"""
    return {n: build_file(m, srcdir) for n, m in manifest.all_in(os.path.join(srcdir, 'voices')).items()
            if names is None or n in names}


# ------------------------------------------------------------------------------------------------ the tables
# The tables hold start sectors; a sector that starts a clip is written as the clip ('VOICE.DAT:<n>', the WAV's number),
# any other as the number. The writers turn clips back into sectors from the voice file as built: BUILT[tag][file]
# (bytes) when a builder has set it, else the disc's own file.
BUILT = {}
_STARTS = {}


def clip_starts(d, name):
    b = BUILT.get(d.tag, {}).get(name) or d.read(name)
    k = (d.tag, name, len(b), hashlib.sha1(b[:SECTOR]).digest())
    if k not in _STARTS: _STARTS[k] = starts(b)
    return _STARTS[k]


def clip_cell(d, name, sector):
    st = clip_starts(d, name)
    try: return manifest.asset(name, st.index(sector))
    except ValueError: return str(sector)


def clip_sector(d, name, cell, where, hi=0x7FFF):
    """a clip cell -> its start sector (hi: the table's largest sector; X045's are signed 16-bit)"""
    s = (cell or '').strip()
    if '/' in s:
        t, s = s.split('/', 1)
        if t != d.tag: raise ValueError(f'{where}: {t}/{s} is another disc\'s clip')
    if ':' not in s:
        v = number(s)
        if not -1 <= v <= hi: raise ValueError(f'{where}: sector {v} outside -1..{hi}')
        return v
    f, n = manifest.parse_asset(s)
    if f != name: raise ValueError(f'{where}: {s} is not a clip of {name}')
    st = clip_starts(d, name)
    if not 0 <= n < len(st): raise ValueError(f'{where}: {name} has no clip {n} (0-{len(st) - 1})')
    if st[n] > hi: raise ValueError(f'{where}: clip {n} starts at sector {st[n]}, past the table\'s {hi}')
    return st[n]


CLIP = lambda where: Col('clip', 'text', 0, desc='the clip: \'VOICE.DAT:<n>\' (the WAV voices/VOICE/<n>.wav; written '
                         'back as its start sector), or a sector number that starts no clip', where=where)
LENGTH = lambda where: Col('length', 's', 2, desc='the time X014 holds the combat scene for the clip (raw; on the '
                           'discs the clip\'s sectors, header and gap included, x 128)', where=where)

# X018: the sound test's clip list, u16 start sectors; the count is the limit before it (voices: the last entry) + 1
TEST = dict(S1=0x1B80, S2=0x1E00, S3=0x200C, PD=0x200C)
WT = 'X018 sound test (S3 0x0608A00C; the limits before it, 0x06089FFC: the last entry at -4)'
# X045: the action rows {s16 unit, s16 action, s16 sector, s16 length}, the special rows {s16 unit, u8 kind, u8 n,
# s16 sector, s16 length}; places and counts are the code's literals (0x060A0414 / 0x060A057C the tables, the loop
# limits at 0x060A0464 / 0x060A05C2); the small tables {s16 sector, s16 length} before them
X045 = dict(S3=(0x660, 321, 0x1068, 206), PD=(0x660, 323, 0x1078, 208))
PICKS = ((0x5C8, 9), (0x5EC, 6), (0x604, 6), (0x61C, 4), (0x62C, 4), (0x63C, 9))
WA = 'X045 action table (S3 0x060A0660)'
WS = 'X045 special table (S3 0x060A1068, PD 0x060A1078)'
WP = 'X045 small tables (0x060A05C8-0x060A065F)'
X045_BASE = 0x060A0000


class VoiceTest(Table):
    name = 'voice_test'
    doc = 'the debug sound test\'s voice list: entry n plays this clip'
    COLS = [Col('entry', 'u', 2, desc='the sound test\'s voice number', where=WT), CLIP(WT)]

    def columns(self, tag=None): return self.COLS
    def available(self, d): return d.tag in TEST and d.has('VOICE.DAT')

    def count(self, d):
        return struct.unpack_from('>I', d.read('X018.BIN'), TEST[d.tag] - 4)[0] + 1

    def read(self, d):
        x, o = d.read('X018.BIN'), TEST[d.tag]
        return [dict(entry=str(i), clip=clip_cell(d, 'VOICE.DAT', struct.unpack_from('>H', x, o + 2 * i)[0]))
                for i in range(self.count(d))]

    def write(self, d, rows):
        n = self.count(d)
        by = {number(r['entry']): r for r in rows}
        if sorted(by) != list(range(n)): raise ValueError(f'voice_test: entries must be 0-{n - 1} (the sound test\'s limit)')
        out = b''.join(struct.pack('>H', clip_sector(d, 'VOICE.DAT', by[i]['clip'], f'voice_test {i}', 0xFFFF) & 0xFFFF)
                       for i in range(n))
        return [Patch('X018.BIN', TEST[d.tag], out)]


class VoiceRows(Table):
    """X045's action or special rows: a fixed count of 8-byte rows"""
    def available(self, d): return d.tag in X045 and d.has('X045.BIN')
    def place(self, d): raise NotImplementedError
    def unpack(self, rec): raise NotImplementedError
    def pack(self, r, where): raise NotImplementedError

    def read(self, d):
        x, (o, n) = d.read('X045.BIN'), self.place(d)
        rows = []
        for i in range(n):
            r = self.unpack(x[o + 8 * i:o + 8 * i + 8])
            sec, ln = struct.unpack_from('>hh', x, o + 8 * i + 4)
            rows.append(dict(row=str(i), **r, clip=clip_cell(d, 'VOICE.DAT', sec), length=str(ln)))
        return rows

    def write(self, d, rows):
        o, n = self.place(d)
        by = {number(r['row']): r for r in rows}
        if sorted(by) != list(range(n)): raise ValueError(f'{self.name}: rows must be 0-{n - 1} (the code\'s count)')
        out = bytearray()
        for i in range(n):
            r, w = by[i], f'{self.name} row {i}'
            out += self.pack(r, w) + struct.pack('>hh', clip_sector(d, 'VOICE.DAT', r['clip'], w), number(r['length']))
        return [Patch('X045.BIN', o, bytes(out))]


class VoiceActions(VoiceRows):
    name = 'voice_actions'
    doc = 'the combat voices for actions: a unit\'s clip for an attack, a spell or an item (the first row that fits)'
    COLS = [Col('row', 'u', 2, desc='the row, searched in this order', where=WA),
            Col('unit', 'x', 2, desc='the unit: a character id, or 0x2000 + a monster id or combat model', where=WA),
            Col('action', 'x', 2, desc='bits 0-11 the action (0 an attack, else the spell or item; 0x3DD-0x3E5 the '
                'kinds X045 tests), bit 14 far or boss scenes only (as stored)', where=WA),
            CLIP(WA), LENGTH(WA)]

    def columns(self, tag=None): return self.COLS
    def place(self, d): return X045[d.tag][0], X045[d.tag][1]

    def unpack(self, rec):
        u, a = struct.unpack_from('>HH', rec, 0)
        return dict(unit=f'0x{u:04X}', action=f'0x{a:04X}')

    def pack(self, r, where):
        return struct.pack('>HH', number(r['unit']) & 0xFFFF, number(r['action']) & 0xFFFF)


class VoiceSpecials(VoiceRows):
    name = 'voice_specials'
    doc = 'the combat voices for specials: a unit\'s clip for a special (the first row that fits)'
    COLS = [Col('row', 'u', 2, desc='the row, searched in this order', where=WS),
            Col('unit', 'x', 2, desc='the unit: a character id, or 0x2000 + a monster id or combat model', where=WS),
            Col('kind', 'u', 1, desc='the special (99 any; 0xBE-0xC1 groups X045 tests)', where=WS),
            Col('n', 'u', 1, desc='the value X014 keeps at 0x0609D0B6, + 1 (99 any)', where=WS),
            CLIP(WS), LENGTH(WS)]

    def columns(self, tag=None): return self.COLS
    def place(self, d): return X045[d.tag][2], X045[d.tag][3]

    def unpack(self, rec):
        u, k, n = struct.unpack_from('>HBB', rec, 0)
        return dict(unit=f'0x{u:04X}', kind=str(k), n=str(n))

    def pack(self, r, where):
        k, n = number(r['kind']), number(r['n'])
        if not (0 <= k <= 0xFF and 0 <= n <= 0xFF): raise ValueError(f'{where}: kind {k} / n {n} outside a byte')
        return struct.pack('>HBB', number(r['unit']) & 0xFFFF, k, n)


class VoicePicks(Table):
    name = 'voice_picks'
    doc = 'the combat voices X045 picks in code for a few characters and models: its small tables of clips'
    COLS = [Col('table', 'x', 4, desc='the table\'s address (0x060A05C8 character 14\'s nine, 0x060A05EC character '
                '38\'s six, 0x060A0604 character 58\'s six (attacks), 0x060A061C model 0x203F\'s four, 0x060A062C model '
                '0x2090\'s four, 0x060A063C models 0x208D-0x208F, three each)', where=WP, width=8),
            Col('index', 'u', 1, desc='the entry', where=WP), CLIP(WP), LENGTH(WP)]

    def columns(self, tag=None): return self.COLS
    def available(self, d): return d.tag in X045 and d.has('X045.BIN')

    def read(self, d):
        x, rows = d.read('X045.BIN'), []
        for o, n in PICKS:
            for i in range(n):
                sec, ln = struct.unpack_from('>hh', x, o + 4 * i)
                rows.append(dict(table=f'0x{X045_BASE + o:08X}', index=str(i), clip=clip_cell(d, 'VOICE.DAT', sec),
                                 length=str(ln)))
        return rows

    def write(self, d, rows):
        by = {(number(r['table']), number(r['index'])): r for r in rows}
        want = {(X045_BASE + o, i) for o, n in PICKS for i in range(n)}
        if set(by) != want: raise ValueError('voice_picks: the rows must be the six tables\' entries, no more, no fewer')
        out = bytearray()
        for o, n in PICKS:
            for i in range(n):
                r, w = by[(X045_BASE + o, i)], f'voice_picks 0x{X045_BASE + o:08X} {i}'
                out += struct.pack('>hh', clip_sector(d, 'VOICE.DAT', r['clip'], w), number(r['length']))
        return [Patch('X045.BIN', PICKS[0][0], bytes(out))]


TABLES = [VoiceTest(), VoiceActions(), VoiceSpecials(), VoicePicks()]
NATURAL = dict(voice_test=('entry',), voice_actions=('row',), voice_specials=('row',), voice_picks=('table', 'index'))

for _t in TABLES:
    _t.key = NATURAL[_t.name]
    type(_t).__doc__ = _t.doc


def merged(m):
    import scenefiles as sf
    return sf.stacked(m, TABLES, NATURAL)


# ------------------------------------------------------------------------------------------------ the run
def extract(tag, root):
    d = common.disc(tag)
    outdir = os.path.join(root, tag, 'sound')
    vdir = os.path.join(outdir, 'voices')
    if os.path.isdir(vdir): shutil.rmtree(vdir)
    os.makedirs(os.path.join(vdir, 'manifests'), exist_ok=True)
    names = [n for n in FILES if d.has(n)]
    lines, ok = [], True
    for n in names:
        b = d.read(n)
        m, clips = extract_file(n, b, outdir)
        manifest.write(manifest.path(vdir, n), m)
        got = build_file(m, outdir)
        same = got == b
        ok &= same
        wav = sum(os.path.getsize(os.path.join(vdir, stem(n), f)) for f in os.listdir(os.path.join(vdir, stem(n))))
        gaps = {c['gap'] for c in clips}
        lines.append(f'{tag} {n}: {len(b):,} bytes, {len(clips)} clips ({sum(c["frames"] for c in clips):,} frames, '
                     f'{wav:,} bytes of WAV; gaps {sorted(gaps)}, {sum(1 for c in clips if c["ext"] != rate_ext(rate_int(c["ext"])))} '
                     f'non-integer rates): ' + ('rebuilt byte-identical' if same else 'DIFFERENT'))
    return lines, ok


def tables_run(tags):
    ok = True
    for tag in tags:
        d = common.disc(tag)
        for t in TABLES:
            if not t.available(d): print(tag, t.name, 'not on this disc'); continue
            rows = t.read(d)
            good, msg = common.round_trip(t, d, rows)
            ok &= good
            raw = sum(1 for r in rows if ':' not in r['clip'])
            print(tag, t.name, len(rows), 'OK' if good else 'FAILS', msg, f'({raw} sectors not a clip start)' if raw else '')
    return ok


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--discs', default=','.join(TAGS))
    ap.add_argument('--out', default=common.WORK_DATA)
    ap.add_argument('--build', nargs=2, metavar=('SRC', 'OUTDIR'))
    ap.add_argument('--tables', nargs='*')
    a = ap.parse_args()
    if a.tables is not None:
        sys.exit(0 if tables_run(a.tables or TAGS) else 1)
    if a.build:
        os.makedirs(a.build[1], exist_ok=True)
        for n, b in build(a.build[0]).items():
            with open(os.path.join(a.build[1], n), 'wb') as f: f.write(b)
            print(n, len(b), hashlib.sha1(b).hexdigest())
        return
    report, ok = [], True
    for tag in a.discs.split(','):
        lines, good = extract(tag, a.out); ok &= good
        print('\n'.join(lines), flush=True); report += lines
    if a.discs == ','.join(TAGS):
        with open(os.path.join(a.out, 'voices_report.txt'), 'w', encoding='utf-8', newline='\n') as f:
            f.write('Voice files: WAV + manifests -> files, compared with the disc (tools/data/voices.py)\n\n'
                    + '\n'.join(report) + '\n')
    sys.exit(0 if ok else 1)


if __name__ == '__main__':
    main()
