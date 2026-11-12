"""Tone banks (TON): every *.TON of a disc as one WAV per sample and CSV for the voices, layers and tables, plus a machine
manifest per file; the writer rebuilds every file byte for byte (docs/DATA_FORMATS.md §6g).

    python -I tools/data/tones.py [--discs S1,S2,S3,PD] [--out DIR]       # extract + round trip
    python -I tools/data/tones.py --build DIR/<disc>/sound OUTDIR          # rebuild the TON files

The bank (the 68000 driver reads it in sound RAM; decomp/drv68k):
  u16 offsets: [mixer tables, velocity tables, PEG tables, PLFO tables, voice 0, voice 1, ...]; the first offset is
    the offset table's own size (2 x count). The tables are back to back: mixer entries 18 bytes, velocity 10, PEG 10,
    PLFO 4 (a layer's bytes +0x1D, +0x1E, +0x1F pick its velocity, PEG and PLFO entry).
  Voice: 4 bytes {b0, b1, layers - 1, b3}, then 0x20 bytes a layer: key_lo, key_hi, then the SCSP slot registers 0-10
    (reg 0 bits 6-5 loop mode, bit 4 8-bit PCM, bits 3-0 + reg 1 the sample address from the bank's start; reg 2 the
    loop start, reg 3 the loop end, in samples; reg 4 the envelope rates, reg 5 decay level / release / key scaling,
    reg 6 total level, reg 7 modulation, reg 8 pitch (0: the driver sets it), reg 9 the LFOs, reg 10 the input
    mixer), +0x18 direct send level and pan, +0x19 base note, +0x1A fine tune (signed), +0x1B and +0x1C the sources
    the driver turns into reg 7's modulation inputs (lv3.c midi_note_on), +0x1D, +0x1E, +0x1F the table entries.
  The samples after the voices (each at an even address), PCM signed, 16-bit big-endian or 8-bit.

The editable form, DIR/<disc>/sound/ (DIR = Work/data; game data, never into the repo):
  tones/<STEM>/<n>.wav      each sample (n in address order), 8-bit or 16-bit as stored, 44,100 Hz; its smpl chunk
                            holds the loop start and end (registers 2 and 3) and, for viewing, the first layer's base
                            note and loop mode. A WAV's last frame is the loop end: frames past a smpl loop's end are
                            stored but not played.
  tone_voices.csv           file, voice, b0, b1, b3: the voice header bytes (byte 2 = the layer rows' count)
  tone_layers.csv           file, voice, layer, the layer's fields (raw, the register's bit fields), sample (n)
  tone_tables.csv           file, table (mixer, velocity, peg, plfo), entry, data (the entry's bytes, hex)
  tones/manifests/<FILE>.json   the machine file: the samples' order with the bytes between and after them
SOUND.DAT's tone bank (S2, S3, PD) is one more bank here, named SOUND.DAT.TONE1 (tones/SOUND.DAT.TONE1/); its area's
bytes past the bank are its tail; sounddat.py puts it back into SOUND.DAT.
The writer places the samples in the manifest's order (new WAV numbers after them) and works out every address,
offset, the 8-bit flag and the loop registers from the WAVs."""
import os, sys, struct, argparse, hashlib, collections, shutil
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import common, manifest, wavio, sounddat                            # noqa: E402
from mpd import b64, unb64                                          # noqa: E402

u16 = lambda b, o: struct.unpack_from('>H', b, o)[0]
RATE = 44100
TABLES = (('mixer', 18), ('velocity', 10), ('peg', 10), ('plfo', 4))
LOOP_SMPL = {0: 0, 1: 0, 2: 2, 3: 1}          # loop mode -> smpl loop type (forward, backward, alternating)

