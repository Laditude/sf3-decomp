"""Import the owner's skill tree workbook into data/skills (skill tree spec v2, 9.1; phase 1).

    python tools/data/skill_tree_import.py [WORKBOOK.xlsx] [--roster CSV] [--out DIR] [--dry-run] [--no-check]

WORKBOOK: default the newest Work/incoming/skill_tree_*/*.xlsx. It is the owner's source: read only (openpyxl, so run
with plain `python`, not `python -I`: openpyxl is in the user's site-packages), never committed. The four CSVs it
writes are committed; a hand edit to one is overwritten by the next import, so the import prints a diff against the
files it replaces.

    data/skills/steps.csv       15 rows: slot 0-14, tree, step, tier, the sheet column, icon still, kind, kind_source
    data/skills/effects.csv     one row an effect: id, column, hook, kind, values (levels 1-4), value source, gem
    data/skills/characters.csv  one row a character, keyed by the roster's Ref: max tier, Reset Skills, then per
                                column: kind, effect, argument, options (option:gem colour;...)
    data/skills/text.csv        per effect: the skill name and description (blank until the owner writes them) and the
                                sheet's own words

The sheet is read by its labels, not fixed cells: the header row is the one holding "Friendship 1" ...; the column
"Character" (or "Ref", the roster sheet's own numbering, when the owner adds it: spec v2 section 7) keys a row; the
rows labelled "Menu Icon", "Rates" and (when the owner adds it) "Kind" are read; the glossary block is found by its
"Name" / "What it does" headers. Kinds without a "Kind" row come from spec v1's proposal (v1 Q7, v2 section 7) and are
marked kind_source=proposal, so the owner's file replaces them.

Aliases and typos are absorbed as tools/data/roster_import.py does (its SUPPORT_ALIASES, names matched by
merge.norm_name's rule) plus the typos spec v1 1.4 lists; every one used is listed. The checker
(skill_tree_check.py) runs at the end unless --no-check."""
import os, sys, re, glob, argparse, difflib, collections
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(HERE, '..', 'randomizer'))
from common import to_csv, from_csv, PROJECT, REPO, WORK_DATA, ELEMENTS   # noqa: E402
import roster                                    # noqa: E402  tools/randomizer/roster.py: the roster sheet reader

OUT = os.path.join(REPO, 'data', 'skills')
INCOMING = os.path.join(PROJECT, 'Work', 'incoming')

# the 15 steps (spec v2 section 2): (sheet column, header text it starts with, tree, step); slot = list index
STEPS = [('C', 'friendship 1', 1, 1), ('D', 'friendship 2', 1, 2), ('E', 'friendship 3', 1, 3),
         ('F', 'magic 1', 2, 1), ('G', 'magic 2', 2, 2), ('H', 'magic 3', 2, 3),
         ('L', 'physical 1', 3, 1), ('M', 'physical 2', 3, 2), ('N', 'physical 3', 3, 3),
         ('O', 'personal/class 1', 4, 1), ('P', 'personal/class 2', 4, 2), ('Q', 'personal/class 3', 4, 3),
         ('I', 'camp ability/movement', 5, 1), ('J', 'movement/camp', 5, 2), ('K', 'kill effect/camp', 5, 3)]
# (the 6 Dec 2026 workbook, Book2: tree 5's columns are Camp Ability/Movement (I), Movement/Camp Ability (J), Kill Effect/Camp
# Ability (K); the 4 Dec WIP file's were HQ effect, Kill effect, Innovator effect: the keys below also match those headers)
OLD_HEADS = {'I': 'hq effect', 'J': 'kill effect', 'K': 'innovator effect'}
LETTERS = [s[0] for s in STEPS]
TREES = {1: 'Friendship', 2: 'Magic', 3: 'Physical', 4: 'Personal/Class', 5: 'Effects'}
# spec v1 Q7 / v2 section 7: levelled C with one element, E, F, G (and H), M, N, tree 4, I, J (and K, tree 5's third);
# choice C with 2-3 elements (by_options), L; D a single choice
PROPOSAL = dict(C='by_options', D='choice', E='levelled', F='levelled', G='levelled', H='levelled', L='choice',
                M='levelled', N='levelled', O='levelled', P='levelled', Q='levelled', I='levelled', J='levelled',
                K='levelled')
