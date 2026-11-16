"""Every place a special id is stored, passed, compared or used as an index: the scanner behind docs/EXTENDED_SPECIALS.md
and docs/extended_specials_sites.csv (the Extension "Extended specials list", phase 0).

    python -I tools/decomp/special_id_sites.py csv [--out FILE]   the C scan -> the site list (default
                                                                 docs/extended_specials_sites.csv)
    python -I tools/decomp/special_id_sites.py bin [--out FILE]   the binary scan of every function of the engine modules,
                                                                 1ST, the 69 effect blocks and the scene files of the four
                                                                 discs -> docs/extended_specials_binary.txt
    python -I tools/decomp/special_id_sites.py data              who uses the specials past 255 (the merged tables and the
                                                                 discs' own), the counts the plan's sizing reads

**What a special id is stored in** (SPECIALS.md, DATA_TABLES.md): the unit record's bytes +0x38-+0x43 (a character's 4
weapon slots x 3; a monster's 4 at +0x38-+0x3B, copied from its stats row +0x28-+0x2B) and +0xAE (the weapon's special,
set by X002's recompute from an item modifier of kind 18); the class rows (X033 0x06079030 and X031's twin 0x0604D7F4,
123 bytes, the specials at +78-+89); the item rows' modifier values (kind 18); X013's tables (the power rows 0x06086D18,
the 0-ended status lists 0x0608711C-0x060871D8, the effect descriptors 0x06087B0C); X014's attack animations by special
(0x0609ACC4, a byte key), X045's action voices (0x060A0660, a 12-bit key beside the codes 0x3DD-0x3E5; its export 1 and
table 0x060A1068 are keyed by the SPELL); the names (message 0x71B + id). In RAM between them the id is
already 16 or 32 bits: X013's current specials (0x06087EB4 / 0x06087EB6, s16), X014's (0x0609D142 / 0x0609D0BA, s16,
through X014's pointer words 0x060885AC / 0x060885B8 = X014_VAR(121) / (122)), the model's +0x196 (s16), the combat
script's words, X003's message arguments (u32) and the candidate lists (s32).

**The C scan** (csv): (1) every offset literal of the record's specials (0x38-0x43, 0xAE, and the candidate store 0x7F;
the decimal forms 56-67, 174, 127) and of the class row's (78-89 / 0x4E-0x59) whose base variable traces back to a record
getter or a class-row getter (monster_id_sites.py's tracer; a hit that traces to neither is another structure and is
counted, not listed); (2) every literal of the addresses above (SYMS) in any of its spellings; (3) the calls that take or
return a special id (CALLS), the name messages (0x71B, an X003 argument of type 7) and the model's +0x196. The rows a human
decided (the data tables, the save, the sites with no literal, overrides keyed by file and line) are
docs/extended_specials_manual.csv, which the tool reads and never writes.

**The binary scan** (bin): every function of the original images, linked to C or not: monster_id_sites.py's register
tracker for accesses at the record's specials offsets through a pointer it knows is a unit record (the getter's result or
the record arrays), every pooled 32-bit literal that is one of SYMS's addresses (a table, a variable, a function or an
export slot), and a cruder pass for the pointers the tracker loses at a branch target (in a function that calls the record
getter: `add #0x38..0x43`, or the offset put in r0 and used as an @(r0,rN) index). The report lists, for the engine, the
effect blocks and the scene files of the four discs, every function with an event whose C has no row in the site list
(each one is read: EXTENDED_SPECIALS.md 1.5), and the scene functions with no C at all.
"""
import os, re, sys, csv, json, struct, argparse, collections

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
WORK = os.path.normpath(os.path.join(ROOT, '..', '..', 'Work'))
sys.path.insert(0, HERE)
import monster_id_sites as msi          # the C tracer, the file walk, the register tracker (reused, its globals set below)
disasm = msi.disasm

DOCS = os.path.join(ROOT, 'docs')
CSV_PATH = os.path.join(DOCS, 'extended_specials_sites.csv')
MANUAL_PATH = os.path.join(DOCS, 'extended_specials_manual.csv')
BIN_PATH = os.path.join(DOCS, 'extended_specials_binary.txt')
COLUMNS = ['disc', 'area', 'file', 'line', 'function', 'address', 'field_or_table', 'kind', 'width', 'verdict', 'trace',
           'action', 'note_or_text', 'status']

REC_SPECIALS = tuple(range(0x38, 0x44))          # 12 bytes: a character's 4 weapon slots x 3, a monster's 4 (+0x38-+0x3B)
REC_WEAPON_SPECIAL = 0xAE
REC_STORE = 0x7F                                  # the candidate store of the high bits (free in all code: WIDE_MONSTER_IDS 3.1)
REC_INTEREST = REC_SPECIALS + (REC_WEAPON_SPECIAL, REC_STORE)
ROW_SPECIALS = tuple(range(78, 90))               # the class row's 12 (+0x4E-+0x59)

