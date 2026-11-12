"""Complete S1's tests (the scenario layer's prototype, docs/SCENARIO_BANKS.md; 12 Nov 2026): S1's scenes on the decomp
engine with OPT_SCENARIO_BANKS and no cartridge (tools/decomp/banks_build.py image), against the reference for S1 on
S3's engine, the unified image (Work/images/unified131.cue: SF3X's build, the cartridge on), used only to test.

    python -I emu/banks_s1test.py boot IMAGE.cue --tag TAG [--cart none|4mb] [--frames 30000]
    python -I emu/banks_s1test.py base --tag TAG                  (after boot: a state where the field takes a request)
    python -I emu/banks_s1test.py rows REF_TAG IMAGE_TAG [ROW,...] [--frames 3000] [--jobs 4]
    python -I emu/banks_s1test.py summary IMAGE_TAG                (every row's verdict with its file and kind)

**boot**: power-on with emu/bootstep.py's title input (confirm tapped every 20 game frames; Start every 120 from game
frame 900 until a bank's scene table is in, i.e. through the title, Gabriel's room, the file menu's Begin, the name
entry and, on the unified image, the scenario question's first answer, Scenario 1), then confirm only. Every scene
change is logged (frame, the scene table X002 reads, scene, entry) with a screenshot and a state, and the run is
watched for a stop (the same picture for 3,000 frames). OUT/TAG/boot.txt, scene_<k>.state/.png.

**base**: from the boot's first S1 state where the player has the field (the first state after the opening's
scenes), confirm tapped every 40 frames until a probe request is taken within 3 frames (scene_states.make_base's
method): OUT/TAG/base.state.

**rows**: each S1 row requested from both sides' bases, the random seed the same, FRAMES played with lockstep.py's
auto input, the logic compared as game_lockstep.py does. The two bases come from two new games on two engines (the
new game's stat rolls differ with timing), so the image's base gets the reference base's logic bytes first
(lockstep.LOGIC: the records, the game state, the flags) - a SYNTHETIC state, labelled so in the results; the game
state's version word (+0: 0xF331 on the unified image, S1's own 0xF310 here, a provisional choice) and the map's file
id (+0x1A: each disc numbers its files its own way) are left out of the comparison. OUT/<IMAGE_TAG>/rows/<row>.txt, summary.txt. Output folder: Work/banks/test.
"""
import os, re, sys, json, struct, hashlib, argparse, subprocess, tempfile, concurrent.futures
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from paths import WORK
# the emulator helpers as committed (tools/decomp/banks_build.py's frozen copy): lockstep.py is being changed by
# another session meanwhile
sys.path.insert(0, os.path.normpath(os.path.join(HERE, '..', '..', 'sf3sync_banks_ref', 'emu')))

OUT = os.path.join(WORK, 'banks', 'test')
REF_CUE = os.path.join(WORK, 'images', 'unified131.cue')
GS, FIELD, TABLE = 0x0602A054, 0x0602A06C, 0x06030260
S3_TABLE = 0x0602F7D0
NOT_S1 = {0, S3_TABLE, 0x027E0000}             # the scene tables of S3: X002's own; SF3X's copy in the cartridge
STILL = 3000                                   # frames the picture may stay the same (a stop)
SEED = b'\x12\x34\x56\x78'
CARTS = {'none': 'None', '4mb': 'Extended RAM (4MB)'}
MASK = [(0x06030C50, 4),                       # the game state's version word (see above)
        (0x06030C6A, 2)]                       # +0x1A: the map's file id (each disc's own numbering)
WATCH = [(0x060FA000, 0x2440), (0x06023B04, 2)]


def host(cue, cart, second=False):
    from libretro_host import Host, POKE_CORE
    import lockstep
    core = lockstep.second_core(POKE_CORE) if second else POKE_CORE
    h = Host(core=core, options={'beetle_saturn_cart': CARTS[cart]}, saves=tempfile.mkdtemp(prefix='bram_'))
    h.load_game(cue)
    return h


def where(h):
    gs = h.r32(GS)
    if not 0x06000000 <= gs < 0x06100000: return None
    return h.r32(TABLE), h.r16(gs + 0x10), h.r16(gs + 0x12)


