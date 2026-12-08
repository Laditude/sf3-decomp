"""The cartridge code block in Beetle (cart1, 6 Dec 2026; decomp/include/cart_map.h "the code block", OPT_CART_CODE_TEST): an image
built with the developer item cart-code-test (tools/builder/build.py definitive --developer --enable cart-code-test ...) played on the
cart-watch core with the 4 MB cartridge (emu/cart_watch.py --prof around emu/cart_play.py's battle: the owner's real battle save,
AI on both sides, a SYNTHETIC aid), then:
- the block in the cartridge (end.state) equals the image's _CART.BIN (read from the image, or --block), its header magic 'CRTC';
- the test log (CART_LOG, the block's header +16): turn ends tested > 0, the three places' sums equal (no turn end where they differed),
  none without the block; the ticks of the free-running timer (phi / 128: 128 CPU cycles a tick) per place over CART_TEST_LOOPS calls
  a turn end -> cycles a call from the cartridge's cached mirror, its cache-through mirror and the copy in work RAM-H;
- the cycle profile (the core's own clock: waits, cache misses and bus stalls included): the cycles and instructions charged to the
  test function's addresses on the cartridge (both mirrors, which the profile folds together) and to the copy on the stack;
- the cart watch (emu/cart_watch.py's rule, ca3: the switches of the image's sidecar own their map ranges): nothing in the other ranges was read, written or run.

    python -I emu/cart_code_test.py IMAGE.cue OUT [--block _CART.BIN] [--battle 12000] [--hp-scale 8]

Writes OUT/result.txt; exit 0 when every check passes. Beetle's timing is a model: real hardware is unproven."""
import os, sys, json, struct, argparse, subprocess
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
LOG_WORDS = ('turn ends', 'sum cached', 'sum cache-through', 'sum work RAM', 'differed', 'ticks cached', 'ticks cache-through',
             'ticks work RAM', 'stack copy at', 'function at', 'without the block', 'last unit')
lines, checks = [], []


def say(t):
    lines.append(t); print(t, flush=True)


def check(ok, t):
    checks.append(bool(ok)); say(('PASS ' if ok else 'FAIL ') + t)


def image_file(cue, name):
    """a root file of the image (its first track: the cue's first FILE), by tools/disc/iso.py"""
    sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'tools', 'disc'))
    from iso import Iso
    track = next(ln.split('"')[1] for ln in open(cue, encoding='utf-8', errors='replace') if ln.strip().upper().startswith('FILE'))
    iso = Iso(os.path.join(os.path.dirname(os.path.abspath(cue)), track))
    e = next(x for x in iso.walk() if x['name'] == name)
    return iso.read(e['lba'], e['size'])


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('image'); ap.add_argument('out')
    ap.add_argument('--block', help='the block file (default: _CART.BIN read from the image\'s first track)')
    ap.add_argument('--battle', type=int, default=12000)
    ap.add_argument('--hp-scale', type=int, default=8, help="emu/cart_play.py --hp-scale: the owner's battle save ends after two combats, so the test battle is lengthened")
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    play = os.path.join(a.out, 'play')
    rc = subprocess.run([sys.executable, '-I', os.path.join(HERE, 'cart_watch.py'), play, '--image', a.image, '--prof',
                         os.path.join(HERE, 'cart_play.py'), a.image, play, '--idle', '600', '--skip', 'save,hq', '--battle', str(a.battle),
                         '--hp-scale', str(a.hp_scale)]).returncode
    say(f'cart_play (battle only) under cart_watch: exit {rc} (0 all good, 3 a range no switch owns was touched)')
    import beetle
    block = open(a.block, 'rb').read() if a.block else image_file(a.image, '_CART.BIN')
    c, _ = beetle.load(os.path.join(play, 'end.state'))
    got = c.read_bytes(0x02424000, len(block))
    hdr = struct.unpack('>16I', got[:64])
    log = hdr[4:16]
    same = got[:16] == block[:16] and got[64:] == block[64:]
    check(got[:4] == b'CRTC' and same, f'the cartridge holds the block at 0x22424000 ({len(block)} bytes; the header and code equal the file\'s, the log apart)')
    say('the log: ' + ', '.join(f'{n} {v:#x}' if 'at' in n else f'{n} {v}' for n, v in zip(LOG_WORDS, log)))
    n = log[0]
    check(n > 0, f'the test ran at {n} turn ends')
    check(log[1] == log[2] == log[3] and log[4] == 0, f'the three places return the same sum ({log[1]}, {log[2]}, {log[3]}); turn ends that differed: {log[4]}')
    check(log[10] == 0, f'no turn end found the block missing ({log[10]})')
    loops = 16
    cyc = {}
    for k, name in ((5, 'cached'), (6, 'cache-through'), (7, 'work RAM-H')):
        cyc[name] = log[k] * 128 / (n * loops) if n else 0
    say('per call, by the free-running timer (ticks x 128 / calls; a call sums 64 bytes): '
        + ', '.join(f'{k} {v:.0f} cycles' for k, v in cyc.items())
        + (f'; cached / work RAM {cyc["cached"] / cyc["work RAM-H"]:.2f}, cache-through / work RAM {cyc["cache-through"] / cyc["work RAM-H"]:.2f}' if cyc.get('work RAM-H') else ''))
    pf = os.path.join(play, 'prof.json')
    if os.path.isfile(pf):
        p = json.load(open(pf))
        fn, stk = log[9] & 0x0FFFFFFF, log[8]
        size = 36
        def tot(lo, hi):
            cy = ins = 0
            for k, (cv, iv) in p.items():
                w, ad = k.split(':'); ad = int(ad, 16)
                if w == '0' and lo <= ad < hi: cy += cv; ins += iv
            return cy, ins
        ca, sa = tot(fn, fn + size), tot(stk, stk + size)
        say(f'the cycle profile (master): the function on the cartridge {ca[0]:,} cycles / {ca[1]:,} instructions (cached and cache-through '
            f'calls together, {2 * n * loops} calls: {ca[0] / max(1, 2 * n * loops):.0f} a call), the copy in work RAM-H {sa[0]:,} cycles / '
            f'{sa[1]:,} instructions ({n * loops} calls: {sa[0] / max(1, n * loops):.0f} a call)')
        check(ca[1] > 0 and sa[1] > 0, f'the profile saw the function run on the cartridge and in work RAM-H (instructions {ca[1]:,} vs {sa[1]:,}: '
                                       f'{ca[1] / max(1, sa[1]):.2f}, 2.00 when every turn end\'s stack copy sat at the last one\'s address)')
    w = json.load(open(os.path.join(play, 'cart_watch.json')))
    t = w['touched']
    check(not any(t.values()) and not w['writes'], 'nothing read, wrote or ran in the ranges no switch of the build owns (' + ', '.join(w.get('held', [])) + ')')
    say('the map ranges: ' + '; '.join(f'{k} r{v["master"]}/{v["slave"]}/{v["dma"]} w{v["written"]} x{v["executed"]}' for k, v in w['ranges'].items()))
    ok = all(checks)
    say('PASS' if ok else 'FAIL')
    open(os.path.join(a.out, 'result.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')
    return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main())