# a layer's fields: (column, byte offset, bytes, shift, bits, signed); the sample's address, 8-bit flag and loop
# registers (reg 0 bits 4-0, regs 1-3) come from the WAV
FIELDS = (
    ('key_lo', 0x00, 1, 0, 8, 0), ('key_hi', 0x01, 1, 0, 8, 0),
    ('reg0_x', 0x02, 2, 11, 5, 0), ('sbctl', 0x02, 2, 9, 2, 0), ('ssctl', 0x02, 2, 7, 2, 0),
    ('loop_mode', 0x02, 2, 5, 2, 0),
    ('d2r', 0x0A, 2, 11, 5, 0), ('d1r', 0x0A, 2, 6, 5, 0), ('eghold', 0x0A, 2, 5, 1, 0), ('ar', 0x0A, 2, 0, 5, 0),
    ('reg5_x', 0x0C, 2, 15, 1, 0), ('lpslnk', 0x0C, 2, 14, 1, 0), ('krs', 0x0C, 2, 10, 4, 0), ('dl', 0x0C, 2, 5, 5, 0),
    ('rr', 0x0C, 2, 0, 5, 0),
    ('reg6_x', 0x0E, 2, 10, 6, 0), ('stwinh', 0x0E, 2, 9, 1, 0), ('sdir', 0x0E, 2, 8, 1, 0), ('tl', 0x0E, 2, 0, 8, 0),
    ('mdl', 0x10, 2, 12, 4, 0), ('mdxsl', 0x10, 2, 6, 6, 0), ('mdysl', 0x10, 2, 0, 6, 0),
    ('reg8', 0x12, 2, 0, 16, 0),
    ('lfore', 0x14, 2, 15, 1, 0), ('lfof', 0x14, 2, 10, 5, 0), ('plfows', 0x14, 2, 8, 2, 0), ('plfos', 0x14, 2, 5, 3, 0),
    ('alfows', 0x14, 2, 3, 2, 0), ('alfos', 0x14, 2, 0, 3, 0),
    ('reg10_x', 0x16, 2, 7, 9, 0), ('isel', 0x16, 2, 3, 4, 0), ('imxl', 0x16, 2, 0, 3, 0),
    ('disdl', 0x18, 1, 5, 3, 0), ('dipan', 0x18, 1, 0, 5, 0),
    ('base_note', 0x19, 1, 0, 8, 0), ('fine_tune', 0x1A, 1, 0, 8, 1),
    ('mdx_src', 0x1B, 1, 0, 8, 0), ('mdy_src', 0x1C, 1, 0, 8, 0),
    ('velocity_table', 0x1D, 1, 0, 8, 0), ('peg_table', 0x1E, 1, 0, 8, 0), ('plfo_table', 0x1F, 1, 0, 8, 0),
)
VOICE_COLS = ['file', 'voice', 'b0', 'b1', 'b3']
LAYER_COLS = ['file', 'voice', 'layer'] + [f[0] for f in FIELDS[:2]] + ['sample'] + [f[0] for f in FIELDS[2:]]
TABLE_COLS = ['file', 'table', 'entry', 'data']


def field_get(L, f):
    name, off, size, shift, bits, signed = f
    v = (u16(L, off) if size == 2 else L[off]) >> shift & ((1 << bits) - 1)
    return v - (1 << bits) if signed and v >> (bits - 1) else v


def field_put(L, f, v):
    name, off, size, shift, bits, signed = f
    lo, hi = (-(1 << (bits - 1)), (1 << (bits - 1)) - 1) if signed else (0, (1 << bits) - 1)
    if not lo <= v <= hi: raise ValueError(f'{name} = {v}: outside {lo}..{hi}')
    m = ((1 << bits) - 1) << shift
    if size == 2: struct.pack_into('>H', L, off, (u16(L, off) & ~m) | ((v << shift) & m))
    else: L[off] = (L[off] & ~m) | ((v << shift) & m)


