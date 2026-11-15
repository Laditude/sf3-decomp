"""Frame-time probe: how many V-blanks a game frame takes, and whether the SH-2s or the VDP1 set it (15 Nov 2026).

    python -I emu/slowdown_probe.py run IMAGE.cue STATE OUT.pkz [--frames 600] [--skip N] [--spin] [--pad "R:20,L:20"]
                                    [--shot out.png] [--cart "Extended RAM (4MB)"] [--core DLL]
    python -I emu/slowdown_probe.py report OUT.pkz [--top 12] [--all]

`run` loads STATE in the profile core (P:/sf3-toolchain/beetle-saturn-prof, tools/tracecore/sf3prof.patch: the tracing
core plus a per-instruction cycle profile of both SH-2s, flags bit 7, and a log of the VDP1's draw start / end /
V-blank events), runs one libretro frame (= one V-blank) at a time and keeps, per V-blank: 1ST's game-frame counter
0x06029A18 and V-blank counter 0x060214CC, each CPU's cycles by instruction address (the core's own clock: memory
waits, cache misses and bus stalls included), and the VDP1 events (draw start, draw end with the command counts,
V-blank in and out with "drawing still active" and "frame buffers changed"). OUT.pkz (gzip pickle) also keeps work
RAM H at the end (function boundaries for the report), the key held at each V-blank and the core's clock.

`report` prints: the V-blanks per game frame, then per game frame: the VDP1 draws, how long the last draw ran, the
commands in it, each CPU's busy share, and for the slow frames (more than 2 V-blanks) the SH-2 and VDP1 timeline
against the V-blank grid; then the hottest functions of the master and the slave in the slow frames against the fast
ones. The wait loops (the CPU spinning for the VDP1 or the V-blank) are named with --idle ADDR-ADDR ranges.

--spin holds R2 (the Saturn's R) for 40 V-blanks, then L2 for 40 (the camera's rotation in a battle map; the Beetle host's pad ids); --pad is an explicit
"BUTTON[+BUTTON]:vblanks,..." cycle ("-:n" = no button). Time is the core's SH-2 clock in cycles (28.6364 MHz at 320 wide,
NTSC; 26.8741 MHz at 352): a V-blank is about 477,700 cycles = 16.68 ms.
"""
import os, sys, argparse, gzip, pickle, ctypes as C, struct
from array import array
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from libretro_host import Host, PAD

PROF_CORE = 'P:/sf3-toolchain/beetle-saturn-prof/mednafen_saturn_prof_libretro.dll'
GAME_FRAME = 0x06029A18        # 1ST's game-frame counter: +1 a game frame (30 a second in battle)
VBLANK_CNT = 0x060214CC        # 1ST's V-blank counter (the save's play time)
CLOCK_HZ = 28636360.0


def install_packed(h, build_dir, orig_dir, force_stack=False):
    """write the packed hybrid modules of build_dir (build_modules.py --pack output: MODULE.BIN, MODULE.BIN.txt, manifest.json) into the
    state's RAM a function's slot at a time, where RAM holds the original module (emu/lockstep.py install_funcs); orig_dir: the
    original modules (Work/S3). Prints what was written (15 Nov 2026, the OPT_FIX_SLOWDOWN timing runs)"""
    import json, lockstep
    for m in json.load(open(os.path.join(build_dir, 'manifest.json'))):
        name, base = m['module'], m['base']
        mod = open(os.path.join(build_dir, name + '.BIN'), 'rb').read()
        orig = open(os.path.join(orig_dir, name + '.BIN'), 'rb').read()
        funcs = lockstep.packed_funcs(os.path.join(build_dir, name + '.BIN'))
        hh = h
        if force_stack:          # stale return addresses on the stack keep a function original in install_funcs(): not for the pure scans
            class _H:
                def __getattr__(self, k): return getattr(h, k)
                def read(self, a, n): return bytes(n) if a == lockstep.STACK[0] else h.read(a, n)
            hh = _H()
        left = lockstep.install_funcs(hh, base, mod, orig, funcs)
        now = h.read(base, len(orig))
        print(f'{name}: installed, {sum(now[i] != orig[i] for i in range(len(orig)))} bytes differ from the original, left original: {[hex(x) for x in left]}')


