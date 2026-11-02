"""SF3's word-LZSS (1ST 0x06012FF8 on S3; tools/recolour/x8.py lzss decodes it).

Stream of 16-bit big-endian words: a control word, then 16 items, its bits from the top: 0 = a literal
word, 1 = a reference word v = (distance << 5) | (length - 2) copying `length` (2..33) words from
`distance` (1..2047) words back (overlapping copies allowed); a reference word 0 ends the stream.

compress(words) -> bytes (greedy); compress_optimal(words) -> bytes (the fewest items, slower);
decompress(data, off=0) -> (words, end offset)."""
import struct, collections

MAXLEN, MAXDIST = 33, 2047


def compress(words, depth=48):
    n = len(words); items = []; chains = collections.defaultdict(list); i = 0
    def add(p):
        if p + 1 < n: chains[(words[p], words[p + 1])].append(p)
    while i < n:
        bl, bd = 0, 0
        if i + 1 < n:
            for p in reversed(chains.get((words[i], words[i + 1]), [])[-depth:]):
                d = i - p
                if d > MAXDIST: break
                l = 2
                while l < MAXLEN and i + l < n and words[p + l] == words[i + l]: l += 1
                if l > bl: bl, bd = l, d
                if l == MAXLEN: break
        if bl >= 2:
            items.append((1, (bd << 5) | (bl - 2)))
            for k in range(bl): add(i + k)
            i += bl
        else:
            items.append((0, words[i])); add(i); i += 1
    items.append((1, 0))
    out = []
    for g in range(0, len(items), 16):
        grp = items[g:g + 16]
        out.append(sum(f << (15 - k) for k, (f, v) in enumerate(grp)))
        out += [v for f, v in grp]
    return struct.pack(f'>{len(out)}H', *out)


def compress_optimal(words, depth=256):
    """the fewest items: every item (a literal or a reference) is one word and one control bit, so the shortest
    parse, found backwards over each position's longest match (any shorter length at its distance works too), is
    the smallest stream (compress, greedy longest-first, is faster and its streams are what the builds expect; this one came
    within 0.14% of the disc's own on 150 S3 combat models, greedy 0.25%)"""
    n = len(words); chains = collections.defaultdict(list); best = [(0, 0)] * n
    for i in range(n):                                   # the longest match at each position, nearest first
        if i + 1 < n:
            key = (words[i], words[i + 1]); bl, bd = 0, 0
            for p in reversed(chains[key][-depth:]):
                d = i - p
                if d > MAXDIST: break
                l = 2
                while l < MAXLEN and i + l < n and words[p + l] == words[i + l]: l += 1
                if l > bl: bl, bd = l, d
                if l == MAXLEN: break
            best[i] = (bl, bd)
            chains[key].append(i)
    cost = [0] * (n + 1); step = [1] * n
    for i in range(n - 1, -1, -1):
        c, s = cost[i + 1] + 1, 1
        bl = best[i][0]
        for l in range(bl, 1, -1):
            if cost[i + l] + 1 < c: c, s = cost[i + l] + 1, l
        cost[i], step[i] = c, s
    items = []; i = 0
    while i < n:
        s = step[i]
        items.append((1, (best[i][1] << 5) | (s - 2)) if s > 1 else (0, words[i])); i += s
    items.append((1, 0))
    out = []
    for g in range(0, len(items), 16):
        grp = items[g:g + 16]
        out.append(sum(f << (15 - k) for k, (f, v) in enumerate(grp)))
        out += [v for f, v in grp]
    return struct.pack(f'>{len(out)}H', *out)


def decompress(d, off=0, maxw=0x200000):
    w = struct.unpack(f'>{(len(d) - off) // 2}H', d[off:off + ((len(d) - off) // 2) * 2])
    out = []; pos = 0
    while pos < len(w):
        ctl = w[pos]; pos += 1
        for k in range(16):
            if pos >= len(w): return out, off + 2 * pos
            v = w[pos]; pos += 1
            if ctl & (1 << (15 - k)):
                if v == 0: return out, off + 2 * pos
                ln = (v & 0x1F) + 2; p = len(out) - (v >> 5)
                for _ in range(ln): out.append(out[p]); p += 1
            else: out.append(v)
            if len(out) > maxw: return out, off + 2 * pos
    return out, off + 2 * pos
