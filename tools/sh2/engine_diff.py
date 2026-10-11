"""Compare the code modules of two SF3 discs, function by function.

    python engine_diff.py DISC_A DISC_B [--detail out.txt] [--json out.json]

DISC_A/DISC_B: Track 1 .bin (2352 or 2048-byte sectors) or .iso. Run on the original discs to see
Sega's own changes; translated discs give the same function counts. Compare translated discs when
one side is Scenario 1 (English), so the message banks share text.

Two kinds of difference are not counted as behaviour changes:
- file ids: modules name files by their position in the root directory, so a literal that points
  at the same file name on both discs is a renumbering;
- message ids: literals that select the same text in both discs' shared message bank (any X5 file),
  or that move by the bank's most common offset between the two discs.
What remains is listed per function: "value" (same instructions, different constants) and
"structural" (instructions added or removed), plus functions found on only one disc.
"""
import sys, os, re, json, argparse, collections
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(HERE, '..')); sys.path.insert(0, os.path.join(HERE, '..', 'disc'))
from disasm import Module, find_base
from moddiff import compare
from iso import Iso
from x5decode import X5, to_text

FIXED_BASE = {'1ST.BIN': 0x06004000, 'X001.BIN': 0x060F6000}


def read_disc(path):
    iso = Iso(path); files = {}; dirindex = {}
    for e in iso.walk():
        dirindex[e['dirindex']] = e['name']
        if e['name'] == '1ST.BIN' or (e['name'].startswith('X0') and e['name'].endswith('.BIN')):
            files[e['name']] = iso.read(e['lba'], e['size'])
        elif e['name'].startswith('X5') and 'BANK' not in files:   # every X5 file carries the shared bank
            files['BANK'] = iso.read(e['lba'], e['size'])
    return files, dirindex


def load(data, name, other=None):
    """Module at its load address; if it can't be found from this copy, use the other disc's."""
    base = FIXED_BASE.get(name) or find_base(data) or (other is not None and find_base(other)) or None
    if base is None: raise SystemExit(f'{name}: load address not found')
    m = Module(data, base); m.find_functions(); return m


