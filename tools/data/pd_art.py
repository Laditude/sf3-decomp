"""Art the Scenario 3 builds take from the player's Premium Disc and fix in place (1 Dec 2026, core-pd).

Nothing of the discs is stored here: the tool reads the player's Scenario 3 and Premium Disc images when a build runs
(tools/text/x5lib.py DISCS, SF3_DISCS) and writes the changed files into a build folder. Every changed file keeps its
size on the disc except the FACE32 files that gain a few bytes inside their last sector (a "bigger" file, see below).

  PD_PORTRAITS  (catalog bug-fixes/tp-pd-portraits)  the dialogue faces the Premium Disc draws differently from S3's:
      each face of X022's table (faces 0-179: character c = face % 60, tier = face // 60) whose KAO block differs
      between the two discs takes the PD's block, in S3's own file, at S3's own offset and slot (the PD's stream must
      fit the slot; S3's face table, 12 bytes a face, is not touched). The menu versions the user asked for (14 Nov 2026,
      "menu and status versions (64x64 and 32x32) of the Premium Disc's dialogue faces too"): the same face as the
      character's status portrait (FACE64A-D slots through X017's table: only a slot nobody else uses) and as its menu
      face (FACE32A-D entries 4 c + tier: the face scaled to 32 x 32 by 2 x 2 means and set to the file's shared palette).
  FIX_SPRITES   (catalog bug-fixes/tp-dantares-paladin-sprite-fix)
      Rogan: CBP41.CHP and CBF41.CHP register all six sets under 0x36 (the id of another character), so the sprite
      lookup by character 41 finds none when he joins the force; the id word of every entry becomes 41.
      Dantares: his small field sprite at the final tier (CBF01.CHP sheet 4) is the PD's, as on the PD, where it is
      the picture his battle sprite shows (S3's differs; for every other character the two are equal); it fills the
      sheet's own nine sectors, the tier byte of its entry stays S3's, and X022's field row for character 1
      (0x06075EE0 + 28 + 20) gets its size.

    python -I tools/data/pd_art.py build OUT_DIR [--portraits] [--sprites] [--disc S3|PD]    writes the files + plan.json
    python -I tools/data/pd_art.py patch PLAN.json MODULE SRC DST                            applies a plan's module patches
    python -I tools/data/pd_art.py report                                                    prints the plan's report only

plan.json: {"files": {name: path} (same size as the disc's), "bigger": {name: path} (any size), "patches": {module:
[[offset, "old hex", "new hex"]]}, "report": [lines]}. Run with SF3_DISCS naming the player's images ({"S3": .cue, "PD": .cue}).
"""
import os, sys, struct, json, argparse, hashlib, collections
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
for p in (HERE, os.path.join(ROOT, 'tools', 'text'), os.path.join(ROOT, 'tools', 'disc')):
    if p not in sys.path: sys.path.insert(0, p)
import lzss, portraits                                                           # noqa: E402

SECTOR = 0x800
FACE_TABLE = 0x65B0                  # X022 file offset of the face table (S3 and PD: 0x060765B0), 300 x {file id, offset, size}
X017_SLOTS = 0x58C8                  # S3 X017: [256 rows][4 tiers] u32 FACE64 byte offsets (-1: none), 0x2000 a slot
X007_PARTY = {'S3': 0x8150, 'PD': 0x8110}        # 28-byte rows {character, file, 6 x {sector, size / 16}}
X022_FIELD = 0x5EE0
ROGAN, ROGAN_WRONG, ROGAN_FILES = 41, 0x36, ('CBP41.CHP', 'CBF41.CHP')
DANTARES = 1


# ------------------------------------------------------------------------------------------------ the discs
class Disc:
    def __init__(self, tag):
        import x5lib
        self.tag = tag
        self.iso, files = x5lib.disc_files(x5lib.original(tag))
        self.files = {f['name']: f for f in files}
        self.by_id = {f['dirindex']: n for n, f in self.files.items()}

    @staticmethod
    def linked(tag):
        import x5lib
        p = x5lib.DISCS.get(x5lib.original(tag), '')
        return bool(p) and os.path.exists(p)

    def has(self, name): return name in self.files

    def read(self, name):
        f = self.files.get(name)
        if f is None: raise SystemExit(f'pd_art: the {self.tag} disc has no {name}')
        return self.iso.read(f['lba'], f['size'])

    def size(self, name): return self.files[name]['size']

    def faces(self):
        """X022's 300 faces: [(file name or None, offset, size)]"""
        x = self.read('X022.BIN')
        out = []
        for k in range(300):
            f, o, z = struct.unpack_from('>III', x, FACE_TABLE + 12 * k)
            out.append((self.by_id.get(f) if f not in (0, 0xFFFFFFFF) else None, o, z))
        return out


