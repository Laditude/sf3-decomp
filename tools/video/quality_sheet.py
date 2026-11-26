"""Quality sheets for the compact films (26 Nov 2026; docs/BUILDER_GUIDE.md "Compact films and No FMV").

    python tools/video/quality_sheet.py OUT_DIR [--only S3_OPEN ...]      (plain python: numpy and PIL are user-site packages)

For each film the builder can compact (S1/S2/S3 opening, S3 ending, S1 ending) one PNG: six frames spread through the film
(in each sixth the busiest frame: the largest inter frame of the original, so motion and detail, not a fade), the original
decoded on the left and the compact copy on the right, both at 2x nearest neighbour, labelled with the film, the frame number
(video frames from 0; for the endings the clip and the frame in it), the frame's bytes in each, and the luma PSNR of that
frame. The compact copies are the builder's own (films.compact_file, cached in films_compact beside OUT_DIR's parent), the
originals are read from the discs (SF3_DISCS / x5lib). Writes OUT_DIR/<film>.png and OUT_DIR/sheet.json (the numbers)."""
import os, sys, json
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(ROOT, 'tools', 'disc')); sys.path.insert(0, os.path.join(ROOT, 'tools', 'text'))
import numpy as np
from PIL import Image, ImageDraw, ImageFont
import cinepak, films

FILMS_ = {                      # key -> (title, [(disc, file name)])
    'S1_OPEN': ('Scenario 1 opening (F3.CPK)', [('S1', 'F3.CPK')]),
    'S2_OPEN': ('Scenario 2 opening (F32OP.CPK)', [('S2', 'F32OP.CPK')]),
    'S3_OPEN': ('Scenario 3 opening (F33OP.CPK)', [('S3', 'F33OP.CPK')]),
    'S3_END': ('Scenario 3 ending (F33ED.CPK, 8 clips)', [('S3', 'F33ED.CPK')]),
    'S1_END': ('Scenario 1 ending (END01-END33, 32 clips)', [('S1', n) for n, _ in films.end_names()]),
}


def load(tag, name, out_dir):
    orig = films.disc_file(tag, name)
    cp = films.compact_file(tag, name, out_dir, log=print)
    return orig, open(cp, 'rb').read()


def clips_of(raw):
    return [f for _, f in cinepak.split_clips(raw)]


def psnr(a, b):
    m = ((a.astype(float) - b) ** 2).mean()
    return 99.0 if m == 0 else 10 * np.log10(255 ** 2 / m)


def font(n):
    for p in ('C:/Windows/Fonts/consola.ttf', 'C:/Windows/Fonts/arial.ttf'):
        if os.path.isfile(p): return ImageFont.truetype(p, n)
    return ImageFont.load_default()


