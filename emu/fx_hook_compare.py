"""fx4 (8 Dec 2026): the per-block look hooks (image A: spell-looks) against the shared colour hook (image B: fx-shared-hook) on the
same label, the same frame. Both images ran emu/spell_looks_play.py on the same owner save and pairs (SYNTHETIC effect codes).

    python -I emu/fx_hook_compare.py PLAY_A PLAY_B OUT [--pairs 0005:2005,000B:100B,001E:101E]

For each pair: the screenshots of every checkpoint (BASE_dddd.png, LOOK_dddd.png in PLAY_x/<pair>/) are compared pixel by pixel:
the base of A against the base of B (the two images' unchanged effect: should be the same), A's look against B's look (what the
shared hook leaves out), and each look against its base. The checkpoint where A's look differs most from B's look is the chosen
frame. OUT gets labelled pictures to flip, one file each, the same frame: original, per-block hook, shared hook (numbered), and
compare.txt with the per-checkpoint pixel counts and the CRAM lines of both reports (words that differ, by range). Exit 0."""
import os, re, sys, argparse
from PIL import Image, ImageDraw, ImageFont, ImageChops

NAMES = {
    (0x0005, 0x2005): ('46', "Soul Steal's effect (0x0005)", 'Doom (look 2, 0x2005)'),
    (0x000B, 0x100B): ('01', "Attack's effect (0x000B)", 'Berserk (look 1, 0x100B)'),
    (0x001E, 0x101E): ('27', "Fire Breath's effect (0x001E)", 'Sand Blast (look 1, 0x101E)'),
}


def npix(x, y):
    return sum(1 for p in ImageChops.difference(x, y).get_flattened_data() if max(p) > 8)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('a'); ap.add_argument('b'); ap.add_argument('out')
    ap.add_argument('--pairs', default='0005:2005,000B:100B,001E:101E')
    ap.add_argument('--first', type=int, default=1)
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    try:
        font = ImageFont.truetype('arial.ttf', 14)
    except OSError:
        font = ImageFont.load_default()
    ra = open(os.path.join(a.a, 'report.txt'), encoding='utf-8').read()
    rb = open(os.path.join(a.b, 'report.txt'), encoding='utf-8').read()
    lines, k = [], a.first - 1

    def say(t):
        print(t, flush=True); lines.append(t)

    for pair in a.pairs.split(','):
        bs, ls = pair.split(':')
        base, look = int(bs, 16), int(ls, 16)
        blk, nb, nl = NAMES[(base, look)]
        da, db = (os.path.join(p, f'{base:04X}_{look:04X}') for p in (a.a, a.b))
        if not (os.path.isdir(da) and os.path.isdir(db)):
            say(f'block {blk}: pair {pair}: a run folder is missing'); continue
        say(f'== block {blk}: {nb} against {nl} (SYNTHETIC effect codes)')
        rows, best = [], None
        for f in sorted(os.listdir(da)):
            m = re.fullmatch(f'{base:04X}_(\\d{{4}})\\.png', f)
            if not m:
                continue
            d = int(m.group(1))
            paths = [os.path.join(x, n) for x in (da, db) for n in (f'{base:04X}_{d:04d}.png', f'{look:04X}_{d:04d}.png')]
            if not all(os.path.exists(p) for p in paths):
                continue
            ba, la, bb, lb = (Image.open(p).convert('RGB') for p in paths)
            r = (d, npix(ba, bb), npix(ba, la), npix(bb, lb), npix(la, lb))
            rows.append(r)
            if best is None or r[4] > best[4]:
                best = r
        say('  frame: base A vs base B | A look vs A base | B look vs B base | A look vs B look (pixels over 8 levels)')
        for r in rows:
            if r[0] % 60 == 0 or r is best:
                say('  +%4d: %6d | %6d | %6d | %6d%s' % (r + (('   <- chosen',) if r is best else ('',))))
        for tag, rep in (('A (per-block)', ra), ('B (shared)', rb)):
            sec = re.search(r'== block %s: base 0x%s.*?(?=\n== block|\Z)' % (int(blk), '%04x' % base), rep, re.S)
            if sec:
                for ln in sec.group(0).split('\n'):
                    if re.match(r'\s+\+\s*\d+:', ln) and ('+ 300' in ln or '+ 240' in ln or '+ 480' in ln or '+ 585' in ln or '+ 285' in ln):
                        say(f'  report {tag}: ' + ln.strip()[:230])
        if not best:
            continue
        d = best[0]
        for tag, code, name, who in (('a_original', base, nb, 'ORIGINAL'), ('b_per_block_hook', look, nl, 'PER-BLOCK HOOK (spell-looks)'),
                                     ('c_shared_hook', look, nl, 'SHARED HOOK (fx-shared-hook)')):
            src = da if tag.startswith(('a_', 'b_')) else db
            im = Image.open(os.path.join(src, f'{code:04X}_{d:04d}.png')).convert('RGB')
            im = im.resize((im.width * 2, im.height * 2), Image.NEAREST)
            canvas = Image.new('RGB', (im.width, im.height + 44), (0, 0, 0))
            canvas.paste(im, (0, 44))
            dr = ImageDraw.Draw(canvas)
            dr.text((6, 4), f'{who}: {name} - block {blk}, combat frame +{d}', fill=(255, 255, 255), font=font)
            dr.text((6, 24), 'same save, same frame; the effect code is SYNTHETIC (poked); the colour label is the same row', fill=(200, 200, 200), font=font)
            k += 1
            canvas.save(os.path.join(a.out, f'{k:02d}_block{blk}_{tag}.png'))
    open(os.path.join(a.out, 'compare.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')
    print(k, 'pictures ->', a.out)


if __name__ == '__main__':
    main()
