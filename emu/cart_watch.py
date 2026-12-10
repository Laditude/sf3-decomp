"""Cartridge watch (cart1, 6 Dec 2026; decomp/include/cart_map.h): run one of the project's emulator scripts on the cart-watch tracing
core with the 4 MB RAM cartridge in, and at the end report what touched each range of the cartridge's map: the bytes the master SH-2,
the slave and DMA (both SH-2 DMACs and the SCU's A-bus reads) read as data, the bytes anyone wrote (CPUs, DMA, the SCU DSP), and the
instructions either CPU executed there. A free-space claim must hold for readers as well as writers (memory rule "free-space evidence").

    python -I emu/cart_watch.py OUT_DIR [--range LO-HI | --image X.cue] [--prof] SCRIPT.py ARGS...

The core: D:/SF3Sync/toolchain/beetle-saturn-cartwatch (tools/tracecore/README.md "Cart watch"; SF3_CART_CORE overrides): the
profile core plus a read bitmap per reader and a write bitmap over the whole cartridge (bus 0x02400000-0x027FFFFF: the cached and
cache-through areas are one RAM, both counted). Every Host the script makes gets the core and the option 'Extended RAM (4MB)'.
The marks accumulate from power-on over every Host (a retro_reset keeps them). THE RULE (ca3, 7 Dec 2026): a range of the map may be used
when a switch that is on in the image owns it (decomp/include/cart_map.h CART_OWNERS_*; the switches from the builder's sidecar
X.sf3sync.json next to the image, found from --image or the script's own arguments); every other range must stay untouched, and writes
into those are logged with the writing instruction. --range LO-HI: the old fixed rule (that range alone, owners ignored), also the
rule when no sidecar is found (22420000-2243FFFF). --prof: the cycle profile (flag 128) summed by address for the
cartridge and work RAM-H (OUT_DIR/prof.json), for emu/cart_code_test.py.
Writes OUT_DIR/cart_watch.txt (a line per map range: bytes read by each reader, written, executed; then the range's writers) and
OUT_DIR/cart_watch.json. Exit status: the script's, or 3 when anything read, wrote or ran in --range."""
import sys, os, re, json, runpy, ctypes as C
from array import array

CORE = os.environ.get('SF3_CART_CORE', 'D:/SF3Sync/toolchain/beetle-saturn-cartwatch/mednafen_saturn_cartwatch_libretro.dll')
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
FLAGS = 2 | 8 | 16 | 32 | 64          # coverage, master reads, slave coverage and reads, DMA reads, writes (bitmap and log)
CART_BASE, CART_SIZE = 0x02400000, 0x400000


def cart_ranges(on=None):
    """[(name, lo, hi)] of cart_map.h (cache-through addresses), the free tail included. ON: the build's switches (None: unknown). The
    read cache's last 80 KB are the Extended characters' CHARS range with OPT_EXTENDED_CHARS (cex2) and the cache's own without it"""
    t = open(os.path.join(ROOT, 'decomp', 'include', 'cart_map.h'), encoding='utf-8').read()
    v = {k: int(x, 0) for k, x in re.findall(r'#define\s+(CART_\w+?)\s+(0x[0-9A-Fa-f]+)\b', t)}
    out = []
    for n in ('GFS_DIR', 'SPECIALS', 'SPELL_ROWS', 'SKILL_STATE', 'SKILL_TABLE', 'BATTLE', 'CODE'):
        out.append((n, v[f'CART_{n}_ADDR'], v[f'CART_{n}_ADDR'] + v[f'CART_{n}_BYTES']))
    if on is None or 'EXTENDED_CHARS' in on:
        out += [('RC', v['CART_RC_ADDR'], v['CART_CHARS_ADDR']), ('CHARS', v['CART_CHARS_ADDR'], v['CART_CHARS_ADDR'] + v['CART_CHARS_BYTES'])]
    else:
        out += [('RC', v['CART_RC_ADDR'], v['CART_FREE_ADDR'])]
    out += [('free tail', v['CART_FREE_ADDR'], v['CART_END'])]
    return out


