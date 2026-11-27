"""funcdiff's runner (emu/funcdiff.py) on SGL's slave dispatcher and its command handlers (decomp/s3/1st_sgl7.c; 27 Nov
2026, SF3PC request 30 / item 6): the original 1ST against its C, in sh2emu.

    python -I emu/slave_test.py [--queues DIR,...] [--grid N] [--only ADDR,...] [--seed S] [--mut FILE]

The C is 1st.c compiled as hybrid.py compiles it, with -DPLATFORM_PC_TEST (the slave's C is PLATFORM_PC-only; the
test define compiles it with the Saturn's paths), the slave's functions linked at 0x02700000 (cartridge RAM no build
uses; emu/pcground_test.py's --blob at another address) and the original's two tables (the handlers 0x06015854, the polygon modes 0x06016270)
pointed at them in the C run's 1ST; every other byte is the original's in both runs. The slave's stack (0x06001E00, as
the slave's start sets it) is the runs' stack: the order piece 0x06016A84 tests bit 18 of a register that holds a
stack address in the original.
--queues: real command queues. Each state's queue (0x0602149C's address up to the master's write pointer GBR+72) is
run by the dispatcher 0x060157E4 in both versions until it is empty (the first poll of the FRT's flag 0xFFFFFE11 stops
the run); every RAM byte written, every hardware write in order (VDP1 VRAM, the division unit, the CCR) compared.
DIR is an emu/capture.py folder: its states (f*.state, frames of real play), --max-states of them each.
--grid N: SYNTHETIC inputs, N runs a handler: the argument, the command's words and the work-area fields each one
reads from a seeded generator, the handler called through a trampoline in each version (the original's registers:
the argument in r0, the stream pointer in and out in r4; the C's: r4, r5 and the result in r0).
--mut FILE: (mutation tests) FILE replaces decomp/s3/1st_sgl7.c in a copy of the folder.
Exit 1 when anything differs.
"""
import os, sys, random, struct, argparse, re, glob, shutil, tempfile
# the slave's C is PLATFORM_PC-only (the Saturn builds keep the original's bytes): compiled here for the SH-2 with
# PLATFORM_PC_TEST, which takes the Saturn's paths (as emu/pcground_test.py --rt does for 1st_rt.c)
os.environ['HYBRID_EXTRA_CFLAGS'] = (os.environ.get('HYBRID_EXTRA_CFLAGS', '') + ' -DPLATFORM_PC_TEST').strip()
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(HERE, '..', 'tools', 'decomp'))
import funcdiff as F
import pcground_test as P
from paths import WORK
from sh2emu import StopEmu

BASE = 0x06004000
M32 = 0xFFFFFFFF
RT_AT = 0x02700000                 # the C: cartridge RAM no build uses (ENGINE_NOTES' cartridge map: 0x026F4800-0x0270FFFF;
                                   # 0x060E8000, pcground_test's, is the far end of the record buffer, which a heavy frame fills)
P.RT_AT = RT_AT
SLAVE_SP = 0x06001E00
TRAMP_AT = 0x0270F000              # the trampolines
HANDLERS = 0x06015854
MODES = 0x06016270


def slave_c(src_dir=None):
    """(blob, fmap): the slave's ORIG functions of 1st_sgl7.c linked at RT_AT"""
    root = os.path.normpath(os.path.join(HERE, '..'))
    s3 = src_dir or os.path.join(root, 'decomp', 's3')
    # the file's own functions: definitions (the body's brace on the next line), not the prototypes of others
    addrs = sorted(int(a, 16) for a in re.findall(r'^ORIG\((0x[0-9A-Fa-f]+)\)[^;\n]*\n\{', open(os.path.join(s3, '1st_sgl7.c'), encoding='utf-8').read(), re.M))
    os.environ['PCG_C_SRC'] = os.path.join(s3, '1st.c')
    blob, fmap = P.c_blob(addrs)
    missing = [a for a in addrs if a not in fmap]
    if missing: sys.exit('no C address for ' + ' '.join(f'{a:08X}' for a in missing))
    return blob, fmap


