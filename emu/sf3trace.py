"""Call graph and code coverage from real play, with the tracing Beetle core.

    python -I emu/sf3trace.py OUT.json DISC.cue STATE_OR_GLOB... --scenario s1|s2|s3|pd
                              [--frames 600] [--seeds 1] [--jobs N] [--cart "Backup Memory"]

The core is Beetle Saturn v1.32.1 (the version of the owner's RetroArch core) with tools/tracecore/sf3trace.patch:
the master SH-2 logs every BSR/BSRF/JSR/JMP/BRAF (site, target, kind, count) and sets a bit for every instruction it
executes. Emulation is unchanged (RAM and video hashes equal the official core's with tracing on).

Each state runs FRAMES frames with a fixed pseudo-random pad sequence (seeded by the state's name), so menus open,
cursors move and turns are taken (--seeds N: N different sequences per state, each from the state; the first is the
one-seed run's). Every frame the resident modules are identified by the first 32 bytes at their
load addresses; when that set changes, the trace so far is filed under the modules that were resident and cleared.
Addresses are attributed to module + offset; anything outside a known module is "RAM" (cartridge code, code copied
to RAM, stacks).

OUT.json: {"modules": {name: {"base", "size", "entries": {off: calls}, "edges": [[site_off, target_module,
target_off, kind, count]], "covered": [[start_off, end_off], ...]}}, "states": [...]}. kind: 0 BSR, 1 BSRF, 2 JSR,
3 JMP, 4 BRAF. Results from several runs merge with --merge OUT.json IN.json...
"""
import sys, os, re, glob, json, random, ctypes as C, multiprocessing as mp, gzip
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(HERE, '..', 'tools', 'disc'))
sys.path.insert(0, os.path.join(HERE, '..', 'tools', 'sh2'))
from libretro_host import Host, PAD
from beetle import rzip
from iso import Iso
from disasm import exports, find_base

CORE = 'P:/sf3-toolchain/beetle-saturn/mednafen_saturn_libretro.dll'
SCENE_BASE = {'s1': 0x0605F000, 's2': 0x0605E000, 's3': 0x0605E000, 'pd': 0x0605E000}
EFFECT_BASE = {'s1': 0x0604A800, 's2': 0x06049000}          # X3 spell overlays
CONTAINER = {'EFFECT.BIN': (0x06048D00, 0x8000)}             # S3/PD: 32 KB sections
NO_TABLE = {'s1': {'X019.BIN': 0x060A0000}}                  # measured load addresses of files without an export table
FALLBACK = {'X001.BIN': {'s1': 0x060FD000, 's2': 0x060FD000, 's3': 0x060F6000, 'pd': 0x060F6000}}  # SF3X's X001 is
                                                                     # longer than its export targets allow find_base
# Measured load addresses (docs/MODULES.md "Load addresses in every scenario"), used when find_base can't place a
# file: SF3X points export-table entries of patched modules at cartridge hooks.
_S3 = dict(X002=0x0602A000, X003=0x06036800, X004=0x06048000, X005=0x0603C900, X006=0x06043D00, X007=0x06054500,
           X008=0x06054500, X009=0x06037000, X011=0x06068000, X012=0x06070000, X013=0x06080000, X014=0x06088000,
           X015=0x0609D800, X016=0x06088000, X017=0x06088000, X018=0x06088000, X019=0x060A0000, X021=0x06068000,
           X022=0x06070000, X023=0x06078000, X024=0x0028C000, X025=0x06078000, X026=0x06078000, X027=0x06078000,
           X031=0x0604C800, X032=0x06088000, X033=0x06078000, X035=0x06088000, X039=0x060C0100, X044=0x06078000,
           X045=0x060A0000, X046=0x06040000, X048=0x06048D00, X049=0x06048D00)
