"""The phase 1 check of OPT_EXTENDED_SPECIALS (docs/EXTENDED_SPECIALS.md section 6): registry_specials.h's accessors.

    python -I tools/decomp/ext_specials_probe.py

Compiles probe functions with the decomp's own flags (hybrid.py's CFLAGS and toolchain), once with the switch off and
once on, and checks
  * switch off: SPEC_OF, SPEC_WEAPON, SPEC_SET, SPEC_SET_WEAPON and SPEC_NAME_MSG compile to the instructions of the
    original expressions (`r[0x38 + k]`, the x013_specials form `r[0x38 + base + k]`, `r[0xAE]`, the weapon-skill
    store `r[56 + n] = v`, `r[0xAE] = v`, `id + 0x71B`), also inside a comparison, so a file using them is byte-identical;
  * run in tools/sh2emu.py on sample records: off, +0x7F is ignored (an accessor is the byte); on, a monster's four
    specials read their high bits from +0x7F (ids to 1023), slots 4-11 do not, a character's weapon special reads +0x7F
    bits 0-1, a character's class special is the byte (the per-character table is phase 6), the stores round-trip and
    leave the other high bits alone, and the name message is 0x71B + id below 256, 0x6800 + id above.
Exits 1 on any difference.
"""
import os, re, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import hybrid
from sh2emu import SH2

PROBE = r'''
#include "sf3.h"
s32 p_of(s32 u, u8 *r, s32 k)              { return SPEC_OF(u, r, k); }
s32 p_of_ref(s32 u, u8 *r, s32 k)          { return r[0x38 + k]; }
s32 p_slot(s32 u, u8 *r, s32 b, s32 k)     { return SPEC_OF(u, r, b + k); }
s32 p_slot_ref(s32 u, u8 *r, s32 b, s32 k) { return r[0x38 + b + k]; }
s32 p_eq(s32 u, u8 *r, s32 i, s32 sp)      { return SPEC_OF(u, r, i) == sp; }
s32 p_eq_ref(s32 u, u8 *r, s32 i, s32 sp)  { return r[0x38 + i] == sp; }
s32 p_weapon(s32 u, u8 *r)                 { return SPEC_WEAPON(u, r); }
s32 p_weapon_ref(s32 u, u8 *r)             { return r[0xAE]; }
void p_set(s32 u, u8 *r, s32 n, s32 v)     { SPEC_SET(u, r, n, v); }
void p_set_ref(s32 u, u8 *r, s32 n, s32 v) { r[56 + n] = v; }
void p_setw(s32 u, u8 *r, s32 v)           { SPEC_SET_WEAPON(u, r, v); }
void p_setw_ref(s32 u, u8 *r, s32 v)       { r[0xAE] = v; }
s32 p_name(s32 id)                         { return SPEC_NAME_MSG(id); }
s32 p_name_ref(s32 id)                     { return id + 0x71B; }
s32 p_name_is(s32 m)                       { return SPEC_NAME_IS(m); }
s32 p_count(void)                          { return SPEC_COUNT; }
'''
PAIRS = (('p_of', 'p_of_ref'), ('p_slot', 'p_slot_ref'), ('p_eq', 'p_eq_ref'), ('p_weapon', 'p_weapon_ref'),
         ('p_set', 'p_set_ref'), ('p_setw', 'p_setw_ref'), ('p_name', 'p_name_ref'))


def build(opt, work):
    src = os.path.join(work, f'probe{opt}.c')
    obj = os.path.join(work, f'probe{opt}.o')
    open(src, 'w').write(PROBE)
    hybrid.run([hybrid.tool('gcc'), *hybrid.CFLAGS, f'-DOPT_EXTENDED_SPECIALS={opt}', '-I',
                os.path.join(ROOT, 'decomp', 'include'), '-c', src, '-o', obj])
    return obj


