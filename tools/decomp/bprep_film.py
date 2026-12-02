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


def view_mask():
    """224 x 224 factors: the scope (round) frame in the Lookover view's own grid (centre 112, 112; the fade measured from TOMEGA.SPR)"""
    ks = sorted(bp.FILM_FADE); fs = [bp.FILM_FADE[k] for k in ks]

    def interp(r):                                                 # as numpy.interp: end values outside, a line between the knots
        if r <= ks[0]: return fs[0]
        if r >= ks[-1]: return fs[-1]
        j = 0
        while ks[j + 1] <= r: j += 1
        return (fs[j + 1] - fs[j]) / (ks[j + 1] - ks[j]) * (r - ks[j]) + fs[j]
    return [[interp(math.hypot(x + 0.5 - 112, y + 0.5 - 112)) for x in range(224)] for y in range(224)]


def squeeze_weights():
    """for each of the 224 view columns: [(film column, weight)], the box filter that squeezes 320 columns into 224 (area weights)"""
    sc = 320 / 224
    out = []
    for i in range(224):
        lo, hi = i * sc, (i + 1) * sc
        w = [(x, min(hi, x + 1) - max(lo, x)) for x in range(int(lo), min(320, int(hi) + 1)) if min(hi, x + 1) > max(lo, x)]
        t = sum(v for _, v in w)
        out.append([(x, v / t) for x, v in w])
    return out


def film_rows(frame, mask=None):
    """a decoded film frame (224 rows of 320 (r, g, b) triples, 8 bits) shaped by the user's pipeline (BP20 B): the whole frame squeezed to
    the Lookover's 224 x 224 view, the scope (round) effect in that view, then the Lookover stretch (bprep_build.widened's column map);
    rows of 15-bit colours, 320 x 240 (8 black rows above and below)"""
    m = view_mask() if mask is None else mask
    assert len(frame) == 224 and len(frame[0]) == 320, (len(frame), len(frame[0]))
    sw = squeeze_weights()
    cols = [min(223, max(0, int(112 + 112 * math.sin(bp.FILM_K * ((x + 0.5 - 160) / 160)) / math.sin(bp.FILM_K)))) for x in range(H['BPREP_PIC_W'])]
    need = sorted(set(cols))
    rows = [[0] * H['BPREP_PIC_W'] for _ in range(H['BPREP_PIC_H'])]
    top = (H['BPREP_PIC_H'] - 224) // 2
    for y in range(224):
        line, my, sq = frame[y], m[y], {}
        for u in need:                                             # the squeezed, masked view pixel (8 bits, as the box resize then the mask)
            r = g = b = 0.0
            for x, w in sw[u]:
                px = line[x]; r += px[0] * w; g += px[1] * w; b += px[2] * w
            f = my[u]
            r = min(255, max(0, round(round(r) * f))); g = min(255, max(0, round(round(g) * f))); b = min(255, max(0, round(round(b) * f)))
            sq[u] = (r >> 3) | (g >> 3) << 5 | (b >> 3) << 10     # (round: half to even, as numpy.rint)
        out = rows[top + y]
        for x, u in enumerate(cols): out[x] = sq[u]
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
    mask, out = view_mask(), []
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
