"""Small SH-2 (big-endian) interpreter for testing SF3 code paths against RAM snapshots.

Not cycle accurate. No interrupts. Memory is a set of flat regions plus a sparse catch-all
(reads of unmapped addresses return 0 and are logged). Calls are made with call(addr, *args):
PR is set to a magic return address and execution stops when PC reaches it.
"""
import struct

MAGIC_RET = 0x0FFFFFF0
M32 = 0xFFFFFFFF


def s8(v): v &= 0xFF; return v - 0x100 if v & 0x80 else v
def s12(v): v &= 0xFFF; return v - 0x1000 if v & 0x800 else v
def s16(v): v &= 0xFFFF; return v - 0x10000 if v & 0x8000 else v
def s32(v): v &= M32; return v - 0x100000000 if v & 0x80000000 else v


class Region:
    def __init__(self, base, size, data=None):
        self.base = base; self.size = size
        self.b = bytearray(size)
        if data is not None:
            self.b[:len(data)] = data[:size]


class StopEmu(Exception):
    pass


class SH2:
    def __init__(self):
        self.r = [0] * 16
        self.pc = 0; self.pr = 0; self.sr = 0xF0; self.gbr = 0; self.vbr = 0x06000000
        self.mach = 0; self.macl = 0
        self.regions = []
        self.sparse = {}
        self.stubs = {}          # addr -> fn(cpu) ; fn must set r[0] and return; emu does rts
        self.read_hook = None    # fn(addr, size, value)
        self.write_hook = None   # fn(addr, size, value)
        self.exec_hook = None    # fn(pc)
        self.unmapped = {}
        self.steps = 0
        self.max_steps = 50_000_000
        self.trace = None        # list to append pcs
        self._dly = False
        self._decode = [None] * 65536
        self._build_decoder()

    # ---------------- memory -----------------
    def map(self, base, size, data=None):
        r = Region(base, size, data); self.regions.append(r); return r

    def _find(self, a):
        for r in self.regions:
            if r.base <= a < r.base + r.size:
                return r
        return None

    def norm(self, a):
        a &= M32
        if a < 0xC0000000 and a >= 0x20000000:   # cache-through mirrors
            a &= 0x1FFFFFFF
        return a

    def rd(self, a, n):
        a = self.norm(a)
        r = self._find(a)
        if r is not None and a + n <= r.base + r.size:
            o = a - r.base
            v = int.from_bytes(r.b[o:o + n], 'big')
        else:
            v = 0
            for i in range(n):
                v = (v << 8) | self.sparse.get(a + i, 0)
            self.unmapped[a] = self.unmapped.get(a, 0) + 1
        if self.read_hook:
            self.read_hook(a, n, v)
        return v

    # writes to the cache's associative-purge area (0x40000000-0x5FFFFFFF) and address array (0x60000000-0x7FFFFFFF)
    # only invalidate cache lines on the SH-2 and change no memory (26 Nov 2026, found by the SF3PC session: the purge
    # routine 0x0600F0B4 writes there; before, norm() folded them onto RAM and zeroed it). The write hook still sees them.
    # PURGE_WRITES_RAM = True keeps the old behaviour for comparing against older captures.
    PURGE_WRITES_RAM = False

    def wr(self, a, n, v):
        a &= M32
        purge = 0x40000000 <= a < 0x80000000 and not self.PURGE_WRITES_RAM
        a = self.norm(a)
        v &= (1 << (8 * n)) - 1
        if self.write_hook:
            self.write_hook(a, n, v)
        if purge:
            return
        r = self._find(a)
        if r is not None and a + n <= r.base + r.size:
            o = a - r.base
            r.b[o:o + n] = v.to_bytes(n, 'big')
        else:
            for i in range(n):
                self.sparse[a + i] = (v >> (8 * (n - 1 - i))) & 0xFF
            if a >= 0xFFFFFF00:
                self._onchip(a & ~3)

    # the SH-2's own division unit and DMA controller (29 Oct 2026; before, SGL's slDivFX read its dividend back and
    # 1ST's sprite command 0x06005544 waited for ever on its DMA), done at once: no cycles, no interrupts
    def _reg(self, a): return int.from_bytes(bytes(self.sparse.get(a + i, 0) for i in range(4)), 'big')

    def _setreg(self, a, v):
        for i in range(4): self.sparse[a + i] = (v >> (24 - 8 * i)) & 0xFF

    def _onchip(self, a):
        if a in (0xFFFFFF04, 0xFFFFFF14):        # DVDNT: 32 / 32; DVDNTL: 64 / 32 (DVDNTH:DVDNTL by DVSR)
            d = s32(self._reg(0xFFFFFF00))
            n = s32(self._reg(a)) if a == 0xFFFFFF04 else \
                ((self._reg(0xFFFFFF10) << 32 | self._reg(0xFFFFFF14)) ^ 1 << 63) - (1 << 63)
            q = 0 if d == 0 else abs(n) // abs(d) * (1 if (n < 0) == (d < 0) else -1)
            if d == 0 or not -1 << 31 <= q < 1 << 31:    # overflow: the flag (DVCR bit 0), the quotient saturated
                self._setreg(0xFFFFFF08, self._reg(0xFFFFFF08) | 1)
                q, rem = (0x7FFFFFFF if (n < 0) == (d < 0) else 0x80000000), 0
            else:
                rem = n - q * d
            for k, v in ((0x04, q), (0x14, q), (0x1C, q), (0x10, rem), (0x18, rem)):
                self._setreg(0xFFFFFF00 + k, v & M32)
        elif 0xFFFFFF80 <= a < 0xFFFFFFB4 and self._reg(0xFFFFFFB0) & 1:     # DMAOR's DME on
            for ch in (0xFFFFFF80, 0xFFFFFF90):  # a channel with CHCR's DE set and TE clear copies now
                chcr = self._reg(ch + 12)
                if chcr & 3 != 1: continue
                src, dst, cnt = self._reg(ch), self._reg(ch + 4), self._reg(ch + 8) & 0xFFFFFF or 0x1000000
                size = (1, 2, 4, 16)[chcr >> 10 & 3]
                inc = lambda m: (0, size, -size, 0)[m]           # 0 fixed, 1 increment, 2 decrement
                ds, ss = inc(chcr >> 14 & 3), inc(chcr >> 12 & 3)
                for _ in range(cnt):
                    for k in range(0, size, 4) if size == 16 else (0,):
                        w = min(size, 4)
                        if self.norm(dst + k) < 0xFFFFFE00: self.wr(dst + k, w, self.rd(src + k, w))
                    src, dst = (src + ss) & M32, (dst + ds) & M32
                self._setreg(ch, src); self._setreg(ch + 4, dst); self._setreg(ch + 8, 0)
                self._setreg(ch + 12, chcr | 2)

    def rb(self, a): return self.rd(a, 1)
    def rw(self, a): return self.rd(a, 2)
    def rl(self, a): return self.rd(a, 4)
    def wb(self, a, v): self.wr(a, 1, v)
    def ww(self, a, v): self.wr(a, 2, v)
    def wl(self, a, v): self.wr(a, 4, v)

    def read_bytes(self, a, n): return bytes(self.rd(a + i, 1) for i in range(n))
    def write_bytes(self, a, data):
        for i, x in enumerate(data): self.wr(a + i, 1, x)

    # ---------------- flags -----------------
    @property
    def T(self): return self.sr & 1
    @T.setter
    def T(self, v): self.sr = (self.sr & ~1) | (1 if v else 0)

    # ---------------- calls -----------------
    def call(self, addr, *args, sp=None, stack_args=()):
        saved = (list(self.r), self.pc, self.pr, self.sr)
        for i, a in enumerate(args[:4]):
            self.r[4 + i] = a & M32
        if sp is not None:
            self.r[15] = sp
        for a in reversed(stack_args):
            self.r[15] = (self.r[15] - 4) & M32; self.wl(self.r[15], a)
        self.pr = MAGIC_RET
        self.pc = addr & M32
        self.run()
        ret = self.r[0]
        r15 = self.r[15]
        self.r[:] = saved[0]; self.pr, self.sr = saved[2], saved[3]
        self.r[15] = r15 + 4 * len(stack_args)
        return ret

    def run(self):
        while self.pc != MAGIC_RET:
            self.step()

    def step(self, in_delay=False):
        pc = self.pc
        if pc in self.stubs and not in_delay:
            self.stubs[pc](self)
            self.pc = self.pr
            return
        if self.exec_hook:
            self.exec_hook(pc)
        if self.trace is not None:
            self.trace.append(pc)
        self.steps += 1
        if self.steps > self.max_steps:
            raise StopEmu('step limit at %08X' % pc)
        r = self._find(pc)
        if r is not None:
            o = pc - r.base; op = (r.b[o] << 8) | r.b[o + 1]
        else:
            op = self.rw(pc)
        h = self._decode[op]
        if h is None:
            raise StopEmu('illegal/unimplemented opcode %04X at %08X' % (op, pc))
        self.pc = (pc + 2) & M32
        h(op)

    def _delay(self, target):
        # execute delay slot then jump. PC-relative operands in a slot use the branch address + 4.
        self._dly = True
        try:
            self.step(in_delay=True)
        finally:
            self._dly = False
        self.pc = target & M32

    # ---------------- decoder -----------------
    def _build_decoder(self):
        d = self._decode
        R = self.r
        S = self

        def n_(op): return (op >> 8) & 15
        def m_(op): return (op >> 4) & 15

        def reg(mask, val, fn):
            for op in range(65536):
                if op & mask == val:
                    d[op] = fn

        # 0000 group
        def clrt(op): S.T = 0
        reg(0xFFFF, 0x0008, clrt)
        def sett(op): S.T = 1
        reg(0xFFFF, 0x0018, sett)
        def nop(op): pass
        reg(0xFFFF, 0x0009, nop)
        def clrmac(op): S.mach = 0; S.macl = 0
        reg(0xFFFF, 0x0028, clrmac)
        def rts(op): S._delay(S.pr)
        reg(0xFFFF, 0x000B, rts)
        def rte(op):
            pc = S.rl(R[15]); R[15] = (R[15] + 4) & M32
            sr = S.rl(R[15]); R[15] = (R[15] + 4) & M32
            S.sr = sr & 0x3F3
            S._delay(pc)
        reg(0xFFFF, 0x002B, rte)
        def sleep(op): raise StopEmu('sleep')
        reg(0xFFFF, 0x001B, sleep)
        def div0u(op): S.sr &= ~(0x301)  # M=Q=T=0
        reg(0xFFFF, 0x0019, div0u)
        def stc_sr(op): R[n_(op)] = S.sr
        reg(0xF0FF, 0x0002, stc_sr)
        def stc_gbr(op): R[n_(op)] = S.gbr
        reg(0xF0FF, 0x0012, stc_gbr)
        def stc_vbr(op): R[n_(op)] = S.vbr
        reg(0xF0FF, 0x0022, stc_vbr)
        def sts_mach(op): R[n_(op)] = S.mach
        reg(0xF0FF, 0x000A, sts_mach)
        def sts_macl(op): R[n_(op)] = S.macl
        reg(0xF0FF, 0x001A, sts_macl)
        def sts_pr(op): R[n_(op)] = S.pr
        reg(0xF0FF, 0x002A, sts_pr)
        def movt(op): R[n_(op)] = S.T
        reg(0xF0FF, 0x0029, movt)
        def bsrf(op):
            n = n_(op); S.pr = (S.pc + 2) & M32; S._delay(S.pc + 2 + R[n])
        reg(0xF0FF, 0x0003, bsrf)
        def braf(op):
            n = n_(op); S._delay(S.pc + 2 + R[n])
        reg(0xF0FF, 0x0023, braf)
        def movb_s0(op): S.wb(R[0] + R[n_(op)], R[m_(op)])
        reg(0xF00F, 0x0004, movb_s0)
        def movw_s0(op): S.ww(R[0] + R[n_(op)], R[m_(op)])
        reg(0xF00F, 0x0005, movw_s0)
        def movl_s0(op): S.wl(R[0] + R[n_(op)], R[m_(op)])
        reg(0xF00F, 0x0006, movl_s0)
        def mull(op): S.macl = (R[n_(op)] * R[m_(op)]) & M32
        reg(0xF00F, 0x0007, mull)
        def movb_l0(op): R[n_(op)] = s8(S.rb(R[0] + R[m_(op)])) & M32
        reg(0xF00F, 0x000C, movb_l0)
        def movw_l0(op): R[n_(op)] = s16(S.rw(R[0] + R[m_(op)])) & M32
        reg(0xF00F, 0x000D, movw_l0)
        def movl_l0(op): R[n_(op)] = S.rl(R[0] + R[m_(op)])
        reg(0xF00F, 0x000E, movl_l0)
        def macl_(op):
            n = n_(op); m = m_(op)
            a = s32(S.rl(R[n])); R[n] = (R[n] + 4) & M32
            b = s32(S.rl(R[m])); R[m] = (R[m] + 4) & M32
            acc = ((S.mach << 32) | S.macl)
            if acc & (1 << 63): acc -= 1 << 64
            acc += a * b
            if S.sr & 2:  # S bit saturate 48
                acc = max(-(1 << 47), min((1 << 47) - 1, acc))
            acc &= (1 << 64) - 1
            S.mach = acc >> 32; S.macl = acc & M32
        reg(0xF00F, 0x000F, macl_)

        # 0001 mov.l Rm,@(disp,Rn)
        def movl_sd(op): S.wl(R[n_(op)] + (op & 15) * 4, R[m_(op)])
        reg(0xF000, 0x1000, movl_sd)

        # 0010
        def movb_s(op): S.wb(R[n_(op)], R[m_(op)])
        reg(0xF00F, 0x2000, movb_s)
        def movw_s(op): S.ww(R[n_(op)], R[m_(op)])
        reg(0xF00F, 0x2001, movw_s)
        def movl_s(op): S.wl(R[n_(op)], R[m_(op)])
        reg(0xF00F, 0x2002, movl_s)
        def movb_m(op):
            n = n_(op); v = R[m_(op)]; R[n] = (R[n] - 1) & M32; S.wb(R[n], v)
        reg(0xF00F, 0x2004, movb_m)
        def movw_m(op):
            n = n_(op); v = R[m_(op)]; R[n] = (R[n] - 2) & M32; S.ww(R[n], v)
        reg(0xF00F, 0x2005, movw_m)
        def movl_m(op):
            n = n_(op); v = R[m_(op)]; R[n] = (R[n] - 4) & M32; S.wl(R[n], v)
        reg(0xF00F, 0x2006, movl_m)
        def div0s(op):
            q = (R[n_(op)] >> 31) & 1; m = (R[m_(op)] >> 31) & 1
            S.sr = (S.sr & ~0x301) | (q << 8) | (m << 9) | (q ^ m)
        reg(0xF00F, 0x2007, div0s)
        def tst(op): S.T = (R[n_(op)] & R[m_(op)]) == 0
        reg(0xF00F, 0x2008, tst)
        def and_(op): n = n_(op); R[n] &= R[m_(op)]
        reg(0xF00F, 0x2009, and_)
        def xor_(op): n = n_(op); R[n] ^= R[m_(op)]
        reg(0xF00F, 0x200A, xor_)
        def or_(op): n = n_(op); R[n] |= R[m_(op)]
        reg(0xF00F, 0x200B, or_)
        def cmpstr(op):
            t = R[n_(op)] ^ R[m_(op)]
            S.T = any(((t >> s) & 0xFF) == 0 for s in (0, 8, 16, 24))
        reg(0xF00F, 0x200C, cmpstr)
        def xtrct(op):
            n = n_(op); R[n] = ((R[m_(op)] << 16) | (R[n] >> 16)) & M32
        reg(0xF00F, 0x200D, xtrct)
        def mulu(op): S.macl = ((R[n_(op)] & 0xFFFF) * (R[m_(op)] & 0xFFFF)) & M32
        reg(0xF00F, 0x200E, mulu)
        def muls(op): S.macl = (s16(R[n_(op)]) * s16(R[m_(op)])) & M32
        reg(0xF00F, 0x200F, muls)

        # 0011
        def cmpeq(op): S.T = R[n_(op)] == R[m_(op)]
        reg(0xF00F, 0x3000, cmpeq)
        def cmphs(op): S.T = R[n_(op)] >= R[m_(op)]
        reg(0xF00F, 0x3002, cmphs)
        def cmpge(op): S.T = s32(R[n_(op)]) >= s32(R[m_(op)])
        reg(0xF00F, 0x3003, cmpge)
        def div1(op):
            n = n_(op); m = m_(op)
            q = (S.sr >> 8) & 1; M = (S.sr >> 9) & 1; t = S.T
            old_q = q
            q = (R[n] >> 31) & 1
            R[n] = ((R[n] << 1) | t) & M32
            tmp0 = R[n]
            if old_q == M:
                R[n] = (R[n] - R[m]) & M32
                tmp1 = 1 if R[n] > tmp0 else 0   # borrow
                if M == 0:
                    q = tmp1 if q == 0 else (1 if tmp1 == 0 else 0)
                else:
                    q = (1 if tmp1 == 0 else 0) if q == 0 else tmp1
            else:
                R[n] = (R[n] + R[m]) & M32
                tmp1 = 1 if R[n] < tmp0 else 0   # carry
                if M == 0:
                    q = tmp1 if q == 0 else (1 if tmp1 == 0 else 0)
                else:
                    q = (1 if tmp1 == 0 else 0) if q == 0 else tmp1
            S.sr = (S.sr & ~0x101) | (q << 8) | (1 if q == M else 0)
        reg(0xF00F, 0x3004, div1)
        def dmulu(op):
            v = R[n_(op)] * R[m_(op)]; S.mach = (v >> 32) & M32; S.macl = v & M32
        reg(0xF00F, 0x3005, dmulu)
        def cmphi(op): S.T = R[n_(op)] > R[m_(op)]
        reg(0xF00F, 0x3006, cmphi)
        def cmpgt(op): S.T = s32(R[n_(op)]) > s32(R[m_(op)])
        reg(0xF00F, 0x3007, cmpgt)
        def sub(op): n = n_(op); R[n] = (R[n] - R[m_(op)]) & M32
        reg(0xF00F, 0x3008, sub)
        def subc(op):
            n = n_(op); v = R[n] - R[m_(op)] - S.T
            S.T = v < 0; R[n] = v & M32
        reg(0xF00F, 0x300A, subc)
        def subv(op):
            n = n_(op); v = s32(R[n]) - s32(R[m_(op)])
            S.T = not (-(1 << 31) <= v < (1 << 31)); R[n] = v & M32
        reg(0xF00F, 0x300B, subv)
        def add(op): n = n_(op); R[n] = (R[n] + R[m_(op)]) & M32
        reg(0xF00F, 0x300C, add)
        def dmuls(op):
            v = (s32(R[n_(op)]) * s32(R[m_(op)])) & ((1 << 64) - 1)
            S.mach = v >> 32; S.macl = v & M32
        reg(0xF00F, 0x300D, dmuls)
        def addc(op):
            n = n_(op); v = R[n] + R[m_(op)] + S.T
            S.T = v > M32; R[n] = v & M32
        reg(0xF00F, 0x300E, addc)
        def addv(op):
            n = n_(op); v = s32(R[n]) + s32(R[m_(op)])
            S.T = not (-(1 << 31) <= v < (1 << 31)); R[n] = v & M32
        reg(0xF00F, 0x300F, addv)

        # 0100
        def shll(op): n = n_(op); S.T = R[n] >> 31; R[n] = (R[n] << 1) & M32
        reg(0xF0FF, 0x4000, shll)
        def shal(op): n = n_(op); S.T = R[n] >> 31; R[n] = (R[n] << 1) & M32
        reg(0xF0FF, 0x4020, shal)
        def shlr(op): n = n_(op); S.T = R[n] & 1; R[n] >>= 1
        reg(0xF0FF, 0x4001, shlr)
        def shar(op): n = n_(op); S.T = R[n] & 1; R[n] = (s32(R[n]) >> 1) & M32
        reg(0xF0FF, 0x4021, shar)
        def dt(op): n = n_(op); R[n] = (R[n] - 1) & M32; S.T = R[n] == 0
        reg(0xF0FF, 0x4010, dt)
        def cmppz(op): S.T = s32(R[n_(op)]) >= 0
        reg(0xF0FF, 0x4011, cmppz)
        def cmppl(op): S.T = s32(R[n_(op)]) > 0
        reg(0xF0FF, 0x4015, cmppl)
        def rotl(op): n = n_(op); S.T = R[n] >> 31; R[n] = ((R[n] << 1) | S.T) & M32
        reg(0xF0FF, 0x4004, rotl)
        def rotr(op): n = n_(op); S.T = R[n] & 1; R[n] = (R[n] >> 1) | (S.T << 31)
        reg(0xF0FF, 0x4005, rotr)
        def rotcl(op):
            n = n_(op); t = S.T; S.T = R[n] >> 31; R[n] = ((R[n] << 1) | t) & M32
        reg(0xF0FF, 0x4024, rotcl)
        def rotcr(op):
            n = n_(op); t = S.T; S.T = R[n] & 1; R[n] = (R[n] >> 1) | (t << 31)
        reg(0xF0FF, 0x4025, rotcr)
        def shll2(op): n = n_(op); R[n] = (R[n] << 2) & M32
        reg(0xF0FF, 0x4008, shll2)
        def shlr2(op): n = n_(op); R[n] >>= 2
        reg(0xF0FF, 0x4009, shlr2)
        def shll8(op): n = n_(op); R[n] = (R[n] << 8) & M32
        reg(0xF0FF, 0x4018, shll8)
        def shlr8(op): n = n_(op); R[n] >>= 8
        reg(0xF0FF, 0x4019, shlr8)
        def shll16(op): n = n_(op); R[n] = (R[n] << 16) & M32
        reg(0xF0FF, 0x4028, shll16)
        def shlr16(op): n = n_(op); R[n] >>= 16
        reg(0xF0FF, 0x4029, shlr16)
        def stsl_mach(op): n = n_(op); R[n] = (R[n] - 4) & M32; S.wl(R[n], S.mach)
        reg(0xF0FF, 0x4002, stsl_mach)
        def stsl_macl(op): n = n_(op); R[n] = (R[n] - 4) & M32; S.wl(R[n], S.macl)
        reg(0xF0FF, 0x4012, stsl_macl)
        def stsl_pr(op): n = n_(op); R[n] = (R[n] - 4) & M32; S.wl(R[n], S.pr)
        reg(0xF0FF, 0x4022, stsl_pr)
        def stcl_sr(op): n = n_(op); R[n] = (R[n] - 4) & M32; S.wl(R[n], S.sr)
        reg(0xF0FF, 0x4003, stcl_sr)
        def stcl_gbr(op): n = n_(op); R[n] = (R[n] - 4) & M32; S.wl(R[n], S.gbr)
        reg(0xF0FF, 0x4013, stcl_gbr)
        def stcl_vbr(op): n = n_(op); R[n] = (R[n] - 4) & M32; S.wl(R[n], S.vbr)
        reg(0xF0FF, 0x4023, stcl_vbr)
        def ldsl_mach(op): n = n_(op); S.mach = S.rl(R[n]); R[n] = (R[n] + 4) & M32
        reg(0xF0FF, 0x4006, ldsl_mach)
        def ldsl_macl(op): n = n_(op); S.macl = S.rl(R[n]); R[n] = (R[n] + 4) & M32
        reg(0xF0FF, 0x4016, ldsl_macl)
        def ldsl_pr(op): n = n_(op); S.pr = S.rl(R[n]); R[n] = (R[n] + 4) & M32
        reg(0xF0FF, 0x4026, ldsl_pr)
        def ldcl_sr(op): n = n_(op); S.sr = S.rl(R[n]) & 0x3F3; R[n] = (R[n] + 4) & M32
        reg(0xF0FF, 0x4007, ldcl_sr)
        def ldcl_gbr(op): n = n_(op); S.gbr = S.rl(R[n]); R[n] = (R[n] + 4) & M32
        reg(0xF0FF, 0x4017, ldcl_gbr)
        def ldcl_vbr(op): n = n_(op); S.vbr = S.rl(R[n]); R[n] = (R[n] + 4) & M32
        reg(0xF0FF, 0x4027, ldcl_vbr)
        def lds_mach(op): S.mach = R[n_(op)]
        reg(0xF0FF, 0x400A, lds_mach)
        def lds_macl(op): S.macl = R[n_(op)]
        reg(0xF0FF, 0x401A, lds_macl)
        def lds_pr(op): S.pr = R[n_(op)]
        reg(0xF0FF, 0x402A, lds_pr)
        def ldc_sr(op): S.sr = R[n_(op)] & 0x3F3
        reg(0xF0FF, 0x400E, ldc_sr)
        def ldc_gbr(op): S.gbr = R[n_(op)]
        reg(0xF0FF, 0x401E, ldc_gbr)
        def ldc_vbr(op): S.vbr = R[n_(op)]
        reg(0xF0FF, 0x402E, ldc_vbr)
        def jsr(op):
            t = R[n_(op)]; S.pr = (S.pc + 2) & M32; S._delay(t)
        reg(0xF0FF, 0x400B, jsr)
        def jmp(op):
            t = R[n_(op)]; S._delay(t)
        reg(0xF0FF, 0x402B, jmp)
        def tasb(op):
            a = R[n_(op)]; v = S.rb(a); S.T = v == 0; S.wb(a, v | 0x80)
        reg(0xF0FF, 0x401B, tasb)
        def macw(op):
            n = n_(op); m = m_(op)
            a = s16(S.rw(R[n])); R[n] = (R[n] + 2) & M32
            b = s16(S.rw(R[m])); R[m] = (R[m] + 2) & M32
            if S.sr & 2:      # S = 1 (22 Nov 2026): a 32-bit add into MACL kept within the signed range; MACH's bit 0 set on overflow
                v = s32(S.macl) + a * b
                if v > 0x7FFFFFFF: v = 0x7FFFFFFF; S.mach |= 1
                elif v < -0x80000000: v = -0x80000000; S.mach |= 1
                S.macl = v & M32
                return
            acc = (S.mach << 32) | S.macl
            if acc & (1 << 63): acc -= 1 << 64
            acc += a * b
            acc &= (1 << 64) - 1
            S.mach = acc >> 32; S.macl = acc & M32
        reg(0xF00F, 0x400F, macw)

        # 0101 mov.l @(disp,Rm),Rn
        def movl_ld(op): R[n_(op)] = S.rl(R[m_(op)] + (op & 15) * 4)
        reg(0xF000, 0x5000, movl_ld)

        # 0110
        def movb_l(op): R[n_(op)] = s8(S.rb(R[m_(op)])) & M32
        reg(0xF00F, 0x6000, movb_l)
        def movw_l(op): R[n_(op)] = s16(S.rw(R[m_(op)])) & M32
        reg(0xF00F, 0x6001, movw_l)
        def movl_l(op): R[n_(op)] = S.rl(R[m_(op)])
        reg(0xF00F, 0x6002, movl_l)
        def mov(op): R[n_(op)] = R[m_(op)]
        reg(0xF00F, 0x6003, mov)
        def movb_p(op):
            n = n_(op); m = m_(op); v = s8(S.rb(R[m])) & M32
            if n != m: R[m] = (R[m] + 1) & M32
            R[n] = v
        reg(0xF00F, 0x6004, movb_p)
        def movw_p(op):
            n = n_(op); m = m_(op); v = s16(S.rw(R[m])) & M32
            if n != m: R[m] = (R[m] + 2) & M32
            R[n] = v
        reg(0xF00F, 0x6005, movw_p)
        def movl_p(op):
            n = n_(op); m = m_(op); v = S.rl(R[m])
            if n != m: R[m] = (R[m] + 4) & M32
            R[n] = v
        reg(0xF00F, 0x6006, movl_p)
        def not_(op): R[n_(op)] = (~R[m_(op)]) & M32
        reg(0xF00F, 0x6007, not_)
        def swapb(op):
            v = R[m_(op)]; R[n_(op)] = (v & 0xFFFF0000) | ((v & 0xFF) << 8) | ((v >> 8) & 0xFF)
        reg(0xF00F, 0x6008, swapb)
        def swapw(op):
            v = R[m_(op)]; R[n_(op)] = ((v << 16) | (v >> 16)) & M32
        reg(0xF00F, 0x6009, swapw)
        def negc(op):
            v = 0 - R[m_(op)] - S.T; S.T = v < 0; R[n_(op)] = v & M32
        reg(0xF00F, 0x600A, negc)
        def neg(op): R[n_(op)] = (-R[m_(op)]) & M32
        reg(0xF00F, 0x600B, neg)
        def extub(op): R[n_(op)] = R[m_(op)] & 0xFF
        reg(0xF00F, 0x600C, extub)
        def extuw(op): R[n_(op)] = R[m_(op)] & 0xFFFF
        reg(0xF00F, 0x600D, extuw)
        def extsb(op): R[n_(op)] = s8(R[m_(op)]) & M32
        reg(0xF00F, 0x600E, extsb)
        def extsw(op): R[n_(op)] = s16(R[m_(op)]) & M32
        reg(0xF00F, 0x600F, extsw)

        # 0111 add #imm
        def addi(op): n = n_(op); R[n] = (R[n] + s8(op)) & M32
        reg(0xF000, 0x7000, addi)

        # 1000
        def movb_s4(op): S.wb(R[m_(op)] + (op & 15), R[0])
        reg(0xFF00, 0x8000, movb_s4)
        def movw_s4(op): S.ww(R[m_(op)] + (op & 15) * 2, R[0])
        reg(0xFF00, 0x8100, movw_s4)
        def movb_l4(op): R[0] = s8(S.rb(R[m_(op)] + (op & 15))) & M32
        reg(0xFF00, 0x8400, movb_l4)
        def movw_l4(op): R[0] = s16(S.rw(R[m_(op)] + (op & 15) * 2)) & M32
        reg(0xFF00, 0x8500, movw_l4)
        def cmpeqi(op): S.T = R[0] == (s8(op) & M32)
        reg(0xFF00, 0x8800, cmpeqi)
        def bt(op):
            if S.T: S.pc = (S.pc + 2 + s8(op) * 2) & M32
        reg(0xFF00, 0x8900, bt)
        def bf(op):
            if not S.T: S.pc = (S.pc + 2 + s8(op) * 2) & M32
        reg(0xFF00, 0x8B00, bf)
        def bts(op):
            t = (S.pc + 2 + s8(op) * 2) & M32
            if S.T: S._delay(t)
        reg(0xFF00, 0x8D00, bts)
        def bfs(op):
            t = (S.pc + 2 + s8(op) * 2) & M32
            if not S.T: S._delay(t)
        reg(0xFF00, 0x8F00, bfs)

        # 1001 mov.w @(disp,PC),Rn
        def movw_pc(op): R[n_(op)] = s16(S.rw(S.pc + (0 if S._dly else 2) + (op & 0xFF) * 2)) & M32
        reg(0xF000, 0x9000, movw_pc)
        # 1010 bra, 1011 bsr
        def bra(op): S._delay(S.pc + 2 + s12(op) * 2)
        reg(0xF000, 0xA000, bra)
        def bsr(op):
            S.pr = (S.pc + 2) & M32; S._delay(S.pc + 2 + s12(op) * 2)
        reg(0xF000, 0xB000, bsr)

        # 1100
        def movb_sg(op): S.wb(S.gbr + (op & 0xFF), R[0])
        reg(0xFF00, 0xC000, movb_sg)
        def movw_sg(op): S.ww(S.gbr + (op & 0xFF) * 2, R[0])
        reg(0xFF00, 0xC100, movw_sg)
        def movl_sg(op): S.wl(S.gbr + (op & 0xFF) * 4, R[0])
        reg(0xFF00, 0xC200, movl_sg)
        def trapa(op):
            imm = op & 0xFF
            R[15] = (R[15] - 4) & M32; S.wl(R[15], S.sr)
            R[15] = (R[15] - 4) & M32; S.wl(R[15], S.pc)   # address after trapa
            S.pc = S.rl(S.vbr + imm * 4)
        reg(0xFF00, 0xC300, trapa)
        def movb_lg(op): R[0] = s8(S.rb(S.gbr + (op & 0xFF))) & M32
        reg(0xFF00, 0xC400, movb_lg)
        def movw_lg(op): R[0] = s16(S.rw(S.gbr + (op & 0xFF) * 2)) & M32
        reg(0xFF00, 0xC500, movw_lg)
        def movl_lg(op): R[0] = S.rl(S.gbr + (op & 0xFF) * 4)
        reg(0xFF00, 0xC600, movl_lg)
        def mova(op): R[0] = ((S.pc + (0 if S._dly else 2)) & ~3) + (op & 0xFF) * 4
        reg(0xFF00, 0xC700, mova)
        def tsti(op): S.T = (R[0] & (op & 0xFF)) == 0
        reg(0xFF00, 0xC800, tsti)
        def andi(op): R[0] &= (op & 0xFF)
        reg(0xFF00, 0xC900, andi)
        def xori(op): R[0] ^= (op & 0xFF)
        reg(0xFF00, 0xCA00, xori)
        def ori(op): R[0] |= (op & 0xFF)
        reg(0xFF00, 0xCB00, ori)
        def tstb(op): S.T = (S.rb(S.gbr + R[0]) & (op & 0xFF)) == 0
        reg(0xFF00, 0xCC00, tstb)
        def andb(op): a = S.gbr + R[0]; S.wb(a, S.rb(a) & (op & 0xFF))
        reg(0xFF00, 0xCD00, andb)
        def xorb(op): a = S.gbr + R[0]; S.wb(a, S.rb(a) ^ (op & 0xFF))
        reg(0xFF00, 0xCE00, xorb)
        def orb(op): a = S.gbr + R[0]; S.wb(a, S.rb(a) | (op & 0xFF))
        reg(0xFF00, 0xCF00, orb)

        # 1101 mov.l @(disp,PC),Rn
        def movl_pc(op): R[n_(op)] = S.rl(((S.pc + (0 if S._dly else 2)) & ~3) + (op & 0xFF) * 4)
        reg(0xF000, 0xD000, movl_pc)
        # 1110 mov #imm
        def movi(op): R[n_(op)] = s8(op) & M32
        reg(0xF000, 0xE000, movi)


def wram_from_state(state_path):
    """Return (hi, lo) 1MB images from a Beetle save state."""
    import sys, os
    sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'patches', 'sf3x'))
    from mdfnstate import parse
    _, secs = parse(state_path)
    def sw(b):
        a = bytearray(len(b)); a[0::2], a[1::2] = b[1::2], b[0::2]; return bytes(a)
    return sw(secs['MAIN']['WorkRAMH']), sw(secs['MAIN']['WorkRAML']), secs
