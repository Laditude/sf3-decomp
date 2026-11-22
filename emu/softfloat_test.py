"""EFFECT.BIN block 27's software floating point (the disc's copy of GCC's fp-bit / dp-bit and its 64-bit and multiply
helpers, 47 routines 0x0604C6B8-0x0604E37E) against the toolchain's own libgcc (sh2eb-elf-gcc 14.2, multilib -m2 -mb), both
running in sh2emu from the same state: the same arguments, results compared as bit patterns (r0, r1).

    python -I emu/softfloat_test.py [--lg DIR] [--random 4000] [--only NAME,...]

The libgcc image (a folder with lg.bin = .text + .rodata linked at 0x02700000 and syms.txt: `nm -n` lines "ADDR NAME"; built
from the toolchain's libgcc.a by build_lg() when --lg has none) is written into the cartridge RAM of any effect state
(Work/runs/effect/cap/E27 or E02: the code at 0x06048D00 is the block's original; the block's own helper ef_lshr is in the
state's block).

Inputs: every pair of ~50 special doubles (zeros of both signs, infinities, quiet and signalling NaNs with payloads and
signs, the smallest and largest denormal, the smallest normal, DBL_MAX, 1.0 and its neighbours, rounding ties (1 + 2^-53 and
the like), 2^53, 2^31 boundaries) plus random pairs with exponents near each other (cancellation), far apart and equal
(carry), random denormals; floats likewise; the integer conversions at INT_MIN, INT_MAX, powers of two and their
neighbours, every fractional boundary; the 64-bit shifts at 0..63; products at the limits.
A result differs as: VALUE (numbers apart), NANBITS (both NaN, other sign or payload), NANNOT (one NaN, the other not),
CMP (an ordering function: a result of the same sign class is the same; reported by sign when only the magnitude apart).
"""
import os, sys, struct, random, argparse, collections
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(HERE, '..', 'tools', 'decomp'))
import funcdiff as F
import effects
from paths import WORK
from sh2emu import StopEmu

