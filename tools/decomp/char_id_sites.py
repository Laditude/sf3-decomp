"""Every place the C depends on the character count or the character id range: the scanner behind docs/EXTENDED_CHARACTERS.md
and docs/extended_characters_sites.csv (the Extension "Extended characters", plan step 1).

    python -I tools/decomp/char_id_sites.py csv [--out FILE]    the C scan -> the site list (default docs/extended_characters_sites.csv)
    python -I tools/decomp/char_id_sites.py summary             the counts by kind, file and verdict (what the plan doc quotes)
    python -I tools/decomp/char_id_sites.py funcs ADDR...       the function (ORIG address) that holds each RAM address, per module C

What it finds (text scan of the C of the engine modules, 1ST, EFFECT.BIN and the scene C of all four discs; comments stripped):
  range    a comparison with 59, 60, 61 (also 0x3B-0x3D): "id <= 59" (the last character), "id > 60", "k == 60" (the leader alias or the
           turn list's end mark), "n < 60" (a count)
  loop     the same as the bound of a for loop
  buffer   an array declaration of 60-64, 74, 76, 78, 120, 121 or 127 elements (a member list is 60 ids + the end mark, so [61]-[62])
  define   #define NAME 60 where NAME says CHAR / MEMBER / UNIT / ROSTER / FORCE (SK_CHARS)
  count    N * 60 or 60 * N in the modules and headers: a table or loop sized by the count (a save region, a table of 60 rows)
  speaker  x022_say(60, ...): the current leader as a speaker (the scenes)
  table    a literal of the address of a per-character table or array (REGISTRY_SITES.md 2.4: records, nibbles' flags, friendship,
           class rows, start rows, sprites, models, faces, support types, hero list ...)
  record   a literal base of the record array (0x06033BE0, CHAR_REC) or the record size 0xB0 in a multiply
  call     a call of a function that takes or returns a character id, a force nibble, a member list or a friendship value

verdict (a scan's, never a human's; docs/EXTENDED_CHARACTERS.md 1.3 says which rows were read):
  site     the function also uses the character API (x002_record, x002_members, x002_friend*, x002_nibble*, the force calls ...), so
           the literal is almost certainly a character id or count
  check    the function never touches the character API: the literal is probably a frame count, a coordinate or a monster id
           (60 frames, "id - 128 <= 59"); listed so that none is lost
  accessor a call that follows the accessor's own redirect; nothing at the call changes unless it passes a buffer or a count
in_registry_sites is 1 when REGISTRY_SITES.md names the function (its short name after the module prefix) or the scene file.
"""
import os, re, sys, csv, collections, argparse

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
DOCS = os.path.join(ROOT, 'docs')
CSV_PATH = os.path.join(DOCS, 'extended_characters_sites.csv')
COLUMNS = ['disc', 'area', 'file', 'line', 'function', 'address', 'kind', 'literal', 'lhs', 'verdict', 'in_registry_sites', 'text']

# areas: (disc, area, directory relative to the repo, recursive)
AREAS = [
    ('S3', 'module', 'decomp/s3', False),
    ('S3', 'effect', 'decomp/s3/effect', False),
    ('S3', 'scene', 'decomp/s3/scenes', False),
    ('S1', 'scene', 'decomp/s1/scenes', False),
    ('S2', 'scene', 'decomp/s2/scenes', False),
    ('PD', 'scene', 'decomp/pd/scenes', False),
    ('PD', 'module', 'decomp/pd', False),
    ('S3', 'header', 'decomp/include', False),     # the inline code of the newer features (save_unified.h, skill_state.h, ...)
]

CMP_VALUES = r'(?:59|60|61|0x3[bBcCdD])'
RE_CMP = re.compile(r'([A-Za-z_][\w]*(?:\[[^\]\n]*\])?(?:->\w+|\.\w+)?)\s*(<=|>=|==|!=|<|>)\s*(' + CMP_VALUES + r')\b(?![\w.])')
RE_FOR = re.compile(r'\bfor\s*\(')
RE_BUF = re.compile(r'\b(?:s8|u8|s16|u16|s32|u32|int|char|short|long)\s+\**([A-Za-z_]\w*)\s*\[\s*(60|61|62|63|64|74|76|78|120|121|127)\s*\]')
RE_DEF = re.compile(r'#\s*define\s+(\w*(?:CHAR|MEMBER|UNIT|ROSTER|FORCE)\w*)\s+\(?\s*(59|60|61|0x3[bBcCdD])\b')
RE_MUL = re.compile(r'(?<![\w.])(60)\s*\*\s*[A-Za-z_(]|[A-Za-z_)]\s*\*\s*(60)\b(?![\w.])')
RE_SAY = re.compile(r'\bx022_say(?:_at)?\s*\(\s*60\s*,')
RE_REC = re.compile(r'\b0x06033[bB][eE]0\b|\bCHAR_REC\s*\(|\*\s*0xB0\b|\b0xB0\s*\*')