# ------------------------------------------------------------------------------------------------ reading
def parse(b):
    """a tone bank -> dict(tables {kind: [bytes]}, voices [dict(hdr, layers [dict(raw, sa, pcm8, lsa, lea)])],
    samples [dict(sa, pcm8, lsa, lea, frames)] in address order, layout [('bytes', b) | ('sample', n)])"""
    count = u16(b, 0) // 2
    offs = [u16(b, 2 * i) for i in range(count)]
    if offs[0] != 2 * count: raise ValueError(f'first offset {offs[0]:#x}, not the table size {2 * count:#x}')
    tables = {}
    for k, (kind, size) in enumerate(TABLES):
        lo, hi = offs[k], offs[k + 1]
        if (hi - lo) % size: raise ValueError(f'{kind} tables: {hi - lo} bytes, not a multiple of {size}')
        tables[kind] = [b[o:o + size] for o in range(lo, hi, size)]
    voices, pos = [], offs[4]
    for o in offs[4:]:
        if o != pos: raise ValueError(f'voice at {o:#x}, expected {pos:#x}')
        nl = struct.unpack_from('b', b, o + 2)[0] + 1
        layers = []
        for k in range(nl):
            L = b[o + 4 + 0x20 * k:o + 4 + 0x20 * (k + 1)]
            r0 = u16(L, 2)
            layers.append(dict(raw=L, sa=(r0 & 0xF) << 16 | u16(L, 4), pcm8=r0 >> 4 & 1, lsa=u16(L, 6), lea=u16(L, 8)))
        voices.append(dict(hdr=b[o:o + 4], layers=layers))
        pos = o + 4 + 0x20 * nl
    by_sa = {}
    for v in voices:
        for L in v['layers']:
            key = (L['pcm8'], L['lsa'], L['lea'])
            if by_sa.setdefault(L['sa'], key) != key:
                raise ValueError(f'sample {L["sa"]:#x}: layers differ in bit depth or loop ({by_sa[L["sa"]]} / {key})')
    samples, layout = [], []
    for sa in sorted(by_sa):
        pcm8, lsa, lea = by_sa[sa]
        nbytes = (lea + 1) * (1 if pcm8 else 2)
        if sa < pos: raise ValueError(f'sample {sa:#x} overlaps the data before it (to {pos:#x})')
        if sa + nbytes > len(b): raise ValueError(f'sample {sa:#x} runs past the end')
        if sa > pos: layout.append(('bytes', b[pos:sa]))
        layout.append(('sample', len(samples)))
        samples.append(dict(sa=sa, pcm8=pcm8, lsa=lsa, lea=lea, pcm=b[sa:sa + nbytes]))
        pos = sa + nbytes
    if pos < len(b): layout.append(('bytes', b[pos:]))
    for v in voices:
        for L in v['layers']: L['sample'] = sorted(by_sa).index(L['sa'])
    return dict(tables=tables, voices=voices, samples=samples, layout=layout, header=pos)


def stem(name): return name[:-4] if name.endswith('.TON') else name      # a SOUND.DAT part keeps its whole name


def extract_file(name, b, outdir, rows):
    t = parse(b)
    wdir = os.path.join(outdir, 'tones', stem(name))
    os.makedirs(wdir, exist_ok=True)
    first = {}
    for vi, v in enumerate(t['voices']):
        rows['voices'].append(dict(file=name, voice=vi, b0=v['hdr'][0], b1=v['hdr'][1], b3=v['hdr'][3]))
        for k, L in enumerate(v['layers']):
            r = dict(file=name, voice=vi, layer=k, sample=L['sample'])
            for f in FIELDS: r[f[0]] = field_get(L['raw'], f)
            rows['layers'].append(r)
            first.setdefault(L['sample'], r)
    for kind, _ in TABLES:
        for e, data in enumerate(t['tables'][kind]):
            rows['tables'].append(dict(file=name, table=kind, entry=e, data=data.hex()))
    for n, s in enumerate(t['samples']):
        r = first[n]
        wavio.write(os.path.join(wdir, f'{n:02d}.wav'), s['pcm'], 8 if s['pcm8'] else 16, RATE,
                    (s['lsa'], s['lea'], LOOP_SMPL[r['loop_mode']]), unity=r['base_note'] & 0x7F)
    lay = []
    for kind, v in t['layout']:
        if kind == 'sample': lay.append(v)
        else: lay.append({'z': b64(v)} if len(v) > 48 else {'hex': v.hex()})
    m = dict(format='ton', file=name, size=len(b), sha1=hashlib.sha1(b).hexdigest(),
             samples=[dict(n=n, bits=8 if s['pcm8'] else 16, frames=s['lea'] + 1, sha1=hashlib.sha1(s['pcm']).hexdigest())
                      for n, s in enumerate(t['samples'])],
             layout=lay)
    return m, t