def boot(a):
    from libretro_host import PAD
    import lockstep
    out = os.path.join(OUT, a.tag)
    os.makedirs(out, exist_ok=True)
    h = host(a.image, a.cart)
    g, raw, stall, inbank, last, k, lines, still, lastpic = 0, None, 0, None, None, 0, [], 0, None
    for f in range(a.frames):
        w = where(h)
        if inbank is None and w and w[0] not in NOT_S1: inbank = f
        h.buttons = {PAD['B']} if g % 20 in range(10, 13) else set()
        if inbank is None and g > 900 and g % 120 in range(60, 64): h.buttons = h.buttons | {PAD['START']}
        h.run(1)
        cur = h.r32(lockstep.GAME_FRAME)
        d = 0 if raw is None else (cur - raw) & 0xFFFFFFFF
        raw = cur
        g += d if d <= 8 else 1
        stall = 0 if d else stall + 1
        if stall >= 8 and stall % 2 == 0: g += 1
        pic = hashlib.sha1(bytes(h.frame[0])).digest() if getattr(h, 'frame', None) else None
        still = still + 1 if pic == lastpic else 0
        lastpic = pic
        w = where(h)
        if w and w != last:
            ln = f'frame {f}: table {w[0]:08X} scene {w[1]} entry {w[2]}'
            if w[0] not in NOT_S1 and w[1] != (last or (0, -1))[1]:
                h.save_state(os.path.join(out, f'scene_{k}.state'))
                try: h.screenshot(os.path.join(out, f'scene_{k}.png'))
                except Exception: pass
                ln += f' -> scene_{k}'
                k += 1
            lines.append(ln); print(ln, flush=True)
            last = w
        if f % 1000 == 999:
            try: h.screenshot(os.path.join(out, f'f{f + 1}.png'))
            except Exception: pass
        if still >= STILL:
            lines.append(f'frame {f}: STOPPED (the same picture for {STILL} frames)'); print(lines[-1]); break
    h.save_state(os.path.join(out, 'boot_end.state'))
    lines.append(f'end at frame {f}: {where(h)}; in a bank from frame {inbank}')
    open(os.path.join(out, 'boot.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')
    print(lines[-1])


def request(h, scene, entry=0):
    gs = h.r32(GS)
    h.write(gs + 0x10, struct.pack('>HH', scene, entry))
    h.write(h.r32(FIELD) + 4, struct.pack('>I', 999))


def taken(h):
    return h.r32(h.r32(FIELD) + 4) != 999


def base(a):
    """from the boot's states after the opening (the last saved), the first frame where a probe request is taken"""
    from libretro_host import PAD
    out = os.path.join(OUT, a.tag)
    meta = json.load(open(os.path.join(out, 'meta.json'))) if os.path.exists(os.path.join(out, 'meta.json')) else {}
    cart = meta.get('cart', a.cart)
    h = host(meta.get('image', a.image), cart)
    start = a.start or os.path.join(out, 'boot_end.state')
    h.load_state(open(start, 'rb').read()); h.run(2)
    for f in range(0, 12000, 40):
        cand = h.state_bytes()
        request(h, a.probe)
        h.buttons = set(); h.run(3)
        if taken(h):
            h.load_state(cand)
            open(os.path.join(out, 'base.state'), 'wb').write(cand)
            h.screenshot(os.path.join(out, 'base.png'))
            print(f'base: {f} frames after {os.path.basename(start)}: {where(h)}'); return
        h.load_state(cand)
        menu = h.read(0x060304BB, 1)[0]
        h.buttons = {PAD['A']} if menu else {PAD['B']}
        h.run(3); h.buttons = set(); h.run(37)
    sys.exit('no frame within 12000 where the field loop takes a request')


def play(h, blob, row, frames, logic_from=None, shot=None):
    import lockstep
    h.load_state(blob)
    if logic_from:                                    # the synthetic base: the reference's logic bytes
        for (x, n), b in zip(lockstep.LOGIC, logic_from):
            keep = h.read(MASK[0][0], 4)
            h.write(x, b)
            h.write(MASK[0][0], keep)
    h.write(lockstep.RNG_SEED, SEED)
    request(h, row)
    ranges = lockstep.LOGIC + WATCH
    logic, traj, prev, tk, scenes = [], None, None, None, []
    for f in range(frames):
        h.buttons = lockstep.auto_buttons(h, f)
        if f % 30 == 0:
            for cid in range(60):
                r = 0x06033BE0 + 0xB0 * cid
                if h.read(r + 0x99, 1)[0] and h.read(r + 0x97, 1)[0] == 0 and h.r16(r + 0x82):
                    h.write(r + 0x96, b'\x01')
        h.run(1)
        h.write(lockstep.RNG_SEED, SEED)
        if shot and f == min(1500, frames - 1):
            try: h.screenshot(shot)
            except Exception: pass
        if tk is None and taken(h): tk = f
        w = where(h)
        if w and (not scenes or scenes[-1][1] != w[1]): scenes.append((f, w[1]))
        mem = bytearray(b''.join(h.read(x, n) for x, n in ranges))
        o = 0
        for x, n in ranges:
            for mx, mn in MASK:
                if x <= mx < x + n: mem[o + mx - x:o + mx - x + mn] = bytes(mn)
            o += n
        mem = bytes(mem)
        logic.append(hashlib.sha1(mem).digest())
        if traj is None: traj = [[v] for v in mem]
        elif mem != prev:
            for i in range(len(mem)):
                if mem[i] != prev[i]: traj[i].append(mem[i])
        prev = mem
    return logic, traj, tk, scenes


def row_worker(a, row):
    import lockstep
    ra, rb = os.path.join(OUT, a.ref), os.path.join(OUT, a.image_tag)
    ma, mb = (json.load(open(os.path.join(d, 'meta.json'))) for d in (ra, rb))
    h = host(ma['image'], ma['cart'])
    hb = host(mb['image'], mb['cart'], second=True)
    ba = open(os.path.join(ra, 'base.state'), 'rb').read()
    bb = open(os.path.join(rb, 'base.state'), 'rb').read()
    h.load_state(ba)
    ref_logic = [h.read(x, n) for x, n in lockstep.LOGIC]
    os.makedirs(os.path.join(rb, 'rows'), exist_ok=True)
    la, ta, ka, sa = play(h, ba, row, a.frames, shot=os.path.join(rb, 'rows', f'{row}_ref.png'))
    lb, tb, kb, sb = play(hb, bb, row, a.frames, ref_logic, shot=os.path.join(rb, 'rows', f'{row}_image.png'))
    ca, cb = lockstep.changes(la), lockstep.changes(lb)
    ok = ca == cb
    lag = None if ok else lockstep.timing_lag(la, lb)
    odd = None if ok or lag is not None else lockstep.speed_only(ta, tb, len(ca), len(cb))
    stop = None if ok or lag is not None else lockstep.stalled(len(ca), len(cb))
    if stop and not lockstep.bytes_behind(ta, tb): stop = None
    addrs = [x for lo, n in lockstep.LOGIC + WATCH for x in range(lo, lo + n)]
    first = next((f for f, (x, y) in enumerate(zip(la, lb)) if x != y), None)
    verdict = ('identical' if ok else f'identical apart from timing (frames {lag})' if lag is not None else
               (f'DIFFERS ({len(odd)} logic bytes take values the other run never does: '
                + ' '.join(f'{addrs[i]:08X} {bytes(x[:6]).hex()}/{bytes(y[:6]).hex()}' for i, x, y in odd[:6]) + ')')
               if odd else f'DIFFERS (the image falls behind and stays behind: {stop})' if stop else
               'the same values apart from speed')
    bad = not ok and lag is None and (bool(odd) or bool(stop))
    line = (f'row {row}: logic {verdict} ({len(ca)}/{len(cb)} states; equal on {sum(x == y for x, y in zip(la, lb))}/'
            f'{a.frames} frames)' + (f'; first logic difference at frame {first}' if first is not None and not ok else '')
            + f'; request taken at frame {ka}/{kb}; scenes {[s for _, s in sa][:6]}/{[s for _, s in sb][:6]}; '
              f'SYNTHETIC base (the reference\'s logic)')
    open(os.path.join(rb, 'rows', f'{row}.txt'), 'w', encoding='utf-8', newline='\n').write(line + '\n')
    print(('BAD ' if bad else 'ok  ') + line, flush=True)


def rows(a):
    todo = [int(x) for x in a.rows.split(',')] if a.rows else list(range(173))
    if a.one is not None:
        row_worker(a, a.one); return
    argv = [sys.executable, '-I', os.path.abspath(__file__), 'rows', a.ref, a.image_tag, '--frames', str(a.frames)]
    def go(r):
        p = subprocess.run(argv + ['--one', str(r)], capture_output=True, text=True)
        return r, (p.stdout + p.stderr).strip().splitlines()[-1:] or ['(no output)']
    res = {}
    with concurrent.futures.ThreadPoolExecutor(a.jobs) as ex:
        for r, ln in ex.map(go, todo):
            res[r] = ln[0]; print(ln[0], flush=True)
    rb = os.path.join(OUT, a.image_tag)
    open(os.path.join(rb, 'summary.txt'), 'w', encoding='utf-8', newline='\n').write(
        '\n'.join(res[r] for r in sorted(res)) + '\n')


def summary(a):
    """OUT/<IMAGE_TAG>/summary.txt from rows/<row>.txt, each row with its file (the port's scenes.json) and kind"""
    rb = os.path.join(OUT, a.image_tag)
    rows_ = json.load(open(os.path.join(WORK, 'port', 'S1bank', 'scenes.json'), encoding='utf-8'))['banks']['1']['rows']
    lines, kinds = [], {}
    for r, row in enumerate(rows_):
        p = os.path.join(rb, 'rows', f'{r}.txt')
        m = re.search(r'\((X1\w+)\.BIN\)', row['note'])
        name = m.group(1) if m else '?'
        kind = 'battle' if int(row['chp'], 16) else 'field'
        if not os.path.exists(p): lines.append(f'{r:3d} {name:10s} {kind:6s} (not run)'); continue
        t = open(p, encoding='utf-8').read().strip()
        v = re.search(r'logic (.*?) \((\d+)/(\d+) states', t)
        verdict = v.group(1) if v else t
        short = ('identical' if verdict == 'identical' else 'timing' if verdict.startswith('identical apart') else
                 'speed' if verdict.startswith('the same values') else 'DIFFERS: behind' if 'behind' in verdict else
                 'DIFFERS: values')
        kinds.setdefault((kind, short), []).append(r)
        lines.append(f'{r:3d} {name:10s} {kind:6s} {short:16s} {t[t.index(":") + 2:]}')
    head = [f'{k[0]} {k[1]}: {len(v)} ({" ".join(map(str, v))})' for k, v in sorted(kinds.items())]
    open(os.path.join(rb, 'summary.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(head + [''] + lines) + '\n')
    print('\n'.join(head))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('step', choices=['boot', 'base', 'rows', 'summary'])
    ap.add_argument('args', nargs='*')
    ap.add_argument('--tag'); ap.add_argument('--cart', default='none', choices=sorted(CARTS))
    ap.add_argument('--frames', type=int, default=None); ap.add_argument('--jobs', type=int, default=4)
    ap.add_argument('--start'); ap.add_argument('--probe', type=int, default=41)
    ap.add_argument('--one', type=int)
    a = ap.parse_args()
    if a.step == 'boot':
        a.image = a.args[0]; a.frames = a.frames or 30000
        os.makedirs(os.path.join(OUT, a.tag), exist_ok=True)
        json.dump(dict(image=os.path.abspath(a.image), cart=a.cart), open(os.path.join(OUT, a.tag, 'meta.json'), 'w'))
        boot(a)
    elif a.step == 'base':
        a.image = None
        base(a)
    elif a.step == 'summary':
        a.image_tag = a.args[0]
        summary(a)
    else:
        a.ref, a.image_tag = a.args[0], a.args[1]
        a.rows = a.args[2] if len(a.args) > 2 else None
        a.frames = a.frames or 3000
        rows(a)


if __name__ == '__main__':
    main()
