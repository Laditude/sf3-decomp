"""Shrink-lever measurements (22 Nov 2026; Work/analysis/shrink_levers_2026-11-22.md): builds the relinked engine modules
(relink_modules.py's own code, loaded from its source with three patches, nothing in the repo changes) with and without
linker relaxation, and reports the bytes per module.

    python -I tools/decomp/shrink_levers.py relink OUT [--relax] [--extra "FLAGS"] [--packed DIR] [MODULE ...]

The packed build the relink follows is the option-off one (default Work/decomp_build/S3/modules12p); the switches come
in as -D flags (--extra, or a file of OPT names with --opts). --relax: the compile gets -mrelax and the link --relax;
the sections' sizes are first measured by a compact preliminary link, the layout is made with them, and the final link
checks that no section outgrew its place. Writes OUT/sizes.json {module: {section address: [size without, size with]}}.
"""
import os, re, sys, json, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
src = open(os.path.join(HERE, 'relink_modules.py'), encoding='utf-8').read()
src = src.replace("HERE = os.path.dirname(os.path.abspath(__file__))", f"HERE = {HERE!r}", 1)
# 1: the final link relaxes
a = "hybrid.run([hybrid.tool('ld'), '-EB', '-T', ld, '-o', elf, *([wrap] if wrap else []), obj])"
assert a in src
src = src.replace(a, "hybrid.run([hybrid.tool('ld'), '-EB', *(['--relax'] if RELAX else []), '-T', ld, '-o', elf, *([wrap] if wrap else []), obj]); _final(name, elf, secs, place)")
# 3: --strip-debug: the debug byte read as 0 in the module's C and includes (a measurement of what its tests and prints cost)
RD = "text = open(p, encoding='utf-8').read()"
assert src.count(RD) == 1, src.count(RD)
src = src.replace(RD, "text = _read(p)", 1)
# 2: the sections' relaxed sizes before the layout
b = "        secs = {n: v for n, v in secs.items() if n.startswith('.orig.')}\n"
assert b in src
src = src.replace(b, b + "        secs = _pre(name, obj, work, secs, x, lo)\n", 1)
HOOKS = r'''
RELAX = False
STRIP = False
def _read(p):
    t = open(p, encoding='utf-8').read()
    if STRIP:
        t = re.sub(r'MEM8\(0x06023A1E\)(?!\s*=[^=])', '0', t)
        t = re.sub(r'MEM8\((DEBUG_MODE|DEBUG_ON)\)(?!\s*=[^=])', '0', t)
        t = re.sub(r'(#define\s+(?:DEBUG_MODE|DEBUG_ON)\s+)MEM8\(0x06023A1E\)', r'\g<1>0', t)
    return t
SIZES = {}
FINAL_BAD = {}
OVERRIDE = {}
def _sizes_of(elf):
    heads = hybrid.run([hybrid.tool('objdump'), '-h', elf])
    return {n: int(sz, 16) for n, sz in re.findall(r'^\s*\d+\s+(\.orig\.\S+)\s+([0-9a-f]+)\s', heads, re.M)}
CUR = {}
def _pre(name, obj, work, secs, x, lo):
    SIZES[name] = {n[6:]: [v[0], v[0]] for n, v in secs.items()}
    CUR.update(name=name, obj=obj, work=work)
    return secs
def _link_sizes(place, secs):
    work, obj = CUR['work'], CUR['obj']
    lds = [f'PROVIDE({k} = 0x{v:08X});' for k, v in hybrid.LIBGCC.items()]
    new = {int(n.split('.')[2], 16): a for n, a in place.items()}
    for u in set(re.findall(r'(_fn_0x[0-9A-Fa-f]+)', open(os.path.join(work, '_fn.h')).read())):
        t = int(u[6:], 16); lds.append(f'PROVIDE(_{u} = 0x{new.get(t, t):08X});')
    lds += ['SECTIONS {'] + [f'  {n} 0x{a:08X} : {{ *({n}) }}' for n, a in sorted(place.items(), key=lambda kv: kv[1])]
    lds += ['  /DISCARD/ : { *(.comment) *(.note*) *(.eh_frame*) ' + hybrid.DATA_AT_DISCARD + ' }', '}']
    ld = os.path.join(work, 'pre.ld'); open(ld, 'w').write('\n'.join(lds) + '\n')
    elf = os.path.join(work, 'pre.elf')
    hybrid.run([hybrid.tool('ld'), '-EB', '--relax', '-T', ld, '-o', elf, obj])
    return _sizes_of(elf)
def _wrap(f):
    def g(x, secs, pins, lo, hi, islands, *a, **k):
        place = f(x, secs, pins, lo, hi, islands, *a, **k)
        if not RELAX: return place
        base = dict(secs); unrel = SIZES[CUR['name']]          # (secs hold the SAVEMAC wrapper's 24 bytes the object lacks)
        for it in range(10):
            sz = _link_sizes(place, secs)
            ch = False
            for n in list(secs):
                v = base[n][0] - (unrel[n[6:]][0] - sz[n])
                if it: v = max(secs[n][0], v)
                v = max(v, OVERRIDE.get((CUR['name'], n), 0))
                if v != secs[n][0]: secs[n] = (v, secs[n][1]); ch = True
            if not ch: return place
            place = f(x, secs, pins, lo, hi, islands, *a, **k)
        return place
    return g
def _final(name, elf, secs, place):
    sz = _sizes_of(elf)
    for n in secs: SIZES[name][n[6:]][1] = sz[n]
    bad = {n: (sz[n], secs[n][0]) for n in secs if sz[n] > secs[n][0]}
    if bad: FINAL_BAD[name] = bad
'''
src = src.replace("\nMODS, MODS_PACKED = None, None", HOOKS + "\nMODS, MODS_PACKED = None, None", 1)
src += chr(10).join(['', 'layout = _wrap(layout)', 'layout_fit = _wrap(layout_fit)', 'layout_backfill = _wrap(layout_backfill)', ''])
ns = {'__name__': 'relink_modules_shrink', '__file__': os.path.join(HERE, 'relink_modules.py')}
exec(compile(src, 'relink_modules(shrink)', 'exec'), ns)
R = ns


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('cmd', choices=['relink'])
    ap.add_argument('out')
    ap.add_argument('modules', nargs='*')
    ap.add_argument('--relax', action='store_true')
    ap.add_argument('--packed', default=R['PACKED'])
    ap.add_argument('--opts', help='file of switch names, one per line or space separated (NAME or NAME=N)')
    ap.add_argument('--strip-debug', action='store_true', help='measure with the debug byte (0x06023A1E) read as 0')
    ap.add_argument('--flags', default='', help='more compile flags (a lever experiment)')
    a = ap.parse_args()
    flags = os.environ.get('HYBRID_EXTRA_CFLAGS', '')
    if a.opts:
        for o in open(a.opts).read().split():
            flags += f' -DOPT_{o}' if '=' in o else f' -DOPT_{o}=1'
    flags += ' ' + a.flags
    if a.relax: flags += ' -mrelax'
    R['hybrid'].CFLAGS += flags.split()
    R['RELAX'] = a.relax
    R['STRIP'] = a.strip_debug
    rj = json.load(open(os.path.join(HERE, '..', 'builder', 'data', 'codespace_relinked.json')))['units']
    R['ROOM'].update({u: r['reserved'] for u, r in rj.items() if r['reserved']})    # banks_build.relink's ROOM
    R['PACKED'] = a.packed
    R['mods'](a.packed)
    names = [m.upper() for m in a.modules] or sorted(m for m in R['build_modules'].MODULES if m != '1ST')
    os.makedirs(a.out, exist_ok=True)
    pins = R['scan_pins'](a.out)
    man = []
    for n in names:
        for attempt in range(10):     # a section that comes out bigger in the final link than in the preliminary one: its size in
            R['FINAL_BAD'].pop(n, None)   # the final link is reserved and the layout made again
            try: man.append(R['relink'](n, a.out, pins.get(n, ()))); err = None
            except (R['RelinkError'], SystemExit) as e: err = str(e)
            fb = R['FINAL_BAD'].get(n)
            if err: print(f'{n}: attempt {attempt}: {err[:300]}', flush=True)
            if err is None and not fb: break
            if fb:
                for sec, (new, old) in fb.items(): R['OVERRIDE'][(n, sec)] = new
                if err is None: man.pop()
            else:
                m = re.search(r'section (\S+) LMA \[([0-9a-f]+),([0-9a-f]+)\] overlaps section (\S+) LMA \[([0-9a-f]+),([0-9a-f]+)\]', err)
                if not m: print(f'{n}: NOT RELINKED: {err}', flush=True); break
                for sec, lo_, hi_ in ((m.group(1), m.group(2), m.group(3)), (m.group(4), m.group(5), m.group(6))):
                    R['OVERRIDE'][(n, sec)] = max(R['OVERRIDE'].get((n, sec), 0), int(hi_, 16) - int(lo_, 16) + 1)
        else: print(f'{n}: NOT RELINKED after 10 tries', flush=True)
    json.dump(man, open(os.path.join(a.out, 'manifest.json'), 'w'), indent=0)
    json.dump({'sizes': R['SIZES'], 'final_bad': {k: v for k, v in R['FINAL_BAD'].items()}}, open(os.path.join(a.out, 'sizes.json'), 'w'))
    print('final link sections bigger than reserved:', R['FINAL_BAD'])


if __name__ == '__main__':
    main()
