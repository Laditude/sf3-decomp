"""The polygon defeat's work area, a poison test (gt1, 6 Dec 2026; OPT_POLYGON_DEFEAT, docs/RAM_SLACK.md): does anything the game keeps
depend on what a combat scene leaves in a work-RAM range? emu/polygon_defeat_watch.py marks reads frame by frame, but the battle map's
first frame after a scene both reads and writes the range (its decompressor reading back what it has just written), which a frame's
marks cannot order. Here the same battle is played twice from a state (the player's units AI-led, confirm tapped, as the watch): once
as it is, once with the range filled with 0xA5 on every frame of every combat scene (through the CPUs' caches: the poke core), which
is more than the polygon defeat ever writes there. Every 30 frames each run keeps a hash of work RAM outside the range, of the range,
and of low work RAM, and a picture at the end. Equal outside the range at every check and equal in the range once the map has
written it after each scene: what a scene leaves there is never read. A SYNTHETIC poison on a real-play state.

    python -I emu/polygon_defeat_poison.py IMAGE.cue STATE OUTDIR [--lo 0x060B2000] [--hi 0x060B3B00] [--frames 12000] [--scenes 8]
                                           [--request ROW] [--cart none|4mb]

STATE: a battle of an original disc (the user's own states), or with --request a field state of any image (the owner's save on the
Definitive, emu/status_casters_save.py) and the battle asked for from it (a SYNTHETIC entry). Use an image without the switch: with
it, the poison also lands on the break's own records.

OUTDIR/clean.json, poison.json, clean.png, poison.png and report.txt. Exit status 0 when the runs agree as above."""
import os, sys, json, hashlib, argparse, subprocess
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(HERE, '..', 'tools', 'randomizer'))
X013 = 0x06080000
STEP = 30


