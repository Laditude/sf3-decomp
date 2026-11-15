"""Edit Beetle/Mednafen save states: write bytes into work RAM or the RAM cartridge, or move a
state onto another SF3X build.

    from state_patch import load_blob, patch, upgrade
    blob = upgrade(load_blob('x.state'), 'patches/sf3x/out/b13t0', debug=True, image='b13 (Track 1).bin')
    host.load_state(blob)          # emu/libretro_host.py, with that disc image loaded

upgrade() installs a build into a state saved on another build: the SF3X data file into the
cartridge, the WRAM code block, the character-table pointer, and the build's .DFR edits for every
module and scene file that is in memory at the time (recognised by its original header). The
module's own variables are left alone. debug=True also sets the debug flag (0x06023A1E).
image= re-points GFS's cached directory (file FADs and sizes) at the disc the state will run with;
without it, any file whose sectors moved between the two builds loads garbage.
"""
import os, sys, struct
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', 'tools', 'disc'))

REGIONS = [  # (section, variable, base address, size); all stored as little-endian 16-bit words
    ('MAIN', 'WorkRAMH', 0x06000000, 0x100000), ('MAIN', 'WorkRAML', 0x00200000, 0x100000),
    ('CART_EXTRAM', 'LO', 0x02400000, 0x200000), ('CART_EXTRAM', 'HI', 0x02600000, 0x200000),
    ('SCSP', 'RAM', 0x05A00000, 0x80000)]   # sound RAM (0x25A00000), for emu/quick_render.py
DISC = 'P:/Projects/Modding - SF3 Project/SF3Sync/GS-9203_V1.001.bin'
BASES = {'1ST.BIN': 0x06004000, 'X001.BIN': 0x060F6000, 'X002.BIN': 0x0602A000, 'X003.BIN': 0x06036800,
         'X005.BIN': 0x0603C900,
         'X007.BIN': 0x06054500, 'X008.BIN': 0x06054500, 'X011.BIN': 0x06068000, 'X012.BIN': 0x06070000,
         'X013.BIN': 0x06080000, 'X014.BIN': 0x06088000, 'X015.BIN': 0x0609D800, 'X017.BIN': 0x06088000,
         'X021.BIN': 0x06068000, 'X024.BIN': 0x0028C000, 'X026.BIN': 0x06078000, 'X031.BIN': 0x0604C800,
         'X032.BIN': 0x06088000, 'X033.BIN': 0x06078000, 'X044.BIN': 0x06078000}
SCENE_BASE = 0x0605E000


def load_blob(path):
    d = open(path, 'rb').read()
    if d[:8] == b'#RZIPv\x01#':                    # RetroArch's compressed states (the owner's native S1 states)
        from beetle import rzip
        d = rzip(d)
    if d[:7] == b'RASTATE':
        p = 8
        while p + 8 <= len(d):
            tag, ln = d[p:p + 4], struct.unpack('<I', d[p + 4:p + 8])[0]
            if tag == b'MEM ': return d[p + 8:p + 8 + ln]
            p += 8 + ((ln + 7) & ~7)
    return d


def offsets(blob):
    """(section, variable) -> (offset of the data in blob, size)"""
    assert blob[:8] == b'MDFNSVST'
    p, out = 32, {}
    while p + 36 <= len(blob):
        name = blob[p:p + 32].rstrip(b'\0').decode('latin1'); ln = struct.unpack('<I', blob[p + 32:p + 36])[0]
        q, end = p + 36, p + 36 + ln
        while q < end:
            nl = blob[q]; vn = blob[q + 1:q + 1 + nl].decode('latin1')
            vs = struct.unpack('<I', blob[q + 1 + nl:q + 5 + nl])[0]
            out[(name, vn)] = (q + 5 + nl, vs); q += 5 + nl + vs
        p = end
    return out


def _locate(offs, addr, n):
    a = addr & 0x1FFFFFFF if addr >= 0x20000000 else addr
    for sec, var, base, size in REGIONS:
        if base <= a and a + n <= base + size:
            o, s = offs[(sec, var)]
            return o, a - base
    raise ValueError(f'{addr:08X}+{n} is not in work RAM or the cartridge')


