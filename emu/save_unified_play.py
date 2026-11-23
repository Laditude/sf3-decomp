"""The unified save in real play on an S3 image built with SAVE_UNIFIED (emu/alltest_build.py definitive with
ALLTEST_EXTRA=SAVE_UNIFIED): the user's real S3 saves (game_lockstep's story points) each written into an internal backup
RAM image, the image booted and the save loaded by the game's own loader (Gabriel's room, X032's file menu, Continue:
an original S3 file, which the unified build loads as it is); after the load the logic in RAM (the game state, flags,
depot, deals, friendship, the 60 character records) against the save's own bytes.

    python -I emu/save_unified_play.py IMAGE.cue OUT [--points early,mid,late] [--frames 9000]

Writes OUT/<point>.state (the game after the load) and prints one line a point."""
import os, sys, struct, argparse, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import game_lockstep as G

REGIONS = [('game state', 0x06030C50, 12, 0x1A0), ('flags', 0x06030FA0, 0x1AC, 0x200), ('depot', 0x060311A0, 0x3AC, 0x100),
           ('deals', 0x06030DF0, 0x4AC, 0x100), ('friendship', 0x060304E0, 0x5AC, 0x6EA), ('characters', 0x06033BE0, 0x35D8, 0x2940)]
# not compared: the play time (game state +4..+7, counted on), +0xFD (the Saturn's sound setting), +0x10..+0x27 (the
# scene's own words once it runs), flags 0x200-0x2FF (the scene's)
SKIP = set(range(0x06030C54, 0x06030C58)) | {0x06030C50 + 0xFD} | set(range(0x06030C60, 0x06030C78)) | set(range(0x06030FE0, 0x06031000))


def main():
    from libretro_host import Host
    from beetle import sections, be16_words
    ap = argparse.ArgumentParser()
    ap.add_argument('image'); ap.add_argument('out')
    ap.add_argument('--points', default='early,mid,late'); ap.add_argument('--frames', type=int, default=9000)
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    bad = 0
    for pt in a.points.split(','):
        fname, rec = G.POINTS[pt]
        stored, save = G.raw_records(os.path.join(G.WORK, 'incoming', 'saves_2026-11-02', fname))[rec]
        d = tempfile.mkdtemp(prefix='bram_', dir=os.environ.get('TMP'))
        open(os.path.join(d, os.path.splitext(os.path.basename(a.image))[0] + '.bkr'), 'wb').write(G.bkr(stored))
        st = os.path.join(a.out, pt + '.state')
        G.boot(a.image, d, a.frames, st)
        hi = be16_words(sections(st)['MAIN']['WorkRAMH'])
        out = []
        for name, ram, off, n in REGIONS:
            got, want = hi[ram - 0x06000000:ram - 0x06000000 + n], save[off:off + n]
            diff = [ram + i for i in range(n) if got[i] != want[i] and ram + i not in SKIP]
            if name == 'characters':
                by = sorted({(x - ram) % 0xB0 for x in diff})
                out.append(f'{name}: {len(diff)} bytes differ' + (f' (record offsets {[hex(o) for o in by[:8]]})' if diff else ''))
            else:
                out.append(f'{name}: {len(diff)} bytes differ' + (f' ({[hex(x) for x in diff[:6]]})' if diff else ''))
            bad += bool(diff)
        word = int.from_bytes(hi[0x30C50:0x30C54], 'big')
        print(f'{pt} ({fname} {rec}, the save\'s scene {struct.unpack_from(">H", save, 12 + 0x10)[0]}): word {word:#x}; '
              + '; '.join(out), flush=True)
    print('PASS' if not bad else f'FAIL ({bad})')
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
