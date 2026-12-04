"""Narrow forms of the widened ids (2 Dec 2026; the tool of the wide-ids review B's lessons, change 2).

    python -I tools/decomp/narrow_lint.py [--list] [--rule NAME] [--ref REV] [--time]
    python -I tools/decomp/narrow_lint.py --seed REASON [--rule NAME]     add every uncovered hit to the allowlist with REASON

Spell, class, monster and shop ids have a wide form on the PC (docs/WIDE_IDS.md: WIDE_SPELLS, WIDE_CLASSES, WIDE_MONSTER_IDS,
WIDE_SHOPS; accessors CLS_REC / CLS_PUT / CLS_TRY / CLS_UNDO / CLS_GT31 / CLS_PROMO1 / MON_ID / MON_SET_ID / SPELL_UGET ...). A site
that still reads or writes the id in its narrow form (the record's byte, a 0x7F mask, the old bound) is right on the Saturn and wrong
on the PC with wide data: review B (2 Dec 2026) found 14 of them by hand, in files the conversion had waved through. This lint is a
text scan of decomp/**/*.c and *.h (comments removed; no compiler), so it is seconds and sees every disc's C. A hit is a line that
matches one of the rules below and is not in the allowlist, tools/decomp/narrow_lint_allow.json:

  CLASS_W      a store to the class/monster-id byte (record +0x78: [0x78], [120], *(u8 *)(p + 0x78)) = / += / |= ...: use CLS_PUT, or
               MON_SET_ID for a monster (it keeps +0x72, MON_ID reads that)
  CLASS_R      any other use of that byte: use CLS_REC (a class) or MON_ID (a monster); CLS_NAME for the name
  PROMOTE32    += 32 / -= 32 / cls +- 32 on a class (the first promotion): CLS_TRY, CLS_UNDO, CLS_PROMO1
  CLASS_TIER   a class compared with the tier bounds 31 / 71 / 72: CLS_GT31, CLS_GT71, CLS_LE31, CLS_LE71
  SPELL_MASK   a spell slot read through a 0x7F / 0xFF mask, or the old spell counts 74 / 75 / 77 (0x4A, 0x4B, 0x4D) next to a spell:
               SPELL_UGET / SPELL_XGET / WIDE_CAP
  ID_MASK      & 0x7F / & 0xFF on a line that names a class, monster, shop or spell id
  SHOP_LIST    SHOP_LISTS[...] indexed directly, or the 41 lists' bound / % 100 next to a shop: the wide list helper (x023_wide_list)
  MON_BOUND    a monster id compared with the original count 212 (MON_COUNT)
  RECMOVE      a path that clears, copies, imports or exports whole unit records: x002_record_backup / _load / _save, x002_copy*,
               x002_carry*, su_carry, clear_words(), or a literal of the record range 0x0602BAA0-0x06036760. The sidecar planes
               (spells, classes) live outside the record: each mover must clear, copy or restore them too (docs/WIDE_IDS.md "Record movers")

The allowlist holds one JSON object a line: {"rule", "file", "text" (the line, whitespace collapsed), "n" (how many such lines the
file has), "reason"}. A line is covered by (rule, file, text), so a moved line stays covered and a copy in another file does not.
The reason is required: why the narrow form is right ("Saturn-only record layout: the legacy byte is the compare by design"), or
"fix pending: <branch>" for a site a branch is converting (that branch deletes the entry; a stale entry, whose line is gone, is
printed and does not fail, unless --strict). A new narrow site fails: convert it, or add an entry with its reason in the same commit.
Files that define the accessors themselves (decomp/include/wide_*.h, registry_*.h, options.h, pc_sizes.h) are not scanned.
Exit 0 when every hit is covered, 1 otherwise. --ref REV scans a git revision instead of the working tree."""
import os, re, sys, json, subprocess, argparse, collections, time

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
ALLOW = os.path.join(HERE, 'narrow_lint_allow.json')
EXEMPT_FILES = {'decomp/include/wide_ids.h', 'decomp/include/wide_classes.h', 'decomp/include/wide_spells.h', 'decomp/include/registry_monsters.h',
                'decomp/include/options.h', 'decomp/include/pc_sizes.h'}
SKIP_LINE = re.compile(r'WIDE_SEL\(|\bMON_SET_ID\(|\bMON_SET_BASE\(')       # a converted site: the narrow form inside is the Saturn operand
MASK = re.compile(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'', re.S)

# the byte at record +0x78: rec[0x78] / rec[120] (not a declaration), or a Ghidra byte access *(gh_byte *)(rec + 0x78)
B78 = r'(?:(?<!\w\s)[\w)\]]\s*\[\s*(?:0x78|120)\s*\]|\*\s*\(\s*(?:u8|s8|char|byte|uchar|gh_byte|gh_char|gh_undefined|undefined1)\s*\*\s*\)\s*\(+[\w\s*()+]*?\+\s*(?:0x78|120)\s*\)+)'
DECL = re.compile(r'\b(?:u8|s8|u16|s16|u32|s32|char|short|int)\s+\w+\s*\[\s*(?:0x78|120)\s*\]')
CLS = r'(?:cls|class|CLS)'
ID_WORD = re.compile(r'(?i)cls|class|monster|\bmon_|shop|spell|magic')