KINDS = ('levelled', 'choice', 'by_options')
# the hook kind each column reaches (spec v2 9.4); some effects override it (HOOK_BY_EFFECT)
HOOK = dict(C='recompute_resist', D='friendship_type', E='friendship_amount', F='recompute_element', G='spell',
            H='spell', L='growth', M='weapon_type', N='special', O='undefined', P='undefined', Q='undefined', I='hq',
            J='movement', K='battle_trigger')
HOOK_BY_EFFECT = {'overwatch': 'turn', 'intercept': 'turn', 'double_turn': 'turn', 'charge': 'battle_trigger',
                  'knock': 'battle_trigger', 'retaliation': 'battle_trigger', 'channel': 'battle_trigger',
                  'carry_person': 'command', 'toss': 'command', 'teleport': 'command'}

# SS7's gem colours (DECISIONS round 85); levelled steps light grey (ST2)
ELEMENT_GEM = dict(earth='brown', fire='red', ice='silvery_blue', spark='amber', wind='bright_green', light='white',
                   dark='black', poison='olive')
STAT_GEM = dict(hp='green', mp='purple', atk='scarlet', def_='blue', agi='yellow', mov='lime', luk='teal',
                crit='pink', cntr='gold')
STAT_ALIASES = {'attack': 'atk', 'defence': 'def_', 'defense': 'def_', 'def': 'def_', 'agility': 'agi',
                'move': 'mov', 'movement': 'mov', 'luck': 'luk', 'critical': 'crit', 'counter': 'cntr'}
LEVELLED_GEM = 'light_grey'

# roster_import.py SUPPORT_ALIASES (copied: importing roster_import pulls in merge and every table module)
SUPPORT_ALIASES = {'succumb': 'crit evade', 'evade': 'dodge', 'resist': 'magic def'}
# spec v1 1.4's typos and the sheet's other spellings
ELEMENT_ALIASES = {'lightning': 'spark', 'thunder': 'spark'}
EFFECT_ALIASES = {'hp regen': 'regen hp', 'mp regen': 'regen mp'}
NAME_ALIASES = {'synthesis': 'syntesis'}
SPELL_ALIASES = {'antispell': 'dispel', 'divine wind': 'wind storm', 'ice prison': 'keppyoudo',
                 'gaki-oh': 'demon king', 'pen': 'penn'}                # as roster_import.py
NONE_MARKS = ('–', '—', '-', '–', '—')
# the friendship types whose values the engine already has (spec v1 3.1 rows 2-7): no values needed in the sheet
ENGINE_TYPES = {'attack', 'exp', 'gold', 'luck', 'crit_evade', 'dodge', 'magic_def', 'critical', 'magic', 'item',
                'defence', 'counter'}
# E (the bonus amount per friendship tier) by D's type: the Rates row's "%" or "flat numbers" line (spec v1 Q9); a type
# left out is asked (the checker lists it)
E_UNIT = {'attack': 'pct', 'exp': 'pct', 'gold': 'pct', 'crit_evade': 'pct', 'guard': 'pct', 'overwatch': 'pct',
          'intercept': 'pct', 'luck': 'flat', 'regen_hp': 'flat', 'regen_mp': 'flat', 'channel': 'flat',
          'charge': 'flat'}


def norm(s):
    return ' '.join(str(s or '').replace('*', ' ').lower().split())


def slug(s, words=6):
    w = re.sub(r'[^a-z0-9]+', ' ', norm(s)).split()
    return '_'.join(w[:words])


def quads(text):
    """every 'a/b/c/d' run of four numbers in a text, as strings"""
    return [m.group(0) for m in re.finditer(r'\d+(?:\.\d+)?(?:\s*/\s*\d+(?:\.\d+)?){3}', str(text or ''))]


def clean(v):
    if v is None: return ''
    s = str(v).strip()
    if isinstance(v, float) and v.is_integer(): s = str(int(v))
    return s


def element(name, notes, who, letter):
    k = norm(name)
    k2 = ELEMENT_ALIASES.get(k, k)
    if k2 != k: notes.append(('alias', who, name, f'{letter}: element "{name}" read as {k2}'))
    if name.strip() and name.strip() != name.strip().capitalize() and k2 in ELEMENTS:
        notes.append(('typo', who, name, f'{letter}: "{name}" read as {k2.capitalize()}'))
    return k2


