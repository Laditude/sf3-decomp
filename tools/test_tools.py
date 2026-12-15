"""Known answers for the scene test tools: each case is a fault class or an artifact found in real work, with the
answer the tools must keep giving. Run it after changing scene_lint, the converter (scene_pipe/ghidra2c), funcdiff,
scene_test, lockstep/scene_lockstep (--impact's reuse rule) or verify_cache (5 Nov 2026: those changed several times
in a day, each checked by hand).

    python -I tools/test_tools.py [-k SUBSTRING] [--fast]

--fast leaves out the emulator cases. Exit status 1 if any case fails.
"""
import os, sys, re, time, argparse, subprocess, traceback
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
for p in (os.path.join(ROOT, 'tools', 'decomp'), os.path.join(ROOT, 'tools', 'sh2'), os.path.join(ROOT, 'emu')):
    if p not in sys.path: sys.path.insert(0, p)
from paths import WORK, FAST_PY
import scenes
SCENES = scenes.Scenes                         # before scene_pipe wraps it (one analysis per process, one disc)
CASES = []


def case(name, slow=False):
    def deco(f):
        CASES.append((name, slow, f)); return f
    return deco


_lint = {}
def lint_for(disc):
    """a scene_lint.Lint over the disc (scene_pipe's Flow), one per disc"""
    if disc not in _lint:
        import scene_pipe as sp, scene_lint
        scenes.set_disc(disc); sp.set_disc(disc)
        _lint[disc] = scene_lint.Lint(SCENES(disc), sp.flow)
    return _lint[disc]


def kinds(found): return {k for k, _ in found}


@case('lint: data read as code (S1 X1BOCHIM 0x0605FDC0, a table of small numbers)')
def _():
    assert 'data' in kinds(lint_for('S1').check('X1BOCHIM.BIN', 0x0605FDC0))


@case('lint: the tail of a table nothing points at (S1 X1BOCHIM 0x0605FDD2)')
def _():
    assert 'data' in kinds(lint_for('S1').check('X1BOCHIM.BIN', 0x0605FDD2))


@case('lint: a real function is not data (S1 X1ASPI_C 0x0605E964, the item-id loop)')
def _():
    assert not kinds(lint_for('S1').check('X1ASPI_C.BIN', 0x0605E964))


@case('lint: code entered past its start (PD X1ILLUST 0x0605E084, called at +8)')
def _():
    assert 'entries' in kinds(lint_for('PD').check('X1ILLUST.BIN', 0x0605E084))


@case('lint: a start inside another function (S3 X1BTL309 0x06060606)')
def _():
    assert 'inner' in kinds(lint_for('S3').check('X1BTL309.BIN', 0x06060606))


@case('lint: a halfword global compared unsigned where the code sign-extends (S3 X1BUBBLE 0x0605F32C)')
def _():
    text = 'ORIG(0x0605F32C) void f(void)\n{\n  if (iVar6 < (*(volatile u16 *)0x06063B0C)) { }\n}\n'
    assert 'sign' in kinds(lint_for('S3').check('X1BUBBLE.BIN', 0x0605F32C, text))
    fixed, n = lint_for('S3').fix('X1BUBBLE.BIN', 0x0605F32C, text)
    assert n == 1 and '(*(volatile s16 *)0x06063B0C)' in fixed


@case('lint: an unsigned byte compared equal to -1 (S3 X1IWAOKA 0x0605EF3C: never true, the sound repeated)')
def _():
    text = ('ORIG(0x0605EF3C) void f(void)\n{\n  if ((*(volatile u8 *)0x060627DC) != -1) { }\n'
            '  if ((*(volatile u8 *)0x060627DC) == 3) { }\n}\n')
    assert 'sign' in kinds(lint_for('S3').check('X1IWAOKA.BIN', 0x0605EF3C, text))
    fixed, n = lint_for('S3').fix('X1IWAOKA.BIN', 0x0605EF3C, text)
    assert n == 1 and '(*(volatile s8 *)0x060627DC) != -1' in fixed and '(*(volatile u8 *)0x060627DC) == 3' in fixed


@case('converter: an argument the code cuts with extu.b is cast (S1 X1ASPI_C 0x0605E964, both item_data calls)')
def _():
    import scene_pipe as sp
    sp.set_disc('S1')
    o = sp.Original('X1ASPI_C.BIN')
    g, kind, p = o.draft(0x0605E964)
    t = o.prepare(0x0605E964, g, open(p, encoding='utf-8').read())
    calls = [l for l in t.split('\n') if 'x002_item_data(' in l]
    assert len(calls) == 2 and all('(u8)(' in l for l in calls), calls


@case('scene_test: a directive is parsed the same with and without quotes; other options refused')
def _():
    import scene_test as st
    t1 = 'ORIG(0x0605E9EC) void f(void)\n{\n  /* funcdiff: --load 002A0000=WORK/a/b.bin --args 0x2A0000,0,0,0 */\n}\n'
    t2 = t1.replace('--load 002A0000=WORK/a/b.bin', '--load "002A0000=WORK/a/b.bin"')
    d1, d2 = st.directives(t1), st.directives(t2)
    assert d1 == d2 and d1['0x0605E9EC'][1].endswith('/a/b.bin') and ' ' in d1['0x0605E9EC'][1], d1
    try:
        st.directives(t1.replace('--args', '--only'))
    except ValueError:
        pass
    else:
        raise AssertionError('--only accepted in a directive')


@case('scene_test: a lib_scn copy is known by its block (the #line source line)')
def _():
    import scene_test as st
    t = ('#line 10 "x/lib_scnpipe_s1.c"\nORIG(0x0605E100) void a(void)\n{\n}\n'
         '#line 40 "x/x1foo.c"\nORIG(0x0605E200) void b(void)\n{\n}\n')
    assert st.lib_copies(t) == {'0x0605E100': ('lib_scnpipe_s1.c', 10)}, st.lib_copies(t)


@case('funcdiff: a call through an export slot equals a direct call of its code (S1 X1ASCASL 0x06060094)', slow=True)
def _():
    W = os.path.join(WORK, 'decomp_build', 'S1')
    r = subprocess.run([FAST_PY, '-I', os.path.join(ROOT, 'emu', 'funcdiff.py'), os.path.join(W, 'scenes', 'states', 'sc124_end.state'),
                        os.path.join(W, 'originals', 'X1ASCASL.BIN'), os.path.join(W, 'scenes', 'X1ASCASL.BIN'), '0605E000',
                        '--c', os.path.join(W, 'scenes', 'src', 'X1ASCASL.c'), '--only', '06060094', '--quick', '--steps', '500000'],
                       capture_output=True, text=True)
    last = (r.stdout.strip().splitlines() or ['?'])[-1]
    assert re.match(r'1 functions?, 0 differ', last), r.stdout[-600:] + r.stderr[-300:]


