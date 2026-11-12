"""The scenario layer's builds (docs/SCENARIO_BANKS.md, 11-12 Nov 2026): the byte-identity checks of the option-off
builds, the layer itself, the bank files and the "Complete S1" test image. Alongside tools/decomp/link_game.py, whose
private copy and outputs it leaves alone.

    python -I tools/decomp/banks_build.py ref WHAT      the reference build from HEAD (a frozen copy)
    python -I tools/decomp/banks_build.py copy          the new copy refreshed from the repository's decomp/
    python -I tools/decomp/banks_build.py new WHAT [--opt]   the same build from the new copy
    python -I tools/decomp/banks_build.py compare WHAT  ref against new (option off), byte for byte
      WHAT: modules (the packed build of the 35 modules, build_modules.py --pack --pack-keep) or S3, S1, S2, PD (the
      packed scene build, scenes.py build, SCENES_PACK=1)
    python -I tools/decomp/banks_build.py layer         the layer linked at BANK_LAYER_ADDR: Work/banks/layer/
                                                        _BANKL.BIN and banks_map.h (also into the new copy)
    python -I tools/decomp/banks_build.py banks         the bank files and the per-bank module builds for Complete S1
    python -I tools/decomp/banks_build.py image         the Complete S1 image: Work/banks/images/s1/SF3 Complete S1.cue

Copies (beside the repository, as the tools find Work two levels up from their own place):
- SF3Sync/sf3sync_banks_ref: `git archive HEAD` of decomp/, tools/, emu/ as it was when the work began (the reference
  and the frozen build tools: other sessions change scenes.py's analysis meanwhile);
- SF3Sync/sf3sync_banks_new: the same tools with the repository's decomp/ (`copy`) and the layer's banks_map.h.
Both use their own analysis cache, Work/banks/cache (scenes.py's VERSION of HEAD). Outputs: Work/banks/ref/<WHAT>,
Work/banks/new/<WHAT> (--opt: Work/banks/new_opt/<WHAT>, compiled with OPT_SCENARIO_BANKS and the layer's map).

**Complete S1's disc** (the prototype, 12 Nov 2026). GFS's directory table (moved to work RAM-L by the option, 1,621
entries) holds S3's 1,184 files and S1's: S1's port files (Work/port/S1bank/mod, port_scenes.py's output from the
player's S1 disc: X5 text, maps, sprites, faces, models; their scene files replaced by the decomp's S1 builds) take
the places of S3's scene files that only S3's own scene rows load (not the title, Gabriel's room and the attract),
then follow S3's files; the layer (file 1186), the S3 and S1 bank files and S1's builds of X033 and X022 come first
after S3's files. The S1 bank file is built from the S1 disc and the port's numbers (scenes.json, the port's bank data
_SB0000.BIN: rows, file map, per-front maps, NPC, leader and actor faces, the new game, the face table, X033's start
rows); none of SF3X's code.
"""
import os, re, sys, json, glob, struct, shutil, argparse, subprocess, filecmp, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, os.path.join(ROOT, 'emu'))
from paths import WORK

BANKS = os.path.join(WORK, 'banks')
REF = os.path.normpath(os.path.join(ROOT, '..', 'sf3sync_banks_ref'))
NEW = os.environ.get('BANKS_NEW') or os.path.normpath(os.path.join(ROOT, '..', 'sf3sync_banks_new'))
CACHE = os.path.join(BANKS, 'cache')
LAYER = os.path.join(BANKS, 'layer')              # the layer's link: _BANKL.BIN, banks_map.h
PORT = os.path.join(WORK, 'port', 'S1bank')
OUT_BANKS = os.path.join(BANKS, 'bankfiles')
IMAGES = os.path.join(BANKS, 'images')

# the files after S3's own (banks.h BANK_LAYER_FILE = 1186; banks.c BANK_FILE_*)
FIRST_NEW = 1186
NEW_FILES = ['_BANKL.BIN', '_BANK0.BIN', '_BANK1.BIN', '_S1X033.BIN', '_S1X022.BIN', '_S1X008.BIN']
S1_PARTS, S1_PARTS_N = 0x0605AC58, 21                # banks.h BANK_S1_X008_PARTS: S1's characters 0-20
LAYER_ID, BANK_S3_ID, BANK_S1_ID = 1186, 1187, 1188
LAYER_ADDR, LAYER_BYTES = 0x06024620, 0x3CF0
BUFFER_BYTES = 3 * 2048                           # Complete S1's largest resident part (S1's), whole sectors
BOOT_ROWS = (0, 1, 2, 3, 0x2B)                    # S3's rows the boot, title, Gabriel's room and the attract use


def env(extra=None):
    e = dict(os.environ)
    tmp = os.path.join(WORK, 'tmp', 'main')
    e.update(TMP=tmp, TEMP=tmp, TMPDIR=tmp)
    e.update(extra or {})
    return e


