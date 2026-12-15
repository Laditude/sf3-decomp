"""SYNTHETIC test of X014's polygon limit (FIX_X014_POLY_LIMIT; 1 Dec 2026, sheet round 63 BF1 A): a combat model with more than
512 shaded polygons, on the Saturn.

    python -I emu/poly_limit_test.py CUE STATE OUT_DIR --module orig|PATH [--polys N] [--side 1] [--frames 3000] [--explore]

A battle state of the plain Scenario 3 disc (the capture states of S3's battle 1, Work/states/s3jp/cap_btl301_auto) played on
AI-led (the party's units get the AI flag, confirm tapped) until X014's model load (state machine 0x0609A524) reaches its last step
(8: the parts built, the colour records numbered by x014_model_gouraud). At that frame boundary the model of the chosen side
(1: the far side, whose record 0x400 is the part pool 0x060B8000; 0: the near side) is PADDED in RAM to N shaded polygons: the
first variant's first polygon list gets a new polygon table and attribute table in scratch work RAM (the old rows copied, the added
rows copies of its first polygon with all four vertex indices 0: zero-area polygons) and its count raised. The game itself never
has such a model (the discs' models are under 512 polygons): SYNTHETIC. --module orig: X014 as the disc has it; PATH: a hybrid
build of X014 (tools/decomp/hybrid.py, --pack) installed into the state at the start (lockstep.install_funcs). (15 Dec 2026, cp552:
X014 is read when a battle starts and stays resident on the battle map, so a state taken there holds the X014 of the image the battle
was entered on; an image whose X014.BIN is the build, with a state from power-on, needs --module orig.) No image is built.

Per run (OUT_DIR/result.txt): the padding done (frame, side, counts), the colour record numbers the polygons got (the attribute
halfword +8 of polygon 510, 511, 512, 513, N - 1), the part pool's head 0x060B8000 (first 16 bytes) at the pad and 200 frames on,
the master CPU's PC every 30 frames after the pad against the image's exception handlers (crash_handlers), and, 120 frames after
the load step finished, a state whose VDP1 command list is checked (pd_combat_test.check_vdp1). Verdict: OPENS (no fault for
--frames frames after the pad, the pool head not rewritten by colours) or CRASH (crash_handlers.fault_ranges)."""
import os, sys, struct, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(HERE, '..', 'tools', 'disc'))
from libretro_host import Host, PAD, POKE_CORE
from sf3trace import blob_of
import lockstep, crash_handlers

X014_BASE, STEP = 0x06088000, 0x0609A524
MODEL = 0x0609CF9C
POOL = 0x060B8000
SCRATCH_DEFAULT = 0x060F0080        # (1 Dec 2026) 0x060E2800 (inside the zero run 0x060E27A0-0x060EA500 of the load step) was NOT free: the battle wrote
                            # there within 30 frames (bf1b runs: the padded tables overwritten, an address error in 1ST's shading).
                            # bf1d_explore: 0x060F0070-0x060F6000 stays zero from the load step to f900. Before: the zero runs in work RAM at the model load were 0x060D53F0-0x060DD130 and
                            # 0x060E27A0-0x060EA500; 0x060E0000 was in use (the assert below would have stopped every run)
CART = 'Extended RAM (4MB)'


def disc_module(cue, name='X014.BIN'):
    import build_disc
    from iso import Iso
    iso = Iso(build_disc.parse_cue(cue)[0]['file'])
    e = next(e for e in iso.walk() if e['name'] == name)
    return iso.read(e['lba'], e['size'])


def master_pc(h, path):
    import beetle
    h.save_state(path)
    c, _ = beetle.load(path)
    return c.pc


def zero_runs(h, lo, hi, least=0x6000):
    ram = h.read(lo, hi - lo)
    out, s = [], None
    for i in range(0, len(ram), 16):
        z = not any(ram[i:i + 16])
        if z and s is None: s = i
        if not z and s is not None:
            if i - s >= least: out.append((lo + s, lo + i))
            s = None
    if s is not None and len(ram) - s >= least: out.append((lo + s, hi))
    return out