# address: (name, role, width). role: 'table by id' (indexed or searched by the id), 'list' (0-ended byte lists of ids),
# 'variable' (holds an id), 'function' (takes or returns an id), 'pointer' (X014's pointer word to a variable),
# 'not by id' (a table near the specials that is not keyed by the id), 'class rows', 'result' (a block with an id)
SYMS = {
    # X013 (0x06080000)
    0x06086D18: ('X013 power rows (table A: trigger, power; 256 x 4)', 'table by id', 'u8 index, 4 B a row'),
    0x0608711C: ('X013 list drain', 'list', 'u8 list'), 0x06087128: ('X013 list death (1 roll)', 'list', 'u8 list'),
    0x06087140: ('X013 list death (2 rolls)', 'list', 'u8 list'), 0x06087148: ('X013 list (unused copy)', 'list', 'u8 list'),
    0x06087150: ('X013 list freeze', 'list', 'u8 list'), 0x06087158: ('X013 list sleep', 'list', 'u8 list'),
    0x06087160: ('X013 list slow', 'list', 'u8 list'), 0x0608716C: ('X013 list paralyse', 'list', 'u8 list'),
    0x06087180: ('X013 list charm', 'list', 'u8 list'), 0x06087188: ('X013 list confuse (level 1)', 'list', 'u8 list'),
    0x0608719C: ('X013 list illusion (confuse level 0)', 'list', 'u8 list'), 0x060871AC: ('X013 list antimagic', 'list', 'u8 list'),
    0x060871B4: ('X013 list poison', 'list', 'u8 list'), 0x060871BC: ('X013 list unknown (status 63)', 'list', 'u8 list'),
    0x060871C0: ('X013 list penetrate armour', 'list', 'u8 list'), 0x060871C8: ('X013 list banned (monster class)', 'list', 'u8 list'),
    0x060871DC: ('X013 special_chance (attack, by count)', 'not by id', 's8 by count'),
    0x060871E4: ('X013 special_chance (counter, by count)', 'not by id', 's8 by count'),
    0x06087B0C: ('X013 special_effects (table E: {u16 id, u16 descriptor} x 216)', 'table by id', 'u16 key, linear search'),
    0x06087EB4: ('X013 the critical\'s special', 'variable', 's16'), 0x06087EB6: ('X013 the counter\'s special', 'variable', 's16'),
    0x06087F44: ('X013 debug: forced critical special', 'variable', 's16'), 0x06087F46: ('X013 debug: forced counter special', 'variable', 's16'),
    0x060839D4: ('x013_specials (candidates)', 'function', 's32'), 0x06080078: ('X013 export 10 (x013_specials)', 'function', 's32'),
    0x060869CC: ('x013_special_fx (table E search)', 'function', 'u16'), 0x06083AAC: ('x013_special_side', 'function', 's32'),
    0x060829F0: ('x013_special_damage (table A)', 'function', 's16'), 0x06082710: ('x013_pick_special', 'function', 's32'),
    0x06082624: ('x013_drop_specials (list 0x060871C8)', 'function', 's32'), 0x06083590: ('x013_special_status (the lists)', 'function', 's16'),
    0x06082608: ('x013_in_list (a 0-ended byte list)', 'function', 's32 vs u8'), 0x0608288C: ('x013_defence_pierce (list 0x060871C0)', 'function', 's32'),
    0x06084C00: ('x013_special_thaw (OPT_FIRE_THAW)', 'function', 's32'), 0x06084C5C: ('x013_snow_freeze (OPT_SNOW_FREEZE)', 'function', 's32'),
    # X014 (0x06088000)
    0x0609D142: ('X014 side 0\'s special', 'variable', 's16'), 0x0609D0BA: ('X014 side 1\'s special', 'variable', 's16'),
    0x060885AC: ('X014 pointer word to 0x0609D142 (X014_VAR(121))', 'pointer', 'u32'),
    0x060885B8: ('X014 pointer word to 0x0609D0BA (X014_VAR(122))', 'pointer', 'u32'),
    0x0609ACC4: ('X014 attack animations {s16 unit, u8 special, u8 anim} x 122', 'table by id', 'u8 key'),
    0x06098D50: ('x014_attack_anim (table 0x0609ACC4)', 'function', 's32 vs u8'),
    0x06089908: ('x014_anim_pick (the special for 0xF0)', 'function', 's32'),
    0x0609B164: ('X014 effect slots of the effect types (37 x s16)', 'not by id', 'by effect type'),
    0x06098F28: ('x014_effect_slot', 'function', 'by effect type'),
    0x0604C80C: ('X031 export (x031_skill: the skill result, +4 the special learnt)', 'function', 's16'),
    # X031 / X033 (class rows, the weapon skill)
    0x0604D7F4: ('X031 class rows (123 B, specials +78-+89)', 'class rows', 'u8'),
    0x06079030: ('X033 class rows (123 B, specials +78-+89)', 'class rows', 'u8'),
    0x0604D5D0: ('x031_weapon_skill (the writer)', 'function', 'u8'), 0x06078E0C: ('x033_weapon_skill (the writer)', 'function', 'u8'),
    0x0607DC78: ('X033 SKILL_UP (type, level, special)', 'result', 's16'),
    0x06082920: ('x013_death_damage (lists 0x06087128 / 0x06087140; ids 13 and 17)', 'function', 's32'),
    # X045 (0x060A0000): export 0 (x045_action) is asked with the special an attack shows (X014 0x0609D142); export 1
    # (x045_special, so named by its table) with the SPELL being cast (X014 0x0609D160 = *0x060885C4, X013's ACT_SPELL)
    0x060A0660: ('X045 action voices {s16 voice id, s16 action: a special (bits 0-11) or a code 0x3DD-0x3E5, clip} x 321',
                 'table by id', '12-bit key (codes 0x3DD-0x3E5)'),
    0x060A02A0: ('x045_action (the voice for the special an attack shows)', 'function', 's32 vs 12 bits'),
    0x060A1068: ('X045 spell voices {s16 unit, u8 kind (a SPELL, or a code 0xBE-0xC1, 99), u8 n + 1, clip} (DATA_TABLES '
                 'voice_specials: keyed by the spell)', 'not by id', 'spell'),
    0x060A0468: ('x045_special (export 1: the voice for the spell being cast)', 'not by id', 'spell'),
    0x060A000C: ('X045 export 1 (the spell voice); 0x060A000C is also other modules\' data', 'not by id', 'spell'),
    # X044 (the combat viewer's copies of X014's)
    0x0607E5C8: ('X044 attack animations (copy of 0x0609ACC4)', 'table by id', 'u8 key'),
    0x0607CDA0: ('x044_attack_anim', 'function', 's32 vs u8'),
    0x0607EA68: ('X044 effect slots of the effect types (copy)', 'not by id', 'by effect type'),
}
# a base address other modules share by turns: a literal of it in a scene or another module is not necessarily this one
SHARED_BASE = {0x060A000C, 0x06080078}

