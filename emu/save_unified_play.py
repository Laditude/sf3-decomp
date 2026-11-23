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
sys.path.insert(0, os.path.join(os.path.dirname(HERE), "tools"))
import save_unified as U

REGIONS = [('game state', 0x06030C50, 12, 0x1A0), ('flags', 0x06030FA0, 0x1AC, 0x200), ('depot', 0x060311A0, 0x3AC, 0x100),
           ('deals', 0x06030DF0, 0x4AC, 0x100), ('friendship', 0x060304E0, 0x5AC, 0x6EA), ('characters', 0x06033BE0, 0x35D8, 0x2940)]
# not compared: the play time (game state +4..+7, counted on), +0xFD (the Saturn's sound setting), +0x10..+0x27 (the
# scene's own words once it runs), flags 0x200-0x2FF (the scene's)
SKIP = set(range(0x06030C54, 0x06030C58)) | {0x06030C50 + 0xFD} | set(range(0x06030C60, 0x06030C78)) | set(range(0x06030FE0, 0x06031000))     | {0x06030FC1}                                     # flags 0x108-0x10F (the scene's, as banks_s1test's save check)


def cycle(a, pt):
    """the point's game after the load (early: the flagship church, the save made at the priest, so the game resumes in
    his menu): Save through his menu (Save, "make a record?" Yes, New, the Saturn's memory), the save buffer's mark and
    size read; then a power cycle, the title input again until the game is loaded (Continue: the newest record first),
    the file that loaded (the system bytes' name) and the logic in RAM against the logic at the save"""
    from libretro_host import Host, PAD, POKE_CORE
    import lockstep, npc_visit, scene_states
    st = os.path.join(a.out, pt + '.state')
    fname, rec = G.POINTS[pt]
    stored, save = G.raw_records(os.path.join(G.WORK, 'incoming', 'saves_2026-11-02', fname))[rec]
    d = tempfile.mkdtemp(prefix='bram_', dir=os.environ.get('TMP'))
    open(os.path.join(d, os.path.splitext(os.path.basename(a.image))[0] + '.bkr'), 'wb').write(G.bkr(stored))
    h = Host(core=POKE_CORE, options={'beetle_saturn_cart': 'Extended RAM (4MB)'}, saves=d)
    h.load_game(a.image)
    h.load_state(open(st, 'rb').read()); h.run(1)
    def run(n, b=()):
        for _ in range(n): h.buttons = {PAD[x] for x in b}; h.run(1)
    def press(b, wait): run(3, (b,)); run(wait)
    def settle(limit=3000, idle=40):
        n = 0
        for f in range(limit):
            s = npc_visit.text_state(h)
            run(1, ('B',) if s else ())
            n = 0 if s else n + 1
            if n >= idle: return f
        return None
    def shot(n):
        try: h.screenshot(os.path.join(a.out, f'{pt}_{n}.png'))
        except Exception: pass
    ok_all = True
    for rnd in (1, 2):                                       # 2: the game saved by this image, loaded again
        settle(); shot(f'r{rnd}_menu')                                  # the priest's menu (Revive first)
        press('DOWN', 20); press('B', 10)                       # Save: "make a record?"
        settle(); shot(f'r{rnd}_records')
        saved = [h.read(x, n) for x, n in lockstep.LOGIC]
        bufw = h.r32(0x06097C54)
        for t in range(40):                                     # New, then the memory: B until the buffer holds the
            press('B', 90)                                      # mark (the save made; each menu takes its time to open)
            if 0x06000000 <= bufw < 0x06100000 and h.read(bufw + U.MARK_AT, 4) == b'SF3D' and h.r32(bufw + 4): break
        run(200); shot(f'r{rnd}_saving')
        settle(); shot(f'r{rnd}_saved')
        buf = h.r32(0x06097C54)
        head = h.read(buf, 12) if 0x06000000 <= buf < 0x06100000 else bytes(12)
        mark = h.read(buf + U.MARK_AT, 4) if 0x06000000 <= buf < 0x06100000 else b''
        size = struct.unpack('>I', head[:4])[0] + 8
        print(f'  {pt}: saved: buffer {buf:#x}, word {struct.unpack(">I", head[8:12])[0]:#x}, size {size}, mark {mark!r}', flush=True)
        want = h.r16(h.r32(scene_states.GS) + 0x10)          # the scene the game was saved in
        h.lib.retro_reset()
        loaded, g, raw, last, stall = None, 0, None, [None], 0
        for f in range(12000):
            gs = h.r32(scene_states.GS)
            scene = h.r16(gs + 0x10) if 0x06000000 <= gs < 0x06100000 else 0
            if g > 900 and scene == want: loaded = f; break
            if scene != last[0]:
                print(f'    frame {f} (game frame {g}): scene {scene} entry {h.r16(gs + 0x12) if 0x06000000 <= gs < 0x06100000 else 0}', flush=True)
                last[0] = scene
            if f % 1500 == 0: shot(f'r{rnd}_reset_{f}')
            h.buttons = {PAD['B']} if g % 20 in range(10, 13) else set()
            if g > 900 and scene < 1 and g % 120 in range(60, 64): h.buttons = h.buttons | {PAD['START']}   # (not in Gabriel's room: Start there leaves the file menu)
            h.run(1)
            cur = h.r32(lockstep.GAME_FRAME)
            dd = 0 if raw is None else (cur - raw) & 0xFFFFFFFF
            raw = cur
            g += dd if dd <= 8 else 1
            stall = 0 if dd else stall + 1                       # (as game_lockstep.boot: frames with no game frame count too)
            if stall >= 8 and stall % 2 == 0: g += 1
        run(60); shot(f'r{rnd}_continued')
        sysb = h.r32(0x0602A060)
        name = h.read(sysb, 11).split(bytes(1))[0] if 0x06000000 <= sysb < 0x06100000 else b''
        now = [h.read(x, n) for x, n in lockstep.LOGIC]
        out = []
        for (x, n), s, b, nm in zip(lockstep.LOGIC, saved, now, ('characters', 'monsters', 'game state', 'flags')):
            dif = [x + i for i in range(n) if s[i] != b[i] and x + i not in SKIP]
            if nm == 'monsters': continue
            if nm == 'characters':
                by = sorted({(y - x) % 0xB0 for y in dif})
                out.append(f'{nm}: {len(dif)} bytes differ' + (f' (record offsets {[hex(o) for o in by[:10]]})' if dif else ''))
            else:
                out.append(f'{nm}: {len(dif)} bytes differ' + (f' ({[hex(y) for y in dif[:6]]})' if dif else ''))
        ok = loaded is not None and mark == b'SF3D' and size == U.size() and not any('characters: 0' not in o and o.startswith('characters') for o in out)
        print(f'  {pt} round {rnd}: after the power cycle the game loaded at frame {loaded} from {name!r}; ' + '; '.join(out), flush=True)
        names = sorted({(y - lockstep.LOGIC[0][0]) // 0xB0 for y in [lockstep.LOGIC[0][0] + i for i in range(60 * 0xB0) if saved[0][i] != now[0][i] and i % 0xB0 < 15]})
        print(f'    round {rnd}: names differ for characters {names}' + (f'; e.g. {names[0]}: {saved[0][names[0] * 0xB0:names[0] * 0xB0 + 14]!r} -> {now[0][names[0] * 0xB0:names[0] * 0xB0 + 14]!r}' if names else ''), flush=True)
        ok_all &= ok if rnd == 2 else (loaded is not None and mark == b'SF3D' and size == U.size() and not set(names) & {0, 7, 20})
    return ok_all


def main():
    from libretro_host import Host
    from beetle import sections, be16_words
    ap = argparse.ArgumentParser()
    ap.add_argument('image'); ap.add_argument('out')
    ap.add_argument('--points', default='early,mid,late'); ap.add_argument('--frames', type=int, default=9000)
    ap.add_argument('--cycle', help='a point whose game is saved again and continued after a power cycle (early: at the priest)')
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
    if a.cycle:
        bad += not cycle(a, a.cycle)
    print('PASS' if not bad else f'FAIL ({bad})')
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