def newest_workbook():
    c = [p for p in glob.glob(os.path.join(INCOMING, 'skill_tree_*', '*.xlsx')) if not os.path.basename(p).startswith('~$')]
    return max(c, key=lambda p: (os.path.basename(os.path.dirname(p)), os.path.getmtime(p))) if c else None


def newest_roster():
    c = glob.glob(os.path.join(INCOMING, 'roster_*', 'sf3xpand roster.csv'))
    return max(c, key=lambda p: os.path.basename(os.path.dirname(p))) if c else None


def read_sheet(path):
    import openpyxl
    wb = openpyxl.load_workbook(path, read_only=True, data_only=True)
    try:
        # the sheet that holds the tree's header row: the one named Skills (the 6 Dec workbook has Spells first), else the first
        # sheet with a cell starting "Friendship 1"
        ws = next((w for w in wb.worksheets if w.title.strip().lower() == 'skills'), None)
        if ws is None:
            for w in wb.worksheets:
                if any(clean(c).lower().startswith('friendship 1') for row in w.iter_rows(values_only=True) for c in row):
                    ws = w; break
        ws = ws or wb.worksheets[0]
        grid = [[clean(v) for v in row] for row in ws.iter_rows(values_only=True)]
        return ws.title, grid
    finally:
        wb.close()


def col_letter(i):
    s = ''
    i += 1
    while i: i, r = divmod(i - 1, 26); s = chr(65 + r) + s
    return s


def parse(grid, notes):
    """-> dict(cols={letter: index}, key_col, key_kind, rows=[(sheet row, key, sheet name, {letter: cell})],
    icons, rates, kinds, glossary, extra_rows)"""
    head_i = None
    for i, row in enumerate(grid):
        # the header row: the one with most of the steps' headers (the 6 Dec workbook lists them in column A too, further up)
        if sum(1 for l, key, _t, _s in STEPS for c in row if norm(c).startswith(key) or norm(c).startswith(OLD_HEADS.get(l, '#'))) >= 8:
            head_i = i; break
    if head_i is None: sys.exit('no header row (a cell starting "Friendship 1") in the workbook')
    head = grid[head_i]
    cols = {}
    for letter, key, _, _ in STEPS:
        hit = [j for j, c in enumerate(head) if norm(c).startswith(key)]
        if not hit and letter in OLD_HEADS: hit = [j for j, c in enumerate(head) if norm(c).startswith(OLD_HEADS[letter])]
        if not hit: notes.append(('column', 'header', key, f'no column headed "{key}": step {letter} has no data'))
        else: cols[letter] = hit[0]
        if hit and col_letter(hit[0]) != letter:
            notes.append(('column', 'header', key, f'"{key}" is in column {col_letter(hit[0])} (was {letter})'))
    ref_col = next((j for j, c in enumerate(head) if norm(c) == 'ref'), None)
    name_col = next((j for j, c in enumerate(head) if norm(c) in ('character', 'characters', 'name')), None)
    label_col = 0
    labelled = {}
    for i, row in enumerate(grid[:head_i]):
        if row and norm(row[label_col]): labelled[norm(row[label_col])] = row
    icons = {l: clean(labelled.get('menu icon', [''] * 99)[j]) if 'menu icon' in labelled else '' for l, j in cols.items()}
    rates = {l: clean(labelled['rates'][j]) for l, j in cols.items()} if 'rates' in labelled else {}
    kinds = {}
    if 'kind' in labelled:
        for l, j in cols.items():
            k = norm(labelled['kind'][j]).replace('levels', 'levelled').replace('leveled', 'levelled')
            if k: kinds[l] = k
    # the glossary: a "Name" cell with "What it does" right of it
    gloss = {}
    for i, row in enumerate(grid):
        for j, c in enumerate(row):
            if norm(c) == 'name' and j + 1 < len(row) and norm(row[j + 1]).startswith('what it does'):
                for r2 in grid[i + 1:]:
                    nm = clean(r2[j]) if j < len(r2) else ''
                    if not nm: continue
                    vals = [clean(r2[j + 2 + k]) if j + 2 + k < len(r2) else '' for k in range(4)]
                    desc = clean(r2[j + 1]) if j + 1 < len(r2) else ''
                    if not all(re.fullmatch(r'-?\d+(\.\d+)?', v) for v in vals):
                        q = quads(desc)
                        vals = q[0].replace(' ', '').split('/') if q else ['', '', '', '']
                    gloss[norm(nm)] = dict(name=nm, desc=desc, values='/'.join(vals) if all(vals) else '',
                                           note=clean(r2[j + 6]) if j + 6 < len(r2) else '')
                break
    used = set(cols.values()) | {ref_col, name_col}
    rows = []
    for i, row in enumerate(grid[head_i + 1:], head_i + 2):
        key = clean(row[ref_col]) if ref_col is not None and ref_col < len(row) else ''
        name = clean(row[name_col]) if name_col is not None and name_col < len(row) else ''
        if not key and not name: continue
        cells = {l: clean(row[j]) if j < len(row) else '' for l, j in cols.items()}
        rows.append((i, key, name, cells))
    return dict(cols=cols, ref_col=ref_col, rows=rows, icons=icons, rates=rates, kinds=kinds, glossary=gloss)


