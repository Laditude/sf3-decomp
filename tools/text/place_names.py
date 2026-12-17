"""The scenario's own place names in the port's text banks (16 Dec 2026, helper pn1; the owner's answer PN 1 "A", the lead's
handover Work/runs/agents/2026-12-16_inv1_handover.md section 2): a build-time text step, no engine code.

On S3's engine, X003's text code 23 prints message 0x20A + the scene row (banks.h BANK_PLACE_MSG): the location banner on
every area change (X008 `x008_field`: flag 0x12F, message 0x139 = {0017}{0006}) and the debug Scn's place (X018
`x018_scenes`). The port's S1 and S2 text banks hold S3's engine-shared messages there (tools/text/x5port.py: ids 0 to the
family start), so every S1/S2 area change named S3's place of the same row number: S1's Flagard (row 113) showed "Remotest
Indoors" (docs/ENGINE_NOTES.md "The location banner", 15 Oct 2026). This step writes the scenario's own names there:

- **The names**: the port's bank data's place block (tools/port/port_scenes.py, bank data version 11: one name a scene
  row, the disc's message S1 0x593 + row, S2 0x1E5 + row; the same block banks_build.place_block gives the file menu),
  as the codes the port has them. Nothing of the discs' text is in the repository: the block is made from the player's
  discs at build time.
- **The ids**: row r at 0x20A + r in every one of the port's text banks. S3 has 169 rows (0x20A-0x2B2); S1's rows 169-172
  and S2's rows 169-205 spill into 0x2B3 and up, S3's debug scene labels (X018 shows them only while S3's own bank is
  active). With EXTENDED_SPELLS the ids from 0x2D1 hold the new spells' names (tools/text/spell_text.py, the item text step
  before this one), so the rows whose id would be 0x2D1 or more (S2's 199-205) are left out.
- **Left out and reported**: a bank whose 0x20A-0x2B2 is not the scenario's common text (not the shared part every other
  bank has), an id a scene of the port reads as other text (the port's report: a shared-range id mapped there), a name
  with a code the bank's font can't take as it is (a kanji code, 0x100 and up, or a control code: the place block keeps
  no kanji table; the translated discs' names are ASCII).
- **The room**: each bank stays within LIMIT, the directory table's place as the earlier text steps keep it
  (item_text.place_limit, as Leaders Speak and the art pass). A bank that would pass it with every name (S2's battle
  bank _2T02D2 with the owner's R7 plan: 47,260 bytes laid out tight, 0xB800 = 47,104) takes the names of its own scene
  rows first (the rows whose scene loads it: the banner's), then the other rows' in row order as far as it fits; the rest
  keep the bank's text, reported. (17 Dec 2026: this rule is the lead's choice under the owner's PN 1 "A", because the
  bank has no room for every name: the pn1 handover's PN-A.)

The S3 bank's own text banks (the root's X5 files) are not touched: S3 keeps S3's text.

    python -I tools/text/place_names.py check --scenario S1|S2 [--ext] [--limit 0xB800]
        the step on the developer's port (Work/port/<S>bank: its bank data and mod/ banks, as the port leaves them): each
        bank's size before and after, what was left out
"""
import os, sys, re, struct
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import x5lib

PLACE0 = 0x20A              # banks.h BANK_PLACE_MSG: X003's code 23 prints 0x20A + the scene row
S3_ROWS = 169               # S3's scene rows: its names 0x20A-0x2B2, then its debug labels from 0x2B3 (X018)
SPELL0 = 0x2D1              # tools/text/spell_text.py NAME0: EXTENDED_SPELLS' first spell name


def strip(s):
    return list(s[:s.index(0)] if 0 in s else s)


def block_names(bd, off):
    """the place block of the port's bank data (version 11: {u16 count, u16 offset per row from the block, 0 none}, then
    0-ended big-endian code strings) -> [the row's codes, or None for a row with no name]"""
    n = struct.unpack_from('>H', bd, off)[0]
    out = []
    for k in range(n):
        o = struct.unpack_from('>H', bd, off + 2 + 2 * k)[0]
        if not o:
            out.append(None); continue
        s, p = [], off + o
        while True:
            c = struct.unpack_from('>H', bd, p)[0]
            p += 2
            if not c: break
            s.append(c)
        out.append(s)
    return out


def row_ids(rows, ext):
    """[(row, id)] for ROWS scene rows: 0x20A + row; with EXT (EXTENDED_SPELLS) none at 0x2D1 or past it"""
    return [(r, PLACE0 + r) for r in range(rows) if not (ext and PLACE0 + r >= SPELL0)]


def plain(codes):
    """whether a name's codes are the font's own glyphs (0x20-0xFF), which every bank of the port reads the same way"""
    return all(0x20 <= c < 0x100 for c in codes)


