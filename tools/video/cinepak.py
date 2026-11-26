"""Cinepak in Sega FILM files (26 Nov 2026; docs/BUILDER_GUIDE.md "Compact films"): a decoder and a compact re-encoder
written from the format as the discs' own films use it (checked against the player's decompiled codebook and vector
routines, decomp/s3/x009_p4.c), numpy only, no outside encoder.

The discs' films (tools/disc/films.py): a FILM header ('FILM', 'FDSC' with the codec 'cvid', the size, the audio format;
'STAB', the sample table: offset, length, time, duration, the time word's top bit set on a video frame that is not a key
frame, 0xFFFFFFFF on an audio chunk), then the samples. A video frame is a 12-byte header (flags 0 key / 1 inter, 24-bit
length, width, height, strips, 2 zero bytes) and strips of 112 lines (id 0x1000 key / 0x1100 inter, size, y1, x1, y2, x2),
each holding chunks (type byte, 24-bit size): 0x20-0x23 codebooks (0x20 V4 full, 0x21 V4 update, 0x22 V1 full, 0x23 V1
update: entries of 4 luma bytes and a signed u and v), 0x30-0x32 the blocks (0x30 key: a flag bit per 4x4 block, 1 = four
V4 indices, 0 = one V1 index; 0x31 inter: a bit for coded, a bit for V4; 0x32 V1 only). The disc's encoder used V4 for
every block; this one uses V1 and V4 and skips, so a film gets smaller with the same container, frame count, frame times,
audio chunks and strip layout (the player decodes it unchanged).

    python -I tools/video/cinepak.py compact IN.CPK OUT.CPK [--lam N] [--key N]     re-encode one film (or several joined)
    python -I tools/video/cinepak.py png FILM.CPK FRAME OUT.png                      a frame decoded, for a look
"""
import os, sys, struct
import numpy as np

SECTOR = 2048
STRIP_H = 112


# ---------------------------------------------------------------------------------------------------------------
# the FILM container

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


# ---------------------------------------------------------------------------------------------------------------
# decoding (to planes: Y (H, W) and U, V (H/2, W/2) as the codebooks hold them)

def _book(b, n=256):
    """an empty codebook: (n, 6) int16"""
    return np.zeros((n, 6), np.int16)


def _read_book(chunk, cur):
    """apply a codebook chunk (type byte, size) to the codebook array CUR (a copy is returned)"""
    t = chunk[0]; body = chunk[4:]
    cb = cur.copy()
    if t in (0x20, 0x22):
        n = len(body) // 6
        a = np.frombuffer(body[:n * 6], np.uint8).reshape(n, 6).astype(np.int16)
        a[:, 4:] = np.frombuffer(body[:n * 6], np.uint8).reshape(n, 6)[:, 4:].astype(np.int8).astype(np.int16)
        cb[:n] = a
    else:
        p, k = 0, 0
        while p + 4 <= len(body):
            mask = struct.unpack_from('>I', body, p)[0]; p += 4
            for bit in range(32):
                if mask & (0x80000000 >> bit):
                    if p + 6 > len(body): break
                    e = np.frombuffer(body[p:p + 6], np.uint8).astype(np.int16)
                    e[4:] = np.frombuffer(body[p + 4:p + 6], np.int8).astype(np.int16)
                    if k + bit < len(cb): cb[k + bit] = e
                    p += 6
            k += 32
    return cb


def _parse_blocks(t, body, nblocks):
    """-> (coded index list, kinds, indices): for chunk type T the blocks in raster order: kind 0 skip, 1 V1, 2 V4"""
    kind = np.zeros(nblocks, np.uint8); idx = np.zeros((nblocks, 4), np.uint8)
    p, mask, flag = 0, 0, 0
    for b in range(nblocks):
        if t == 0x32:
            kind[b] = 1; idx[b, 0] = body[p]; p += 1; continue
        if t == 0x31:
            mask >>= 1
            if not mask:
                flag = struct.unpack_from('>I', body, p)[0]; p += 4; mask = 0x80000000
            if not flag & mask: continue
        mask >>= 1
        if not mask:
            flag = struct.unpack_from('>I', body, p)[0]; p += 4; mask = 0x80000000
        if flag & mask:
            kind[b] = 2; idx[b] = np.frombuffer(body[p:p + 4], np.uint8); p += 4
        else:
            kind[b] = 1; idx[b, 0] = body[p]; p += 1
    return kind, idx


