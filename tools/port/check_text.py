"""Check a ported bank's message ids against the source disc (docs/ROADMAP.md phase 1: text that doesn't
belong).

    python -I check_text.py WORK TAG

TAG: S1, S2 or PD. Reads WORK/port/<TAG>bank (scenes.json, report.txt, mod/). For every value the port
left alone in a scene's code (report: "id 0x.. at .. (use) left alone"), compares the text the source
disc shows for that id (the scene's own source bank) with the text the ported bank holds at the value
the ported scene file actually loads there (the pool word may have been renumbered through another
site that shares it). A difference matters when the value is used as a message at run time: the game
then shows the ported bank's text. A left-alone 'arg rN -> target' use is an argument of a flag function
(X002 slots 12-14 at S3's or the source's address, the port renumbers every other known call's argument):
a flag, counted, not listed; 'arg rN -> ?' (a call the scan couldn't name, build 68) and 'other' uses are
the ones to look at. A site whose word in the ported file is no PC-relative load is data the scan read as
code (a literal pool word such as 0x0603DD80 reads as mov.l @(disp,PC),r13): counted, not listed.

Talk tables (build 68): every message action of every talk table the port finds (header slot 1 and the
tables switched in through X022 slot 10, port_scenes.talk_tables) in the retargeted scene file
(WORK/port/TAG, the source's ids) must read in the ported bank, at the id the ported file holds, the text
the source bank holds at the source id (name codes the port spells out compared loosely). A table the
port missed shows here as a list of differing lines (S1's Saraband HQ answered "?" until build 68).
"""
import os, re, sys, json, struct, argparse, difflib
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', 'text')); sys.path.insert(0, os.path.join(HERE, '..', 'disc'))
import x5lib
from iso import Iso

B = 0x0605E000


def literal_at(d, pc):
    """the value a PC-relative load at pc reads (mov.l / mov.w @(disp,PC)), or None"""
    o = pc - B
    if not 0 <= o < len(d) - 1: return None
    w = struct.unpack_from('>H', d, o)[0]
    if w >> 12 == 0xD:
        a = ((pc + 4) & ~3) + (w & 0xFF) * 4 - B
        return struct.unpack_from('>I', d, a)[0] if a + 4 <= len(d) else None
    if w >> 12 == 9:
        a = pc + 4 + (w & 0xFF) * 2 - B
        return struct.unpack_from('>H', d, a)[0] if a + 2 <= len(d) else None
    return None


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('work'); ap.add_argument('tag', choices=['S1', 'S2', 'PD'])
    a = ap.parse_args()
    sys.stdout.reconfigure(encoding='utf-8', errors='replace')
    sys.path.insert(0, HERE)
    from port_scenes import SOURCES
    src = SOURCES[a.tag]
    out = os.path.join(a.work, 'port', f'{a.tag}bank')
    rep = open(os.path.join(out, 'report.txt'), encoding='utf-8').read()
    names = {int(m.group(1)): m.group(2) for m in re.finditer(r'^file (\d+) (\S+) \d+', rep, re.M)}
    rows = list(json.load(open(os.path.join(out, 'scenes.json'), encoding='utf-8'))['banks'].values())[0]['rows']
    num = lambda v: int(v, 0) if isinstance(v, str) else int(v)
    iso = Iso(x5lib.DISCS[a.tag]); by = {e['dirindex']: e for e in iso.walk()}
    x2 = open(os.path.join(a.work, a.tag, 'X002.BIN'), 'rb').read()
    tab = src['table']                           # the scene table's offset in the source X002 (port_scenes.py)
    cache = {}

    def bank(key, data_fn):
        if key not in cache: cache[key] = x5lib.X5(data_fn(), str(key)).strings
        return cache[key]

    def text(strings, i):
        return x5lib.codes_to_text(strings[i]) if strings is not None and i is not None and i < len(strings) else None

    # scene file -> (source bank strings, ported bank strings, ported file): from the rows that use it
    banks = {}
    for r, row in enumerate(rows):
        m = re.search(r'\((\S+\.BIN)\)', row['note'])
        if not m or 'not ported' in row['note'] or r >= src['rows']: continue
        x1n = m.group(1)
        sx5 = struct.unpack_from('>8H', x2, tab + 16 * r)[3]
        e = by.get(sx5)
        if e is None or num(row['x5']) not in names or num(row['x1']) not in names or x1n in banks: continue
        banks[x1n] = (bank(('src', sx5), lambda: iso.read(e['lba'], e['size'])),
                      bank(('port', num(row['x5'])), lambda: open(os.path.join(out, 'mod', names[num(row['x5'])]), 'rb').read()),
                      open(os.path.join(out, 'mod', names[num(row['x1'])]), 'rb').read())
    shown, seen, data, flags = 0, set(), 0, 0
    from port_scenes import FLAG_FUNCS, talk_ids
    flag_fns = FLAG_FUNCS | {src.get('x002', 0x0602A000) + 12 * k for k in (12, 13, 14)}
    for m in re.finditer(r'^  (\S+): id 0x([0-9A-F]+) at ([0-9A-F]{8}) \((.+?)\) left alone', rep, re.M):
        x1n, v, pc, use = m.group(1), int(m.group(2), 16), int(m.group(3), 16), m.group(4)
        if x1n not in banks or (x1n, pc) in seen: continue
        seen.add((x1n, pc))
        t_ = re.search(r'-> ([0-9A-F]{8})$', use)
        if use.startswith('arg') and t_ and int(t_.group(1), 16) in flag_fns: flags += 1; continue
        s_, p_, pd = banks[x1n]
        pv = literal_at(pd, pc)
        if pv is None: data += 1; continue
        ts, tp = text(s_, v), text(p_, pv)
        if ts != tp:
            shown += 1
            print(f'{x1n} {pc:08X} ({use}) id {v:#x} -> {pv:#x}\n    source: {(ts or "-")[:110]!r}\n    ported: {(tp or "-")[:110]!r}')
    print(f'{shown} left-alone values whose text differs ({len(banks)} scene files; {flags} flag arguments, {data} sites not code in the ported file)')
    # talk tables: source text at the source id == ported text at the ported id
    loose = lambda t: re.sub(r'\{0011\}\{[0-9A-F]{4}\}', '', t or '')
    ok, bad = 0, 0
    for x1n, (s_, p_, pd) in sorted(banks.items()):
        rp = os.path.join(a.work, 'port', a.tag, x1n)
        if x1n.startswith('X1BTL') or not os.path.exists(rp): continue
        for o, v in talk_ids(open(rp, 'rb').read()):
            nv = struct.unpack_from('>I', pd, o)[0] if o + 4 <= len(pd) else None
            ts, tp = text(s_, v), text(p_, nv)
            if ts is not None and tp is not None and (ts == tp or difflib.SequenceMatcher(None, loose(ts), tp).ratio() > 0.85):
                ok += 1; continue
            bad += 1
            print(f'{x1n} talk action at +{o:04X}: id {v:#x} -> {nv if nv is None else hex(nv)}\n'
                  f'    source: {(ts or "-")[:110]!r}\n    ported: {(tp or "-")[:110]!r}')
    print(f'talk tables: {ok} lines read the source text, {bad} differ')


if __name__ == '__main__':
    main()
