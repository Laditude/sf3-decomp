"""First drafts of a scene file's own functions in C, from Ghidra's decompilation (the engine-mapped import of
Work/decomp/full/S3SC2: engine calls named by scene.h, literal pools folded). For tools/decomp/scenes.py: the
library's copies are left out; every other function of the file gets ORIG(its address).

    python -I tools/decomp/ghidra2c.py FILE [--out decomp/s3/scenes/x1<name>.c] [--only ADDR,...] [--force]

What it does to Ghidra's C: its types to ours (decomp/s3/scenes/ghidra.h), DAT_xxxxxxxx globals to fixed-address
memory (the access size from the instruction that uses the address, from the disassembly), the file's other
functions declared (in C here, or called at their original address), r0 left by a call Ghidra calls void
(extraout_r0) taken from that call. The result is a draft: it must build and pass emu/scene_test.py, and be read
and named by hand (names, comments) before it is kept.
tools/decomp/scene_pipe.py prepares Ghidra's text before this (Original.prepare: globals typed and signed from the
disassembly, dropped arguments, Ghidra's macros, shift helpers) and finishes it after (void wrappers, calls that
don't fit a declaration) and replaces access_sizes with its own; run alone, this file does none of that.
"""
import os, re, sys, json, struct, argparse, collections
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(ROOT, 'tools', 'sh2'))
import scenes, disasm

DRAFTS = os.path.join(scenes.WORK, 'decomp', 'full', 'S3SC2')
SETUPS = os.path.join(scenes.WORK, 'S3SC2')                # the import's .setup files (another disc: <D>SC2)
SIZES = {'mov.b': 1, 'mov.w': 2, 'mov.l': 4}


def access_sizes(m, code):
    """{address: size}: absolute addresses the function loads as a literal and then reads or writes through
    (displacement 0) with mov.b/w/l: the size Ghidra's untyped DAT_ needs"""
    out = {}
    regs = {}
    for pc in sorted(code):
        ins = disasm.decode(m.w(pc), pc)
        if ins.lit is not None and ins.litsize == 4 and m.inside(ins.lit):
            regs[ins.ops.rsplit(',', 1)[1]] = m.l(ins.lit)
            continue
        mm = re.match(r'(mov\.[bwl])\s+(?:@(r\d+),(r\d+)|(r\d+),@(r\d+))$', str(ins))
        if mm:
            base = mm.group(2) or mm.group(5)
            if base in regs: out.setdefault(regs[base], SIZES[mm.group(1)])
        dst = re.search(r',(r\d+)$', ins.ops or '')
        if dst and not (mm and mm.group(4)): regs.pop(dst.group(1), None)
    return out


