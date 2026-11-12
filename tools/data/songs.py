"""Sequence banks (SEQ): every *.SEQ of a disc as CSV, one row per event, plus a machine manifest per file; the writer
rebuilds every file byte for byte (docs/DATA_FORMATS.md §6g).

    python -I tools/data/songs.py [--discs S1,S2,S3,PD] [--out DIR]       # extract + round trip
    python -I tools/data/songs.py --build DIR/<disc>/sound OUTDIR          # rebuild the SEQ files

The bank: u16 song count, u32 offsets (from the bank's start); each song starts at an even offset (a 0 byte after a
song of odd length; the file ends the same way). A song: u16 resolution (ticks a beat), u16 tempo events, u16 data
offset (8 + 8 x tempo events), u16 the tempo event the loop resumes with (as an offset, 8 + 8 x its index); the tempo
events {u32 ticks it holds, u32 microseconds a beat}; then the events (measured on the driver, tools/music/soundlib.py):
  status < 0x80   note: {status (bit 6: gate + 0x100, low nibble the channel), key, velocity, gate, step}
  0x81            reference: {u16 offset of an earlier event from the data start, u8 count}: replays count events
  0x82            loop marker {step}: the music between the first and the second marker repeats
  0x83            end
  0x88-0x8F       gate extension in front of a note (0x88 + 0x200, 0x89 + 0x800)
  Ax, Bx          {a, b, step}; Bx is a control change (0x20 the tone bank)
  Cx, Dx, Ex      {value, step}: program, pressure, pitch bend

The editable form, DIR/<disc>/sound/ (DIR = Work/data; game data, never into the repo):
  songs.csv              file, song, resolution, tempo_loop (the index of the tempo event the loop resumes with)
  song_tempos.csv        file, song, index, ticks, us_per_beat
  songs/<STEM>.csv       one row per event as stored: song, event (its number in the song), tick (where it falls:
                         info, worked out from the steps; the writer reads step), status (hex, the byte as stored),
                         kind and channel (info, from the status), v1-v3 (the data bytes; a reference's v1 is the
                         number of the event it replays from, v2 the count), step
  songs/manifests/<FILE>.json   the machine file: the bytes past the last song's padding
SOUND.DAT's sequence banks (S2, S3, PD) are more banks here, named SOUND.DAT.SEQ0-2 (songs/SOUND.DAT.SEQ<n>.csv);
their areas' bytes past the banks are their tails; sounddat.py puts them back into SOUND.DAT.
The writer works out the offsets (songs, data, the tempo loop, references) from the rows. It takes the events in the
order of their numbers: an inserted event takes a number between its neighbours (137.5), so references keep theirs."""
import os, sys, struct, argparse, hashlib, collections, shutil
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import common, manifest, sounddat                                   # noqa: E402

u16 = lambda b, o: struct.unpack_from('>H', b, o)[0]
u32 = lambda b, o: struct.unpack_from('>I', b, o)[0]
SONG_COLS = ['file', 'song', 'resolution', 'tempo_loop']
TEMPO_COLS = ['file', 'song', 'index', 'ticks', 'us_per_beat']
EVENT_COLS = ['song', 'event', 'tick', 'status', 'kind', 'channel', 'v1', 'v2', 'v3', 'step']


def shape(s):
    """a status -> (kind, data bytes, has a step)"""
    if s < 0x80: return 'note', 3, True
    if s == 0x81: return 'ref', 3, False
    if s == 0x82: return 'loop', 0, True
    if s == 0x83: return 'end', 0, False
    if 0x88 <= s <= 0x8F: return 'gate', 0, False
    hi = s & 0xF0
    if hi == 0xA0: return 'key_pressure', 2, True
    if hi == 0xB0: return 'control', 2, True
    if hi == 0xC0: return 'program', 1, True
    if hi == 0xD0: return 'pressure', 1, True
    if hi == 0xE0: return 'bend', 1, True
    raise ValueError(f'unknown status {s:02X}')


