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
build of X014 (tools/decomp/hybrid.py, --pack) written over the module whenever RAM holds the disc's copy again (a combat scene
reloads it from the disc: lockstep.play's rule). No image is built.

Per run (OUT_DIR/result.txt): the padding done (frame, side, counts), the colour record numbers the polygons got (the attribute
halfword +8 of polygon 510, 511, 512, 513, N - 1), the part pool's head 0x060B8000 (first 16 bytes) at the pad and 200 frames on,
the master CPU's PC every 30 frames after the pad against the image's exception handlers (crash_handlers), and, 120 frames after
the load step finished, a state whose VDP1 command list is checked (pd_combat_test.check_vdp1). Verdict: OPENS (no fault for
--frames frames after the pad, the pool head not rewritten by colours) or CRASH."""
import os, sys, struct, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(HERE, '..', 'tools', 'disc'))
from libretro_host import Host, PAD, POKE_CORE
from sf3trace import blob_of
import lockstep, crash_handlers

X014_BASE, STEP = 0x06088000, 0x0609A524
MODEL = 0x0609CF9C
POOL = 0x060B8000
SCRATCH = 0x060E2800        # (1 Dec 2026) bf1_explore: the zero runs in work RAM at the model load were 0x060D53F0-0x060DD130 and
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


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('cue'); ap.add_argument('state'); ap.add_argument('out')
    ap.add_argument('--module', default='orig'); ap.add_argument('--polys', type=int, default=0)
    ap.add_argument('--side', type=int, default=1); ap.add_argument('--frames', type=int, default=3000)
    ap.add_argument('--explore', action='store_true')
    a = ap.parse_args()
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
    handlers = list(lockstep.__dict__.get('CRASH', [(0x0601056C, 0x060105A0), (0x06010610, 0x06010636)])) + crash_handlers.handler_ranges(h.read)
    say(f'{os.path.basename(a.state)}, module {a.module}, polygons {a.polys or "as is"}, side {a.side}')
    padded = None
    prev = h.r16(STEP)
    f_done, verdict, vd = None, None, None
    pool0 = None
    for f in range(a.frames):
        h.buttons = lockstep.auto_buttons(h, f)
        if f % 30 == 0:
            for cid in range(60):
                r = 0x06033BE0 + 0xB0 * cid
                if h.read(r + 0x99, 1)[0] and h.read(r + 0x97, 1)[0] == 0 and h.r16(r + 0x82):
                    h.write(r + 0x96, b'\x01')
        h.run(1)
        if mod != orig and h.read(X014_BASE, len(orig)) == orig and not lockstep.loading(h, X014_BASE, len(orig)):
            h.write(X014_BASE, mod); say(f'f{f}: module written over the disc copy')
        st = h.r16(STEP)
        if st != prev:
            say(f'f{f}: load step {prev} -> {st}'); prev = st
        if st == 8 and not padded:
            m = h.r32(MODEL)
            far = h.r16(m + 78) != 0xFA00
            if a.explore:
                zr = [(hex(x), hex(y)) for x, y in zero_runs(h, 0x06000000, 0x06100000)]
                say(f'  zero runs in work RAM: {zr}'); say(f'  model {m:08X} +78 {h.r16(m + 78):04X}, far {far}')
                say('  ' + str(lists_of(h, m)))
            if far == bool(a.side) and a.polys:
                pool0 = h.read(POOL, 16)
                say(f'f{f}: pool head before: {pool0.hex()}')
                scr = h.read(SCRATCH, 0x6000)
                assert not any(scr), 'scratch is not free'
                total = pad(h, m, a.polys, SCRATCH, say)
                padded = (f, m, total)
            elif far == bool(a.side):
                padded = (f, m, 0)
        if padded and st == 0 and f_done is None:
            f_done = f
            f0, m, total = padded
            say(f'f{f}: model load finished (step 8 at f{f0})')
            ls = lists_of(h, m)
            if a.polys and ls:
                _, w = ls[0]
                recs = {k: h.r16(w[4] + 12 * k + 8) for k in (510, 511, 512, 513, 515, a.polys - 1) if k < w[3]}
                base = h.r16(m + 78)
                say(f'  base {base:04X}; record numbers (attr +8) of polygons: ' + ', '.join(f'{k}: {v - base:#x}' for k, v in recs.items()))
        if f_done is not None and f - f_done == 120:
            p = os.path.join(a.out, 'after120.state'); h.save_state(p)
            n, tex, pr = check_vdp1(vdp1_commands(p))
            say(f'  +120: VDP1 {n} commands, {tex} textured, {len(pr)} problems {pr[:3]}')
            if pool0 is not None:
                say(f'  pool head now: {h.read(POOL, 16).hex()}')
        if padded and f % 30 == 0:
            pc = master_pc(h, os.path.join(a.out, '_pc.state'))
            if any(lo <= pc <= hi for lo, hi in handlers) or not (0x06000000 <= pc < 0x06100000 or 0x02000000 <= pc < 0x02800000):
                verdict = f'CRASH at f{f}: master PC {pc:08X} (pad at f{padded[0]})'; break
            if f_done is not None and f - f_done >= 600 and f - padded[0] >= 800: break
    h.screenshot(os.path.join(a.out, 'end.png'))
    if not verdict:
        if not padded or not padded[2] and a.polys: verdict = 'NO TEST: the model load was not seen'
        else:
            now = h.read(POOL, 16)
            verdict = 'OPENS' + (' (pool head unchanged)' if pool0 is None or now == pool0 else f' but the pool head changed: {pool0.hex()} -> {now.hex()}')
    say(f'{verdict}; module {a.module}, {a.polys or "no"} polygons, SYNTHETIC padding')
    sys.exit(0 if verdict.startswith('OPENS') or a.explore else 1)


if __name__ == '__main__':
    main()
