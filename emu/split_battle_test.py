"""Split battles: the continuation record (decomp/s3/splitbtl.c, OPT_SPLIT_BATTLE; docs/SYNC_BATTLES.md "The continuation
record"), measured and tested on real battle states.

    python -I emu/split_battle_test.py NAME CUE S0.state SA.state [--var ADDR:LEN ...] [--frames 900] [--no-play]

S0: the same battle just after its set-up (deployed, round 1; what a fresh entry gives, "the baseline"); SA: the battle
part-way through. Both states of one cue (a disc image). The record code is built here (the same compiler flags as
tools/decomp/hybrid.py, linked at a scratch address) and run in sh2emu (emu/beetle.py: the state's RAM), not written into
a module.

1. Capture: split_capture on SA (the record's size and its parts; decoded again here by an independent reader).
2. The cut and the return, in place: the battle's memory is put back to the fresh set-up's, as the other battle and the
   fresh deployment leave it (the whole monster table and every present character's battle bytes from S0, the turn
   order, round, fronts, camera, scene-local flags, system flags, joining list and the file variables from S0), then
   split_apply lays the record over it. Every byte of the unit tables must then equal SA's (a byte of a record that the
   record lacks shows here), and the other fields the record keeps.
3. The battle goes on from there (the core, --frames frames, the battle played as the AI plays it: lockstep's auto input,
   the force AI-led, --counter-rng's generator): the original continuing (SA as it is) and the resumed one (SA with the
   restored memory written in) must show the same logic memory (units, game state, flags) every frame. A control with
   the cut and no apply must differ (the test sees a missing record).

SYNTHETIC in what it stands in for: the "other battle" is S0's memory, and the restore is in place (the map objects,
camera rig and sprites are not rebuilt: that is the engine's own resume path, x007_map_return under flag 0x109)."""
import os, sys, struct, argparse, subprocess, hashlib, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import paths                                                       # noqa: E402
from beetle import load                                            # noqa: E402

ROOT = paths.ROOT
TC = paths.CROSS
CFLAGS = ['-Os', '-m2', '-mb', '-ffreestanding', '-fno-builtin', '-nostdlib', '-fomit-frame-pointer', '-fno-pic',
          '-fno-tree-loop-distribute-patterns', '-fno-ipa-icf', '-Wall', '-Wno-unused-function', '-fno-strict-aliasing',
          '-fwrapv', '-mtas']
BLOB_AT, REC_AT, VAR_AT = 0x0020C000, 0x0020D000, 0x0020F000     # sh2emu's work RAM-L (SAVES_AND_CAPACITY: free from 0x0020B400), checked empty in the state
CHARS, MONS, GSP, FLAGS, JOIN = 0x06033BE0, 0x060312A0, 0x0602A054, 0x06030FA0, 0x060C8000
D = [0x01, 0x45, 0x47, 0x74, 0x75, 0x76, 0x77, 0x7C, 0x7D, 0x7E, 0x80, 0x81, 0x82, 0x83, 0x84, 0x96, 0x97, 0x98, 0x99,
     0x9A] + list(range(0x9B, 0xB0))


def build():
    """(blob bytes at BLOB_AT, {symbol: address}) of decomp/s3/splitbtl.c with OPT_SPLIT_BATTLE=1. The object is kept per
    source (the compiler takes minutes on a busy machine), the link is made every time"""
    src = open(os.path.join(ROOT, 'decomp', 's3', 'splitbtl.c'), 'rb').read() + open(os.path.join(ROOT, 'decomp', 'include', 'split.h'), 'rb').read()
    work = os.path.join(tempfile.gettempdir(), 'split_build')
    os.makedirs(work, exist_ok=True)
    env = dict(os.environ, TMP=work, TEMP=work, PATH=os.pathsep.join([os.path.dirname(TC), os.environ.get('PATH', '')]))
    obj = os.path.join(work, 'split_%s.o' % hashlib.sha1(src + repr(CFLAGS).encode()).hexdigest()[:12])
    elf, binf, ld = (os.path.join(work, n) for n in ('s.elf', 's.bin', 's.ld'))
    def run(cmd):
        r = subprocess.run(cmd, capture_output=True, text=True, env=env)
        if r.returncode: sys.exit(f'{os.path.basename(cmd[0])} failed:' + chr(10) + r.stdout + r.stderr)
        return r.stdout
    if not os.path.exists(obj):
        run([TC + 'gcc.exe', *CFLAGS, '-DOPT_SPLIT_BATTLE=1', '-I', os.path.join(ROOT, 'decomp', 'include'), '-c',
             os.path.join(ROOT, 'decomp', 's3', 'splitbtl.c'), '-o', obj])
    open(ld, 'w').write('SECTIONS { . = 0x%X; .text : { *(.text*) *(.rodata*) *(.data*) } /DISCARD/ : { *(.comment) *(.note*) } }' % BLOB_AT + chr(10))
    run([TC + 'ld.exe', '-EB', '-T', ld, '-o', elf, obj])
    run([TC + 'objcopy.exe', '-O', 'binary', elf, binf])
    syms = {}
    for line in run([TC + 'nm.exe', elf]).splitlines():
        a, _, n = line.split()
        syms[n[1:] if n.startswith('_') else n] = int(a, 16)
    return open(binf, 'rb').read(), syms