def run(cmd, log, extra=None, cwd=None):
    print('running', ' '.join(os.path.basename(c) if os.path.isabs(c) else c for c in cmd), flush=True)
    r = subprocess.run(cmd, capture_output=True, text=True, env=env(extra), cwd=cwd)
    os.makedirs(os.path.dirname(log), exist_ok=True)
    open(log, 'w', encoding='utf-8').write(r.stdout + r.stderr)
    print('\n'.join((r.stdout + r.stderr).strip().splitlines()[-4:]), flush=True)
    return r.returncode


def fresh_new():
    """the new copy: the frozen tools, the repository's decomp/ now (and the layer's map, when there is one)"""
    for d in ('tools', 'emu', 'patches'):
        if not os.path.exists(os.path.join(NEW, d)):
            shutil.copytree(os.path.join(REF, d), os.path.join(NEW, d))
    dst = os.path.join(NEW, 'decomp')
    if os.path.exists(dst): shutil.rmtree(dst)
    shutil.copytree(os.path.join(ROOT, 'decomp'), dst, ignore=shutil.ignore_patterns('__pycache__', '*.pyc'))
    if os.path.exists(os.path.join(LAYER, 'banks_map.h')):
        shutil.copy2(os.path.join(LAYER, 'banks_map.h'), os.path.join(dst, 'include', 'banks_map.h'))


def build(copy, what, out, opt=False):
    extra = {'SCENES_CACHE': CACHE}
    if opt:
        if not os.path.exists(os.path.join(copy, 'decomp', 'include', 'banks_map.h')):
            sys.exit('no banks_map.h in the copy: run the layer step (then copy) first')
        extra['HYBRID_EXTRA_CFLAGS'] = '-DOPT_SCENARIO_BANKS=1'
    if what == 'modules':
        cmd = [sys.executable, '-I', os.path.join(copy, 'tools', 'decomp', 'build_modules.py'), '--pack', '--pack-keep',
               '--out', out]
        return run(cmd, os.path.join(out, 'build.log'), extra)
    extra.update(SCENES_OUT=out, SCENES_PACK='1')
    cmd = [sys.executable, '-I', os.path.join(copy, 'tools', 'decomp', 'scenes.py'), 'build'] + \
          ([] if what == 'S3' else ['--disc', what])
    rc = run(cmd, os.path.join(out, 'build.log'), extra)
    if opt and what != 'S3':                         # and the relinked files (relink.py --all), as the images take
        cmd = [sys.executable, '-I', os.path.join(copy, 'tools', 'decomp', 'relink.py'), '--all', '--disc', what]
        rc = run(cmd, os.path.join(out, 'relink.log'), extra) or rc
    return rc


def compare(what):
    a, b = os.path.join(BANKS, 'ref', what), os.path.join(BANKS, 'new', what)
    names = sorted(os.path.basename(p) for p in glob.glob(os.path.join(a, '*.BIN')))
    other = sorted(os.path.basename(p) for p in glob.glob(os.path.join(b, '*.BIN')))
    if names != other: print(f'file lists differ: only ref {sorted(set(names) - set(other))}, only new '
                             f'{sorted(set(other) - set(names))}')
    same = [n for n in names if os.path.exists(os.path.join(b, n)) and filecmp.cmp(os.path.join(a, n), os.path.join(b, n), False)]
    diff = [n for n in names if n not in same]
    extra = []
    if what == 'modules':
        for n in ('manifest.json',):
            if json.load(open(os.path.join(a, n))) != json.load(open(os.path.join(b, n))): extra.append(n)
    print(f'{what}: {len(same)} of {len(names)} files byte-identical' + (f'; differ: {" ".join(diff)}' if diff else '')
          + (f'; {" ".join(extra)} differs' if extra else ''))
    return 0 if not diff and not extra and names == other else 1


# ---- the layer -----------------------------------------------------------------------------------------------------
# the layer's entry points, in a fixed order: each a 12-byte stub (mov.l, jmp, nop, the address; as the modules' export
# stubs) right after the head, so the address the other builds name each by (banks_map.h) stays the same whatever the
# layer's code becomes. Append only
STUBS = ['bank_reset', 'bank_scene_request', 'bank_new_game_arm', 'bank_before_save', 'bank_after_load', 'bank_fronts',
         'bank_npc_faces', 'bank_leader_face', 'bank_actor_face', 'bank_force_list'] + \
        [f'bank_{s}_{r}' for s in ('s1', 's2', 'pd') for r in ('file_load_cb', 'file_load_whole_cb', 'file_load',
                                                                'file_load_part', 'file_load_wait', 'file_load_part_wait',
                                                                'voice_play')] + \
        ['bank_s1_x008_stat_pair', 'bank_s1_x008_tex_free', 'bank_s1_x022_join', 'bank_s1_x022_obj_lit', 'bank_s1_zero',
         'bank_s1_numbering', 'bank_s1_leave_out', 'bank_s1_left_out']


