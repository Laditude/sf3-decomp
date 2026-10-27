"""Static check of a hybrid build (tools/decomp/hybrid.py): for every function of the module, the addresses its code
loads with mov.l (call and jump targets, callbacks: this module's function starts and code outside it) in the original
and in the hybrid (its slot, or its overflow copy when the slot is a jump stub), and where the two sets differ.

    python -I tools/decomp/callsets.py ORIGINAL.BIN HYBRID.BIN BASE C_FILE

A call the C dropped shows here though funcdiff can't see it: GCC deletes calls to an empty function it judges to
have no effect (X013 0x06082584, which SF3X hooks: mark such a function noipa), and calls inside the module aren't
calls out. Overflow copies count as their original function; the module's variables (just past its file) aren't
calls.
"""
import os, re, struct, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', 'sh2'))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'emu'))
from disasm import Module
from funcdiff import overflow
orig_p, hyb_p, base, c_file = sys.argv[1], sys.argv[2], int(sys.argv[3], 16), sys.argv[4]
orig, hyb = open(orig_p, 'rb').read(), open(hyb_p, 'rb').read()
ovl = overflow(hyb_p)
src = open(c_file, encoding='utf-8').read()
starts = sorted(set(Module(orig, base).find_functions()) | {int(x, 16) for x in re.findall(r'(?:ORIG|ENTRY)\((0x[0-9A-Fa-f]+)\)', src)})
ends = starts[1:] + [base + len(orig)]
fset = set(starts)


def code_at(addr):
    if base <= addr < base + len(orig): return hyb, base
    for a, d in ovl:
        if a <= addr < a + len(d): return d, a
    return None, None


def targets(data, dbase, lo, hi):
    """call-ish targets from mov.l @(disp,pc) literals in [lo, hi): addresses in the 0x06000000 work RAM that are
    function starts of this module or outside it (other modules' entry points)"""
    out = set()
    pc = lo
    while pc < hi - 1:
        w = struct.unpack_from('>H', data, pc - dbase)[0]
        if w & 0xF000 == 0xD000:                                   # mov.l @(disp,pc),rn
            lit = (pc & ~3) + 4 + (w & 0xFF) * 4
            if dbase <= lit <= dbase + len(data) - 4:
                v = struct.unpack_from('>I', data, lit - dbase)[0]
                if v in fset or (0x06000000 <= v < 0x06100000 and not (base <= v < base + len(orig)))                         or any(lo_ <= v < lo_ + len(d_) for lo_, d_ in ovl):
                    out.add(v)
        pc += 2
    return out


# overflow copies: stub target -> original function, and each copy's range
stub = {}
for a in starts:
    w = struct.unpack_from('>HHH', hyb, a - base)
    if w[1:] == (0x402B, 0x0009) and w[0] & 0xFF00 == 0xD000:
        lit = (a & ~3) + 4 + (w[0] & 0xFF) * 4
        stub[struct.unpack_from('>I', hyb, lit - base)[0]] = a
copies = sorted(stub)
VARS = base + len(orig)                          # the module's variables follow its file: not functions


def norm(ts):
    return {stub.get(v, v) for v in ts if not (VARS <= v < VARS + 0x2000)}     # (its variables: not calls)


bad = 0
for a, e in zip(starts, ends):
    t_o = targets(orig, base, a, e)
    d, db = code_at(a)
    lo, hi = a, e
    w = struct.unpack_from('>HHH', hyb, a - base)
    if w[1:] == (0x402B, 0x0009) and w[0] & 0xFF00 == 0xD000:      # an overflow stub: the code is elsewhere
        lit = (a & ~3) + 4 + (w[0] & 0xFF) * 4
        tgt = struct.unpack_from('>I', hyb, lit - base)[0]
        d, db = code_at(tgt)
        nxt = [x for x in copies if x > tgt]
        lo, hi = tgt, (min(nxt) if nxt else db + len(d)) if d else tgt
    t_h = targets(d, db, lo, hi) if d else set()
    t_o, t_h = norm(t_o), norm(t_h)
    t_h.discard(a)
    t_o.discard(a)
    miss, extra = t_o - t_h, t_h - t_o
    if miss or extra:
        bad += 1
        print(f'{a:08X}: original only {sorted(hex(x) for x in miss)}, hybrid only {sorted(hex(x) for x in extra)}')
print(f'{len(starts)} functions, {bad} with different targets')
