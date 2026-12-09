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

OUT = os.environ.get('BANKS_TEST_OUT') or os.path.join(WORK, 'banks', 'test')     # (BANKS_TEST_OUT: a run's own folder, tools/nightly.py)
REF_CUE = os.path.join(WORK, 'images', 'unified131.cue')
GS, FIELD, TABLE = 0x0602A054, 0x0602A06C, 0x06030260
S3_TABLE = 0x0602F7D0
NOT_S1 = {0, S3_TABLE, 0x027E0000}             # the scene tables of S3: X002's own; SF3X's copy in the cartridge
STILL = 3000                                   # frames the picture may stay the same (a stop)
TITLE_LAST = 4                                 # S1's and S2's title scenes: 2 X1OPMOV, 3 (S1 X1LOGO), 4 X1DREAM
SEED = b'\x12\x34\x56\x78'
CARTS = {'none': 'None', '4mb': 'Extended RAM (4MB)'}
MASK = [(0x06030C50, 4),                       # the game state's version word (see above)
        (0x06030C6A, 2)]                       # +0x1A: the map's file id (each disc's own numbering)
WATCH = [(0x060FA000, 0x2440), (0x06023B04, 2)]
PLAY_TIME = range(0x06030C54, 0x06030C58)          # game state +4..+7: left out of the battles' verdicts (not hashes)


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
    lines = []
    if a.start:                                # (12 Nov 2026) from a state, e.g. the reference past its scenario
        h.load_state(open(a.start, 'rb').read())   # question answered for S2 (frames count from it)
        lines.append(f'from {a.start}')
    g, raw, stall, inbank, last, k, still, lastpic = 0, None, 0, None, None, 0, 0, None
    for f in range(a.frames):
        w = where(h)
        # in the scenario's game: its bank's table and past its title scenes (20 Nov 2026: a Definitive Standalone boots into
        # its bank, its title 2.1, file menu and X1DREAM 4 on the bank's table; before, S3's title on S3's table)
        if inbank is None and w and w[0] not in NOT_S1 and w[1] > TITLE_LAST: inbank = f
        h.buttons = {PAD['B']} if g % 20 in range(10, 13) else set()
        if inbank is None and g > 900 and g % 120 in range(60, 64): h.buttons = h.buttons | {PAD['START']}
        if f < a.quiet: h.buttons = set()      # --quiet: the JP BIOS opens its CD player on a press in its intro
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


def own_title(w):
    """(20 Nov 2026) a Definitive Standalone's own title flow: its bank's table, scenes 2-4 (X1OPMOV, S1's X1LOGO, X1DREAM)"""
    return bool(w) and w[0] not in NOT_S1 and 2 <= w[1] <= TITLE_LAST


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


# (14 Nov 2026: 0x0600A6FC-0x0600A72A was once listed as an error loop; it is slAtan, live code. The fault ranges are the image's own: crash_handlers.fault_ranges)
CHARS, MONS = 0x06033BE0, 0x0602BAA0                           # instruction); the records (X002 export 11)
ROSTER = range(21)                                             # S1's characters (its X033's 21 start rows)
ACTIVE = 12                                                    # of them active, the rest in reserve: X007 loads every
                                                               # active member's sheet at battle start, downwards from
                                                               # 0x290000 (21 overran the battle's sheet: both images
                                                               # faulted in X1BTL102/103, 12 Nov 2026)


# the scenarios' own items (12 Nov 2026): SF3X's ids on the reference (first, count) -> the registry's first id on an
# image with item_ids 'registry' (SCENARIO_BANKS.md 13.8.9; S2's six ruin maps, 13.9)
SCEN_ITEMS = {'S1': (0x1D0, 12, 0x12C), 'S2': (0x1E0, 6, 0x138)}


def scen_rows(a):
    """the port's scene rows of the scenario's bank (--scenario: S1 bank 1, S2 bank 2)"""
    sc = getattr(a, 'scenario', 'S1')
    return json.load(open(os.path.join(WORK, 'port', f'{sc}bank', 'scenes.json'), encoding='utf-8'))['banks'][sc[1]]['rows']


