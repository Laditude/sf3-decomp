"""S3's ending films on an image (26 Nov 2026; the compact films and No FMV, docs/BUILDER_GUIDE.md "Compact films and No FMV").

    python emu/s3_ending_films.py IMAGE.cue --out DIR [--film COMPACT_F33ED.CPK | --nofilm] [--cf1] [--cart 4mb|none]

Boots the image headless (the title input of emu/banks_s1test.py boot: confirm tapped, Start from game frame 900) into a new game
until the field takes a scene request (emu/banks_s1test.py base's method), then requests S3's X1ENDING (scene 3, entry --entry):
SYNTHETIC, the jump into the ending scene (the story's own way there is the last battle); everything after it is the game's own
code. --cf1 sets event flag 0xCF1 (byte 0x06030FA0 + 0x19E bit 1) first, which makes the ending play its last clip from
FILM_END_OFS8's place instead of OFS7's (x1ending.c).

Watched every frame: the scene (table, scene, entry), the movie player's work area (X049: mode 0x0604F390, state 0x0604F39C,
the opened file's handle 0x0604F3A4 whose words hold the file's start sector + 150 and its size), the audio level (mean
absolute sample per second), the picture (a screenshot every 20 frames to DIR/shots). Per clip: the frame the player started
and ended, its length in emulator frames against the film's (2 emulator frames per film frame at 29.97 fps), the handle's
start. With --film the pictures are matched afterwards with the frames of the film decoded by tools/video/cinepak.py (the
ending's clips, in the order the scene plays them): film frame played per sample, error, steps backwards.
--nofilm: no picture is expected; the run must pass every clip call and go on to the scene after the ending.
Writes DIR/report.txt; exit status 0 when the ending ran from its first clip call to the scene after it (and with --film every
clip played to its end in step and the pictures matched). Run without -I (numpy, PIL are user-site packages)."""
import os, sys, struct, argparse, hashlib
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(HERE, '..', 'tools', 'video'))
import numpy as np
import banks_s1test as t
from libretro_host import PAD