def _impact_file():
    """a made-up 192-byte scene file: the bytes before the first function, functions at 16, 64 and 128 (0x0605E080);
    the hybrid with C at 20-30 and 70-80; a stored result whose hybrid run executed the function at 16 only"""
    import lockstep, scene_lockstep as sl
    segs = sl.segments([16, 64, 128], 192)
    orig = bytes(range(192))
    hyb = bytearray(orig); hyb[20:30] = b'\xAA' * 10; hyb[70:80] = b'\xBB' * 10; hyb = bytes(hyb)
    def record(keep=(), dirty=()):
        ranges, keep = lockstep.diff_ranges(hyb, orig), [list(k) for k in keep]
        return dict(key='K', ovl='O', segs=sl.seg_hashes(hyb, segs), covered=[f'{sl.BASE + 16:08X}'], ranges=ranges,
                    keep=keep, dirty=lockstep.runs(sorted(dirty)), left=sorted(set(lockstep.install_parts(ranges, keep)[1])))
    def judge(new, rec, also=(), key='K', ovl='O'):
        return sl.reusable(rec, key, ovl, sl.seg_hashes(new, segs), segs, new, orig, lockstep.diff_ranges(new, orig),
                           lockstep, also)
    def edit(at, v):
        b = bytearray(hyb); b[at] = v; return bytes(b)
    return orig, hyb, record, judge, edit


@case('scene_lockstep --impact: a state keeps its result unless it ran a changed function (or its key or the overflow changed)')
def _():
    orig, hyb, record, judge, edit = _impact_file()
    rec = record()
    assert judge(hyb, rec) == (True, '')
    assert judge(edit(72, 0xCC), rec) == (True, '')                      # 64: not run in that state
    assert judge(edit(22, 0xCC), rec)[0] is False                        # 16: run
    assert judge(edit(140, 0xCC), rec, also={'0605E080'})[0] is False   # 128: scene_cover's record of the original
    assert judge(hyb, rec, key='other')[0] is False and judge(hyb, rec, ovl='other')[0] is False
    assert judge(hyb, dict(rec, covered=None))[0] is False and judge(hyb, None)[0] is False


@case('scene_lockstep --impact: a change that alters what the install writes elsewhere is played again')
def _():
    orig, hyb, record, judge, edit = _impact_file()
    new = bytearray(hyb); new[70:80] = orig[70:80]; new = bytes(new)    # 64's C taken out: the range is 20-30 now
    r = judge(new, record(dirty=[60]))      # RAM not the original at 60 (a variable): range 20-80 wasn't written
    assert r[0] is False and 'install differs' in r[1], r
    r = judge(new, record(keep=[(64, 128)]))                             # 64 on the stack (kept original)
    assert r[0] is False and 'left original' in r[1], r


@case('hybrid --pack: a function too big for its slot goes into a free part; else a slot is emptied for it')
def _():
    import hybrid
    # bra within reach (4 bytes), else the long jump (12 at an address 0 mod 4)
    assert hybrid.pack_stub(0x2000, 0x3002) == bytes.fromhex('a7ff0009') and hybrid.pack_stub(0x2000, 0x1010) == \
        bytes.fromhex('a8060009') and hybrid.pack_stub(0x2000, 0x3004) == hybrid.stub(0x2000, 0x3004)
    # 0x1000 (72 bytes of C in a 64-byte slot) into the tail 0x10A0's 160 bytes leave in its 256, a bra in its slot
    sl, sizes = {0x1000: 0x1040, 0x1040: 0x10A0, 0x10A0: 0x11A0}, {0x1000: 72, 0x1040: 88, 0x10A0: 160}
    assert hybrid.pack_slots(sl, sizes) == ({0x1000: 0x1140}, [[0x1004, 0x1040], [0x1098, 0x10A0], [0x1188, 0x11A0]], [])
    # no free part holds 0x3000's 120 bytes: 0x3070 (96 bytes, fits its slot) moves into 0x3000's slot, past the
    # room kept for its jump, and 0x3000 into the slot 0x3070 leaves, past a bra
    sl, sizes = {0x3000: 0x3070, 0x3070: 0x3100}, {0x3000: 120, 0x3070: 96}
    place, free, extra = hybrid.pack_slots(sl, sizes)
    assert place == {0x3000: 0x3074, 0x3070: 0x300C} and extra == [0x3070], (place, extra)
    # the same where 0x3070's slot can be overwritten while 0x3000's can't (another file's base): no place
    try:
        hybrid.pack_slots(sl, sizes, parts=[(0x3070, 0x3100, 'X')])
    except hybrid.PackError as e:
        assert e.fn == 0x3000 and hybrid.pack_needs(sl, sizes, parts=[(0x3070, 0x3100, 'X')]) == [(0x3000, 8)]
    else:
        raise AssertionError('packed into a part another file overwrites')


@case('hybrid run(): a listing (objdump, nm) is used only when two runs in a row agree; other tools run once (15 Dec, linkfix)')
def _():
    import hybrid, types
    whole = ''.join(f'{i:3d} .orig.0x{0x0605E000 + 4 * i:08X} 000000d4\n' for i in range(300))
    outs, calls = [], []

    def fake(cmd, **kw):                    # objdump and nm give OUTS in turn, any other tool 'done'
        calls.append(cmd)
        return subprocess.CompletedProcess(cmd, 0, outs[len(calls) - 1] if hybrid.LISTER.search(os.path.basename(cmd[0])) else 'done', '')
    real = hybrid.subprocess
    hybrid.subprocess = types.SimpleNamespace(run=fake)
    try:
        outs[:] = [whole[:8192], whole, whole]          # 15 Dec 2026: the first run lacks its last 4,096-character block
        assert hybrid.run(['bin/sh2eb-elf-objdump.exe', '-h', 'c.o']) == whole and len(calls) == 3, len(calls)
        calls.clear(); outs[:] = [whole, whole[:4096], whole[:8192], whole, whole[:4096]]
        try:
            hybrid.run(['bin/sh2eb-elf-nm.exe', '-n', 'c.elf'])         # no two runs in a row agree in 5: the build stops
        except SystemExit:
            assert len(calls) == 5, len(calls)
        else:
            raise AssertionError('a listing used with no two runs in a row the same')
        calls.clear(); outs[:] = [whole, whole]
        assert hybrid.run(['bin/sh2eb-elf-nm.exe', '-n', 'c.elf']) == whole and len(calls) == 2, len(calls)
        calls.clear()
        assert hybrid.run(['bin/sh2eb-elf-gcc.exe', '-c', 'a.c']) == 'done' and len(calls) == 1, len(calls)
    finally:
        hybrid.subprocess = real