M32 = 0xFFFFFFFF
LG = 0x02700000
SCR = 0x060E0000                       # scratch buffers (the struct tests)
T = collections.OrderedDict()          # disc address -> (name, libgcc symbol, kind)
for addr, name, sym, kind in [
    (0x0604CAF8, '__adddf3', '___adddf3', 'dd>d'), (0x0604CB58, '__subdf3', '___subdf3', 'dd>d'),
    (0x0604CF80, '__muldf3', '___muldf3', 'dd>d'), (0x0604D140, '__divdf3', '___divdf3', 'dd>d'),
    (0x0604D290, '__cmpdf2', '___cmpdf2', 'dd>i'), (0x0604D2D8, '__eqdf2', '___eqdf2', 'dd>i'),
    (0x0604D338, '__nedf2', '___nedf2', 'dd>i'), (0x0604D398, '__gtdf2', '___gtdf2', 'dd>i'),
    (0x0604D3FC, '__gedf2', '___gedf2', 'dd>i'), (0x0604D460, '__ltdf2', '___ltdf2', 'dd>i'),
    (0x0604D4C0, '__ledf2', '___ledf2', 'dd>i'), (0x0604D528, '__floatsidf', '___floatsidf', 'i>d'),
    (0x0604D5B4, '__fixdfsi', '___fixdfsi', 'd>i'), (0x0604D644, '__negdf2', '___negdf2', 'd>d'),
    (0x0604D6AC, '__truncdfsf2', '___truncdfsf2', 'd>f'), (0x0604D6FC, '__lshrdi3', '___lshrdi3', 'lshr'),
    (0x0604D778, '__muldi3', '___muldi3', 'll>l'), (0x0604DB04, '__addsf3', '___addsf3', 'ff>f'),
    (0x0604DB58, '__subsf3', '___subsf3', 'ff>f'), (0x0604DCFC, '__mulsf3', '___mulsf3', 'ff>f'),
    (0x0604DE14, '__divsf3', '___divsf3', 'ff>f'), (0x0604DF40, '__cmpsf2', '___cmpsf2', 'ff>i'),
    (0x0604DF84, '__eqsf2', '___eqsf2', 'ff>i'), (0x0604DFE0, '__nesf2', '___nesf2', 'ff>i'),
    (0x0604E03C, '__gtsf2', '___gtsf2', 'ff>i'), (0x0604E09C, '__gesf2', '___gesf2', 'ff>i'),
    (0x0604E0FC, '__ltsf2', '___ltsf2', 'ff>i'), (0x0604E158, '__lesf2', '___lesf2', 'ff>i'),
    (0x0604E1B8, '__floatsisf', '___floatsisf', 'i>f'), (0x0604E228, '__fixsfsi', '___fixsfsi', 'f>i'),
    (0x0604E2B0, '__negsf2', '___negsf2', 'f>f'), (0x0604E308, '__extendsfdf2', '___extendsfdf2', 'f>d'),
    (0x0604E35C, '__mulsi3', '___mulsi3', 'ii>i'),
    # the internals (the same struct layouts: compared on the memory they write)
    (0x0604C6B8, 'pack_d', '___pack_d', 'pack_d'), (0x0604C830, 'unpack_d', '___unpack_d', 'unpack_d'),
    (0x0604D1A0, 'fpcmp_parts_d', '___fpcmp_parts_d', 'cmpparts'), (0x0604D67C, 'make_dp', '___make_dp', 'make_dp'),
    (0x0604D844, 'pack_f', '___pack_f', 'pack_f'), (0x0604D914, 'unpack_f', '___unpack_f', 'unpack_f'),
    (0x0604DE68, 'fpcmp_parts_f', '___fpcmp_parts_f', 'cmpparts_f'), (0x0604E2E4, 'make_fp', '___make_fp', 'make_fp')]:
    T[addr] = (name, sym, kind)
# not compared by name: _fpadd_parts (d, f), _fpmul_parts (d, f), _fpdiv_parts (d, f): static in libgcc too, checked through the
# operators above (0x0604C91C, 0x0604CBDC, 0x0604CFE8, 0x0604D9B8, 0x0604DBB0, 0x0604DD50)


def dbl_specials():
    b = [0, 1 << 63, 0x7FF0000000000000, 0xFFF0000000000000, 0x7FF8000000000000, 0xFFF8000000000000, 0x7FF0000000000001,
         0xFFF0000000000001, 0x7FF8000000000123, 0x7FFFFFFFFFFFFFFF, 1, 0x8000000000000001, 0x000FFFFFFFFFFFFF, 0x800FFFFFFFFFFFFF,
         0x0008000000000000, 0x0010000000000000, 0x8010000000000000, 0x7FEFFFFFFFFFFFFF, 0xFFEFFFFFFFFFFFFF,
         0x3FF0000000000000, 0xBFF0000000000000, 0x3FF0000000000001, 0x3FEFFFFFFFFFFFFF, 0x3CA0000000000000,   # 1.0, -1.0, +ulp, -ulp, 2^-53
         0x3CA0000000000001, 0x3C90000000000000, 0x4000000000000000, 0x3FE0000000000000, 0x3FF8000000000000,
         0x4340000000000000, 0x4340000000000001, 0x41DFFFFFFFC00000, 0x41E0000000000000, 0xC1E0000000000000,
         0xC1E0000000200000, 0x41DFFFFFFFE00000, 0x41D0000000000000, 0x4024000000000000, 0x3FB999999999999A,
         0x7FE0000000000000, 0x0020000000000000, 0x000FFFFFFFFFFFFE, 0x3FF0000000000002, 0x4008000000000000,
         0x3CB0000000000000, 0x3CAFFFFFFFFFFFFF, 0x7CA0000000000000, 0x0000000000000800, 0x0010000000000001]
    return b


