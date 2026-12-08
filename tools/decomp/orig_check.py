"""The "all from C" check (8 Dec 2026, dcp9; whole-disc-in-C plan, phase P9): the ORIGINAL CODE a built image still carries.

    python -I tools/decomp/orig_check.py IMAGE.cue [--allow FILE] [--csv OUT.csv] [--list] [--fail-stale]
                                        [--cover cover.txt] [--tmp DIR]

IMAGE.cue is a builder image with its record beside it (NAME.sf3sync.json, build.files: for every file the build made,
its stage, layout (relinked / packed / linked / driver), build output and map) and the build's work folder (the record's
banks folder). Reads the image and the player's discs at run time; nothing from a disc is stored anywhere.

What counts as original code: bytes of a code file that run (or could run) as the disc has them, not made by our compiler.
Per shipped file, from the build's own records, best first:
  - relinked file (relink.py / relink_modules.py map): the header before the first function, the data islands between
    functions, the tail after the code. The module maps say which islands are "original code" (CODE-RECORDED: hand-kept
    assembly); the others are data, but see CODE-SUSPECT below.
  - packed file (hybrid report FILE.txt): every function slot the report says "kept original (no place)" (CODE-KEPT),
    and every register code piece no slot covers (CODE-NOT-IN-C).
  - files the build did not make (X004, IP.BIN, SOUND.ENV unless the driver is built, EFFECT.BIN blocks the build did not
    rebuild): the file's code as the discs have it (CODE-NOT-REBUILT).
  - linked / driver files (new C: the layer, the bestiary, the campaign select, the sound driver): none.
The register (Work/decomp_build/<D>/classify, the 11 Nov code/data decisions with their evidence) says which bytes of a
kept range are code, data, or jump stubs (the tool's own trampolines, not counted). Two checks on top of the records:
  - CODE-SUSPECT: a data island that covers THRESH bytes or more of a register code piece the traces ran (the "false CKEEP"
    signature: a number in the C taken for a data address ends a function slot inside its code; dcp3 removed 4,052 B of it).
    Real literal pools are shorter (the measured sizes are printed with --list).
  - CODE-SAME-AS-DISC: a run of XCHK bytes or more in a register code piece that is byte-identical to the player's disc and
    that no record above explains. A small function can compile to the same instructions, so shorter runs are not flagged.

Every piece must be covered by an entry of the allow list (tools/decomp/orig_check_allow.json: file, range, kind, reason, what
it waits on). The exit status is 1 when a piece is not allowed. An allow entry that matches nothing is STALE (printed; with
--fail-stale also an error): the thing it waited on is done, delete it. Addresses are memory addresses for the engine files and
scene files, file offsets for EFFECT.BIN, SOUND.ENV and IP.BIN. One line for the run summary:
"original code: N bytes in M files, all allowed".
"""
import os, re, sys, json, csv, struct, hashlib, argparse, collections, subprocess
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
for p in (os.path.join(ROOT, 'tools', 'disc'), os.path.join(ROOT, 'tools', 'text'), os.path.join(ROOT, 'emu'), HERE):
    if p not in sys.path: sys.path.insert(0, p)
from paths import WORK

ALLOW = os.path.join(HERE, 'orig_check_allow.json')
THRESH = 64          # a data island's piece of confirmed register code from here up is a suspected false CKEEP (see the docstring)
XCHK = 256           # a byte-identical run in register code no record explains, from here up
SCENE_BASE = 0x0605E000
EFFECT_SLOT = 0x8000
EFFECT_BASE_NAME = 'EFFECT.BIN'
DRIVER_CODE = (0x1000, 0x6255)
RUN_RE = re.compile(r'(\d+) of (\d+) instructions run')


class Seg:
    __slots__ = ('a', 'b', 'dec', 'inc', 'cls', 'ev')

    def __init__(self, r):
        self.a, self.b, self.dec, self.inc, self.cls, self.ev = int(r[0], 16), int(r[1], 16), r[2], r[3], r[4], r[5]

    def ran(self):
        m = RUN_RE.search(self.ev or '')
        return int(m.group(1)) if m else 0


