"""Cinepak in Sega FILM files, standard library only (2 Dec 2026): the FILM container and a plain-Python frame decoder, for
the builder (python -I, no numpy). tools/video/cinepak.py (numpy: the compact re-encoder) takes its container classes from here.
The format is described in tools/video/cinepak.py. A frame is decoded from the nearest key frame before it (a key frame, flags
bit 0 clear, codes every block, so nothing before it is needed): `Decoder.frame_at(film, n)`.
"""
import struct

SECTOR = 2048


class Film:
    """one FILM clip: head (the bytes before the STAB entries), samples [(off, len, time, dur)], data (the sample bytes)"""
    def __init__(self, raw, at=0):
        assert raw[at:at + 4] == b'FILM', 'not a FILM file'
        hl = struct.unpack_from('>I', raw, at + 4)[0]
        o = at + 16
        self.fdsc = None
        while o < at + hl:
            tag, ln = raw[o:o + 4], struct.unpack_from('>I', raw, o + 4)[0]
            if tag == b'FDSC': self.fdsc = bytes(raw[o:o + ln])
            if tag == b'STAB':
                self.stab_at = o
                self.base, n = struct.unpack_from('>II', raw, o + 8)
                self.samples = [struct.unpack_from('>IIII', raw, o + 16 + 16 * i) for i in range(n)]
            o += ln
        self.pre = bytes(raw[at + 16:self.stab_at])               # the chunks before the STAB (FDSC)
        self.hl = hl
        self.data = bytes(raw[at + hl:at + hl + max(s[0] + s[1] for s in self.samples)])
        self.height, self.width = struct.unpack_from('>II', self.fdsc, 12) if self.fdsc[8:12] == b'cvid' else (0, 0)

    def size(self):
        return self.hl + len(self.data)

    def is_video(self, s):
        return s[2] != 0xFFFFFFFF

    def frame(self, i):
        s = self.samples[i]
        return self.data[s[0]:s[0] + s[1]]

    def video(self):
        """[(sample index, is_key)] of the video frames in order (a key frame has the time word's top bit clear)"""
        return [(i, not s[2] & 0x80000000) for i, s in enumerate(self.samples) if self.is_video(s)]

    def pack(self, frames):
        """FILM bytes with the video frames replaced by FRAMES {sample index: (bytes, is_key)}: the other samples
        (audio) are copied, the sample table keeps every time and duration"""
        out, tab, t = bytearray(), [], 0
        for i, s in enumerate(self.samples):
            if i in frames:
                b, key = frames[i]
                tm = s[2] & 0x7FFFFFFF
                tab.append((len(out), len(b), tm if key else tm | 0x80000000, s[3])); out += b
            else:
                tab.append((len(out), s[1], s[2], s[3])); out += self.data[s[0]:s[0] + s[1]]
        hl = 16 + len(self.pre) + 16 + 16 * len(tab)
        head = b'FILM' + struct.pack('>I', hl) + b'1.09' + bytes(4) + self.pre
        head += b'STAB' + struct.pack('>III', 16 + 16 * len(tab), self.base, len(tab))
        head += b''.join(struct.pack('>IIII', *e) for e in tab)
        assert len(head) == hl
        return bytes(head) + bytes(out)


