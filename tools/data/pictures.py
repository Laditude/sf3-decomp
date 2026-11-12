"""Raw 15-bit pictures (the SPR files, S1's logo BIN files) and the debug font (DEBUG.FNT): one PNG each plus a machine
manifest; the writer rebuilds every file byte for byte (docs/DATA_FORMATS.md §6i).

    python -I tools/data/pictures.py [--discs S1,S2,S3,PD] [--out DIR]     # extract + round trip
    python -I tools/data/pictures.py --build DIR/<disc>/pictures OUTDIR     # rebuild the files

The files are bare pixels, big-endian 16-bit words (bit 15 the MSB / opaque bit, bits 14-10 blue, 9-5 green, 4-0 red),
row after row, no header. The widths are measured (each width that divides the file was tried; rows match their
neighbours at the right one, by far, and the pictures look whole): the loaders' draw sizes are not traced yet.
  320  LOGO, ENDLOGO (S2: 240 rows), MODESEL, MOVIESEL, MOVSEL2 (PD), HAJUNOMA (PD, 232 rows), ENDING (S3, PD:
       448 rows: two pictures of 224 rows one above the other, figures on a transparent ground), LOGOBG.BIN (S1, 240 rows)
  304  S1's LOGOBLK, LOGONEW, NSLOGO (the Shining Force logo), NSLOGOS (all 112 rows)
  224  TOMEGA (S1, 896 rows)        192  NOWLOAD ("Now Loading ...", 34 rows)        40  KODERA (S1, 40 rows)
  104  S1's THREE (the "III"), THREES (104 rows)
STTL1.SPR (the chapter title cards, 288 wide below a block of another layout at the top) is not here yet.

DEBUG.FNT (8,192 bytes, the same on every disc; 1ST's main loads it to VDP2 RAM): 128 cells of 8 x 8 pixels, one byte a
pixel (VDP2's 256-colour cells), in ASCII order (cell 0x41 'A'); the bytes are colour numbers (0, 7 and 8 on the discs),
the colours themselves are VDP2 colour RAM's, not in the file.

The editable form, DIR/<disc>/pictures/ (DIR = Work/data; game data, never into the repo):
  <FILE>.png                  RGB where every word has bit 15 set, else RGBA (as the sprite sheets: alpha 255 = bit 15
                              set, 0 = the word 0, 128 = a colour without bit 15); colours exact (v << 3 | v >> 2)
  DEBUG.FNT.png               the font: 16 cells a row (128 x 64), indexed; the PNG's palette is for viewing only
                              (the 16 CGA colours, then grey), the writer takes the indices
  manifests/<FILE>.json       the machine file: width, height, the PNG's mode, the checksum
The writer takes the PNG's pixels back to words (the font: bytes, cell by cell); the size must stay the manifest's
(the code draws that size)."""
import os, sys, struct, argparse, hashlib, shutil
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import common, manifest, pngio, sprites                             # noqa: E402

WIDTHS = {'LOGO.SPR': 320, 'ENDLOGO.SPR': 320, 'MODESEL.SPR': 320, 'MOVIESEL.SPR': 320, 'MOVSEL2.SPR': 320,
          'HAJUNOMA.SPR': 320, 'ENDING.SPR': 320, 'LOGOBG.BIN': 320, 'TOMEGA.SPR': 224, 'NOWLOAD.SPR': 192,
          'KODERA.SPR': 40, 'LOGOBLK.BIN': 304, 'LOGONEW.BIN': 304, 'NSLOGO.BIN': 304, 'NSLOGOS.BIN': 304,
          'THREE.BIN': 104, 'THREES.BIN': 104}
CELLS = {'DEBUG.FNT': (8, 8, 16)}                                   # cell width, height, cells a PNG row
E = [(v << 3) | (v >> 2) for v in range(32)]
CGA = [(0, 0, 0), (0, 0, 170), (0, 170, 0), (0, 170, 170), (170, 0, 0), (170, 0, 170), (170, 85, 0), (170, 170, 170),
       (85, 85, 85), (85, 85, 255), (85, 255, 85), (85, 255, 255), (255, 85, 85), (255, 85, 255), (255, 255, 85),
       (255, 255, 255)]
VIEW = CGA + [(v, v, v) for v in range(16, 256)]                  # the viewing palette of indexed PNGs