def own_rows(rows, names):
    """{the port's bank name: [the rows whose scene loads it]} from scenes.json's rows of the scenario's bank ('x5': the
    port's file id of the row's text) and NAMES {port file id: name}"""
    out = {}
    for r, row in enumerate(rows):
        n = names.get(row.get('x5')) if isinstance(row, dict) else None
        if n: out.setdefault(n, []).append(r)
    return out


def shared_targets(report):
    """the ids the port's report maps a source's shared-range id to ("shared-range ids 7C7->986, ..."): a scene reads
    them as that text, so they are not place names to replace"""
    out = set()
    for ln in report.splitlines():
        if 'shared-range ids' not in ln: continue
        seg = ln.split('shared-range ids', 1)[1].split('(')[0]
        out |= {int(b, 16) for _, b in re.findall(r'([0-9A-Fa-f]+)->([0-9A-Fa-f]+)', seg)}
    return out


def put(strings, names, pairs, only=None):
    """STRINGS (lists of codes) with NAMES[row] at the ids of PAIRS [(row, id)] (ONLY: a set of rows, else all) -> (new
    strings, the rows put); a row with no name gets an empty string (the scenario has no name for it)"""
    out = [list(s) for s in strings]
    done = []
    for r, i in pairs:
        if only is not None and r not in only: continue
        out[i] = list(names[r] or []) + [0]
        done.append(r)
    return out, done


def encode(strings, x, name):
    """STRINGS encoded with the bank X's own fonts, laid out tight (x5lib.compact), checked to decode as written"""
    b = x5lib.encode(strings, x.font_base, x.font_kanji)
    b, _ = x5lib.compact(b, name)
    y = x5lib.X5(b, name)
    if [strip(s) for s in y.strings] != [strip(s) for s in strings] or y.font_kanji != x.font_kanji:
        raise ValueError(f'place names: {name} does not decode as written')
    return b


def fit(strings, names, pairs, x, name, limit, own):
    """the bank's bytes with the names, within LIMIT: every row's if that fits, else OWN's (the rows whose scene loads the
    bank) and then the others' in row order as far as it fits -> (bytes or None when even OWN's don't fit, rows put)"""
    new, done = put(strings, names, pairs)
    b = encode(new, x, name)
    if limit is None or len(b) <= limit: return b, done
    first = [r for r, _ in pairs if r in own]
    rest = [r for r, _ in pairs if r not in own]
    lo, hi, best = 0, len(rest), None             # the most of REST (in row order) that fits with FIRST
    while lo <= hi:
        mid = (lo + hi) // 2
        new, done = put(strings, names, pairs, set(first + rest[:mid]))
        b = encode(new, x, name)
        if len(b) <= limit: best, lo = (b, done), mid + 1
        else: hi = mid - 1
    return best if best else (None, [])


def common(banks):
    """{id: codes} of 0x20A-0x2B2 that most of BANKS {name: strings} hold (the port's shared part, S3's names)"""
    import collections
    out = {}
    for i in range(PLACE0, PLACE0 + S3_ROWS):
        c = collections.Counter(tuple(strip(s[i])) for s in banks.values() if i < len(s))
        if c: out[i] = list(c.most_common(1)[0][0])
    return out


def is_port_bank(name, data):
    """one of the port's text banks: <prefix>T<id>.BIN (port_scenes.py KIND 'T') of the S2 layout with an X5 header"""
    return (name[:1] == '_' and name[2:3] == 'T' and len(data) >= 48 and struct.unpack_from('>I', data, 0)[0] == x5lib.RAM + 0x30
            and x5lib.RAM + 0x30 <= struct.unpack_from('>I', data, 36)[0] < x5lib.RAM + len(data))