def read(blob, addr, n, offs=None):
    offs = offs or offsets(blob)
    o, rel = _locate(offs, addr, n)
    s, e = rel & ~1, (rel + n + 1) & ~1
    raw = bytearray(blob[o + s:o + e]); raw[0::2], raw[1::2] = raw[1::2], raw[0::2]
    return bytes(raw[rel - s:rel - s + n])


def patch(blob, writes):
    """writes: [(address, bytes)] -> new blob"""
    b = bytearray(blob); offs = offsets(blob)
    for addr, data in writes:
        o, rel = _locate(offs, addr, len(data))
        s, e = rel & ~1, (rel + len(data) + 1) & ~1
        cur = bytearray(b[o + s:o + e]); cur[0::2], cur[1::2] = cur[1::2], cur[0::2]
        cur[rel - s:rel - s + len(data)] = data
        cur[0::2], cur[1::2] = cur[1::2], cur[0::2]
        b[o + s:o + e] = cur
    return bytes(b)


def _dfr(path):
    out = []
    for ln in open(path, encoding='utf-8-sig'):
        f = [x.strip() for x in ln.split(';')[0].split(',')]
        if len(f) == 3 and f[1]: out.append((int(f[0], 16), bytes.fromhex(f[1]), bytes.fromhex(f[2])))
    return out


