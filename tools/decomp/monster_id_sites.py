"""Every reader and writer of a unit record's monster id (record +0x78) and every access to the spare bytes the wide
monster id would use (+0x72, +0x73): the scanner behind docs/WIDE_MONSTER_IDS.md and docs/wide_monster_ids_sites.csv.

    python -I tools/decomp/monster_id_sites.py csv [--out FILE]      the C scan -> the site list (default docs/wide_monster_ids_sites.csv)
    python -I tools/decomp/monster_id_sites.py bin [--out FILE]      the binary scan of every function in every scene file of
                                                                     the four discs and of the engine's code -> report
    python -I tools/decomp/monster_id_sites.py spare                 the +0x72 / +0x73 check over the C (82 lines to read)
    python -I tools/decomp/monster_id_sites.py variants              the base types of the master table (variants folded)

**The C scan** (csv): every line of decomp/**/*.c that names the offset 0x78 or 120 (`[0x78]`, `+ 0x78`, `[120]`, `+ 120`,
`U_CLASS(`) and does not mark another structure; the base variable is traced back (up to 400 lines, two assignments) to a
record getter (x002_record, x002_get_unit_record, s3_unit_record, x002_record_stub, a scene's *_unit_record or MON_REC /
CHAR_REC / REC macro). The rows that need a human reading (not a record, the tables and the tokens that carry a monster
id without a literal +0x78) are in MANUAL below and in docs/wide_monster_ids_manual.csv (verdict overrides by file:line).

**The binary scan** (bin): every function of the scene files (scenes.py's finder; the functions in C and the ones left
the original's binary, told apart as cover does), the engine modules, 1ST and the 69 effect blocks. Each function is walked
with a small register tracker (constants from `mov #imm`, `mov.l/mov.w` literals, `add`; the pointer plus a constant offset;
reset at every branch target) and every memory access is turned into a (base offset, size); an access that covers 0x72,
0x73, 0x78 or 0x7F is an event. A second, cruder pass lists every immediate 0x70-0x7F (`mov #`, `add #`, a pooled word)
and every pooled address inside the unit record arrays whose offset in the record is 0x70-0x7F, so an access the tracker
loses at a branch target still shows. Events with a base that is a known absolute address are checked against the unit
arrays. Deliberate limits: a pointer carried across a branch target or through memory is not followed.
"""
import os, re, sys, csv, json, struct, argparse, collections

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
WORK = os.path.normpath(os.path.join(ROOT, '..', '..', 'Work'))
sys.path.insert(0, os.path.join(ROOT, 'tools', 'sh2'))
sys.path.insert(0, os.path.join(ROOT, 'tools', 'disc'))
sys.path.insert(0, os.path.join(ROOT, 'tools', 'text'))
sys.path.insert(0, HERE)
import disasm

DOCS = os.path.join(ROOT, 'docs')
CSV_PATH = os.path.join(DOCS, 'wide_monster_ids_sites.csv')
MANUAL_PATH = os.path.join(DOCS, 'wide_monster_ids_manual.csv')
COLUMNS = ['disc', 'area', 'file', 'line', 'function', 'address', 'field_or_table', 'kind', 'verdict', 'reach',
           'note_or_text', 'status']

# the unit record arrays (docs/WIDE_MONSTER_IDS.md 1.1): characters at 0x06033BE0 + 0xB0 id, monsters at 0x0602BAA0 + 0xB0 n
REC_ARRAYS = ((0x06033BE0, 60), (0x0602BAA0, 60))
INTEREST = (0x72, 0x73, 0x78)
NEAR = range(0x70, 0x7F)


# ---------------------------------------------------------------------------------------------------- the C scan
GETTERS = ('x002_record', 'x002_get_unit_record', 's3_unit_record', 'x002_record_stub', 'get_char_record', 'MON_REC',
           'CHAR_REC', 'unit_record', 'REC(', 'rec_of', 'x002_unit_record', '0x602A084', '0x0602A084')
OFF_RE = re.compile(r'(\[\s*(0x78|120)\s*\]|\+\s*(0x78|120)\b|U_CLASS\s*\()')
NOT_RECORD = (r'pipe_frame\s*\+\s*(0x78|120)\b', r'pcm3_w', r'MEMS32', r'\(0x61,\s*0x78\)', r'fade\(',
              r'FN1ST\(', r'mv3_w', r'pcm_w', r'\bs[12]s_\w+\s*\+\s*(0x78|120)', r'\bscs_\w+\s*\+\s*(0x78|120)',
              r'\bpds_\w+\s*\+\s*(0x78|120)', r'MEMS?(8|16|32)\(\s*(p|m|S)\s*\+\s*(0x78|120)\b',
              r'\b(g|q_|t|lead|list)\s*\[\s*(0x78|120|i \+ 0x78)\s*\]',
              r'out\[1\]\s*\+\s*120', r'(\d+\s*\*\s*(row|col|k)|(row|col|k)\s*\*\s*\d+)\s*\+\s*120', r'\bp\[120\]',
              r'\bs1st_mulfx\(', r'S\s*\+\s*120\b')