CALLS = re.compile(r'\b(x013_specials|x013_special_fx|x013_special_side|x013_special_damage|x013_pick_special|'
                   r'x013_drop_specials|x013_special_status|x013_special_thaw|x013_snow_freeze|x013_defence_pierce|'
                   r'x013_death_damage|voice_action|x045_action|x014_attack_anim|x044_attack_anim|x014_anim_pick|x044_anim_pick|'
                   r'x031_skill|x033_weapon_skill|x031_weapon_skill|SKILL_UP|x014_cmd_arg7|x014_effect_slot|x044_effect_slot)\b')
NAMES = re.compile(r'(\b0x0*71[Bb]\b|\b1819\b|arg_set\s*\([^;]*,\s*7\s*\)|arg_take\s*\(\s*7\s*\)|\bSPEC_NAME_MSG\s*\()')   # (phase 5's accessor too)
MODEL_FIELD = re.compile(r'\b(0x196|406)\b')
X014_VARS = re.compile(r'X014_VAR\s*\(\s*(121|122)\s*\)')


def sym_re():
    parts = []
    for a in SYMS:
        h = f'{a:08X}'
        parts.append('0x0?' + ''.join(f'[{c}{c.lower()}]' if c.isalpha() else c for c in h[1:]))
    return re.compile(r'\b(' + '|'.join(parts) + r')\b')


SYM_RE = sym_re()

# the record and class-row offsets: an index or an addend, hex or decimal
_REC_OFFS = [f'0x{o:X}' for o in REC_INTEREST] + [f'0x{o:x}' for o in REC_INTEREST] + [str(o) for o in REC_INTEREST]
_ROW_OFFS = [str(o) for o in ROW_SPECIALS] + [f'0x{o:X}' for o in ROW_SPECIALS]
_OFF = '|'.join(sorted(set(_REC_OFFS + _ROW_OFFS), key=len, reverse=True))
OFF_RE = re.compile(r'(\[\s*(?:%s)\b[^\]]*\]|\[[^\]]*\+\s*(?:%s)\s*\]|\+\s*(?:%s)\b)' % (_OFF, _OFF, _OFF))
OFF_VALUE = re.compile(r'(?<![\w.])(0x[0-9A-Fa-f]+|\d+)(?![\w.])')

RECORD_GETTERS = msi.GETTERS
ROW_GETTERS = ('x033_class_row', 'x031_class_row', 'CLASS_ROWS')


def offsets_in(span):
    out = set()
    for m in OFF_VALUE.finditer(span):
        v = int(m.group(1), 0)
        if v in REC_INTEREST or v in ROW_SPECIALS: out.add(v)
    return out


SLOT_RE = re.compile(r'\(\s*\*\(\s*\w+\s*\*\s*\)\s*\(\s*\(u8 \*\)\s*pipe_frame\s*\+\s*(0x[0-9A-Fa-f]+)\s*\)\s*\)\s*$')


def base_of(line, m):
    """the variable (or getter call, or a scene's stack slot 'pipe_frame + 0xNN') the offset match m is applied to; None
    for the scene's stack frame itself (pipe_frame + 0x38 is a slot, not a record)"""
    v = _base_of(line, m)
    if v == 'pipe_frame':
        s = SLOT_RE.search(line[:m.start()].rstrip())
        return 'pipe_frame + ' + s.group(1) if s else None
    return v


def _base_of(line, m):
    s = m.start()
    if line[s] == '[':
        k = s - 1
        while k >= 0 and line[k] == ' ': k -= 1
        if k >= 0 and line[k] == ')':                 # call(...)[off]
            depth, j = 0, k
            while j >= 0:
                depth += {')': 1, '(': -1}.get(line[j], 0)
                if depth == 0: break
                j -= 1
            n = re.search(r'(\w+)\s*$', line[:j])
            return (n.group(1) + line[j:k + 1]) if n else None
        n = re.search(r'(\w+)\s*$', line[:s])
        return n.group(1) if n else None
    n = re.search(r'(\w+)\s*\)?\s*$', line[:s])      # X + off, (u8 *)X + off, (X + off)
    return n.group(1) if n else None


