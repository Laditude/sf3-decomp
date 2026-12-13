"""Writes decomp/include/intro_once_names.h: the written-out name headings OPT_INTRO_ONCE marks (13 Dec 2026; the owner,
playing R4: "Keep only the chronologically first"; decomp/include/intro_once.h has the rule).

    python -I tools/text/gen_intro_once.py [--from IMAGE ...] [--renumber]   scan the text banks, write the header
    python -I tools/text/gen_intro_once.py [--from IMAGE ...] --check        the header against the banks (exit 1 when a
                                                                            name that repeats has no entry, or two collide)
    python -I tools/text/gen_intro_once.py [--from IMAGE ...] --list         every heading's name kind and count (the names
                                                                            are printed, never written to a file)

A heading is the scripts' own: at a message's (or page's) start an optional style prefix ({0008}, {0009}, {000A} with
their value), the name, ':', an optional {0007} (the style reset) and {0003} (the line feed). Coded names ({0011}{id+1},
{0010} the leader) need nothing here: X003 marks them by the unit id. Written-out names (NPCs, enemies: about 55 in the
translation's S1-S3) are known to X003 by a 16-bit hash of their codes (h = h * IO_HASH_MUL + code over the name's codes,
then h ^ h >> 16, low 16 bits), and their mark is IO_FIRST_NAME + the entry's place in the table. Only a name with two or
more headings gets an entry (a name shown once has nothing to hide). The header keeps no text: the hashes and, as
comments, where the headings are (scenario/file:message).

The entries are kept in their order when the header is written again and new names are appended (a save's marks stay
the same character's); --renumber starts the table afresh (a save made before then may show or hide a written-out name's
heading once wrongly). Two names with one hash stop the run (try --renumber, which picks another multiplier).

--from: the images (or installed disc folders) to read, each as PATH or TAG=PATH (TAG names its root's banks: PD=...);
default the four translated discs (tools/text/x5lib.py DISCS
S1, S2, S3, PD; SF3_DISCS / SF3_PATCH_FOLDER as the builder sets them). An all-in-one image's S1/ and S2/ folders are
its Scenario 1 and 2 banks, its root Scenario 3's. Text banks are found by their header (any file name)."""
import os, re, sys, struct, argparse, collections

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.normpath(os.path.join(HERE, '..', '..'))
OUT = os.path.join(REPO, 'decomp', 'include', 'intro_once_names.h')
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(REPO, 'tools', 'disc'))
import x5lib                                                               # noqa: E402

FIRST = 64                  # intro_once.h IO_FIRST_NAME: marks 0-63 are the unit ids
LIMIT = 64                  # marks 64-127 (intro_once.h IO_FLAGS 128)
MULS = (31, 37, 41, 43, 47, 53, 59, 61, 67, 71, 73, 79, 83, 89, 97, 101, 103, 107, 109, 113)
X5_MAGIC = (0x00200030, 0x00200024)
PREFIX = (8, 9, 10)         # the style codes a heading may start with (each with one value)
PARAMS = x5lib.CTRL_PARAMS


def page_starts(codes):
    """the indices where x003_expand starts: 0 and after each code 1 / 2 / 30 (a wait, a page)"""
    out, k = [0], 0
    while k < len(codes):
        c = codes[k]
        if c == 0: break
        if c in (1, 2, 30): out.append(k + 1); k += 1; continue
        k += 1 + PARAMS.get(c, 0)
    return out


def heading(codes, k):
    """('id', unit) or ('name', codes tuple) of a heading at index k, else None (x003_expand's recognition)"""
    j = k
    while j + 1 < len(codes) and codes[j] in PREFIX:
        j += 2
    if j + 1 < len(codes) and codes[j] == 17:
        what = ('id', codes[j + 1] - 1)
        j += 2
    elif j < len(codes) and codes[j] == 16:
        what = ('id', 'leader')
        j += 1
    else:
        s = j
        while j < len(codes) and codes[j] >= 0x20 and codes[j] != 0x3A:
            j += 1
        if j == s: return None
        what = ('name', tuple(codes[s:j]))
    if j >= len(codes) or codes[j] != 0x3A: return None
    j += 1
    if j < len(codes) and codes[j] == 7: j += 1
    return what if j < len(codes) and codes[j] == 3 else None


