"""lma2 (7 Dec 2026): the second mock of the lasting spell areas. SYNTHETIC: values written into a saved battle state, not a build.

A battle state with no range shown; for ONE area round a centre (the spell's real shape) the map's cell colours are written the
way the planned tint pass (docs/ENGINE_NOTES.md "Lasting spell areas") would write them: for every cell of the area, each of its
four Gouraud corner colours = clamp(GOURAUD base + offset) per channel, into CELL_COLOURS (*0x06048964), held steady (no pulse).
The cell's terrain texture, its light and its shading all stay: the tint adds to them.

    python -I emu/lma2_area_mock.py probe OUT_PREFIX [STATE]
    python -I emu/lma2_area_mock.py make  OUT_DIR [--centre X,Z] [--state STATE] [--only miasma,snowstorm,...] [--pre PLAN]

Cell colours: RGB555 words with blue in bits 10-14, green 5-9, red 0-4 (x006_map_colours' SHADE_RGB), 16 = neutral.
"""
import os, sys, json
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from libretro_host import Host, POKE_CORE
from beetle import rzip

CUE = 'P:/Projects/Modding - SF3 Project/SF3Sync/GS-9203_V1.001.cue'
SCENES = 'P:/Projects/Modding - SF3 Project/Work/runs/scenes/'
STATE = SCENES + 'sc7_end.state'
RM = 0x060B9000
BLOCK_PLACES, CELL_COLOURS, GOURAUD, SHADE_STEP, REFRESH = 0x06048960, 0x06048964, 0x06048998, 0x0604898C, 0x0604897C
SAT = {'A': 'B', 'B': 'A', 'C': 'R', 'X': 'Y', 'Y': 'X', 'Z': 'L', 'L': 'L2', 'R': 'R2', 'START': 'START',
       'UP': 'UP', 'DOWN': 'DOWN', 'LEFT': 'LEFT', 'RIGHT': 'RIGHT'}

# the shapes: (dx, dz) squares round the centre. Miasma's plus is the game's own area 2 (0x0607B9D8, dh 18); the 3 x 3 and 5 x 5
# are the spell pack's new shapes (sspl family F7), also given the plus's height limit 18 here.
PLUS = [(0, 0), (1, 0), (-1, 0), (0, 1), (0, -1)]
SQ3 = [(x, z) for z in (-1, 0, 1) for x in (-1, 0, 1)]
SQ5 = [(x, z) for z in range(-2, 3) for x in range(-2, 3)]
DH = 18
# the tint offsets from neutral 16 (R, G, B): lma1's plan 4.2 table
AREAS = {
    'miasma': ('Miasma', PLUS, (-8, 6, -8)),
    'snowstorm': ('Snowstorm', SQ3, (12, 13, 15)),
    'thunderstrike': ('Thunderstrike', SQ5, (-7, -7, -1)),
    'nightfall': ('Nightfall', SQ3, (-14, -14, -14)),
}


def rec_of(u):
    return 0x06033BE0 + 0xB0 * u if u < 60 else 0x0602BAA0 + 0xB0 * u


def marker_cell(h):
    g = h.r32(h.r32(0x0605DC8C) + 108)
    return (h.r32(g + 12) >> 21) & 0x7FF, (h.r32(g + 20) >> 21) & 0x7FF


def open_host(state):
    h = Host(core=POKE_CORE)
    h.load_game(CUE)
    d = open(state, 'rb').read()
    h.load_state(rzip(d) if d[:5] == b'#RZIP' else d)
    h.run(2)
    return h


def pre(h, plan):
    for step in plan.split(','):
        k, _, v = step.partition(':')
        if k == 'W': h.run(int(v))
        elif k == 'ZTO':
            u = int(v)
            want = (h.read(rec_of(u) + 0x7C, 1)[0], h.read(rec_of(u) + 0x7E, 1)[0])
            for i in range(60):
                h.hold(SAT['Z'], 4, 12); h.run(40)
                if marker_cell(h) == want: break
            print('unit', u, 'cell', want, 'reached' if marker_cell(h) == want else 'NOT REACHED')
        elif step:
            h.hold('+'.join(SAT[b] for b in k.split('+')), int(v or 4), 12)


