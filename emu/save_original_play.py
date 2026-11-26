"""An original S1 or S2 save continued on a Standalone image built with SAVE_UNIFIED (docs/SAVE_FORMAT.md 11.3, 3: stage c,
the widening), in real play (Beetle): the user's real file, as the original disc wrote it, the only file in the internal
backup RAM; the image booted from power-on: Start in its title (scene 2) every 120 frames from frame 900, then the
Saturn's A 4 frames in 40 (SF3PC's boot_standalone; 26 Nov 2026: before, scene 43.4, the attract before the title, was
taken for a new game): the file menu's Continue, the file. Checked when the file's scene starts:
- X032's list record of the file (its leader's name and level from the original's +0x23F8, as the original lists it);
- the logic in RAM against tools/save_unified.py's model of the widening (`widen`: the file's records moved from +0x23F8
  to +0x35D8, its items with the registry's ids, the depot and deals in the build's counts), region by region as
  emu/save_unified_play.py compares (the play time, the scene's own words and flags left out). The characters past the
  file's own (S1 21, S2 40) are the game's (the build's new game at power-on), so the model takes them from RAM.

    python -I emu/save_original_play.py IMAGE.cue OUT --bram SAVES.bin --file SFORCE31_01 [--frames 30000]

SAVES.bin: a backup RAM image from Work/saves (internal .bkr, or the external cartridge's 1 MB dump); the file is copied
into a fresh internal memory as it is (no conversion), the image runs without a cartridge. Writes OUT/report.txt,
OUT/loaded.state (the first frame of the file's scene), OUT/*.png. Exit 0 when every region equals the model."""
import os, sys, struct, argparse, tempfile
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')   # (a queued job from a worktree has none)
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'tools'))
import save_unified as U
import save_stages_play as P
from save_unified_play import REGIONS, SKIP

GS_PTR, LIST = 0x0602A054, None
SAT_A = 'B'                     # libretro's RetroPad B is the Saturn's A (confirm) on Beetle; RetroPad A is the Saturn's B


def image_file(cue, name):
    """a file of the image's root (its bytes), for the build's own X002"""
    sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'tools', 'disc'))
    sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'tools', 'text'))
    import iso, x5lib
    disc = iso.Iso(x5lib.track1(cue))
    e = next((e for e in disc.walk() if e['name'].split('/')[-1] == name), None)
    return disc.read(e['lba'], e['size']) if e else None


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('image'); ap.add_argument('out')
    ap.add_argument('--bram', required=True); ap.add_argument('--file', required=True)
    ap.add_argument('--frames', type=int, default=30000)
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    from libretro_host import Host, PAD, POKE_CORE
    import banks_s1test as T
    lines = []
    def say(t):
        lines.append(t); print(t, flush=True)
    f = next((f for f in U.bram_files(open(a.bram, 'rb').read()) if f['name'] == a.file), None)
    if not f: sys.exit(f'{a.file}: not in {a.bram}')
    orig = f['data']
    word, scene = struct.unpack_from('>I', orig, 8)[0], struct.unpack_from('>h', orig, 12 + 0x10)[0]
    digit = (orig[11] >> 4) & 15
    say(f'backup RAM: the user\'s real {a.file} from {os.path.basename(a.bram)} as the original wrote it ({len(orig)} bytes, '
        f'word {word:#x}, scene {scene}, the size its word names: {len(orig) == U.ORIG_SIZE.get(digit)}), the only file')
    saves = tempfile.mkdtemp(prefix='bram_', dir=os.environ.get('TMP'))
    open(os.path.join(saves, os.path.splitext(os.path.basename(a.image))[0] + '.bkr'), 'wb').write(
        P.bram_image([(f['name'].encode(), f['comment'], f['date'], orig)]))
    h = Host(core=POKE_CORE, options={'beetle_saturn_cart': 'None'}, saves=saves)
    h.load_game(a.image)
    k = [0]
    def shot(n):
        try: h.screenshot(os.path.join(a.out, f'{k[0]:02d}_{n}.png'))
        except Exception: pass
        k[0] += 1
    def run(n, b=()):
        for _ in range(n): h.buttons = {PAD[x] for x in b}; h.run(1)
    # (26 Nov 2026, SF3PC's request 28) the Standalone's boot as SF3PC's p5_story boot_standalone: X002's 43 runs before
    # the title as well (the attract, 43.4), so 43 is a new game only after the title (scene 2: the film, then the
    # title) was left; Start only in the title, from frame 900 every 120 frames; then the Saturn's A (RetroPad B, as
    # libretro names Beetle's pad: B = the Saturn's A, A = its B) 4 frames in 40 through the file menu (Continue is
    # first when a file is there)
    last, at, scenes, title, left = None, None, [], False, False
    for fr in range(a.frames):
        w = T.where(h)
        sc = w[1] if w else None
        if sc == 2: title = True
        if title and sc not in (0, 2, None): left = True
        if not left: b = ('START',) if sc == 2 and fr >= 900 and fr % 120 in range(60, 64) else ()
        else: b = (SAT_A,) if fr % 40 in range(20, 24) else ()
        run(1, b)
        w = T.where(h)
        if w and w != last:
            last = w; scenes.append((fr, w[1], w[2])); say(f'frame {fr}: table {w[0]:08X} scene {w[1]} entry {w[2]}')
            shot(f'scene_{w[1]}_{w[2]}')
            if w[1] == 43 and left: say('a new game began (scene 43 after the title): the file was not continued'); break
            if w[1] == scene and left: at = fr; break
    if at is None:
        say(f'NOT LOADED: the file\'s scene {scene} was not reached in {a.frames} frames')
        open(os.path.join(a.out, 'report.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')
        return 1
    open(os.path.join(a.out, 'loaded.state'), 'wb').write(h.state_bytes())
    gs = h.r32(GS_PTR)
    say(f'loaded: the file\'s scene {scene} at frame {at}; the game state\'s word {h.r32(gs):#x} (the file\'s {word:#x})')
    # the model: the file widened (the characters past the file's from RAM, the build's new game's), X002's rare index
    # from the image's own X002 (its item rows are data: the relink keeps them in place)
    x002 = image_file(a.image, 'X002.BIN')
    chars = h.read(0x06033BE0, U.CHAR_N * U.REC)
    model = U.widen(orig, chars, U.rare_index(x002))
    ok = True
    for name, ram, off, n in REGIONS:
        got = h.read(ram, n)
        diff = [i for i in range(n) if got[i] != model[off + i] and ram + i not in SKIP]
        ok &= not diff
        say(f'  {name}: {n} bytes, ' + ('equal to the model' if not diff else
            f'{len(diff)} differ, first at {ram + diff[0]:08X} (file +{off + diff[0]:#x}): RAM {got[diff[0]]:#04x}, model '
            f'{model[off + diff[0]]:#04x}'))
    own = 40 if digit == 2 else 21
    name = lambda c: h.read(0x06033BE0 + U.REC * c, 15).split(bytes(1))[0].decode('ascii', 'replace')
    say(f'  the file\'s characters 0-{own - 1} in RAM at 0x06033BE0 (S3\'s layout), the first three: '
        + ', '.join(name(c) for c in (0, 1, 2)))
    say('PASS: the original file was widened before X002 read S3\'s layout' if ok else
        'FAIL: RAM differs from the widened file')
    open(os.path.join(a.out, 'report.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')
    return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main())