@case('system_lockstep: a packed slot left original keeps the functions whose code it holds original too')
def _():
    import lockstep, system_lockstep as sy
    class Host:                                  # work RAM as a dict; the master stack holds 0x06001010
        def __init__(self): self.m = {}
        def read(self, a, n): return bytes(self.m.get(a + i, 0) for i in range(n))
        def write(self, a, d): self.m.update((a + i, b) for i, b in enumerate(d))
    orig, hyb = bytes(range(0x80)), bytes(0xFF - b for b in range(0x80))
    funcs = [[0x06001000, 0x06001040, 0x06001000, 0x30],     # in place, 0x06001040's code in its tail
             [0x06001040, 0x06001060, 0x06001030, 0x10],     # moved into 0x06001000's slot
             [0x06001060, 0x06001080, 0x06001060, 0x18]]     # in place
    h = Host(); h.write(0x06001000, orig); h.write(lockstep.STACK[0], (0x06001010).to_bytes(4, 'big'))
    m = sy.Mod('T', 0x06001000, orig, hyb, funcs)
    assert sy.install_packed(h, m) == ([0x06001000], [0x06001040])
    assert h.read(0x06001000, 0x60) == orig[:0x60] and h.read(0x06001060, 0x20) == hyb[0x60:]


@case('system_lockstep: a packed slot only a CPU register points into (PR, the state saved in a leaf callee) stays original')
def _():
    # 19 Nov 2026: the user's state 22 saved inside 1ST's decompressor (a leaf) with PR 0x0603CF1A in X005's
    # x005_instance_draw and no stack word there; the C went in and the return landed on its `jsr @r8`
    import lockstep, relink_norm, system_lockstep as sy
    class Host:
        def __init__(self): self.m = {}
        def read(self, a, n): return bytes(self.m.get(a + i, 0) for i in range(n))
        def write(self, a, d): self.m.update((a + i, b) for i, b in enumerate(d))
        def state_bytes(self): return b''
    orig, hyb = bytes(range(0x80)), bytes(0xFF - b for b in range(0x80))
    funcs = [[0x06001000, 0x06001040, 0x06001000, 0x30], [0x06001040, 0x06001080, 0x06001040, 0x30]]
    h = Host(); h.write(0x06001000, orig)
    keep = relink_norm.cpu_words
    relink_norm.cpu_words = lambda h: {0x06001052, 0x060FF87C}            # PR in the second slot, r15
    try:
        assert sy.install_packed(h, sy.Mod('T', 0x06001000, orig, hyb, funcs)) == ([0x06001040], [])
    finally:
        relink_norm.cpu_words = keep
    assert h.read(0x06001000, 0x40) == hyb[:0x40] and h.read(0x06001040, 0x40) == orig[0x40:]


@case('system_lockstep: a module equal to its file is not loaded while 1ST\'s load queue still reads into its area')
def _():
    # 19 Nov 2026: the user's state 20 reloads X012 (file 0x1CE, 0xBAD8 bytes to 0x06070000); RAM equalled the file
    # 3 frames before the read ended, the C went in and the rest of the read wrote the original over part of it
    import system_lockstep as sy
    class Host:
        def __init__(self): self.m = {}
        def read(self, a, n): return bytes(self.m.get(a + i, 0) for i in range(n))
        def write(self, a, d): self.m.update((a + i, b) for i, b in enumerate(d))
    orig = bytes(range(0x80))
    m = sy.Mod('T', 0x06070000, orig, bytes(0xFF - b for b in orig), [])
    h = Host(); h.write(0x06070000, orig)
    entry = lambda addr, n, st: b''.join(x.to_bytes(4, 'big') for x in (0x1CE, addr, 0, n, 0, 0, st, 0))
    h.write(sy.LOAD_QUEUE + 32 * 3, entry(0x06070000, 0xBAD8, 1))          # reading
    assert not m.loaded(h) and sy.loading(h, 0x06070000, 0x80)
    h.write(sy.LOAD_QUEUE + 32 * 3, entry(0x06070000, 0xBAD8, 0))          # done
    assert m.loaded(h)
    h.write(sy.LOAD_QUEUE + 32 * 3, entry(0x002E8000, 0xF510, 1))          # a read elsewhere (low RAM)
    assert m.loaded(h)
    h.write(sy.LOAD_QUEUE + 32 * 3, entry(0x0606FF00, 0x200, 2))           # queued, ending inside the module
    assert not m.loaded(h)


@case('lockstep: install_funcs keeps a function only a CPU register points into (PR, the state saved in a leaf callee) original')
def _():
    # 19 Nov 2026: as system_lockstep.install_packed (e4a28c9); install / install_funcs checked only master-stack words
    import lockstep, relink_norm
    class Host:
        def __init__(self): self.m = {}
        def read(self, a, n): return bytes(self.m.get(a + i, 0) for i in range(n))
        def write(self, a, d): self.m.update((a + i, b) for i, b in enumerate(d))
        def state_bytes(self): return b''
    orig, hyb = bytes(range(0x80)), bytes(0xFF - b for b in range(0x80))
    funcs = [[0x06001000, 0x06001040, 0x06001000, 0x30], [0x06001040, 0x06001080, 0x06001040, 0x30]]
    keep = relink_norm.cpu_words
    relink_norm.cpu_words = lambda h: {0x06001052, 0x060FF87C}            # PR in the second slot, r15
    try:
        h = Host(); h.write(0x06001000, orig)
        assert lockstep.install_funcs(h, 0x06001000, hyb, orig, funcs) == [0x06001040]
        assert h.read(0x06001000, 0x40) == hyb[:0x40] and h.read(0x06001040, 0x40) == orig[0x40:]
        assert lockstep.cpu_live(object()) == set()                       # no state (a test double): none counted
    finally:
        relink_norm.cpu_words = keep


@case('verify_cache: a reused state\'s "(reused)" is left out when logs are compared')
def _():
    import verify_cache
    a = 'sc4_load.state: logic identical (12 states in order; equal on 3000/3000 frames); all RAM identical'
    assert verify_cache.norm(a + '  (reused)\n1 states, 0 with different logic\n') == verify_cache.norm(
        a + '\n1 states, 0 with different logic\n')


@case('verify_cache: a state gone from nearly identical to far apart is reported as drift (X1BTL313 sc16_complete)')
def _():
    import verify_cache
    was = ('sc16_complete_load.state: logic the same values apart from speed (...; equal on 2998/3000 frames); all RAM\n'
           'sc16_load.state: logic identical (12 states in order; equal on 3000/3000 frames); all RAM identical\n')
    now = ('sc16_complete_load.state: logic DIFFERS (...; equal on 1617/3000 frames); all RAM drifts\n'
           'sc16_load.state: logic identical (12 states in order; equal on 2990/3000 frames); all RAM identical\n')
    d = verify_cache.drift(was, now)
    assert len(d) == 1 and d[0].startswith('sc16_complete_load.state: equal frames 2998 -> 1617'), d


