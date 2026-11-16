"""The running image's own SH-2 exception handlers, read from the exception vector table (16 Nov 2026).

1ST fills the vector table at 0x06000000 (VBR) at boot. Vector 4 (illegal instruction), 6 (illegal slot instruction),
9 (CPU address error) and 10 (DMA address error) point at the handler, or at a two-instruction trampoline
(mov.l @(d,PC),Rn / jmp @Rn, or a bra) that jumps to the real handler: the original disc's handlers sit at
0x0601056C / 0x06010610, a rebuilt 1ST's at other addresses (0x0600A6FC with the ADDRESS ERROR loop at 0x0600A722 in the
all-switches image). A fixed PC range is therefore image-dependent; this reads the image's own.

handler_ranges(read) -> [(lo, hi), ...]: each handler from its entry to its final `bra self` (0xAFFE) loop, plus 2.
read(addr, n) -> bytes reads the live RAM (a Host's .read, or a saved state through state_patch).
"""
import struct

VBR = 0x06000000
VECTORS = (4, 6, 9, 10)
DEFAULT = 0x0600094A        # the BIOS's default vector target (a dummy return), not a handler


def _follow(read, a, hops=4):
    """the real handler entry behind a trampoline (a mov.l @(d,PC),Rn + jmp @Rn pair, or a bra)"""
    for _ in range(hops):
        w = struct.unpack('>2H', read(a, 4))
        if w[0] >> 12 == 0xA and w[0] != 0xAFFE:                       # bra disp12 (delay slot follows)
            d = w[0] & 0xFFF
            if d & 0x800: d -= 0x1000
            a = a + 4 + 2 * d
        elif w[0] >> 12 == 0xD and (w[1] & 0xF0FF) == 0x402B and ((w[0] >> 8) & 0xF) == ((w[1] >> 8) & 0xF):
            lit = ((a + 4) & ~3) + 4 * (w[0] & 0xFF)
            a = struct.unpack('>I', read(lit, 4))[0]
        else:
            break
    return a


def handler_ranges(read, tail=0x80):
    out = []
    for v in VECTORS:
        t = struct.unpack('>I', read(VBR + 4 * v, 4))[0]
        if not (0x06004000 <= t < 0x06100000) or t == DEFAULT: continue
        e = _follow(read, t)
        if not (0x06004000 <= e < 0x06100000): continue
        body = read(e, tail)
        i = body.find(b'\xaf\xfe')
        while i >= 0 and i % 2: i = body.find(b'\xaf\xfe', i + 1)
        r = (e, e + (i + 2 if i >= 0 else tail))
        if (t, t + 8) not in out: out.append((t, t + 8))          # the trampoline itself
        if r not in out: out.append(r)
    return out
