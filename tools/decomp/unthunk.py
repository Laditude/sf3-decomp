"""The S1, S2 and Premium Disc scene C's calls to SF3X's cartridge thunks, rewritten as calls of the scenario layer
(decomp/include/banks.h, decomp/s3/banks.c, docs/SCENARIO_BANKS.md). A dry run unless --apply.

    python -I tools/decomp/unthunk.py [--disc S1|S2|PD]... [FILE...] [--files] [--diff DIR] [--copies DIR] [--apply]

The ported scene files (tools/port/port_scenes.py) load files through SF3X's thunks in cartridge RAM, 0x02431200 +
8 x (8 x source + routine) (patches/sf3x/src/cart/hooks.s port_load): source 0 S2, 1 S1, 2 PD; routines 0-5 are 1ST's
loaders (the file id in r4 mapped from the source disc's numbering to the merged disc's, every other register passed
on), 6 is X002's force list capped at 60 entries (enum_short), 7 is X039's voice clip (its file id mapped). Their
decompiled C names the thunk by number as the callee of a call:

    (*(code *)0x2431250)(0x153,0);            (*(gh_code *)0x2431250)(...)            ((s32 (*)())0x02431250)(...)

or in an object-like macro (#define DM_FILE_LOAD ((s32 (*)())0x02431290)). The rewrite replaces that callee, and
nothing else, by the scenario layer's name for the same source and routine (bank_s1_file_load: banks.h's table
below), so the arguments, the result's use and every other byte of the text stay as they are. banks.h defines each
name as the thunk's own address while OPT_SCENARIO_BANKS is off (the same call, the same code) and as the layer's
function when it is on. One more kind: entry 7's address as a value (PD X1ENDING, X1SEWIN: a load's destination)
is X039's base 0x060C0100, which port_scenes.py's redirect_loads turned into the voice thunk with every other literal
0x060C0100 (so SF3X loads X039 over its own scene API there): bank_pd_x039_base, the ported number while the option
is off and 0x060C0100 when it is on. --apply also adds `#include "banks.h"` to decomp/s3/scenes/scene.h (once), which every scene
file includes, library blocks too.

Reported, never rewritten: a thunk address in a comment; one used other than as a callee (a value); and the other
cartridge addresses the scene C calls or reads (S1's transplanted engine functions at 0x02718000-0x027191D8, SF3X's
scene API at 0x024312C0 + 12 k), which need the engine work in docs/SCENARIO_BANKS.md §10 instead.

--files lists every file with its counts; --diff DIR writes a unified diff per file into DIR; --copies DIR writes the
rewritten files into DIR/<disc>/ (a compile check: tools never read them from there); --apply rewrites the files in
place (not before the scene C's test round allows it).
"""
import os, re, sys, argparse, difflib, collections

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
DISCS = {'S1': 's1', 'S2': 's2', 'PD': 'pd'}
THUNKS = 0x02431200
SOURCES = {0: 's2', 1: 's1', 2: 'pd'}                   # SF3X's source index (cart/hooks.s) -> the scene set
ROUTINES = {                                            # routine k: what the thunk ran, the layer's name for it
    0: ('1ST 0x06012238 load with callback (id, to, offset, bytes, cb, arg)', 'file_load_cb'),
    1: ('1ST 0x0601249C whole file with callback (id, to, cb, arg)', 'file_load_whole_cb'),
    2: ('1ST 0x060124BC whole file queued (id, to)', 'file_load'),
    3: ('1ST 0x060124DC part of a file queued (id, to, offset, bytes)', 'file_load_part'),
    4: ('1ST 0x060124F4 whole file loaded now (id, to)', 'file_load_wait'),
    5: ('1ST 0x06012510 part of a file loaded now (id, to, offset, bytes)', 'file_load_part_wait'),
    6: ('X002 export 20 force list (mode, out), capped at 60 (SF3X enum_short)', 'force_list'),
    7: ('X039 export 0 voice clip (id, sector)', 'voice_play'),
    8: ("X039's base 0x060C0100 as a value (a load's destination), which the port turned into entry 7", 'x039_base'),
    9: ("one of S1's engine functions SF3X copied to cartridge RAM (RENAME)", 's1 transplant'),
}
# other cartridge addresses the ported scene C names (port_scenes.py report, S1: transplant.py)
OTHER = {
    0x02718000: 'S1 X008 0x0605B5CC (transplanted, 152 bytes)',
    0x02718098: 'S1 X008 0x0605B700 (transplanted, 44 bytes)',
    0x027180C4: 'S1 X002 0x0602A27C (transplanted, 28 bytes)',
    0x027180E0: 'S1 X022 0x0607082C (transplanted, 164 bytes)',
    0x02718184: 'S1 X007 0x060566C4 (transplanted, 100 bytes)',
    0x027183D4: 'S1 X012 0x0607230C (transplanted, 84 bytes)',
    0x02718428: 'S1 X022 0x0607140C (transplanted, 88 bytes)',
    0x02718480: 'S1 X012 0x0607997C (transplanted, 1,920 bytes)',
    0x02718C00: 'S1 X012 0x060724C4 (transplanted, 788 bytes)',
    0x027191D4: 'the S1 port\'s return-0 stub (S1 calls with no S3 counterpart)',
    0x027191D8: 'S1 X008 slot 10 data pointer (60 x 52 bytes of field sprite parts)',
}
SCENE_API = (0x024312C0, 0x024312C0 + 12 * 32)          # SF3X's scene API (scenes/sdk/sf3.h SF3X_API(k))
# S1's engine functions whose C the layer has (banks.h, 12 Nov 2026): a call of one is rewritten to its name, as the
# thunks are (the callee only; off, the name is the cartridge address again)
RENAME = {
    0x02718000: 'bank_s1_x008_stat_pair',
    0x02718098: 'bank_s1_x008_tex_free',
    0x027180E0: 'bank_s1_x022_join',
    0x02718428: 'bank_s1_x022_obj_lit',
    0x027191D4: 'bank_s1_zero',
}
READS = {0x027191D8: 'bank_s1_x008_parts'}   # a read of the word rewritten to the name (banks.h: off, the same read)

