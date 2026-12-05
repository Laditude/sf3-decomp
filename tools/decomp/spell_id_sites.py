"""Every place in the decomp C that reads a spell id, compares one, or indexes a per-spell table: the site map of
docs/EXTENDED_SPELLS.md (the Extension "Extended spells", phase 1; from special_id_sites.py's pattern).

    python -I tools/decomp/spell_id_sites.py csv [--out FILE]     the C scan -> docs/extended_spells_sites.csv and a summary
    python -I tools/decomp/spell_id_sites.py check                the summary only: the counts and the sites the plan's list
                                                                 (EXTENDED_SPELLS.md 2.1 / 2.2) and WIDE_IDS.md section 7 miss

**What a spell id is stored in** (wide_spells.h, WIDE_IDS.md 7): a unit record's slots +0x24 / +0x26 / +0x28 ({id, level}) and
the weapon spell +0x2A; a class row's 12 learned spells ({level, id, ...} from +0x2B); an item row's use spell (+0x16); a
weapon-spell row (X002 0x0602F734, +0); a monster row's four slots (+0x14..+0x1B). In flight it is 16 bits or more: X013's
ACT_SPELL (0x06087E8A), the action list (ACT_F4C + 2), the AI's act[], the menu words SPELL_ID(k), script words, X003's
message argument of type 4 (text code 21 names the spell).

**The scan.** Every .c under decomp/ (modules, decomp/s3 LIB / LIBSYM, per-scene C of S1 / S2 / S3 / PD, EFFECT.BIN C, 1ST,
decomp/pd) and the headers of decomp/include, comments blanked. A line is a site when it has:
  table     a per-id table or its accessor: the addresses of TABLES (any spelling: 0x0602F16C, 0x602f16c, 0x2602F16C), the
            accessors and their stubs (x002_spell_row*, x002_spell, SPELL_ROW, SPELL_ICON_OFS, SPELL_ICONS, bank_spell_msg,
            BANK_PD_SPELL_MSG, MSG_SPELL*, x013_fx_code, x013_spell_fx, x013_split_spell, x013_random_summon,
            x014_effect_slot, x044_effect_slot, x045_special, the PC tables), or a message base 0x4D2 / 0x35C (1234 / 860 only
            after a '+'; not in 1ST's files, where 0x35C is a sector count);
  store     a byte that holds an id: SPELL_UGET / UGETI / UPUT / XGET / XPUT / ITEM / IS_WIDE, or a record offset 0x24-0x2A
            (36-42) whose base traces to a unit record getter (monster_id_sites.trace);
  carrier   ACT_SPELL, SPELL_ID(k), the action list's spell word (ACT_F4C + 2), a message argument of type 4;
  compare   a spell variable compared with a constant: `v == N`, `v != N`, `v < N` ..., `(u16)(v - N) <= M`, `switch (v)` with
            its `case N:`. A spell variable is, per function: ACT_SPELL, SPELL_ID(..), SPELL_UGET / ITEM / XGET(..); in a
            function that touches spells at all, a parameter or local named sp / spell / sid / spl / beh (not in a function
            named for specials); any identifier assigned a spell source or another spell variable as its whole value; an
            identifier passed as the id to a table accessor (x002_spell_row(v), bank_spell_msg(v) ...). A compare counts only
            when the variable's nearest assignment before it gives it a spell id (names are reused).
Each row names its function (and the ORIG address it replaces) and an action: what EXTENDED_SPELLS does there.
**The check** names every function with a table or compare row that the plan's lists (PLAN below: EXTENDED_SPELLS.md 2.1 and
2.2) don't name, and every file with rows that WIDE_IDS.md section 7's table and its "not converted" list don't name.
Limits: a spell id held in a variable with another name that is never assigned from a source in the same function (a parameter
named k) is seen only through PARAMS (read by hand); a table reached through a pointer the C builds from parts is not seen
(range_readers.py's binary side covers the literal pools).
"""
import os, re, sys, csv, argparse, collections

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
sys.path.insert(0, HERE)
import monster_id_sites as msi