class Reg:
    """the register's segments of one file, by address"""
    base = 0

    def __init__(self, rows):
        self.segs = sorted((Seg(r) for r in rows), key=lambda s: s.a)
        self.starts = [s.a for s in self.segs]

    def pieces(self, a, b):
        """[(lo, hi, Seg or None)] covering [a, b)"""
        import bisect
        out, pos = [], a
        i = max(0, bisect.bisect_right(self.starts, a) - 1)
        while pos < b:
            while i < len(self.segs) and self.segs[i].b <= pos: i += 1
            if i >= len(self.segs) or self.segs[i].a >= b:
                out.append((pos, b, None)); break
            s = self.segs[i]
            if s.a > pos:
                out.append((pos, s.a, None)); pos = s.a
            e = min(b, s.b)
            out.append((pos, e, s)); pos = e
        return out


class Piece:
    def __init__(self, file, lo, hi, size, kind, why, area):
        self.file, self.lo, self.hi, self.size, self.kind, self.why, self.area = file, lo, hi, size, kind, why, area
        self.allow = None

    def row(self):
        return [self.area, self.file, f'{self.lo:08X}', f'{self.hi:08X}', self.size, self.kind, self.why,
                (self.allow or {}).get('reason', ''), (self.allow or {}).get('waits', '')]


# ---------------------------------------------------------------- the maps and reports

def parse_module_map(path):
    """{lo, hi, islands: [(a, b, 'data' | 'code')]} of a relink_modules map"""
    t = open(path, encoding='utf-8', errors='replace').read().splitlines()
    isl = []
    for ln in t[:3]:
        if ln.startswith('islands: '):
            for tok in re.split(r', (?=[0-9A-F]{8}-[0-9A-F]{8} )', ln[len('islands: '):]):
                m = re.match(r'([0-9A-F]{8})-([0-9A-F]{8}) (data|original code)', tok.strip())
                if m: isl.append((int(m.group(1), 16), int(m.group(2), 16), 'data' if m.group(3) == 'data' else 'code'))
    return isl


def parse_scene_map(path):
    """{start, region, islands, grown} of a relink.py map (first line)"""
    t = open(path, encoding='utf-8', errors='replace').read().splitlines()
    h = t[0]
    m = re.search(r'linked (?:\([^)]*\) )?from ([0-9A-F]{8}), (\d+) of (\d+) bytes', h)
    if not m: return None
    isl = []
    mi = re.search(r'islands ([^;]*?)(?:;|$)', h)
    if mi:
        for tok in mi.group(1).split(', '):
            mm = re.match(r'([0-9A-F]{8})-([0-9A-F]{8})', tok.strip())
            if mm: isl.append((int(mm.group(1), 16), int(mm.group(2), 16)))
    return dict(start=int(m.group(1), 16), region=int(m.group(3)), islands=isl, grown=any(l.startswith('grown:') for l in t))


SLOT_RE = re.compile(r'^([0-9A-F]{8})\s+slot\s+(\d+)\s+C\s+(\d+)\s+(\S+)(.*)$', re.M)


def parse_report(path):
    """the slots of a hybrid report: [(addr, slot size, C size, kept original?)]"""
    if not os.path.isfile(path): return None
    return [(int(m.group(1), 16), int(m.group(2)), int(m.group(3)), 'kept original' in m.group(5))
            for m in SLOT_RE.finditer(open(path, encoding='utf-8', errors='replace').read())]


def subtract(a, b, cuts):
    """[a, b) without the ranges in CUTS"""
    out, pos = [], a
    for ca, cb in sorted(cuts):
        if cb <= pos or ca >= b: continue
        if ca > pos: out.append((pos, ca))
        pos = max(pos, cb)
    if pos < b: out.append((pos, b))
    return out


# ---------------------------------------------------------------- classifying one file's kept ranges