def rule_class_w(line, prev):
    return re.search(B78 + r'\s*(?:[-+|&^]|<<|>>)?=(?!=)', line) is not None and not DECL.search(line)


def rule_class_r(line, prev):
    return re.search(B78, line) is not None and not rule_class_w(line, prev) and not DECL.search(line)


def rule_promote(line, prev):
    if re.search(r'\b(?:x033_set_class|x033_promotion_preview|x033_gains|x003_msg_arg_set)\s*\(', line) and re.search(r'[-+]\s*(?:32|0x20)\b', line):
        return True                                                # a class id + 32 passed on (the Ghidra scenes' spelling)
    ctx = re.search(CLS + r'|0x78|\[120\]', line + ' ' + ' '.join(prev[-2:]))
    return ctx is not None and re.search(r'[-+]=\s*(?:32|0x20)\b|[\w\])]\s*[-+]\s*(?:32|0x20)\b', line) is not None and (
        re.search(CLS + r'\w*\s*[-+]\s*(?:32|0x20)\b|[-+]=\s*(?:32|0x20)\b|0x78|\[120\]', line) is not None)


def rule_tier(line, prev):
    return re.search(CLS + r'\w*\)?\s*(?:[<>]=?)\s*(?:31|71|72|0x1[fF]|0x47|0x48)\b|\b(?:31|71|72|0x1[fF]|0x47|0x48)\s*(?:[<>]=?)\s*\(?\w*' + CLS, line) is not None


def rule_spell(line, prev):
    if not re.search(r'(?i)spell|magic', line): return False
    return re.search(r'&\s*0x(?:7[fF]|[fF][fF])\b|(?:[<>]=?|%|==)\s*(?:74|75|77|0x4[ABD])\b', line) is not None


def rule_mask(line, prev):
    return ID_WORD.search(line) is not None and re.search(r'&\s*0x(?:7[fF]|[fF][fF])\b', line) is not None


def rule_shop(line, prev):
    if re.search(r'SHOP_LISTS\s*\[', line): return True
    return re.search(r'(?i)shop', line) is not None and re.search(r'%\s*100\b|(?:[<>]=?|==)\s*41\b', line) is not None


def rule_monbound(line, prev):
    return re.search(r'(?i)\bmon\w*\s*(?:[<>]=?)\s*(?:212|211|0xD4|0xD3)\b', line) is not None


def rule_recmove(line, prev):
    if re.match(r'\s*#\s*(?:define|undef)\b', line): return False         # the uses are the movers, not the macros that name them
    if re.search(r'\bx002_record_(?:backup|load|save)\b|\bx002_copy\w*|\bx002_carry\w*|\bsu_carry\b|\bclear_words\s*\(\s*0x06(?:02|03)', line): return True
    for m in re.finditer(r'0[xX]([0-9a-fA-F]{8})\b', line):
        if int(m.group(1), 16) & 0x0FFFFFFF in (0x0602BAA0, 0x06033BE0): return True       # unit 0's record, the monsters' first

    return False


# (name, test, cheap substrings: a line without any of them cannot match, which keeps the whole scan to a few seconds)
RULES = [('CLASS_W', rule_class_w, ('0x78', '120')), ('CLASS_R', rule_class_r, ('0x78', '120')),
         ('PROMOTE32', rule_promote, ('32', '0x20')), ('CLASS_TIER', rule_tier, ('cls', 'class', 'CLS')),
         ('SPELL_MASK', rule_spell, ('pell', 'PELL', 'agic', 'AGIC')),
         ('ID_MASK', rule_mask, ('0x7', '0xF', '0xf')), ('SHOP_LIST', rule_shop, ('SHOP', 'hop')),
         ('MON_BOUND', rule_monbound, ('mon', 'MON')),
         ('RECMOVE', rule_recmove, ('x002_', 'su_carry', 'clear_words', '0x0602BAA0', '0x06033BE0', '0x0602baa0', '0x06033be0'))]
# a rule that a more specific one already reported on the same line is not repeated
SUPERSEDES = {'CLASS_W': ('CLASS_R', 'ID_MASK'), 'PROMOTE32': ('CLASS_TIER',), 'SPELL_MASK': ('ID_MASK',)}


def sources(ref, root=ROOT):
    if ref:
        names = [p for p in subprocess.run(['git', '-C', ROOT, 'ls-tree', '-r', '--name-only', ref, '--', 'decomp'],
                                           capture_output=True).stdout.decode('utf-8', 'replace').split('\n') if p.endswith(('.c', '.h'))]
        proc = subprocess.Popen(['git', '-C', ROOT, 'cat-file', '--batch'], stdin=subprocess.PIPE, stdout=subprocess.PIPE)
        for p in names:
            proc.stdin.write(f'{ref}:{p}\n'.encode()); proc.stdin.flush()
            hdr = proc.stdout.readline().split()
            if len(hdr) < 3 or hdr[1] != b'blob': continue
            n = int(hdr[2]); data = proc.stdout.read(n); proc.stdout.read(1)
            yield p, data.decode('utf-8', 'replace')
        proc.stdin.close(); proc.wait()
        return
    base = os.path.join(root, 'decomp')
    for dp, dn, fn in os.walk(base):
        for f in fn:
            if f.endswith(('.c', '.h')):
                p = os.path.join(dp, f)
                yield os.path.relpath(p, root).replace('\\', '/'), open(p, encoding='utf-8', errors='replace').read()