DOCS = os.path.join(ROOT, 'docs')
CSV_PATH = os.path.join(DOCS, 'extended_spells_sites.csv')
COLUMNS = ['disc', 'area', 'file', 'line', 'function', 'address', 'category', 'what', 'action', 'in_plan', 'text']

# address: (name, kind). kind: 'table' (indexed / searched by the id), 'function' (an accessor), 'carrier' (16-bit holder),
# 'store' (a byte slot table)
TABLES = {
    0x0602F16C: ('X002 spell records (74 x 20 B)', 'table'),
    0x0602FF00: ('X002 the PD rows 74-76 (BANK_PD_COMBAT)', 'table'),
    0x0602F734: ('X002 weapon-spell rows (5 B; +0 a spell id)', 'store'),
    0x0602C3C0: ('x002_spell_row (export 39)', 'function'),
    0x0602A1D4: ('X002 export 39 slot (x002_spell_row)', 'function'),
    0x0606B980: ('X011 spell icon offsets', 'table'), 0x06069FF8: ('X021 spell icon offsets', 'table'),
    0x0607D62C: ('X026 spell icon offsets', 'table'), 0x06090488: ('X032 spell icon offsets', 'table'),
    0x06068030: ('menu data word 4 (X011 / X021 at 0x06068000) -> their spell icon offsets', 'table'),
    0x0607A3A8: ('PD X026 spell icon offsets', 'table'), 0x06090538: ('PD X032 spell icon offsets', 'table'),
    0x0609B0D0: ('X014 effect slot by spell (74 s16)', 'table'), 0x0607E9D4: ('X044 effect slot by spell (dead copy)', 'table'),
    0x06098F28: ('x014_effect_slot', 'function'),
    0x06087A58: ('X013 effect codes {spell, level, code} x 45', 'table'), 0x06086978: ('x013_fx_code', 'function'),
    0x06083D14: ('x013_spell_fx', 'function'),
    0x060871EC: ('X013 split-damage list (0-ended s8)', 'table'), 0x06083D44: ('x013_split_spell', 'function'),
    0x06083D64: ('x013_random_summon', 'function'),
    0x060A1068: ('X045 spell voices {s16 unit, u8 spell or 0xBE-0xC1 / 99, u8 n + 1, clip} x 206', 'table'),
    0x060A0468: ('x045_special (export 1: the cast voice, keyed by the spell)', 'function'),
    0x06087E8A: ('X013 ACT_SPELL (s16)', 'carrier'),
    0x0606F790: ('X011 SPELL_ID menu words', 'carrier'), 0x0606DDE0: ('X021 SPELL_ID menu words', 'carrier'),
    0x0609F730: ('X032 SPELL_ID menu words', 'carrier'), 0x0609F7E0: ('PD X032 SPELL_ID menu words', 'carrier'),
}
ACCESSORS = {
    'x002_spell_row': 'X002 spell records', 'x002_spell_row_stub': 'X002 spell records', 'x002_spell': 'X002 spell records',
    'SPELL_ROW': 'X002 spell records', 'SPELL_ICON_OFS': 'spell icon offsets', 'SPELL_ICONS': 'spell icon offsets',
    'MENU_SPELL_ICONS': 'spell icon offsets (menu data word 4)',
    'bank_spell_msg': 'names 0x4D2 + id', 'BANK_PD_SPELL_MSG': 'names (the PD 74-76 at 0x2D1)',
    'MSG_SPELL': 'names 0x4D2 + id', 'MSG_SPELL_TEXT': 'descriptions 0x35C + id',
    'x013_fx_code': 'X013 effect codes', 'x013_spell_fx': 'X013 effect codes', 'x013_split_spell': 'X013 split-damage list',
    'x013_random_summon': 'X013 split-damage list (Fake Charm)', 'x014_effect_slot': 'X014 effect slot',
    'x044_effect_slot': 'X044 effect slot', 'PC_SZ_SPELL_ROWS': 'PC spell rows', 'PC_SZ_SPELL_ICONS': 'PC icon offsets',
    'PC_SZ_FX_SPELL': 'PC effect slots', 'x045_special': 'X045 spell voices',
}
ACC_RE = re.compile(r'\b(' + '|'.join(sorted(ACCESSORS, key=len, reverse=True)) + r')\b')
STORE_RE = re.compile(r'\bSPELL_(UGETI|UGET|UPUT|XGET|XPUT|ITEM|IS_WIDE)\b')
CARRIER_RE = re.compile(r'\b(ACT_SPELL|SPELL_ID\s*\(|ACT_F4C\s*\+\s*2\b|x003_msg_arg_set\s*\([^;]*,\s*4\s*\)|'
                        r'x003_arg_take\s*\(\s*4\s*\)|bsk_arg\s*\([^;]*,\s*4\s*\))')
