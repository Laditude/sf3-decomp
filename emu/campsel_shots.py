"""The Campaign select (decomp/s3/campsel.c) against the user's final mockup round (23 Nov 2026, playtest P3): every entry
on a built image, its screenshot at the mockup's scale beside the mockup's picture, and the VDP state that a screenshot
could hide checked.

    python -I emu/campsel_shots.py IMAGE.cue OUT_DIR [--block _CAMPSEL.BIN] [--mockup DIR] [--cart None]

From power-on: Start every 120 frames (after 900; not in Gabriel's room, where Start would choose) until the list is up
in S3's Gabriel's room (campsel_nav.list_open; the user's flow of 23 Nov 2026), the cursor up to the first entry, then each entry in turn (down), shown when X003's box cursor is at its widest (the mockup's pulse inset 0:
the frame of the 11-frame pulse whose box is largest). For each entry, in its saved state:
  - the top window: X003's window +54 kind 2 (unshaded) with a banner, 0 (shaded, as the list) without;
  - the banner: one VDP1 command in the walked list that draws an RGB (mode 5) 160 x 52 texture from the entry's
    banner address (the block's art in 1ST's texture map, marked with one handle), at screen (80, 7)-(239, 58), and the
    16,640 bytes of VDP1 memory there equal to the banner in the file;
  - the texture map blocks of that handle cover the art and nothing the title draws (its other textures' ranges);
  - none of these for an entry without a banner (its name, yellow or grey, instead).
Also the frame lines of the three windows (rows at x 150, columns at y 120 and 200) and the cursor box at its widest
against the mockup's picture (whose background is Gabriel's room too). Then confirm on the last entry when it is grey:
refused, the list stays, no choice. Then cancel: the windows close, the art's blocks are free again, the title, no
choice. Then Start again: the room, the list again with its art, the first open scenario (where the cursor starts)
chosen: its choice byte, the art freed, and its Gabriel scene (Scenario 3: the room goes on, 1.1; 1 or 2: their own
X1DREAM, 4.1, in their bank; chosen.png). emu/campsel_routes.py runs each route further. (It replaces
emu/campsel_test.py, 23 Nov 2026, which never ran.)
Pictures (OUT_DIR): shot_<n>.png (the game's 320 x 224, Beetle's 330-wide frame less 5 columns a side), shot_<n>_x3.png,
sbs_<n>_x3.png (the mockup's s7_<n>_x1.png at 3x, left, the game's, right) and banner_<n>_x4.png (the banners alone,
mockup left, game right); report.txt with the measures. Exit status 1 when a check fails."""
import os, sys, struct, argparse, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE, os.path.join(HERE, '..', 'tools', 'data')]
import beetle                                  # noqa: E402
import pngio                                   # noqa: E402
from campsel_nav import list_open              # noqa: E402
from paths import WORK                         # noqa: E402

GSP, WINDOWS, CURSORS, PULSE, CHOICE = 0x0602A054, 0x0603BEC0, 0x0603C870, 0x0603B5D8, 0x060FC440
TEX_MAP, TEX_BLOCKS = 0x06028320, 0x70D
MOCKUP = os.path.join(WORK, 'analysis', 'mockups_2026-11-15g', 'out', 'campaign')
BAN = (80, 7, 160, 52)                        # the banner on the screen (x, y, w, h)
BAN_BYTES = 160 * 52 * 2
BPP = {0: 4, 1: 4, 2: 8, 3: 8, 4: 8, 5: 16}


def block(path):
    """the overlay file's data block (campsel.h, 'CSL2'): (entries [(open, action, banner, name, info, off)], art_off,
    art_bytes, the file's bytes)"""
    d = open(path, 'rb').read()
    # the block follows the code: its magic, then 8 entries and the art's place (0 or the code part's end); the magic
    # alone is also in the code's constants
    at = next(a for a in range(0, 0x8000, 4) if d[a:a + 4] == b'CSL2' and d[a + 4:a + 12] in
              (struct.pack('>II', 8, 0), struct.pack('>II', 8, 0x8000)))
    magic, n, art_off, art_bytes = struct.unpack_from('>IIII', d, at)
    def s(o): return d[at + o:d.index(b'\0', at + o)].decode('ascii')
    out = []
    for k in range(n):
        o, a, b, _, nm, inf, off, _ = struct.unpack_from('>BBBBHHHH', d, at + 16 + 12 * k)
        out.append((o, a, b, s(nm), s(inf), s(off)))
    return out, art_off, art_bytes, d