# ------------------------------------------------------------------------------------------------ writing
def build_bank(m, srcdir, voices, layers, tables):
    """the bank from its manifest, the WAVs in srcdir/tones/<STEM>/ and its rows of the three CSVs"""
    name = m['file']
    wdir = os.path.join(srcdir, 'tones', stem(name))
    # the samples: the manifest's order, then any new WAV numbers
    known = [x for x in m['layout'] if isinstance(x, int)]
    extra = sorted(int(f[:-4]) for f in os.listdir(wdir) if f.endswith('.wav') and f[:-4].isdigit()
                   and int(f[:-4]) not in known) if os.path.isdir(wdir) else []
    wavs = {}
    for n in known + extra:
        p = os.path.join(wdir, f'{n:02d}.wav')
        if not os.path.exists(p): continue
        w = wavio.read(p)
        if w['frames'] == 0: raise ValueError(f'{p}: no frames')
        s, e = (w['loops'][0][0], w['loops'][0][1]) if w['loops'] else (0, w['frames'] - 1)
        if not 0 <= s <= e < w['frames']: raise ValueError(f'{p}: loop {s}-{e} outside its {w["frames"]} frames')
        if e > 0xFFFF: raise ValueError(f'{p}: loop end {e} past 65,535 (the chip\'s 16-bit loop end)')
        wavs[n] = dict(pcm=w['pcm'], pcm8=1 if w['bits'] == 8 else 0, lsa=s, lea=e)
    # the header: offsets, tables, voices (the sample fields filled in below)
    vrows = sorted(voices, key=lambda r: common.number(r['voice']))
    lrows = collections.defaultdict(list)
    for r in layers: lrows[common.number(r['voice'])].append(r)
    trows = collections.defaultdict(list)
    for r in tables: trows[r['table']].append(r)
    tbytes = []
    for kind, size in TABLES:
        ents = sorted(trows.get(kind, []), key=lambda r: common.number(r['entry']))
        data = b''.join(bytes.fromhex(r['data']) for r in ents)
        for r in ents:
            if len(bytes.fromhex(r['data'])) != size: raise ValueError(f'{name} {kind} entry {r["entry"]}: not {size} bytes')
        tbytes.append(data)
    count = 4 + len(vrows)
    offs, pos = [], 2 * count
    for data in tbytes: offs.append(pos); pos += len(data)
    vbytes = bytearray()
    vlayers = []
    for r in vrows:
        vi = common.number(r['voice'])
        ls = sorted(lrows.get(vi, []), key=lambda x: common.number(x['layer']))
        offs.append(pos + len(vbytes))
        vbytes += bytes([common.number(r['b0']), common.number(r['b1']), (len(ls) - 1) & 0xFF, common.number(r['b3'])])
        for x in ls:
            vlayers.append((len(vbytes), x))
            vbytes += bytes(0x20)
    out = bytearray(b''.join(struct.pack('>H', o) for o in offs) + b''.join(tbytes) + vbytes)
    vbase = 2 * count + sum(len(d) for d in tbytes)
    # the samples and the bytes between them
    placed = {}
    for x in m['layout'] + extra:
        if isinstance(x, int):
            if x not in wavs: continue
            if len(out) & 1: out += b'\0'
            placed[x] = len(out)
            out += wavs[x]['pcm']
        else:
            out += bytes.fromhex(x['hex']) if 'hex' in x else unb64(x['z'])
    for at, r in vlayers:
        L = bytearray(0x20)
        for f in FIELDS: field_put(L, f, common.number(r[f[0]]))
        n = common.number(r['sample'])
        if n not in placed: raise ValueError(f'{name} voice {r["voice"]} layer {r["layer"]}: no sample {n:02d}.wav')
        w, sa = wavs[n], placed[n]
        if sa >= 1 << 20: raise ValueError(f'{name}: sample {n} at {sa:#x}, past the 20-bit address')
        struct.pack_into('>H', L, 2, u16(L, 2) | w['pcm8'] << 4 | sa >> 16)
        struct.pack_into('>HHH', L, 4, sa & 0xFFFF, w['lsa'], w['lea'])
        out[vbase + at:vbase + at + 0x20] = L
    return bytes(out)