def stream_of(data, off, slot):
    """the LZ stream of a KAO block at DATA[off:off+slot], padded as the files hold it: (bytes, words) or (b'', None)"""
    try:
        words, end = lzss.decode(data, off, 0x40000)
    except (ValueError, struct.error):
        return b'', None
    n = (end - off + SECTOR - 1) // SECTOR * SECTOR
    return bytes(data[off:off + n]), words


# ------------------------------------------------------------------------------------------------ the dialogue faces
def changed_faces(s3, pd, log):
    """[(face, character, tier, file name, S3 offset, S3 slot, PD stream, PD words)] for every face 0-179 whose KAO block
    the PD draws otherwise and S3's slot can hold; the ones that cannot (or that share a slot) are said in LOG"""
    fs, fp = s3.faces(), pd.faces()
    cache = {}

    def blob(d, n):
        if (d.tag, n) not in cache: cache[(d.tag, n)] = d.read(n)
        return cache[(d.tag, n)]
    out = []
    for k in range(180):
        (n3, o3, z3), (np_, op, zp) = fs[k], fp[k]
        c, t = k % 60, k // 60
        if n3 is None or np_ is None or n3 != np_ or not n3.startswith('KAO'): continue
        a, _ = stream_of(blob(s3, n3), o3, z3)
        b, words = stream_of(blob(pd, np_), op, zp)
        if not b or a == b: continue
        if len(b) > z3:
            log.append(f'face {k} (character {c}, tier {t}, {n3}): the PD\'s block is {len(b)} bytes, S3\'s slot {z3}: left as S3\'s')
            continue
        others = [j for j in range(300) if j != k and fs[j][0] == n3 and fs[j][1] < o3 + z3 and o3 < fs[j][1] + fs[j][2]]
        if others:
            log.append(f'face {k} ({n3}): its slot is shared with face(s) {others}: left as S3\'s')
            continue
        out.append((k, c, t, n3, o3, z3, b, words))
    return out


def face_pixels(words):
    """(w, h, 8-bit pixels, palette of 256 15-bit colours) of a KAO block's words (header 17 words, palette, face, frames)"""
    w, h = words[0], words[1]
    pal = words[17:273]
    px = portraits.bytes_of(words[273:])[:w * h]
    return w, h, px, pal


# ------------------------------------------------------------------------------------------------ menu faces
def rgb5(c): return (c & 31, c >> 5 & 31, c >> 10 & 31)


def face64_slot(words):
    """a 0x2000-byte FACE64 slot (64 x 64 words, bit 15 set) from a dialogue face"""
    w, h, px, pal = face_pixels(words)
    if (w, h) != (64, 64): raise SystemExit(f'pd_art: a dialogue face of {w} x {h}, 64 x 64 expected')
    return portraits.bytes_of([pal[i] | 0x8000 for i in px])


