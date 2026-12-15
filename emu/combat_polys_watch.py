"""The combat polygon raise checked in play (OPT_COMBAT_POLYS_552; 15 Dec 2026, the owner's sheet answer WP1 A "A), if stable";
decomp/include/combat_polys.h): a battle played from a state (the player's units AI-led, confirm tapped, as
emu/polygon_defeat_watch.py) on the tracing core, with the image's own X014.

    python -I emu/combat_polys_watch.py IMAGE.cue STATE OUT_DIR [--layout orig|552] [--frames 12000] [--scenes 8]
                                        [--lo 0x060B3A40] [--hi 0x060C0100] [--vdp1-every 30]

--module X014.bin (a COMBAT_POLYS_552 hybrid, tools/decomp/hybrid.py --pack; SYNTHETIC, labelled so) is installed into the state at the start, a function's slot
at a time (lockstep.install_funcs, the project's way of running a hybrid in a state; the functions a CPU or the stack is inside stay the
original's, printed), and written over the module again whenever RAM holds the disc's file once a read of it has ended (lockstep.play's
rule). X014 is read when a battle starts and stays resident on the battle map (the owner's states 20 and 9 hold it, 332 and 330 of
its 85,744 bytes changed by its variables), so a state taken on the map runs the X014 it holds: without --module, the image's own
X014 is the one under test only when the battle was entered on that image (a state from power-on, e.g. tools/randomizer/weapontest.py
battle_state on an image whose X014.BIN is the build, tools/disc/quick_patch.py).

Per combat scene (X013's first bytes no longer its code): its frames, attacker and target; X014's pool words once its model load
has started (*0x0609A51C shade table, *0x0609A520 colour records, *0x0609A554 part pool, *0x0609A36C sprite effects, 0x0609D2BA
the stage's ramp) and each side's model record +76 (its ramp) and +78 (its first record); every read (master, slave, DMA) and
write (with the writer's PC) of the work-RAM window [lo, hi); every --vdp1-every frames a state whose VDP1 command list gives the
gouraud handles drawn with (CMDGRDA of the commands in gouraud mode) and whose VDP1 RAM 0x7F000-0x7F7FF (handles 0xFE00-0xFEFF)
gives the 8-byte slots that changed since the scene's last snapshot, and the master CPU's PC against the image's fault handlers.
After each scene until the next: the bytes of the window the battle map read before writing them (none: what a scene leaves in
the window is never read).

OUT_DIR/result.txt; the last lines are the verdict. With --layout 552 (the image's X014 a COMBAT_POLYS_552 build): every scene's words and
ramps are the 552 layout's, its gouraud handles within 0xFA00-0xFEAF or 1ST's tables (0xFF00 up), no slot of 0xFEB0-0xFEFF
changed, no fault, and the map read nothing before writing it. With --layout orig: the same against the original's layout
(handles 0xFA00-0xFE5F, nothing changes 0xFE60-0xFEFF: the room the 552 ramps take is unused). Exit status 0 when it holds."""
import os, sys, struct, argparse, ctypes as C
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(HERE, '..', 'tools', 'randomizer'))
sys.path.insert(0, os.path.join(HERE, '..', 'tools', 'disc'))
from libretro_host import Host                         # noqa: E402
from smoke_run import track1, RECORDS, BATTLE          # noqa: E402
import lockstep, crash_handlers, beetle                # noqa: E402

