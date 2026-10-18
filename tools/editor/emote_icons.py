#!/usr/bin/env python3
"""Emote balloon pictures for the scene editor's action row, captured from the game:
WORK/editor_cache/emotes/<n>.png (balloons 0-15) and emotes.json (which numbers show one).

    python tools/editor/emote_icons.py [--work WORK] [--no-build]

It builds (or patches) the editor's test image with scenes/test_emotes, where the veteran of play_demo's room
shows every balloon in turn with the camera on him, plays it in the headless emulator (emu/libretro_host.py)
and cuts each balloon out of the frames: the part of the picture above his head that differs from the frames
without a balloon. Game data: it stays in WORK, never in the repository. Run without -I (PIL, numpy).
"""
import argparse, json, os, struct, sys, time

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
SCENE, ENTRY, GAP = 195, 1, 90                     # scenes/test_emotes: a balloon every 90 frames
ROI = (100, 20, 230, 125)                          # x0, y0, x1, y1 on the 330 x 224 frame: above the veteran


def biggest(mask):
    """the largest 4-connected patch of a boolean mask"""
    import numpy as np
    seen, best = np.zeros_like(mask), []
    for y, x in zip(*np.nonzero(mask)):
        if seen[y, x]: continue
        todo, part = [(y, x)], []
        seen[y, x] = True
        while todo:
            cy, cx = todo.pop(); part.append((cy, cx))
            for ny, nx in ((cy + 1, cx), (cy - 1, cx), (cy, cx + 1), (cy, cx - 1)):
                if 0 <= ny < mask.shape[0] and 0 <= nx < mask.shape[1] and mask[ny, nx] and not seen[ny, nx]:
                    seen[ny, nx] = True; todo.append((ny, nx))
        if len(part) > len(best): best = part
    out = np.zeros_like(mask)
    for y, x in best: out[y, x] = True
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--work', default=None); ap.add_argument('--no-build', action='store_true')
    a = ap.parse_args()
    sys.argv = ['server.py'] + (['--work', a.work] if a.work else [])
    sys.path.insert(0, HERE)
    import server
    if a.work: server.WORK = a.work
    import numpy as np
    from PIL import Image
    W = server.WORK
    img = os.path.join(W, 'images', 'editor')
    if not a.no_build:                             # the editor's own build of its test image (Run in game)
        P = server.PREVIEW
        P.speed = 99; P.start('test_emotes', ENTRY, True)
        while P.status not in ('booting', 'running', 'error', 'build failed', 'stopped'): time.sleep(1)
        P.stop_req = True
        while P.thread.is_alive(): time.sleep(0.5)
        if P.status in ('error', 'build failed'): raise SystemExit('the test image did not build:\n' + '\n'.join(P.log[-15:]))
    sys.path.insert(0, os.path.join(ROOT, 'emu'))
    from libretro_host import Host
    from state_patch import load_blob, upgrade
    blob = upgrade(load_blob(os.path.join(W, 'states', 'GS-9203_V1.001 b10.state4')), os.path.join(W, 'build', 'sf3x'),
                   debug=True, image=img + ' (Track 1).bin', verbose=False)
    h = Host(); h.load_game(img + '.cue'); h.load_state(blob); h.run(2)
    gs = h.r32(0x0602A054)
    for _ in range(6):                             # the warp, as the editor's preview makes it
        h.write(gs + 0x10, struct.pack('>HH', SCENE, ENTRY)); h.write(h.r32(0x0602A06C) + 4, struct.pack('>I', 999))
        for _ in range(300):
            h.run(2)
            if h.r32(h.r32(0x0602A06C) + 4) != 999: break
        if h.r32(h.r32(0x0602A06C) + 4) != 999: break
    def rgb():
        data, w, hh, pitch = h.frame
        mode = 'BGRX' if h.pixfmt == 1 else 'BGR;16' if h.pixfmt == 2 else 'BGR;15'
        return np.asarray(Image.frombuffer('RGB', (w, hh), data, 'raw', mode, pitch, 1).convert('RGB'))
    crops = []
    for f in range(60 + 16 * GAP + 400):           # every second frame, the part above his head
        h.run(2)
        crops.append(rgb()[ROI[1]:ROI[3], ROI[0]:ROI[2]].astype(np.int16))
    h.close()
    stack = np.stack(crops)
    if os.environ.get('EMOTE_DEBUG'):              # the scores and every 10th crop, to see what it saw
        dbg = os.path.join(W, 'runs', 'emotes_debug'); os.makedirs(dbg, exist_ok=True)
        np.save(os.path.join(dbg, 'stack.npy'), stack.astype(np.uint8))
    # the balloon is mostly white: count new white pixels in the box above his head (his idle steps and the
    # room's own animation change other pixels all the time)
    box = stack[:, 10:80, 35:95]
    white = (box.min(axis=3) > 185).reshape(len(crops), -1).sum(axis=1)
    base = int(np.median(white))
    runs = []
    for i in np.nonzero(white - base > 12)[0]:
        if runs and i - runs[-1][1] <= 3: runs[-1][1] = int(i)
        else: runs.append([int(i), int(i)])
    if not runs: raise SystemExit('no balloon seen: is the camera on the veteran?')
    quiet = np.ones(len(crops), bool)
    for a_, b_ in runs: quiet[max(0, a_ - 3):b_ + 4] = False
    quiet[:runs[0][0] - 20] = False; quiet[runs[-1][1] + 20:] = False
    bg = np.median(box[quiet], axis=0)            # the box without a balloon
    out = os.path.join(W, 'editor_cache', 'emotes'); os.makedirs(out, exist_ok=True)
    found = {}
    for k, (a_, b_) in enumerate(runs[:16]):      # the scene shows them in order, 0 first
        i = (a_ + b_) // 2
        wm = (box[i].min(axis=2) > 185) & ~(bg.min(axis=2) > 185)   # white that the room doesn't have there
        wm = biggest(wm)                           # the balloon: the largest white patch (not a highlight below)
        ys, xs = np.nonzero(wm)
        y0, y1 = max(0, ys.min() - 5), min(box.shape[1], ys.max() + 2)   # down to the tail, not his hair
        x0, x1 = max(0, xs.min() - 6), min(box.shape[2], xs.max() + 7)
        m = np.abs(box[i][y0:y1, x0:x1] - bg[y0:y1, x0:x1]).max(axis=2) > 45
        rgba = np.zeros((y1 - y0, x1 - x0, 4), np.uint8)
        rgba[..., :3] = box[i][y0:y1, x0:x1].clip(0, 255)
        rgba[..., 3] = np.where(m, 255, 0)
        Image.fromarray(rgba, 'RGBA').save(os.path.join(out, f'{k}.png'))
        found[k] = {'w': int(x1 - x0), 'h': int(y1 - y0), 'white': int(white[a_:b_ + 1].max() - base),
                    'frames': [2 * a_, 2 * b_]}
    json.dump({'scene': 'test_emotes', 'emotes': found}, open(os.path.join(out, 'emotes.json'), 'w'), indent=1)
    print(f'{len(found)} balloons: {sorted(found)} -> {out}')


if __name__ == '__main__':
    main()