ASSIGN_RE = r'%s\s*=[^=]\s*(.*?);'
SLOT_RE = re.compile(r'\(\s*\*\(\s*\w+\s*\*\s*\)\s*\(\s*\(u8 \*\)\s*pipe_frame\s*\+\s*(0x[0-9A-Fa-f]+)\s*\)\s*\)\s*\+\s*(0x78|120)')


def c_files():
    out = []
    for dp, dn, fn in os.walk(os.path.join(ROOT, 'decomp')):
        dn[:] = [d for d in dn if d not in ('presets', 'include', 'drv68k')]
        for f in fn:
            if f.endswith('.c'): out.append(os.path.join(dp, f))
    return sorted(out)


def code_lines(text):
    """the file's lines with every comment (// and /* */, also across lines) blanked, line numbers kept"""
    out, depth = [], False
    for ln in text.split('\n'):
        res, i = [], 0
        while i < len(ln):
            if depth:
                j = ln.find('*/', i)
                if j < 0: i = len(ln)
                else: depth, i = False, j + 2
            elif ln.startswith('/*', i): depth, i = True, i + 2
            elif ln.startswith('//', i): break
            else: res.append(ln[i]); i += 1
        out.append(''.join(res))
    return out


def base_var(line):
    """the variable (or call, or stack slot 'pipe_frame+0xNN') the +0x78 offset is applied to"""
    m = SLOT_RE.search(line)
    if m: return 'pipe_frame + ' + m.group(1)
    m = re.search(r'U_CLASS\s*\(', line)
    if m:
        arg = balanced(line, m.end() - 1)
        return arg if '(' in arg and is_getter(arg) else (re.match(r'\s*(\w+)', arg).group(1) if re.match(r'\s*\w+', arg) else None)
    m = re.search(r'\)\s*\[\s*(0x78|120)\s*\]', line)       # call(...)[0x78], the arguments may nest
    if m:
        close = m.start()
        depth, k = 0, close
        while k >= 0:
            depth += {')': 1, '(': -1}.get(line[k], 0)
            if depth == 0: break
            k -= 1
        n = re.search(r'(\w+)\s*$', line[:k])
        if n: return n.group(1) + line[k:close + 1]
    m = re.search(r'(\w+)\s*\[\s*(0x78|120)\s*\]', line)
    if m: return m.group(1)
    m = re.search(r'\b(\w+)\s*\+\s*(0x78|120)\b', line)
    if m: return m.group(1)
    return None


def balanced(line, k):
    """the text inside the parenthesis that opens at line[k]"""
    depth = 0
    for j in range(k, len(line)):
        depth += {'(': 1, ')': -1}.get(line[j], 0)
        if depth == 0: return line[k + 1:j]
    return line[k + 1:]


def is_getter(text):
    return any(g in text for g in GETTERS)


FUNC_START = re.compile(r'^(ORIG|LIB)\(')


def trace(lines, i, var, hops=2):
    """'record' / 'record(trace)' / 'record(trace2)' / 'record(trace, earlier assignment)' / None for variable var used on
    line i. Walks back (not line i itself, up to 400 lines, not past the function's first line) over the assignments of var:
    the nearest one a getter's result -> 'record(trace)'; the nearest one another variable -> follow it (a second hop ->
    'record(trace2)'); otherwise a getter's result assigned earlier in the function (a branch's constant in between) ->
    'record(trace, earlier assignment)', a flow the line-order walk cannot settle: read it before relying on it."""
    if var is None: return None
    if '(' in var: return 'record' if is_getter(var) else None
    for hop in range(hops):
        if var.startswith('pipe_frame'):
            key = r'pipe_frame\s*\+\s*' + var.split('+ ')[1] + r'\s*\)\s*\)'
        else:
            key = r'\b' + re.escape(var)
        rx = re.compile(ASSIGN_RE % key)
        same = rx.search(lines[i])                 # 'if (!(r = getter(t)) || r[0x78] ...': assigned on the line itself
        if same and is_getter(same.group(1)) and same.start() < (OFF_RE.search(lines[i]).start() if OFF_RE.search(lines[i]) else 0):
            return 'record(trace)' if hop == 0 else 'record(trace2)'
        found = []
        for j in range(i - 1, max(-1, i - 400), -1):
            m = rx.search(lines[j])
            if m: found.append(m.group(1))
            if FUNC_START.match(lines[j]): break
        if not found: return None
        if is_getter(found[0]): return 'record(trace)' if hop == 0 else 'record(trace2)'
        m2 = re.match(r'\(?\s*(?:\w+\s*\*\s*\))?\s*\(?([A-Za-z_]\w*)\)?\s*(?:\+\s*\w+)?$', found[0].strip())
        if m2 and m2.group(1) != var:
            var = m2.group(1); continue
        if any(is_getter(f) for f in found[1:]): return 'record(trace, earlier assignment)'
        return None
    return None