MSG_RE = re.compile(r'(\b0x0*4[dD]2\b|\b0x0*35[cC]\b|\+\s*1234\b|\+\s*860\b)')
REC_OFF_RE = re.compile(r'(\[\s*(0x2[4-9Aa]|3[6-9]|4[0-2])\s*\]|\+\s*(0x2[4-9Aa]|3[6-9]|4[0-2])\b)')


def table_re():
    parts = []
    for a in TABLES:
        h = f'{a:08X}'
        parts.append('0x[02]?' + ''.join(f'[{c}{c.lower()}]' if c.isalpha() else c for c in h[1:]))
    return re.compile(r'\b(' + '|'.join(parts) + r')\b')


TAB_RE = table_re()

# the per-function spell variables
SPELL_NAMES = {'sp', 'spell', 'sid', 'spl', 'beh', 'spell_id', 'sp_id'}
SOURCE_RE = re.compile(r'\b(ACT_SPELL|SPELL_ID\s*\(|SPELL_UGETI?\s*\(|SPELL_XGET\s*\(|SPELL_ITEM\s*\(|ACT_F4C\s*\+\s*2\b|'
                       r'x013_random_summon\s*\()')
SRC_FULL = re.compile(r'^\s*(?:\(\s*\w+\s*\*?\s*\)\s*)*(?:ACT_SPELL|SPELL_ID\s*\([^()]*\)|SPELL_UGETI?\s*\((?:[^()]|\([^()]*\))*\)|'
                      r'SPELL_XGET\s*\((?:[^()]|\([^()]*\))*\)|SPELL_ITEM\s*\((?:[^()]|\([^()]*\))*\)|'
                      r'\*\s*\(\s*s16\s*\*\s*\)\s*\(\s*ACT_F4C\s*\+\s*2\s*\)|x013_random_summon\s*\(\s*\))\s*$')
PLAIN_VAR = re.compile(r'^\s*(?:\(\s*\w+\s*\)\s*)*([A-Za-z_]\w*)\s*$')
ASSIGN = re.compile(r'(?<![\w.>\]])([A-Za-z_]\w*)\s*=(?!=)\s*([^;]*)')
ARG_OF = re.compile(r'\b(?:x002_spell_row(?:_stub)?|x002_spell|SPELL_ROW|bank_spell_msg|x013_split_spell|x013_snow_freeze|'
                    r'x013_spell_power|x013_power_\w+)\s*\(\s*(?:\(\s*\w+\s*\)\s*)?([A-Za-z_]\w*)\s*[,)]')
CMP_OP = r'(==|!=|<=|>=|<(?!<)|>(?!>))'
NUM = r'(-?(?:0[xX][0-9A-Fa-f]+|\d+))'
# parameters that hold a spell id under another name (read by hand): (file, function) -> names
PARAMS = {('s3/x008.c', 'x008_field_effect'): {'k'}, ('s3/x013.c', 'x013_snow_freeze'): {'sid'}}

