"""The project's own lines in the scenarios' text banks (17 Nov 2026): data/text/added_lines.csv, one row a line, put in
the bank a scene's code shows it from, in a build with the switch that shows it. Nothing of the discs' text is in the
file: only the project's words.

    python -I tools/text/added_lines.py list                           the lines, their banks, ids, switches, status
    python -I tools/text/added_lines.py build --scenario S2 --switches FIX_PRISON_GLITCH [--out DIR]
                                                                       the port's banks with the lines of those
                                                                       switches added (the check without an image)

Columns: key; scenario (S1, S2: the port whose bank it goes into); bank (the scenario disc's X5 file, as its scene
table names it: the port's file is <prefix>T<its disc id, 4 hex>.BIN, port_scenes.py); id (the message id the C shows:
the bank's next, after the port's strings, so a bank's lines come in id order); switch (the build switch whose code
shows it: the line is added only with it on, so a build without it keeps the port's bank byte for byte); status (draft:
the words wait for the user's approval); text (x5lib.text_to_codes: ASCII, other codes as {XXXX}: {0003} a new line,
{0002} the end that waits for a button and closes the window); note.

banks_build.py `image` calls banks() with the image's files: each bank with a line of a switch that is on is decoded,
the lines appended, encoded again with the bank's own fonts (x5lib.encode), checked (every string as before, the new
ones at their ids) and written to the run's folder; the image takes that file in the port's place. The id is checked
against the bank: a port whose bank holds another number of strings stops the build (the C's id would show another
line).
"""
import os, sys, csv, json, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import x5lib

ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
LINES = os.path.join(ROOT, 'data', 'text', 'added_lines.csv')
PREFIX = {'S1': '_S', 'S2': '_2'}               # the port's file names (port_scenes.py SOURCES prefix)


def work():
    return os.environ.get('SF3_WORK') or os.path.normpath(os.path.join(ROOT, '..', '..', 'Work'))


def rows(path=LINES):
    with open(path, encoding='utf-8', newline='') as f:
        out = list(csv.DictReader(f))
    for r in out:
        r['id'] = int(r['id'], 0)
        r['codes'] = x5lib.text_to_codes(r['text'])
    return out


def port_name(scen, bank):
    """the port's file of the scenario disc's file BANK: its disc id (Work/<scen>/files.json, extract.py's list of the
    player's disc) in the port's name"""
    if scen not in PREFIX: sys.exit(f'added_lines: no port prefix for {scen}')
    files = json.load(open(os.path.join(work(), scen, 'files.json'), encoding='utf-8'))
    ids = [f['dirindex'] for f in files if f['name'] == bank]
    if len(ids) != 1: sys.exit(f'added_lines: {bank} is not a file of the {scen} disc (Work/{scen}/files.json)')
    return '%sT%04X.BIN' % (PREFIX[scen], ids[0])


def extend(data, lines, name=''):
    """the bank DATA with LINES (rows) appended at their ids -> the new bank's bytes"""
    x = x5lib.X5(data, name)
    strings = [list(s) for s in x.strings]
    for r in sorted(lines, key=lambda r: r['id']):
        if r['id'] != len(strings):
            sys.exit(f'added_lines: {r["key"]}: id 0x{r["id"]:X}, but {name}\'s next id is 0x{len(strings):X}')
        strings.append(list(r['codes']))
    out = x5lib.encode(strings, x.font_base, x.font_kanji)
    y = x5lib.X5(out, name + ' (with the project\'s lines)')
    strip = lambda s: list(s[:s.index(0)] if 0 in s else s)
    if [strip(s) for s in y.strings] != [strip(s) for s in strings]:
        sys.exit(f'added_lines: {name} with the lines does not decode as written')
    return out


def banks(scen, switches, files, out, path=LINES):
    """for banks_build.py image: FILES {image file name: path} (the port's banks among them), SWITCHES the switches on
    -> ({the port's bank name: the extended bank written in OUT}, [report lines]). Nothing when no line's switch is on"""
    todo = {}
    for r in rows(path):
        if r['scenario'] == scen and r['switch'] in switches:
            todo.setdefault(port_name(scen, r['bank']), []).append(r)
    res, rep = {}, []
    for n, lines in sorted(todo.items()):
        if n not in files: sys.exit(f'added_lines: {n} ({lines[0]["bank"]}) is not among the image\'s files')
        os.makedirs(out, exist_ok=True)
        new = extend(open(files[n], 'rb').read(), lines, n)
        p = os.path.join(out, n)
        open(p, 'wb').write(new)
        res[n] = p
        rep.append(f'{n} ({lines[0]["bank"]}): the project\'s lines ' + ', '.join(
            f'{r["key"]} 0x{r["id"]:X} ({r["switch"]}{", DRAFT" if r["status"] == "draft" else ""})' for r in lines)
            + f' (data/text/added_lines.csv): {os.path.getsize(files[n])} -> {len(new)} bytes')
    return res, rep


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('what', choices=('list', 'build'))
    ap.add_argument('--scenario', default='S2')
    ap.add_argument('--switches', default='', help='the switches on, comma-separated')
    ap.add_argument('--port', help='the port\'s mod folder (default Work/port/<S>bank/mod)')
    ap.add_argument('--out', help='the extended banks\' folder (default Work/tmp/added_lines)')
    a = ap.parse_args()
    if a.what == 'list':
        for r in rows():
            print(f'{r["key"]}: {r["scenario"]} {r["bank"]} ({port_name(r["scenario"], r["bank"])}) 0x{r["id"]:X}, '
                  f'switch {r["switch"]}, {r["status"]}: {r["text"]!r}')
        return
    port = a.port or os.path.join(work(), 'port', a.scenario + 'bank', 'mod')
    files = {n: os.path.join(port, n) for n in os.listdir(port)}
    res, rep = banks(a.scenario, set(s for s in a.switches.split(',') if s), files,
                     a.out or os.path.join(work(), 'tmp', 'added_lines'))
    print('\n'.join(rep) or 'no line of those switches')


if __name__ == '__main__':
    main()
