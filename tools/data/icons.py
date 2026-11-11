"""Icons (docs/DATA_FORMATS.md §6a): the item and spell icons (ITEM_CG.DAT, every disc) and the PD's sound-test
buttons (BOTAN_CG.DAT) as images plus machine manifests, and the writer that rebuilds the files byte for byte.

    python -I tools/data/icons.py [--discs S1,S2,S3,PD] [--out DIR]     # extract + round trip (the default)
    python -I tools/data/icons.py --build DIR/<disc>/icons OUTDIR        # rebuild the files from edited images

Per disc, DIR/<disc>/icons/ (DIR = Work/data; game data, never into the repository):
  icons/<FILE>_<n>.png     a picture, 8-bit indexed; its palette is the file's shared one, copied in for viewing
  manifests/<FILE>.json    the machine file: each picture's slot size and compression note (all empty), the shared
                           palette with its module and offset (kept here: nobody edits it as a palette; the writer takes
                           the PNGs' indices; the round trip rebuilds it into its module too)
Which icon an item or a spell shows is in the data tables (tools/data/art.py: item_icons, spell_icons); pictures are
named 'ITEM_CG.DAT:<n>'. The files are word-LZSS streams back to back: ITEM_CG the item icons (24 x 24) in item order,
then the spell icons; BOTAN_CG X1SEWIN's buttons and panel. DIR/icons_report.txt has the round trip."""
import os, sys, struct, argparse, hashlib, json
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import common, lzss, pngio, manifest                                 # noqa: E402
from portraits import to_rgb, words_of, bytes_of                     # noqa: E402

FILES = ('ITEM_CG.DAT', 'BOTAN_CG.DAT')
# where each file's palette lives: (module, file offset) per disc (S3: X003 0x0603AF80, tools/items/export_items.py;
# S1 and S2 hold the same 512 bytes in their X003; BOTAN_CG: X1SEWIN 0x06061778, copied to colour RAM +0x600)
PALETTES = {'ITEM_CG.DAT': dict(S1=('X003.BIN', 0x444C), S2=('X003.BIN', 0x4738), S3=('X003.BIN', 0x4780),
                                PD=('X003.BIN', 0x4780)),
            'BOTAN_CG.DAT': dict(PD=('X1SEWIN.BIN', 0x3778))}
# BOTAN_CG's pictures in order (X1SEWIN)
BOTAN = [(32, 32)] * 8 + [(64, 32)] * 10 + [(192, 144)]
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


def offsets(b):
    """the byte offset of every picture of a file (the offset tables point here)"""
    out, off = [], 0
    while off < len(b):
        _, end = lzss.decode(b, off); out.append(off); off = end
    return out


def read(d, name, outdir):
    mod, at = PALETTES[name][d.tag]
    pal = list(struct.unpack_from('>256H', d.read(mod), at)); rgb = [to_rgb(c) for c in pal]
    b = d.read(name); pics = []
    for e, (off, words) in enumerate(streams(b)):
        note = lzss.tail_note(words, b, off)
        if note is None: raise ValueError(f'{d.tag} {name} +{off:#x}: no tail note fits')
        px = bytes_of(words)
        w, h = BOTAN[e] if name == 'BOTAN_CG.DAT' else (24, 24)
        if w * h != len(px): raise ValueError(f'{d.tag} {name} picture {e}: {len(px)} pixels, not {w} x {h}')
        png = f'icons/{name[:-4]}_{e}.png'
        pngio.write(os.path.join(outdir, png), w, h, list(px), rgb)
        pics.append(dict(png=png, width=w, height=h, lz_tail=note))
    m = dict(format='icons', file=name, palette=dict(module=mod, offset=at, colours=pal), pictures=pics)
    if name == 'ITEM_CG.DAT': m['first_spell'] = item_count(d.tag)
    return m


def write(m, srcdir):
    out = b''
    for p in m['pictures']:
        w, h, px, pal = pngio.read(os.path.join(srcdir, p['png']))
        if pal is None: raise ValueError(f"{p['png']}: an indexed (palette) PNG is needed")
        if (w, h) != (p['width'], p['height']): raise ValueError(f"{p['png']}: {w} x {h}, the slot is {p['width']} x {p['height']}")
        out += lzss.encode(words_of(bytes(px)), p['lz_tail'])
    return out


def build(srcdir):
    return {n: write(m, srcdir) for n, m in manifest.all_in(srcdir).items()}


def palette_patches(srcdir):
    """[(module, offset, bytes)]: each file's palette as its module holds it"""
    return [(m['palette']['module'], m['palette']['offset'], bytes_of(m['palette']['colours']))
            for m in manifest.all_in(srcdir).values()]


def extract(tag, root):
    d = common.disc(tag); outdir = os.path.join(root, tag, 'icons')
    os.makedirs(os.path.join(outdir, 'icons'), exist_ok=True)
    for f in os.listdir(outdir):                           # the CSVs of the first layout (11 Nov): gone
        if f.endswith('.csv'): os.remove(os.path.join(outdir, f))
    names = [n for n in FILES if d.has(n)]
    ms = {n: read(d, n, outdir) for n in names}
    for n, m in ms.items(): manifest.write(manifest.path(outdir, n), m)
    built = build(outdir)                                  # the round trip: from the files just written
    bad = [n for n in names if built.get(n) != d.read(n)]
    pb = [f'{m} +{o:#x}' for m, o, b in palette_patches(outdir) if d.read(m)[o:o + len(b)] != b]
    notes = sum(1 for m in ms.values() for p in m['pictures'] if p['lz_tail'])
    lines = [f'{tag}: {len(names)} files ({sum(len(d.read(n)) for n in names):,} bytes): '
             f'{len(names) - len(bad)} rebuilt byte-identical' + (f', DIFFERENT: {" ".join(bad)}' if bad else '') +
             f'; palettes {len(names) - len(pb)} of {len(names)} identical' + (f' (DIFFERENT {" ".join(pb)})' if pb else ''),
             '    ' + ', '.join(f'{n} {len(m["pictures"])} pictures' for n, m in ms.items()) +
             f'; {sum(len(m["pictures"]) for m in ms.values())} LZSS streams, {notes} with a tail note']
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
        f.write('Icons: images + manifests -> files, compared with the disc (tools/data/icons.py)\n\n' + '\n'.join(report) + '\n')
    sys.exit(0 if ok else 1)


if __name__ == '__main__':
    main()
