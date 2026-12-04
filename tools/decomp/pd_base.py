"""S3-layout originals made from the Premium Disc's own files (docs/PD_STANDALONE.md, 15 Nov 2026).

Our engine C is S3's. Its builds start from an original file in S3's layout: hybrid.py's ORIGINAL (1ST: the libraries'
code the C doesn't cover yet, its data), relink_modules' module data (the export table, the islands, the tables after
the code). For the Definitive Standalone: Premium Disc those files are made from the player's PD disc alone: each PD
file's bytes moved to S3's places and its address words re-pointed, by a recipe (data/pd_standalone/bases.json).

A recipe holds offsets, never disc bytes:
  segments  [S3 offset, PD offset, length]: the PD's bytes that go to S3's places;
  fill      [S3 offset, length, byte]: S3's bytes the PD has no counterpart for (a byte we choose, 0 or a terminator);
  add       [S3 offset, width, delta]: an address (or a message id) the PD names otherwise: the PD's value + delta;
  fileid    [S3 offset, width]: a file id: the PD's id -> its name on the PD disc -> S3's id for that name
            (data/pd_standalone/s3_files.json: S3's root directory, names in id order; names only).
Every other byte is the PD's own (where the PD's data differs from S3's, the PD's value stays: the PD's content).

    python -I tools/decomp/pd_base.py make [FILE ...] [--out DIR]   build time: the PD disc + the recipes -> DIR
                                                                    (default Work/pdstand/base; FILE e.g. 1ST.BIN X002.BIN)
    python -I tools/decomp/pd_base.py derive [FILE ...]             development: both discs -> the recipes (and the
                                                                    S3 file-name table)
    python -I tools/decomp/pd_base.py verify [FILE ...]             development: make, then each file against S3's:
                                                                    the bytes that differ, by kind (Work/pdstand/base/verify.txt)
    python -I tools/decomp/pd_base.py compare A_DIR B_DIR           development: two builds of the same C (over S3's
                                                                    originals, over the PD-made ones), file by file
    python -I tools/decomp/pd_base.py textmap                       development: S3's shared text ids -> the PD's
                                                                    (data/pd_standalone/shared_text.json; shared_strings()
                                                                    builds the shared part from the PD's own bank)
    python -I tools/decomp/pd_base.py own [FILE ...] [--out DIR]    build time: the PD's own modules (X026, X044, X032:
                                                                    decomp/pd) built over the PD's files -> DIR (default
                                                                    Work/pdstand/own; HYBRID_EXTRA_CFLAGS: the switches;
                                                                    the layer's map from Work/banks/layer)
    python -I tools/decomp/pd_base.py addrs                         development: every address in 1ST's range the C
                                                                    names, its part, the PD's shift there, and whether the
                                                                    PD-made 1ST holds S3's bytes (docs/pd_standalone_1st_addrs.csv)

derive is run once on the developer's discs (S3JP GS-9203 V1.001, PDJP 6106979 V1.000); make checks the PD file's SHA-1
against the recipe's, so another PD version is refused rather than mis-built.
"""
import os, sys, json, struct, hashlib, argparse, collections, difflib
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
for p in (os.path.join(ROOT, 'emu'), os.path.join(ROOT, 'tools', 'text'), os.path.join(ROOT, 'tools', 'disc')):
    if p not in sys.path: sys.path.insert(0, p)
from paths import WORK

DATA = os.path.join(ROOT, 'data', 'pd_standalone')
RECIPES = os.path.join(DATA, 'bases.json')
S3_FILES = os.path.join(DATA, 's3_files.json')
OUT = os.environ.get('PD_BASE_DIR') or os.path.join(WORK, 'pdstand', 'base')      # (PD_BASE_DIR: a branch's own base, not the shared one)
RELINKED = os.environ.get('PD_BASE_RELINKED') or os.path.join(WORK, 'banks', 'new_opt', 'relinked', 'manifest.json')
# the files our builds start from: 1ST (the packed hybrid) and the engine modules (relink_modules, build_modules.MODULES)
FILES = ['1ST.BIN'] + [f'X{n:03d}.BIN' for n in (1, 2, 3, 5, 6, 7, 8, 9, 11, 12, 13, 14, 15, 16, 17, 18, 19, 21, 22, 23,
                                                 24, 25, 26, 27, 31, 32, 33, 35, 39, 44, 45, 46, 48, 49)]
