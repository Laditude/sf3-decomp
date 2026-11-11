"""Icons (docs/DATA_FORMATS.md "icons"): the item and spell icons (ITEM_CG.DAT, every disc) and the PD's sound-test
buttons (BOTAN_CG.DAT), as CSV plus PNG, and the writer that rebuilds the files from them.

    python -I tools/data/icons.py [--discs S1,S2,S3,PD] [--out DIR]     # extract + round trip (the default)
    python -I tools/data/icons.py --build DIR/<disc>/icons OUTDIR        # rebuild the files from edited CSV/PNG

Per disc, DIR/<disc>/icons/ (DIR = Work/data; game data, never into the repository):
  icons.csv + icons/<file>_<entry>.png   one row per picture, in file order: size, the LZSS tail note, what it is
  icon_palettes.csv                      each file's 256 colours (they live in a module: X003, the PD's X1SEWIN)
The round trip reads the CSV and PNG files back from disk, rebuilds both files and the palettes' bytes in their
modules, and compares them with the disc; DIR/icons_report.txt has the results.

The files are word-LZSS streams back to back, nothing else (no header, no padding): 8-bit pictures, one stream each.
ITEM_CG.DAT: the item icons (24 x 24) in item order, then the spell icons in spell order; the engine finds them through
offset tables in the modules (the item_icon and spell_icon columns say which). BOTAN_CG.DAT (PD): X1SEWIN's sound-test
buttons and panel (32 x 32, 64 x 32, 192 x 144). The PNGs carry the file's palette for viewing; the writer takes the
indices only. The palettes' colours have bit 15 clear (VDP2 colour RAM); the CSV keeps all 16 bits."""
import os, sys, struct, argparse, hashlib, json
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import common, lzss, pngio                                           # noqa: E402
from portraits import to_rgb, hexw, num, words_of, bytes_of          # noqa: E402

FILES = ('ITEM_CG.DAT', 'BOTAN_CG.DAT')
# where each file's palette lives: (module, file offset) per disc (S3: X003 0x0603AF80, tools/items/export_items.py;
# S1 and S2 hold the same 512 bytes in their X003; BOTAN_CG: X1SEWIN 0x06061778, copied to colour RAM +0x600)
PALETTES = {'ITEM_CG.DAT': dict(S1=('X003.BIN', 0x444C), S2=('X003.BIN', 0x4738), S3=('X003.BIN', 0x4780),
                                PD=('X003.BIN', 0x4780)),
            'BOTAN_CG.DAT': dict(PD=('X1SEWIN.BIN', 0x3778))}
# BOTAN_CG's pictures in order (X1SEWIN): play, stop, back, forward (normal, then lit); the tabs MUSIC, S.E., JINGLE,
# VOICE (normal, lit), EXIT (normal, lit); the panel
BOTAN = [(32, 32, f'button {n}') for n in ('play', 'stop', 'back', 'forward', 'play (lit)', 'stop (lit)', 'back (lit)',
                                           'forward (lit)')] + \
        [(64, 32, f'tab {n}') for n in ('MUSIC', 'S.E.', 'JINGLE', 'VOICE', 'MUSIC (lit)', 'S.E. (lit)', 'JINGLE (lit)',
                                        'VOICE (lit)', 'EXIT', 'EXIT (lit)')] + [(192, 144, 'panel')]
COLS = ['file', 'entry', 'offset', 'width', 'height', 'png', 'lz_tail', 'kind', 'id', 'name']
PAL_COLS = ['file', 'index', 'colour', 'r', 'g', 'b', 'where']


_COUNTS = {}


def item_count(tag):
    """the disc's item rows (the item icons come first, one an item; data/registry/items.json)"""
    if tag not in _COUNTS:
        r = json.load(open(os.path.join(common.REPO, 'data', 'registry', 'items.json'), encoding='utf-8'))
        _COUNTS[tag] = common.number(str(r['sources'][tag]['rows']['count']))
    return _COUNTS[tag]


def streams(b):
    """[(offset, words)] of a file of back-to-back streams; the file must end with the last one"""
    out, off = [], 0
    while off < len(b):
        w, end = lzss.decode(b, off); out.append((off, w)); off = end
    return out


def what(d, name, entry, npx):
    """(width, height, kind, id, name) of a picture"""
    if name == 'BOTAN_CG.DAT':
        w, h, n = BOTAN[entry] if entry < len(BOTAN) else (npx, 1, '')
        return w, h, 'sound test', '', n
    n = item_count(d.tag)
    if entry < n: return 24, 24, 'item', hex(entry), d.name('items', entry)
    return 24, 24, 'spell', hex(entry - n), d.name('spells', entry - n)


