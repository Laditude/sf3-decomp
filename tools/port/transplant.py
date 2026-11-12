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
Data blocks (data = [(module, lo, hi)]): source module bytes copied after the functions; literals
pointing into a block, and 32-bit words inside a block pointing into a block or a copied function,
move with it (S1's X012 terrain tables, PORT_S1.md §6).
build(work, src, wanted, load_addr, data=()): wanted = [(module, entry)] (modules overlap: X007/X008,
X012/X022) -> (blob, {source entry or block start: new address}, report lines)."""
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


S1_HDR = (0x0605F000, 31)            # S1 scene header: base, entries (battle 31, field 7)


def header_addr(v, module):
    """an S1 scene-header address -> the same slot in S3's layout (s1layout's maps), else None"""
    import s1layout
    base, n = S1_HDR
    if not base <= v < base + 12 * n: return None
    k, r = divmod(v - base, 12)
    battle = module in ('X007', 'X011', 'X012', 'X013', 'X014', 'X015')
    m = s1layout.BATTLE_MAP if battle else s1layout.FIELD_MAP
    return s1layout.S3_BASE + 12 * m[k] + r if k in m else None


def build(work, src, wanted, load_addr, min_conf=0.6, data=(), force=(), remap=None):
    """remap (12 Nov 2026, tools/decomp/banks_build.py): an S3 address the address map gives -> where it is in the
    build the code runs with (the relinked modules move their functions); None: as the map gives it"""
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
            if lo <= v < hi or v in info or not is_ram(v) or any(dl <= v < dh for dm, dl, dh in data): continue
            if src == 'S1' and header_addr(v, n) is not None: continue
            vm = module_of(v, n)
            if v in force and vm: todo.append((vm, v)); continue
            h = xl.translate(v, ctx(n))
            if h.dst is not None and h.conf >= min_conf: continue
            if vm and v in funcs(vm).funcs and xl.fn.get(vm, {}).get(v, (None,))[0] is None: todo.append((vm, v))
    blob = bytearray(); new = {}
    for e in order:                                 # place: same alignment modulo 4
        n, m, f, lo, hi = info[e]
        while (load_addr + len(blob)) % 4 != lo % 4: blob += b'\x00\x09'[:1] if False else b'\x00'
        new[e] = load_addr + len(blob); blob += m.d[lo - m.base:hi - m.base]
        while len(blob) % 4: blob += b'\x00'
    blocks = []                                     # (lo, hi, new address)
    for dm, dl, dh in data:
        dd, db = mods[dm]
        while len(blob) % 4: blob += bytes(1)
        blocks.append((dl, dh, load_addr + len(blob))); new[dl] = load_addr + len(blob)
        blob += dd[dl - db:dh - db]
    def moved(v):
        for dl, dh, at in blocks:
            if dl <= v < dh: return at + v - dl
        return new.get(v)
    for dl, dh, at in blocks:                       # pointers inside the blocks
        for o in range(0, dh - dl - 3, 4):
            v = struct.unpack_from('>I', blob, at - load_addr + o)[0]
            nv = moved(v) if is_ram(v) else None
            if nv is not None: struct.pack_into('>I', blob, at - load_addr + o, nv)
        rep.append(f'{src} data {dl:08X}-{dh:08X} -> {at:08X}')
    for e in order:
        n, m, f, lo, hi = info[e]; at = new[e]; un = []
        for a, sz in f['lits'].items():
            if sz != 4: continue
            v = m.l(a); o = at - load_addr + (a - lo)
            if lo <= v < hi: nv = at + (v - lo)
            elif moved(v) is not None: nv = moved(v)
            elif not is_ram(v): continue                # a constant
            elif src == 'S1' and header_addr(v, n) is not None: nv = header_addr(v, n)
            else:
                h = xl.translate(v, ctx(n))
                nv = h.dst if h.dst is not None and h.conf >= min_conf else None
                if nv is not None and remap: nv = remap(nv)
            if nv is None: un.append(f'{v:08X}'); continue
            struct.pack_into('>I', blob, o, nv)
        rep.append(f'{src} {n} {e:08X} -> {at:08X} ({hi - lo} bytes)' + (f'; unresolved literals {", ".join(un)}' if un else ''))
    return bytes(blob), new, rep