def enclosing(lines, i):
    """(function name, address text) of the C function that holds line i (ORIG(0x...)/LIB(X, 0x...) lines, or a name)"""
    for j in range(i, -1, -1):
        m = re.match(r'^(?:ORIG\(\s*(0x[0-9A-Fa-f]+)\s*\)|LIB\(\s*\w+\s*,\s*(0x[0-9A-Fa-f]+)\s*\))\s*(.*)$', lines[j])
        if m:
            addr = (m.group(1) or m.group(2)).upper().replace('0X', '0x')
            n = re.search(r'(\w+)\s*\(', m.group(3) or (lines[j + 1] if j + 1 < len(lines) else ''))
            return (n.group(1) if n else ''), addr
        m = re.match(r'^[A-Za-z_][\w \*]*?\b(\w+)\s*\([^;]*\)\s*\{?\s*$', lines[j])
        if m and not lines[j].startswith(('if', 'for', 'while', 'switch', 'return')) and '=' not in lines[j]:
            return m.group(1), ''
    return '', ''


def kind_of(line, var):
    t = line.strip()
    if 'U_CLASS' in t: return 'compare to U_CLASS'
    if re.search(r'(\[\s*(0x78|120)\s*\]|\+\s*(0x78|120)\b)[^;=]*(==|!=|<|>|<=|>=)', t) or \
       re.search(r'(==|!=|<|>|<=|>=)\s*[^;]*(\[\s*(0x78|120)\s*\])', t): return 'compare to a constant'
    if re.search(r'(\[\s*(0x78|120)\s*\])\s*=[^=]', t) or re.search(r'\+\s*(0x78|120)\s*\)\s*=[^=]', t): return 'write'
    if re.search(r'&\s*\w*\s*\[\s*(0x78|120)\s*\]', t) or re.search(r'=\s*\(\s*\w+\s*\*\s*\)\s*\(\s*\w+\s*\+\s*(0x78|120)\b', t): return 'copy (pointer to the byte)'
    if re.search(r'\w+\s*=\s*[^;]*\[\s*(0x78|120)\s*\]', t): return 'copy to a variable'
    if re.search(r'0x19F|0x648|\+\s*415|msg', t): return 'index (message text)'
    return 'pass to a call'


def disc_of(path):
    p = os.path.relpath(path, os.path.join(ROOT, 'decomp')).replace('\\', '/')
    return {'s1': 'S1', 's2': 'S2', 'pd': 'PD'}.get(p.split('/')[0], 'S3'), p


SET_RE = re.compile(r'\bMON_SET_ID\s*\(')
ACCESSOR_RE = re.compile(r'\bMON_(ID|LEGACY)\s*\(')
CAST_RE = re.compile(r'^\(\s*[A-Za-z_][\w ]*\*\s*\)\s*')


def normalise(line):
    """phase 2 (WIDE_MONSTER_IDS.md section 5): a converted site reads MON_ID(r) / MON_LEGACY(r), which is r[0x78] with the
    switch off; the scan reads the line as the original's expression so a converted site stays in the list. Returns the
    line with every accessor call turned back into r[0x78] (a cast on the argument dropped: the load's type is the
    accessor's pointer's) and the set of accessors found."""
    found = set()
    while True:
        w = SET_RE.search(line)           # phase 3: MON_SET_ID(rec, id) is the original's rec[0x78] = id
        if w:
            arg = balanced(line, w.end() - 1)
            depth, cut = 0, None
            for j, ch in enumerate(arg):
                depth += {'(': 1, ')': -1}.get(ch, 0)
                if ch == ',' and depth == 0: cut = j
            rec, val = arg[:cut].strip(), arg[cut + 1:].strip()
            found.add('SET_ID')
            end = w.end() + len(arg) + 1
            line = line[:w.start()] + rec + '[0x78] = ' + val + line[end:]
            continue
        m = ACCESSOR_RE.search(line)
        if not m: return line, found
        found.add(m.group(1))
        arg = balanced(line, m.end() - 1).strip()
        end = m.end() + len(balanced(line, m.end() - 1)) + 1
        inner = CAST_RE.sub('', arg)
        if not (re.fullmatch(r'\w+', inner) or inner.endswith(')')): inner = '(' + inner + ')'
        line = line[:m.start()] + inner + '[0x78]' + line[end:]


def c_rows():
    rows = []
    for path in c_files():
        disc, rel = disc_of(path)
        raw = code_lines(open(path, encoding='utf-8', errors='replace').read())
        norm = [normalise(l) for l in raw]
        lines = [n[0] for n in norm]
        scene = '/scenes/' in rel
        lib = os.path.basename(path).startswith('lib')
        area = ('scene library' if lib else 'scene') if scene else ('1ST/other' if 'banks.c' in rel or '1st' in rel else 'engine')
        for i, code in enumerate(lines):
            if not OFF_RE.search(code): continue
            fn, addr = enclosing(lines, i)
            if code.lstrip().startswith('#define U_CLASS'):
                verdict, kind, reach, field = 'record', 'compare to U_CLASS', 'can be a monster (unverified per site)', 'record +0x78'
            elif any(re.search(p, code) for p in NOT_RECORD):
                verdict, kind, reach = 'other', 'not a unit record', 'n/a'
                field = '+0x78 of another structure'
            else:
                var = base_var(code)
                v = trace(lines, i, var)
                if v: verdict = v
                elif var and re.search(r'\b(MON_REC|CHAR_REC|REC)\b|unit_record', var): verdict = 'record (REC macro, by name)'
                else: verdict = 'unresolved'
                kind, reach, field = kind_of(code, var), 'can be a monster (unverified per site)', 'record +0x78'
            acc = norm[i][1]
            status = (('phase 3: the writer, MON_SET_ID' if 'SET_ID' in acc else 'phase 2: converted to ' + ' and '.join('MON_' + a for a in sorted(acc)))) if acc else ''
            rows.append(dict(disc=disc, area=area, file='decomp/' + rel, line=i + 1, function=fn, address=addr,
                             field_or_table=field, kind=kind, verdict=verdict, reach=reach,
                             note_or_text=raw[i].strip()[:140], status=status))
    return rows


