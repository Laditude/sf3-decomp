"""The all-in-one Definitive (template `definitive`; docs/SCENARIO_BANKS.md section 17) from power-on, one scenario a run:
the title, the Campaign select, the scenario chosen, Gabriel's room, the new game into the scenario's bank, its opening
and its first battle played to its end (no cartridge unless --cart).

    python -I emu/definitive_test.py IMAGE.cue S1|S2|S3 OUT_DIR [--cart none|4mb] [--frames N] [--cap 40000]

1. power-on, Start at the title (scene 0 entry 1, the title waiting for Start: X1OPMOV's state word 0x0605FEA8 = 10),
   S3's Gabriel's room (scene 1 entry 1): S1's wake-up lines and the Begin / Load / Erase / Copy menu confirmed (every 45
   frames) until Begin opens the list (the one room since 29 Nov 2026; campsel_nav.list_open: the overlay at 0x06078000,
   its three windows); the cursor moved to the scenario (campsel_nav: 0, 1 or 2 DOWN from Scenario 1) and chosen; the
   choice byte (0x060FC440: 0x10 + the bank) and the game state's version word read; the room goes on (1.1, every
   scenario's own lines play there): OUT/gabriel.state;
2. S1, S2: emu/banks_s1test.py boot --start gabriel.state (its title input through Gabriel's lines, Begin, the name
   entry) to the bank's new game, the scene table X002 reads (0x06030260) the bank's, its opening scenes; then the first
   battle as emu/standalone_battle.py plays it (S2: battle 201 from the boot's end; S1: banks_s1test base and battle 1's
   row requested there, a SYNTHETIC entry, labelled so); S3: from gabriel.state confirm tapped every 20 frames (Start every
   120 while in Gabriel's room: the name entry's Done) until the scene row has a battle id (game state +0x18: S3's first
   battle, 0x51, row 4 X1BTL301), every scene change logged with a state; then emu/battle_cont.py from there.
Writes OUT_DIR/result.txt (PASS / FAIL and the lines) and the logs of each part. Exit status 0 on PASS."""
import os, sys, json, struct, argparse, subprocess, tempfile, hashlib
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from campsel_nav import CampselNav, list_open, CHOICE

GSP, TABLE, S3_TABLE = 0x0602A054, 0x06030260, 0x0602F7D0
BANK = {'S1': 1, 'S2': 2, 'S3': 0}
DOWNS = {'S1': 0, 'S2': 1, 'S3': 2}
FRAMES = {'S1': 30000, 'S2': 17500, 'S3': 30000}
CARTS = {'none': 'None', '4mb': 'Extended RAM (4MB)'}
WORDS = {0: 0xF331, 1: 0xF310, 2: 0xF321}


def where(h):
    gs = h.r32(GSP)
    if not 0x06000000 <= gs < 0x06100000: return None
    return h.r32(TABLE), h.r16(gs + 0x10), h.r16(gs + 0x12), h.r16(gs + 0x18)