def trace_kind(lines, i, var):
    """'record' / 'class row' / None: the getter the base variable traces back to (monster_id_sites.trace with its getter
    list set to one kind at a time; the same-line test reads OFF_RE)"""
    if var is None: return None, None
    msi.OFF_RE = OFF_RE
    try:
        for kind, getters in (('record', RECORD_GETTERS), ('class row', ROW_GETTERS)):
            msi.GETTERS = getters
            v = msi.trace(lines, i, var)
            if v: return kind, v
    finally:
        msi.GETTERS = RECORD_GETTERS
    if re.search(r'\b(MON_REC|CHAR_REC|REC)\b|unit_record', var): return 'record', 'record (REC macro, by name)'
    return None, None


def kind_of(code, offs=None):
    t = code.strip()
    if re.match(r'^(ORIG|LIB)\(|^[A-Za-z_][\w \*]*\b\w+\s*\([^;]*\)\s*\{?\s*$', t) and '=' not in t: return 'definition'
    if t.startswith('#define'): return 'definition (macro)'
    if re.search(r'(==|!=|<=|>=|(?<![<>-])[<>](?![<>=]))', t) and not re.search(r'\bfor\s*\(', t): return 'compare'
    if re.search(r'\]\s*=[^=]|\)\s*=[^=]', t): return 'write'
    if re.search(r'\bfor\s*\(|\bif\s*\(', t): return 'compare'
    if CALLS.search(t): return 'pass to / result of a call'
    if re.search(r'\w+\s*=[^=]', t): return 'read (copy to a variable)'
    return 'read'


def action_of(verdict, kind, role, width):
    if verdict == 'record':
        return 'writer (phase 3)' if kind == 'write' else 'accessor (phase 2)'
    if verdict == 'class row': return 'writer source: the class row widened (phase 3)'
    if verdict == 'record store +0x7F': return 'none: the candidate store (proof: no access)'
    if role in ('table by id', 'list'): return 'table: by the id past 255 (phase 4)'
    if role == 'class rows': return 'writer source (phase 3)'
    if verdict == 'name': return 'names (phase 5)'
    if role == 'not by id': return 'none: not keyed by the id'
    if role in ('variable', 'pointer', 'result') or verdict == 'model field':
        return 'none: 16-bit' + (' (a full-width compare: a wide id never equals a constant below 256)' if kind == 'compare' else '')
    if role == 'function' or verdict == 'call':
        return 'none at the call (16/32-bit argument); the function is converted where it reads a byte'
    return ''


def c_rows():
    rows, other = [], collections.Counter()
    for path in msi.c_files():
        disc, rel = msi.disc_of(path)
        text = open(path, encoding='utf-8', errors='replace').read()
        lines = msi.code_lines(text)
        raw = text.split('\n')
        scene = '/scenes/' in rel
        lib = os.path.basename(path).startswith('lib')
        area = ('scene library' if lib else 'scene') if scene else ('effect' if '/effect/' in rel else
               ('1ST/other' if 'banks.c' in rel or '1st' in rel else 'engine'))
        for i, code in enumerate(lines):
            if not code.strip(): continue
            hits = []
            for m in OFF_RE.finditer(code):
                offs = offsets_in(m.group(0))
                var = base_of(code, m)
                kind, how = trace_kind(lines, i, var)
                if not kind:
                    other[rel] += 1
                    continue
                rec_offs = sorted(o for o in offs if o in REC_INTEREST) if kind == 'record' else []
                row_offs = sorted(o for o in offs if o in ROW_SPECIALS) if kind == 'class row' else []
                if kind == 'record' and not rec_offs and re.search(r'\[[^\]]*\b(5[6-9]|6[0-7])\s*\+', m.group(0)):
                    rec_offs = sorted(o for o in offs)
                if not rec_offs and not row_offs:
                    other[rel] += 1
                    continue
                if kind == 'record':
                    if rec_offs == [REC_STORE]: verdict, field = 'record store +0x7F', 'record +0x7F'
                    else:
                        verdict = 'record'
                        field = 'record ' + ', '.join(f'+0x{o:X}' for o in rec_offs) + \
                                (' (a slot index added)' if re.search(r'\[\s*(0x38|56)\s*\+', m.group(0)) else '')
                    width = 'u8'
                else:
                    verdict, field, width = 'class row', 'class row +' + ', +'.join(str(o) for o in row_offs) + \
                        (' (an index added)' if re.search(r'\[\s*(7[78])\s*\+', m.group(0)) else ''), 'u8'
                hits.append((verdict, field, width, how))
            for m in SYM_RE.finditer(code):
                a = int(m.group(1), 16)
                if a in SHARED_BASE and scene:            # a scene's 0x060A000C / 0x06080078: another module's data
                    other['shared base in ' + rel] += 1
                    continue
                name, role, width = SYMS[a]
                verdict = {'table by id': 'table', 'list': 'list', 'variable': 'variable', 'pointer': 'variable',
                           'function': 'call', 'not by id': 'other', 'class rows': 'class row', 'result': 'variable'}[role]
                hits.append((verdict, f'0x{a:08X} {name}', width, role))
            for m in X014_VARS.finditer(code):
                a = 0x060885AC if m.group(1) == '121' else 0x060885B8
                hits.append(('variable', f'X014_VAR({m.group(1)}) = 0x{a:08X} {SYMS[a][0]}', 's16', 'pointer'))
            if NAMES.search(code):
                hits.append(('name', 'name: message 0x71B + id (text code 24, argument type 7)', 'u32 argument / message', 'name'))
            if MODEL_FIELD.search(code) and re.search(r'\b(m|SIDE0|SIDE1|model)\b', code) and ('x014' in rel or 'x044' in rel or 'x046' in rel):
                hits.append(('model field', 'X014 model +0x196 (the special a side shows)', 's16', 'model field'))
            if CALLS.search(code) and not any(h[0] == 'call' for h in hits):
                hits.append(('call', 'call: ' + ', '.join(sorted(set(CALLS.findall(code)))), 's32', 'call'))
            if not hits: continue
            fn, addr = msi.enclosing(lines, i)
            seen = set()
            for verdict, field, width, role in hits:
                if (verdict, field) in seen: continue
                seen.add((verdict, field))
                k = kind_of(code)
                how = role if verdict in ('record', 'class row', 'record store +0x7F') and role.startswith('record') else ''
                rows.append(dict(disc=disc, area=area, file='decomp/' + rel, line=i + 1, function=fn, address=addr,
                                 field_or_table=field, kind=k, width=width, verdict=verdict, trace=how,
                                 action=action_of(verdict, k, role, width), note_or_text=raw[i].strip()[:140], status=''))
    return rows, other