def master_pc(h):
    from state_patch import offsets
    st = h.state_bytes()
    if st[:7] == b'RASTATE':
        p = 8
        while p + 8 <= len(st):
            t_, ln = st[p:p + 4], struct.unpack('<I', st[p + 4:p + 8])[0]
            if t_ == b'MEM ': st = st[p + 8:p + 8 + ln]; break
            p += 8 + ((ln + 7) & ~7)
    ad, n = offsets(st)[('SH2-M', 'PC')]
    return struct.unpack_from('<I', st, ad)[0]


def flag(h, n):
    return h.read(0x06030FA0 + (n >> 3), 1)[0] >> (n & 7) & 1


def battle_play(h, blob, row, bid, a, logic_from=None, shots=None):
    """a battle row played to its end: requested from the base (the synthetic one: the reference's logic bytes, and
    with --roster S1's 21 characters in force 1, 12 of them active), the auto input (lockstep.auto_buttons: B held while a text window
    is open, else tapped) and every unit of the player's side on the field AI-led (record +0x96, as story_run.py),
    the random seed the same every frame; it ends when the scene has left the battle row for 600 frames, at a fault
    (1ST's error loops), when the picture stays the same for STILL frames, or after --cap frames (then, as
    story_run.py does after its --ai frames, every enemy on the field drops to 0 HP: a forced win, and the run goes on
    to the end of the battle, at most --cap / 4 frames more). Returns the logic per frame (hashes), the per-byte value
    sequences, and the outcome"""
    import lockstep
    h.load_state(blob)
    # 16 Nov 2026: this image's own exception handlers, from the vector table in RAM (a rebuilt 1ST's ADDRESS ERROR loop is
    # at 0x0600A722, inside the range 5679db1 dropped as slAtan: a fixed range is image-dependent); crash_handlers.fault_ranges keeps the fixed floor only where it is an error loop
    import crash_handlers
    handlers = crash_handlers.fault_ranges(h.read)
    if logic_from:                                    # the synthetic base: the reference's logic bytes
        keep = h.read(MASK[0][0], 4)
        for (x, n), b in zip(lockstep.LOGIC, logic_from):
            h.write(x, b)
        h.write(MASK[0][0], keep)
        if getattr(a, 'registry_items', False):       # an image with the registry's item ids (meta item_ids): the
            for c in range(60):                       # characters' item words from SF3X's (12 Nov 2026: Kahn's
                for o in range(0x2C, 0x38, 2):        # bound Orb 0x1D3, which battles 111/112 scan for)
                    w = h.r16(CHARS + 0xB0 * c + o)
                    lo, n, to = SCEN_ITEMS[getattr(a, 'scenario', 'S1')]
                    if w not in (0, 0xFFFF) and lo <= (w & 0x1FF) < lo + n:
                        h.write(CHARS + 0xB0 * c + o, struct.pack('>H', (w & ~0x1FF) | ((w & 0x1FF) - lo + to)))
    if a.roster:                                      # S1's roster in force 1 (both sides alike)
        f0 = bytearray(h.read(0x06030FA0, 30))
        for i in ROSTER:
            sh = 4 if i & 1 else 0
            v = 1 if i < ACTIVE else 9                # 12 active, the rest in reserve (as the game keeps a force)
            f0[i >> 1] = (f0[i >> 1] & ~(15 << sh) & 0xFF) | (v << sh)
        h.write(0x06030FA0, bytes(f0))
    h.write(lockstep.RNG_SEED, SEED)
    request(h, row)
    ranges = lockstep.LOGIC + WATCH
    logic, traj, prev, scenes = [], None, None, []
    left, still, lastpic, forced, stop, f = None, 0, None, None, None, 0
    limit = a.cap
    while f < limit:
        h.buttons = lockstep.auto_buttons(h, f)
        if f % 30 == 0:
            for cid in range(60):
                r = CHARS + 0xB0 * cid
                if h.read(r + 0x99, 1)[0] and h.read(r + 0x97, 1)[0] == 0 and h.r16(r + 0x82):
                    h.write(r + 0x96, b'\x01')
        h.run(1)
        h.write(lockstep.RNG_SEED, SEED)
        w = where(h)
        if w and (not scenes or scenes[-1][1] != w[1]): scenes.append((f, w[1]))
        if left is None and f > 60 and w and w[1] != row: left = f
        if left is not None and f >= left + 600: break
        if shots and f % 5000 == 4999:
            try: h.screenshot(f'{shots}_{f + 1}.png')
            except Exception: pass
        pic = hashlib.sha1(bytes(h.frame[0])).digest() if getattr(h, 'frame', None) else None
        still = still + 1 if pic == lastpic else 0
        lastpic = pic
        if f % 600 == 599:
            pc = master_pc(h)
            if any(lo <= pc <= hi for lo, hi in handlers):
                stop = f'fault (1ST error loop, PC {pc:08X}) at frame {f}'; break
        if still >= STILL:
            stop = f'stopped (the same picture for {STILL} frames) at frame {f}'; break
        # the forced win; again every 600 frames while the battle goes on (13 Nov 2026: a combat under way at the cap
        # writes its own result back, so an enemy hit to 1 HP in it stands again; s1q's row 17, battle 0x0C, whose
        # boss then heals itself for good)
        if left is None and (f == a.cap - 1 if forced is None else (f - forced) % 600 == 599):
            ens = [MONS + 0xB0 * i for i in range(0x80, 0xBC)]
            ens = [r for r in ens if h.read(r + 0x99, 1)[0] and h.read(r + 0x97, 1)[0] and h.r16(r + 0x82)]
            for r in ens: h.write(r + 0x82, b'\x00\x00')
            if forced is None: forced, limit = f, a.cap + a.cap // 4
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
        f += 1
    if shots:
        try: h.screenshot(f'{shots}_end.png')
        except Exception: pass
    gs = h.r32(GS)
    out = dict(frames=f, left=left, forced=forced, stop=stop, won=bool(bid) and flag(h, 0x380 + bid),
               rounds=h.read(gs + 0x120 + bid, 1)[0] if bid else None, scenes=[s for _, s in scenes][:8])
    return logic, traj, out


