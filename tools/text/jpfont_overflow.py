"""How many translated lines the Japanese English font would overflow their windows (jf1, 10 Dec 2026; the owner's JF1 A: "lines about 6%
longer, which still needs a check against the windows").

    python -I tools/text/jpfont_overflow.py --text <Work/text> --jp-bank <a Japanese X5 bank> --out <folder> [--scenarios S1 S2 S3 PD]

Reads the translation's text banks (<Work/text>/<S1|S2|S3|PD>/raw/X5*.BIN: the player's own, never copied into the repository), makes the
font block from a Japanese bank with tools/builder/jpfont.py, and lays every line out twice with the widths the engine reads (the first u16 of
each glyph of the bank's font): in the translation's font and in the new one. Writes OUT/overflow.json (every measured line, with its ids)
and prints the counts. NOTHING is changed: the text is only read.

The window a line shows in (what the engine does, decomp/s3/x003.c):
  message  x003_msg_window (export 14) sizes the window to the widest line of a part (x003_measure: parts end at codes 1, 2 and 30, lines at
           code 3; a character adds its font width, +1 in the bold style): width = widest line + 1. The window is kept on screen:
           cx + hw > 312 pulls it left and cx - hw <= 7 pushes it right, so only a window wider than 304 px runs off the screen. LIMIT 304
           (a line overflows when widest + 1 > 304). This is the case for the dialogue, the field and battle messages, the descriptions and
           the system messages: every id shown through that export.
  names    the tables the menus draw in windows of fixed size (character, class, location, spell, item, monster, special and weapon type
           names): the code lays the boxes out for the translation's own names, so the limit is the widest name of the table in the
           translation's font (an ESTIMATE: the boxes' real sizes are in each menu's code; a name wider than the widest original is where
           a box sized for the original could be too narrow).
  labels   the menu, status and save screens' words (ids below the character names): fixed positions in fixed windows; counted only
           as informational (grown by 4 px or more); the 304 limit applies if the id is also shown as a message.
--item-text MODE (11 Dec 2026, jf2): the item descriptions are measured AFTER the build's item rewording (tools/text/item_text.py describe,
the Weapon Rank option's "descriptions" setting, OPT_WEAPON_TEXT: Crit, Cntr, Atk, element icons 16 px wide, "Cursed" removed and the item's
name coloured purple with mode 2, the default): the same rule, with the item description and name ids of each scenario's own table.
The weapon rank text (" (A/B)", added by x003_expand only for weapons) is not in this number. 0 (the default of this tool) = the unreworded text.
--widen (developer only): variant (c), the advance widened where the Japanese ink would touch the next glyph; the build's font is variant
(e), the English advances exactly (the owner's JF3 1A), which is this tool's default now.
Arguments the text names at run time are put in as a typical one (the median name of the table, a 3-digit number) and as the widest of the
table (the worst case), both drawn in the font being measured; {0011}{P} (the character P-1) is exact.
"""
import argparse, glob, json, os, struct, sys, collections

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'builder'))
import x5lib, jpfont, item_text