def flt_specials():
    return [0, 1 << 31, 0x7F800000, 0xFF800000, 0x7FC00000, 0xFFC00000, 0x7F800001, 0xFF800001, 0x7FC00123, 0x7FFFFFFF, 1,
            0x80000001, 0x007FFFFF, 0x807FFFFF, 0x00400000, 0x00800000, 0x80800000, 0x7F7FFFFF, 0xFF7FFFFF, 0x3F800000,
            0xBF800000, 0x3F800001, 0x3F7FFFFF, 0x33800000, 0x33800001, 0x40000000, 0x3F000000, 0x3FC00000, 0x4B800000,
            0x4B800001, 0x4F000000, 0xCF000000, 0x4EFFFFFF, 0xCF000001, 0x41200000, 0x3DCCCCCD, 0x7F000000, 0x01000000,
            0x00000800, 0x00800001, 0x3F800002, 0x40400000, 0x34000000, 0x33FFFFFF]


def rnd_dbl(r):
    k = r.randrange(6)
    s = r.getrandbits(1) << 63
    if k == 0: return s | r.getrandbits(52)                                           # a denormal
    e = {1: r.randrange(0x3E0, 0x420), 2: r.randrange(1, 0x7FF), 3: r.randrange(0x3FE, 0x402), 4: 0x7FE, 5: 1}[k]
    f = r.choice((r.getrandbits(52), 0, 1, (1 << 52) - 1, 0x8000000000000, r.getrandbits(52) & ~0x7FF | 0x400,
                  r.getrandbits(52) & ~0x7FF | 0x3FF))
    return s | e << 52 | f


def rnd_flt(r):
    k = r.randrange(6)
    s = r.getrandbits(1) << 31
    if k == 0: return s | r.getrandbits(23)
    e = {1: r.randrange(0x70, 0x90), 2: r.randrange(1, 0xFF), 3: r.randrange(0x7E, 0x82), 4: 0xFE, 5: 1}[k]
    f = r.choice((r.getrandbits(23), 0, 1, (1 << 23) - 1, 0x400000, r.getrandbits(23) & ~0xFF | 0x80, r.getrandbits(23) & ~0xFF | 0x7F))
    return s | e << 23 | f


def int_specials():
    v = [0, 1, -1, 2, -2, 0x7FFFFFFF, -0x80000000, 0x7FFFFFFE, -0x7FFFFFFF, 0x1000000, 0x1000001, 0x1FFFFFF, 0x20000001, 0x3FFFFFFF,
         0x40000000, 0x7FFFFF80, 0x7FFFFFC0, 0x7FFFFFC1, 0xFFFFFF, 0x2000000, 0x2000001, 100, 255, 256, 0xFFFF, 0x10000, 0x3333]
    v += [(1 << k) + d for k in range(31) for d in (-1, 0, 1)]
    return sorted({x for x in v if -0x80000000 <= x <= 0x7FFFFFFF})


