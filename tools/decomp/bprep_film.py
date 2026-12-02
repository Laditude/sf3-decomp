"""The battle preparation screen's film backgrounds, cut from the player's disc (BP20 / BP21, 2 Dec 2026; see tools/decomp/bprep_build.py).
Standard library only, so the builder runs it under `python -I` (phase 2: no numpy). bprep_build.film_pictures calls cut(); by hand:

    python -I tools/decomp/bprep_film.py S1|S2|S3 OUT.bin --disc=own=TRACK [--disc=PD=TRACK]

OUT.bin: the scenario's frames (bprep_build.FILM_FRAMES, in order) as picture blobs (256 colours, 320 x 240 bytes) one after
another; the last line printed is the label of the disc they came from ('own' or 'PD'). Exit 1 when no disc has the film.
Only the frames wanted are decoded, each from the film's nearest key frame before it (every 5th video frame is one), by
tools/video/cinepak_lite.py."""
import os, sys, math, struct, argparse

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE, os.path.join(HERE, '..', 'video')]
import bprep_build as bp                                   # noqa: E402
import cinepak_lite                                        # noqa: E402
H = bp.H


def film_mask():
    """224 rows x 320 columns of factors: the round frame as the S1-S3 backgrounds show it (the view's circle through the widening)"""
    u = [112 * math.sin(bp.FILM_K * ((x + 0.5 - 160) / 160)) / math.sin(bp.FILM_K) for x in range(320)]   # the view's column (from its centre) each screen column shows
    ks = sorted(bp.FILM_FADE); fs = [bp.FILM_FADE[k] for k in ks]

    def interp(r):                                                 # as numpy.interp: end values outside, a line between the knots
        if r <= ks[0]: return fs[0]
        if r >= ks[-1]: return fs[-1]
        j = 0
        while ks[j + 1] <= r: j += 1
        return (fs[j + 1] - fs[j]) / (ks[j + 1] - ks[j]) * (r - ks[j]) + fs[j]
    return [[interp(math.hypot(uu, y + 0.5 - 112)) for uu in u] for y in range(224)]


def film_rows(frame, mask=None):
    """a decoded film frame (224 rows of 320 (r, g, b) triples, 8 bits) shaped: rows of 15-bit colours, 320 x 240 (8 black rows above and below)"""
    m = film_mask() if mask is None else mask
    assert len(frame) == 224 and len(frame[0]) == 320, (len(frame), len(frame[0]))
    rows = [[0] * H['BPREP_PIC_W'] for _ in range(H['BPREP_PIC_H'])]
    top = (H['BPREP_PIC_H'] - 224) // 2
    for y in range(224):
        my, out = m[y], rows[top + y]
        for x, (r, g, b) in enumerate(frame[y]):
            f = my[x]
            r = min(255, max(0, round(r * f))); g = min(255, max(0, round(g * f))); b = min(255, max(0, round(b * f)))
            out[x] = (r >> 3) | (g >> 3) << 5 | (b >> 3) << 10    # (round: half to even, as numpy.rint)
    return rows


def cut(scenario, tracks):
    """([blob], the label of the disc used) for the scenario's frames from the first of TRACKS [(label, track)] that has its film"""
    own, pd = bp.FILM_FILES[scenario]
    for label, track in tracks:
        raw = bp.tomega(track, pd if label == 'PD' else own) if track else None
        if raw: break
    else:
        return [], None
    f = cinepak_lite.split_clips(raw)[0][1]
    want = sorted(bp.FILM_FRAMES[scenario])
    if len(f.video()) <= want[-1]: sys.exit(f'{label} disc: the {scenario} film has too few frames')
    frames = cinepak_lite.frames_at(f, want)
    mask, out = film_mask(), []
    for n in want:
        pal, idx = bp.quantise(film_rows(frames[n], mask))
        out.append(struct.pack('>256H', *pal) + bytes(v for r in idx for v in r))
    return out, label


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('scenario', choices=sorted(bp.FILM_FRAMES)); ap.add_argument('out')
    ap.add_argument('--disc', action='append', default=[], metavar='own|PD=TRACK')
    a = ap.parse_args()
    tracks = [(d.partition('=')[0], d.partition('=')[2]) for d in a.disc]
    blobs, label = cut(a.scenario, tracks)
    if not blobs: sys.exit('no disc has the film')
    open(a.out, 'wb').write(b''.join(blobs))
    print(label)


if __name__ == '__main__':
    main()
