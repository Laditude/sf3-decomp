"""Engine functions a source scenario's scenes call that S3 lacks (docs/PORT_S1.md §3): copy them
from the source module into the cartridge, with their engine references translated to S3.

A function is copied whole (its code and the literal pools inside its extent) to an address with the
same alignment modulo 4, so its PC-relative loads and branches still work. Each 32-bit literal:
  - inside the function: moved with it;
  - another function being copied: its new address;
  - else the S3 address xlate gives (functions, slots, data; confidence >= min_conf);
  - else, when it is the entry of a source function with no S3 counterpart: that function is copied
    too (transitively);
  - else unresolved (reported; the literal keeps the source value).
Functions must not branch out of their extent (checked).
build(work, src, wanted, load_addr): wanted = [(module, entry)] (modules overlap: X007/X008, X012/X022)
-> (blob, {source entry: new address}, report lines)."""
import os, sys, struct
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', 'sh2')); sys.path.insert(0, HERE)
from disasm import Module, decode, is_ram
from xlate import Xlate


def _modules(work, src):
    d = os.path.join(work, src); out = {}
    for fn in sorted(os.listdir(d)):
        if fn.endswith('.BIN') and os.path.exists(os.path.join(d, fn + '.setup')):
            base = int(open(os.path.join(d, fn + '.setup')).read().split()[1], 16)
            out[fn[:-4]] = (open(os.path.join(d, fn), 'rb').read(), base)
    return out


FIELD = ['X008', 'X021', 'X022']     # resident with field scenes (X007/X008 and X012/X022 share addresses)
def ctx(n):
    return [n] + ([m for m in FIELD if m != n] if n not in ('X007', 'X011', 'X012', 'X013', 'X014', 'X015') else []) +         ['1ST', 'X001', 'X002', 'X003', 'X004', 'X005', 'X006']


def build(work, src, wanted, load_addr, min_conf=0.6):
    xl = Xlate.load(os.path.join(work, 'port', f'xlate_{src}_S3.json'))
    mods = _modules(work, src); parsed = {}
    def module_of(a, prefer=None):
        if prefer and mods[prefer][1] <= a < mods[prefer][1] + len(mods[prefer][0]): return prefer
        for n, (d, b) in mods.items():
            if b <= a < b + len(d): return n
    def funcs(n):
        if n not in parsed:
            d, b = mods[n]; m = Module(d, b); m.find_functions(); parsed[n] = m
        return parsed[n]
    todo = list(wanted); order = []; info = {}; rep = []
    while todo:                                     # closure: entries with no S3 counterpart
        n, e = todo.pop(0)
        if e in info: continue
        m = funcs(n) if n else None
        f = m.funcs.get(e) if m else None
        if f is None: raise ValueError(f'{e:08X}: not a function of {src}')
        lo = e; hi = max(max(f['code']) + 2, max([a + s for a, s in f['lits'].items()] or [0]))
        for pc in sorted(f['code']):
            x = decode(m.w(pc), pc)
            if x.target is not None and x.mn not in ('jsr', 'jmp') and not lo <= x.target < hi:
                raise ValueError(f'{e:08X}: branch at {pc:08X} leaves the function')
        info[e] = (n, m, f, lo, hi); order.append(e)
        for a, sz in f['lits'].items():
            if sz != 4: continue
            v = m.l(a)
            if lo <= v < hi or v in info or not is_ram(v): continue
            h = xl.translate(v, ctx(n))
            if h.dst is not None and h.conf >= min_conf: continue
            vm = module_of(v, n)
            if vm and v in funcs(vm).funcs and xl.fn.get(vm, {}).get(v, (None,))[0] is None: todo.append((vm, v))
    blob = bytearray(); new = {}
    for e in order:                                 # place: same alignment modulo 4
        n, m, f, lo, hi = info[e]
        while (load_addr + len(blob)) % 4 != lo % 4: blob += b'\x00\x09'[:1] if False else b'\x00'
        new[e] = load_addr + len(blob); blob += m.d[lo - m.base:hi - m.base]
        while len(blob) % 4: blob += b'\x00'
    for e in order:
        n, m, f, lo, hi = info[e]; at = new[e]; un = []
        for a, sz in f['lits'].items():
            if sz != 4: continue
            v = m.l(a); o = at - load_addr + (a - lo)
            if lo <= v < hi: nv = at + (v - lo)
            elif v in new: nv = new[v]
            elif not is_ram(v): continue                # a constant
            else:
                h = xl.translate(v, ctx(n))
                nv = h.dst if h.dst is not None and h.conf >= min_conf else None
            if nv is None: un.append(f'{v:08X}'); continue
            struct.pack_into('>I', blob, o, nv)
        rep.append(f'{src} {n} {e:08X} -> {at:08X} ({hi - lo} bytes)' + (f'; unresolved literals {", ".join(un)}' if un else ''))
    return bytes(blob), new, rep