def state(path, blob=None):
    c, _ = load(path)
    if blob is not None:
        for a in (BLOB_AT, REC_AT, VAR_AT):
            assert c.read_bytes(a, 0x1000) == bytes(0x1000), f'{path}: scratch RAM at {a:X} is not empty'
        c.write_bytes(BLOB_AT, blob)
    return c


def regions(c, gs):
    return {'chars': c.read_bytes(CHARS, 60 * 176), 'mons': c.read_bytes(MONS, 60 * 176), 'gs': c.read_bytes(gs, 0x1A0),
            'flags': c.read_bytes(FLAGS, 0x200), 'join': c.read_bytes(JOIN, 0x100)}


def decode(rec, nvars_len):
    """an independent reader of the record: {part: bytes used}, the units' fields"""
    p, parts = 5, {'header': 5}                       # (27 Nov 2026, version 2) +4 the battle id
    def take(name, n):
        nonlocal p
        parts[name] = parts.get(name, 0) + n
        v = rec[p:p + n]
        p += n
        return v
    take('game state', 1 + 4 + 4 + 1)
    n = take('turn order', 1)[0]
    take('turn order', n)
    bm = take('flags', 4)
    for i in range(32):
        if (bm[i >> 3] >> (i & 7)) & 1: take('flags', 1)
    take('flags', 1)
    n = take('joining list', 1)[0]
    take('joining list', 2 * n)
    take('file variables', nvars_len)
    units = {}
    for name in ('characters', 'monsters'):
        m = take(name + ' map', 8)
        ids = [i for i in range(60) if (m[i >> 3] >> (i & 7)) & 1]
        units[name] = len(ids)
        for i in ids:
            b = take(name, 6)
            for k in range(41):
                if (b[k >> 3] >> (k & 7)) & 1: take(name, 1)
            if (b[5] >> 1) & 1: take(name, 16)
    assert p == (rec[2] << 8) | rec[3], (p, (rec[2] << 8) | rec[3])
    return parts, units


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('name'); ap.add_argument('cue'); ap.add_argument('s0'); ap.add_argument('sa')
    ap.add_argument('--var', action='append', default=[], help='ADDR:LEN, a battle-file variable (hex)')
    ap.add_argument('--var-fresh', default='ff', help='the variable bytes as a fresh file read leaves them (hex)')
    ap.add_argument('--frames', type=int, default=900)
    ap.add_argument('--no-play', action='store_true')
    ap.add_argument('--tamper', type=int, help='mutation check: flip a bit of this record byte before it is applied (must FAIL)')
    ap.add_argument('--stress', action='store_true', help='SYNTHETIC worst case: every present unit gets all its statuses (size only)')
    a = ap.parse_args()
    blob, syms = build()
    print(f'{a.name}: code {len(blob)} bytes (splitbtl.c at {BLOB_AT:X}, -Os)')
    variables = [(int(v.split(':')[0], 16), int(v.split(':')[1], 16)) for v in a.var]
    # 1. capture
    def stress(c):
        for base in (CHARS, MONS):
            for i in range(60):
                r = base + 176 * i
                if (c.rb(r + 0x98) | c.rb(r + 0x99)) if base == CHARS else (c.rb(r + 0x10) | c.rb(r + 0x11)):
                    for o in list(range(0x9B, 0xA3)) + [0xA4, 0xA5, 0xA7, 0xA8, 0xA9, 0xAC]: c.wb(r + o, 2)
    ca, c0 = state(a.sa, blob), state(a.s0)
    if a.stress: stress(ca); a.no_play = True
    gs = ca.rl(GSP)
    assert ca.rl(GSP) == c0.rl(GSP)
    table = b''.join(struct.pack('>II', x, n) for x, n in variables)
    ca.write_bytes(VAR_AT, table)
    ref = regions(ca, gs)
    r = ca.call(syms['split_capture'], REC_AT, VAR_AT, len(variables), sp=0x060FF400)
    size = r & 0xFFFFFFFF
    rec = ca.read_bytes(REC_AT, size)
    parts, units = decode(rec, sum(n for _, n in variables))
    print(f'{a.name}: record {size} bytes for {units["characters"]} characters and {units["monsters"]} monsters; ' +
          ', '.join(f'{k} {v}' for k, v in parts.items()))
    verbatim = (units['monsters'] + units['characters']) * 176
    print(f'{a.name}: the same units kept verbatim: {verbatim} bytes; record / verbatim = {size / verbatim:.3f}')
    # 2. the cut and the return, in place
    base = regions(c0, gs)
    cr = state(a.sa, blob)
    if a.stress: stress(cr)
    cr.write_bytes(VAR_AT, table)
    if a.tamper is not None: rec = rec[:a.tamper] + bytes([rec[a.tamper] ^ 1]) + rec[a.tamper + 1:]
    cr.write_bytes(REC_AT, rec + bytes(2048 - len(rec)))
    for i in range(60):                                            # the other battle: monsters whole, characters' battle bytes
        cr.write_bytes(MONS + 176 * i, base['mons'][176 * i:176 * i + 176])
        if ref['chars'][176 * i + 0x98] or ref['chars'][176 * i + 0x99]:
            for o in D: cr.wb(CHARS + 176 * i + o, base['chars'][176 * i + o])    # (stats persist: level-ups)
    for o in [0x11F, 0x100, 0x101, 0x102, 0x103, 0x114, 0x115, 0x116, 0x117] + list(range(0x2A, 0x2C + 2 * 80)):
        cr.wb(gs + o, base['gs'][o])
    cr.write_bytes(FLAGS + 0x40, base['flags'][0x40:0x60])
    for o, mask in ((0x21, 8), (0x22, 0x10)): cr.wb(FLAGS + o, (cr.rb(FLAGS + o) & ~mask) | (base['flags'][o] & mask))
    cr.write_bytes(JOIN, base['join'])
    for x, n in variables: cr.write_bytes(x, bytes.fromhex(a.var_fresh)[:1] * n)
    scrambled = regions(cr, gs)
    cr.call(syms['split_apply'], REC_AT, VAR_AT, len(variables), sp=0x060FF400)
    back = regions(cr, gs)
    bad = 0
    def used(k):                       # the joining list counts up to its -1; what lies after is not read
        if k != 'join': return len(ref[k])
        return next(i for i in range(0, 0x100, 2) if ref[k][i:i + 2] == bytes([255, 255])) + 2
    for k in ('mons', 'chars', 'gs', 'flags', 'join'):
        diff = [i for i in range(used(k)) if back[k][i] != ref[k][i]]
        left = [i for i in range(used(k)) if scrambled[k][i] != ref[k][i]]
        print(f'{a.name}: {k}: {len(left)} bytes differed after the cut, {len(diff)} after the return' +
              ('' if not diff else f' (first: {[hex(i) for i in diff[:12]]})'))
        bad += len(diff)
    for x, n in variables:
        ok = cr.read_bytes(x, n) == ca.read_bytes(x, n)
        print(f'{a.name}: variable {x:08X}: {"restored" if ok else "NOT restored"}'); bad += 0 if ok else 1
    print(f'{a.name}: in-place return: ' + ('PASS (every byte of the unit tables, game state, flags and joining list equals SA)' if not bad else f'FAIL ({bad} bytes)'))
    if a.no_play: return 1 if bad else 0
    # 3. the battle goes on
    from libretro_host import Host, POKE_CORE
    import lockstep
    h = Host(core=POKE_CORE, options={'beetle_saturn_cart': 'Extended RAM (4MB)'}, saves=tempfile.mkdtemp(prefix='bram_'))
    h.load_game(a.cue)
    lockstep.COUNTER_RNG = True
    def play(mem):
        """frames of the battle from SA with mem (regions to write first, or None); the logic digest of every frame"""
        h.load_state(open(a.sa, 'rb').read())
        lockstep.counter_rng(h)
        if mem:
            h.write(CHARS, mem['chars']); h.write(MONS, mem['mons']); h.write(gs, mem['gs'])
            h.write(FLAGS, mem['flags']); h.write(JOIN, mem['join'])
            for x, n in variables: h.write(x, mem['vars'][x])
        out = []
        for f in range(a.frames):
            h.buttons = lockstep.auto_buttons(h, f)
            if f % 30 == 0:
                for cid in range(60):
                    rr = CHARS + 176 * cid
                    if h.read(rr + 0x99, 1)[0] and h.read(rr + 0x97, 1)[0] == 0 and h.r16(rr + 0x82): h.write(rr + 0x96, b'\x01')
            h.run(1)
            m = hashlib.sha1(b''.join(h.read(x, n) for x, n in lockstep.LOGIC)).digest()
            out.append(m)
        return out
    orig = play(None)
    resumed = play({**back, 'vars': {x: cr.read_bytes(x, n) for x, n in variables}})
    nodo = play({**scrambled, 'vars': {x: cr.read_bytes(x, n) for x, n in variables}}) if False else None
    cut = {**scrambled, 'vars': {x: bytes.fromhex(a.var_fresh)[:1] * n for x, n in variables}}
    control = play(cut)
    same = sum(1 for p, q in zip(orig, resumed) if p == q)
    first = next((i for i, (p, q) in enumerate(zip(orig, resumed)) if p != q), None)
    cfirst = next((i for i, (p, q) in enumerate(zip(orig, control)) if p != q), None)
    changes = len({x for x in orig})
    print(f'{a.name}: {a.frames} frames, {changes} distinct logic states in the original continuing; resumed equal in {same}'
          f'/{a.frames} frames' + ('' if first is None else f', first difference at frame {first}'))
    print(f'{a.name}: control (the cut, no record applied): ' + ('differs from frame %d' % cfirst if cfirst is not None else 'NEVER differs (the test is blind)'))
    ok = not bad and first is None and cfirst is not None
    print(f'{a.name}: ' + ('PASS' if ok else 'FAIL'))
    return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main())