def layer(a):
    """banks.c compiled as the modules are (hybrid.py's flags) with the option, linked at BANK_LAYER_ADDR (its .head
    first: the magic, then the stubs), .bss written out as zeros (the file's load is the reset); banks_map.h: each entry
    point's stub, and the campaign block's address"""
    sys.path.insert(0, os.path.join(REF, 'tools', 'decomp'))
    import hybrid
    os.makedirs(LAYER, exist_ok=True)
    work = tempfile.mkdtemp(prefix='banklayer_', dir=os.path.join(WORK, 'tmp', 'main'))
    try:
        obj, elf, ld, so, s = (os.path.join(work, n) for n in ('banks.o', 'banks.elf', 'banks.ld', 'stubs.o', 'stubs.s'))
        flags = [f for f in hybrid.CFLAGS if f not in os.environ.get('HYBRID_EXTRA_CFLAGS', '').split()]
        hybrid.run([hybrid.tool('gcc'), *flags, '-DOPT_SCENARIO_BANKS=1', f'-DBANK_FILE_S3={BANK_S3_ID}',
                    f'-DBANK_FILE_S1={BANK_S1_ID}', f'-DBANK_BUFFER_BYTES={BUFFER_BYTES}',
                    '-I', os.path.join(ROOT, 'decomp', 'include'), '-c', os.path.join(ROOT, 'decomp', 's3', 'banks.c'),
                    '-o', obj])
        asm = ['\t.section .stubs,"ax"', '\t.align 2']
        for n in STUBS:
            asm += [f'\t.global _stub_{n}', f'_stub_{n}:', '\tmov.l\t1f,r0', '\tjmp\t@r0', '\tnop', '\t.align 2',
                    f'1:\t.long\t_{n}']
        open(s, 'w').write('\n'.join(asm) + '\n')
        hybrid.run([hybrid.tool('as'), '-big', '-o', so, s])
        lds = [f'PROVIDE({k} = 0x{v:08X});' for k, v in hybrid.LIBGCC.items()]
        lds += ['SECTIONS {', f'  . = 0x{LAYER_ADDR:08X};', '  .head : { KEEP(*(.head)) }', '  .stubs : { KEEP(*(.stubs)) }',
                '  .text : { *(.text*) }', '  .rodata : { *(.rodata*) }', '  .data : { *(.data*) }',
                '  .bss : { *(.bss*) *(COMMON) }', '  /DISCARD/ : { *(.comment) *(.note*) *(.eh_frame*) }', '}']
        open(ld, 'w').write('\n'.join(lds) + '\n')
        hybrid.run([hybrid.tool('ld'), '-EB', '-T', ld, '-o', elf, so, obj])
        und = re.findall(r'^\s+U\s+(\S+)$', hybrid.run([hybrid.tool('nm'), elf]), re.M)
        if und: sys.exit(f'the layer names undefined symbols: {und}')
        out = os.path.join(LAYER, '_BANKL.BIN')
        hybrid.run([hybrid.tool('objcopy'), '-O', 'binary', '--set-section-flags', '.bss=alloc,load,contents', elf, out])
        heads = hybrid.run([hybrid.tool('objdump'), '-h', elf])
        sizes = {n: int(sz, 16) for n, sz in re.findall(r'^\s*\d+\s+(\.\w+)\s+([0-9a-f]+)', heads, re.M)}
        syms = {}
        nm = hybrid.run([hybrid.tool('nm'), '-n', elf])
        open(os.path.join(LAYER, 'layer.map'), 'w', encoding='utf-8').write(nm)
        for ln in nm.splitlines():
            p = ln.split()
            if len(p) == 3 and p[1] in 'TDBR' and p[2].startswith('_'): syms[p[2][1:]] = int(p[0], 16)
    finally:
        shutil.rmtree(work, ignore_errors=True)
    data = open(out, 'rb').read()
    if struct.unpack_from('>I', data, 0)[0] != 0x424E4B4C: sys.exit('the layer does not start with its magic')
    if len(data) > LAYER_BYTES: sys.exit(f'the layer is {len(data)} bytes: more than its {LAYER_BYTES}')
    if syms.get('stub_' + STUBS[0]) != LAYER_ADDR + 8: sys.exit('the stubs are not right after the head')
    with open(os.path.join(LAYER, 'banks_map.h'), 'w', encoding='utf-8', newline='\n') as f:
        f.write('/* written by tools/decomp/banks_build.py layer: the scenario layer\'s entry points (their stubs, at fixed '
                'places after its head) and its state (banks.h) */\n')
        for n in STUBS: f.write(f'#define BANKSYM_{n} 0x{syms["stub_" + n]:08X}\n')
        f.write(f'#define BANKSYM_bank_campaign 0x{syms["bank_campaign"]:08X}\n')
    if os.path.exists(os.path.join(NEW, 'decomp', 'include')):
        shutil.copy2(os.path.join(LAYER, 'banks_map.h'), os.path.join(NEW, 'decomp', 'include', 'banks_map.h'))
    code = sum(v for k, v in sizes.items() if k != '.bss')
    rep = (f'layer: {len(data)} bytes at {LAYER_ADDR:08X}-{LAYER_ADDR + len(data):08X} (of {LAYER_BYTES}): '
           + ', '.join(f'{k} {v}' for k, v in sizes.items()) + f'; code and constants {code}, state {sizes.get(".bss", 0)}'
           + f' (the buffer {BUFFER_BYTES}, the campaign block {syms and 2636})')
    open(os.path.join(LAYER, 'layer.txt'), 'w', encoding='utf-8', newline='\n').write(rep + '\n')
    print(rep)


