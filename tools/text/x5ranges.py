"""Map the message-id ranges of a disc's X5 banks: engine-shared, family-shared, per-scene dialogue.

    python -I x5ranges.py TAG [TAG ...] [--align-to S3] [--out DIR]

For every disc: decodes all X5 banks, finds per message id whether all banks agree, which banks
are outliers (special-purpose banks with a different layout), the bank families (S3: "field"
banks vs "battle" banks above 0x89D), and where each bank's own dialogue starts. With
--align-to, the shared region is aligned (difflib on the strings) against another disc's and
reported as runs of (this id, other id, length) - e.g. S1 item names vs S3 item names.
Writes DIR/ranges_TAG.txt and DIR/ranges_TAG.json (default Work/text/).

Labels for S3 ids (LABELS_S3) come from inspecting the bank and from the engine's table bases
(class 0x19F, monster 0x648, special 0x71B, weapon type 0x81B, ...); other discs get labels
through the alignment.
"""
import argparse, collections, difflib, json, os, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import x5lib

# (first id, last id, label) for S3 GS-9203 (translated), engine-shared part
LABELS_S3 = [
    (0x000, 0x02D, 'save/load/record screens'),
    (0x02E, 0x037, 'name entry, gold, misc'),
    (0x038, 0x03D, 'join/receive messages'),
    (0x03E, 0x075, 'command menus (field, HQ, shop, battle, equip, reserves)'),
    (0x076, 0x0D8, 'yes/no, name entry, status screen labels, status effects'),
    (0x0D9, 0x0E3, 'status effect descriptions'),
    (0x0E4, 0x0F9, 'item categories / item list titles'),
    (0x0FA, 0x121, 'configuration menu'),
    (0x122, 0x139, 'title/save menu, gold/exp labels, name codes'),
    (0x13A, 0x175, 'character names (0x13A + character id, 60)'),
    (0x176, 0x19C, 'support/friendship names and bonus descriptions'),
    (0x19D, 0x19E, 'save prompts'),
    (0x19F, 0x209, 'class names (0x19F + class id, 0x00-0x6A)'),
    (0x20A, 0x2B2, 'location names (0x20A + scene-table row, 169)'),
    (0x2B3, 0x35B, 'scene debug names (0x2B3 + scene-table row)'),
    (0x35C, 0x3A5, 'spell descriptions (0x35C + spell id, 74)'),
    (0x3A6, 0x4D1, 'item descriptions (0x3A6 + item id, 300)'),
    (0x4D2, 0x51B, 'spell names (0x4D2 + spell id, 74)'),
    (0x51C, 0x647, 'item names (0x51C + item id, 300)'),
    (0x648, 0x71A, 'monster names (0x648 + monster id, 211)'),
    (0x71B, 0x81A, 'special names (0x71B + special id, 256)'),
    (0x81B, 0x89C, 'weapon type / equipment type names (0x81B + type)'),
    (0x89D, 0x965, 'field banks: field/HQ/shop/church UI messages; battle banks: battle messages'),
    (0x966, 0x984, 'battle banks: equip/chest/recruit messages (field banks: dialogue starts here)'),
]


def label_of(i, labels):
    for a, b, t in labels:
        if a <= i <= b:
            return t
    return ''


def load_banks(tag):
    banks = {}
    for name, idx, data in x5lib.iter_x5(tag):
        x = x5lib.X5(data, name)
        banks[name] = [tuple(s) for s in x.strings]
    return banks


def scene_table(tag):
    """X002 scene load table -> list of (row, location, X1 name, X5 name)."""
    OFF = {'S1': 0x47A4, 'S2': 0x4BD8, 'S3': 0x57D0, 'PD': 0x58BC}
    if tag not in OFF:
        return []
    iso, files = x5lib.disc_files(tag)
    byidx = {f['dirindex']: f['name'] for f in files}
    f = [f for f in files if f['name'] == 'X002.BIN'][0]
    d = iso.read(f['lba'], f['size'])
    rows = []; o = OFF[tag]; k = 0
    while o + 16 <= len(d):
        r = struct.unpack_from('>8H', d, o)
        x1, x5 = byidx.get(r[1], ''), byidx.get(r[3], '')
        if not (x1.startswith('X1') and x5.startswith('X5')):
            break
        rows.append((k, r[0], x1, x5)); o += 16; k += 1
    return rows


