"""A scene of a Beetle state looked at for its map's moving texture (28 Nov 2026, sync7: the fountain of Central Saraband).

    python -I emu/scene_probe.py IMAGE STATE OUT --scene N.E[,N.E ...] [--settle 240] [--every 20] [--shots 8] [--b-every 40]

IMAGE: the image prefix (IMAGE.cue) the STATE (a state of that image, e.g. emu/sync_run.py --states) was made on. The state's
field scene is left for scene N entry E the way the game's own scripted changes leave one (the game state's scene word, mode
999 in the leader's region word 1; SYNTHETIC like the guide's forced moves: the scene is entered by its own set-up code, as
from a neighbour's exit), the confirm tapped every --b-every frames (a scene's opening lines), and after --settle frames in the
scene --shots screenshots every --every frames. Logged with each: X006's texture animation count (0x0604873C) and each one's
state word (0x06048750; bit 15 paused) and wait (0x060487C0), the map header (0x06048700), and the number of pixels that
changed from the shot before (and their bounding box): a map with a flowing fountain changes inside the same few rectangles
every few frames, one without changes nowhere (the walkers aside).
Writes OUT/probe.log and OUT/probe_<frame>.png."""
import os, sys, struct, argparse, tempfile
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from libretro_host import Host, PAD, POKE_CORE      # noqa: E402

GSP, FIELD, MSG = 0x0602A054, 0x0602A06C, 0x06023B04
TEX_COUNT, TEX_STATE, TEX_WAIT, HDR = 0x0604873C, 0x06048750, 0x060487C0, 0x06048700
FIELD_MENU = 0x060304BB


def pixels(h):
    data, w, hh, pitch = h.frame
    bpp = 4 if h.pixfmt == 1 else 2
    return [bytes(data[y * pitch:y * pitch + w * bpp]) for y in range(hh)], w, hh


def changed(a, b, w):
    """(count, bbox) of the pixels that differ between two pictures (row lists)"""
    n, x0, y0, x1, y1 = 0, 10 ** 9, 10 ** 9, -1, -1
    for y, (ra, rb) in enumerate(zip(a, b)):
        if ra == rb: continue
        bp = len(ra) // w
        for x in range(w):
            if ra[x * bp:(x + 1) * bp] != rb[x * bp:(x + 1) * bp]:
                n += 1; x0, x1, y0, y1 = min(x0, x), max(x1, x), min(y0, y), max(y1, y)
    return n, (x0, y0, x1, y1) if n else None


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('image'); ap.add_argument('state'); ap.add_argument('out')
    ap.add_argument('--scene', required=True)
    ap.add_argument('--settle', type=int, default=240)
    ap.add_argument('--every', type=int, default=20)
    ap.add_argument('--shots', type=int, default=8)
    ap.add_argument('--b-every', type=int, default=40)
    ap.add_argument('--control', type=int, default=300)
    ap.add_argument('--limit', type=int, default=40000)
    ap.add_argument('--cart', default='none')
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    log = open(os.path.join(a.out, 'probe.log'), 'w', encoding='utf-8')

    def say(t):
        print(t, flush=True); log.write(t + '\n'); log.flush()
    h = Host(core=POKE_CORE, saves=tempfile.mkdtemp(prefix='bram_', dir=os.environ.get('TMP')), options={'beetle_saturn_cart': 'None'})
    h.load_game(a.image + '.cue')
    h.load_state(open(a.state, 'rb').read()); h.run(1)
    g = h.r32(GSP)
    say(f'# {a.state}: scene {h.r16(g + 0x10)}.{h.r16(g + 0x12)}')
    # the player's control first, as emu/sync_run.py finds it: the confirm tapped (cutscenes, lines) until the field menu stays
    # open for --control frames with no new message; the menu closed (A), then the scene left for s_.e_ (SYNTHETIC)
    menu_at, msgs, fr = None, {h.r32(MSG)}, 0
    while fr < a.limit:
        h.buttons = {PAD['B']} if fr % 40 in range(20, 24) else set()
        h.run(1); fr += 1
        m = h.r32(MSG)
        if m not in msgs: msgs.add(m); menu_at = None
        elif menu_at is None and h.read(FIELD_MENU, 1)[0]: menu_at = fr
        if menu_at is not None and fr - menu_at > a.control: break
    g = h.r32(GSP)
    say(f'frame {fr}: control in scene {h.r16(g + 0x10)}.{h.r16(g + 0x12)}: leaving it for {a.scene} (SYNTHETIC, mode 999)')
    for k in range(90):
        h.buttons = {PAD['A']} if k % 30 in range(10, 14) else set(); h.run(1)
    h.buttons = set(); h.run(30)
    for tgt in a.scene.split(','):
        s_, e_ = (int(x) for x in tgt.split('.'))
        g = h.r32(GSP)
        h.write(g + 0x10, struct.pack('>HH', s_, e_)); h.write(h.r32(FIELD) + 4, struct.pack('>I', 999))
        up, f, last, shots, prev = None, 0, None, 0, None
        while shots < a.shots and f < 6000:
            h.buttons = set()
            h.run(1); f += 1
            g = h.r32(GSP)
            cur = (h.r16(g + 0x10), h.r16(g + 0x12)) if 0x06000000 <= g < 0x06100000 else None
            if cur != last:
                say(f'frame {f}: scene {cur}'); last = cur
                up = f if cur == (s_, e_) else None
            if up is None or f - up < a.settle: continue
            if (f - up - a.settle) % a.every: continue
            n = h.r16(TEX_COUNT)
            st = [h.r16(TEX_STATE + 2 * k) for k in range(min(n, 8))]
            wt = [h.r16(TEX_WAIT + 2 * k) for k in range(min(n, 8))]
            cur_px, w, hh = pixels(h)
            ch = changed(prev, cur_px, w) if prev else (None, None)
            name = f'probe_{s_}_{e_}_{f}.png'
            h.screenshot(os.path.join(a.out, name))
            say(f'frame {f}: shot {name}: texture animations {n}, states {[hex(x) for x in st]}, waits {wt}, header {h.r32(HDR):#x}; '
                f'pixels changed from the shot before: {ch[0]}, box {ch[1]}')
            prev = cur_px; shots += 1
    say('# done')


if __name__ == '__main__':
    main()