def patched(orig, fmap):
    """the original 1ST with its two tables pointed at the C"""
    d = bytearray(orig)
    def fix(at, n, stride=4, per=1):
        for k in range(n):
            for j in range(per):
                o = at - BASE + k * stride + 4 * j
                w = struct.unpack_from('>I', d, o)[0]
                if w in fmap: struct.pack_into('>I', d, o, fmap[w])
    fix(HANDLERS, 18)
    fix(MODES, 128, 16, 3)
    return bytes(d)


def assemble(src, at):
    import hybrid
    tmp = tempfile.mkdtemp(prefix='slv_tr_', dir=os.environ.get('TMP'))
    s, o, e, b = (os.path.join(tmp, n) for n in ('t.s', 't.o', 't.elf', 't.bin'))
    open(s, 'w').write(src)
    hybrid.run([hybrid.tool('as'), '--big', '-o', o, s])
    open(os.path.join(tmp, 't.ld'), 'w').write(f'SECTIONS {{ . = 0x{at:08X}; .text : {{ *(.text) }} }}\n')
    hybrid.run([hybrid.tool('ld'), '-T', os.path.join(tmp, 't.ld'), '-o', e, o])
    hybrid.run([hybrid.tool('objcopy'), '-O', 'binary', '-j', '.text', e, b])
    syms = hybrid.run([hybrid.tool('objdump'), '-t', e])
    return open(b, 'rb').read(), {n: int(v, 16) for v, n in re.findall(r'^([0-9a-f]{8})\s.*\s(T\w+)$', syms, re.M)}


TRAMPS = """
    .text
    .align 2
! the original's handler: r0 = argument, r4 = stream; returns r4. Called as TO(arg, p, target)
TO:
    sts.l   pr,@-r15
    mov.l   GBRV,r1
    ldc     r1,gbr
    mov     r4,r0
    mov     r5,r4
    jsr     @r6
    nop
    mov     r4,r0
    lds.l   @r15+,pr
    rts
    nop
! the C's handler: TC(arg, p, target): r4, r5 as they are; returns r0
TC:
    sts.l   pr,@-r15
    mov.l   GBRV,r1
    ldc     r1,gbr
    jsr     @r6
    nop
    lds.l   @r15+,pr
    rts
    nop
! the original's 512-byte clear (pointer in and out in r2): TR2(q, -, target)
TR2:
    sts.l   pr,@-r15
    mov     r4,r2
    jsr     @r6
    nop
    mov     r2,r0
    lds.l   @r15+,pr
    rts
    nop
    .align 2
GBRV: .long 0x060FFC00
"""


class Rig:
    def __init__(self, state, src_dir=None):
        self.orig = open(os.path.join(WORK, 'S3', '1ST.BIN'), 'rb').read()
        self.blob, self.fmap = slave_c(src_dir)
        assert RT_AT + len(self.blob) <= TRAMP_AT, 'the C runs into the trampolines'
        self.hyb = patched(self.orig, self.fmap)
        tr, self.tsym = assemble(TRAMPS, TRAMP_AT)
        self.extra = [(RT_AT, self.blob), (TRAMP_AT, tr)]
        self.load(state)

    def load(self, state):
        self.R = F.Runner(os.path.normpath(state), BASE, len(self.orig), extra=self.extra)
        c = self.R.c
        def write_bytes(a, data, slow=c.write_bytes):
            # the module and the C before each run, straight into the mapped region (funcdiff writes them before
            # it sets its write hook, so nothing is recorded either way): sh2emu's own goes byte by byte
            n = c.norm(a)
            r = c._find(n)
            if r is not None and n + len(data) <= r.base + r.size:
                r.b[n - r.base:n - r.base + len(data)] = data
            else:
                slow(a, data)
        c.write_bytes = write_bytes
        self.R.steps = 3_000_000
        F.QUICK[0] = True
        # the slave's stack as the runs' stack (funcdiff takes a stack argument's place as the frame's)
        F.MASTER_STACK = (0x06001000, 0x06002400)

    def run(self, img, fn, args):
        c = self.R.c
        def rh(a, n, v):
            if a == 0xFFFFFE11: raise StopEmu('idle')
        c.read_hook = rh
        try:
            return self.R.run(img, fn, tuple(args[:3]) + (SLAVE_SP + 0x420,) if len(args) < 4 else tuple(args))
        finally:
            c.read_hook = None

    def pair_handler(self, fn, arg, p):
        ro = self.run(self.orig, self.tsym['TO'], (arg, p, fn))
        rh = self.run(self.hyb, self.tsym['TC'], (arg, p, self.fmap[fn]))
        return one_arg(ro), one_arg(rh)

    def pair_dispatch(self):
        ro = self.run(self.orig, 0x060157E4, (0, 0, 0))
        rh = self.run(self.hyb, self.fmap[0x060157E4], (0, 0, 0))
        return one_arg(ro), one_arg(rh)

    def pair_plain(self, fn, arg):
        """a function with C's own registers in the original too: both through TC (GBR set)"""
        ro = self.run(self.orig, self.tsym['TC'], (arg, 0, fn))
        rh = self.run(self.hyb, self.tsym['TC'], (arg, 0, self.fmap[fn]))
        return one_arg(ro), one_arg(rh)

    def pair_helper(self, fn, args, tramp='TO'):
        """a helper: the original through tramp (TO: the argument in r0, or TR2), the C called directly with GBR set"""
        ro = self.run(self.orig, self.tsym[tramp], (args[0], args[1] if len(args) > 1 else 0, fn))
        rh = self.run(self.hyb, self.tsym['TC'], (args[0], args[1] if len(args) > 1 else 0, self.fmap[fn]))
        return one_arg(ro), one_arg(rh)