# EXTENDED_SPELLS.md 2.1 / 2.2 / 2.3 as written (main b8142e8f): the functions the plan names
PLAN = {
    'x002_spell_row', 'x011_icons_build', 'x014_effect_slot', 'x044_effect_slot', 'x013_fx_code', 'x013_spell_fx',
    'x013_cast_message', 'x003_expand', 'x013_split_spell', 'x013_random_summon', 'x013_cast', 'x013_use_item',
    'x013_spell_exp', 'x013_spell_damage', 'x013_spell_hit', 'x013_spell_attack', 'x013_target_down', 'x013_heal_amount',
    'x013_hp_message', 'x013_spell_status', 'x013_spell_other', 'x013_snow_freeze', 'x012_unit_spells', 'x012_usable_items',
    'x012_ai_spell_score', 'x008_field_effect', 'x008_magic_menu', 'x045_action',
    'x007_player_turn', 'x007_entry_reach', 'x007_target_pick', 'x014_cmd_arg4', 'bank_spell_msg',
}
# the files whose name / description / icon sites the plan names by line (2.1: X008, X011, X017, X021, X026, X032, bestiary.c)
PLAN_TEXT_FILES = {'include/banks.h', 's3/x008.c', 's3/x011.c', 's3/x017.c', 's3/x021.c', 's3/x026.c', 's3/x032.c',
                   's3/bestiary.c', 'pd/x026.c', 'pd/x032.c', 's3/x003.c', 's3/x013.c', 's3/x002.c'}
# WIDE_IDS.md section 7: the modules of its table and of its "not converted" list
WIDE_FILES = {'x002', 'x013', 'x012', 'x008', 'x011', 'x021', 'x017', 'x014', 'x044', 'x031', 'x033', 'x003', 'x032', 'x007',
              'x026', 'x045', 'x046', 'splitbtl', 'bprep', 'banks', 'bestiary', 'x018', 'x019'}


def files():
    out = msi.c_files()
    inc = os.path.join(ROOT, 'decomp', 'include')
    out += sorted(os.path.join(inc, f) for f in os.listdir(inc) if f.endswith('.h'))
    return out


def area_of(rel):
    if '/scenes/' in rel: return 'scene library' if os.path.basename(rel).startswith('lib') else 'scene'
    if '/effect/' in rel: return 'effect'
    if rel.startswith('include/'): return 'header'
    if '1st' in os.path.basename(rel): return '1ST'
    return 'engine'


FUNC_DEF = re.compile(r'^(?:[A-Z_]+\s+)*(?:ORIG\(\s*0x[0-9A-Fa-f]+\s*\)|LIB\(\s*\w+\s*,\s*0x[0-9A-Fa-f]+\s*\))?\s*(?:[A-Z_]+\s+)*'
                      r'(?:static\s+)?(?:inline\s+)?(?:__attribute__\(\(\w+\)\)\s+)?(?:const\s+)?[A-Za-z_]\w*[\s\*]+(\w+)\s*\(([^;]*)\)\s*\{?\s*$')


def functions(lines):
    """[(start, end, name, params)] of the function bodies (a definition at column 0 up to its closing brace at column 0)"""
    starts = []
    for i, ln in enumerate(lines):
        if not ln or ln[0] in ' \t#{}': continue
        m = FUNC_DEF.match(ln)
        if m and not ln.startswith(('if', 'for', 'while', 'switch', 'return', 'else')):
            nxt = next((lines[j] for j in range(i + 1, min(i + 3, len(lines))) if lines[j].strip()), '')
            if ln.rstrip().endswith('{') or nxt.strip().startswith('{'):
                params = set(re.findall(r'(\w+)\s*(?:,|$)', m.group(2)))
                starts.append((i, m.group(1), params))
    out = []
    for k, (i, n, p) in enumerate(starts):
        nxt = starts[k + 1][0] if k + 1 < len(starts) else len(lines)
        end = next((j + 1 for j in range(i + 1, nxt) if lines[j].startswith('}')), nxt)
        out.append((i, end, n, p))
    return out


def is_source(rhs, v):
    """the value assigned is a spell id: a source as the whole value (or one branch of a ?:), or another spell variable"""
    for part in re.split(r'[?:]', rhs):
        if SRC_FULL.match(part): return True
        m = PLAIN_VAR.match(part)
        if m and m.group(1) in v: return True
    return False


