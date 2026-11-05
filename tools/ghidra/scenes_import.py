"""Ghidra drafts of S3's scene files (X1*.BIN at 0x0605E000) for tools/decomp/scene_pipe.py, headless.

    python -I tools/ghidra/scenes_import.py prep      # Work/S3SC2: scene copies, engine stubs, .setup files
    python -I tools/ghidra/scenes_import.py import    # into the Ghidra project Work/ghidra (folder SF3/S3SC2)
    python -I tools/ghidra/scenes_import.py export    # every function's C to Work/decomp/full/S3SC2/<file>/
    ... --disc S1|S2|PD                                # the unified build's bank files of that scenario instead
                                                       # (scenes.py --disc: retargeted to S3's engine, so the same
                                                       # stubs): Work/<D>SC2, SF3/<D>SC2, Work/decomp/full/<D>SC2

prep: stub images of the engine modules a scene runs with (rts at every function a scene can call, with its name,
parameter count and return kind from the decomp's C: SIG lines), FUNC lines from tools/decomp/scenes.py's finder,
CONST lines for every literal pool word (so the decompiler folds them). scene_pipe.py also reads the SIG lines for
engine names and parameter counts, so a new prep changes the drafts' names only where the decomp's C has changed.
import: tools/ghidra/SF3Setup.java maps the BLOCK lines; in a battle file X012 (0x06070000-0x0607BAD7) and X033
(0x06078000) overlap, and since 4 Nov 2026 the later block is mapped from the end of the earlier one (before, the
exception ended the script and the 53 battle files got no FUNC, SIG or CONST line). X033 is loaded by 19 scenes,
mostly field ones (docs/MODULES.md), so battle files are better served by X012 whole.
The battle files' export of 4 Nov 2026 in Work/decomp/full/S3SC2 was made with X012 cut at 0x06078000 instead
(X033 whole); the older exports are in Work/decomp/full/S3SC2_old_20261104.
Needs the toolchain of docs/BUILDING.md (Ghidra 12.1.4, JDK 21). Several hours for all 169 files.
"""
import os, re, sys, struct, subprocess, collections

HERE = os.path.dirname(os.path.abspath(__file__))
R = os.path.normpath(os.path.join(HERE, '..', '..'))                  # the repository
P = os.path.normpath(os.path.join(R, '..', '..'))                     # the project folder
W = os.environ.get('SF3_WORK', os.path.join(P, 'Work'))
DISC = 'S3'
SRC = os.path.join(W, 'S3SC2')
OUT = os.path.join(W, 'decomp', 'full', 'S3SC2')
PROJ = os.path.join(W, 'ghidra')


def set_disc(disc):
    global DISC, SRC, OUT
    DISC = disc.upper()
    SRC = os.path.join(W, DISC + 'SC2')
    OUT = os.path.join(W, 'decomp', 'full', DISC + 'SC2')
TOOLCHAIN = os.environ.get('SF3_TOOLCHAIN_ROOT', os.path.join(P, 'Toolchain'))

MODS = {'1ST': 0x06004000, 'X002': 0x0602A000, 'X003': 0x06036800, 'X005': 0x0603C900, 'X006': 0x06043D00,
        'X007': 0x06054500, 'X008': 0x06054500, 'X012': 0x06070000, 'X022': 0x06070000, 'X033': 0x06078000,
        'X013': 0x06080000}
FIELD = ['1ST', 'X002', 'X003', 'X005', 'X006', 'X008', 'X022', 'X033']
BATTLE = ['1ST', 'X002', 'X003', 'X005', 'X006', 'X007', 'X012', 'X033', 'X013']


def nparams(p):
    p = p.strip()
    return 0 if p in ('', 'void') else p.count(',') + 1


def signatures():
    """{address: (name, parameter count, 'v' | 'i')} from the decomp's ORIG definitions and CALLF macros"""
    src = ''
    for fn in sorted(os.listdir(os.path.join(R, 'decomp', 's3'))):
        if fn.endswith('.c'): src += open(os.path.join(R, 'decomp', 's3', fn), encoding='utf-8').read() + '\n'
    src += open(os.path.join(R, 'decomp', 'include', 'sf3.h'), encoding='utf-8').read()
    sigs = {}
    for m in re.finditer(r'^ORIG\((0x[0-9A-Fa-f]+)\)\s*((?:__attribute__\(\(.*?\)\)\s*)*)(?:static\s+)?([\w\s\*]+?)\s*\b(\w+)'
                         r'\s*\(([^)]*)\)', src, re.M):
        sigs.setdefault(int(m.group(1), 16), (m.group(4), nparams(m.group(5)), 'v' if m.group(3).strip() == 'void' else 'i'))
    for m in re.finditer(r'#define\s+(\w+)\s+CALLF\((0x[0-9A-Fa-f]+),\s*([^,]+),\s*\(([^)]*)\)\)', src):
        a = int(m.group(2), 16)
        if a not in sigs: sigs[a] = (m.group(1), nparams(m.group(4)), 'v' if m.group(3).strip() == 'void' else 'i')
    return sigs


