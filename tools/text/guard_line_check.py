"""Restored Friendships (rf9, 3 Dec 2026): a built Definitive image's text banks by directory (S3's X5*.BIN in the root, the ports' _?T*.BIN
in S1/ and S2/, found by walking every directory of the image's Track 1) and what each holds at the Guard line's id 0x892:

    python -I tools/text/guard_line_check.py "<image>.cue" [--min N]

Prints, per directory and kind (line / placeholder / other / short), the count and the first names. PASS (exit 0) when every directory has at least
N banks (default 10) holding the line and no bank with the "?" placeholder is left in any directory."""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(HERE, '..', 'disc'))
import item_text, x5lib, iso as iso_

LINE = '{0012} is guarding {0012}!{0006}'


def is_text_name(base):
    return base.startswith('X5') or (len(base) > 3 and base[0] == '_' and base[2] == 'T' and base.endswith('.BIN'))


def kinds(cue):
    """{directory: {kind: [names]}} for every text bank of the image"""
    img = iso_.Iso(os.path.splitext(cue)[0] + ' (Track 1).bin' if not cue.lower().endswith('.bin') else cue)
    out = {}
    for e in img.walk():
        d_, _, base = e['name'].rpartition('/')
        base = base.split(';')[0].upper()
        if not is_text_name(base): continue
        d = img.read(e['lba'], e['size'])
        if not item_text.is_bank(d): continue
        try: x = x5lib.X5(d, base)
        except Exception: out.setdefault(d_ or 'root', {}).setdefault('unreadable', []).append(base); continue
        if len(x.strings) <= 0x892: k = 'short'
        else:
            s = x.strings[0x892]
            t = x5lib.codes_to_text(list(s[:s.index(0)] if 0 in s else s))
            k = 'line' if t == LINE else 'placeholder' if t == '?' else 'other'
        out.setdefault(d_ or 'root', {}).setdefault(k, []).append(base)
    return out


def main():
    a = sys.argv[1:]
    if not a: sys.exit(__doc__)
    need = int(a[a.index('--min') + 1]) if '--min' in a else 10
    res = kinds(a[0])
    ok = bool(res)
    for d, ks in sorted(res.items()):
        for k, v in sorted(ks.items()): print(f'{d}: {k}: {len(v)}', ' '.join(v[:4]), '...' if len(v) > 4 else '')
        if len(ks.get('line', [])) < need or ks.get('placeholder'): ok = False
    print('RESULT', 'PASS' if ok else 'FAIL')
    sys.exit(0 if ok else 1)


if __name__ == '__main__':
    main()