def spell_vars(lines, lo, hi, params, rel, name):
    body = '\n'.join(lines[lo:hi])
    evidence = bool(SOURCE_RE.search(body) or ACC_RE.search(body) or STORE_RE.search(body))
    by_name = evidence and 'special' not in name
    v = set(p for p in params if p in SPELL_NAMES and by_name) | PARAMS.get((rel, name), set())
    for i in range(lo, hi):
        ln = lines[i]
        if by_name:
            for m in re.finditer(r'\b(?:s8|u8|s16|u16|s32|u32|int|spell_t)\s+([^;=()]*)', ln):     # declarations by name
                for nm in re.findall(r'\b([A-Za-z_]\w*)\b', m.group(1)):
                    if nm in SPELL_NAMES: v.add(nm)
        for m in ARG_OF.finditer(ln):
            if not m.group(1).isupper(): v.add(m.group(1))
    for _ in range(2):                                    # assignments from a source or another spell variable
        for i in range(lo, hi):
            for m in ASSIGN.finditer(lines[i]):
                lhs, rhs = m.group(1), m.group(2)
                if lhs.isupper(): continue
                if is_source(rhs, v): v.add(lhs)
    return v


def last_value_is_spell(lines, lo, i, var, v):
    """the nearest assignment of var before line i (in its function) gives it a spell id, or there is none (a parameter)"""
    rx = re.compile(r'(?<![\w.>\]])' + re.escape(var) + r'\s*=(?!=)\s*([^;]*)')
    for j in range(i, lo - 1, -1):
        ms = list(rx.finditer(lines[j]))
        if j == i:
            ms = [m for m in ms if m.start() < (lines[i].find(var + ' ') if var + ' ' in lines[i] else 0)]
        if ms: return is_source(ms[-1].group(1), v) or bool(ARG_OF.search(lines[j]))
    return True


def compare_hits(ln, vars_):
    """[(var, constant text)] of the compares of a spell variable with a constant on line ln"""
    toks = [re.escape(x) for x in vars_] + [r'ACT_SPELL', r'SPELL_ID\s*\([^()]*\)',
                                            r'SPELL_(?:UGETI?|ITEM|XGET)\s*\([^()]*(?:\([^()]*\))?[^()]*\)']
    out = []
    for t in toks:
        for m in re.finditer(r'(?<![\w.>])(?:\(\s*\w+\s*\)\s*)?(' + t + r')\s*' + CMP_OP + r'\s*' + NUM + r'\b', ln):
            out.append((m.group(1), m.group(2) + ' ' + m.group(3)))
        for m in re.finditer(r'\b' + NUM + r'\s*' + CMP_OP + r'\s*(?:\(\s*\w+\s*\)\s*)?(' + t + r')(?![\w(\[])', ln):
            out.append((m.group(3), m.group(2) + ' ' + m.group(1)))
        for m in re.finditer(r'\(\s*(?:u8|u16|u32|s32|unsigned)\s*\)\s*\(\s*(' + t + r')\s*-\s*' + NUM + r'\s*\)\s*' + CMP_OP + r'\s*' + NUM, ln):
            out.append((m.group(1), f'{m.group(2)}..+{m.group(4)} ({m.group(3)})'))
    return out


def action_for(cat, what, consts):
    if cat == 'table':
        if 'PC ' in what or 'PC_SZ' in what: return 'none: PC only'
        if 'icon' in what: return 'per-id table: icon offsets of 128 (phase 5)'
        if 'names' in what or 'descriptions' in what or 'message' in what: return 'text: SPELL_NAME_MSG / SPELL_DESC_MSG (phase 5)'
        if 'records' in what or 'X002' in what: return 'per-id table: x002_spell_row branch (phase 2)'
        if 'effect code' in what: return 'fx pair map {animation spell, level} (phase 4)'
        if 'effect slot' in what: return 'none: the effect word\'s low byte is an original id (6)'
        if 'split' in what: return 'split flag in the extra row (phase 4); the list stays for 0-73'
        if 'voice' in what: return 'X045 cast voice: keyed by the id (phase 4: SPELL_BEH key)'
        return 'per-id table'
    if cat == 'compare':
        nums = []
        for c in consts:
            m = re.search(r'(-?(?:0[xX][0-9A-Fa-f]+|\d+))', c)
            if m: nums.append(int(m.group(1), 0))
        if nums and all(n in (0, -1, -2, 0xFF, 0xFFFF) for n in nums): return 'none: the empty / end-mark test (or a sentinel)'
        if nums and all(n in (74, 75, 77, 127, 0x7F, 128, 255, 256) for n in nums): return 'count bound: read (EXTENDED_SPELLS ids 74-127)'
        return 'behaviour: SPELL_BEH (phase 4)'
    if cat == 'store': return 'none: one byte holds 0-127'
    if cat == 'carrier': return 'none: 16 bits or more'
    return ''


