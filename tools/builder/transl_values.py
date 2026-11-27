"""The fan translation's engine values (docs/TRANSLATION_CHANGES.md, 27 Nov 2026, the user's decision: read from the
player's translated discs at build time).

The C reads each changed constant as TRV(SITE_ID) (decomp/include/transl_values.h). data/translation/sites.json lists the
sites (module, file offset per disc, how to read it, the original value): our own description of where, never the
translation's values. This module reads the sites from the player's modules and writes what the builds take:

    values = extract({'S3': <track 1 .bin or .cue>, ...}, translated={'S3': True, ...})   {site id: value}, {id: disc}
    write_header(values, path)      the Saturn builds: `#define TRV_<ID> <value>` for each site that differs from the default
                                    (the file name decomp/include/transl_values_gen.h; absent = every default)
    write_json(values, path)        SF3PC's install: {"format": 1, "values": {id: value}} for every site (defaults included)

Reading from a module needs no knowledge of the translation: an original disc's module gives the original values. A disc
counts only when it is the translation's (the caller says which); sources in sites.json's source_order, the first
translated disc that has a site gives it, the rest keep the default.

    python -I tools/builder/transl_values.py header          rewrite decomp/include/transl_values.h from sites.json
    python -I tools/builder/transl_values.py check           that file is current (exit 1 if not)
    python -I tools/builder/transl_values.py show CUE [TAG]  the values read from one disc image (TAG: S1 S2 S3 PD, from its name)
"""
import os, sys, json

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
SITES_JSON = os.path.join(ROOT, 'data', 'translation', 'sites.json')
HEADER = os.path.join(ROOT, 'decomp', 'include', 'transl_values.h')
GEN_NAME = 'transl_values_gen.h'


class Mismatch(Exception):
    """a module that is not what sites.json describes (another size, another instruction at a site)"""


def sites():
    with open(SITES_JSON, encoding='utf-8') as f: return json.load(f)


def defaults(doc=None):
    return {s['id']: s['default'] for s in (doc or sites())['sites']}


def _iso():
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'disc'))
    from iso import Iso
    return Iso


def _track1(path):
    if not path.lower().endswith('.cue'): return path
    base = os.path.dirname(os.path.abspath(path))
    import re
    with open(path, encoding='utf-8', errors='replace') as f:
        for ln in f:
            m = re.match(r'\s*FILE\s+"([^"]+)"', ln) or re.match(r'\s*FILE\s+(\S+)', ln)
            if m: return os.path.join(base, m.group(1))
    raise Mismatch(f'{path}: a .cue that names no file')


def read_modules(path, names=('X003', 'X011', 'X017', 'X032')):
    """{module: bytes} from a disc image's file system (an installed disc folder works as in tools/disc/iso.py)"""
    iso = _iso()(_track1(path))
    want = {n + '.BIN': n for n in names}
    out = {}
    for e in iso.walk():
        if e['name'] in want: out[want[e['name']]] = iso.read(e['lba'], e['size'])
    return out


def read_site(kind, data, off):
    if kind == 'imm8':
        v = data[off]
        return v - 256 if v > 127 else v
    if kind == 'word16':
        return (data[off] << 8) | data[off + 1]
    if kind == 'add_or_zero':
        if data[off] >> 4 != 7: return 0
        v = data[off + 1]
        return v - 256 if v > 127 else v
    raise Mismatch('unknown kind ' + kind)


def read_disc(tag, mods, doc=None):
    """{site id: value} of the sites sites.json has for disc TAG (S1 S2 S3 PD), read from its modules MODS. Raises
    Mismatch when a module has another size than the translation's/original's (the in-place patch keeps it) or an
    instruction site holds another instruction"""
    doc = doc or sites()
    for m, size in doc['module_sizes'][tag].items():
        if m not in mods: raise Mismatch(f'{tag}: {m}.BIN is not on the disc')
        if len(mods[m]) != size: raise Mismatch(f'{tag} {m}.BIN is {len(mods[m])} bytes, expected {size}')
    out = {}
    for s in doc['sites']:
        at = s['at'].get(tag)
        if not at: continue
        d = mods[s['module']]
        op = s.get('op')
        if op and format(d[at['off'] - 1] >> 4, 'X') != op:
            raise Mismatch(f'{tag} {s["module"]}.BIN +0x{at["off"]:X} ({s["id"]}): not the expected instruction')
        out[s['id']] = read_site(s['kind'], d, at['off'])
    return out


PATCH_FOLDER = 'patch folder'      # the source name of a value taken from sites.json's own English list


def english(doc=None):
    """{site id: our own English layout value} (sites.json `english`): what a build takes where the translation is linked
    through its patch folder only (27 Nov 2026, O158)"""
    return {s['id']: s['english'] for s in (doc or sites())['sites']}


