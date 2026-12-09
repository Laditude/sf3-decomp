"""Build an S3-layout X5 bank for a ported S1/S2/PD scene bank (the recommended merge scheme).

    python -I x5port.py SRC_TAG SRC_X5 [-o OUT.BIN] [--start ID] [--template S3_X5] [--charmap MAP.json]
    python -I x5port.py SRC_TAG --all [--out DIR]          # every bank of the disc, size report

Result = S3's engine-shared messages (ids 0 .. family start, taken from an S3 bank of the same
family: 0x966 for field/town banks, 0x985 for battle banks) + the source bank's own dialogue,
moved as one block to --start (default: the S3 family start; empty strings pad any gap).
Prints the id shift (new id = old id + shift) that the scene converter must apply to the
scene's message-id literals (x5refs.py / x5refs.apply_shift).
--charmap remaps the character parameter of {0011}{P} codes (P = character id + 1):
JSON {"old id": new id, ...} with ids in hex or decimal.
"""
import argparse, collections, json, os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import x5lib

BATTLE_MARK = x5lib.text_to_codes('{0012} attacks')
S3_FAMILY = {'field': (0x966, 'X5SAMPLE.BIN'), 'battle': (0x985, 'X5BTL99.BIN')}


def disc_banks(tag):
    return {name: x5lib.X5(data, name) for name, idx, data in x5lib.iter_x5(tag)}