def load_manual():
    if not os.path.exists(MANUAL_PATH): return [], {}
    manual, over = [], {}
    for r in csv.DictReader(open(MANUAL_PATH, encoding='utf-8', newline='')):
        if r['verdict'] == 'override': over[(r['file'], str(r['line']))] = r
        else: manual.append(r)
    return manual, over


def sites():
    rows, other = c_rows()
    manual, over = load_manual()
    used = set()
    for r in rows:
        o = over.get((r['file'], str(r['line'])))
        if o:
            used.add((r['file'], str(r['line'])))
            if o.get('set_verdict'): r['verdict'] = o['set_verdict']
            for k in ('kind', 'width', 'field_or_table', 'action', 'status', 'note_or_text'):
                if o.get(k): r[k] = o[k]
    stale = [k for k in over if k not in used]
    return rows + manual, stale, other


def cmd_csv(a):
    out, stale, other = sites()
    path = a.out or CSV_PATH
    with open(path, 'w', encoding='utf-8', newline='\n') as f:
        w = csv.DictWriter(f, COLUMNS, lineterminator='\n'); w.writeheader()
        for r in out: w.writerow({k: r.get(k, '') for k in COLUMNS})
    c = collections.Counter(r['verdict'] for r in out)
    print(f'{len(out)} rows -> {path}:', dict(sorted(c.items())))
    print('by action:', dict(sorted(collections.Counter(r['action'] for r in out).items())))
    print('by area:', dict(sorted(collections.Counter(r['area'] for r in out).items())))
    sh = sum(v for k, v in other.items() if k.startswith('shared base'))
    print(f'offset hits that trace to neither a record nor a class row (other structures): {sum(other.values()) - sh} in '
          f'{sum(1 for k in other if not k.startswith("shared base"))} files; scene literals of a shared base (another '
          f'module\'s data at 0x060A000C / 0x06080078), left out: {sh}')
    if stale: print('overrides that no longer match a scanned line (file, line):', stale)


# ------------------------------------------------------------------------------------------------- the binary scan
def literal_events(word, lit_long, code):
    out = []
    for pc in sorted(code):
        i = disasm.decode(word(pc), pc)
        if i.lit is not None and i.litsize == 4:
            v = lit_long(i.lit) & 0xFFFFFFFF
            if v in SYMS: out.append((pc, 'lit', v, 4, f'{i.mn} {i.ops} = 0x{v:08X} {SYMS[v][0]}'))
    return out


def walk_events(wk, code):
    msi.INTEREST, msi.NEAR = REC_INTEREST, range(0)      # the record offsets of interest; no immediate events
    out, seen = [], set()
    for e in wk.events(code):                            # one event per access (a word access covers four offsets)
        if e[1] == 'acc' and (e[0], e[4]) not in seen:
            seen.add((e[0], e[4])); out.append(e)
    return out


# the cruder pass (the tracker drops a record pointer kept in r8-r14 across a branch target, which is how the compiler
# keeps it in a loop): in a function that calls the record getter (X002 export 11, 0x0602A084) or names a record array,
# every pointer formed with a specials offset: `add #0x38..0x43, rN`, or the offset put in r0 (`mov #imm, r0`, a pooled
# halfword for 0xAE, `mov #-82, r0` + `extu.b`) and used as an index (`@(r0,rN)`) within the next four instructions. A bare
# `mov #59` is not counted: 56-67 are character ids and counts everywhere
IMM_SET = REC_SPECIALS + (REC_WEAPON_SPECIAL,)
GETTER_LITS = {0x0602A084} | {b for b, n in msi.REC_ARRAYS}


