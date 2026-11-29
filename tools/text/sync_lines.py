"""Lines the Synchronology's scenes show that the scenario's own text bank lacks (28 Nov 2026, sync7; the user's round 55:
"paste the actions/text of the Synbios S1 script into Medion's"): a line another scenario's disc has, appended to the
port's bank at the bank's next id, which the scene C sets the message counter (0x06023B04) to before its say call.

    python -I tools/text/sync_lines.py check [--scenario S2]      what each bank becomes (the player's discs: SF3_DISCS)

data/text/sync_lines.csv (message ids only, no text of the discs): scenario, bank (the disc's X5 file), id (the port's id
the line is appended at: the bank's next one, checked), source, source_bank, source_id, why. Only in a Synchronology
build (banks_build.py SYNC), with or without Leaders Speak: the step runs on the bank as the steps before it left it.
The line is the source's, with its name heading and closing code, its character names as the unified roster has them
(the same as Leaders Speak's: tools/text/leaders_speak.py Discs.unified). Within the directory table's place (LIMIT) as
the other text steps: a bank that would end past it stops the build (the scene C shows the lines).
"""
import os, sys, csv, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
for d_ in (HERE, os.path.join(ROOT, 'tools', 'port'), os.path.join(ROOT, 'tools', 'disc')):
    if d_ not in sys.path: sys.path.insert(0, d_)
import x5lib, leaders_speak as ls                    # noqa: E402

TABLE = os.path.join(ROOT, 'data', 'text', 'sync_lines.csv')
COLUMNS = ('scenario', 'bank', 'id', 'source', 'source_bank', 'source_id', 'why')


def table(path=TABLE):
    if not os.path.exists(path): return []
    with open(path, encoding='utf-8', newline='') as f:
        rows = list(csv.DictReader(f))
    for r in rows:
        r['id'] = int(r['id'], 16)
        r['source_id'] = int(r['source_id'], 16)
    return rows


def banks(scen, files, out, limit=None, rows=None, discs=None):
    """for banks_build.py image / all_dirs: FILES {image file name: path} (the port's banks among them) -> ({the port's bank
    name: the bank written in OUT}, [report lines])"""
    import added_lines
    rows = [r for r in (table() if rows is None else rows) if r['scenario'] == scen]
    if not rows: return {}, []
    discs = discs or ls.Discs()
    by = {}
    for r in rows: by.setdefault(r['bank'], []).append(r)
    res, rep = {}, []
    for bank in sorted(by):
        n = added_lines.port_name(scen, bank + '.BIN')
        if n not in files: sys.exit(f'Synchronology lines: {n} ({bank}) is not among the image\'s files')
        data = open(files[n], 'rb').read()
        x = x5lib.X5(data, n)
        strings = [list(s) for s in x.strings]
        got = []
        for r in sorted(by[bank], key=lambda r: r['id']):
            if r['id'] != len(strings):
                sys.exit(f'Synchronology lines: {n} ({bank}): the line for 0x{r["id"]:X} (the scene C\'s) comes where the '
                         f'bank\'s next id is 0x{len(strings):X}')
            src = discs.bank(r['source'], r['source_bank'] + '.BIN')
            if src is None or r['source_id'] >= len(src):
                sys.exit(f'Synchronology lines: {n}: no {r["source"]} disc with {r["source_bank"]} 0x{r["source_id"]:X} '
                         f'({discs.missing.get(r["source"])}): the scene C shows it')
            line = discs.unified(r['source'], src[r['source_id']])
            if ls.is_silent(line) or not ls.visible(line): sys.exit(f'Synchronology lines: {r["source_bank"]} 0x{r["source_id"]:X} is silent')
            if not ls.is_latin(line): sys.exit(f'Synchronology lines: {r["source_bank"]} 0x{r["source_id"]:X} is not Latin text (a Japanese source)')
            strings.append(ls.compose([], [line]))
            got.append(r)
        b = x5lib.encode(strings, x.font_base, x.font_kanji)
        b, _ = x5lib.compact(b, n)
        y = x5lib.X5(b, n)
        strip = lambda s: list(s[:s.index(0)] if 0 in s else s)
        if [strip(s) for s in y.strings] != [strip(s) for s in strings]:
            sys.exit(f'Synchronology lines: {n} does not decode as written')
        if limit and len(b) > limit: sys.exit(f'Synchronology lines: {n} would end past 0x{limit:X} ({len(b)} bytes)')
        if len(b) > x5lib.X5_RAM_LIMIT: sys.exit(f'Synchronology lines: {n} is {len(b)} bytes, past the text bank\'s {x5lib.X5_RAM_LIMIT}')
        os.makedirs(out, exist_ok=True)
        p = os.path.join(out, n)
        open(p, 'wb').write(b)
        res[n] = p
        rep.append(f'Synchronology lines: {n} ({bank}): {len(got)} lines appended at 0x{got[0]["id"]:X}-0x{got[-1]["id"]:X} (' +
                   ', '.join(f'{r["source"]} {r["source_bank"]} 0x{r["source_id"]:X}' for r in got) + f'), {len(data)} -> {len(b)} bytes')
    return res, rep


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('cmd', choices=('check',))
    ap.add_argument('--scenario', default='S2')
    ap.add_argument('--limit', type=int, default=46080)
    a = ap.parse_args()
    import added_lines
    files = {added_lines.port_name(a.scenario, r['bank'] + '.BIN'): None for r in table() if r['scenario'] == a.scenario}
    for n in files: files[n] = os.path.join(ls.work(), 'port', a.scenario + 'bank', 'mod', n)
    res, rep = banks(a.scenario, files, os.path.join(ls.work(), 'tmp', 'sync_lines_check'), limit=a.limit)
    print('\n'.join(rep) or 'no lines')


if __name__ == '__main__':
    main()