def roster_ids(path):
    rows = roster.load(path)
    by_name = collections.defaultdict(list)
    for r in rows:
        if r.get('Ref', '').isdigit(): by_name[norm(r.get('Characters'))].append(r)
    return rows, by_name


def max_tier(ref, rost_row):
    """the highest promotion tier (1-3) the character's class line reaches: the merged class line (Work/data/merged,
    made from the player's discs) with x002_class_tier's rule (class above 71: tier 3, above 31: tier 2), else the
    roster sheet's Class UP / P1 / P2"""
    p = os.path.join(WORK_DATA, 'merged', 'characters.csv')
    if ref < 60 and os.path.exists(p):
        if not hasattr(max_tier, 'line'):
            with open(p, encoding='utf-8-sig', newline='') as f:
                _, rs = from_csv(f.read())
            max_tier.line = {int(r['sf3sync_id'], 16): r.get('classes', '').split() for r in rs}
        line = max_tier.line.get(ref) or []
        if line:
            c = max(int(x, 16) for x in line)
            return (3 if c > 71 else 2 if c > 31 else 1), 'class_line'
    if rost_row:
        n = sum(1 for k in ('Class UP', 'Class P1', 'Class P2') if rost_row.get(k))
        if n: return n, 'roster_sheet'
    return '', ''