def name_hash(codes, mul):
    h = 0
    for c in codes: h = (h * mul + c) & 0xFFFFFFFF
    return (h ^ (h >> 16)) & 0xFFFF


def sources(paths):
    """[(label, image path)]: the given images, else the translated discs"""
    if paths:
        out = []
        for p in paths:
            tag, eq, rest = p.partition('=')
            out.append((tag, x5lib.track1(rest)) if eq and re.fullmatch(r'[A-Z0-9]{2,4}', tag) else (None, x5lib.track1(p)))
        return out
    return [(t, x5lib.DISCS[t]) for t in ('S1', 'S2', 'S3', 'PD')]


def scan(paths):
    """{('id', unit) | ('name', codes): [ref, ...]}: every heading of every text bank of the images"""
    Iso = x5lib._iso()
    found = collections.defaultdict(list)
    for tag, path in sources(paths):
        if not os.path.exists(path): raise SystemExit(f'{path}: not there (give the images with --from)')
        iso = Iso(path)
        for f in iso.walk():
            nm = f['name']
            if not nm.upper().endswith('.BIN') or f['size'] < 48: continue
            if struct.unpack('>I', iso.read(f['lba'], 4)[:4])[0] not in X5_MAGIC: continue
            try:
                x = x5lib.X5(iso.read(f['lba'], f['size']), nm)
            except Exception:
                continue
            where = tag or (nm.split('/')[0] if '/' in nm else 'S3')
            base = nm.split('/')[-1]
            for i, s in enumerate(x.strings):
                for k in page_starts(s):
                    h = heading(s, k)
                    if h: found[h].append('%s/%s:%03X' % (where, base, i))
    return found


def read_header():
    """(multiplier, [(hash, comment)]) of the header as it is, (None, []) when there is none"""
    if not os.path.exists(OUT): return None, []
    t = open(OUT, encoding='utf-8').read()
    m = re.search(r'#define IO_HASH_MUL (\d+)', t)
    rows = re.findall(r'"\\t\.short 0x([0-9A-F]{4})\\n" /\* mark (\d+): ([^*]*)\*/', t)
    for n, (_, mark, _c) in enumerate(rows):
        if int(mark) != FIRST + n: raise SystemExit(f'{OUT}: entry {n} has mark {mark}: the table is out of order')
    return (int(m.group(1)) if m else None), [(int(h, 16), c.strip()) for h, mark, c in rows]


def table(found, renumber):
    """(multiplier, [(hash, comment)], missing names): the header's entries kept, the repeating names it lacks appended"""
    names = {k[1]: refs for k, refs in found.items() if k[0] == 'name' and len(refs) >= 2}
    mul, old = (None, []) if renumber else read_header()
    for m in ((mul,) if mul else MULS):
        hs = collections.defaultdict(list)
        for n in names: hs[name_hash(n, m)].append(n)
        if all(len(v) == 1 for v in hs.values()):
            break
        if mul: raise SystemExit(f'two names share a hash with IO_HASH_MUL {mul}: write the table again with --renumber')
    else:
        raise SystemExit('no multiplier keeps the names apart')
    rows = list(old)
    have = {h for h, _ in rows}
    for n in sorted(names, key=lambda n: names[n][0]):              # in the order of their first heading
        h = name_hash(n, m)
        if h in have: continue
        refs = names[n]
        rows.append((h, '%d headings: %s' % (len(refs), ', '.join(refs[:4]) + (' ...' if len(refs) > 4 else ''))))
        have.add(h)
    if len(rows) > LIMIT: raise SystemExit(f'{len(rows)} names: more than the {LIMIT} marks intro_once.h has for them')
    return m, rows