_S1 = dict(X002=0x06028800, X003=0x06034B00, X004=0x06048000, X005=0x0603DC00, X006=0x06046000, X007=0x06056000,
           X008=0x06056000, X009=0x06035000, X011=0x06068000, X012=0x06070000, X013=0x06080000, X014=0x06088000,
           X015=0x0609D800, X016=0x06088000, X017=0x06088000, X018=0x06088000, X019=0x060A0000, X021=0x06068000,
           X022=0x06070000, X023=0x06078000, X024=0x0607B000, X026=0x06078000, X031=0x06053000, X032=0x06088000,
           X033=0x06078000, X035=0x06088000, X039=0x060C0100, X046=0x06046000, X049=0x060A0000)
_S2 = dict(X002=0x0602A000, X003=0x06036000, X004=0x06048000, X005=0x0603C100, X006=0x06044800, X007=0x06054800,
           X008=0x06054800, X009=0x06036000, X011=0x06068000, X012=0x06070000, X013=0x06080000, X014=0x06088000,
           X015=0x0609D800, X016=0x06088000, X017=0x06088000, X018=0x06088000, X021=0x06068000, X022=0x06070000,
           X023=0x06078000, X024=0x0028C000, X025=0x06078000, X026=0x06078000, X031=0x0604C800, X032=0x06088000,
           X033=0x06078000, X035=0x06088000, X039=0x060C0100, X046=0x06060000, X048=0x06049000, X049=0x060A0000)
KNOWN = {s: {k + '.BIN': v for k, v in t.items()} for s, t in (('s1', _S1), ('s2', _S2), ('s3', _S3), ('pd', _S3))}
HEAD, PROBE = 32, 16
G = {}


def modules(image, scen):
    """[(name, base, data)] for code that loads at a fixed address: 1ST, X0 modules, scenes, X3 overlays, sections."""
    iso, out = Iso(image), []
    for e in iso.walk():
        n = e['name'].upper()
        if '/' in n: continue
        if n == '1ST.BIN' or n.startswith('X0') or n.startswith('X1') or n.startswith('X3') or n in CONTAINER:
            d = iso.read(e['lba'], e['size'])
            if n == '1ST.BIN': out.append((n, 0x06004000, d))
            elif n.startswith('X0'):
                b = FALLBACK.get(n, {}).get(scen)
                if not b:
                    try: b = find_base(d) if exports(d) else NO_TABLE.get(scen, {}).get(n)
                    except IndexError: b = None
                b = b or KNOWN.get(scen, {}).get(n)
                if b: out.append((n, b, d))
            elif n.startswith('X1'): out.append((n, SCENE_BASE[scen], d))
            elif n.startswith('X3') and scen in EFFECT_BASE: out.append((n, EFFECT_BASE[scen], d))
            elif n in CONTAINER:
                b, sz = CONTAINER[n]
                out += [(f'{n}#{k}', b, d[o:o + sz]) for k, o in enumerate(range(0, len(d), sz))]
    return out