def build(sheet, rost, notes):
    rost_rows, by_name = rost
    by_ref = {int(r['Ref']): r for r in rost_rows if r.get('Ref', '').isdigit()}
    kinds = {}
    for l in LETTERS:
        if l in sheet['kinds']:
            k = sheet['kinds'][l]
            if k not in KINDS: notes.append(('kind', 'Kind row', l, f'kind "{k}" is not levelled / choice: proposal kept'))
            else: kinds[l] = (k, 'owner'); continue
        kinds[l] = (PROPOSAL[l], 'proposal')
    steps = []
    for slot, (l, key, tree, step) in enumerate(STEPS):
        steps.append(dict(slot=slot, tree=tree, tree_name=TREES[tree], step=step, tier=step, column=l,
                          header=key, icon_still=sheet['icons'].get(l, ''), kind=kinds[l][0],
                          kind_source=kinds[l][1], rates=sheet['rates'].get(l, '')))
    effects = collections.OrderedDict()      # id -> row
    texts = collections.OrderedDict()        # id -> (first sheet text, set of variants)

    def effect(eid, letter, text, values='', values2='', unit='', source='', note=''):
        if eid not in effects:
            k = kinds[letter][0]
            effects[eid] = dict(id=eid, column=letter, hook=HOOK_BY_EFFECT.get(eid, HOOK[letter]),
                                kind='levelled' if k == 'by_options' else k, values=values, values2=values2,
                                value_unit=unit, value_source=source,
                                gem=LEVELLED_GEM if k in ('levelled', 'by_options') else 'per_option',
                                used_by=0, note=note)
            texts[eid] = [text, set()]
        effects[eid]['used_by'] += 1
        texts[eid][1].add(text)
        return eid

    gl = sheet['glossary']
    rates = sheet['rates']
    rq = {l: quads(rates.get(l, '')) for l in LETTERS}
    chars = []
    seen = collections.Counter()
    for row_no, key, name, cells in sheet['rows']:
        who = f'row {row_no} {name or key}'
        ref, rr = None, None
        if key:
            if key.isdigit(): ref = int(key); rr = by_ref.get(ref)
            else: notes.append(('id', who, key, 'the Ref is not a number: row skipped')); continue
            if rr and name and norm(rr.get('Characters')) != NAME_ALIASES.get(norm(name), norm(name)):
                notes.append(('check', who, name, f'Ref {ref} is {rr.get("Characters")} in the roster sheet'))
        else:
            k = NAME_ALIASES.get(norm(name), norm(name))
            if k != norm(name): notes.append(('alias', who, name, f'name read as {k}'))
            cand = by_name.get(k, [])
            pl = [r for r in cand if r.get('Type') == 'Player'] or cand
            if not pl:
                close = difflib.get_close_matches(k, list(by_name), 1, 0.8)
                notes.append(('id', who, name, 'no roster row of that name' + (f' (close: {close[0]})' if close else '')
                              + ': row skipped')); continue
            if len(pl) > 1: notes.append(('check', who, name, f'{len(pl)} roster rows of that name: Ref {pl[0]["Ref"]} used'))
            rr = pl[0]; ref = int(rr['Ref'])
        seen[ref] += 1
        mt, mts = max_tier(ref, rr)
        c = dict(ref=ref, sheet_name=name, roster_name=(rr or {}).get('Characters', ''), max_tier=mt,
                 max_tier_source=mts, reset_skills='')
        dtype = ''
        for l in LETTERS:
            v = cells.get(l, '')
            kind, eid, arg, opts = '', '', '', ''
            if l not in sheet['cols'] or not v:
                pass
            elif v in NONE_MARKS:
                eid = 'none'
            else:
                if 'reset skill' in norm(v):     # (Reset Skills / Reset Skill Points)
                    c['reset_skills'] = l
                k = kinds[l][0]
                if l == 'C':
                    parts = [element(p, notes, who, l) for p in re.split(r'[/,&]| and ', v) if p.strip()]
                    order = sorted(dict.fromkeys(parts), key=lambda e: ELEMENTS.index(e) if e in ELEMENTS else 99)
                    if order != parts and len(parts) > 1:
                        notes.append(('alias', who, v, f'C "{v}" put in the element order: {"/".join(order)}'))
                    kind = ('levelled' if len(order) == 1 else 'choice') if k == 'by_options' else k
                    eid = effect('elem_res', l, rates.get(l, 'element resistance'), rq[l][0] if rq[l] else '', '',
                                 'pct', 'rates' if rq[l] else '')
                    if kind == 'levelled': arg = order[0]
                    else: opts = ';'.join(f'{e}:{ELEMENT_GEM.get(e, "")}' for e in order)
                elif l == 'F':
                    e = element(v, notes, who, l)
                    kind = k
                    eid = effect('elem_dmg_res', l, rates.get(l, 'element damage / resistance'),
                                 rq[l][0] if rq[l] else '', rq[l][1] if len(rq[l]) > 1 else '', 'damage|pct',
                                 'rates' if rq[l] else '')
                    arg = e
                elif l == 'D':
                    m = re.match(r'([^(]*)\((.*)\)', v)
                    base, qual = (m.group(1).strip(), m.group(2).strip()) if m else (v, '')
                    t = norm(base)
                    t2 = SUPPORT_ALIASES.get(t, EFFECT_ALIASES.get(t, t))
                    if t2 != t: notes.append(('alias', who, base, f'D "{base}" read as {t2}'))
                    g = gl.get(t2) or gl.get(t)
                    eid = slug(t2)
                    src = 'glossary' if g and g['values'] else ('engine' if eid in ENGINE_TYPES else '')
                    effect(eid, l, g['desc'] if g and g['desc'] else base, g['values'] if g else '', '',
                           'pct' if g and '%' in g['desc'] else '', src)
                    kind = k
                    if qual: arg = 'female_only' if 'female' in norm(qual) else slug(qual)
                    if kind == 'choice': opts = f'{eid}:'
                    dtype = eid
                elif l == 'E':
                    kind = k
                    eid = effect('friendship_amount', l, rates.get(l, v), rq[l][0] if rq[l] else '',
                                 rq[l][1] if len(rq[l]) > 1 else '', 'pct|flat', 'rates' if rq[l] else '')
                    if norm(v) not in ("per 'rates'", 'per header'): notes.append(('check', who, v, 'E is not "Per \'Rates\'"'))
                    arg = E_UNIT.get(dtype, '')
                elif l in ('G', 'H'):
                    kind = k
                    sp = norm(v)
                    sp2 = SPELL_ALIASES.get(sp, sp)
                    if sp2 != sp: notes.append(('alias', who, v, f'spell read as {sp2}'))
                    eid = effect('new_spell' if l == 'G' else 'class_spell', l, 'a new spell, or levels of it', '',
                                 '', 'spell_level', 'spell_levels')
                    arg = slug(sp2)
                elif l == 'M':               # (6 Dec workbook: the alternative weapon personal special, to be determined)
                    kind = k
                    eid = effect('alt_special', l, v, '', '', '', '')
                    arg = slug(v) if norm(v) != 'per header' else 'per_header'
                elif l == 'P':               # (6 Dec workbook: a new weapon type, or the heroes' personal spell)
                    kind = k
                    eid = effect('weapon_type', l, 'a new weapon type', '', '', '', '')
                    arg = slug(v)
                elif l == 'L':
                    kind = k
                    eid = effect('growth_boost', l, rates.get(l, v), '', '', '', '')
                    if norm(v) == 'per header': stats = []           # (6 Dec workbook: the header's rule by Max MP: HP/Atk/Def/Agi, or HP/MP/Atk/Def)
                    else: stats = [STAT_ALIASES.get(norm(p), norm(p)) for p in re.split(r'[/,+&]', v) if p.strip()]
                    if not stats: arg = 'per_header'
                    elif kind == 'choice': opts = ';'.join(f'{s.rstrip("_")}:{STAT_GEM.get(s, "")}' for s in stats)
                    else: arg = '/'.join(s.rstrip('_') for s in stats)
                elif l == 'N':
                    kind = k
                    base = v.split('(')[0].strip()
                    eid = effect('elemental_attack' if norm(v) == 'per header' else 'alt_special', l, v, '', '', '', '')
                    if norm(v) == 'per header': arg = 'per_header'      # (6 Dec workbook: the element by the header's rule, from the class data at build time)
                    q = quads(v)
                    if 'levelups specific' in norm(v) or 'level-ups specific' in norm(v):
                        arg = 'character_levels'
                        texts[eid][1].add(v)
                else:                               # I, J, K, O, P, Q: one effect per distinct text
                    kind = k
                    text = v.rstrip(' ,')
                    if text != v.strip(): notes.append(('typo', who, v, f'{l}: trailing comma dropped'))
                    if re.search(r'\bcan mass\b', text): notes.append(('typo', who, v, f'{l}: "can mass" (can miss?) kept as written'))
                    base = text.split('(')[0].strip() or text
                    t = norm(base)
                    t = EFFECT_ALIASES.get(t, t)
                    eid = slug(re.sub(r'[\d/%.]+', ' ', t), 5 if l == 'J' else 6)
                    if l in ('I', 'J', 'K'): eid = {'I': 'hq_', 'J': 'mv_', 'K': 'kill_'}[l] + eid
                    base_id, n = eid, 2
                    while eid in effects and norm(texts[eid][0]) != norm(text):
                        eid = f'{base_id}_{n}'; n += 1       # the same opening words, other values: its own effect
                    q = quads(text)
                    effect(eid, l, text, q[0].replace(' ', '') if q else '', q[1].replace(' ', '') if len(q) > 1 else '',
                           'pct' if q and '%' in text else '', 'cell' if q else '')
                    if l == 'I' and name and 'arthur' in norm(name) and 'ice' in norm(text):
                        notes.append(('check', who, v, 'I: Arthur\'s HQ text is Noon\'s (Arthur is Fire/Ice/Lightning): spec v1 1.4'))
            c[f'{l}_kind'], c[f'{l}_effect'], c[f'{l}_arg'], c[f'{l}_options'] = kind, eid, arg, opts
        chars.append(c)
    for ref, n in seen.items():
        if n > 1: notes.append(('id', f'Ref {ref}', str(ref), f'{n} rows: the checker refuses this'))
    chars.sort(key=lambda c: c['ref'])
    text_rows = []
    for eid, (first, variants) in texts.items():
        others = sorted(v for v in variants if norm(v) != norm(first))
        text_rows.append(dict(key=eid, name='', description='', sheet_text=first,
                              sheet_variants=' || '.join(others)))
    return steps, list(effects.values()), chars, text_rows