def banks(scen, files, names, out, ext=False, limit=None, own=None, taken=()):
    """the step on the port's text banks among FILES {name: path} -> ({name: the bank written in OUT}, [report lines]).
    NAMES: block_names' list (one entry a scene row); EXT: EXTENDED_SPELLS on; LIMIT: the most a bank may take (None:
    unchecked); OWN: own_rows' map; TAKEN: ids a scene reads as other text (shared_targets)"""
    own = own or {}
    pairs = row_ids(len(names), ext)
    odd = sorted(r for r, _ in pairs if names[r] is not None and not plain(names[r]))
    clash = sorted(r for r, i in pairs if i in taken)
    pairs = [(r, i) for r, i in pairs if r not in odd and r not in clash]
    loaded = {}
    for n, p in sorted(files.items()):
        d = open(p, 'rb').read()
        if not is_port_bank(n, d): continue
        loaded[n] = (d, x5lib.X5(d, n))
    if not loaded: return {}, [f'place names ({scen}): no text bank of the port among the files']
    top = max((i for _, i in pairs), default=PLACE0)
    ref = common({n: x.strings for n, (_, x) in loaded.items()})
    res, rep, part, kept, grew = {}, [], [], [], []
    for n, (d, x) in sorted(loaded.items()):
        if len(x.strings) <= top or any(strip(x.strings[i]) != ref.get(i) for i in range(PLACE0, PLACE0 + S3_ROWS)):
            kept.append(f'{n} (not the shared text at 0x{PLACE0:X}-0x{PLACE0 + S3_ROWS - 1:X})'); continue
        b, done = fit(x.strings, names, pairs, x, n, limit, set(own.get(n, ())))
        if b is None:
            kept.append(f'{n} (its own rows {own.get(n, [])} alone pass 0x{limit:X})'); continue
        if len(done) < len(pairs):
            left = sorted({r for r, _ in pairs} - set(done))
            part.append(f'{n}: {len(done)} of {len(pairs)} rows within 0x{limit:X} (its own {own.get(n, [])} first); '
                        f'left with the bank\'s text: rows {_runs(left)}')
        if len(b) > len(d): grew.append(len(b) - len(d))
        os.makedirs(out, exist_ok=True)
        q = os.path.join(out, n)
        open(q, 'wb').write(b)
        res[n] = q
    big = max((os.path.getsize(q) for q in res.values()), default=0)
    rep.append(f'place names ({scen}): the scenario\'s own names at 0x{PLACE0:X} + row in {len(res)} of {len(loaded)} text banks '
               f'({len(pairs)} rows: 0x{PLACE0:X}-0x{max((i for _, i in pairs), default=PLACE0):X}'
               + (f'; rows from {(SPELL0 - PLACE0)} left out: EXTENDED_SPELLS\' names from 0x{SPELL0:X}' if ext and len(names) > SPELL0 - PLACE0 else '')
               + f'); the largest {big:,} bytes' + (f' (within 0x{limit:X})' if limit else '')
               + (f'; {len(grew)} grew, at most {max(grew)} bytes' if grew else '; none grew'))
    if odd: rep.append(f'place names ({scen}): rows {_runs(odd)} left out: a kanji or control code in the name (the block has no kanji table)')
    if clash: rep.append(f'place names ({scen}): rows {_runs(clash)} left out: the port maps a scene\'s shared text to the id')
    if part: rep += [f'place names ({scen}): {p}' for p in part]
    if kept: rep.append(f'place names ({scen}): banks kept as they are: ' + '; '.join(kept))
    return res, rep


def _runs(rows):
    rows = sorted(rows)
    out, a = [], None
    for k, r in enumerate(rows):
        if a is None: a = r
        if k + 1 == len(rows) or rows[k + 1] != r + 1:
            out.append(str(a) if a == r else f'{a}-{r}'); a = None
    return ', '.join(out) or 'none'


def main():
    import argparse, json, tempfile
    ap = argparse.ArgumentParser()
    ap.add_argument('what', choices=('check',))
    ap.add_argument('--scenario', choices=('S1', 'S2'), required=True)
    ap.add_argument('--ext', action='store_true', help='as with EXTENDED_SPELLS on')
    ap.add_argument('--limit', type=lambda v: int(v, 0))
    ap.add_argument('--port', help='the port folder (default Work/port/<S>bank)')
    a = ap.parse_args()
    sys.path.insert(0, os.path.join(HERE, '..', '..', 'emu'))
    from paths import WORK                        # (the main checkout's Work folder, from a worktree too)
    port = a.port or os.path.join(WORK, 'port', a.scenario + 'bank')
    bd = open(os.path.join(port, 'mod', {'S1': '_SB0000.BIN', 'S2': '_2B0000.BIN'}[a.scenario]), 'rb').read()
    off = struct.unpack_from('>10I', bd, 40)[9]
    report = open(os.path.join(port, 'report.txt'), encoding='utf-8').read()
    ids = {int(i): n for i, n in re.findall(r'^file (\d+) (\S+) \d+', report, re.M)}
    rows = json.load(open(os.path.join(port, 'scenes.json'), encoding='utf-8'))['banks'][{'S1': '1', 'S2': '2'}[a.scenario]]['rows']
    files = {os.path.basename(p): p for p in (os.path.join(port, 'mod', f) for f in os.listdir(os.path.join(port, 'mod')))}
    with tempfile.TemporaryDirectory() as t:
        res, rep = banks(a.scenario, files, block_names(bd, off), t, a.ext, a.limit, own_rows(rows, ids), shared_targets(report))
        print('\n'.join(rep))
        for n, q in sorted(res.items()):
            print(f'  {n}: {os.path.getsize(files[n]):,} -> {os.path.getsize(q):,} bytes')


if __name__ == '__main__':
    main()