def load_manual():
    """docs/wide_monster_ids_manual.csv, the human part of the site list (read by the scan, never written by it): rows with
    the verdict 'manual' (sites with no literal +0x78: the tables, the placement slots) go in as they are; rows with the
    verdict 'override' (keyed by file and line) replace the scan's verdict ('set_verdict'), reach, kind and field."""
    if not os.path.exists(MANUAL_PATH): return [], {}
    manual, over = [], {}
    for r in csv.DictReader(open(MANUAL_PATH, encoding='utf-8', newline='')):
        if r['verdict'] == 'override': over[(r['file'], str(r['line']))] = r
        else: manual.append(r)
    return manual, over


def sites():
    rows = c_rows()
    manual, over = load_manual()
    used = set()
    for r in rows:
        o = over.get((r['file'], str(r['line'])))
        if o:
            used.add((r['file'], str(r['line'])))
            if o.get('set_verdict'): r['verdict'] = o['set_verdict']
            for k in ('reach', 'kind', 'field_or_table', 'status'):
                if o.get(k): r[k] = o[k]
    stale = [k for k in over if k not in used]
    return rows + manual, stale


def cmd_csv(a):
    out, stale = sites()
    path = a.out or CSV_PATH
    with open(path, 'w', encoding='utf-8', newline='\n') as f:
        w = csv.DictWriter(f, COLUMNS, lineterminator='\n'); w.writeheader()
        for r in out: w.writerow({k: r.get(k, '') for k in COLUMNS})
    c = collections.Counter(r['verdict'] for r in out)
    print(f'{len(out)} rows -> {path}:', dict(c))
    if stale: print('overrides that no longer match a scanned line (file, line):', stale)


# ------------------------------------------------------------------------------------------------- the binary scan
def rec_offset(addr):
    """offset inside a unit record when addr lies in a record array, else None"""
    for base, n in REC_ARRAYS:
        if base <= addr < base + 0xB0 * n: return (addr - base) % 0xB0
    return None


GETTER_CALLEES = (0x0602A084,)       # X002 export 11: x002_record (unit index -> record pointer)


