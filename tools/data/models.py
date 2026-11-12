"""Combat models (docs/DATA_FORMATS.md §6c, §6d): every X8PC*.BIN of a disc as texture images, a glTF 2.0 file per
model (meshes, the bone hierarchy, the animations), the animation definitions in CSV and a machine manifest per file;
the writer rebuilds the files byte for byte.

    python -I tools/data/models.py [--discs S1,S2,S3,PD] [--files PREFIX] [--out DIR]   # extract + round trip
    python -I tools/data/models.py --build DIR/<disc>/models OUTDIR                     # rebuild from edited files

The format. A file holds one container (a monster's, a summon's, S1 / S2 character files) or several at a fixed
stride (S3 / PD X8PCnnX: a character's sub-models, the stride the model pack's). A container: a 0x800-byte directory
of 16-byte entries {offset, size, room, 0} ended by an entry of -1 (S1: 0), the rest zero; the chunks back to back
from 0x800, each in its room (its size rounded up to 0x800, 0xFF after it). Chunk 0: the texture directory {0x14,
count, total bytes, 0, 0} + per texture {width, height, offset / 8, (width / 8) << 8 | height}; chunk 1: the textures
as one word-LZSS stream (16-bit colours, back to back in directory order); chunk 2 the meshes, 3 the animation table
and the resident animations, 4 on the animations loaded on demand (tools/data/x8model.py has those formats). After
the last container: zeros to the file's length (some end with one 0xFF). S1 and S2 dummy files are a few bytes of
text ('dummy', '0').

The editable form, DIR/<disc>/models/ (DIR = Work/data; game data, never into the repository):
  textures/<FILE>_<container>.png   a container's textures on one RGBA sheet (alpha 255 = bit 15 set, 0 = colour 0)
  gltf/<FILE>_<container>.gltf (+ .bin)   the model: a node per bone, body part and marker, a mesh per part (flat
                          and textured polygons, the textures mapped from the sheet), an animation per definition
  model_animations.csv    the animation definitions: id (Idle, Hurt, ... : the one to remap), start frame, frames,
                          distance, loaded on demand or not, the commands (frame:command); one row per definition
  chunks/<FILE>_<container>_<chunk>.bin   a chunk the decoder could not reproduce, kept as it is (none on the discs)
  manifests/<FILE>.json   the machine file: containers' offsets, chunk sizes, each texture's size and place on the
                          sheet, per model what glTF does not hold (x8model.py), the end entry, odd paddings, the
                          bytes after the last container, a dummy's content
Which model a character (tier, slot) or a monster uses is in the data tables (tools/data/art.py: combat_models,
monster_model_files, monsters' aliases); a model is named '<FILE>:<container>'."""
import os, sys, struct, argparse, hashlib, collections
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import common, lzss, manifest, x8model                                # noqa: E402
from sprites import png_write, png_read, pack_png                    # noqa: E402

SECTOR = 0x800
ANIM_CSV = 'model_animations.csv'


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


def png_size(path):
    with open(path, 'rb') as f: h = f.read(24)
    return struct.unpack('>II', h[16:24])


_UNPACKED = {}


def unpack_cached(raw):
    k = hashlib.sha1(raw).digest()
    if k not in _UNPACKED: _UNPACKED[k] = x8model.unpack(raw)[0]
    return _UNPACKED[k]


