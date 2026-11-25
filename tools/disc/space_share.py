"""The all-in-one Definitive's space passes (26 Nov 2026; DECISIONS.md rounds 35-36: the data-only passes before the
Premium Disc joins, fixed build steps of the Definitive templates, "provided this has 0 impact on gameplay experience
and isn't noticable by players"). A disc-writer step on a built image (banks_build.py image_all runs it last; the
editable data, the editors, the mods and the PC build keep their per-scenario files; switch-off and Base builds never
run it). docs/SCENARIO_BANKS.md 16.6.

    python -I tools/disc/space_share.py PREFIX [--dry] [--map OUT.json] [--enemy-before NAME] [--near N]

PREFIX: the image's "<PREFIX> (Track 1).bin" (rewritten in place; Track 2 and the cue stay). The rule the passes keep
(the user's, round 35: any load-time increase is bad): no read the game makes may seek farther; the 26 Nov replay of
the all-in-one's CD log (Work/tmp/space1/scratch/seeksim.py) is how each choice below was checked.

Pass A, sprite sheets kept once. The engine reads the party, field and leader sprite sheets and the monster HUD
figures only through tables of {sector, size / 16} (or byte offset and size) in its modules, never a whole file
(docs/DATA_TABLES.md character_sprites, monster_sprite_sets; ENGINE_NOTES "Character sprite sets"):
  - X007 0x0605C650: 60 party rows {s16 character, u16 file, 3 tiers x {map set, HUD figure}} (CBPnn.CHP);
  - X022 0x06075EE0: 60 field rows of the same form (CBFnn.CHP);
  - X008 0x0605B0F4: the leader rows, -1 ended (CBWnn.CHP);
  - X007 0x0605CCE0: 192 HUD figures of file 0xC3 (ENEMY.CHP; S1's and S2's builds of it through their banks' swaps);
  - X007 0x0605CFE0: 192 map sets read from file 0xC4 or 0xC5 by turns (ENEMYS / ENEMYS2.CHP): left as they are (S2's
    scenes also load S2's copies by id);
  - S1's X008 build, 0x0605AC58: S1 X008 slot 10's field sprite parts, 21 x {u32 file of S1's numbering (the bank's
    map), 3 tiers x 2 x {u32 offset, u32 size}} (banks.h BANK_S1_X008_PARTS).
Each bank's tables are read from the modules its directory and swaps give (bank files _BANK0-7: dir, swaps, map).
Every such file is rebuilt with each referenced range once (identical ranges, whole sectors compared, kept at the first
place; a range nothing references is kept unless the same sectors are already in the file) and the tables pointed at
the new places. S3's HUD-figure file and S1's build of it (S3's file with S1's own figures appended) become one file
that both records name, where S3's was: S1's monster turns then seek less. S2's own figure file (about 4 MiB of it the
same sheets as S3's) stays near S2's battle files: in S3's place its monster turns would seek farther (+50 ms each in
the replay). A file is taken only when every record naming it carries an id the tables read it by, so no other reader
can see the change.

Pass B (off in the build step; --near N for a trial), a file found inside another: a file whose sectors are a run
inside another file's (whole sectors, the slack of its last sector included), at most N sectors away, gets that run as
its extent, no reference changed. On the 25 Nov all-in-one: FACE64A/M and 5 KAO files (0.99 MiB); the replay found a
KAO read turned into a backward seek (+13 ms), so the build leaves it off.

Layout: the freed sectors are removed by sliding everything after them down, the files' order kept; the HUD-figure
file sits where S3's ENEMY.CHP was unless --enemy-before names the root file to put it in front of. The directories
(root, S1, S2) and the path tables are rewritten, CDDA2 re-pointed, the PVD's volume size set. The proof (prove())
reads every table entry of every bank and every other record's file from the old and the new image: the same bytes
(whole sectors), the modules' bytes the same but for the table entries."""
import os, sys, json, struct, hashlib, collections, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(HERE, '..', '..', 'patches', 'sf3x'))
import build_disc as bd
from iso_patch import build_sector, SECTOR, DATA

