"""WEAPON_COLOURS (phase 1, 4 Dec 2026; decomp/include/weapon_colours.h, tools/builder/weapon_colours.py; docs/ENGINE_NOTES.md "Weapon colours"):
the colour words of a loaded weapon part for two items of the same type on the same character, sh2emu with funcdiff's Runner on a real battle
state (Work/states/GS-9203_V1.001 b10.state5: S3's battle 10, the original disc; X002 resident, its unit records).

    python -I emu/weapon_colours_test.py [OUT_DIR]          (the generated decomp/include/weapon_colours_gen.h must exist: weapon_colours.py)

What runs is the build's own code: weapon_colours.h's wc_apply compiled with the project's flags (OPT_WEAPON_COLOURS 1) into a small
test function and run by the emulator exactly as x014_model_step state 8 runs it. What is SYNTHETIC (labelled; no real-play state has two
chosen items on one character, and the real model load needs the disc's CD reads, which the emulator stubs):
  - the model: the first Sword sub-model of the S3 disc (a character, a tier, a weapon slot found by weapon_colours.models_of) with its
    mesh chunk planted in RAM with its offsets made addresses exactly as x014_model_step state 5 does, the model struct (+0 mesh, +68 unit,
    +74 pose 1) planted;
  - the worn item: the unit record's +0x2C poked (the real record is the state's).
Cases (each one run of wc_apply on the same mesh): Sword item A, Sword item B (the weapon part's flat polygons take A's colours, then B's: the
words differ between the two items), an id with no spec, a monster unit (0x81), pose 0 (no weapon list), a mesh whose first point is changed
(a model the table does not know): each leaves the colour words as the disc has them. Expected words: the polygon's role code (the builder's,
weaponcolour.Weapon.roles) resolved through the item's spec (weaponcolour.colour_of), converted to the 15-bit word; textured polygons keep
theirs. PASS when every polygon of every case equals its expectation."""
import sys, os, struct, subprocess, time
ROOT = os.environ.get('SF3SYNC_ROOT', os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')))
for p in ('emu', 'tools/sh2', 'tools/builder', 'tools/decomp', 'tools/randomizer', 'tools/data'):
    sys.path.insert(0, os.path.join(ROOT, p))
import funcdiff as F
import hybrid, weapon_colours as WCG, weaponcolour as WC
os.chdir(ROOT)
for _k, _v in F.decomp_nargs(True).items(): F.arg_note(_k, _v)
W_ = os.environ.get('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
STATE = os.environ.get('WC_STATE', W_ + '/states/GS-9203_V1.001 b10.state5')
OUT = sys.argv[1] if len(sys.argv) > 1 else os.environ.get('OUT', 'D:/SF3Sync/runs/wcol')
REC = lambda u: 0x06033BE0 + u * 0xB0 if u < 60 else 0x0602BAA0 + u * 0xB0     # the unit records (emu/hp_gauge_test.py)
MESH, MSTRUCT = 0x060C0000, 0x060E8000                                           # where the planted mesh and model struct go (RAM nothing here reads)
TEST_BASE, DATA_BASE = 0x06090000, 0x06094000


def build_test():
    """the test function and the header's data, compiled and linked as the build does -> (bytes at TEST_BASE, wc_test's address)"""
    os.makedirs(OUT, exist_ok=True)
    src = os.path.join(OUT, 'wc_test.c')
    open(src, 'w').write('#include "sf3.h"\n#include "weapon_colours.h"\nvoid wc_test(u8 *m) { wc_apply(m); }\n')
    obj, elf, binf = (os.path.join(OUT, n) for n in ('wc_test.o', 'wc_test.elf', 'wc_test.bin'))
    hybrid.run([hybrid.tool('gcc'), *hybrid.CFLAGS, '-DOPT_WEAPON_COLOURS=1', '-I', os.path.join(ROOT, 'decomp', 'include'), '-c', src, '-o', obj])
    hybrid.run([hybrid.tool('ld'), '-EB', f'-Ttext={TEST_BASE:#x}', f'--section-start=.orig.0x06096DCC={DATA_BASE:#x}', '-e', 'wc_test',
                *[f'--defsym={k}={v:#x}' for k, v in hybrid.LIBGCC.items()], '-o', elf, obj])
    hybrid.run([hybrid.tool('objcopy'), '-O', 'binary', '-j', '.text', '-j', '.orig.0x06096DCC', elf, binf])
    nm = hybrid.run([hybrid.tool('nm'), elf])
    fn = next(int(ln.split()[0], 16) for ln in nm.splitlines() if len(ln.split()) == 3 and ln.split()[-1] == '_wc_test')
    return open(binf, 'rb').read(), fn


def relocated(mesh, base):
    """the mesh chunk as x014_model_step state 5 leaves it at base: the header's two offsets, each list's offset and each record's four
    pointers made addresses"""
    m = bytearray(mesh)
    w = lambda o: struct.unpack_from('>I', m, o)[0]
    put = lambda o, v: struct.pack_into('>I', m, o, v & 0xFFFFFFFF)
    p0, p1 = w(0), w(4)
    put(0, p0 + base); put(4, p1 + base)
    q = p0
    while w(q) != 0xFFFFFFFF:
        lo = w(q); put(q, lo + base)
        k = lo
        while w(k) != 0xFFFFFFFF:
            for f in (0, 8, 16, 20): put(k + f, w(k + f) + base)
            k += 24
        q += 4
    return bytes(m)


def main():
    import randomize, cast, scenario, makepack
    from s3_swap import Disc
    img = WCG.default_images()[0]
    disc = Disc(randomize.track1(img)); t = cast.Tables(disc)
    models = WCG.models_of(img)
    h, e = next((h, e) for h, e in sorted(models.items()) if e['type'] == 'Sword')
    c, tier, w = e['users'][0]
    d = makepack.sub_models(disc, t, c, tier)[w]
    Wp = WC.Weapon(d)
    _recs, wr = WC._records(Wp.m)
    mesh = bytes(Wp.m)
    npl = len(Wp.polys)
    at = struct.unpack_from('>6I', mesh, wr)[4]
    codes = e['codes']
    specs = {k: s for k, s in WC.specs().items() if s.get('type') == 'Sword'}
    ia, ib = sorted(specs)[:2]
    print(f'unit {c} (character), tier {tier}, weapon slot {w + 1}: the Sword model {h:08X}, {npl} polygons; items {ia} {specs[ia]["name"]} / {ib} {specs[ib]["name"]}')
    code, fn = build_test()
    R = F.Runner(STATE, TEST_BASE, len(code), [])
    R.steps = int(os.environ.get('WC_STEPS', '400000'))
    orig = [struct.unpack_from('>H', mesh, at + 12 * i + 6)[0] for i in range(npl)]
    fails = []

    def run_case(label, unit, item, mesh_bytes=mesh, pose=1, expect_codes=codes, spec=None):
        planted = relocated(mesh_bytes, MESH)
        R.fixed = [(MESH + i, b) for i, b in enumerate(planted)]
        R.fixed += [(MSTRUCT + i, b) for i, b in enumerate(struct.pack('>I', MESH))]
        R.fixed += [(MSTRUCT + 68 + i, b) for i, b in enumerate(struct.pack('>h', unit))]
        R.fixed += [(MSTRUCT + 74 + i, b) for i, b in enumerate(struct.pack('>h', pose))]
        R.fixed += [(REC(unit) + 0x2C + i, b) for i, b in enumerate(struct.pack('>h', item))] if unit < 60 else []
        t0 = time.time()
        r, (mem, io), _calls = R.run(code, fn, [MSTRUCT])
        print(f'    ({time.time() - t0:.1f} s, {R.c.steps} steps)', flush=True)
        got = []
        for i in range(npl):
            a = MESH + (at) + 12 * i + 6
            hi, lo = mem.get(a), mem.get(a + 1)
            got.append(struct.unpack('>H', bytes([hi, lo]))[0] if isinstance(hi, int) and isinstance(lo, int) else orig[i])
        want = [WC.word(WCG.resolve(spec, cd)) if spec and cd else orig[i] for i, cd in enumerate(expect_codes)]
        ok = r[0] == 'ret' and got == want
        changed = sum(1 for g, o in zip(got, orig) if g != o)
        print(f'  {label}: {r[0]}, {changed} of {npl} colour words changed, {"PASS" if ok else "FAIL"}')
        if not ok:
            fails.append(label)
            print('    got ', [f'{g:04X}' for g in got]); print('    want', [f'{g:04X}' for g in want])
        return got

    ga = run_case(f'item A {ia}', c, int(ia, 16), spec=specs[ia])
    gb = run_case(f'item B {ib}', c, int(ib, 16), spec=specs[ib])
    if ga == gb: fails.append('A and B alike'); print('  FAIL: the two items give the same words')
    else: print(f'  the two items differ in {sum(1 for x, y in zip(ga, gb) if x != y)} of {npl} colour words: PASS')
    run_case('an id with no spec (0x1FF)', c, 0x1FF)
    run_case('pose 0 (no weapon list)', c, int(ia, 16), pose=0)
    run_case('a monster unit (0x81)', 0x81, int(ia, 16))
    tweak = bytearray(mesh); pt = struct.unpack_from('>6I', mesh, wr)[0]
    tweak[pt] ^= 0x01                                       # one point's x changed: a model the table does not know
    run_case('a mesh the table does not know', c, int(ia, 16), mesh_bytes=bytes(tweak))
    print('PASS' if not fails else f'FAIL: {fails}')
    sys.exit(1 if fails else 0)


if __name__ == '__main__':
    main()