def decode_model(name, i, chunks, tex, outdir, with_anims=True):
    """the container's meshes and animations -> (manifest 'model', the chunk indices it holds, CSV rows), after
    proving they rebuild from the files written; ValueError when even the mesh does not"""
    M = x8model.mesh_read(chunks[2])
    if x8model.mesh_write(M) != chunks[2]: raise ValueError('the mesh chunk does not rebuild from its reading')
    A, loads, lman, done = None, {}, [], {2}
    if with_anims and len(chunks) > 3:
        A = x8model.anim_read(chunks[3])
        if x8model.anim_write(A) != chunks[3]: raise ValueError('the animation chunk does not rebuild from its reading')
        flagged = [k for k, d in enumerate(A['defs']) if d[0] & 0x1000]
        for k, di in enumerate(flagged):
            ci = 4 + k
            if ci >= len(chunks): break
            try:
                words = unpack_cached(chunks[ci])
                if x8model.pack(words) != chunks[ci]: raise ValueError('packs differently')
                u = struct.pack(f'>{len(words)}H', *words)
                L = x8model.loadable_read(u, A['rot_bytes'])
                if x8model.loadable_write(L) != u: raise ValueError('does not rebuild')
                if len(L['bones']) != len(A['bones']): raise ValueError('another bone count')
            except (ValueError, struct.error):
                continue
            frames = [f for bn in L['bones'] for c in x8model.CH for f, _ in bn[c]]
            base = min([A['defs'][di][0] & 0xFFF] + frames)
            loads[di] = (L['bones'], base, L['rot_bytes'])
            x = dict(chunk=ci, defn=di, rot_bytes=L['rot_bytes'])
            if base != A['defs'][di][0] & 0xFFF: x['base'] = base
            if L['gaps']: x['gaps'] = x8model.gaps_json(L['gaps'])
            if L['tail']: x['tail'] = L['tail'].hex()
            lman.append(x); done.add(ci)
        done.add(3)
    g, mesh_man, hashes = x8model.build_gltf(f'{name}:{i}', M, tex, A, loads)
    path = f'gltf/{name[:-4]}_{i}.gltf'
    g.save(os.path.join(outdir, path))
    model = dict(gltf=path, mesh=mesh_man)
    rows = []
    if A is not None:
        an = dict(center=A['center'], half=A['half'], rot_bytes=A['rot_bytes'], defs=len(A['defs']),
                  bones=len(A['bones']), hash=hashes)
        if A['gaps']: an['gaps'] = x8model.gaps_json(A['gaps'])
        if A['tail'] is not None: an['tail'] = A['tail'].hex()
        if lman: an['loadable'] = lman
        model['anims'] = an
        rows = [x8model.def_row(name, i, k, d) for k, d in enumerate(A['defs'])]
        have = {a['name'] for a in g.j.get('animations', [])}
        for r in rows:
            if r['gltf'] not in have: r['gltf'] = ''        # no keys of its own (S1's on-demand ones: X8AN)
    out = build_model(model, name, i, [x8model.def_parse(r) for r in rows], tex, outdir)
    bad = [ci for ci in sorted(done) if out.get(ci) != chunks[ci]]
    if bad: raise ValueError(f'chunks {bad} do not rebuild from the glTF')
    return model, done, rows


def tex_info(c, srcdir):
    t = c.get('textures')
    if not t or not t['png']: return None
    W, H = png_size(os.path.join(srcdir, t['png']))
    return dict(png=t['png'], W=W, H=H, rects=t['rects'])


def build_model(model, name, i, defs, tex, srcdir):
    """{chunk index: bytes} of a decoded model, from its glTF, the manifest and the definitions"""
    R = x8model.Read(os.path.join(srcdir, model['gltf']), f'{name}:{i}')
    M, edited = x8model.mesh_from(R, model['mesh'], tex)
    out = {2: x8model.mesh_write(M)}
    if 'anims' in model: out.update(x8model.anims_from(R, model['anims'], defs))
    return out


def read_file(name, b, outdir, rows, st):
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
        data = [b[o + e[0]:o + e[0] + e[1]] for e in ents]
        # textures: chunk 0 the directory, chunk 1 the stream
        first = 0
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
        done = set()
        if first == 2 and len(ents) >= 3:
            tex_ = dict(png=c['textures']['png'], W=W, H=H, rects=rects) if c['textures']['png'] else None
            for anims in (True, False):
                try:
                    model, done, arows = decode_model(name, i, data, tex_, outdir, anims)
                    c['model'] = model; rows += arows
                    if not anims: st['anims kept as chunks'] += 1
                    break
                except (ValueError, IndexError, KeyError, struct.error) as e:
                    st['notes'].append(f'{name} container {i}' + (' animations' if anims else '') + f': {e}')
            else:
                st['models kept as chunks'] += 1
                for ext in ('.gltf', '.bin'):
                    gp = os.path.join(outdir, 'gltf', f'{name[:-4]}_{i}{ext}')
                    if os.path.exists(gp): os.remove(gp)
        files = []
        for j in range(first, len(ents)):
            if j in done: files.append(''); continue
            p = f'chunks/{name[:-4]}_{i}_{j}.bin'
            with open(os.path.join(outdir, p), 'wb') as f: f.write(data[j])
            files.append(p)
        c['chunk_files'] = files
        m['containers'].append(c); filled = end
    fill.update({str(p): b[p] for p in range(filled, len(b)) if b[p]})
    m['fill'] = fill
    if filled > len(b): m['cut'] = filled - len(b)          # the file stops inside its last room (S1's X8PC700)
    return m


def build_container(c, srcdir, defs=None, name='', i=0):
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
    made = {}
    if 'model' in c:
        made = build_model(c['model'], name, i, defs or [], tex_info(c, srcdir), srcdir)
    first = len(chunks)
    for j, p in enumerate(c['chunk_files']):
        if p:
            with open(os.path.join(srcdir, p), 'rb') as f: chunks.append(f.read())
        else: chunks.append(made.pop(first + j))
    for j in sorted(made):                                  # on-demand animations a definition added
        if j != len(chunks): raise ValueError(f'chunk {j}: the chunks before it are missing')
        chunks.append(made[j])
    d = bytearray(); body = bytearray(); pos = SECTOR
    for j, data in enumerate(chunks):
        ch = c['chunks'][j] if j < len(c['chunks']) else dict(size=len(data))
        room = ch.get('room', room_of(len(data)))
        if len(data) != ch['size'] and 'room' in ch: room = room_of(len(data))
        pad = bytes.fromhex(ch['pad']) if 'pad' in ch and len(data) == ch['size'] else b'\xff' * (room - len(data))
        d += struct.pack('>IIII', pos, len(data), room, 0)
        body += data + pad; pos += room
    d += bytes.fromhex(c['term'])
    d += bytes.fromhex(c['dir_rest']) if 'dir_rest' in c else bytes(SECTOR - len(d))
    return bytes(d) + bytes(body)