def build_lg(d):
    """the toolchain's libgcc objects for the routines above, linked at LG: d/lg.bin (.text + .rodata) and d/syms.txt"""
    import subprocess, glob
    tc = os.path.join(os.path.dirname(os.path.abspath(F.__file__)), '..', 'tools', 'decomp')
    sys.path.insert(0, tc)
    import hybrid
    bindir = hybrid.TC
    lib = os.path.join(bindir, '..', 'lib', 'gcc', 'sh-elf', '14.2.0', 'libgcc.a')
    os.makedirs(d, exist_ok=True)
    objs = ['_pack_df', '_unpack_df', '_addsub_df', '_mul_df', '_div_df', '_fpcmp_parts_df', '_compare_df', '_eq_df', '_ne_df',
            '_gt_df', '_ge_df', '_lt_df', '_le_df', '_unord_df', '_si_to_df', '_df_to_si', '_negate_df', '_make_df', '_df_to_sf',
            '_thenan_df', '_df_to_usi', '_usi_to_df', '_pack_sf', '_unpack_sf', '_addsub_sf', '_mul_sf', '_div_sf',
            '_fpcmp_parts_sf', '_compare_sf', '_eq_sf', '_ne_sf', '_gt_sf', '_ge_sf', '_lt_sf', '_le_sf', '_unord_sf',
            '_si_to_sf', '_sf_to_si', '_negate_sf', '_make_sf', '_sf_to_df', '_thenan_sf', '_sf_to_usi', '_usi_to_sf',
            '_ashiftlt', '_lshiftrt', '_ashiftrt', '_ashiftrt_n', '_muldi3', '_lshrdi3', '_mulsi3', '_cmpdi2']
    tool = lambda n: os.path.join(bindir, 'sh2eb-elf-' + n + '.exe')
    subprocess.run([tool('ar'), 'x', lib] + [o + '.o' for o in objs], cwd=d, check=True)
    subprocess.run([tool('ld'), '-nostdlib', '-Ttext=0x%08X' % LG, '-o', 'lg.elf'] + [o + '.o' for o in objs] + ['--start-group', lib, '--end-group'],
                   cwd=d, check=True, stderr=subprocess.DEVNULL)
    subprocess.run([tool('objcopy'), '-O', 'binary', '-j', '.text', '-j', '.rodata', 'lg.elf', 'lg.bin'], cwd=d, check=True)
    nm = subprocess.run([tool('nm'), '-n', 'lg.elf'], cwd=d, check=True, capture_output=True, text=True).stdout
    open(os.path.join(d, 'syms.txt'), 'w').write(';'.join(' '.join(l.split()[0::2]) for l in nm.splitlines() if l.split()[1] in 'TtRr'))


class Rig:
    def __init__(self, lg, state):
        self.R = F.Runner(state, effects.BASE, 0x8000)
        self.c = self.R.c
        orig = effects.Blocks().data['E27']
        lgbin = open(os.path.join(lg, 'lg.bin'), 'rb').read()
        self.syms = {}
        for ln in open(os.path.join(lg, 'syms.txt')).read().split(';'):
            if ln.strip():
                a, n = ln.split(); self.syms.setdefault(n, int(a, 16))
        self.c.write_bytes(effects.BASE, orig)
        self.c.write_bytes(LG, lgbin)
        self.regs = (list(self.c.r), self.c.pc, self.c.pr, self.c.sr, self.c.gbr, self.c.vbr, self.c.mach, self.c.macl)
        self.c.max_steps = 400000

    def call(self, fn, args, watch=()):
        c = self.c
        c.r[:], c.pc, c.pr, c.sr, c.gbr, c.vbr, c.mach, c.macl = list(self.regs[0]), *self.regs[1:]
        c.steps = 0
        try:
            r0 = c.call(fn, *args) & M32
            return ('ret', r0, c.r[1] & M32, bytes(c.read_bytes(a, n) for a, n in watch) if False else b''.join(c.read_bytes(a, n) for a, n in watch))
        except StopEmu as e:
            return ('stop', str(e), 0, b'')
        except Exception as e:
            return ('fault', type(e).__name__, 0, b'')

    def pair(self, addr, sym, args, watch=()):
        return self.call(addr, args, watch), self.call(self.syms[sym], args, watch)


