"""Who runs, reads or calls the tail of x007_player_turn's original slot (rf5, 2 Dec 2026).

The free-space rule: room claimed free must be checked for READS too. x007.c places five HELPER functions in the dead tail of
x007_player_turn's slot (0x06058030 .. 0x060583E0, over the original's code 0x06057F64-0x06058528: the original player turn's own body).
This runs the ORIGINAL S3 image (translation-only disc) from battle states on the tracing core and reports, for the range LO-HI:
  - the instructions the master executed in it, and the jumps / calls into it from outside the player turn (edges: site, target),
  - the master's data reads (PC-relative literal loads are not marked by the core: the function's own pools stay out; any other
    read of the range is a table or another function's pointer: the log gives the reading instruction),
  - the slave's and DMA's reads.
In the original every executed instruction there belongs to the player turn (a body, entered from its own start), and nothing else
reads or jumps in: then the compiled player turn (shorter, ending 0x06057F64) leaves the tail dead.

    python -I emu/rf5_tail_reads.py OUT.txt IMAGE.cue FRAMES STATE [STATE ...]
Exit 0: no read by an instruction, no slave or DMA read, no call or jump from outside the player turn (0x06057418-0x06058528) into LO-HI. Needs the tracing core
(P:/sf3-toolchain/beetle-saturn-writes)."""
import sys, os, ctypes as C

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import libretro_host as LH

CORE = os.environ.get('SF3_WRITES_CORE', 'P:/sf3-toolchain/beetle-saturn-writes/mednafen_saturn_writes_libretro.dll')
LO, HI = 0x06058020, 0x06058528          # the helpers' range (x007_face_turn .. the end of the slot)
PT_LO, PT_HI = 0x06057418, 0x06058528    # the original x007_player_turn's slot
FLAGS = 1 | 2 | 8 | 16 | 32              # edges, coverage, master reads, slave coverage and reads, DMA reads
PADS = ['B', 'DOWN', 'B', 'UP', 'B', 'RIGHT', 'B', 'LEFT', 'A', 'B', 'B']   # confirm-heavy: commands, moves, targets (A = cancel)


def main():
    out, img, frames, states = sys.argv[1], sys.argv[2], int(sys.argv[3]), sys.argv[4:]
    h = LH.Host(CORE)
    L = h.lib
    L.retro_sf3trace_set.argtypes = [C.c_uint]
    L.retro_sf3trace_reads.restype = C.c_void_p; L.retro_sf3trace_reads.argtypes = [C.c_uint]
    L.retro_sf3trace_coverage.restype = C.c_void_p
    L.retro_sf3trace_edges.restype = C.c_size_t; L.retro_sf3trace_edges.argtypes = [C.c_void_p, C.c_size_t]
    L.retro_sf3trace_readlog_window.argtypes = [C.c_uint32, C.c_uint32]
    L.retro_sf3trace_readlog.restype = C.c_size_t; L.retro_sf3trace_readlog.argtypes = [C.c_void_p, C.c_size_t, C.c_uint]
    h.load_game(img)
    lines = ['original image %s, range 0x%08X-0x%08X, player turn slot 0x%08X-0x%08X, %d frames per state' % (img, LO, HI, PT_LO, PT_HI, frames)]
    L.retro_sf3trace_reset(); L.retro_sf3trace_readlog_window(LO, HI); L.retro_sf3trace_set(FLAGS)
    rbuf = (C.c_uint32 * 3000)()
    log = []
    for st in states:
        h.load_state(st)
        gs = h.r32(0x0602A054)
        scene = (h.r16(gs + 0x10), h.r16(gs + 0x12), 'battle', h.r16(gs + 24)) if 0x06000000 <= gs < 0x06100000 else None
        k = 0
        for f in range(0, frames, 24):
            h.buttons = {LH.PAD[PADS[k % len(PADS)]]}
            h.run(4); h.buttons = set(); h.run(20); k += 1
        n = L.retro_sf3trace_readlog(C.addressof(rbuf), 1000, 1)
        log += [tuple(rbuf[3 * i:3 * i + 3]) for i in range(n)]
        lines.append('state %s: scene %s at the start; scene now %s' % (os.path.basename(st), scene, (h.r16(gs + 0x10), h.r16(gs + 0x12), 'battle', h.r16(gs + 24)) if scene else None))
    bad = 0
    # executed instructions in the range (the master): bit = (addr >> 1) & 7 of byte (addr - 0x06000000) >> 4
    cov = C.string_at(L.retro_sf3trace_coverage(), 0x10000)

    def run_at(a): return cov[(a - 0x06000000) >> 4] >> ((a >> 1) & 7) & 1
    ex = [a for a in range(LO, HI, 2) if run_at(a)]
    entered = bool(run_at(PT_LO))
    lines.append('player turn entered (its first instruction 0x%08X executed): %s' % (PT_LO, entered))
    lines.append('master instructions executed in the range: %d halfwords, first 0x%08X last 0x%08X' % (len(ex), ex[0] if ex else 0, ex[-1] if ex else 0))
    # edges: jumps and calls into the range from outside the player turn's slot
    eb = (C.c_uint32 * (4 * 20000))()
    ne = L.retro_sf3trace_edges(C.addressof(eb), 20000)
    ins = []
    for i in range(min(ne, 20000)):
        site, tg, kind, cnt = eb[4 * i:4 * i + 4]
        if LO <= tg < HI:
            ins.append((site, tg, kind, cnt))
    outside = [e for e in ins if not PT_LO <= e[0] < PT_HI]
    lines.append('jumps/calls with a target in the range: %d (from the player turn itself %d, from outside %d)' % (len(ins), len(ins) - len(outside), len(outside)))
    for e in outside[:20]:
        lines.append('  OUTSIDE site 0x%08X target 0x%08X kind %d count %d' % e)
    bad += len(outside)
    # data reads
    names = ('master', 'slave', 'DMA', 'block copy')
    for who in range(4):
        bm = C.string_at(L.retro_sf3trace_reads(who), 0x20000)
        m = [a for a in range(LO, HI) if bm[(a - 0x06000000) >> 3] >> (a & 7) & 1]
        lines.append('%s data reads in the range: %d bytes %s' % (names[who], len(m), ('0x%08X-0x%08X' % (m[0], m[-1])) if m else ''))
        if who: bad += len(m)               # the master's reads are judged by the instruction (the log below)
    seen = {}
    for pc, ad, nb in log: seen.setdefault((pc, ad, nb), 0); seen[(pc, ad, nb)] += 1
    lines.append('master read log (instruction, address, bytes): %d distinct' % len(seen))
    for (pc, ad, nb), c in sorted(seen.items())[:40]:
        lines.append('  pc 0x%08X read 0x%08X (%d bytes) x%d%s' % (pc, ad, nb, c, '' if PT_LO <= pc < PT_HI else '   <- OUTSIDE the player turn'))
        if not PT_LO <= pc < PT_HI: bad += 1
    lines.append('RESULT %s' % ('PASS' if not bad else 'FAIL (%d)' % bad))
    open(out, 'w', encoding='utf-8').write('\n'.join(lines) + '\n')
    print('\n'.join(lines), flush=True)
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
