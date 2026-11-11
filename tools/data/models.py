"""Combat models, the container and the textures (docs/DATA_FORMATS.md §6c): every X8PC*.BIN of a disc as texture
images, the meshes' and animations' chunks as they are (decoded later), and a machine manifest per file; the writer
rebuilds the files byte for byte.

    python -I tools/data/models.py [--discs S1,S2,S3,PD] [--files PREFIX] [--out DIR]   # extract + round trip
    python -I tools/data/models.py --build DIR/<disc>/models OUTDIR                     # rebuild from edited files

The format. A file holds one container (a monster's, a summon's, S1 / S2 character files) or several at a fixed
stride (S3 / PD X8PCnnX: a character's sub-models, the stride the model pack's). A container: a 0x800-byte directory
of 16-byte entries {offset, size, room, 0} ended by an entry of -1 (S1: 0), the rest zero; the chunks back to back
from 0x800, each in its room (its size rounded up to 0x800, 0xFF after it). Chunk 0: the texture directory {0x14,
count, total bytes, 0, 0} + per texture {width, height, offset / 8, (width / 8) << 8 | height}; chunk 1: the textures
as one word-LZSS stream (16-bit colours, back to back in directory order); chunk 2 the meshes, 3 the animation table,
4 on the animations. After the last container: zeros to the file's length (some end with one 0xFF). S1 and S2 dummy
files are a few bytes of text ('dummy', '0').

The editable form, DIR/<disc>/models/ (DIR = Work/data; game data, never into the repository):
  textures/<FILE>_<container>.png   a container's textures on one RGBA sheet (alpha 255 = bit 15 set, 0 = colour 0)
  chunks/<FILE>_<container>_<chunk>.bin   the chunks from 2 on, as they are (meshes, animations: decoded later)
  manifests/<FILE>.json   the machine file: containers' offsets, chunk sizes, each texture's size and place on the
                          sheet, the end entry, odd paddings, the bytes after the last container, a dummy's content
Which model a character (tier, slot) or a monster uses is in the data tables (tools/data/art.py: combat_models,
monster_model_files, monsters' aliases); a model is named '<FILE>:<container>'."""
import os, sys, struct, argparse, hashlib, collections
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import common, lzss, manifest                                         # noqa: E402
from sprites import png_write, png_read, pack_png                    # noqa: E402

SECTOR = 0x800


def directory(b, base):
    ents = []
    for k in range(127):
        off, size, room, z = struct.unpack_from('>IIII', b, base + 16 * k)
        if off in (0, 0xFFFFFFFF): return ents, k
        ents.append((off, size, room, z))
    raise ValueError('no end entry in the directory')


def valid(b, base):
    if base + SECTOR > len(b): return False
    off, size, room, z = struct.unpack_from('>IIII', b, base)
    return off == SECTOR and 0 < size <= room and room % SECTOR == 0 and z == 0


def containers(b):
    out, lim = [], 0
    for o in range(0, len(b), SECTOR):
        if o >= lim and valid(b, o):
            ents, k = directory(b, o)
            end = o + max(e[0] + e[2] for e in ents); out.append((o, ents, k, end)); lim = end
    return out


def room_of(size): return (size + SECTOR - 1) // SECTOR * SECTOR


