"""WEAPON_COLOURS (phase 1 and 2, 4 Dec 2026; decomp/include/weapon_colours.h, tools/builder/weapon_colours.py; docs/ENGINE_NOTES.md "Weapon colours"):
the colour words of a loaded weapon part for two items of the same type on the same character, sh2emu with funcdiff's Runner on a real battle
state (Work/states/GS-9203_V1.001 b10.state5: S3's battle 10, the original disc; X002 resident, its unit records).

    python -I emu/weapon_colours_test.py [OUT_DIR]          (writes the build's weapon_colours_gen.h into OUT_DIR/gen from the project's discs)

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
theirs. PASS when every polygon of every case equals its expectation.
Phase 2 (textures and body weapons; SYNTHETIC the same way: the texture table's entries and the texels planted, the real load needs the CD):
  - a textured weapon (the first model of a type with coloured textures): its textures' texels planted in VDP1's VRAM (0x25C00000 window) as
    the model's unpack buffer would have left them, their entries (width, height, VRAM address / 8) in the texture table (*0x06021924) at the
    slots x014_model_textures would give them, the colour words as before; each coloured texture's texels must equal the C's integer rule
    (its brightness against the texture's reference times the role's colour) computed here from the item's spec, and the builder's own
    weaponcolour._tint within 2 per channel; transparent texels and 0x8000 stay, textures the weapon does not list stay (counted);
  - Turk's anchor (the body weapon, model 916 = character 57, tier 1, slot 0): the real model's mesh with the body list's records 15, 17 and
    36: records 17 and 36's flat polygons the item's blade colour, record 15's textures 78-96 tinted by role, the rest as they are."""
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
    open(src, 'w').write('#include "sf3.h"\n#define WC_DEFINE_DATA 1\n#define WC_DEFINE_ROLES 1\n#define WC_HEAD() (&wc_head)\n#include "weapon_colours.h"\nvoid wc_test(u8 *m) { wc_apply(m); }\n')
    obj, elf, binf = (os.path.join(OUT, n) for n in ('wc_test.o', 'wc_test.elf', 'wc_test.bin'))
    # (4 Dec 2026) the build's own header, written here from the project's discs (the file is not in the repository: a frozen copy has none)
    gen = os.path.join(OUT, 'gen')
    pal, rows = WCG.item_tables()
    names_, tabs_, body_ = {}, [], {}
    for im in WCG.default_images(): tabs_.append(WCG.models_of(im, names_, body_))
    WCG.write_header(pal, rows, WCG.merge(*tabs_), os.path.join(gen, WCG.GEN_NAME), body_)
    hybrid.run([hybrid.tool('gcc'), *hybrid.CFLAGS, '-DOPT_WEAPON_COLOURS=1', '-I', gen, '-I', os.path.join(ROOT, 'decomp', 'include'), '-c', src, '-o', obj])
    hybrid.run([hybrid.tool('ld'), '-EB', f'-Ttext={TEST_BASE:#x}', f'--section-start=.orig.0x06096DCC={DATA_BASE:#x}', '-e', 'wc_test',
                *[f'--defsym={k}={v:#x}' for k, v in hybrid.LIBGCC.items()], '-o', elf, obj])
    hybrid.run([hybrid.tool('objcopy'), '-O', 'binary', '-j', '.text', '-j', '.orig.0x060C0590', '-j', '.orig.0x06096E14', '-j', '.orig.0x060C0598', elf, binf])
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


VRAM, TEXTAB_ENTRY = 0x05C10000, 8
M80 = 0x20                                                                       # the model struct's texture base (+80): slots M80 + t + 1