def functions(obj):
    """{name: [instructions]} from objdump -d (addresses and encodings dropped)"""
    out = hybrid.run([hybrid.tool('objdump'), '-d', obj])
    fn, cur = {}, None
    for ln in out.splitlines():
        m = re.match(r'^[0-9a-f]+ <_?(\w+)>:', ln)
        if m: cur = fn.setdefault(m.group(1), []); continue
        m = re.match(r'^\s*[0-9a-f]+:\s+(?:[0-9a-f]{2} ){2}\s*(.*)$', ln)
        if m and cur is not None:
            ins = re.sub(r'\s+', ' ', m.group(1).split('!')[0].strip())
            # a pc-relative load or branch names its target by address and function: keep the offset in the function
            cur.append(re.sub(r'\b[0-9a-f]+ <_?\w+(\+0x[0-9a-f]+)?>', lambda t: '<' + (t.group(1) or '+0') + '>', ins))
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
    bad = []

    def call(f, *args):
        return cpu.call(0x06000000 + syms[f], *args, sp=0x060FFFF0) & 0xFFFFFFFF

    def fill(lows, weapon, hi):
        for i in range(0xB0): cpu.wb(rec + i, 0)
        for k, v in enumerate(lows): cpu.wb(rec + 0x38 + k, v)
        cpu.wb(rec + 0xAE, weapon); cpu.wb(rec + 0x7F, hi)

    lows = [0x00, 0x01, 0xFF, 0x3C, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88]
    # a monster (unit 0x85): high bits 1, 2, 3, 0 for specials 0-3 -> 0x100, 0x201, 0x3FF, 0x03C; slots 4-11 the bytes
    fill(lows, 0x26, 0b00111001)
    for k in range(12):
        want = lows[k] | (([1, 2, 3, 0][k] << 8) if k < 4 and opt else 0)
        got = call('p_of', 0x85, rec, k)
        if got != want: bad.append(f'switch {opt}: monster special {k} = {got:#x}, wanted {want:#x}')
    if call('p_slot', 0x85, rec, 0, 2) != (0x3FF if opt else 0xFF): bad.append(f'switch {opt}: monster slot form')
    if call('p_eq', 0x85, rec, 0, 0x100) != (1 if opt else 0): bad.append(f'switch {opt}: monster 0x100 compare')
    if call('p_eq', 0x85, rec, 0, 0) != (0 if opt else 1): bad.append(f'switch {opt}: monster 0x100 is not "none"')
    if call('p_weapon', 0x85, rec) != 0x26: bad.append(f'switch {opt}: a monster\'s +0xAE takes no high bits')
    # a character (unit 7): +0x7F bits 0-1 = 1 -> weapon special 0x101; its class specials are the bytes (phase 6 stub)
    fill(lows, 0x01, 0b11111101)
    if call('p_weapon', 7, rec) != (0x101 if opt else 0x01): bad.append(f'switch {opt}: character weapon special')
    for k in range(12):
        if call('p_of', 7, rec, k) != lows[k]: bad.append(f'switch {opt}: character class special {k}')
    # stores: a monster's special 2 = 0x2AB, then special 0 = 0x05 keeps special 2's bits
    fill([0] * 12, 0, 0)
    call('p_set', 0x90, rec, 2, 0x2AB)
    call('p_set', 0x90, rec, 0, 0x05)
    want_hi = 0b00100000 if opt else 0
    if cpu.rb(rec + 0x7F) != want_hi or cpu.rb(rec + 0x3A) != 0xAB or cpu.rb(rec + 0x38) != 0x05:
        bad.append(f'switch {opt}: monster store: +0x7F {cpu.rb(rec + 0x7F):#x} +0x3A {cpu.rb(rec + 0x3A):#x}')
    if opt and call('p_of', 0x90, rec, 2) != 0x2AB: bad.append('switch 1: monster store round trip')
    call('p_set', 7, rec, 5, 0x1C0)                       # a character's class special: the byte only (+0x7F untouched)
    if cpu.rb(rec + 0x3D) != 0xC0 or cpu.rb(rec + 0x7F) != want_hi: bad.append(f'switch {opt}: character class store')
    fill([0] * 12, 0, 0b11110100)
    call('p_setw', 7, rec, 0x101)
    if cpu.rb(rec + 0xAE) != 0x01 or cpu.rb(rec + 0x7F) != (0b11110101 if opt else 0b11110100):
        bad.append(f'switch {opt}: weapon store: +0x7F {cpu.rb(rec + 0x7F):#x}')
    if opt and call('p_weapon', 7, rec) != 0x101: bad.append('switch 1: weapon store round trip')
    call('p_setw', 7, rec, 0x26)
    if opt and (cpu.rb(rec + 0x7F) != 0b11110100 or call('p_weapon', 7, rec) != 0x26): bad.append('switch 1: weapon store clears its bits')
    # names
    for i, want in ((0, 0x71B), (0xFF, 0x81A), (0x100, 0x6900 if opt else 0x81B), (0x101, 0x6901 if opt else 0x81C), (0x3FF, 0x6BFF if opt else 0xB1A)):
        if call('p_name', i) != want: bad.append(f'switch {opt}: name of {i:#x} = {call("p_name", i):#x}')
    for m, want in ((0x81C, 0), (0x68FF, 0), (0x6900, opt), (0x6BFF, opt), (0x6C00, 0), (0x6400, 0)):
        if call('p_name_is', m) != want: bad.append(f'switch {opt}: SPEC_NAME_IS({m:#x})')
    if call('p_count') != (1024 if opt else 256): bad.append(f'switch {opt}: SPEC_COUNT')
    return bad


def main():
    bad = []
    with tempfile.TemporaryDirectory(dir=os.environ.get('TMP')) as work:
        off, on = build(0, work), build(1, work)
        f0, f1 = functions(off), functions(on)
        for a, b in PAIRS:
            if f0[a] != f0[b]: bad.append(f'switch off: {a} differs from {b}:\n  {f0[a]}\n  {f0[b]}')
        print('switch off: the accessors compile to the original expressions\' instructions:', 'yes' if not bad else 'NO')
        for b in bad: print(' ', b)
        print('switch on, SPEC_OF:', ' ; '.join(f1['p_of']))
        calls = [n for n, ins in f1.items() if any(i.startswith(('jsr', 'bsr')) for i in ins)]
        if calls: bad.append(f'switch on: a call (libgcc is not linked) in {calls}')
        bad += run_cases(off, work, 0) + run_cases(on, work, 1)
    print('emulated cases: ' + ('all as expected' if not bad else f'{len(bad)} wrong'))
    for b in bad: print(' ', b)
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
