"""What ld's SH relaxation may do to a relinked module's object (23 Nov 2026; relink_modules.py RELAX), in place:

    python -I tools/decomp/sh_noalign.py OBJECT.o

With relaxation (`-mrelax`, `ld --relax`) the SH linker does two things: the call relaxation we want (a call
`mov.l @(d,pc),rN; jsr @rN` to `bsr` where it reaches, the `mov.l` and the pool word deleted: R_SH_USES / R_SH_COUNT), and,
for an object that isn't SH-4 and has R_SH_CODE relocations, `sh_elf_align_loads`, which swaps neighbouring instructions
it judges independent so that loads and stores fall on 4-byte boundaries (bfd elf32-sh.c / coff-sh.c
`_bfd_sh_align_load_span`). Two problems, both found by base_lockstep's state 4 (X005 and X012 relaxed: the game ran
into an illegal instruction within 16-55 frames):
- the load alignment reorders the compiler's instructions in hundreds of places. It runs only when the object has
  R_SH_CODE relocations (with R_SH_DATA and R_SH_LABEL the assembler's marks for that pass alone): those three become
  R_SH_NONE (noalign);
- GCC's switch tables (`mova`, `mov.b`/`mov.w @(r0,rN)`, `braf`) hold the distances from the table to each case as
  numbers the assembler has already worked out (no R_SH_SWITCH relocations in these objects), so a call relaxed between
  the table and a case moves the case and the jump lands two bytes off. A section with a `braf` keeps its calls as they
  are: its R_SH_USES become R_SH_NONE (no_relax_in_switches), so ld deletes nothing in it.
relax_safe() does both.
"""
import struct, sys

R_SH_NONE, R_SH_USES, R_SH_CODE, R_SH_DATA, R_SH_LABEL = 0, 27, 30, 31, 32
SHT_PROGBITS, SHT_RELA, SHT_REL = 1, 4, 9


def _sections(b):
    shoff, = struct.unpack_from('>I', b, 0x20)
    shentsize, shnum, shstrndx = struct.unpack_from('>HHH', b, 0x2E)
    sh = [struct.unpack_from('>IIIIIIIIII', b, shoff + k * shentsize) + (shoff + k * shentsize,) for k in range(shnum)]
    st = sh[shstrndx]
    name = lambda s: bytes(b[st[4] + s[0]:b.index(b'\0', st[4] + s[0])]).decode()
    return sh, name


def _rewrite(b, pick):
    """sets to R_SH_NONE every relocation pick(target section, type) chooses; returns how many"""
    sh, name = _sections(b)
    n = 0
    for s in sh:
        if s[1] not in (SHT_RELA, SHT_REL): continue
        tgt = sh[s[7]]
        for r in range(s[4], s[4] + s[5], s[9]):
            info, = struct.unpack_from('>I', b, r + 4)
            if pick(tgt, name, info & 0xFF):
                struct.pack_into('>I', b, r + 4, (info & ~0xFF) | R_SH_NONE); n += 1
    return n


def has_switch(b, s):
    """the code section s holds a braf (0000 nnnn 0010 0011): a switch table's jump"""
    data = b[s[4]:s[4] + s[5]]
    return any((data[i] & 0xF0) == 0 and data[i + 1] == 0x23 for i in range(0, len(data) - 1, 2))


def relax_safe(path):
    """noalign and no_relax_in_switches on the object at PATH; returns (relocations neutralised, sections kept
    unrelaxed for their switch tables)"""
    b = bytearray(open(path, 'rb').read())
    if b[:4] != b'\x7fELF' or b[4] != 1 or b[5] != 2: raise SystemExit(f'{path}: not a 32-bit big-endian ELF')
    sw = set()
    n = _rewrite(b, lambda t, name, ty: ty in (R_SH_CODE, R_SH_DATA, R_SH_LABEL))
    def uses_in_switch(t, name, ty):
        if ty != R_SH_USES or t[1] != SHT_PROGBITS or not has_switch(b, t): return False
        sw.add(name(t)); return True
    n += _rewrite(b, uses_in_switch)
    open(path, 'wb').write(b)
    return n, sorted(sw)


def noalign(path):
    """(the name before 23 Nov 2026's switch-table rule) relax_safe"""
    return relax_safe(path)


if __name__ == '__main__':
    n, sw = relax_safe(sys.argv[1])
    print(n, 'relocations made R_SH_NONE;', len(sw), 'sections keep their calls (switch tables):', ' '.join(sw))