def c_texel(x, v, colw):
    """the C's integer rule for one texel: x the texel, v the texture's reference byte, colw the role's colour word"""
    if not x & 0x8000 or x == 0x8000: return x
    y = min(333, ((x & 31) * 77 + (x >> 5 & 31) * 151 + (x >> 10 & 31) * 28) * (33693 // v) >> 12)
    out = 0x8000
    for c in (0, 5, 10): out |= min(31, ((colw >> c & 31) * y + 128) >> 8) << c
    return out


def run_textured(R, code, fn, label, mesh, lists, textures, unit, item, spec, model_id, pose, fails):
    """one wc_apply on a planted mesh with its textures in VRAM. lists: [(record offset in the mesh, codes, [(step, entry)], t0)] the roles
    the build's data holds for each record the hook should colour; textures: [(w, h, texels)] the sub-model's, in order. Checks the flat
    polygons' colour words, each listed texture's texels (the C's rule, and weaponcolour._tint within 2) and every other texel (unchanged)"""
    planted = relocated(mesh, MESH)
    off, cg, entries = 0, {}, []
    for k, (w, h, px) in enumerate(textures):
        cg[k] = (VRAM - 0x05C00000 + off) // 8
        off += (2 * w * h + 7) // 8 * 8
    base = R.c.rl(0x06021924)
    fixed = [(MESH + i, b) for i, b in enumerate(planted)]
    fixed += [(MSTRUCT + i, b) for i, b in enumerate(struct.pack('>I', MESH))]
    fixed += [(MSTRUCT + 68 + i, b) for i, b in enumerate(struct.pack('>h', unit))]
    fixed += [(MSTRUCT + 70 + i, b) for i, b in enumerate(struct.pack('>h', model_id))]
    fixed += [(MSTRUCT + 74 + i, b) for i, b in enumerate(struct.pack('>h', pose))]
    fixed += [(MSTRUCT + 80 + i, b) for i, b in enumerate(struct.pack('>h', M80))]
    fixed += [(REC(unit) + 0x2C + i, b) for i, b in enumerate(struct.pack('>h', item))]
    for k, (w, h, px) in enumerate(textures):
        slot = k + 0x12B if k > 0xC6 else M80 + k + 1
        fixed += [(base + 8 * slot + i, b) for i, b in enumerate(struct.pack('>HHHH', w, h, cg[k], 0))]
    R.fixed = fixed
    R.loads = [(0x05C00000 + cg[k] * 8, b''.join(struct.pack('>H', v) for v in px)) for k, (w, h, px) in enumerate(textures)]
    t0 = time.time()
    r, (mem, io), _c = R.run(code, fn, [MSTRUCT])
    R.loads = []
    wr = {}
    for a, n, v in io:
        if n == 2 and 0x05C00000 <= (a & 0x1FFFFFFF) < 0x05C80000: wr[a & 0x1FFFFFFF] = v & 0xFFFF
    print(f'  {label}: {r[0]}, {R.c.steps} steps ({time.time() - t0:.1f} s), {len(wr)} texels written')
    ok = r[0] == 'ret'
    listed = set()
    for ro, codes, tex, t0_ in lists:
        at = struct.unpack_from('>6I', mesh, ro)[4]
        for i, cd in enumerate(codes):
            a = MESH + at + 12 * i + 6
            got = struct.unpack('>H', bytes([mem.get(a, mesh[at + 12 * i + 6]), mem.get(a + 1, mesh[at + 12 * i + 7])]))[0]
            want = WC.word(WCG.resolve(spec, cd)) if cd else struct.unpack_from('>H', mesh, at + 12 * i + 6)[0]
            if got != want: ok = False; print(f'    polygon {i} of the record at {ro:#x}: {got:04X} want {want:04X}')
        t = t0_
        for b0, ref in tex:
            t += b0 >> 4
            if not b0 & 15: continue
            listed.add(t)
            w, h, px = textures[t]
            v = b0 & 15
            colw = WC.word(WCG.resolve(spec, v))
            wantpx = [c_texel(x, ref, colw) for x in px]
            got = [wr.get(0x05C00000 + cg[t] * 8 + 2 * i, x) for i, x in enumerate(px)]
            bad = sum(1 for g, x in zip(got, wantpx) if g != x)
            # the builder's float rule on the same texels (weaponcolour._tint): within 2 per channel
            col = WCG.resolve(spec, v)
            fl = WC._tint(px, col)
            far = sum(1 for g, f in zip(got, fl) if (g & 0x8000) != (f & 0x8000) or any(abs((g >> c & 31) - (f >> c & 31)) > 2 for c in (0, 5, 10)))
            if bad or far: ok = False
            print(f'    texture {t}: {w}x{h} role {v}: {len(px) - bad}/{len(px)} equal the C rule, {far} further than 2 from weaponcolour._tint')
    other = sum(1 for k, (w, h, px) in enumerate(textures) if k not in listed
                for i, x in enumerate(px) if wr.get(0x05C00000 + cg[k] * 8 + 2 * i, x) != x)
    print(f'    texels of the {len(textures) - len(listed)} unlisted textures changed: {other}')
    if other: ok = False
    print(f'  {label}: {"PASS" if ok else "FAIL"}')
    if not ok: fails.append(label)
    return ok, R.c.steps


def main():
    import randomize, cast, scenario, makepack
    from s3_swap import Disc
    img = WCG.default_images()[0]
    disc = Disc(randomize.track1(img)); t = cast.Tables(disc)
    body = {}
    models = WCG.models_of(img, None, body)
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
    # ---- phase 2: a textured weapon -------------------------------------------------------------------------------------------------
    import x8view
    steps0 = R.steps
    R.steps = int(os.environ.get('WC_STEPS2', '6000000'))
    tex_models = [(h2, e2) for h2, e2 in sorted(models.items()) if len(WCG.unblob(e2['blob'])[1]) >= 4 and e2.get('type')
                  and any(sp.get('type') == e2['type'] for sp in WC.specs().values()) and e2.get('users')]
    h2, e2 = tex_models[0]
    c2, tier2, w2 = e2['users'][0]
    d2 = makepack.sub_models(disc, t, c2, tier2)[w2]
    W2 = WC.Weapon(d2)
    _r2, wr2 = WC._records(W2.m)
    sp2 = {k: s_ for k, s_ in WC.specs().items() if s_.get('type') == e2['type']}
    i2 = sorted(sp2)[0]
    codes2, tex2 = WCG.unblob(e2['blob'])
    print(f'textured weapon: {e2["type"]} model {h2:08X} ({len(codes2)} polygons, {len(tex2)} coloured textures of {len(x8view.Model(d2).textures)}), item {i2} {sp2[i2]["name"]}')
    ok2, st = run_textured(R, code, fn, 'a textured weapon', bytes(W2.m), [(wr2, codes2, tex2, e2['t0'])], x8view.Model(d2).textures, c2,
                           int(i2, 16), sp2[i2], 0x2000 + 0, 1, fails)
    ok2b, st2 = run_textured(R, code, fn, 'a textured weapon, the second item of its type', bytes(W2.m), [(wr2, codes2, tex2, e2['t0'])],
                             x8view.Model(d2).textures, c2, int(sorted(sp2)[1], 16), sp2[sorted(sp2)[1]], 0x2000, 1, fails)
    # ---- Turk's anchor: the body weapon ---------------------------------------------------------------------------------------------
    if body.get('ids'):
        ct = body['ids'][0] // 16
        dt = makepack.sub_models(disc, t, ct, (body['ids'][0] // 4) % 4)[body['ids'][0] % 4]
        mt = x8view.chunks(dt); meshT = bytes(dt[mt[2]['off']:mt[2]['off'] + mt[2]['size']])
        recsT, _wT = WC._records(meshT)
        spT = {k: s_ for k, s_ in WC.specs().items() if s_.get('type') == 'Anchor'}
        iT = sorted(spT)[0]
        listsT = []
        for part in body['recs']:
            hh = WCG.record_hash(meshT, recsT[part])
            cd, tx = WCG.unblob(models[hh]['blob'])
            listsT.append((recsT[part], cd, tx, models[hh]['t0']))
        print(f"Turk's anchor: model {body['ids'][0]}, records {body['recs']} of the body list, item {iT} {spT[iT]['name']}")
        run_textured(R, code, fn, "Turk's anchor (body weapon)", meshT, listsT, x8view.Model(dt).textures, ct, int(iT, 16), spT[iT], body['ids'][0], 0, fails)
        run_textured(R, code, fn, "Turk's model, another unit's number (no body weapon)", meshT, [(r_, [0] * len(c_), [], 0) for r_, c_, _t, _o in listsT],
                     x8view.Model(dt).textures, ct, int(iT, 16), spT[iT], 917, 0, fails)
    R.steps = steps0
    print('PASS' if not fails else f'FAIL: {fails}')
    sys.exit(1 if fails else 0)


if __name__ == '__main__':
    main()
