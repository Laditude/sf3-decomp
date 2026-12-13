"""The options pages, phase 2a (options2a, 27 Nov 2026; options.h OPT_MENU_*, config_page.h): each built row's effect, measured
in sh2emu on the user's real-play Beetle states (Work/states: GS-9203_V1.001 b10.state3, a ship's cabin with X008 loaded;
state5, a battle), the row's value planted where the options pages store it (SYNTHETIC: the value byte, as x018_cfg_store
writes it; for the text rows also the text stream). Two builds of the modules (tools/decomp/build_modules.py: packed, X008
with its overflow code in cartridge RAM, as it doesn't pack with CONFIG_PAGE):
    ref: CONFIG_PAGE, BATTLE_TINTS, SCENARIO_BANKS (the pages without the 2a rows: the original's behaviour)
    on:  the same + every 2a row (MENU_INSTANT_TEXT, MENU_TEXT_PAUSE, MENU_SKY_TINT, MENU_TINT_STRENGTH, MENU_SOUND_MUTE, the
         three sound rows, MENU_AUTO_ZOOM, MENU_AUTO_ORIENTATE) and CAMERA_MEMORY (menu-auto-orientate's)

    python -I emu/options2a_test.py [text sounds mute tints camera] [--out DIR] [--no-build]

text (X003 on state3): a message (SYNTHETIC codes, ASCII as the translated discs' text, handed to x003_expand 0x060398B4 by
   its x003_code 0x060392CC, stubbed) expanded into the buffer and typed by x003_task 0x060379D8 a frame at a time in a window
   (0x06037000, stream 0x06037650): 60 characters on three lines; the frames until the last character at Normal, Fastest and
   Instant (Message Speed +0xFC 1, 3, 4). Then with the pause codes 4 (60 frames), 5 (15 or a button) and 6 (60 or a button)
   and a code 14 with its two numbers: the buffer x003_expand writes and the frames each code holds the stream with Text
   Pause On / Story / Off (+0x118's low nibble), Story in and out of a cutscene (story flag 0x116), and the ref build.
sounds (1ST s1st_sound 0x060128E8 on state5): a jingle (0x105), the four interface effects' first and last (0x200, 0x203)
   and a map effect (0x219) asked for in a town (flag 0x103 clear), on the battle map (set) and in a combat scene
   (0x0601621C 1), with each sound row On and Off (flag byte 0x3A): queued or not (the effect queue's write index 0x0602387C).
mute (1ST): the pump (0x0601293C) taking a queued 0xF4 / 0xF5 with Sound Channel +0xFD 2 (Mute) or 1: the driver commands it
   writes into sound RAM's queue (command 0x82 and its volume); the movie players' stream start (0x06018230) and the stream
   stop (0x06018424) with and without Mute.
tints (X014 x014_scenery_init 0x060901BC on state5): the combat lighting's ramps 1 and 15 for the Ruins of the Wise (S3 map
   0x1AC) and an untinted S3 map (0x19D) with Sky Tint 0-10 and Tint Strength 0, 5, 10, 15, against the formula (each channel
   v x f' >> 15 held to 31, f' = 0x8000 + (f - 0x8000) x s / 10 truncated, the PD's ten factor rows for Sky Tint 1-10).
camera: X007 x007_map_return 0x060568B0 (after a combat scene) on state5, X022 x022_begin / x022_end (a cutscene, the camera
   turned in between) on state5, X008 x008_map_enter 0x060561E8 (a map load) on state3: the yaw written (X005's camera
   0x060418C2 and the camera block's +2) with Auto Orientate unset, Off and On, against the ref build.
Writes OUT/report.txt; exit 0 when every check passes."""
import os, sys, subprocess, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path[:0] = [HERE, os.path.join(ROOT, 'tools'), os.path.join(ROOT, 'tools', 'sh2')]
from beetle import load                      # noqa: E402
from harness import COMMON_STUBS             # noqa: E402
import funcdiff as F                         # noqa: E402