ANCHOR = 12                                  # bytes of a window that anchors an S3 offset to a PD offset (unique on the PD)
RUN = 8                                      # ... in at least RUN window starts in a row with the same shift
# S3 bytes the PD lacks whose fill is not 0: {file: [(lo, hi, byte)]}, for a fill run that starts in [lo, hi) (S3
# addresses). 1ST 0x060217E4-0x060217EC: the sound id map (1st.c SND_IDMAP 0x06021680: per group {id, song} u16 pairs,
# -1 ends): S3's group 0x18 has a fourth pair (0x38, 3) the PD's lacks; 0xFF ends the PD's group there as its own -1 does
FILL_OVERRIDE = {'1ST.BIN': [(0x060217E4, 0x060217EC, 0xFF)]}
# The PD Standalone's own choices in the PD-made data, applied after the recipe (S3 addresses; ids and offsets, no disc
# bytes). The user's answers on the PD engine differences (docs/DECISIONS.md, 20 Nov 2026;
# Work/analysis/pd_engine_differences_2026-11-17.md):
#   ('move', s3_at, pd_at, n)   the PD's n bytes at pd_at (the PD's own address) to s3_at;
#   ('fill', s3_at, n, byte)    n bytes of `byte`;
#   ('set', s3_at, width, v)    a value we choose.
# - X007, difference 14 (S3's music by whose turn it is, x007_unit_sound 0x06056698, the PD's monsters' pairs): the PD
#   kept the pairs table of S3's turn music (monster id, sound) though it dropped the function; the alignment put its 9
#   pairs 16 bytes into S3's table after 8 zero pairs (monster 0 would play sound 0, "stop"). Its own table goes to S3's
#   place, terminator 0xFF included; the rest of S3's room zero.
# - X014, difference 36 (S3's Thanatos): the effect slot of entry 41 of x014_effect_slot's table (0x0609B0D0) is S3's
#   block 0x16, not the PD's own block 0x45 (EFFECT.BIN block 69, which the PD Standalone doesn't carry).
# - X033, X031 and X046, Jane (character 59, class 0x6B; 22 Nov 2026): the PD's tables hold her last row (123 bytes in
#   each copy of the class rows, 32 in X033's start rows), S3's layout has the room for exactly one more of each
#   (123 zero bytes after the class rows' -1, 32 after the start rows': ENGINE_NOTES "Stats rows") and the recipe
#   leaves her out. Her rows go into that room, the -1 after them; nothing else moves (the result blocks stay at
#   0x0607DC68), the other scenarios' files are S3's own.
# - X002, the PD's spells 74-76 (difference 38; PD_STANDALONE.md 9.7): the PD has 77 spells, S3's table 74 rows with the weapon
#   spells right behind it. The three rows go to 0x0602FF00, inside S3's scene rows (169 x 16 bytes from 0x0602F7D0), which the
#   PD bank doesn't use (its rows come from the bank file) and the recipe filled with 0 there; x002_spell_row (BANK_PD_COMBAT)
#   returns them for 74-76.
# - X019, the monster rows (22 Nov 2026; a correction of the derived recipe, not a choice): the table (76 bytes a monster
#   from 0x060A0EB0, to the file's end) has the same place and size on both discs, but the recipe's alignment took 11 of
#   the PD's rows, its own monsters whose bytes are nothing like S3's (0x7B-0x7F: Iom, Zeon, Darksol ...; 0x8C-0x8F, 0x91,
#   0x92), from other rows' look-alike bytes or filled them, so those monsters had S3's stats and no spells (Iom, record
#   +0x24: none for its 74 and 75). Rows 0x7B-0x92 are the PD's own, at their own place; all 212 rows then equal the PD's.
CHOICES = {'X002.BIN': [('move', 0x0602FF00, 0x0602F21C + 74 * 20, 60)],
           'X019.BIN': [('move', 0x060A0EB0 + 76 * 0x7B, 0x060A0EB0 + 76 * 0x7B, 76 * (0x93 - 0x7B))],
           'X007.BIN': [('move', 0x0605D6D4, 0x0605D694, 20), ('fill', 0x0605D6E8, 0x0605D712 - 0x0605D6E8, 0)],
           'X014.BIN': [('set', 0x0609B0D0 + 2 * 41, 2, 0x0016)],
           'X033.BIN': [('move', 0x0607D46A, 0x0607D63E, 123), ('fill', 0x0607D46A + 123, 1, 0xFF),
                        ('move', 0x0607DC46, 0x0607DE94, 32), ('fill', 0x0607DC46 + 32, 1, 0xFF)],
           'X031.BIN': [('move', 0x06051C2E, 0x06051DF6, 123), ('fill', 0x06051C2E + 123, 1, 0xFF)],
           'X046.BIN': [('move', 0x0604790A, 0x06047902, 123), ('fill', 0x0604790A + 123, 1, 0xFF)]}


def _x5lib():
    """the repository's x5lib: a build copy's frozen tools/text (banks_build's relink puts the copy's folders first on
    sys.path) may hold an older one without original() (20 Nov 2026)"""
    import x5lib
    if hasattr(x5lib, 'original'): return x5lib
    import importlib.util
    spec = importlib.util.spec_from_file_location('x5lib_repo', os.path.join(ROOT, 'tools', 'text', 'x5lib.py'))
    m = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(m)
    return m


def disc(tag):
    """(iso, {name: file record}) of the original disc S3 or PD (x5lib.original)"""
    x5lib = _x5lib()
    iso, files = x5lib.disc_files(x5lib.original(tag))
    return iso, {f['name']: f for f in files}


def read(iso, f):
    return iso.read(f['lba'], f['size'])


def ram(v):
    """an address in work RAM-H/L (cache-through 0x2xxxxxxx folded), or None"""
    if v >> 28 == 2: v &= 0x0FFFFFFF
    return v if 0x06000000 <= v < 0x06100000 or 0x00200000 <= v < 0x00300000 else None


# ---- derive ----------------------------------------------------------------------------------------------------------
STUB = bytes.fromhex('d001402b00090009')       # an export entry: mov.l @(pc),r0; jmp @r0; nop; nop; .long target


def export_entries(d):
    """the entries of a module's export table: 12-byte stubs from its start, and its data entries (an exported
    variable's address and 8 zero bytes: X032 +0x54, X002 +0x360, +0x390, +0x39C) up to the last stub (the same pattern
    after the table is data: X014)"""
    k, last = 0, 0
    while 12 * (k + 1) <= len(d):
        e = d[12 * k:12 * k + 12]
        if e[:8] == STUB: k += 1; last = k
        elif ram(struct.unpack_from('>I', e)[0]) and e[4:] == bytes(8): k += 1
        else: break
    return last


def align(s3, pd):
    """per S3 byte, the PD offset it comes from (None: no counterpart): unique ANCHOR-byte windows of the PD vote a
    delta for the S3 bytes they cover; runs without a vote take their neighbours' delta (the same on both sides), or are
    split where the bytes agree best (an insertion or deletion), or stay unmatched"""
    idx = {}
    for o in range(0, len(pd) - ANCHOR + 1):
        w = pd[o:o + ANCHOR]
        idx[w] = None if w in idx else o
    raw = [None] * len(s3)
    for o in range(0, len(s3) - ANCHOR + 1):
        p = idx.get(s3[o:o + ANCHOR])
        if p is not None: raw[o] = p - o
    # a delta counts only where it holds for RUN window starts in a row (one window matching elsewhere by chance, a
    # common literal or a short string, would pull its bytes to the wrong place)
    votes = [None] * len(s3)
    # a module's export table (12-byte entries from its start: the ABI, entry k is export k on both discs) by index:
    # its stubs differ only in their addresses, so windows inside it match the wrong entry (X002, X032)
    common = min(export_entries(s3), export_entries(pd))
    for k in range(12 * common): votes[k] = 0
    o = 0
    while o < len(s3):
        if raw[o] is None: o += 1; continue
        a, d = o, raw[o]
        while o < len(s3) and raw[o] == d: o += 1
        if o - a >= RUN:
            for k in range(a, min(o + ANCHOR - 1, len(s3))):
                if votes[k] is None: votes[k] = d
    # gaps between two shifts: matched locally first (the bytes between the two anchored runs on each side, byte runs
    # of 4 and more in order: an export table two entries longer with a string after it, X032), then as below
    n = len(s3)
    k = 0
    while k < n:
        if votes[k] is not None: k += 1; continue
        a = k
        while k < n and votes[k] is None: k += 1
        dp = votes[a - 1] if a else None
        dn = votes[k] if k < n else None
        if dp is None or dn is None or dp == dn or k + dn <= a + dp or (k - a) * (k + dn - a - dp) > 4000000: continue
        sm = difflib.SequenceMatcher(None, s3[a:k], pd[a + dp:k + dn], autojunk=False)
        for i, j, sz in sm.get_matching_blocks():
            if sz >= 4:
                for x in range(a + i, a + i + sz): votes[x] = dp + j - i
    k = 0
    while k < n:
        if votes[k] is not None: k += 1; continue
        a = k
        while k < n and votes[k] is None: k += 1
        dp = votes[a - 1] if a else None
        dn = votes[k] if k < n else None
        if dp is not None and dp == dn or dn is None and dp is not None:
            for x in range(a, k): votes[x] = dp
        elif dp is None and dn is not None:
            for x in range(a, k): votes[x] = dn
        elif dp is not None:
            # split where the bytes agree best: [a, s) by dp, [s, k) by dn; when the PD has fewer bytes (dn < dp), the
            # S3 bytes between the two runs have no counterpart: [s, s + dp - dn) unmatched
            gap = min(dp - dn, k - a) if dp > dn else 0
            eq = lambda x, d: 0 <= x + d < len(pd) and s3[x] == pd[x + d]
            best, bs = a, -1
            for s in range(a, k - gap + 1):
                sc = sum(eq(x, dp) for x in range(a, s)) + sum(eq(x, dn) for x in range(s + gap, k))
                if sc > bs: best, bs = s, sc
            for x in range(a, best): votes[x] = dp
            for x in range(best + gap, k): votes[x] = dn
            for x in range(best, best + gap): votes[x] = 'gap'
    return [None if v in (None, 'gap') or not 0 <= x + v < len(pd) else x + v for x, v in enumerate(votes)]