class Walker:
    """a function's instructions with a register tracker. A register holds (tag, value): 'K' a constant; 'REC' a pointer
    into a unit record (value: the offset inside the record; an array base plus an unknown index); 'REC~' the same after
    an unknown register was added; 'RG' the record getter's result; 'A<n>' the register's value at function entry (an
    argument); 'L<pc>' a pointer loaded from memory at pc; 'R<pc>' another call's result; 'U' unknown. Reset to the entry
    state at every branch target. Events: (pc, 'acc'|'imm'|'pool', offset, size, text); an 'acc' event's text starts with
    the base's tag."""

    def __init__(self, word, lit_long, lit_word):
        self.word, self.lit_long, self.lit_word = word, lit_long, lit_word

    def events(self, code):
        pcs = sorted(code)
        ins = {pc: disasm.decode(self.word(pc), pc) for pc in pcs}
        targets = {i.target for i in ins.values() if i.target is not None and i.kind in ('cbr', 'br')}
        out = []
        entry = {n: (f'A{n}', 0) for n in (4, 5, 6, 7)}
        st = dict(entry)
        R = lambda s: int(s[1:])
        isreg = lambda p: len(p) > 1 and p[0] == 'r' and p[1:].isdigit()
        recbase = lambda v: rec_offset(v & 0xFFFFFFFF)
        RECS = ('REC', 'REC~', 'RG')

        def get(n): return st.get(n, ('U', 0))

        def addr_of(expr):
            m = re.match(r'@\((\d+),r(\d+)\)$', expr)
            if m:
                t, v = get(int(m.group(2))); return (t, v + int(m.group(1)))
            m = re.match(r'@\(r0,r(\d+)\)$', expr)
            if m:
                (ta, va), (tb, vb) = get(0), get(int(m.group(1)))
                if ta == 'K' and tb == 'K': return ('K', va + vb)
                if ta == 'K': return (tb, vb + va)
                if tb == 'K': return (ta, va + vb)
                return None
            m = re.match(r'@(?:-)?r(\d+)\+?$', expr)
            if m: return get(int(m.group(1)))
            return None

        for pc in pcs:
            if pc in targets:                  # the entry state; constants kept in the callee-saved registers
                st = {**entry, **{n: v for n, v in st.items() if n >= 8 and v[0] == 'K'}}
            i = ins[pc]
            mn, ops = i.mn, i.ops
            parts = [p.strip() for p in re.split(r',(?![^()]*\))', ops)] if ops else []
            size = {'b': 1, 'w': 2, 'l': 4}.get(mn[-1]) if mn.startswith('mov.') else None
            acc = None
            if size and len(parts) == 2:
                for k, p in enumerate(parts):
                    if p.startswith('@') and 'pc' not in p and '0x' not in p and 'gbr' not in p:
                        acc = (k, p); break
            if acc:
                ad = addr_of(acc[1])
                if ad:
                    tag, off = ad
                    if tag == 'K':
                        ro = recbase(off)
                        if ro is not None: tag, off = 'REC', ro
                    if tag not in ('K', 'U'):
                        for t in INTEREST:
                            if off <= t < off + size:
                                out.append((pc, 'acc', t, size, f'{tag if tag[0] in "RA" else "L" if tag[0] == "L" else tag} '
                                            f'{mn} {ops} (offset {off:#x}{", read" if acc[0] == 0 else ", write"})'))
            # the register effects
            if mn == 'mov' and parts and parts[0].startswith('#'):
                v = int(parts[0][1:]); st[R(parts[1])] = ('K', v)
                if v in NEAR or (v & 0xFF) in NEAR and v < 0: out.append((pc, 'imm', v & 0xFF, 0, f'{mn} {ops}'))
            elif mn == 'add' and parts and parts[0].startswith('#'):
                v = int(parts[0][1:]); n = R(parts[1]); t, x = get(n)
                st[n] = (t, x + v) if t != 'U' else ('U', 0)
                if v in NEAR: out.append((pc, 'imm', v, 0, f'{mn} {ops}'))
            elif mn == 'mov' and len(parts) == 2 and isreg(parts[0]) and isreg(parts[1]):
                st[R(parts[1])] = get(R(parts[0]))
            elif mn == 'add' and len(parts) == 2 and isreg(parts[0]) and isreg(parts[1]):
                (ta, va), (tb, vb) = get(R(parts[0])), get(R(parts[1])); n = R(parts[1])
                if ta == 'K' and tb == 'K': st[n] = ('K', va + vb) if recbase(va + vb) is None else ('K', va + vb)
                elif ta == 'K' and recbase(va) is not None and tb != 'U': st[n] = ('REC~', recbase(va))
                elif tb == 'K' and recbase(vb) is not None and ta != 'U': st[n] = ('REC~', recbase(vb))
                elif ta == 'K' and tb != 'U': st[n] = (tb, vb + va)
                elif tb == 'K' and ta != 'U': st[n] = (ta, va + vb)
                elif ta in RECS and tb == 'U' or tb in RECS and ta == 'U': st[n] = ('REC~', va if ta in RECS else vb)
                else: st[n] = ('U', 0)
            elif i.lit is not None and mn.startswith('mov'):
                v = self.lit_long(i.lit) if i.litsize == 4 else self.lit_word(i.lit)
                n = R(parts[-1])
                if i.litsize == 2 and v & 0x8000: v -= 0x10000
                st[n] = ('K', v)
                if v in NEAR: out.append((pc, 'pool', v, 0, f'{mn} {ops} = {v:#x}'))
                ro = recbase(v)
                if ro is not None and ro in NEAR: out.append((pc, 'pool', ro, 0, f'{mn} {ops} = {v:#x} (record offset {ro:#x})'))
            elif mn in ('extu.b', 'extu.w', 'exts.b', 'exts.w') or mn.startswith('mov.') and '@' in (parts[0] if parts else ''):
                if parts and isreg(parts[-1]):
                    if mn.startswith('ext'): st[R(parts[-1])] = ('U', 0)
                    elif mn == 'mov.l' and '@' in parts[0]: st[R(parts[-1])] = (f'L{pc:x}', 0)
                    else: st[R(parts[-1])] = ('U', 0)
                if parts and parts[0].endswith('+') and parts[0][1:-1].startswith('r'):
                    n = R(parts[0][1:-1]); t, x = get(n)
                    if t != 'U': st[n] = (t, x + (size or 4))
                elif len(parts) == 2 and parts[1].startswith('@-r'):
                    n = R(parts[1][2:]); t, x = get(n)
                    if t != 'U': st[n] = (t, x - (size or 4))
            elif mn in ('jsr', 'bsr', 'bsrf'):
                callee = None
                if mn == 'jsr':
                    t, x = get(R(parts[0][1:]))
                    if t == 'K': callee = x & 0xFFFFFFFF
                for n in range(0, 8): st[n] = ('U', 0)
                st[0] = ('RG', 0) if callee in GETTER_CALLEES else (f'R{callee:x}' if callee else f'R?{pc:x}', 0)
            elif mn == 'mova':
                st[0] = ('K', i.target)
            elif mn in ('shll', 'shll2', 'shll8', 'shll16', 'shlr', 'shlr2', 'shlr8', 'shlr16', 'shar', 'shal', 'neg', 'not',
                        'sub', 'subc', 'and', 'or', 'xor', 'swap.b', 'swap.w', 'mulu.w', 'muls.w', 'addc', 'addv', 'div1',
                        'rotl', 'rotr', 'rotcl', 'rotcr', 'dt', 'sts', 'movt', 'stc', 'xtrct', 'negc', 'mul.l', 'sts.l'):
                if parts and isreg(parts[-1]): st[R(parts[-1])] = ('U', 0)
            elif mn.startswith(('and', 'or', 'xor')) and ops.endswith('r0'): st[0] = ('U', 0)
            elif parts and isreg(parts[-1]) and not mn.startswith(('cmp', 'tst')) \
                    and not mn.startswith(('mov.', 'jmp', 'lds', 'ldc')):
                st[R(parts[-1])] = ('U', 0)
        return out