def _blocks_view(plane, bh, bw):
    """plane (H, W) as (H/bh, W/bw, bh, bw), a view"""
    h, w = plane.shape
    return plane.reshape(h // bh, bh, w // bw, bw).transpose(0, 2, 1, 3)


def paint(Y, U, V, kind, idx, v1, v4, nbx):
    """paint the coded blocks (kind 1 / 2, in raster order of a strip of Y's size) into the planes"""
    Yb, Ub, Vb = _blocks_view(Y, 4, 4), _blocks_view(U, 2, 2), _blocks_view(V, 2, 2)
    sel = np.nonzero(kind == 1)[0]
    if len(sel):
        by, bx = sel // nbx, sel % nbx
        e = v1[idx[sel, 0]]                                       # (n, 6)
        yy = np.repeat(np.repeat(e[:, :4].reshape(-1, 2, 2), 2, 1), 2, 2)
        Yb[by, bx] = yy
        Ub[by, bx] = e[:, 4][:, None, None]; Vb[by, bx] = e[:, 5][:, None, None]
    sel = np.nonzero(kind == 2)[0]
    if len(sel):
        by, bx = sel // nbx, sel % nbx
        for q in range(4):
            e = v4[idx[sel, q]]; qy, qx = q // 2, q % 2
            Yb[by, bx, 2 * qy:2 * qy + 2, 2 * qx:2 * qx + 2] = e[:, :4].reshape(-1, 2, 2)
            Ub[by, bx, qy, qx] = e[:, 4]; Vb[by, bx, qy, qx] = e[:, 5]


class Decoder:
    """decodes a clip's frames in order: .Y .U .V are the planes after the last frame"""
    def __init__(self, w, h):
        self.w, self.h = w, h
        self.Y = np.zeros((h, w), np.int16); self.U = np.zeros((h // 2, w // 2), np.int16); self.V = self.U.copy()
        self.books = {}                                            # strip number -> (v1, v4)

    def frame(self, f):
        flags = f[0]; ns = struct.unpack_from('>H', f, 8)[0]
        p, y0 = 12, 0
        for s in range(ns):
            sid, sz, y1, x1, y2, x2 = struct.unpack_from('>HHHHHH', f, p)
            sh, w = y2 - y1, x2 - x1
            if s > 0 and not flags & 1: v1, v4 = self.books[s - 1]
            else: v1, v4 = self.books.get(s, (_book(0), _book(0)))
            q, end = p + 12, p + sz
            while q < end:
                t = f[q]; cs = int.from_bytes(f[q + 1:q + 4], 'big')
                body = f[q:q + cs]
                if t in (0x20, 0x21): v4 = _read_book(body, v4)
                elif t in (0x22, 0x23): v1 = _read_book(body, v1)
                elif t in (0x30, 0x31, 0x32):
                    nbx = w // 4; nb = nbx * (sh // 4)
                    kind, idx = _parse_blocks(t, body[4:], nb)
                    paint(self.Y[y0:y0 + sh], self.U[y0 // 2:(y0 + sh) // 2], self.V[y0 // 2:(y0 + sh) // 2],
                          kind, idx, v1, v4, nbx)
                q += cs
            self.books[s] = (v1, v4)
            y0 += sh; p += sz

    def rgb(self):
        Y = self.Y.astype(np.int32)
        U = np.repeat(np.repeat(self.U, 2, 0), 2, 1).astype(np.int32); V = np.repeat(np.repeat(self.V, 2, 0), 2, 1).astype(np.int32)
        r = Y + 2 * V; g = Y - (U >> 1) - V; b = Y + 2 * U
        return np.clip(np.stack([r, g, b], -1), 0, 255).astype(np.uint8)


# ---------------------------------------------------------------------------------------------------------------
# encoding

WC = 0.5                    # a chroma error's weight beside a luma error (per pixel the cell covers)


def _kmeans(X, k, iters, rng, W=None):
    """k centroids for the rows of X (n, d), weights W (d,): Lloyd's, empty clusters re-seeded at the worst-fit row"""
    n = len(X)
    Xw = X * (np.sqrt(W) if W is not None else 1.0)
    if n <= k:
        C = np.zeros((k, X.shape[1])); C[:n] = X; C[n:] = X[rng.integers(0, n, k - n)] if n else 0
        return C
    C = Xw[rng.choice(n, k, replace=False)].copy()
    x2 = (Xw * Xw).sum(1)
    for _ in range(iters):
        D = x2[:, None] - 2 * Xw @ C.T + (C * C).sum(1)[None, :]
        a = D.argmin(1)
        cnt = np.bincount(a, minlength=k)
        S = np.zeros_like(C)
        np.add.at(S, a, Xw)
        ok = cnt > 0
        C[ok] = S[ok] / cnt[ok][:, None]
        if (~ok).any():
            worst = np.argsort(D[np.arange(n), a])[::-1][:int((~ok).sum())]
            C[~ok] = Xw[worst]
    return C / (np.sqrt(W) if W is not None else 1.0)


def _quant(C):
    """codebook rows (n, 6) -> int16 entries as the file holds them (luma 0..255, chroma -128..127)"""
    o = np.rint(C).astype(np.int16)
    o[:, :4] = np.clip(o[:, :4], 0, 255); o[:, 4:] = np.clip(o[:, 4:], -128, 127)
    return o


def _nearest(X, C, W):
    """index of the nearest row of C for each row of X (weighted)"""
    s = np.sqrt(W)
    A, B = X * s, C * s
    D = (A * A).sum(1)[:, None] - 2 * A @ B.T + (B * B).sum(1)[None, :]
    return D.argmin(1).astype(np.uint8)


W1 = np.array([4, 4, 4, 4, 16 * WC, 16 * WC], float)   # a V1 entry: each luma value covers 4 pixels, the chroma 16
W4 = np.array([1, 1, 1, 1, 4 * WC, 4 * WC], float)     # a V4 entry (a 2x2 quadrant): each luma 1 pixel, the chroma 4


def _feat1(Yb, Ub, Vb):
    """V1 features (n, 6) of blocks: Yb (n, 4, 4), Ub, Vb (n, 2, 2)"""
    y = Yb.reshape(-1, 2, 2, 2, 2).mean((2, 4)).reshape(-1, 4)
    return np.concatenate([y, Ub.mean((1, 2))[:, None], Vb.mean((1, 2))[:, None]], 1)


def _feat4(Yb, Ub, Vb):
    """V4 features (n, 4 quadrants, 6)"""
    n = len(Yb)
    y = Yb.reshape(n, 2, 2, 2, 2).transpose(0, 1, 3, 2, 4).reshape(n, 4, 4)      # quadrant, pixel (row-major)
    return np.concatenate([y, Ub.reshape(n, 4, 1), Vb.reshape(n, 4, 1)], 2)


def _recon(kind, idx, v1, v4, prev):
    """the blocks as decoded: prev (nb, 4x4 luma, 2x2 u, 2x2 v) for skips; -> (Yb, Ub, Vb)"""
    Yb, Ub, Vb = [a.copy() for a in prev]
    n = len(kind)
    s = np.nonzero(kind == 1)[0]
    if len(s):
        e = v1[idx[s, 0]]
        Yb[s] = np.repeat(np.repeat(e[:, :4].reshape(-1, 2, 2), 2, 1), 2, 2)
        Ub[s] = e[:, 4][:, None, None]; Vb[s] = e[:, 5][:, None, None]
    s = np.nonzero(kind == 2)[0]
    if len(s):
        for q in range(4):
            e = v4[idx[s, q]]; qy, qx = q // 2, q % 2
            Yb[s, 2 * qy:2 * qy + 2, 2 * qx:2 * qx + 2] = e[:, :4].reshape(-1, 2, 2)
            Ub[s, qy, qx] = e[:, 4]; Vb[s, qy, qx] = e[:, 5]
    return Yb, Ub, Vb


def _err(src, rec):
    """weighted squared error per block between two (Yb, Ub, Vb)"""
    return ((src[0] - rec[0]).astype(np.float64) ** 2).sum((1, 2)) + 4 * WC * (
        ((src[1] - rec[1]).astype(np.float64) ** 2).sum((1, 2)) + ((src[2] - rec[2]).astype(np.float64) ** 2).sum((1, 2)))


def _to_blocks(Y, U, V):
    return (np.ascontiguousarray(_blocks_view(Y, 4, 4)).reshape(-1, 4, 4),
            np.ascontiguousarray(_blocks_view(U, 2, 2)).reshape(-1, 2, 2),
            np.ascontiguousarray(_blocks_view(V, 2, 2)).reshape(-1, 2, 2))


def _book_chunk(t, C):
    b = np.empty((len(C), 6), np.uint8)
    b[:, :4] = C[:, :4]; b[:, 4:] = C[:, 4:].astype(np.int8).view(np.uint8)
    body = b.tobytes()
    return bytes([t]) + (4 + len(body)).to_bytes(3, 'big') + body


def _vec_chunk(t, kind, idx):
    """the 0x30 / 0x31 chunk for the blocks (kind 0 skip, 1 V1, 2 V4); mask words go in front of the data they cover"""
    out = bytearray(); mask, bits, pos = 0, 0, None
    def put_bit(v):
        nonlocal mask, bits, pos
        if bits == 0:
            pos = len(out); out.extend(b'\0\0\0\0'); mask = 0
        mask = (mask << 1) | v; bits += 1
        if bits == 32:
            out[pos:pos + 4] = struct.pack('>I', mask); bits = 0
    for k, ix in zip(kind.tolist(), idx.tolist()):
        if t == 0x31:
            put_bit(0 if k == 0 else 1)
            if k == 0: continue
        put_bit(1 if k == 2 else 0)
        if k == 2: out.extend(bytes(ix))
        else: out.append(ix[0])
    if bits:
        out[pos:pos + 4] = struct.pack('>I', (mask << (32 - bits)) & 0xFFFFFFFF)
    out.extend(bytes(-len(out) % 4))                            # chunks start on 4-byte boundaries: the SH-2 player reads their headers as halfwords
    return bytes([t]) + (4 + len(out)).to_bytes(3, 'big') + bytes(out)


class Params:
    def __init__(self, lam=14.0, key=30, n1=128, n4=192, change=0.45, iters=6, v1=True, skip=True, share=False, v1book=None, n1full=False):
        self.lam, self.key, self.n1, self.n4, self.change, self.iters = lam, key, n1, n4, change, iters
        self.v1book = v1 if v1book is None else v1book; self.n1full = n1full
        self.v1, self.skip, self.share = v1, skip, share      # (test switches: V1 blocks, skipped blocks, strip 2 inheriting strip 1's books in a key frame)


def _choose(e_skip, e1, e4, lam, allow_skip, allow_v1=True):
    """per block the cheapest of skip / V1 / V4 by error + lam * bits -> kind array"""
    J = np.stack([e_skip + lam * 1 if allow_skip else np.full_like(e1, 1e18), e1 + lam * (2 + 8), e4 + lam * (2 + 32)], 1)
    if not allow_v1: J[:, 1] = 1e18
    return J.argmin(1).astype(np.uint8)


class Encoder:
    """encodes decoded planes frame by frame; .rec is the decoder's picture after each frame (planes as a Decoder holds them)"""
    def __init__(self, w, h, par):
        self.w, self.h, self.par = w, h, par
        self.dec = Decoder(w, h)
        self.rng = np.random.default_rng(12345)
        self.books = {}
        self.since = 0

    def _strips(self):
        h = self.h
        return [(y, min(STRIP_H, h - y)) for y in range(0, h, STRIP_H)]

    def _strip_src(self, src, y, sh):
        Y, U, V = src
        return Y[y:y + sh], U[y // 2:(y + sh) // 2], V[y // 2:(y + sh) // 2]

    def encode(self, src, force_key=False):
        """src (Y, U, V) planes -> (frame bytes, is_key)"""
        par = self.par
        key = force_key or self.since >= par.key or self.since == -1 or not self.books
        if not key:
            fr = self._inter(src)
            if fr is not None:
                self.since += 1
                return fr, False
        self.since = 1
        return self._key(src), True

    def _blockify(self, src, y, sh):
        return _to_blocks(*self._strip_src(src, y, sh))

    def _key(self, src):
        par, strips = self.par, []
        books = {}
        for s, (y, sh) in enumerate(self._strips()):
            sb = self._blockify(src, y, sh)
            f1 = _feat1(*sb); f4 = _feat4(*sb)
            n = len(f1)
            if par.share and s > 0:
                c1, c4 = books[0]                                      # as the discs' encoder: strip 2 uses strip 1's books
                i1 = _nearest(f1, c1.astype(float), W1)
            else:
                c1 = _quant(_kmeans(f1, 256 if par.n1full else par.n1, par.iters, self.rng, W1))
                i1 = _nearest(f1, c1, W1)
            # V4 trains on the blocks the V1 book fits worst
            e1 = ((f1 - c1[i1]) ** 2 * W1).sum(1)
            worst = np.argsort(e1)[::-1][:max(1, int(n * 0.55))]
            if not (par.share and s > 0):
                c4 = _quant(_kmeans(f4[worst].reshape(-1, 6), par.n4, par.iters, self.rng, W4))
            i4 = _nearest(f4.reshape(-1, 6), c4.astype(float), W4).reshape(n, 4)
            prev = tuple(np.zeros_like(a) for a in sb)
            r1 = _recon(np.ones(n, np.uint8), np.stack([i1, i1, i1, i1], 1), c1, c4, prev)
            r4 = _recon(np.full(n, 2, np.uint8), i4, c1, c4, prev)
            kind = _choose(np.zeros(n), _err(sb, r1), _err(sb, r4), par.lam, False, par.v1)
            idx = np.zeros((n, 4), np.uint8); idx[:, 0] = i1; idx[kind == 2] = i4[kind == 2]
            kind = np.where(kind == 0, 1, kind).astype(np.uint8)       # (no skips in a key frame: _choose gave V1 for 0)
            empty = lambda t: bytes([t, 0, 0, 4])
            b4 = empty(0x21) if par.share and s > 0 else _book_chunk(0x20, c4)
            b1 = empty(0x23) if par.share and s > 0 else (_book_chunk(0x22, c1) if par.v1book else empty(0x22))
            chunks = b4 + b1 + _vec_chunk(0x30, kind, idx)
            books[s] = (c1.astype(np.int16), c4.astype(np.int16))
            strips.append(struct.pack('>HHHHHH', 0x1100 if par.share and s > 0 else 0x1000, 12 + len(chunks), 0, 0, sh, self.w) + chunks)
        self.books = books
        fr = self._wrap(0, strips)
        self.dec.frame(fr)                                             # the picture the player will show
        return fr

    def _inter(self, src):
        par, strips = self.par, []
        keep = (self.dec.Y.copy(), self.dec.U.copy(), self.dec.V.copy())
        coded, total = 0, 0
        for s, (y, sh) in enumerate(self._strips()):
            sb = self._blockify(src, y, sh)
            pb = _to_blocks(*self._strip_src(keep, y, sh))
            c1, c4 = self.books[s]
            n = len(sb[0])
            es = _err(sb, pb)
            kind = np.zeros(n, np.uint8); idx = np.zeros((n, 4), np.uint8)
            cand = np.nonzero(es > 9 * par.lam)[0]                     # below that a skip beats any coded block
            if len(cand):
                sc = tuple(a[cand] for a in sb); pc = tuple(a[cand] for a in pb); m = len(cand)
                f1 = _feat1(*sc); f4 = _feat4(*sc)
                i1 = _nearest(f1, c1.astype(float), W1)
                i4 = _nearest(f4.reshape(-1, 6), c4.astype(float), W4).reshape(m, 4)
                r1 = _recon(np.ones(m, np.uint8), np.stack([i1, i1, i1, i1], 1), c1, c4, pc)
                r4 = _recon(np.full(m, 2, np.uint8), i4, c1, c4, pc)
                kc = _choose(es[cand], _err(sc, r1), _err(sc, r4), par.lam, par.skip, par.v1)
                ic = np.zeros((m, 4), np.uint8); ic[:, 0] = i1; ic[kc == 2] = i4[kc == 2]
                kind[cand] = kc; idx[cand] = ic
            coded += int((kind != 0).sum()); total += n
            chunks = bytes([0x21]) + (4).to_bytes(3, 'big') + bytes([0x23]) + (4).to_bytes(3, 'big') + _vec_chunk(0x31, kind, idx)
            strips.append(struct.pack('>HHHHHH', 0x1100, 12 + len(chunks), 0, 0, sh, self.w) + chunks)
        if coded > par.change * total:
            return None                                                # a scene change: a key frame instead
        fr = self._wrap(1, strips)
        self.dec.frame(fr)
        return fr

    def _wrap(self, flags, strips):
        data = b''.join(strips)
        tot = 12 + len(data)
        return bytes([flags]) + (tot - 8).to_bytes(3, 'big') + struct.pack('>HHH', self.w, self.h, len(strips)) + b'\0\0' + data


def compact_clip(film, par=None, log=None):
    """a Film re-encoded: the same samples, the video frames smaller -> bytes of the new FILM file (not sector padded)"""
    par = par or Params()
    dec = Decoder(film.width, film.height); enc = Encoder(film.width, film.height, par)
    frames = {}
    for i, s in enumerate(film.samples):
        if not film.is_video(s): continue
        dec.frame(film.frame(i))
        fr, key = enc.encode((dec.Y, dec.U, dec.V), force_key=not frames)
        frames[i] = (fr, key)
        if log and len(frames) % 300 == 0: log(f'  frame {len(frames)}')
    return film.pack(frames)


def psnr_clip(film, out_film, every=15):
    """mean PSNR (dB, luma) of the new clip against the old one, every EVERY-th video frame"""
    a, b = Decoder(film.width, film.height), Decoder(film.width, film.height)
    vals, n = [], 0
    for i, s in enumerate(film.samples):
        if not film.is_video(s): continue
        a.frame(film.frame(i)); b.frame(out_film.frame(i)); n += 1
        if n % every == 0:
            m = ((a.Y.astype(float) - b.Y) ** 2).mean()
            vals.append(99.0 if m == 0 else 10 * np.log10(255 ** 2 / m))
    return sum(vals) / max(1, len(vals))


def compact_file(raw, par=None, log=None, workers=1):
    """a whole film file (one clip, or the ending's clips joined on sector boundaries) re-encoded:
    -> (bytes, [sector offset of each clip])"""
    clips = split_clips(raw)
    outs = []
    if workers > 1 and len(clips) > 1:
        import multiprocessing as mp
        with mp.Pool(min(workers, len(clips))) as pool:
            outs = pool.starmap(_job, [(raw[o * SECTOR:o * SECTOR + f.size()], par) for o, f in clips])
    else:
        for k, (o, f) in enumerate(clips):
            if log: log(f'clip {k + 1}/{len(clips)}')
            outs.append(compact_clip(f, par, log))
    out, offs = bytearray(), []
    for b in outs:
        offs.append(len(out) // SECTOR); out += b + bytes(-len(b) % SECTOR)
    return bytes(out), offs


def _job(raw, par):
    return compact_clip(Film(raw), par)


def main():
    import argparse
    ap = argparse.ArgumentParser()
    ap.add_argument('cmd', choices=['compact', 'png'])
    ap.add_argument('a'); ap.add_argument('b'); ap.add_argument('c', nargs='?')
    ap.add_argument('--lam', type=float, default=14.0); ap.add_argument('--key', type=int, default=30)
    ap.add_argument('--workers', type=int, default=1)
    a = ap.parse_args()
    if a.cmd == 'png':
        from PIL import Image
        raw = open(a.a, 'rb').read(); f = split_clips(raw)[0][1]
        d = Decoder(f.width, f.height); want = int(a.b); n = 0
        for i, s in enumerate(f.samples):
            if not f.is_video(s): continue
            d.frame(f.frame(i))
            if n == want: break
            n += 1
        Image.fromarray(d.rgb()).save(a.c); return
    raw = open(a.a, 'rb').read()
    out, offs = compact_file(raw, Params(lam=a.lam, key=a.key), log=print, workers=a.workers)
    open(a.b, 'wb').write(out)
    print(f'{len(raw):,} -> {len(out):,} bytes ({100 * len(out) / len(raw):.0f}%), clips at sectors {offs}')


if __name__ == '__main__':
    main()