def classify(file, area, reg, kept, ship, orig, slots=None, note=''):
    """kept: [(a, b, ctx)], ctx header | tail | island:data | island:code | slot-kept | outside; ship / orig: the shipped and
    the disc's bytes of the file (base = SCENE_BASE or module base: BASE below), or None -> [Piece]"""
    out = []
    base = reg.base
    slot_at = sorted(s[0] for s in slots) if slots else []
    for a, b, ctx in kept:
        if b <= a: continue
        for pa, pb, seg in reg.pieces(a, b):
            if seg is None:
                if ctx in ('island:code', 'slot-kept'):
                    out.append(Piece(file, pa, pb, pb - pa, 'CODE-RECORDED' if ctx == 'island:code' else 'CODE-KEPT',
                                     'kept original by the build (no register entry for it)', area))
                continue
            if seg.dec == 'data' and seg.cls in ('unreferenced', 'code-only evidence') and ctx != 'slot-kept' and pb - pa >= 8                     and ship is not None and shaped(ship[pa - base:pb - base]):
                out.append(Piece(file, pa, pb, pb - pa, 'CODE-HIDDEN', f'bytes kept as data ({seg.cls}) that have the shape of a function '
                                 '(push PR ... rts, or ending in rts)', area))
                continue
            if seg.dec == 'stubs' or (seg.dec == 'data' and seg.cls != 'conflict'):
                continue
            if seg.cls == 'conflict':
                same = ship is None or orig is None or ship[pa - base:pb - base] == orig[pa - base:pb - base]
                chunk = ship[pa - base:pb - base] if ship is not None else b''
                txt = bool(chunk) and sum(1 for x in chunk if 32 <= x < 127) >= 0.85 * len(chunk) or                     (0 < len(chunk) <= 20 and all(32 <= x < 127 or x == 0 for x in chunk) and any(32 <= x < 127 for x in chunk))
                if same and pb - pa >= 4 and not txt:           # (text the register took for code is data)
                    out.append(Piece(file, pa, pb, pb - pa, 'CODE-IN-DATA', 'the register could not tell code from data here; '
                                     'the shipped bytes are the disc\'s', area))
                continue
            # a register code piece
            if ctx == 'island:code':
                out.append(Piece(file, pa, pb, pb - pa, 'CODE-RECORDED', 'an island the map says is original code that stays', area))
            elif ctx == 'slot-kept':
                out.append(Piece(file, pa, pb, pb - pa, 'CODE-KEPT', 'the packed build kept this function original (its C found no place)', area))
            elif ctx == 'outside':
                if any(seg.a <= s < seg.b for s in slot_at): continue      # a slot's own function: the C replaced it
                out.append(Piece(file, pa, pb, pb - pa, 'CODE-NOT-IN-C', 'register code no slot of the packed build covers', area))
            elif ctx in ('header', 'tail'):
                out.append(Piece(file, pa, pb, pb - pa, 'CODE-' + ctx.upper(), 'register code in the file\'s ' + ctx + ' (kept as it is)', area))
            else:                                            # island:data
                if slots is not None and not seg.inc and not any(seg.a <= s < seg.b for s in slot_at):
                    out.append(Piece(file, pa, pb, pb - pa, 'CODE-NOT-IN-C', 'register code in a data island that no C slot covers', area))
                elif pb - pa >= THRESH and seg.cls == 'confirmed code' and seg.ran() > 0:
                    out.append(Piece(file, pa, pb, pb - pa, 'CODE-SUSPECT', f'a data island over {pb - pa} bytes of code the traces ran '
                                     f'({seg.ev}); a false CKEEP?', area))
    return out


def shaped(data):
    """the bytes look like a function: a push of PR (4F22) with an rts (000B) within 200 bytes after it, or ending with rts and its
    delay slot (a leaf function)"""
    n = len(data) // 2
    if n < 4: return False
    w = struct.unpack('>%dH' % n, data[:n * 2])
    rts = [i for i, x in enumerate(w) if x == 0x000B]
    if any(any(i < j <= i + 100 for j in rts) for i, x in enumerate(w) if x == 0x4F22): return True
    return w[-2] == 0x000B


