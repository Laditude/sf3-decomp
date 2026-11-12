"""WAV files for the sound formats (docs/DATA_FORMATS.md §7: sound as WAV): mono PCM, 8-bit or 16-bit as the disc stores
the sample, the loop in a 'smpl' chunk. Lossless both ways: the Saturn's signed 8-bit samples are WAV's unsigned 8-bit
(value ^ 0x80), its big-endian 16-bit samples WAV's little-endian ones.

    write(path, pcm, bits, rate, loop=None, unity=60, fraction=0)   pcm: the disc's bytes (signed, big-endian)
    read(path) -> dict(pcm (the disc's byte form), bits, rate, frames, loops [(start, end, type)], unity)

Loop types in the smpl chunk: 0 forward, 1 alternating, 2 backward."""
import struct


def _swap16(b):
    out = bytearray(len(b))
    out[0::2], out[1::2] = b[1::2], b[0::2]
    return bytes(out)


_FLIP = bytes(x ^ 0x80 for x in range(256))        # signed <-> unsigned 8-bit


def to_wav_data(pcm, bits):
    return bytes(pcm).translate(_FLIP) if bits == 8 else _swap16(pcm)


def from_wav_data(data, bits):
    return bytes(data).translate(_FLIP) if bits == 8 else _swap16(data)


def chunk(tag, body):
    return tag + struct.pack('<I', len(body)) + body + (b'\0' if len(body) & 1 else b'')


def build(pcm, bits, rate, loop=None, unity=60, fraction=0):
    """the WAV file's bytes. loop: (start frame, end frame (inclusive), type) or None"""
    if bits not in (8, 16): raise ValueError(f'{bits}-bit PCM')
    if bits == 16 and len(pcm) & 1: raise ValueError('16-bit PCM of an odd byte count')
    block = bits // 8
    fmt = struct.pack('<HHIIHH', 1, 1, rate, rate * block, block, bits)
    body = b'WAVE' + chunk(b'fmt ', fmt) + chunk(b'data', to_wav_data(pcm, bits))
    loops = [loop] if loop else []
    smpl = struct.pack('<9I', 0, 0, round(1e9 / rate), unity & 0x7F, fraction, 0, 0, len(loops), 0)
    for k, (s, e, t) in enumerate(loops):
        smpl += struct.pack('<6I', k, t, s, e, 0, 0)
    body += chunk(b'smpl', smpl)
    return b'RIFF' + struct.pack('<I', len(body)) + body


def write(path, pcm, bits, rate, loop=None, unity=60, fraction=0):
    with open(path, 'wb') as f:
        f.write(build(pcm, bits, rate, loop, unity, fraction))


def parse(b, name='WAV'):
    if b[:4] != b'RIFF' or b[8:12] != b'WAVE': raise ValueError(f'{name}: not a RIFF WAVE file')
    p, end = 12, min(len(b), 8 + struct.unpack_from('<I', b, 4)[0])
    fmt = data = None
    loops, unity = [], None
    while p + 8 <= end:
        tag, n = b[p:p + 4], struct.unpack_from('<I', b, p + 4)[0]
        body = b[p + 8:p + 8 + n]
        if tag == b'fmt ': fmt = body
        elif tag == b'data': data = body
        elif tag == b'smpl' and len(body) >= 36:
            unity = struct.unpack_from('<I', body, 12)[0]
            cnt = struct.unpack_from('<I', body, 28)[0]
            for k in range(cnt):
                if 36 + 24 * k + 24 > len(body): break
                _, t, s, e, _, _ = struct.unpack_from('<6I', body, 36 + 24 * k)
                loops.append((s, e, t))
        p += 8 + n + (n & 1)
    if fmt is None or data is None: raise ValueError(f'{name}: no fmt or data chunk')
    tag, ch, rate, _, _, bits = struct.unpack_from('<HHIIHH', fmt, 0)
    if tag != 1 or ch != 1 or bits not in (8, 16):
        raise ValueError(f'{name}: {ch}-channel {bits}-bit (format {tag}); the Saturn plays mono 8-bit or 16-bit PCM')
    if bits == 16 and len(data) & 1: data = data[:-1]
    return dict(pcm=from_wav_data(data, bits), bits=bits, rate=rate, frames=len(data) // (bits // 8), loops=loops,
                unity=unity)


def read(path):
    with open(path, 'rb') as f:
        return parse(f.read(), path)