def main():
    ap = argparse.ArgumentParser(); ap.add_argument('a'); ap.add_argument('b')
    ap.add_argument('--detail'); ap.add_argument('--json')
    o = ap.parse_args()
    fa, da = read_disc(o.a); fb, db = read_disc(o.b)
    bank_a = [to_text(s['codes']) for s in X5(fa['BANK']).all_strings()]
    bank_b = [to_text(s['codes']) for s in X5(fb['BANK']).all_strings()]
    pos_b = {}
    for i, s in enumerate(bank_b): pos_b.setdefault(s, i)
    shift = collections.Counter(pos_b[s] - i for i, s in enumerate(bank_a) if s in pos_b and s and i >= 0x200)
    msg_shift = shift.most_common(1)[0][0] if shift else 0
    num = lambda t: (lambda m: int(m.group(1), 0) if m else None)(re.search(r'=(-?0x[0-9a-f]+|-?\d+)', t))

    def renumbering(x, y):
        a, b = num(x), num(y)
        if a is None or b is None: return False
        if a in da and b in db and da[a] == db[b]: return True                      # same file
        if 0 <= a < len(bank_a) and 0 <= b < len(bank_b) and bank_a[a] and bank_a[a] == bank_b[b]: return True
        if 0x200 <= a < 0x1000 and b - a == msg_shift: return True                    # same message slot
        if a < 0 and b < 0 and b - a == -msg_shift: return True                       # negative offset form
        return False

    lines, summary = [], {}
    for name in sorted(n for n in fa if n in fb and n != 'BANK'):
        a, b = load(fa[name], name, fb[name]), load(fb[name], name, fa[name])
        pairs, removed, added, sa, sb = compare(a, b)
        renum, value, struct = 0, [], []
        for e, (c, r) in sorted(pairs.items()):
            if r == 1.0: continue
            if [t.split(' ')[0] for t in sa[e]] == [t.split(' ')[0] for t in sb[c]]:
                real = [(x, y) for x, y in zip(sa[e], sb[c]) if x != y and not renumbering(x, y)]
                if real: value.append((e, c, real))
                else: renum += 1
            else:
                struct.append((e, c, r, len(a.funcs[e]['code']) * 2))
        same = sum(1 for _, (_, r) in pairs.items() if r == 1.0)
        summary[name] = dict(base=hex(a.base), functions_a=len(sa), functions_b=len(sb), identical=same,
                             renumbered=renum, value=len(value), structural=len(struct),
                             only_a=len(removed), only_b=len(added),
                             bytes_only_a=sum(len(a.funcs[e]['code']) * 2 for e in removed),
                             bytes_only_b=sum(len(b.funcs[e]['code']) * 2 for e in added))
        if value or struct or removed or added:
            lines.append(f'== {name} (base {a.base:08X}): {same} identical, {renum} renumbered only, {len(value)} value, '
                         f'{len(struct)} structural, {len(removed)} only A, {len(added)} only B')
            for e, c, ch in value: lines.append(f'   value      {e:08X} -> {c:08X}: ' + '; '.join(f'{x} => {y}' for x, y in ch[:8]))
            for e, c, r, sz in struct: lines.append(f'   structural {e:08X} -> {c:08X}  similarity {r:.2f}  {sz} bytes')
            for e in removed: lines.append(f'   only A     {e:08X}  {len(a.funcs[e]["code"]) * 2} bytes')
            for e in added: lines.append(f'   only B     {e:08X}  {len(b.funcs[e]["code"]) * 2} bytes')

    print(f'message bank offset B-A: {msg_shift:+d}')
    print(f"{'module':9}{'base':>10}{'fnA':>5}{'fnB':>5}{'same':>6}{'renum':>6}{'value':>6}{'struct':>7}{'onlyA':>6}{'onlyB':>6}")
    for n, s in summary.items():
        print(f"{n:9}{s['base']:>10}{s['functions_a']:5}{s['functions_b']:5}{s['identical']:6}{s['renumbered']:6}"
              f"{s['value']:6}{s['structural']:7}{s['only_a']:6}{s['only_b']:6}")
    if o.detail: open(o.detail, 'w').write('\n'.join(lines) + '\n')
    if o.json: json.dump(summary, open(o.json, 'w'), indent=1)


if __name__ == '__main__':
    main()


def hunks(ma, ea, mb, eb, context=0):
    """Instruction-level differences between two versions of one function, with moved addresses
    shown symbolically (callees and data by their module-relative or RAM address)."""
    import difflib
    from disasm import decode, is_ram

    def rows(m, e):
        out = []
        for pc in sorted(m.funcs[e]['code']):
            ins = decode(m.w(pc), pc); s = str(ins)
            if ins.lit is not None and m.inside(ins.lit):
                v = m.l(ins.lit) if ins.litsize == 4 else m.w(ins.lit)
                reg = ins.ops.rsplit(',', 1)[1]
                if ins.litsize == 4 and (m.inside(v) or is_ram(v)): s = f'{ins.mn} =<addr>,{reg}'
                else: s = f'{ins.mn} ={v:#x},{reg}'
            elif ins.target is not None: s = ins.mn
            out.append((pc, s))
        return out

    a, b = rows(ma, ea), rows(mb, eb)
    sm = difflib.SequenceMatcher(None, [s for _, s in a], [s for _, s in b], autojunk=False)
    out = []
    for t, i1, i2, j1, j2 in sm.get_opcodes():
        if t == 'equal': continue
        out.append(f'      {t}:')
        out += [f'        A {pc:08X}  {s}' for pc, s in a[i1:i2]]
        out += [f'        B {pc:08X}  {s}' for pc, s in b[j1:j2]]
    return out
