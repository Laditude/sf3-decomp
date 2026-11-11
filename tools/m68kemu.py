"""Small 68000 interpreter for testing the sound driver's routines against their C (10 Nov 2026; tools/sh2emu.py's
counterpart for the sound CPU).

Not cycle accurate, but it keeps a cycle estimate (.cycles, 11 Nov 2026): 4 cycles per bus access (the instruction
words it fetches, every byte or word read and written, 8 for a long) plus each instruction's internal cycles from the
68000's timing tables (the M68000 user's manual, section 8: long register operations, -(An) and indexed operands,
branches taken or not, DBcc, shifts by their count, MULU/MULS by their operand's bits, the extra read CLR, Scc and
MOVEM make; DIVU/DIVS as their worst case less a little). No wait states, no prefetch subtleties; an interrupt's own
entry (44 cycles for an autovector) is the caller's to add. Good for comparing two images' code, not for timing
against real hardware. No interrupts unless called by hand (call_irq). The address space is the sound CPU's: sound RAM
at 0x000000-0x07FFFF (512 KB) and the sound chip's registers at 0x100000-0x100FFF (kept as bytes; every write logged
in .scsp_log as (address, size, value) when log_scsp is set). Addresses are 24 bits. Word and long accesses at odd
addresses raise AddressError, as the 68000 does.

    cpu = M68K(sound_ram_bytes)
    cpu.d[0] = 3; cpu.a[6] = 0x1800
    cpu.call(0x1CDC)                 # runs until the routine returns (rts to a magic address)
    cpu.d[0], cpu.rb(0x994C)

The decoder covers the 68000's integer set (the driver's 56 kinds and the rest of the common ones); an opcode it
doesn't know raises Illegal with its address.
"""
import struct

MAGIC_RET = 0x00FFFFF0
M = {0: 0xFF, 1: 0xFFFF, 2: 0xFFFFFFFF}
MSB = {0: 0x80, 1: 0x8000, 2: 0x80000000}
NBYTES = {0: 1, 1: 2, 2: 4}
X, N, Z, V, C = 0x10, 0x08, 0x04, 0x02, 0x01


class Illegal(Exception): pass
class AddressError(Exception): pass
class Stop(Exception): pass


def sext(v, size):
    v &= M[size]
    return v - (M[size] + 1) if v & MSB[size] else v


def _eap(mode, reg):
    """the internal cycles an operand's addressing mode adds: 2 for -(An), d8(An,Xn) and d8(PC,Xn)"""
    return 2 if mode == 4 or mode == 6 or (mode == 7 and reg == 3) else 0