class Tracer:
    def __init__(self, cue, mods, cart):
        self.h = Host(core=CORE, options={'beetle_saturn_cart': cart})
        L = self.L = self.h.lib
        L.retro_sf3trace_edges.restype = C.c_size_t; L.retro_sf3trace_coverage.restype = C.c_void_p
        self.h.load_game(cue)
        self.mods = {n: (b, len(d)) for n, b, d in mods}
        self.by_head, self.at_base = {}, {}
        for n, b, d in mods:
            self.by_head.setdefault((b, d[:HEAD]), []).append((n, d))
            probes = [o for o in (len(d) // 4 & ~3, len(d) // 2 & ~3, 3 * len(d) // 4 & ~3) if o + PROBE <= len(d)]
            self.at_base.setdefault(b, []).append((n, [(o, d[o:o + PROBE]) for o in probes]))
        self.bases = sorted({b for _, b, _ in mods})
        self.seen = {}                            # base -> (RAM head, decision): reused while the head is unchanged
        self.out = {}

    def resident(self):
        """Modules in RAM: the file's first 32 bytes at its base; when the game or SF3X has rewritten words there
        (hooks, export rewrites), two of three 16-byte samples from inside the file decide."""
        res = ['1ST.BIN']
        for b in self.bases:
            if b == 0x06004000: continue
            try: head = self.h.read(b, HEAD)
            except ValueError: continue
            hit = self.seen.get(b)
            if hit and hit[0] == head:
                if hit[1]: res.append(hit[1])
                continue
            c = self.by_head.get((b, head))
            name = None
            if c and len(c) > 1:                  # identical heads: the longest matching start decides
                ram = self.h.read(b, 0x400)
                c = sorted(c, key=lambda nd: -next((i for i in range(min(len(nd[1]), 0x400)) if nd[1][i] != ram[i]), 0x400))
            if c: name = c[0][0]
            else:
                best = 0
                for n, probes in self.at_base.get(b, []):
                    k = sum(1 for o, p in probes if self.h.read(b + o, PROBE) == p)
                    if k >= 2 and k > best: best, name = k, n
            self.seen[b] = (head, name)
            if name: res.append(name)
        return tuple(res)

    def where(self, addr, res):
        a = addr & 0x1FFFFFFF
        best = None
        for n in res:
            b, sz = self.mods[n]
            if b <= a < b + sz and (best is None or b > self.mods[best][0]): best = n
        return (best, a - self.mods[best][0]) if best else ('RAM', a)

    def mod(self, n):
        if n not in self.out:
            b, sz = self.mods.get(n, (0, 0))
            self.out[n] = dict(base=b, size=sz, entries={}, edges={}, cov=set())
        return self.out[n]

    def flush(self, res):
        L = self.L
        n = L.retro_sf3trace_edges(None, 0)
        if n:
            buf = (C.c_uint32 * (4 * n))(); L.retro_sf3trace_edges(buf, n)
            for i in range(n):
                s, t, k, c = buf[4 * i:4 * i + 4]
                sm, so = self.where(s, res); tm, to = self.where(t, res)
                m = self.mod(sm); key = (so, tm, to, k); m['edges'][key] = m['edges'].get(key, 0) + c
                if k in (0, 1, 2):
                    e = self.mod(tm)['entries']; e[to] = e.get(to, 0) + c
        cov = C.string_at(L.retro_sf3trace_coverage(), 0x60000)
        for region, base in ((0, 0x06000000), (0x10000, 0x00200000), (0x20000, 0x02400000)):
            size = 0x10000 if region < 0x20000 else 0x40000
            chunk = cov[region:region + size]
            for i in (j for j, v in enumerate(chunk) if v):
                v = chunk[i]
                for bit in range(8):
                    if v >> bit & 1:
                        m, o = self.where(base + i * 16 + bit * 2, res)
                        self.mod(m)['cov'].add(o)
        L.retro_sf3trace_reset()

    def run(self, blob, frames, seed):
        L, h = self.L, self.h
        h.load_state(blob)
        L.retro_sf3trace_reset(); L.retro_sf3trace_set(3)
        rnd = random.Random(seed); res = self.resident(); f = 0
        while f < frames:
            btn = rnd.choice(['B', 'B', 'B', 'A', 'UP', 'DOWN', 'LEFT', 'RIGHT', 'START', 'WAIT'])
            hold = rnd.randint(2, 8); idle = rnd.randint(4, 30)
            h.buttons = set() if btn == 'WAIT' else {PAD[btn]}
            for k in range(hold + idle):
                if k == hold: h.buttons = set()
                h.run(1); f += 1
                now = self.resident()
                if now != res: self.flush(res); res = now
        self.flush(res); L.retro_sf3trace_set(0)


def blob_of(path):
    d = open(path, 'rb').read()
    if d[:2] == b'\x1f\x8b': d = gzip.decompress(d)
    if d[:8] == b'#RZIPv\x01#': d = rzip(d)
    return d


def init(cue, image, scen, cart):
    G['t'] = Tracer(cue, modules(image, scen), cart)


def work(args):
    path, frames, seeds = args
    t = G['t']; t.out = {}
    try:
        blob = blob_of(path)
        for k in range(seeds): t.run(blob, frames, os.path.basename(path) + (f'#{k}' if k else ''))
    except Exception as ex:
        return path, None, f'{type(ex).__name__}: {ex}'
    return path, {n: dict(base=m['base'], size=m['size'], entries=m['entries'],
                          edges=[[k[0], k[1], k[2], k[3], c] for k, c in m['edges'].items()],
                          cov=sorted(m['cov'])) for n, m in t.out.items()}, None


def ranges(offs):
    out = []
    for o in sorted(offs):
        if out and o <= out[-1][1]: out[-1][1] = max(out[-1][1], o + 2)
        else: out.append([o, o + 2])
    return out


def merge_into(acc, mods):
    for n, m in mods.items():
        a = acc.setdefault(n, dict(base=m['base'], size=m['size'], entries={}, edges={}, cov=set()))
        for o, c in m['entries'].items(): a['entries'][int(o)] = a['entries'].get(int(o), 0) + c
        for so, tm, to, k, c in m['edges']: a['edges'][(so, tm, to, k)] = a['edges'].get((so, tm, to, k), 0) + c
        if 'cov' in m: a['cov'].update(m['cov'])
        else: a['cov'].update(o for s, e in m['covered'] for o in range(s, e, 2))


def write(out, acc, states):
    mods = {n: dict(base=f'{a["base"]:08X}', size=a['size'],
                    entries={f'{o:X}': c for o, c in sorted(a['entries'].items())},
                    edges=[[f'{so:X}', tm, f'{to:X}', k, c] for (so, tm, to, k), c in sorted(a['edges'].items(),
                                                                                         key=lambda kv: kv[0][:1] + kv[0][2:])],
                    covered=[[s, e] for s, e in ranges(a['cov'])]) for n, a in sorted(acc.items())}
    json.dump(dict(modules=mods, states=states), open(out, 'w', encoding='utf-8', newline='\n'), separators=(',', ':'))


def main():
    argv, opt = [], {'--scenario': None, '--frames': '600', '--seeds': '1', '--jobs': str(max(1, (os.cpu_count() or 2) - 2)),
                     '--cart': 'Backup Memory', '--image': None}
    it = iter(sys.argv[1:])
    if sys.argv[1:2] == ['--merge']:
        acc, states = {}, []
        for p in sys.argv[3:]:
            R = json.load(open(p, encoding='utf-8'))
            for n, m in R['modules'].items():
                m = dict(m, base=int(m['base'], 16), entries={int(o, 16): c for o, c in m['entries'].items()},
                         edges=[[int(so, 16), tm, int(to, 16), k, c] for so, tm, to, k, c in m['edges']])
                merge_into(acc, {n: m})
            states += R['states']
        write(sys.argv[2], acc, states); print('merged', len(states), 'states ->', sys.argv[2]); return
    for a in it:
        if a in opt: opt[a] = next(it)
        else: argv.append(a)
    out, cue, pats = argv[0], argv[1], argv[2:]
    image = opt['--image'] or next(os.path.join(os.path.dirname(cue), l.split('"')[1]) for l in open(cue, encoding='latin1')
                                  if l.strip().upper().startswith('FILE'))
    paths = sorted({f for p in pats for f in (glob.glob(glob.escape(p[:-1]) + '*') if p.endswith('*') else [p])
                    if re.search(r'\.state\d*$', f) and os.path.isfile(f)})
    print(f'{len(paths)} states, scenario {opt["--scenario"]}, {opt["--frames"]} frames each', flush=True)
    acc, states, errors = {}, [], []
    with mp.Pool(int(opt['--jobs']), initializer=init, initargs=(cue, image, opt['--scenario'], opt['--cart'])) as pool:
        for i, (path, mods, err) in enumerate(pool.imap_unordered(work, [(p, int(opt['--frames']), int(opt['--seeds'])) for p in paths])):
            if err: errors.append([os.path.basename(path), err]); continue
            merge_into(acc, mods); states.append(os.path.basename(path))
            if (i + 1) % 25 == 0: print(f'  {i + 1}/{len(paths)}', flush=True); write(out, acc, states)
    write(out, acc, states)
    print(f'done: {len(states)} states traced, {len(errors)} errors -> {out}')
    for e in errors[:10]: print('  error', *e)


if __name__ == '__main__':
    main()