def build(srcdir, names=None):
    """{file name: bytes} of every bank with a manifest in srcdir/tones/manifests"""
    rows = {}
    for key, fn in (('voices', 'tone_voices.csv'), ('layers', 'tone_layers.csv'), ('tables', 'tone_tables.csv')):
        _, rs = common.read_csv(os.path.join(srcdir, fn))
        g = collections.defaultdict(list)
        for r in rs: g[r['file']].append(r)
        rows[key] = g
    out = {}
    for name, m in manifest.all_in(os.path.join(srcdir, 'tones')).items():
        if names is not None and name not in names: continue
        out[name] = build_bank(m, srcdir, rows['voices'][name], rows['layers'][name], rows['tables'][name])
    return out


# ------------------------------------------------------------------------------------------------ the run
def extract(tag, root):
    d = common.disc(tag)
    outdir = os.path.join(root, tag, 'sound')
    tdir = os.path.join(outdir, 'tones')
    if os.path.isdir(tdir): shutil.rmtree(tdir)
    os.makedirs(os.path.join(tdir, 'manifests'), exist_ok=True)
    files = {n: d.read(n) for n in sorted(d.files) if n.endswith('.TON')}
    files.update(sounddat.parts(d, 0))                              # SOUND.DAT's tone bank (S2, S3, PD)
    names = list(files)
    rows = dict(voices=[], layers=[], tables=[])
    st = collections.Counter()
    for n in names:
        m, t = extract_file(n, files[n], outdir, rows)
        manifest.write(manifest.path(tdir, n), m)
        st['voices'] += len(t['voices']); st['layers'] += sum(len(v['layers']) for v in t['voices'])
        st['samples'] += len(t['samples']); st['bytes'] += sum(len(v) for k, v in t['layout'] if k == 'bytes')
    common.write_csv(os.path.join(outdir, 'tone_voices.csv'), VOICE_COLS, rows['voices'])
    common.write_csv(os.path.join(outdir, 'tone_layers.csv'), LAYER_COLS, rows['layers'])
    common.write_csv(os.path.join(outdir, 'tone_tables.csv'), TABLE_COLS, rows['tables'])
    built = build(outdir)
    bad = [n for n in names if built.get(n) != files[n]]
    wav = sum(os.path.getsize(os.path.join(r, f)) for r, _, fs in os.walk(tdir) for f in fs if f.endswith('.wav'))
    total = sum(len(files[n]) for n in names)
    lines = [f'{tag} tones: {len(names)} banks ({total:,} bytes; files and SOUND.DAT parts): '
             f'{len(names) - len(bad)} rebuilt byte-identical'
             + (f', DIFFERENT: {" ".join(bad)}' if bad else ''),
             f'    {st["voices"]} voices, {st["layers"]} layers, {st["samples"]} samples ({wav:,} bytes of WAV), '
             f'{st["bytes"]:,} bytes between and after the samples kept in the manifests']
    return lines, not bad


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--discs', default=','.join(common.TAGS))
    ap.add_argument('--out', default=common.WORK_DATA)
    ap.add_argument('--build', nargs=2, metavar=('SRC', 'OUTDIR'))
    a = ap.parse_args()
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
    if a.discs == ','.join(common.TAGS):
        with open(os.path.join(a.out, 'tones_report.txt'), 'w', encoding='utf-8', newline='\n') as f:
            f.write('Tone banks: WAV + CSV + manifests -> files, compared with the disc (tools/data/tones.py)\n\n'
                    + '\n'.join(report) + '\n')
    sys.exit(0 if ok else 1)


if __name__ == '__main__':
    main()