def read_defs(srcdir):
    """{(file, container): [definition]} from model_animations.csv (rows in anim order)"""
    p = os.path.join(srcdir, ANIM_CSV)
    out = collections.defaultdict(list)
    if not os.path.exists(p): return out
    rows = common.read_csv(p)[1]
    for r in sorted(rows, key=lambda r: (r['file'], int(r['container']), int(r['anim']))):
        out[(r['file'], int(r['container']))].append(x8model.def_parse(r))
    return out


def build(srcdir, names=None):
    out = {}
    defs = read_defs(srcdir)
    for name, m in manifest.all_in(srcdir).items():
        if names is not None and name not in names: continue
        if 'raw' in m: out[name] = bytes.fromhex(m['raw']); continue
        b = bytearray()
        for i, c in enumerate(m['containers']):
            if c['offset'] < len(b):
                raise ValueError(f'{name} container {i} grew past the next one (the stride, model_packs, must grow)')
            b += bytes(c['offset'] - len(b)) + build_container(c, srcdir, defs.get((name, i)), name, i)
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
    for sub in ('textures', 'chunks', 'gltf', 'manifests'): os.makedirs(os.path.join(outdir, sub), exist_ok=True)
    names = sorted(n for n in d.files if n.startswith('X8PC') and n.startswith(prefix))
    for sub in ('chunks', 'gltf'):                         # the last run's files of these models
        for f in os.listdir(os.path.join(outdir, sub)):
            if f.startswith(tuple(n[:-4] + '_' for n in names)): os.remove(os.path.join(outdir, sub, f))
    st = collections.Counter(); st['notes'] = []
    rows = []
    for n in names:
        m = read_file(n, d.read(n), outdir, rows, st)
        manifest.write(manifest.path(outdir, n), m)
        if 'raw' in m: st['dummies'] += 1; continue
        st['containers'] += len(m['containers'])
        for c in m['containers']:
            if 'textures' in c:
                st['textured'] += 1; st['textures'] += len(c['textures']['rects']); st['notes_lz'] += bool(c['textures']['lz_tail'])
            else: st['undecoded'] += 1
            st['chunks'] += len(c['chunks'])
            st['raw chunks'] += sum(1 for p in c['chunk_files'] if p)
            mo = c.get('model')
            if mo:
                st['models'] += 1
                st['parts'] += sum(mo['mesh']['lists'])
                st['polygons'] += sum(len(p['mat']) for p in mo['mesh']['parts'])
                if 'anims' in mo:
                    st['animated'] += 1; st['on-demand'] += len(mo['anims'].get('loadable', []))
    # the CSV: this run's files replace their rows, other files' rows stay
    p = os.path.join(outdir, ANIM_CSV)
    keep = [r for r in common.read_csv(p)[1] if not r['file'].startswith(prefix)] if prefix and os.path.exists(p) else []
    allrows = sorted(keep + rows, key=lambda r: (r['file'], int(r['container']), int(r['anim'])))
    common.write_csv(p, x8model.DEF_COLS, allrows)
    built = build(outdir, set(names))
    bad = [n for n in names if built.get(n) != d.read(n)]
    lines = [f'{tag}: {len(names)} files ({sum(len(d.read(n)) for n in names):,} bytes): {len(names) - len(bad)} rebuilt '
             f'byte-identical' + (f', DIFFERENT: {" ".join(bad[:20])}' if bad else ''),
             f'    {st["containers"]} containers ({st["dummies"]} dummy files), {st["chunks"]} chunks, {st["textures"]} '
             f'textures in {st["textured"]} containers ({st["undecoded"]} containers kept whole), {st["notes_lz"]} tail notes',
             f'    {st["models"]} models in glTF ({st["parts"]} parts, {st["polygons"]} polygons), {st["animated"]} with '
             f'their animations ({len(rows)} definitions, {st["on-demand"]} on-demand chunks decoded); '
             f'{st["raw chunks"]} chunks kept as they are, {st["models kept as chunks"]} models and '
             f'{st["anims kept as chunks"]} animation sets not decoded'] + ['    note: ' + x for x in st['notes'][:30]]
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
        f.write('Combat models: texture images + glTF + definitions (CSV) + manifests -> files, compared with the disc '
                '(tools/data/models.py)\n\n' + '\n'.join(report) + '\n')
    sys.exit(0 if ok else 1)


if __name__ == '__main__':
    main()