def in_plan(rel, fn, cat, what=''):
    if fn in PLAN: return 'yes'
    if 'PC_SZ_' in what or what.split(': ')[-1].startswith('PC '): return 'n/a (PC only)'
    if cat == 'table' and 'X002 spell records' in what: return 'yes (2.1: a caller of x002_spell_row follows it)'
    if cat == 'table' and 'effect slot' in what: return 'yes (2.1: the effect slot needs nothing)'
    if cat == 'table' and rel in PLAN_TEXT_FILES: return 'yes (file named)'
    if cat in ('store', 'carrier'): return 'yes (2.3: needs nothing)'
    return 'no'


def scan():
    rows = []
    for path in files():
        disc, rel = msi.disc_of(path)
        if rel.startswith('include/'): disc = 'all'
        text = open(path, encoding='utf-8', errors='replace').read()
        lines = msi.code_lines(text)
        raw = text.split('\n')
        fn_at = {}
        for lo, hi, name, params in functions(lines):
            for i in range(lo, hi): fn_at[i] = (lo, hi, name, params)
        varcache = {}
        switch_var, switch_end = None, 0
        for i, code in enumerate(lines):
            if not code.strip(): continue
            hits = []
            for m in TAB_RE.finditer(code):
                a = int(m.group(1), 16) & 0x0FFFFFFF | 0x06000000
                if a not in TABLES: continue
                nm, kind = TABLES[a]
                hits.append(('table' if kind == 'function' else kind, f'0x{a:08X} {nm}'))
            for m in ACC_RE.finditer(code):
                hits.append(('table', f'{m.group(1)}: {ACCESSORS[m.group(1)]}'))
            for m in (MSG_RE.finditer(code) if not os.path.basename(rel).startswith('1st') else ()):
                v = int(m.group(1).replace(' ', '').lstrip('+'), 0)
                hits.append(('table', 'message base ' + ('0x4D2 (names)' if v in (0x4D2, 1234) else '0x35C (descriptions)')))
            for m in STORE_RE.finditer(code):
                hits.append(('store', f'SPELL_{m.group(1)} (a byte slot)'))
            for m in CARRIER_RE.finditer(code):
                g = m.group(1)
                hits.append(('carrier', 'message argument type 4 (text code 21: the spell name)' if 'arg' in g
                             else re.sub(r'\s+', '', g).rstrip('(')))
            # record slot offsets through a traced record base
            for m in REC_OFF_RE.finditer(code):
                s = m.start()
                n = re.search(r'(\w+)\s*\)?\s*$', code[:s])
                var = n.group(1) if n else None
                if var and not var.isdigit() and not var.startswith('pipe_frame'):
                    msi.OFF_RE = REC_OFF_RE
                    if msi.trace(lines, i, var):
                        off = int(m.group(2) or m.group(3), 0)
                        hits.append(('store', f'record +0x{off:02X} ({"spell id" if off % 2 == 0 else "spell level"}; traced)'))
            # compares
            if i in fn_at:
                lo, hi, name, params = fn_at[i]
                if lo not in varcache: varcache[lo] = spell_vars(lines, lo, hi, params, rel, name)
                vs = varcache[lo]
                cv = [(a, b) for a, b in compare_hits(code, vs)
                      if not PLAIN_VAR.match(a) or a == 'ACT_SPELL' or last_value_is_spell(lines, lo, i, a, vs)]
                ms = re.search(r'\bswitch\s*\(\s*(?:\(\s*\w+\s*\)\s*)?([A-Za-z_]\w*(?:\s*\([^()]*\))?)\s*\)', code)
                if ms:
                    sv = ms.group(1)
                    switch_var = sv if (sv in vs or sv == 'ACT_SPELL' or sv.startswith('SPELL_ID')) else None
                    switch_end = hi
                if switch_var and i < switch_end:
                    for c in re.findall(r'\bcase\s+' + NUM + r'\s*:', code): cv.append((switch_var, 'case ' + c))
                elif switch_var: switch_var = None
                if cv: hits.append(('compare', 'compare: ' + '; '.join(sorted({f'{a} {b}' for a, b in cv}))))
            if not hits: continue
            fname = fn_at[i][2] if i in fn_at else ''
            fn, addr = msi.enclosing(lines, i)
            if i not in fn_at: fn, addr = '', ''                 # a define, a declaration or a table: file level
            elif fname: fn = fname
            seen = set()
            for cat, what in hits:
                if (cat, what) in seen: continue
                seen.add((cat, what))
                consts = re.findall(r'(?:==|!=|<=|>=|<|>|case|\.\.)\s*\+?(-?(?:0[xX][0-9A-Fa-f]+|\d+))', what) if cat == 'compare' else []
                rows.append(dict(disc=disc, area=area_of(rel), file='decomp/' + rel, line=i + 1, function=fn, address=addr,
                                 category=cat, what=what, action=action_for(cat, what, consts),
                                 in_plan=in_plan(rel, fn, cat, what), text=raw[i].strip()[:150]))
    return rows