def to_gabriel(a, lines):
    from libretro_host import Host, PAD, POKE_CORE
    h = Host(core=POKE_CORE, options={'beetle_saturn_cart': CARTS[a.cart]}, saves=tempfile.mkdtemp(prefix='bram_', dir=os.environ.get('TMP')))
    h.load_game(a.cue)
    nav = CampselNav(DOWNS[a.scenario])
    seen_list, last = None, None
    for f in range(12000):
        w = where(h)
        b = set()
        if w and (w[1], w[2]) != (1, 1) and f > 900 and f % 120 in range(60, 64) and not seen_list: b = {PAD['START']}
        # (4 Dec 2026, sy34fix) the one Gabriel's room (29 Nov 2026, sync8, as emu/sync_run.py one_room_boot): S1's wake-up
        # lines, then the Begin / Load / Erase / Copy menu (the cursor on Begin with an empty memory); the list opens from
        # Begin. Confirm every 45 frames until it is up
        if w and w[1:3] == (1, 1) and w[0] == S3_TABLE and not seen_list and f % 45 in range(0, 4): b = {PAD['B']}
        h.buttons = nav.buttons(h, b)
        h.run(1)
        if seen_list is None and list_open(h):
            seen_list = f
            h.run(60); h.save_state(os.path.join(a.out, 'list.state'))
            try: h.screenshot(os.path.join(a.out, 'list.png'))
            except Exception: pass
            lines.append(f'frame {f}: the Campaign select is up (the overlay at 0x06078000, three windows)')
        w = where(h)
        if w and w[1:3] != (last or (None, None, None))[1:3]:
            lines.append(f'frame {f}: table {w[0]:08X} scene {w[1]} entry {w[2]}'); last = w
        # (4 Dec 2026, sy34fix) since the one room (29 Nov 2026) every scenario's own lines, names and farewell play in the
        # same room (S3's table, 1.1) after the choice; the old S1 / S2 X1DREAM 4.1 in the bank is gone. The state is kept
        # once the choice byte is written (campsel_nav: up to 300 frames after the confirm); the next part (s3_opening,
        # banks_s1test boot) confirms through the lines and the name entries
        if nav.chosen is not None and nav.choice is not None and w and w[1:3] == (1, 1):
            h.run(120)
            break
    choice = h.read(CHOICE, 1)[0]
    gs = h.r32(GSP)
    word = h.r32(gs) if 0x06000000 <= gs < 0x06100000 else None
    st = os.path.join(a.out, 'gabriel.state')
    h.save_state(st)
    try: h.screenshot(os.path.join(a.out, 'gabriel.png'))
    except Exception: pass
    # (5 Dec 2026, coordinator) no scene-row check here: after the choice the chosen bank is loaded, so the row the room runs
    # from reads as that bank's row (S3 43.4, S2 498.4 on sy34_img) while the screen is Gabriel's room playing the
    # scenario's lines (def_s3 gabriel.png). The next step (the new game reaching the bank's scenes / S3's opening, then a
    # battle) is the proof that the room handed over
    ok = seen_list is not None and nav.chosen is not None and choice == 0x10 + BANK[a.scenario]
    lines.append(f'the list chosen at frame {nav.chosen}: choice byte {choice:#x} (want {0x10 + BANK[a.scenario]:#x}), the game '
                 f'state\'s word {word:#x}; Gabriel\'s room: {where(h)[1:3] if where(h) else None}')
    return ok, st


def s3_opening(a, start, lines):
    """from Gabriel's room: confirm every 20 frames, Start every 120 in his room (the name entry's Done), until the scene
    row is a battle's (game state +0x18), a state at each scene change"""
    from libretro_host import Host, PAD, POKE_CORE
    out = os.path.join(a.out, 'boot')
    os.makedirs(out, exist_ok=True)
    h = Host(core=POKE_CORE, options={'beetle_saturn_cart': CARTS[a.cart]}, saves=tempfile.mkdtemp(prefix='bram_', dir=os.environ.get('TMP')))
    h.load_game(a.cue)
    h.load_state(open(start, 'rb').read()); h.run(1)
    last, k, still, lastpic = None, 0, 0, None
    for f in range(a.frames or FRAMES['S3']):
        w = where(h)
        b = {PAD['B']} if f % 20 in range(10, 13) else set()
        if w and w[1] == 1 and f % 120 in range(80, 84): b = {PAD['START']}
        h.buttons = b
        h.run(1)
        w = where(h)
        if w and w[1:3] != (last or (None, None, None))[1:3]:
            h.save_state(os.path.join(out, f'scene_{k}.state'))
            lines.append(f'frame {f}: table {w[0]:08X} scene {w[1]} entry {w[2]} battle {w[3]:#x} -> scene_{k}'); k += 1
            last = w
        if w and w[0] == S3_TABLE and w[3] and w[1] != 0x2B:
            h.run(30)
            st = os.path.join(out, 'boot_end.state'); h.save_state(st)
            lines.append(f'frame {f}: in battle {w[3]:#x} (row {w[1]})')
            return st
        pic = hashlib.sha1(bytes(h.frame[0])).digest() if getattr(h, 'frame', None) else None
        still = still + 1 if pic == lastpic else 0
        lastpic = pic
        if still >= 3000:
            lines.append(f'frame {f}: STOPPED (the same picture for 3,000 frames)'); return None
        if f % 3000 == 2999:
            try: h.screenshot(os.path.join(out, f'f{f + 1}.png'))
            except Exception: pass
    lines.append('no battle reached'); return None


