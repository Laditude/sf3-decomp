"""Build a Saturn disc image from a base disc plus replaced and added files.

    python build_disc.py BASE.cue OUT_PREFIX [--replace NAME=path ...] [--add NAME=path ...] [--manifest m.json]
                         [--no-repack] [--dedupe]

BASE.cue: Redump layout (Track 1 and Track 2 in separate .bin files) or one .bin holding both tracks
(SF3Translation's output). Track 1 is MODE1/2352.
Writes "OUT_PREFIX (Track 1).bin", "OUT_PREFIX (Track 2).bin" and "OUT_PREFIX.cue".

Rules that keep every existing file id (the game names files by root-directory position):
- replaced files keep their place; bigger ones move to the end of Track 1;
- added files go at the end of the directory, so their names must sort after every existing name
  (ISO 9660 order; '_' sorts after letters, so a leading '_' always works);
- an added file whose content is identical to a file already on the disc shares its sectors;
- repack (default): space that replaced files give up (a smaller file in place, or the old extent of
  one that moved) is filled with files from the end of Track 1, lowest hole first, and the track is
  cut after the last file. Files are found through the directory, so only extents change.
- --dedupe (23 Nov 2026, DECISIONS.md round 22: exact duplicates kept once): every group of files that are the same
  byte for byte, base files included, ends up as one extent that all their records name (dedupe()); with repack the
  freed sectors are filled. With no --replace / --add it dedupes an image as it is (a built Standalone, the all-in-one
  Definitive when it is built). Records' order and so every file id stay as they were.
- --layout (25 Nov 2026, P13: tools/disc/layout.py): every file's extent re-placed so the files read together lie together
  (no file's bytes, sizes or ids change); it replaces repack. A build of the base's own scenario keeps the base order, a
  grown file staying in its place; with S1 / S2 files the order is layout.ORDER_ONE / ORDER_ALL.
- a replaced file whose extent other records share (a base kept with duplicates once) is replaced for every record that
  points at it (the same rule as tools/disc/quick_patch.py).
The root directory is rewritten (moved to the end of the track when it outgrows its sectors), the
CDDA2 entry is re-pointed at the audio track, and EDC/ECC are generated for every sector written.
Unchanged sectors are copied byte for byte.

--manifest: JSON {"replace": {"NAME": "path"}, "add": {"NAME": "path"}}; paths relative to the file.
"""
import os, sys, struct, json, hashlib, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'patches', 'sf3x'))
sys.path.insert(0, HERE)
from iso_patch import build_sector, SECTOR, DATA

PREGAP = 150                     # Track 2 pregap sectors (2 seconds)
CD_74_SECTORS, CD_80_SECTORS = 333000, 360000     # data sectors of a 74- and an 80-minute CD (docs/DISC_BUDGET.md)
GFS_LIMIT = 1300                 # root-directory entries the game's file system reads (incl. . and ..)
ISO_CHARS = set('ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_.')


def parse_cue(path):
    """-> list of tracks: dict(file, mode, index0, index1) with byte offsets into their file."""
    if os.path.isdir(path):
        raise ValueError(f'{path}: an installed disc folder has no .cue; this step builds or patches a disc image and needs the image')
    base = os.path.dirname(os.path.abspath(path)); tracks = []; cur_file = None
    msf = lambda t: (int(t[0:2]) * 60 + int(t[3:5])) * 75 + int(t[6:8])
    for ln in open(path, encoding='utf-8', errors='replace'):
        p = ln.strip().split()
        if not p: continue
        if p[0] == 'FILE':
            cur_file = os.path.join(base, ln.split('"')[1])
        elif p[0] == 'TRACK':
            tracks.append(dict(file=cur_file, mode=p[2], index0=None, index1=None))
        elif p[0] == 'INDEX':
            tracks[-1]['index' + str(int(p[1]))] = msf(p[2]) * SECTOR
    return tracks