def imm_events(word, lit_long, code):
    pcs = sorted(code)
    ins = [disasm.decode(word(pc), pc) for pc in pcs]
    if not any(i.lit is not None and i.litsize == 4 and (lit_long(i.lit) & 0xFFFFFFFF) in GETTER_LITS for i in ins):
        return []
    out = []
    for k, i in enumerate(ins):
        v = None
        if i.mn == 'add' and i.ops.startswith('#'):
            v = int(i.ops[1:].split(',')[0])
            if v in IMM_SET: out.append((i.pc, 'imm', v, 0, f'{i.mn} {i.ops} (a pointer + a specials offset)'))
            continue
        if i.mn == 'mov' and i.ops.startswith('#') and i.ops.endswith(',r0'):
            v = int(i.ops[1:].split(',')[0])
            if v == -82 and k + 1 < len(ins) and ins[k + 1].mn == 'extu.b' and ins[k + 1].ops == 'r0,r0': v = 0xAE
        elif i.mn == 'mov.w' and i.lit is not None and i.ops.endswith(',r0'):
            v = struct.unpack('>H', struct.pack('>I', lit_long(i.lit & ~3))[(i.lit & 2):(i.lit & 2) + 2])[0]
        if v in IMM_SET and any('@(r0,' in n.ops for n in ins[k + 1:k + 5]):
            out.append((i.pc, 'imm', v, 0, f'{i.mn} {i.ops} then an @(r0,rN) access (offset 0x{v:02X})'))
    return out


def funcs_of_blob(data, base, extra=()):
    m = disasm.Module(data, base)
    m.find_functions(extra=[a for a in extra if base <= a < base + len(data)])
    return {e: sorted(f['code']) for e, f in m.funcs.items()}


def known_entries(name, setup):
    """the function entries the finder may miss (a leaf with no prologue reached by jsr through a literal, as
    x013_special_fx): the .setup's FUNC lines and every ORIG(0x...) / LIB(.., 0x...) address of the module's C"""
    out = set()
    if setup and os.path.exists(setup):
        for ln in open(setup, encoding='utf-8'):
            if ln.startswith('FUNC '): out.add(int(ln.split()[1], 16))
    stem = os.path.splitext(os.path.basename(name))[0].lower()
    d = os.path.join(ROOT, 'decomp', 's3', 'effect' if name.startswith('effect/') else '')
    for fn in os.listdir(d):
        if fn.endswith('.c') and (fn[:-2] == stem or fn.startswith(stem + '_') or fn.startswith('lib')):
            for m in re.finditer(r'\b(?:ORIG\(|LIB\(\s*\w+\s*,\s*)(0x[0-9A-Fa-f]{8})', open(os.path.join(d, fn), encoding='utf-8',
                                                                                         errors='replace').read()):
                out.add(int(m.group(1), 16))
    return out


def scan_blob(disc, name, data, base, kind, extra=()):
    wk = msi.module_walker(data, base)
    word = lambda pc: struct.unpack_from('>H', data, pc - base)[0]
    lit_long = lambda a: struct.unpack_from('>I', data, a - base)[0] if base <= a < base + len(data) - 3 else 0
    res = []
    for e, code in sorted(funcs_of_blob(data, base, extra).items()):
        ev = walk_events(wk, code) + literal_events(word, lit_long, code) + imm_events(word, lit_long, code)
        res.append(dict(disc=disc, file=name, addr=e, size=2 * len(code), status='original image', events=ev, kind=kind))
    return res


def scan_engine():
    res = []
    s3 = os.path.join(WORK, 'S3')
    for fn in sorted(os.listdir(s3)):
        if not fn.endswith('.BIN') or not os.path.exists(os.path.join(s3, fn + '.setup')): continue
        setup = os.path.join(s3, fn + '.setup')
        base = msi.setup_base(setup)
        res += scan_blob('S3', fn, open(os.path.join(s3, fn), 'rb').read(), base, 'engine', known_entries(fn, setup))
    ed = os.path.join(s3, 'effect')
    for fn in sorted(os.listdir(ed)):
        if fn.endswith('.BIN'):
            res += scan_blob('S3', 'effect/' + fn, open(os.path.join(ed, fn), 'rb').read(), 0x06048D00, 'effect',
                             known_entries('effect/' + fn, None))
    return res


def scan_scenes(disc):
    import scenes
    scenes.set_disc(disc)
    sc, lib = scenes.Scenes(), scenes.Library()
    res = []
    for file in sorted(sc.data):
        d = sc.data[file]
        base = scenes.BASE
        wk = msi.module_walker(d, base)
        word = lambda pc, d=d: struct.unpack_from('>H', d, pc - base)[0]
        lit_long = lambda a, d=d: struct.unpack_from('>I', d, a - base)[0] if base <= a < base + len(d) - 3 else 0
        status = msi.scene_status(sc, lib, scenes, file)
        for a, f in sorted(sc.funcs[file].items()):
            ev = walk_events(wk, f['code']) + literal_events(word, lit_long, f['code']) + imm_events(word, lit_long, f['code'])
            res.append(dict(disc=disc, file=file, addr=a, size=f['size'], status=status[a], events=ev, kind='scene'))
    return res


RECORD_TAGS = ('REC', 'REC~', 'RG')


def is_record_event(e):
    return e[1] == 'acc' and e[4].split(' ')[0] in RECORD_TAGS