def clear_ranges(h):
    """no range shown: the range map cleared and the shading redone (render.py's 'base')"""
    h.write(RM, b'\xff' * 4096)
    h.write(SHADE_STEP, b'\x02')
    h.write(REFRESH, b'\x80')
    h.run(8)


def window(h):
    """the 8 x 8 window's block places: {block: slot}"""
    bp = h.r32(BLOCK_PLACES)
    out = {}
    for i in range(64):
        b = h.r16(bp + i * 10)
        if b < 0x8000: out[b] = i
    return out


def cell_slot(win, cx, cz):
    blk = (cz // 4) * 16 + cx // 4
    if blk not in win: return None
    i = win[blk]
    return (CELL_COLOURS and ((i // 8) * 128 + (i % 8) * 4 + (cz % 4) * 32 + (cx % 4)))


def clamp5(v):
    return 0 if v < 0 else 31 if v > 31 else v


def tint_word(w, off):
    r, g, b = w & 31, (w >> 5) & 31, (w >> 10) & 31
    return (w & 0x8000) | (clamp5(b + off[2]) << 10) | (clamp5(g + off[1]) << 5) | clamp5(r + off[0])


def cell_height(h, cx, cz):
    """a cell's ground height byte from the height map (25 bytes a block: 5 x 5 corner heights; corner (0,0) of the cell)"""
    hm = h.r32(0x060489EC)
    blk = (cz // 4) * 16 + cx // 4
    return h.read(hm + blk * 25 + (cz % 4) * 5 + (cx % 4), 1)[0]


def write_area(h, centre, shape, off, dh=DH):
    """the tint: for each square of the shape that is in the window and within dh of the centre's height, its four corner
    colours = base + off. Returns the cells written."""
    win = window(h)
    cx0, cz0 = centre
    h0 = cell_height(h, cx0, cz0)
    base = h.r32(GOURAUD)
    dst = h.r32(CELL_COLOURS)
    done = []
    for dx, dz in shape:
        cx, cz = cx0 + dx, cz0 + dz
        if not (0 <= cx < 64 and 0 <= cz < 64): continue
        if abs(cell_height(h, cx, cz) - h0) > dh: continue
        s = cell_slot(win, cx, cz)
        if s is None: continue
        src = h.read(base + (cz * 64 + cx) * 8, 8)
        out = b''
        for k in range(4):
            w = (src[2 * k] << 8) | src[2 * k + 1]
            w = tint_word(w, off)
            out += bytes((w >> 8, w & 255))
        h.write(dst + s * 8, out)
        done.append((cx, cz))
    return done


def probe(out, state):
    h = open_host(state)
    pre(h, 'B:4,W:40,B:4,W:40')
    h.screenshot(out + '_probe.png')
    win = window(h)
    print('marker', marker_cell(h), 'window blocks', len(win), 'view bx,bz', h.r16(0x06048994), h.r16(0x060489BC))
    print('CELL_COLOURS ptr %08X GOURAUD ptr %08X' % (h.r32(CELL_COLOURS), h.r32(GOURAUD)))
    seen = {}
    for u in range(0, 126):
        r = rec_of(u)
        x, z = h.read(r + 0x7C, 1)[0], h.read(r + 0x7E, 1)[0]
        d = h.read(r, 16).hex()
        if (x or z) and d != '00' * 16: seen[u] = (x, z, d)
    for u, v in seen.items(): print('unit', u, v)
    mx, mz = marker_cell(h)
    for dz in range(-3, 4):
        print(' '.join('%3d' % cell_height(h, mx + dx, mz + dz) if 0 <= mx + dx < 64 and 0 <= mz + dz < 64 else '  .' for dx in range(-3, 4)))
    # one trial tint (full Snowstorm table) round the marker, steadiness checked over 30 frames
    done = write_area(h, (mx, mz), SQ5, (12, 13, 15))
    print('trial wrote', done)
    h.run(1); h.screenshot(out + '_trial1.png')
    h.run(30); h.screenshot(out + '_trial30.png')
    h.close()


def goto(h, target):
    """the free cursor's marker moved to a cell: each direction's effect on the marker is learnt by one press, then used"""
    delta = {}
    for b in ('RIGHT', 'DOWN'):
        a = marker_cell(h)
        h.hold(SAT[b], 4, 12); h.run(20)
        c = marker_cell(h)
        delta[b] = (c[0] - a[0], c[1] - a[1])
        print('press', b, 'moves the marker', a, '->', c)
    for i in range(40):
        c = marker_cell(h)
        if c == target: break
        # solve target - c = p * delta[RIGHT] + q * delta[DOWN] (small integers) and press accordingly
        want = (target[0] - c[0], target[1] - c[1])
        best = None
        for p in range(-6, 7):
            for q in range(-6, 7):
                e = (p * delta['RIGHT'][0] + q * delta['DOWN'][0] - want[0], p * delta['RIGHT'][1] + q * delta['DOWN'][1] - want[1])
                cost = abs(e[0]) + abs(e[1])
                if best is None or (cost, abs(p) + abs(q)) < best[0]: best = ((cost, abs(p) + abs(q)), p, q)
        _, p, q = best
        if p == 0 and q == 0: break
        if p: h.hold(SAT['RIGHT' if p > 0 else 'LEFT'], 4, 12)
        elif q: h.hold(SAT['DOWN' if q > 0 else 'UP'], 4, 12)
        h.run(20)
    print('marker now', marker_cell(h), 'wanted', target)


def make(out_dir, state, centre, only, plan, frames=40, scale=3):
    os.makedirs(out_dir, exist_ok=True)
    h = open_host(state)
    pre(h, plan)
    if centre: print('marker', put_marker(h, centre))
    clear_ranges(h)
    h.run(20)
    snap = h.state_bytes()
    mx, mz = marker_cell(h)
    centre = centre or (mx, mz)
    print('centre', centre, 'cell height', cell_height(h, *centre))
    frames_out = []
    order = [('noarea', None)] + [(k, AREAS[k]) for k in AREAS if not only or k in only]
    order += [(k + '_soft', (AREAS[k][0] + ' (half strength)', AREAS[k][1], tuple(int(round(v / 2)) for v in AREAS[k][2]))) for k in AREAS if not only or k in only]
    n = 0
    for key, spec in order:
        h.load_state(snap)
        h.run(1)
        done = []
        if spec:
            done = write_area(h, centre, spec[1], spec[2])
        h.run(frames)
        if spec:                                   # held steady: the same cells still carry the tint, later frames equal the first
            before = [h.read(h.r32(CELL_COLOURS) + cell_slot(window(h), cx, cz) * 8, 8) for cx, cz in done]
            h.run(60)
            after = [h.read(h.r32(CELL_COLOURS) + cell_slot(window(h), cx, cz) * 8, 8) for cx, cz in done]
            print(key, 'steady over 60 more frames:', before == after)
        raw = '%s/_raw_%s.png' % (out_dir, key)
        h.screenshot(raw)
        print(key, 'cells written', len(done), done)
        frames_out.append((key, spec, raw, done))
    h.close()
    json.dump([(k, sp, raw, done) for k, sp, raw, done in frames_out], open(out_dir + '/frames.json', 'w'))


def compose(out_dir, scale=3):
    """the labelled, enlarged pictures from the raw frames (run outside the queue: no emulator)"""
    from PIL import Image, ImageDraw
    frames_out = [(k, sp, raw, done) for k, sp, raw, done in json.load(open(out_dir + '/frames.json'))]
    for i, (key, spec, raw, done) in enumerate(frames_out):
        im = Image.open(raw).convert('RGB')
        im = im.resize((im.width * scale, im.height * scale), Image.NEAREST)
        bar = Image.new('RGB', (im.width, 44), (20, 20, 20))
        d = ImageDraw.Draw(bar)
        title = 'No area (the same frame)' if not spec else '%s: %s, %d cells, tint R%+d G%+d B%+d' % (
            spec[0], {5: 'plus', 9: '3 x 3', 25: '5 x 5'}.get(len(spec[1]), '?'), len(done), *spec[2])
        d.text((6, 4), title, fill=(255, 255, 255))
        d.text((6, 22), 'SYNTHETIC: cell colours written into a saved battle state (sc7), not a build. Held steady.', fill=(255, 210, 60))
        pic = Image.new('RGB', (im.width, im.height + 44))
        pic.paste(bar, (0, 0)); pic.paste(im, (0, 44))
        name = '%02d_%s.png' % (i, 'no_area' if not spec else key)
        pic.save(os.path.join(out_dir, name))
        print('wrote', name)


def coords(out, state, plan, xs, zs):
    """stripe pictures to read cell coordinates off the screen: cells coloured by x % 3, then by z % 3 (red / green / blue)"""
    h = open_host(state)
    pre(h, plan)
    clear_ranges(h)
    h.run(20)
    snap = h.state_bytes()
    for mode in ('x', 'z'):
        h.load_state(snap); h.run(1)
        for cx in range(*xs):
            for cz in range(*zs):
                v = (cx if mode == 'x' else cz) % 3
                off = [(15, -12, -12), (-12, 15, -12), (-12, -12, 15)][v]
                write_area(h, (cx, cz), [(0, 0)], off, dh=255)
        h.run(10)
        h.screenshot('%s_coords_%s.png' % (out, mode))
    print('marker', marker_cell(h))
    h.close()


def cursor_test(out, state):
    h = open_host(state)
    pre(h, 'B:4,W:40,B:4,W:40')
    snap = h.state_bytes()
    for b in ('RIGHT', 'LEFT', 'UP', 'DOWN'):
        for n in (1, 2, 4):
            h.load_state(snap); h.run(2)
            a = marker_cell(h)
            h.hold(SAT[b], n, 12); h.run(60)
            print(b, 'hold', n, a, '->', marker_cell(h))
    h.load_state(snap); h.run(2)
    for i in range(3):
        h.hold(SAT['DOWN'], 2, 12); h.run(40); print('DOWN x', i + 1, marker_cell(h))
    h.close()


def put_marker(h, cell, frames=90):
    """the free cursor's marker written onto a cell (its position words: cell << 21 + a half cell); the camera follows it"""
    g = h.r32(h.r32(0x0605DC8C) + 108)
    h.write(g + 12, ((cell[0] << 21) | (1 << 20)).to_bytes(4, 'big'))
    h.write(g + 20, ((cell[1] << 21) | (1 << 20)).to_bytes(4, 'big'))
    h.run(frames)
    return marker_cell(h)


def cam_test(out, state, targets):
    h = open_host(state)
    pre(h, 'B:4,W:40,B:4,W:40')
    snap = h.state_bytes()
    for t in targets:
        h.load_state(snap); h.run(2)
        m = put_marker(h, t)
        print('target', t, 'marker', m)
        h.screenshot('%s_cam_%d_%d.png' % (out, t[0], t[1]))
    h.close()


def main():
    a = sys.argv[1:]
    if a[0] == 'probe':
        probe(a[1], a[2] if len(a) > 2 else STATE)
    elif a[0] == 'coords':
        coords(a[1], STATE, 'B:4,W:40,B:4,W:40', (4, 22), (28, 46))
    elif a[0] == 'cursor':
        cursor_test(a[1], STATE)
    elif a[0] == 'cam':
        cam_test(a[1], STATE, [(12, 35), (12, 36), (11, 34)])
    elif a[0] == 'compose':
        compose(a[1])
    elif a[0] == 'make':
        opt = {k: v for k, v in (x[2:].split('=', 1) for x in a[2:] if x.startswith('--'))}
        centre = tuple(int(v) for v in opt['centre'].split(',')) if 'centre' in opt else None
        only = opt['only'].split(',') if 'only' in opt else None
        make(a[1], opt.get('state', STATE), centre, only, opt.get('pre', 'B:4,W:40,B:4,W:40'))


if __name__ == '__main__':
    main()