def face32_picture(words, palette, keep_n=24, bias=8):
    """32 x 32 8-bit indices into PALETTE (256 words; index 0 unused by the files): the face's 2 x 2 means, each set to the
    nearest of the KEEP_N colours the picture uses most (nearest colour overall first), a pixel keeping its left or upper
    neighbour's colour when that is within BIAS (squared 5-bit distance) of the best: the word-LZSS then packs it
    nearly as small as the files' own artwork (a plain nearest-colour picture is 20-30 % larger than the slots)"""
    w, h, px, pal = face_pixels(words)
    rgb = [rgb5(c) for c in pal]
    pc = [rgb5(c) for c in palette]
    dist = lambda a, b: (a[0] - b[0]) ** 2 + (a[1] - b[1]) ** 2 + (a[2] - b[2]) ** 2
    mean = []
    for y in range(32):
        for x in range(32):
            ps = [rgb[px[(2 * y + dy) * w + 2 * x + dx]] for dy in (0, 1) for dx in (0, 1)]
            mean.append(tuple((sum(p[i] for p in ps) + 2) // 4 for i in range(3)))
    best = [min(range(1, 256), key=lambda j: dist(pc[j], m)) for m in mean]
    keep = [j for j, _ in collections.Counter(best).most_common(keep_n)]
    out = []
    for i, m in enumerate(mean):
        c = min(keep, key=lambda j: dist(pc[j], m)); bd = dist(pc[c], m)
        for nb in (out[-1] if i % 32 else None, out[i - 32] if i >= 32 else None):
            if nb is not None and dist(pc[nb], m) <= bd + bias: c, bd = nb, dist(pc[nb], m)
        out.append(c)
    return bytes(out)


def face32_file(d, new):
    """FACE32 file D (table of 256 offsets, palette, word-LZSS pictures back to back) with the streams of NEW {entry: stream}
    in place of (or added to) its pictures; the others keep their bytes, the offsets follow"""
    table = list(struct.unpack_from('>256i', d, 0))
    ents = sorted((o, e) for e, o in enumerate(table) if o != -1)
    ends = {e: (ents[k + 1][0] if k + 1 < len(ents) else len(d)) for k, (o, e) in enumerate(ents)}
    body, offs = bytearray(), {}
    base = 1024 + 512
    for e in sorted(set(table_e for _, table_e in ents) | set(new)):
        offs[e] = base + len(body)
        body += new[e] if e in new else d[table[e]:ends[e]]
    t = [offs.get(e, -1) for e in range(256)]
    return struct.pack('>256i', *t) + d[1024:1536] + bytes(body)


def x017_slots(s3):
    x = s3.read('X017.BIN')
    return [[struct.unpack_from('>I', x, X017_SLOTS + 16 * i + 4 * t)[0] for t in range(4)] for i in range(256)]


def rows_of(c):
    """X017's rows of character c: the FACE64A-C row and the FACE64D row"""
    return (c // 20) * 64 + c, 192 + c


def menu_faces(s3, pd, changed, files, bigger, log):
    """the FACE64 slots and FACE32 entries of the changed faces (same sizes): updates FILES {name: bytes}"""
    tab = x017_slots(s3)
    use = {}
    for i in range(256):
        for t in range(4):
            v = tab[i][t]
            if v != 0xFFFFFFFF: use.setdefault((i // 64 if i < 192 else 3, v // 0x2000), []).append((i, t))
    names = 'ABCD'
    done64 = done32 = 0
    pics32 = {}
    for k, c, t, name, o3, z3, stream, words in changed:
        for row in rows_of(c):
            f = row // 64 if row < 192 else 3
            v = tab[row][t]
            fname = f'FACE64{names[f]}.DAT'
            if v == 0xFFFFFFFF or v % 0x2000 or not s3.has(fname):
                continue
            who = use.get((f, v // 0x2000), [])
            if len(who) != 1:
                log.append(f'character {c} tier {t}: {fname} slot {v // 0x2000} is read by {len(who)} rows: its status portrait left as S3\'s')
                continue
            d = files.get(fname) or bytearray(s3.read(fname))
            if v + 0x2000 > len(d): continue
            d[v:v + 0x2000] = face64_slot(words)
            files[fname] = d
            done64 += 1
        for fn in 'ABCD':
            fname = f'FACE32{fn}.DAT'
            if not s3.has(fname): continue
            e = 4 * c + t
            d = s3.read(fname)
            table = struct.unpack_from('>256i', d, 0)
            if table[e] == -1 and not (pd and pd.has(fname) and struct.unpack_from('>256i', pd.read(fname), 0)[e] != -1):
                continue                                    # neither disc has this menu face in this file
            pics32.setdefault(fname, {})[e] = words
            done32 += 1
    for fname, new in sorted(pics32.items()):
        d0 = s3.read(fname)
        pal = list(struct.unpack_from('>256H', d0, 1024))
        for keep_n, bias in ((24, 8), (20, 12), (16, 16), (12, 24), (8, 32)):        # the least smoothing that fits the sectors
            out = face32_file(d0, {e: lzss.encode(portraits.words_of(face32_picture(w, pal, keep_n, bias)), '') for e, w in new.items()})
            if len(out) <= s3.size(fname) or (len(out) + SECTOR - 1) // SECTOR == (s3.size(fname) + SECTOR - 1) // SECTOR: break
        if len(out) <= s3.size(fname):
            files[fname] = bytearray(out + bytes(s3.size(fname) - len(out)))
        elif (len(out) + SECTOR - 1) // SECTOR == (s3.size(fname) + SECTOR - 1) // SECTOR:
            bigger[fname] = out
            log.append(f'{fname}: {len(out)} bytes (the disc file {s3.size(fname)}), the same sectors ({keep_n} colours a picture)')
        else:
            log.append(f'{fname}: the new menu faces need {len(out)} bytes, past the disc file sectors: left as they are')
            done32 -= len(new)
    log.append(f'menu faces: {done64} status portraits (64 x 64), {done32} menu faces (32 x 32)')


def portraits_plan(s3, pd, files, bigger):
    log = []
    ch = changed_faces(s3, pd, log)
    names = {}
    for k, c, t, name, o3, z3, b, words in ch:
        d = files.get(name) or bytearray(s3.read(name))
        d[o3:o3 + z3] = b + b'\xFF' * (z3 - len(b))
        files[name] = d
        names.setdefault(c, []).append(t)
    log.insert(0, 'dialogue faces from the PD (character: tiers): ' + ', '.join(f'{c}: {sorted(t)}' for c, t in sorted(names.items())))
    menu_faces(s3, pd, ch, files, bigger, log)
    return log, sorted(names.items())


# ------------------------------------------------------------------------------------------------ sprites
def sheets(d, tag, character, file_kind):
    """[(byte offset, bytes)] of a character's six sprite sets: the sector and size words of X007's party rows (CBP) or
    X022's field rows (CBF)"""
    x = d.read('X007.BIN' if file_kind == 'CBP' else 'X022.BIN')
    base = X007_PARTY[tag] if file_kind == 'CBP' else X022_FIELD
    r = struct.unpack_from('>14H', x, base + 28 * character)
    if r[0] != character: raise SystemExit(f'pd_art: {tag} row {character} of the {file_kind} table names character {r[0]}')
    return [(r[2 + 2 * k] * SECTOR, r[3 + 2 * k] * 16) for k in range(6)], r[1]


def rogan(disc, files, log):
    """the id words of CBP41 / CBF41's entries 0x36 -> 41"""
    n = 0
    for name, kind in zip(ROGAN_FILES, ('CBP', 'CBF')):
        sh, _ = sheets(disc, disc.tag, ROGAN, kind)
        d = bytearray(disc.read(name))
        for off, ln in sh:
            o = off
            while o + 0x18 <= len(d):
                i = struct.unpack_from('>H', d, o)[0]
                if i == 0xFFFF: break
                if i == ROGAN_WRONG:
                    struct.pack_into('>H', d, o, ROGAN); n += 1
                elif i != ROGAN:
                    raise SystemExit(f'pd_art: {disc.tag} {name} +{o:#x}: sprite id {i:#x}, not Rogan\'s')
                o += 0x18
        files[name] = d
    log.append(f'Rogan ({disc.tag}): {n} entries of CBP41.CHP / CBF41.CHP registered under {ROGAN_WRONG:#x}, now {ROGAN}')


def keep_registration(sheet, old):
    """the PD's sheet with the class tier byte (entry +10) of each entry as S3's own sheet has it: x005_dir_register
    (0x0603D194) registers a character's set only for the tier that byte names (0: always), and the PD's own sets
    carry other values (its sheet 4: 0, S3's: 2); only the art changes, not when the set registers"""
    out = bytearray(sheet)
    o = 0
    while o + 0x18 <= len(old) and struct.unpack_from('>H', old, o)[0] != 0xFFFF:
        if struct.unpack_from('>3H', sheet, o) != struct.unpack_from('>3H', old, o) or sheet[o + 6] != old[o + 6]:
            raise SystemExit("pd_art: the PD's sprite entry is not S3's (id, size or directions differ)")
        out[o + 10] = old[o + 10]
        o += 0x18
    return bytes(out)


def dantares(s3, pd, files, bigger, patches, log):
    """CBF01.CHP: the PD's sheet 4 (the final tier's small field sprite) in S3's place for it, X022's row size for it"""
    sh3, f3 = sheets(s3, 'S3', DANTARES, 'CBF')
    shp, fp = sheets(pd, 'PD', DANTARES, 'CBF')
    if f3 not in s3.by_id or s3.by_id[f3] != 'CBF01.CHP' or pd.by_id.get(fp) != 'CBF01.CHP':
        raise SystemExit("pd_art: character 1's field row names no CBF01.CHP")
    a = bytearray(s3.read('CBF01.CHP'))
    pdf = pd.read('CBF01.CHP')
    (s4, z4), (s5, z5) = sh3[4], sh3[5]
    p4, q4 = shp[4]
    room = s5 - s4
    if s4 % SECTOR or s5 % SECTOR or z4 > room or s5 + z5 > len(a):
        raise SystemExit("pd_art: CBF01.CHP's final-tier sheets are not where X022's row says")
    sheet = keep_registration(pdf[p4:p4 + q4], bytes(a[s4:s4 + z4]))
    if len(sheet) > room:
        raise SystemExit(f"pd_art: the PD's sheet 4 ({len(sheet)} bytes) does not fit the {room} bytes before S3's sheet 5")
    a[s4:s5] = sheet + bytes(room - len(sheet))
    row = X022_FIELD + 28 * DANTARES + 20
    old = s3.read('X022.BIN')[row:row + 4]
    if struct.unpack('>HH', old) != (s4 // SECTOR, z4 // 16):
        raise SystemExit("pd_art: X022's field row of character 1 is not the disc's")
    files['CBF01.CHP'] = a
    patches.setdefault('X022.BIN', []).append([row, old.hex(), struct.pack('>HH', s4 // SECTOR, q4 // 16).hex()])
    log.append(f"Dantares: CBF01.CHP sheet 4 (the final tier's small field sprite) from the PD ({q4} bytes; S3's {z4}, room {room}), "
               f"tier byte kept as S3's; X022's field row of character 1: size {z4 // 16} -> {q4 // 16}. Sheet 5 (4 directions in S3, "
               f"6 in the PD's) and the other tiers are S3's")


# ------------------------------------------------------------------------------------------------ the plan
def build(out, portraits_on, sprites_on, tag='S3'):
    os.makedirs(out, exist_ok=True)
    s3 = Disc(tag)
    files, bigger, patches, log = {}, {}, {}, []
    pd = Disc('PD') if (portraits_on or (sprites_on and tag == 'S3')) and Disc.linked('PD') else None
    if pd is None and portraits_on: raise SystemExit('pd_art: PD_PORTRAITS needs the Premium Disc image')
    if portraits_on:
        log += portraits_plan(s3, pd, files, bigger)[0]
    if sprites_on:
        rogan(s3, files, log)
        if tag == 'S3' and pd is not None: dantares(s3, pd, files, bigger, patches, log)
        elif tag == 'S3': log.append('Dantares: the Premium Disc is not linked, his field sprite stays as the disc has it')
    plan = {'files': {}, 'bigger': {}, 'patches': patches, 'report': log}
    for name, d in sorted(files.items()):
        if len(d) != s3.size(name): raise SystemExit(f'pd_art: {name} is {len(d)} bytes, the disc\'s {s3.size(name)}')
        p = os.path.join(out, name)
        open(p, 'wb').write(bytes(d))
        plan['files'][name] = p
    for name, d in sorted(bigger.items()):
        p = os.path.join(out, name)
        open(p, 'wb').write(d)
        plan['bigger'][name] = p
    json.dump(plan, open(os.path.join(out, 'plan.json'), 'w'), indent=1)
    return plan


def patch_module(plan, module, src, dst):
    """SRC (the build's module) with the plan's patches for MODULE at DST (a new file: SRC may be a link into a cache); each
    patch's old bytes must be what SRC holds"""
    d = bytearray(open(src, 'rb').read())
    for off, old, new in plan['patches'].get(module, []):
        o, n = bytes.fromhex(old), bytes.fromhex(new)
        if bytes(d[off:off + len(o)]) != o: raise SystemExit(f'pd_art: {module} +{off:#x} is not {old} (the build\'s table differs from the disc\'s)')
        d[off:off + len(n)] = n
    tmp = dst + '.tmp'
    open(tmp, 'wb').write(bytes(d))
    os.replace(tmp, dst)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    sp = ap.add_subparsers(dest='cmd', required=True)
    b = sp.add_parser('build'); b.add_argument('out'); b.add_argument('--portraits', action='store_true')
    b.add_argument('--sprites', action='store_true'); b.add_argument('--disc', default='S3')
    p = sp.add_parser('patch'); p.add_argument('plan'); p.add_argument('module'); p.add_argument('src'); p.add_argument('dst')
    a = ap.parse_args()
    if a.cmd == 'build':
        plan = build(a.out, a.portraits, a.sprites, a.disc)
        print('\n'.join(plan['report']))
        print(f'{len(plan["files"])} files (same size), {len(plan["bigger"])} larger, patches: {sorted(plan["patches"])}')
    else:
        patch_module(json.load(open(a.plan)), a.module, a.src, a.dst)


if __name__ == '__main__':
    main()