STEP_HEAD = ['slot', 'tree', 'tree_name', 'step', 'tier', 'column', 'header', 'icon_still', 'kind', 'kind_source',
             'rates']
EFFECT_HEAD = ['id', 'column', 'hook', 'kind', 'values', 'values2', 'value_unit', 'value_source', 'gem', 'used_by',
               'note']
CHAR_HEAD = ['ref', 'sheet_name', 'roster_name', 'max_tier', 'max_tier_source', 'reset_skills'] + \
            [f'{l}_{f}' for l in LETTERS for f in ('kind', 'effect', 'arg', 'options')]
TEXT_HEAD = ['key', 'name', 'description', 'sheet_text', 'sheet_variants']


def write_all(out, tables, dry):
    """write each CSV; print a diff against the file it replaces (a hand edit is overwritten)"""
    changed = 0
    for fn, head, rows in tables:
        p = os.path.join(out, fn)
        new = to_csv(head, rows)
        old = open(p, encoding='utf-8', newline='').read() if os.path.exists(p) else None
        if old == new:
            print(f'{fn}: unchanged ({len(rows)} rows)')
            continue
        changed += 1
        if old is None:
            print(f'{fn}: new ({len(rows)} rows)')
        else:
            d = list(difflib.unified_diff(old.split('\n'), new.split('\n'), f'{fn} (before)', f'{fn} (import)',
                                          n=0, lineterm=''))
            plus = sum(1 for x in d if x.startswith('+') and not x.startswith('+++'))
            minus = sum(1 for x in d if x.startswith('-') and not x.startswith('---'))
            print(f'{fn}: {minus} lines replaced or removed, {plus} added (a hand edit here is overwritten):')
            for x in d[:60]: print('   ', x[:200])
            if len(d) > 60: print(f'    ... {len(d) - 60} more diff lines')
        if not dry:
            os.makedirs(out, exist_ok=True)
            with open(p, 'w', encoding='utf-8', newline='') as f: f.write(new)
    return changed


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('workbook', nargs='?')
    ap.add_argument('--roster', help='the roster sheet CSV (default: the newest Work/incoming/roster_*)')
    ap.add_argument('--out', default=OUT)
    ap.add_argument('--dry-run', action='store_true', help='diff only, write nothing')
    ap.add_argument('--no-check', action='store_true')
    a = ap.parse_args()
    wb = a.workbook or newest_workbook()
    if not wb or not os.path.exists(wb): sys.exit('no workbook (give its path)')
    rp = a.roster or newest_roster()
    if not rp or not os.path.exists(rp): sys.exit('no roster sheet CSV (give --roster)')
    print(f'workbook: {wb}\nroster:   {rp}')
    notes = []
    title, grid = read_sheet(wb)
    sheet = parse(grid, notes)
    steps, effects, chars, texts = build(sheet, roster_ids(rp), notes)
    write_all(a.out, [('steps.csv', STEP_HEAD, steps), ('effects.csv', EFFECT_HEAD, effects),
                      ('characters.csv', CHAR_HEAD, chars), ('text.csv', TEXT_HEAD, texts)], a.dry_run)
    print(f'{len(chars)} characters, {len(effects)} effects, {len(steps)} steps; {len(notes)} import notes:')
    for n in notes: print('  ', ' | '.join(n))
    if not a.no_check and not a.dry_run:
        import skill_tree_check
        return skill_tree_check.run(a.out, rp, import_notes=notes, workbook=wb)
    return 0


if __name__ == '__main__':
    sys.exit(main())