def module_walker(data, base):
    def word(pc): return struct.unpack_from('>H', data, pc - base)[0]
    def lit_long(a): return struct.unpack_from('>I', data, a - base)[0] if base <= a < base + len(data) - 3 else 0
    def lit_word(a): return struct.unpack_from('>H', data, a - base)[0] if base <= a < base + len(data) - 1 else 0
    return Walker(word, lit_long, lit_word)


def classify_events(ev):
    """summary of one function's events"""
    c = collections.Counter()
    for pc, kind, off, size, txt in ev:
        c[(kind, off)] += 1
    return c


def scene_status(sc, lib, scenes, file):
    """{function address: 'C' | 'original'} the way scenes.cover tells them (cover's own rule)"""
    blocks = scenes.block_sigs(sc, lib)
    present, _, problems, _ = scenes.resolve(sc, lib, file)
    linked = {a for v in present.values() for a in v} | scenes.tails(sc, lib, file, present)
    own = scenes.own_addresses(file, sc.disc)
    out = {}
    for a, f in sc.funcs[file].items():
        out[a] = 'C' if a in linked or a in own else 'original'
    return out


def scan_scenes(disc):
    import scenes
    scenes.set_disc(disc)
    sc, lib = scenes.Scenes(), scenes.Library()
    res = []
    for file in sorted(sc.data):
        d = sc.data[file]
        wk = module_walker(d, scenes.BASE)
        status = scene_status(sc, lib, scenes, file)
        for a, f in sorted(sc.funcs[file].items()):
            ev = wk.events(f['code'])
            res.append(dict(disc=disc, file=file, addr=a, size=f['size'], status=status[a], events=ev,
                            kind='scene'))
    return res


def setup_base(path):
    for ln in open(path, encoding='utf-8'):
        if ln.startswith('BASE '): return int(ln.split()[1], 16)
    return None


def scan_engine():
    res = []
    s3 = os.path.join(WORK, 'S3')
    for fn in sorted(os.listdir(s3)):
        if not fn.endswith('.BIN') or not os.path.exists(os.path.join(s3, fn + '.setup')): continue
        base = setup_base(os.path.join(s3, fn + '.setup'))
        d = open(os.path.join(s3, fn), 'rb').read()
        res += scan_blob('S3', fn, d, base, 'engine')
    ed = os.path.join(s3, 'effect')
    for fn in sorted(os.listdir(ed)):
        if fn.endswith('.BIN'):
            res += scan_blob('S3', 'effect/' + fn, open(os.path.join(ed, fn), 'rb').read(), 0x06048D00, 'effect')
    return res


def scan_blob(disc, name, data, base, kind):
    m = disasm.Module(data, base)
    m.find_functions()
    wk = module_walker(data, base)
    res, covered = [], set()
    for e, f in sorted(m.funcs.items()):
        covered.update(f['code'])
        ev = wk.events(f['code'])
        res.append(dict(disc=disc, file=name, addr=e, size=2 * len(f['code']), status='original image', events=ev, kind=kind))
    # the crude pass over every halfword outside the functions found: an immediate in the target set there is data or an
    # unfound function; listed so none is left unseen
    pools = set()
    for f in m.funcs.values():
        for a, sz in f['lits'].items(): pools.update(range(a, a + sz, 2))
    stray = []
    for off in range(0, len(data) - 1, 2):
        pc = base + off
        if pc in covered or pc in pools: continue
        w = struct.unpack_from('>H', data, off)[0]
        if (w >> 12) in (0xE, 7) and (w & 0xFF) in (0x72, 0x73): stray.append((pc, f'.word {w:04X}'))
    if stray: res.append(dict(disc=disc, file=name, addr=0, size=0, status='stray', events=[(p, 'stray', 0, 0, t) for p, t in stray], kind=kind))
    return res


def run_bin(discs):
    res = []
    for d in discs:
        res += scan_scenes(d)
    res += scan_engine()
    return res


def summarize(res):
    by = collections.defaultdict(lambda: collections.Counter())
    for r in res:
        k = (r['disc'], r['kind'], r['status'])
        by[k]['functions'] += 1
        by[k]['bytes'] += r['size']
        offs = {off for _, kind, off, _, _ in r['events'] if kind in ('acc', 'abs')}
        for t in INTEREST:
            if t in offs: by[k][f'fn+{t:#x}'] += 1
        if any(kind in ('imm', 'pool') and off in (0x72, 0x73) for _, kind, off, _, _ in r['events']): by[k]['imm72/73'] += 1
        if r['status'] == 'stray' : by[k]['stray'] += 1
    return by