def run(a):
    h = Host(core=a.core, options={'beetle_saturn_cart': a.cart})
    h.load_game(a.cue)
    defaults = [x.split(':', 2) for x in a.install_default.split(',')] if a.install_default else []
    blob = a.state
    if defaults:                       # default builds (code in the slots + an overflow area in the cartridge): the cartridge's part goes into the state
        import state_patch, funcdiff
        blob = state_patch.load_blob(a.state)
        for nm, base, path in defaults:
            ovl = funcdiff.overflow(path)
            if ovl: blob = state_patch.patch(blob, ovl)
    if a.state: h.load_state(blob)
    L = h.lib
    if a.install: install_packed(h, a.install, a.orig_dir, a.force_stack)
    for nm, base, path in defaults:
        import lockstep
        mod = open(path, 'rb').read(); orig = open(os.path.join(a.orig_dir, nm + '.BIN'), 'rb').read()
        hh = h
        if a.force_stack:
            class _H2:
                def __getattr__(self, k): return getattr(h, k)
                def read(self, ad, n): return bytes(n) if ad == lockstep.STACK[0] else h.read(ad, n)
            hh = _H2()
        left = lockstep.install(hh, int(base, 16), mod, orig)
        print(f'{nm}: default build installed, left original: {[hex(x) for x in left]}')
    L.retro_sf3prof_dump.restype = C.c_size_t; L.retro_sf3prof_vdp1.restype = C.c_size_t
    L.retro_sf3prof_clock.restype = C.c_int64
    N = 1 << 20
    buf = (C.c_uint32 * (3 * N))()
    vbuf = (C.c_uint32 * (6 * 100000))()
    pad = []
    if a.spin: pad = [('R2', 40), ('L2', 40)]
    if a.pad: pad = [(b, int(n)) for b, n in (s.split(':') for s in a.pad.split(','))]
    seq = [b for b, n in pad for _ in range(n)]
    L.retro_sf3trace_set(128)
    L.retro_sf3prof_dump(0, buf, N); L.retro_sf3prof_dump(1, buf, N); L.retro_sf3prof_vdp1(vbuf, 100000)   # clear
    rec = dict(gf=[], vb=[], clock=[], m=[], s=[], v=[], keys=[])
    for f in range(a.skip + a.frames):
        k = seq[f % len(seq)] if seq else '-'
        h.buttons = {PAD[x] for x in k.split('+')} if k != '-' else set()
        h.run(1)
        n = L.retro_sf3prof_dump(0, buf, N); m = array('I', C.string_at(buf, 12 * n))
        n = L.retro_sf3prof_dump(1, buf, N); s = array('I', C.string_at(buf, 12 * n))
        n = L.retro_sf3prof_vdp1(vbuf, 100000); v = array('I', C.string_at(vbuf, 24 * n))
        if f < a.skip: continue
        rec['m'].append(m); rec['s'].append(s); rec['v'].append(v); rec['keys'].append(k)
        rec['gf'].append(h.r32(a.counter_addr)); rec['vb'].append(h.r32(VBLANK_CNT)); rec['clock'].append(L.retro_sf3prof_clock())
    rec['ram'] = h.read(0x06000000, 0x100000)
    rec['width'] = h.frame[1] if h.frame else 0
    rec['cue'] = a.cue; rec['state'] = a.state
    with gzip.open(a.out, 'wb') as fo: pickle.dump(rec, fo, protocol=4)
    if a.shot: h.screenshot(a.shot)
    print(f'{a.out}: {len(rec["gf"])} V-blanks, game frames {rec["gf"][0]} .. {rec["gf"][-1]}')
    h.close()


