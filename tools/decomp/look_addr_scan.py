"""Phase 5 look block: which save states are battles (X014 and X012 or X022 resident), and what the work RAM-H
window 0x060E0000-0x06100000 holds in each, read from the state files alone (no emulation).

    python -I tools/decomp/look_addr_scan.py OUT.json IMAGE.bin STATE_GLOB... [--gs 0x0602A054] [--jobs N]

Per state: the scene (game state +0x10), whether X002, X012, X022, X014, X013, X007, X008 sit at their bases (a module
counts when 90% of its 32-byte blocks are equal), and 256-byte blocks of the window as a string (1 = a non-zero
byte in the block other than a stack mark). The summary (`summary(json)`) gives, per 256-byte block, in how many battle states it is non-zero.
"""
import os, sys, re, glob, json, multiprocessing as mp
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
sys.path[:0] = [os.path.join(ROOT, 'emu'), os.path.join(ROOT, 'tools', 'disc')]
from beetle import sections, be16_words
from iso import Iso

LO, HI = 0x060E0000, 0x06100000
MODS = {'X002': 0, 'X012': 0x06070000, 'X022': 0x06070000, 'X014': 0x06088000, 'X013': 0x06080000,
        'X007': 0x06054500, 'X008': 0x06054500, 'X003': 0, 'X005': 0}
G = {}


def init(image, gs, bases):
    iso = Iso(image)
    G['gs'] = gs
    G['mods'] = {}
    for e in iso.walk():
        n = e['name'].upper()
        if n[:-4] in MODS and n.endswith('.BIN'): G['mods'][n[:-4]] = iso.read(e['lba'], e['size'])
    G['bases'] = bases


def frac(d, ram, at):
    n = len(d) // 32
    if at < 0 or at + n * 32 > len(ram): return 0.0
    return sum(ram[at + i * 32:at + i * 32 + 32] == d[i * 32:i * 32 + 32] for i in range(n)) / n


def scan(path):
    try:
        ram = be16_words(sections(path)['MAIN']['WorkRAMH'])
    except Exception as ex:
        return path, None, f'{type(ex).__name__}: {ex}'
    o = G['gs'] - 0x06000000
    p = int.from_bytes(ram[o:o + 4], 'big') - 0x06000000
    scene = int.from_bytes(ram[p + 0x10:p + 0x12], 'big') if 0 <= p < len(ram) - 0x12 else None
    res = {}
    for n, d in G['mods'].items():
        b = G['bases'].get(n, MODS.get(n))
        if b: res[n] = round(frac(d, ram, b - 0x06000000), 3)
    win = ram[LO - 0x06000000:HI - 0x06000000]
    MARK = bytes.fromhex('19670704')              # 1ST's stack marks (one word every 256 bytes): not data
    bm = ''.join('1' if any(win[i:i + 256]) and not (win[i:i + 4] == MARK and not any(win[i + 4:i + 256])) else '0'
                 for i in range(0, len(win), 256))
    return path, dict(scene=scene, res=res, win=bm), None


def main():
    argv, opt = [], {'--gs': '0x0602A054', '--jobs': '6', '--bases': ''}
    it = iter(sys.argv[1:])
    for a in it:
        if a in opt: opt[a] = next(it)
        else: argv.append(a)
    out, image, pats = argv[0], argv[1], argv[2:]
    paths = sorted({f for p in pats for f in glob.glob(p) if re.search(r'\.state\d*$', f)})
    bases = {k: int(v, 0) for k, v in (kv.split('=') for kv in opt['--bases'].split(',') if kv)}
    res, errs = {}, []
    with mp.Pool(int(opt['--jobs']), initializer=init, initargs=(image, int(opt['--gs'], 0), bases)) as pool:
        for path, r, err in pool.imap_unordered(scan, paths, 4):
            if err: errs.append([path, err])
            else: res[path] = r
    json.dump(dict(image=image, states=res, errors=errs), open(out, 'w'))
    print(len(res), 'states', len(errs), 'errors ->', out)


if __name__ == '__main__':
    main()
