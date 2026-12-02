"""The battle preparation screen's film backgrounds, cut from the player's disc (BP20 / BP21, 2 Dec 2026; see tools/decomp/bprep_build.py).
Run by bprep_build in its own Python (numpy is a user-site package, not under -I):

    python tools/decomp/bprep_film.py S1|S2|S3 OUT.bin --disc=own=TRACK [--disc=PD=TRACK]

OUT.bin: the scenario's frames (bprep_build.FILM_FRAMES, in order) as picture blobs (256 colours, 320 x 240 bytes) one after
another; the last line printed is the label of the disc they came from ('own' or 'PD'). Exit 1 when no disc has the film."""
import os, sys, math, struct, argparse
import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE]
import bprep_build as bp                                   # noqa: E402
H = bp.H


def film_mask():
    """320 x 224 factors: the round frame as the S1-S3 backgrounds show it (the view's circle through the widening)"""
    import numpy as np
    x = (np.arange(320) + 0.5 - 160) / 160
    u = 112 * np.sin(bp.FILM_K * x) / math.sin(bp.FILM_K)           # the view's column (from its centre) each screen column shows
    v = np.arange(224) + 0.5 - 112
    r = np.hypot(u[None, :], v[:, None])
    ks = sorted(bp.FILM_FADE)
    return np.interp(r, ks, [bp.FILM_FADE[k] for k in ks])


def film_rows(frame, mask=None):
    """a decoded film frame (224 x 320 x 3, 8 bits) shaped: rows of 15-bit colours, 320 x 240 (8 black rows above and below)"""
    import numpy as np
    m = film_mask() if mask is None else mask
    a = np.asarray(frame).astype(np.float64)
    assert a.shape[:2] == (224, 320), a.shape
    pic = np.clip(np.rint(a * m[:, :, None]), 0, 255).astype(np.int32)
    rows = [[0] * H['BPREP_PIC_W'] for _ in range(H['BPREP_PIC_H'])]
    top = (H['BPREP_PIC_H'] - 224) // 2
    for y in range(224):
        r = pic[y]
        rows[top + y] = [int(c) for c in (r[:, 0] >> 3) | (r[:, 1] >> 3) << 5 | (r[:, 2] >> 3) << 10]
    return rows



def cut(scenario, tracks):
    """[blob] and the label"""
    import cinepak
    own, pd = bp.FILM_FILES[scenario]
    for label, track in tracks:
        raw = bp.tomega(track, pd if label == 'PD' else own) if track else None
        if raw: break
    else:
        return [], None
    f = cinepak.split_clips(raw)[0][1]
    want = sorted(bp.FILM_FRAMES[scenario])
    d = cinepak.Decoder(f.width, f.height)
    mask, out, n = film_mask(), [], 0
    for i, s in enumerate(f.samples):
        if not f.is_video(s): continue
        d.frame(f.frame(i))
        if n in want:
            pal, idx = bp.quantise(film_rows(d.rgb(), mask))
            out.append(struct.pack('>256H', *pal) + bytes(v for r in idx for v in r))
            if len(out) == len(want): break
        n += 1
    if len(out) != len(want): sys.exit(f'{label} disc: the {scenario} film has too few frames')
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