# (30 Nov 2026) Track 1 images kept in memory between the steps of one build instead of written and read back at each:
# build(hold=True) does not write Track 1, write_dirs and space_share.Image take it from here, space_share's write puts the
# final file down (flush() when nothing else did). Only the all-in-one image uses it; the file is the same bytes.
HELD = {}


def held(path):
    """the bytes of Track 1 PATH when a step holds them (not yet written), else None"""
    return HELD.get(path)


def flush(path):
    """writes Track 1 PATH when a step still holds it"""
    raw = HELD.pop(path, None)
    if raw is not None:
        with open(path, 'wb') as f: f.write(raw)


class Track1:
    def __init__(self, path, length):
        f = open(path, 'rb'); self.raw = bytearray(f.read(length)); f.close()
        assert len(self.raw) % SECTOR == 0
        self.dirty = set()

    def nsect(self): return len(self.raw) // SECTOR
    def user(self, lba): return bytes(self.raw[lba * SECTOR + 16: lba * SECTOR + 16 + DATA])

    def write(self, lba, payload):
        while lba >= self.nsect(): self.raw += b'\0' * SECTOR
        self.raw[lba * SECTOR:(lba + 1) * SECTOR] = build_sector(lba, payload.ljust(DATA, b'\0'))

    def read_file(self, lba, size):
        return b''.join(self.user(lba + i) for i in range((size + DATA - 1) // DATA))[:size]


def records(t1, lba, size):
    """Directory records in order: (raw bytes)."""
    out = []
    for s in range((size + DATA - 1) // DATA):
        sec = t1.user(lba + s); p = 0
        while p < DATA and sec[p]:
            out.append(bytes(sec[p:p + sec[p]])); p += sec[p]
    return out


def rec_name(r): return r[33:33 + r[32]]
def rec_extent(r): return struct.unpack('<I', r[2:6])[0]
def rec_size(r): return struct.unpack('<I', r[10:14])[0]


def set_extent_size(r, extent, size):
    r = bytearray(r)
    r[2:10] = struct.pack('<I', extent) + struct.pack('>I', extent)
    r[10:18] = struct.pack('<I', size) + struct.pack('>I', size)
    return bytes(r)


def make_record(template, name, extent, size):
    """A file record like `template` (date, flags) for `name` (ISO form NAME.EXT;1)."""
    n = name.encode('ascii'); ln = 33 + len(n); ln += ln & 1
    r = bytearray(ln); r[0] = ln
    r[1] = template[1]
    r[18:25] = template[18:25]; r[25] = 0; r[26] = template[26]; r[27] = template[27]
    r[28:32] = template[28:32]; r[32] = len(n); r[33:33 + len(n)] = n
    return set_extent_size(bytes(r), extent, size)


def pack_dir(recs):
    """Pack records into sectors (no record crosses a sector boundary)."""
    secs, cur = [], bytearray()
    for r in recs:
        if len(cur) + len(r) > DATA: secs.append(bytes(cur)); cur = bytearray()
        cur += r
    secs.append(bytes(cur))
    return secs


def iso_name(name):
    n = name.upper()
    if not set(n) <= ISO_CHARS or n.count('.') != 1 or len(n.split('.')[0]) > 8 or len(n.split('.')[1]) > 3:
        raise SystemExit(f'{name}: use an 8.3 name of A-Z, 0-9 and _')
    return n + ';1'


def is_file(r):
    """a record of a file with data (not CDDA2, the audio track's entry, nor an empty file)"""
    return rec_size(r) > 0 and rec_name(r).split(b';')[0] != b'CDDA2'


def sharing(files, i):
    """the other records whose extent is record i's (identical files kept once: dedupe)"""
    e = rec_extent(files[i])
    return [j for j, r in enumerate(files) if j != i and is_file(r) and rec_extent(r) == e]


def dedupe(t1, files):
    """(23 Nov 2026, DECISIONS.md round 22: exact duplicates kept once) every group of records whose files are the same
    byte for byte points at one extent, the lowest; the others' sectors are then no record's (compact() fills them).
    The game finds a file by its record ({FAD, size} in GFS's table, by id): two records with one extent read the same
    sectors (Beetle, 22 Nov 2026: ENGINE_NOTES "Two directory records may share one extent"). A file replaced later
    (build()'s replacements, quick_patch) is replaced for every record that points at it.
    -> (records re-pointed, sectors no record uses now, [(kept name, [names re-pointed])])"""
    import hashlib
    nm = lambda i: rec_name(files[i]).split(b';')[0].decode('latin1')
    groups, room = {}, {}
    for i, r in enumerate(files):
        if not is_file(r): continue
        e, s = rec_extent(r), rec_size(r)
        room[e] = max(room.get(e, 0), (s + DATA - 1) // DATA)
        groups.setdefault((s, hashlib.sha1(t1.read_file(e, s)).hexdigest()), []).append(i)
    moved, out = 0, []
    for (s, _), ix in sorted(groups.items(), key=lambda g: min(rec_extent(files[i]) for i in g[1])):
        keep = min(rec_extent(files[i]) for i in ix)
        if all(rec_extent(files[i]) == keep for i in ix): continue
        kept = [nm(i) for i in ix if rec_extent(files[i]) == keep]
        names = []
        for i in ix:
            if rec_extent(files[i]) != keep:
                files[i] = set_extent_size(files[i], keep, s); moved += 1; names.append(nm(i))
        out.append((kept[0], names))
    used = {rec_extent(r) for r in files if is_file(r)}
    return moved, sum(n for e, n in room.items() if e not in used), out


def compact(t1, files, keep_below, root_lba, root_secs):
    """Moves files from the end of Track 1 into holes below them (lowest first; records sharing an
    extent move together) and cuts the track after the last file. -> (files moved, sectors saved)"""
    secs = lambda r: (rec_size(r) + DATA - 1) // DATA
    groups = {}
    for i, r in enumerate(files):
        if rec_name(r).split(b';')[0] == b'CDDA2' or not rec_size(r): continue
        groups.setdefault(rec_extent(r), []).append(i)
    size = {e: max(secs(files[i]) for i in ix) for e, ix in groups.items()}
    used = sorted([(0, keep_below), (root_lba, root_lba + root_secs)] + [(e, e + n) for e, n in size.items()])
    holes, end = [], 0
    for a, b in used:
        if a > end: holes.append([end, a])
        end = max(end, b)
    before, moved, place = t1.nsect(), 0, {}
    for e in sorted(groups, reverse=True):
        n = size[e]; h = next((h for h in holes if h[1] - h[0] >= n and h[0] < e), None)
        if not h: place[e] = e; continue
        for k in range(n): t1.write(h[0] + k, t1.user(e + k))
        for i in groups[e]: files[i] = set_extent_size(files[i], h[0], rec_size(files[i]))
        place[e] = h[0]; h[0] += n; moved += 1
    last = max([keep_below, root_lba + root_secs] + [place[e] + size[e] for e in groups])
    del t1.raw[last * SECTOR:]
    return moved, before - last


def lay_out(t1, files, base_ext, root_lba, root_secs, layout):
    """(25 Nov 2026, P13) every file's sectors placed by tools/disc/layout.py: the extents the records name are put in the
    planned order, one after the other from the first file's place, and each record names its new extent. No byte of any
    file changes, no record's size (a file keeps its id). The root directory may be in front of the files (it stays) or
    after all of them (build()'s root logic writes it again). LAYOUT True: the order for the scenarios present
    (layout.ORDER_ONE / ORDER_ALL; the base order when the image has none), or a list of layout.py's role names.
    -> the line to print, or None when the track was left as it was (the root directory among the files)"""
    import layout as LY
    groups = {}
    for i, r in enumerate(files):
        if is_file(r): groups.setdefault(rec_extent(r), []).append(i)
    first = min(groups)
    if root_lba > first and root_lba < max(e + max((rec_size(files[i]) + DATA - 1) // DATA for i in ix) for e, ix in groups.items()):
        print('layout: the root directory lies among the files; the track is left as it is')
        return None
    ents, by = [], {}
    for e, ix in sorted(groups.items()):
        nm = sorted({rec_name(files[i]).split(b';')[0].decode('latin1') for i in ix})
        bs = [base_ext[n] for n in nm if n in base_ext]
        ent = LY.Entry(e, max((rec_size(files[i]) + DATA - 1) // DATA for i in ix), nm, min(bs) if bs else None)
        ents.append(ent); by[e] = ix
    scen = {g for g in ('S1', 'S2') if any(x.role == g for x in ents)}
    order = layout if isinstance(layout, (list, tuple)) else (LY.ORDER_ALL if len(scen) > 1 else LY.ORDER_ONE)
    plan = LY.plan(ents, scen, order)
    assert len(plan) == len(ents) and {x.ext for x in plan} == {x.ext for x in ents}, 'layout: the plan lost an extent'
    old = t1.raw
    new = bytearray(old[:first * SECTOR])
    pos, moved, chunks = first, 0, []
    for x in plan:
        if x.ext != pos: moved += 1
        for k in range(x.nsec):
            sec = old[(x.ext + k) * SECTOR:(x.ext + k + 1) * SECTOR]
            chunks.append(LY.shift_sector(bytes(sec), x.ext + k, pos + k))
        for i in by[x.ext]: files[i] = set_extent_size(files[i], pos, rec_size(files[i]))
        pos += x.nsec
    new += b''.join(chunks)
    n_old = t1.nsect()
    t1.raw = new
    roles = {}
    for x in plan: roles[x.role] = roles.get(x.role, 0) + x.nsec
    return (f'layout: {len(plan)} extents in order {" ".join(order) if isinstance(order, (list, tuple)) else order}; '
            f'{moved} moved; Track 1 {n_old} -> {pos} sectors; sectors by role: '
            + ', '.join(f'{k} {v}' for k, v in sorted(roles.items())))


def added_ids(base_cue, names):
    """{name: file id} the added NAMES get from build() on BASE_CUE (the game's id is the root-directory place: '.' 0,
    '..' 1, the base's files 2-, then the added ones in ISO order), so a build can name an added file's id before the
    image is written (16 Nov 2026: the specials block, -DSPEC_BLOCK_FILE)"""
    tracks = parse_cue(base_cue)
    t1i, t2i = tracks[0], tracks[1] if len(tracks) > 1 else None
    t1_len = (t2i['index0'] if t2i['index0'] is not None else t2i['index1'] - PREGAP * SECTOR) \
        if t2i and t2i['file'] == t1i['file'] else os.path.getsize(t1i['file'])
    with open(t1i['file'], 'rb') as f:
        raw = f.read(min(t1_len, 64 * SECTOR))
    t1 = Track1.__new__(Track1); t1.raw = bytearray(raw)
    pvd = t1.user(16)
    root = pvd[156:190]
    lba, size = rec_extent(root), rec_size(root)
    if lba + (size + DATA - 1) // DATA > t1.nsect():
        with open(t1i['file'], 'rb') as f:
            t1.raw = bytearray(f.read(min(t1_len, (lba + (size + DATA - 1) // DATA) * SECTOR)))
    files = records(t1, lba, size)[2:]
    last = rec_name(files[-1]).decode('latin1')
    out = {}
    for k, name in enumerate(sorted(names, key=iso_name)):
        if iso_name(name) <= last: raise SystemExit(f'{name}: must sort after {last} to keep file ids (try a leading _)')
        out[name] = 2 + len(files) + k
    return out


def build(base_cue, out_prefix, replace, add, repack=True, dedupe_files=False, layout=None, hold=False):
    tracks = parse_cue(base_cue)
    t1i, t2i = tracks[0], tracks[1] if len(tracks) > 1 else None
    if t2i and t2i['file'] == t1i['file']:
        t1_len = t2i['index0'] if t2i['index0'] is not None else t2i['index1'] - PREGAP * SECTOR
    else:
        t1_len = os.path.getsize(t1i['file'])
    t1 = Track1(t1i['file'], t1_len)
    orig_len = t1.nsect()
    pvd = bytearray(t1.user(16)); assert pvd[1:6] == b'CD001'
    root = pvd[156:190]
    root_lba, root_size = rec_extent(root), rec_size(root)
    recs = records(t1, root_lba, root_size)
    dot, dotdot, files = recs[0], recs[1], recs[2:]
    if any(r[25] & 2 for r in files): raise SystemExit('subdirectories are not supported')
    names = [rec_name(r).decode('latin1') for r in files]
    plain = [n.split(';')[0] for n in names]
    base_ext = {plain[i]: rec_extent(r) for i, r in enumerate(files) if is_file(r)}     # the base's places (layout)
    if names != sorted(names): print('warning: base directory is not in ISO order')

    content = {}                       # sha1 -> (extent, size) of data already on the disc
    by_name = {}
    for i, r in enumerate(files):
        if plain[i] == 'CDDA2': continue
        e, s = rec_extent(r), rec_size(r)
        if e + (s + DATA - 1) // DATA <= orig_len:
            by_name[plain[i]] = i

    # replacements (23 Nov 2026: a file whose extent other records share, a base image kept with duplicates once, is
    # replaced for every record that points at it: they are one file)
    for name, path in replace.items():
        n = name.upper()
        if n not in by_name: raise SystemExit(f'{n}: not on the base disc')
        i = by_name[n]; r = files[i]; data = open(path, 'rb').read()
        e, s = rec_extent(r), rec_size(r)
        tw = sharing(files, i)
        have = max((rec_size(files[j]) + DATA - 1) // DATA for j in [i] + tw)
        need = (len(data) + DATA - 1) // DATA
        ne = e if need <= have else t1.nsect()
        for k in range(need): t1.write(ne + k, data[k * DATA:(k + 1) * DATA])
        for j in [i] + tw: files[j] = set_extent_size(files[j], ne, len(data))
        print(f'replace {n}: {s} -> {len(data)} bytes ' + ('in place' if ne == e else f'moved to {ne}')
              + (f' (also for {", ".join(rec_name(files[j]).split(b";")[0].decode("latin1") for j in tw)}, '
                 'which shared its sectors)' if tw else ''))

    # index existing content for sharing (after replacements)
    for n, i in by_name.items():
        r = files[i]
        content.setdefault(hashlib.sha1(t1.read_file(rec_extent(r), rec_size(r))).hexdigest(),
                           (rec_extent(r), rec_size(r)))

    # additions
    last = names[-1]
    template = files[by_name.get('1ST.BIN', 0)]
    shared = 0
    for name in sorted(add, key=lambda x: iso_name(x)):
        iname = iso_name(name)
        if iname.split(';')[0] in plain: raise SystemExit(f'{name}: already on the disc (use --replace)')
        if iname <= last: raise SystemExit(f'{name}: must sort after {last} to keep file ids (try a leading _)')
        data = open(add[name], 'rb').read(); h = hashlib.sha1(data).hexdigest()
        if h in content:
            e, _ = content[h]; shared += 1
        else:
            e = t1.nsect()
            for k in range((len(data) + DATA - 1) // DATA or 1): t1.write(e + k, data[k * DATA:(k + 1) * DATA])
            content[h] = (e, len(data))
        files.append(make_record(template, iname, e, len(data))); last = iname

    dd = None
    if dedupe_files:                                       # identical files kept once (compact() then fills the gaps)
        dd = dedupe(t1, files)
    moved = None
    lay = None
    if layout:                                             # P13: files where their reads happen (tools/disc/layout.py)
        lay = lay_out(t1, files, base_ext, root_lba, (root_size + DATA - 1) // DATA, layout)
        if lay: repack = False                             # (the layout leaves no gap and cuts the track itself)
    # (23 Nov 2026) a root directory after every file (a built image's, moved there when it outgrew its sectors) is
    # written after the files again: compact() may use its sectors, and the track is cut after the last file
    root_last = (repack or lay) and root_lba >= max(rec_extent(r) + (rec_size(r) + DATA - 1) // DATA for r in files if is_file(r))
    if repack:
        first = min(rec_extent(r) for r in files if rec_size(r) and rec_name(r).split(b';')[0] != b'CDDA2')
        moved = compact(t1, files, first, *((0, 0) if root_last else (root_lba, (root_size + DATA - 1) // DATA)))
    # Track 2 (audio, with its 150-sector pregap) as it will be written
    audio = b''
    if t2i:
        with open(t2i['file'], 'rb') as f:
            if t2i['file'] == t1i['file']: f.seek(t1_len)
            audio = f.read()
    # root directory: rewrite in place if it fits, else at the end
    data_end = t1.nsect()
    n_secs = len(pack_dir([dot, dotdot] + files))          # record sizes don't depend on extents
    have = (root_size + DATA - 1) // DATA
    new_root = root_lba if n_secs <= have and not root_last else data_end
    track1_sectors = max(data_end, new_root + n_secs)
    for i, r in enumerate(files):                          # CDDA2 -> Track 2's first audio sector
        if rec_name(r).split(b';')[0] == b'CDDA2':
            files[i] = set_extent_size(r, track1_sectors + PREGAP, rec_size(r))
    dsize = n_secs * DATA
    secs = pack_dir([set_extent_size(dot, new_root, dsize), set_extent_size(dotdot, new_root, dsize)] + files)
    for k in range(max(n_secs, have if new_root == root_lba else 0)):
        t1.write(new_root + k, secs[k] if k < len(secs) else b'')
    # PVD: volume size (both tracks), root record; path tables (one entry: the root)
    vol = t1.nsect() + len(audio) // SECTOR
    pvd[80:88] = struct.pack('<I', vol) + struct.pack('>I', vol)
    pvd[156:190] = set_extent_size(root, new_root, dsize)
    t1.write(16, bytes(pvd))
    lpt = struct.unpack('<I', pvd[140:144])[0]; mpt = struct.unpack('>I', pvd[148:152])[0]
    pl = bytearray(t1.user(lpt)); pl[2:6] = struct.pack('<I', new_root); t1.write(lpt, bytes(pl))
    pm = bytearray(t1.user(mpt)); pm[2:6] = struct.pack('>I', new_root); t1.write(mpt, bytes(pm))

    # write Track 1, Track 2 (with its pregap), cue
    out1, out2 = f'{out_prefix} (Track 1).bin', f'{out_prefix} (Track 2).bin'
    if hold: HELD[out1] = t1.raw
    else:
        HELD.pop(out1, None)
        open(out1, 'wb').write(t1.raw)
    if t2i: open(out2, 'wb').write(audio)
    b1, b2 = os.path.basename(out1), os.path.basename(out2)
    cue = f'FILE "{b1}" BINARY\n  TRACK 01 MODE1/2352\n    INDEX 01 00:00:00\n'
    if t2i:
        cue += f'FILE "{b2}" BINARY\n  TRACK 02 AUDIO\n    INDEX 00 00:00:00\n    INDEX 01 00:02:00\n'
    open(out_prefix + '.cue', 'w', newline='\n').write(cue)
    if len(files) + 2 > GFS_LIMIT:
        print(f'warning: {len(files) + 2} directory entries; the unpatched game reads only {GFS_LIMIT} '
              f'(1ST.BIN 0x06011BA4, see docs/DISC_BUDGET.md)')
    if dd is not None:
        print(f'dedupe: {dd[0]} records now share the extent of an identical file ({len(dd[2])} groups), '
              f'{dd[1]} sectors ({dd[1] * DATA / 1048576:.1f} MB) no record uses'
              + (' (repack off: they stay in the track)' if not repack else ''))
        for k, ns in dd[2]: print(f'  {k}: ' + ' '.join(ns))
    if lay: print(lay)
    if t1.nsect() > CD_74_SECTORS:
        print(f'warning: Track 1 is {t1.nsect()} sectors ({t1.nsect() * DATA / 1048576:.0f} MiB); a 74-minute CD holds '
              f'{CD_74_SECTORS}' + (' (an 80-minute one ' + str(CD_80_SECTORS) + ')' if t1.nsect() <= CD_80_SECTORS else
                                   ' and an 80-minute one ' + str(CD_80_SECTORS) + ': too big to burn'))
    if moved: print(f'repack: {moved[0]} files moved into freed space, Track 1 {moved[1]} sectors shorter')
    print(f'{len(files)} files ({len(add)} added, {shared} sharing existing sectors, {len(replace)} replaced); '
          f'root directory {n_secs} sectors at {new_root}; Track 1 {t1.nsect()} sectors '
          f'({t1.nsect() - orig_len:+d}); wrote {out1}')


def built_records(prefix):
    """{name (no ';1'): record} of a built image's root directory (build()'s output: every file of the image)"""
    t1 = Track1.__new__(Track1)
    raw = held(f'{prefix} (Track 1).bin')
    if raw is not None:
        pvd = bytes(raw[16 * SECTOR + 16:16 * SECTOR + 16 + DATA]); root = pvd[156:190]
        lba, size = rec_extent(root), rec_size(root)
        t1.raw = bytearray(lba * SECTOR) + bytearray(raw[lba * SECTOR:lba * SECTOR + ((size + DATA - 1) // DATA) * SECTOR])
        return {rec_name(r).split(b';')[0].decode('latin1'): r for r in records(t1, lba, size)[2:]}
    with open(f'{prefix} (Track 1).bin', 'rb') as f:
        head = f.read(17 * SECTOR)
        t1.raw = bytearray(head)
        pvd = t1.user(16)
        root = pvd[156:190]
        lba, size = rec_extent(root), rec_size(root)
        f.seek(lba * SECTOR)
        t1.raw = bytearray(lba * SECTOR) + bytearray(f.read(((size + DATA - 1) // DATA) * SECTOR))
    return {rec_name(r).split(b';')[0].decode('latin1'): r for r in records(t1, lba, size)[2:]}


def rename_record(r, name):
    """record R under another file NAME (8.3, its extent and size kept)"""
    return make_record(r, iso_name(name), rec_extent(r), rec_size(r))


def write_dirs(prefix, root, subdirs):
    """(23 Nov 2026, the all-in-one Definitive: docs/SCENARIO_BANKS.md section 17) the image's directories written anew:
    ROOT the root's records for ids 2 on, in id order, a subdirectory's place holding its name (a str); SUBDIRS {name:
    records for ids 2 on} (GFS reads a subdirectory by its file id in the root, 1ST 0x06019914, and goes back through
    its '..', id 1). The records name the files build() wrote (their extents); records may share extents. The
    directories go after the last file (over the root build() wrote there), the root first; the track is cut after
    them; every CDDA2 record is re-pointed at the audio track, the PVD's volume size, root record and path tables (the
    root and each subdirectory) written. -> {name or None: (lba, sectors)}"""
    out1 = f'{prefix} (Track 1).bin'
    t1 = Track1.__new__(Track1)
    was_held = held(out1) is not None
    t1.raw = HELD.pop(out1) if was_held else bytearray(open(out1, 'rb').read())
    t1.dirty = set()
    pvd = bytearray(t1.user(16)); assert pvd[1:6] == b'CD001'
    rootrec = pvd[156:190]
    old_lba, old_size = rec_extent(rootrec), rec_size(rootrec)
    old = records(t1, old_lba, old_size)
    dot, dotdot = old[0], old[1]
    every = [r for lst in [root] + list(subdirs.values()) for r in lst if not isinstance(r, str)]
    files_end = max(rec_extent(r) + (rec_size(r) + DATA - 1) // DATA for r in every
                    if is_file(r) and rec_name(r).split(b';')[0] != b'CDDA2')
    start = old_lba if old_lba >= files_end else t1.nsect()
    if start < files_end: raise SystemExit(f'write_dirs: the files end at {files_end}, after {start}')

    def dirrec(name, lba, size, like=dot):
        r = bytearray(make_record(like, name, lba, size)) if name else bytearray(set_extent_size(like, lba, size))
        r[25] = 2
        return bytes(r)
    probe = lambda lst: len(pack_dir([dot, dotdot] + [dirrec(x, 0, 0) if isinstance(x, str) else x for x in lst]))
    secs = {None: probe(root)}
    secs.update({k: probe(v) for k, v in subdirs.items()})
    at, place = start, {}
    for k in [None] + list(subdirs):
        place[k] = (at, secs[k]); at += secs[k]
    end = at
    with open(f'{prefix} (Track 2).bin', 'rb') as f:
        f.seek(0, 2); audio = f.tell() // SECTOR
    cdda = end + PREGAP
    fix = lambda r: set_extent_size(r, cdda, rec_size(r)) if rec_name(r).split(b';')[0] == b'CDDA2' else r
    rl, rs = place[None]
    dirs = {None: [dirrec(None, rl, rs * DATA, dot), dirrec(None, rl, rs * DATA, dotdot)]
            + [dirrec(x, *place[x][:1], place[x][1] * DATA) if isinstance(x, str) else fix(x) for x in root]}
    for k, lst in subdirs.items():
        sl, ss = place[k]
        dirs[k] = [dirrec(None, sl, ss * DATA, dot), dirrec(None, rl, rs * DATA, dotdot)] + [fix(x) for x in lst]
    del t1.raw[start * SECTOR:]
    for k, lst in dirs.items():
        s = pack_dir(lst)
        assert len(s) == place[k][1]
        for j, sec in enumerate(s): t1.write(place[k][0] + j, sec)
    assert t1.nsect() == end
    # the PVD: the volume (both tracks), the root, the path tables (the root, then each subdirectory: parent 1)
    vol = end + audio                                       # (Track 2's file holds its pregap)
    pvd[80:88] = struct.pack('<I', vol) + struct.pack('>I', vol)
    pvd[156:190] = set_extent_size(rootrec, rl, rs * DATA)
    ents = [(b'\0', rl)] + [(k.encode('ascii'), place[k][0]) for k in sorted(subdirs)]
    def ptab(le):
        out = b''
        for name, lba in ents:
            out += bytes([len(name), 0]) + struct.pack('<IH' if le else '>IH', lba, 1) + name + (b'\0' if len(name) & 1 else b'')
        return out
    lpt, mpt = ptab(True), ptab(False)
    if len(lpt) > DATA: raise SystemExit('write_dirs: the path table outgrows its sector')
    pvd[132:140] = struct.pack('<I', len(lpt)) + struct.pack('>I', len(lpt))
    for off, tab in ((140, lpt), (144, lpt), (148, mpt), (152, mpt)):
        lba = struct.unpack('<I' if off < 148 else '>I', pvd[off:off + 4])[0]
        if lba: t1.write(lba, tab)
    t1.write(16, bytes(pvd))
    if was_held: HELD[out1] = t1.raw
    else: open(out1, 'wb').write(t1.raw)
    return place


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('base'); ap.add_argument('out')
    ap.add_argument('--replace', action='append', default=[]); ap.add_argument('--add', action='append', default=[])
    ap.add_argument('--manifest'); ap.add_argument('--no-repack', action='store_true')
    ap.add_argument('--dedupe', action='store_true', help='identical files kept once (records sharing one extent)')
    ap.add_argument('--layout', action='store_true', help='files where their reads happen (tools/disc/layout.py)')
    o = ap.parse_args()
    rep = dict(x.split('=', 1) for x in o.replace); add = dict(x.split('=', 1) for x in o.add)
    if o.manifest:
        m = json.load(open(o.manifest)); d = os.path.dirname(os.path.abspath(o.manifest))
        rep.update({k: os.path.join(d, v) for k, v in m.get('replace', {}).items()})
        add.update({k: os.path.join(d, v) for k, v in m.get('add', {}).items()})
    build(o.base, o.out, rep, add, not o.no_repack, o.dedupe, o.layout)


if __name__ == '__main__':
    main()