# ---- the modules linked normally, with the option ------------------------------------------------------------------
def relink(a):
    """the 34 modules linked normally (tools/decomp/relink_modules.py, as Work/decomp_build/S3/modules_relinked) from the
    new copy's C with the option, following the option-off packed build (Work/banks/new/modules: the same functions);
    the packed build can't take X002's hooks (x002_load, x002_new_game ... outgrow their slots) -> new_opt/relinked"""
    os.environ['HYBRID_EXTRA_CFLAGS'] = '-DOPT_SCENARIO_BANKS=1'
    sys.path.insert(0, os.path.join(NEW, 'tools', 'decomp'))
    import relink_modules, build_modules
    packed = os.path.join(BANKS, 'new', 'modules')
    relink_modules.PACKED = packed
    relink_modules.mods(packed)
    out = os.path.join(BANKS, 'new_opt', 'relinked')
    pins = {m: v.get('pins', []) for m, v in json.load(open(os.path.join(WORK, 'decomp_build', 'S3', 'modules_relinked',
                                                                         'scan.json')))['modules'].items()}
    man, bad = [], {}
    for m in sorted(build_modules.MODULES):
        if m == '1ST': continue
        try:
            man.append(relink_modules.relink(m, out, pins.get(m, ())))
        except (relink_modules.RelinkError, SystemExit) as ex:
            bad[m] = str(ex); print(f'{m}: NOT RELINKED: {ex}', flush=True)
    json.dump(man, open(os.path.join(out, 'manifest.json'), 'w'), indent=0)
    print(f'{len(man)} relinked, {len(bad)} not: {sorted(bad)}')


# ---- the disc's plan -----------------------------------------------------------------------------------------------
def s3_files():
    """S3's root directory: [(id, name)] (ids 2-1185), from the player's disc"""
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'disc')); sys.path.insert(0, os.path.join(ROOT, 'tools', 'text'))
    import x5lib, iso
    return [(f['dirindex'], f['name']) for f in iso.Iso(x5lib.DISCS['S3']).walk()]


def s3_rows():
    x2 = open(os.path.join(WORK, 'S3', 'X002.BIN'), 'rb').read()
    return [struct.unpack_from('>8h', x2, 0x0602F7D0 - 0x0602A000 + 16 * k) for k in range(169)]


def port():
    """the S1 port's numbers: scenes.json, the bank data, its file ids -> names"""
    j = json.load(open(os.path.join(PORT, 'scenes.json'), encoding='utf-8'))
    names = {int(i): n for i, n in re.findall(r'^file (\d+) (\S+) \d+', open(os.path.join(PORT, 'report.txt'),
                                                                                encoding='utf-8').read(), re.M)}
    bd = open(os.path.join(PORT, 'mod', '_SB0000.BIN'), 'rb').read()
    if bd[:4] != b'SF3B' or struct.unpack_from('>I', bd, 4)[0] != 11: sys.exit('the port\'s bank data is not version 11')
    offs = dict(zip('face npc lead act scen models mfiles shops ng places'.split(), struct.unpack_from('>10I', bd, 40)))
    return j, names, bd, offs


def plan():
    """{name: id} of every file of Complete S1's disc past S3's own and in the places of S3's scene files it reuses;
    the reused S3 ids; the S1 port's file names in order"""
    s3 = dict(s3_files())
    rows = s3_rows()
    j, names, bd, offs = port()
    keep = {rows[r][1] for r in BOOT_ROWS}                    # the boot's scene files
    s1_s3 = {v for v in j['file_maps']['S1'] if v < FIRST_NEW}   # S3 files S1's map shares
    reuse = sorted({r[1] for r in rows if r[1] > 0} - keep - s1_s3)
    for i in reuse:
        if not s3[i].startswith('X1'): sys.exit(f'{i} {s3[i]}: not a scene file')
    s1 = [n for i, n in sorted(names.items()) if n != '_SB0000.BIN']
    s1 = sorted(s1, key=lambda n: (not n.startswith('_SS'), n))   # the scene files into S3's scene files' places
    ids = {n: FIRST_NEW + k for k, n in enumerate(NEW_FILES)}
    nxt = FIRST_NEW + len(NEW_FILES)
    for k, n in enumerate(s1):
        if k < len(reuse): ids[n] = reuse[k]
        else: ids[n] = nxt; nxt += 1
    return ids, reuse, s1, nxt