def cells_extract(name, b, outdir):
    cw, ch, per = CELLS[name]
    n = len(b) // (cw * ch)
    if len(b) % (cw * ch) or n % per: raise ValueError(f'{name}: {len(b)} bytes is not whole rows of {per} cells')
    w, h = per * cw, n // per * ch
    px = [0] * (w * h)
    for c in range(n):
        x0, y0 = c % per * cw, c // per * ch
        for y in range(ch):
            px[(y0 + y) * w + x0:(y0 + y) * w + x0 + cw] = b[(c * ch + y) * cw:(c * ch + y + 1) * cw]
    pngio.write(os.path.join(outdir, name + '.png'), w, h, px, VIEW)
    return dict(format='picture', file=name, size=len(b), sha1=hashlib.sha1(b).hexdigest(), width=w, height=h,
                mode='cells', cell=[cw, ch], per_row=per)


def cells_build(m, path):
    w, h, px, pal = pngio.read(path)
    if pal is None: raise ValueError(f'{path}: an indexed PNG is needed (the bytes are colour numbers)')
    if (w, h) != (m['width'], m['height']): raise ValueError(f'{path}: {w} x {h}, the font is {m["width"]} x {m["height"]}')
    (cw, ch), per = m['cell'], m['per_row']
    out = bytearray()
    for c in range(w // cw * (h // ch)):
        x0, y0 = c % per * cw, c // per * ch
        for y in range(ch): out += bytes(px[(y0 + y) * w + x0:(y0 + y) * w + x0 + cw])
    return bytes(out)


def words(b): return struct.unpack(f'>{len(b) // 2}H', b)


def extract_file(name, b, outdir):
    if name in CELLS: return cells_extract(name, b, outdir)
    w = WIDTHS[name]
    if len(b) % (2 * w): raise ValueError(f'{name}: {len(b)} bytes is not whole rows of {w}')
    h = len(b) // (2 * w)
    px = words(b)
    rgb = all(v & 0x8000 for v in px)
    path = os.path.join(outdir, name + '.png')
    if rgb: pngio.write(path, w, h, [(E[v & 31], E[v >> 5 & 31], E[v >> 10 & 31]) for v in px])
    else: sprites.png_write(path, w, h, px)
    return dict(format='picture', file=name, size=len(b), sha1=hashlib.sha1(b).hexdigest(), width=w, height=h,
                mode='rgb' if rgb else 'rgba')


def build_file(m, srcdir):
    path = os.path.join(srcdir, m['file'] + '.png')
    if m['mode'] == 'cells': return cells_build(m, path)
    w, h, px = sprites.png_read(path)
    if (w, h) != (m['width'], m['height']):
        raise ValueError(f'{path}: {w} x {h}, the game draws {m["width"]} x {m["height"]}')
    return struct.pack(f'>{len(px)}H', *px)


def build(srcdir, names=None):
    return {n: build_file(m, srcdir) for n, m in manifest.all_in(srcdir).items() if names is None or n in names}


def extract(tag, root):
    d = common.disc(tag)
    outdir = os.path.join(root, tag, 'pictures')
    if os.path.isdir(outdir): shutil.rmtree(outdir)
    os.makedirs(os.path.join(outdir, 'manifests'), exist_ok=True)
    names = [n for n in sorted(d.files) if n in WIDTHS or n in CELLS]
    ms = {}
    for n in names:
        ms[n] = extract_file(n, d.read(n), outdir)
        manifest.write(manifest.path(outdir, n), ms[n])
    built = build(outdir)
    bad = [n for n in names if built.get(n) != d.read(n)]
    png = sum(os.path.getsize(os.path.join(outdir, n + '.png')) for n in names)
    lines = [f'{tag} pictures: {len(names)} files: {len(names) - len(bad)} rebuilt byte-identical'
             + (f', DIFFERENT: {" ".join(bad)}' if bad else '') + f' ({png:,} bytes of PNG)',
             '    ' + ', '.join(f'{n} {m["width"]}x{m["height"]} {m["mode"]}' for n, m in ms.items())]
    return lines, not bad


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--discs', default=','.join(common.TAGS))
    ap.add_argument('--out', default=common.WORK_DATA)
    ap.add_argument('--build', nargs=2, metavar=('SRC', 'OUTDIR'))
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
        print('\n'.join(lines), flush=True); report += lines
    if a.discs == ','.join(common.TAGS):
        with open(os.path.join(a.out, 'pictures_report.txt'), 'w', encoding='utf-8', newline='\n') as f:
            f.write('Raw 15-bit pictures: PNG + manifests -> files, compared with the disc (tools/data/pictures.py)\n\n'
                    + '\n'.join(report) + '\n')
    sys.exit(0 if ok else 1)


if __name__ == '__main__':
    main()