def battle_worker(a, row):
    import lockstep
    ra, rb = os.path.join(OUT, a.ref), os.path.join(OUT, a.image_tag)
    ma = json.load(open(os.path.join(ra, 'meta.json')))
    rows_ = scen_rows(a)
    bid = int(rows_[row]['chp'], 16)
    import pickle
    ba = open(os.path.join(ra, 'base.state'), 'rb').read()
    # the reference's run, kept (its image, base and the run's settings don't change between rounds)
    cache = os.path.join(ra, 'battles_cache', f'{row}_{a.cap}{"_roster" if a.roster else ""}.pkl')
    os.makedirs(os.path.dirname(cache), exist_ok=True)
    played = not os.path.exists(cache)               # a second core only beside a first in this process
    if not played:
        ref_logic, la, ta, oa = pickle.load(open(cache, 'rb'))
    else:
        h = host(ma['image'], ma['cart'])
        h.load_state(ba)
        ref_logic = [h.read(x, n) for x, n in lockstep.LOGIC]
        la, ta, oa = battle_play(h, ba, row, bid, a, shots=os.path.join(os.path.dirname(cache), f'{row}_ref'))
        pickle.dump((ref_logic, la, ta, oa), open(cache, 'wb'), protocol=pickle.HIGHEST_PROTOCOL)
        del h
    if a.ref_only:
        print(f'row {row}: reference run kept ({oa})', flush=True); return
    d = os.path.join(rb, 'battles')
    os.makedirs(d, exist_ok=True)
    mb = json.load(open(os.path.join(rb, 'meta.json')))
    a.registry_items = mb.get('item_ids') == 'registry'
    hb = host(mb['image'], mb['cart'], second=played)
    bb = open(os.path.join(rb, 'base.state'), 'rb').read()
    lb, tb, ob = battle_play(hb, bb, row, bid, a, ref_logic, shots=os.path.join(d, f'{row}_image'))
    n = min(len(la), len(lb))
    ca, cb = lockstep.changes(la), lockstep.changes(lb)
    ok = ca == cb
    lag = None if ok else lockstep.timing_lag(la[:n], lb[:n])
    addrs = [x for lo, n_ in lockstep.LOGIC + WATCH for x in range(lo, lo + n_)]
    # the play time (game state +4..+7) left out of the verdict (12 Nov 2026): it counts the frames each run took, so
    # a run that ends sooner shows other values. The per-frame hashes (the reference's cached ones too) still hold it:
    # with only the play time apart the verdict is "the same values apart from speed", never "identical"
    # and on an image with the registry's item ids, an item word's low byte that differs only by the renumbering
    # (SF3X's 0x1D0-0x1DB on the reference, 0x12C-0x137 here: Kahn's bound Orb, the bosses' S1 weapons)
    reg = getattr(a, 'registry_items', False)
    def renumbered(i, x, y):
        if not reg or not isinstance(x, list): return False
        ad = addrs[i]
        base = 0x06033BE0 if 0x06033BE0 <= ad < 0x06033BE0 + 60 * 0xB0 else 0x060312A0 if 0x060312A0 <= ad < 0x06033BE0 else None
        if base is None or not (0x2C <= (ad - base) % 0xB0 < 0x38 and ad & 1): return False
        lo, n_, to = SCEN_ITEMS[getattr(a, 'scenario', 'S1')]
        m = [v - (lo - to) if lo & 0xFF <= v < (lo & 0xFF) + n_ else v for v in x]
        return m[:len(y)] == list(y)[:len(m)]
    live = lambda r: [e for e in r if addrs[e[0]] not in PLAY_TIME and not renumbered(*e)]
    odd = None if ok or lag is not None else live(lockstep.speed_only(ta, tb, len(ca), len(cb)))
    stop = None if ok or lag is not None else lockstep.stalled(len(ca), len(cb))
    if stop and not live(lockstep.bytes_behind(ta, tb)): stop = None
    verdict = ('identical' if ok else f'identical apart from timing (frames {lag})' if lag is not None else
               (f'DIFFERS ({len(odd)} logic bytes take values the other run never does: '
                + ' '.join(f'{addrs[i]:08X} {bytes(x[:6]).hex()}/{bytes(y[:6]).hex()}' for i, x, y in odd[:6]) + ')')
               if odd else f'DIFFERS (the image falls behind and stays behind: {stop})' if stop else
               'the same values apart from speed')
    same_end = oa['won'] == ob['won'] and bool(oa['stop']) == bool(ob['stop'])
    res = dict(row=row, battle=bid, verdict=verdict, states=[len(ca), len(cb)], ref=oa, image=ob, same_end=same_end,
               odd=[[addrs[i], bytes(x[:12]).hex(), bytes(y[:12]).hex()] for i, x, y in odd or []])
    json.dump(res, open(os.path.join(d, f'{row}.json'), 'w'), indent=1)
    def end(o):
        return ((o['stop'] or ('won' if o['won'] else 'not won')) + f' at frame {o["left"] if o["left"] is not None else o["frames"]}'
                + (f' (forced win at {o["forced"]})' if o['forced'] is not None else '') + f', rounds {o["rounds"]}')
    line = (f'row {row} battle {bid:#x}: logic {verdict} ({len(ca)}/{len(cb)} states); ref {end(oa)}; image {end(ob)}; '
            f'scenes {oa["scenes"]}/{ob["scenes"]}; SYNTHETIC base (the reference\'s logic'
            + (', S1\'s roster in force 1' if a.roster else '') + ')')
    open(os.path.join(d, f'{row}.txt'), 'w', encoding='utf-8', newline='\n').write(line + '\n')
    print(('ok  ' if same_end and not ob['stop'] else 'BAD ') + line, flush=True)


