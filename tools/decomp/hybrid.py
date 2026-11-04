"""Hybrid module build: decompiled C functions spliced into the original module at their own addresses.

    python -I tools/decomp/hybrid.py ORIGINAL.BIN BASE C_FILE OUT.BIN [--report OUT.txt] [--profile FILE] [--opt NAME]

ORIGINAL.BIN: the module from the player's disc (e.g. Work/S3/X015.BIN); BASE: its load address (MODULES.md).
Every function in C_FILE carries ORIG(0xADDR) (decomp/include/sf3.h): section ".orig.0xADDR". Each is linked at
ADDR when it fits the original function's slot: its code and literal pool, up to the next function (our
disassembler, tools/sh2/disasm.py, plus the C file's ORIG and ENTRY addresses); one that doesn't is linked in the
overflow area (OVL_BASE below, written to OUT.ovl) with a jump in its slot. The rest of the slot becomes nops;
every other byte stays original, so a module can be decompiled one function at a time and stays runnable. Code outside ORIG sections, data sections
and calls the C compiler makes to its own helpers (division, ...) are refused for now.
Compiler: sh2eb-elf-gcc 14.2 (Toolchain/sh-gcc-14.2.0), -Os -m2 -mb, freestanding (-Os: shared epilogues
like the original's, so functions fit their slots more often).
Build options (decomp/include/options.h): --profile FILE (decomp/profiles/<name>.txt, one name a line) and --opt NAME
(repeatable or comma-separated) compile with -DOPT_<NAME>=1; a name options.h doesn't define is refused. With none
on, the build is the Reference one (30 Oct 2026).
"""
import os, re, sys, struct, shutil, argparse, subprocess, tempfile, collections
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.join(HERE, '..', '..')
sys.path.insert(0, os.path.join(ROOT, 'tools', 'sh2'))
from disasm import Module

TC = r'P:\Projects\Modding - SF3 Project\Toolchain\sh-gcc-14.2.0\sh2eb-elf\bin'
CFLAGS = ['-Os', '-m2', '-mb', '-ffreestanding', '-fno-builtin', '-nostdlib', '-fomit-frame-pointer', '-fno-pic',
          '-fno-tree-loop-distribute-patterns', '-fno-ipa-icf', '-Wall', '-Wno-unused-function']
# -fno-ipa-icf: two identical functions (X013 0x06084410 / 0x06084A0C) each keep their own code, not a jump to the other


# Overflow area: a function GCC makes bigger than the original's slot is linked here instead, and its slot gets a
# jump. Cartridge RAM that neither the plain game (no cartridge use) nor SF3X uses (ENGINE_NOTES, cartridge map:
# free 0x026F4800-0x0270FFFF). The code goes to OUT.ovl ('OVL1', u32 address, bytes); emu/funcdiff.py and
# emu/lockstep.py load it with the hybrid and count it as part of the module. Each module has its own part of the
# area, so hybrids of several modules can run together (--ovl ADDR for one not listed).
OVL_BASE, OVL_END = 0x026F4800, 0x02710000
OVL_AREAS = {0x06080000: (0x026F4800, 0x026F6000),     # X013
             0x0602A000: (0x026F6000, 0x026F7000),     # X002
             0x0609D800: (0x026F7000, 0x026F7800),     # X015
             0x06070000: (0x026F7800, 0x026FA000),     # X012 (X022 shares the base: give it --ovl)
             0x06054500: (0x026FA000, 0x026FC000),     # X007 (X008 shares the base: give it --ovl)
             0x06068000: (0x026FC000, 0x026FD000),     # X011 (X021 shares the base: --ovl 026FF000, up to 0x02700000)
             0x06088000: (0x026FD000, 0x026FF000),     # X017 (X014, X018, X032, X035 share the base: give them --ovl)
             0x06078000: (0x02700000, 0x02702000),     # X026 (X023, X025, X027, X033, X044 share the base: --ovl)
             0x06036800: (0x02706800, 0x02708000),     # X003
             0x0603C900: (0x02709000, 0x0270C000),     # X005
             0x06043D00: (0x0270C000, 0x0270F000)}     # X006