def read_file(name, b, outdir):
    m = dict(format='models', file=name, length=len(b))
    cs = containers(b) if len(b) >= SECTOR else []
    if not cs or cs[0][0] != 0:
        m['raw'] = b.hex(); return m                       # a dummy (or not a model file)
    m['containers'] = []; filled = 0; fill = {}
    for i, (o, ents, k, end) in enumerate(cs):
        if o > filled: fill.update({str(p): b[p] for p in range(filled, o) if b[p]})
        c = dict(offset=o, term=b[o + 16 * k:o + 16 * k + 16].hex())
        if any(b[o + 16 * k + 16:o + SECTOR]): c['dir_rest'] = b[o + 16 * k + 16:o + SECTOR].hex()
        chunks = []; pos = SECTOR
        for j, (off, size, room, z) in enumerate(ents):
            if off != pos or z: raise ValueError(f'{name} container {i} chunk {j}: not where the rule puts it')
            ch = dict(size=size)
            if room != room_of(size): ch['room'] = room
            pad = b[o + off + size:o + off + room]
            if pad != b'\xff' * len(pad): ch['pad'] = pad.hex()
            chunks.append(ch); pos = off + room
        c['chunks'] = chunks
        # textures: chunk 0 the directory, chunk 1 the stream
        if len(ents) >= 2:
            o0 = o + ents[0][0]
            hs, cnt, total, z1, z2 = struct.unpack_from('>IIIII', b, o0)
            tex = [struct.unpack_from('>HHHH', b, o0 + 0x14 + 8 * j) for j in range(cnt)]
            words, end1 = lzss.decode(b, o + ents[1][0], limit=0x800000)
            note = lzss.tail_note(words, b, o + ents[1][0])
            regular = hs == 0x14 and not z1 and not z2 and ents[0][1] == 0x14 + 8 * cnt and 2 * len(words) == total \
                and end1 == o + ents[1][0] + ents[1][1] and note is not None
            cur = 0
            for tw, th, toff, cmd in tex:
                regular &= toff * 8 == cur and cmd == ((tw // 8) << 8 | th); cur = toff * 8 + tw * th * 2
            regular &= cur == total
            if regular:
                dims = [(tw, th) for tw, th, _, _ in tex]
                pos2, W, H = pack_png(dims)
                canvas = [0] * (W * H); at = 0; rects = []
                for (tw, th), (x, y) in zip(dims, pos2):
                    for yy in range(th): canvas[(y + yy) * W + x:(y + yy) * W + x + tw] = words[at + yy * tw:at + (yy + 1) * tw]
                    at += tw * th; rects.append([x, y, tw, th])
                png = f'textures/{name[:-4]}_{i}.png'
                if dims: png_write(os.path.join(outdir, png), W, H, canvas)
                c['textures'] = dict(png=png if dims else '', rects=rects, lz_tail=note)
                first = 2
            else: first = 0                                    # kept as chunks, not decoded
        else: first = 0
        files = []
        for j in range(first, len(ents)):
            p = f'chunks/{name[:-4]}_{i}_{j}.bin'
            with open(os.path.join(outdir, p), 'wb') as f: f.write(b[o + ents[j][0]:o + ents[j][0] + ents[j][1]])
            files.append(p)
        c['chunk_files'] = files
        m['containers'].append(c); filled = end
    fill.update({str(p): b[p] for p in range(filled, len(b)) if b[p]})
    m['fill'] = fill
    if filled > len(b): m['cut'] = filled - len(b)          # the file stops inside its last room (S1's X8PC700)
    return m


def build_container(c, srcdir):
    chunks = []
    if 'textures' in c:
        t = c['textures']; words = []; dirs = []
        if t['png']:
            w, h, px = png_read(os.path.join(srcdir, t['png']))
        for x, y, tw, th in t['rects']:
            dirs.append(struct.pack('>HHHH', tw, th, len(words) * 2 // 8, (tw // 8) << 8 | th))
            for yy in range(th): words += px[(y + yy) * w + x:(y + yy) * w + x + tw]
        chunks.append(struct.pack('>IIIII', 0x14, len(t['rects']), 2 * len(words), 0, 0) + b''.join(dirs))
        chunks.append(lzss.encode(words, t['lz_tail']))
    for p in c['chunk_files']:
        with open(os.path.join(srcdir, p), 'rb') as f: chunks.append(f.read())
    if len(chunks) != len(c['chunks']): raise ValueError(f'{len(chunks)} chunks, the manifest has {len(c["chunks"])}')
    d = bytearray(); body = bytearray(); pos = SECTOR
    for data, ch in zip(chunks, c['chunks']):
        room = ch.get('room', room_of(len(data)))
        if len(data) != ch['size'] and 'room' in ch: room = room_of(len(data))
        pad = bytes.fromhex(ch['pad']) if 'pad' in ch and len(data) == ch['size'] else b'\xff' * (room - len(data))
        d += struct.pack('>IIII', pos, len(data), room, 0)
        body += data + pad; pos += room
    d += bytes.fromhex(c['term'])
    d += bytes.fromhex(c['dir_rest']) if 'dir_rest' in c else bytes(SECTOR - len(d))
    return bytes(d) + bytes(body)


def build(srcdir):
    out = {}
    for name, m in manifest.all_in(srcdir).items():
        if 'raw' in m: out[name] = bytes.fromhex(m['raw']); continue
        b = bytearray()
        for i, c in enumerate(m['containers']):
            if c['offset'] < len(b):
                raise ValueError(f'{name} container {i} grew past the next one (the stride, model_packs, must grow)')
            b += bytes(c['offset'] - len(b)) + build_container(c, srcdir)
        if m.get('cut'): del b[len(b) - m['cut']:]
        b += bytes(max(0, m['length'] - len(b)))
        for p, v in m['fill'].items(): b[int(p)] = v
        out[name] = bytes(b)
    return out


def strides(m):
    """a model file's containers' offsets (the pack's stride is their spacing)"""
    return [c['offset'] for c in m.get('containers', [])]


def extract(tag, root, prefix=''):
    d = common.disc(tag); outdir = os.path.join(root, tag, 'models')
    for sub in ('textures', 'chunks', 'manifests'): os.makedirs(os.path.join(outdir, sub), exist_ok=True)
    names = sorted(n for n in d.files if n.startswith('X8PC') and n.startswith(prefix))
    st = collections.Counter()
    for n in names:
        m = read_file(n, d.read(n), outdir)
        manifest.write(manifest.path(outdir, n), m)
        if 'raw' in m: st['dummies'] += 1; continue
        st['containers'] += len(m['containers'])
        for c in m['containers']:
            if 'textures' in c:
                st['textured'] += 1; st['textures'] += len(c['textures']['rects']); st['notes'] += bool(c['textures']['lz_tail'])
            else: st['undecoded'] += 1
            st['chunks'] += len(c['chunks'])
    built = build(outdir)
    bad = [n for n in names if built.get(n) != d.read(n)]
    lines = [f'{tag}: {len(names)} files ({sum(len(d.read(n)) for n in names):,} bytes): {len(names) - len(bad)} rebuilt '
             f'byte-identical' + (f', DIFFERENT: {" ".join(bad[:20])}' if bad else ''),
             f'    {st["containers"]} containers ({st["dummies"]} dummy files), {st["chunks"]} chunks, {st["textures"]} '
             f'textures in {st["textured"]} containers ({st["undecoded"]} containers kept whole), {st["notes"]} tail notes']
    return lines, not bad


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--discs', default=','.join(common.TAGS))
    ap.add_argument('--files', default='')
    ap.add_argument('--out', default=common.WORK_DATA)
    ap.add_argument('--report', default='models_report.txt')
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
        lines, good = extract(tag, a.out, a.files); ok &= good
        print('\n'.join(lines), flush=True); report += lines
    with open(os.path.join(a.out, a.report), 'w', encoding='utf-8', newline='\n') as f:
        f.write('Combat models (container + textures): images + chunks + manifests -> files, compared with the disc '
                '(tools/data/models.py)\n\n' + '\n'.join(report) + '\n')
    sys.exit(0 if ok else 1)


if __name__ == '__main__':
    main()