LIT = r'0[xX]0?(2431[0-9A-Fa-f]{3})[uU]?\b'
CALLEE = re.compile(r'\(\s*\*\s*\(\s*(?:gh_)?code\s*\*\s*\)\s*' + LIT + r'\s*\)'          # (*(code *)0x2431250)
                    r'|\(\s*\(\s*s32\s*\(\s*\*\s*\)\s*\(\s*\)\s*\)\s*' + LIT + r'\s*\)')  # ((s32 (*)())0x02431250)
ANY = re.compile(LIT)
CART_CALL = re.compile(r'\(\s*\*\s*\(\s*\w+\s*\*\s*\)\s*0[xX]0?(2[4-7][0-9A-Fa-f]{5})\s*\)'
                       r'|\(\s*\(\s*[\w ]+\(\s*\*\s*\)\s*\([^()]*\)\s*\)\s*0[xX]0?(2[4-7][0-9A-Fa-f]{5})\s*\)')
CART_READ = re.compile(r'\*\s*\(\s*volatile\s+\w+\s*\*\s*\)\s*0[xX]0?(2[4-7][0-9A-Fa-f]{5})\b')
DEFINE = re.compile(r'^[ \t]*#[ \t]*define[ \t]+(\w+)[ \t]+$')
LITERAL_ARG = re.compile(r'^\(?\s*(?:\(\s*\w+\s*\)\s*)?(0[xX][0-9A-Fa-f]+|\d+)[uUlL]*\s*\)?$')