class Cov:
    """the pieces a file got, to leave the byte-compare cross-check out of them"""
    def __init__(self, pieces): self.r = sorted((p.lo, p.hi) for p in pieces)

    def covers(self, a, b):
        return any(x < b and a < y for x, y in self.r)


def same_runs(file, area, reg, ship, orig, pieces, slots=None):
    """CODE-SAME-AS-DISC: register code with a XCHK-byte run equal to the disc and no record piece, not inside a C slot"""
    if ship is None or orig is None: return []
    cov, out = Cov(pieces), []
    slot_r = [(s[0], s[0] + s[1]) for s in (slots or [])]
    base = reg.base
    for seg in reg.segs:
        if seg.dec != 'code' or seg.cls == 'conflict' or seg.b - seg.a < XCHK: continue
        a, b = seg.a - base, min(seg.b - base, len(ship), len(orig))
        i = a
        while i < b:
            if ship[i] != orig[i]: i += 1; continue
            j = i
            while j < b and ship[j] == orig[j]: j += 1
            if j - i >= XCHK and len(set(ship[i:j])) > 2 and not cov.covers(i + base, j + base) \
                    and not any(x < j + base and i + base < y for x, y in slot_r):
                out.append(Piece(file, i + base, j + base, j - i, 'CODE-SAME-AS-DISC',
                                 'a run equal to the disc in code, which no record explains', area))
            i = j
    return out


# ---------------------------------------------------------------- the image

class Image:
    def __init__(self, cue):
        import build_disc, x5lib
        self.cue = cue
        tr = build_disc.parse_cue(cue)
        self.iso, ents = x5lib.disc_files(tr[0]['file'])
        self.ents = {e['name'].split(';')[0]: e for e in ents}

    def read(self, name):
        e = self.ents.get(name)
        return self.iso.read(e['lba'], e['size']) if e else None

    def system_area(self):
        return self.iso.read(0, 0x8000)


def load_registers():
    mods = json.load(open(os.path.join(WORK, 'decomp_build', 'S3', 'classify', 'register_modules.json')))
    out = {}
    for n, v in mods.items():
        r = Reg(v['segments'])
        out[('mod', n)] = r
    return out


_scene_reg = {}


def scene_reg(disc, name):
    if disc not in _scene_reg:
        p = os.path.join(WORK, 'decomp_build', disc, 'scenes', 'classify', 'register.json')
        _scene_reg[disc] = json.load(open(p)) if os.path.isfile(p) else {}
    v = _scene_reg[disc].get(name)
    return Reg(v['segments']) if v else None


def disc_of(stage):
    for d in ('S1', 'S2', 'PD'):
        if f'/{d}' in '/' + stage + '/' or stage.endswith('/' + d): return d
    return 'S3'


def original_bytes(area_disc, name, module):
    if module: p = os.path.join(WORK, 'S3', name)
    elif area_disc == 'S3': p = os.path.join(WORK, 'S3', 'scenes', name)
    else: p = os.path.join(WORK, 'decomp_build', area_disc, 'originals', name)
    return open(p, 'rb').read() if os.path.isfile(p) else None


# ---------------------------------------------------------------- the check

def effect_cover(tmp, cover=None):
    """{block: {kind: bytes}} of effects.py cover (run into TMP when no COVER file is given; cached there)"""
    if not cover:
        cover = os.path.join(tmp, 'effect', 'cover.txt')
        if not os.path.isfile(cover):
            os.makedirs(os.path.join(tmp, 'effect'), exist_ok=True)
            env = dict(os.environ, EFFECT_OUT=os.path.join(tmp, 'effect'), PYTHONIOENCODING='utf-8')
            r = subprocess.run([sys.executable, '-I', os.path.join(HERE, 'effects.py'), 'cover'], env=env, capture_output=True, text=True)
            if r.returncode or not os.path.isfile(cover): sys.exit('effects.py cover failed: ' + (r.stdout + r.stderr)[-400:])
    out = {}
    for ln in open(cover, encoding='utf-8'):
        m = re.match(r'E(\d\d)\s+lib\s+(\d+)\s+(\d+)\s+own\s+(\d+)\s+(\d+)\s+rt\s+(\d+)\s+(\d+)\s+dead\s+(\d+)\s+(\d+)\s+kept\s+(\d+)\s+(\d+)\s+none\s+(\d+)\s+(\d+)', ln)
        if m:
            g = [int(x) for x in m.groups()]
            out[g[0]] = dict(lib=g[2], own=g[4], rt=g[6], dead=g[8], kept=g[10], none=g[12])
    return out


