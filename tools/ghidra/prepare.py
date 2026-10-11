"""Prepare a disc's code modules for Ghidra.

    python prepare.py WORK TAG DISC [--names-from S3]

WORK: a folder outside the repository (it receives game code). TAG: S1, S2, S3 or PD.
DISC: that disc's Track 1 .bin or .iso.

Writes WORK/TAG/<module> (1ST.BIN, X0nn.BIN) and WORK/TAG/<module>.setup, read by SF3Setup.java:
    BASE <hex>                        load address of the module
    BLOCK <name> <file> <hex base>    resident code mapped next to it (1ST.BIN, X002.BIN)
    FUNC <hex> [name]                 function entries found by tools/sh2/disasm.py
    LABEL <hex> <name>                data names
    COMMENT <hex> <text>
Names come from docs/symbols/<tag>.csv. With --names-from S3, S3's names are carried to the
matching functions of this disc (tools/sh2/moddiff.py pairs functions across discs).
"""
import os, sys, csv, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.join(HERE, '..', '..')
for p in ('tools/sh2', 'tools/disc', 'tools'): sys.path.insert(0, os.path.join(ROOT, p))
from disasm import Module, find_base
from moddiff import compare
from iso import Iso

FIXED = {'1ST.BIN': 0x06004000, 'X001.BIN': 0x060F6000}
RESIDENT = [('1ST.BIN', 0x06004000), ('X002.BIN', 0x0602A000)]


def read_symbols(tag):
    p = os.path.join(ROOT, 'docs', 'symbols', f'{tag.lower()}.csv')
    out = {}
    if os.path.exists(p):
        for r in csv.DictReader(open(p)):
            out.setdefault(r['module'], []).append((int(r['address'], 16), r['name'], r['comment']))
    return out


def extract(disc, dest):
    iso = Iso(disc); mods = {}
    for e in iso.walk():
        n = e['name']
        if n == '1ST.BIN' or (n.startswith('X0') and n.endswith('.BIN')):
            d = iso.read(e['lba'], e['size']); mods[n] = d
            open(os.path.join(dest, n), 'wb').write(d)
    return mods


def load(data, name):
    m = Module(data, FIXED.get(name) or find_base(data)); m.find_functions(); return m


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('work'); ap.add_argument('tag'); ap.add_argument('disc'); ap.add_argument('--names-from')
    o = ap.parse_args()
    dest = os.path.join(o.work, o.tag); os.makedirs(dest, exist_ok=True)
    mods = extract(o.disc, dest)
    own = read_symbols(o.tag)
    src_mods = src_syms = None
    if o.names_from:
        src_dir = os.path.join(o.work, o.names_from)
        src_syms = read_symbols(o.names_from)
        src_mods = {n: open(os.path.join(src_dir, n), 'rb').read() for n in os.listdir(src_dir)
                    if n.endswith('.BIN')} if os.path.isdir(src_dir) else {}
    total_f = total_n = 0
    for name, data in sorted(mods.items()):
        m = load(data, name)
        names = {a: (n, c) for a, n, c in own.get(name, [])}
        if src_mods and name in src_mods and name in src_syms:
            s = load(src_mods[name], name)
            pairs, *_ = compare(s, m)
            for a, n, c in src_syms[name]:
                if a in pairs and pairs[a][0] not in names:   # functions only; data names stay per disc
                    names[pairs[a][0]] = (n, f'{c} [from {o.names_from} {a:08X}, similarity {pairs[a][1]:.2f}]'.strip())
        lines = [f'BASE {m.base:08X}']
        for rname, rbase in RESIDENT:
            if rname != name and rname in mods and not (rbase < m.end and m.base < rbase + len(mods[rname])):
                lines.append(f'BLOCK {rname[:-4]} {rname} {rbase:08X}')
        for e in sorted(m.funcs):
            n = names.get(e, (None, None))[0]
            lines.append(f'FUNC {e:08X}' + (f' {n}' if n else ''))
        for a, (n, c) in sorted(names.items()):
            if a not in m.funcs: lines.append(f'LABEL {a:08X} {n}')
            if c: lines.append(f'COMMENT {a:08X} {c}')
        open(os.path.join(dest, name + '.setup'), 'w').write('\n'.join(lines) + '\n')
        total_f += len(m.funcs); total_n += len(names)
    print(f'{o.tag}: {len(mods)} modules, {total_f} function entries, {total_n} names -> {dest}')


if __name__ == '__main__':
    main()
