"""The S1/S2 scene code's reads of the map header's light vector, in original code a packed build keeps (wtr1, 10 Dec 2026).

S1's and S2's scene code names header offsets of the 22-word S2 layout; every ported map has S3's 24-word header (tools/port/mpd.py:
two words inserted after word 16), so the light vector {x, y, z} is at +0x4C/+0x4E/+0x50, not +0x44/+0x46/+0x48 (decomp/include/
map_header.h). The scene C names the new offsets (MAPHDR_S12). A packed scene file keeps the ORIGINAL bytes of a function whose C
doesn't fit its slot ("kept original (no place)"); relinked files have no original code at these sites. This patches the original
reads of such a file: in the code that loads the scene's header pointer (the variable the scene's init stores `*(u32 *)0x00290000`
in), a register holding that pointer plus a displacement, `add #70,r1` then `mov.w @r1,r5`, becomes `add #78,r1`.

    patch(data) -> (bytes, [(address, old offset)], [unpatched reads])

Only `add #imm,Rn` with the pointer's register give the original offsets (SH-2's `mov.w @(disp,Rm)` reaches 30 bytes); a read of the
old offsets in another form is returned in `unpatched` for the caller to report. Reads at +0x4C and up are what the C compiles to
now and are not touched. Idempotent. Loaded at 0x0605E000 (scene files)."""
import os, re, struct, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', 'sh2'))
import disasm

BASE = 0x0605E000
OLD = (0x44, 0x46, 0x48)                 # the light vector's S2-layout offsets: S3-layout +8
SHIFT = 8
_REG = re.compile(r'r(\d+)')


def _lit(d, x):
    """(register, value) of a `mov.l @(pc),Rn` literal, else None"""
    if x.lit and x.litsize == 4 and x.mn == 'mov.l':
        m = re.match(r'@\(0x([0-9A-F]+)\),r(\d+)', x.ops)
        if m:
            o = int(m.group(1), 16) - BASE
            if 0 <= o <= len(d) - 4: return int(m.group(2)), struct.unpack_from('>I', d, o)[0]
    return None


def header_vars(d, I):
    """the addresses the scene's init stores the map header pointer in: 0x00290000 (the map file's base), dereferenced twice"""
    out = set()
    for i in range(len(I)):
        lv = _lit(d, I[i])
        if not (lv and lv[1] == 0x00290000): continue
        taint = {lv[0]}
        for j in range(i + 1, min(len(I), i + 20)):
            x = I[j]
            if x.mn != 'mov.l': continue
            m = re.fullmatch(r'@r(\d+),r(\d+)', x.ops)
            if m and int(m.group(1)) in taint: taint.add(int(m.group(2)))
            m = re.fullmatch(r'r(\d+),@r(\d+)', x.ops)
            if m and int(m.group(1)) in taint and j > i + 2:
                for k in range(j - 1, max(0, j - 30), -1):
                    l2 = _lit(d, I[k])
                    if l2 and l2[0] == int(m.group(2)):
                        if BASE <= l2[1] < 0x06080000: out.add(l2[1])
                        break
                break
    return out


def find(d):
    """([(file offset of an `add #imm` word, imm)], [address of a read of the old offsets in another form])"""
    I = [disasm.decode(struct.unpack_from('>H', d, o)[0], BASE + o) for o in range(0, len(d) - 1, 2)]
    V = header_vars(d, I)
    adds, other = set(), set()
    for i in range(len(I)):
        lv = _lit(d, I[i])
        if not (lv and lv[1] in V): continue
        for j in range(i + 1, min(len(I), i + 8)):
            m = re.fullmatch(r'@r(\d+),r(\d+)', I[j].ops) if I[j].mn == 'mov.l' else None
            if not (m and int(m.group(1)) == lv[0]): continue
            t, c, made = {int(m.group(2)): 0}, {}, set()   # register -> offset from the header pointer / constant; registers a patched add made
            for k in range(j + 1, min(len(I), j + 160)):
                y = I[k]; mn, ops = y.mn, y.ops
                if mn.startswith('mov.'):
                    for pat, add in ((r'@\((\d+),r(\d+)\)', None), (r'@\(r0,r(\d+)\)', 'r0')):
                        mm = re.search(pat, ops)
                        if not mm: continue
                        if add: reg, off = int(mm.group(1)), c.get(0)
                        else: reg, off = int(mm.group(2)), int(mm.group(1))
                        if reg in t and reg not in made and off is not None and t[reg] + off in OLD: other.add(BASE + 2 * k)
                    mm = re.search(r'@r(\d+)\+?(,|$)', ops)
                    if (mm and '@(' not in ops and int(mm.group(1)) in t and int(mm.group(1)) not in made
                            and t[int(mm.group(1))] in OLD): other.add(BASE + 2 * k)
                mm = re.fullmatch(r'#(-?\d+),r(\d+)', ops)
                if mn == 'add' and mm:
                    r = int(mm.group(2))
                    if r in t:
                        t[r] += int(mm.group(1))
                        if t[r] in OLD and int(mm.group(1)) in OLD: adds.add((2 * k, int(mm.group(1)))); made.add(r)
                        elif t[r] in OLD: other.add(BASE + 2 * k)
                    if r in c: c[r] += int(mm.group(1))
                elif mn == 'add' and ',' in ops and len(_REG.findall(ops)) == 2:
                    a, b = [int(v) for v in _REG.findall(ops)]
                    if b in t and a in c: t[b] += c[a]
                    elif a in t and b in c: t[b] = t[a] + c[b]
                    else: t.pop(b, None)
                    c.pop(b, None)
                elif mn == 'mov' and mm:
                    r = int(mm.group(2)); c[r] = int(mm.group(1)); t.pop(r, None)
                elif mn == 'mov' and re.fullmatch(r'r(\d+),r(\d+)', ops):
                    a, b = [int(v) for v in _REG.findall(ops)]
                    if a in t: t[b] = t[a]
                    else: t.pop(b, None)
                    if a in made: made.add(b)
                    else: made.discard(b)
                    if a in c: c[b] = c[a]
                    else: c.pop(b, None)
                else:
                    mm = re.search(r',r(\d+)$', ops)
                    if mm and not mn.startswith(('cmp', 'tst')):
                        t.pop(int(mm.group(1)), None); c.pop(int(mm.group(1)), None); made.discard(int(mm.group(1)))
                if mn == 'rts': break
    return sorted(adds), sorted(other)


def patch(d):
    """-> (the file's bytes with the old reads moved by +8, [(address, old offset)], [addresses of old-offset reads not patched])"""
    adds, other = find(d)
    out = bytearray(d); done = []
    for o, imm in adds:
        w = struct.unpack_from('>H', out, o)[0]
        assert w >> 12 == 7 and (w & 0xFF) == imm & 0xFF, (hex(BASE + o), hex(w))
        out[o + 1] = (imm + SHIFT) & 0xFF
        done.append((BASE + o, imm))
    return bytes(out), done, [a for a in other if (a - BASE) not in {o for o, _ in adds}]


if __name__ == '__main__':
    tot = 0
    for p in sys.argv[1:]:
        d = open(p, 'rb').read()
        o, done, other = patch(d)
        tot += len(done)
        print(os.path.basename(p), len(done), 'patched', ' '.join('%08X:%#x' % x for x in done), 'unpatched:', [hex(a) for a in other])
    print('total', tot)