def manifest_kept(disc):
    """the 'N kept original' totals of the build manifests in Work/decomp_build/<disc>/scenes/*.BIN.txt (files, functions);
    a build's own count: the manifests are from different builds (packed or not), so this is a reference only"""
    d = os.path.join(WORK, 'decomp_build', disc, 'scenes')
    n = f = 0
    if os.path.isdir(d):
        for fn in os.listdir(d):
            if fn.endswith('.BIN.txt'):
                m = re.search(r'(\d+) kept original', open(os.path.join(d, fn), encoding='utf-8', errors='replace').readline())
                if m: n += int(m.group(1)); f += 1
    return f, n


RECORD_TAGS = ('REC', 'REC~', 'RG')


def cmd_bin(a):
    discs = [d for d in a.discs.split(',') if d]
    res = run_bin(discs)
    out = a.out or os.path.join(DOCS, 'wide_monster_ids_binary.txt')
    L = []
    P = L.append
    P('Binary scan of every function (tools/decomp/monster_id_sites.py bin): the original images, so every function whether')
    P('its C is linked or not: the scene files of S3, S1, S2, PD (S1, S2 and PD from the ported banks with the translation')
    P('undone), the engine modules X001-X046 and 1ST of S3, the 69 EFFECT.BIN blocks.')
    P('')
    P('1. Functions per group (status: C = the C of the build replaces it; original = no C: left as the disc has it)')
    by = summarize(res)
    for k in sorted(by):
        P(f'   {k[0]:3s} {k[1]:7s} {k[2]:15s} ' + ' '.join(f'{n}={v}' for n, v in sorted(by[k].items())))
    for d in discs:
        f, n = manifest_kept(d)
        orig = sum(1 for r in res if r['disc'] == d and r['kind'] == 'scene' and r['status'] == 'original')
        P(f'   {d}: functions with no C at all {orig}; the build manifests (Work/decomp_build/{d}/scenes) say "kept original" '
          f'for {n} functions in {f} files (a C function whose build left the disc code in its slot: its C is in the C scan)')
    P('')
    rec = [(r, e) for r in res for e in r['events'] if e[1] == 'acc' and e[2] in (0x72, 0x73) and e[4].split(' ')[0] in RECORD_TAGS]
    P(f'2. Accesses at +0x72 / +0x73 (any size) through a pointer the tracker knows is a unit record (the record getter\'s result,')
    P(f'   or a record array\'s address): {len(rec)}')
    for r, e in rec: P(f'   {r["disc"]} {r["file"]} fn {r["addr"]:08X} {e[0]:08X} {e[4]}')
    P('')
    oth = [(r, e) for r in res for e in r['events'] if e[1] == 'acc' and e[2] in (0x72, 0x73) and e[4].split(' ')[0] not in RECORD_TAGS]
    P(f'3. Other accesses that cover +0x72 / +0x73 (base tag: A<n> = an argument register, L = a pointer loaded from memory,')
    P(f'   R<addr> = the result of the call to <addr>): {len(oth)} events, all of them {sorted({e[3] for r, e in oth})}-byte accesses at offset 0x70 (the')
    P('   word +0x70..+0x73) and none a byte or halfword at +0x72 / +0x73. +0x70 of an object is its callback pointer')
    P('   (x005.c 1098, x007.c 687: `o + 112`), a model has counters at +0x70 / +0x72 (x014.c 6858). The calls whose results carry the word:')
    callees = collections.Counter(e[4].split(' ')[0] for r, e in oth)
    for k, v in sorted(callees.items(), key=lambda kv: -kv[1]): P(f'   {k:12s} {v}')
    P('   every event:')
    seen = set()
    for r, e in oth:
        key = (r['disc'], r['file'], e[0], e[4])
        if key in seen: continue
        seen.add(key)
        P(f'   {r["disc"]} {r["file"]} fn {r["addr"]:08X} {e[0]:08X} {e[4]}')
    P('')
    P('4. Pointers formed with `add #114` / `add #115` (the other way to reach +0x72 / +0x73) and `mov #114/#115` immediates')
    c = collections.Counter()
    for r in res:
        for e in r['events']:
            if e[1] in ('imm', 'pool') and e[2] in (0x72, 0x73): c[(r['kind'], e[1], e[4].split(' ')[0], e[2])] += 1
    for k, v in sorted(c.items()): P(f'   {v:4d} {k}')
    P('   the `add` ones (every one read in its context):')
    for r in res:
        for e in r['events']:
            if e[1] == 'imm' and e[2] in (0x72, 0x73) and e[4].startswith('add'):
                P(f'   {r["disc"]} {r["file"]} fn {r["addr"]:08X} {e[0]:08X} {e[4]}')
    P('')
    P('5. Words outside the functions found that decode as `mov #0x72/0x73` or `add #0x72/0x73` (data: ASCII text pairs)')
    for r in res:
        if r['status'] == 'stray': P(f'   {r["disc"]} {r["file"]}: {len(r["events"])} halfwords')
    P('')
    P('6. Functions with no C that touch +0x78 (every scene function of the four discs without C is in this list)')
    for r in res:
        if r['kind'] == 'scene' and r['status'] == 'original':
            sel = [e for e in r['events'] if e[2] == 0x78]
            P(f'   {r["disc"]} {r["file"]} {r["addr"]:08X} size {r["size"]}: ' + (', '.join(f'{e[0]:08X} {e[4]}' for e in sel) if sel else 'no +0x78 access'))
    open(out, 'w', encoding='utf-8', newline='\n').write('\n'.join(L) + '\n')
    json.dump([dict(r, events=[list(e) for e in r['events']]) for r in res if r['events']],
              open(os.path.join(os.environ.get('TMP', '.'), 'monster_id_bin.json'), 'w'))
    print('\n'.join(L[:L.index('') + 1]), f'\n   records at +0x72/+0x73: {len(rec)}; other: {len(oth)}\n-> {out}')