# ------------------------------------------------------------------------------------------------ reading
def parse_song(b, so):
    res, nt, do, tl = struct.unpack_from('>HHHH', b, so)
    if do != 8 + 8 * nt: raise ValueError(f'data offset {do}, not 8 + 8 x {nt}')
    if tl < 8 or (tl - 8) % 8: raise ValueError(f'tempo loop offset {tl}')
    tempos = [struct.unpack_from('>II', b, so + 8 + 8 * i) for i in range(nt)]
    base, p, evs = so + do, so + do, []
    while True:
        s = b[p]
        kind, nd, st = shape(s)
        n = 1 + nd + st
        evs.append(dict(at=p - base, raw=b[p:p + n], status=s, kind=kind))
        p += n
        if s == 0x83: break
    at = {e['at']: k for k, e in enumerate(evs)}
    for k, e in enumerate(evs):
        r, s = e['raw'], e['status']
        if s == 0x81:
            t = u16(r, 1)
            if t not in at or at[t] >= k: raise ValueError(f'event {k}: reference to {t:#x}, not an earlier event')
            e['vals'], e['step'] = [at[t], r[3]], None
        else:
            kind, nd, st = shape(s)
            e['vals'], e['step'] = list(r[1:1 + nd]), (r[-1] if st else None)
    return dict(resolution=res, tempo_loop=(tl - 8) // 8, tempos=tempos, events=evs, end=p)


def ticks(evs):
    """each event's tick (references add the steps of the events they replay)"""
    out, t = [], 0
    def dur(k, c):
        x = 0
        for e in evs[k:k + c]:
            x += dur(*e['vals']) if e['status'] == 0x81 else (e['step'] or 0)
        return x
    for e in evs:
        out.append(t)
        t += dur(*e['vals']) if e['status'] == 0x81 else (e['step'] or 0)
    return out


def parse(b):
    ns = u16(b, 0)
    offs = [u32(b, 2 + 4 * i) for i in range(ns)]
    songs, pos = [], 2 + 4 * ns
    for si, so in enumerate(offs):
        if pos & 1:
            if b[pos] != 0: raise ValueError(f'song {si}: the pad byte before it is not 0')
            pos += 1
        if so != pos: raise ValueError(f'song {si} at {so:#x}, expected {pos:#x}')
        s = parse_song(b, so)
        songs.append(s)
        pos = s['end']
    end = pos + (pos & 1)
    if pos & 1 and b[pos:pos + 1] not in (b'\0', b''): raise ValueError('the last pad byte is not 0')
    return dict(songs=songs, tail=b[end:])


def stem(name): return name[:-4] if name.endswith('.SEQ') else name      # a SOUND.DAT part keeps its whole name


def extract_file(name, b, outdir, rows):
    t = parse(b)
    erows = []
    for si, s in enumerate(t['songs']):
        rows['songs'].append(dict(file=name, song=si, resolution=s['resolution'], tempo_loop=s['tempo_loop']))
        for i, (tk, us) in enumerate(s['tempos']):
            rows['tempos'].append(dict(file=name, song=si, index=i, ticks=tk, us_per_beat=us))
        for k, (e, tk) in enumerate(zip(s['events'], ticks(s['events']))):
            r = dict(song=si, event=k, tick=tk, status=f'0x{e["status"]:02X}', kind=e['kind'],
                     channel=(e['status'] & 15) if e['status'] < 0x80 or e['status'] >= 0xA0 else '', step=e['step'] if e['step'] is not None else '')
            for j, v in enumerate(e['vals']): r[f'v{j + 1}'] = v
            erows.append(r)
    common.write_csv(os.path.join(outdir, 'songs', stem(name) + '.csv'), EVENT_COLS, erows)
    m = dict(format='seq', file=name, size=len(b), sha1=hashlib.sha1(b).hexdigest())
    if t['tail']: m['tail'] = {'zeros': len(t['tail'])} if not any(t['tail']) else {'hex': t['tail'].hex()}
    return m, t


# ------------------------------------------------------------------------------------------------ writing
def event_no(s):
    """an event's number: an integer as extracted, or a number between two (137.5) for an inserted event"""
    s = (s or '').strip()
    if not s: return None
    try: return float(s)
    except ValueError: raise ValueError(f'event number {s!r}')


def song_bytes(song, tempos, evrows, where):
    """one song's bytes from its songs.csv row, its tempo rows and its event rows (in event order)"""
    nt = len(tempos)
    tl = common.number(song['tempo_loop'])
    head = struct.pack('>HHHH', common.number(song['resolution']), nt, 8 + 8 * nt, 8 + 8 * tl)
    head += b''.join(struct.pack('>II', common.number(r['ticks']), common.number(r['us_per_beat'])) for r in tempos)
    # each event's offset from the data start, then the bytes
    index = {}
    for k, r in enumerate(evrows):
        e = event_no(r['event'])
        if e in index: raise ValueError(f'{where}: two events numbered {r["event"]}')
        index[e] = k
    sizes, parsed = [], []
    for r in evrows:
        s = common.number(r['status'])
        kind, nd, st = shape(s)
        n = 2 if s == 0x81 else nd
        vals = [event_no(r['v1']) if s == 0x81 and j == 0 else common.number(r[f'v{j + 1}']) for j in range(n)]
        if any(v is None for v in vals): raise ValueError(f'{where} event {r["event"]}: {kind} needs v1-v{n}')
        step = common.number(r['step']) if st else None
        if st and step is None: raise ValueError(f'{where} event {r["event"]}: {kind} needs a step')
        parsed.append((s, vals, step))
        sizes.append(1 + nd + st)
    at = [0]
    for n in sizes: at.append(at[-1] + n)
    out = bytearray()
    for k, (s, vals, step) in enumerate(parsed):
        if s == 0x81:
            t, c = index.get(vals[0], -1), vals[1]
            if not 0 <= t < k: raise ValueError(f'{where} event {evrows[k]["event"]}: a reference to event {vals[0]:g}, '
                                                f'not an earlier event of the song')
            if at[t] > 0xFFFF: raise ValueError(f'{where} event {evrows[k]["event"]}: its target is past 0xFFFF bytes')
            out += bytes([s]) + struct.pack('>H', at[t]) + bytes([c])
        else:
            for v in vals + ([step] if step is not None else []):
                if not 0 <= v <= 255: raise ValueError(f'{where} event {k}: value {v} outside 0-255')
            out += bytes([s] + vals + ([step] if step is not None else []))
    if not parsed or parsed[-1][0] != 0x83: raise ValueError(f'{where}: the last event is not the end (0x83)')
    return head + bytes(out)


def build_bank(m, srcdir, songs, tempos, evrows):
    name = m['file']
    sl = sorted(songs, key=lambda r: common.number(r['song']))
    tg = collections.defaultdict(list)
    for r in tempos: tg[common.number(r['song'])].append(r)
    eg = collections.defaultdict(list)
    for r in evrows: eg[common.number(r['song'])].append(r)
    bodies = []
    for r in sl:
        si = common.number(r['song'])
        bodies.append(song_bytes(r, sorted(tg[si], key=lambda x: common.number(x['index'])),
                                 sorted(eg[si], key=lambda x: event_no(x['event'])), f'{name} song {si}'))
    out = bytearray(struct.pack('>H', len(bodies)) + bytes(4 * len(bodies)))
    for k, body in enumerate(bodies):
        out += bytes(len(out) & 1)
        struct.pack_into('>I', out, 2 + 4 * k, len(out))
        out += body
    out += bytes(len(out) & 1)
    tail = m.get('tail')
    if tail: out += bytes(tail['zeros']) if 'zeros' in tail else bytes.fromhex(tail['hex'])
    return bytes(out)


def build(srcdir, names=None):
    """{file name: bytes} of every bank with a manifest in srcdir/songs/manifests"""
    _, srows = common.read_csv(os.path.join(srcdir, 'songs.csv'))
    _, trows = common.read_csv(os.path.join(srcdir, 'song_tempos.csv'))
    sg, tg = collections.defaultdict(list), collections.defaultdict(list)
    for r in srows: sg[r['file']].append(r)
    for r in trows: tg[r['file']].append(r)
    out = {}
    for name, m in manifest.all_in(os.path.join(srcdir, 'songs')).items():
        if names is not None and name not in names: continue
        _, er = common.read_csv(os.path.join(srcdir, 'songs', stem(name) + '.csv'))
        out[name] = build_bank(m, srcdir, sg[name], tg[name], er)
    return out


# ------------------------------------------------------------------------------------------------ the run
def extract(tag, root):
    d = common.disc(tag)
    outdir = os.path.join(root, tag, 'sound')
    sdir = os.path.join(outdir, 'songs')
    if os.path.isdir(sdir): shutil.rmtree(sdir)
    os.makedirs(os.path.join(sdir, 'manifests'), exist_ok=True)
    files = {n: d.read(n) for n in sorted(d.files) if n.endswith('.SEQ')}
    files.update(sounddat.parts(d, 1))                              # SOUND.DAT's sequence banks (S2, S3, PD)
    names = list(files)
    rows = dict(songs=[], tempos=[])
    st = collections.Counter()
    for n in names:
        m, t = extract_file(n, files[n], outdir, rows)
        manifest.write(manifest.path(sdir, n), m)
        st['songs'] += len(t['songs']); st['events'] += sum(len(s['events']) for s in t['songs'])
    common.write_csv(os.path.join(outdir, 'songs.csv'), SONG_COLS, rows['songs'])
    common.write_csv(os.path.join(outdir, 'song_tempos.csv'), TEMPO_COLS, rows['tempos'])
    built = build(outdir)
    bad = [n for n in names if built.get(n) != files[n]]
    csvb = sum(os.path.getsize(os.path.join(sdir, f)) for f in os.listdir(sdir) if f.endswith('.csv'))
    total = sum(len(files[n]) for n in names)
    lines = [f'{tag} songs: {len(names)} banks ({total:,} bytes; files and SOUND.DAT parts): '
             f'{len(names) - len(bad)} rebuilt byte-identical'
             + (f', DIFFERENT: {" ".join(bad)}' if bad else ''),
             f'    {st["songs"]} songs, {st["events"]:,} events ({csvb:,} bytes of event CSV)']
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
        with open(os.path.join(a.out, 'songs_report.txt'), 'w', encoding='utf-8', newline='\n') as f:
            f.write('Sequence banks: event CSV + manifests -> files, compared with the disc (tools/data/songs.py)\n\n'
                    + '\n'.join(report) + '\n')
    sys.exit(0 if ok else 1)


if __name__ == '__main__':
    main()