# per-character tables and arrays: address -> what (REGISTRY_SITES.md 2.4, checked against the C by this scan's own hits)
TABLES = {
    0x06033BE0: 'character records (60 x 0xB0)', 0x060312A0: 'monster records (60 x 0xB0, 0x80-0xBB)',
    0x06030EF0: 'scratch record (unit 127)', 0x06030FA0: 'event flags (force nibbles in bytes 0-0x1D)',
    0x060304E0: 'friendship points (1,770 B)', 0x0608736C: 'X013 pair growth rates', 0x06087278: 'X013 support types',
    0x06079030: 'X033 class rows (0x7B x 142)', 0x0604D7F4: 'X031 class rows (copy)', 0x0607D4E6: 'X033 start rows (0x20 x 59)',
    0x0605C650: 'X007 battle sprite rows (28 x 60)', 0x06075EE0: 'X022 cutscene sprite rows (28 x 60)',
    0x0605B0F4: 'X008 field-walk sprite rows (3 leaders)', 0x0606255C: 'HQ sprite rows (28 x 60)', 0x060619C8: 'X1KANSHO sprite rows',
    0x0605D840: 'X007 loaded sprite sets (4 x 60)', 0x0609AA00: 'X014 combat models (12 x 59)', 0x0607E304: 'X044 menu models (12 x 59)',
    0x060765B0: 'X022 dialogue faces (12 x 300)', 0x0608D8C8: 'X017 FACE64 table', 0x0605B374: 'X008 FACE64 table',
    0x06079894: 'X025 FACE64 table', 0x0607EDC0: 'X026 FACE32 table (64 x 4)', 0x06097844: 'X032 FACE32 table (64 x 4)',
    0x0602D544: 'X002 hero list', 0x0609AECA: 'X014 miss-kind list', 0x0605D714: 'X007 unit sounds',
    0x0028E1F4: 'X024 promotion table', 0x06036520: 'item byte-counter index (follows the records)',
    0x0605DCD0: 'X007 unit object table (192 slots)', 0x060B2000: 'X013 level-up snapshot (120 entries)',
}
RE_HEX = re.compile(r'\b0[xX]([0-9A-Fa-f]{6,8})\b')

# the character API: a function that calls any of these handles character ids
API = [
    'x002_record', 'x002_get_unit_record', 'x002_members', 'x002_member_list', 'x002_friend_points', 'x002_friend_add',
    'x002_friend_set', 'x002_nibble', 'x002_nibble_set', 'x002_force_join', 'x002_reserve_leave', 'x002_reserve_enter',
    'x002_force_group', 'x002_force_fit', 'x002_force_fit_export', 'x002_eff_level', 'x002_class_tier', 'x002_portrait',
    'x002_leader', 'x002_recompute', 'x002_hp_add', 'x002_mp_add', 'x002_max_hp_add', 'x002_max_mp_add', 'x002_attack_add',
    'x002_defence_add', 'x002_agility_add', 'x002_move_add', 'x002_stat18_add', 'x002_weapon_slot', 'x002_skill_entry',
    'x002_skill_add', 'x002_spell_learn', 'x002_record_save', 'x002_record_load', 'x007_unit_obj', 'x007_char_sprite',
    'x002_record_stub', 'x002_members_stub', 'x033_set_class', 'x033_class_row', 'x031_class_row', 'x013_friend', 'x013_pair_rate', 'x013_support', 'REC(', 'CHAR_REC(',
]
RE_API = re.compile(r'\b(?:' + '|'.join(re.escape(a.rstrip('(')) for a in API) + r')\b|\bREC\s*\(|\bCHAR_REC\s*\(')
CALLS = {   # name -> what it takes or returns
    'x002_members': 'member list: buffer + mode', 'x002_nibble': 'force nibble (flag = 4 x id)', 'x002_nibble_set': 'force nibble set',
    'x002_force_join': 'joins a character', 'x002_reserve_leave': 'out of the reserve', 'x002_reserve_enter': 'into the reserve',
    'x002_force_group': 'a character\'s group', 'x002_force_fit': 'active force resized', 'x002_force_fit_export': 'active force resized',
    'x002_friend_points': 'friendship of a pair', 'x002_friend_add': 'friendship + d', 'x002_friend_set': 'friendship set',
    'x002_portrait': 'portrait by id (60 = leader)', 'x002_eff_level': 'effective level (id <= 59 tier rule)',
    'x002_class_tier': 'class tier',
}
RE_CALL = re.compile(r'\b(' + '|'.join(CALLS) + r')\s*\(')
SKIP_NAMES = {'if', 'for', 'while', 'switch', 'return', 'sizeof', 'else', 'do'}