def lists_of(h, m):
    """the first variant's polygon lists: [(address, [six words])]"""
    q = h.r32(h.r32(m))
    la = h.r32(q)
    out = []
    while h.r32(la) != 0xFFFFFFFF:
        out.append((la, [h.r32(la + 4 * k) for k in range(6)]))
        la += 24
    return out


def pad(h, m, total, scratch, say):
    ls = lists_of(h, m)
    t0 = sum(w[3] for _, w in ls)
    say(f'  model {m:08X}: first variant lists ' + '; '.join(f'{a:08X} {[hex(x) for x in w]}' for a, w in ls) + f' ({t0} polygons)')
    if total <= t0: return t0
    a, w = ls[0]
    n0 = w[3]
    pl, at = w[2], w[4]
    stride = 20                                  # SGL's POLYGON: normal (3 words) and four vertex indices (halfwords)
    add = total - t0
    pol = h.read(pl, n0 * stride)
    att = h.read(at, n0 * 12)
    row = bytearray(pol[:stride]); row[12:20] = b'\0' * 8
    npl, nat = scratch, scratch + (n0 + add) * stride
    npl, nat = npl, (nat + 3) & ~3
    h.write(npl, pol + bytes(row) * add)
    h.write(nat, att + att[:12] * add)
    h.write(a + 8, struct.pack('>I', npl)); h.write(a + 12, struct.pack('>I', n0 + add)); h.write(a + 16, struct.pack('>I', nat))
    say(f'  padded: list 0 {n0} -> {n0 + add} polygons, tables at {npl:08X} / {nat:08X} (SYNTHETIC zero-area polygons)')
    return t0 + add


PAD_TABLES = []   # (address, bytes, record size or None): the pad's polygon and attribute tables, as pad_pre wrote them


def pad_need(h, total):
    """(15 Dec 2026, cp552) the bytes pad_pre will write for a model padded to total polygons (its list 0's polygons and the added ones:
    20 + 12 bytes each, the attributes 4-aligned, with 64 to spare), read from the unrelocated buffer as pad_pre reads it; None when the
    buffer is not as pad_pre expects"""
    base = h.r32(0x0609CF94)
    q = h.r32(base)
    if not 0 < q < 0x100000: return None
    e, n = base + h.r32(base + q), []
    while h.r32(e) != 0xFFFFFFFF and len(n) < 256:
        n.append(h.r32(e + 12)); e += 24
    if not n: return None
    rows = n[0] + max(total - sum(n), 0)
    return ((rows * 20 + 3) & ~3) + rows * 12 + 64