def cart_owners():
    """{range name: [switches]} of cart_map.h's CART_OWNERS_* lines (the free tail is 'free tail'): the switches that own a range"""
    t = open(os.path.join(ROOT, 'decomp', 'include', 'cart_map.h'), encoding='utf-8').read()
    return {('free tail' if n == 'FREE' else n): x.split() for n, x in re.findall(r'#define\s+CART_OWNERS_(\w+)\s+"([^"]*)"', t)}


def image_switches(args, explicit=None):
    """the build's switches that are on, by the builder's sidecar next to the image (SF3Sync X.sf3sync.json): the --image argument, else
    the first argument of the script's that names an image (X.cue, or X whose sidecar exists). None when no sidecar is found."""
    cands = [explicit] if explicit else list(args)
    for a in cands:
        for base in (a[:-4] if a.lower().endswith('.cue') else a,):
            f = base + '.sf3sync.json'
            if os.path.isfile(f):
                sw = json.load(open(f, encoding='utf-8')).get('switches', [])
                on = set()
                for x in sw:
                    n, _, val = x.partition('=')
                    if val in ('', '1') or (val.lstrip('-').isdigit() and int(val) != 0): on.add(n)
                return on, f
    return None, None


def forbidden(on):
    """[(name, lo, hi)] the map's ranges no switch that is on owns (all of them when the switches are unknown)"""
    own = cart_owners()
    return [(n, a0, a1) for n, a0, a1 in cart_ranges(on) if not (on and any(w in on for w in own.get(n, [])))]


def runs(bits, lo, hi):
    """the marked bytes of [lo, hi) (bus offsets into the cartridge) as runs 'A-B' (cache-through addresses)"""
    out, a0, prev = [], None, None
    for a in range(lo, hi):
        if bits[a >> 3] >> (a & 7) & 1:
            if a0 is None: a0 = a
            prev = a
        elif a0 is not None:
            out.append((a0, prev)); a0 = None
    if a0 is not None: out.append((a0, prev))
    return out


def count(bits, lo, hi):
    """marked bytes in [lo, hi) (byte offsets; lo, hi multiples of 8 here)"""
    return sum(bin(x).count('1') for x in bits[lo >> 3:hi >> 3])


