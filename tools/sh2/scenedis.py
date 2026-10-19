"""Disassemble a scene file (X1*.BIN, loaded at 0x0605E000) with engine calls named from
docs/SCENE_API.md.

    python -I scenedis.py SCENE.BIN [START END]    (hex addresses; default: the whole file's code)

Header slots are listed first (stub targets and data pointers). Calls through 32-bit literals to an
export stub (module base + 12 * slot) are annotated "X022.19 say". X012 and X022 share 0x06070000:
both names are shown.
"""
import os, re, struct, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import disasm

B = 0x0605E000
BASES = {'X002': 0x0602A000, 'X003': 0x06036800, 'X005': 0x0603C900, 'X006': 0x06043D00, 'X008': 0x06054500,
         'X022': 0x06070000, 'X012': 0x06070000, 'X033': 0x06078000, 'X024': 0x0028C000}
SECTION = re.compile(r'#+\s+(X0\d\d|1ST)\b')
SLOT_ROW = re.compile(r'\|\s*\**(\d+)[^|]*\|\s*(?:0x)?([0-9A-Fa-f]{6,8})[^|]*\|\s*([^|]+?)\s*\|')
ADDR_ROW = re.compile(r'\|\s*(?:0x)?(060[0-9A-Fa-f]{5})\s*\|\s*([^|]+?)\s*\|')


def api_names():
    """{(module, slot): name} and {address: name} from SCENE_API.md's tables."""
    doc = open(os.path.join(HERE, '..', '..', 'docs', 'SCENE_API.md'), encoding='utf-8').read()
    names, direct, mod = {}, {}, None
    for line in doc.splitlines():
        m = SECTION.match(line)
        if m: mod = m.group(1); continue
        if mod == '1ST':                         # | address | calls | name | ...: the name, not the count
            cells = [c.strip().strip('*` ') for c in line.split('|')[1:-1]]
            if len(cells) >= 3 and re.fullmatch(r'(?:0x)?060[0-9A-Fa-f]{5}', cells[0]):
                nm = cells[2] if re.fullmatch(r'\d*', cells[1]) else cells[1]
                if nm: direct[int(cells[0], 16)] = nm
            continue
        m = SLOT_ROW.match(line)
        if m and mod: names.setdefault((mod, int(m.group(1))), m.group(3).strip('` '))
    return names, direct


def label(v, names, direct):
    if v in direct: return '1ST ' + direct[v]
    out = []
    for mod, base in BASES.items():
        if base <= v < base + 12 * 128 and (v - base) % 12 == 0:
            k = (v - base) // 12; n = names.get((mod, k))
            if n or mod in ('X022', 'X002', 'X003', 'X005'): out.append(f'{mod}.{k} {n or "?"}')
    return ' / '.join(out)


def main():
    d = open(sys.argv[1], 'rb').read()
    names, direct = api_names()
    print('header:')
    k = 0
    while 12 * k + 12 <= len(d):
        w = struct.unpack_from('>III', d, 12 * k)
        if w[0] == 0xD001402B: print(f'  {k:2d} +{12 * k:03X} code {w[2]:08X}')
        elif B <= w[0] < B + len(d): print(f'  {k:2d} +{12 * k:03X} data {w[0]:08X}')
        else: break
        k += 1
    start = int(sys.argv[2], 16) if len(sys.argv) > 2 else B + 12 * k
    end = int(sys.argv[3], 16) if len(sys.argv) > 3 else B + len(d)
    pc = start
    while pc < end:
        w = struct.unpack_from('>H', d, pc - B)[0]
        ins = disasm.decode(w, pc)
        extra = ''
        if ins.lit is not None and ins.litsize == 4 and ins.lit + 4 <= B + len(d):
            v = struct.unpack_from('>I', d, ins.lit - B)[0]
            extra = f'   ; ={v:08X} {label(v, names, direct)}'
        elif ins.lit is not None and ins.litsize == 2 and ins.lit + 2 <= B + len(d):
            extra = f'   ; ={struct.unpack_from(">H", d, ins.lit - B)[0]:04X}'
        elif ins.target is not None:
            extra = f'   ; -> {ins.target:08X}'
        print(f'{pc:08X}  {w:04X}  {ins}{extra}')
        pc += 2


if __name__ == '__main__':
    main()
