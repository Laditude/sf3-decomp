"""A small PNG reader and writer (zlib only, so it runs under `python -I` without Pillow) for the data extractors.

write(path, width, height, pixels, palette=None)
    pixels: a flat list, row by row: palette indices (palette = [(r, g, b)] up to 256: an 8-bit indexed PNG) or
    (r, g, b) tuples (palette None: a 24-bit PNG) or (r, g, b, a) tuples (a 32-bit RGBA PNG).
read(path) -> (width, height, pixels, palette)
    indexed PNGs (1, 2, 4, 8 bits) give indices and their palette; grey, RGB and RGBA (8 bits) give (r, g, b, a)
    tuples and palette None. Interlaced PNGs are refused (re-save without interlacing)."""
import struct, zlib

SIG = b'\x89PNG\r\n\x1a\n'


def _chunk(kind, data):
    return struct.pack('>I', len(data)) + kind + data + struct.pack('>I', zlib.crc32(kind + data) & 0xFFFFFFFF)


def write(path, width, height, pixels, palette=None):
    if palette is not None:
        raw = bytearray()
        for y in range(height):
            raw.append(0); raw += bytes(pixels[y * width:(y + 1) * width])
        ihdr = struct.pack('>IIBBBBB', width, height, 8, 3, 0, 0, 0)
        body = _chunk(b'PLTE', b''.join(bytes(c[:3]) for c in palette))
    else:
        n = 4 if pixels and len(pixels[0]) == 4 else 3          # (r, g, b, a) tuples: an RGBA PNG
        raw = bytearray()
        for y in range(height):
            raw.append(0)
            for p in pixels[y * width:(y + 1) * width]: raw += bytes(p[:n])
        ihdr = struct.pack('>IIBBBBB', width, height, 8, 6 if n == 4 else 2, 0, 0, 0)
        body = b''
    data = SIG + _chunk(b'IHDR', ihdr) + body + _chunk(b'IDAT', zlib.compress(bytes(raw), 6)) + _chunk(b'IEND', b'')
    with open(path, 'wb') as f:
        f.write(data)


def _paeth(a, b, c):
    p = a + b - c; pa, pb, pc = abs(p - a), abs(p - b), abs(p - c)
    return a if pa <= pb and pa <= pc else (b if pb <= pc else c)


def read(path):
    with open(path, 'rb') as f:
        d = f.read()
    if d[:8] != SIG: raise ValueError(f'{path}: not a PNG')
    pos = 8; idat = bytearray(); palette = None; trns = None
    while pos < len(d):
        ln, kind = struct.unpack_from('>I4s', d, pos); body = d[pos + 8:pos + 8 + ln]; pos += 12 + ln
        if kind == b'IHDR': w, h, depth, ctype, _, _, inter = struct.unpack('>IIBBBBB', body)
        elif kind == b'PLTE': palette = [tuple(body[i:i + 3]) for i in range(0, len(body), 3)]
        elif kind == b'tRNS': trns = body
        elif kind == b'IDAT': idat += body
        elif kind == b'IEND': break
    if inter: raise ValueError(f'{path}: interlaced PNG (save it without interlacing)')
    chans = {0: 1, 2: 3, 3: 1, 4: 2, 6: 4}[ctype]
    if ctype != 3 and depth != 8: raise ValueError(f'{path}: {depth}-bit channels (8 expected)')
    bpp = max(1, chans * depth // 8)
    stride = (w * chans * depth + 7) // 8
    raw = zlib.decompress(bytes(idat))
    rows = []; prev = bytearray(stride); p = 0
    for y in range(h):
        ft = raw[p]; line = bytearray(raw[p + 1:p + 1 + stride]); p += 1 + stride
        for i in range(stride):
            a = line[i - bpp] if i >= bpp else 0; b = prev[i]; c = prev[i - bpp] if i >= bpp else 0
            if ft == 1: line[i] = (line[i] + a) & 0xFF
            elif ft == 2: line[i] = (line[i] + b) & 0xFF
            elif ft == 3: line[i] = (line[i] + ((a + b) >> 1)) & 0xFF
            elif ft == 4: line[i] = (line[i] + _paeth(a, b, c)) & 0xFF
        rows.append(line); prev = line
    px = []
    for line in rows:
        if ctype == 3:
            if depth == 8: px += line[:w]
            else:
                per = 8 // depth; mask = (1 << depth) - 1
                px += [(line[x // per] >> (8 - depth * (x % per + 1))) & mask for x in range(w)]
        elif ctype == 0: px += [(v, v, v, 255) for v in line[:w]]
        elif ctype == 4: px += [(line[2 * x], line[2 * x], line[2 * x], line[2 * x + 1]) for x in range(w)]
        elif ctype == 2: px += [(line[3 * x], line[3 * x + 1], line[3 * x + 2], 255) for x in range(w)]
        else: px += [tuple(line[4 * x:4 * x + 4]) for x in range(w)]
    return w, h, (list(px) if ctype == 3 else px), (palette if ctype == 3 else None)