def classify(kind, ro, rh):
    """'' when the same, else the kind of difference"""
    if ro == rh: return ''
    if ro[0] != 'ret' or rh[0] != 'ret': return 'ENDED %s/%s' % (ro[0], rh[0])
    rk = kind.split('>')[-1] if '>' in kind else kind
    if rk in ('d', 'f', 'l'):
        words = {'d': 2, 'f': 1, 'l': 2}[rk]
        a = (ro[1] << 32 | ro[2]) if words == 2 else ro[1]
        b = (rh[1] << 32 | rh[2]) if words == 2 else rh[1]
        isnan = lambda v: ((v >> 52) & 0x7FF == 0x7FF and v & ((1 << 52) - 1)) if words == 2 else ((v >> 23) & 0xFF == 0xFF and v & 0x7FFFFF)
        if rk != 'l':
            na, nb = bool(isnan(a)), bool(isnan(b))
            if na and nb: return 'NANBITS'
            if na != nb: return 'NANNOT'
        return 'VALUE'
    if rk == 'i':
        sg = lambda v: (v >> 31) and -1 or (1 if v else 0)
        if sg(ro[1]) == sg(rh[1]): return 'CMPMAG'
        return 'CMP'
    return 'MEM'


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--lg', default=os.path.join(WORK, 'tmp', 'lastbin2', 'lg'))
    ap.add_argument('--state', default=os.path.join(WORK, 'runs', 'effect', 'cap', 'E02', 't22v0syn_f148.state.gz'))
    ap.add_argument('--random', type=int, default=4000); ap.add_argument('--only'); ap.add_argument('--seed', type=int, default=7)
    ap.add_argument('--show', type=int, default=3, help='examples listed per difference kind')
    a = ap.parse_args()
    if not os.path.exists(os.path.join(a.lg, 'lg.bin')): build_lg(a.lg)
    rig = Rig(a.lg, a.state)
    r = random.Random(a.seed)
    only = set(a.only.split(',')) if a.only else None
    ds, fs, isp = dbl_specials(), flt_specials(), int_specials()
    dd = [(x, y) for x in ds for y in ds] + [(rnd_dbl(r), rnd_dbl(r)) for _ in range(a.random)]
    for _ in range(a.random // 2):                                   # near-equal exponents (cancellation), rounding patterns
        x = rnd_dbl(r); y = x ^ (r.getrandbits(r.randrange(1, 53))) ^ (r.getrandbits(1) << 63 if r.random() < 0.5 else 0)
        dd.append((x, y))
    ff = [(x, y) for x in fs for y in fs] + [(rnd_flt(r), rnd_flt(r)) for _ in range(a.random)]
    for _ in range(a.random // 2):
        x = rnd_flt(r); ff.append((x, x ^ r.getrandbits(r.randrange(1, 24)) ^ (r.getrandbits(1) << 31 if r.random() < 0.5 else 0)))
    ii = isp + [r.randrange(-0x80000000, 0x80000000) for _ in range(a.random // 4)]
    W = lambda v: (v >> 32 & M32, v & M32)
    total = collections.Counter(); out = []
    for addr, (name, sym, kind) in T.items():
        if only and name not in only: continue
        if sym not in rig.syms: print(f'{name}: no libgcc symbol {sym}'); continue
        runs, watch = [], ()
        if kind == 'dd>d' or kind == 'dd>i': runs = [(W(x) + W(y)) for x, y in dd]
        elif kind in ('ff>f', 'ff>i'): runs = [(x, y, 0, 0) for x, y in ff]
        elif kind == 'i>d' or kind == 'i>f': runs = [(v & M32, 0, 0, 0) for v in ii]
        elif kind == 'ii>i': runs = [(x & M32, y & M32, 0, 0) for x in ii for y in ii[:30]] + [(r.getrandbits(32), r.getrandbits(32), 0, 0) for _ in range(500)]
        elif kind == 'd>i' or kind == 'd>d' or kind == 'd>f':
            xs = ds + [rnd_dbl(r) for _ in range(a.random)] + [struct.unpack('>Q', struct.pack('>d', float(v) + f))[0] for v in ii[:60] for f in (0.0, 0.5, -0.5, 0.999999, 0.25)]
            runs = [W(x) + (0, 0) for x in xs]
        elif kind == 'f>i' or kind == 'f>f' or kind == 'f>d':
            xs = fs + [rnd_flt(r) for _ in range(a.random)] + [struct.unpack('>I', struct.pack('>f', float(v) + f))[0] for v in ii[:60] for f in (0.0, 0.5, -0.5)]
            runs = [(x, 0, 0, 0) for x in xs]
        elif kind == 'lshr':
            runs = [W(r.getrandbits(64)) + (s, 0) for s in range(64) for _ in range(6)] + [W(v) + (s, 0) for v in (0, 1, 1 << 63, (1 << 64) - 1) for s in range(64)]
        elif kind == 'll>l':
            vv = [0, 1, 2, (1 << 63), (1 << 64) - 1, (1 << 32) - 1, 1 << 32, 0x7FFFFFFFFFFFFFFF] + [r.getrandbits(r.randrange(1, 65)) for _ in range(200)]
            runs = [W(x) + W(y) for x in vv for y in vv]
        elif kind in ('unpack_d', 'unpack_f'):
            xs = (ds + [rnd_dbl(r) for _ in range(a.random // 2)]) if kind == 'unpack_d' else (fs + [rnd_flt(r) for _ in range(a.random // 2)])
            wd = 8 if kind == 'unpack_d' else 4
            runs = [(SCR, SCR + 0x40, 0, 0, x) for x in xs]
        else:
            runs = []
        bad = collections.Counter(); ex = collections.defaultdict(list)
        if kind in ('unpack_d', 'unpack_f'):
            # unpack(src*, dst*): the source word(s) placed at SCR, the struct read back from SCR + 0x40
            for *args, x in runs:
                wd = 8 if kind == 'unpack_d' else 4
                rig.c.write_bytes(SCR, x.to_bytes(wd, 'big')); rig.c.write_bytes(SCR + 0x40, bytes(32))
                ro, rh = rig.pair(addr, sym, tuple(args), watch=((SCR + 0x40, 24),))
                k = '' if ro[3] == rh[3] else 'MEM'                       # (a void function: the memory it makes)
                total[name] += 1
                if k: bad[k] += 1; ex[k].append((hex(x), ro[3].hex(), rh[3].hex()))
        elif kind in ('pack_d', 'pack_f', 'cmpparts', 'cmpparts_f', 'make_dp', 'make_fp'):
            continue
        else:
            for args in runs:
                ro, rh = rig.pair(addr, sym, args)
                total[name] += 1
                k = classify(kind, ro, rh)
                if k:
                    bad[k] += 1
                    if len(ex[k]) < a.show: ex[k].append(tuple(hex(x) for x in args) + (f'{ro[1]:08X}:{ro[2]:08X} vs {rh[1]:08X}:{rh[2]:08X}',))
        n = total[name]
        print(f'{addr:08X} {name:14s} {n:6d} runs: ' + ('identical' if not bad else ', '.join(f'{v} {k}' for k, v in sorted(bad.items()))), flush=True)
        for k, e in ex.items():
            for x in e[:a.show]: print(f'      {k}: {x}')
    # the one use the game made of it: the Geyser's throw speed, (int)(0x3333 * -72.5), worked out by the disc's routines
    # (EFFECT.BIN block 27 0x0604BEBC-0x0604BEC8: __floatsidf, __muldf3, __fixdfsi) and by libgcc's: e27.c E27_FLY_V
    for nm, f_i, f_m, f_x in (('disc', 0x0604D528, 0x0604CF80, 0x0604D5B4),
                              ('libgcc', rig.syms['___floatsidf'], rig.syms['___muldf3'], rig.syms['___fixdfsi'])):
        a_ = rig.call(f_i, (0x3333,)); m_ = rig.call(f_m, (a_[1], a_[2], 0xC0522000, 0)); x_ = rig.call(f_x, (m_[1], m_[2]))
        v = x_[1] - (1 << 32) if x_[1] >> 31 else x_[1]
        print(f'Geyser throw speed with the {nm} routines: {v} (e27.c E27_FLY_V -950257)')
    print('done')


if __name__ == '__main__':
    main()