def pad_changes(h, snap, tables=None):
    """(15 Dec 2026, cp552) the pad's tables at the end against what pad_pre wrote. The game's own load rewrites each attribute (12 B:
    flag, sort, texture +2, mode +4, colour +6, record +8, dir +10) as it does a real model's: step 5 adds the model's texture base to
    +2 and sets mode bits in +4, step 8 (x014_gouraud_number) numbers +8. Allowed: those changes at +2..+5 and +8..+9, the pad's copies
    (all written alike) still alike but for +8. Anything else (the polygon table changed, another field, copies that differ) is
    another writer in the scratch. Returns a list of (address, was, now) for those"""
    out = []
    for (at, n, rec, n0), (_, was) in zip(tables or PAD_TABLES, snap):
        now = h.read(at, n)
        # (15 Dec 2026, jobs cp552_s3p scene 1 and cp552_s1r scene 5: +1 0xC5-0xC7 -> 0x7F in all 231 / 228 records) X014's
        # export 13 x014_model_attr (0x06096200, x014_attr_cb 0x06096174): an effect gives every polygon of a model the same
        # attributes (+0, +1, +2..+5, +10, and the colour +6 unless 0x7FFF; here Gouraud off). A byte the same in every
        # record afterwards is that rewrite, the game's own
        uniform = {k for k in range(rec) if len({now[r * rec + k] for r in range(n // rec)}) == 1} if rec else set()
        for k in range(n):
            if now[k] != was[k] and not (rec and (k % rec in (2, 3, 4, 5, 8, 9) or k % rec in uniform)):
                out.append((at + k, was[k], now[k]))
        if rec and n0 is not None and n // rec > n0 + 1:
            first = now[n0 * rec:(n0 + 1) * rec]
            for r in range(n0 + 1, n // rec):
                cur = now[r * rec:(r + 1) * rec]
                for k in range(rec):
                    if k not in (8, 9) and cur[k] != first[k]: out.append((at + r * rec + k, first[k], cur[k]))
    return out

def pad_pre(h, total, scratch, say, scratch2=None):
    """the same padding BEFORE X014's step 5 makes the file's offsets addresses (the numbering of the colour records, step 8, then
    runs over the padded lists as it would over a real model): the buffer *0x0609CF94 holds offsets from its own start; the first
    variant's first list entry (24 bytes: points, count, polygons, count, attributes, normals, as offsets) gets the offsets of the
    new tables (scratch - base) and the raised count. Returns the polygon total, or 0 when the buffer is not as expected"""
    PAD_TABLES[:] = []                       # (cp552) none until this call writes them
    base = h.r32(0x0609CF94)
    q = h.r32(base)
    if not 0 < q < 0x100000: return 0
    first = h.r32(base + q)
    ents, e = [], base + first
    while h.r32(e) != 0xFFFFFFFF:
        ents.append((e, [h.r32(e + 4 * k) for k in range(6)])); e += 24
    t0 = sum(w[3] for _, w in ents)
    say(f'  buffer {base:08X}: variants at +{q:X}, first variant {len(ents)} lists, {t0} polygons: ' + '; '.join(f'{w[3]}' for _, w in ents))
    if total <= t0: return t0
    a, w = ents[0]
    n0, pl, at = w[3], base + w[2], base + w[4]
    add = total - t0
    pol, att = h.read(pl, n0 * 20), h.read(at, n0 * 12)
    row = bytearray(pol[:20]); row[12:20] = bytes(8)
    npl = scratch
    nat = scratch2 if scratch2 else (npl + (n0 + add) * 20 + 3) & ~3          # (15 Dec 2026, cp552) scratch2: the attributes apart
    h.write(npl, pol + bytes(row) * add)
    h.write(nat, att + att[:12] * add)
    PAD_TABLES[:] = [(npl, (n0 + add) * 20, None, None), (nat, (n0 + add) * 12, 12, n0)]   # (15 Dec 2026, cp552) for the end check
    h.write(a + 8, struct.pack('>I', (npl - base) & 0xFFFFFFFF)); h.write(a + 12, struct.pack('>I', n0 + add))
    h.write(a + 16, struct.pack('>I', (nat - base) & 0xFFFFFFFF))
    say(f'  padded (offsets): list 0 {n0} -> {n0 + add} polygons, tables at {npl:08X} / {nat:08X} (SYNTHETIC zero-area polygons)')
    return t0 + add


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('cue'); ap.add_argument('state'); ap.add_argument('out')
    ap.add_argument('--module', default='orig'); ap.add_argument('--polys', type=int, default=0)
    ap.add_argument('--side', type=int, default=1); ap.add_argument('--frames', type=int, default=3000)
    ap.add_argument('--pool', type=lambda x: int(x, 16), default=POOL, help='the part pool\'s head (hex; COMBAT_POLYS_552: 060B81C0)')
    ap.add_argument('--explore', action='store_true'); ap.add_argument('--pool-ref', default='00fe0000060b80a40000000000000000'); ap.add_argument('--scratch', type=lambda x: int(x, 16), default=SCRATCH_DEFAULT)
    ap.add_argument('--scratch2', type=lambda x: int(x, 16), help='the attribute table apart (12 B a polygon); default: after the polygons')
    a = ap.parse_args()
    SCRATCH = a.scratch
    os.makedirs(a.out, exist_ok=True)
    log = open(os.path.join(a.out, 'result.txt'), 'w')
    def say(s):
        print(s, flush=True); log.write(s + '\n'); log.flush()
    orig = disc_module(a.cue)
    mod = orig if a.module == 'orig' else open(a.module, 'rb').read()
    assert len(mod) == len(orig), (len(mod), len(orig))
    from pd_combat_test import vdp1_commands, check_vdp1
    h = Host(core=POKE_CORE, options={'beetle_saturn_cart': CART})
    h.load_game(a.cue); h.load_state(blob_of(a.state))
    handlers = crash_handlers.fault_ranges(h.read)
    say(f'{os.path.basename(a.state)}, module {a.module}, polygons {a.polys or "as is"}, side {a.side}')
    if mod != orig:                         # (2 Dec: the module as the state holds it differs from the disc's file in 300 data bytes, so the
        funcs = lockstep.packed_funcs(a.module)       # whole-module compare never held: install the replaced functions as lockstep.play does)
        left = lockstep.install_funcs(h, X014_BASE, mod, orig, funcs) if funcs else lockstep.install(h, X014_BASE, mod, orig)
        say(f'module installed over X014 in the state' + (f'; left original (state saved inside): {[hex(x) for x in left]}' if left else ''))
    padded, snap = None, None
    prev = h.r16(STEP)
    f_done, verdict, vd = None, None, None
    pool0 = None
    cand = None
    head120 = None
    for f in range(a.frames):
        h.buttons = lockstep.auto_buttons(h, f)
        if f % 30 == 0:
            for cid in range(60):
                r = 0x06033BE0 + 0xB0 * cid
                if h.read(r + 0x99, 1)[0] and h.read(r + 0x97, 1)[0] == 0 and h.r16(r + 0x82):
                    h.write(r + 0x96, b'\x01')
        h.run(1)
        st = h.r16(STEP)
        if st != prev:
            say(f'f{f}: load step {prev} -> {st}'); prev = st
        if st == 4 and not padded and a.polys and not a.explore:
            m = h.r32(MODEL)
            if (h.r16(m + 78) != 0xFA00) == bool(a.side):
                pool0 = h.read(a.pool, 16)
                say(f'f{f}: step 4, model {m:08X} +78 {h.r16(m + 78):04X}; pool head before: {pool0.hex()}')
                say(f'  X014 words: shade {h.r32(0x0609A51C):08X}, records {h.r32(0x0609A520):08X}, parts {h.r32(0x0609A554):08X}, '
                    f'sprite effects {h.r32(0x0609A36C):08X}; ramps +76 {h.r16(m + 76):04X}, stage {h.r16(0x0609D2BA):04X}')
                regions = [(SCRATCH, a.polys * 20 + 64), (a.scratch2, a.polys * 12 + 64)] if a.scratch2 else [(SCRATCH, a.polys * 32 + 64)]
                assert not any(any(h.read(x, n)) for x, n in regions), 'scratch is not free'
                total = pad_pre(h, a.polys, SCRATCH, say, a.scratch2)
                snap = [(x, h.read(x, n)) for x, n, _, _ in PAD_TABLES]     # (15 Dec 2026, cp552) checked at the end (pad_changes)
                assert total, 'the model buffer was not as expected'
                padded = (f, m, total)
        if st == 8 and not padded:
            m = h.r32(MODEL)
            far = h.r16(m + 78) != 0xFA00
            if a.explore:
                zr = [(hex(x), hex(y)) for x, y in zero_runs(h, 0x06000000, 0x06100000) + zero_runs(h, 0x00200000, 0x00300000, 0x4000)]
                say(f'  zero runs in work RAM: {zr}'); say(f'  model {m:08X} +78 {h.r16(m + 78):04X}, far {far}')
                if far == bool(a.side): cand = zero_runs(h, 0x06000000, 0x06100000, 0x4000) + zero_runs(h, 0x00200000, 0x00300000, 0x4000)
                say('  ' + str(lists_of(h, m)))
            if far == bool(a.side) and not a.polys:
                padded = (f, m, 0)
        if padded and st == 0 and f_done is None:
            f_done = f
            f0, m, total = padded
            say(f'f{f}: model load finished (pad at f{f0})')
            ls = lists_of(h, m)
            if a.polys and ls:
                allrec = [h.r16(w[4] + 12 * k + 8) for _, w in ls for k in range(w[3])]
                recs = {k: allrec[k] for k in (510, 511, 512, 513, 515, a.polys - 1) if k < len(allrec)}
                base = h.r16(m + 78)
                say('  records after step 8 (polygons 0-14, 255-262): ' + ' '.join(f'{h.r16(w[4] + 12 * k + 8):04X}' for _, w in ls[:1] for k in list(range(15)) + list(range(255, 263)) if k < w[3]))
                say(f'  base {base:04X}; record numbers (attr +8) of polygons: ' + ', '.join(f'{k}: {v - base:#x}' for k, v in recs.items()))
        if a.explore and cand and f > 452 and f % 100 == 0:
            keep = [(lo, hi) for lo, hi in cand if not any(h.read(lo, hi - lo))]
            say(f'f{f}: runs of the load step still zero: ' + ', '.join(f'{lo:08X}-{hi:08X}' for lo, hi in keep)); cand = keep
        if f_done is not None and f - f_done == 120:
            p = os.path.join(a.out, 'after120.state'); h.save_state(p)
            n, tex, pr = check_vdp1(vdp1_commands(p))
            say(f'  +120: VDP1 {n} commands, {tex} textured, {len(pr)} problems {pr[:3]}')
            if pool0 is not None:
                head120 = h.read(a.pool, 16)
                say(f'  pool head now: {head120.hex()} (a run that opens with nothing over 511 records: {a.pool_ref})')
        if padded and f % 30 == 0:
            pc = master_pc(h, os.path.join(a.out, '_pc.state'))
            if any(lo <= pc <= hi for lo, hi in handlers) or not (0x06000000 <= pc < 0x06100000 or 0x02000000 <= pc < 0x02800000):
                verdict = f'CRASH at f{f}: master PC {pc:08X} (pad at f{padded[0]})'; break
            if f_done is not None and f - f_done >= 600 and f - padded[0] >= 800: break
    h.screenshot(os.path.join(a.out, 'end.png'))
    bad = pad_changes(h, snap) if snap else []
    if bad:
        verdict = (f'INVALID: {len(bad)} bytes of the pad\'s tables changed other than the game\'s own attribute rewrites (first: '
                   + ', '.join(f'0x{x:08X} {w:02X}->{v:02X}' for x, w, v in bad[:6]) + ')')
    elif snap:
        say('  the pad\'s tables ' + ', '.join(f'0x{x:08X}-0x{x + len(was):08X}' for x, was in snap)
            + ' as written at the end, but for the game\'s own attribute rewrites (texture base, mode bits, record numbers)')
    if not verdict:
        if not padded or not padded[2] and a.polys: verdict = 'NO TEST: the model load was not seen'
        else:
            ok = head120 is None or head120.hex() == a.pool_ref
            verdict = 'OPENS' + (' (pool head unchanged)' if ok else f' but the pool head was overwritten: {head120.hex()} not {a.pool_ref}')
    say(f'{verdict}; module {a.module}, {a.polys or "no"} polygons, SYNTHETIC padding')
    sys.exit(0 if verdict.startswith('OPENS (') or a.explore else 1)


if __name__ == '__main__':
    main()