def families(banks):
    """-> (common_end, {bank: (kind, family_start)}) using per-id agreement between banks."""
    names = sorted(banks)
    n = max(len(banks[k].strings) for k in names)
    cls = [collections.Counter(tuple(banks[k].strings[i]) for k in names if i < len(banks[k].strings)) for i in range(n)]
    thr = max(4, len(names) // 10)
    dstart = {}
    for k in names:
        s = banks[k].strings; d = 0
        for i in range(len(s) - 1, -1, -1):
            if cls[i][tuple(s[i])] > thr:
                d = i + 1; break
        dstart[k] = d
    # outliers: special banks whose low ids disagree with the majority (own layout)
    low = min(0x600, min(len(banks[k].strings) for k in names))
    outl = {k for k in names
            if sum(1 for i in range(low) if cls[i][tuple(banks[k].strings[i])] * 2 < len(names)) > 32}
    big = [d for d, c in collections.Counter(dstart[k] for k in names if k not in outl).items()
           if c >= max(5, len(names) // 8)]
    common_end = min(big) if big else min(dstart.values())
    kinds = {k: 'battle' if any(x == BATTLE_MARK for x in banks[k].strings[common_end - 0x200:common_end + 0x200])
             else 'field' for k in names}
    bigkind = {d: collections.Counter(kinds[k] for k in names if dstart[k] == d).most_common(1)[0][0] for d in big}
    out = {}
    for k in names:
        if k in outl:
            out[k] = ('outlier', dstart[k], dstart[k]); continue
        # family start: largest start of a big family of the same kind that is <= the bank's own start
        cands = [d for d in big if d <= dstart[k] and bigkind[d] == kinds[k]]
        out[k] = (kinds[k], max(cands) if cands else dstart[k], dstart[k])
    return common_end, out


def remap_chars(codes, cmap):
    out = list(codes); i = 0
    while i < len(out):
        c = out[i]
        if c == 0x11 and i + 1 < len(out):
            p = out[i + 1] - 1
            if p in cmap:
                out[i + 1] = cmap[p] + 1
            i += 2; continue
        if c in x5lib.CTRL_PARAMS:
            i += 1 + x5lib.CTRL_PARAMS[c]; continue
        i += 1
    return out


def merge_kanji(strings, origins):
    """One kanji table for a bank made of strings from several X5 files (16 Nov 2026, docs/PD_STANDALONE.md 1c).
    A kanji code is 0x100 + n, n an index into the kanji table of the file the string comes from (TEXT_BANKS.md,
    Fonts), so strings of two files can't share one table as they are. origins[k]: the x5lib.X5 whose table string k's
    codes index (None: a string with no kanji). -> (the strings with every kanji code re-indexed, the merged table: the
    union of the glyphs used, in first-use order, one entry per distinct glyph). The parameter words of control codes
    (x5lib.CTRL_PARAMS) are left alone"""
    table, index, out = [], {}, []
    for k, s in enumerate(strings):
        s, o, i = list(s), origins[k], 0
        while i < len(s):
            c = s[i]
            if c in x5lib.CTRL_PARAMS:
                i += 1 + x5lib.CTRL_PARAMS[c]; continue
            if c >= 0x100:
                g = o.kanji_glyph(c - 0x100) if o is not None else b''
                if len(g) != x5lib.KANJI_GLYPH_SIZE:
                    raise ValueError(f'string {k:#x}: kanji code {c:#x} past its file\'s table ({getattr(o, "name", None)}): {s[:16]}')
                if g not in index: index[g] = len(table); table.append(g)
                s[i] = 0x100 + index[g]
            i += 1
        out.append(s)
    return out, b''.join(table)


def has_kanji(s):
    """whether a string holds a kanji code (0x100 and up; a control code's parameter words are not codes)"""
    i = 0
    while i < len(s):
        if s[i] in x5lib.CTRL_PARAMS: i += 1 + x5lib.CTRL_PARAMS[s[i]]; continue
        if s[i] >= 0x100: return True
        i += 1
    return False


def glyphs(s, x5):
    """a string as its glyphs: kanji codes as their 24-byte glyphs from x5's table, other codes as they are (the
    merge's check: a re-indexed string shows the same glyphs as its source)"""
    out, i = [], 0
    while i < len(s):
        c = s[i]
        if c in x5lib.CTRL_PARAMS:
            out += s[i:i + 1 + x5lib.CTRL_PARAMS[c]]; i += 1 + x5lib.CTRL_PARAMS[c]; continue
        out.append(x5.kanji_glyph(c - 0x100) if c >= 0x100 else c)
        i += 1
    return out


def port(src, src_start, kind, s3_template=None, start=None, cmap=None):
    fam_start, tname = S3_FAMILY[kind]
    if s3_template is None:
        s3_template = dict(x5lib.iter_x5('S3') and ((n, d) for n, i, d in x5lib.iter_x5('S3')))[tname]
    t = x5lib.X5(s3_template, tname)
    start = fam_start if start is None else start
    if start < fam_start:
        raise ValueError('start 0x%X is inside the S3 shared range (< 0x%X)' % (start, fam_start))
    dialogue = [list(s) for s in src.strings[src_start:]]
    if cmap:
        dialogue = [remap_chars(s, cmap) for s in dialogue]
    strings = [list(s) for s in t.strings[:fam_start]] + [[0]] * (start - fam_start) + dialogue
    data = x5lib.encode(strings, t.font_base, t.font_kanji, check=False)
    return data, start - src_start, len(dialogue)


if __name__ == '__main__':
    ap = argparse.ArgumentParser()
    ap.add_argument('tag'); ap.add_argument('x5', nargs='?')
    ap.add_argument('-o', '--output'); ap.add_argument('--start', type=lambda v: int(v, 0))
    ap.add_argument('--template'); ap.add_argument('--charmap'); ap.add_argument('--all', action='store_true')
    ap.add_argument('--out', default=x5lib.WORK)
    a = ap.parse_args()
    banks = disc_banks(a.tag)
    common_end, fam = families(banks)
    s3 = {n: d for n, i, d in x5lib.iter_x5('S3')}
    cmap = None
    if a.charmap:
        with open(a.charmap, encoding='utf-8') as f:
            cmap = {int(str(k), 0): int(str(v), 0) for k, v in json.load(f).items()}
    targets = sorted(banks) if a.all else [a.x5]
    rows = []
    for name in targets:
        kind, fstart, dstart = fam[name]
        if kind == 'outlier':
            print('%s %s: special bank with its own layout (not ported automatically)' % (a.tag, name))
            continue
        tmpl = open(a.template, 'rb').read() if a.template else s3[S3_FAMILY[kind][1]]
        data, shift, nd = port(banks[name], fstart, kind, tmpl, a.start, cmap)
        rows.append((name, kind, fstart, nd, len(banks[name].d), len(data), shift))
        if not a.all:
            out = a.output or os.path.join(a.out, 'port_%s_%s' % (a.tag, name))
            with open(out, 'wb') as f:
                f.write(data)
            print('%s %s: %s bank, dialogue 0x%X.. (%d msgs) -> ids 0x%X.., shift %+d (0x%X); %d bytes (%d free of 64 KB) -> %s' % (
                a.tag, name, kind, fstart, nd, fstart + shift, shift, shift, len(data), x5lib.X5_RAM_LIMIT - len(data), out))
    if a.all:
        p = os.path.join(a.out, 'port_sizes_%s.csv' % a.tag)
        with open(p, 'w', encoding='utf-8') as f:
            f.write('bank,family,src_dialogue_start,dialogue_msgs,src_size,ported_size,shift\n')
            for r in rows:
                f.write('%s,%s,%03X,%d,%d,%d,%d\n' % r)
        big = max(rows, key=lambda r: r[5])
        print('%s: %d banks ported (common shared end 0x%X; families %s); ported sizes %d..%d bytes, largest %s leaves %d bytes; shifts %s -> %s' % (
            a.tag, len(rows), common_end, dict(collections.Counter((r[1], '%X' % r[2]) for r in rows)),
            min(r[5] for r in rows), big[5], big[0], x5lib.X5_RAM_LIMIT - big[5],
            sorted({r[6] for r in rows}), p))