def strip_comments(lines):
    """Per line: the code with comments removed (block comments across lines tracked)."""
    out, inblock = [], False
    for ln in lines:
        s, res, i = ln, '', 0
        while i < len(s):
            if inblock:
                j = s.find('*/', i)
                if j < 0:
                    i = len(s)
                else:
                    inblock, i = False, j + 2
            else:
                j = s.find('/*', i)
                k = s.find('//', i)
                if k >= 0 and (j < 0 or k < j):
                    res += s[i:k]
                    i = len(s)
                elif j >= 0:
                    res += s[i:j]
                    inblock, i = True, j + 2
                else:
                    res += s[i:]
                    i = len(s)
        out.append(res)
    return out


def functions(code):
    """[(first_line, last_line, name, address)] by brace depth: a function starts at column 0 with a name( ... and a { after it."""
    funcs, n, i = [], len(code), 0
    while i < n:
        ln = code[i]
        if ln and not ln[0].isspace() and ln[0] not in '#}/*' and '(' in ln and not ln.rstrip().endswith(';'):
            head = ln
            j = i
            while '{' not in code[j] and j + 1 < n and j - i < 3 and not code[j].rstrip().endswith(';'):
                j += 1
                head += ' ' + code[j]
            if '{' in code[j]:
                m = re.search(r'ORIG\(\s*(0x[0-9A-Fa-f]+)\s*\)', head)
                h2 = re.sub(r'ORIG\([^)]*\)|__attribute__\(\(.*?\)\)\)?|DATA_AT\([^)]*\)', ' ', head)
                h2 = h2.split('{')[0]
                nm = [x for x in re.findall(r'([A-Za-z_]\w*)\s*\(', h2) if x not in SKIP_NAMES]
                if nm and not h2.strip().startswith(('typedef', 'struct', 'enum', 'union')):
                    depth, k = 0, j
                    started = False
                    while k < n:
                        depth += code[k].count('{') - code[k].count('}')
                        if code[k].count('{'):
                            started = True
                        if started and depth <= 0:
                            break
                        k += 1
                    funcs.append((i + 1, min(k + 1, n), nm[0], m.group(1) if m else ''))
                    i = k + 1
                    continue
        i += 1
    return funcs


def registry_sites_text():
    p = os.path.join(DOCS, 'REGISTRY_SITES.md')
    return open(p, encoding='utf-8').read().lower() if os.path.exists(p) else ''


def named_in_doc(doc, fname, fn):
    nm = fn.lower()
    if fname.lower().startswith(('x1', 'lib_')):          # a scene file: the doc names the file (x1btl310) or a library function
        return int(os.path.splitext(fname)[0].lower() in doc or nm in doc)
    short = re.sub(r'^(x\d{3}|1st|pd)_', '', nm)
    return int(nm in doc or (len(short) > 4 and re.search(r'\b' + re.escape(short) + r'\b', doc) is not None))


