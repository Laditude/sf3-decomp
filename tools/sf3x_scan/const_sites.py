"""List every place a module loads a given 16-bit constant (mov.w @(disp,PC),Rn) or 32-bit
constant (mov.l @(disp,PC),Rn), with the instructions around it.

    python const_sites.py WORK_DIR 0x019F [--before 12] [--after 6] [--modules X017.BIN,...]

WORK_DIR holds extracted modules with .setup files (BASE line) as written by tools/ghidra/prepare.py.
"""
import os, sys, struct, argparse
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'sh2'))
import disasm


def base_of(work, fn):
    st = os.path.join(work, fn + '.setup')
    if not os.path.exists(st): return None
    for ln in open(st, encoding='utf-8'):
        if ln.startswith('BASE'): return int(ln.split()[1], 16)


def sites(work, value, modules=None):
    for fn in sorted(os.listdir(work)):
        if not fn.endswith('.BIN') or (modules and fn not in modules): continue
        b = base_of(work, fn)
        if b is None: continue
        d = open(os.path.join(work, fn), 'rb').read()
        w = lambda a: struct.unpack_from('>H', d, a - b)[0]
        for o in range(0, len(d) - 1, 2):
            op = struct.unpack_from('>H', d, o)[0]; a = b + o
            if op >> 12 == 0x9:                      # mov.w @(disp,PC),Rn
                lit = a + 4 + (op & 0xFF) * 2
                if lit - b + 2 <= len(d) and w(lit) == value: yield fn, b, d, a, lit
            elif op >> 12 == 0xD:                     # mov.l @(disp,PC),Rn
                lit = ((a + 4) & ~3) + (op & 0xFF) * 4
                if lit - b + 4 <= len(d) and struct.unpack_from('>I', d, lit - b)[0] == value: yield fn, b, d, a, lit


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('work'); ap.add_argument('value')
    ap.add_argument('--before', type=int, default=12); ap.add_argument('--after', type=int, default=6)
    ap.add_argument('--modules')
    o = ap.parse_args()
    mods = set(o.modules.split(',')) if o.modules else None
    for fn, b, d, a, lit in sites(o.work, int(o.value, 0), mods):
        print(f'== {fn} {a:08X} (constant at {lit:08X})')
        for k in range(a - 2 * o.before, a + 2 * o.after + 2, 2):
            if b <= k < b + len(d) - 1:
                op = struct.unpack_from('>H', d, k - b)[0]
                print(f'   {">" if k == a else " "} {k:08X} {op:04X} {disasm.decode(op, k)}')


if __name__ == '__main__':
    main()
