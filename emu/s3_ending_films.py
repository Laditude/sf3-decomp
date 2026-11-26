"""S3's ending films on an image (26 Nov 2026; the compact films and No FMV, docs/BUILDER_GUIDE.md "Compact films and No FMV").

    python emu/s3_ending_films.py IMAGE.cue --start own_start/start.state --out DIR [--film COMPACT_F33ED.CPK | --nofilm] [--cf1] [--cart 4mb|none]

Loads the image's own start state (emu/own_start.py: its new game after battle 301, a field that takes a scene request)
and requests S3's X1ENDING (scene 3, entry --entry):
SYNTHETIC, the jump into the ending scene (the story's own way there is the last battle); everything after it is the game's own
code. --cf1 sets event flag 0xCF1 (byte 0x06030FA0 + 0x19E bit 1) first, which makes the ending's last call play from
FILM_END_OFS7 (film clip 7, 0-based) instead of FILM_END_OFS6 (clip 6) (x1ending.c).

Watched every frame: the scene (table, scene, entry), the movie player's work area (X049: mode 0x0604F390, state 0x0604F39C,
the opened file's handle 0x0604F3A4 whose words hold the file's start sector + 150 and its size), the audio level (mean
absolute sample per second), the picture (a screenshot every 20 frames to DIR/shots). Per clip: the frame the player started
and ended, its length in emulator frames against the film's (2 emulator frames per film frame at 29.97 fps), the handle's
start. With --film the pictures are matched afterwards with the frames of the film decoded by tools/video/cinepak.py
(match_film: per clip call, the film clip it must show, how many shots show it, the last film frame reached, steps back).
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
GOOD, EXACT, DARK = 30.0, 10.0, 6.0     # a match: mean squared error per pixel-channel after the display fit (RGB555 alone: ~5);
#                                          a shot with less spread than DARK (a black or faded picture) proves nothing
PRIOR = np.array([[0.89, -2.5]] * 3)     # the display's colours as measured (films_end_compact5): the first pass's guess
CUT = 4                                 # the picture's last lines left out: from the second clip call on, its last 2 lines are
#                                          black on the screen (films_end_compact6; the rest frame-exact)


def match_film(film, shots, clips, cf1, say):
    """--film: each clip call's shots against the film's decoded frames (0-based: call k of the 7 shows film clip k, the
    last call clip 6, or clip 7 with flag 0xCF1). Measured on films_end_compact5's shots (26 Nov 2026, the first run):
    the player draws the 240x112 picture 1:1 (Beetle's 330x224 frame, x 45..284, y 12..123; the credits below it) and
    its colours are about 0.89 x tools/video/cinepak.py's RGB - 2 per channel (RGB555 on the screen). So: the picture's
    place from the lit rows and columns of a call-0 shot, refined +-2 pixels against clip 0 (and +-1 per call); one
    display fit (a gain and offset per channel) from call 0's shots matched to clip 0 through PRIOR (the closer half);
    then each shot's nearest frame of any clip through that fit (every second pixel, the picture's last CUT lines left
    out). A call passes when 80 % of its shots with a picture show its own clip (error < GOOD), in step (at most 3 steps
    back of more than 2 frames), to within 10 % of the clip's end. (A fit per call, from a first pass without one, went
    wrong on bright clips: films_end_compact6's calls 2 and 6 matched darker frames, then fitted to them)"""
    import cinepak
    from PIL import Image
    cl = cinepak.split_clips(open(film, 'rb').read())
    W, Hh = cl[0][1].width, cl[0][1].height
    frames = []                                   # per film clip: (n, Hh/2, W/2, 3) uint8
    for _, fl in cl:
        d = cinepak.Decoder(fl.width, fl.height); lst = []
        for i, s in enumerate(fl.samples):
            if fl.is_video(s):
                d.frame(fl.frame(i)); lst.append(d.rgb()[:Hh - CUT:2, ::2])
        frames.append(np.stack(lst))
    say('film clips: ' + ', '.join(f'{len(x)} frames' for x in frames) + f' ({W}x{Hh})')
    want = list(range(6)) + [7 if cf1 else 6]
    if len(clips) != len(want) or len(frames) != 8:
        say(f'clip calls {len(clips)}, film clips {len(frames)}: expected {len(want)} and 8')
        return False
    load = lambda p: np.asarray(Image.open(p).convert('RGB'), np.float32)
    per = [[(fr, p) for fr, p in shots if c['start'] + 10 <= fr <= (c['end'] or 0) - 10] for c in clips]
    if len(per[0]) < 10:
        say(f'call 0 has {len(per[0])} shots: no picture to place'); return False

    def nearest(E8, C, ab=None):
        """per row of C (shots, flattened): (error, frame) of the nearest frame of E8 (uint8 frames) through AB"""
        E = E8.reshape(len(E8), -1, 3).astype(np.float32)
        if ab is not None:
            E *= ab[:, 0].astype(np.float32); E += ab[:, 1].astype(np.float32); np.clip(E, 0, 255, out=E)
        E = E.reshape(len(E8), -1)
        e = ((E * E).sum(1)[:, None] - 2 * (E @ C.T) + (C * C).sum(1)[None, :]) / C.shape[1]
        k = e.argmin(0)
        return e[k, np.arange(C.shape[0])], k

    def place(lst, clip, oy0, ox0, r):
        """(median error, oy, ox): the offset within R pixels of (OY0, OX0) where a dozen of LST's shots best show CLIP"""
        sample = [load(p) for _, p in lst[::max(1, len(lst) // 12)]]
        fit = []
        for dy in range(-r, r + 1):
            for dx in range(-r, r + 1):
                oy, ox = oy0 + dy, ox0 + dx
                if oy < 0 or ox < 0 or any(im[oy:oy + Hh, ox:ox + W].shape[:2] != (Hh, W) for im in sample): continue
                C = np.stack([im[oy:oy + Hh - CUT, ox:ox + W][::2, ::2].ravel() for im in sample])
                fit.append((float(np.median(nearest(frames[clip], C, PRIOR)[0])), oy, ox))
        return min(fit) if fit else None

    # the picture's place: the mostly lit rows and columns of call 0's brightest shot, refined
    big = max(per[0][::5], key=lambda x: int((load(x[1]).mean(2) > 24).sum()))[1]
    lit = load(big).mean(2) > 24
    rows, cols = np.where(lit.sum(1) >= W // 2)[0], np.where(lit.sum(0) >= Hh // 2)[0]
    if not len(rows) or not len(cols):
        say(f'no picture found in {os.path.basename(big)}'); return False
    p0 = place(per[0], want[0], int(rows.min()), int(cols.min()), 2)
    if not p0:
        say('the picture runs off the screen'); return False
    say(f'screen {lit.shape[1]}x{lit.shape[0]}: the picture at x {p0[2]}..{p0[2] + W - 1}, y {p0[1]}..{p0[1] + Hh - 1} '
        f'(lit rows and columns from {int(cols.min())},{int(rows.min())})')
    # every call's shots at its own place (+-1 pixel), the dark ones aside
    calls = []
    for j, lst in enumerate(per):
        pj = place(lst, want[j], p0[1], p0[2], 1) if len(lst) >= 3 else None
        oy, ox = (pj or p0)[1:]
        mine, dark = [], 0
        for fr, p in lst:
            c = load(p)[oy:oy + Hh - CUT, ox:ox + W][::2, ::2]
            if c.std() < DARK: dark += 1
            else: mine.append((fr, c.ravel()))
        calls.append((oy, ox, mine, dark))
    # the display fit, once: call 0's shots against clip 0 through PRIOR, a gain and offset per channel on the closer half
    C = np.stack([c for _, c in calls[0][2]])
    e0, k0 = nearest(frames[want[0]], C, PRIOR)
    sel = np.where(e0 <= np.median(e0))[0][:200]
    X = frames[want[0]][k0[sel]].astype(np.float32).reshape(-1, 3)
    Y = C[sel].reshape(-1, 3)
    ab = np.array([np.linalg.lstsq(np.vstack([X[:, ch], np.ones(len(X))]).T, Y[:, ch], rcond=None)[0] for ch in range(3)])
    say('display fit on call 0 (screen = gain x decoded + offset), R G B: ' + ' '.join(f'{g:.3f}x{o:+.1f}' for g, o in ab)
        + f'; call 0 through the prior: median error {np.median(e0):.1f}')
    ok, trace = True, []
    for j, (oy, ox, mine, dark) in enumerate(calls):
        n = len(frames[want[j]])
        if len(mine) < 3:
            say(f'call {j}: film clip {want[j]} ({n} frames): {len(mine)} shots with a picture ({dark} dark, the call '
                f'lasted {(clips[j]["end"] or 0) - clips[j]["start"]} emulator frames): WRONG'); ok = False; continue
        C = np.stack([c for _, c in mine])
        e2, c2, k2 = np.full(len(C), 1e9, np.float32), np.full(len(C), -1), np.full(len(C), -1)
        for ci, fr8 in enumerate(frames):                       # the nearest frame of any clip
            e, k = nearest(fr8, C, ab)
            m = e < e2
            e2[m], c2[m], k2[m] = e[m], ci, k[m]
        good = [(fr, int(k2[i]), float(e2[i])) for i, (fr, _) in enumerate(mine) if c2[i] == want[j] and e2[i] < GOOD]
        other = sorted({int(c2[i]) for i in range(len(mine)) if c2[i] != want[j] and e2[i] < GOOD})
        back = sum(1 for x, y in zip(good, good[1:]) if y[1] < x[1] - 2)
        last = max((k for _, k, _ in good), default=-1)
        cok = len(good) >= 0.8 * len(mine) and back <= 3 and last >= 0.9 * n
        ok = ok and cok
        most = int(np.bincount(c2[c2 >= 0]).argmax())
        say(f'call {j}: film clip {want[j]} ({n} frames) in {len(good)} of {len(mine)} shots with a picture ({dark} dark'
            + (f'; other clips matched: {other}' if other else '') + (f'; nearest clip mostly {most}' if most != want[j] else '')
            + f'), last film frame {last}, steps back {back}, exact (error < {EXACT:.0f}) {sum(1 for g in good if g[2] < EXACT)}, '
            f'median error {np.median(e2):.1f}; at x {ox} y {oy}: ' + ('ok' if cok else 'WRONG'))
        trace += [(fr, int(c2[i]), int(k2[i]), float(e2[i])) for i, (fr, _) in enumerate(mine)]
    say('trace (emu frame:film clip:film frame:error): ' + ' '.join(f'{r[0]}:{r[1]}:{r[2]}:{r[3]:.0f}' for r in trace[::max(1, len(trace) // 60)]))
    return ok


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('image'); ap.add_argument('--out', required=True)
    ap.add_argument('--start', required=True, help='own_start.py start.state of this image')
    ap.add_argument('--film'); ap.add_argument('--nofilm', action='store_true')
    ap.add_argument('--cf1', action='store_true')
    ap.add_argument('--cart', default='4mb', choices=('none', '4mb'))
    ap.add_argument('--scene', type=int, default=3); ap.add_argument('--entry', type=int, default=0)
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
    # the image's own start state (emu/own_start.py: a field of its new game after battle 301 that takes a scene request)
    h.load_state(open(a.start, 'rb').read()); h.run(2)
    taken_at = 0
    for f in range(0, 2000, 20):
        cand = h.state_bytes()
        t.request(h, a.scene, a.entry)
        h.buttons = set(); h.run(3)
        if t.taken(h):
            taken_at = f; break
        h.load_state(cand)
        h.buttons = {PAD['B']}; h.run(3); h.buttons = set(); h.run(17)
    else:
        say('FAIL: no frame where the field takes a request')
        open(os.path.join(a.out, 'report.txt'), 'w').write('\n'.join(lines) + '\n'); sys.exit(1)
    say(f'SYNTHETIC: scene {a.scene} entry {a.entry} requested {taken_at} frames after the start state: {t.where(h)}')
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
        ok = match_film(a.film, shots, clips, a.cf1, say) and ok
    say('PASS' if ok else 'FAIL')
    open(os.path.join(a.out, 'report.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')
    h.close()
    sys.exit(0 if ok else 1)


if __name__ == '__main__':
    main()