def convert(file, only=None, lib_of=None):
    """lib_of: addresses drafted as LIB(file, addr) blocks (a batch's shared functions), the rest ORIG"""
    lib_of = lib_of or set()
    sc = scenes.Scenes(); lib = scenes.Library()
    present, syms, problems, kept = scenes.resolve(sc, lib, file)
    in_lib = {a for v in present.values() for a in v}
    d = sc.data[file]
    m = disasm.Module(d, scenes.BASE)
    funcs = sc.funcs[file]
    mine = [e for e in sorted(funcs) if e not in in_lib and (not only or e in only)]
    folder = os.path.join(DRAFTS, file)
    bodies, sigs, sizes = {}, {}, {}
    for e in mine:
        p = os.path.join(folder, f'{e:08X}_f_{e:08X}.c')
        if not os.path.exists(p): continue
        src = open(p, encoding='utf-8').read().strip()
        sigs[e] = src.split('{')[0].strip()
        bodies[e] = src
        code, lits, _ = m.walk(e)
        sizes.update(access_sizes(m, code))
    T = {8: 'u8', 16: 'u16', 32: 'u32'}
    out = [f'/* {file}: the scene\'s own code (draft from Ghidra by tools/decomp/ghidra2c.py; to be named and read) */',
           '#include "scene.h"', '#include "ghidra.h"', '']
    called = set()
    for e, b in bodies.items():
        called |= {int(x, 16) for x in re.findall(r'\bf_([0-9A-F]{8})\b', b)}
    known = set(re.findall(r'#define\s+(\w+)', open(os.path.join(scenes.SRC, 'scene.h'), encoding='utf-8').read()))
    setup = os.path.join(SETUPS, file + '.setup')
    engine = {}
    for ln in open(setup) if os.path.exists(setup) else []:
        q = ln.split()
        if q and q[0] == 'SIG': engine.setdefault(q[2], int(q[1], 16))
    used = set()
    for b in bodies.values(): used |= set(re.findall(r'(\w+)\s*\)?\s*\(', b))     # ((s32 (*)())name)(...) too
    for n in sorted(used & set(engine) - known):    # engine functions scene.h doesn't name (the decomp's names)
        out.append(f'#define {n} ((s32 (*)())0x{engine[n]:08X})')
    for n in sorted({x for b in bodies.values() for x in re.findall(r'\bFUN_([0-9a-f]{8})\b', b)}):
        out.append(f'#define FUN_{n} ((s32 (*)())0x{int(n, 16):08X})')     # engine code without a name
    for a in sorted(called - set(bodies)):          # the file's functions not converted here: their address
        out.append(f'#define f_{a:08X} ((s32 (*)())0x{a:08X})')
    for e in sorted(bodies):
        out.append(re.sub(r'\bf_' + f'{e:08X}' + r'\b', f'f_{e:08X}', sigs[e]) + ';')
    out.append('')
    for e in sorted(bodies):
        b = bodies[e]
        decl = dict((v, t.strip()) for t, v in re.findall(r'^\s*([\w ]+?)\s*\*\s*(\w+);', b, re.M))
        ptrs = {}                                   # a global used as a pointer: its element type from the local
        for mo in re.finditer(r'\b(_?DAT_[0-9a-fA-F]{8})\b', b):  # Ghidra assigns it to, else u32
            g = mo.group(1)
            if re.search(r'(\*\s*' + g + r'\b|\b' + g + r'\s*\[)', b):
                lv = re.search(r'(\w+)\s*=\s*' + g + r'\s*;', b)
                ptrs[g] = decl.get(lv.group(1), 'u32') if lv else 'u32'
        def glob(mo):
            a = int(mo.group(2), 16)
            g = mo.group(0)
            if g in ptrs: return f'(*({ptrs[g]} *volatile *)0x{a:08X})'
            n = sizes.get(a, 4 if mo.group(1) else 1)
            return f'(*(volatile {T[8 * n]} *)0x{a:08X})'
        b = re.sub(r'\b(_?)DAT_([0-9a-fA-F]{8})\b', glob, b)
        if 'extraout_r0' in b:                    # r0 a call left: the call's own result
            b = re.sub(r'^(\s*)((?:\w+)\([^;]*\);)\n((?:.*\n)*?.*extraout_r0)', r'\1extraout_r0 = \2\n\3', b, flags=re.M)
            if not re.search(r'\bextraout_r0;', b):
                b = b.replace('{\n', '{\n  s32 extraout_r0;\n', 1)
        out.append((f'LIB({file[:-4]}, 0x{e:08X}) ' if e in lib_of else f'ORIG(0x{e:08X}) ') + b)
        out.append('')
    return '\n'.join(out) + '\n', len(bodies), len(mine)


FORCE = False


def write(path, text):
    scenes.guard_hand_blocks(path, FORCE)      # a scene file with hand-written option blocks isn't overwritten (13 Nov 2026)
    open(path, 'w', encoding='utf-8', newline='\n').write(text)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('file', help='a scene file, or a batch list (Work/decomp_build/S3/scenes/batches/scn_NN.txt)')
    ap.add_argument('--out'); ap.add_argument('--only')
    ap.add_argument('--force', action='store_true', help='overwrite a file that holds hand-written OPT_ or DATA_AT blocks')
    a = ap.parse_args()
    global FORCE
    FORCE = a.force
    if a.file.endswith('.txt'):                     # a batch: each file's OWN functions to x1<name>.c, the shared
        rows = [l.split() for l in open(a.file) if l.strip()]   # ones (PAIR, LIB) to lib_scn<NN>.c as LIB blocks
        files, nn, libtext = rows[0][1:], os.path.basename(a.file)[4:6], []
        for f in files:
            own = {int(r[2], 16) for r in rows[1:] if r[0] == 'OWN' and r[1] == f}
            shared = {int(r[2], 16) for r in rows[1:] if r[0] in ('PAIR', 'LIB') and r[1] == f}
            if own:
                text, n, total = convert(f, own)
                out = os.path.join(scenes.SRC, f[:-4].lower() + '.c')
                write(out, text)
                print(f'{f}: {n} of {len(own)} own functions drafted -> {out}')
            if shared:
                text, n, total = convert(f, shared, shared)
                libtext.append(text.replace('#include "scene.h"\n#include "ghidra.h"\n', ''))
                print(f'{f}: {n} of {len(shared)} shared functions drafted as LIB blocks')
        if libtext:
            out = os.path.join(scenes.SRC, f'lib_scn{nn}.c')
            write(out, f'/* lib_scn{nn}.c: functions two or more scene files share (draft from Ghidra; to be named '
                       'and read) */\n#include "scene.h"\n#include "ghidra.h"\n\n' + '\n'.join(libtext))
            print('->', out)
        return
    f = a.file if a.file.endswith('.BIN') else a.file + '.BIN'
    only = {int(x, 16) for x in a.only.split(',')} if a.only else None
    text, n, total = convert(f, only)
    out = a.out or os.path.join(scenes.SRC, f[:-4].lower() + '.c')
    write(out, text)
    print(f'{f}: {n} of {total} functions drafted -> {out}')


if __name__ == '__main__':
    main()