# X014 (base 0x06088000, X017's): --ovl 02702000, 16,492 bytes to 0x0270606C
# X008 (base 0x06054500, X007's): --ovl 02708000
# X022 (base 0x06070000, X012's): --ovl 0270F000
# X031 (base 0x0604C800): --ovl 0270F900
# X033 (base 0x06078000, X026's): --ovl 02706100
# X032 (base 0x06088000, X017's): --ovl 025A1000, 2,168 bytes to 0x025A1878 (the 0x026F4800 area is full; this one is
#   free in SF3X's map too)
# X023 (base 0x06078000, X026's): --ovl 025A2000, 2,176 bytes to 0x025A2880
# X024 (base 0x0028C000): --ovl 025A3000, 1,936 bytes to 0x025A3790
# X025 (base 0x06078000, X026's): --ovl 025A4000, 120 bytes to 0x025A4078
# X027 (base 0x06078000, X026's): --ovl 025A5000, 2,276 bytes to 0x025A58E4
# X018 (base 0x06088000, X017's): --ovl 025A6000, 820 bytes to 0x025A6334
# X019 (base 0x060A0000): --ovl 025A7000, 96 bytes to 0x025A7060
# X035 (base 0x06088000, X017's): --ovl 025A8000, 336 bytes to 0x025A8150
# X001 (base 0x060F6000): --ovl 025A9000 (nothing overflows)
# X016 (base 0x06088000, X017's): --ovl 025AA000, 332 bytes to 0x025AA14C
# X048 (base 0x06048D00): --ovl 025AB000 (nothing overflows)
# X045 (base 0x060A0000, X019's): --ovl 025AC000, 200 bytes to 0x025AC0C8
# X044 (base 0x06078000, X026's): --ovl 025AD000, 3,268 bytes to 0x025ADCC4
# X046 (base 0x06040000): --ovl 025AE000, 164 bytes to 0x025AE0A4
# 1ST (base 0x06004000): --ovl 025B0000, 4,276 bytes to 0x025B10B4 (boot-path functions among them: a real build
#   needs this area loaded before 1ST runs them, or the functions in C; 1 Nov 2026)


# GCC's arithmetic-shift helpers (r4 shifted right in place, only T changed): 1ST holds the same ones (SHC's runtime,
# 0x06020DEE-0x06020E0C, n shar's then rts), so a C division by a constant links against them (X014 0x0608B274)
# (the ELF names carry SH's leading underscore)
# 16-23: n - 16 shar's, shlr16, exts.w; 24-30: n - 24 shar's, shlr16, shlr8, exts.b; 31: rotcl, subc (X008's map
# cells are z >> 23, 0x06020DDA, 29 Oct 2026)
LIBGCC = {'___ashiftrt_r4_1': 0x06020E0C, **{f'___ashiftrt_r4_{n}': 0x06020E0C - 2 * n for n in range(2, 16)},
          **{f'___ashiftrt_r4_{n}': 0x06020DE8 - 2 * (n - 16) for n in range(16, 24)},
          **{f'___ashiftrt_r4_{n}': 0x06020DD2 - 2 * (n - 24) for n in range(24, 31)}, '___ashiftrt_r4_31': 0x06020DC0}