def one_arg(r):
    """the calls out compared by r4 only: the only calls out of the slave's code are command 12's (sgl_slv_call),
    whose callee gets the one word (r5-r7 are what each version's registers held)"""
    return r[0], r[1], [(t, a[:1]) for t, a in r[2]]


def queue_of(c):
    start = c.rl(0x0602149C) & 0x1FFFFFFF
    wr = c.rl(0x060FFC48) & 0x1FFFFFFF
    cmds, p, n = {}, start, 0
    while p < wr and n < 100000:
        w = c.rl(p) & 0x7C
        cmds[w >> 2] = cmds.get(w >> 2, 0) + 1
        p += {0: 4, 1: 4, 11: 4, 12: 12, 9: 16, 4: 20, 5: 72, 7: 28, 6: 36, 10: 16}.get(w >> 2, 8)
        n += 1
    return start, wr, cmds


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--queues', default='')
    ap.add_argument('--max-states', type=int, default=6)
    ap.add_argument('--grid', type=int, default=0)
    ap.add_argument('--only')
    ap.add_argument('--seed', type=int, default=1)
    ap.add_argument('--state', default=os.path.join(WORK, 'runs', 'capture', 'st_battle', 'f100.state'))
    ap.add_argument('--mut', help='a file to compile in place of 1st_sgl7.c')
    a = ap.parse_args()
    src_dir = None
    if a.mut:
        src_dir = tempfile.mkdtemp(prefix='slv_mut_', dir=os.environ.get('TMP'))
        s3 = os.path.join(HERE, '..', 'decomp', 's3')
        for f in glob.glob(os.path.join(s3, '*.c')) + glob.glob(os.path.join(s3, '*.h')):
            shutil.copy(f, src_dir)
        shutil.copy(a.mut, os.path.join(src_dir, '1st_sgl7.c'))
    rig = Rig(a.state, src_dir)
    bad = 0
    for d in [x for x in a.queues.split(',') if x]:
        sts = sorted(glob.glob(os.path.join(d, 'f*.state')), key=lambda s: int(re.findall(r'f(\d+)\.state', s)[0]))
        if len(sts) > a.max_states:
            step = len(sts) / a.max_states
            sts = [sts[int(i * step)] for i in range(a.max_states)]
        for st in sts:
            rig.load(st)
            start, wr, cmds = queue_of(rig.R.c)
            ro, rh = rig.pair_dispatch()
            same = F.same(ro, rh)
            bad += not same
            print(f'{os.path.basename(d)}/{os.path.basename(st)}: queue {start:08X}-{wr:08X} '
                  f'{sum(cmds.values())} commands {dict(sorted(cmds.items()))}: original {ro[0]}, '
                  f'{len(ro[1][0])} bytes, {len(ro[1][1])} hardware writes: '
                  + ('same' if same else 'DIFFERS ' + F.detail(ro, rh)), flush=True)
    if a.grid:
        import slave_grid
        bad += slave_grid.run(rig, a.grid, a.seed, {int(x, 16) for x in a.only.split(',')} if a.only else None)
    print(f'{bad} differ')
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