def main():
    sys.path.insert(0, HERE)
    import libretro_host as LH
    outd = sys.argv[1]
    args = sys.argv[2:]
    lo, hi, prof, image, explicit = 0x22420000, 0x22440000, False, None, None
    while args and args[0].startswith('--'):
        if args[0] == '--range': lo, hi = (int(x, 16) for x in args[1].split('-')); explicit = [('--range', lo, hi)]; args = args[2:]
        elif args[0] == '--image': image = args[1]; args = args[2:]
        elif args[0] == '--prof': prof = True; args = args[1:]
        else: break
    on, sidecar = image_switches(args[1:], image)
    forbid = explicit or (forbidden(on) if on is not None else [('proven range', lo, hi)])               # the rule: every range no switch of the build owns stays untouched (or --range's)
    if forbid: lo, hi = min(f[1] for f in forbid), max(f[2] for f in forbid)      # (the write log's window: the hull)
    os.makedirs(outd, exist_ok=True)
    script = os.path.abspath(args[0]); sys.argv = [script] + args[1:]
    st = dict(armed=False, writes=[], f=0, host=None, prof={})
    _init = LH.Host.__init__

    def init(self, *a, **k):
        k.pop('core', None); a = a[1:] if a else a
        opts = dict(k.pop('options', None) or {})
        opts['beetle_saturn_cart'] = 'Extended RAM (4MB)'
        _init(self, CORE, *a, options=opts, **k)
        st['host'] = self; st['armed'] = False
    LH.Host.__init__ = init
    _run = LH.Host.run
    buf = (C.c_uint32 * (5 * (1 << 16)))()
    N = 1 << 20
    pbuf = (C.c_uint32 * (3 * N))() if prof else None
    wlo, whi = lo & 0x0FFFFFFF, hi & 0x0FFFFFFF           # the write log's window: bus addresses

    def arm(L):
        L.retro_sf3trace_set.argtypes = [C.c_uint]
        L.retro_sf3trace_cart_marks.restype = C.c_void_p; L.retro_sf3trace_cart_marks.argtypes = [C.c_uint]
        L.retro_sf3trace_coverage.restype = C.c_void_p; L.retro_sf3trace_slave_coverage.restype = C.c_void_p
        L.retro_sf3trace_writelog.restype = C.c_size_t; L.retro_sf3trace_writelog.argtypes = [C.c_void_p, C.c_size_t, C.c_uint]
        L.retro_sf3trace_writelog_window.argtypes = [C.c_uint32, C.c_uint32]
        L.retro_sf3prof_dump.restype = C.c_size_t
        L.retro_sf3trace_reset(); L.retro_sf3trace_writelog_window(wlo, whi); L.retro_sf3trace_set(FLAGS | (128 if prof else 0))
        L.retro_sf3trace_writelog(C.addressof(buf), 1 << 16, 1)
        if prof: L.retro_sf3prof_dump(0, pbuf, N); L.retro_sf3prof_dump(1, pbuf, N)

    def run(self, frames=1):
        if frames != 1:
            for _ in range(frames): run(self, 1)
            return
        L = self.lib
        if not st['armed']:
            if st.get('marks') is None: arm(L)
            else: L.retro_sf3trace_writelog_window(wlo, whi); L.retro_sf3trace_set(FLAGS | (128 if prof else 0))
            st['armed'] = True; st['marks'] = True
        _run(self, 1)
        st['f'] += 1
        n = L.retro_sf3trace_writelog(C.addressof(buf), 1 << 16, 1)
        for i in range(min(n, 1 << 16)):
            st['writes'].append((st['f'],) + tuple(buf[5 * i:5 * i + 5]))
        if prof:
            for who in (0, 1):
                m = L.retro_sf3prof_dump(who, pbuf, N)
                a = array('I', C.string_at(pbuf, 12 * m))
                for i in range(0, len(a), 3):
                    ad = a[i]
                    if CART_BASE <= ad < CART_BASE + CART_SIZE or 0x06000000 <= ad < 0x06100000:
                        p = st['prof'].setdefault((who, ad), [0, 0]); p[0] += a[i + 1]; p[1] += a[i + 2]
    LH.Host.run = run
    sys.path.insert(0, os.path.dirname(script))
    rc = 0
    try:
        runpy.run_path(script, run_name='__main__')
    except SystemExit as e:
        rc = e.code if isinstance(e.code, int) else (0 if e.code is None else 1)
    finally:
        h = st['host']
        if h is not None and st.get('marks'):
            L = h.lib
            rd = [C.string_at(L.retro_sf3trace_cart_marks(i), 0x80000) for i in range(3)]
            wr = C.string_at(L.retro_sf3trace_cart_marks(3), 0x80000)
            cov = C.string_at(L.retro_sf3trace_coverage(), 0x60000)[0x20000:]          # the cartridge part: bit per halfword
            scov = C.string_at(L.retro_sf3trace_slave_coverage(), 0x60000)[0x20000:]
            ex = bytearray(0x80000)                                                     # executed, as a byte bitmap
            for i, (x, y) in enumerate(zip(cov, scov)):
                z = x | y
                if z:
                    for b in range(8):
                        if z >> b & 1:
                            a = (i << 4) + 2 * b
                            ex[a >> 3] |= 3 << (a & 7)
            lines = [f'cart watch: {st["f"]} frames, script {os.path.basename(script)} {" ".join(sys.argv[1:])}, exit {rc}',
                     'range                         master-read  slave-read  DMA-read     written  executed']
            res = {}
            for name, a0, a1 in cart_ranges(on):
                o0, o1 = (a0 & 0x0FFFFFFF) - CART_BASE, (a1 & 0x0FFFFFFF) - CART_BASE
                c = [count(rd[0], o0, o1), count(rd[1], o0, o1), count(rd[2], o0, o1), count(wr, o0, o1), count(ex, o0, o1)]
                res[name] = dict(lo=a0, hi=a1, master=c[0], slave=c[1], dma=c[2], written=c[3], executed=c[4])
                lines.append(f'{name:12} {a0:08X}-{a1 - 1:08X} {c[0]:11,} {c[1]:11,} {c[2]:9,} {c[3]:11,} {c[4]:9,}')
            touched = {}
            lines.append('the rule: ' + (f'{explicit[0][1]:08X}-{explicit[0][2] - 1:08X} (--range)' if explicit else
                         (f'every range no switch of the build owns (switches from {os.path.basename(sidecar)}: on = '
                          + ', '.join(sorted(on & {w for v in cart_owners().values() for w in v})) + ')') if on is not None else
                         'no sidecar found: the old fixed range 22420000-2243FFFF') + '; held: ' + (', '.join(f[0] for f in forbid) or 'none'))
            for k, bm in (('master reads', rd[0]), ('slave reads', rd[1]), ('DMA reads', rd[2]), ('writes', wr), ('executed', ex)):
                rr = []
                for fn, f0, f1 in forbid:
                    rr += runs(bm, (f0 & 0x0FFFFFFF) - CART_BASE, (f1 & 0x0FFFFFFF) - CART_BASE)
                touched[k] = [[CART_BASE + 0x20000000 + x, CART_BASE + 0x20000000 + y] for x, y in rr]
                lines.append(f'held ranges {k}: ' + (', '.join(f'{CART_BASE + 0x20000000 + x:08X}-{CART_BASE + 0x20000000 + y:08X}'
                                                              for x, y in rr[:24]) + (' ...' if len(rr) > 24 else '') or 'none'))
            inf = lambda a: any((f0 & 0x0FFFFFFF) <= a < (f1 & 0x0FFFFFFF) for _, f0, f1 in forbid)
            st['writes'] = [x for x in st['writes'] if inf(x[3] & 0x0FFFFFFF)]
            pcs = {}
            for x in st['writes']: pcs[x[2]] = pcs.get(x[2], 0) + 1
            lines.append(f'writes logged in the held ranges: {len(st["writes"])}' + (' by pc ' + ', '.join(
                f'{a:08X} x{n}' for a, n in sorted(pcs.items(), key=lambda t: -t[1])[:20]) if pcs else ''))
            lines += ['  f%d who %d size %d pc %08X addr %08X value %08X pr %08X' % (x[0], x[1] & 0xFF, x[1] >> 8, x[2], x[3], x[4], x[5])
                      for x in st['writes'][:20]]
            open(os.path.join(outd, 'cart_watch.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')
            json.dump(dict(frames=st['f'], ranges=res, range=[lo, hi], held=[f[0] for f in forbid], switches=sorted(on) if on is not None else None, touched=touched, writes=st['writes'][:2000]),
                      open(os.path.join(outd, 'cart_watch.json'), 'w', encoding='utf-8'), indent=1)
            if prof:
                json.dump({f'{w}:{a:08X}': v for (w, a), v in sorted(st['prof'].items())},
                          open(os.path.join(outd, 'prof.json'), 'w', encoding='utf-8'))
            print('\n'.join(lines[:16]), flush=True)
            if any(touched.values()) or st['writes']: rc = rc or 3
    sys.exit(rc)


if __name__ == '__main__':
    main()