def read(d, outdir):
    rows, pals = [], []
    os.makedirs(os.path.join(outdir, 'icons'), exist_ok=True)
    for name in (n for n in FILES if d.has(n)):
        mod, at = PALETTES[name][d.tag]
        pal = list(struct.unpack_from('>256H', d.read(mod), at)); rgb = [to_rgb(c) for c in pal]
        for i, c in enumerate(pal):
            pals.append(dict(file=name, index=i, colour=hexw(c), r=rgb[i][0], g=rgb[i][1], b=rgb[i][2],
                             where=f'{mod} +{at + 2 * i:#x}'))
        b = d.read(name)
        for e, (off, words) in enumerate(streams(b)):
            note = lzss.tail_note(words, b, off)
            if note is None: raise ValueError(f'{d.tag} {name} +{off:#x}: no tail note fits')
            px = bytes_of(words)
            w, h, kind, i, nm = what(d, name, e, len(px))
            if w * h != len(px): raise ValueError(f'{d.tag} {name} entry {e}: {len(px)} pixels, not {w} x {h}')
            png = f'icons/{name[:-4]}_{e}.png'
            pngio.write(os.path.join(outdir, png), w, h, list(px), rgb)
            rows.append(dict(file=name, entry=e, offset=hex(off), width=w, height=h, png=png, lz_tail=note, kind=kind,
                             id=i, name=nm))
    return rows, pals


def write(rows, srcdir):
    """{file name: bytes} from the rows (in file order) and their PNGs"""
    out = {}
    for r in rows:
        w, h, px, pal = pngio.read(os.path.join(srcdir, r['png']))
        if pal is None: raise ValueError(f"{r['png']}: an indexed (palette) PNG is needed")
        if (w, h) != (int(r['width']), int(r['height'])):
            raise ValueError(f"{r['png']}: {w} x {h}, the slot is {r['width']} x {r['height']}")
        if w * h % 2: raise ValueError(f"{r['png']}: an odd number of pixels")
        out[r['file']] = out.get(r['file'], b'') + lzss.encode(words_of(bytes(px)), r['lz_tail'])
    return out


def write_palettes(pals, tag):
    """[(module, offset, bytes)]: each file's palette as its module holds it"""
    out = []
    for name in FILES:
        ps = [p for p in pals if p['file'] == name]
        if not ps: continue
        cols = [0] * 256
        for p in ps: cols[int(p['index'])] = num(p['colour'])
        mod, at = PALETTES[name][tag]
        out.append((mod, at, bytes_of(cols)))
    return out


def build(srcdir):
    rd = lambda n: common.read_csv(os.path.join(srcdir, n))[1]
    return write(rd('icons.csv'), srcdir)


def extract(tag, root):
    d = common.disc(tag); outdir = os.path.join(root, tag, 'icons')
    os.makedirs(outdir, exist_ok=True)
    rows, pals = read(d, outdir)
    common.write_csv(os.path.join(outdir, 'icons.csv'), COLS, rows)
    common.write_csv(os.path.join(outdir, 'icon_palettes.csv'), PAL_COLS, pals)
    # the round trip: from the files just written, nothing else
    built = build(outdir)
    names = [n for n in FILES if d.has(n)]
    bad = [n for n in names if built.get(n) != d.read(n)]
    pb = [f'{m} +{o:#x}' for m, o, b in write_palettes(common.read_csv(os.path.join(outdir, 'icon_palettes.csv'))[1],
                                                         tag) if d.read(m)[o:o + len(b)] != b]
    per = {n: sum(1 for r in rows if r['file'] == n) for n in names}
    lines = [f'{tag}: {len(names)} files ({sum(len(d.read(n)) for n in names):,} bytes): '
             f'{len(names) - len(bad)} rebuilt byte-identical' + (f', DIFFERENT: {" ".join(bad)}' if bad else '') +
             f'; palettes {len(names) - len(pb)} of {len(names)} identical' + (f' (DIFFERENT {" ".join(pb)})' if pb else ''),
             '    ' + ', '.join(f'{n} {per[n]} pictures' for n in names) +
             f'; {len(rows)} LZSS streams, {sum(1 for r in rows if r["lz_tail"])} with a tail note']
    return lines, not bad and not pb


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--discs', default=','.join(common.TAGS))
    ap.add_argument('--out', default=common.WORK_DATA)
    ap.add_argument('--build', nargs=2, metavar=('SRC', 'OUTDIR'), help='rebuild the files from SRC into OUTDIR')
    a = ap.parse_args()
    if a.build:
        os.makedirs(a.build[1], exist_ok=True)
        for n, b in build(a.build[0]).items():
            with open(os.path.join(a.build[1], n), 'wb') as f: f.write(b)
            print(n, len(b), hashlib.sha1(b).hexdigest())
        return
    report, ok = [], True
    for tag in a.discs.split(','):
        lines, good = extract(tag, a.out); ok &= good
        print('\n'.join(lines)); report += lines
    with open(os.path.join(a.out, 'icons_report.txt'), 'w', encoding='utf-8', newline='\n') as f:
        f.write('Icons: CSV + PNG -> files, compared with the disc (tools/data/icons.py)\n\n' + '\n'.join(report) + '\n')
    sys.exit(0 if ok else 1)


if __name__ == '__main__':
    main()
