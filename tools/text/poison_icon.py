"""The Poison element's icon (OPT_POISON_ELEMENT; the owner's answer, round 95 "1A", 7 Dec 2026): the game's Poison status
icon (the skull) recoloured into the element icons' frame, made at build time from the player's S3 disc, as the other element
icons are (tools/text/item_text.py: S1's six and S3's Curse icon from the discs, the Earth icon made by earth_icon.py). Nothing
of the discs is in the repository: only the rule below.

The skull is status icon 6 (Poison; X013 export 22's order) of the menus module's status icons: S3's X021.BIN data word 2, the
word-LZSS stream at X017's offsets (0x0608D868) [6], 16 x 16, a byte a pixel (X003's colour indices); it fills 12 x 13 pixels
at the top left of its square. The element icons fill their square, so the skull goes to the middle of a 16 x 16 square
(its drawn box centred, the odd pixel to the bottom right), and its colours become the element's:

  - a red (the eyes: red well above green and blue) stays as it is;
  - every other colour becomes a green by its brightness (its largest channel): 224 and up the light green (112, 248, 112),
    160 and up (64, 192, 64), 40 and up (0, 120, 16), below that (the black outline and the eye sockets) the dark green
    (0, 80, 0): a white skull with grey shading and a black edge becomes a light-green skull with green shading and a
    dark-green edge, as the element icons have no black edge.

Each green is X003's colour-table entry equal to (else nearest to) that RGB (the 224 colours X003 copies to colour RAM, which
every icon of the block uses; on S3 entries 60, 61, 62 and 63, all exact), so the icon adds no colours.

    python -I tools/text/poison_icon.py [--disc S3] [--png OUT.png]     the icon from the disc, drawn x8 to OUT.png
"""
import os, sys, struct

HERE = os.path.dirname(os.path.abspath(__file__))
TABLE_AT = 0x4780                       # X003.BIN: the 224-colour table (15-bit words), as earth_icon.py
POISON = 6                              # the status icons' Poison (X013 export 22: Poison +0xA3 -> 6)
GREENS = ((224, (112, 248, 112)),       # (brightness from, the RGB looked up in X003's table)
          (160, (64, 192, 64)),
          (40, (0, 120, 16)),
          (0, (0, 80, 0)))


def table_rgb(x003):
    """X003.BIN's colour table -> [rgb tuple per index] (5 bits a channel, <<3)"""
    w = [struct.unpack_from('>H', x003, TABLE_AT + 2 * i)[0] for i in range(224)]
    return [((v & 31) << 3, ((v >> 5) & 31) << 3, ((v >> 10) & 31) << 3) for v in w]


def status_icon(x021, x017, k):
    """status icon K (256 bytes) from the S3 disc's X021.BIN and X017.BIN (item_text.py's Curse icon is number 8)"""
    import item_text
    img = struct.unpack_from('>I', x021, item_text.ST_ICONS_WORD)[0] - 0x06068000
    off = struct.unpack_from('>I', x017, item_text.ST_OFFS + 4 * k)[0]
    b = item_text.lzss_words(x021, img + off)
    if len(b) != 256: raise ValueError(f'status icon {k} is not 16 x 16')
    return b


def is_red(c):
    r, g, b = c
    return r >= 96 and r > g + 64 and r > b + 32


def make(x003, x021=None, x017=None):
    """the icon (256 colour indices, 0 = transparent) from the S3 disc's X003.BIN, X021.BIN and X017.BIN -> (icon or None,
    report text)"""
    if not x003 or len(x003) < TABLE_AT + 448: return None, 'no X003.BIN colour table'
    if not x021 or not x017: return None, 'no X021.BIN / X017.BIN (the status icons)'
    try:
        skull = status_icon(x021, x017, POISON)
    except Exception as e:
        return None, f'the Poison status icon is not readable ({e})'
    rgb = table_rgb(x003)
    pts = [(p % 16, p // 16) for p in range(256) if skull[p]]
    if not pts: return None, 'the Poison status icon is empty'
    x0, x1 = min(p[0] for p in pts), max(p[0] for p in pts)
    y0, y1 = min(p[1] for p in pts), max(p[1] for p in pts)
    dx, dy = (16 - (x1 - x0 + 1)) // 2 - x0, (16 - (y1 - y0 + 1)) // 2 - y0
    near, far = {}, []
    for lim, c in GREENS:
        d, i = min((sum((a - b) ** 2 for a, b in zip(c, rgb[i])), i) for i in range(1, 224))
        near[c] = i
        if d: far.append(f'{c} -> {i} {rgb[i]}')
    swap = {}
    for v in sorted(set(skull) - {0}):
        if is_red(rgb[v]): swap[v] = v
        else: swap[v] = near[next(c for lim, c in GREENS if max(rgb[v]) >= lim)]
    icon = [0] * 256
    for x, y in pts: icon[(y + dy) * 16 + x + dx] = swap[skull[y * 16 + x]]
    return icon, ('the S3 Poison status skull (status icon %d) recoloured, %d x %d centred; colours %s' % (
        POISON, x1 - x0 + 1, y1 - y0 + 1, ', '.join(f'{v}->{swap[v]}' for v in sorted(swap)))
        + ('; nearest, not equal: ' + '; '.join(far) if far else ''))


def png(icon, x003, path, scale=8):
    """the icon drawn x SCALE (transparent as grey) to PATH"""
    sys.path.insert(0, os.path.join(HERE, '..', 'data'))
    import pngio
    rgb = table_rgb(x003)
    W = 16 * scale
    px = [(64, 64, 96) if not icon[(y // scale) * 16 + x // scale] else rgb[icon[(y // scale) * 16 + x // scale]]
          for y in range(W) for x in range(W)]
    pngio.write(path, W, W, px)


def main():
    import argparse
    ap = argparse.ArgumentParser()
    ap.add_argument('--disc', default='S3')
    ap.add_argument('--png')
    a = ap.parse_args()
    sys.path[:0] = [HERE, os.path.join(HERE, '..', 'disc')]
    import item_text
    x003 = item_text.disc_file(a.disc, 'X003.BIN')
    icon, why = make(x003, item_text.disc_file(a.disc, 'X021.BIN'), item_text.disc_file(a.disc, 'X017.BIN'))
    print(why)
    if icon and a.png: png(icon, x003, a.png); print(a.png)


if __name__ == '__main__':
    main()