CORE = os.environ.get('SF3_WRITES_CORE', 'P:/sf3-toolchain/beetle-saturn-writes/mednafen_saturn_writes_libretro.dll')
FLAGS = 2 | 8 | 16 | 32 | 64           # coverage, master reads, slave coverage and reads, DMA reads, the write log (range_watch.py)
ATTACKER, TARGET, X013 = 0x06087E84, 0x06087E98, 0x06080000
X014_BASE, STEP, SIDES, MODEL = 0x06088000, 0x0609A524, (0x06099E3C, 0x06099E40), 0x0609CF9C
WORDS = (('shade', 0x0609A51C), ('records', 0x0609A520), ('parts', 0x0609A554), ('sprite effects', 0x0609A36C))
LAYOUT = {'orig': {'shade': 0x060B5C00, 'records': 0x060B6000, 'parts': 0x060B8000, 'sprite effects': 0x060BC800,
                   'stage ramp': 0xFE40, 'ramps': {0xFE00, 0xFE20}, 'firsts': {0xFA00, 0xFC00}, 'handles': (0xFA00, 0xFE60),
                   'unused': (0xFE60, 0xFF00)},
          '552': {'shade': 0x060B5B40, 'records': 0x060B5F40, 'parts': 0x060B81C0, 'sprite effects': 0x060BC838,
                  'stage ramp': 0xFE90, 'ramps': {0xFE50, 0xFE70}, 'firsts': {0xFA00, 0xFC28}, 'handles': (0xFA00, 0xFEB0),
                  'unused': (0xFEB0, 0xFF00)}}


def runs(addrs):
    out, a0, a1 = [], None, None
    for x in sorted(addrs):
        if a1 is not None and x == a1 + 1:
            a1 = x
        else:
            if a0 is not None: out.append((a0, a1))
            a0 = a1 = x
    if a0 is not None: out.append((a0, a1))
    return out


def fmt(addrs, w=8):
    r = runs(addrs)
    return ', '.join(f'0x{a:0{w}X}-0x{b:0{w}X}' if a != b else f'0x{a:0{w}X}' for a, b in r) if r else 'none'


def vdp1_look(path):
    """(gouraud handles of the command list, VDP1 RAM 0x7F000-0x7F7FF, the master's PC) of a saved state"""
    s = beetle.sections(path)
    vram = beetle.be16_words(s['VDP1']['VRAM'])
    used = set()
    for k in range(0, 4096):                    # the command list (at most 4,096 commands; its end command stops it)
        w = struct.unpack_from('>16H', vram, 32 * k)
        if w[0] & 0x8000: break
        if (w[0] & 0x4000) == 0 and (w[0] & 0xF) <= 6 and (w[2] & 7) == 4: used.add(w[14])   # drawn, gouraud mode
    else:
        used.add(-1)                            # no end command: the list wasn't read (shows as a handle outside the layout)
    c, _ = beetle.load(path)
    return used, bytes(vram[0x7F000:0x7F800]), c.pc


def model_polys(h, m):
    """(polygons of all a loaded model's variants, distinct colour records they were numbered with): the record *m (the file, its
    offsets made addresses: +0 the variants, each a list of 24-byte entries {points, count, polygons, count, attributes, normals}
    up to -1; x014_gouraud_number numbers them all in that order, each polygon's attribute halfword +8)"""
    try:
        q, n, recs = h.r32(h.r32(m)), 0, set()
        for v in range(64):
            la = h.r32(q + 4 * v)
            if la == 0xFFFFFFFF: break
            for k in range(256):
                w = [h.r32(la + 24 * k + 4 * i) for i in range(6)]
                if w[0] == 0xFFFFFFFF: break
                n += w[3]
                if w[3] < 4096: recs |= {h.r16(w[4] + 12 * j + 8) for j in range(w[3])}
        return n, len(recs)
    except ValueError:
        return 0, 0


