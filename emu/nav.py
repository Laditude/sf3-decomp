"""Step through the game headlessly from a state: press buttons, wait, screenshot after each step.

    python nav.py GAME.cue IN.state "STEP;STEP;..." OUT_PREFIX [--save OUT.state]

A step is BUTTON[+BUTTON][:frames held] (then 20 frames released) or WAIT:frames. Each step writes
OUT_PREFIX_NN.png; a contact sheet of all steps is written to OUT_PREFIX_sheet.png.
"""
import sys, os, struct, zlib, argparse
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from libretro_host import Host


def readpng(p):
    d = open(p, 'rb').read(); pos = 8; idat = b''; w = h = 0
    while pos < len(d):
        ln = struct.unpack('>I', d[pos:pos + 4])[0]; t = d[pos + 4:pos + 8]; c = d[pos + 8:pos + 8 + ln]
        if t == b'IHDR': w, h = struct.unpack('>II', c[:8])
        if t == b'IDAT': idat += c
        pos += 12 + ln
    raw = zlib.decompress(idat)
    return w, h, [raw[y * (w * 3 + 1) + 1:(y + 1) * (w * 3 + 1)] for y in range(h)]


def sheet(paths, out, cols=4):
    imgs = [readpng(p) for p in paths]
    w, h = imgs[0][0], imgs[0][1]
    W = w * cols + 4 * (cols - 1); rows = []
    for r in range((len(imgs) + cols - 1) // cols):
        for y in range(h):
            row = b''
            for c in range(cols):
                k = r * cols + c
                row += (imgs[k][2][y] if k < len(imgs) and imgs[k][0] == w and imgs[k][1] == h else b'\x40\x40\x40' * w)
                if c < cols - 1: row += b'\xff\xff\xff' * 4
            rows.append(b'\0' + row)
        rows += [b'\0' + b'\xff\xff\xff' * W] * 4
    ch = lambda t, d: struct.pack('>I', len(d)) + t + d + struct.pack('>I', zlib.crc32(t + d) & 0xffffffff)
    open(out, 'wb').write(b'\x89PNG\r\n\x1a\n' + ch(b'IHDR', struct.pack('>IIBBBBB', W, len(rows), 8, 2, 0, 0, 0))
                          + ch(b'IDAT', zlib.compress(b''.join(rows))) + ch(b'IEND', b''))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('game'); ap.add_argument('state'); ap.add_argument('steps'); ap.add_argument('out')
    ap.add_argument('--save')
    o = ap.parse_args()
    h = Host(); h.load_game(o.game); h.load_state(o.state)
    shots = []
    for i, step in enumerate(filter(None, o.steps.split(';'))):
        b, n = (step.split(':') + ['4'])[:2]
        if b == 'WAIT': h.run(int(n))
        else: h.hold(b, int(n), 20)
        p = f'{o.out}_{i:02d}.png'; h.screenshot(p); shots.append(p)
    sheet(shots, o.out + '_sheet.png')
    if o.save: h.save_state(o.save)
    h.close()


if __name__ == '__main__':
    main()
