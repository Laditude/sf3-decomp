"""The 68000 sound driver's computed jumps, decoded from a Ghidra listing (tools/ghidra/DriverListing.java) and the
driver image, as references for the next Ghidra pass (tools/ghidra/DriverSetup.java reads them). 10 Nov 2026.

    python -I tools/drv68k/jumptables.py IMAGE LISTING OUT_REFS [--old OLD_REFS]

The driver is hand-written assembly and reaches about half its code through three kinds of table the analysis
doesn't follow:
  inline   jmp/jsr (base,PC,Dn): the table is code, an instruction (bra, rts, or a short pair) every 2 or 4 bytes;
           the stride is the index register doubled once or twice just before, the count its andi mask or cmpi bound
  absolute movea.w (base,PC,Dn),An; jmp/jsr (An): a table of 16-bit addresses
  relative move.w (base,PC,Dn),Dm; jmp (base,PC,Dm): a table of 16-bit offsets from base
A count not found from the code is bounded by the table running into the first address it names.
OUT_REFS: one line per reference, "FROM TO jump|call" (hex). Prints the sites and how many references are new.
"""
import re, sys, struct, argparse

INS = re.compile(r'^([0-9A-F]{8})  ([0-9A-F]+)\s+(.*)$')


def load_listing(path):
    rows = []
    for ln in open(path, encoding='utf-8'):
        m = INS.match(ln.rstrip('\n'))
        if m and not m.group(3).startswith(('ushort', 'undefined', 'ddw', 'dw ', 'db ')):
            rows.append((int(m.group(1), 16), bytes.fromhex(m.group(2)), m.group(3)))
    return rows


def count_from(prev, reg):
    """the entries an index register can select: from an andi.w #mask or a cmpi.w #n (with a bcc after it) on
    the register in the instructions before the jump (None: not found)"""
    for a, b, t in reversed(prev):
        m = re.match(r'andi\.[wl] #0x([0-9a-f]+),' + reg, t)
        if m: return int(m.group(1), 16) + 1
        m = re.match(r'cmpi\.[wl] #0x([0-9a-f]+),' + reg, t)
        if m: return int(m.group(1), 16)
    return None


def stride_from(prev, reg):
    """how many times the index was doubled right before the jump (add.w Dn,Dn / lsl.w #k,Dn): bytes per entry"""
    s = 1
    for a, b, t in reversed(prev):
        if re.match(rf'add\.[wl] {reg},{reg}$', t): s *= 2; continue
        m = re.match(rf'lsl\.[wl] #0x([0-9a-f]+),{reg}$', t)
        if m: s <<= int(m.group(1), 16); continue
        if reg[:2] in t: break                 # anything else touching the register ends the doubling
    return s


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('image'); ap.add_argument('listing'); ap.add_argument('out')
    ap.add_argument('--old')
    a = ap.parse_args()
    img = open(a.image, 'rb').read()
    rows = load_listing(a.listing)
    code_end = len(img)
    w16 = lambda x: struct.unpack_from('>H', img, x)[0]
    refs = set()
    for i, (addr, b, t) in enumerate(rows):
        prev = rows[max(0, i - 10):i]
        m = re.match(r'(jmp|jsr) \(0x([0-9a-f]+),PC,(D\d)w\*0x1\)', t)
        if m:
            kind = 'call' if m.group(1) == 'jsr' else 'jump'
            base, reg = int(m.group(2), 16), m.group(3)
            # relative: the register was just loaded from a word table at the same base
            if prev and re.match(rf'move\.w \(0x{base:x},PC,D\dw\*0x1\),{reg}w$', prev[-1][2]):
                ireg = re.search(r',PC,(D\d)w', prev[-1][2]).group(1)
                n = count_from(prev[:-1], ireg + 'w')
                tg, k = [], 0
                while True:
                    off = w16(base + 2 * k)
                    x = base + (off - 0x10000 if off & 0x8000 else off)
                    if not (0x1000 <= x < code_end) or x & 1: break
                    tg.append(x); k += 1
                    if n and k >= n: break
                    if base + 2 * k >= min([y for y in tg if y > base] or [code_end]): break
                print(f'{addr:08X} relative table {base:05X}: {len(tg)} entries' + (f' (count {n})' if n else ''))
                refs |= {(addr, x, kind) for x in tg}
                continue
            stride = stride_from(prev, reg + 'w')
            n = count_from(prev, reg + 'w')
            tg = []
            if stride in (2, 4):
                k = 0
                while True:
                    x = base + stride * k
                    if n is not None and k >= n: break
                    if n is None and (x >= code_end or w16(x) >> 8 not in (0x60, 0x4E)): break
                    tg.append(x); k += 1
            print(f'{addr:08X} inline table {base:05X}: stride {stride}, {len(tg)} entries' + (f' (count {n})' if n else ''))
            refs |= {(addr, x, kind) for x in tg}
            continue
        m = re.match(r'movea\.w \(0x([0-9a-f]+),PC,(D\d)w\*0x1\),(A\d)$', t)
        if m and i + 1 < len(rows) and re.match(rf'(jmp|jsr) \({m.group(3)}\)$', rows[i + 1][2]):
            base, reg = int(m.group(1), 16), m.group(2)
            n = count_from(prev, reg + 'w')
            kind = 'call' if rows[i + 1][2].startswith('jsr') else 'jump'
            tg, k = [], 0
            while True:
                x = w16(base + 2 * k)
                if not (0x1000 <= x < code_end) or x & 1: break
                tg.append(x); k += 1
                if n and k >= n: break
                if base + 2 * k >= min([y for y in tg if y > base] or [code_end]): break
            print(f'{rows[i + 1][0]:08X} absolute table {base:05X}: {len(tg)} entries' + (f' (count {n})' if n else ''))
            refs |= {(rows[i + 1][0], x, kind) for x in tg}
    old = set()
    if a.old:
        for ln in open(a.old):
            f, to, k = ln.split(); old.add((int(f, 16), int(to, 16), k))
    allrefs = sorted(refs | old)
    with open(a.out, 'w', newline='\n') as w:
        for f, to, k in allrefs: w.write(f'{f:08X} {to:08X} {k}\n')
    print(f'{len(allrefs)} references ({len(set(allrefs) - old)} new), {len({to for f, to, k in allrefs})} targets -> {a.out}')


if __name__ == '__main__':
    main()