def wide_named(rel):
    b = os.path.splitext(os.path.basename(rel))[0]
    if '/scenes/' in rel or rel.startswith(('s1/', 's2/', 'pd/scenes/')): return True     # "the scene C and scene libraries"
    if rel.startswith('pd/'): return True                                               # decomp/pd/x026.c, x032.c named
    if rel.startswith('include/'): return b in ('banks', 'wide_spells', 'wide_ids', 'pc_sizes')
    return b in WIDE_FILES


def summary(rows):
    P = []
    c = collections.Counter(r['category'] for r in rows)
    P.append(f'{len(rows)} sites: ' + ', '.join(f'{k} {v}' for k, v in sorted(c.items())))
    P.append('by area: ' + ', '.join(f'{k} {v}' for k, v in sorted(collections.Counter(r['area'] for r in rows).items())))
    P.append('by disc: ' + ', '.join(f'{k} {v}' for k, v in sorted(collections.Counter(r['disc'] for r in rows).items())))
    P.append('by action:')
    for k, v in sorted(collections.Counter(r['action'] for r in rows).items()): P.append(f'   {v:4d}  {k}')
    P.append('functions with a compare to a game id (behaviour): ' + str(len({(r['file'], r['function']) for r in rows
                                                                              if r['action'].startswith('behaviour')})))
    fn_rows = collections.defaultdict(list)
    for r in rows:
        if r['category'] in ('table', 'compare') and r['in_plan'] == 'no':
            fn_rows[(r['file'], r['function'], r['address'])].append(r)
    P.append(f'functions with a table or compare row the plan does not name: {len(fn_rows)}')
    for (f, fn, a), rs in sorted(fn_rows.items()):
        acts = sorted({r['action'] for r in rs})
        P.append(f'   {f} {fn or "(file level)"} {a}: {len(rs)} rows; ' + ' | '.join(acts) + ' :: ' +
                 '; '.join(f'{r["line"]} {r["what"][:60]}' for r in rs[:4]))
    miss = collections.Counter(r['file'] for r in rows if not wide_named(r['file'][len('decomp/'):]))
    P.append(f'files with rows that WIDE_IDS.md section 7 does not name: {len(miss)}')
    for f, n in sorted(miss.items()): P.append(f'   {f}: {n}')
    return P


def cmd_csv(a):
    rows = scan()
    path = a.out or CSV_PATH
    with open(path, 'w', encoding='utf-8', newline='\n') as f:
        w = csv.DictWriter(f, COLUMNS, lineterminator='\n'); w.writeheader()
        for r in rows: w.writerow({k: r.get(k, '') for k in COLUMNS})
    print('\n'.join(summary(rows)))
    print(f'-> {path}')


def cmd_check(a):
    print('\n'.join(summary(scan())))


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('cmd', choices=['csv', 'check'])
    ap.add_argument('--out')
    a = ap.parse_args()
    {'csv': cmd_csv, 'check': cmd_check}[a.cmd](a)


if __name__ == '__main__':
    main()