def _internal(op):
    """an instruction's internal cycles that depend on its opcode alone (beyond 4 per bus access; the parts that depend
    on what it does, such as a branch taken or a shift's count, are added as it runs)"""
    g, mode, reg, size = op >> 12, (op >> 3) & 7, op & 7, (op >> 6) & 3
    ea = _eap(mode, reg)
    if g == 0:
        if op & 0x100 or op & 0xFF00 == 0x0800:                 # bit operations
            kind = (op >> 6) & 3
            if mode == 0: return (2, 4, 6, 4)[kind]
            return ea
        if mode == 7 and reg == 4: return 12                    # to CCR / SR
        kind = (op >> 9) & 7
        if mode == 0 and size == 2: return 2 if kind in (1, 6) else 4     # andi.l, cmpi.l 14; the others 16
        return ea
    if g in (1, 2, 3):                                          # move: the source's mode, an indexed destination
        return ea + (2 if (op >> 6) & 7 == 6 else 0)
    if g == 4:
        if op in (0x4E75, 0x4E73, 0x4E77): return 4             # rts, rte, rtr
        if op & 0xFF80 == 0x4E80:                               # jsr, jmp
            return {2: 4, 5: 2, 6: 6}.get(mode, {0: 2, 1: 0, 2: 2, 3: 6}.get(reg, 0) if mode == 7 else 0)
        if op & 0xF1C0 == 0x41C0 or op & 0xFFC0 == 0x4840 and mode >= 2:   # lea, pea
            return 4 if mode == 6 or (mode == 7 and reg == 3) else 0
        if op & 0xFB80 == 0x4880 and mode >= 2:                 # movem: memory to registers reads one word more
            if op & 0x400: return 4 + (2 if mode == 6 or (mode == 7 and reg == 3) else 0)
            return 2 if mode == 6 else 0
        hi = op & 0xFF00
        if size == 3:
            if hi == 0x4000: return 2 if mode == 0 else 4 + ea   # move from SR
            if hi in (0x4400, 0x4600): return 8                 # move to CCR / SR
            return 0
        if hi == 0x4200:                                        # clr reads before it writes
            if mode == 0: return 2 if size == 2 else 0
            return (8 if size == 2 else 4) + ea
        if hi in (0x4000, 0x4400, 0x4600):                      # negx, neg, not
            return (2 if size == 2 else 0) if mode == 0 else ea
        if hi == 0x4A00: return ea                              # tst
        return 0
    if g == 5:
        if size == 3:
            if mode == 1: return 0                              # dbcc: as it runs
            return 0 if mode == 0 else 4 + ea                   # scc (+2 more to Dn when true, as it runs)
        if mode == 1: return 4                                  # addq/subq to An
        if mode == 0: return 4 if size == 2 else 0
        return ea
    if g in (8, 9, 0xB, 0xC, 0xD):
        if g in (8, 0xC) and size == 3:                         # divu/divs, mulu/muls (the rest as they run)
            if g == 8: return ea + (154 if op & 0x100 else 132)
            return ea + 34
        if g == 0xC and op & 0xF130 == 0xC100 and size != 3 and op & 0xF1F8 not in (0xC100, 0xC108):
            return 2                                            # exg
        if size == 3:                                           # adda, suba, cmpa
            if g == 0xB: return 2 + ea
            if op & 0x100: return 4 if mode in (0, 1) or (mode == 7 and reg == 4) else 2 + ea
            return 4 + ea
        if g in (9, 0xD) and op & 0x130 == 0x100:               # addx, subx
            return 2 if op & 8 else (4 if size == 2 else 0)
        if g == 0xB and op & 0x100:
            if mode == 1: return 0                              # cmpm
            return (4 if size == 2 else 0) if mode == 0 else ea  # eor
        if op & 0x100 and g != 0xB:                             # Dn op <ea> -> <ea>
            return ea
        if size == 2:                                           # long <ea> op Dn
            if g == 0xB: return 2 + ea
            return 4 if mode in (0, 1) or (mode == 7 and reg == 4) else 2 + ea
        return ea
    if g == 0xE:
        if size == 3: return ea                                 # memory shifts by one
        return 4 if size == 2 else 2                            # register shifts (+2 per bit, as they run)
    return 0


INTERNAL = bytes(min(255, _internal(op)) for op in range(0x10000))


