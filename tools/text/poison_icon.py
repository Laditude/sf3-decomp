"""The Poison element's icon (6 Dec 2026, OPT_POISON_ELEMENT): a 16 x 16 PLACEHOLDER drawn by the project (the map below), until the
owner picks the icon (the handover's recommendation: the status skull recoloured into the element icons' frame). Nothing of the
discs is in it: only the colours are looked up in the player's X003.BIN colour table (the 224 colours X003 copies to colour RAM,
which every icon of the block uses), each the table's entry equal to (else nearest to) the RGB the map names.

    python -I tools/text/poison_icon.py [--disc S3] [--png OUT.png]     the icon from the disc's X003.BIN, drawn x8 to OUT.png

The look: a green drop with a dark green skull in it, outlined in dark green, a white highlight on the left (the style of Scenario 1's
element icons: one solid object filling the square, no frame)."""
import os, sys, struct

HERE = os.path.dirname(os.path.abspath(__file__))
TABLE_AT = 0x4780                       # X003.BIN: the 224-colour table (15-bit words), as earth_icon.py
COLOURS = {                              # map letter -> the RGB looked up in X003's table (S3's own entries: 63, 62, 61, 60, 7)
    'D': (0, 80, 0),                     # outline and the skull
    'G': (0, 120, 16),                   # the drop's shade
    'M': (64, 192, 64),                  # the drop's body
    'L': (112, 248, 112),                # the drop's light
    'W': (248, 248, 248),                # the highlight
}
MAP = (
    '.......DD.......',
    '.......DLD......',
    '......DLMD......',
    '......DWLMD.....',
    '.....DWLLMD.....',
    '.....DWLLMMD....',
    '....DWLLLLMMD...',
    '....DWLDDDLMD...',
    '...DWLDDDDDLMD..',
    '...DWLDLDLDLMD..',
    '...DMLDDDDDLMD..',
    '...DMLLDLDLLGD..',
    '...DGMLLLLLMGD..',
    '....DGMMMMMGD...',
    '.....DDGGGDD....',
    '.......DDD......',
)


def table_rgb(x003):
    """X003.BIN's colour table -> [rgb tuple per index] (5 bits a channel, <<3)"""
    w = [struct.unpack_from('>H', x003, TABLE_AT + 2 * i)[0] for i in range(224)]
    return [((v & 31) << 3, ((v >> 5) & 31) << 3, ((v >> 10) & 31) << 3) for v in w]


def make(x003):
    """the icon (256 colour indices, 0 = transparent) from X003.BIN's bytes -> (icon or None, report text)"""
    if not x003 or len(x003) < TABLE_AT + 448: return None, 'no X003.BIN colour table'
    rgb = table_rgb(x003)
    pick, far = {}, []
    for k, c in COLOURS.items():
        d, i = min((sum((a - b) ** 2 for a, b in zip(c, rgb[i])), i) for i in range(1, 224))
        pick[k] = i
        if d: far.append(f'{k} {c} -> {i} {rgb[i]}')
    if len(MAP) != 16 or any(len(r) != 16 for r in MAP): raise ValueError('the map is not 16 x 16')
    icon = [0 if ch == '.' else pick[ch] for r in MAP for ch in r]
    return icon, ('a placeholder drawn by the project (tools/text/poison_icon.py), colours ' +
                  ', '.join(f'{k} {pick[k]}' for k in COLOURS) + ('; nearest, not equal: ' + '; '.join(far) if far else ''))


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
    icon, why = make(x003)
    print(why)
    if icon and a.png: png(icon, x003, a.png); print(a.png)


if __name__ == '__main__':
    main()