def frame_rgb(h):
    """the core's last frame as rows of (r, g, b), the game's 320 columns (Beetle's 330 less 5 a side)"""
    data, w, hh, pitch = h.frame
    rows = []
    for y in range(hh):
        row = data[y * pitch:y * pitch + w * (4 if h.pixfmt == 1 else 2)]
        if h.pixfmt == 1: px = [(row[4 * x + 2], row[4 * x + 1], row[4 * x]) for x in range(w)]
        else:
            px = []
            for x in range(w):
                p = row[2 * x] | row[2 * x + 1] << 8
                px.append(((p >> 11) << 3, ((p >> 5) & 63) << 2, (p & 31) << 3) if h.pixfmt == 2 else
                          (((p >> 10) & 31) << 3, ((p >> 5) & 31) << 3, (p & 31) << 3))
        off = (w - 320) // 2
        rows.append(px[off:off + 320])
    return rows


def box_of(rows):
    """the yellow box cursor's bounds (x0, y0, x1, y1) in the list window's part of the screen, or None"""
    xs, ys = [], []
    for y in range(64, 184):
        for x in range(73, 247):
            r, g, b = rows[y][x]
            if r > 140 and g > 140 and b < 100 and r - b > 90: xs.append(x); ys.append(y)   # (its colour cycles)
    return (min(xs), min(ys), max(xs), max(ys)) if xs else None


def frame_lines(rows):
    """the windows' light frame lines (beige: r 150-195, r - b 40-70): the rows they cross at x 150 (outside the
    banner), the columns at y 120 (the list) and y 200 (the info window)"""
    beige = lambda p: 150 <= p[0] <= 195 and 125 <= p[1] <= 165 and 40 <= p[0] - p[2] <= 70
    ys = [y for y in range(224) if not BAN[1] <= y < BAN[1] + BAN[3] and beige(rows[y][150])]
    return ys, [x for x in range(320) if beige(rows[120][x])], [x for x in range(320) if beige(rows[200][x])]


def write_png(path, rows, scale=1):
    hh, w = len(rows), len(rows[0])
    px = []
    for row in rows:
        line = [p for p in row for _ in range(scale)]
        for _ in range(scale): px.extend(line)
    pngio.write(path, w * scale, hh * scale, px)


def read_png(path):
    w, hh, px, pal = pngio.read(path)
    if pal: px = [pal[i] for i in px]
    return [[tuple(px[y * w + x][:3]) for x in range(w)] for y in range(hh)]


def side(a, b, gap=12):
    """two pictures of rows side by side on white"""
    hh = max(len(a), len(b))
    white = (255, 255, 255)
    out = []
    for y in range(hh):
        ra = a[y] if y < len(a) else [white] * len(a[0])
        rb = b[y] if y < len(b) else [white] * len(b[0])
        out.append(list(ra) + [white] * gap + list(rb))
    return out