def sheet(key, out_dir):
    title, parts = FILMS_[key]
    pairs = []                                     # (label, original Film, compact Film, clip bytes orig, compact)
    tot_o = tot_c = 0
    for k, (tag, name) in enumerate(parts):
        orig, comp = load(tag, name, out_dir)
        tot_o += len(orig); tot_c += len(comp)
        oc, cc = clips_of(orig), clips_of(comp)
        assert len(oc) == len(cc), (name, len(oc), len(cc))
        for j, (a, b) in enumerate(zip(oc, cc)):
            lab = name if len(parts) > 1 else f'clip {j + 1}/{len(oc)}'
            if len(parts) == 1 and len(oc) == 1: lab = ''
            pairs.append((lab, a, b, a.size(), b.size()))
    # candidate frames: (global video frame number, pair index, sample index, original bytes) over inter frames
    cand, n = [], 0
    for pi, (lab, a, b, _, _) in enumerate(pairs):
        v = 0
        for i, s in enumerate(a.samples):
            if not a.is_video(s): continue
            cand.append((n, pi, i, v, s[1], bool(s[2] & 0x80000000)))
            n += 1; v += 1
    total = n
    picks = []
    for k in range(6):
        lo, hi = total * k // 6, total * (k + 1) // 6
        seg = [c for c in cand if lo <= c[0] < hi and c[5]] or [c for c in cand if lo <= c[0] < hi]
        picks.append(max(seg, key=lambda c: c[4]))
    # decode the picked frames, one decoder pair per clip (frames in order)
    want = {}
    for p in picks: want.setdefault(p[1], []).append(p)
    shots = {}
    for pi, ps in want.items():
        _, a, b, _, _ = pairs[pi]
        da, db = cinepak.Decoder(a.width, a.height), cinepak.Decoder(b.width, b.height)
        w = {p[2]: p for p in ps}
        for i, s in enumerate(a.samples):
            if not a.is_video(s): continue
            da.frame(a.frame(i)); db.frame(b.frame(i))
            if i in w:
                shots[w[i][0]] = (da.rgb().copy(), db.rgb().copy(), psnr(da.Y, db.Y), len(a.frame(i)), len(b.frame(i)))
            if i >= max(w): break
    W, H = pairs[0][1].width * 2, pairs[0][1].height * 2
    F, Fs = font(18), font(15)
    pad, head, lab_h = 12, 70, 44
    sheet_img = Image.new('RGB', (2 * W + 3 * pad, head + 6 * (H + lab_h + pad)), (24, 24, 28))
    d = ImageDraw.Draw(sheet_img)
    d.text((pad, 10), f'{title}: original (left) vs compact (right), 2x nearest neighbour', fill=(255, 255, 255), font=F)
    d.text((pad, 36), f'whole file: original {tot_o:,} bytes, compact {tot_c:,} bytes ({100 * tot_c / tot_o:.0f} %); '
           f'{total:,} video frames; lambda {films.LAM:g}, key frame every {films.KEY}', fill=(200, 200, 210), font=Fs)
    rows = []
    for k, p in enumerate(picks):
        ra, rb, ps, ba, bb = shots[p[0]]
        y = head + k * (H + lab_h + pad)
        sheet_img.paste(Image.fromarray(ra).resize((W, H), Image.NEAREST), (pad, y + lab_h))
        sheet_img.paste(Image.fromarray(rb).resize((W, H), Image.NEAREST), (2 * pad + W, y + lab_h))
        lab = pairs[p[1]][0]
        where = f'{lab}, frame {p[3]}' if lab else f'frame {p[3]}'
        d.text((pad, y + 2), f'{where} (film frame {p[0]} of {total}): original frame {ba:,} bytes', fill=(255, 255, 255), font=Fs)
        d.text((pad, y + 22), f'original: clip {pairs[p[1]][3]:,} bytes' if lab else 'original', fill=(160, 160, 170), font=Fs)
        d.text((2 * pad + W, y + 2), f'compact frame {bb:,} bytes ({100 * bb / ba:.0f} %), luma {ps:.1f} dB',
               fill=(255, 255, 255), font=Fs)
        d.text((2 * pad + W, y + 22), f'compact: clip {pairs[p[1]][4]:,} bytes' if lab else 'compact', fill=(160, 160, 170), font=Fs)
        rows.append(dict(film=key, clip=lab, frame=p[3], film_frame=p[0], orig_frame_bytes=ba, compact_frame_bytes=bb,
                         luma_psnr=round(ps, 2), orig_clip_bytes=pairs[p[1]][3], compact_clip_bytes=pairs[p[1]][4]))
    sheet_img.save(os.path.join(out_dir, f'{key}.png'), optimize=True)
    return dict(film=key, title=title, original=tot_o, compact=tot_c, frames=total, shots=rows)


def main():
    out = sys.argv[1]
    only = sys.argv[sys.argv.index('--only') + 1:] if '--only' in sys.argv else list(FILMS_)
    os.makedirs(out, exist_ok=True)
    res = []
    for k in only:
        res.append(sheet(k, out)); print('done', k, flush=True)
    p = os.path.join(out, 'sheet.json')
    old = json.load(open(p)) if os.path.isfile(p) else []
    old = [o for o in old if o['film'] not in only] + res
    json.dump(old, open(p, 'w'), indent=1)


if __name__ == '__main__':
    main()
