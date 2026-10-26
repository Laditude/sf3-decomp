"""Which disc files sit in work RAM in a set of save states, and at what address.

    python -I emu/residency.py OUT.json IMAGE.bin STATE_OR_GLOB... [--files X0,X1,X3,X5,BIN] [--gs ADDR] [--jobs N]

Each file (code modules X0*, scenes X1*, effect overlays X3*, text banks X5*, other .BIN files; files over 128 KB are
split into 32 KB sections, which is how EFFECT.BIN is loaded) is looked for in every state's work RAM (H 0x06000000,
L 0x00200000): up to 8 distinctive 16-byte pieces of the file vote on a base address, then the file is compared there
in 32-byte blocks. Per file and base the output gives the number of states holding it, how many hold at least 90% of it
(full), how many have its first 64 bytes there (head), the best match, the longest matching span (a module partly
overwritten by a later one shows as a prefix starting at 0) and example states. Writable data inside a module makes a
resident module match a little under 100%. A hit without the head is a piece of the file inside another one: scenes
and some modules carry identical copies of library code.
--gs ADDR: the word holding the game-state pointer (S1 0x06028854, S3 0x0602A054); records each state's scene (+0x10).
"""
import sys, os, re, glob, json, hashlib, collections, multiprocessing as mp
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(HERE, '..', 'tools', 'disc'))
from beetle import sections, be16_words
from iso import Iso

ANCHORS, PIECE, BLOCK, SECTION, BIG = 8, 16, 32, 0x8000, 0x20000
REGIONS = (('H', 0x06000000), ('L', 0x00200000))
G = {}


def pick(name):
    up = name.upper()
    for k in G['kinds']:
        if k == 'BIN' and up.endswith('.BIN') and not up.startswith('X'): return True
        if up.startswith(k): return True
    return False


def images(path):
    """[(name, file id, data)] for the chosen files; big files as 32 KB sections named FILE#n."""
    iso, out, seen = Iso(path), [], {}
    for e in iso.walk():
        if '/' in e['name'] or not pick(e['name']) or e['size'] < 64: continue
        d = iso.read(e['lba'], e['size'])
        parts = [(e['name'], d)] if len(d) <= BIG else \
                [(f"{e['name']}#{k}", d[o:o + SECTION]) for k, o in enumerate(range(0, len(d), SECTION))]
        for n, b in parts:
            h = hashlib.sha1(b).hexdigest()
            if h in seen: seen[h]['aliases'].append(n); continue
            seen[h] = dict(name=n, id=e['dirindex'], size=len(b), sha1=h, aliases=[], data=b, anchors=anchors(b))
            out.append(seen[h])
    return out


def anchors(d):
    """Offsets of up to 8 spread 16-byte pieces with at least 10 different byte values (not padding or tables)."""
    res = []
    for k in range(ANCHORS):
        o = (len(d) - PIECE) * (2 * k + 1) // (2 * ANCHORS) & ~1
        for s in range(o, min(o + 256, len(d) - PIECE), 2):
            if len(set(d[s:s + PIECE])) >= 10: res.append(s); break
    return sorted(set(res))


def compare(d, ram, at):
    """Fraction of 32-byte blocks equal at RAM offset at, and the longest run of equal blocks (2-block gaps allowed)."""
    n = (len(d) + BLOCK - 1) // BLOCK
    eq = [0 <= at + i * BLOCK and ram[at + i * BLOCK:at + i * BLOCK + BLOCK] == d[i * BLOCK:i * BLOCK + BLOCK]
          for i in range(n)]
    best, cur, gap, start = (0, 0), None, 0, 0
    for i, e in enumerate(eq + [False] * 3):
        if e:
            if cur is None: cur = i
            gap, start = 0, i + 1
            if start - cur > best[1] - best[0]: best = (cur, start)
        elif cur is not None:
            gap += 1
            if gap > 2: cur = None
    return sum(eq) / n, (best[0] * BLOCK, min(best[1] * BLOCK, len(d))), all(eq[:2])


def init(imgs, gs):
    G['imgs'], G['gs'] = imgs, gs


