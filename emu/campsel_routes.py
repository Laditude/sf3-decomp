"""The Definitive's start, every route (the user's flow, 23 Nov 2026, playtest P2; decomp/s3/campsel.c, x1dream.c): from
power-on, the title, Start, the generic Gabriel's room (S3's X1DREAM, scene 1 entry 1) where the Campaign select opens,
then one route a run:

    python -I emu/campsel_routes.py IMAGE.cue OUT_DIR --route cancel|s3|sync|s1|s2 [--quit] [--cart None]

  cancel  cancel on the list: the title (scene 0 entry 1, S3's table), no choice
  s3      Scenario 3: the room goes on (scene 1.1 kept, the overlay gone, X033 back at 0x06078000, the list not shown
          again), then the file menu's Begin and the name entry (B every 20 game frames, Start every 120): X002's new
          game, S3's opening (scene 0x2B)
  sync    the Synchronology (open only on a test image built with it open): the room left and entered again (a fade to
          black, the room again, scene 1.1), the list not shown again, choice byte 0x30
  s1, s2  Scenario 1 or 2: the bank's own Gabriel scene (scene 4 entry 1 on the bank's scene table, X002 0x06030260
          not S3's 0x0602F7D0), then Begin and the name entry: the bank's new game (S1 38, S2 46)
  --quit  (s1, s2; SYNTHETIC) after the new game's first field scene, the title return requested as the engine's warp
          0x309 does (game state scene 1 entry 2, the exit word 999): the bank's own X1DREAM 4.2 (its leaving lines),
          then the Definitive's title (S3's table, scene 0 entry 1). The field loop that takes the request can be far
          into the scenario: --quit-from STATE (no --route) starts from such a state instead (emu/banks_s1test.py base's
          base.state, after its boot)
Every scene change is logged with a state and a screenshot in OUT_DIR; result.txt ends PASS or FAIL. The cursor is moved to
the route's entry by its place in the overlay's block (read from the image)."""
import os, sys, struct, argparse, tempfile, hashlib
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE, os.path.join(HERE, '..', 'tools', 'data'), os.path.join(HERE, '..', 'tools', 'disc'),
                os.path.join(HERE, '..', 'tools', 'text')]
from campsel_nav import list_open, CHOICE      # noqa: E402

GSP, GS2P, TABLE, S3_TABLE, OVERLAY = 0x0602A054, 0x0602A06C, 0x06030260, 0x0602F7D0, 0x06078000
ENTRY = {'s3': 'Scenario 3', 'sync': 'Synchronology', 's1': 'Scenario 1', 's2': 'Scenario 2'}
NEW_GAME = {'s3': 0x2B, 's1': 38, 's2': 46}


def where(h):
    gs = h.r32(GSP)
    if not 0x06000000 <= gs < 0x06100000: return None
    return h.r32(TABLE), h.r16(gs + 0x10), h.r16(gs + 0x12)