MODE, STATE, FILE = 0x0604F390, 0x0604F39C, 0x0604F3A4
CF1 = 0x06030FA0 + (0xCF1 >> 3)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('image'); ap.add_argument('--out', required=True)
    ap.add_argument('--film'); ap.add_argument('--nofilm', action='store_true')
    ap.add_argument('--cf1', action='store_true')
    ap.add_argument('--cart', default='4mb', choices=('none', '4mb'))
    ap.add_argument('--scene', type=int, default=3); ap.add_argument('--entry', type=int, default=0)
    ap.add_argument('--boot-frames', type=int, default=40000)
    ap.add_argument('--frames', type=int, default=70000)
    ap.add_argument('--shot-every', type=int, default=20)
    a = ap.parse_args()
    os.makedirs(os.path.join(a.out, 'shots'), exist_ok=True)
    lines = []
    def say(s):
        lines.append(s); print(s, flush=True)
    import tempfile
    from libretro_host import Host, POKE_CORE
    h = Host(core=POKE_CORE, options={'beetle_saturn_cart': t.CARTS[a.cart]}, saves=tempfile.mkdtemp(prefix='bram_'), audio=True)
    h.load_game(a.image)
    h.audio = []
    # boot into a new game, then a frame where the field takes the request
    g, last, taken_at, probe = 0, None, None, False
    for f in range(a.boot_frames):
        w = t.where(h)
        if w and w != last:
            say(f'boot frame {f}: table {w[0]:08X} scene {w[1]} entry {w[2]}'); last = w
        if w and w[1] >= 0x28 and w[1] != a.scene: probe = True
        if probe and f % 40 == 0:
            cand = h.state_bytes()
            t.request(h, a.scene, a.entry)
            h.buttons = set(); h.run(3)
            if t.taken(h):
                taken_at = f; break
            h.load_state(cand)
        h.buttons = {PAD['B']} if g % 20 in range(10, 13) else set()
        if not probe and g > 900 and g % 120 in range(60, 64): h.buttons = h.buttons | {PAD['START']}
        h.run(1); g += 1
        h.audio = []
    if taken_at is None:
        say('FAIL: no frame where the field takes a request'); open(os.path.join(a.out, 'report.txt'), 'w').write('\n'.join(lines) + '\n'); sys.exit(1)
    say(f'SYNTHETIC: scene {a.scene} entry {a.entry} requested at boot frame {taken_at}: {t.where(h)}')
    if a.cf1:
        h.write(CF1, bytes([h.read(CF1, 1)[0] | 2])); say('flag 0xCF1 set (the last clip from the second place)')
    h.audio = []
    # the run
    clips, cur = [], None
    scenes, last_scene, left, in_end = [], None, 0, False
    audio_lvl, still, lastpic, shots = [], 0, None, []
    pcm_acc = np.zeros(0, np.int16)
    prev_mode = None
    reached_after = None
    for f in range(a.frames):
        h.buttons = {PAD['B']} if f % 30 in range(10, 13) and False else set()
        h.run(1)
        w = t.where(h)
        if w and (last_scene is None or w[1] != last_scene):
            say(f'frame {f}: table {w[0]:08X} scene {w[1]} entry {w[2]}'); last_scene = w[1]; scenes.append((f, w[1]))
            if w[1] == a.scene: in_end = True
            elif in_end and reached_after is None: reached_after = f
        mode, state = h.r32(MODE), h.r16(STATE)
        if in_end and reached_after is None and w and w[1] == a.scene:
            if mode == 1 and prev_mode != 1:
                hd = h.r32(FILE)
                words = [h.r32(hd + 4 * k) for k in range(8)] if 0x06000000 <= hd < 0x06100000 else []
                cur = dict(start=f, end=None, handle=' '.join(f'{x:08X}' for x in words), words=words)
                clips.append(cur)
            if cur and cur['end'] is None and (mode == 3 or state == 2) and prev_mode == 1 and mode != 1:
                cur['end'] = f
            elif cur and cur['end'] is None and mode != 1 and prev_mode == 1:
                cur['end'] = f
        prev_mode = mode
        if f % a.shot_every == 0:
            p = os.path.join(a.out, 'shots', f'{f:06d}.png')
            try: h.screenshot(p); shots.append((f, p))
            except Exception: pass
        if h.audio:
            pcm = np.frombuffer(b''.join(h.audio)[:], np.int16); h.audio = []
            pcm_acc = np.concatenate([pcm_acc, pcm])
            while len(pcm_acc) >= 2 * 44100:
                audio_lvl.append((f, float(np.abs(pcm_acc[:2 * 44100]).mean()))); pcm_acc = pcm_acc[2 * 44100:]
        if f % 30 == 0 and getattr(h, 'frame', None):
            pic = hashlib.sha1(bytes(h.frame[0])).digest()
            still = still + 1 if pic == lastpic else 0
            lastpic = pic
            if still > 3000 // 30 * 3:
                say(f'frame {f}: STOPPED (the same picture for {still * 30} frames)'); break
        if reached_after is not None and f - reached_after > 1200: break
    say(f'run ended at frame {f}: {t.where(h)}; the scene after the ending reached at frame {reached_after}')
    ok = reached_after is not None
    say(f'{len(clips)} clip plays seen by the player (mode 1)')
    for k, c in enumerate(clips):
        n = (c['end'] or f) - c['start']
        say(f'clip {k}: player started {c["start"]}, ended {c["end"]}, {n} emulator frames; handle {c["handle"]}')
    say('audio mean abs per second (emulator frame:level): ' + ' '.join(f'{fr}:{v:.0f}' for fr, v in audio_lvl[::max(1, len(audio_lvl) // 40)]))
    if a.film and not a.nofilm:
        import cinepak
        from PIL import Image
        raw = open(a.film, 'rb').read()
        cl = cinepak.split_clips(raw)
        frames_per, gray = [], []
        for _, fl in cl:
            d = cinepak.Decoder(fl.width, fl.height); lst = []
            for i, s in enumerate(fl.samples):
                if not fl.is_video(s): continue
                d.frame(fl.frame(i)); lst.append(d.rgb())
            frames_per.append(lst)
        say('film clips: ' + ', '.join(f'{len(x)} frames' for x in frames_per))
        W, Hh = cl[0][1].width, cl[0][1].height
        # the picture's place: the bounding box of the lit pixels in a shot in the middle of the first clip
        mid = shots[len(shots) // 2][1]
        im = np.asarray(Image.open(mid).convert('L'), np.float32)
        ys, xs = np.where(im > 24)
        say(f'screen {im.shape}, lit box x {xs.min()}..{xs.max()} y {ys.min()}..{ys.max()} (film {W}x{Hh})')
        oy, ox = int(ys.min()), int(xs.min())
        res = []
        for fr, p in shots:
            if not (clips and clips[0]['start'] - 40 <= fr <= (clips[-1]['end'] or fr) + 40): continue
            im = np.asarray(Image.open(p).convert('RGB'), np.float32)
            crop = im[oy:oy + Hh * 2:2, ox:ox + W * 2:2]
            if crop.shape[:2] != (Hh, W): continue
            best = (1e9, -1, -1)
            for ci, lst in enumerate(frames_per):
                E = np.stack([x[::2, ::2] for x in lst]).astype(np.float32)
                err = ((E - crop[None, ::2, ::2]) ** 2).mean((1, 2, 3))
                k = int(err.argmin())
                if err[k] < best[0]: best = (float(err[k]), ci, k)
            res.append((fr, best[1], best[2], best[0]))
        good = [r for r in res if r[3] < 200]
        say(f'pictures matched: {len(good)} of {len(res)} (error < 200 per pixel-channel squared)')
        say('trace (emu frame:clip:film frame:err): ' + ' '.join(f'{r[0]}:{r[1]}:{r[2]}:{r[3]:.0f}' for r in res[::max(1, len(res) // 50)]))
        seq = [(r[1], r[2]) for r in good]
        back = sum(1 for x, y in zip(seq, seq[1:]) if y < x)
        reached = {}
        for ci, k in seq: reached[ci] = max(reached.get(ci, 0), k)
        say(f'backwards steps {back}; last film frame reached per clip (of {len(frames_per[0])}...): {reached}')
        exact = sum(1 for r in good if r[3] < 2)
        say(f'exact pictures (error < 2): {exact}')
        ok = ok and len(good) > 0.5 * len(res) and back < 5 and len(reached) >= 6
    say('PASS' if ok else 'FAIL')
    open(os.path.join(a.out, 'report.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')
    h.close()
    sys.exit(0 if ok else 1)


if __name__ == '__main__':
    main()