LIMIT = 304                                    # the screen clamp of x003_msg_window: a window wider than this runs off the screen
# class boundaries by scenario (docs/TEXT_BANKS.md section 4; S1's location start and PD's are approximate there)
CLASSES = {
    'S3': [(0, 'labels'), (0x13A, 'character names'), (0x176, 'support text'), (0x19F, 'class names'), (0x20A, 'location names'),
           (0x2B3, 'debug names'), (0x35C, 'spell descriptions'), (0x3A6, 'item descriptions'), (0x4D2, 'spell names'), (0x51C, 'item names'),
           (0x648, 'monster names'), (0x71B, 'special names'), (0x81B, 'weapon type names'), (0x89D, 'messages')],
    'S2': [(0, 'labels'), (0x13A, 'character names'), (0x176, 'support text'), (0x19F, 'class names'), (0x1E8, 'location names'),
           (0x291, 'debug names'), (0x381, 'spell descriptions'), (0x3BE, 'item descriptions'), (0x4BE, 'spell names'), (0x4FB, 'item names'),
           (0x5FB, 'monster names'), (0x6B9, 'special names'), (0x782, 'weapon type names'), (0x804, 'messages')],
    'PD': [(0, 'labels'), (0x13A, 'character names'), (0x176, 'support text'), (0x19F, 'class names'), (0x20B, 'location names'),
           (0x247, 'spell descriptions'), (0x294, 'item descriptions'), (0x3C0, 'spell names'), (0x40D, 'item names'),
           (0x539, 'monster names'), (0x60C, 'special names'), (0x70C, 'weapon type names'), (0x78E, 'messages')],
    'S1': [(0, 'labels'), (0x137, 'character names'), (0x173, 'support text'), (0x19C, 'class names'), (0x1E2, 'spell descriptions'),
           (0x216, 'item descriptions'), (0x316, 'spell names'), (0x34A, 'item names'), (0x44A, 'monster names'), (0x4D7, 'special names'),
           (0x593, 'location names'), (0x6ED, 'weapon type names'), (0x770, 'messages')],
}
NAME_CLASSES = ('character names', 'class names', 'location names', 'spell names', 'item names', 'monster names', 'special names', 'weapon type names')
ARG = {0x12: 'character names', 0x13: 'class names', 0x14: 'item names', 0x15: 'spell names', 0x17: 'location names', 0x18: 'special names',
       0x19: 'support text'}


def klass(tag, i, dstart):
    if dstart is not None and i >= dstart:
        return 'dialogue'
    c = 'labels'
    for s, n in CLASSES[tag]:
        if i >= s:
            c = n
    return c


def adv(font):
    return [struct.unpack('>H', font[(c - 0x20) * 26:(c - 0x20) * 26 + 2])[0] for c in range(0x20, 0x100)]


def plain(codes, w):
    """a name's width: its printable codes' advances"""
    t = 0
    for c in codes:
        if c == 0:
            break
        if 0x20 <= c < 0x100:
            t += w[c - 0x20]
    return t


def reword(strings, tag, mode):
    """the build's item rewording (item_text.describe / the purple name) on a bank's strings, at this scenario's own ids"""
    bounds = CLASSES[tag]
    ids = {n: s for s, n in bounds}
    d0, n0 = ids['item descriptions'], ids['item names']
    count = min(item_text.ITEMS, n0 - d0)
    out = [list(s) for s in strings]
    for item in range(count):
        k = d0 + item
        if k >= len(out): break
        old = x5lib.codes_to_text(out[k])
        new, cursed = item_text.describe(old, mode, True)
        if new != old: out[k] = x5lib.text_to_codes(new)
        if cursed and mode == 2 and n0 + item < len(out):
            name = x5lib.codes_to_text(out[n0 + item])
            out[n0 + item] = x5lib.text_to_codes('{0008}{%04X}%s{0008}{FFFF}' % (item_text.COLOUR_PURPLE + 1, name))
    return out


class Bank:
    def __init__(self, path, tag, item_mode=0):
        d = open(path, 'rb').read()
        self.name = os.path.basename(path)
        self.x = x5lib.X5(d, self.name)
        self.font = self.x.font_base
        self.strings = reword(self.x.strings, tag, item_mode) if item_mode else self.x.strings
        self.tag = tag