def prep():
    sys.path.insert(0, os.path.join(R, 'tools', 'decomp')); sys.path.insert(0, os.path.join(R, 'tools', 'sh2'))
    import scenes, disasm
    scenes.set_disc(DISC)
    os.makedirs(SRC, exist_ok=True)
    sigs = signatures()
    hnames = collections.defaultdict(dict)    # scene.h's names: prefix -> address -> name
    for m in re.finditer(r'#define\s+(\w+)\s+\(\(s32 \(\*\)\(\)\)(0x[0-9A-Fa-f]+)\)',
                         open(os.path.join(R, 'decomp', 's3', 'scenes', 'scene.h'), encoding='utf-8').read()):
        hnames[m.group(1).split('_')[0]][int(m.group(2), 16)] = m.group(1)
    images = {}
    for mod, base in MODS.items():
        d = open(os.path.join(W, 'S3', mod + '.BIN'), 'rb').read()
        img, lines = bytearray(len(d)), []
        def put(a, name, n, ret):
            o = a - base
            if 0 <= o < len(img) - 3:
                img[o:o + 4] = b'\x00\x0b\x00\x09'                     # rts; nop
                lines.append(f'SIG {a:08X} {name} {n} {ret}')
        nexp = 0
        if mod != '1ST':                      # export stubs: scene.h's name, the target's signature
            for k in range(256):
                o = 12 * k
                if o + 12 > len(d): break
                if struct.unpack_from('>I', d, o)[0] != 0xD001402B: continue   # data words between (X002 +0x54)
                s = sigs.get(struct.unpack_from('>I', d, o + 8)[0])
                put(base + o, hnames[mod.lower()].get(base + o) or (s[0] if s else f'{mod.lower()}_e{k}'),
                    s[1] if s else 0, s[2] if s else 'i'); nexp = k + 1
        for a, (name, n, ret) in sigs.items():    # functions called directly (1ST's above all)
            if base + 12 * nexp <= a < base + len(d):
                put(a, hnames['s1st'].get(a, name) if mod == '1ST' else name, n, ret)
        fn = f'STUB_{mod}.BIN'
        open(os.path.join(SRC, fn), 'wb').write(bytes(img))
        images[mod] = (fn, base, lines)
    sc = scenes.Scenes()
    n_funcs = n_const = 0
    for name, d in sc.data.items():
        k = 0
        while 12 * k + 12 <= len(d) and (struct.unpack_from('>I', d, 12 * k)[0] == 0xD001402B or
                                         0x0605E000 <= struct.unpack_from('>I', d, 12 * k)[0] < 0x0605E000 + len(d)):
            k += 1
        mods = BATTLE if k > 12 or name.startswith('X1BTL') else FIELD
        m = disasm.Module(d, 0x0605E000)
        const = {}
        for e in sc.funcs[name]:
            const.update(m.walk(e)[1])
        open(os.path.join(SRC, name), 'wb').write(d)
        with open(os.path.join(SRC, name + '.setup'), 'w', newline='\n') as f:
            f.write('BASE 0605E000\n')
            for mod in mods: f.write(f'BLOCK {mod} {images[mod][0]} {images[mod][1]:08X}\n')
            for mod in mods:
                for l in images[mod][2]: f.write(l + '\n')
            for a, sz in sorted(const.items()): f.write(f'CONST {a:08X} {sz}\n'); n_const += 1
            for e in sorted(sc.funcs[name]): f.write(f'FUNC {e:08X} f_{e:08X}\n'); n_funcs += 1
    print(len(sigs), 'signatures;', n_funcs, 'functions,', n_const, 'pool words ->', SRC)


def headless(args):
    java = os.path.join(TOOLCHAIN, 'jdk-21.0.12.1+1')
    env = dict(os.environ, JAVA_HOME=java, PATH=os.path.join(java, 'bin') + os.pathsep + os.environ['PATH'])
    head = os.path.join(TOOLCHAIN, 'ghidra_12.1.4_PUBLIC', 'support', 'analyzeHeadless.bat')
    return subprocess.run([head, PROJ, f'SF3/{DISC}SC2', *args], env=env, stdin=subprocess.DEVNULL).returncode


def do_import(only=None):
    os.makedirs(PROJ, exist_ok=True)
    files = sorted(f for f in os.listdir(SRC) if f.upper().endswith('.BIN') and f.startswith('X1')
                   and not re.search(r'_R\d+\.BIN$', f, re.I))         # S2 X1BTL230's row copies: same code
    if only: files = [f for f in files if f in only]
    for i in range(0, len(files), 30):        # chunks: the command line is limited
        args = []
        for f in files[i:i + 30]: args += ['-import', os.path.join(SRC, f)]
        args += ['-processor', 'SuperH:BE:32:SH-2', '-loader', 'BinaryLoader', '-overwrite',
                 '-scriptPath', HERE, '-preScript', 'SF3Setup.java', SRC]
        print('import chunk', i, headless(args), flush=True)


def export():
    os.makedirs(OUT, exist_ok=True)
    print('export', headless(['-process', '-noanalysis', '-readOnly', '-scriptPath', HERE,
                              '-postScript', 'ExportDecomp.java', OUT, 'all']))


if __name__ == '__main__':
    argv = sys.argv[1:]
    if '--disc' in argv:
        i = argv.index('--disc'); set_disc(argv[i + 1]); del argv[i:i + 2]
    cmd = argv[0] if argv else ''
    if cmd == 'prep': prep()
    elif cmd == 'import': do_import(set(argv[1:]) or None)
    elif cmd == 'export': export()
    else: sys.exit(__doc__)
