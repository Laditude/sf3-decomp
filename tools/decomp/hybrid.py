"""Hybrid module build: decompiled C functions spliced into the original module at their own addresses.

    python -I tools/decomp/hybrid.py ORIGINAL.BIN BASE C_FILE OUT.BIN [--report OUT.txt]

ORIGINAL.BIN: the module from the player's disc (e.g. Work/S3/X015.BIN); BASE: its load address (MODULES.md).
Every function in C_FILE carries ORIG(0xADDR) (decomp/include/sf3.h): section ".orig.0xADDR". Each is linked at
ADDR and must fit the original function's slot: its code and literal pool, up to the next function (our
disassembler, tools/sh2/disasm.py). The rest of the slot becomes nops; every other byte stays original, so a
module can be decompiled one function at a time and stays runnable. Code outside ORIG sections, data sections
and calls the C compiler makes to its own helpers (division, ...) are refused for now.
Compiler: sh2eb-elf-gcc 14.2 (Toolchain/sh-gcc-14.2.0), -Os -m2 -mb, freestanding (-Os: shared epilogues
like the original's, so functions fit their slots more often).
"""
import os, re, sys, struct, argparse, subprocess, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.join(HERE, '..', '..')
sys.path.insert(0, os.path.join(ROOT, 'tools', 'sh2'))
from disasm import Module

TC = r'P:\Projects\Modding - SF3 Project\Toolchain\sh-gcc-14.2.0\sh2eb-elf\bin'
CFLAGS = ['-Os', '-m2', '-mb', '-ffreestanding', '-fno-builtin', '-nostdlib', '-fomit-frame-pointer', '-fno-pic',
          '-fno-tree-loop-distribute-patterns', '-Wall', '-Wno-unused-function']


def tool(name):
    return os.path.join(TC, 'sh2eb-elf-' + name + ('.exe' if os.name == 'nt' else ''))


def run(cmd):
    env = dict(os.environ, TMP=tempfile.gettempdir(), TEMP=tempfile.gettempdir(),     # as patches/sf3x/make_code.ps1
               PATH=os.pathsep.join([TC, os.path.join(TC, '..', '..', 'msys2', 'usr', 'bin'), os.environ.get('PATH', '')]))
    r = subprocess.run(cmd, capture_output=True, text=True, env=env)
    if r.returncode: sys.exit(f'{os.path.basename(cmd[0])} failed:\n{r.stdout}{r.stderr}')
    return r.stdout


def slots(data, base, extra=()):
    """{function start: slot end}: code and literal pool, never past the next function's start. `extra`: starts the
    C declares (ORIG) that the disassembler didn't find (reached only through a register, no prologue); such a
    function's slot runs to the next start, and it bounds the function before it."""
    m = Module(data, base); found = m.find_functions()
    starts = sorted(set(found) | set(extra)) + [base + len(data)]
    out = {}
    for a, nxt in zip(starts, starts[1:]):
        f = m.funcs.get(a)
        if not f:
            if a in extra: out[a] = nxt
            continue
        end = max([pc + 2 for pc in f['code']] + [l + s for l, s in f['lits'].items()])
        out[a] = min((end + 3) & ~3, nxt)
    return out


def build(original, base, c_file, out, report=None):
    data = bytearray(open(original, 'rb').read())
    work = tempfile.mkdtemp(prefix='hybrid_')
    obj = os.path.join(work, 'c.o')
    run([tool('gcc'), *CFLAGS, '-I', os.path.join(ROOT, 'decomp', 'include'), '-c', c_file, '-o', obj])
    heads = run([tool('objdump'), '-h', obj])
    secs = re.findall(r'^\s*\d+\s+(\S+)\s+([0-9a-f]+)\s', heads, re.M)
    orig = [(n, int(sz, 16)) for n, sz in secs if n.startswith('.orig.')]
    stray = [n for n, sz in secs if int(sz, 16) and n in ('.text', '.data', '.rodata', '.bss') or n.startswith('.rodata.')]
    if stray: sys.exit(f'{c_file}: code or data outside ORIG() sections: {stray}')
    sl = slots(bytes(data), base, [int(n.split('.')[2], 16) for n, _ in orig])
    lds = ['SECTIONS {']
    for n, sz in orig:
        a = int(n.split('.')[2], 16)
        if a not in sl: sys.exit(f'{n}: no original function starts at {a:08X}')
        lds.append(f'  {n} 0x{a:08X} : {{ *({n}) }}')
    lds += ['  /DISCARD/ : { *(.comment) *(.note*) *(.eh_frame*) }', '}']
    ld = os.path.join(work, 'c.ld'); open(ld, 'w').write('\n'.join(lds) + '\n')
    elf = os.path.join(work, 'c.elf')
    run([tool('ld'), '-EB', '-T', ld, '-o', elf, obj])
    lines = []
    for n, sz in orig:
        a = int(n.split('.')[2], 16); room = sl[a] - a
        b = os.path.join(work, n.strip('.') + '.bin')
        run([tool('objcopy'), '-O', 'binary', '-j', n, elf, b])
        code = open(b, 'rb').read()
        if len(code) > room: sys.exit(f'{n}: {len(code)} bytes of C, the original slot has {room}')
        o = a - base
        data[o:o + room] = code + bytes.fromhex('0009') * ((room - len(code)) // 2) + b'\0' * ((room - len(code)) % 2)
        lines.append(f'{a:08X}  slot {room:5d}  C {len(code):5d}  {n}')
    open(out, 'wb').write(data)
    rep = [f'{os.path.basename(c_file)} -> {out}: {len(orig)} functions replaced'] + lines
    if report: open(report, 'w', encoding='utf-8', newline='\n').write('\n'.join(rep) + '\n')
    print('\n'.join(rep))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('original'); ap.add_argument('base', type=lambda v: int(v, 16)); ap.add_argument('c_file')
    ap.add_argument('out'); ap.add_argument('--report')
    a = ap.parse_args()
    build(a.original, a.base, a.c_file, a.out, a.report)


if __name__ == '__main__':
    main()
