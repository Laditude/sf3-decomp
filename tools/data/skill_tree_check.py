"""Check data/skills (the skill tree's four CSVs, made by skill_tree_import.py) and report what is filled and what is
missing (skill tree spec v2, phase 1).

    python tools/data/skill_tree_check.py [--dir data/skills] [--roster CSV] [--report PATH]

Checks: the ids against the roster sheet's own numbering (column "Ref": a Player row, not 60, at most 126, one row
each); the kinds (levelled / choice; a choice step at most 4 options); the gem colours (SS7's stat and element colours,
light grey for levelled steps); the names (at most 16 characters, the specials block's name length) and the
descriptions (at most two lines of the description bar, measured at the font's 8-pixel advance: spec v2 section 7,
an estimate until phase 3 measures the bar); blanks and missing values. The report (default
Work/data/skill_tree_check_report.txt) has the counts, the problems, what the owner's file must fill, and per
character which steps are empty. Exit 1 on errors (bad ids, kinds, counts or lengths), 0 when only values are missing."""
import os, sys, re, argparse, collections, textwrap
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(HERE, '..', 'randomizer'))
from common import from_csv, REPO, WORK_DATA, ELEMENTS   # noqa: E402
import roster                                            # noqa: E402

DIR = os.path.join(REPO, 'data', 'skills')
REPORT = os.path.join(WORK_DATA, 'skill_tree_check_report.txt')
LETTERS = ['C', 'D', 'E', 'F', 'G', 'H', 'L', 'M', 'N', 'O', 'P', 'Q', 'I', 'J', 'K']
KINDS = ('levelled', 'choice')
STEP_KINDS = ('levelled', 'choice', 'by_options')
GEMS = {'brown', 'red', 'silvery_blue', 'amber', 'bright_green', 'white', 'black', 'olive',        # SS7 elements
        'green', 'purple', 'scarlet', 'blue', 'yellow', 'lime', 'teal', 'pink', 'gold'}           # SS7 stats
LEVELLED_GEM = 'light_grey'
NAME_MAX = 16               # the specials block's name length (spec v2 section 7)
ADVANCE = 8                 # the font's advance in the description bar (spec v2 section 7: an estimate)
BAR_PX = 36 * ADVANCE       # one line of the bar (about 36 characters)
BAR_LINES = 2
MAX_ID = 126
RESERVED = 60
NO_VALUES_NEEDED = {'engine', 'spell_levels'}


def load(d, fn):
    p = os.path.join(d, fn)
    with open(p, encoding='utf-8-sig', newline='') as f:
        return from_csv(f.read())[1]