def unified_to_image(ids, names):
    """an id of the port's numbering (S3's below 1186, S1's port files 2032-) -> this disc's"""
    def f(v):
        if v in (0, 0xFFFF, 0xFFFFFFFF, None): return v
        if v < FIRST_NEW: return v
        if v not in names or names[v] not in ids: sys.exit(f'port file {v}: not on Complete S1\'s disc')
        return ids[names[v]]
    return f


# ---- the bank files and the per-bank module builds -----------------------------------------------------------------
def module_of(name):
    """the image's build of an engine module: the relinked one with the option (`relink`), 1ST the option-on packed"""
    p = os.path.join(BANKS, 'new_opt', 'modules' if name == '1ST.BIN' else 'relinked', name)
    if not os.path.exists(p): sys.exit(f'{p}: run `new modules --opt` and `relink` first')
    return p


def s1_new_game_values():
    """S1's own new game (its X033 export 0, read from the player's S1 disc): the version word and the gold"""
    x33 = open(os.path.join(WORK, 'S1', 'X033.BIN'), 'rb').read()
    ver = struct.unpack_from('>I', x33, 0x06078308 - 0x06078000)[0]     # mov.l @(0x06078308),r1 at 0x060781CE
    gold = struct.unpack_from('>H', x33, 0x060782B0 - 0x06078000)[0]    # mov.w @(0x060782B0),r1 at 0x060781DA
    if ver >> 4 != 0xF31 or not 0 < gold < 100000: sys.exit(f'S1 X033: unexpected new-game values {ver:#x} {gold}')
    return ver, gold


HEAD = 76                                         # sizeof(BankFile), banks.h


def pad_to(n):
    """a bank file's size: whole sectors, at least the buffer's (the layer reads BANK_BUFFER_BYTES from its start, and
    a read past a file's end would wait for sectors that never come)"""
    return max((n + 2047) & ~2047, BUFFER_BYTES)


def bank_head(bank, source, first, resident, n_rows, n_transitions, n_portals, n_swaps, n_shared=0, dir=0, **at):
    """BankFile (banks.h): magic, version 1, bank, source, the first entry's game-state bytes, resident, the counts,
    the blocks' offsets (rows map swaps fronts npc lead transitions portals shared ng places act)"""
    keys = 'rows map swaps fronts npc lead transitions portals shared ng places act'.split()
    if set(at) - set(keys): sys.exit(f'bank_head: {set(at) - set(keys)}')
    h = struct.pack('>IHBB4BI6H12I', 0x42414E4B, 1, bank, source, *first, resident, n_rows, n_transitions, n_portals,
                    n_swaps, n_shared, dir, *(at.get(k, 0) for k in keys))
    assert len(h) == HEAD
    return h