def battles(a):
    rows_ = scen_rows(a)
    todo = [int(x) for x in a.rows.split(',')] if a.rows else [r for r, x in enumerate(rows_) if int(x['chp'], 16)]
    if a.reverse: todo.reverse()                      # (a round started beside the reference's: from the other end)
    if a.one is not None:
        battle_worker(a, a.one); return
    argv = [sys.executable, '-I', os.path.abspath(__file__), 'battles', a.ref, a.image_tag, '--cap', str(a.cap),
            '--scenario', a.scenario] + \
           (['--roster'] if a.roster else []) + (['--ref-only'] if a.ref_only else [])
    def go(r):
        p = subprocess.run(argv + ['--one', str(r)], capture_output=True, text=True)
        return r, (p.stdout + p.stderr).strip().splitlines()[-1:] or ['(no output)']
    res = {}
    with concurrent.futures.ThreadPoolExecutor(a.jobs) as ex:
        for r, ln in ex.map(go, todo):
            res[r] = ln[0]; print(ln[0], flush=True)
    rb = os.path.join(OUT, a.ref if a.ref_only else a.image_tag)
    os.makedirs(rb, exist_ok=True)
    open(os.path.join(rb, 'battles_ref.txt' if a.ref_only else 'battles.txt'), 'w', encoding='utf-8', newline='\n').write(
        '\n'.join(res[r] for r in sorted(res)) + '\n')