def scan(path):
    try:
        s = sections(path)['MAIN']
    except Exception as ex:
        return path, None, f'{type(ex).__name__}: {ex}'
    rams = {t: (base, be16_words(s['WorkRAM' + t])) for t, base in REGIONS}
    scene = None
    if G['gs']:
        h = rams['H'][1]; o = G['gs'] - 0x06000000
        p = int.from_bytes(h[o:o + 4], 'big') - 0x06000000
        if 0 <= p < len(h) - 0x12: scene = int.from_bytes(h[p + 0x10:p + 0x12], 'big')
    hits = []
    for im in G['imgs']:
        d = im['data']; votes = collections.Counter()
        for a in im['anchors']:
            for t, (base, ram) in rams.items():
                piece, q, k = d[a:a + PIECE], 0, 0
                while k < 40:
                    q = ram.find(piece, q)
                    if q < 0: break
                    votes[(t, q - a)] += 1; q += 2; k += 1
        need = 2 if len(im['anchors']) >= 2 else 1
        for (t, at), v in votes.items():
            if v < need or at & 1: continue
            frac, span, head = compare(d, rams[t][1], at)
            if frac >= 0.25 or span[1] - span[0] >= 2048:
                hits.append((im['name'], rams[t][0] + at, round(frac, 4), span, head))
    return path, (scene, hits), None


def states(args):
    out = []
    for a in args:
        fs = glob.glob(glob.escape(a[:-1]) + '*') if a.endswith('*') else [a]
        out += [f for f in fs if re.search(r'\.state\d*$', f) and os.path.isfile(f)]
    return sorted(set(out))


def main():
    argv, opt = [], {'--files': 'X0,X1,X3,X5,BIN', '--gs': None, '--jobs': str(max(1, (os.cpu_count() or 2) - 2))}
    it = iter(sys.argv[1:])
    for a in it:
        if a in opt: opt[a] = next(it)
        else: argv.append(a)
    out, image, paths = argv[0], argv[1], states(argv[2:])
    G['kinds'] = [k.strip().upper() for k in opt['--files'].split(',')]
    imgs = images(image)
    gs = int(opt['--gs'], 16) if opt['--gs'] else None
    print(f'{len(imgs)} images from {os.path.basename(image)}, {len(paths)} states', flush=True)
    agg, errors, scenes = {}, [], {}
    with mp.Pool(int(opt['--jobs']), initializer=init, initargs=(imgs, gs)) as pool:
        for i, (path, res, err) in enumerate(pool.imap_unordered(scan, paths, chunksize=2)):
            if err: errors.append([os.path.basename(path), err]); continue
            scene, hits = res; st = os.path.basename(path); scenes[st] = scene
            for name, base, frac, span, head in hits:
                a = agg.setdefault((name, base), dict(states=0, full=0, head=0, best=0, span=[0, 0], examples=[],
                                                      scenes=set()))
                a['states'] += 1; a['full'] += frac >= 0.9; a['head'] += head
                if frac > a['best']: a['best'], a['examples'] = frac, [st] + a['examples'][:2]
                elif len(a['examples']) < 3: a['examples'].append(st)
                if span[1] - span[0] > a['span'][1] - a['span'][0]: a['span'] = list(span)
                if scene is not None: a['scenes'].add(scene)
            if (i + 1) % 50 == 0: print(f'  {i + 1}/{len(paths)}', flush=True)
    files = {}
    for im in imgs:
        bases = sorted(([f'{b:08X}', a] for (n, b), a in agg.items() if n == im['name']),
                       key=lambda x: (-x[1]['full'], -x[1]['states']))
        files[im['name']] = dict(id=im['id'], size=im['size'], sha1=im['sha1'], aliases=im['aliases'],
                                 anchors=len(im['anchors']),
                                 bases=[dict(base=b, states=a['states'], full=a['full'], head=a['head'], best=a['best'],
                                             span=[f'{a["span"][0]:X}', f'{a["span"][1]:X}'], examples=a['examples'],
                                             scenes=sorted(a['scenes'])[:40]) for b, a in bases])
    json.dump(dict(image=os.path.basename(image), states=len(paths) - len(errors), errors=errors, files=files,
                   scene_of_state=scenes), open(out, 'w', encoding='utf-8', newline='\n'), indent=1)
    seen = sum(1 for f in files.values() if f['bases'])
    print(f'done: {seen}/{len(files)} files found resident; {len(errors)} unreadable states -> {out}')


if __name__ == '__main__':
    main()
