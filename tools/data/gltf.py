"""A small glTF 2.0 writer and reader (struct and json only: runs under `python -I`), for the data formats' geometry
(docs/DATA_FORMATS.md §6c, tools/data/models.py).

Writing: Gltf() collects the JSON and one binary buffer; accessor() adds a typed array (FLOAT, UNSIGNED_SHORT / INT
indices) with min / max where the specification wants them; save(path) writes <name>.gltf and <name>.bin beside it.
Reading: load(path) takes a .gltf (external or data-URI buffers) or a .glb; values(g, i) gives an accessor's elements
as tuples of floats (normalized integer types scaled to 0..1 / -1..1, as a modeller's export may write them)."""
import os, json, struct, base64

FLOAT, BYTE, UBYTE, SHORT, USHORT, UINT = 5126, 5120, 5121, 5122, 5123, 5125
SIZE = {FLOAT: 4, BYTE: 1, UBYTE: 1, SHORT: 2, USHORT: 2, UINT: 4}
CODE = {FLOAT: 'f', BYTE: 'b', UBYTE: 'B', SHORT: 'h', USHORT: 'H', UINT: 'I'}
COMPONENTS = {'SCALAR': 1, 'VEC2': 2, 'VEC3': 3, 'VEC4': 4, 'MAT4': 16}
NEAREST, CLAMP = 9728, 33071
ARRAY_BUFFER, ELEMENT_ARRAY_BUFFER = 34962, 34963


class Gltf:
    def __init__(self, generator='SF3Sync'):
        self.j = dict(asset=dict(version='2.0', generator=generator), scene=0, scenes=[dict(nodes=[])], nodes=[],
                      meshes=[], materials=[], accessors=[], bufferViews=[], buffers=[])
        self.bin = bytearray()

    def add(self, kind, obj):
        self.j.setdefault(kind, []).append(obj)
        return len(self.j[kind]) - 1

    def accessor(self, rows, type_='VEC3', ctype=FLOAT, minmax=False, target=None):
        """rows: a list of tuples (or of numbers for SCALAR) -> the accessor's index (its own buffer view, 4-aligned)"""
        n = COMPONENTS[type_]
        flat = [v for r in rows for v in (r if n > 1 else (r,))]
        self.bin += bytes(-len(self.bin) % 4)
        off = len(self.bin)
        self.bin += struct.pack(f'<{len(flat)}{CODE[ctype]}', *flat)
        bv = dict(buffer=0, byteOffset=off, byteLength=len(self.bin) - off)
        if target: bv['target'] = target
        a = dict(bufferView=self.add('bufferViews', bv), componentType=ctype, count=len(rows), type=type_)
        if minmax and rows:
            cols = list(zip(*[(r if n > 1 else (r,)) for r in rows]))
            a['min'] = [min(c) for c in cols]; a['max'] = [max(c) for c in cols]
        return self.add('accessors', a)

    def save(self, path):
        """<path>.gltf and its buffer <path minus .gltf>.bin"""
        base = os.path.splitext(path)[0]
        self.bin += bytes(-len(self.bin) % 4)
        self.j['buffers'] = [dict(uri=os.path.basename(base) + '.bin', byteLength=len(self.bin))]
        for k in [k for k, v in self.j.items() if v == []]: del self.j[k]
        os.makedirs(os.path.dirname(path) or '.', exist_ok=True)
        with open(base + '.bin', 'wb') as f: f.write(self.bin)
        with open(base + '.gltf', 'w', encoding='utf-8', newline='\n') as f:
            f.write(json.dumps(self.j, separators=(',', ':')) + '\n')     # compact: thousands of accessors a model


def load(path):
    """-> (json, [buffer bytes]) of a .gltf or .glb"""
    with open(path, 'rb') as f: raw = f.read()
    bufs = []
    if raw[:4] == b'glTF':
        n = struct.unpack_from('<I', raw, 8)[0]; pos = 12; j = None; binchunk = None
        while pos < n:
            ln, kind = struct.unpack_from('<II', raw, pos)
            body = raw[pos + 8:pos + 8 + ln]; pos += 8 + ln
            if kind == 0x4E4F534A: j = json.loads(body.decode('utf-8'))
            elif kind == 0x004E4942: binchunk = body
        for b in j.get('buffers', []):
            bufs.append(_uri(b['uri'], path) if 'uri' in b else binchunk)
        return j, bufs
    j = json.loads(raw.decode('utf-8-sig'))
    for b in j.get('buffers', []): bufs.append(_uri(b['uri'], path))
    return j, bufs


def _uri(uri, path):
    if uri.startswith('data:'):
        return base64.b64decode(uri.split(',', 1)[1])
    from urllib.parse import unquote
    with open(os.path.join(os.path.dirname(path), unquote(uri)), 'rb') as f: return f.read()


def values(g, bufs, i):
    """accessor i's elements as tuples (normalized integer components scaled as the specification says)"""
    j = g
    a = j['accessors'][i]
    n, ct, cnt = COMPONENTS[a['type']], a['componentType'], a['count']
    if 'sparse' in a: raise ValueError(f'accessor {i}: sparse accessors are not read')
    if 'bufferView' not in a: rows = [(0.0,) * n] * cnt
    else:
        bv = j['bufferViews'][a['bufferView']]
        data = bufs[bv['buffer']]
        base = bv.get('byteOffset', 0) + a.get('byteOffset', 0)
        es = SIZE[ct] * n
        stride = bv.get('byteStride') or es
        fmt = f'<{n}{CODE[ct]}'
        rows = [struct.unpack_from(fmt, data, base + k * stride) for k in range(cnt)]
    if a.get('normalized') and ct != FLOAT:
        m = {UBYTE: 255.0, USHORT: 65535.0, BYTE: 127.0, SHORT: 32767.0}[ct]
        rows = [tuple(max(-1.0, v / m) for v in r) for r in rows]
    return rows


def scalars(g, bufs, i):
    return [r[0] for r in values(g, bufs, i)]


def srgb_to_linear(c):
    return c / 12.92 if c <= 0.04045 else ((c + 0.055) / 1.055) ** 2.4


def linear_to_srgb(c):
    c = min(1.0, max(0.0, c))
    return c * 12.92 if c <= 0.0031308 else 1.055 * c ** (1 / 2.4) - 0.055