def stub(at, target, keep_r0=False):
    """the jump in an overflowed function's slot: mov.l @(disp,pc),r0; jmp @r0; nop; the target at the next 4-aligned
    address (r0 is free at a function's entry; PR and the arguments pass on untouched). keep_r0 (KEEPR0() in the C):
    mov.l r0,@-r15; mov.l @(disp,pc),r0; jmp @r0; mov.l @r15+,r0, r0 back before the target runs"""
    if keep_r0:
        lit = (at + 8 + 3) & ~3
        code = struct.pack('>HHHH', 0x2F06, 0xD000 | (lit - (((at + 2) & ~3) + 4)) // 4, 0x402B, 0x60F6)
        return code + bytes.fromhex('0009') * ((lit - at - 8) // 2) + struct.pack('>I', target)
    lit = (at + 6 + 3) & ~3
    code = struct.pack('>HHH', 0xD000 | (lit - ((at & ~3) + 4)) // 4, 0x402B, 0x0009)
    return code + bytes.fromhex('0009') * ((lit - at - 6) // 2) + struct.pack('>I', target)


def tool(name):
    return os.path.join(TC, 'sh2eb-elf-' + name + ('.exe' if os.name == 'nt' else ''))


def run(cmd):
    env = dict(os.environ, TMP=tempfile.gettempdir(), TEMP=tempfile.gettempdir(),     # as patches/sf3x/make_code.ps1
               PATH=os.pathsep.join([TC, os.path.join(TC, '..', '..', 'msys2', 'usr', 'bin'), os.environ.get('PATH', '')]))
    r = subprocess.run(cmd, capture_output=True, text=True, env=env)
    if r.returncode: sys.exit(f'{os.path.basename(cmd[0])} failed:\n{r.stdout}{r.stderr}')
    return r.stdout


def slots(data, base, extra=(), middle=()):
    """{function start: slot end}: code and literal pool, never past the next function's start. `extra`: starts the
    C declares (ORIG, ENTRY) that the disassembler didn't find (reached only through a register, no prologue); such
    a function is traced from its start the same way, and it bounds the function before it. (Running its slot to the
    next start instead nop-filled X013's tables after its last function, 0x060869CC, 27 Oct 2026.)"""
    m = Module(data, base); found = m.find_functions()
    starts = sorted((set(found) - set(middle)) | set(extra)) + [base + len(data)]   # middle: MIDDLE() in the C
    out = {}
    for a, nxt in zip(starts, starts[1:]):
        f = m.funcs.get(a)
        if not f:
            if a not in extra: continue
            code, lits, _ = m.walk(a)
            f = dict(code=code, lits=lits)
        end = max([pc + 2 for pc in f['code']] + [l + s for l, s in f['lits'].items()])
        out[a] = min((end + 3) & ~3, nxt)
    return out


def options(profile=None, names=()):
    """the -DOPT_<NAME>=1 flags for a build profile's names and more (decomp/include/options.h defines each)"""
    known = set(re.findall(r'^#ifndef OPT_(\w+)', open(os.path.join(ROOT, 'decomp', 'include', 'options.h'),
                                                       encoding='utf-8').read(), re.M))
    want = [n for n in names if n]
    if profile:
        want += [l.split('#')[0].strip() for l in open(profile, encoding='utf-8')]
    want = [n for n in want if n]
    bad = [n for n in want if n not in known]
    if bad: sys.exit(f'unknown build options {bad} (decomp/include/options.h: {sorted(known)})')
    return [f'-DOPT_{n}=1' for n in dict.fromkeys(want)]


def build(original, base, c_file, out, report=None, ovl_base=None, opts=(), syms=None, includes=()):
    """syms: {name: address} for symbols the C declares extern (tools/decomp/scenes.py: a scene file's variables,
    which sit at other addresses in each file); includes: more header folders"""
    # the object, script and section files go to a temporary folder, removed afterwards (until 4 Nov 2026 every
    # build left its folder in %TEMP%: about 7,300 of them filled drive C:)
    work = tempfile.mkdtemp(prefix='hybrid_')
    try:
        _build(work, original, base, c_file, out, report, ovl_base, opts, syms, includes)
    finally:
        shutil.rmtree(work, ignore_errors=True)


def _build(work, original, base, c_file, out, report, ovl_base, opts, syms, includes):
    data = bytearray(open(original, 'rb').read())
    obj = os.path.join(work, 'c.o')
    run([tool('gcc'), *CFLAGS, *opts, '-I', os.path.join(ROOT, 'decomp', 'include'), *[x for d in includes for x in ('-I', d)],
         '-c', c_file, '-o', obj])
    heads = run([tool('objdump'), '-h', obj])
    secs = re.findall(r'^\s*\d+\s+(\S+)\s+([0-9a-f]+)\s', heads, re.M)
    orig = [(n, int(sz, 16)) for n, sz in secs if n.startswith('.orig.')]
    stray = [n for n, sz in secs if int(sz, 16) and n in ('.text', '.data', '.rodata', '.bss') or n.startswith('.rodata.')]
    if stray: sys.exit(f'{c_file}: code or data outside ORIG() sections: {stray}')
    src = open(c_file, encoding='utf-8').read()
    entries = [int(x, 16) for x in re.findall(r'^\s*ENTRY\((0x[0-9A-Fa-f]+)\)', src, re.M)]
    middle = [int(x, 16) for x in re.findall(r'^\s*MIDDLE\((0x[0-9A-Fa-f]+)\)', src, re.M)]
    keep_r0 = {int(x, 16) for x in re.findall(r'^\s*KEEPR0\((0x[0-9A-Fa-f]+)\)', src, re.M)}
    sl = slots(bytes(data), base, [int(n.split('.')[2], 16) for n, _ in orig] + entries, middle)
    for k in [int(x, 16) for x in re.findall(r'^\s*KEEP\((0x[0-9A-Fa-f]+)\)', src, re.M)]:   # KEEP(): a slot ends
        for a in sl:                                                                           # at the kept word
            if a <= k < sl[a]: sl[a] = k
    lo_, hi_ = (ovl_base, OVL_END) if ovl_base else OVL_AREAS.get(base, (0x02700000, OVL_END))
    lds, ovl, nxt = [f'PROVIDE({k} = 0x{v:08X});' for k, v in {**LIBGCC, **(syms or {})}.items()] + ['SECTIONS {'], {}, lo_
    for n, sz in orig:
        a = int(n.split('.')[2], 16)
        if a not in sl: sys.exit(f'{n}: no original function starts at {a:08X}')
        # doesn't fit, or a slot at 2 mod 4 (X014's SGL-style helpers): GCC's sections are 4-aligned (the literal
        # pools), so ld would start it 2 bytes late; linked in the overflow area, a jump in its slot
        if sz > sl[a] - a or a % 4:
            ovl[a] = nxt; nxt = (nxt + sz + 3) & ~3
        lds.append(f'  {n} 0x{ovl.get(a, a):08X} : {{ *({n}) }}')
    if nxt > hi_: sys.exit(f'overflow area full: {nxt - lo_} bytes')
    lds += ['  /DISCARD/ : { *(.comment) *(.note*) *(.eh_frame*) }', '}']
    ld = os.path.join(work, 'c.ld'); open(ld, 'w').write('\n'.join(lds) + '\n')
    elf = os.path.join(work, 'c.elf')
    run([tool('ld'), '-EB', '-q', '-T', ld, '-o', elf, obj])       # -q: relocations kept, for the rewrite below
    # an overflowed function's address taken in C (a task, a callback, a table) would be its overflow address, where
    # the original has its slot (which now jumps there): code that compares such pointers (a task list searched by
    # function) would miss. So every 32-bit relocation naming the function is pointed at its slot (calls then pass
    # through the slot's jump). 4 Nov 2026: X1BTL303 0x06060074 registered task 0x06060154 as 0x025C0000.
    fix = collections.defaultdict(list)                  # section -> [(offset, slot)]
    if ovl:
        at_ovl = {v: k for k, v in ovl.items()}
        names = {}
        for m in re.finditer(r'^([0-9a-f]{8})\s.{6}F\s+\S+\s+[0-9a-f]+\s+(\S+)$', run([tool('objdump'), '-t', elf]), re.M):
            if int(m.group(1), 16) in at_ovl: names[m.group(2)] = at_ovl[int(m.group(1), 16)]
        sec = None
        for ln in run([tool('objdump'), '-r', elf]).splitlines():
            m = re.match(r'RELOCATION RECORDS FOR \[(.+)\]:', ln)
            if m: sec = m.group(1); continue
            m = re.match(r'([0-9a-f]{8})\s+R_SH_DIR32\s+(\S+)$', ln)
            if m and m.group(2) in names: fix[sec].append((int(m.group(1), 16), names[m.group(2)]))
    lines, blob = [], bytearray(nxt - lo_)
    for n, sz in orig:
        a = int(n.split('.')[2], 16); room = sl[a] - a
        b = os.path.join(work, n.strip('.') + '.bin')
        run([tool('objcopy'), '-O', 'binary', '-j', n, elf, b])
        code = bytearray(open(b, 'rb').read())
        for off, slot in fix.get(n, ()):
            if struct.unpack_from('>I', code, off)[0] == ovl[slot]: struct.pack_into('>I', code, off, slot)
        code = bytes(code)
        o, put, note = a - base, code, ''
        if a in ovl:
            blob[ovl[a] - lo_:ovl[a] - lo_ + len(code)] = code
            put, note = stub(a, ovl[a], a in keep_r0), f'  -> overflow {ovl[a]:08X}'
            if len(put) > room: sys.exit(f'{n}: the slot ({room} bytes) has no room for the jump')
        data[o:o + room] = put + bytes.fromhex('0009') * ((room - len(put)) // 2) + b'\0' * ((room - len(put)) % 2)
        lines.append(f'{a:08X}  slot {room:5d}  C {len(code):5d}  {n}{note}')
    open(out, 'wb').write(data)
    if ovl: open(out + '.ovl', 'wb').write(b'OVL1' + struct.pack('>I', lo_) + bytes(blob))
    elif os.path.exists(out + '.ovl'): os.remove(out + '.ovl')
    rep = [f'{os.path.basename(c_file)} -> {out}: {len(orig)} functions replaced'
           + (f', {len(ovl)} in the overflow area ({len(blob)} bytes at {lo_:08X}, {out}.ovl)' if ovl else '')] + lines
    if report: open(report, 'w', encoding='utf-8', newline='\n').write('\n'.join(rep) + '\n')
    print('\n'.join(rep))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('original'); ap.add_argument('base', type=lambda v: int(v, 16)); ap.add_argument('c_file')
    ap.add_argument('out'); ap.add_argument('--report')
    ap.add_argument('--ovl', type=lambda v: int(v, 16), help='the overflow area of a module not in OVL_AREAS')
    ap.add_argument('--profile', help='a build profile: decomp/profiles/<name>.txt, the options it turns on')
    ap.add_argument('--opt', action='append', default=[], help='a build option to turn on (NAME[,NAME...])')
    a = ap.parse_args()
    build(a.original, a.base, a.c_file, a.out, a.report, a.ovl,
          options(a.profile, [n.strip() for o in a.opt for n in o.split(',')]))


if __name__ == '__main__':
    main()