def analyze(tag):
    banks = load_banks(tag)
    names = sorted(banks)
    n = max(len(v) for v in banks.values())
    classes = []
    for i in range(n):
        classes.append(collections.Counter(banks[k][i] for k in names if i < len(banks[k])))
    # outliers: banks that disagree with the per-id majority in many low ids
    lowmax = min(0x600, min(len(v) for v in banks.values()))
    dev = {k: sum(1 for i in range(lowmax) if banks[k][i] != classes[i].most_common(1)[0][0]) for k in names}
    outliers = sorted(k for k in names if dev[k] > 32)
    core = [k for k in names if k not in outliers]
    ccls = []
    for i in range(n):
        ccls.append(collections.Counter(banks[k][i] for k in core if i < len(banks[k])))
    # per-bank dialogue start: 1 + last id whose value is shared by more than `thr` core banks
    thr = max(4, len(core) // 10)
    dstart = {}
    for k in core:
        b = banks[k]; d = 0
        for i in range(len(b) - 1, -1, -1):
            if ccls[i][b[i]] > thr:
                d = i + 1; break
        dstart[k] = d
    fams = collections.defaultdict(list)
    for k in core:
        fams[dstart[k]].append(k)
    # id classification below the lowest dialogue start of each family
    common_end = min(dstart.values())
    kinds = []
    for i in range(max(dstart.values())):
        vals = [banks[k][i] for k in core if i < len(banks[k])]
        c = collections.Counter(vals)
        if len(c) == 1:
            kinds.append('empty' if vals[0] == (0,) else 'all')
        else:
            # does each family agree internally?
            fam_ok = all(len(set(banks[k][i] for k in ks if i < len(banks[k]) and i < dstart[k])) <= 1
                         for ks in fams.values())
            kinds.append('family' if fam_ok else 'variant')
    runs = []; s = 0
    for i in range(1, len(kinds) + 1):
        if i == len(kinds) or kinds[i] != kinds[s]:
            runs.append((s, i - 1, kinds[s])); s = i
    variants = [i for i, k in enumerate(kinds) if k == 'variant']
    majority = [classes[i].most_common(1)[0][0] for i in range(n)]
    return dict(tag=tag, banks=banks, names=names, outliers=outliers, dev=dev, core=core, dstart=dstart,
                families={d: sorted(v) for d, v in fams.items()}, runs=runs, variants=variants,
                majority=majority, common_end=common_end, count=n)


def align(a, b):
    """Align a's shared region against b's (both analyze() results) -> runs (a_id, b_id, size)."""
    A = [x5lib.codes_to_text(s) for s in a['majority'][:max(a['dstart'].values())]]
    B = [x5lib.codes_to_text(s) for s in b['majority'][:max(b['dstart'].values())]]
    sm = difflib.SequenceMatcher(None, A, B, autojunk=False)
    return [(m.a, m.b, m.size) for m in sm.get_matching_blocks() if m.size]


def report(r, labels, al=None, other=None, out=None):
    L = []
    w = L.append
    w('X5 message-id map for %s: %d banks, ids up to 0x%X' % (r['tag'], len(r['names']), r['count'] - 1))
    w('outlier banks (own layout): %s' % (', '.join('%s(%d)' % (k, r['dev'][k]) for k in r['outliers']) or 'none'))
    w('')
    w('families (bank dialogue start -> banks):')
    for d, ks in sorted(r['families'].items()):
        w('  0x%03X  %3d banks: %s' % (d, len(ks), ' '.join(k[2:-4] for k in ks)))
    w('')
    w('ranges below the dialogue start (core banks):')
    for a, b, k in r['runs']:
        lab = label_of(a, labels) if labels else ''
        w('  %03X-%03X %5d  %-8s %s' % (a, b, b - a + 1, k, lab))
    if r['variants']:
        w('  variant ids (banks of one family disagree): %s' % ' '.join('%03X' % i for i in r['variants'][:40]))
    w('')
    w('per bank: strings, dialogue start, dialogue count')
    for k in r['names']:
        n = len(r['banks'][k])
        if k in r['dstart']:
            w('  %-14s %5d  0x%03X  %4d' % (k, n, r['dstart'][k], n - r['dstart'][k]))
        else:
            w('  %-14s %5d  outlier' % (k, n))
    if al is not None:
        w('')
        w('alignment of shared ids %s -> %s (runs of identical strings, length >= 3):' % (r['tag'], other['tag']))
        for ia, ib, sz in al:
            if sz >= 3:
                w('  %s %03X-%03X = %s %03X-%03X  (%4d, shift %+d)  %s' % (
                    r['tag'], ia, ia + sz - 1, other['tag'], ib, ib + sz - 1, sz, ib - ia,
                    label_of(ib, LABELS_S3) if other['tag'] == 'S3' else ''))
    txt = '\n'.join(L) + '\n'
    if out:
        with open(out, 'w', encoding='utf-8') as f:
            f.write(txt)
    return txt


if __name__ == '__main__':
    ap = argparse.ArgumentParser()
    ap.add_argument('tags', nargs='+')
    ap.add_argument('--align-to')
    ap.add_argument('--out', default=x5lib.WORK)
    a = ap.parse_args()
    ref = analyze(a.align_to) if a.align_to else None
    for t in a.tags:
        r = analyze(t)
        al = align(r, ref) if ref and t != a.align_to else None
        labels = LABELS_S3 if t == 'S3' else None
        txt = report(r, labels, al, ref, os.path.join(a.out, 'ranges_%s.txt' % t))
        js = dict(tag=t, outliers=r['outliers'], families={'%X' % d: v for d, v in r['families'].items()},
                  runs=[('%03X' % x, '%03X' % y, k) for x, y, k in r['runs']],
                  dialogue_start={k: '%03X' % v for k, v in r['dstart'].items()},
                  counts={k: len(v) for k, v in r['banks'].items()},
                  scenes=[dict(row=k, location=loc, x1=x1, x5=x5) for k, loc, x1, x5 in scene_table(t)],
                  alignment=al and [dict(this=x, other=y, size=s) for x, y, s in al], align_to=a.align_to)
        with open(os.path.join(a.out, 'ranges_%s.json' % t), 'w', encoding='utf-8') as f:
            json.dump(js, f, indent=1)
        print(txt[:3000])