@case('lockstep: an event flag one run keeps set and the other never sets is a difference; pulses and a run ahead are not')
def _():
    import lockstep as L
    flags = sum(n for _, n in L.LOGIC[:3]); n = flags + 0x200; i = flags + 0x22
    def tr(seq):
        t = [[0] for _ in range(n)]; t[i] = list(seq); return t
    assert L.speed_only(tr([0, 2]), tr([0, 4]), 100, 100)          # 0x111 for good against 0x112 for good
    assert L.speed_only(tr([0, 2]), tr([0]), 100, 100)             # level: kept set against never set
    assert L.speed_only(tr([0, 2]), tr([0]), 100, 200)             # kept by the run behind, never by the one ahead
    assert not L.speed_only(tr([0, 2]), tr([0]), 200, 100)         # the run behind hasn't got there yet
    assert not L.speed_only(tr([0, 2, 0]), tr([0]), 100, 100)      # a pulse sampling can miss
    assert not L.speed_only(tr([0, 1, 3, 2]), tr([0, 2, 3, 1]), 100, 100)


@case('lockstep --calls: equal with identical logic, a subsequence otherwise; prefix reported (planted faults, 6 Nov)')
def _():
    import lockstep as L
    snd = lambda *ids: [(f * 10, 0x060128E8, v) for f, v in enumerate(ids)]
    assert L.calls_differ(snd(1, 2, 3), snd(1, 2, 3), True) is None
    assert L.calls_differ(snd(1, 0xF0, 3), snd(1, 0xF1, 3), False)            # F2: another sound, any verdict
    assert L.calls_differ(snd(1, 2, 3), snd(1, 2), True)                       # identical logic: every call
    assert L.calls_differ(snd(1, 2, 3), snd(1, 2), False) is None              # behind: the start of the other's
    assert L.calls_differ(snd(1, 2, 3), snd(1, 3), False) is None              # F3's kind: one call fewer passes...
    assert not L.calls_prefix(snd(1, 2, 3), snd(1, 3))                         # ...but isn't the start (reported)
    assert L.calls_prefix(snd(1, 2, 3), snd(1, 2))
    assert 'call 1 of 3/3' in L.calls_part(snd(1, 0xF0, 3), snd(1, 0xF1, 3))
    # calls parting once the logic already has (a battle the AI's timing takes apart) are the speed rule's
    far = lambda *ids: [(f * 200, 0x060128E8, v) for f, v in enumerate(ids)]     # part at frame 200
    same = [b'x'] * 1000
    assert L.calls_differ(far(1, 0xF0, 3), far(1, 0xF1, 3), False, same, same)            # logic agreed: counts
    apart = [b'x'] * 50 + [b'y'] * 950                                                     # parted at 50
    assert L.calls_differ(far(1, 0xF0, 3), far(1, 0xF1, 3), False, same, apart) is None
    late = [b'x'] * 200 + [b'y'] * 800                               # parts for good at frame 200, where the calls do
    assert L.calls_differ(far(1, 0xF0, 3), far(1, 0xF1, 3), False, same, late) is None
    blip = [b'x'] * 30 + [b'y'] + [b'x'] * 969                       # a scattered frame: the calls still count
    assert L.calls_differ(far(1, 0xF0, 3), far(1, 0xF1, 3), False, same, blip)
    # timing: a call two frames off pairs; one past the cut-off at the end is left over (safe-flag lockstep, 6 Nov)
    at = lambda *fv: [(f, 0x060128E8, v) for f, v in fv]
    assert L.calls_differ(at((100, 1), (102, 2)), at((101, 2), (103, 1)), True, same, same) is None
    assert L.calls_differ(at((100, 1), (2900, 0xF0)), at((101, 1)), True, same, same) is None
    assert L.calls_differ(at((100, 1), (500, 0xF0)), at((101, 1)), True, same, same)     # mid-run: still counts
    assert L.calls_differ(at((100, 0x201)), at((99, 0)), True, same, same)              # another value: counts


@case('funcdiff: a list option given twice is joined, not replaced (a directive plus scene_test options)')
def _():
    import funcdiff
    got = funcdiff.merge_lists(['s', '--stub', '06070000=0', '--quick', '--stub=0607027C=0', '--nargs', '06070000=1',
                                '--set-captured', '--nargs', '0607027C=4'])
    assert got == ['s', '--stub', '06070000=0,0607027C=0', '--quick', '--nargs', '06070000=1,0607027C=4',
                   '--set-captured'], got


@case('funcdiff --const-grid: rows from the values a function compares with (S3 X1BTL304, the planted faults)')
def _():
    import funcdiff
    from paths import WORK
    o = open(os.path.join(WORK, 'S3', 'scenes', 'X1BTL304.BIN'), 'rb').read(); B = 0x0605E000
    have = {x for s in funcdiff.DEFAULT_ARGS for x in s}
    rows = lambda fn, nxt: [r[0] for r in funcdiff.const_rows(o[fn - B:nxt - B], fn, have=have)]
    assert 0x8E in rows(0x0605E754, 0x0605E774)          # cmp/eq #0x8E: the branch F1 hid a fault in
    assert 0x83 in rows(0x06062344, 0x060623AC)          # mov.w 0xFF7F; add; cmp/hi #1: param - 0x81 > 1


@case("converter: the stack locals' buffer as big as the original's frame (S1 X1TANIDA, the fixers' sizes)")
def _():
    import scene_pipe
    from disasm import Module
    from paths import WORK
    o = open(os.path.join(WORK, 'decomp_build', 'S1', 'originals', 'X1TANIDA.BIN'), 'rb').read()
    m = Module(o, 0x0605E000)
    assert [scene_pipe.frame_size(m, a) for a in (0x0605E130, 0x0605E684, 0x0605E808)] == [80, 32, 40]
    t = 'int f(void)\n{\n  int local_10;\n  int local_c;\n  g(&local_10, &local_c);\n  return 0;\n}'
    assert 'pipe_frame[8]' in scene_pipe.stack_frame(t, 32)            # the frame holds both locals
    assert 'pipe_frame[6]' in scene_pipe.stack_frame(t, 4)             # too small: Ghidra's offsets, as before