def bar_lines(text):
    """the description's lines in the bar: word-wrapped at BAR_PX with the fixed advance"""
    return textwrap.wrap(text, BAR_PX // ADVANCE) if text else []


def merged_names(fn):
    p = os.path.join(WORK_DATA, 'merged', fn)
    if not os.path.exists(p): return None
    with open(p, encoding='utf-8-sig', newline='') as f:
        return {re.sub(r'[^a-z0-9]+', '_', ' '.join(r['name'].replace('*', ' ').lower().split())).strip('_')
                for r in from_csv(f.read())[1]}


def run(d=DIR, roster_csv=None, report=REPORT, import_notes=(), workbook=''):
    if roster_csv is None:
        import skill_tree_import
        roster_csv = skill_tree_import.newest_roster()
    steps, effects, chars, texts = (load(d, f) for f in ('steps.csv', 'effects.csv', 'characters.csv', 'text.csv'))
    rost = {int(r['Ref']): r for r in roster.load(roster_csv) if r.get('Ref', '').isdigit()}
    err, miss, warn = [], [], []
    E = lambda *a: err.append(' | '.join(map(str, a)))
    M = lambda *a: miss.append(' | '.join(map(str, a)))
    W = lambda *a: warn.append(' | '.join(map(str, a)))
    eff = {e['id']: e for e in effects}
    txt = {t['key']: t for t in texts}
    # steps
    if len(steps) != 15: E('steps', f'{len(steps)} rows, not 15')
    kind_src = collections.Counter(s['kind_source'] for s in steps)
    stepk = {}
    for s in steps:
        stepk[s['column']] = s['kind']
        if s['kind'] not in STEP_KINDS: E('steps', s['column'], f'kind "{s["kind"]}" is not levelled / choice')
        if not s['icon_still']: M('steps', s['column'], 'no menu icon still')
    # ids
    ids = collections.Counter()
    for c in chars:
        who = f'Ref {c["ref"]} {c["sheet_name"]}'
        if not str(c['ref']).isdigit(): E(who, 'the Ref is not a number'); continue
        ref = int(c['ref']); ids[ref] += 1
        if ref == RESERVED: E(who, 'Ref 60 is the reserved id (the leader alias)')
        if ref > MAX_ID: E(who, f'Ref past the engine\'s {MAX_ID}')
        r = rost.get(ref)
        if r is None: E(who, 'no roster row with this Ref')
        elif r.get('Type') != 'Player': W(who, f'the roster row is Type "{r.get("Type")}", not Player')
    for ref, n in ids.items():
        if n > 1: E(f'Ref {ref}', f'{n} rows')
    players = sorted(k for k, r in rost.items() if r.get('Type') == 'Player' and k != RESERVED and k <= MAX_ID)
    no_row = [k for k in players if k not in ids]
    # cells
    spells, weapons = merged_names('spells.csv'), merged_names('weapon_types.csv')
    col = collections.defaultdict(collections.Counter)      # letter -> filled / none / blank
    empty_by_char = {}
    reset = []
    eff_used = collections.Counter()
    for c in chars:
        who = f'Ref {c["ref"]} {c["sheet_name"]}'
        blanks = []
        if c.get('reset_skills'): reset.append((c['ref'], c['sheet_name'], c['reset_skills']))
        mt = int(c['max_tier']) if str(c.get('max_tier', '')).isdigit() else None
        if mt is None: M(who, 'max tier unknown (no class line)')
        for l in LETTERS:
            k, e, a, o = (c.get(f'{l}_{f}', '') for f in ('kind', 'effect', 'arg', 'options'))
            if not e: col[l]['blank'] += 1; blanks.append(l); continue
            if e == 'none': col[l]['none'] += 1; continue
            col[l]['filled'] += 1
            eff_used[e] += 1
            if e not in eff: E(who, l, f'effect "{e}" not in effects.csv'); continue
            if k not in KINDS: E(who, l, f'kind "{k}" is not levelled / choice')
            sk = stepk.get(l)
            if sk in KINDS and k != sk: E(who, l, f'kind {k} but the step is {sk}')
            tier = LETTERS.index(l) % 3 + 1
            if mt is not None and tier > mt: W(who, l, f'a tier-{tier} step but the class line reaches tier {mt}')
            if k == 'choice':
                ops = [x for x in o.split(';') if x]
                if not ops: M(who, l, 'a choice step with no options')
                if len(ops) > 4: E(who, l, f'{len(ops)} options (at most 4)')
                for x in ops:
                    nm, _, gem = x.partition(':')
                    if not gem: M(who, l, f'option "{nm}": no gem colour (a stat or element colour of SS7)')
                    elif gem not in GEMS: E(who, l, f'option "{nm}": gem "{gem}" is not an SS7 colour')
            if k == 'levelled' and eff[e]['gem'] not in (LEVELLED_GEM, 'per_option'):
                E(who, l, f'levelled step with gem "{eff[e]["gem"]}"')
            if l == 'C' and k == 'levelled' and a not in ELEMENTS: E(who, l, f'element "{a}" unknown')
            if l == 'F' and a not in ELEMENTS: E(who, l, f'element "{a}" unknown')
            if l in ('G', 'H') and spells is not None and a not in spells:
                M(who, l, f'spell "{a}" is not in the spell table (an id from the owner)')
            if l == 'M' and weapons is not None and a not in weapons: M(who, l, f'weapon type "{a}" unknown')
            if l == 'E' and not a: M(who, l, f'whether D\'s type ({c.get("D_effect")}) takes the % or the flat Rates line')
        empty_by_char[c['ref']] = (c['sheet_name'], blanks)
    # effects: values, kinds
    for e in effects:
        if e['id'] not in eff_used: W('effect', e['id'], 'used by no character')
        if e['kind'] == 'levelled' and e['value_source'] not in NO_VALUES_NEEDED:
            if not e['values']: M('effect', e['id'], f'column {e["column"]}: no values for levels 1-4')
            elif len(e['values'].split('/')) != 4: E('effect', e['id'], f'values "{e["values"]}" are not 4')
        if e['kind'] == 'choice' and e['column'] == 'D' and e['value_source'] not in NO_VALUES_NEEDED and not e['values']:
            M('effect', e['id'], 'column D: no values (the glossary gives none)')
        if e['hook'] == 'undefined': M('effect', e['id'], f'column {e["column"]}: what it hooks is not defined')
        t = txt.get(e['id'], {})
        if re.search(r'\bx\b', t.get('sheet_text', '') + ' ' + t.get('sheet_variants', '')):
            M('effect', e['id'], 'the sheet text has "x" counts with no values')
    # text
    names_ok = descs_ok = 0
    for t in texts:
        if t['key'] not in eff: E('text', t['key'], 'no such effect')
        n, ds = t.get('name', ''), t.get('description', '')
        if not n: M('text', t['key'], 'no skill name')
        elif len(n) > NAME_MAX: E('text', t['key'], f'name "{n}" is {len(n)} characters (at most {NAME_MAX})')
        else: names_ok += 1
        if not ds: M('text', t['key'], 'no description')
        elif len(bar_lines(ds)) > BAR_LINES or any(len(x) * ADVANCE > BAR_PX for x in bar_lines(ds)):
            E('text', t['key'], f'description needs {len(bar_lines(ds))} lines of the bar (at most {BAR_LINES})')
        else: descs_ok += 1
    # the report
    out = []
    P = out.append
    P('Skill tree check (tools/data/skill_tree_check.py)')
    if workbook: P(f'workbook: {workbook}')
    P(f'CSVs: {d}\nroster: {roster_csv}\n')
    P('## Counts')
    P(f'characters: {len(chars)} rows (ids 0-59: {sum(1 for k in ids if k < 60)}, ids 61-126: '
      f'{sum(1 for k in ids if 60 < k <= MAX_ID)}); roster Player ids with no row: {len(no_row)}'
      + (f' ({", ".join(map(str, no_row[:20]))}{" ..." if len(no_row) > 20 else ""})' if no_row else ''))
    P(f'steps: {len(steps)}; kinds from the owner: {kind_src.get("owner", 0)}, from the proposal: '
      f'{kind_src.get("proposal", 0)}')
    tot = collections.Counter()
    P('per column (filled / "-" none / blank):')
    for s in steps:
        l = s['column']
        f, n, b = col[l]['filled'], col[l]['none'], col[l]['blank']
        tot.update(filled=f, none=n, blank=b)
        P(f'  {l} {s["tree_name"]} {s["step"]} (tier {s["tier"]}, {s["kind"]}, {s["kind_source"]}): {f} / {n} / {b}')
    P(f'cells: {tot["filled"]} filled, {tot["none"]} "-", {tot["blank"]} blank (of {len(chars) * 15})')
    lv = [e for e in effects if e['kind'] == 'levelled']
    P(f'effects: {len(effects)} ({len(lv)} levelled, {len(effects) - len(lv)} choice); with values: '
      f'{sum(1 for e in effects if e["values"])}, values from the engine or spell levels: '
      f'{sum(1 for e in effects if e["value_source"] in NO_VALUES_NEEDED)}, without: '
      f'{sum(1 for e in effects if not e["values"] and e["value_source"] not in NO_VALUES_NEEDED)}')
    P(f'text: {len(texts)} keys; names {names_ok} given, {len(texts) - names_ok} missing; descriptions {descs_ok} '
      f'given, {len(texts) - descs_ok} missing')
    P(f'Reset Skills holders: {len(reset)}' + (f' ({", ".join(f"{r[0]} {r[1]} in {r[2]}" for r in reset)})' if reset else ''))
    P(f'errors: {len(err)}; missing: {len(miss)}; warnings: {len(warn)}; import notes: {len(import_notes)}\n')
    if err:
        P('## Errors'); out.extend('  ' + x for x in err); P('')
    P('## Missing (what the owner\'s file must fill)')
    grouped = collections.OrderedDict()
    for x in miss:                      # one line a problem, the characters / effects it concerns listed
        parts = x.split(' | ')
        if parts[0].startswith('Ref '):
            subj, prob = parts[0].split(' ', 2)[-1], ' | '.join(parts[1:])
        else:
            subj, prob = parts[1], ' | '.join([parts[0]] + parts[2:])
        grouped.setdefault(prob, []).append(subj)
    for k, subs in grouped.items():
        P(f'  {k}  [{len(subs)}: {", ".join(subs)}]')
    for s in steps:
        if not col[s['column']]['filled']:
            P(f'  column {s["column"]} ({s["tree_name"]} {s["step"]}): empty for every character (fill it, or leave it '
              f'empty = no step: v2 section 7 item 6)' + (f'; its Rates note: "{s["rates"]}"' if s['rates'] else ''))
    if not reset: P('  Reset Skills: no holder named (spec v2 section 7 item 5)')
    if not any(60 < k <= MAX_ID for k in ids): P('  characters 61-126: no rows (none = no skill tree for them; v2 section 7 item 8)')
    if kind_src.get('proposal'): P(f'  kinds: {kind_src["proposal"]} columns still take v1\'s proposal (a "Kind" row replaces them)')
    P('')
    if warn:
        P('## Warnings'); out.extend('  ' + x for x in warn); P('')
    P('## Per character: the steps left blank')
    for ref in sorted(empty_by_char, key=int):
        nm, b = empty_by_char[ref]
        P(f'  {ref:>3} {nm:<10} {len(b):>2} blank: {" ".join(b)}')
    if import_notes:
        P('\n## Import notes (aliases, typos, checks)')
        for n in import_notes: P('  ' + ' | '.join(n))
    text = '\n'.join(out) + '\n'
    if report:
        os.makedirs(os.path.dirname(report), exist_ok=True)
        with open(report, 'w', encoding='utf-8', newline='') as f: f.write(text)
    head = text.split('## Missing')[0]
    print(head.rstrip())
    print(f'report: {report}')
    return 1 if err else 0


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('--dir', default=DIR)
    ap.add_argument('--roster')
    ap.add_argument('--report', default=REPORT)
    a = ap.parse_args()
    return run(a.dir, a.roster, a.report)


if __name__ == '__main__':
    sys.exit(main())