def find_gfs_dir(blob, files, offs=None):
    """Address of GFS's directory table in work RAM-H: 12-byte GFS_DIR_ID records
    (FAD, size, unit, gap, fn, atr) indexed by file id. Found by matching runs of file sizes."""
    offs = offsets(blob) if offs is None else offs
    ram = read(blob, 0x06000000, 0x100000, offs)
    by_id = {e['dirindex']: e['size'] for e in files if e['dirindex'] < 1100}   # entries the game surely loaded
    ids = sorted(i for i in by_id if i + 2 in by_id and i + 1 in by_id)
    for k in ids[len(ids) // 3::7][:20]:          # a few probes from the middle of the directory
        pat = struct.pack('>I', by_id[k])
        o = ram.find(pat)
        while o >= 0:
            if (o - 4) % 4 == 0 and all(ram[o + 12 * j:o + 12 * j + 4] == struct.pack('>I', by_id[k + j]) for j in (1, 2)):
                base = 0x06000000 + o - 4 - 12 * k
                hits = sum(ram[base - 0x06000000 + 12 * i + 4:base - 0x06000000 + 12 * i + 8] == struct.pack('>I', s)
                           for i, s in by_id.items() if 0 <= base - 0x06000000 + 12 * i + 8 <= len(ram))
                if hits >= 0.8 * len(by_id): return base
            o = ram.find(pat, o + 1)
    return None


def _handle_writes(ram, fid, old_fad, old_size, new_fad, skip):
    """re-point the open GFS handles of file fid (outside the directory table `skip` = (lo, hi))"""
    key, end = struct.pack('>III', fid, old_fad, old_size), old_fad + (old_size + 0x7FF) // 0x800
    writes, n, h = [], 0, ram.find(key)
    while h >= 0:
        if h % 4 == 0 and not skip[0] <= 0x06000000 + h < skip[1]:
            n += 1
            for w in range(h + 4, min(h + GFS_HANDLE, len(ram) - 3), 4):
                v = struct.unpack_from('>I', ram, w)[0]
                if old_fad <= v <= end: writes.append((0x06000000 + w, struct.pack('>I', v - old_fad + new_fad)))
        h = ram.find(key, h + 1)
    return writes, n


def _cart_dir_writes(blob, files, ram, offs):
    """The state's directory is already on the cart (SF3X's boot moved it there, cart/boot.c
    big_directory: header 0x06024614 = capacity 4096, table 0x227F0000). Rewrite that table, the
    counts and the open handles; the stale table left in work RAM is not GFS's any more (writing the
    new image's 2715 entries there ran over X002 from 0x0602A050 and the game-state pointer,
    15 Oct 2026)."""
    base = 0x027F0000
    old = read(blob, base, 12 * 4096, offs)
    count = max(e['dirindex'] for e in files) + 1
    if count > 4096: raise RuntimeError('more than 4096 directory entries')
    loaded = struct.unpack_from('>I', ram, 0x06022630 - 0x06000000)[0]
    # the old table's records stay where the image has no file (0 and 1: the root's '.' and '..', which
    # GFS's own root read put there; build 68: they were zeroed)
    tab, writes, handles = bytearray(old[:12 * count]), [], 0
    for e in files:
        i, new_fad = e['dirindex'], e['lba'] + 150
        old_fad, old_size = struct.unpack_from('>II', old, 12 * i)
        struct.pack_into('>II', tab, 12 * i, new_fad, e['size'])
        if i >= loaded: tab[12 * i + 8:12 * i + 12] = bytes(4)        # added file: unit, gap, fn, atr 0
        if old_fad and old_fad != new_fad:
            w, n = _handle_writes(ram, i, old_fad, old_size, new_fad, (0, 0)); writes += w; handles += n
    writes += [(base, bytes(tab)), (0x06022628, struct.pack('>III', 4096, 0x227F0000, count)),
               (0x060367E8, struct.pack('>I', count))]
    return 0x227F0000, writes, handles


GFS_HANDLE = 0xA8   # bytes in one GFS file handle (fid, FAD, size, attributes, then the stream's FADs)


def _other_dir_counts(ram, base):
    """The PD's, S2's and S1's 1ST (15 Nov 2026): the words holding how many directory entries GFS loaded, as S3's
    0x060243F0 and 0x06022630: GFS's current directory (capacity, table, count) found by its table word `base`, and the
    word 0x230 below the table when it holds the same count (the PD 0x060243C0, S2 0x06024270; S1 has none). The
    capacity is the word 12 below the table (S3, the PD, S2 1300, S1 1350). -> ([count addresses], count) or None"""
    k = ram.find(struct.pack('>I', base))
    while k >= 0:
        if k % 4 == 0 and k + 8 <= len(ram):
            n = struct.unpack_from('>I', ram, k + 4)[0]
            cap = struct.unpack_from('>I', ram, base - 0x06000000 - 0x0C)[0]
            if 0 < n <= cap and struct.unpack_from('>I', ram, k - 4)[0] == cap:
                at = [0x06000000 + k + 4]
                if struct.unpack_from('>I', ram, base - 0x06000000 - 0x230)[0] == n: at.append(base - 0x230)
                return at, n
        k = ram.find(struct.pack('>I', base), k + 1)
    return None


def gfs_dir_writes(blob, image, offs=None):
    """Writes that point GFS at `image`: its cached directory (FAD = LBA + 150, size per file id)
    and every open file handle (fid, FAD, size, then absolute FADs of the stream), whose FADs move
    by the file's shift. A state saved with one disc build otherwise reads the wrong sectors when
    run with another (S3 keeps ENEMY.CHP and the combat-model files open through a battle)."""
    from iso import Iso
    offs = offsets(blob) if offs is None else offs
    files = [e for e in Iso(image).walk() if 'dirindex' in e]
    ram = read(blob, 0x06000000, 0x100000, offs)
    w32 = lambda a: struct.unpack_from('>I', ram, a - 0x06000000)[0]
    if w32(0x06024618) & 0x0FFFFFFF == 0x027F0000:
        return _cart_dir_writes(blob, files, ram, offs)
    base = find_gfs_dir(blob, files, offs)
    if base is None: raise RuntimeError('GFS directory table not found in work RAM')
    writes, handles = [], 0
    other = _other_dir_counts(ram, base) if base != 0x06024620 else None
    for e in files:
        a = base + 12 * e['dirindex'] - 0x06000000
        old_fad, old_size = struct.unpack_from('>II', ram, a)
        new_fad = e['lba'] + 150
        writes.append((base + 12 * e['dirindex'], struct.pack('>II', new_fad, e['size'])))
        if e['dirindex'] >= struct.unpack_from('>I', ram, 0x060243F0 - 0x06000000)[0] and base == 0x06024620:
            writes.append((base + 12 * e['dirindex'] + 8, bytes(4)))      # added file: unit, gap, fn, atr 0
        elif other and e['dirindex'] >= other[1]:
            writes.append((base + 12 * e['dirindex'] + 8, bytes(4)))
        if old_fad == new_fad or not old_fad: continue
        key, end = struct.pack('>III', e['dirindex'], old_fad, old_size), old_fad + (old_size + 0x7FF) // 0x800
        h = ram.find(key)
        while h >= 0:
            if h % 4 == 0 and not base - 0x06000000 <= h < base - 0x06000000 + 12 * (len(files) + 2):
                handles += 1
                for w in range(h + 4, min(h + GFS_HANDLE, len(ram) - 3), 4):
                    v = struct.unpack_from('>I', ram, w)[0]
                    if old_fad <= v <= end: writes.append((0x06000000 + w, struct.pack('>I', v - old_fad + new_fad)))
            h = ram.find(key, h + 1)
    # entries GFS read at boot (1ST 0x06011B54 stores the count at 0x060243F0; GFS's current directory
    # 0x06022628 = capacity, table, count): an image with added files needs the bigger count in both
    count = max(e['dirindex'] for e in files) + 1
    if other and other[1] < count:                  # the PD, S2, S1 (15 Nov 2026): the same, by _other_dir_counts
        cap, loaded, at = w32(base - 0x0C), other[1], other[0]
        if count > cap: raise RuntimeError(f'{count} directory entries: this disc\'s 1ST holds {cap}')
        writes += [(a, struct.pack('>I', count)) for a in at]
    if base == 0x06024620 and w32(0x060243F0) < count <= w32(0x06024614):
        writes.append((0x060243F0, struct.pack('>I', count)))
        if w32(0x0602262C) == base and w32(0x06022630) == w32(0x060243F0):
            writes.append((0x06022630, struct.pack('>I', count)))
    elif base == 0x06024620 and count > w32(0x06024614):
        # more than the game's 1300: the table moves to the cart, as SF3X's boot does with a 4 MB cart
        # (cart/boot.c big_directory: header capacity 4096, table 0x227F0000, GFS reload)
        if count > 4096: raise RuntimeError('more than 4096 directory entries')
        loaded = w32(0x060243F0)
        old = {e['dirindex']: ram[base - 0x06000000 + 12 * e['dirindex'] + 8:base - 0x06000000 + 12 * e['dirindex'] + 12]
               for e in files if e['dirindex'] < loaded}
        tab = bytearray(12 * count)
        for e in files:
            struct.pack_into('>II', tab, 12 * e['dirindex'], e['lba'] + 150, e['size'])
            tab[12 * e['dirindex'] + 8:12 * e['dirindex'] + 12] = old.get(e['dirindex'], bytes(4))
        writes = [w for w in writes if not base <= w[0] < base + 12 * 4096]
        writes += [(0x027F0000, bytes(tab)), (0x06024614, struct.pack('>II', 4096, 0x227F0000)),
                   (0x06022628, struct.pack('>III', 4096, 0x227F0000, count)), (0x060367E8, struct.pack('>I', count))]
    return base, writes, handles


def class_shown_writes(blob, df, offs=None):
    """Record +0x72 (the class shown, SF3X build 15) for characters 0..59 and the cartridge's
    61..126, from the data file's class block (+0x34), as src/sf3x.c sf3x_class_refresh_all does
    after a save is read. A data file without the block gives +0x72 = +0x78."""
    offs = offsets(blob) if offs is None else offs
    o = struct.unpack_from('>I', df, 0x34)[0] if len(df) >= 0x38 else 0
    blk = df[o:o + 0x180] if o else None
    out = []
    for i in list(range(60)) + list(range(61, 127)):
        rec = 0x06033BE0 + 0xB0 * i if i < 60 else 0x02401000 + 0xB0 * (i - 60)
        r = read(blob, rec, 0xB0, offs)
        if i > 60 and not r[0]: continue
        c = r[0x78]; tier = 0 if c < 0x20 else 1 if c < 0x48 else 2
        if blk and blk[3 * i + tier] != 0xFF: c = blk[3 * i + tier]
        out.append((rec + 0x72, bytes([c])))
    return out


def scene_table_writes(blob, df, offs=None):
    """The scene load table moved to the cart with the data file's scene block (+0x3C), as
    cart/boot.c scene_table does at boot: the game's 169 rows, then the block's rows (location
    0xFFFF = a copy of game scene +2), and X002's pointer 0x06030260 -> 0x027E0000."""
    offs = offsets(blob) if offs is None else offs
    o = struct.unpack_from('>I', df, 0x3C)[0] if len(df) >= 0x40 else 0
    if not o: return []
    n = struct.unpack_from('>H', df, o)[0]
    game = read(blob, 0x0602F7D0, 169 * 16, offs)
    rows = bytearray(game + df[o + 2:o + 2 + 16 * n])
    for k in range(169, 169 + n):
        r = rows[16 * k:16 * k + 16]
        if r[0:2] == bytes([0xFF, 0xFF]) and struct.unpack_from('>H', r, 2)[0] < 169:
            src = struct.unpack_from('>H', r, 2)[0]; rows[16 * k:16 * k + 16] = rows[16 * src:16 * src + 16]
    return [(0x027E0000, bytes(rows)), (0x06030260, struct.pack('>I', 0x027E0000))]


def bank_data_writes(df, image):
    """Each scenario bank's data file to the cart (0x02700000 + 0x10000 * bank), as cart/banks.c
    bank_boot does at boot (build 23): bank block at data file +0xF0, 12-byte bank entries."""
    from iso import Iso
    bo = struct.unpack_from('>I', df, 0xF0)[0] if len(df) >= 0xF4 else 0
    if not bo or not image: return []
    by = {e['dirindex']: e for e in Iso(image).walk()}; iso = Iso(image); out = []
    for i in range(struct.unpack_from('>H', df, bo)[0]):
        b, fid = df[bo + 8 + 12 * i], struct.unpack_from('>H', df, bo + 8 + 12 * i + 8)[0]
        if fid and 0 < b < 6 and fid in by and by[fid]['size'] <= 0x10000:
            out.append((0x02700000 + 0x10000 * b, iso.read(by[fid]['lba'], by[fid]['size'])))
    return out


def bank_table_writes(df, writes):
    """cart/banks.c portal_rows (build 78): banks 1-5's scene tables copied to the cart (0x02680000 +
    0x2000 (bank - 1), 512 rows), and in every table (bank 0's at 0x027E0000 too) the rows at portal
    numbers 0x1C0 + k a copy of portal k's target row. `writes`: the scene-table writes so far."""
    bo = struct.unpack_from('>I', df, 0xF0)[0] if len(df) >= 0xF4 else 0
    if not bo: return []
    nb, npt = struct.unpack_from('>HH', df, bo)
    tables = {}
    t0 = next((d for a, d in writes if a == 0x027E0000), None)
    if t0 is not None: tables[0] = bytearray(t0[:0x200 * 16]) + bytes(max(0, 0x200 * 16 - len(t0)))
    for i in range(nb):
        e = bo + 8 + 12 * i
        b, rows, off = df[e], struct.unpack_from('>H', df, e + 2)[0], struct.unpack_from('>I', df, e + 4)[0]
        if 1 <= b < 6:
            n = min(rows, 0x1C0)
            tables[b] = bytearray(df[off:off + 16 * n]) + bytes(16 * (0x200 - n))
    pt = bo + 8 + 12 * nb
    for i in range(npt):
        b, sc = df[pt + 8 * i], struct.unpack_from('>H', df, pt + 8 * i + 2)[0]
        if b not in tables or sc >= 0x1C0 or 0x1C0 + i >= 0x200: continue
        row = bytes(tables[b][16 * sc:16 * sc + 16])
        for t in tables.values(): t[16 * (0x1C0 + i):16 * (0x1C1 + i)] = row
    return [(0x027E0000 if b == 0 else 0x02680000 + 0x2000 * (b - 1), bytes(t)) for b, t in sorted(tables.items())]


X001_BASE, STUB_OFF, ITEM_STUB_ROWS = 0x060F6000, 0x2000, 0x2028   # build_sf3x.py STUB_ADDR (SF3X build 82; 0x700 before)


def sf3x_block_writes(out_dir, sf3x_bin, x002_rows, x011):
    """The SF3X part of the X001 block as sf3x_boot leaves it (build 37): the stub, icons, WRAM code
    and item recipe from the build's X001.BIN; the icon offsets (X011's 300 + the recipe's) in the
    block and the item rows (X002's 300 + the recipe's) on the cartridge, the stub reading them
    (sf3x.c items_init). x002_rows: X002's 300 x 24-byte table; x011: X011.BIN from the disc."""
    if os.path.exists(os.path.join(out_dir, 'X001.BIN')):
        blk = bytearray(open(os.path.join(out_dir, 'X001.BIN'), 'rb').read())
    else:                                           # a patcher folder: S3's X001 + its DFR records
        from iso import Iso
        iso = Iso(DISC); e = next(f for f in iso.walk() if f['name'] == 'X001.BIN')
        blk = bytearray(iso.read(e['lba'], e['size']))
        for ln in open(os.path.join(out_dir, 'X001.BIN.DFR'), encoding='utf-8-sig'):   # records past the
            f = [x.strip() for x in ln.split(';')[0].split(',')]                        # file end too
            if len(f) != 3 or not f[2]: continue
            o, new = int(f[0], 16), bytes.fromhex(f[2])
            if len(blk) < o + len(new): blk += bytes(o + len(new) - len(blk))
            blk[o:o + len(new)] = new
    sym = {l.split()[2].lstrip('_'): int(l.split()[0], 16) for l in open(os.path.join(sf3x_bin, 'symbols.txt'))}
    rp = struct.unpack_from('>I', blk, sym['sf3x_item_recipe'] - X001_BASE)[0]
    r = bytes(blk[rp - X001_BASE:])
    n, icf, off, rows_addr, icons_addr = struct.unpack_from('>HHIII', r, 0)
    rows = bytearray(x002_rows[:300 * 24]) + bytearray(x002_rows[:24]) * (n - 300)
    icons = bytearray(x011[off:off + 1200]) + bytearray(x011[off:off + 4]) * (n - 300)
    p = 16
    while struct.unpack_from('>H', r, p)[0] != 0xFFFF:
        i, c, ic = struct.unpack_from('>HHH', r, p); ns = r[p + 6]
        if i < n:
            if c < n: rows[i * 24:i * 24 + 24] = rows[c * 24:c * 24 + 24]; icons[i * 4:i * 4 + 4] = icons[c * 4:c * 4 + 4]
            if ic < n: icons[i * 4:i * 4 + 4] = icons[ic * 4:ic * 4 + 4]
            for k in range(ns):
                if r[p + 8 + 2 * k] < 24: rows[i * 24 + r[p + 8 + 2 * k]] = r[p + 9 + 2 * k]
        p += 8 + 2 * ns
    struct.pack_into('>I', blk, ITEM_STUB_ROWS, rows_addr)
    return [(X001_BASE + STUB_OFF, bytes(blk[STUB_OFF:])), (icons_addr, bytes(icons)), (rows_addr, bytes(rows))]


X033_CART = 0x02580000      # cart/boot.c x033_copy (build 63; before, 0x02442000, which the data file may now reach)


def x033_copy_writes(out_dir, df, image=None):
    """the cart's copy of X033 (character set-up, level-ups) as cart_boot makes it: the resident X033
    (the image's, with every patch; without an image the build's with SF3X's edits, which lacks the
    fixes step's) with its internal pointers moved (relocation list at data file +0x30); a state keeps
    the copy of the build that saved it, at that build's address"""
    if image:
        from iso import Iso
        iso = Iso(image); e = next(e for e in iso.walk() if e['name'] == 'X033.BIN')
        x = bytearray(iso.read(e['lba'], e['size'])[:0x5C90])
    else:
        x = bytearray(open(os.path.join(out_dir, 'X033.BIN'), 'rb').read()[:0x5C90])
        dfr = os.path.join(out_dir, 'X033.BIN.DFR')
        if os.path.exists(dfr):                 # the resident module the boot copies has SF3X's edits
            for o, old, new in _dfr(dfr):
                if o + len(new) <= len(x): x[o:o + len(new)] = new
    r = struct.unpack_from('>I', df, 0x30)[0]
    while (n := struct.unpack_from('>H', df, r)[0]) != 0xFFFF:
        struct.pack_into('>I', x, n, struct.unpack_from('>I', x, n)[0] - 0x06078000 + X033_CART); r += 2
    return [(X033_CART, bytes(x))]


SPELL_CART, SPELL_BYTES, SPELL_VARS = 0x0258B000, 0x1D08, 0x0258CE00   # cart/spells.c (builds 70-76)


def spell_block_writes(df):
    """the data file's spell block (+0xDC) to the cart, as cart/spells.c spells_boot does at boot (build 70; the
    size follows the block's layout, 0x1D08 since build 76), and its two variables cleared"""
    o = struct.unpack_from('>I', df, 0xDC)[0] if len(df) > 0xE0 else 0
    if not o: return []
    return [(SPELL_CART, df[o:o + SPELL_BYTES]), (SPELL_VARS, bytes(0x20))]   # its variables and test counters


def upgrade(blob, out_dir, debug=False, sf3x_bin=None, disc=DISC, image=None, verbose=True):
    """image: the disc image the state will run with; GFS's directory is re-pointed at it."""
    from iso import Iso
    sf3x_bin = sf3x_bin or os.path.join(HERE, '..', 'patches', 'sf3x', 'bin')
    iso = Iso(disc); files = {e['name']: e for e in iso.walk()}
    offs = offsets(blob)
    df = open(os.path.join(out_dir, 'BIBLIOGR.TXT'), 'rb').read()
    x011 = iso.read(files['X011.BIN']['lba'], files['X011.BIN']['size'])
    writes = [(0x02431000, df), (0x060367EC, struct.pack('>I', 0x02431000 + struct.unpack('>I', df[0x0C:0x10])[0]))]
    writes += sf3x_block_writes(out_dir, sf3x_bin, read(blob, 0x0602D54C, 300 * 24, offs), x011)
    so = struct.unpack('>I', df[0xFC:0x100])[0]
    if so: writes.append((0x02560C00, df[so:so + 41 * 4]))    # X023's shop table: S3's, as boot leaves it (build 39)
    applied = []
    for fn in sorted(os.listdir(out_dir)):
        if not fn.endswith('.DFR'): continue
        mod = fn[:-4]
        base = BASES.get(mod, SCENE_BASE if mod.startswith('X1') else None)
        if base is None or mod not in files: continue
        e = files[mod]; head = iso.read(e['lba'], min(e['size'], 0x80))
        ram = read(blob, base, len(head), offs)
        if sum(x == y for x, y in zip(head, ram)) < len(head) * 0.9: continue     # not in memory now
        recs = _dfr(os.path.join(out_dir, fn))
        if mod == 'X001.BIN':      # the SF3X block (0x6E8-) holds run-time tables filled at boot
            recs = [r for r in recs if r[0] < 0x6E8]   # (items, icons); its code is written above
        writes += [(base + o, new) for o, old, new in recs]; applied.append(mod)
    if debug: writes.append((0x06023A1E, b'\x01'))
    writes += class_shown_writes(blob, df, offs)   # record +0x72, as the game sets it after a load (build 15)
    writes += scene_table_writes(blob, df, offs)   # scene table on the cart, as cart/boot.c does at boot (build 18)
    writes += bank_data_writes(df, image)          # scenario banks' data files (build 23)
    writes += bank_table_writes(df, writes)        # their scene tables, rows at the portal numbers (build 78)
    writes += x033_copy_writes(out_dir, df, image) # the cart's X033 copy, as cart/boot.c x033_copy (build 63: 0x02580000)
    writes += spell_block_writes(df)               # the spell block, as cart/spells.c spells_boot (build 70)
    gfs = ''
    if image:
        base, w, n = gfs_dir_writes(blob, image, offs); writes += w
        gfs = f'; GFS directory at {base:08X} and {n} open file handles re-pointed'
    if verbose: print('state upgraded: data file, WRAM code; module edits for', ', '.join(applied) or 'none',
                      '; debug on' if debug else '', gfs)
    return patch(blob, writes)