@case("scenes.py: byte-array variables declared with their address's alignment; other types left alone")
def _():
    import scenes
    t = ('#include "scene.h"\nLIBSYM(X1A, 0x06061000) extern u8 v4[];\nLIBSYM(X1A, 0x06061002) extern u8 v2[];\n'
         'LIBSYM(X1A, 0x06061001) extern u8 v1[];\nLIBSYM(X1A, 0x06061008) extern u8 *vp;\n'
         'u32 f(void) { return *(volatile u32 *)((u32)&v4); }\n')
    out = scenes.aligned_syms(t, {'v4': 0x06061000, 'v2': 0x06061002, 'v1': 0x06061001, 'vp': 0x06061008})
    assert 'extern u8 v4[] __attribute__((aligned(4)));' in out
    assert 'extern u8 v2[] __attribute__((aligned(2)));' in out
    assert 'v1[] __attribute__' not in out and 'vp[] __attribute__' not in out
    assert out.index('aligned(4)') < out.index('LIBSYM(X1A, 0x06061000)')    # before the first declaration


@case('scene_test: functions that wait or start a cutscene get stubs at X022 counts; others none (8 Nov)')
def _():
    import scene_test as T
    cut = '  x002_cutscene_begin();\n  x012_unit_slot_param(0x16,-0x8000);\n  x022_actor_get(0x3e);\n'
    opts = T.auto_directive('X1BTL63.BIN', cut)
    assert opts and '--stub-captured' in opts
    stubs, nargs = opts[opts.index('--stub') + 1], opts[opts.index('--nargs') + 1]
    assert '06070210=2' in nargs and '0602A330=0' in nargs                 # X022's actor_turn_to: two registers
    assert '06070150=0x60e0000' in stubs                                   # actor_get answers a scratch record
    assert T.auto_directive('X1BTL63.BIN', '  x012_slot_param(5);\n') is None   # battle AI: no wait, no stubs
    assert '060111C0=1' in T.auto_directive('X1SARA22.BIN', '  s1st_wait_frames(10);\n')[3]


@case("scene_test --captures: a file's capture folders by name (<FILE>_<state>, not a longer name's)")
def _():
    import scene_test as T, tempfile, json as J
    old = T.CAPTURE, T.DISC
    with tempfile.TemporaryDirectory() as d:
        for owner, sub in (('X1BTL21', 'X1BTL21_sc5_load'), ('X1BTL21', 'X1BTL218_sc24_load'),
                           ('X1STIN', 'X1BTL21_sc6_load')):        # a partner file's set under another owner
            p = os.path.join(d, 'scenes_pipe_S2', owner, sub); os.makedirs(p)
            J.dump([{'pc': '0605E000', 'state': 'f1.state'}], open(os.path.join(p, 'captures.json'), 'w'))
        try:
            T.CAPTURE, T.DISC = d, 'S2'
            got = sorted(os.path.basename(x) for x, _ in T.capture_sets('X1BTL21.BIN'))
        finally:
            T.CAPTURE, T.DISC = old
    assert got == ['X1BTL21_sc5_load', 'X1BTL21_sc6_load'], got


@case('hybrid --pack-keep: only the kept addresses become ORIG_KEPT, the address text (the section name) kept (8 Nov)')
def _():
    import hybrid
    t = 'ORIG(0x0605EEAC) void a(void) {}\nORIG(0x0605e670) void b(void) {}\nORIG(0x0605F000) void c(void) {}\n'
    out = hybrid.kept_source(t, {0x0605EEAC, 0x0605E670})
    assert 'ORIG_KEPT(0x0605EEAC) void a' in out and 'ORIG_KEPT(0x0605e670) void b' in out
    assert 'ORIG(0x0605F000) void c' in out
    # the text the OPT_ check reads: one function, up to the next ORIG
    t2 = 'ORIG(0x06061000) void f(void) {\n#if OPT_FIX\n  g();\n#endif\n}\nORIG(0x06061100) void h(void) {}\n'
    assert 'OPT_FIX' in hybrid.function_text(t2, 0x06061000)
    assert 'OPT_' not in hybrid.function_text(t2, 0x06061100) and hybrid.function_text(t2, 0x06062000) == ''


@case('hybrid/relink FN(): every FN(0x...) found with its spelling; relink\'s raw-number check skips them (9 Nov)')
def _():
    import hybrid, relink
    t = '#define f_06062144 ((s32 (*)())FN(0x06062144))\nx = FN(0x0605ea2c) + 0x0605E100; /* FN(0x0605E200) */\n'
    assert hybrid.fn_refs(t) == {'06062144': 0x06062144, '0605ea2c': 0x0605EA2C, '0605E200': 0x0605E200}, hybrid.fn_refs(t)
    assert relink.raw_refs(t, 0x06070000) == [0x0605E100], relink.raw_refs(t, 0x06070000)
    for p in (hybrid.__file__, relink.__file__):        # 9 Nov: a shell heredoc wrote \b as a backspace (0x08)
        bad = [c for c in (0, 7, 8, 11, 12) if chr(c) in open(p, encoding='utf-8').read()]
        assert not bad, f'{os.path.basename(p)}: control characters {bad}'


@case('decomp_image: a relinked file counts only with a newer passing pre-load log (9 Nov)')
def _():
    import decomp_image, tempfile, time
    old = decomp_image.SCENES
    with tempfile.TemporaryDirectory() as d:
        try:
            decomp_image.SCENES = d
            os.makedirs(os.path.join(d, 'relink', 'lockstep_preload'))
            f, log = os.path.join(d, 'relink', 'X1A.BIN'), os.path.join(d, 'relink', 'lockstep_preload', 'X1A.BIN.txt')
            open(f, 'wb').write(b'\0' * 4)
            ok = 'row 1: sc56_end.state: logic identical\n1 states, 0 with different logic\n'
            open(log, 'w').write(ok); now = time.time()
            os.utime(f, (now - 10, now - 10))
            assert decomp_image.relink_passed('X1A.BIN') == f
            os.utime(f, (now + 10, now + 10))                       # the file changed after its test
            assert decomp_image.relink_passed('X1A.BIN') is None
            os.utime(f, (now - 10, now - 10))
            open(log, 'w').write('row 1: sc56_end.state: logic DIFFERS (one run falls behind and stays behind: 1410/5 '
                                 'logic states)\n1 states, 1 with different logic (row 1)\n')
            assert decomp_image.relink_passed('X1A.BIN') is None
            os.makedirs(os.path.join(d, 'relink', 'lockstep'))      # the old whole-install log doesn't count
            open(os.path.join(d, 'relink', 'lockstep', 'X1A.BIN.txt'), 'w').write(ok)
            assert decomp_image.relink_passed('X1A.BIN') is None
        finally:
            decomp_image.SCENES = old


