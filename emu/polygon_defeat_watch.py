"""The polygon defeat's work area, checked in play (gt1, 6 Dec 2026; OPT_POLYGON_DEFEAT, docs/RAM_SLACK.md): does anything read or
write a work-RAM range from a combat scene's start until the battle map's set-up writes it again? A battle is played from a state
(the player's units AI-led, confirm tapped, as emu/combat_shots.py), on the tracing core with every read mark and the write log
(emu/range_watch.py's flags). At each combat scene's start (X013's first bytes no longer its code: ENGINE_NOTES "During a combat
scene") the marks start over; the scene's part ends at the first write into the range or when X013 is back. Then the battle map's
part (the marks from zero again) runs until the first write into the range (its writer's PC kept: the map's set-up rewriting it)
or the next scene. Each scene's lines: its frames, the attacker and target, every read of the range by the master, the slave and
DMA in each part (none in the scene's part, and none on the map before the map writes it: what a scene leaves there is never
read), and the first writes.

    python -I emu/polygon_defeat_watch.py IMAGE.cue STATE OUT.txt [--lo 0x060B2000] [--hi 0x060B3B00] [--frames 12000] [--scenes 8]

Exit status 0: no scene's part read or wrote the range, and the map read nothing of it before writing it."""
import os, sys, argparse, ctypes as C
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(HERE, '..', 'tools', 'randomizer'))
from libretro_host import Host                         # noqa: E402
from smoke_run import track1, RECORDS, BATTLE          # noqa: E402

CORE = os.environ.get('SF3_WRITES_CORE', 'P:/sf3-toolchain/beetle-saturn-writes/mednafen_saturn_writes_libretro.dll')
FLAGS = 2 | 8 | 16 | 32 | 64           # coverage, master reads, slave coverage and reads, DMA reads, the write log (range_watch.py)
ATTACKER, TARGET, X013 = 0x06087E84, 0x06087E98, 0x06080000


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('cue'); ap.add_argument('state'); ap.add_argument('out')
    ap.add_argument('--lo', type=lambda s: int(s, 0), default=0x060B2000)
    ap.add_argument('--hi', type=lambda s: int(s, 0), default=0x060B3B00)
    ap.add_argument('--frames', type=int, default=12000); ap.add_argument('--scenes', type=int, default=8)
    a = ap.parse_args()
    import s3_swap
    disc = s3_swap.Disc(track1(a.cue))
    tag = next(t for t, f in BATTLE.items() if f in disc.files)
    code = disc.read('X013.BIN')[:16]
    h = Host(CORE, saves=os.path.join(os.path.dirname(os.path.abspath(a.out)), 'bram_watch'))
    h.load_game(a.cue); h.load_state(a.state)
    L = h.lib
    L.retro_sf3trace_set.argtypes = [C.c_uint]
    L.retro_sf3trace_reads.restype = C.c_void_p; L.retro_sf3trace_reads.argtypes = [C.c_uint]
    L.retro_sf3trace_copier.argtypes = [C.c_uint32, C.c_uint32, C.c_uint]
    L.retro_sf3trace_writelog.restype = C.c_size_t; L.retro_sf3trace_writelog.argtypes = [C.c_void_p, C.c_size_t, C.c_uint]
    L.retro_sf3trace_writelog_window.argtypes = [C.c_uint32, C.c_uint32]
    buf = (C.c_uint32 * (5 * (1 << 16)))()
    L.retro_sf3trace_copier(0x06011740, 0x06011878, 1)

    def arm():
        L.retro_sf3trace_reset(); L.retro_sf3trace_writelog_window(a.lo, a.hi); L.retro_sf3trace_set(FLAGS)
        L.retro_sf3trace_writelog(C.addressof(buf), 1 << 16, 1)

    def reads():
        out = []
        for i, k in enumerate(('master', 'slave', 'DMA')):
            bm = C.string_at(L.retro_sf3trace_reads(i), 0x20000)
            m = [x for x in range(a.lo, a.hi) if bm[(x - 0x06000000) >> 3] >> ((x - 0x06000000) & 7) & 1]
            if m: out.append(f'{k} reads {len(m)} bytes 0x{m[0]:08X}-0x{m[-1]:08X}')
        return out

    arm()
    lines = [f'image {a.cue}; state {a.state}; range 0x{a.lo:08X}-0x{a.hi:08X}']
    inside, scenes, part, bad, start, info = False, 0, None, 0, 0, ''
    for f in range(a.frames):
        h.buttons = {0} if f % 40 in range(20, 24) else set()
        if f % 30 == 0:
            for c in range(60):
                r = RECORDS[tag] + 0xB0 * c
                if h.read(r + 0x99, 1)[0] and h.read(r + 0x97, 1)[0] == 0 and h.r16(r + 0x82): h.write(r + 0x96, b'\x01')
        h.run(1)
        now = h.read(X013, 16) != code
        n = L.retro_sf3trace_writelog(C.addressof(buf), 1 << 16, 1)
        w = [tuple(buf[5 * i:5 * i + 5]) for i in range(min(n, 1 << 16))]
        w = [x for x in w if a.lo <= (x[2] | 0x06000000) < a.hi]
        if now and not inside:
            if part == 'after':
                rd = reads()
                lines.append(f'  after it: no write before the next scene; ' + ('; '.join(rd) or 'no read'))
                bad += bool(rd)
            if scenes >= a.scenes: break
            scenes += 1; arm(); part, start = 'combat', f
            info = f'scene {scenes} (frame {f}): attacker {h.r32(ATTACKER)}, target {h.r32(TARGET)}'
            w = []
        elif part in ('combat', 'after') and w:
            rd = reads()
            pcs = sorted({x[1] for x in w})
            lines.append(f'{info if part == "combat" else "  after it"}: {f - start} frames to the first write; ' +
                         ('; '.join(rd) or 'no read') + f'; first writes {len(w)} by pc ' + ', '.join(f'0x{p:08X}' for p in pcs[:6]))
            bad += bool(rd) + (part == 'combat'); part = None
        if inside and not now and part == 'combat':
            rd = reads()
            lines.append(f'{info}: {f - start} frames, no write until X013 came back; ' + ('; '.join(rd) or 'no read'))
            bad += bool(rd)
            arm(); part, start = 'after', f            # then the battle map's part: until its first write (the map's set-up)
        inside = now
        if f % 500 == 0: print(f'frame {f}, scenes {scenes}', flush=True)
    if part == 'after':
        rd = reads()
        lines.append(f'  after it: no write by the run\'s end; ' + ('; '.join(rd) or 'no read')); bad += bool(rd)
    lines.append(f'{f + 1} frames, {scenes} combat scenes, {bad} with a read or write in the range before the map wrote it')
    open(a.out, 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')
    print('\n'.join(lines))
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