def vdp1_textured(vram):
    """the walked VDP1 command list's textured commands: (cmd, address, w, h, mode, bytes, (xa, ya, xc, yc))"""
    out, a, seen, stack = [], 0, set(), []
    while a not in seen and len(seen) < 4000 and a + 32 <= len(vram):
        seen.add(a)
        w = struct.unpack_from('>16H', vram, a)
        if w[0] & 0x8000: break
        jp, cmd = (w[0] >> 12) & 7, w[0] & 0xF
        if jp < 4 and cmd in (0, 1, 2):
            mode = (w[2] >> 3) & 7
            wd, ht = ((w[5] >> 8) & 0x3F) * 8, w[5] & 0xFF
            v = struct.unpack('>8h', struct.pack('>8H', *w[6:14]))
            out.append((cmd, 0x25C00000 + w[4] * 8, wd, ht, mode, wd * ht * BPP.get(mode, 16) // 8, (v[0], v[1], v[4], v[5])))
        nxt = a + 32
        if jp in (1, 5): nxt = w[1] * 8
        elif jp in (2, 6): stack.append(a + 32); nxt = w[1] * 8
        elif jp in (3, 7): nxt = stack.pop() if stack else a + 32
        a = nxt
    return out


def texmap(h):
    return struct.unpack('>%dh' % TEX_BLOCKS, h.read(TEX_MAP, TEX_BLOCKS * 2))


def windows(h):
    """the open windows' table slots: [(address, kind)]"""
    out = []
    pool = h.r32(0x0603AF7C)
    for k in range(12):
        w = WINDOWS + 56 * k
        v = h.r32(w + 4)
        if v == w or pool <= v < pool + 255 * 48: out.append((w, h.read(w + 54, 1)[0]))
    return out


def main():
    from libretro_host import Host, PAD, POKE_CORE
    ap = argparse.ArgumentParser()
    ap.add_argument('cue'); ap.add_argument('out')
    ap.add_argument('--block', help='the overlay file on the image (_CAMPSEL.BIN; default: read from the image)')
    ap.add_argument('--mockup', default=MOCKUP)
    ap.add_argument('--cart', default='None')
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    if not a.block:                             # the image's own file (its root directory)
        sys.path.insert(0, os.path.join(HERE, '..', 'tools', 'disc'))
        sys.path.insert(0, os.path.join(HERE, '..', 'tools', 'text'))
        import x5lib
        from iso import Iso
        iso = Iso(x5lib.track1(a.cue))
        e = next(e for e in iso.walk() if e['name'] == '_CAMPSEL.BIN')
        a.block = os.path.join(a.out, '_CAMPSEL.BIN')
        open(a.block, 'wb').write(iso.read(e['lba'], e['size']))
    entries, art_off, art_bytes, fdata = block(a.block)
    lines, bad = [], []
    def check(ok, what):
        lines.append(('ok    ' if ok else 'FAIL  ') + what)
        if not ok: bad.append(what)
    h = Host(core=POKE_CORE, options={'beetle_saturn_cart': a.cart},
             saves=tempfile.mkdtemp(prefix='bram_', dir=os.environ.get('TMP')))
    h.load_game(a.cue)
    def to_list(start, n):
        for f in range(start, start + n):
            gs = h.r32(GSP)
            sc = (h.r16(gs + 16), h.r16(gs + 18)) if 0x06000000 <= gs < 0x06100000 else None
            h.buttons = {PAD['START']} if f > 900 and f % 120 in range(60, 64) and sc != (1, 1) else set()
            h.run(1)
            if list_open(h): return f
        return None
    f = to_list(0, 15000)
    if f is None: sys.exit('the list never opened')
    h.buttons = set()
    h.run(40)
    gs = h.r32(GSP)
    check((h.r16(gs + 16), h.r16(gs + 18)) == (1, 1), f'the list is up in Gabriel\'s room (scene 1.1) at frame {f}')
    first = next(k for k, e in enumerate(entries) if e[0] and 0x10 <= e[1] < 0x20)
    for _ in range(first):
        h.hold('UP', 4, 12)
    h.run(20)
    pulse = struct.unpack('>11h', h.read(PULSE, 22))
    handle = None
    for n, (op, act, ban, name, info, off) in enumerate(entries):
        if n: h.hold('DOWN', 4, 12); h.run(30)
        best, frames = None, []
        for k in range(24):                     # the pulse's widest frame (11 game frames of 2 V-blanks)
            h.run(1)
            rows = frame_rgb(h)
            bx = box_of(rows)
            frames.append((bx, rows, h.state_bytes()))
            if bx and (best is None or (bx[2] - bx[0]) > (frames[best][0][2] - frames[best][0][0])): best = k
        bx, rows, sb = frames[best if best is not None else -1]
        h.load_state(sb)                        # back to that frame
        widths = sorted({f[0][2] - f[0][0] + 1 for f in frames if f[0]})
        st = os.path.join(a.out, f'state_{n}.state')
        h.save_state(st)
        write_png(os.path.join(a.out, f'shot_{n}.png'), rows)
        write_png(os.path.join(a.out, f'shot_{n}_x3.png'), rows, 3)
        mock = os.path.join(a.mockup, f's7_{n}_x1.png')
        mrows = read_png(mock) if os.path.isfile(mock) else None
        if mrows:
            write_png(os.path.join(a.out, f'sbs_{n}_x3.png'), side([[p for p in r for _ in range(3)] for r in mrows for _ in range(3)],
                                                                   [[p for p in r for _ in range(3)] for r in rows for _ in range(3)], 24))
        if mrows:
            fg, fm = frame_lines(rows), frame_lines(mrows)
            lines.append(f'      frame lines (rows at x 150; columns at y 120, y 200): game {fg}; mockup {fm}')
            check(fg == fm, 'the windows\' frame lines where the mockup has them')
            mb = box_of(mrows)
            check(bx == mb, f'the cursor box at its widest where the mockup has it: game {bx}, mockup {mb}')
        s = beetle.sections(st)
        vram = beetle.be16_words(s['VDP1']['VRAM'])
        tex = vdp1_textured(vram)
        wins = windows(h)
        lines.append(f'-- entry {n} {name!r} ({"open" if op else "grey"}; banner {ban if ban != 0xFF else "none"}): '
                     f'cursor box at its widest {bx} ({bx[2] - bx[0] + 1} x {bx[3] - bx[1] + 1}; widths over 24 frames '
                     f'{widths})' if bx else f'-- entry {n} {name!r}: no box')
        check(len(wins) == 3, f'three windows open: {len(wins)}')
        top = wins[0] if wins else (0, -1)
        want_kind = 2 if ban != 0xFF and art_bytes else 0
        check(top[1] == want_kind, f'the top window\'s kind {top[1]} (want {want_kind}: {"unshaded, a banner" if want_kind else "shaded, the name"})')
        rgb = [t for t in tex if t[4] == 5 and (t[2], t[3]) == (160, 52)]
        m = texmap(h)
        owners = {v for v in m if v != -1}
        if ban != 0xFF and art_bytes:
            art = None
            hs = [v for v in owners if sum(1 for x in m if x == v) == art_bytes // 256]
            if hs:
                handle = hs[0]
                blocks = [i for i, x in enumerate(m) if x == handle]
                art = 0x25C0C300 + blocks[0] * 256
                check(blocks == list(range(blocks[0], blocks[0] + len(blocks))) and blocks[-1] == TEX_BLOCKS - 1,
                      f'the art\'s {len(blocks)} blocks: handle {handle}, {art:08X}-{0x25C0C300 + (blocks[-1] + 1) * 256 - 1:08X} '
                      f'(the top of the map)')
            check(art is not None, 'the art is marked in 1ST\'s texture map')
            want = (art or 0) + ban * BAN_BYTES
            cmds = [t for t in rgb if t[1] == want]
            check(len(cmds) == 1, f'one VDP1 command draws the banner from {want:08X} (RGB 160 x 52): {len(cmds)}')
            if cmds:
                xa, ya, xc, yc = cmds[0][6]
                scr = (xa + 160, ya + 112, xc + 160, yc + 112)
                check(scr == (BAN[0], BAN[1], BAN[0] + BAN[2] - 1, BAN[1] + BAN[3] - 1),
                      f'its corners on the screen {scr} (want (80, 7, 239, 58))')
            got = vram[want - 0x25C00000:want - 0x25C00000 + BAN_BYTES]
            exp = fdata[art_off + ban * BAN_BYTES:art_off + (ban + 1) * BAN_BYTES]
            check(got == exp, f'VDP1 memory at {want:08X}: the file\'s banner {ban}, {BAN_BYTES} bytes '
                              f'({sum(1 for i in range(0, BAN_BYTES, 2) if got[i:i + 2] != exp[i:i + 2])} words differ)')
            others = [t for t in tex if t[1] != want and not (t[1] + t[5] <= (art or 0) or t[1] >= (art or 0) + art_bytes)]
            check(not others, f'no other texture the screen draws lies in the art: {[(hex(t[1]), t[5]) for t in others]}')
            # the screen's banner pixels against the file's 15-bit colours: each 5-bit level shown as one value? (the
            # title's VDP2 colour calculation shows every RGB sprite at 31/32: level v as (v << 3) * 31 >> 5)
            exp_px = [struct.unpack_from('>H', exp, 2 * i)[0] for i in range(160 * 52)]
            shown, full, dim = {}, 0, 0
            for y in range(52):
                for x in range(160):
                    w_ = exp_px[y * 160 + x]
                    lv = (w_ & 31, w_ >> 5 & 31, w_ >> 10 & 31)
                    g = rows[BAN[1] + y][BAN[0] + x]
                    for c in range(3): shown.setdefault(lv[c], set()).add(g[c])
                    full += all(g[c] == (lv[c] << 3 | lv[c] >> 2) for c in range(3))
                    dim += all(g[c] == (lv[c] << 3) * 31 >> 5 for c in range(3))
            one = all(len(v) == 1 for v in shown.values())
            # (in Gabriel's room the sprite layer's colour calculation adds 1/32 of the layer under it: at most 8 more)
            near = all(0 <= g - ((lv << 3) * 31 >> 5) <= 8 for lv, vs in shown.items() for g in vs)
            lines.append(f'      the screen\'s banner against the file\'s colours: each level shown as one value: {one}; '
                         f'pixels equal to v << 3 | v >> 2: {full}, to (v << 3) * 31 >> 5 (31/32): {dim} of 8320; every '
                         f'level within 31/32 + 1/32 of 255: {near}')
            check(full == 8320 or near, 'the screen shows the file\'s banner (the scene\'s 31/32 sprite colour '
                                        'calculation aside)')
            if mrows:
                md, mm, ex = 0, 0, 0
                for y in range(52):
                    for x in range(160):
                        p, q = mrows[BAN[1] + y][BAN[0] + x], rows[BAN[1] + y][BAN[0] + x]
                        dd = max(abs(p[c] - q[c]) for c in range(3))
                        mm = max(mm, dd); md += dd; ex += dd == 0
                check(md / 8320 <= 5.0, f'the banner on the screen is within a mean 5 levels of the mockup ({md / 8320:.2f}; the 31/32 is compensated in the file, O23)')
                lines.append(f'      the screen\'s banner against the mockup\'s: {ex} of 8320 pixels the same, mean '
                             f'channel difference {md / 8320:.2f}, at most {mm}')
                write_png(os.path.join(a.out, f'banner_{n}_x4.png'),
                          [[p for p in r for _ in range(4)] for r in side(
                              [r[BAN[0]:BAN[0] + BAN[2]] for r in mrows[BAN[1]:BAN[1] + BAN[3]]],
                              [r[BAN[0]:BAN[0] + BAN[2]] for r in rows[BAN[1]:BAN[1] + BAN[3]]], 3) for _ in range(4)])
        else:
            check(not rgb, f'no 160 x 52 RGB command (the entry shows its name): {len(rgb)}')
    # confirm (Saturn A: the RetroPad's B, as campsel_nav) on the last entry when it is grey: refused, the list stays
    if not entries[-1][0]:
        h.hold('B', 4, 12)
        h.run(30)
        check(len(windows(h)) == 3 and h.read(CHOICE, 1) == b'\0',
              f'confirm on the grey {entries[-1][3]!r}: the list stays ({len(windows(h))} windows), no choice '
              f'({h.read(CHOICE, 1).hex()})')
    # cancel (Saturn B: the RetroPad's A) back to the title
    h.hold('A', 4, 8)
    h.run(60)
    st = os.path.join(a.out, 'back.state')
    h.save_state(st)
    write_png(os.path.join(a.out, 'back.png'), frame_rgb(h))
    m = texmap(h)
    check(handle is None or handle not in m, f'after cancel the art\'s blocks are free (handle {handle})')
    check(not windows(h), f'after cancel no window is open: {len(windows(h))}')
    for f in range(600):                        # (the room fades out, then the title)
        gs = h.r32(GSP)
        if (h.r16(gs + 16), h.r16(gs + 18)) == (0, 1): break
        h.run(1)
    check((h.r16(gs + 16), h.r16(gs + 18)) == (0, 1) and h.read(CHOICE, 1) == b'\0', 'after cancel: the title, no choice')
    # Start again: the list opens again (its banners read again); the cursor starts on the first open scenario, chosen:
    # the choice byte that bank's, the art freed, Gabriel's room (scene 1 entry 1)
    to_list(901, 3000)
    h.buttons = set()
    h.run(40)
    m = texmap(h)
    check(handle is not None and sum(1 for x in m if x == handle) == art_bytes // 256 or not art_bytes,
          'opened again: the art marked again')
    h.hold('B', 4, 12)
    bank = entries[first][1] - 0x10
    want = (1, 1) if bank == 0 else (4, 1)
    for f in range(1500):
        h.run(1)
        gs = h.r32(GSP)
        if 0x06000000 <= gs < 0x06100000 and (h.r16(gs + 16), h.r16(gs + 18)) == want \
                and (bank == 0) == (h.r32(0x06030260) == 0x0602F7D0): break
    h.run(120)
    write_png(os.path.join(a.out, 'chosen.png'), frame_rgb(h))
    h.save_state(os.path.join(a.out, 'chosen.state'))
    gs = h.r32(GSP)
    check(h.read(CHOICE, 1)[0] == entries[first][1], f'{entries[first][3]!r} chosen: the choice byte '
                                                     f'{h.read(CHOICE, 1)[0]:#x} (want {entries[first][1]:#x})')
    check((h.r16(gs + 16), h.r16(gs + 18)) == want and (bank == 0) == (h.r32(0x06030260) == 0x0602F7D0),
          f'its Gabriel scene follows: scene {(h.r16(gs + 16), h.r16(gs + 18))} (want {want}), the scene table '
          f'{h.r32(0x06030260):08X} ({"S3" if bank == 0 else "the bank"}\'s)')
    check(handle is None or handle not in texmap(h), 'the art\'s blocks free again')
    lines.append('VERDICT: ' + ('PASS' if not bad else f'{len(bad)} FAIL'))
    open(os.path.join(a.out, 'report.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')
    print('\n'.join(lines))
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