def func_starts(ram):
    """H-WRAM function starts: 'sts.l pr,@-r15' (0x4F22), the SH-2 prologue; an address belongs to the nearest push
    before it (leaf functions without one are folded into the function before them)"""
    return [0x06000000 + 2 * i for i in range(len(ram) // 2) if ram[2 * i] == 0x4F and ram[2 * i + 1] == 0x22]


# the modules in memory in a battle map (the others share their load addresses: X022 with X012, X017 with X014 ...)
BATTLE_MODULES = ('1st', 'x002', 'x003', 'x005', 'x006', 'x007', 'x011', 'x012', 'x013', 'x014', 'x015', 'x019')


def decomp_names(root):
    """{address: [names]} from the ORIG(0x...) markers of the S3 decomp (docs/DECOMP): the module functions of the
    S3 engine; modules that share a load address give several names"""
    import re, glob
    out = {}
    pat = re.compile(r'ORIG\(0x([0-9A-Fa-f]{8})\)\s+[^;{=]*?[ *](\w+)\s*\(')
    for fn in glob.glob(os.path.join(root, 'decomp', 's3', '*.c')):
        if not os.path.basename(fn).startswith(BATTLE_MODULES): continue
        try: txt = open(fn, encoding='latin1').read()
        except OSError: continue
        for m in pat.finditer(txt):
            nm = os.path.basename(fn)[:-2] + ':' + m.group(2)
            lst = out.setdefault(int(m.group(1), 16), [])
            if nm not in lst: lst.append(nm)
    return out


def bucket(starts, names=None):
    """the function of an address: the nearest ORIG marker of the decomp at or before it (names given), else the
    nearest push of PR"""
    import bisect
    keys = sorted(names) if names else []
    def of(addr):
        if addr >> 24 != 6: return addr
        if keys:
            i = bisect.bisect_right(keys, addr) - 1
            if i >= 0 and addr - keys[i] < 0x400: return keys[i]
        i = bisect.bisect_right(starts, addr) - 1
        return starts[i] if i >= 0 else 0
    return of


def ranges(text, default):
    return [tuple(int(x, 16) for x in r.split('-')) for r in (text if text is not None else default).split(',') if r]


# the wait loops of 1ST (S3's; the unified image's too): the master polls a flag through a function pointer (0x0600E74E,
# calling the empty 0x0600443C), the slave polls a byte for work (0x06015828)
IDLE_M = '0600E74E-0600E75A,0600443C-0600443E'
IDLE_S = '06015828-0601582F'


def events(v):
    return [tuple(v[i:i + 6]) for i in range(0, len(v), 6)]


def busy(d, idle):
    """(busy, idle) cycles of one V-blank's profile record"""
    t = i = 0
    for j in range(0, len(d), 3):
        t += d[j + 1]
        if any(r0 <= d[j] <= r1 for r0, r1 in idle): i += d[j + 1]
    return t - i, i


def report(a):
    with gzip.open(a.pkz, 'rb') as f: z = pickle.load(f)
    gf, vb = z['gf'], z['vb']
    n = len(gf)
    idle_m, idle_s = ranges(a.idle_m, IDLE_M), ranges(a.idle_s, IDLE_S)
    clk = z['clock']
    period = (clk[-1] - clk[0]) / max(1, n - 1)
    hz = min((26874100.0, CLOCK_HZ), key=lambda h: abs(h / period - 59.94))       # the clock that makes a V-blank 1/59.94 s
    ms = lambda c: 1000.0 * c / hz
    print(f'{z["cue"]}\n{z["state"]}\n{n} V-blanks; V-blank period {period:.0f} cycles = {ms(period):.2f} ms ({hz / 1e6:.4f} MHz); '
          f'V-blank counter +{vb[-1] - vb[0]}')
    if a.counter:      # the game's own frame counter went up
        edges = [i for i in range(1, n) if gf[i] != gf[i - 1]]
        print(f'frames counted by the counter in the run: steps by {sorted(set(gf[i] - gf[i - 1] for i in edges))}')
    else:              # the VDP1 changed frame buffers in this V-blank: a drawn frame was shown
        edges = [i for i in range(n) if any(e[0] == 4 and e[4] for e in events(z['v'][i]))]
    lens = [(edges[j + 1] - edges[j], edges[j]) for j in range(len(edges) - 1)]
    print(f'{len(lens)} complete game frames ({"counter" if a.counter else "VDP1 frame-buffer changes"})')
    hist = {}
    for l, _ in lens: hist[l] = hist.get(l, 0) + 1
    print('V-blanks per game frame:', ', '.join(f'{k}: {v}' for k, v in sorted(hist.items())))
    HITCH = 10                      # V-blanks: a frame this long is a load or a scene change, not a slowdown
    slow = [(l, i) for l, i in lens if 2 < l < HITCH]
    hitch = [(l, i) for l, i in lens if l >= HITCH]
    print(f'slow frames (3-{HITCH - 1} V-blanks): {len(slow)} of {len(lens)} ({100.0 * len(slow) / max(1, len(lens)):.1f} %); '
          f'load / scene hitches (>= {HITCH} V-blanks): {len(hitch)}' + (f' ({", ".join(str(l) for l, _ in hitch)} V-blanks)' if hitch else ''))
    names = decomp_names(os.path.join(HERE, '..'))
    of = bucket(func_starts(z['ram']), names)
    nm = lambda f: ' '.join(names.get(f, []))[:90]
    budget = 2 * period
    print(f'\nper game frame; budget for 30 FPS = 2 V-blanks = {ms(budget):.1f} ms. busy = cycles outside the wait loops '
          f'(master {a.idle_m or IDLE_M}, slave {a.idle_s or IDLE_S}); draw = VDP1 draw start to end:')
    out = []
    for l, i0 in lens:
        ev = [e for i in range(i0, i0 + l) for e in events(z['v'][i])]
        st = [e for e in ev if e[0] == 1]; en = [e for e in ev if e[0] == 2]
        cut = [e for e in ev if e[0] == 4 and e[3] and e[4]]
        tt = lambda e: e[1] | (e[2] << 32)
        dr = ms(tt(en[0]) - tt(st[0])) if st and en and tt(en[0]) >= tt(st[0]) else None
        mb = sum(busy(z['m'][i], idle_m)[0] for i in range(i0, i0 + l)); mi = sum(busy(z['m'][i], idle_m)[1] for i in range(i0, i0 + l))
        sb = sum(busy(z['s'][i], idle_s)[0] for i in range(i0, i0 + l)); si = sum(busy(z['s'][i], idle_s)[1] for i in range(i0, i0 + l))
        out.append(dict(l=l, i0=i0, st=len(st), en=len(en), cut=len(cut), draw=dr, cmds=(en[0][4], en[0][5], en[0][3]) if en else None,
                        mb=ms(mb), mi=ms(mi), sb=ms(sb), si=ms(si)))
    dm = [r['draw'] for r in out if r['draw'] is not None]
    if dm:
        print(f'VDP1 draw time (start to end of one frame\'s list): mean {sum(dm) / len(dm):.1f} ms, longest {max(dm):.1f} ms of the {ms(budget):.1f} ms '
              f'budget; draws cut off by the frame change: {sum(r["cut"] for r in out)}; most commands in a list: '
              f'{max((r["cmds"][2] for r in out if r["cmds"]), default=0)} (polygons+lines+sprites, of which polygons/lines {max((r["cmds"][0] for r in out if r["cmds"]), default=0)})')
    shown = 0
    for r in out:
        if r['l'] <= 2 and shown >= 4 and not a.all: continue
        if r['l'] <= 2: shown += 1
        dd = f'{r["draw"]:5.1f} ms' if r['draw'] is not None else '   -   '
        cm = f'{r["cmds"][0]:4d}p/{r["cmds"][1]:4d}s' if r['cmds'] else '     -     '
        print(f'  @{r["i0"]:4d} gf {gf[r["i0"]]:7d}: {r["l"]:2d} vbl | draws {r["st"]}/{r["en"]}/cut {r["cut"]} {cm} draw {dd} | '
              f'master busy {r["mb"]:6.1f} idle {r["mi"]:5.1f} | slave busy {r["sb"]:5.1f} idle {r["si"]:5.1f} ms')
    # the verdicts
    def avg(rs, k): return sum(r[k] for r in rs if r[k] is not None) / max(1, sum(1 for r in rs if r[k] is not None))
    fast = [r for r in out if r['l'] <= 2]; slw = [r for r in out if 2 < r['l'] < HITCH]
    print(f'\nmeans: {"":10s} master busy | slave busy | draw | frames')
    for name, rs in (('fast (<=2)', fast), ('slow (3-9)', slw)):
        if rs: print(f'       {name:10s} {avg(rs, "mb"):8.1f} ms {avg(rs, "sb"):8.1f} ms {avg(rs, "draw"):6.1f} ms  {len(rs)}')
    for r in slw:
        why = []
        if r['draw'] is not None and r['draw'] > 0.95 * ms(budget): why.append('draw over the budget')
        if r['mb'] > 0.95 * ms(budget): why.append('master over the budget')
        if r['sb'] > 0.95 * ms(budget): why.append('slave over the budget')
        r['why'] = why
    if slw:
        c = {}
        for r in slw: c[', '.join(r['why']) or 'none over the budget alone'] = c.get(', '.join(r['why']) or 'none over the budget alone', 0) + 1
        print('slow frames by cause:', '; '.join(f'{k}: {v}' for k, v in sorted(c.items())))

    def frame_prof(which, idle, i0, l):
        acc = {}
        for i in range(i0, i0 + l):
            d = z[which][i]
            for j in range(0, len(d), 3):
                ad = d[j]
                if any(r0 <= ad <= r1 for r0, r1 in idle): continue
                f = of(ad)
                acc[f] = acc.get(f, 0) + d[j + 1]
        return acc
    for name, which, idle in (('master', 'm', idle_m), ('slave', 's', idle_s)):
        fast_p, slw_p = {}, {}
        for l, i0 in lens:
            if l >= HITCH: continue
            tgt = fast_p if l <= 2 else slw_p
            for f, c in frame_prof(which, idle, i0, l).items(): tgt[f] = tgt.get(f, 0) + c
        nf, ns = max(1, len(fast)), max(1, len(slw))
        if not slw: slw_p, ns = fast_p, nf
        keys_ = sorted(set(fast_p) | set(slw_p), key=lambda f: -(slw_p.get(f, 0) / ns - fast_p.get(f, 0) / nf))
        print(f'\n{name}: busy cycles per game frame by function, largest excess in slow frames first (fast frames {nf}, slow frames {len(slw)}; the function = the nearest decomp marker, else the nearest push of PR)')
        for f in keys_[:a.top]:
            print(f'  0x{f & 0xFFFFFFFF:08X}: slow {slw_p.get(f, 0) / ns:10.0f}  fast {fast_p.get(f, 0) / nf:10.0f}  diff {slw_p.get(f, 0) / ns - fast_p.get(f, 0) / nf:+10.0f}  {nm(f)}')
        if which == 'm' and slw:
            fm = {f: c / nf for f, c in fast_p.items()}
            dom = {}
            for r in slw:
                pr = frame_prof('m', idle, r['i0'], r['l'])
                f = max(pr, key=lambda k: pr[k] - fm.get(k, 0))
                d = dom.setdefault(f, [0, 0.0, 0.0]); d[0] += 1; d[1] += pr[f] - fm.get(f, 0); d[2] += r['mb']
            print(f'\nslow frames by their largest master excess (function: frames, mean excess cycles, mean master busy ms):')
            for f, (cnt, ex, mbs) in sorted(dom.items(), key=lambda kv: -kv[1][0]):
                print(f'  0x{f & 0xFFFFFFFF:08X} {nm(f):50s} {cnt:3d} frames, excess {ex / cnt:9.0f}, master busy {mbs / cnt:5.1f} ms')


def main():
    ap = argparse.ArgumentParser()
    sub = ap.add_subparsers(dest='cmd', required=True)
    r = sub.add_parser('run'); r.add_argument('cue'); r.add_argument('state'); r.add_argument('out')
    r.add_argument('--frames', type=int, default=600); r.add_argument('--skip', type=int, default=0)
    r.add_argument('--spin', action='store_true'); r.add_argument('--pad'); r.add_argument('--shot')
    r.add_argument('--cart', default='Extended RAM (4MB)'); r.add_argument('--core', default=PROF_CORE)
    r.add_argument('--counter-addr', type=lambda x: int(x, 0), default=GAME_FRAME)
    r.add_argument('--install', help='a packed hybrid build dir (build_modules.py --pack): its modules written into the state first')
    r.add_argument('--force-stack', action='store_true', help='--install without the stack check (stale return addresses keep functions original)')
    r.add_argument('--orig-dir', default='P:/Projects/Modding - SF3 Project/Work/S3', help='the original modules for --install')
    r.add_argument('--install-default', help='NAME:BASE:HYBRID.BIN[,...]: default builds (code in the slots, overflow in the cartridge: build_modules.py without --pack) installed as lockstep.py does, after --install')
    p = sub.add_parser('report'); p.add_argument('pkz'); p.add_argument('--top', type=int, default=12)
    p.add_argument('--all', action='store_true'); p.add_argument('--idle-m'); p.add_argument('--idle-s'); p.add_argument('--counter', action='store_true')
    a = ap.parse_args()
    run(a) if a.cmd == 'run' else report(a)


if __name__ == '__main__':
    main()