def loaded(h, models, sides):
    """at each frame a model's load ends (the state machine 0x0609A524 back to 0): both sides' records (0x06099E3C / 40) read again,
    each that holds a loaded model (+0 its variants, +78 a first colour record) -> sides[side] = (+76 ramp, +78 first record),
    models[side] = (unit +0x44, model id +70, polygons, records numbered). Read again at every load's end, so after a scene's last
    load both are that scene's (a side not loaded yet in this scene holds the last scene's model until then; a pointer read in
    the frames before x014_models_init sets it can point elsewhere)"""
    for s, p in enumerate(SIDES):
        m = h.r32(p)
        if not (0x06000000 <= m < 0x06100000 and 0x06000000 <= h.r32(m) < 0x06100000 and h.r16(m + 78) >= 0xF000): continue
        n, r = model_polys(h, m)
        sides[s] = (h.r16(m + 76), h.r16(m + 78))
        models[s] = (h.r16(m + 0x44), h.r16(m + 70), n, r)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('cue'); ap.add_argument('state'); ap.add_argument('out')
    ap.add_argument('--module', default='orig')
    ap.add_argument('--lo', type=lambda s: int(s, 0), default=0x060B3A40)
    ap.add_argument('--hi', type=lambda s: int(s, 0), default=0x060C0100)
    ap.add_argument('--frames', type=int, default=12000); ap.add_argument('--scenes', type=int, default=8)
    ap.add_argument('--vdp1-every', type=int, default=30)
    ap.add_argument('--layout', choices=('orig', '552'), help='the layout checked (default: the original for --module orig, else 552; '
                    '552 for an image whose own X014 is a COMBAT_POLYS_552 build)')
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    import s3_swap
    from poly_limit_test import disc_module
    disc = s3_swap.Disc(track1(a.cue))
    tag = next(t for t, f in BATTLE.items() if f in disc.files)
    code = disc.read('X013.BIN')[:16]
    orig = disc_module(a.cue)
    mod = orig if a.module == 'orig' else open(a.module, 'rb').read()
    assert len(mod) == len(orig), (len(mod), len(orig))
    lay = LAYOUT[a.layout or ('orig' if a.module == 'orig' else '552')]
    h = Host(CORE, saves=os.path.join(a.out, 'bram'))
    h.load_game(a.cue); h.load_state(a.state)
    held = sum(1 for x, y in zip(h.read(X014_BASE, len(orig)), orig) if x != y)
    left = None
    if mod != orig:
        funcs = lockstep.packed_funcs(a.module)
        left = lockstep.install_funcs(h, X014_BASE, mod, orig, funcs) if funcs else lockstep.install(h, X014_BASE, mod, orig)
    handlers = crash_handlers.fault_ranges(h.read)
    L = h.lib
    L.retro_sf3trace_set.argtypes = [C.c_uint]
    L.retro_sf3trace_reads.restype = C.c_void_p; L.retro_sf3trace_reads.argtypes = [C.c_uint]
    L.retro_sf3trace_copier.argtypes = [C.c_uint32, C.c_uint32, C.c_uint]
    L.retro_sf3trace_writelog.restype = C.c_size_t; L.retro_sf3trace_writelog.argtypes = [C.c_void_p, C.c_size_t, C.c_uint]
    L.retro_sf3trace_writelog_window.argtypes = [C.c_uint32, C.c_uint32]
    buf = (C.c_uint32 * (5 * (1 << 16)))()
    L.retro_sf3trace_copier(0x06011740, 0x06011878, 1)
    o0, o1 = (a.lo - 0x06000000) >> 3, (a.hi - 0x06000000 + 7) >> 3
    snap = os.path.join(a.out, '_vdp1.state')
    log = open(os.path.join(a.out, 'result.txt'), 'w', encoding='utf-8', newline='\n')

    def say(s):
        print(s, flush=True); log.write(s + '\n'); log.flush()

    def arm():
        L.retro_sf3trace_reset(); L.retro_sf3trace_writelog_window(a.lo, a.hi); L.retro_sf3trace_set(FLAGS)
        L.retro_sf3trace_writelog(C.addressof(buf), 1 << 16, 1)

    def reads():
        out = {}
        for i, k in enumerate(('master', 'slave', 'DMA')):
            bm = C.string_at(L.retro_sf3trace_reads(i) + o0, o1 - o0)
            s = set()
            for j, byte in enumerate(bm):
                if byte:
                    for b in range(8):
                        if byte >> b & 1:
                            x = 0x06000000 + ((o0 + j) << 3 | b)
                            if a.lo <= x < a.hi: s.add(x)
            out[k] = s
        return out

    def drain():
        n = L.retro_sf3trace_writelog(C.addressof(buf), 1 << 16, 1)
        w = set()
        for i in range(min(n, 1 << 16)):
            ad, size, pc = buf[5 * i + 2] | 0x06000000, (buf[5 * i] >> 8) & 0xFF, buf[5 * i + 1]
            for k in range(size if size in (1, 2, 4) else 1):
                if a.lo <= ad + k < a.hi: w.add((ad + k, pc))
        return w, n >= (1 << 16)

    say(f'image {a.cue}; state {a.state}; X014 {a.module}; window 0x{a.lo:08X}-0x{a.hi:08X}; layout checked: '
        f'{"the original" if lay is LAYOUT["orig"] else "COMBAT_POLYS_552"}')
    say(f'X014 in the state: {held} of {len(orig)} bytes differ from the image\'s file' + (
        f'; SYNTHETIC: the build installed into the state a slot at a time (lockstep.install_funcs; the game would have read it from '
        f'the disc at the battle\'s start), left original (the state is inside them): '
        f'{[hex(x) for x in left] or "none"}' if left is not None else ''))
    arm()
    problems, installs, overflow = [], 0, False
    if left: problems.append(f'functions left original in the state: {[hex(x) for x in left]}')
    inside, scenes, part, start, info = False, 0, None, 0, ''
    cw, cwpc = set(), {}
    after_written, after_readfirst, all_after_rf, all_combat_w = set(), set(), set(), set()
    sc = None

    def new_scene(f):
        return {'start': f, 'words': None, 'sides': {}, 'handles': set(), 'band': set(), 'vram': None, 'faults': [], 'snaps': 0,
                'models': {}, 'step': 0}

    def close_combat(f):
        nonlocal cw, cwpc
        rd = reads()
        all_combat_w.update(cw)
        say(f'{info}: {f - start} frames')
        w = sc['words']
        if sc.get('late'):
            say('    no frame saw this scene\'s model load (inside one frame, e.g. read from the cache): the words and sides read during the scene')
        if w is None:
            problems.append(f'{info}: X014\'s model load never started'); say('    model load never started')
        else:
            say('    words: ' + ', '.join(f'{k} 0x{v:08X}' if k != 'stage ramp' else f'{k} 0x{v:04X}' for k, v in w.items()))
            for k, v in w.items():
                if v != lay[k]: problems.append(f'{info}: {k} 0x{v:X}, not 0x{lay[k]:X}')
        say('    sides as loaded (+76 ramp, +78 first record): ' + ', '.join(f'side {s}: 0x{r:04X} 0x{b:04X}' for s, (r, b) in sorted(sc['sides'].items())))
        say('    models (side: unit, model id, polygons of all variants, records numbered): ' +
            ', '.join(f'side {s}: {u}, 0x{mid:04X}, {n}, {r}' for s, (u, mid, n, r) in sorted(sc['models'].items())))
        if not sc['sides']: problems.append(f'{info}: no model load ended')
        for s, (r, b) in sc['sides'].items():
            if r not in lay['ramps'] or b not in lay['firsts']: problems.append(f'{info}: side {s} +76 0x{r:X} +78 0x{b:X}')
        hs = sc['handles']
        say(f'    gouraud handles drawn ({sc["snaps"]} VDP1 snapshots): {fmt(hs, 4)}')
        lo, hi = lay['handles']
        odd = {x for x in hs if not (lo <= x < hi or x >= 0xFF00)}
        if odd: problems.append(f'{info}: gouraud handles outside the layout: {fmt(odd, 4)}')
        say(f'    VDP1 slots changed in 0xFE00-0xFEFF: {fmt(sc["band"], 4)}')
        ub = {x for x in sc['band'] if lay['unused'][0] <= x < lay['unused'][1]}
        if ub: problems.append(f'{info}: slots changed in the unused room: {fmt(ub, 4)}')
        if sc['faults']: problems.append(f'{info}: fault PCs {sc["faults"]}')
        for k in ('master', 'slave', 'DMA'):
            say(f'    {k} reads: {fmt(rd[k])}')
        pcs = {}
        for x, pc in cwpc.items(): pcs.setdefault(pc, []).append(x)
        say(f'    writes: {fmt(cw)}')
        for pc, xs in sorted(pcs.items()):
            say(f'      pc 0x{pc:08X}: {fmt(xs)}')
        cw, cwpc = set(), {}

    def close_after(why):
        all_after_rf.update(after_readfirst)
        say(f'  after it ({why}): read before written: {fmt(after_readfirst)}; written: {fmt(after_written)}')
        after_written.clear(); after_readfirst.clear()

    f = 0
    for f in range(a.frames):
        h.buttons = {0} if f % 40 in range(20, 24) else set()
        if f % 30 == 0:
            for c in range(60):
                r = RECORDS[tag] + 0xB0 * c
                if h.read(r + 0x99, 1)[0] and h.read(r + 0x97, 1)[0] == 0 and h.r16(r + 0x82): h.write(r + 0x96, b'\x01')
        h.run(1)
        if mod != orig and h.read(X014_BASE, len(orig)) == orig and not lockstep.loading(h, X014_BASE, len(orig)):
            h.write(X014_BASE, mod); installs += 1                    # read in again by a combat scene: the build over it
        now = h.read(X013, 16) != code
        w, ov = drain()
        overflow |= ov
        if now and not inside:
            if part == 'after':
                close_after('until the next scene')
            if scenes >= a.scenes: break
            scenes += 1; arm(); part, start = 'combat', f
            info = f'scene {scenes} (frame {f}): attacker {h.r32(ATTACKER)}, target {h.r32(TARGET)}'
            sc = new_scene(f); w = set()
        elif part == 'combat':
            for x, pc in w:
                cw.add(x); cwpc.setdefault(x, pc)
            if sc['words'] is None and h.r16(STEP) != 0:
                sc['words'] = {k: h.r32(ad) for k, ad in WORDS}; sc['words']['stage ramp'] = h.r16(0x0609D2BA)
            st = h.r16(STEP)
            if st == 0 and sc['step']:                  # a model's load just ended: both sides read again
                loaded(h, sc['models'], sc['sides'])
            sc['step'] = st
            if (f - start) % a.vdp1_every == a.vdp1_every - 1:
                # (15 Dec 2026, job cp552_m4 scene 18: unit 31 on itself, its model read from the cache, the whole load inside one
                # frame) a scene whose load no frame saw: the words and both sides read during the scene (set for it by then)
                if sc['words'] is None and f - start >= 60:
                    sc['words'] = {k: h.r32(ad) for k, ad in WORDS}; sc['words']['stage ramp'] = h.r16(0x0609D2BA); sc['late'] = True
                if not sc['sides'] and f - start >= 60:
                    loaded(h, sc['models'], sc['sides']); sc['late'] = True
                h.save_state(snap)
                used, band, pc = vdp1_look(snap)
                sc['handles'] |= used; sc['snaps'] += 1
                if sc['vram'] is not None:
                    sc['band'] |= {0xFE00 + i // 8 for i in range(0, 0x800, 8) if band[i:i + 8] != sc['vram'][i:i + 8]}
                sc['vram'] = band
                if any(lo <= pc < hi for lo, hi in handlers): sc['faults'].append(f'f{f} 0x{pc:08X}')
        elif part == 'after':
            rd = reads()
            r = rd['master'] | rd['slave'] | rd['DMA']
            wx = {x for x, _ in w}
            after_readfirst.update(r - after_written - wx)
            after_written.update(wx)
            L.retro_sf3trace_reset(); L.retro_sf3trace_writelog_window(a.lo, a.hi); L.retro_sf3trace_set(FLAGS)
        if inside and not now and part == 'combat':
            close_combat(f)
            arm(); part, start = 'after', f
        inside = now
        if f % 1000 == 0: print(f'frame {f}, scenes {scenes}', flush=True)
    if part == 'combat':
        close_combat(f)
    elif part == 'after':
        close_after('to the run\'s end')
    if os.path.exists(snap): os.remove(snap)
    if all_after_rf: problems.append(f'the map read before writing: {fmt(all_after_rf)}')
    if overflow: problems.append('the write log overflowed (writes may be missing)')
    if not scenes: problems.append('no combat scene')
    say(f'{f + 1} frames, {scenes} combat scenes, the build written over X014 {installs} times; write log overflowed: {overflow}')
    say(f'ALL SCENES: combat writes {fmt(all_combat_w)}')
    say(f'ALL SCENES: after a scene, read before written {fmt(all_after_rf)}')
    say('VERDICT: ' + ('PASS' if not problems else 'FAIL: ' + '; '.join(problems)))
    return 0 if not problems else 1


if __name__ == '__main__':
    sys.exit(main())
