"""Keeps docs/bugs.csv (the bug list the builder reads) in step with docs/BUGS_AND_FIXES.md and the catalog.

    python -I tools/bugs_check.py             check (exit 1 on a problem)
    python -I tools/bugs_check.py --unlisted  also print the register rows that have no CSV row

The CSV lists the original game's bugs and the reasons a build may still carry them. Columns:
    id          lowercase words and dashes, unique
    title       the bug in plain words
    scenarios   S1;S2;S3;PD, the scenarios the bug is in (an engine bug of S3's engine counts for S1;S2;S3: S1 and S2
                content run on it)
    status      fixed-by-option | left | candidate | parked
                  fixed-by-option: fixed by the build option(s) in `option`; with no option it is built into the
                  engine or the data (every build has it fixed)
                  left: deliberately kept as the original (or unreachable)
                  candidate: a fix is planned or possible but isn't built; the bug is present in every build
                  parked: latent or waiting on something else; present
    option      the OPT name(s) without the OPT_ prefix, ';' between them (all must be on for the bug to be fixed)
    notes       plain words; "catalog: <item id>" names the builder item that is meant to fix it
    anchor      <section>:<first words of the register row's first cell> in BUGS_AND_FIXES.md; empty for a bug the
                register doesn't have

Checks: columns, unique ids, statuses, scenarios; every option exists in decomp/include/options.h; every anchor finds
its register row; every option of a catalog bug-fix item has a row, and every bug-fix item is named by a row's notes.
Register rows with no CSV row are counted (not an error: the register also holds fixes of SF3X's own code, optional
changes and tweaks that aren't original bugs)."""
import csv, os, re, sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(HERE)
MD = os.path.join(REPO, 'docs', 'BUGS_AND_FIXES.md')
CSV = os.path.join(REPO, 'docs', 'bugs.csv')
OPTIONS_H = os.path.join(REPO, 'decomp', 'include', 'options.h')
COLUMNS = ['id', 'title', 'scenarios', 'status', 'option', 'notes', 'anchor']
STATUSES = ('fixed-by-option', 'left', 'candidate', 'parked')
SLOTS = ('S1', 'S2', 'S3', 'PD')
HEADERS = {'Fix', 'Change', 'Issue', 'Bug'}
NOT_BUGS = {'remove-slowdown'}          # bug-fix folder items that fix no original bug (a hardware-limit mod)


def slug(text):
    return '-'.join(re.findall(r'[a-z0-9]+', text.lower())[:6])


def md_rows(path=MD):
    """{(section, row number): {anchor, first}} for every table row of the register"""
    out, sec, n = {}, None, 0
    for line in open(path, encoding='utf-8'):
        m = re.match(r'## (\d+)\.', line)
        if m:
            sec, n = int(m.group(1)), 0
            continue
        if not (sec and line.startswith('|')) or line.startswith('|---'): continue
        first = line.split('|')[1].strip()
        if first in HEADERS: continue
        n += 1
        out[(sec, n)] = {'anchor': f'{sec}:{slug(first)}', 'first': first}
    return out


def load(path=CSV):
    """the CSV's rows as dicts, scenarios and option as lists"""
    rows = []
    with open(path, encoding='utf-8', newline='') as f:
        for r in csv.DictReader(f):
            r['scenarios'] = [s for s in r['scenarios'].split(';') if s]
            r['option'] = [s for s in r['option'].split(';') if s]
            rows.append(r)
    return rows


def option_names():
    return set(re.findall(r'#define\s+OPT_([A-Z0-9_]+)\s', open(OPTIONS_H, encoding='utf-8').read()))


def check(unlisted=False):
    problems = []
    with open(CSV, encoding='utf-8', newline='') as f:
        head = next(csv.reader(f), [])
    if head != COLUMNS: problems.append(f'bugs.csv columns are {head}, not {COLUMNS}')
    rows = load()
    opts = option_names()
    mdr = md_rows()
    anchors = {v['anchor'] for v in mdr.values()}
    if len(anchors) != len(mdr): problems.append('BUGS_AND_FIXES.md: two rows of one section start with the same words (anchors clash)')
    seen = set()
    for r in rows:
        i = r['id']
        if not re.fullmatch(r'[a-z0-9][a-z0-9-]*', i or ''): problems.append(f'{i!r}: id is lowercase letters, digits and dashes')
        if i in seen: problems.append(f'{i}: id used twice')
        seen.add(i)
        if r['status'] not in STATUSES: problems.append(f'{i}: status {r["status"]!r} is not one of {", ".join(STATUSES)}')
        if not r['title'].strip(): problems.append(f'{i}: no title')
        if not r['scenarios'] or any(s not in SLOTS for s in r['scenarios']): problems.append(f'{i}: scenarios are S1, S2, S3, PD separated by ;')
        for o in r['option']:
            if o not in opts: problems.append(f'{i}: option {o} is not in decomp/include/options.h')
        if r['status'] == 'fixed-by-option' and not r['option'] and not r['notes'].strip():
            problems.append(f'{i}: fixed with no option needs a note saying where it is built in')
        if r['status'] != 'fixed-by-option' and r['option']: problems.append(f'{i}: only a fixed-by-option row names an option')
        if r['anchor'] and r['anchor'] not in anchors: problems.append(f'{i}: anchor {r["anchor"]} finds no row of BUGS_AND_FIXES.md')
    # the catalog's bug-fix items
    sys.path.insert(0, os.path.join(HERE, 'builder'))
    import catalog
    cat = catalog.load()
    listed = {o for r in rows for o in r['option']}
    notes = ' '.join(r['notes'] for r in rows)
    for m in cat.items.values():
        if not m['_file'].startswith('core/bug-fixes/') or m['kind'] != 'mod': continue
        for o in m['switches']:
            if o not in listed: problems.append(f'catalog {m["id"]}: switch {o} has no row in bugs.csv')
        if m['id'] not in NOT_BUGS and m['id'] not in notes and not any(o in listed for o in m['switches']):
            problems.append(f'catalog {m["id"]}: no row names it ("catalog: {m["id"]}" in a row\'s notes)')
    used = {r['anchor'] for r in rows if r['anchor']}
    missing = [v['first'] for v in mdr.values() if v['anchor'] not in used]
    print(f'{len(rows)} rows; {len(mdr)} register rows, {len(missing)} without a CSV row; {len(problems)} problems')
    if unlisted:
        for t in missing: print('  unlisted:', t[:90])
    for p in problems: print('  ' + p)
    return 1 if problems else 0


if __name__ == '__main__':
    sys.exit(check('--unlisted' in sys.argv))