def scan_file(disc, area, path, rel, doc):
    rows = []
    try:
        raw = open(path, encoding='utf-8', errors='replace').read().split('\n')
    except OSError:
        return rows
    code = strip_comments(raw)
    funcs = functions(code)
    fn_of = {}
    for a, b, nm, ad in funcs:
        for ln in range(a, b + 1):
            fn_of[ln] = (nm, ad)
    api_in = {}
    for a, b, nm, ad in funcs:
        api_in[nm] = any(RE_API.search(code[ln - 1]) for ln in range(a, b + 1))
    fname = os.path.basename(path)
    for idx, text in enumerate(code):
        ln = idx + 1
        if not text.strip() or text.lstrip().startswith('#define') and 'CALLF' in text:
            continue
        nm, ad = fn_of.get(ln, ('', ''))
        has_api = api_in.get(nm, False) if nm else bool(RE_API.search(text))
        verdict_lit = 'site' if has_api else 'check'
        indoc = named_in_doc(doc, fname, nm) if nm else 0
        base = [disc, area, rel, ln, nm, ad]
        orig_text = raw[idx].strip()[:140]
        for m in RE_CMP.finditer(text):
            is_for = bool(RE_FOR.search(text[:m.start()])) or bool(RE_FOR.search(text))
            kind = 'loop' if (is_for and m.group(2) in ('<', '<=')) else 'range'
            rows.append(base + [kind, m.group(3), m.group(1), verdict_lit, indoc, orig_text])
        for m in RE_BUF.finditer(text):
            rows.append(base + ['buffer', m.group(2), m.group(1), verdict_lit, indoc, orig_text])
        for m in RE_DEF.finditer(raw[idx]):
            rows.append(base + ['define', m.group(2), m.group(1), 'site', indoc, orig_text])
        if area in ('module', 'header') and RE_MUL.search(text) and not RE_DEF.search(raw[idx]):
            rows.append(base + ['count', '60', 'N x 60', verdict_lit, indoc, orig_text])
        if RE_SAY.search(text):
            rows.append(base + ['speaker', '60', 'x022_say', 'site', indoc, orig_text])
        if RE_REC.search(text):
            rows.append(base + ['record', '0xB0', '', verdict_lit, indoc, orig_text])
        for m in RE_HEX.finditer(text):
            v = int(m.group(1), 16)
            for off in (0, ):
                if v in TABLES:
                    rows.append(base + ['table', '0x%08X' % v, TABLES[v], 'site', indoc, orig_text])
        for m in RE_CALL.finditer(text):
            if nm == m.group(1):
                continue
            rows.append(base + ['call', m.group(1), CALLS[m.group(1)], 'accessor', indoc, orig_text])
    return rows


def all_rows():
    doc = registry_sites_text()
    rows = []
    for disc, area, d, _ in AREAS:
        full = os.path.join(ROOT, d)
        if not os.path.isdir(full):
            continue
        for fn in sorted(os.listdir(full)):
            if not fn.endswith(('.c', '.h')) or fn.startswith('scene.') or fn in ('registry_chars.h', 'options.h', 'wide_ids.h', 'wide_units.h', 'pc_sizes.h'):
                continue
            p = os.path.join(full, fn)
            if not os.path.isfile(p):
                continue
            rows += scan_file(disc, area, p, d + '/' + fn, doc)
    return rows


def cmd_csv(out):
    rows = all_rows()
    # the same text on the same line reported twice (a range with two literals) stays: the literal is a column
    with open(out, 'w', newline='', encoding='utf-8') as f:
        w = csv.writer(f, lineterminator='\n')
        w.writerow(COLUMNS)
        w.writerows(rows)
    print('%d rows -> %s' % (len(rows), out))


def cmd_summary():
    rows = all_rows()
    by = collections.Counter((r[0], r[1], r[6], r[9]) for r in rows)
    print('rows', len(rows))
    for k, v in sorted(by.items()):
        print(k, v)
    fns = collections.defaultdict(set)
    for r in rows:
        if r[6] in ('range', 'loop', 'buffer', 'record', 'table') and r[9] == 'site':
            fns[(r[0], r[1])].add((r[2], r[4], r[5]))
    for k, v in sorted(fns.items()):
        print(k, 'functions with a site:', len(v), 'not named in REGISTRY_SITES:',
              len({(a, b, c) for (a, b, c) in v if not any(r[2] == a and r[4] == b and r[10] == 1 for r in rows)}))


def cmd_funcs(addrs):
    want = [int(a, 16) for a in addrs]
    for disc, area, d, _ in AREAS:
        if disc != 'S3' or area != 'module':
            continue
        full = os.path.join(ROOT, d)
        for fn in sorted(os.listdir(full)):
            if not re.match(r'(x0\d\d|1st)', fn) or not fn.endswith('.c'):
                continue
            code = strip_comments(open(os.path.join(full, fn), encoding='utf-8', errors='replace').read().split('\n'))
            fs = [(int(ad, 16), nm, a) for a, b, nm, ad in functions(code) if ad]
            fs.sort()
            for w in want:
                prev = [x for x in fs if x[0] <= w]
                if prev and w - prev[-1][0] < 0x800 and prev[-1][0] >= (w & 0xFFFF0000):
                    print('0x%08X  %s:%d %s @0x%08X (+0x%X)' % (w, fn, prev[-1][2], prev[-1][1], prev[-1][0], w - prev[-1][0]))


if __name__ == '__main__':
    ap = argparse.ArgumentParser()
    ap.add_argument('cmd', choices=['csv', 'summary', 'funcs'])
    ap.add_argument('rest', nargs='*')
    ap.add_argument('--out', default=CSV_PATH)
    a = ap.parse_args()
    if a.cmd == 'csv':
        cmd_csv(a.out)
    elif a.cmd == 'summary':
        cmd_summary()
    else:
        cmd_funcs(a.rest)
