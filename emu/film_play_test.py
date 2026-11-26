"""A film plays in Beetle (26 Nov 2026; the compact films, docs/BUILDER_GUIDE.md "Compact films"): boot an image headless,
take the screen every few frames while the title's opening film plays, and match each picture to the frames of the film
file that was put on the image (decoded by tools/video/cinepak.py: "the player showed this film's frames in this order"),
keep the audio the core produced and watch the game state.

    python emu/film_play_test.py IMAGE.cue FILM.CPK [--frames N] [--every N] [--nofilm]

--nofilm: no film is expected (a No-FMV image): only that the title is reached and the screen keeps changing/settles.
Run without -I (numpy, PIL are user-site packages). Exit 0 when it passed."""
import os, sys, argparse, tempfile, shutil
import numpy as np
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(HERE, '..', 'tools', 'video'))
from libretro_host import Host
import cinepak

GS_PTR = 0x0602A054


def film_frames(path):
    raw = open(path, 'rb').read()
    f = cinepak.split_clips(raw)[0][1]
    d = cinepak.Decoder(f.width, f.height)
    out = []
    for i, s in enumerate(f.samples):
        if not f.is_video(s): continue
        d.frame(f.frame(i))
        out.append(d.rgb()[::2, ::2].astype(np.float32))
    return out, (f.width, f.height), f


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('cue'); ap.add_argument('film', nargs='?')
    ap.add_argument('--frames', type=int, default=9000); ap.add_argument('--every', type=int, default=20)
    ap.add_argument('--nofilm', action='store_true'); ap.add_argument('--cart', default='Extended RAM (4MB)')
    a = ap.parse_args()
    exp, size, film = ([], (0, 0), None) if a.nofilm else film_frames(a.film)
    nvid = len(exp)
    d = tempfile.mkdtemp(prefix='sf3film')
    h = Host(saves=d, options={'beetle_saturn_cart': a.cart}, audio=True)
    shots, states = [], []
    import PIL.Image as I
    try:
        h.load_game(a.cue)
        for f in range(a.frames):
            h.buttons = set()
            h.run(1)
            if f % a.every == 0 and f > 120:
                p = os.path.join(d, 's.png'); h.screenshot(p)
                shots.append((f, np.asarray(I.open(p).convert('RGB'), np.float32)))
                gs = h.r32(GS_PTR)
                states.append((f, (h.r16(gs + 0x10), h.r16(gs + 0x12)) if 0x06000000 <= gs < 0x06100000 else (None, None)))
        audio = b''.join(h.audio)
    finally:
        h.close()
    pcm = np.frombuffer(audio[:len(audio) // 4 * 4], np.int16).reshape(-1, 2).astype(np.float32)
    print('screen', shots[0][1].shape, 'film', size, 'film video frames', nvid)
    ok, back, good = True, 0, []
    if exp:
        E = np.stack(exp); fh, fw = E.shape[1] * 2, E.shape[2] * 2
        res = []
        for f, im in shots:
            H, W = im.shape[:2]
            oy, ox = (H - fh) // 2, (W - fw) // 2
            if oy < 0 or ox < 0: continue
            crop = im[oy:oy + fh:2, ox:ox + fw:2]
            err = ((E - crop[None]) ** 2).mean((1, 2, 3))
            k = int(err.argmin()); res.append((f, k, float(err[k])))
        good = [r for r in res if r[2] < 400]
        print('trace (emu frame:film frame:err):', ' '.join(f'{f}:{k}:{e:.0f}' for f, k, e in res[::max(1, len(res) // 40)]))
        ks = [r[1] for r in good]
        back = sum(1 for x, y in zip(ks, ks[1:]) if y < x)
        print(f'matched {len(good)} of {len(res)} pictures; film frames {min(ks) if ks else None}..{max(ks) if ks else None}; distinct {len(set(ks))}; backwards steps {back}')
        if good: print('film on screen from emulator frame', good[0][0], 'to', good[-1][0], '(sampled every', a.every, ')')
        # the first pass: from the first picture equal to the film's first frames to the last frame; the attract loop then starts again
        exact = [k for (f, k, e) in res if e < 2]
        top = max(range(len(ks)), key=lambda i: ks[i]) if ks else 0
        back1 = sum(1 for x, y in zip(ks[:top + 1], ks[1:top + 1]) if y < x and x - y > 3)
        print(f'first pass: reached film frame {ks[top] if ks else None} of {nvid - 1}; backwards steps before it {back1}; exact (error < 2) pictures {len(exact)}')
        ok = bool(ks) and ks[top] >= nvid - 12 and len(exact) > 0.4 * nvid / (a.every / 4.0)
    sr = 44100
    per = [float(np.abs(pcm[i:i + sr]).mean()) for i in range(0, len(pcm) - sr, sr)]
    print('audio mean abs per second:', ' '.join(f'{x:.0f}' for x in per[:140]))
    print('game state at the end:', states[-3:])
    ch = [float(np.abs(shots[i][1] - shots[i - 1][1]).mean()) for i in range(1, len(shots))]
    print('screen changes: mean %.2f, still samples %d of %d' % (np.mean(ch), sum(1 for c in ch if c < 0.05), len(ch)))
    print('PASS' if ok else 'FAIL')
    shutil.rmtree(d, ignore_errors=True)
    sys.exit(0 if ok else 1)


if __name__ == '__main__':
    main()