@case('lockstep: a hybrid that falls behind and stays behind differs (one-sided); a lone end-of-run call with identical logic doesn\'t (9 Nov)')
def _():
    import lockstep as L
    assert L.stalled(1410, 5, 470, 5) == '1410/5 logic states, 470/5 calls'       # a relinked run that stopped
    assert L.stalled(48, 5)                                                         # S2's temples
    assert L.stalled(198, 498) is None and L.ahead_words([b'x'], [b'x'], 198, 498) == '198/498 calls'   # the original waits: reported
    assert L.stalled(1447, 1458, 2257, 2267) is None and L.stalled(84, 87, 475, 504) is None   # speed
    assert L.stalled(5, 4, 21, 5) == '21/5 calls' and L.stalled(5, 4) is None
    la = [b'x'] * 3000
    assert L.calls_differ([(10, 1, 2), (2960, 3, 4)], [(40, 1, 2)], True, la, la) is None      # S1 X1BOCHIM's kind
    assert L.calls_differ([(10, 1, 2), (2000, 3, 4)], [(40, 1, 2)], True, la, la)              # not at the end


@case('lockstep --spread: the delay stubs go in (a frame callback, or in front of vector 0x40) and come back if the game clears them (23 Nov)')
def _():
    import lockstep as L
    class Host:                                  # work RAM as a dict, as the 1ST tables and vectors of a real state
        def __init__(self): self.m = {}
        def read(self, a, n): return bytes(self.m.get(a + i, 0) for i in range(n))
        def write(self, a, d): self.m.update((a + i, b) for i, b in enumerate(d))
        def r32(self, a): return int.from_bytes(self.read(a, 4), 'big')
    def fresh():
        h = Host()
        h.write(0x06000000, (0x0600094A).to_bytes(4, 'big') * 64)               # reserved vectors: the default
        h.write(L.VBLANK_IN, (0x06000840).to_bytes(4, 'big'))
        h.write(L.FRAME_TASKS + 8, (0x0605FF88).to_bytes(4, 'big') + b'\xff\xff\x01\x00')   # sc14: sc_sky_ramp
        return h
    h = fresh(); L.delay_hook(h, 630, 'frame')
    assert h.read(L.DELAY_AT, 16) == L.DELAY_FRAME_CODE + (157).to_bytes(4, 'big')
    assert h.read(L.FRAME_TASKS + 8 * 19, 8) == (L.DELAY_AT).to_bytes(4, 'big') + b'\xff\xff\x01\x00'
    assert h.read(L.FRAME_TASKS + 8, 4) == (0x0605FF88).to_bytes(4, 'big')        # the game's entries untouched
    h.write(L.FRAME_TASKS + 8 * 19, bytes(8)); L.delay_hook(h, 630, 'frame')        # cleared by the game: back
    assert h.r32(L.FRAME_TASKS + 8 * 19) == L.DELAY_AT
    h = fresh(); L.delay_hook(h, 477000, 'once')                                   # the start phase: armed once
    assert h.r32(L.DELAY_AT + 0x14) == L.DELAY_AT + 0x18 and h.r32(L.DELAY_AT + 0x18) == 119250
    h.write(L.DELAY_AT + 0x18, bytes(4)); L.delay_hook(h, 477000, 'once')          # spent by the stub: not re-armed
    assert h.r32(L.DELAY_AT + 0x18) == 0 and h.r32(L.FRAME_TASKS + 8 * 19) == L.DELAY_AT
    h = fresh(); L.delay_hook(h, 4000, 'vblank')
    assert h.r32(L.VBLANK_IN) == L.DELAY_AT and h.r32(L.DELAY_AT + 0x18) == 1000 and h.r32(L.DELAY_AT + 0x1C) == 0x06000840
    h.write(L.VBLANK_IN, (0x06000846).to_bytes(4, 'big')); L.delay_hook(h, 4000, 'vblank')   # the game sets it again
    assert h.r32(L.VBLANK_IN) == L.DELAY_AT and h.r32(L.DELAY_AT + 0x1C) == 0x06000846
    h = fresh(); h.write(L.SLAVE_JOB4, L.SLAVE_JOB4_FN.to_bytes(4, 'big')); L.delay_hook(h, 2000, 'slave')
    assert h.r32(L.SLAVE_JOB4) == L.DELAY_AT and h.r32(L.DELAY_AT + 0x1C) == L.SLAVE_JOB4_FN    # the slave's job 4
    h = fresh(); h.write(L.DELAY_AT + 8, b'\x12\x34\x56\x78')                       # vectors 16-23 in use: refused
    try: L.delay_hook(h, 250, 'frame'); assert False
    except RuntimeError: pass
    assert L.spread_perturbations(8) == L.SPREAD_ORDER[:8] and {w for w, _ in L.SPREAD_ORDER[:8]} == {'frame', 'vblank', 'once', 'slave'}


@case('lockstep --spread: within when a delay to either run removes the difference, outside when none does (23 Nov)')
def _():
    import lockstep as L
    n = sum(k for _, k in L.LOGIC)
    def run(states, byte=None):                  # logic hashes per frame; byte 0 of the logic takes the given values,
        tr, fr = [[0] for _ in range(n)], [[0] for _ in range(n)]          # the second at frame 10
        if byte: tr[0], fr[0] = list(byte), [0, 10]
        return ([bytes([s]) for s in states], tr, fr, [], [])
    ref, hyb = run([1] * 10 + [2] * 10, [0, 5]), run([1] * 10 + [3] * 10, [0, 6])
    odd = L.compare_runs(ref, hyb)[1]
    assert L.compare_runs(ref, hyb)[0] == {'values'} and odd
    same = lambda: run([1] * 10 + [2] * 10, [0, 5])
    p = ('frame', 630)
    w, why, lines = L.spread_verdict(ref, hyb, {'values'}, odd, [(p, run([1] * 10 + [3] * 10, [0, 6]))], [(p, same())])
    assert w and why.startswith('the original with +630 cycles a frame plays as the hybrid')    # rule (a)
    w, why, lines = L.spread_verdict(ref, hyb, {'values'}, odd, [(p, same())], [(p, same())])
    assert w and why.startswith('the hybrid with +630 cycles a frame plays as the original')     # rule (b)
    w, why, lines = L.spread_verdict(ref, hyb, {'values'}, odd, [(p, same())], [(p, run([1] * 10 + [4] * 10, [0, 7]))])
    assert not w and len(lines) == 2                                                             # neither
    w, why, lines = L.spread_verdict(ref, hyb, {'values'}, odd, [(p, run([1] * 10 + [4] * 10, [0, 7]))],
                                     [(p, run([1] * 10 + [5] * 10, [0, 8]))])
    assert w and 'departs from its own course' in why          # rule (c): the original departs where the hybrid does
    assert L.first_unplaced([1, 2, 3, 4], [1, 3, 2]) == 2 and L.first_unplaced([1, 2, 3], [1, 3]) is None