def scan(ref=None, only=None, root=ROOT):
    """[(rule, file, line number, normalised text)]"""
    hits = []
    for path, text in sources(ref, root):
        if path in EXEMPT_FILES: continue
        code = MASK.sub(lambda m: re.sub(r'[^\n]', ' ', m.group(0)), text)
        lines = code.split('\n')
        for i, line in enumerate(lines):
            if not line.strip() or SKIP_LINE.search(line): continue
            if not re.search(r'0x|\d|SHOP_LISTS|x002_|su_carry|clear_words', line): continue
            done = set()
            for name, fn, keys in RULES:
                if only and name != only: continue
                if name in done or not any(k in line for k in keys): continue
                if fn(line, lines[max(0, i - 2):i]):
                    hits.append((name, path, i + 1, re.sub(r'\s+', ' ', line).strip()))
                    done.update(SUPERSEDES.get(name, ()))
    return hits


def load_allow():
    out = []
    if os.path.exists(ALLOW):
        for ln in open(ALLOW, encoding='utf-8'):
            ln = ln.strip()
            if ln and not ln.startswith('#'): out.append(json.loads(ln))
    return out


def compare(hits, allow):
    """(uncovered hits, stale entries): a key's first n hits are covered, the rest uncovered; an entry with more n than hits is stale"""
    cap = collections.defaultdict(int)
    for e in allow:
        if not e.get('reason'): raise SystemExit(f'narrow_lint: allowlist entry without a reason: {e}')
        cap[(e['rule'], e['file'], e['text'])] += e.get('n', 1)
    seen = collections.Counter()
    bad = []
    for h in hits:
        k = (h[0], h[1], h[3])
        seen[k] += 1
        if seen[k] > cap.get(k, 0): bad.append(h)
    stale = [(k, cap[k], seen.get(k, 0)) for k in cap if seen.get(k, 0) < cap[k]]
    return bad, stale


def write_allow(entries):
    entries = sorted(entries, key=lambda e: (e['file'], e['rule'], e['text']))
    with open(ALLOW, 'w', encoding='utf-8', newline='\n') as f:
        f.write('# narrow_lint.py allowlist (2 Dec 2026): one JSON object a line; see the tool\'s docstring. Reason required.\n')
        for e in entries: f.write(json.dumps(e, ensure_ascii=False, sort_keys=True) + '\n')


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('--list', action='store_true', help='every hit with its allowlist state')
    ap.add_argument('--rule'); ap.add_argument('--ref'); ap.add_argument('--time', action='store_true')
    ap.add_argument('--seed', metavar='REASON', help='add every uncovered hit to the allowlist with this reason')
    ap.add_argument('--strict', action='store_true', help='stale entries fail too')
    a = ap.parse_args(argv)
    t0 = time.time()
    hits = scan(a.ref, a.rule)
    allow = load_allow()
    if a.rule: allow = [e for e in allow if e['rule'] == a.rule]
    bad, stale = compare(hits, allow)
    if a.seed:
        add = collections.Counter((h[0], h[1], h[3]) for h in bad)
        full = load_allow() + [{'rule': k[0], 'file': k[1], 'text': k[2], 'n': n, 'reason': a.seed} for k, n in add.items()]
        write_allow(full)
        print(f'narrow_lint: {len(add)} entries ({len(bad)} hits) added with the reason "{a.seed}"'); return 0
    if a.list:
        cnt = collections.Counter(h[0] for h in hits)
        print('hits by rule: ' + ', '.join(f'{k} {v}' for k, v in sorted(cnt.items())))
        badset = {(h[0], h[1], h[2]) for h in bad}
        for h in hits:
            print(f'{"NEW  " if (h[0], h[1], h[2]) in badset else "ok   "} {h[1]}:{h[2]}  {h[0]}  {h[3][:110]}')
    for k, cap, n in stale:
        print(f'stale: {k[0]} {k[1]}: "{k[2][:80]}" (allowed {cap}, found {n}): delete the entry')
    if bad:
        print(f'narrow_lint: {len(bad)} narrow-form site(s) not in {os.path.relpath(ALLOW, ROOT)}:')
        for h in bad:
            print(f'  {h[1]}:{h[2]}  {h[0]}  {h[3][:120]}')
        print('convert the site (docs/WIDE_IDS.md section 5), or add an allowlist entry with its reason (--seed REASON adds every one)')
    if a.time: print(f'({time.time() - t0:.1f} s, {len(hits)} hits, {len(allow)} entries)')
    if bad: return 1
    if stale and a.strict: return 1
    if not a.list: print(f'narrow_lint: ok ({len(hits)} hits, all in the allowlist; {len(stale)} stale)')
    return 0


if __name__ == '__main__':
    sys.exit(main())