W = os.environ.get('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
FIELD = W + '/states/GS-9203_V1.001 b10.state3'
BATTLE = W + '/states/GS-9203_V1.001 b10.state5'
BASES = {'1ST': 0x06004000, 'X003': 0x06036800, 'X007': 0x06054500, 'X008': 0x06054500, 'X014': 0x06088000, 'X022': 0x06070000}
REF = ['CONFIG_PAGE', 'BATTLE_TINTS', 'SCENARIO_BANKS']
ROWS = ['MENU_MESSAGE_SPEED', 'MENU_INSTANT_TEXT', 'MENU_TEXT_PAUSE', 'MENU_SKY_TINT', 'MENU_TINT_STRENGTH', 'MENU_SOUND_CHANNEL',
        'MENU_SOUND_MUTE', 'MENU_BATTLE_SOUNDS', 'MENU_MENU_SOUNDS', 'MENU_MAP_SOUNDS', 'MENU_AUTO_ZOOM', 'MENU_AUTO_ORIENTATE',
        'CAMERA_MEMORY']
FLAGS, GSP, TEXT_BUF, STREAMS = 0x06030FA0, 0x0602A054, 0x0603C660, 0x0603C160
lines, checks = [], []


def say(t):
    lines.append(t); print(t, flush=True)


def check(ok, what):
    say(('ok    ' if ok else 'FAIL  ') + what); checks.append(bool(ok))


def build(out, name, opts):
    d = os.path.join(out, name)
    env = dict(os.environ, SF3_WORK=W, HYBRID_EXTRA_CFLAGS='-I' + os.path.relpath(os.path.join(W, 'banks', 'layer'), ROOT).replace('\\', '/'))
    for mods, pack in ((['1ST', 'X003', 'X007', 'X014', 'X022'], ['--pack', '--pack-keep']), (['X008'], [])):
        p = subprocess.run([sys.executable, '-I', os.path.join(ROOT, 'tools', 'decomp', 'build_modules.py')] + pack +
                           ['--opt', ','.join(opts), '--out', d] + mods, cwd=ROOT, env=env, capture_output=True, text=True)
        say(f'build {name} ({"packed" if pack else "overflow"}): ' + (p.stdout.strip().splitlines() or ['?'])[-1])
        if p.returncode: say(p.stdout[-2000:] + p.stderr[-2000:]); sys.exit(2)
    return d


class Seq:
    """a state with built modules written in; functions called one after another, memory carried over (a frame each for a
    task). The common stubs (frame waits, loads, the sound request) stay, but for the function under test"""
    CACHE = {}

    def __init__(self, state, d, mods):
        key = (state, d, tuple(mods))
        if key not in Seq.CACHE:                           # (the state loaded and the modules written once; each case
            c, _ = load(state)                             # starts from a copy of that memory)
            c.stubs.update(COMMON_STUBS)
            for m in mods:
                p = os.path.join(d, m + '.BIN')
                c.write_bytes(BASES[m], open(p, 'rb').read())
                for a, data in F.overflow(p): c.write_bytes(a, data)
            Seq.CACHE[key] = (c, [bytes(r.b) for r in c.regions], dict(c.sparse), list(c.r), dict(c.stubs))
        c, snap, sparse, regs, stubs = Seq.CACHE[key]
        del c.regions[len(snap):]
        for r, b in zip(c.regions, snap): r.b[:] = b
        c.sparse, c.r[:], c.stubs = dict(sparse), list(regs), dict(stubs)
        c.write_hook = c.read_hook = None
        c.trace = None
        self.c = c
        self.gs = self.c.rl(GSP)
        self.io = []

    def call(self, fn, *args, steps=20_000_000, log_io=False):
        c = self.c
        saved = c.stubs.pop(fn, None)
        c.steps, c.max_steps = 0, steps
        c.write_hook = (lambda a, n, v: self.io.append((a, n, v)) if not 0x06000000 <= a < 0x06100000 and not 0x00200000 <= a < 0x00300000 else None) if log_io else None
        try:
            return c.call(fn, *args, sp=0x060FF400)
        finally:
            c.write_hook = None
            if saved: c.stubs[fn] = saved

    def flag(self, n, on):
        b = self.c.rb(FLAGS + (n >> 3))
        self.c.wb(FLAGS + (n >> 3), b | 1 << (n & 7) if on else b & ~(1 << (n & 7)) & 0xFF)


# ---- text -------------------------------------------------------------------------------------------------------------
def text_codes(pauses=False):
    """a message as x003_code hands it to x003_expand: 3 lines of 20 ASCII characters (2 spaces each), new lines (3), the
    last waiting for a button (1); with PAUSES code 4, 5 and 6 at the lines' ends and code 14 (x, with its two numbers 5
    and 4, which must pass as they are) before the last line"""
    words = ['Message', 'Speed', 'in', 'a', 'window', 'of', 'three', 'lines', 'typed', 'here']
    out = []
    for ln in range(3):
        if pauses and ln == 2: out += [14, 5, 4]
        s = ' '.join(words[(ln * 3 + k) % len(words)] for k in range(3))[:20].ljust(20, '.')
        out += [ord(ch) for ch in s]
        if pauses: out += [(4, 5, 6)[ln]]
        out.append(3 if ln < 2 else 1)
    return out


def type_text(d, speed, pause=None, cutscene=False, pauses=False, limit=400):
    """(frames to the last character, {pause code: frames the stream was held at it}, the codes x003_expand put in the
    buffer) of a message expanded (X003 0x060398B4, its x003_code 0x060392CC answering text_codes) and typed frame by frame"""
    s = Seq(FIELD, d, ['X003'])
    c = s.c
    c.write_bytes(STREAMS, bytes(96))
    win = s.call(0x06037000, 0x60, 0x80, 0xB0, 0x40, 0)
    for o in (34, 48, 50, 52): c.ww(win + o, 0)        # (the opening's counts: drawn at once)
    c.wb(s.gs + 0xFC, speed)
    if pause is not None: c.wb(s.gs + 0x118, (c.rb(s.gs + 0x118) & 0xF0) | (pause + 1))
    s.flag(0x116, cutscene)
    c.ww(0x060214AC, 0)                                 # no button held
    codes, n = text_codes(pauses), [0]
    def code(cpu):
        cpu.r[0] = codes[min(n[0], len(codes) - 1)]; n[0] += 1
    mod = open(os.path.join(d, 'X003.BIN'), 'rb').read()
    for a in {0x060392CC, F.jump_target(mod, BASES['X003'], 0x060392CC)} - {None}: c.stubs[a] = code
    c.wl(0x0603C64C, 0x10)
    start = s.call(0x060398B4)
    end = c.rl(0x0603C64C)
    put = [c.rw(TEXT_BUF + 2 * i) for i in range(start, end)]
    rec = s.call(0x06037650, win, start, 0, 0)
    last = end - 1
    held = {}
    for f in range(1, limit):
        s.call(0x060379D8)
        i = c.rl(rec + 12)
        k = c.rw(TEXT_BUF + 2 * i)
        if k in (4, 5, 6): held[k] = held.get(k, 0) + 1
        if i == last: return f, held, put
    return None, held, put


def t_text(dr, do):
    say('--- text: Message Speed\'s Instant, Text Pause (X003 x003_task a frame at a time; state3; SYNTHETIC stream)')
    res = {}
    for sp in (1, 3, 4):
        res[sp] = type_text(do, sp)[0]
        say(f'on build, speed {sp}: the last of 60 characters (3 lines) typed after {res[sp]} frames')
    r4 = type_text(dr, 4)[0]
    say(f'ref build (no Instant row), speed 4: {r4} frames')
    check(res[4] == 1, f'Instant: the whole window in 1 frame ({res[4]}); Fastest {res[3]}, Normal {res[1]}')
    check(res[3] and res[3] > 1 and res[1] > res[3], f'Fastest and Normal as before: {res[3]} and {res[1]} frames')
    rf3 = type_text(dr, 3)[0]
    check(rf3 == res[3], f'Fastest the same with and without the row: ref {rf3}, on {res[3]}')
    for sp in (4, 3):
        for mode, cut, want in ((None, False, 'on'), (2, False, 'on'), (1, True, 'on'), (1, False, 'off'), (0, True, 'off'), (0, False, 'off')):
            f, held, put = type_text(do, sp, mode, cut, pauses=True)
            exp = {4: 60, 5: 15, 6: 60} if want == 'on' else {}
            full = text_codes(True)
            want_put = full if want == 'on' else [k for i, k in enumerate(full) if k not in (4, 5, 6) or full[i - 1] == 14 or full[i - 2] == 14]
            lab = {None: 'unset (On)', 2: 'On', 1: 'Story', 0: 'Off'}[mode]
            check(held == exp and f is not None and put == want_put,
                  f'speed {sp}, Text Pause {lab}, {"in" if cut else "outside"} a cutscene: the pause codes '
                  f'{"kept" if want == "on" else "left out"} by x003_expand (the buffer as expected, code 14\'s 5, 4 kept: {put == want_put}); '
                  f'frames held at codes 4 / 5 / 6 {held.get(4, 0)} / {held.get(5, 0)} / {held.get(6, 0)} (expected {exp.get(4, 0)} / '
                  f'{exp.get(5, 0)} / {exp.get(6, 0)}); the last character after {f} frames')
    f, held, put = type_text(dr, 4, 0, False, pauses=True)
    check(held == {4: 60, 5: 15, 6: 60} and put == text_codes(True),
          f'ref build (no row), Text Pause Off planted: the original\'s buffer and pauses {held}')


# ---- sounds -----------------------------------------------------------------------------------------------------------
SND_EW, SND_LOCK = 0x0602387C, 0x060238C4


def queued(d, sid, ctx, rows):
    s = Seq(BATTLE, d, ['1ST'])
    c = s.c
    s.flag(0x103, ctx != 'town')
    c.wl(0x0601621C, 1 if ctx == 'combat' else 0)
    b = 0
    for k, sh in (('battle', 2), ('menu', 4), ('map', 6)):
        b |= (rows.get(k, -1) + 1) << sh                 # value + 1 (0: the default, On)
    c.wb(FLAGS + 0x3A, b)
    c.wl(SND_LOCK, 0)
    w0 = c.rl(SND_EW)
    s.call(0x060128E8, sid)
    return c.rl(SND_EW) != w0


def t_sounds(dr, do):
    say('--- sounds: Battle / Menu / Battle Map Sounds (1ST s1st_sound; state5; the context and the rows\' byte planted)')
    ids = {0x105: 'jingle 0x105', 0x200: 'cursor 0x200', 0x203: 'window 0x203', 0x219: 'effect 0x219'}
    def want(sid, ctx, off):
        if sid <= 0x1FF: return off != 'map'
        if ctx == 'combat': return off != 'battle'
        if sid <= 0x203: return off != 'menu'
        if ctx == 'map': return off != 'map'
        return True
    bad = []
    n = 0
    for sid in ids:
        for ctx in ('town', 'map', 'combat'):
            for off in (None, 'battle', 'menu', 'map'):
                rows = {off: 0} if off else {}
                q = queued(do, sid, ctx, rows); n += 1
                if q != want(sid, ctx, off): bad.append((ids[sid], ctx, off, q))
                if off and not queued(dr, sid, ctx, rows): bad.append(('ref', ids[sid], ctx, off))
    check(not bad, f'{n} cases (4 ids x town / battle map / combat scene x every row On, then each Off): queued exactly as the '
          f'rows say (a jingle by Battle Map; in a combat scene every effect by Battle; 0x200-0x203 by Menu; others on the '
          f'battle map by Battle Map; the ref build queues them all){"" if not bad else ": WRONG " + str(bad[:8])}')
    for sid, ctx, off in ((0x200, 'town', 'menu'), (0x219, 'map', 'map'), (0x219, 'combat', 'battle'), (0x105, 'town', 'map')):
        say(f'   e.g. {ids[sid]} in {ctx}, {off} Off: {"queued" if queued(do, sid, ctx, {off: 0}) else "not queued"}; '
            f'On: {"queued" if queued(do, sid, ctx, {off: 1}) else "not queued"}')


# ---- mute -------------------------------------------------------------------------------------------------------------
class SMPCBytes(bytearray):
    """the SMPC's registers: the status flag (SF, +0x63) reads 0 again once written (the command done at once)"""
    def __setitem__(self, k, v):
        bytearray.__setitem__(self, k, v)
        bytearray.__setitem__(self, 0x63, 0)


def driver_cmds(io):
    """the driver commands written in sound RAM's queue: [(command, first parameter)] in order (the word at +0 is written
    last, after the parameters from +2)"""
    out, params = [], {}
    for a, n, v in io:
        if not 0x05A00000 <= a < 0x05B00000: continue
        if n == 1: params[a] = v
        if n == 2 and v & 0xFF == 0 and v >> 8 >= 0x80: out.append((v >> 8, params.get(a + 2)))
    return out


def mute_seq(d, fd, ids=(), call=None):
    s = Seq(BATTLE, d, ['1ST'])
    c = s.c
    c.map(0x00100000, 0x80).b = SMPCBytes(0x80)
    c.wb(s.gs + 0xFD, fd)
    c.wl(SND_LOCK, 0); c.wl(0x06028318, 0)                  # (no jingle running)
    c.wl(0x06023878, c.rl(SND_EW))                          # (the effect queue empty)
    for i, sid in enumerate(ids): c.wl(0x06023880 + 4 * i, sid)
    c.wl(0x06023870, 0); c.wl(0x06023874, len(ids))
    c.wl(0x060239BC, 0)                                     # (the library not busy)
    if call:
        s.call(*call, log_io=True)
    else:
        for _ in ids: s.call(0x0601293C, log_io=True)
    return driver_cmds(s.io)


def t_mute(dr, do):
    say('--- mute: Sound Channel\'s Mute (1ST; state5): the driver commands written to sound RAM\'s queue')
    for b, lab in ((do, 'on'), (dr, 'ref')):
        for fd, sid in ((2, 0xF4), (1, 0xF4), (0, 0xF5)):
            got = mute_seq(b, fd, [sid])
            exp = ([(0x82, 0 if fd == 2 else 15)] if lab == 'on' else [])
            check(got == exp, f'{lab} build, +0xFD {fd} ({["Mono", "Stereo", "Mute"][fd]}), the pump takes {sid:#x}: commands {[(hex(k), p) for k, p in got]} '
                  f'(expected {[(hex(k), p) for k, p in exp]}: master volume {"0" if exp and exp[0][1] == 0 else "15" if exp else "not sent"})')
    scr = 0x060E0000
    for b, lab in ((do, 'on'), (dr, 'ref')):
        for fd in (2, 1):
            st = mute_seq(b, fd, call=(0x06018230, scr, scr + 0x20))
            sp = mute_seq(b, fd, call=(0x06018424, 0))
            mute = lab == 'on' and fd == 2
            e1 = [(0x82, 15), (0x85, st[-1][1] if st else None)] if mute else [(0x85, st[-1][1] if st else None)]
            e2 = [(0x86, 0), (0x82, 0)] if mute else [(0x86, 0)]
            check(st == e1 and sp == e2, f'{lab} build, +0xFD {fd}: a film\'s stream start (0x06018230) {[hex(k) for k, _ in st]} '
                  f'{"(master 15 first: the film heard)" if mute else ""}; its stop (0x06018424) {[(hex(k), p) for k, p in sp]}'
                  f'{" (master 0 again)" if mute else ""}')


# ---- tints ------------------------------------------------------------------------------------------------------------
PDROWS = [(0x7333, 0x7333, 0x8000), (0x7333, 0x6666, 0x6666), (0x7333, 0x7333, 0x7333), (0x8000,) * 3, (0x8000,) * 3,
          (0x7333, 0x8000, 0x7333), (0x8000, 0x4000, 0x4000), (0x8000, 0x7333, 0x8000), (0x8000, 0x7333, 0x8000), (0x7333,) * 3]
RUINS = (0x4000, 0x8000, 0x4000)


def bank_byte():
    """the active bank's byte (banks.h BANK_ACTIVE: bank_campaign + 1, from the layer's banks_map.h)"""
    for ln in open(os.path.join(W, 'banks', 'layer', 'banks_map.h'), encoding='utf-8'):
        if ln.startswith('#define BANKSYM_bank_campaign '): return int(ln.split()[2], 16) + 1


def ramps(d, map_, sky=None, strength=None, battle=0x6E):
    s = Seq(BATTLE, d, ['X014'])
    c = s.c
    c.wb(bank_byte(), 0)                                   # (S3's bank: the state is S3's own)
    c.ww(s.gs + 0x1A, map_); c.ww(s.gs + 0x18, battle)
    c.wb(FLAGS + 0x38, (c.rb(FLAGS + 0x38) & 0xF0) | (0 if sky is None else sky + 1))
    c.wb(FLAGS + 0x39, (c.rb(FLAGS + 0x39) & 0xE0) | (0 if strength is None else strength + 1))
    s.call(0x060901BC, map_)
    out = {}
    for k in (1, 15):
        p = c.rl(0x0609A91C + 4 * k)
        out[k] = [c.rw(p + 2 * i) for i in range(32)]
    return out


def scaled(f, t):
    if t != 10:
        q = abs((f - 0x8000) * t) // 10
        f = 0x8000 + (q if f >= 0x8000 else -q)
    return max(f, 0)


def tinted(grey, f, t):
    fr, fg, fb = (scaled(x, t) for x in f)
    ch = lambda v, x: min(31, v * x >> 15)
    return {k: [(w & 0x8000) | ch(w >> 10 & 31, fb) << 10 | ch(w >> 5 & 31, fg) << 5 | ch(w & 31, fr) for w in v] for k, v in grey.items()}


def t_tints(dr, do):
    say('--- tints: Sky Tint and Tint Strength (X014 x014_scenery_init; state5): ramps 1 and 15 against the formula')
    ref_r = ramps(dr, 0x1AC)
    grey_r = {k: [(w & 0x8000) | (w >> 5 & 31) * 0x421 for w in v] for k, v in ref_r.items()}     # (the green channel: untinted)
    check(tinted(grey_r, RUINS, 10) == ref_r, 'ref build: the Ruins of the Wise\'s ramps are the greys x (0x4000, 0x8000, 0x4000), S3\'s own row')
    check(ramps(do, 0x1AC) == ref_r, 'on build, Sky Tint and Tint Strength unset (0, 10): the Ruins exactly as the ref build')
    for t in (0, 5, 10, 15):
        got = ramps(do, 0x1AC, None, t)
        check(got == tinted(grey_r, RUINS, t), f'Ruins of the Wise, Tint Strength {t}: ramp 1 {[hex(x) for x in got[1][:3]]}.. '
              f'= the greys x ({scaled(RUINS[0], t):#x}, {scaled(RUINS[1], t):#x}, {scaled(RUINS[2], t):#x})')
    plain = ramps(dr, 0x19D, battle=5)
    check(ramps(do, 0x19D, 0, None, battle=5) == plain, 'an untinted S3 map (0x19D), Sky Tint 0: untinted, as the ref build')
    bad = []
    for k in range(1, 11):
        for t in (10, 5, 15):
            if ramps(do, 0x19D, k, t, battle=5) != tinted(plain, PDROWS[k - 1], t): bad.append((k, t))
    check(not bad, f'map 0x19D, Sky Tint 1-10 x Tint Strength 10, 5, 15 (30 cases): the PD\'s row k scaled{"" if not bad else ": WRONG " + str(bad)}')
    got = ramps(do, 0x1AC, 7, 10)
    check(got == tinted(grey_r, PDROWS[6], 10), f'Ruins of the Wise, Sky Tint 7: the PD\'s row 7 (0x8000, 0x4000, 0x4000) replaces its own '
          f'(round 40 K1, Sky Tint wins): ramp 1 {[hex(x) for x in got[1][:3]]}..')


# ---- camera -----------------------------------------------------------------------------------------------------------
def orient(s, v):
    c = s.c
    c.wb(FLAGS + 0x38, (c.rb(FLAGS + 0x38) & 0x3F) | (0 if v is None else (v + 1) << 6))


def yaws(s):
    c = s.c
    return c.rw(c.rl(0x0603CA20) + 2), c.rw(c.rl(0x0603CA80) + 2)


def t_camera(dr, do):
    say('--- camera: Auto Orientate (and camera memory, its Off): a battle start and after a combat scene, a cutscene, a map load')
    lab = {None: 'unset (Off)', 0: 'Off', 1: 'On'}
    for b, name in ((dr, 'ref'), (do, 'on')):
        for v in ((None,) if name == 'ref' else (None, 0, 1)):
            for combat in (False, True):                    # flag 0x137: x007_battle sets it just before the call after a combat scene
                s = Seq(BATTLE, b, ['X007'])
                c = s.c
                c.ww(s.gs + 0x114, 0x1234); c.ww(s.gs + 0x116, 0x0A00)
                orient(s, v)
                s.flag(0x137, combat)
                s.call(0x060568B0, c.rw(s.gs + 0x100))
                y = yaws(s)
                exp = 0x0E00 if name == 'ref' else 0x1234 if v == 1 and not combat else 0x1200
                check(y == (exp, exp), f'x007_map_return ({"after a combat scene" if combat else "a battle start"}), {name} build, Auto Orientate {lab[v]}: '
                      f'the yaw {y[0]:#06x}, the block\'s {y[1]:#06x} '
                      f'(expected {exp:#06x}: {"+0x116 + 0x400, the original" if name == "ref" else "the Y angle +0x114" if exp == 0x1234 else "+0x116 + 0x800, camera memory"})')
    for b, name in ((dr, 'ref'), (do, 'on')):
        for v in ((None,) if name == 'ref' else (None, 0, 1)):
            s = Seq(BATTLE, b, ['X022'])
            c = s.c
            c.ww(s.gs + 0x114, 0x1234)
            orient(s, v)
            c.ww(c.rl(0x0603CA20) + 2, 0x1800)              # the player's view before the cutscene
            s.flag(0x138, True)                             # (SYNTHETIC: the loads done, as X002 export 68 leaves it)
            s.call(0x0607055C)
            c.ww(c.rl(0x0603CA20) + 2, 0x3000)              # the cutscene turned the camera
            s.call(0x060706A8)
            y = yaws(s)
            exp = 0x3000 if name == 'ref' else 0x1800       # (AO1 "A)", 13 Dec 2026: On no longer turns at a cutscene's end)
            check(y[1] == exp, f'x022_begin / x022_end, {name} build, Auto Orientate {lab[v]}: the block\'s yaw {y[1]:#06x} after the end '
                  f'(the view eases to it; expected {exp:#06x}: {"where the cutscene left it, the original" if name == "ref" else "the yaw from before the cutscene"})')
    for b, name in ((dr, 'ref'), (do, 'on')):
        for v in ((None,) if name == 'ref' else (None, 0, 1)):
            for arrival in (False, True):                   # flag 0x12F: X002's x002_area sets it when the scene row's area changed
                s = Seq(FIELD, b, ['X008'])
                c = s.c
                c.ww(s.gs + 0x114, 0x1234); c.ww(s.gs + 0x116, 0x0A00)
                orient(s, v)
                s.flag(0x12F, arrival)
                s.call(0x060561E8, c.rl(0x0605E024))
                y = yaws(s)[0]
                exp = 0x1234 if (name == 'on' and v == 1 and arrival) else 0x1200
                check(y == exp, f'x008_map_enter ({"a new area" if arrival else "a door within the area"}), {name} build, Auto Orientate {lab[v]}: '
                      f'the yaw {y:#06x} (expected {exp:#06x}: {"the Y angle" if exp == 0x1234 else "the entry\'s +0x116 + 0x800, the original"})')


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('parts', nargs='*', default=['text', 'sounds', 'mute', 'tints', 'camera'])
    ap.add_argument('--out', default=os.path.join(W, 'tmp', 'options2a', 'test'))
    ap.add_argument('--no-build', action='store_true')
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    if a.no_build:
        dr, do = os.path.join(a.out, 'ref'), os.path.join(a.out, 'on')
    else:
        dr, do = build(a.out, 'ref', REF), build(a.out, 'on', REF + ROWS)
    for p in a.parts:
        {'text': t_text, 'sounds': t_sounds, 'mute': t_mute, 'tints': t_tints, 'camera': t_camera}[p](dr, do)
    say('PASS' if checks and all(checks) else 'FAIL')
    open(os.path.join(a.out, 'report.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')
    sys.exit(0 if checks and all(checks) else 1)


if __name__ == '__main__':
    main()