X007, X022, X008 = 'X007.BIN', 'X022.BIN', 'X008.BIN'
BASE = {X007: 0x06054500, X022: 0x06070000, X008: 0x06054500}
ROWS = ((X007, 0x0605C650, 60, 'party'), (X022, 0x06075EE0, 60, 'field'), (X008, 0x0605B0F4, -1, 'leader'))
HUD, HUD_FILE = 0x0605CCE0, 0xC3
SETS, SET_FILES = 0x0605CFE0, (0xC4, 0xC5)
S1_PARTS, S1_PARTS_N = 0x0605AC58, 21
BANK_HEAD = dict(bank=6, source=7, swaps=22, dir=26, map_at=32, swaps_at=36)     # banks.h BankFile


def secs(n): return (n + DATA - 1) // DATA


_HDR = None


def msf(lba):
    m, rem = divmod(lba + 150, 75 * 60); s, f = divmod(rem, 75)
    return [(v // 10) << 4 | v % 10 for v in (m, s, f)]


def moved_sector(raw, old, new):
    """a mode 1 sector moved from lba OLD to NEW: its header, EDC and ECC rewritten. EDC (a CRC from 0) and ECC (GF(2^8)
    parity) are linear in the sector's bytes, so the change is the XOR of what each header byte contributes: tables of
    3 x 256 sectors made once with build_sector (about 1 s), then three XORs a sector instead of a rebuild (1.3 ms)"""
    global _HDR
    if _HDR is None:
        from iso_patch import edc, ecc_pq
        base = build_sector(0, b''); b0 = int.from_bytes(base, 'big')
        _HDR = []
        for i in range(3):                               # header bytes 12 (minutes), 13 (seconds), 14 (frames)
            row = []
            for v in range(256):
                s = bytearray(base); s[12 + i] = v
                s[0x810:0x814] = struct.pack('<I', edc(s[0:0x810]))
                ecc_pq(s, 86, 24, 2, 86, 0x81C); ecc_pq(s, 52, 43, 86, 88, 0x8C8)
                row.append(int.from_bytes(s, 'big') ^ b0)
            _HDR.append(row)
    a, b = msf(old), msf(new)
    x = int.from_bytes(raw, 'big')
    for i in range(3):
        if a[i] != b[i]: x ^= _HDR[i][a[i]] ^ _HDR[i][b[i]]
    return x.to_bytes(SECTOR, 'big')


class Image:
    def __init__(self, prefix):
        self.prefix = prefix
        self.path = f'{prefix} (Track 1).bin'
        self.raw = bytearray(open(self.path, 'rb').read())
        self.n = len(self.raw) // SECTOR
        self.pvd = bytearray(self.user(16)); assert self.pvd[1:6] == b'CD001'
        root = self.pvd[156:190]
        self.dirs, self.dir_at = collections.OrderedDict(), {}     # key (None: the root) -> records (id = place)
        self.dirs[None] = bd.records(self, bd.rec_extent(root), bd.rec_size(root))
        self.dir_at[None] = (bd.rec_extent(root), bd.rec_size(root))
        for r in self.dirs[None][2:]:
            if r[25] & 2:
                k = bd.rec_name(r).split(b';')[0].decode('latin1')
                self.dirs[k] = bd.records(self, bd.rec_extent(r), bd.rec_size(r))
                self.dir_at[k] = (bd.rec_extent(r), bd.rec_size(r))

    def user(self, lba): return bytes(self.raw[lba * SECTOR + 16:lba * SECTOR + 16 + DATA])

    def sectors(self, lba, n): return b''.join(self.user(lba + i) for i in range(n))

    def read(self, lba, size): return self.sectors(lba, secs(size))[:size]

    def name(self, key, i): return bd.rec_name(self.dirs[key][i]).split(b';')[0].decode('latin1')

    def ids(self, key): return {self.name(key, i): i for i in range(2, len(self.dirs[key]))}


def is_data(r):
    """a record of a file with sectors on Track 1 (not a directory, not CDDA2, not empty)"""
    return not (r[25] & 2) and bd.is_file(r)


class Bank:
    """a bank's view (its bank file): its directory, its swaps (engine id -> the bank's id), its source numbering's map"""
    def __init__(self, img, name, head):
        self.name = name
        self.bank, self.source = head[BANK_HEAD['bank']], head[BANK_HEAD['source']]
        d = struct.unpack_from('>H', head, BANK_HEAD['dir'])[0]
        self.key = None if d == 0 else img.name(None, d)
        n = struct.unpack_from('>H', head, BANK_HEAD['swaps'])[0]
        at = struct.unpack_from('>I', head, BANK_HEAD['swaps_at'])[0]
        self.swaps = dict(struct.unpack_from('>HH', head, at + 4 * k) for k in range(n))
        at = struct.unpack_from('>I', head, BANK_HEAD['map_at'])[0]
        self.runs = []
        if at:
            self.runs = [struct.unpack_from('>HH', head, at + 4 + 4 * k) for k in range(struct.unpack_from('>H', head, at)[0])]

    def mapped(self, sid):
        """a file of the bank's source numbering -> this disc's id (banks.c bank_file)"""
        r = [x for x in self.runs if x[0] <= sid]
        if not r or r[-1][1] == 0xFFFF: return sid
        return r[-1][1] + sid - r[-1][0]


def banks(img):
    root = img.ids(None)
    out = []
    for k in range(8):
        n = f'_BANK{k}.BIN'
        if n in root:
            r = img.dirs[None][root[n]]
            out.append(Bank(img, n, img.read(bd.rec_extent(r), bd.rec_size(r))))
    if not out:                                          # an image without the layer: the root alone, no swaps
        b = Bank.__new__(Bank); b.name, b.bank, b.source, b.key, b.swaps, b.runs = 'root', 0, 0, None, {}, []
        out.append(b)
    return out


class Ref:
    """one table entry: the module (its extent's lba) and byte offset it is at, its form ('u16': {u16 sector, ..},
    'u32': {u32 byte offset, ..}), the file id it names, the file's extent, the byte offset and size it reads"""
    __slots__ = ('bank', 'kind', 'mod', 'at', 'form', 'fid', 'lba', 'off', 'size')

    def __init__(self, **k):
        for a, v in k.items(): setattr(self, a, v)


def collect(img, bks):
    """every table entry of every bank (a place two banks share once) -> [Ref]"""
    refs, seen = [], {}
    root = img.ids(None)
    for b in bks:
        d = img.dirs[b.key]
        def rec(fid):
            fid = b.swaps.get(fid, fid)
            return d[fid] if fid < len(d) else None
        def module(name):
            r = rec(root[name]); return bd.rec_extent(r), img.read(bd.rec_extent(r), bd.rec_size(r))
        def add(mod, at, form, fid, off, size, kind):
            r = rec(fid)
            if r is None or not is_data(r): raise SystemExit(f'{b.name} {kind}: file {fid:#x} is no file')
            ref = Ref(bank=b.name, kind=kind, mod=mod, at=at, form=form, fid=fid, lba=bd.rec_extent(r), off=off, size=size)
            key = (mod, at, ref.lba if kind == 'sets' else 0)
            if key in seen:                              # one place read by two banks must name the same file
                if seen[key].lba != ref.lba:
                    raise SystemExit(f'{kind}: module at {mod} +{at:#x} names other files in {seen[key].bank} and {b.name}')
                return
            seen[key] = ref; refs.append(ref)
        for name, addr, cnt, kind in ROWS:
            mod, x = module(name); o = addr - BASE[name]; k = 0
            while (cnt < 0 and struct.unpack_from('>h', x, o + 28 * k)[0] != -1) or (cnt > 0 and k < cnt):
                fid = struct.unpack_from('>H', x, o + 28 * k + 2)[0]
                for t in range(6):
                    at = o + 28 * k + 4 + 4 * t
                    sec, sz = struct.unpack_from('>HH', x, at)
                    if sz: add(mod, at, 'u16', fid, sec * DATA, sz * 16, kind)
                k += 1
        mod, x = module(X007)
        for k in range(192):
            sec, sz = struct.unpack_from('>HH', x, HUD - BASE[X007] + 4 * k)
            if sz: add(mod, HUD - BASE[X007] + 4 * k, 'u16', HUD_FILE, sec * DATA, sz * 16, 'hud')
            sec, sz = struct.unpack_from('>HH', x, SETS - BASE[X007] + 4 * k)
            if sz:
                for f in SET_FILES: add(mod, SETS - BASE[X007] + 4 * k, 'u16', f, sec * DATA, sz * 16, 'sets')
        if b.source == 1 and root[X008] in b.swaps:      # S1's X008 build: slot 10's field sprite parts
            mod, x = module(X008); o = S1_PARTS - BASE[X008]
            for k in range(S1_PARTS_N):
                w = struct.unpack_from('>13I', x, o + 52 * k)
                for t in range(6):
                    off, sz = w[1 + 2 * t], w[2 + 2 * t]
                    if off % DATA: raise SystemExit(f'S1 parts {k}: offset {off:#x} not on a sector')
                    if sz: add(mod, o + 52 * k + 4 + 8 * t, 'u32', b.mapped(w[0]), off, sz, 's1parts')
    return refs


def records_by_extent(img):
    named, size = collections.defaultdict(list), {}
    for key, recs in img.dirs.items():
        for i, r in enumerate(recs[2:], 2):
            if is_data(r):
                e = bd.rec_extent(r); named[e].append((key, i)); size[e] = max(size.get(e, 0), secs(bd.rec_size(r)))
    starts = sorted(size)
    for a, b in zip(starts, starts[1:]):
        if a + size[a] > b: raise SystemExit(f'extents overlap at {a} and {b}: not an image this pass knows')
    return named, size


def plan(img, bks):
    """pass A -> refs, records by extent, sizes, {group lba: new content}, {(old lba, sector): (group, new sector)},
    the merged files, [(group, old sectors, new sectors)], {lba: why not taken}"""
    refs = collect(img, bks)
    named, size = records_by_extent(img)
    tab_ids = collections.defaultdict(set)               # lba -> the ids the tables read it by (after the swaps)
    for b in bks:
        for r in refs:
            if r.bank == b.name: tab_ids[r.lba].add(b.swaps.get(r.fid, r.fid))
    ok, skipped = set(), {}
    for lba in sorted(tab_ids):
        if any(r.kind == 'sets' for r in refs if r.lba == lba):
            skipped[lba] = 'the map sets (read from two files by turns; S2\'s scenes load theirs by id)'; continue
        other = [(k, i) for k, i in named[lba] if i not in tab_ids[lba]]
        if other: skipped[lba] = 'also named by ' + ', '.join(f'{k or "root"}:{img.name(k, i)}' for k, i in other[:4]); continue
        ok.add(lba)
    # the HUD-figure files merged: S3's (the root bank's file 0xC3) and the banks' builds of it with their own figures
    # appended (S1's: banks_build.py battle_builds), whose reads only get shorter there; a bank's own figure file (S2's)
    # stays where its battles' other files are (merged into S3's, its monster turns would seek farther: 26 Nov 2026,
    # the load-time replay of the all-in-one's Synchronology run)
    s3hud = next((r.lba for r in refs if r.kind == 'hud' and r.bank == bks[0].name), None)
    hud = []
    if s3hud in ok:
        head = img.sectors(s3hud, size[s3hud])
        hud = [s3hud] + sorted(l for l in {r.lba for r in refs if r.kind == 'hud'} & ok
                               if l != s3hud and size[l] >= size[s3hud] and img.sectors(l, size[s3hud]) == head)
    ranges = collections.defaultdict(set)
    for r in refs:
        if r.lba in ok: ranges[r.lba].add((r.off // DATA, (r.off + r.size + DATA - 1) // DATA))
    groups = ([hud] if hud else []) + [[l] for l in sorted(ok) if l not in hud]
    new_files, new_size, block_map, merged, report = {}, {}, {}, set(), []
    for g in groups:
        content, hix, index, keep, bmap, total = bytearray(), {}, collections.defaultdict(list), {}, {}, 0
        for lba in g:
            n = size[lba]; total += n
            blocks, cur = [], None                        # referenced ranges, overlapping ones merged
            for s, e in sorted(ranges[lba]):
                if cur and s < cur[1]: cur[1] = max(cur[1], e)
                else:
                    if cur: blocks.append(tuple(cur))
                    cur = [s, e]
            if cur: blocks.append(tuple(cur))
            if blocks and blocks[-1][1] > n: raise SystemExit(f'file at {lba}: a table reads past its end')
            full, p = [], 0                               # with the ranges nothing references
            for s, e in blocks:
                if s > p: full.append((p, s, False))
                full.append((s, e, True)); p = e
            if p < n: full.append((p, n, False))
            for s, e, refd in full:
                c = e - s; data = img.sectors(lba + s, c)
                hs = [hashlib.sha1(data[k * DATA:(k + 1) * DATA]).digest() for k in range(c)]
                at = keep.get((c, hashlib.sha1(data).digest()))
                if at is None:                            # the same sectors already in the new file as a run
                    for q in index.get(hs[0], ()):
                        if all(hix.get(q + k) == hs[k] for k in range(c)): at = q; break
                if at is None:
                    at = len(content) // DATA; content += data
                    for k in range(c): hix[at + k] = hs[k]; index[hs[k]].append(at + k)
                    if refd: keep[(c, hashlib.sha1(data).digest())] = at
                for k in range(c): bmap[(lba, s + k)] = (g[0], at + k)
        nsec = len(content) // DATA
        if len(g) == 1 and nsec == size[g[0]] and bytes(content) == img.sectors(g[0], nsec):
            continue                                      # nothing to keep once: the file stays as it is
        new_files[g[0]] = bytes(content)
        last = max(bd.rec_size(img.dirs[k][i]) for k, i in named[g[0]])
        new_size[g[0]] = (len(content) - (secs(last) * DATA - last)
                          if len(g) == 1 and bmap[(g[0], size[g[0]] - 1)] == (g[0], nsec - 1) else len(content))
        block_map.update(bmap)
        merged |= set(g[1:])
        report.append((g, total, nsec))
    return refs, named, size, new_files, new_size, block_map, merged, report, skipped


def substrings(img, size, touched, near):
    """pass B (off in the build step): files (not touched by pass A) whose sectors are a run in another file within
    `near` sectors -> {lba: (host lba, sector in host)}"""
    H = {}
    def h(l):
        if l not in H: H[l] = hashlib.sha1(img.user(l)).digest()
        return H[l]
    idx = collections.defaultdict(list)
    for l, n in size.items():
        for k in range(n): idx[h(l + k)].append(l + k)
    starts = sorted(size)
    def host_of(s, n):
        import bisect
        j = bisect.bisect_right(starts, s) - 1
        return starts[j] if j >= 0 and s + n <= starts[j] + size[starts[j]] else None
    out = {}
    for l in starts:
        n = size[l]
        if l in touched: continue
        hs = [h(l + k) for k in range(n)]
        a = min(range(n), key=lambda k: len(idx[hs[k]]))
        for p in idx[hs[a]]:
            s = p - a
            if s == l or abs(s - l) > near: continue
            host = host_of(s, n)
            if host is None or host == l or host in out or host in touched: continue
            if all(h(s + k) == hs[k] for k in range(n)):
                out[l] = (host, s - host); break
    return {l: v for l, v in out.items() if v[0] not in out}


def run(prefix, dry=False, map_out=None, enemy_before=None, log=print, near=0):
    img = Image(prefix)
    bks = banks(img)
    log(f'space passes on {img.path}: {img.n} sectors; banks ' +
        ', '.join(f'{b.name} ({b.key or "root"}, {len(b.swaps)} swaps)' for b in bks))
    refs, named, size, new_files, new_size, block_map, merged, report, skipped = plan(img, bks)
    for lba, why in sorted(skipped.items()):
        log(f'  not taken: {img.name(*named[lba][0])}: {why}')
    saved_a = 0
    for g, old, new in report:
        saved_a += old - new
        log(f'  pass A: {" + ".join(img.name(*named[l][0]) for l in g)}: {old} -> {new} sectors')
    touched = set(new_files) | merged | {r.mod for r in refs}
    subs = substrings(img, size, touched, near) if near else {}
    saved_b = sum(size[l] for l in subs)
    for l, (host, at) in sorted(subs.items()):
        log(f'  pass B: {img.name(*named[l][0])} ({size[l]} sectors at {l}) inside {img.name(*named[host][0])} '
            f'(at {host}) from its sector {at}')
    log(f'pass A {saved_a} sectors ({saved_a * DATA / 1048576:.2f} MiB) in {len(refs)} table entries, pass B {saved_b} '
        f'sectors ({saved_b * DATA / 1048576:.2f} MiB)')
    if dry: return dict(a=saved_a, b=saved_b)
    return write(img, bks, refs, named, size, new_files, new_size, block_map, merged, subs, enemy_before, map_out, log)


def write(img, bks, refs, named, size, new_files, new_size, block_map, merged, subs, enemy_before, map_out, log):
    hud = next((g for g in new_files if any(r.kind == 'hud' and r.lba == g for r in refs)), None)
    seg = [[l, size[l], new_files.get(l)] for l in sorted(size) if l not in merged and l not in subs]
    if enemy_before and hud is not None:
        tgt = bd.rec_extent(img.dirs[None][img.ids(None)[enemy_before]])
        s = next(x for x in seg if x[0] == hud); seg.remove(s)
        seg.insert(next(i for i, x in enumerate(seg) if x[0] == tgt), s)
    dirs_at = dict(img.dir_at)
    for k, (l, n) in sorted(dirs_at.items(), key=lambda kv: kv[1][0]):
        seg.append([l, secs(n), ('dir', k)])
    first = min(x[0] for x in seg)
    new_at, at = {}, first
    for s in seg:
        new_at[s[0]] = at; at += secs(len(s[2])) if isinstance(s[2], bytes) else s[1]
    end = at
    def where(l, sector=0):
        if (l, sector) in block_map:
            g, ns = block_map[(l, sector)]; return new_at[g] + ns
        if l in subs:
            host, o = subs[l]; return where(host, o + sector)
        return new_at[l] + sector
    # the tables pointed at the new places, in new copies of their modules
    mods, changed = {}, collections.defaultdict(set)
    for r in refs:
        if (r.lba, r.off // DATA) not in block_map: continue
        ns = block_map[(r.lba, r.off // DATA)][1]
        m = mods.setdefault(r.mod, bytearray(img.sectors(r.mod, size[r.mod])))
        if r.form == 'u32': struct.pack_into('>I', m, r.at, ns * DATA + r.off % DATA); changed[r.mod] |= set(range(r.at, r.at + 4))
        else:
            if ns > 0xFFFF: raise SystemExit('a sheet past sector 65535 of its file')
            struct.pack_into('>H', m, r.at, ns); changed[r.mod] |= {r.at, r.at + 1}
    for s in seg:
        if s[0] in mods:
            if s[0] in new_files: raise SystemExit('a module is a sheet file')
            s[2] = bytes(mods[s[0]])
    # every directory's records re-pointed; the merged files' records name the merged file
    newdirs = {k: list(recs) for k, recs in img.dirs.items()}
    dir_new = {k: (new_at[l], n) for k, (l, n) in dirs_at.items()}
    audio = os.path.getsize(f'{img.prefix} (Track 2).bin') // SECTOR if os.path.exists(f'{img.prefix} (Track 2).bin') else 0
    cdda = end + bd.PREGAP
    for k, recs in newdirs.items():
        recs[0] = bd.set_extent_size(recs[0], *dir_new[k])
        recs[1] = bd.set_extent_size(recs[1], *dir_new[None])
        for i in range(2, len(recs)):
            r = recs[i]
            if r[25] & 2: recs[i] = bd.set_extent_size(r, *dir_new[bd.rec_name(r).split(b';')[0].decode('latin1')]); continue
            if bd.rec_name(r).split(b';')[0] == b'CDDA2': recs[i] = bd.set_extent_size(r, cdda, bd.rec_size(r)); continue
            if not is_data(r): continue
            l = bd.rec_extent(r)
            if l in merged or l in new_files:
                g = block_map[(l, 0)][0]; recs[i] = bd.set_extent_size(r, new_at[g], new_size[g])
            else:
                recs[i] = bd.set_extent_size(r, where(l), bd.rec_size(r))
    for k, recs in newdirs.items():
        packed = bd.pack_dir(recs)
        if len(packed) != secs(dirs_at[k][1]): raise SystemExit(f'directory {k}: {len(packed)} sectors, was {secs(dirs_at[k][1])}')
        for s in seg:
            if s[2] == ('dir', k): s[2] = b''.join(p.ljust(DATA, b'\0') for p in packed)
    # the new Track 1: unmoved sectors copied, moved or new ones written with their new address
    out = bytearray(img.raw[:first * SECTOR]); moved = 0
    for l, n, c in seg:
        a = new_at[l]
        if isinstance(c, bytes):
            for k in range(secs(len(c))): out += build_sector(a + k, c[k * DATA:(k + 1) * DATA].ljust(DATA, b'\0'))
            moved += secs(len(c))
        elif a == l: out += img.raw[l * SECTOR:(l + n) * SECTOR]
        else:
            for k in range(n): out += moved_sector(img.raw[(l + k) * SECTOR:(l + k + 1) * SECTOR], l + k, a + k)
            moved += n
    if len(out) != end * SECTOR: raise SystemExit('the new track\'s length is wrong')
    for k in range(first, end, max(1, (end - first) // 500)):     # moved sectors' headers, EDC and ECC: as a rebuild
        if out[k * SECTOR:(k + 1) * SECTOR] != build_sector(k, bytes(out[k * SECTOR + 16:k * SECTOR + 16 + DATA])):
            raise SystemExit(f'sector {k}: its header, EDC or ECC is not what a rebuild writes')
    # the PVD (root record, volume size) and the path tables (each directory's new place)
    pvd = bytearray(img.pvd)
    pvd[156:190] = bd.set_extent_size(bytes(pvd[156:190]), *dir_new[None])
    vol = end + audio
    pvd[80:88] = struct.pack('<I', vol) + struct.pack('>I', vol)
    out[16 * SECTOR:17 * SECTOR] = build_sector(16, bytes(pvd))
    oldl = {v[0]: dir_new[k][0] for k, v in dirs_at.items()}
    for off, le in ((140, True), (144, True), (148, False), (152, False)):
        pl = struct.unpack('<I' if le else '>I', pvd[off:off + 4])[0]
        if not pl: continue
        t = bytearray(img.user(pl)); p = 0
        while p + 8 <= len(t) and t[p]:
            ln = t[p]; f = '<I' if le else '>I'
            o = struct.unpack_from(f, t, p + 2)[0]
            if o in oldl: struct.pack_into(f, t, p + 2, oldl[o])
            p += 8 + ln + (ln & 1)
        out[pl * SECTOR:(pl + 1) * SECTOR] = build_sector(pl, bytes(t))
    old_raw, old_n = img.raw, img.n
    tmp = img.path + '.space'
    open(tmp, 'wb').write(out)
    log(f'layout: {old_n} -> {end} sectors ({(old_n - end) * DATA / 1048576:.2f} MiB less), {moved} sectors rewritten; '
        f'root directory at {dir_new[None][0]}, CDDA2 at {cdda}')
    rel = dict(old_n=old_n, new_n=end, new_at={str(k): v for k, v in new_at.items()},
               size={str(k): v for k, v in size.items()},
               blocks=[[l, s, g, ns] for (l, s), (g, ns) in sorted(block_map.items())],
               subs={str(k): list(v) for k, v in subs.items()}, merged=sorted(merged))
    if map_out: json.dump(rel, open(map_out, 'w'), indent=0)
    new = Image.__new__(Image)                           # the proof reads the new track before it replaces the old
    new.prefix, new.path, new.raw, new.n = img.prefix, tmp, out, end
    new.pvd = bytearray(new.user(16)); root = new.pvd[156:190]
    new.dirs, new.dir_at = collections.OrderedDict(), {}
    new.dirs[None] = bd.records(new, bd.rec_extent(root), bd.rec_size(root)); new.dir_at[None] = (bd.rec_extent(root), bd.rec_size(root))
    for r in new.dirs[None][2:]:
        if r[25] & 2:
            k = bd.rec_name(r).split(b';')[0].decode('latin1')
            new.dirs[k] = bd.records(new, bd.rec_extent(r), bd.rec_size(r)); new.dir_at[k] = (bd.rec_extent(r), bd.rec_size(r))
    prove(img, new, bks, changed, {new_at[m] for m in mods}, log)
    os.replace(tmp, img.path)
    return rel


def prove(old, new, bks, changed, new_mods, log=print):
    """every table entry of every bank reads the same bytes (whole sectors: a read takes the last sector's slack too);
    every other record reads the same bytes, the modules but for the table entries; the directories keep every record's
    name and place"""
    ro, rn = collect(old, bks), collect(new, banks(new))
    if len(ro) != len(rn): raise SystemExit(f'proof: {len(ro)} table entries before, {len(rn)} after')
    for a, b in zip(ro, rn):
        if (a.bank, a.kind, a.size, a.fid) != (b.bank, b.kind, b.size, b.fid): raise SystemExit('proof: the tables differ in form')
        sa = old.sectors(a.lba + a.off // DATA, secs(a.off % DATA + a.size))
        sb = new.sectors(b.lba + b.off // DATA, secs(b.off % DATA + b.size))
        if a.off % DATA != b.off % DATA or sa != sb: raise SystemExit(f'proof: {a.bank} {a.kind} at +{a.at:#x} reads other bytes')
    tabl = {r.lba for r in ro}
    files = same = 0
    for k, recs in old.dirs.items():
        nr = new.dirs[k]
        if len(nr) != len(recs): raise SystemExit(f'proof: directory {k} has {len(nr)} records, had {len(recs)}')
        for i in range(2, len(recs)):
            a, b = recs[i], nr[i]
            if bd.rec_name(a) != bd.rec_name(b) or (a[25] & 2) != (b[25] & 2): raise SystemExit(f'proof: {k} record {i} changed')
            if not is_data(a): continue
            files += 1
            if bd.rec_extent(a) in tabl: continue
            if bd.rec_size(a) != bd.rec_size(b): raise SystemExit(f'proof: {k} {bd.rec_name(a)} resized')
            sa = bytearray(old.sectors(bd.rec_extent(a), secs(bd.rec_size(a))))
            sb = bytearray(new.sectors(bd.rec_extent(b), secs(bd.rec_size(b))))
            if bd.rec_extent(b) in new_mods:
                for o in changed.get(bd.rec_extent(a), ()): sa[o] = sb[o] = 0
            if sa != sb: raise SystemExit(f'proof: {k} {bd.rec_name(a)} reads other bytes')
            same += 1
    log(f'proof: {len(ro)} table entries of {len(bks)} banks read the same whole sectors; {same} of {files} records '
        f'outside the tables\' files read the same whole sectors (the modules but for their table entries)')


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('prefix'); ap.add_argument('--dry', action='store_true')
    ap.add_argument('--map', help='the relocation map as JSON (the load-time simulation reads it)')
    ap.add_argument('--enemy-before', help='the HUD-figure file in front of this root file (default: S3\'s ENEMY.CHP\'s place)')
    ap.add_argument('--near', type=int, default=0, help='pass B on, files moving at most this many sectors (off in the '
                    'build: the load-time replay found reads it makes slower)')
    a = ap.parse_args()
    run(a.prefix, a.dry, a.map, a.enemy_before, near=a.near)


if __name__ == '__main__':
    main()