def c_function_addresses(rows):
    """{(module file stem, address)} of the C functions the site list names (ORIG(0x...) addresses)"""
    out = set()
    for r in rows:
        stem = os.path.splitext(os.path.basename(r['file']))[0].upper()
        a = r.get('address') or ''
        m = re.match(r'f_([0-9A-Fa-f]{8})$', r.get('function') or '')       # a scene's own C: f_0605E50C
        if not a and m: a = '0x' + m.group(1)
        try: out.add((stem, int(a, 16)))
        except ValueError: pass
    return out


def needs_row(e):
    """an event that should have a C row in its function: a record access (not +0x7F), an immediate of the cruder pass, a
    literal of a SYMS entry keyed by the id (not a shared base, not a table that is not keyed by the id)"""
    if is_record_event(e): return e[2] != REC_STORE
    if e[1] == 'imm': return True
    return e[1] == 'lit' and e[2] not in SHARED_BASE and SYMS[e[2]][1] != 'not by id'


def ev_text(e):
    if e[1] == 'acc': return 'record +0x%02X' % e[2]
    if e[1] == 'imm': return 'imm 0x%02X' % e[2]
    return SYMS[e[2]][0].split(' (')[0]


def cmd_bin(a):
    discs = [d for d in a.discs.split(',') if d]
    res = scan_engine()
    for d in discs:
        res += scan_scenes(d)
    rows, _, _ = sites()
    have = c_function_addresses(rows)
    L = []
    P = L.append
    P('Binary scan of every function (tools/decomp/special_id_sites.py bin): the original images, so every function whether')
    P('its C is linked or not: the engine modules and 1ST of S3, the 69 EFFECT.BIN blocks, the scene files of ' + ', '.join(discs) + '.')
    P('Events: (a) an access at a record\'s specials offset (+0x38-+0x43, +0xAE) or at +0x7F through a pointer the tracker')
    P('knows is a unit record (the record getter\'s result, a record array\'s address); (b) a pooled 32-bit literal that is one')
    P('of the scanner\'s SYMS (the specials\' tables, variables, functions and export slots); (c) the cruder pass: in a function')
    P('that calls the record getter (0x0602A084) or names a record array, a pointer formed with a specials offset (`add')
    P('#0x38..0x43`, or 0x38-0x43 / 0xAE put in r0 and used as an @(r0,rN) index): the tracker forgets a record pointer kept')
    P('in r8-r14 across a branch target, which is where the loops keep it.')
    P('')
    P('1. Functions per group, and how many have each kind of event')
    by = collections.defaultdict(collections.Counter)
    for r in res:
        k = (r['disc'], r['kind'], r['status'])
        by[k]['functions'] += 1
        if any(is_record_event(e) and e[2] != REC_STORE for e in r['events']): by[k]['fn record specials'] += 1
        if any(is_record_event(e) and e[2] == REC_STORE for e in r['events']): by[k]['fn record +0x7F'] += 1
        if any(e[1] == 'lit' for e in r['events']): by[k]['fn SYMS literal'] += 1
        if any(e[1] == 'imm' for e in r['events']): by[k]['fn imm (getter calls)'] += 1
    for k in sorted(by):
        P(f'   {k[0]:3s} {k[1]:7s} {k[2]:15s} ' + ' '.join(f'{n}={v}' for n, v in sorted(by[k].items())))
    P('')
    st = [(r, e) for r in res for e in r['events'] if is_record_event(e) and e[2] == REC_STORE]
    P(f'2. Accesses that cover +0x7F through a unit record pointer (the candidate store must have none): {len(st)}')
    for r, e in st: P(f'   {r["disc"]} {r["file"]} fn {r["addr"]:08X} {e[0]:08X} {e[4]}')
    P('')
    P('3. Engine and effect functions with an event, and whether the site list has a C row in that function')
    miss = 0
    for r in res:
        if r['kind'] not in ('engine', 'effect'): continue
        ev = [e for e in r['events'] if needs_row(e)]
        if not ev: continue
        stem = os.path.splitext(os.path.basename(r['file']))[0].upper()      # X013, E02 (the C: x013.c, effect/e02.c)
        ok = (stem, r['addr']) in have
        if not ok: miss += 1
        P(f'   {"C row" if ok else "NO C ROW"} {r["file"]:14s} {r["addr"]:08X}: ' + '; '.join(sorted({ev_text(e) for e in ev}))[:200])
    P(f'   functions with an event and no C row in the site list: {miss} (each read: section 1.5 of the plan)')
    P('')
    P('4. Scene functions with an event (as in 3), by status, and whether the site list has a C row in that function (a')
    P('   scene\'s own C names its functions f_<address>; a library function is matched by its own file only)')
    miss = 0
    for r in res:
        if r['kind'] != 'scene': continue
        ev = [e for e in r['events'] if needs_row(e)]
        if not ev: continue
        stem = os.path.splitext(os.path.basename(r['file']))[0].upper()
        ok = (stem, r['addr']) in have
        if not ok: miss += 1
        P(f'   {"C row" if ok else "NO C ROW"} {r["disc"]} {r["file"]} {r["addr"]:08X} ({r["status"]}): ' +
          '; '.join(f'{e[0]:08X} {e[4]}' for e in ev)[:240])
    P(f'   scene functions with an event and no C row in the site list: {miss}')
    P('')
    sh = collections.Counter((r['disc'], r['kind'], e[2]) for r in res for e in r['events'] if e[1] == 'lit' and e[2] in SHARED_BASE)
    P('5. Literals of the shared-base addresses (0x060A000C: X045 export 1 or other modules\' data at 0x060A0000; 0x06080078:')
    P('   X013 export 10 or another overlay at 0x06080000), counted, not listed')
    for k, v in sorted(sh.items()): P(f'   {k[0]} {k[1]} 0x{k[2]:08X}: {v}')
    P('')
    P('6. Scene functions with no C at all (every one, with or without an event)')
    for r in res:
        if r['kind'] == 'scene' and r['status'] == 'original':
            P(f'   {r["disc"]} {r["file"]} {r["addr"]:08X} size {r["size"]}: ' + (', '.join(f'{e[0]:08X} {e[4]}' for e in r['events'])[:400] or 'no event'))
    out = a.out or BIN_PATH
    open(out, 'w', encoding='utf-8', newline='\n').write('\n'.join(L) + '\n')
    json.dump([dict(r, events=[list(e) for e in r['events']]) for r in res if r['events']],
              open(os.path.join(os.environ.get('TMP', '.'), 'special_id_bin.json'), 'w'))
    print('\n'.join(L[:L.index('', 8) + 1]), f'-> {out}')