UNIT_OBJ = 0x0605C5B0                                          # X008: a unit's map object by id


def save(a):
    """Save in an S1 field scene and continue (12 Nov 2026): from the base (X1OP103), S1's Saraband church (row 44,
    X1CHUR01) entered by a request; the leader put beside the priest (actor 0x3D) facing him, C (RetroPad R: talk);
    his greeting and menu (Revive first: he checks the force), then Save: "make a record?" Yes, New, System memory,
    saved; "continue now?" No: the church's quit, the warp 0x309, which in bank 1 is the portal to bank 0's title
    flow (S3's Gabriel's room). There, Continue and the record: the bank comes back from the save's version word, and
    the game goes on in the church. Checked: the scene and table at each step, the game state's version word, the
    logic bytes (records, game state, flags) after the load against those saved (play time and the scene's own
    bytes aside), the player's control in the church. OUT/TAG/save/*.png, save.txt. Also printed (18 Nov 2026): the
    version word the save wrote (X032's buffer +8) and X032's scenario digit (the file's name and size). --reset: a
    power cycle right after the save in place of the quit, then the same title, file menu and Continue on the fresh
    boot (OUT/TAG/save_reset)"""
    from libretro_host import PAD
    import lockstep
    out = os.path.join(OUT, a.tag, 'save_reset' if a.reset else 'save')
    os.makedirs(out, exist_ok=True)
    meta = json.load(open(os.path.join(OUT, a.tag, 'meta.json')))
    h = host(meta['image'], meta['cart'])
    h.load_state(open(os.path.join(OUT, a.tag, 'base.state'), 'rb').read()); h.run(1)
    lines, k = [], [0]
    def say(t):
        lines.append(t); print(t, flush=True)
    if getattr(a, 'rapier', False):
        # (2 Dec 2026, Extended specials phase 8) SYNTHETIC: the leader carries the Dark Rapier (item 0x12D) with Demon Call as
        # the recompute leaves it (+0xAE 0x01, +0x7F bits 0-1 = 1): the save round trip must keep the bits (listed after the load)
        lr = CHARS + 0xB0 * h.read(h.r32(GS) + 0x100, 1)[0]
        h.write(lr + 0x2C, struct.pack('>H', 0x12D)); h.write(lr + 0xAE, bytes([1]))
        h.write(lr + 0x7F, bytes([(h.read(lr + 0x7F, 1)[0] & ~3) | 1]))
        say(f'SYNTHETIC: the leader record {lr:08X} given the Dark Rapier: +0x2C 0x012D, +0xAE 0x01, +0x7F bits 0-1 = 1')
    def shot(name):
        try: h.screenshot(os.path.join(out, f'{k[0]:02d}_{name}.png'))
        except Exception: pass
        k[0] += 1
    def run(n, b=()):
        for _ in range(n): h.buttons = {PAD[x] for x in b}; h.run(1)
    def press(b, wait):
        run(3, (b,)); run(wait)
    def state(t):
        w = where(h)
        say(f'{t}: table {w[0]:08X} scene {w[1]} entry {w[2]}' if w else f'{t}: no game state')
        return w
    request(h, a.church, 0); run(600); state(f'the church (row {a.church})'); shot('church')
    lead = h.read(h.r32(GS) + 0x100, 1)[0]
    lo, po = h.r32(UNIT_OBJ + 4 * lead), h.r32(UNIT_OBJ + 4 * a.priest)
    px, pz = (struct.unpack('>i', h.read(po + o, 4))[0] >> 16 for o in (12, 20))
    dx = a.priest_dx                                         # S2's Saraband church: across its counter, 60
    h.write(lo + 12, struct.pack('>i', (px + dx) << 16)); h.write(lo + 20, struct.pack('>i', pz << 16))
    h.write(lo + 8, struct.pack('>H', 0xC000)); h.write(lo + 104, struct.pack('>hh', px + dx, pz))
    import npc_visit
    def settle(limit=3000, idle=40):
        """B held while a text window types or waits (npc_visit.text_state), until none has been open for `idle`
        frames: a menu waits (or the talk ended)"""
        n = 0
        for f in range(limit):
            st = npc_visit.text_state(h)
            run(1, ('B',) if st else ())
            n = 0 if st else n + 1
            if n >= idle: return f
        return None
    def until_wait(limit=3000):
        """no button until a text window waits for one"""
        for f in range(limit):
            if npc_visit.text_state(h) == 'wait': return f
            run(1)
        return None
    run(30); press('R', 20)                                  # talk (Saturn C)
    settle(); shot('menu')                                   # his greeting; the menu (Revive first)
    press('DOWN', 20); press('B', 10)                        # Save: "make a record of your adventure?" Yes / No
    settle(); shot('records')                                # Yes (B held through the question): the records, New
    saved = [h.read(x, n) for x, n in lockstep.LOGIC]
    for t in range(4):                                       # New, then the memory (System): B until a text opens
        run(3, ('B',))                                       # ("Saving. Don't power down"; a press while a menu
        if any(npc_visit.text_state(h) or run(1) for f in range(150)): break   # comes up is lost)
    run(200); shot('saving')
    press('B', 200); shot('saved')                           # past "Saving...": "saved ... continue now?" Yes / No
    # (18 Nov 2026) what was written: X032's save buffer (SAVE_BUF 0x06097C54) +8, the save's version word, and the
    # scenario digit X032 kept (0x0609F9F8: the file's name SFORCE3<digit>_nn and its size)
    buf, scen = h.r32(0x06097C54), h.r32(0x0609F9F8)
    sv = h.r32(buf + 8) if 0x06000000 <= buf < 0x06100000 else None
    # (23 Nov 2026) a unified save (SAVE_UNIFIED, docs/SAVE_FORMAT.md 11.1): the mark "SF3D" at +0x494C, the file
    # SF3DEF<digit>_nn, its size the buffer's +0 + 8
    uni = sv is not None and h.read(buf + 0x494C, 4) == b'SF3D'
    say(f'saved: the save\'s version word (buffer {buf:08X} +8) {sv:#x}, X032\'s scenario digit {scen} (the file '
        + (f'SF3DEF{scen}_nn, {h.r32(buf) + 8} bytes, the unified layout\'s mark' if uni else
           f'SFORCE3{scen}_nn, {dict(((1, 0x3268), (2, 0x3F78), (3, 0x5F18))).get(scen, 0)} bytes') + ')'
        if sv is not None else f'saved: no save buffer at {buf:08X}')
    w0 = None
    if a.reset:                                              # (18 Nov 2026) a power cycle instead of the title return:
        h.lib.retro_reset()                                  # the record read back on a fresh boot (internal memory kept)
        for f in range(6000):
            run(1)
            w = where(h)
            if w and ((w[0] == 0x0602F7D0 and w[1] == 0) or own_title(w)):   # S3's boot rows (the intro and title), or
                w0 = f; break                                                # (20 Nov 2026) the scenario's own title
        state(f'after the reset ({w0} frames)'); shot('title')
    else:
        press('RIGHT', 20); press('B', 30); shot('no')       # No: the church's quit
        for f in range(3000):                                # the quit: the warp 0x309, the portal to bank 0
            run(1, ('B',) if f % 40 in range(20, 23) else ())
            w = where(h)
            if w and ((w[1] == 1 and w[0] == 0x0602F7D0) or own_title(w)):
                w0 = f; break
        state(f'after "No" ({w0} frames)'); shot('title')
    open(os.path.join(out, 'title.state'), 'wb').write(h.state_bytes())
    ok_title = w0 is not None
    # S3's scene 1 entry 2 goes on to the title (X1OPMOV, scene 0 entry 1): Start there (every 120 frames, as boot()),
    # then Gabriel's room, his lines, the file menu (Continue first with a record), the record
    loaded, menu, w = None, None, where(h)
    # (23 Nov 2026) --campsel N: the all-in-one Definitive's title opens the Campaign select on Start; the cursor is moved
    # N entries down from Scenario 1 and that scenario chosen (emu/campsel_nav.py), so Gabriel's file menu lists its files
    nav = None
    if a.campsel is not None:
        from campsel_nav import CampselNav
        nav = CampselNav(a.campsel)
    for f in range(20000):
        sc = (w[1], w[2]) if w else None
        if sc == (1, 2):                                     # Gabriel's goodnight lines: B
            b = ('B',) if f % 120 in range(60, 63) else ()
        elif sc and sc[0] == 0:                              # the intro and the title: Start
            b = ('START',) if f % 120 in range(60, 63) else ()
        elif sc == (1, 1):                                   # his file menu: Continue, the record
            if menu is None: menu = f; shot('file_menu')
            b = ('B',) if (f - menu) % 150 in range(100, 103) else ()
        elif w and own_title(w):                             # (20 Nov 2026) the scenario's own: X1DREAM's lines (4), the
            if sc[0] == 3 and menu is None: menu = f; shot('file_menu')   # title (2: Start), its file menu (3: Continue,
            b = ('START',) if sc[0] == 2 and f % 120 in range(60, 63) else ('B',) if f % 150 in range(100, 103) else ()
        else:
            b = ()
        if nav: h.buttons = nav.buttons(h, {PAD[x] for x in b}); h.run(1)
        else: run(1, b)
        w = where(h)
        # (--campsel, the all-in-one: a save read into another bank switches at the next scene, after Gabriel's lines, so
        # the scene word is the church's while S3's table is still in)
        if w and (w[0] not in NOT_S1 or nav is not None) and w[1] == a.church:
            loaded = f; break
    state(f'after Continue ({loaded} frames)'); shot('continued')
    gs = h.r32(GS)
    if getattr(a, 'rapier', False):
        lr = CHARS + 0xB0 * h.read(h.r32(GS) + 0x100, 1)[0]
        say(f'after the load: leader +0x2C {h.r16(lr + 0x2C):#06x}, +0xAE {h.read(lr + 0xAE, 1)[0]:#04x}, +0x7F {h.read(lr + 0x7F, 1)[0]:#04x} (want 0x012D, 0x01, bits 0-1 = 1)')
    ver = struct.unpack('>I', h.read(gs, 4))[0]
    now = [h.read(x, n) for x, n in lockstep.LOGIC]           # the logic as the load left it
    # the record is read at once (game state +0x10 is the church's), Gabriel's lines follow, then the church: B on his
    # lines, then the field loop's own probe (a request taken = the player has control there)
    control = None
    for f in range(6000):
        # (S2's church resumes inside the priest's menu: from frame 3,000 cancel, RetroPad A, instead leaves it)
        run(1, ('B',) if f % 60 in range(30, 33) and f < 3000 else ('A',) if f % 60 in range(30, 33) and f < 4000
            else ())
        if f >= 4000 and f % 40 == 0:
            cand = h.state_bytes()
            request(h, a.church, 0); run(3)
            ok = taken(h)
            h.load_state(cand)
            if ok: control = f; break
    shot('church_again')
    say(f'the church with the player in control {f} frames after the load' if control is not None else
        'NO player control in the church after the load')
    # (12 Nov 2026) X022's face table in RAM after the read: S3's own (0x060765B0, 300 x 12) means the module set
    # wasn't loaded again for the bank (the bank's X022 build holds its own table)
    s3t = open(os.path.join(WORK, 'S3', 'X022.BIN'), 'rb').read()[0x065B0:0x065B0 + 3600]
    say('X022 face table after the read: ' + ("S3's own" if h.read(0x060765B0, 3600) == s3t else "not S3's (the bank's build)"))
    diff = []
    names = ['monster records', 'character records', 'game state', 'event flags']
    for (x, n), s, b, nm in zip(lockstep.LOGIC, saved, now, names):
        if nm == 'monster records': continue
        d = [x + i for i in range(n) if s[i] != b[i]]
        if nm == 'game state': d = [y for y in d if not 0x06030C54 <= y < 0x06030C58 and not 0x06030C60 <= y < 0x06030C78]
        if nm == 'event flags': d = [y for y in d if not 0x06030FE0 <= y < 0x06031000]   # flags 0x200-0x2FF: the scene's
        diff.append(f'{nm}: {len(d)} bytes differ' + (f' ({" ".join(f"{y:08X}" for y in d[:8])})' if d else ''))
    say(f'version word after the load {ver:#x}; the logic saved / after the load: ' + '; '.join(diff))
    say(f'{"reset" if a.reset else "title return"} {"ok" if ok_title else "NOT REACHED"}; continue {"ok" if loaded is not None and control is not None else "NOT REACHED"}')
    open(os.path.join(out, 'save.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')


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
    rows_ = scen_rows(a)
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
    ap.add_argument('step', choices=['boot', 'base', 'rows', 'battles', 'save', 'summary'])
    ap.add_argument('args', nargs='*')
    ap.add_argument('--tag'); ap.add_argument('--cart', default='none', choices=sorted(CARTS))
    ap.add_argument('--frames', type=int, default=None); ap.add_argument('--jobs', type=int, default=4)
    ap.add_argument('--start'); ap.add_argument('--probe', type=int, default=41)
    ap.add_argument('--quiet', type=int, default=0, help='boot: no input in the first N frames (600 for an image on a '
                    'Japanese disc: its BIOS opens the CD player on a press during its intro; 12 Nov 2026)')
    ap.add_argument('--one', type=int)
    ap.add_argument('--church', type=int, default=44, help='save: the church row (S1 44 X1CHUR01; S2 54 X1SARCHR)')
    ap.add_argument('--priest', type=lambda x: int(x, 0), default=0x3D, help='save: the priest actor')
    ap.add_argument('--priest-dx', type=int, default=30, help='save: the leader put this far right of the priest '
                    '(S1 X1CHUR01 30; S2 X1SARCHR 60, across the counter)')
    ap.add_argument('--reset', action='store_true', help='save: a power cycle after the save (the record read back on '
                    'a fresh boot) instead of the church\'s quit and title return; OUT/TAG/save_reset/save.txt')
    ap.add_argument('--cap', type=int, default=60000, help='battles: frames before the forced win')
    ap.add_argument('--reverse', action='store_true', help='battles: the rows from the last')
    ap.add_argument('--ref-only', action='store_true', help='battles: only the reference\'s runs (kept for the rounds)')
    ap.add_argument('--roster', action='store_true', help='battles: the 21 characters of S1 in force 1 (both sides)')
    ap.add_argument('--scenario', default='S1', choices=('S1', 'S2'), help='battles, summary: the bank\'s rows (S1, S2)')
    ap.add_argument('--rapier', action='store_true', help='save: SYNTHETIC, the leader given the Dark Rapier and its Demon Call bits first (Extended specials phase 8)')
    ap.add_argument('--campsel', type=int, help='save: the all-in-one Definitive\'s Campaign select at the title, the cursor '
                    'moved this many entries down from Scenario 1 before the choice (emu/campsel_nav.py)')
    a = ap.parse_args()
    if a.step == 'boot':
        a.image = a.args[0]; a.frames = a.frames or 30000
        os.makedirs(os.path.join(OUT, a.tag), exist_ok=True)
        # item_ids: the image's S1 items have the registry's ids (images from 12 Nov 2026, s1f on; SCENARIO_BANKS.md
        # 13.8.9): the synthetic bases' item words are translated from the reference's SF3X ids
        json.dump(dict(image=os.path.abspath(a.image), cart=a.cart,
                       **({} if os.path.abspath(a.image) == os.path.abspath(REF_CUE) else dict(item_ids='registry'))),
                  open(os.path.join(OUT, a.tag, 'meta.json'), 'w'))
        boot(a)
    elif a.step == 'base':
        a.image = None
        base(a)
    elif a.step == 'save':
        save(a)
    elif a.step == 'summary':
        a.image_tag = a.args[0]
        summary(a)
    else:
        a.ref, a.image_tag = a.args[0], a.args[1]
        a.rows = a.args[2] if len(a.args) > 2 else None
        a.frames = a.frames or 3000
        (battles if a.step == 'battles' else rows)(a)


if __name__ == '__main__':
    main()