def recipe_of(name, s3, pd, base, maps, s3id, pdname):
    """the recipe for one file. maps: {file: (s3 base, pd base, [PD offset per S3 byte])} of the files whose addresses
    this one names (itself, 1ST) to tell a re-pointed address from another value"""
    src = align(s3, pd)
    segs, fill = [], []
    k = 0
    while k < len(s3):
        if src[k] is None:
            a = k
            while k < len(s3) and src[k] is None: k += 1
            fill.append([a, k - a, next((b for lo, hi, b in FILL_OVERRIDE.get(name, ()) if lo <= base + a < hi), 0)])
            continue
        a, p = k, src[k]
        while k < len(s3) and src[k] == p + (k - a): k += 1
        segs.append([a, p, k - a])
    made = bytearray(len(s3))
    for a, p, n in segs: made[a:a + n] = pd[p:p + n]
    for a, n, b in fill: made[a:a + n] = bytes([b]) * n
    adds, fids = [], []
    k = 0
    while k + 4 <= len(s3):
        if made[k:k + 4] == s3[k:k + 4]: k += 4 if k % 4 == 0 else 2; continue
        if k % 4 == 0:
            sw, mw = struct.unpack_from('>I', s3, k)[0], struct.unpack_from('>I', made, k)[0]
            if ram(sw) and ram(mw) and abs(ram(sw) - ram(mw)) < 0x20000 and (sw >> 28) == (mw >> 28):
                adds.append([k, 4, (sw - mw) & 0xFFFFFFFF]); made[k:k + 4] = s3[k:k + 4]; k += 4; continue
        for h in (k, k + 2) if k % 4 == 0 else (k,):
            sh, mh = struct.unpack_from('>H', s3, h)[0], struct.unpack_from('>H', made, h)[0]
            if sh == mh: continue
            if mh in pdname and s3id.get(pdname[mh]) == sh:
                fids.append([h, 2]); made[h:h + 2] = s3[h:h + 2]
            elif 0x100 <= sh < 0x1000 and 271 <= sh - mh <= 277:
                adds.append([h, 2, sh - mh]); made[h:h + 2] = s3[h:h + 2]
        k += 4 if k % 4 == 0 else 2
    return dict(size=len(s3), base=base, pd_size=len(pd), pd_sha1=hashlib.sha1(pd).hexdigest(),
                segments=segs, fill=fill, add=adds, fileid=fids, code=code_ranges(name, base))


def code_ranges(name, base):
    """[S3 offset, length] of a relinked module's code region without its islands (relink_modules' manifest, RELINKED):
    the C replaces every byte there (relink_modules nop-fills it), so make writes rts/nop pairs (0x000B 0x0009) instead
    of the PD's code, which in a changed function sits where S3's other code was and would show relink's analysis
    branches into C that aren't there (X032); bare nops would let its walk run on into an island's data (X014's
    0x060984F4 came out pinned). 1ST (packed: its kept code is the PD's) has none"""
    if name == '1ST.BIN' or not os.path.exists(RELINKED): return []
    e = next((e for e in json.load(open(RELINKED)) if e['module'] + '.BIN' == name), None)
    if not e: return []
    out, at = [], e['lo']
    for s, z in sorted(e['islands']) + [(e['hi'], e['hi'])]:
        if s > at: out.append([at - base, s - at])
        at = max(at, z)
    return out


def bases_of():
    sys.path.insert(0, HERE)
    import build_modules
    return {(m + '.BIN'): b for m, (b, _) in build_modules.MODULES.items()}


def derive(names):
    iso3, f3 = disc('S3')
    isop, fp = disc('PD')
    s3id = {n: f['dirindex'] for n, f in f3.items()}
    pdname = {f['dirindex']: n for n, f in fp.items()}
    os.makedirs(DATA, exist_ok=True)
    json.dump({'disc': 'S3JP GS-9203 V1.001: the root directory, names in id order (ids 2..)',
               'names': [n for n, _ in sorted(s3id.items(), key=lambda x: x[1])],
               'first_id': min(s3id.values())}, open(S3_FILES, 'w', encoding='utf-8', newline='\n'), indent=0)
    old = json.load(open(RECIPES)) if os.path.exists(RECIPES) else {}
    bases = bases_of()
    for n in names:
        s3, pd = read(iso3, f3[n]), read(isop, fp[n])
        r = recipe_of(n, s3, pd, bases[n], {}, s3id, pdname)
        old[n] = r
        print(f'{n}: {len(r["segments"])} segments, {sum(x[1] for x in r["fill"])} bytes without a PD counterpart, '
              f'{len(r["add"])} words re-pointed, {len(r["fileid"])} file ids', flush=True)
    with open(RECIPES, 'w', encoding='utf-8', newline='\n') as f:
        f.write('{\n' + ',\n'.join(f'{json.dumps(k)}: {json.dumps(v, separators=(",", ":"))}' for k, v in sorted(old.items()))
                + '\n}\n')


