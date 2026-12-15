"""Two emu/bookcase_play.py runs compared page by page (bc7, 15 Dec 2026): a run on an image without FIX_BOOKCASE_POOL (A) and one with it (B), the
same save and walk. For each page (the entry the cursor is on): A's lost letters, and whether the walked VDP1 command list is the same in both
(its raw commands; without the polygons; the 16 x 16 sprites' textures), after the 16 frames each page is given, and (both runs made with
--steps) after each frame of the Down tap that reached it. Then X003's free list (pool indices) before the bookcase opened and after it closed.
A page where A lost no letter must be the same in B: the fix changes nothing else a player sees.

    python -I emu/bookcase_cmp.py A.json B.json [--out REPORT.txt]

Exit 1 when a page A drew whole differs in B, or the free lists differ."""
import sys, json, argparse


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('a'); ap.add_argument('b'); ap.add_argument('--out')
    x = ap.parse_args()
    A, B = (json.load(open(p, encoding='utf-8')) for p in (x.a, x.b))
    lines, bad = [], 0

    def say(t):
        lines.append(t); print(t, flush=True)
    pa, pb = ({p['at']: p for p in r['pages']} for r in (A, B))
    say(f'A {x.a}: {len(pa)} pages; B {x.b}: {len(pb)} pages; the same entries: {sorted(pa) == sorted(pb)}')
    if sorted(pa) != sorted(pb): bad += 1
    whole = same = diff = lost_n = 0
    step_same = step_diff = step_none = step_after = 0
    short = lambda p: p['list'][0] < p['list'][1] or p['text'][0] < p['text'][1]
    prev = {p['at']: A['pages'][k - 1] if k else None for k, p in enumerate(A['pages'])}   # the page the Down tap left (walk order)
    for at in sorted(set(pa) & set(pb)):
        p, q = pa[at], pb[at]
        lost = short(p)
        if lost:
            lost_n += 1
            say(f'page {at} {p["name"]}: A lost letters (list {p["list"]}, text {p["text"]}: {p.get("list_lost")} {p.get("text_lost")}); '
                f'B list {q["list"]}, text {q["text"]}; the commands the same: {p["vdp1"][1:] == q["vdp1"][1:]} (A {p["vdp1"][0]}, B {q["vdp1"][0]} commands)')
            continue
        whole += 1
        if p['vdp1'] == q['vdp1']: same += 1
        else:
            diff += 1; bad += 1
            say(f'DIFFERS page {at} {p["name"]}: A {p["vdp1"]} B {q["vdp1"]}')
        sa, sb = p.get('steps') or [], q.get('steps') or []
        if not sa or not sb or not any(sa) or not any(sb): step_none += 1
        elif prev.get(at) and short(prev[at]): step_after += 1       # (the frames still show the page before, which A drew short)
        elif sa == sb: step_same += 1
        else:
            step_diff += 1; bad += 1
            k = next(i for i, (u, v) in enumerate(zip(sa, sb)) if u != v) if len(sa) == len(sb) else -1
            say(f'DIFFERS page {at} {p["name"]}: the frames of the Down tap differ from frame {k}')
    say(f'pages A drew whole: {whole}, the VDP1 command list the same in B on {same}, different on {diff}; pages A lost letters on: {lost_n}')
    say(f'the frames of each Down tap (--steps): the same on {step_same}, different on {step_diff}, not recorded on {step_none}, '
        f'not compared on {step_after} (the tap left a page A drew short)')
    fa, fb = A.get('free_list'), B.get('free_list')
    if fa and fb:
        for k, w in enumerate(('before the bookcase opened', 'after it closed')):
            ok = fa[k] == fb[k]
            if not ok: bad += 1
            say(f'X003\'s free list {w}: {len(fa[k])} and {len(fb[k])} elements, {"the same order" if ok else "DIFFERENT"}')
    say(f'free elements before/after: A {A.get("free_before_after")}, B {B.get("free_before_after")}')
    say('PASS' if not bad else f'FAIL ({bad})')
    if x.out: open(x.out, 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