def tables(strings, tag, w):
    """{class: [widths]} of the name tables in this font, for the typical (median) and worst (widest) argument"""
    out = {}
    bounds = CLASSES[tag]
    for k, (s, n) in enumerate(bounds):
        e = bounds[k + 1][0] if k + 1 < len(bounds) else len(strings)
        if n in NAME_CLASSES or n == 'support text':
            ws = [plain(strings[i], w) for i in range(s, min(e, len(strings))) if strings[i] and plain(strings[i], w)]
            if n == 'support text': ws = [x for x in ws if x < 100]
            out[n] = ws
    typ = {n: sorted(v)[len(v) // 2] if v else 0 for n, v in out.items()}
    worst = {n: max(v) if v else 0 for n, v in out.items()}
    return typ, worst


def layout(codes, w, tag, strings, args, digits):
    """-> list of parts, each a list of line widths (x003_measure: a part ends at codes 1, 2, 30; a line at code 3)"""
    parts, lines, cur = [], [], 0
    i, n = 0, len(codes)
    cb = [s for s, nm in CLASSES[tag] if nm == 'character names'][0]
    while i < n:
        c = codes[i]
        i += 1
        if c == 0:
            break
        if c in (1, 2, 30):
            lines.append(cur)
            parts.append(lines)
            lines, cur = [], 0
            continue
        if c == 3:
            lines.append(cur)
            cur = 0
            continue
        if c in x5lib.CTRL_PARAMS and c < 0x10 or c == 0x1C:
            i += x5lib.CTRL_PARAMS[c]
            continue
        if c == 0x11:                                           # {0011}{P}: the name of character P-1 (exact)
            p = codes[i] - 1 if i < n else 0
            i += 1
            j = cb + p
            cur += plain(strings[j], w) if 0 <= j < len(strings) else args.get('character names', 0)
            continue
        if c == 0x10:
            cur += plain(strings[cb], w)
            continue
        if c in ARG:
            cur += args.get(ARG[c], 0)
            continue
        if c in (0x16, 0x1A):
            cur += digits
            continue
        if 0x20 <= c < 0x100:
            cur += w[c - 0x20]
        elif item_text.ICON_CODE0 <= c < item_text.ICON_CODE0 + 9:            # an element icon (--item-text): 16 px wide
            cur += 16
    if cur or lines:
        lines.append(cur)
    if lines:
        parts.append(lines)
    return parts


def run(text, jpbank, tags, out, widen=False, item_mode=0):
    jp = jpfont.jp_block_from_x5(open(jpbank, 'rb').read())
    res = {}
    for tag in tags:
        files = sorted(glob.glob(os.path.join(text, tag, 'raw', '*.BIN')))
        rd = json.load(open(os.path.join(text, 'ranges_%s.json' % tag)))
        dstart = {k: int(v, 16) for k, v in rd['dialogue_start'].items()}
        banks = []
        for f in files:
            try:
                banks.append(Bank(f, tag, item_mode))
            except Exception as ex:                      # (an outlier layout)
                print('skipped', f, ex)
        en_font = banks[0].font
        new_font, _ = jpfont.make_block(jp, en_font, widen)
        wo, wn = adv(en_font), adv(new_font)
        rows, seen = [], set()
        outliers = set(rd.get('outliers') or [])          # (their own older layout: shifted tables, so no class: left out)
        for b in banks:
            assert b.font == en_font, b.name + ': a different font'
            if b.name in outliers:
                print('  %s: %s has its own older layout, left out' % (tag, b.name))
                continue
            ds = dstart.get(b.name)
            to, wo_ = tables(b.strings, tag, wo)
            tn, wn_ = tables(b.strings, tag, wn)
            do, dn = max(wo[0x30 - 0x20], 0) * 3, wn[0x30 - 0x20] * 3
            for i, codes in enumerate(b.strings):
                if not codes or not any(0x20 <= c < 0x100 for c in codes):
                    continue
                cl = klass(tag, i, ds)
                key = (i, tuple(codes)) if cl != 'dialogue' else (b.name, i)
                if key in seen:
                    continue
                seen.add(key)
                po = layout(codes, wo, tag, b.strings, to, do)
                pn = layout(codes, wn, tag, b.strings, tn, dn)
                pw = layout(codes, wn, tag, b.strings, wn_, dn)         # the worst-case arguments, new font
                pwo = layout(codes, wo, tag, b.strings, wo_, do)
                rows.append({'bank': b.name, 'id': i, 'class': cl, 'orig': max((max(p) for p in po if p), default=0),
                             'new': max((max(p) for p in pn if p), default=0), 'orig_worst': max((max(p) for p in pwo if p), default=0),
                             'new_worst': max((max(p) for p in pw if p), default=0),
                             'lines': sum(len(p) for p in pn), 'text': x5lib.codes_to_text(codes).replace('{0003}\n', ' / ')})
        # the name tables' limits: the widest of the table in the translation's font
        maxn = collections.defaultdict(int)
        for r in rows:
            if r['class'] in NAME_CLASSES: maxn[r['class']] = max(maxn[r['class']], r['orig'])
        for r in rows:
            c = r['class']
            if c in NAME_CLASSES:
                r['window'] = 'names: the widest %s in the translation\'s font (%d px)' % (c[:-1] if c.endswith('s') else c, maxn[c])
                r['limit'] = maxn[c]
                r['kind'] = 'names'
            elif c == 'labels':
                r['window'] = 'fixed menu/status/save layout (not measured: informational)'
                r['limit'] = None
                r['kind'] = 'labels'
            else:
                r['window'] = 'message window: the screen clamp of x003_msg_window (%d px)' % (LIMIT - 1)
                r['limit'] = LIMIT - 1
                r['kind'] = 'message'
        res[tag] = {'rows': rows, 'max_names': dict(maxn), 'font_widths': {'orig': wo, 'new': wn}}
    os.makedirs(out, exist_ok=True)
    json.dump(res, open(os.path.join(out, 'overflow.json'), 'w'), indent=0)
    return res


def report(res):
    lines, worst_all = [], []
    for tag, d in res.items():
        rows = d['rows']
        out = {}
        for kind in ('message', 'names'):
            rs = [r for r in rows if r['kind'] == kind]
            for col, base in (('new', 'orig'), ('new_worst', 'orig_worst')):
                over_new = [r for r in rs if r[col] > r['limit']]
                over_old = [r for r in rs if r[base] > r['limit']]
                newly = [r for r in over_new if r[base] <= r['limit']]
                out[(kind, col)] = (len(rs), len(over_old), len(over_new), len(newly))
        lab = [r for r in rows if r['kind'] == 'labels']
        grown = [r for r in lab if r['new'] - r['orig'] >= 4]
        tot = sum(r['orig'] for r in rows if r['orig']) or 1
        lines.append((tag, out, len(lab), len(grown), sum(r['new'] for r in rows) / tot))
        for r in rows:           # the lines the new font pushes over a limit they were within (the worst list); lines over it already are counted apart
            if r['limit'] is not None and r['new'] > r['limit'] >= r['orig']:
                worst_all.append(dict(r, tag=tag, over=r['new'] - r['limit']))
    return lines, worst_all


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--text', required=True)
    ap.add_argument('--jp-bank', required=True)
    ap.add_argument('--out', required=True)
    ap.add_argument('--scenarios', nargs='*', default=['S1', 'S2', 'S3', 'PD'])
    ap.add_argument('--widen', action='store_true', help='developer only: variant (c), the advance widened where the ink would touch (the build is variant (e))')
    ap.add_argument('--no-widen', action='store_true', help='variant (e): the English advances exactly (now the default; kept so old command lines work)')
    ap.add_argument('--item-text', type=int, default=0, choices=(0, 1, 2), help='measure the item descriptions after the build\'s item rewording, mode 1 or 2 (0: the text as translated)')
    a = ap.parse_args()
    res = run(a.text, a.jp_bank, a.scenarios, a.out, a.widen and not a.no_widen, a.item_text)
    lines, worst = report(res)
    for tag, out, nl, ng, ratio in lines:
        print('%s: widest line per string grows by %.1f%% on average' % (tag, (ratio - 1) * 100))
        for (kind, col), (n, oo, on, nw) in out.items():
            print('  %-8s %-9s strings %5d  over the limit: translation font %4d, new font %4d (newly over %4d)' % (kind, 'typical' if col == 'new' else 'worst-arg', n, oo, on, nw))
        print('  labels: %d, grown by 4 px or more: %d' % (nl, ng))
    worst.sort(key=lambda r: (-r['over'], r['tag'], r['bank'], r['id']))
    json.dump(worst, open(os.path.join(a.out, 'worst.json'), 'w'), indent=0)
    print('worst 20 (lines within their limit in the translation font, over it in the new one; typical arguments):')
    for r in worst[:20]:
        print('  %s %s id 0x%X %s: %d px vs %d (%s) %s' % (r['tag'], r['bank'], r['id'], r['class'], r['new'], r['limit'], r['kind'], r['text'][:90]))


if __name__ == '__main__':
    main()