def banks(a):
    os.makedirs(OUT_BANKS, exist_ok=True)
    ids, reuse, s1, nxt = plan()
    j, names, bd, offs = port()
    img = unified_to_image(ids, names)
    s3 = {n: i for i, n in s3_files()}
    rep = [f'Complete S1: {nxt} directory entries (S3 2-1185, {len(reuse)} of S3\'s scene files\' places reused, '
           f'{nxt - FIRST_NEW} after S3\'s; the table holds {(0x00210000 - 0x0020B400) // 12})']
    if nxt > (0x00210000 - 0x0020B400) // 12: sys.exit(rep[0] + ': too many')
    # per-bank builds: X033 with S1's start rows, X022 with S1's face table
    x33 = bytearray(open(module_of('X033.BIN'), 'rb').read())
    s3x33 = open(os.path.join(WORK, 'S3', 'X033.BIN'), 'rb').read()
    at = 0x0607D4E6 - 0x06078000
    if x33[at:at + 32] != s3x33[at:at + 32]: sys.exit('X033\'s build has no start rows at 0x0607D4E6')
    ng = offs['ng']
    sc, en, nj = struct.unpack_from('>HHB', bd, ng)
    joins = list(bd[ng + 8:ng + 8 + nj])
    p = ng + 8 + ((nj + 3) & ~3)
    rows33 = b''
    while bd[p] != 0xFF: rows33 += bd[p:p + 32]; p += 32
    old = s3x33[at:]
    room = next(k for k in range(0, 60 * 32 + 1, 32) if old[k] == 0xFF)
    if len(rows33) > room: sys.exit(f'S1\'s {len(rows33) // 32} start rows don\'t fit X033\'s {room // 32}')
    x33[at:at + len(rows33) + 1] = rows33 + b'\xFF'
    open(os.path.join(OUT_BANKS, '_S1X033.BIN'), 'wb').write(x33)
    x22 = bytearray(open(module_of('X022.BIN'), 'rb').read())
    s3x22 = open(os.path.join(WORK, 'S3', 'X022.BIN'), 'rb').read()
    at22 = 0x060765B0 - 0x06070000
    if x22[at22:at22 + 3600] != s3x22[at22:at22 + 3600]: sys.exit('X022\'s build has no face table at 0x060765B0')
    faces = b''
    for k in range(300):
        f, o, z = struct.unpack_from('>III', bd, offs['face'] + 12 * k)
        faces += struct.pack('>III', img(f), o, z)
    x22[at22:at22 + 3600] = faces
    open(os.path.join(OUT_BANKS, '_S1X022.BIN'), 'wb').write(x22)
    # X008 with S1's X008 slot 10 data (the force members' field sprite parts, S1 disc 0x0605C250, 52 bytes a
    # character) for characters 0-20, ending where X008's code region ends (the original's layout: 0x0605B09C)
    x08 = bytearray(open(module_of('X008.BIN'), 'rb').read())
    head08 = open(module_of('X008.BIN') + '.map', encoding='utf-8').readline()
    lo08, hi08 = (int(x, 16) for x in re.search(r'the region ([0-9A-F]{8})-([0-9A-F]{8})', head08).groups())
    end08 = int(re.search(r'the code ends at ([0-9A-F]{8})', head08).group(1), 16)
    size08 = S1_PARTS_N * 52
    if S1_PARTS + size08 != hi08 or end08 > S1_PARTS or \
            x08[S1_PARTS - 0x06054500:hi08 - 0x06054500] != b'\x00\x09' * (size08 // 2):   # free: the relink's nops
        sys.exit(f'X008\'s code region ({lo08:08X}-{hi08:08X}, code to {end08:08X}) has no room at {S1_PARTS:08X}')
    s1x08 = open(os.path.join(WORK, 'S1', 'X008.BIN'), 'rb').read()
    src08 = 0x0605C250 - 0x06056000
    x08[S1_PARTS - 0x06054500:S1_PARTS - 0x06054500 + size08] = s1x08[src08:src08 + size08]
    open(os.path.join(OUT_BANKS, '_S1X008.BIN'), 'wb').write(x08)
    rep.append(f'per-bank builds: X033 with S1\'s {len(rows33) // 32} start rows (of {room // 32}), X022 with S1\'s face '
               f'table (300 faces), X008 with S1\'s field sprite parts (characters 0-{S1_PARTS_N - 1} at '
               f'{S1_PARTS:08X}; its code ends at {end08:08X})')
    # the S1 bank file
    ver, gold = s1_new_game_values()
    bank = j['banks']['1']
    rowsb = b''
    for r in bank['rows']:
        rowsb += struct.pack('>8H', int(r['location'], 16), img(r['x1']), int(r['chp'], 16), img(r['x5']),
                             int(r['music'], 16), img(r['mpd']), int(r['unknown'], 16), img(r['chr']))
    m = j['file_maps']['S1']
    mapb = struct.pack('>HH', len(m), 0) + b''.join(struct.pack('>H', img(v) if v != 0xFFFF else 0xFFFF) for v in m)
    swaps = struct.pack('>HHHHHH', s3['X033.BIN'], ids['_S1X033.BIN'], s3['X022.BIN'], ids['_S1X022.BIN'],
                        s3['X008.BIN'], ids['_S1X008.BIN'])
    fr = bank['fronts']
    frb = struct.pack('>HH', len(fr), 0)
    for e in fr:
        frb += struct.pack('>I', e['scene']) + bytes(e['music']) + b''.join(struct.pack('>I', img(v)) for v in e['mpd']) \
               + b''.join(struct.pack('>I', img(v)) for v in e['chr'])
    def until(off, step, end):
        out, o = b'', off
        while True:
            out += bd[o:o + step]
            if bd[o:o + len(end)] == end: return out
            o += step
    npc = until(offs['npc'], 6, b'\xFF\xFF')
    npc += bytes(-len(npc) % 4)
    lead = until(offs['lead'], 4, b'\xFF\xFF')
    act = until(offs['act'], 4, b'\xFF\xFF')
    newg = struct.pack('>HHIIHB', sc, en, gold, ver, s3['X033.BIN'], len(joins)) + bytes(joins)
    newg += bytes(-len(newg) % 4)
    blocks = [('rows', rowsb), ('map', mapb), ('swaps', swaps), ('fronts', frb), ('npc', npc), ('lead', lead),
              ('act', act)]
    o, at_ = HEAD, {}
    for n, b in blocks:
        at_[n] = o; o += len(b) + (-len(b) % 4)
    resident = o
    if resident > BUFFER_BYTES: sys.exit(f'S1\'s resident part is {resident} bytes: more than the buffer\'s {BUFFER_BYTES}')
    # the new game right after the resident part, inside the buffer's read (banks.c bank_new_game reads it there)
    if o + 20 + 64 + len(newg) > BUFFER_BYTES: sys.exit(f'S1\'s new game ends past the buffer ({o + len(newg)})')
    at_['ng'] = o
    # first entry: leader 0 (Synbios), scenario 1, force 1, front mode 0 (S1's X033 and X002 new game)
    head = bank_head(1, 1, (0, 1, 1, 0), resident, len(bank['rows']), 0, 0, 3, rows=at_['rows'], map=at_['map'],
                     swaps=at_['swaps'], fronts=at_['fronts'], npc=at_['npc'], lead=at_['lead'], ng=at_['ng'],
                     act=at_['act'])
    f = bytearray(head)
    for n, b in blocks:
        f += bytes(at_[n] - len(f)) + b
    f += bytes(at_['ng'] - len(f)) + newg
    f += bytes(pad_to(len(f)) - len(f))
    open(os.path.join(OUT_BANKS, '_BANK1.BIN'), 'wb').write(f)
    rep.append(f'S1 bank file: {len(f)} bytes, resident {resident} (head {HEAD}, ' + ', '.join(f'{n} {len(b)}' for n, b in blocks)
               + f'); new game: scene {sc} entry {en}, joins {joins}, gold {gold}, version {ver:#x}, X033 file '
                 f'{s3["X033.BIN"]}; swaps X033 {s3["X033.BIN"]} -> {ids["_S1X033.BIN"]}, X022 {s3["X022.BIN"]} -> '
                 f'{ids["_S1X022.BIN"]}')
    # the S3 bank file: no tables of its own; one portal, Complete S1's start: S3's opening (0x2B) after a new game
    portal = struct.pack('>HBBHH', 0x2B, 1, 1, sc, en)          # BankPortal: number, bank 1, BANK_PORTAL_NEW_GAME
    head = bank_head(0, 0, (0, 0, 0, 0), HEAD + len(portal), 0, 0, 1, 0, portals=HEAD)
    open(os.path.join(OUT_BANKS, '_BANK0.BIN'), 'wb').write(head + portal + bytes(pad_to(HEAD + len(portal)) - HEAD - len(portal)))
    rep.append(f'S3 bank file: {HEAD + len(portal)} bytes: S3\'s own tables; portal 0x2B (after a new game) -> bank 1 scene '
               f'{sc} entry {en} with its new game (provisional: Complete S1 has no opening menu)')
    json.dump(dict(ids=ids, reuse=reuse, entries=nxt), open(os.path.join(OUT_BANKS, 'plan.json'), 'w'), indent=0)
    open(os.path.join(OUT_BANKS, 'banks.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(rep) + '\n')
    print('\n'.join(rep))


# ---- the image -----------------------------------------------------------------------------------------------------
def s1_scene_files():
    """{port file name: the S1 build to put on the disc}: the relinked build where relink.py made one, else the packed
    hybrid (Work/banks/new_opt/S1), else the port's own file (listed: its loads go to SF3X's cartridge thunks)"""
    idx = json.load(open(os.path.join(WORK, 'decomp_build', 'S1', 'originals', 'index.json')))
    b = os.path.join(BANKS, 'new_opt', 'S1')
    out, missing = {}, []
    for x1, v in idx.items():
        pn = os.path.basename(v['file'])
        r, p = os.path.join(b, 'relink', x1), os.path.join(b, x1)
        if os.path.exists(r): out[pn] = r
        elif os.path.exists(p): out[pn] = p
        else: missing.append(x1)
    return out, missing


def cart_words(path):
    """4-aligned words naming SF3X's code in cartridge RAM: the thunks and scene API (0x02431200-0x024313BF), S1's
    transplanted engine functions and data (0x02718000-0x027191DF). (Other words in that range are coordinates and
    such: 0x02700000 is 39.0 in 16.16)"""
    d = open(path, 'rb').read()
    return [(0x0605E000 + o, v) for o in range(0, len(d) - 3, 4)
            for v in [struct.unpack_from('>I', d, o)[0]] if 0x02431200 <= v < 0x024313C0 or 0x02718000 <= v < 0x027191E0]


def image(a):
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'disc')); sys.path.insert(0, os.path.join(ROOT, 'tools', 'text'))
    import x5lib, build_disc
    pl = json.load(open(os.path.join(OUT_BANKS, 'plan.json')))
    ids, reuse = pl['ids'], set(pl['reuse'])
    s3 = dict(s3_files())
    rep = []
    replace = {}
    for p in sorted(glob.glob(os.path.join(BANKS, 'new_opt', 'relinked', '*.BIN'))) + ['1ST.BIN']:
        n = os.path.basename(p)
        if n in s3.values(): replace[n] = module_of(n)
    s3sc = os.path.join(BANKS, 'new', 'S3')                    # S3's scene files (option off: the same as on)
    for i, n in s3.items():
        if n.startswith('X1') and i not in reuse and os.path.exists(os.path.join(s3sc, n)): replace[n] = os.path.join(s3sc, n)
    add = {'_BANKL.BIN': os.path.join(LAYER, '_BANKL.BIN')}
    for n in NEW_FILES[1:]: add[n] = os.path.join(OUT_BANKS, n)
    scenes, missing = s1_scene_files()
    for n in ids:
        if n in add: continue
        add[n] = scenes.get(n) or os.path.join(PORT, 'mod', n)
    cart = {n: cart_words(p) for n, p in scenes.items()}
    cart = {n: w for n, w in cart.items() if w}
    rep.append(f'S1 scene files: {len(scenes)} built ({sum(1 for p in scenes.values() if os.sep + "relink" + os.sep in p)} '
               f'relinked), not built (the port\'s own, SF3X\'s calls): {missing or "none"}')
    rep.append(f'built S1 scene files with words naming cartridge RAM: {len(cart)}' +
               ''.join(f'\n  {n}: ' + ' '.join(f'{o:08X}={v:08X}' for o, v in w[:6]) + (' ...' if len(w) > 6 else '')
                       for n, w in sorted(cart.items())))
    out_dir = os.path.join(IMAGES, a.name or 's1')
    os.makedirs(out_dir, exist_ok=True)
    tmp = os.path.join(out_dir, 'SF3 Complete S1')
    build_disc.build(os.path.splitext(x5lib.DISCS['S3'])[0] + '.cue', tmp, replace, add, repack=False)
    order_root(tmp + ' (Track 1).bin', ids, reuse, s3)
    rep.append(f'image: {tmp}.cue ({len(replace)} S3 files replaced, {len(add)} added)')
    open(os.path.join(out_dir, 'image.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(rep) + '\n')
    print('\n'.join(rep))


def order_root(track1, ids, reuse, s3):
    """the root directory in Complete S1's order: S3's records, the reused places' records the S1 files', then the
    files after S3's by id (GFS reads the records in order: a file's id is its place)"""
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'disc'))
    import build_disc
    from iso_patch import build_sector
    raw = bytearray(open(track1, 'rb').read())
    t1 = build_disc.Track1.__new__(build_disc.Track1); t1.raw = raw
    pvd = bytearray(t1.user(16))
    root = pvd[156:190]
    lba, size = build_disc.rec_extent(root), build_disc.rec_size(root)
    recs = build_disc.records(t1, lba, size)
    by = {build_disc.rec_name(r).split(b';')[0].decode('latin1'): r for r in recs[2:]}
    at_id = {i: n for n, i in ids.items()}
    out = recs[:2]
    for i in range(2, max(at_id) + 1):
        if i < FIRST_NEW and i not in reuse:
            out.append(by[s3[i]])
        else:
            out.append(by[at_id[i]])
    secs = build_disc.pack_dir(out)
    have = (size + 2047) // 2048
    if len(secs) > have: sys.exit(f'the ordered root needs {len(secs)} sectors, it has {have}')
    dsize = len(secs) * 2048
    out[0] = build_disc.set_extent_size(out[0], lba, dsize)
    out[1] = build_disc.set_extent_size(out[1], lba, dsize)
    secs = build_disc.pack_dir(out)
    for k in range(have):
        t1.write(lba + k, secs[k] if k < len(secs) else b'')
    pvd[156:190] = build_disc.set_extent_size(root, lba, dsize)
    t1.write(16, bytes(pvd))
    open(track1, 'wb').write(t1.raw)
    print(f'root directory ordered: {len(out)} records ({len(reuse)} S3 scene files\' places reused), {len(secs)} sectors')


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('step', choices=['ref', 'copy', 'new', 'compare', 'layer', 'relink', 'banks', 'image'])
    ap.add_argument('what', nargs='?')
    ap.add_argument('--opt', action='store_true', help='new: with OPT_SCENARIO_BANKS (and the layer\'s map)')
    ap.add_argument('--name', help='image: the folder under Work/banks/images (default s1)')
    ap.add_argument('--copy', dest='copy_dir', help='the new copy\'s folder name beside the repository (default '
                    'sf3sync_banks_new): another one while builds run from the first')
    a = ap.parse_args()
    if a.copy_dir:
        global NEW
        NEW = os.path.normpath(os.path.join(ROOT, '..', a.copy_dir))
    if a.step == 'ref':
        sys.exit(build(REF, a.what, os.path.join(BANKS, 'ref', a.what)))
    if a.step == 'copy':                          # the new copy refreshed (before queueing `new` builds)
        fresh_new(); return
    if a.step == 'new':
        if not os.path.exists(os.path.join(NEW, 'decomp')): sys.exit('no new copy: run the copy step first')
        sys.exit(build(NEW, a.what, os.path.join(BANKS, 'new_opt' if a.opt else 'new', a.what), a.opt))
    if a.step == 'compare':
        sys.exit(compare(a.what))
    dict(layer=layer, relink=relink, banks=banks, image=image)[a.step](a)


if __name__ == '__main__':
    main()