def one(a, poison):
    from libretro_host import Host, POKE_CORE
    name = 'poison' if poison else 'clean'
    # (8 Dec 2026: gt1_poison2's "unserialize failed": the state came from status_casters_save.py --cart none, the core here had
    # its default cartridge; the state's cartridge and the core's must match, as in polygon_defeat_play.py)
    options = {} if a.cart is None else {'beetle_saturn_cart': {'none': 'None', '4mb': 'Extended RAM (4MB)'}[a.cart]}
    h = Host(POKE_CORE, options=options, saves=os.path.join(a.out, 'bram_' + name))
    h.load_game(a.cue); h.load_state(a.state)
    if a.request is None:                               # a state in a battle of an original disc: X013's own bytes from the disc
        from smoke_run import track1, RECORDS, BATTLE
        import s3_swap
        disc = s3_swap.Disc(track1(a.cue))
        chars = RECORDS[next(t for t, f in BATTLE.items() if f in disc.files)]
        code = disc.read('X013.BIN')[:16]
    else:                                               # a field state (any image): the battle asked for (SYNTHETIC entry), X013's
        import banks_s1test as T                        # bytes read on its map at the first monster turn
        h.run(1); T.request(h, a.request); h.run(3)
        chars, code, cur0 = 0x06033BE0, None, h.r32(0x0605DC88)
    fill = b'\xA5' * (a.hi - a.lo)
    checks, scenes, inside = [], [], False
    for f in range(a.frames):
        h.buttons = {0} if f % 40 in range(20, 24) else set()
        if f % 30 == 0:
            for c in range(60):
                r = chars + 0xB0 * c
                if h.read(r + 0x99, 1)[0] and h.read(r + 0x97, 1)[0] == 0 and h.r16(r + 0x82): h.write(r + 0x96, b'\x01')
        h.run(1)
        if code is None:
            w = T.where(h)
            u = h.r32(0x0605DC88)
            if w and w[1] == a.request and 0x80 <= u < 0xC0 and u != cur0: code = h.read(X013, 16)
            continue
        now = h.read(X013, 16) != code
        if now and not inside:
            if len(scenes) >= a.scenes: break
            scenes.append([f, None])
        if inside and not now: scenes[-1][1] = f
        inside = now
        if poison and inside: h.write(a.lo, fill)
        if f % STEP == 0:
            hi = h.read(0x06000000, 0x100000)
            o = hashlib.sha1(hi[:a.lo - 0x06000000] + hi[a.hi - 0x06000000:]).hexdigest()[:16]
            rg = hashlib.sha1(hi[a.lo - 0x06000000:a.hi - 0x06000000]).hexdigest()[:16]
            lo = hashlib.sha1(h.read(0x00200000, 0x100000)).hexdigest()[:16]
            checks.append([f, inside, o, rg, lo])
        if f % 1000 == 0: print(f'{name}: frame {f}, scenes {len(scenes)}', flush=True)
    h.screenshot(os.path.join(a.out, name + '.png'))
    json.dump({'frames': f + 1, 'scenes': scenes, 'checks': checks}, open(os.path.join(a.out, name + '.json'), 'w'))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('cue'); ap.add_argument('state'); ap.add_argument('out')
    ap.add_argument('--lo', type=lambda s: int(s, 0), default=0x060B2000)
    ap.add_argument('--hi', type=lambda s: int(s, 0), default=0x060B3B00)
    ap.add_argument('--frames', type=int, default=12000); ap.add_argument('--scenes', type=int, default=8)
    ap.add_argument('--request', type=int, help='STATE is a field: this scene row asked for (a SYNTHETIC entry), as emu/polygon_defeat_play.py')
    ap.add_argument('--cart', choices=['none', '4mb'], help="the state's cartridge (default: the core's own, as the original-disc states)")
    ap.add_argument('--run', choices=['clean', 'poison'])
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    if a.run:
        one(a, a.run == 'poison'); return 0
    for k in ('clean', 'poison'):                       # one emulator at a time, each in its own process (the core is a singleton)
        r = subprocess.run([sys.executable, '-I', os.path.abspath(__file__)] + sys.argv[1:] + ['--run', k])
        if r.returncode: sys.exit(f'{k} run failed ({r.returncode})')
    c = json.load(open(os.path.join(a.out, 'clean.json'))); p = json.load(open(os.path.join(a.out, 'poison.json')))
    lines = [f'image {a.cue}; state {a.state}; range 0x{a.lo:08X}-0x{a.hi:08X} filled with 0xA5 on every combat frame (SYNTHETIC poison)',
             f'clean: {c["frames"]} frames, scenes {c["scenes"]}', f'poison: {p["frames"]} frames, scenes {p["scenes"]}']
    bad = int(c['scenes'] != p['scenes'])
    other = [x[0] for x, y in zip(c['checks'], p['checks']) if x[2] != y[2] or x[4] != y[4]]
    lines.append(f'work RAM outside the range and low work RAM: {len(c["checks"])} checks every {STEP} frames, '
                 + (f'{len(other)} differ (first at frame {other[0]})' if other else 'all equal'))
    bad += bool(other)
    for i, (s, e) in enumerate(c['scenes']):
        nxt = c['scenes'][i + 1][0] if i + 1 < len(c['scenes']) else c['frames']
        if e is None:
            lines.append(f'scene {i + 1} (frames {s}-): the run ended inside it'); continue
        diff = [x[0] for x, y in zip(c['checks'], p['checks']) if e <= x[0] < nxt and x[3] != y[3]]
        same = [x[0] for x, y in zip(c['checks'], p['checks']) if e <= x[0] < nxt and x[3] == y[3]]
        ok = bool(same) and (not diff or max(diff) < min(same))
        lines.append(f'scene {i + 1} (frames {s}-{e}): the range differs on the map at {len(diff)} checks'
                     + (f' (to frame {max(diff)})' if diff else '') + f', equal from frame {min(same) if same else "-"} to the next scene: '
                     + ('the map wrote it over' if ok else 'NOT rewritten'))
        bad += not ok
    pc = hashlib.sha1(open(os.path.join(a.out, 'clean.png'), 'rb').read()).hexdigest()
    pp = hashlib.sha1(open(os.path.join(a.out, 'poison.png'), 'rb').read()).hexdigest()
    lines.append('last picture: ' + ('the same' if pc == pp else 'DIFFERENT')); bad += pc != pp
    lines.append('PASS' if not bad else f'FAIL ({bad})')
    open(os.path.join(a.out, 'report.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')
    print('\n'.join(lines))
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
