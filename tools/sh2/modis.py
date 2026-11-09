"""Disassemble part of any module, with the literal-pool values each load reads (9 Nov 2026, for 1ST's libraries).

    python -I tools/sh2/modis.py MODULE.BIN BASE START END     (hex; e.g. Work/S3/1ST.BIN 06004000 06019D84 06019DD4)

One line an instruction: address, opcode word, the instruction, and "; value" for a pc-relative load of a word or
long inside the file.
"""
import os, sys, struct
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from disasm import decode


def main():
    if len(sys.argv) != 5: sys.exit(__doc__)
    d = open(sys.argv[1], 'rb').read()
    base, start, end = (int(x, 16) for x in sys.argv[2:5])
    for a in range(start & ~1, min(end, base + len(d)), 2):
        w = struct.unpack_from('>H', d, a - base)[0]
        i = decode(w, a)
        lit = ''
        if i.lit and base <= i.lit and i.lit + (i.litsize or 4) <= base + len(d):
            lit = ' ; %X' % struct.unpack_from('>I' if i.litsize == 4 else '>H', d, i.lit - base)[0]
        print('%08X %04X %s%s' % (a, w, i, lit))


if __name__ == '__main__':
    main()
