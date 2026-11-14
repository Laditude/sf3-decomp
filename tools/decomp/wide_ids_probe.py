"""The phase 1 check of OPT_WIDE_MONSTER_IDS (docs/WIDE_MONSTER_IDS.md section 5): registry_monsters.h's accessors.

    python -I tools/decomp/wide_ids_probe.py

Compiles a few probe functions with the decomp's own flags (hybrid.py's CFLAGS and toolchain), once with the switch off
and once on, and checks
  * switch off: MON_ID(r) and MON_LEGACY(r) compile to the instructions of the original expression `r[0x78]` (the same
    body, instruction for instruction, also inside a comparison), so a file using them is byte-identical;
  * run in tools/sh2emu.py on sample records: off, the halfword at +0x72 is ignored (MON_ID is the legacy byte); on, a set
    halfword is the id (up to 0xFFFF), a clear one falls back to the legacy byte, MON_LEGACY is always the byte at +0x78.
Exits 1 on any difference.
"""
import os, re, sys, tempfile, subprocess
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import hybrid
from sh2emu import SH2

PROBE = r'''
#include "sf3.h"
#include "registry_monsters.h"
s32 p_id(u8 *r)        { return MON_ID(r); }
s32 p_ref(u8 *r)       { return r[0x78]; }
s32 p_legacy(u8 *r)    { return MON_LEGACY(r); }
s32 p_id70(u8 *r)      { return MON_ID(r) == 70; }
s32 p_ref70(u8 *r)     { return r[0x78] == 70; }
s32 p_legacy_lt(u8 *r) { return MON_LEGACY(r) < 0x20; }
s32 p_ref_lt(u8 *r)    { return r[0x78] < 0x20; }
s32 p_wide(u8 *r)      { return MON_WIDE(r); }
s32 p_count(void)      { return MON_COUNT; }
'''


def build(opt, work):
    src = os.path.join(work, f'probe{opt}.c')
    obj = os.path.join(work, f'probe{opt}.o')
    open(src, 'w').write(PROBE)
    hybrid.run([hybrid.tool('gcc'), *hybrid.CFLAGS, f'-DOPT_WIDE_MONSTER_IDS={opt}', '-I', os.path.join(ROOT, 'decomp', 'include'),
                '-c', src, '-o', obj])
    return obj


def functions(obj):
    """{name: [instructions]} from objdump -d (addresses and encodings dropped)"""
    out = hybrid.run([hybrid.tool('objdump'), '-d', obj])
    fn, cur = {}, None
    for ln in out.splitlines():
        m = re.match(r'^[0-9a-f]+ <_?(\w+)>:', ln)
        if m: cur = fn.setdefault(m.group(1), []); continue
        m = re.match(r'^\s*[0-9a-f]+:\s+(?:[0-9a-f]{2} ){2}\s*(.*)$', ln)
        if m and cur is not None: cur.append(re.sub(r'\s+', ' ', m.group(1).split('!')[0].strip()))
    return fn


def load(obj, work):
    """(image bytes, {name: offset}) of the object's .text"""
    binp = os.path.join(work, os.path.basename(obj) + '.bin')
    hybrid.run([hybrid.tool('objcopy'), '-O', 'binary', '-j', '.text', obj, binp])
    syms = {}
    for ln in hybrid.run([hybrid.tool('nm'), obj]).splitlines():
        p = ln.split()
        if len(p) == 3 and p[1] in 'Tt': syms[p[2].lstrip('_')] = int(p[0], 16)
    return open(binp, 'rb').read(), syms


def run_cases(obj, work, opt):
    img, syms = load(obj, work)
    cpu = SH2()
    cpu.map(0x06000000, 0x2000, img)
    cpu.map(0x06010000, 0x1000)
    cpu.map(0x060FF000, 0x1000)
    rec = 0x06010000
    cases = [('plain legacy 0x33', 0, 0x33), ('wide 300, legacy 0x44', 300, 0x44), ('wide 0xFFFF, legacy 0xFE', 0xFFFF, 0xFE),
             ('wide 1023, legacy 0', 1023, 0), ('legacy 70', 0, 70), ('wide 70, legacy 5', 70, 5), ('legacy 0xD3', 0, 0xD3)]
    bad = []
    for name, wide, leg in cases:
        for i in range(0xB0): cpu.wb(rec + i, 0)
        cpu.ww(rec + 0x72, wide); cpu.wb(rec + 0x78, leg)
        call = lambda f: cpu.call(0x06000000 + syms[f], rec, sp=0x060FFFF0) & 0xFFFFFFFF
        want_id = (wide if wide else leg) if opt else leg
        want = {'p_id': want_id, 'p_ref': leg, 'p_legacy': leg, 'p_id70': int(want_id == 70), 'p_ref70': int(leg == 70),
                'p_legacy_lt': int(leg < 0x20), 'p_ref_lt': int(leg < 0x20), 'p_wide': wide if opt else 0}
        for f, w in want.items():
            g = call(f)
            if g != w: bad.append(f'switch {opt}: {f} on "{name}" gave {g}, wanted {w}')
    cnt = cpu.call(0x06000000 + syms['p_count'], sp=0x060FFFF0) & 0xFFFFFFFF
    if cnt != (1024 if opt else 212): bad.append(f'switch {opt}: MON_COUNT {cnt}')
    return bad


def main():
    bad = []
    with tempfile.TemporaryDirectory(dir=os.environ.get('TMP')) as work:
        off, on = build(0, work), build(1, work)
        f0, f1 = functions(off), functions(on)
        for a, b in (('p_id', 'p_ref'), ('p_legacy', 'p_ref'), ('p_id70', 'p_ref70'), ('p_legacy_lt', 'p_ref_lt')):
            if f0[a] != f0[b]: bad.append(f'switch off: {a} differs from {b}:\n  {f0[a]}\n  {f0[b]}')
        print('switch off: MON_ID / MON_LEGACY compile to the instructions of r[0x78]:', 'yes' if not bad else 'NO')
        print('switch on, MON_ID:', ' ; '.join(f1['p_id']))
        bad += run_cases(off, work, 0) + run_cases(on, work, 1)
    print('emulated cases: ' + ('all as expected' if not bad else f'{len(bad)} wrong'))
    for b in bad: print(' ', b)
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