REGIONS = [('game state', 0x06030C50, 12, 0x1A0), ('flags', 0x06030FA0, 0x1AC, 0x200), ('depot', 0x060311A0, 0x3AC, 0x100),
           ('deals', 0x06030DF0, 0x4AC, 0x100), ('friendship', 0x060304E0, 0x5AC, 0x6EA), ('characters', 0x06033BE0, 0x35D8, 0x2940)]
# not compared (as emu/save_unified_play.py): the play time, +0xFD, the scene's own words +0x10..+0x27, flags 0x200-0x2FF
# and 0x108-0x10F (the scene loop's)
SKIP = set(range(0x06030C54, 0x06030C58)) | {0x06030C50 + 0xFD} | set(range(0x06030C60, 0x06030C78)) \
    | set(range(0x06030FE0, 0x06031000)) | {0x06030FC1}


def s3_save(a):
    """--save-s3: the user's real Scenario 3 save (game_lockstep POINTS 'early': SFORCE33_02, made at the flagship church's
    priest, scene 44) in an internal backup RAM; power-on, the Campaign select's Scenario 3 (two DOWN), Gabriel's room,
    Continue (B taps; the record listed first): the logic in RAM against the save's bytes. Then, as
    emu/save_unified_play.py's cycle: Save through the priest's menu (the game resumes in it), the buffer's word, size and
    mark; a power cycle, Scenario 3 chosen again, Continue: the logic against that at the save. Real play throughout"""
    import game_lockstep as G, lockstep, npc_visit
    sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'tools'))
    import save_unified as U
    from libretro_host import Host, PAD, POKE_CORE
    lines = []
    def say(t): lines.append(t); print(t, flush=True)
    import ctypes as C
    def bram(host):
        L = host.lib
        L.retro_get_memory_data.restype = C.c_void_p; L.retro_get_memory_size.restype = C.c_size_t
        return L.retro_get_memory_data(0), L.retro_get_memory_size(0)
    # a fresh power-on's formatted empty internal memory (for the cycle below), from a host of its own first
    e = Host(core=POKE_CORE, options={'beetle_saturn_cart': CARTS[a.cart]}, saves=tempfile.mkdtemp(prefix='bram_', dir=os.environ.get('TMP')))
    e.load_game(a.cue); e.run(30)
    ep, epn = bram(e)
    empty = C.string_at(ep, epn)
    del e
    fname, rec = G.POINTS['early']
    stored, save = G.raw_records(os.path.join(G.WORK, 'incoming', 'saves_2026-11-02', fname))[rec]
    d = tempfile.mkdtemp(prefix='bram_', dir=os.environ.get('TMP'))
    open(os.path.join(d, os.path.splitext(os.path.basename(a.cue))[0] + '.bkr'), 'wb').write(G.bkr(stored))
    h = Host(core=POKE_CORE, options={'beetle_saturn_cart': CARTS[a.cart]}, saves=d)
    h.load_game(a.cue)
    want = struct.unpack_from('>H', save, 12 + 0x10)[0]
    def run(n, b=()):
        for _ in range(n): h.buttons = {PAD[x] for x in b}; h.run(1)
    def press(b, wait): run(3, (b,)); run(wait)
    def settle(limit=3000, idle=40):
        n = 0
        for f in range(limit):
            s = npc_visit.text_state(h)
            run(1, ('B',) if s else ())
            n = 0 if s else n + 1
            if n >= idle: return f
        return None
    def shot(n):
        try: h.screenshot(os.path.join(a.out, f's3save_{n}.png'))
        except Exception: pass
    def continue_(tag):
        """power-on (or a reset) to the game loaded: B every 20 game frames, Start every 120 on the title, the Campaign
        select's Scenario 3; until the scene is the save's"""
        nav = CampselNav(DOWNS['S3'])
        g, raw, stall, loaded, last = 0, None, 0, None, None
        # (as game_lockstep.boot: 9,000 frames from power-on, confirm every 20 game frames, so the game is past Gabriel's
        # lines and back in the priest's menu, where the save was made)
        for f in range(9000):
            w = where(h)
            sc = w[1] if w else 0
            if loaded is None and g > 900 and sc == want and nav.chosen is not None: loaded = f
            b = {PAD['B']} if g % 20 in range(10, 13) else set()
            if loaded is None and g > 900 and sc in (0, 0x2B) and g % 120 in range(60, 64): b = b | {PAD['START']}
            h.buttons = nav.buttons(h, b)
            h.run(1)
            if w and w[1:3] != (last or (None, None, None))[1:3]:
                say(f'  {tag} frame {f}: scene {w[1]} entry {w[2]}'); last = w
            cur = h.r32(lockstep.GAME_FRAME)
            dd = 0 if raw is None else (cur - raw) & 0xFFFFFFFF
            raw = cur
            g += dd if dd <= 8 else 1
            stall = 0 if dd else stall + 1
            if stall >= 8 and stall % 2 == 0: g += 1
        run(60)
        say(f'  {tag}: the choice byte {nav.choice if nav.choice is not None else h.read(CHOICE, 1)[0]:#x}, '
            f'the game loaded at frame {loaded}')
        return loaded
    ok = True
    loaded = continue_('continue')
    shot('loaded')
    def compare(ref, tag):
        out = []
        hi = {nm: h.read(ram, n) for nm, ram, off, n in REGIONS}
        for nm, ram, off, n in REGIONS:
            got, wantb = hi[nm], ref(nm, ram, off, n)
            dif = [ram + i for i in range(n) if got[i] != wantb[i] and ram + i not in SKIP]
            if nm == 'characters':
                by = sorted({(x - ram) % 0xB0 for x in dif})
                out.append(f'{nm}: {len(dif)} bytes differ' + (f' (record offsets {[hex(o) for o in by[:8]]})' if dif else ''))
            else:
                out.append(f'{nm}: {len(dif)} bytes differ' + (f' ({[hex(x) for x in dif[:6]]})' if dif else ''))
        say(f'{tag}: ' + '; '.join(out))
        return out
    word = h.r32(h.r32(GSP))
    say(f'the real save ({fname} {rec}, scene {want}) continued: word {word:#x}, bank table {h.r32(TABLE):08X}')
    compare(lambda nm, ram, off, n: save[off:off + n], 'after Continue, RAM against the save')
    ok &= loaded is not None
    # the internal memory emptied (SYNTHETIC: the template's one 24,344-byte original save leaves no room for a second file,
    # and the unified build writes a new file, never over an original one): the core's backup RAM (libretro memory 0,
    # 32 KB) given the formatted empty memory of a fresh power-on, while the loaded game stays in work RAM
    hp, hn = bram(h)
    en = len(empty)
    if hn == en and hp: C.memmove(hp, empty, en)
    say(f'SYNTHETIC: the internal memory emptied after the load ({en} bytes, a fresh power-on\'s)')
    # the cycle: save at the priest (the game resumes in his menu), power cycle, Continue
    settle(); shot('menu')
    press('DOWN', 20); press('B', 10)
    settle(); shot('records')
    saved = {nm: h.read(ram, n) for nm, ram, off, n in REGIONS}
    bufw = h.r32(0x06097C54)
    for t in range(40):
        press('B', 90)
        if 0x06000000 <= bufw < 0x06100000 and h.read(bufw + U.MARK_AT, 4) == b'SF3D' and h.r32(bufw + 4): break
    run(200); settle(); shot('saved')
    buf = h.r32(0x06097C54)
    head = h.read(buf, 12) if 0x06000000 <= buf < 0x06100000 else bytes(12)
    mark = h.read(buf + U.MARK_AT, 4) if 0x06000000 <= buf < 0x06100000 else b''
    size = struct.unpack('>I', head[:4])[0] + 8
    say(f'saved: word {struct.unpack(">I", head[8:12])[0]:#x}, size {size}, mark {mark!r}')
    h.lib.retro_reset()
    loaded2 = continue_('after the power cycle')
    shot('continued')
    out = compare(lambda nm, ram, off, n: saved[nm], 'after the power cycle and Continue, RAM against the save made')
    ok &= loaded2 is not None and mark == b'SF3D' and any(o.startswith('characters: 0 ') for o in out)
    say(('PASS' if ok else 'FAIL') + ' S3 save and continue')
    open(os.path.join(a.out, 'save_s3.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')
    return ok


def first_battle_row(state):
    import state_patch as SP
    blob = SP.load_blob(state)
    t = int.from_bytes(SP.read(blob, TABLE, 4), 'big')
    for r in range(256):
        if int.from_bytes(SP.read(blob, t + 16 * r + 4, 2), 'big') == 1: return r
    return None


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('cue'); ap.add_argument('scenario', choices=sorted(BANK)); ap.add_argument('out')
    ap.add_argument('--cart', default='none', choices=sorted(CARTS)); ap.add_argument('--frames', type=int)
    ap.add_argument('--cap', type=int, default=40000)
    ap.add_argument('--save-s3', action='store_true', help='S3: the user\'s real save continued, saved again, power cycle, '
                    'continued (s3_save)')
    a = ap.parse_args()
    a.cue = os.path.abspath(a.cue); a.out = os.path.abspath(a.out)
    os.makedirs(a.out, exist_ok=True)
    if a.save_s3: sys.exit(0 if s3_save(a) else 1)
    lines = [f'{a.scenario} on {a.cue} (cart {a.cart})']
    ok, gab = to_gabriel(a, lines)
    res = None
    if not ok:
        res = ('FAIL', 'the Campaign select or Gabriel\'s room not as expected')
    env = dict(os.environ, BANKS_TEST_OUT=a.out)
    py = [sys.executable, '-I']
    state, req = None, []
    if res is None and a.scenario in ('S1', 'S2'):
        b = subprocess.run(py + [os.path.join(HERE, 'banks_s1test.py'), 'boot', a.cue, '--tag', 'boot', '--cart', a.cart,
                                 '--start', gab, '--frames', str(a.frames or FRAMES[a.scenario])],
                           env=env, capture_output=True, text=True, errors='replace')
        open(os.path.join(a.out, 'boot.out'), 'w', encoding='utf-8').write(b.stdout + b.stderr)
        lines += [ln for ln in b.stdout.splitlines() if ln.startswith(('frame', 'end'))]
        state = os.path.join(a.out, 'boot', 'boot_end.state')
        if b.returncode or 'STOPPED' in b.stdout or not os.path.isfile(state) or 'in a bank from frame None' in b.stdout:
            res = ('FAIL', 'the new game did not reach the bank\'s scenes: ' + ((b.stdout.strip().splitlines() or [''])[-1])[:200])
        elif a.scenario == 'S1':
            bs = subprocess.run(py + [os.path.join(HERE, 'banks_s1test.py'), 'base', '--tag', 'boot'], env=env,
                                capture_output=True, text=True, errors='replace')
            open(os.path.join(a.out, 'base.out'), 'w', encoding='utf-8').write(bs.stdout + bs.stderr)
            base = os.path.join(a.out, 'boot', 'base.state')
            row = first_battle_row(base) if bs.returncode == 0 and os.path.isfile(base) else None
            if row is None: res = ('FAIL', 'no field state taking a request, or no battle 1 row: ' + (bs.stdout + bs.stderr).strip()[-160:])
            else:
                state, req = base, ['--request', str(row)]
                lines.append(f'base: {bs.stdout.strip().splitlines()[-1] if bs.stdout.strip() else ""}; battle 1 is row {row}')
    elif res is None:
        state = s3_opening(a, gab, lines)
        if not state: res = ('FAIL', 'S3\'s opening did not reach a battle')
    if res is None:
        b = subprocess.run(py + [os.path.join(HERE, 'battle_cont.py'), a.cue, state, os.path.join(a.out, 'battle'),
                                 '--cap', str(a.cap), '--cart', a.cart] + req, capture_output=True, text=True, errors='replace')
        open(os.path.join(a.out, 'battle.out'), 'w', encoding='utf-8').write(b.stdout + b.stderr)
        line = (b.stdout.strip().splitlines() or [b.stderr.strip()[-200:]])[-1]
        if req: line = f'SYNTHETIC entry (battle 1, row {req[1]}, requested from the field): ' + line
        res = ('PASS' if b.returncode == 0 else 'FAIL', line[:300])
    lines.append(f'{res[0]} {res[1]}')
    open(os.path.join(a.out, 'result.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')
    print('\n'.join(lines[-6:]))
    sys.exit(0 if res[0] == 'PASS' else 1)


if __name__ == '__main__':
    main()
