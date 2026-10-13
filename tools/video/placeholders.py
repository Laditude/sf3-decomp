"""Video placeholders for the merged disc (docs/DISC_BUDGET.md, videos): a patch-wizard mod folder that
replaces S3's opening and ending movies with generated black clips (tools/video/film.py: our own
frames, no disc data) and moves S3 X1ENDING's clip offsets to the placeholder's clips.

    python placeholders.py OUT_DIR [--s3 S3.cue]

OUT_DIR gets F33OP.CPK, F33ED.CPK and X1ENDING.BIN.DFR (the old bytes are read from the S3 disc and
checked). SEGALOGO.CPK stays: the boot logo can't be skipped and an empty movie hangs (X009 waits
for the end of the movie with no timeout).

- F33OP (S3's opening; X002 0x0602D1D0 plays it in the attract loop): one 320x224 frame shown for
  OPENING_SECONDS (X009 honours a sample's duration).
- F33ED (S3's ending, 8 clips joined on sector boundaries): X1ENDING plays clips at sector offsets
  0 (mov #0), then 7 literals (3 mov.w, 4 mov.l pool words; the 7th or 8th clip by flag 0xCF1). The
  credits set the ending's pace, so one 240x112 frame per clip is enough (X049 returns when a clip
  ends)."""
import os, sys, struct, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(HERE, '..', 'disc')); sys.path.insert(0, os.path.join(HERE, '..', 'text'))
import film

OPENING_SECONDS = 5
X1ENDING_BASE = 0x0605E000
# clip k (1..7) -> (pool word address, size, S3's sector offset)
ENDING_LITERALS = [(0x0605F412, 2, 0x2343), (0x0605F414, 2, 0x5AA6), (0x0605F416, 2, 0x7E00),
                   (0x0605F494, 4, 0xAFD8), (0x0605F498, 4, 0xD16E), (0x0605F4A0, 4, 0x10962),
                   (0x0605F558, 4, 0x12912)]


def opening():
    return film.film(320, 224, 600, OPENING_SECONDS, 0)


def ending(clips=8):
    """-> (bytes, sector offset of each clip)"""
    return film.concat([film.film(240, 112, 2997, 1, 0) for _ in range(clips)])


def ending_dfr(x1ending, offs):
    """DFR lines for X1ENDING: each clip literal -> the placeholder's sector offset"""
    lines = ['; X1ENDING: S3 ending clip offsets -> the placeholder F33ED (tools/video/placeholders.py)']
    for k, (a, n, old) in enumerate(ENDING_LITERALS, 1):
        o = a - X1ENDING_BASE
        cur = int.from_bytes(x1ending[o:o + n], 'big')
        if cur != old: raise SystemExit(f'X1ENDING {a:08X}: {cur:#x}, expected {old:#x} (another disc version?)')
        lines.append(f'{o:X}, {x1ending[o:o + n].hex().upper()}, {offs[k].to_bytes(n, "big").hex().upper()}')
    return '\n'.join(lines) + '\n'


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('out'); ap.add_argument('--s3')
    a = ap.parse_args()
    import x5lib
    from iso import Iso
    d = Iso(a.s3 or x5lib.DISCS['S3']); fs = {e['name']: e for e in d.walk()}
    e = fs['X1ENDING.BIN']; x1 = d.read(e['lba'], e['size'])
    os.makedirs(a.out, exist_ok=True)
    op = opening(); ed, offs = ending()
    open(os.path.join(a.out, 'F33OP.CPK'), 'wb').write(op)
    open(os.path.join(a.out, 'F33ED.CPK'), 'wb').write(ed)
    open(os.path.join(a.out, 'X1ENDING.BIN.DFR'), 'w', encoding='utf-8', newline='\n').write(ending_dfr(x1, offs))
    print(f'F33OP {len(op)} bytes (was {fs["F33OP.CPK"]["size"]}), F33ED {len(ed)} bytes, clips at sectors {offs} '
          f'(was {fs["F33ED.CPK"]["size"]}) -> {a.out}')


if __name__ == '__main__':
    main()