def header(mul, rows, found):
    ids = sorted({k[1] for k in found if k[0] == 'id'}, key=str)
    n_id = sum(len(v) for k, v in found.items() if k[0] == 'id')
    n_nm = sum(len(v) for k, v in found.items() if k[0] == 'name')
    L = ['/* intro_once_names.h: generated by tools/text/gen_intro_once.py from the text banks; run it again, do not edit. OPT_INTRO_ONCE',
         ' * (intro_once.h): the written-out name headings X003 marks, by a 16-bit hash of the name\'s codes (h = h * IO_HASH_MUL + code,',
         ' * then h ^ h >> 16): entry n is mark IO_FIRST_NAME + n. Only names with two or more headings have one. No text: the comments',
         ' * say where the headings are (scenario/file:message). An assembler string, put inside the code of the function that reads',
         ' * it (the hybrid linker has no data sections); IO_NAME_KEYS the same as C initialisers (PLATFORM_PC).',
         ' * Scanned: %d coded headings (%d units), %d written out (%d names, %d of them repeat). */'
         % (n_id, len(ids), n_nm, len({k for k in found if k[0] == 'name'}), len(rows)),
         '#ifndef INTRO_ONCE_NAMES_H', '#define INTRO_ONCE_NAMES_H', '',
         '#define IO_HASH_MUL %d' % mul, '#define IO_NAMES %d' % len(rows), '']
    if rows:
        L.append('#define IO_NAME_TABLE \\')
        for n, (h, c) in enumerate(rows):
            L.append('    "\\t.short 0x%04X\\n" /* mark %d: %s */ \\' % (h, FIRST + n, c))
        L[-1] = L[-1][:-2]
        L += ['', '#define IO_NAME_KEYS \\']
        for i in range(0, len(rows), 8):
            L.append('    ' + ' '.join('0x%04X,' % h for h, _ in rows[i:i + 8]) + ' \\')
        L[-1] = L[-1][:-2]
    L += ['', '#endif', '']
    return '\n'.join(L)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--from', dest='images', nargs='+')
    ap.add_argument('--check', action='store_true')
    ap.add_argument('--list', action='store_true')
    ap.add_argument('--renumber', action='store_true')
    a = ap.parse_args()
    found = scan(a.images)
    if a.list:
        for k, refs in sorted(found.items(), key=lambda kv: (kv[0][0], -len(kv[1]))):
            label = ('unit %s' % k[1]) if k[0] == 'id' else x5lib.codes_to_text(list(k[1]) + [0])
            print('%-5s %-24s %3d  %s' % (k[0], label, len(refs), ', '.join(refs[:3])))
        return
    if a.check:
        mul, rows = read_header()
        if not mul: print(f'{OUT}: not there'); sys.exit(1)
        have = collections.Counter(h for h, _ in rows)
        bad = 0
        hs = collections.defaultdict(list)
        for k, refs in found.items():
            if k[0] != 'name': continue
            hs[name_hash(k[1], mul)].append(k)
            if len(refs) >= 2 and name_hash(k[1], mul) not in have:
                print('a repeating name has no entry: headings at', ', '.join(refs[:4])); bad += 1
        for h, ks in hs.items():
            if len(ks) > 1 and h in have:
                print('names share entry 0x%04X: headings at' % h, ', '.join(found[k][0] for k in ks)); bad += 1
        ids = [k[1] for k in found if k[0] == 'id' and k[1] != 'leader' and not 0 <= k[1] < FIRST]
        if ids: print('coded headings of units X003 cannot mark (64 up):', ids)
        print('%d entries; %d problems' % (len(rows), bad))
        sys.exit(1 if bad else 0)
    mul, rows = table(found, a.renumber)
    with open(OUT, 'w', encoding='utf-8', newline='\n') as f: f.write(header(mul, rows, found))
    print('%s: %d names (IO_HASH_MUL %d)' % (os.path.relpath(OUT, REPO), len(rows), mul))


if __name__ == '__main__':
    main()