# ---------------------------------------------------------------------------------------------------------- data
def cmd_data(a):
    merged = os.path.join(WORK, 'data', 'merged')
    rd = lambda p: list(csv.DictReader(open(p, encoding='utf-8', newline='')))
    sp = rd(os.path.join(merged, 'specials.csv'))
    ids = [int(x['sf3sync_id'], 16) for x in sp]
    wide = [x for x in sp if int(x['sf3sync_id'], 16) > 0xFF]
    print(f'specials.csv: {len(sp)} rows, 0x{min(ids):02X}-0x{max(ids):X}; past 255: ' +
          ', '.join(f'{x["sf3sync_id"]} {x["name"]} (S1 {x["S1_id"] or "-"}, S2 {x["S2_id"] or "-"})' for x in wide))
    as_int = lambda v: int(v, 16) if v.lower().startswith('0x') else int(v)
    users = collections.defaultdict(list)
    counts = collections.Counter()
    for x in rd(os.path.join(merged, 'monster_types.csv')):
        for k in range(1, 13):
            v = (x.get(f'special{k}') or '').strip()
            if v and as_int(v): counts['monster_types special%d' % k] += 1
            if v and as_int(v) > 0xFF: users[v].append(f'monster type {x["sf3sync_id"]} {x["name"]} special{k}')
    for x in rd(os.path.join(merged, 'character_classes.csv')):
        for s in range(1, 5):
            for k in range(1, 4):
                v = (x.get(f'slot{s}_special{k}') or '').strip()
                if v and as_int(v): counts['character_classes'] += 1
                if v and as_int(v) > 0xFF: users[v].append(f'class row {x["sf3sync_id"]} {x["character_name"]} {x["class_name"]}')
    for x in rd(os.path.join(merged, 'items.csv')):
        for k in range(1, 5):
            if x.get(f'mod{k}_kind') == '18':
                v = as_int(x[f'mod{k}_value'])
                counts['items kind 18'] += 1
                if v > 0xFF: users[hex(v)].append(f'item {x["sf3sync_id"]} {x["name"]} mod{k} (kind 18)')
    for x in rd(os.path.join(merged, 'special_effects.csv')):
        if as_int(x['key']) > 0xFF: users[x['key']].append(f'special_effects key {x["key"]}')
    print('references (non-zero):', dict(counts))
    for k in sorted(users, key=lambda v: as_int(v)):
        print(f'  {k}: ' + '; '.join(users[k]))
    # the discs' own tables: who uses the source ids of the specials past 255
    for x in wide:
        for disc in ('S1', 'S2', 'S3', 'PD'):
            src = x.get(f'{disc}_id')
            if not src: continue
            sid = as_int(src)
            found = []
            for f, cols in (('monsters.csv', [f'special{k}' for k in range(1, 13)]),
                            ('character_classes.csv', [f'slot{s}_special{k}' for s in range(1, 5) for k in range(1, 4)])):
                p = os.path.join(WORK, 'data', disc, f)
                if not os.path.exists(p): continue
                for r in rd(p):
                    for c in cols:
                        v = (r.get(c) or '').strip()
                        if v and as_int(v) == sid: found.append(f'{f[:-4]} {r.get("id") or r.get("sf3sync_id")} {r.get("name") or r.get("character_name", "")} {c}')
            p = os.path.join(WORK, 'data', disc, 'items.csv')
            if os.path.exists(p):
                for r in rd(p):
                    for k in range(1, 5):
                        if r.get(f'mod{k}_kind') == '18' and as_int(r[f'mod{k}_value']) == sid:
                            found.append(f'items {r["id"]} {r["name"]} mod{k} (kind 18)')
            print(f'  {disc} 0x{sid:02X} ({x["name"]}, unified {x["sf3sync_id"]}): ' + ('; '.join(found) or 'no user'))


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('cmd', choices=['csv', 'bin', 'data'])
    ap.add_argument('--out')
    ap.add_argument('--discs', default='S3,S1,S2,PD')
    a = ap.parse_args()
    {'csv': cmd_csv, 'bin': cmd_bin, 'data': cmd_data}[a.cmd](a)


if __name__ == '__main__':
    main()