# ---- make ------------------------------------------------------------------------------------------------------------
def make_one(name, r, pd, s3id_of_name, pdname, other=None):
    if hashlib.sha1(pd).hexdigest() != r['pd_sha1']:
        sys.exit(f'{name}: the PD file is not the one the recipe was made for (PDJP 6106979 V1.000)')
    out = bytearray(r['size'])
    for a, p, n in r['segments']: out[a:a + n] = pd[p:p + n]
    for a, n, b in r['fill']: out[a:a + n] = bytes([b]) * n
    for a, w, d in r['add']:
        f = '>I' if w == 4 else '>H'
        v = struct.unpack_from(f, out, a)[0]
        struct.pack_into(f, out, a, (v + d) & (0xFFFFFFFF if w == 4 else 0xFFFF))
    for a, w in r['fileid']:
        v = struct.unpack_from('>H', out, a)[0]
        if v not in pdname or pdname[v] not in s3id_of_name:
            sys.exit(f'{name} +{a:#x}: file id {v} names no file S3\'s order holds')
        struct.pack_into('>H', out, a, s3id_of_name[pdname[v]])
    for a, n in r.get('code', ()):
        out[a:a + n] = (b'\x00\x0b\x00\x09' * (n // 4 + 1))[:n]
    base, pd_base = bases_of().get(name, 0x06004000), r.get('base', 0x06004000)
    if name == 'X014.BIN': pd_stage_table(out, pd, base, pd_base, pdname, s3id_of_name)
    pd_id_tables(name, out, pd, pdname, s3id_of_name)
    if name == 'X014.BIN': pd_pack_row59(out, pd, base, pd_base, pdname, s3id_of_name)
    if name == 'X002.BIN' and other: pd_element_row(out, other('X013.BIN'), base)
    for op in CHOICES.get(name, ()):
        a = op[1] - base
        if op[0] == 'move': out[a:a + op[3]] = pd[op[2] - pd_base:op[2] - pd_base + op[3]]
        elif op[0] == 'fill': out[a:a + op[2]] = bytes([op[3]]) * op[2]
        else: out[a:a + op[2]] = op[3].to_bytes(op[2], 'big')
    return bytes(out)


# ---- the PD's face table (30 Nov 2026) ----------------------------------------------------------------------------------
# X022's 300 x {file id, offset, bytes} at 0x060765B0 sits at the same place in the PD's file and S3's, but the table is
# made of 12-byte records whose ids differ between the discs, so derive's anchored segments cut it into pieces from wrong
# PD places (218 of 300 records wrong; face 246, the leader's face by force 1 for actor 60, came out all zero: file 0, 0
# bytes). A battle's Advice (the scenes' hook 14: X022 say with actor 60) loaded "file 0, 0 bytes", decompressed that and
# overran work RAM past 0x060C0000 (X003's sprite-command pool: an address error, 1ST's halt at 0x06014200, the blank
# windows). The table is the PD's own, file ids by name into S3's order; no id (0, 0xFFFFFFFF: no face) is kept.
FACE_TABLE = 0x060765B0


# ---- the PD's combat model packs and Jane's element row (30 Nov 2026) -------------------------------------------------------
# X014's model pack rows (0x0609AA00, 12 bytes {file id, entry size, entries' mask}, one per character: x014_pack) sit
# 180 bytes further on in the PD's file; derive's segments cut rows 48-51 up (one row's file id came out 583, X1FIELD.BIN
# in S3's order, the next two zero: characters 48-51 had no combat models) and the PD's row 59 (Jane's X8PC59X.BIN, which
# S3's table lacks: its row 59 is the attack animation table 0x0609ACC4) has no place in S3's layout. Rows 0-58 are the
# PD's own, file ids by name; row 59 goes to the end of the stage table's room (X014 0x0609A1B0: the PD's records and
# pairs use 216 of its 736 bytes, the -1 ends the list), where x014_pack finds it with BANK_PD_COMBAT.
PACK_TABLE, PACK_PD_TABLE, PACK_ROWS = 0x0609AA00, 0x0609AAB4, 59
PACK_JANE = 0x0609A1BC - 12                  # STAGE_TABLE_END - 12 (below)
# X013's element rows (0x06086A40, 8 bytes, the class's +0x69: x013_element_mod): the PD has 76, S3's 75 end where X013's
# monster table begins; the PD's class row 142 (Jane's, 0x6B) names row 75 and read that table. The row goes to X002's
# data behind the spell rows 74-76 (0x0602FF00 + 60, the room of S3's scene rows the PD bank doesn't use), where
# x013_element_mod finds it with BANK_PD_COMBAT.
ELEMENT_PD_TABLE, ELEMENT_ROW = 0x06086914, 75
ELEMENT_ROW_AT = 0x0602FF3C


def pd_pack_row59(out, pd, base, pd_base, pdname, s3id_of_name):
    f, s, m = struct.unpack_from('>III', pd, PACK_PD_TABLE - pd_base + 12 * PACK_ROWS)
    if pdname.get(f) not in s3id_of_name: sys.exit(f'X014 pack row {PACK_ROWS}: PD file {f} names no place in S3 order')
    struct.pack_into('>III', out, PACK_JANE - base, s3id_of_name[pdname[f]], s, m)


def pd_id_tables(name, out, pd, pdname, s3id_of_name):
    """the ID_TABLES' rows of this module are the PD's own, their file ids by name into S3's order (ids 0 and -1, none, kept)"""
    for label, so, po, size, rows, ids in ID_TABLES.get(name, ()):
        k = 0
        while rows is None and struct.unpack_from('>h', pd, po + size * k)[0] != -1 or rows is not None and k < rows:
            b = bytearray(pd[po + size * k:po + size * (k + 1)])
            for off, w in ids:
                q = int.from_bytes(b[off:off + w], 'big')
                if q in (0, (1 << 8 * w) - 1): continue
                if pdname.get(q) not in s3id_of_name: sys.exit(f'{name} {label} row {k}: PD file {q} names no place in S3 order')
                b[off:off + w] = s3id_of_name[pdname[q]].to_bytes(w, 'big')
            out[so + size * k:so + size * (k + 1)] = b
            k += 1


def pd_element_row(out, pd13, base):
    a = ELEMENT_PD_TABLE - 0x06080000 + 8 * ELEMENT_ROW
    out[ELEMENT_ROW_AT - base:ELEMENT_ROW_AT - base + 8] = pd13[a:a + 8]


# ---- the check: the tables made above, against the PD's own (30 Nov 2026) ---------------------------------------------------
# Tables of records that hold file ids (or sit where the recipe's segments could cut them up): [module, S3 offset, PD
# offset, record size, rows (None: to a record whose first s16 is -1), [(offset, width) of a file id]]. A record is the
# PD's own but for its file ids, which name the same file in S3's order; an id of 0 or -1 (none) is kept. A table that
# fails stops the build (the face table of X022 once held "file 0, 0 bytes" for face 246 and a battle's Advice halted
# the game; the model packs of X014 had four rows with other files' ids).
ID_TABLES = {'X022.BIN': [('face table', 0x65B0, 0x65B0, 12, 300, [(0, 4)]),
                          ('field sprite rows', 0x5EE0, 0x5EE0, 28, 60, [(2, 2)])],
             'X007.BIN': [('party sprite rows', 0x8150, 0x8110, 28, 60, [(2, 2)])],
             'X008.BIN': [('leader sprite rows', 0x6BF4, 0x6BFC, 28, None, [(2, 2)])],
             'X014.BIN': [('model packs', PACK_TABLE - 0x06088000, PACK_PD_TABLE - 0x06088000, 12, PACK_ROWS, [(0, 4)])]}


def check_tables(made, pd_of, pdname, s3id_of_name):
    s3name = {i: n for n, i in s3id_of_name.items()}
    for name, tabs in ID_TABLES.items():
        if name not in made: continue
        m, pd = made[name], pd_of(name)
        for label, so, po, size, rows, ids in tabs:
            k = 0
            while rows is None and struct.unpack_from('>h', pd, po + size * k)[0] != -1 or rows is not None and k < rows:
                a, b = m[so + size * k:so + size * (k + 1)], bytearray(pd[po + size * k:po + size * (k + 1)])
                for off, w in ids:
                    f = int.from_bytes(a[off:off + w], 'big'); q = int.from_bytes(b[off:off + w], 'big')
                    if q in (0, (1 << 8 * w) - 1):
                        if f != q: sys.exit(f'{name} {label} row {k}: no file in the PD, {f} in the made file')
                    elif s3name.get(f) != pdname.get(q):
                        sys.exit(f'{name} {label} row {k}: PD file {q} ({pdname.get(q)}), the made file names {f} ({s3name.get(f)})')
                    b[off:off + w] = a[off:off + w]
                if bytes(b) != a: sys.exit(f'{name} {label} row {k}: not the PD row')
                k += 1
    if 'X014.BIN' in made:
        f, s, mk = struct.unpack_from('>III', made['X014.BIN'], PACK_JANE - 0x06088000)
        if s3name.get(f) != pdname.get(struct.unpack_from('>I', pd_of('X014.BIN'), PACK_PD_TABLE - 0x06088000 + 12 * PACK_ROWS)[0]):
            sys.exit('X014 pack row 59 (Jane) is not in its room')
    if 'X002.BIN' in made:
        a = ELEMENT_PD_TABLE - 0x06080000 + 8 * ELEMENT_ROW
        if made['X002.BIN'][ELEMENT_ROW_AT - 0x0602A000:ELEMENT_ROW_AT - 0x0602A000 + 8] != pd_of('X013.BIN')[a:a + 8]:
            sys.exit('X002: element row 75 (class 142, Jane) is not in its room')


# ---- the PD's combat stages (phase 3, 22 Nov 2026; PD_STANDALONE.md 9.7) ------------------------------------------------
# X014's stage table (S3: 45 records of 16 bytes {map, file id or pointer, +8 BTLENKEI entry, ...} at 0x06099EDC, ended
# by a -1 word) is the PD's own 11 records: the default stage for map 0x16A (the Special Battles' map) and one per
# battle 4401-4410 (map ids 0x1131-0x113A), with the PD's pairs {battle number, map} (10 halfword pairs, PD 0x0609A0A8)
# that x014_stage_of turns the map 0x16A into. The 10 stage files X2ST401-410 are PD-only names: they take the last 10
# of the S3-only places the port doesn't use (banks_build.standalone_plan reads the same list), so the records name
# them by those ids. The pairs go behind the records. Both lie in the data after X014's code, which the relink keeps.
STAGE_TABLE, STAGE_TABLE_END = 0x06099EDC, 0x06099EDC + 45 * 16 + 16
assert STAGE_TABLE_END - 12 == PACK_JANE
STAGE_PD_TABLE, STAGE_PD_PAIRS = 0x0609A110, 0x0609A0A8
STAGE_FILES = [f'X2ST{401 + k}.BIN' for k in range(10)]
# the PD's battles 1-3 (0x79-0x7B) are S1's second visits too: the port moves them to free ids (tools/port/port_scenes.py
# SOURCES['PD'] battle_ids, the scene rows' column 2 = game state +0x18), so the pairs {battle number, map} above name
# the moved numbers (3 Dec 2026: with the PD's own the lookup missed battle 0x26 = Special Battle 1 and the fallback record,
# S3's battle 8 backdrop, was used). tools/decomp/test_pd_stage.py checks this equals the port's
PD_BATTLE_MOVES = {0x79: 0x26, 0x7A: 0x27, 0x7B: 0x28}


def stage_places(s3_names, pd_names):
    """the S3-only places (ids) of the PD's stage files: the last 10 of the places banks_build.standalone_plan hands to the
    port's files (S3-only X1 scene names, then X5 text names but X5JINMEI); {id: S3 name} and the PD's names given"""
    only = [i for i, n in sorted(s3_names.items()) if n not in pd_names]
    places = [i for i in only if s3_names[i].startswith('X1')] +              [i for i in only if s3_names[i].startswith('X5') and s3_names[i] != 'X5JINMEI.BIN']
    return places[-len(STAGE_FILES):]


def pd_stage_table(out, pd, base, pd_base, pdname, s3id_of_name):
    t = json.load(open(S3_FILES))
    s3_names = {t['first_id'] + k: n for k, n in enumerate(t['names'])}
    new_id = {}
    for n, i in zip(STAGE_FILES, stage_places(s3_names, set(pdname.values()))):
        new_id[n] = i
    def conv(v):                                 # a record's file id (PD's) -> ours; larger values are pointers
        n = pdname.get(v)
        if n in new_id: return new_id[n]
        if n in s3id_of_name: return s3id_of_name[n]
        sys.exit(f'X014 stage table: PD file id {v:#x} ({n}) has no place')
    a = STAGE_TABLE - base
    out[a:STAGE_TABLE_END - base] = bytes(STAGE_TABLE_END - STAGE_TABLE)
    k = STAGE_PD_TABLE - pd_base
    recs = []
    while struct.unpack_from('>i', pd, k)[0] != -1:
        w = list(struct.unpack_from('>4I', pd, k))
        w[1] = conv(w[1]) if w[1] < 0x1000 else sys.exit('X014 stage table: a record names a pointer')
        recs.append(w); k += 16
    recs.append([0xFFFFFFFF, 0, 0, 0])
    for j, w in enumerate(recs): struct.pack_into('>4I', out, a + 16 * j, *w)
    pairs = STAGE_TABLE + 16 * len(recs)
    pr = bytearray(pd[STAGE_PD_PAIRS - pd_base:STAGE_PD_PAIRS - pd_base + 40])
    for j in range(10):                          # the port's battle numbers (the scene rows the Standalone runs carry them)
        bn = struct.unpack_from('>H', pr, 4 * j)[0]
        struct.pack_into('>H', pr, 4 * j, PD_BATTLE_MOVES.get(bn, bn))
    out[pairs - base:pairs - base + 40] = pr
    assert 16 * len(recs) + 40 <= STAGE_TABLE_END - STAGE_TABLE
    return pairs


def make(names, out):
    recipes = json.load(open(RECIPES))
    t = json.load(open(S3_FILES))
    s3id_of_name = {n: t['first_id'] + k for k, n in enumerate(t['names'])}
    isop, fp = disc('PD')
    pdname = {f['dirindex']: n for n, f in fp.items()}
    os.makedirs(out, exist_ok=True)
    made = {}
    for n in names:
        made[n] = make_one(n, recipes[n], read(isop, fp[n]), s3id_of_name, pdname, lambda o: read(isop, fp[o]))
        open(os.path.join(out, n), 'wb').write(made[n])
    check_tables(made, lambda o: read(isop, fp[o]), pdname, s3id_of_name)
    json.dump({'made_from': 'the PD disc (PDJP 6106979 V1.000) and data/pd_standalone/bases.json',
               'files': {n: hashlib.sha1(d).hexdigest() for n, d in made.items()}},
              open(os.path.join(out, 'provenance.json'), 'w'), indent=1)
    print(f'{len(made)} files made from the PD disc -> {out}')
    return made


def stale(out=OUT):
    """the files of OUT (Work/pdstand/base, the originals the standalone's builds start from) that differ from what `make`
    makes now, [] when current. A build reads OUT as it is: the table fixes of 30 Nov 2026 (face table, packs, element
    row) sat unused in a base made on 23 Nov and the 1 Dec image still had face 246 = file 0, 0 bytes (a battle's Advice:
    a blank window, the face load over X003's pool). Made in memory (the disc reads and the recipes' rules, about 2 s)"""
    recipes = json.load(open(RECIPES))
    t = json.load(open(S3_FILES))
    s3id_of_name = {n: t['first_id'] + k for k, n in enumerate(t['names'])}
    isop, fp = disc('PD')
    pdname = {f['dirindex']: n for n, f in fp.items()}
    made = {n: make_one(n, recipes[n], read(isop, fp[n]), s3id_of_name, pdname, lambda o: read(isop, fp[o])) for n in FILES}
    check_tables(made, lambda o: read(isop, fp[o]), pdname, s3id_of_name)
    bad = []
    for n, d in made.items():
        p = os.path.join(out, n)
        if not os.path.isfile(p) or open(p, 'rb').read() != d: bad.append(n)
    return bad


# ---- the PD's own engine modules (phase 2, 17 Nov 2026) ------------------------------------------------------------
# X026 (Battle Mode's member selection), X044 (the polygon character viewer) and X032 (the saves with the PD's own
# files) are the PD's, not S3's: their C (decomp/pd/x0NN.c, decomp/pd/pd.h) is linked at the PD's own addresses over the
# PD's own file, which is the base as it is (its layout is its own) but for the data words the standalone's numbering
# needs: OWN_ADD [address, width, delta]. Every other word of their data was checked: no 1ST address (those sit in the
# literal pools, which the C replaces), no file id; the message ids in the C go through PDV.
# X044 +0x7264..: the animation names' messages, X5KANSHO's own dialogue 0x86A-0x871, which the standalone's port moves
# to S3's field family start (tools/text/x5port.py: the PD's dialogue from 0x857, S3's from 0x966: +0x10F)
OWN = {'X026.BIN': (0x06078000, 'x026.c', []),
       'X044.BIN': (0x06078000, 'x044.c', [(0x0607F264 + 8 * k, 4, 0x966 - 0x857) for k in range(8)]),
       'X032.BIN': (0x06088000, 'x032.c', [])}


def own(names, out, build=True, includes=(), c_dir=None):
    """build time: the PD's own modules for the PD Standalone: the base (the PD's file with OWN_ADD) -> OUT/base, and the
    C over it (tools/decomp/hybrid.py --pack: no overflow area, every function in C; HYBRID_EXTRA_CFLAGS as the caller set
    them: the standalone's switches; INCLUDES: the folder of the layer's banks_map.h, which banks.h reads with
    OPT_SCENARIO_BANKS; C_DIR: the C's folder, default decomp/pd here, a build copy's for banks_build) -> OUT. Returns
    {name: path of the build}"""
    sys.path.insert(0, HERE)
    import hybrid
    recipes = json.load(open(RECIPES))
    isop, fp = disc('PD')
    os.makedirs(os.path.join(out, 'base'), exist_ok=True)
    built = {}
    for n in names:
        at, c, adds = OWN[n]
        pd = read(isop, fp[n])
        if hashlib.sha1(pd).hexdigest() != recipes[n]['pd_sha1']:
            sys.exit(f'{n}: the PD file is not the one the recipe was made for (PDJP 6106979 V1.000)')
        b = bytearray(pd)
        for a, w, d in adds:
            f = '>I' if w == 4 else '>H'
            struct.pack_into(f, b, a - at, (struct.unpack_from(f, b, a - at)[0] + d) & (0xFFFFFFFF if w == 4 else 0xFFFF))
        base = os.path.join(out, 'base', n)
        open(base, 'wb').write(bytes(b))
        if not build: continue
        dst = os.path.join(out, n)
        hybrid.build(base, at, os.path.join(c_dir or os.path.join(ROOT, 'decomp', 'pd'), c), dst, report=dst + '.txt', pack=True,
                     includes=includes)
        if os.path.exists(dst + '.ovl'): sys.exit(f'{n}: functions in the overflow area ({dst}.ovl): not for an image')
        rep = open(dst + '.txt', encoding='utf-8').read()
        if 'KEPT' in rep or 'kept original' in rep: sys.exit(f'{n}: functions kept original ({dst}.txt)')
        built[n] = dst
    print(f'{len(names)} of the PD\'s own modules -> {out}' + ('' if build else ' (bases only)'))
    return built


def verify(names, out):
    made = make(names, out)
    iso3, f3 = disc('S3')
    recipes = json.load(open(RECIPES))
    rep = []
    for n in names:
        s3, m = read(iso3, f3[n]), made[n]
        r = recipes[n]
        code = bytearray(len(s3))                 # the code region the relinked C replaces (nops here): not compared
        for a, k in r.get('code', ()): code[a:a + k] = b'\1' * k
        diff = [k for k in range(len(s3)) if s3[k] != m[k] and not code[k]]
        gap = sum(x[1] for x in r['fill'])
        runs = []
        for k in diff:
            if runs and k - runs[-1][1] <= 4: runs[-1][1] = k + 1
            else: runs.append([k, k + 1])
        rep.append(f'{n}: {len(diff)} bytes outside the relinked code region differ from S3\'s in {len(runs)} runs '
                   f'({gap} bytes S3 has and the PD lacks, filled); {len(r["add"])} words re-pointed, '
                   f'{len(r["fileid"])} file ids renumbered; code region {sum(k for _, k in r.get("code", ()))} bytes (nops)')
        for a, b in runs:
            rep.append(f'   {r["base"] + a:08X}-{r["base"] + b:08X} ({b - a})')
    open(os.path.join(out, 'verify.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(rep) + '\n')
    print('\n'.join(x for x in rep if not x.startswith('   ')))


# ---- the shared text (phase 1c) ---------------------------------------------------------------------------------------
TEXT_MAP = os.path.join(DATA, 'shared_text.json')
# the text families (tools/text/x5port.py S3_FAMILY): S3's shared ids end at 0x966 (field) / 0x985 (battle); the PD's
# bank of each family that holds its shared part
TEXT_FAMILIES = {'field': ('X5SAMPLE.BIN', 0x966, 'X5SAMPLE.BIN'), 'battle': ('X5BTL99.BIN', 0x985, 'X5BTL399.BIN')}


def textmap():
    """development: S3's shared ids -> the PD's, by aligning the strings of the two discs' family banks in order
    (difflib): equal strings and same-place strings map, S3-only ids get none (an empty string). Writes
    data/pd_standalone/shared_text.json as runs [S3 first id, count, PD first id] (ids only)"""
    x5lib = _x5lib()
    s3 = {n: x5lib.X5(d, n) for n, i, d in x5lib.iter_x5(x5lib.original('S3'))}
    pd = {n: x5lib.X5(d, n) for n, i, d in x5lib.iter_x5(x5lib.original('PD'))}
    out = {}
    for kind, (n3, end, npd) in TEXT_FAMILIES.items():
        a = [tuple(s) for s in s3[n3].strings[:end]]
        b = [tuple(s) for s in pd[npd].strings]
        runs, c = [], collections.Counter()
        for op, i1, i2, j1, j2 in difflib.SequenceMatcher(None, a, b, autojunk=False).get_opcodes():
            if op in ('equal', 'replace'):
                n = min(i2 - i1, j2 - j1)
                runs.append([i1, n, j1]); c[op] += n; c['S3 only'] += (i2 - i1) - n
            elif op == 'delete': c['S3 only'] += i2 - i1
            elif op == 'insert': c['PD only'] += j2 - j1
        out[kind] = dict(s3_bank=n3, pd_bank=npd, end=end, runs=runs, counts=dict(c))
        print(f'{kind}: {dict(c)}')
    json.dump(out, open(TEXT_MAP, 'w', encoding='utf-8', newline='\n'), indent=0)


def shared_strings(kind, pd_bank):
    """build time: the shared part (ids 0 .. the family's end) in S3's numbering from the PD's own family bank (an
    x5lib.X5 of PDJP's X5SAMPLE.BIN / X5BTL399.BIN): [codes] per id, [0] where S3's id has no PD counterpart"""
    t = json.load(open(TEXT_MAP))[kind]
    out = [[0] for _ in range(t['end'])]
    for i, n, j in t['runs'] + TEXT_OWN:
        for k in range(n): out[i + k] = list(pd_bank.strings[j + k])
    return out


# ids the PD Standalone keeps in the PD's own numbering, over the alignment (S3 id, count, PD id; 20 Nov 2026): 0x20A-0x228,
# class 0x6B's name (message 0x19F + class: Jane's "Innovandal", which S3 lacks: its 0x20A is scene 0's place name) and
# the PD's 30 scenes' names from 0x20B (the alignment had put its scenes 0-13 at S3's 0x20A-0x217 and left 14-29 out:
# S3's 0x218-0x234 are its own place names). The engine's C takes the PD's place-name base with it (banks.h
# BANK_PLACE_MSG 0x20B, set by banks_build.py's PD defines), as the PD's own X003 (0x06039BE6) and X032 have it
TEXT_OWN = [[0x20A, 0x229 - 0x20A, 0x20A]]


# 1ST's parts (S3 addresses; decomp/README.md, ENGINE_NOTES "The program, 1ST", classify_check's kept ranges)
FIRST_PARTS = [(0x06004000, 0x06004440, 'header, entry, SGL interrupt code'), (0x06004440, 0x06010160, 'SGL (C and assembly)'),
               (0x06010160, 0x06013224, 'game code'), (0x06013224, 0x060137BC, 'gouraud library'),
               (0x060137BC, 0x060153D8, 'game code'), (0x060153D8, 0x06016F6C, 'SGL assembly'),
               (0x06016F6C, 0x06017338, 'game code'), (0x06017338, 0x060192CC, 'sound library'),
               (0x060192CC, 0x06021362, 'CDC, GFS, compiler helpers, ZSYS'), (0x06021362, 0x06022570, 'data'),
               (0x06022570, 0x0602A000, 'work area (not in the file)')]
NUM_RE = r'(?<![\w.])0[xX](0?60[0-2][0-9A-Fa-f]{4})(?![\w.])'


def addrs(out_csv):
    """every address in 1ST's range (its file and work area up to 0x0602A000) a C source names (decomp/s3, its effect
    and scene C, the S1/S2/PD scene C, decomp/include; 1ST's own C left out), with its part of 1ST, the PD's shift there
    (0, -44 after 0x0601293C's change, -48 after the sound id map's group 0x18) and whether the S3-layout 1ST made
    from the PD holds S3's bytes there (8 bytes from it; the work area: not in the file)"""
    import re, glob, csv
    srcs = [p for p in glob.glob(os.path.join(ROOT, 'decomp', '**', '*.[ch]'), recursive=True)
            if not os.path.basename(p).startswith('1st')]
    named = collections.defaultdict(set)
    for p in srcs:
        t = open(p, encoding='utf-8', errors='replace').read()
        t = re.sub(r'/\*.*?\*/|//[^\n]*', ' ', t, flags=re.S)
        for m in re.finditer(NUM_RE, t):
            v = int(m.group(1), 16)
            if 0x06004000 <= v < 0x0602A000: named[v].add(os.path.relpath(p, ROOT).replace(os.sep, '/'))
    iso3, f3 = disc('S3')
    s3 = read(iso3, f3['1ST.BIN'])
    made = open(os.path.join(OUT, '1ST.BIN'), 'rb').read()
    r = json.load(open(RECIPES))['1ST.BIN']
    def shift(v):
        o = v - 0x06004000
        for a, p, n in r['segments']:
            if a <= o < a + n: return p - a
        return -48 if v >= 0x06022570 else None
    rows = []
    for v in sorted(named):
        part = next(n for lo, hi, n in FIRST_PARTS if lo <= v < hi)
        o = v - 0x06004000
        same = 'work area' if o >= len(s3) else 'yes' if s3[o:o + 8] == made[o:o + 8] else 'no'
        rows.append([f'0x{v:08X}', part, shift(v), same, len(named[v]), ' '.join(sorted(named[v])[:4])])
    with open(out_csv, 'w', encoding='utf-8', newline='') as f:
        w = csv.writer(f, lineterminator='\n')
        w.writerow(['address', 'part of 1ST', 'PD shift', 'S3 bytes in the PD-made 1ST', 'files', 'first files'])
        w.writerows(rows)
    c = collections.Counter((x[1], x[3]) for x in rows)
    print(f'{len(rows)} addresses -> {out_csv}')
    for (part, same), k in sorted(c.items()): print(f'  {part}: {k} ({same})')


def compare(a_dir, b_dir):
    """development: two builds of the same C, over S3's originals (A) and over the PD-made ones (B): per file the bytes
    that differ, inside the code a relinked module's manifest names (lo to its code's end, islands left out) or outside
    it (data)"""
    import glob
    man = {}
    for d in (a_dir, b_dir):
        p = os.path.join(d, 'manifest.json')
        if os.path.exists(p):
            for e in json.load(open(p)):
                if e.get('relinked'): man[e['module']] = e
    for p in sorted(glob.glob(os.path.join(a_dir, '*.BIN'))):
        n = os.path.basename(p); q = os.path.join(b_dir, n)
        if not os.path.exists(q): print(f'{n}: not in {b_dir}'); continue
        a, b = open(p, 'rb').read(), open(q, 'rb').read()
        e = man.get(n[:-4])
        base = e['base'] if e else 0x06004000 if n == '1ST.BIN' else 0
        code = lambda x: e and e['lo'] <= x < e['end'] and not any(s <= x < z for s, z in e['islands'])
        diff = [k for k in range(min(len(a), len(b))) if a[k] != b[k]]
        runs = []
        for k in diff:
            if runs and k - runs[-1][1] <= 8: runs[-1][1] = k + 1
            else: runs.append([k, k + 1])
        print(f'{n}: {len(diff)} bytes differ ({sum(1 for k in diff if code(base + k))} in the code), {len(runs)} runs'
              + (': ' + ' '.join(f'{base + x:08X}+{y - x}' for x, y in runs[:8]) + (' ...' if len(runs) > 8 else '') if runs else ''))


# The Definitive's PD content (bank 3 on S3's engine, 22 Nov 2026): S3's own X033 and X031 stay as they are (bank 0 must not
# change), the PD bank reads the PD's character tables through its swap list (SCENARIO_BANKS 3.2, as S1's and S2's X033):
# S3's module with the PD's tables written in. The tables start at the class rows (X033 file offset 0x1030 = 0x06079030,
# X031's copy 0x3C earlier) and run to the file's end (class rows, -1, the start rows, -1, result blocks); everything before is
# S3's code and the other data, so the module is S3's file with the base file's bytes from there on. `base` is the file
# `make` made (CHOICES gives Jane's rows into S3's room; the file stays S3's size).
BANK_TABLES = {'X033.BIN': 0x1030, 'X031.BIN': 0x1030 - 0x3C}


def bank_tables(name, s3, base, single_weapon=0, pd_x002=None):
    """the PD bank's build of NAME. single_weapon (3 Dec 2026): the Single Weapon seed (the build's SINGLE_WEAPON value, 0 off) with
    the PD disc's X002 bytes: the start rows get the same kit the PD Standalone's module does (hybrid.start_kit), the PD's item rows"""
    at = BANK_TABLES[name]
    if len(s3) != len(base): raise ValueError(f'{name}: {len(s3)} bytes against {len(base)}')
    r = s3[:at] + base[at:]
    if single_weapon:
        if pd_x002 is None: raise ValueError(f'{name}: Single Weapon needs the PD X002')
        sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'builder'))
        import single_weapon as sw
        r = bytearray(r)
        sw.apply_to_bank_module(name, r, single_weapon, pd_x002)
        r = bytes(r)
    return r


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('step', choices=['make', 'derive', 'verify', 'addrs', 'textmap', 'compare', 'own', 'banktables'])
    ap.add_argument('files', nargs='*')
    ap.add_argument('--out', default=OUT)
    ap.add_argument('--single-weapon', type=int, default=0, help='banktables: the Single Weapon seed (the PD bank start kit)')
    a = ap.parse_args()
    if a.step == 'compare': return compare(*a.files)
    if a.step == 'own':                      # default out: Work/pdstand/own
        return own([f.upper() if f.upper().endswith('.BIN') else f.upper() + '.BIN' for f in a.files] or list(OWN),
                   a.out if a.out != OUT else os.path.join(WORK, 'pdstand', 'own'),
                   includes=[os.path.join(WORK, 'banks', 'layer')])
    names = [f.upper() if f.upper().endswith('.BIN') else f.upper() + '.BIN' for f in a.files] or FILES
    if a.step == 'derive': derive(names)
    elif a.step == 'addrs': addrs(os.path.join(ROOT, 'docs', 'pd_standalone_1st_addrs.csv'))
    elif a.step == 'textmap': textmap()
    elif a.step == 'make': make(names, a.out)
    elif a.step == 'banktables':             # --out: the folder `make` wrote; writes <name>.pdbank beside it
        for n in (a.files and names or list(BANK_TABLES)):
            s3 = open(os.path.join(WORK, 'S3', n), 'rb').read()
            r = bank_tables(n, s3, open(os.path.join(a.out, n), 'rb').read(), a.single_weapon,
                            open(os.path.join(WORK, 'PD', 'X002.BIN'), 'rb').read() if a.single_weapon else None)
            open(os.path.join(a.out, n + '.pdbank'), 'wb').write(r)
            print(f'{n}.pdbank: {len(r)} bytes, {sum(x != y for x, y in zip(r, s3))} differ from S3\'s')
    else: verify(names, a.out)


if __name__ == '__main__':
    main()