def split_clips(raw):
    """[(sector offset, Film)] of the clips joined on sector boundaries in one file (S3's F33ED.CPK); one for a plain film"""
    out, o = [], 0
    while o < len(raw):
        if raw[o:o + 4] != b'FILM':
            o += SECTOR; continue
        f = Film(raw, o)
        out.append((o // SECTOR, f))
        o += (f.size() + SECTOR - 1) // SECTOR * SECTOR
    return out


def _signed(b):
    return b - 256 if b > 127 else b


def _read_book(body, cur, t):
    """a codebook chunk's entries applied to CUR (a new list of 256 [y0, y1, y2, y3, u, v])"""
    cb = [e[:] for e in cur]
    if t in (0x20, 0x22):
        for k in range(min(256, len(body) // 6)):
            q = k * 6
            cb[k] = [body[q], body[q + 1], body[q + 2], body[q + 3], _signed(body[q + 4]), _signed(body[q + 5])]
    else:
        p, k = 0, 0
        while p + 4 <= len(body):
            mask = struct.unpack_from('>I', body, p)[0]; p += 4
            for bit in range(32):
                if mask & (0x80000000 >> bit):
                    if p + 6 > len(body): break
                    if k + bit < 256:
                        cb[k + bit] = [body[p], body[p + 1], body[p + 2], body[p + 3], _signed(body[p + 4]), _signed(body[p + 5])]
                    p += 6
            k += 32
    return cb


def _blank():
    return [[0] * 6 for _ in range(256)]


class Decoder:
    """decodes a clip's frames in order; .Y (rows of h ints), .U and .V (rows of h/2 x w/2) are the planes after the last frame"""
    def __init__(self, w, h):
        self.w, self.h = w, h
        self.Y = [[0] * w for _ in range(h)]
        self.U = [[0] * (w // 2) for _ in range(h // 2)]
        self.V = [[0] * (w // 2) for _ in range(h // 2)]
        self.books = {}                                            # strip number -> (v1, v4)

    def frame(self, f):
        flags = f[0]; ns = struct.unpack_from('>H', f, 8)[0]
        p, y0 = 12, 0
        for s in range(ns):
            sid, sz, y1, x1, y2, x2 = struct.unpack_from('>HHHHHH', f, p)
            sh, w = y2 - y1, x2 - x1
            if s > 0 and not flags & 1: v1, v4 = self.books[s - 1]
            else: v1, v4 = self.books.get(s, (_blank(), _blank()))
            q, end = p + 12, p + sz
            while q < end:
                t = f[q]; cs = int.from_bytes(f[q + 1:q + 4], 'big')
                if t in (0x20, 0x21): v4 = _read_book(f[q + 4:q + cs], v4, t)
                elif t in (0x22, 0x23): v1 = _read_book(f[q + 4:q + cs], v1, t)
                elif t in (0x30, 0x31, 0x32): self._blocks(t, f, q + 4, y0, sh, w // 4, v1, v4)
                q += cs
            self.books[s] = (v1, v4)
            y0 += sh; p += sz

    def _blocks(self, t, body, p, y0, sh, nbx, v1, v4):
        """the chunk's blocks painted in raster order (a 4 x 4 block each: V1 one entry, V4 four entries for the quadrants)"""
        Y, U, V = self.Y, self.U, self.V
        mask = flag = 0
        for b in range(nbx * (sh // 4)):
            if t == 0x32:
                v4b = False
            else:
                if t == 0x31:
                    mask >>= 1
                    if not mask:
                        flag = struct.unpack_from('>I', body, p)[0]; p += 4; mask = 0x80000000
                    if not flag & mask: continue
                mask >>= 1
                if not mask:
                    flag = struct.unpack_from('>I', body, p)[0]; p += 4; mask = 0x80000000
                v4b = bool(flag & mask)
            y = y0 + (b // nbx) * 4; x = (b % nbx) * 4
            if v4b:
                a, bb, c, d = v4[body[p]], v4[body[p + 1]], v4[body[p + 2]], v4[body[p + 3]]; p += 4
                Y[y][x:x + 4] = (a[0], a[1], bb[0], bb[1]); Y[y + 1][x:x + 4] = (a[2], a[3], bb[2], bb[3])
                Y[y + 2][x:x + 4] = (c[0], c[1], d[0], d[1]); Y[y + 3][x:x + 4] = (c[2], c[3], d[2], d[3])
                u, h = y >> 1, x >> 1
                U[u][h:h + 2] = (a[4], bb[4]); U[u + 1][h:h + 2] = (c[4], d[4])
                V[u][h:h + 2] = (a[5], bb[5]); V[u + 1][h:h + 2] = (c[5], d[5])
            else:
                e = v1[body[p]]; p += 1
                r0 = (e[0], e[0], e[1], e[1]); r1 = (e[2], e[2], e[3], e[3])
                Y[y][x:x + 4] = r0; Y[y + 1][x:x + 4] = r0; Y[y + 2][x:x + 4] = r1; Y[y + 3][x:x + 4] = r1
                u, h = y >> 1, x >> 1
                U[u][h:h + 2] = (e[4], e[4]); U[u + 1][h:h + 2] = (e[4], e[4])
                V[u][h:h + 2] = (e[5], e[5]); V[u + 1][h:h + 2] = (e[5], e[5])

    def rgb_rows(self):
        """the frame as rows of (r, g, b) 0..255 triples (as cinepak.py's rgb: r = y + 2v, g = y - u/2 - v, b = y + 2u)"""
        out = []
        for y in range(self.h):
            Yr, Ur, Vr = self.Y[y], self.U[y >> 1], self.V[y >> 1]
            row = []
            for x in range(self.w):
                yy, u, v = Yr[x], Ur[x >> 1], Vr[x >> 1]
                r = yy + 2 * v; g = yy - (u >> 1) - v; b = yy + 2 * u
                row.append((0 if r < 0 else 255 if r > 255 else r, 0 if g < 0 else 255 if g > 255 else g,
                            0 if b < 0 else 255 if b > 255 else b))
            out.append(row)
        return out


def frames_at(film, wanted):
    """{n: rows of (r, g, b)} for the WANTED video frame numbers (the n-th video frame, from 0). Decoding starts at the nearest
    key frame at or before the frame needed (not at the film's start) and runs on through later wanted frames of the same stretch"""
    vid = film.video()
    out, d, pos, key = {}, None, 0, -1
    for n in sorted(set(wanted)):
        k = n
        while k > 0 and not vid[k][1]: k -= 1
        if d is None or k != key or n < pos:
            d, pos, key = Decoder(film.width, film.height), k, k
        while pos <= n:
            d.frame(film.frame(vid[pos][0])); pos += 1
        out[n] = d.rgb_rows()
    return out