@case("scenes.originals: each disc's folder from the disc alone; a stale DISC never writes or prunes S3's folder (22 Nov)")
def _():
    import scenes, hashlib
    snap = lambda f: {n: hashlib.md5(open(os.path.join(f, n), 'rb').read()).hexdigest() for n in sorted(os.listdir(f))}
    disc, s3 = scenes.DISC, snap(scenes.S3_ORIGINALS)
    try:
        scenes.set_disc('S3')
        scenes.DISC = 'PD'                        # set without set_disc: ORIGINALS still S3's
        assert scenes.folders('PD')[0] != scenes.S3_ORIGINALS and scenes.folders('S3')[0] == scenes.S3_ORIGINALS
        scenes.originals('PD')
        assert snap(scenes.S3_ORIGINALS) == s3
    finally:
        scenes.DISC = disc


@case('TAIL: X1AHIRU\'s block-move copy is one while sc_movmem is linked; sources, test keys and relink (9 Nov)')
def _():
    import scenes, relink, verify_cache, tempfile
    disc, wrapped = scenes.DISC, scenes.Scenes
    try:
        scenes.set_disc('S3')
        scenes.Scenes = SCENES                                          # scene_pipe's cached analysis set aside
        sc, lib = scenes.Scenes(), scenes.Library()
        assert any(t['file'] == 'X1AHIRU.BIN' and t['addr'] == 0x06060D8C for t in lib.tails)
        assert not any('LIBTAIL' in ln for p in lib.parts if p[0] == 'text' for ln in p[3])   # sources unchanged
        present, syms, _, _ = scenes.resolve(sc, lib, 'X1AHIRU.BIN')
        assert scenes.tails(sc, lib, 'X1AHIRU.BIN', present) == {0x06060D8C}
        i = next(i for i, b in enumerate(lib.blocks) if b['name'] == 'sc_movmem')
        assert scenes.tails(sc, lib, 'X1AHIRU.BIN', {k: v for k, v in present.items() if k != i}) == set()
        assert 'TAIL(0x06060D8C)' in scenes.source(sc, lib, 'X1AHIRU.BIN', present)
        with tempfile.TemporaryDirectory() as d:
            a, b = os.path.join(d, 'a.c'), os.path.join(d, 'b.c')
            open(a, 'w', newline='\n').write('ENTRY(0x06060D8C)\nTAIL(0x06060D8C)\nMIDDLE(0x06060D90)\n')
            open(b, 'w', newline='\n').write('ENTRY(0x06060D8C)\nMIDDLE(0x06060D90)\n')
            assert verify_cache.src_sha(a) == verify_cache.src_sha(b)
            out = relink.relink('X1AHIRU.BIN', 'S3', os.path.join(d, 'X1AHIRU.BIN'))
            data, orig = open(out, 'rb').read(), open(os.path.join(scenes.ORIGINALS, 'X1AHIRU.BIN'), 'rb').read()
            k = 0x06060D8C - scenes.BASE
            assert data[k:k + 68] != orig[k:k + 68] and 'dropped 80 bytes' in open(out + '.map').readline()
    finally:
        scenes.Scenes = wrapped
        scenes.set_disc(disc)


@case('SHC\'s block move entered at its main entry where the remainder was found first: sc_movmem linked (11 Nov)')
def _():
    import scenes, relink
    disc, wrapped = scenes.DISC, scenes.Scenes
    try:
        scenes.set_disc('S3')
        scenes.Scenes = SCENES
        sc, lib = scenes.Scenes(), scenes.Library()
        f = sc.funcs['X1ASBRK3.BIN']
        assert 0x06062580 in f and 0x060625E0 in f, 'no main entry: an analysis cache from before VERSION 5?'
        assert f[0x060625E0]['sig'] == sc.funcs['X1AHIRU.BIN'][0x06060DDC]['sig']   # as where the entry came first
        present, syms, problems, _ = scenes.resolve(sc, lib, 'X1ASBRK3.BIN')
        i = next(i for i, b in enumerate(lib.blocks) if b['name'] == 'sc_movmem')
        assert not problems and 0x060625E0 in present[i]
        assert scenes.tails(sc, lib, 'X1ASBRK3.BIN', present) == {0x06062590}
        # relink's check of original code the C reaches by a name, not a number (S3 X1BUBBLE before this)
        orig = open(os.path.join(scenes.ORIGINALS, 'X1ASBRK3.BIN'), 'rb').read()
        rep = '06062580  slot    12\n'
        lines = lambda: re.finditer(r'^([0-9A-F]{8})\s+slot', rep, re.M)
        assert relink.hidden_code(orig, lines(), '', {0x060625E0}) == ['060625E0 -> 06062580']
        assert relink.hidden_code(orig, lines(), 'scs_btl329_060625E0', set()) == []   # a name, not a number
    finally:
        scenes.Scenes = wrapped
        scenes.set_disc(disc)


@case('relink first_fit: largest first into the lowest gap between the islands; None when one fits nowhere (11 Nov)')
def _():
    import relink
    place, end = relink.first_fit([('.orig.0x06000010', 8), ('.orig.0x06000000', 20)], 0x100, 0x140, [(0x110, 0x118)])
    assert place == {'.orig.0x06000000': 0x118, '.orig.0x06000010': 0x100} and end == 0x12C
    assert relink.first_fit([('.orig.0x06000000', 0x50)], 0x100, 0x140, []) is None


@case('scenes.py --pack: X1BTL319 packs with its 768-byte 0x0605EEAC kept original, its slot the original\'s bytes')
def _():
    import scenes, tempfile, lockstep
    disc = scenes.DISC
    with tempfile.TemporaryDirectory() as d:
        wrapped = scenes.Scenes
        try:
            scenes.set_disc('S3')
            old = scenes.OUT, scenes.PACK
            scenes.OUT, scenes.PACK, scenes.Scenes = d, True, SCENES     # scene_pipe's cached disc analysis set aside
            import io, contextlib
            with contextlib.redirect_stdout(io.StringIO()): scenes.build(['X1BTL319.BIN'])
            hyb = open(os.path.join(d, 'X1BTL319.BIN'), 'rb').read()
            rep = open(os.path.join(d, 'X1BTL319.BIN.txt'), encoding='utf-8').read()
            funcs = lockstep.packed_funcs(os.path.join(d, 'X1BTL319.BIN'))
            orig = open(os.path.join(scenes.ORIGINALS, 'X1BTL319.BIN'), 'rb').read()
        finally:
            scenes.OUT, scenes.PACK = old
            scenes.Scenes = wrapped
            scenes.set_disc(disc)
    assert '0605EEAC  slot   732  C   768  .orig.0x0605EEAC  -> kept original' in rep, rep[:300]
    assert not os.path.exists(os.path.join(d, 'X1BTL319.BIN.ovl'))
    o = 0x0605EEAC - scenes.BASE
    assert hyb[o:o + 732] == orig[o:o + 732]                             # the kept slot untouched
    assert 0x0605EEAC not in [f[0] for f in funcs] and any(f[2] != f[0] for f in funcs)
    # no word of the hybrid names the kept function's link address (0x025C0000 on): its callers call its slot
    assert all(not 0x025C0000 <= int.from_bytes(hyb[k:k + 4], 'big') < 0x025D0000 for k in range(0, len(hyb) - 3, 2))