def extract(discs, translated, doc=None, patch=False):
    """DISCS {tag: image path}, TRANSLATED {tag: bool}: ({site id: value}, {site id: tag it came from}); every site is
    in the first dict (the default where no translated disc has it). PATCH: the translation is linked as its patch folder
    (it may be linked beside translated images too): each site no translated disc gave takes its `english` value
    (source PATCH_FOLDER); a translated image's own value always wins"""
    doc = doc or sites()
    values, src = defaults(doc), {}
    for tag in doc['source_order']:
        if not translated.get(tag) or not discs.get(tag): continue
        got = read_disc(tag, read_modules(discs[tag]), doc)
        for k, v in got.items():
            if k not in src:
                values[k] = v
                src[k] = tag
    if patch:
        for k, v in english(doc).items():
            if k not in src:
                values[k] = v
                src[k] = PATCH_FOLDER
    return values, src


def write_header(values, path, doc=None):
    """the generated include for the Saturn builds: a #define for each site that differs from its default"""
    d = defaults(doc)
    lines = ['/* generated by tools/builder/transl_values.py from the player\'s translated discs; do not edit or commit */']
    for k in d:
        if values.get(k, d[k]) != d[k]:
            lines.append(f'#define TRV_{k} {values[k]}')
    with open(path, 'w', newline='\n') as f: f.write('\n'.join(lines) + '\n')


def write_json(values, path, doc=None):
    d = defaults(doc)
    with open(path, 'w', newline='\n') as f:
        json.dump({'format': 1, 'values': {k: values.get(k, v) for k, v in d.items()}}, f, indent=1)
        f.write('\n')


def default_header(doc=None):
    """decomp/include/transl_values.h: the defaults (the original's), the Saturn defines and the PC table"""
    doc = doc or sites()
    L = ['/* The fan translation\'s engine values (docs/TRANSLATION_CHANGES.md, 27 Nov 2026). GENERATED by',
         ' * `python -I tools/builder/transl_values.py header` from data/translation/sites.json: do not edit.',
         ' *',
         ' * TRV(SITE_ID) is the value of one site, the original disc\'s unless the player\'s translated discs say otherwise.',
         ' *  - Saturn: TRV_<SITE_ID> from transl_values_gen.h, which the builder writes into the build\'s copy of decomp/include',
         ' *    before compiling (a #define for each value that differs); absent, the defaults below, so a build with no',
         ' *    translation is byte-identical to the original\'s code.',
         ' *  - PLATFORM_PC: sf3_trv[], an array of TRV_COUNT s32 the platform fills from the install before the game starts',
         ' *    (index TRVI_<SITE_ID>; the same ids and values as the generated header; data file {"format": 1, "values":',
         ' *    {id: value}} from tools/builder/transl_values.py write_json); TRV_DEFAULTS is its initial contents. */',
         '#ifndef TRANSL_VALUES_H', '#define TRANSL_VALUES_H', '#include "sf3.h"', '', '#ifdef PLATFORM_PC', 'enum {']
    ids = [s['id'] for s in doc['sites']]
    L += [f'    TRVI_{i},' for i in ids] + ['    TRV_COUNT', '};', 'extern s32 sf3_trv[TRV_COUNT];',
                                            '#define TRV_DEFAULTS { \\']
    L += [f'    {s["default"]}, /* {s["id"]} */ \\' for s in doc['sites']] + ['}', '#define TRV(ID) (sf3_trv[TRVI_##ID])', '',
                                                                              '#else', '', '#if defined(__has_include)',
                                                                              f'#if __has_include("{GEN_NAME}")',
                                                                              f'#include "{GEN_NAME}"', '#endif', '#endif', '']
    for s in doc['sites']:
        L += [f'#ifndef TRV_{s["id"]}', f'#define TRV_{s["id"]} {s["default"]}', '#endif']
    L += ['#define TRV(ID) (TRV_##ID)', '', '#endif', '', '#endif', '']
    return '\n'.join(L)


def main(a):
    if not a or a[0] not in ('header', 'check', 'show'):
        print(__doc__); return 2
    if a[0] == 'header':
        with open(HEADER, 'w', newline='\n') as f: f.write(default_header())
        print('wrote', HEADER); return 0
    if a[0] == 'check':
        cur = open(HEADER, encoding='utf-8').read() if os.path.isfile(HEADER) else ''
        if cur != default_header():
            print('decomp/include/transl_values.h is out of date: python -I tools/builder/transl_values.py header'); return 1
        print('transl_values.h current'); return 0
    import re
    path = a[1]
    tag = a[2] if len(a) > 2 else 'S3'
    for k, v in sorted(read_disc(tag, read_modules(path)).items()): print(f'{k} = {v}')
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
