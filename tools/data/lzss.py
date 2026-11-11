"""SF3's word-LZSS (the decoder is 1ST 0x06012FF8 on S3) for the data writers: decode, an encoder that writes the
same streams as SF3's own tools, and the "tail" note that makes every stream on the discs round-trip byte for byte.

Stream: 16-bit big-endian words. A control word, then 16 items, its bits from the top: 0 = a literal word, 1 = a
reference word v = (distance << 5) | (length - 2) copying `length` (2..33) words from `distance` words back
(overlapping copies allowed); the reference word 0 ends the stream.

The encoder (SF3's own tool's choices): greedy, the longest match, the nearest of equal length, distance at most 2015;
a source may start anywhere before the input's last 32 words, and among the last 32 words only where an earlier item
(literal or reference) began. (The original tool evidently indexes a position once its 33 words are read, and at the
end of the input only adds the positions it stops at.) The end rule was found on the icons (11 Nov 2026); with it the
encoder writes every stream tested byte for byte, without notes: all portrait streams (1,547), icons (1,393),
BTLENKEI entries (126), map chunk 5 (341), stage textures (176), model textures (docs/DATA_FORMATS.md §5).

A **tail note** stays as a safety net for a stream that would ever differ: '<position>:<item>,<item>,...', an item
being 'L' (a literal) or '<distance>.<length>'. encode(words, tail) runs the encoder up to the position and then
follows the note, checking every reference against the words; if the words changed (an edited picture), the note no
longer fits and is ignored, so an edited picture still gets a valid stream. tail_note(words, stream) works the note
out from a disc's stream ('' when the encoder already writes it)."""
import struct, collections

F, MAXD = 33, 2015


def decode(data, off=0, limit=0x100000):
    """-> (words, end offset in data)"""
    n = (len(data) - off) // 2
    w = struct.unpack_from(f'>{n}H', data, off)
    out = []; pos = 0
    while pos < n:
        ctl = w[pos]; pos += 1
        for k in range(16):
            if pos >= n: raise ValueError('stream runs past the data')
            v = w[pos]; pos += 1
            if ctl & (0x8000 >> k):
                if v == 0: return out, off + 2 * pos
                ln = (v & 0x1F) + 2; p = len(out) - (v >> 5)
                if p < 0: raise ValueError('reference before the start')
                for _ in range(ln): out.append(out[p]); p += 1
            else:
                out.append(v)
            if len(out) > limit: raise ValueError('stream too long')
    raise ValueError('no end mark')


def _pack(items):
    items = items + [(1, 0)]
    out = []
    for g in range(0, len(items), 16):
        grp = items[g:g + 16]
        out.append(sum(f << (15 - k) for k, (f, v) in enumerate(grp)))
        out += [v for f, v in grp]
    return struct.pack(f'>{len(out)}H', *out)


def _items(words, stop=None):
    """SF3's parse as items [(1, ref word) | (0, literal)], up to position `stop` (an item boundary) or the end.
    Sources: every position before the input's last 32 words (indexed by its first two words), and among the last 32
    only the positions where an earlier item began (`late`); all of those are nearer than the indexed ones."""
    n = len(words); items = []; i = 0
    idx = collections.defaultdict(list); added = 0; late = []
    while i < n and (stop is None or i < stop):
        lim = min(i, n - F + 1)
        while added < lim:
            if added + 1 < n: idx[(words[added], words[added + 1])].append(added)
            added += 1
        bl = bd = 0
        if i + 1 < n:
            maxl = min(F, n - i); w0, w1 = words[i], words[i + 1]; full = False
            for p in reversed(late):
                if words[p] != w0 or words[p + 1] != w1: continue
                l = 2
                while l < maxl and words[p + l] == words[i + l]: l += 1
                if l > bl: bl, bd = l, i - p
                if l == maxl: full = True; break
            if not full:
                for p in reversed(idx.get((w0, w1), ())):
                    d = i - p
                    if d > MAXD: break
                    l = 2
                    while l < maxl and words[p + l] == words[i + l]: l += 1
                    if l > bl: bl, bd = l, d
                    if l == maxl: break
        if i >= n - F + 1: late.append(i)
        if bl >= 2: items.append((1, bd << 5 | (bl - 2))); i += bl
        else: items.append((0, words[i])); i += 1
    return items, i


def parse(data, off=0):
    """a stream's items [(position, distance, length) | (position, None, 1)], its words, its end offset"""
    words, end = decode(data, off)
    n = (end - off) // 2
    w = struct.unpack_from(f'>{n}H', data, off)
    items = []; pos = 0; at = 0
    while True:
        ctl = w[pos]; pos += 1
        for k in range(16):
            v = w[pos]; pos += 1
            if ctl & (0x8000 >> k):
                if v == 0: return items, words, end
                items.append((at, v >> 5, (v & 0x1F) + 2)); at += (v & 0x1F) + 2
            else:
                items.append((at, None, 1)); at += 1


def encode(words, tail=''):
    words = list(words)
    if tail:
        start, _, rest = tail.partition(':')
        start = int(start)
        items, at = _items(words, start)
        if at == start:
            ok = True
            for tok in filter(None, rest.split(',')):
                if tok == 'L':
                    if at >= len(words): ok = False; break
                    items.append((0, words[at])); at += 1
                else:
                    d, l = (int(x) for x in tok.split('.'))
                    if not (1 <= d <= at and 2 <= l <= F and at + l <= len(words) and
                            all(words[at + k] == words[at - d + k] for k in range(l))):
                        ok = False; break
                    items.append((1, d << 5 | (l - 2))); at += l
            if ok and at == len(words): return _pack(items)
    return _pack(_items(words)[0])


def tail_note(words, data, off=0):
    """the note that makes encode(words, note) give data[off:...] exactly ('' when the encoder already does), or None
    when the stream's own parse differs before its last 2 x F words (not seen on the discs)"""
    disc_items, _, end = parse(data, off)
    if _pack(_items(words)[0]) == data[off:end]: return ''
    ours, _ = _items(words)
    pos = 0; k = min(len(disc_items), len(ours))
    for j, (a, b) in enumerate(zip(disc_items, ours)):
        mine = (b[1] >> 5, (b[1] & 0x1F) + 2) if b[0] else (None, 1)
        if (a[1], a[2]) != mine: k = j; break
        pos += a[2]
    if pos < len(words) - 2 * F: return None
    note = f'{pos}:' + ','.join('L' if d is None else f'{d}.{l}' for _, d, l in disc_items[k:])
    return note if encode(words, note) == data[off:end] else None