@case('lockstep.install_funcs: a moved function whose code sits in a slot left original (saved inside) stays original')
def _():
    import lockstep
    base = 0x0605E000
    orig = bytes(range(256)) * 3
    hyb = bytearray(orig)
    hyb[0x000:0x040] = b'\xAA' * 0x40                     # A at 0x000 (its slot 0x000-0x080; B's code at 0x040)
    hyb[0x040:0x060] = b'\xBB' * 0x20                     # B moved into A's tail
    hyb[0x100:0x104] = b'\xA0\x00\x00\x09'                # B's slot (0x100-0x110): its jump
    hyb[0x200:0x210] = b'\xCC' * 0x10                     # C at 0x200, fits its slot
    funcs = [[base, base + 0x80, base, 0x40], [base + 0x100, base + 0x110, base + 0x40, 0x20],
             [base + 0x200, base + 0x210, base + 0x200, 0x10]]
    class H:
        def __init__(s): s.mem = {}
        def read(s, a, n):
            if a == lockstep.STACK[0]:                     # one stack word inside A: the state was saved in A
                st = bytearray(n); st[0:4] = (base + 0x10).to_bytes(4, 'big'); return bytes(st)
            return bytes(s.mem.get(a + i, orig[a + i - base] if 0 <= a + i - base < len(orig) else 0) for i in range(n))
        def write(s, a, b):
            for i, x in enumerate(b): s.mem[a + i] = x
    h, plan = H(), {}
    left = lockstep.install_funcs(h, base, bytes(hyb), orig, funcs, plan)
    assert h.read(base + 0x200, 0x10) == b'\xCC' * 0x10                  # C written
    assert h.read(base, 0x80) == orig[:0x80] and h.read(base + 0x100, 4) == orig[0x100:0x104]   # A and B original
    assert sorted(left) == [base, base + 0x100], [hex(x) for x in left]


@case('verify_cache: tools by code (docstrings and comments left out), a file by its own states, worse() (8 Nov)')
def _():
    import verify_cache as vc, tempfile
    with tempfile.TemporaryDirectory() as d:
        a, b = os.path.join(d, 'a.py'), os.path.join(d, 'b.py')
        open(a, 'w').write('"""doc"""\nx = 1  # note\ndef f():\n    """d"""\n    return x\n')
        open(b, 'w').write('"""other"""\n# more\nx = 1\ndef f():\n    return x\n')
        assert vc.code_sha(a) == vc.code_sha(b)
        open(b, 'w').write('x = 2\ndef f():\n    return x\n')
        assert vc.code_sha(a) != vc.code_sha(b)
    names = ['sc10_load.state', 'sc10_s1699_end.state', 'sc1_load.state', 'sc100_load.state', 'sc142_end.state']
    rows = {10: 'X1BTL307.BIN', 1: 'X1A.BIN', 100: 'X1B.BIN', 142: 'X1AHIRU.BIN'}
    assert vc.file_states('X1BTL307.BIN', rows, names, 'S3') == ['sc10_load.state', 'sc10_s1699_end.state']
    assert vc.file_states('X1NOROW.BIN', rows, names, 'S3') == ['sc142_end.state']      # a field file: X1AHIRU's host
    assert vc.worse('14 functions, 0 differ', '14 functions, 1 differ')
    assert not vc.worse('14 functions, 1 differ', '14 functions, 0 differ')
    assert vc.worse('3 states, 0 with different logic', 'FAILED: no result line')
    assert not vc.worse('no functions', 'no functions')


@case('call_args: the original\'s argument registers set for a call, the register jumped through left out (8 Nov)')
def _():
    import call_args, struct
    base = 0x0605E000
    # mov #3,r5 ; mov.l @(lit),r7 ; jsr @r7 ; mov #20,r4 (delay slot) ; rts ; nop ; literal 0x06070210
    code = struct.pack('>HHHHHH', 0xE503, 0xD702, 0x470B, 0xE414, 0x000B, 0x0009) + struct.pack('>I', 0x06070210)
    calls = call_args.trace(code, base, base + 12)
    assert calls == [(0x06070210, {4: 20, 5: 3})], calls
    assert call_args.nargs('0x14') == 1 and call_args.nargs('a, f(b, c)') == 2 and call_args.nargs(' ') == 0


@case('call_args --trim: a stack argument is possible after a push, a store through r15, or with a frame (X003 print_number)')
def _():
    import call_args, struct
    base = 0x0605E000
    pk = lambda *ws: struct.pack('>' + 'H' * len(ws), *ws)
    head = (0x2F86, 0x4F22)                                     # mov.l r8,@-r15 ; sts.l pr,@-r15 (the prologue)
    tail = (0x4F26, 0x000B, 0x68F6)                             # lds.l @r15+,pr ; rts ; mov.l @r15+,r8
    jsr = (0xD101, 0x410B, 0x0009)                              # mov.l @(lit),r1 ; jsr @r1 ; nop
    cases = {'none': (False, head + jsr + tail), 'push': (True, head + (0x2F16,) + jsr + (0x7F04,) + tail),
             'store @r15': (True, head + (0x2F12,) + jsr + tail),          # X003 print_number's fifth, 8 Nov
             'store @(4,r15)': (True, head + (0x1F11,) + jsr + tail), 'frame': (True, head + (0x7FF8,) + jsr + tail)}
    for name, (want, ws) in cases.items():
        code = pk(*ws)
        assert call_args.pushes_args(code, base, base + len(code)) == want, name


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('-k'); ap.add_argument('--fast', action='store_true')
    a = ap.parse_args()
    bad = 0
    for name, slow, f in CASES:
        if a.k and a.k.lower() not in name.lower(): continue
        if slow and a.fast: continue
        t = time.time()
        try:
            f(); res = 'ok'
        except Exception as e:
            bad += 1; res = 'FAILED: ' + (str(e) or traceback.format_exc(limit=1).strip().splitlines()[-1])[:300]
        print(f'{res[:6]:6s} {time.time() - t:5.1f} s  {name}' + ('' if res == 'ok' else '\n         ' + res), flush=True)
    print(f'{len(CASES)} cases, {bad} failed')
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
