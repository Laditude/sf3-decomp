"""Shrink-lever measurements (22 Nov 2026; Work/analysis/shrink_levers_2026-11-22.md): builds the relinked engine modules
(relink_modules.py's own code, loaded from its source with one patch, nothing in the repo changes) with and without
linker relaxation, and reports the bytes per module.

    python -I tools/decomp/shrink_levers.py relink OUT [--relax] [--extra "FLAGS"] [--packed DIR] [MODULE ...]

The packed build the relink follows is the option-off one (default Work/decomp_build/S3/modules12p); the switches come
in as -D flags (--flags, or a file of OPT names with --opts). --relax: relink_modules.RELAX (since 23 Nov 2026 the relink's
own: -mrelax, --relax, the layout redone with the relaxed sizes until they hold; the shipped relinked builds use it,
banks_build.py relink). --strip-debug: the debug byte read as 0 by rewriting the C as it is read (a measurement; since 23
Nov 2026 the switch OPT_STRIP_DEBUG does it in the C: --flags -DOPT_STRIP_DEBUG=1). Writes OUT/manifest.json and
OUT/sizes.json {module: {'unrelaxed': bytes, 'relaxed': bytes}} for the relaxed modules.
"""
import os, re, sys, json, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
src = open(os.path.join(HERE, 'relink_modules.py'), encoding='utf-8').read()
src = src.replace("HERE = os.path.dirname(os.path.abspath(__file__))", f"HERE = {HERE!r}", 1)
# --strip-debug: the debug byte read as 0 in the module's C and includes (a measurement of what its tests and prints cost)
RD = "text = open(p, encoding='utf-8').read()"
assert src.count(RD) == 1, src.count(RD)
src = src.replace(RD, "text = _read(p)", 1)
HOOKS = r'''
STRIP = False
def _read(p):
    t = open(p, encoding='utf-8').read()
    if STRIP:
        t = re.sub(r'MEM8\(0x06023A1E\)(?!\s*=[^=])', '0', t)
        t = re.sub(r'MEM8\((DEBUG_MODE|DEBUG_ON)\)(?!\s*=[^=])', '0', t)
        t = re.sub(r'(#define\s+(?:DEBUG_MODE|DEBUG_ON)\s+)MEM8\(0x06023A1E\)', r'\g<1>0', t)
    return t
'''
src = src.replace("\nMODS, MODS_PACKED = None, None", HOOKS + "\nMODS, MODS_PACKED = None, None", 1)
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
    R['hybrid'].CFLAGS += flags.split()
    R['RELAX'] = a.relax
    R['STRIP'] = a.strip_debug
    rj = json.load(open(os.path.join(HERE, '..', 'builder', 'data', 'codespace_relinked.json')))['units']
    R['ROOM'].update({u: r['reserved'] for u, r in rj.items() if r['reserved'] and u != 'X003'})    # banks_build.relink's ROOM
    R['HOLE'].update({'X003': (0x0603A604, 0x6A0)})                                  # (X003's items' text: a hole, O73)
    R['PACKED'] = a.packed
    R['mods'](a.packed)
    names = [m.upper() for m in a.modules] or sorted(m for m in R['build_modules'].MODULES if m != '1ST')
    os.makedirs(a.out, exist_ok=True)
    pins = R['scan_pins'](a.out)
    man = []
    for n in names:
        try: man.append(R['relink'](n, a.out, pins.get(n, ())))
        except (R['RelinkError'], SystemExit) as e: print(f'{n}: NOT RELINKED: {e}', flush=True)
    json.dump(man, open(os.path.join(a.out, 'manifest.json'), 'w'), indent=0)
    json.dump({m['module']: {'unrelaxed': m['unrelaxed'], 'relaxed': m['hi'] - m['lo'] + (m['ext'][1] - m['ext'][0] if m.get('ext') else 0) - m['free'] - sum(e - s for s, e in m['islands'])}
               for m in man if m.get('relaxed')}, open(os.path.join(a.out, 'sizes.json'), 'w'), indent=0)


if __name__ == '__main__':
    main()