def main():
    from libretro_host import Host, PAD, POKE_CORE
    import x5lib
    from iso import Iso
    from campsel_shots import block
    ap = argparse.ArgumentParser()
    ap.add_argument('cue'); ap.add_argument('out')
    ap.add_argument('--route', default='quit', choices=('cancel', 's3', 'sync', 's1', 's2', 'quit'))
    ap.add_argument('--quit', action='store_true')
    ap.add_argument('--quit-from', help='(SYNTHETIC) a bank field state taking requests: the title return from it')
    ap.add_argument('--cart', default='None')
    ap.add_argument('--frames', type=int, default=20000)
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    iso = Iso(x5lib.track1(a.cue))
    files = {e['name']: e for e in iso.walk()}
    blk = os.path.join(a.out, '_CAMPSEL.BIN')
    open(blk, 'wb').write(iso.read(files['_CAMPSEL.BIN']['lba'], files['_CAMPSEL.BIN']['size']))
    entries = block(blk)[0]
    x033 = iso.read(files['X033.BIN']['lba'], 64)
    lines, bad = [f'{a.route} on {a.cue}'], []
    def say(t): lines.append(t); print(t, flush=True)
    def check(ok, what):
        say(('ok    ' if ok else 'FAIL  ') + what)
        if not ok: bad.append(what)
    h = Host(core=POKE_CORE, options={'beetle_saturn_cart': a.cart},
             saves=tempfile.mkdtemp(prefix='bram_', dir=os.environ.get('TMP')))
    h.load_game(a.cue)
    k = 0
    last = None
    def log(f):
        nonlocal k, last
        w = where(h)
        if w and w != last:
            st = os.path.join(a.out, f'scene_{k}.state')
            h.save_state(st)
            try: h.screenshot(os.path.join(a.out, f'scene_{k}.png'))
            except Exception: pass
            say(f'frame {f}: table {w[0]:08X} scene {w[1]:#x} entry {w[2]} -> scene_{k}')
            k += 1
            last = w
        return w
    if a.quit_from:
        # SYNTHETIC: from a bank's field loop that takes a request (emu/banks_s1test.py base's base.state), the title
        # return requested as the engine's warp 0x309 does (scene 1 entry 2, the field's exit word 999): the bank's own
        # X1DREAM 4.2 (its leaving lines), its title's scene 2 -> the Definitive's title (S3's table, scene 0 entry 1)
        h.load_state(open(a.quit_from, 'rb').read())
        h.run(1)
        w0 = log(0)
        gs, gs2 = h.r32(GSP), h.r32(GS2P)
        h.write(gs + 0x10, struct.pack('>HH', 1, 2))
        h.write(gs2 + 4, struct.pack('>I', 999))
        say(f'SYNTHETIC: from {a.quit_from} (table {w0[0]:08X}, scene {w0[1]:#x}), the title return requested')
        seen42, w = None, w0
        for f in range(1, 12000):
            w = log(f)
            h.buttons = {PAD['B']} if f % 40 in range(20, 24) else set()
            h.run(1)
            w = where(h)
            if w and w[1:3] == (4, 2) and w[0] != S3_TABLE and seen42 is None: seen42 = f
            if w and w[1:3] == (0, 1) and w[0] == S3_TABLE: break
        log(f)
        check(w0[0] != S3_TABLE, 'the start is in a bank\'s game (its scene table)')
        check(seen42 is not None, f'the bank\'s own leaving lines (its X1DREAM 4.2) at frame {seen42}')
        check(w[1:3] == (0, 1) and w[0] == S3_TABLE, f'then the Definitive\'s title (scene {w[1]}.{w[2]}, table {w[0]:08X})')
        return finish(a, lines, bad)
    # 1. power-on, Start on the title until the list is up (in the room)
    for f in range(15000):
        w = log(f)
        h.buttons = {PAD['START']} if f > 900 and f % 120 in range(60, 64) and not (w and w[1:3] == (1, 1)) else set()
        h.run(1)
        if list_open(h): break
    else:
        check(False, 'the list opened'); return finish(a, lines, bad)
    w = where(h)
    check(w[1:3] == (1, 1) and w[0] == S3_TABLE, f'the list is up in S3\'s Gabriel\'s room (scene {w[1]}.{w[2]}, S3\'s '
                                                 f'table) at frame {f}')
    h.buttons = set()
    h.run(40)
    h.save_state(os.path.join(a.out, 'list.state'))
    try: h.screenshot(os.path.join(a.out, 'list.png'))
    except Exception: pass
    # 2. the cursor to the route's entry, then confirm (Saturn A: the RetroPad's B) or cancel (Saturn B: its A)
    if a.route == 'cancel':
        h.hold('A', 4, 8)
    else:
        names = [e[3] for e in entries]
        first = next(i for i, e in enumerate(entries) if e[0] and 0x10 <= e[1] < 0x20)
        want = names.index(ENTRY[a.route])
        check(entries[want][0] == 1, f'{ENTRY[a.route]!r} is open on this image')
        d = want - first
        for _ in range(abs(d)):
            h.hold('DOWN' if d > 0 else 'UP', 4, 12)
        h.run(20)
        h.hold('B', 4, 8)
    chosen = f
    # 3. after the list
    seen_list_again, dark, lit_after_dark, x033_back = False, False, False, False
    g = 0
    for f in range(chosen, chosen + a.frames):
        w = log(f)
        if w is None: h.run(1); continue
        if a.route in ('s3', 's1', 's2') and f - chosen > (620 if a.route == 's3' else 120):
            # the room's and the bank room's input: B every 20 frames (the dialogue, Begin), Start every 120 in the
            # rooms (the name entry's Done)
            b = {PAD['B']} if (f - chosen) % 40 in range(20, 24) else set()
            if w[1] in (1, 4) and (f - chosen) % 240 in range(160, 164): b = {PAD['START']}
            h.buttons = b
        else:
            h.buttons = set()
        h.run(1)
        if list_open(h) and f - chosen > 60: seen_list_again = True
        if a.route == 'sync' and h.frame:
            px = bytes(h.frame[0])[::997]
            if max(px) < 24: dark = True
            elif dark and w[1:3] == (1, 1): lit_after_dark = True
        if a.route == 'cancel' and w[1:3] == (0, 1) and w[0] == S3_TABLE and f - chosen > 30: break
        if a.route == 's3' and f - chosen == 600:
            x033_back = h.read(OVERLAY, 64) == x033
            check(w[1:3] == (1, 1) and x033_back, f'Scenario 3: the room goes on (scene {w[1]}.{w[2]}), X033 at '
                                                  f'0x06078000 again over the overlay (the file\'s first 64 bytes: {x033_back})')
        if a.route == 'sync' and f - chosen == 1500: break
        if a.route in NEW_GAME and w[1] == NEW_GAME[a.route] and (a.route == 's3' or w[0] != S3_TABLE):
            h.run(60)
            break
    w = where(h)
    choice = h.read(CHOICE, 1)[0]
    if a.route == 'cancel':
        check(w[1:3] == (0, 1) and w[0] == S3_TABLE and choice == 0, f'cancel: the title (scene {w[1]}.{w[2]}), no '
                                                                     f'choice ({choice:#x})')
    elif a.route == 'sync':
        check(choice == 0x30, f'the choice byte {choice:#x} (want 0x30)')
        x033_back = h.read(OVERLAY, 64) == x033
        check(dark and lit_after_dark and w[1:3] == (1, 1) and w[0] == S3_TABLE and x033_back,
              f'the room left (black) and entered again (its start loads X033 over the overlay: {x033_back}): '
              f'{dark} / {lit_after_dark}, scene {w[1]}.{w[2]}')
        check(not seen_list_again, 'the list not shown again')
    else:
        bank = {'s3': 0, 's1': 1, 's2': 2}[a.route]
        check(choice == 0x10 + bank, f'the choice byte {choice:#x} (want {0x10 + bank:#x})')
        check(not seen_list_again, 'the list not shown again')
        check(w[1] == NEW_GAME[a.route] and (w[0] == S3_TABLE) == (bank == 0),
              f'the new game: scene {w[1]:#x}.{w[2]} on table {w[0]:08X} (want {NEW_GAME[a.route]:#x} on '
              f'{"S3" if bank == 0 else "the bank"}\'s)')
        rooms = [ln for ln in lines if f'scene 0x4 entry 1' in ln and not ln.split()[3].startswith('0602F7D0')]
        if bank: check(bool(rooms), f'the bank\'s own Gabriel scene (4.1 on its table) came first: {rooms[:1]}')
    if a.quit and a.route in ('s1', 's2') and not bad:
        # SYNTHETIC: the title return requested as the engine's warp 0x309 does (scene 1 entry 2, the field's exit word
        # 999), in the first field loop of the bank's game that takes a request (as banks_s1test.py base finds one: from
        # the new game on, every 40 frames a request tried for 3 frames, else the dialogue moved on with a button)
        taken_at = None
        for t in range(0, 20000, 40):
            cand = h.state_bytes()
            gs, gs2 = h.r32(GSP), h.r32(GS2P)
            h.write(gs + 0x10, struct.pack('>HH', 1, 2))
            h.write(gs2 + 4, struct.pack('>I', 999))
            h.buttons = set(); h.run(3)
            if h.r32(h.r32(GS2P) + 4) != 999:
                taken_at = f + t
                break
            h.load_state(cand)
            h.buttons = {PAD['A']} if h.read(0x060304BB, 1)[0] else {PAD['B']}
            h.run(3); h.buttons = set(); h.run(37)
        check(taken_at is not None, f'SYNTHETIC: the title return requested (scene 1 entry 2, exit word 999) in a field '
                                    f'loop, {taken_at - f if taken_at else None} frames after the new game\'s scene {w[1]:#x}')
        seen42 = None
        for f in range(taken_at or f, (taken_at or f) + 8000):
            w = log(f)
            h.buttons = {PAD['B']} if f % 40 in range(20, 24) else set()
            h.run(1)
            w = where(h)
            if w and w[1:3] == (4, 2) and w[0] != S3_TABLE: seen42 = f
            if w and w[1:3] == (0, 1) and w[0] == S3_TABLE: break
        check(seen42 is not None, 'the bank\'s own leaving lines (its X1DREAM 4.2)')
        check(w[1:3] == (0, 1) and w[0] == S3_TABLE, f'then the Definitive\'s title (scene {w[1]}.{w[2]}, S3\'s table)')
    return finish(a, lines, bad)


def finish(a, lines, bad):
    lines.append('VERDICT: ' + ('PASS' if not bad else f'{len(bad)} FAIL'))
    print(lines[-1])
    open(os.path.join(a.out, 'result.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