def api_name(addr):
    """the layer's name for a thunk address, or None for an address that isn't an entry"""
    k = addr - THUNKS
    if k < 0 or k >= 8 * 8 * 3 or k % 8: return None
    src, r = divmod(k // 8, 8)
    return f'bank_{SOURCES[src]}_{ROUTINES[r][1]}', SOURCES[src], r


def code_mask(t):
    """for each character of t, True outside comments and string or character literals"""
    m = bytearray(b'\x01') * len(t)
    i, n = 0, len(t)
    while i < n:
        c = t[i]
        if t.startswith('/*', i):
            j = t.find('*/', i + 2); j = n if j < 0 else j + 2
            m[i:j] = bytes(j - i); i = j
        elif t.startswith('//', i):
            j = t.find('\n', i); j = n if j < 0 else j
            m[i:j] = bytes(j - i); i = j
        elif c in '"\'':
            j = i + 1
            while j < n and t[j] != c:
                j += 2 if t[j] == '\\' else 1
            j = min(j + 1, n)
            m[i:j] = bytes(j - i); i = j
        else:
            i += 1
    return m


def call_args(t, i):
    """the argument texts of the call whose '(' is at t[i] (top-level commas), and the index after its ')'"""
    depth, start, args = 0, i + 1, []
    for j in range(i, len(t)):
        c = t[j]
        if c == '(':
            depth += 1
        elif c == ')':
            depth -= 1
            if depth == 0:
                a = t[start:j].strip()
                if a or args: args.append(a)
                return args, j + 1
        elif c == ',' and depth == 1:
            args.append(t[start:j].strip()); start = j + 1
    return args, len(t)


def line_of(t, i):
    return t.count('\n', 0, i) + 1


# ids the engine gives in S3's numbering: X002 export 6, the chapter file (S1 X1DREAM and X1OPMOV, the PD's X1DREAM,
# X1F3BKUP, X1BTLPRE, X1OPMOV, X1OPPREM: the window palette). SF3X's thunks mapped them through the source disc's map
ENGINE_IDS = re.compile(r'^x002_chapter_file_id\s*\(\s*\)$')
S3_VARIANTS = {2, 4, 5}                                         # routines banks.h has a bank_<set>_s3_ name for


def first_kind(t, at, arg):
    """literal | engine | computed for a call's first argument `arg` (the call at offset `at`): engine when it is X002's
    chapter file, or a variable the 4 lines before the call set from it"""
    if LITERAL_ARG.match(arg): return 'literal'
    if ENGINE_IDS.match(arg): return 'engine'
    if re.match(r'^\w+$', arg):
        ls = at
        for _ in range(5):
            ls = t.rfind('\n', 0, max(ls - 1, 0))
            if ls < 0: ls = 0; break
        if re.search(r'\b' + re.escape(arg) + r'\s*=\s*x002_chapter_file_id\s*\(\s*\)\s*;', t[ls:at]):
            return 'engine'
    return 'computed'


def _defines(t, at, mac):
    """the text at `at` is the value of macro `mac`'s #define"""
    ls = t.rfind('\n', 0, at) + 1
    d = DEFINE.match(t[ls:at])
    return bool(d) and d.group(1) == mac


def scan(path):
    """(sites, others, new text): sites are dicts {line, addr, name, src, routine, kind (call | macro | macro call),
    first (literal | computed | none)}; others are (line, addr, what, use) for thunk addresses not rewritten and other
    cartridge addresses"""
    t = open(path, encoding='utf-8', newline='').read()
    mask = code_mask(t)
    sites, others, edits, macros = [], [], [], {}
    taken = set()
    for m in CALLEE.finditer(t):
        a = int('0' + (m.group(1) or m.group(2)), 16)
        hit = api_name(a)
        if not mask[m.start()] or not hit:
            continue
        name, src, r = hit
        ls = t.rfind('\n', 0, m.start()) + 1
        le = t.find('\n', m.end()); le = len(t) if le < 0 else le
        d = DEFINE.match(t[ls:m.start()])
        j = m.end()
        while j < len(t) and t[j] in ' \t\r\n': j += 1
        rest = ''.join(c for c, k in zip(t[m.end():le], mask[m.end():le]) if k).strip()
        if d and not rest:
            kind = 'macro'
            macros[d.group(1)] = (name, src, r)
            first = 'none'
        elif j < len(t) and t[j] == '(':
            kind = 'call'
            args, _ = call_args(t, j)
            first = 'none' if not args else first_kind(t, m.start(), args[0])
            if first == 'engine' and r in S3_VARIANTS:
                name = f'bank_{src}_s3_{ROUTINES[r][1]}'
        else:
            others.append((line_of(t, m.start()), a, name, 'a value, not a call: left as it is'))
            taken.add(m.start(1) if m.group(1) else m.start(2))
            continue
        sites.append(dict(line=line_of(t, m.start()), addr=a, name=name, src=src, routine=r, kind=kind, first=first,
                          at=m.start()))
        edits.append((m.start(), m.end(), name))
        taken.add(m.start(1) if m.group(1) else m.start(2))
    for mac, (name, src, r) in macros.items():                   # calls through a rewritten macro
        uses = []
        for m in re.finditer(r'\b' + re.escape(mac) + r'\b\s*\(', t):
            ls = t.rfind('\n', 0, m.start()) + 1
            if not mask[m.start()] or re.match(r'^[ \t]*#[ \t]*define[ \t]+$', t[ls:m.start()]): continue
            args, _ = call_args(t, m.end() - 1)
            first = 'none' if not args else first_kind(t, m.start(), args[0])
            uses.append(dict(line=line_of(t, m.start()), addr=THUNKS, name=name, src=src, routine=r,
                             kind='macro call', first=first, via=mac))
        if uses and r in S3_VARIANTS and all(u['first'] == 'engine' for u in uses):
            s3name = f'bank_{src}_s3_{ROUTINES[r][1]}'          # every call through the macro passes an engine id
            edits = [(s, e, s3name if _defines(t, s, mac) else n) for s, e, n in edits]
            for s in sites:
                if s['kind'] == 'macro' and _defines(t, s['at'], mac): s['name'] = s3name
            for u in uses: u['name'] = s3name
        sites += uses
    for m in ANY.finditer(t):                                    # thunk numbers not matched as a callee
        if m.start(1) in taken: continue
        a = int('0' + m.group(1), 16)
        if not (THUNKS <= a < THUNKS + 0xC0): continue
        hit = api_name(a)
        if hit and hit[2] == 7 and mask[m.start()]:
            # X039's base 0x060C0100 as a value (a load's destination): port_scenes.py's redirect_loads turned every
            # literal 0x060C0100 (X039 export 0 is at its base) into the voice thunk, this one too (banks.h)
            name = f'bank_{hit[1]}_x039_base'
            sites.append(dict(line=line_of(t, m.start()), addr=a, name=name, src=hit[1], routine=8, kind='value',
                              first='none'))
            edits.append((m.start(), m.end(), name))
            continue
        what = hit[0] if hit else 'not a thunk entry'
        others.append((line_of(t, m.start()), a, what, 'in a comment' if not mask[m.start()] else 'another form: left as it is'))
    seen = set()
    for rx in (CART_CALL, CART_READ):
        for m in rx.finditer(t):
            if not mask[m.start()]: continue
            a = int('0' + next(g for g in m.groups() if g), 16)
            if THUNKS <= a < THUNKS + 0xC0 or (m.start(), a) in seen: continue
            seen.add((m.start(), a))
            if rx is CART_CALL and a in RENAME:
                sites.append(dict(line=line_of(t, m.start()), addr=a, name=RENAME[a], src='s1', routine=9, kind='call',
                                  first='none'))
                if m.group(2):                       # ((void (*)(int))0x2718098): the cast kept, only the number
                    edits.append((m.start(2) - (2 if t[m.start(2) - 2:m.start(2)].lower() == '0x' else 3), m.end(2),
                                  RENAME[a]))       # named (its type the call's own: void, not the name's s32)
                else:
                    edits.append((m.start(), m.end(), RENAME[a]))
                continue
            if rx is CART_READ and a in READS:
                sites.append(dict(line=line_of(t, m.start()), addr=a, name=READS[a], src='s1', routine=9, kind='call',
                                  first='none'))
                s0 = t.rfind('(', 0, m.start())          # the read's own parentheses: (*(volatile u32 *)0x027191D8)
                e0 = m.end() + (1 if t[m.end():m.end() + 1] == ')' else 0)
                edits.append((s0, e0, READS[a]) if t[s0 + 1:m.start()].strip() == '' else (m.start(), m.end(), READS[a]))
                continue
            if SCENE_API[0] <= a < SCENE_API[1] and (a - SCENE_API[0]) % 12 == 0:
                what = f'SF3X scene API {(a - SCENE_API[0]) // 12}'
            else:
                what = OTHER.get(a, 'cartridge RAM')
            others.append((line_of(t, m.start()), a, what, 'call' if rx is CART_CALL else 'read'))
    new = t
    for s, e, name in sorted(edits, reverse=True):
        new = new[:s] + name + new[e:]
    return sites, sorted(others), t, new


def files_of(discs, given):
    if given:
        return [(None, os.path.abspath(p)) for p in given]
    out = []
    for d in discs:
        sd = os.path.join(ROOT, 'decomp', DISCS[d], 'scenes')
        out += [(d, os.path.join(sd, f)) for f in sorted(os.listdir(sd)) if f.endswith(('.c', '.h'))]
    return out


SCENE_H = os.path.join(ROOT, 'decomp', 's3', 'scenes', 'scene.h')
INCLUDE = '#include "banks.h"     /* the scenario layer: the S1/S2/PD scene C\'s file loads (tools/decomp/unthunk.py) */\n'


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n\n')[0])
    ap.add_argument('paths', nargs='*')
    ap.add_argument('--disc', action='append', choices=sorted(DISCS))
    ap.add_argument('--files', action='store_true', help='every file with its counts')
    ap.add_argument('--diff', help='a unified diff per file into this folder')
    ap.add_argument('--copies', help='the rewritten files into this folder (never the repository)')
    ap.add_argument('--apply', action='store_true', help='rewrite the files in place (and add the include to scene.h)')
    a = ap.parse_args()
    discs = a.disc or ['S1', 'S2', 'PD']
    for d in (a.diff, a.copies):
        if d and os.path.normcase(os.path.abspath(d)).startswith(os.path.normcase(ROOT)):
            raise SystemExit(f'{d}: inside the repository; --diff and --copies write elsewhere')
    per_routine = collections.Counter(); files_routine = collections.defaultdict(set)
    per_file = collections.defaultdict(collections.Counter); first = collections.defaultdict(collections.Counter)
    kinds = collections.Counter(); other = collections.defaultdict(list); changed = 0
    for disc, p in files_of(discs, a.paths):
        sites, others, old, new = scan(p)
        rel = os.path.relpath(p, ROOT).replace('\\', '/')
        for s in sites:
            if s['kind'] == 'macro': kinds['macro'] += 1; continue      # its calls are counted where they are
            key = (s['src'], s['routine'], s['name'])
            per_routine[key] += 1; files_routine[key].add(rel); per_file[rel][key] += 1
            first[key][s['first']] += 1; kinds[s['kind']] += 1
        for o in others:
            other[(o[1], o[2], o[3])].append(f'{rel}:{o[0]}')
        if new == old: continue
        changed += 1
        if a.diff:
            os.makedirs(a.diff, exist_ok=True)
            dl = difflib.unified_diff(old.splitlines(True), new.splitlines(True), 'a/' + rel, 'b/' + rel)
            open(os.path.join(a.diff, rel.replace('/', '__') + '.diff'), 'w', encoding='utf-8', newline='').writelines(dl)
        if a.copies:
            out = os.path.join(a.copies, disc or 'files', os.path.basename(p))
            os.makedirs(os.path.dirname(out), exist_ok=True)
            open(out, 'w', encoding='utf-8', newline='').write(new)
        if a.apply:
            open(p, 'w', encoding='utf-8', newline='').write(new)
    if a.apply and changed:
        h = open(SCENE_H, encoding='utf-8', newline='').read()
        if '"banks.h"' not in h:
            h = h.replace('#include "sf3.h"\n', '#include "sf3.h"\n' + INCLUDE, 1)
            open(SCENE_H, 'w', encoding='utf-8', newline='').write(h)
    total = sum(per_routine.values())
    print(f'{"applied" if a.apply else "dry run"}: {total} sites ({kinds["call"]} calls, {kinds["macro call"]} calls '
          f'through {kinds["macro"]} macros, {kinds["value"]} values) in {changed} files, {len(per_routine)} names')
    print('\nper routine (thunk, scene set, routine -> the layer\'s name): sites, files, the first argument (literal, '
          'engine-numbered, computed)')
    for k in sorted(per_routine, key=lambda k: (k[1], k[0], k[2])):
        src, r, name = k
        addr = THUNKS + 8 * (8 * [s for s, n in SOURCES.items() if n == src][0] + min(r, 7)) if r < 9 else             next(x for x, n in list(RENAME.items()) + list(READS.items()) if n == name)
        f = first[k]
        fa = ', '.join(f'{n} {f[n]}' for n in ('literal', 'engine', 'computed') if f[n])
        print(f'  {addr:08X} {src.upper():2} {r}  {per_routine[k]:4} in {len(files_routine[k]):3} files  '
              f'{name:31} {fa}  ({ROUTINES[r][0]})')
    by_r = collections.Counter(); by_r_files = collections.defaultdict(set)
    for (src, r, name), n in per_routine.items():
        by_r[r] += n; by_r_files[r] |= files_routine[(src, r, name)]
    print('\nper routine, all scene sets:')
    for r in sorted(by_r):
        print(f'  {r} {ROUTINES[r][1]:20} {by_r[r]:4} in {len(by_r_files[r]):3} files')
    by_src = collections.Counter(); by_src_files = collections.defaultdict(set)
    for (src, r, name), n in per_routine.items():
        by_src[src] += n; by_src_files[src] |= files_routine[(src, r, name)]
    print('\nper scene set: ' + ', '.join(f'{s.upper()} {by_src[s]} in {len(by_src_files[s])} files' for s in ('s1', 's2', 'pd') if by_src[s]))
    if a.files:
        print('\nper file:')
        for rel in sorted(per_file):
            c = per_file[rel]
            print(f'  {sum(c.values()):4}  {rel:44} ' + ', '.join(f'{name[5:]} {n}' for (s, r, name), n in sorted(c.items(), key=lambda x: (x[0][1], x[0][2]))))
    else:
        top = sorted(per_file.items(), key=lambda x: -sum(x[1].values()))[:12]
        print('\nmost calls (--files for all): ' + ', '.join(f'{os.path.basename(r)} {sum(c.values())}' for r, c in top))
    if other:
        print('\nnot rewritten:')
        for (addr, what, use), where in sorted(other.items()):
            shown = ', '.join(where[:4]) + (f', ... ({len(where)})' if len(where) > 4 else '')
            print(f'  {addr:08X} {what}: {use}, {len(where)} x: {shown}')
    return 0


if __name__ == '__main__':
    sys.exit(main())