def driver_code_bytes():
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'drv68k'))
    import drvdata
    lo, hi = DRIVER_CODE
    tables = sum(min(a + n, hi) - a for _, a, n, *_ in drvdata.ITEMS if lo <= a < hi)
    return hi - lo - tables


def check(cue, tmp, cover=None, log=print):
    rec_path = os.path.splitext(cue)[0] + '.sf3sync.json'
    if not os.path.isfile(rec_path): sys.exit(f'{rec_path}: no build record (the image is not one the builder or a nightly step wrote)')
    rec = json.load(open(rec_path, encoding='utf-8'))
    build = rec.get('build') or {}
    files = build.get('files')
    if not files: sys.exit(f'{rec_path}: the record has no build.files (a single-scenario recipe records only the commit)')
    banks = build.get('banks')
    rel = build.get('banks_rel')
    if rel and os.path.isdir(os.path.join(os.path.dirname(os.path.abspath(cue)), rel)):
        banks = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(cue)), rel))
    if not banks or not os.path.isdir(banks): sys.exit(f'the build work folder {banks} is gone (the records point into it)')
    img = Image(cue)
    regs = load_registers()
    pieces, notes, nfiles = [], [], 0
    mf_cache = {}

    def manifest(stage_dir):
        if stage_dir not in mf_cache:
            p = os.path.join(stage_dir, 'manifest.json')
            mf_cache[stage_dir] = {m['module'] + '.BIN': m for m in json.load(open(p))} if os.path.isfile(p) else {}
        return mf_cache[stage_dir]

    seen_code = set()
    for key, r in sorted(files.items()):
        lay = r.get('layout')
        stage = r.get('stage', '')
        bpath = os.path.join(banks, r['build'].replace('/', os.sep)) if r.get('build') else None
        name = os.path.basename(r['build']) if r.get('build') else os.path.basename(key)
        ship = img.read(key)
        if ship is None:
            notes.append(f'{key}: in the record but not in the image'); continue
        if lay in ('linked', 'driver'):
            continue                                              # new C files: no original code
        if key == 'EFFECT.BIN': continue                          # below
        if key == 'SOUND.ENV': continue
        nfiles += 1
        seen_code.add(key)
        if lay == 'relinked' and r.get('map'):
            mp = os.path.join(banks, r['map'].replace('/', os.sep))
            is_mod = name == '1ST.BIN' or re.fullmatch(r'X0\d\d\.BIN', name) is not None
            if is_mod:
                man = manifest(os.path.dirname(bpath)).get(name)
                if not man: notes.append(f'{key}: no manifest entry for {name} in {os.path.dirname(bpath)}'); continue
                reg = regs.get(('mod', name))
                if reg is None: notes.append(f'{key}: no register'); continue
                reg.base = man['base']
                isl = parse_module_map(mp)
                kept = [(man['base'], man['lo'], 'header')] + [(a, b, 'island:' + k) for a, b, k in isl] + \
                       [(man['hi'], man['base'] + man['size'], 'tail')]
                orig = original_bytes('S3', name, True)
                area = '1ST' if name == '1ST.BIN' else 'engine module'
                ps = classify(key, area, reg, kept, ship, orig)
                ps += same_runs(key, area, reg, ship, orig, ps)
            else:
                disc = disc_of(stage)
                reg = scene_reg(disc, name)
                sm = parse_scene_map(mp)
                if not sm: notes.append(f'{key}: unreadable map'); continue
                end = SCENE_BASE + len(ship)
                if reg is None:
                    n = sm['start'] - SCENE_BASE + sum(y - x for x, y in sm['islands']) + max(0, end - sm['start'] - sm['region'])
                    pieces.append(Piece(key, SCENE_BASE, end, n, 'CODE-NO-REGISTER', f'{disc} {name} has no code/data register entry: the {n} bytes the '
                                        'relink keeps (header, islands, tail) cannot be told apart', f'scene {disc}'))
                    continue
                reg.base = SCENE_BASE
                kept = [(SCENE_BASE, sm['start'], 'header')] + [(a, b, 'island:data') for a, b in sm['islands']] + \
                       [(sm['start'] + sm['region'], max(end, sm['start'] + sm['region']), 'tail')]
                orig = original_bytes(disc, name, False)
                slots = parse_report(os.path.join(os.path.dirname(os.path.dirname(bpath)), name + '.txt')) or \
                        parse_report(os.path.join(os.path.dirname(bpath), name + '.txt'))
                area = f'scene {disc}'
                ps = classify(key, area, reg, kept, ship, orig, slots)
                ps += same_runs(key, area, reg, ship, orig, ps, slots)
            pieces += ps
        elif lay == 'packed':
            disc = disc_of(stage)
            reg = scene_reg(disc, name)
            if reg is None:
                pieces.append(Piece(key, SCENE_BASE, SCENE_BASE + len(ship), len(ship), 'CODE-NO-REGISTER', f'{disc} {name} has no register entry (packed file)', f'scene {disc}'))
                continue
            reg.base = SCENE_BASE
            slots = parse_report(bpath + '.txt')
            if slots is None: notes.append(f'{key}: no report {bpath}.txt'); continue
            end = SCENE_BASE + len(ship)
            cuts = [(a, a + n) for a, n, c, k in slots if not k]
            kept = [(a, a + n, 'slot-kept') for a, n, c, k in slots if k]
            kept += [(a, b, 'outside') for a, b in subtract(SCENE_BASE, end, cuts + [(a, a + n) for a, n, c, k in slots if k])]
            orig = original_bytes(disc, name, False)
            area = f'scene {disc}'
            ps = classify(key, area, reg, kept, ship, orig, slots)
            ps += same_runs(key, area, reg, ship, orig, ps, slots)
            pieces += ps
        else:
            notes.append(f'{key}: layout {lay} not understood')
    # EFFECT.BIN
    e = img.read('EFFECT.BIN')
    oe = original_bytes('S3', 'EFFECT.BIN', True)
    if e is not None and oe is not None:
        nfiles += 1
        cov = effect_cover(tmp, cover)
        rebuilt = []
        for b in range(len(e) // EFFECT_SLOT):
            blk, ob = e[b * EFFECT_SLOT:(b + 1) * EFFECT_SLOT], oe[b * EFFECT_SLOT:(b + 1) * EFFECT_SLOT]
            c = cov.get(b)
            if not c: notes.append(f'EFFECT.BIN block {b}: no cover line'); continue
            if blk == ob:
                n = sum(c.values())
                pieces.append(Piece('EFFECT.BIN', b * EFFECT_SLOT, (b + 1) * EFFECT_SLOT, n, 'CODE-NOT-REBUILT',
                                    f'block {b} is the disc\'s bytes (lib {c["lib"]}, own {c["own"]}, rt {c["rt"]}, dead {c["dead"]}, kept {c["kept"]}, none {c["none"]})', 'EFFECT.BIN'))
            else:
                rebuilt.append(b)
                for k, why in (('dead', 'dead code the C leaves out (soft float)'), ('kept', 'library copy kept original'), ('none', 'function with no C')):
                    if c[k]:
                        pieces.append(Piece('EFFECT.BIN', b * EFFECT_SLOT, (b + 1) * EFFECT_SLOT, c[k], 'CODE-NO-C' if k != 'kept' else 'CODE-KEPT',
                                            f'block {b} (rebuilt from C): {why}', 'EFFECT.BIN'))
        notes.append(f'EFFECT.BIN: {len(rebuilt)} of {len(e) // EFFECT_SLOT} blocks rebuilt from C ({" ".join("E%02d" % b for b in rebuilt) or "none"})')
    # SOUND.ENV
    if 'SOUND.ENV' in files and files['SOUND.ENV'].get('layout') == 'driver':
        notes.append('SOUND.ENV: the 68K driver built from C')
    elif 'SOUND.ENV' in img.ents:
        nfiles += 1
        pieces.append(Piece('SOUND.ENV', DRIVER_CODE[0], DRIVER_CODE[1], driver_code_bytes(), 'CODE-NOT-REBUILT',
                            'the 68K sound driver is the disc\'s bytes (C exists: decomp/drv68k)', 'SOUND.ENV'))
    # IP.BIN
    sysarea = img.system_area()
    nfiles += 1
    pieces.append(Piece('IP.BIN', 0, 0x8000, sum(1 for x in sysarea if x), 'CODE-NOT-REBUILT',
                        'the system area (Sega header, security code, initial program) as on the disc', 'system area'))
    # code files the build did not make (a directory alias of a file already seen has the same sectors)
    done_lba = {img.ents[k]['lba'] for k in seen_code if k in img.ents}
    for name in sorted((n for n in img.ents if re.fullmatch(r'(S[12]/)?X0\d\d\.BIN', n)), key=lambda n: (n.count('/'), n)):
        if name in files or img.ents[name]['lba'] in done_lba: continue
        done_lba.add(img.ents[name]['lba'])
        base = name.split('/')[-1]
        d = img.read(name)
        orig = original_bytes('S3', base, True)
        nfiles += 1
        if base == 'X004.BIN':
            if orig is not None and d == orig:
                pieces.append(Piece(name, 0, len(d), len(d), 'CODE-NOT-REBUILT', 'X004: a module no scene loads (the disc file; the bestiary overlay replaces it when HQ_BESTIARY is on)', 'engine module (dead)'))
            else:
                pieces.append(Piece(name, 0, len(d), len(d), 'CODE-UNEXPLAINED', 'X004 differs from the disc and has no record', 'engine module (dead)'))
            continue
        # no record entry: the build's relinked module of that name, if there is one (noted)
        found = None
        for st in ('new_opt/relinked', 'new/modules', 'new_opt/modules'):
            sd = os.path.join(banks, st.replace('/', os.sep))
            if os.path.isfile(os.path.join(sd, base + '.map')) and manifest(sd).get(base):
                found = sd; break
        reg = regs.get(('mod', base))
        if not found or reg is None:
            pieces.append(Piece(name, 0, len(d), len(d), 'CODE-UNEXPLAINED', 'a module file with no record entry and no build of that name', 'engine module'))
            continue
        man = manifest(found)[base]
        reg.base = man['base']
        kept = [(man['base'], man['lo'], 'header')] + [(a, b, 'island:' + k) for a, b, k in parse_module_map(os.path.join(found, base + '.map'))] +                [(man['hi'], man['base'] + man['size'], 'tail')]
        notes.append(f'{name}: no record entry; read through the map of {os.path.relpath(found, banks)}/{base}')
        ps = classify(name, 'engine module', reg, kept, d, original_bytes('S3', base, True))
        pieces += ps + same_runs(name, 'engine module', reg, d, original_bytes('S3', base, True), ps)
    return pieces, notes, nfiles, rec


def load_allow(path):
    j = json.load(open(path, encoding='utf-8'))
    return j['entries'] if isinstance(j, dict) else j


def apply_allow(pieces, entries, template=None):
    """sets Piece.allow; returns (pieces no entry allows, entries that matched nothing and are not declared, declared entries
    that matched nothing). An entry: file (a regular expression, whole name or its last part), kind ('A|B' or empty), lo, hi
    (hex; a piece inside), size (optional list of exact piece sizes), reason, waits; 'optional': true for an entry only some builds need (never reported stale), 'in': the templates whose images must match it (stale is reported only there; default every template), 'declared': true with 'bytes' for code the
    tool cannot see (the register calls it data) but that is known to stay"""
    hit = [0] * len(entries)
    bad = []
    for p in pieces:
        base = p.file.split('/')[-1]
        for i, e in enumerate(entries):
            if not (re.fullmatch(e['file'], p.file) or re.fullmatch(e['file'], base)): continue
            if e.get('kind') and p.kind not in e['kind'].split('|'): continue
            if e.get('size') and p.size not in e['size']: continue
            if p.lo >= int(e['lo'], 16) and p.hi <= int(e['hi'], 16):
                p.allow = e; hit[i] += 1
                break
        if p.allow is None: bad.append(p)
    stale = [e for i, e in enumerate(entries) if not hit[i] and not e.get('declared') and not e.get('optional') and (not e.get('in') or template in e['in'])]
    declared = [e for i, e in enumerate(entries) if e.get('declared')]
    return bad, stale, declared


def summary(pieces, nfiles, bad, stale, declared=()):
    tot = sum(p.size for p in pieces)
    nf = len({p.file for p in pieces})
    s = f'original code: {tot} bytes in {nf} files'
    if not bad: s += ', all allowed'
    else: s += f', {sum(p.size for p in bad)} bytes in {len({p.file for p in bad})} files NOT allowed'
    if declared: s += f' (+ {sum(e["bytes"] for e in declared)} bytes declared in {len(declared)} allow entries: code the tool cannot see)'
    if stale: s += f' ({len(stale)} stale allow entries)'
    return s


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('cue')
    ap.add_argument('--allow', default=ALLOW)
    ap.add_argument('--csv')
    ap.add_argument('--list', action='store_true', help='every piece, then the island size histogram')
    ap.add_argument('--fail-stale', action='store_true')
    ap.add_argument('--cover', help='an effects.py cover.txt (default: run it into --tmp)')
    ap.add_argument('--tmp', default=os.path.join(os.environ.get('TEMP', '.'), 'orig_check'))
    a = ap.parse_args(argv)
    os.makedirs(a.tmp, exist_ok=True)
    pieces, notes, nfiles, rec = check(os.path.abspath(a.cue), a.tmp, a.cover)
    entries = load_allow(a.allow)
    bad, stale, declared = apply_allow(pieces, entries, rec.get('template'))
    area = collections.defaultdict(lambda: collections.Counter())
    for p in pieces: area[p.area][p.kind] += p.size
    print(f'{os.path.basename(a.cue)}: template {rec.get("template")}, built {rec.get("built")}, {nfiles} code files checked')
    for ar, c in sorted(area.items()):
        print(f'  {ar:22s} {sum(c.values()):9d} B  ' + ', '.join(f'{k} {v}' for k, v in sorted(c.items())))
    for n in notes: print('  note:', n)
    if a.list:
        for p in sorted(pieces, key=lambda p: (p.area, p.file, p.lo)): print('  ', *p.row())
    if a.csv:
        with open(a.csv, 'w', newline='', encoding='utf-8') as f:
            w = csv.writer(f)
            w.writerow(['area', 'file', 'start', 'end', 'size', 'kind', 'why', 'allowed_reason', 'waits_on'])
            for p in sorted(pieces, key=lambda p: (p.area, p.file, p.lo)): w.writerow(p.row())
    for p in bad:
        print(f'NOT ALLOWED: {p.file} {p.lo:08X}-{p.hi:08X} {p.size} B {p.kind}: {p.why}')
    for e in stale:
        print(f'STALE allow entry: {e["file"]} {e["lo"]}-{e["hi"]} {e.get("kind", "")}: {e["reason"][:80]} (waits on {e.get("waits")})')
    print(summary(pieces, nfiles, bad, stale, declared))
    return 1 if bad or (stale and a.fail_stale) else 0


if __name__ == '__main__':
    sys.exit(main())