def cmd_spare(a):
    import scenes
    rows = c_rows()
    print('C: records rows', len(rows))
    # the literal offset families over the C: every 0x72, 0x73, 0x70 word, +0x7F in an access shape
    # an index or an addition with the offset on either side: [k + 115], + 0x73, 114 +, [0x72] ... (0x7F / 127 too)
    rx = re.compile(r'(\[[^\]]*\b(0x7[23F]|11[45]|127)\b[^\]]*\]|[+-]\s*(0x7[23F]|11[45]|127)\b|\b(0x7[23F]|11[45]|127)\s*[+-])')
    hits = []
    for path in c_files():
        for i, ln in enumerate(open(path, encoding='utf-8', errors='replace').read().split('\n')):
            code = re.sub(r'/\*.*?\*/', '', ln.split('//')[0])
            if rx.search(code): hits.append((os.path.relpath(path, ROOT).replace(os.sep, '/'), i + 1, code.strip()[:120]))
    out = a.out or os.path.join(os.environ.get('TMP', '.'), 'monster_id_spare_c.txt')
    with open(out, 'w', encoding='utf-8', newline='\n') as f:
        for h in hits: f.write('%s:%d: %s\n' % h)
    print(len(hits), 'C lines with an offset 0x72 / 0x73 / 0x7F / 114 / 115 / 127 shape ->', out)


# ---------------------------------------------------------------------------------------------------- variants
SPECIAL_S3_IDS = {0x6A, 0xA4, 0x76, 0x46, 0x6C, 0xB5, 0x91, 0xA2, 0xA6, 0xB9, 0xBB, 0x9E, 0xA3, 119, 87, 0x70, 0x80, 0xA7,
                  0x9C, 0x90, 0xB7, 0xBC, 0xA5, 0x97}      # the ids engine and scene code name (docs/WIDE_MONSTER_IDS.md 1.3, 4.1)


def cmd_variants(a):
    """base types of the master table (docs/WIDE_MONSTER_IDS.md 9.4): a type is a variant of another when name, look (sprite
    set, model, the four category bits: its own or inherited through based_on) and movement type are the same; the rows whose
    look is unknown (S1/S2-only types) fold by name and movement type"""
    p = os.path.join(WORK, 'data', 'merged', 'monster_types.csv')
    r = list(csv.DictReader(open(p, encoding='utf-8')))
    byid = {x['sf3sync_id']: x for x in r}

    def look(x, depth=0):
        if x['sprite_index'] != '':
            return tuple(x[c] for c in ('sprite_index', 'model', 'creature_magic', 'creature_holy', 'creature_demon', 'creature_vandal'))
        b = x['based_on']
        return look(byid[b], depth + 1) if b and b in byid and depth < 5 else None
    groups = collections.defaultdict(list)
    for x in r:
        l = look(x)
        k = (x['name'], l, x['movement_type']) if l else ('unknown look', x['name'], x['movement_type'],
                                                          x['sf3sync_id'] if x['name'] in ('?', '???') else '')
        groups[k].append(x)
    known = [x for x in r if look(x)]
    print(f'{len(r)} types, {len({x["name"] for x in r})} names; {len(known)} rows with a known look make '
          f'{len({k for k in groups if k[0] != "unknown look"})} base types; {len(r) - len(known)} rows of unknown look make '
          f'{sum(1 for k in groups if k[0] == "unknown look")} more')
    print('base types:', len(groups), '(if every unknown-look row were its own base:',
          len({k for k in groups if k[0] != 'unknown look'}) + len(r) - len(known), '; one per name:', len({x['name'] for x in r}), ')')
    print('groups with more than one member:', sum(1 for g in groups.values() if len(g) > 1), '; rows that are variants:',
          sum(len(g) - 1 for g in groups.values()))
    pinned = sum(1 for g in groups.values() if {int(x['S3_id'], 16) for x in g if x['S3_id']} & SPECIAL_S3_IDS)
    print('groups holding an id that engine or scene code names:', pinned)
    for k, g in groups.items():
        sp = {int(x['S3_id'], 16) for x in g if x['S3_id']} & SPECIAL_S3_IDS
        if len(sp) > 1: print('  more than one named id in one group (needs separate bases):', k[0], sorted(sp))


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('cmd', choices=['csv', 'bin', 'spare', 'variants'])
    ap.add_argument('--out')
    ap.add_argument('--discs', default='S3,S1,S2,PD')
    a = ap.parse_args()
    {'csv': cmd_csv, 'bin': cmd_bin, 'spare': cmd_spare, 'variants': cmd_variants}[a.cmd](a)


if __name__ == '__main__':
    main()