class M68K:
    def __init__(self, ram=b'', ram_size=0x80000):
        self.ram = bytearray(ram_size)
        self.ram[:len(ram)] = ram[:ram_size]
        self.scsp = bytearray(0x1000)
        self.d = [0] * 8
        self.a = [0] * 8
        self.pc = 0
        self.sr = 0x2700
        self.log_scsp = False
        self.scsp_log = []
        self.steps = 0
        self.cycles = 0                          # the estimate (module docstring)
        self.max_steps = 2_000_000
        self.write_hook = None                   # fn(address, size in bytes, value)

    # ---- memory ----
    def _loc(self, a):
        a &= 0xFFFFFF
        if a < len(self.ram): return self.ram, a
        if 0x100000 <= a < 0x101000: return self.scsp, a - 0x100000
        raise AddressError(f'access to {a:06X} (pc {self.pc:06X})')

    def read(self, a, n):
        if n > 1 and a & 1: raise AddressError(f'odd {n}-byte read at {a:06X} (pc {self.pc:06X})')
        buf, o = self._loc(a)
        self.cycles += 8 if n == 4 else 4
        return int.from_bytes(buf[o:o + n], 'big')

    def write(self, a, n, v):
        if n > 1 and a & 1: raise AddressError(f'odd {n}-byte write at {a:06X} (pc {self.pc:06X})')
        buf, o = self._loc(a)
        self.cycles += 8 if n == 4 else 4
        buf[o:o + n] = (v & ((1 << (8 * n)) - 1)).to_bytes(n, 'big')
        if buf is self.scsp and self.log_scsp: self.scsp_log.append((a & 0xFFFFFF, n, v & ((1 << (8 * n)) - 1)))
        if self.write_hook: self.write_hook(a & 0xFFFFFF, n, v)

    def rb(self, a): return self.read(a, 1)
    def rw(self, a): return self.read(a, 2)
    def rl(self, a): return self.read(a, 4)

    def fetch16(self):
        v = self.read(self.pc, 2); self.pc = (self.pc + 2) & 0xFFFFFF
        return v

    def fetch32(self):
        return (self.fetch16() << 16) | self.fetch16()

    def push32(self, v):
        self.a[7] = (self.a[7] - 4) & 0xFFFFFFFF; self.write(self.a[7], 4, v)

    def pop32(self):
        v = self.read(self.a[7], 4); self.a[7] = (self.a[7] + 4) & 0xFFFFFFFF
        return v

    # ---- flags ----
    def flag(self, f): return 1 if self.sr & f else 0

    def setf(self, f, on):
        self.sr = (self.sr | f) if on else (self.sr & ~f)

    def nz(self, v, size):
        v &= M[size]
        self.sr &= ~(N | Z | V | C)
        if v == 0: self.sr |= Z
        if v & MSB[size]: self.sr |= N

    def cond(self, cc):
        n, z, v, c = self.flag(N), self.flag(Z), self.flag(V), self.flag(C)
        return [True, False, not c and not z, c or z, not c, c, not z, z, not v, v, not n, n,
                n == v, n != v, n == v and not z, z or n != v][cc]

    # ---- effective addresses: (kind, value) with kind 'd', 'a', 'm' (memory address) or 'i' (immediate) ----
    def ea(self, mode, reg, size):
        n = NBYTES[size]
        if mode == 0: return ('d', reg)
        if mode == 1: return ('a', reg)
        if mode == 2: return ('m', self.a[reg])
        if mode == 3:
            x = self.a[reg]
            self.a[reg] = (x + (2 if reg == 7 and n == 1 else n)) & 0xFFFFFFFF
            return ('m', x)
        if mode == 4:
            self.a[reg] = (self.a[reg] - (2 if reg == 7 and n == 1 else n)) & 0xFFFFFFFF
            return ('m', self.a[reg])
        if mode == 5:
            return ('m', (self.a[reg] + sext(self.fetch16(), 1)) & 0xFFFFFFFF)
        if mode == 6:
            return ('m', self._indexed(self.a[reg]))
        if reg == 0: return ('m', sext(self.fetch16(), 1) & 0xFFFFFFFF)
        if reg == 1: return ('m', self.fetch32())
        if reg == 2:
            base = self.pc
            return ('m', (base + sext(self.fetch16(), 1)) & 0xFFFFFFFF)
        if reg == 3:
            return ('m', self._indexed(self.pc))
        if reg == 4:
            if size == 2: return ('i', self.fetch32())
            w = self.fetch16()
            return ('i', w & 0xFF if size == 0 else w)
        raise Illegal(f'addressing mode 7/{reg} at {self.pc:06X}')

    def _indexed(self, base):
        ext = self.fetch16()
        r = (ext >> 12) & 7
        x = self.a[r] if ext & 0x8000 else self.d[r]
        x = x if ext & 0x800 else sext(x, 1)
        return (base + sext(ext & 0xFF, 0) + x) & 0xFFFFFFFF

    def get(self, loc, size):
        k, v = loc
        if k == 'd': return self.d[v] & M[size]
        if k == 'a': return self.a[v] & M[size]
        if k == 'i': return v & M[size]
        return self.read(v, NBYTES[size])

    def put(self, loc, size, val):
        k, v = loc
        if k == 'd': self.d[v] = (self.d[v] & ~M[size] & 0xFFFFFFFF) | (val & M[size])
        elif k == 'a': self.a[v] = val & 0xFFFFFFFF
        elif k == 'm': self.write(v, NBYTES[size], val)
        else: raise Illegal(f'write to an immediate at {self.pc:06X}')

    # ---- arithmetic with flags ----
    def add(self, s, d, size, x=0, keepz=False):
        r = (d + s + x)
        rm = r & M[size]
        sm, dm = s & MSB[size], d & MSB[size]
        z = self.flag(Z)
        self.sr &= ~(X | N | Z | V | C)
        if r > M[size]: self.sr |= C | X
        if rm & MSB[size]: self.sr |= N
        if (rm == 0 and (z or not keepz)): self.sr |= Z
        if sm == dm and (rm & MSB[size]) != dm: self.sr |= V
        return rm

    def sub(self, s, d, size, x=0, keepz=False, cmp=False):
        s &= M[size]; d &= M[size]
        r = (d - s - x) & M[size]
        z = self.flag(Z)
        xf = self.sr & X
        self.sr &= ~(X | N | Z | V | C)
        if s + x > d: self.sr |= C | (0 if cmp else X)
        if cmp: self.sr |= xf
        if r & MSB[size]: self.sr |= N
        if (r == 0 and (z or not keepz)): self.sr |= Z
        if (d & MSB[size]) != (s & MSB[size]) and (r & MSB[size]) != (d & MSB[size]): self.sr |= V
        return r

    # ---- running ----
    def call(self, addr, sp=None):
        """runs the routine at addr until it returns (rts to MAGIC_RET); registers as set before the call"""
        if sp is not None: self.a[7] = sp
        elif self.a[7] == 0: self.a[7] = 0xA000
        self.push32(MAGIC_RET)
        self.pc = addr
        self.run()

    def call_irq(self, addr, sp=None):
        """runs an interrupt handler until its rte (a frame of MAGIC_RET and the current SR)"""
        if sp is not None: self.a[7] = sp
        elif self.a[7] == 0: self.a[7] = 0xA000
        self.push32(MAGIC_RET)
        self.a[7] = (self.a[7] - 2) & 0xFFFFFFFF; self.write(self.a[7], 2, self.sr)
        self.pc = addr
        self.run()

    def run(self):
        while self.pc != MAGIC_RET:
            self.step()
            self.steps += 1
            if self.steps > self.max_steps: raise Stop(f'step limit at {self.pc:06X}')

    def step(self):
        at = self.pc
        op = self.fetch16()
        g = op >> 12
        try:
            getattr(self, f'_g{g:X}')(op)
        except (Illegal, AddressError) as e:
            raise type(e)(f'{e} [op {op:04X} at {at:06X}]') from None
        self.cycles += INTERNAL[op]

    # group 0: bit operations, immediate arithmetic
    def _g0(self, op):
        mode, reg = (op >> 3) & 7, op & 7
        if op & 0x100 and mode != 1:                     # btst/bchg/bclr/bset Dn,<ea>
            return self._bitop((op >> 6) & 3, self.d[(op >> 9) & 7], mode, reg)
        if op & 0xFF00 == 0x0800:                        # the same with the bit number as an immediate
            return self._bitop((op >> 6) & 3, self.fetch16() & 0xFF, mode, reg)
        kind, size = (op >> 9) & 7, (op >> 6) & 3
        if size == 3 or kind in (4, 7): raise Illegal(f'group 0 opcode {op:04X}')
        imm = self.fetch32() if size == 2 else (self.fetch16() & M[size])
        if mode == 7 and reg == 4:                       # to CCR (byte) or SR (word)
            mask = 0xFF if size == 0 else 0xFFFF
            cur = self.sr & mask
            new = {0: cur | imm, 1: cur & imm, 5: cur ^ imm}[kind]
            self.sr = (self.sr & ~mask) | (new & mask)
            return
        loc = self.ea(mode, reg, size)
        d = self.get(loc, size)
        if kind == 0: r = d | imm; self.nz(r, size)
        elif kind == 1: r = d & imm; self.nz(r, size)
        elif kind == 5: r = d ^ imm; self.nz(r, size)
        elif kind == 2: r = self.sub(imm, d, size)
        elif kind == 3: r = self.add(imm, d, size)
        else: self.sub(imm, d, size, cmp=True); return  # cmpi
        x = self.sr & X
        if kind in (0, 1, 5): self.sr = (self.sr & ~X) | x
        self.put(loc, size, r)

    def _bitop(self, kind, bit, mode, reg):
        if mode == 0:
            bit &= 31; v = self.d[reg]
            self.setf(Z, not (v >> bit) & 1)
            if kind == 1: self.d[reg] = v ^ (1 << bit)
            elif kind == 2: self.d[reg] = v & ~(1 << bit) & 0xFFFFFFFF
            elif kind == 3: self.d[reg] = v | (1 << bit)
            return
        bit &= 7
        loc = self.ea(mode, reg, 0)
        v = self.get(loc, 0)
        self.setf(Z, not (v >> bit) & 1)
        if kind == 0: return
        v = v ^ (1 << bit) if kind == 1 else v & ~(1 << bit) if kind == 2 else v | (1 << bit)
        self.put(loc, 0, v)

    # groups 1-3: move
    def _move(self, op, size):
        src = self.get(self.ea((op >> 3) & 7, op & 7, size), size)
        dmode, dreg = (op >> 6) & 7, (op >> 9) & 7
        if dmode == 1:                                   # movea: sign-extended, no flags
            self.a[dreg] = sext(src, size) & 0xFFFFFFFF
            return
        x = self.sr & X
        self.nz(src, size)
        self.sr |= x
        self.put(self.ea(dmode, dreg, size), size, src)

    def _g1(self, op): self._move(op, 0)
    def _g2(self, op): self._move(op, 2)
    def _g3(self, op): self._move(op, 1)

    # group 4: miscellaneous
    def _g4(self, op):
        mode, reg = (op >> 3) & 7, op & 7
        if op == 0x4E75: self.pc = self.pop32(); return                     # rts
        if op == 0x4E71: return                                             # nop
        if op == 0x4E73:                                                    # rte
            self.sr = self.read(self.a[7], 2); self.a[7] = (self.a[7] + 2) & 0xFFFFFFFF
            self.pc = self.pop32(); return
        if op == 0x4E77:                                                    # rtr
            ccr = self.read(self.a[7], 2) & 0xFF; self.a[7] = (self.a[7] + 2) & 0xFFFFFFFF
            self.sr = (self.sr & 0xFF00) | ccr; self.pc = self.pop32(); return
        if op & 0xFFC0 == 0x4E80:                                           # jsr
            t = self.ea(mode, reg, 2)[1]; self.push32(self.pc); self.pc = t & 0xFFFFFF; return
        if op & 0xFFC0 == 0x4EC0:                                           # jmp
            self.pc = self.ea(mode, reg, 2)[1] & 0xFFFFFF; return
        if op & 0xF1C0 == 0x41C0:                                           # lea
            self.a[(op >> 9) & 7] = self.ea(mode, reg, 2)[1]; return
        if op & 0xFFF8 == 0x4840:                                           # swap
            v = self.d[reg]; v = ((v << 16) | (v >> 16)) & 0xFFFFFFFF
            x = self.sr & X; self.nz(v, 2); self.sr |= x; self.d[reg] = v; return
        if op & 0xFFC0 == 0x4840:                                           # pea
            self.push32(self.ea(mode, reg, 2)[1]); return
        if op & 0xFFF8 in (0x4880, 0x48C0):                                 # ext.w, ext.l
            x = self.sr & X
            if op & 0x40:
                v = sext(self.d[reg], 1) & 0xFFFFFFFF; self.d[reg] = v; self.nz(v, 2)
            else:
                v = sext(self.d[reg], 0) & 0xFFFF; self.put(('d', reg), 1, v); self.nz(v, 1)
            self.sr |= x; return
        if op & 0xFB80 == 0x4880:                                           # movem
            return self._movem(op, mode, reg)
        if op & 0xFFF8 == 0x4E50:                                           # link
            disp = sext(self.fetch16(), 1)
            self.push32(self.a[reg]); self.a[reg] = self.a[7]
            self.a[7] = (self.a[7] + disp) & 0xFFFFFFFF; return
        if op & 0xFFF8 == 0x4E58:                                           # unlk
            self.a[7] = self.a[reg]; self.a[reg] = self.pop32(); return
        size = (op >> 6) & 3
        hi = op & 0xFF00
        if hi == 0x4000 and size == 3:                                      # move from SR
            self.put(self.ea(mode, reg, 1), 1, self.sr); return
        if hi == 0x4400 and size == 3:                                      # move to CCR
            v = self.get(self.ea(mode, reg, 1), 1); self.sr = (self.sr & 0xFF00) | (v & 0xFF); return
        if hi == 0x4600 and size == 3:                                      # move to SR
            self.sr = self.get(self.ea(mode, reg, 1), 1); return
        if size == 3: raise Illegal(f'group 4 opcode {op:04X}')
        if hi == 0x4200:                                                    # clr
            loc = self.ea(mode, reg, size); x = self.sr & X
            self.put(loc, size, 0); self.nz(0, size); self.sr |= x; return
        if hi == 0x4A00:                                                    # tst
            v = self.get(self.ea(mode, reg, size), size); x = self.sr & X
            self.nz(v, size); self.sr |= x; return
        if hi == 0x4400:                                                    # neg
            loc = self.ea(mode, reg, size); v = self.get(loc, size)
            self.put(loc, size, self.sub(v, 0, size)); return
        if hi == 0x4000:                                                    # negx
            loc = self.ea(mode, reg, size); v = self.get(loc, size)
            self.put(loc, size, self.sub(v, 0, size, self.flag(X), keepz=True)); return
        if hi == 0x4600:                                                    # not
            loc = self.ea(mode, reg, size); v = ~self.get(loc, size) & M[size]
            x = self.sr & X; self.nz(v, size); self.sr |= x; self.put(loc, size, v); return
        raise Illegal(f'group 4 opcode {op:04X}')

    def _movem(self, op, mode, reg):
        mask = self.fetch16()
        size = 2 if op & 0x40 else 1
        n = NBYTES[size]
        to_regs = bool(op & 0x400)
        regs = [('d', i) for i in range(8)] + [('a', i) for i in range(8)]
        if mode == 4 and not to_regs:                    # -(An): the mask is reversed, the highest register first
            a = self.a[reg]
            for i in range(15, -1, -1):
                if mask & (1 << (15 - i)):
                    a = (a - n) & 0xFFFFFFFF
                    k, r = regs[i]
                    self.write(a, n, (self.d if k == 'd' else self.a)[r])
            self.a[reg] = a
            return
        if mode == 3: addr = self.a[reg]
        else: addr = self.ea(mode, reg, size)[1]
        for i in range(16):
            if not mask & (1 << i): continue
            k, r = regs[i]
            if to_regs:
                v = self.read(addr, n)
                v = sext(v, size) & 0xFFFFFFFF
                if k == 'd': self.d[r] = v
                else: self.a[r] = v
            else:
                self.write(addr, n, (self.d if k == 'd' else self.a)[r])
            addr = (addr + n) & 0xFFFFFFFF
        if mode == 3: self.a[reg] = addr

    # group 5: addq, subq, Scc, DBcc
    def _g5(self, op):
        mode, reg, size = (op >> 3) & 7, op & 7, (op >> 6) & 3
        if size == 3:
            cc = (op >> 8) & 15
            if mode == 1:                                # dbcc: 12 cycles when cc holds, 10 looping, 14 run out
                disp = sext(self.fetch16(), 1); base = self.pc - 2
                if not self.cond(cc):
                    v = (self.d[reg] - 1) & 0xFFFF
                    self.put(('d', reg), 1, v)
                    if v != 0xFFFF:
                        self.pc = (base + disp) & 0xFFFFFF; self.cycles += 2
                    else: self.cycles += 6
                else: self.cycles += 4
                return
            t = self.cond(cc)
            if t and mode == 0: self.cycles += 2
            self.put(self.ea(mode, reg, 0), 0, 0xFF if t else 0); return
        q = (op >> 9) & 7 or 8
        if mode == 1:                                    # to an address register: whole register, no flags
            self.a[reg] = (self.a[reg] + (-q if op & 0x100 else q)) & 0xFFFFFFFF; return
        loc = self.ea(mode, reg, size); d = self.get(loc, size)
        self.put(loc, size, self.sub(q, d, size) if op & 0x100 else self.add(q, d, size))

    # group 6: bra, bsr, Bcc
    def _g6(self, op):
        base = self.pc
        disp = op & 0xFF
        short = disp != 0
        if disp == 0: disp = sext(self.fetch16(), 1)
        else: disp = sext(disp, 0)
        cc = (op >> 8) & 15
        if cc == 1:                                      # bsr: 18 cycles
            self.cycles += 6 if short else 2
            self.push32(self.pc); self.pc = (base + disp) & 0xFFFFFF; return
        if cc == 0 or self.cond(cc):                     # taken: 10; not: 8 (.b), 12 (.w)
            self.cycles += 6 if short else 2
            self.pc = (base + disp) & 0xFFFFFF
        else: self.cycles += 4

    # group 7: moveq
    def _g7(self, op):
        if op & 0x100: raise Illegal(f'group 7 opcode {op:04X}')
        v = sext(op & 0xFF, 0) & 0xFFFFFFFF
        self.d[(op >> 9) & 7] = v
        x = self.sr & X; self.nz(v, 2); self.sr |= x

    # groups 8, C: or/divu/divs, and/mulu/muls/exg
    def _logic(self, op, fn):
        dn, size, mode, reg = (op >> 9) & 7, (op >> 6) & 3, (op >> 3) & 7, op & 7
        x = self.sr & X
        if op & 0x100:                                   # Dn op <ea> -> <ea>
            loc = self.ea(mode, reg, size)
            r = fn(self.get(loc, size), self.d[dn] & M[size])
            self.nz(r, size); self.sr |= x; self.put(loc, size, r)
        else:
            r = fn(self.get(self.ea(mode, reg, size), size), self.d[dn] & M[size])
            self.nz(r, size); self.sr |= x; self.put(('d', dn), size, r)

    def _g8(self, op):
        mode, reg, dn = (op >> 3) & 7, op & 7, (op >> 9) & 7
        if op & 0xF1C0 in (0x80C0, 0x81C0):              # divu, divs
            s = self.get(self.ea(mode, reg, 1), 1)
            d = self.d[dn]
            if s == 0: raise Illegal(f'division by zero at {self.pc:06X}')
            if op & 0x100:
                s, dd = sext(s, 1), sext(d, 2)
                q = abs(dd) // abs(s) * (1 if (dd < 0) == (s < 0) else -1)
                rem = dd - q * s
                ok = -0x8000 <= q <= 0x7FFF
            else:
                q, rem = d // s, d % s
                ok = q <= 0xFFFF
            x = self.sr & X
            self.sr &= ~(N | Z | V | C); self.sr |= x
            if not ok: self.sr |= V; return
            self.d[dn] = ((rem & 0xFFFF) << 16) | (q & 0xFFFF)
            if q & 0xFFFF == 0: self.sr |= Z
            if q & 0x8000: self.sr |= N
            return
        if op & 0xF1F0 == 0x8100: raise Illegal('sbcd')
        self._logic(op, lambda a, b: a | b)

    def _gC(self, op):
        mode, reg, dn = (op >> 3) & 7, op & 7, (op >> 9) & 7
        if op & 0xF1C0 in (0xC0C0, 0xC1C0):              # mulu, muls
            s = self.get(self.ea(mode, reg, 1), 1)
            d = self.d[dn] & 0xFFFF
            self.cycles += 2 * (bin(((s << 1) ^ s) & 0xFFFF).count('1') if op & 0x100 else bin(s).count('1'))
            r = (sext(s, 1) * sext(d, 1)) if op & 0x100 else s * d
            r &= 0xFFFFFFFF
            self.d[dn] = r
            x = self.sr & X; self.nz(r, 2); self.sr |= x; return
        if op & 0xF130 == 0xC100 and (op >> 6) & 3 != 3 and op & 0xF1F8 not in (0xC100, 0xC108):   # exg
            opm = (op >> 3) & 0x1F
            ry = op & 7
            if opm == 0x08: self.d[dn], self.d[ry] = self.d[ry], self.d[dn]
            elif opm == 0x09: self.a[dn], self.a[ry] = self.a[ry], self.a[dn]
            elif opm == 0x11: self.d[dn], self.a[ry] = self.a[ry], self.d[dn]
            else: raise Illegal(f'exg {op:04X}')
            return
        if op & 0xF1F0 == 0xC100: raise Illegal('abcd')
        self._logic(op, lambda a, b: a & b)

    # groups 9, D: sub/suba/subx, add/adda/addx
    def _arith(self, op, adding):
        dn, size, mode, reg = (op >> 9) & 7, (op >> 6) & 3, (op >> 3) & 7, op & 7
        if size == 3:                                    # suba/adda: .w (sign-extended) or .l, no flags
            sz = 2 if op & 0x100 else 1
            s = sext(self.get(self.ea(mode, reg, sz), sz), sz)
            self.a[dn] = (self.a[dn] + (s if adding else -s)) & 0xFFFFFFFF
            return
        if op & 0x130 == 0x100:                          # addx/subx
            x = self.flag(X)
            if op & 8:                                   # -(Ay),-(Ax)
                s = self.get(self.ea(4, reg, size), size); loc = self.ea(4, dn, size)
            else:
                s = self.d[reg] & M[size]; loc = ('d', dn)
            d = self.get(loc, size)
            r = self.add(s, d, size, x, keepz=True) if adding else self.sub(s, d, size, x, keepz=True)
            self.put(loc, size, r); return
        if op & 0x100:                                   # Dn op <ea> -> <ea>
            loc = self.ea(mode, reg, size); d = self.get(loc, size); s = self.d[dn] & M[size]
            self.put(loc, size, self.add(s, d, size) if adding else self.sub(s, d, size))
        else:
            s = self.get(self.ea(mode, reg, size), size); d = self.d[dn] & M[size]
            self.put(('d', dn), size, self.add(s, d, size) if adding else self.sub(s, d, size))

    def _g9(self, op): self._arith(op, False)
    def _gD(self, op): self._arith(op, True)

    # group B: cmp/cmpa/eor/cmpm
    def _gB(self, op):
        dn, size, mode, reg = (op >> 9) & 7, (op >> 6) & 3, (op >> 3) & 7, op & 7
        if size == 3:                                    # cmpa
            sz = 2 if op & 0x100 else 1
            s = sext(self.get(self.ea(mode, reg, sz), sz), sz) & 0xFFFFFFFF
            self.sub(s, self.a[dn], 2, cmp=True); return
        if op & 0x100:
            if mode == 1:                                # cmpm (Ay)+,(Ax)+
                s = self.get(self.ea(3, reg, size), size); d = self.get(self.ea(3, dn, size), size)
                self.sub(s, d, size, cmp=True); return
            loc = self.ea(mode, reg, size)               # eor Dn,<ea>
            r = self.get(loc, size) ^ (self.d[dn] & M[size])
            x = self.sr & X; self.nz(r, size); self.sr |= x; self.put(loc, size, r); return
        s = self.get(self.ea(mode, reg, size), size)
        self.sub(s, self.d[dn], size, cmp=True)

    # group E: shifts and rotates
    def _gE(self, op):
        size = (op >> 6) & 3
        if size == 3:                                    # memory, by one
            kind, left = (op >> 9) & 3, bool(op & 0x100)
            loc = self.ea((op >> 3) & 7, op & 7, 1)
            self.put(loc, 1, self._shift(kind, left, self.get(loc, 1), 1, 1))
            return
        kind, left, reg = (op >> 3) & 3, bool(op & 0x100), op & 7
        cnt = (op >> 9) & 7
        cnt = (self.d[cnt] & 63) if op & 0x20 else (cnt or 8)
        self.cycles += 2 * cnt
        self.put(('d', reg), size, self._shift(kind, left, self.d[reg] & M[size], cnt, size))

    def _shift(self, kind, left, v, cnt, size):
        m, msb, bits = M[size], MSB[size], 8 * NBYTES[size]
        x = self.flag(X)
        c, vflag = 0, 0
        if kind == 0:                                    # asl/asr
            for _ in range(cnt):
                if left:
                    c = 1 if v & msb else 0
                    nv = (v << 1) & m
                    if (nv & msb) != (v & msb): vflag = 1
                    v = nv
                else:
                    c = v & 1; v = (v >> 1) | (v & msb)
            if cnt: x = c
        elif kind == 1:                                  # lsl/lsr
            for _ in range(cnt):
                if left: c = 1 if v & msb else 0; v = (v << 1) & m
                else: c = v & 1; v >>= 1
            if cnt: x = c
        elif kind == 2:                                  # roxl/roxr
            for _ in range(cnt):
                if left: c = 1 if v & msb else 0; v = ((v << 1) | x) & m; x = c
                else: c = v & 1; v = (v >> 1) | (msb if x else 0); x = c
            c = x
        else:                                            # rol/ror
            for _ in range(cnt):
                if left: c = 1 if v & msb else 0; v = ((v << 1) | c) & m
                else: c = v & 1; v = (v >> 1) | (msb if c else 0)
        self.sr &= ~(X | N | Z | V | C)
        if x: self.sr |= X
        if c and (cnt or kind == 2): self.sr |= C
        if vflag: self.sr |= V
        if v == 0: self.sr |= Z
        if v & msb: self.sr |= N
        return v

    def _gA(self, op): raise Illegal(f'line A {op:04X}')
    def _gF(self, op): raise Illegal(f'line F {op:04X}')
