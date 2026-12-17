"""Difficulty Config (options.h OPT_DIFFICULTY_CONFIG; X012 x012_dcfg, X018 x018_cfg_store / x018_cfg_open / the page's rows), the
functions themselves in sh2emu on the user's real-play Beetle state b10.state3 (the inputs are SYNTHETIC: a monster record and the
flag bytes planted for each case). 3 Dec 2026 (branch difficulty-config); 16 Dec 2026 (dfc1): the values in flag bytes 0x1FB-0x1FF.

    python -I emu/dcfg_test.py [--out DIR]

1. x012_dcfg (inlined into x012_deploy_monsters, so it has no address of its own: its C, cut from decomp/s3/x012.c, compiled alone
   with hybrid.py's flags and the switches CONFIG_PAGE + DIFFICULTY_CONFIG, libgcc for the divisions): 5,000 random records and
   slider positions plus every bit pattern of each byte, against a model written from the decision text (HP, MP, Attack, Defence,
   Agility x (50 + 10 p) % with the engine's caps 999 / 250, at least 1 HP; Move +p-5 within 1-15 (0 stays 0), Luck +p-5 within
   0-250; regen +points, a byte): result equal, nothing else of the record changed; with the Custom bit clear the record is
   untouched (Standard = off).
2. x018_cfg_store (X018 with the same switches, --pack-keep): each Difficulty-page row's every value stored, the five flag bytes
   0x1FB-0x1FF and 0x23 decoded by the model's own bit layout: the field = value XOR default (a regen row: the points), the AI row's
   four engine values in flag byte 0x23 with Custom clear, Custom = flags 0 + the Custom bit; no other flag byte changes.
3. x018_cfg_open: each row's value as the page opens, from random flag bytes.
Writes OUT/report.txt; exit 0 when every case passes."""
import os, re, sys, json, random, argparse, subprocess
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path[:0] = [HERE, os.path.join(ROOT, 'tools'), os.path.join(ROOT, 'tools', 'sh2'), os.path.join(ROOT, 'tools', 'decomp')]
from beetle import load                      # noqa: E402
from harness import COMMON_STUBS, ret        # noqa: E402
import hybrid                                # noqa: E402

W = os.environ.get('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
STATE = W + '/states/GS-9203_V1.001 b10.state3'
FLAGS, REC, SP, CODE = 0x06030FA0, 0x060F0000, 0x060FF400, 0x060F8000
DC = 0x1FB                                   # the page's first flag byte (config_page.h CFG_FB_DC1); DC + 4 holds the Custom bit
OPTS = ['CONFIG_PAGE', 'DIFFICULTY_CONFIG', 'FIX_DIFFICULTY_ORDER', 'STRIP_DEBUG']
lines = []
bad_total = 0


def say(t):
    lines.append(t); print(t, flush=True)


def build(out, mod, extra):
    d = os.path.join(out, mod)
    env = dict(os.environ, SF3_WORK=W, BUILD_ORIGINALS=W + '/S3')
    p = subprocess.run([sys.executable, '-I', os.path.join(ROOT, 'tools', 'decomp', 'build_modules.py'), '--pack'] + extra +
                       ['--opt', ','.join(OPTS), '--out', d, mod], cwd=ROOT, env=env, capture_output=True, text=True)
    say(f'build {mod}: ' + (p.stdout.strip().splitlines() or ['?', '?'])[-2])
    if p.returncode: say(p.stdout[-1500:] + p.stderr[-1500:]); sys.exit(2)
    man = [e for e in json.load(open(os.path.join(d, 'manifest.json'))) if e['module'] == mod][0]
    return d, {f[0]: f[2] for f in man['funcs']}


def build_dcfg(out):
    """x012_dcfg's C alone at CODE (its own name dcfg_t, not inlined), the switches on; returns (bytes, the function's address)"""
    src = open(os.path.join(ROOT, 'decomp', 's3', 'x012.c'), encoding='utf-8').read()
    m = re.search(r'static inline __attribute__\(\(always_inline\)\) void x012_dcfg\(u8 \*r\)\n\{\n.*?\n\}\n', src, re.S)
    if not m: say('x012_dcfg not found in decomp/s3/x012.c'); sys.exit(2)
    fn = m.group(0).replace('static inline __attribute__((always_inline)) void x012_dcfg', '__attribute__((noinline)) void dcfg_t')
    d = os.path.join(out, 'dcfg'); os.makedirs(d, exist_ok=True)
    c = os.path.join(d, 'dcfg.c')
    open(c, 'w').write('#include "sf3.h"\n#include "config_page.h"\n' + fn)
    tc = lambda t: os.path.join(hybrid.TC, 'sh2eb-elf-' + t)
    lib = os.path.normpath(os.path.join(hybrid.TC, '..', 'lib', 'gcc', 'sh-elf', '14.2.0'))
    elf = os.path.join(d, 'dcfg.elf')
    defs = ['-DOPT_' + o + '=1' for o in OPTS]
    env = dict(os.environ, PATH=hybrid.TC + os.pathsep + os.environ.get('PATH', ''))   # (cc1 finds its DLLs beside gcc)
    p = subprocess.run([tc('gcc')] + hybrid.CFLAGS + defs + ['-I', os.path.join(ROOT, 'decomp', 'include'),
                       '-I', os.path.join(ROOT, 'decomp', 's3'), '-Wl,-Ttext=0x%08X' % CODE, '-Wl,-e,_dcfg_t', '-o', elf, c,
                       '-L' + lib, '-lgcc'], capture_output=True, text=True, env=env)
    if p.returncode: say('x012_dcfg compile: ' + p.stderr[-1500:]); sys.exit(2)
    sym = subprocess.run([tc('nm'), elf], capture_output=True, text=True, env=env).stdout
    at = int([l.split()[0] for l in sym.splitlines() if l.endswith(' _dcfg_t')][0], 16)
    b = os.path.join(d, 'dcfg.bin')
    subprocess.run([tc('objcopy'), '-O', 'binary', '-j', '.text', '-j', '.rodata', elf, b], check=True, env=env)
    return open(b, 'rb').read(), at


def model(rec, f):
    """the decision's rule on a record (bytes 0-0xAF as a list) with flag bytes f[DC..DC+4]"""
    r = list(rec)
    if not f[DC + 4] & 8: return r
    fld = lambda b, sh, w: (f[b] >> sh) & ((1 << w) - 1)
    pos = lambda b, sh: fld(b, sh, 4) ^ 5
    hp = (r[16] << 8 | r[17]) * (50 + 10 * pos(DC, 0)) // 100
    hp = min(max(hp, 1), 999)
    r[16], r[17] = hp >> 8, hp & 255
    r[18] = min(r[18] * (50 + 10 * pos(DC, 4)) // 100, 250)
    r[20] = min(r[20] * (50 + 10 * pos(DC + 1, 0)) // 100, 250)
    r[21] = min(r[21] * (50 + 10 * pos(DC + 1, 4)) // 100, 250)
    r[22] = min(r[22] * (50 + 10 * pos(DC + 2, 0)) // 100, 250)
    if r[23]: r[23] = min(max(r[23] + pos(DC + 3, 0) - 5, 1), 15)
    r[24] = min(max(r[24] + pos(DC + 2, 4) - 5, 0), 250)
    r[26] = min(r[26] + fld(DC + 3, 4, 3), 255)
    r[27] = min(r[27] + fld(DC + 4, 0, 3), 255)
    return r


def part1(c, out, rng):
    global bad_total
    code, at = build_dcfg(out)
    say(f'x012_dcfg alone: {len(code)} bytes at 0x{at:08X}')
    c.write_bytes(CODE, code)
    n = bad = 0

    def case(rec, f):
        nonlocal n, bad
        c.write_bytes(REC, bytes(rec))
        for k in range(DC, DC + 5): c.wb(FLAGS + k, f[k])
        c.call(at, REC, sp=SP)
        got = list(c.read_bytes(REC, 0xB0))
        want = model(rec, f)
        n += 1
        if got != want:
            bad += 1
            if bad <= 5: say(f'  MISMATCH f={[hex(f[k]) for k in range(DC, DC + 5)]} diffs ' +
                             str([(i, rec[i], got[i], want[i]) for i in range(0xB0) if got[i] != want[i]][:6]))

    def rand_rec():
        r = [rng.randrange(256) for _ in range(0xB0)]
        r[16] = rng.choice([0, 1, 2, 3])
        r[17] = rng.randrange(256)
        if r[16] == 3: r[17] = min(r[17], 0xE7)                 # (999 at most)
        r[23] = rng.choice([0, 1, 5, 7, 14, 15])
        for i in (18, 20, 21, 22, 24):
            r[i] = rng.choice([0, 1, 7, 33, 100, 200, 249, 250, rng.randrange(251)])
        r[26] = rng.choice([0, 1, 5, 250, 254, 255]); r[27] = rng.choice([0, 1, 5, 250, 254, 255])
        return r
    for _ in range(5000):
        f = {k: rng.randrange(256) for k in range(DC, DC + 5)}
        f[DC + 4] |= 8
        f[DC + 3] &= 0x7F; f[DC + 4] &= 0x0F                     # (stored bits only: regen fields 3 bits; bit 7 of DC4 is spare)
        case(rand_rec(), f)
    for key in range(DC, DC + 5):                                  # every bit pattern of each byte on one record
        for v in range(256):
            f = {k: 0 for k in range(DC, DC + 5)}
            f[DC + 4] = 8
            f[key] |= v
            if key == DC + 4: f[key] |= 8
            case(rand_rec(), f)
    for _ in range(1000):                                          # Custom clear: the record untouched
        f = {k: rng.randrange(256) for k in range(DC, DC + 5)}
        f[DC + 4] &= ~8
        case(rand_rec(), f)
    say(f'x012_dcfg: {n} cases, {bad} wrong')
    bad_total += bad


def part2(c, out):
    global bad_total
    d, fn = build(out, 'X018', ['--pack-keep'])
    img = open(os.path.join(d, 'X018.BIN'), 'rb').read()
    c.write_bytes(0x06088000, img)
    store, cfg = fn[0x06088340], fn[0x06089D50]
    base = cfg - 0x06088000
    n4 = img[base:base + 4]
    first = n4[0] + n4[1] + n4[2]
    say(f'page rows {list(n4)}; the Difficulty page (page 4: no Debug Hotkeys page with STRIP_DEBUG) starts at row {first}')
    names = ['AI', 'All', 'HP', 'MP', 'Atk', 'Def', 'Agi', 'Luck', 'Move', 'HPreg', 'MPreg']
    spec = {'HP': (DC, 0, 4, 5), 'MP': (DC, 4, 4, 5), 'Atk': (DC + 1, 0, 4, 5), 'Def': (DC + 1, 4, 4, 5), 'Agi': (DC + 2, 0, 4, 5),
            'Luck': (DC + 2, 4, 4, 5), 'Move': (DC + 3, 0, 4, 5), 'HPreg': (DC + 3, 4, 3, 0), 'MPreg': (DC + 4, 0, 3, 0)}
    last = {'AI': 4, 'All': 2, 'Luck': 10, 'Move': 10, 'HPreg': 5, 'MPreg': 5}
    n = bad = 0
    for ri, nm in enumerate(names):
        if nm == 'All': continue
        for v in range(last.get(nm, 15) + 1):
            c.write_bytes(FLAGS, bytes(0x200))
            c.wb(FLAGS + 0x23, 0x0F)                              # (other bits of the byte stay)
            c.wb(FLAGS + DC + 4, 0x80 | 0x20)                     # (spare bits stay)
            c.wb(FLAGS + DC - 1, 0xA5); c.wb(FLAGS + DC - 0x180, 0x5A)   # (the bytes beside and the byte below: untouched)
            ref = bytes(c.read_bytes(FLAGS, 0x200))
            c.call(store, first + ri, v, sp=SP)
            now = bytes(c.read_bytes(FLAGS, 0x200))
            n += 1
            exp = bytearray(ref)
            if nm == 'AI':
                exp[0x23] = (exp[0x23] & 0xCF) | (((v >> 1 | v << 1) & 3) << 4 if v < 4 else 0)
                exp[DC + 4] = (exp[DC + 4] & ~8) | (8 if v == 4 else 0)
            else:
                b, sh, w, dflt = spec[nm]
                m = ((1 << w) - 1) << sh
                exp[b] = (exp[b] & ~m) | (((v ^ dflt) << sh) & m)
            if now != bytes(exp):
                bad += 1
                if bad <= 8:
                    say(f'  MISMATCH {nm}={v}: ' + str([(hex(i), hex(now[i]), hex(exp[i])) for i in range(0x200) if now[i] != exp[i]][:6]))
    say(f'x018_cfg_store: {n} cases, {bad} wrong')
    bad_total += bad
    # the page as it opens (x018_cfg_open, the bar and label calls stubbed): each row's value from random flag bytes
    opn = fn[0x06088934]
    c.stubs[fn[0x06089364]] = ret(0)
    c.stubs[fn[0x060894F8]] = ret(0)
    CTX = 0x060F1000
    rng = random.Random(5)
    n = bad = 0
    for _ in range(3000):
        f = {k: rng.randrange(256) for k in range(DC, DC + 5)}
        f[DC + 4] &= 0x0F                                          # (bits 4-5 of DC5, All Stats' knob, and 6-7: never written, 0 in every save)
        c.write_bytes(FLAGS, bytes(0x200))
        for k in f: c.wb(FLAGS + k, f[k])
        c.wb(FLAGS + 0x23, rng.randrange(256) & 0x30)
        c.write_bytes(CTX, bytes(200))
        c.wl(CTX + 4, first); c.wl(CTX + 8, 11)
        c.call(opn, 0x060F2000, 3, CTX, sp=SP)
        got = list(c.read_bytes(CTX + 108, 11))
        raw = lambda b, sh, w: (f[b] >> sh) & ((1 << w) - 1)
        pos = lambda b, sh, last, df: min(raw(b, sh, 4) ^ df, last)
        d23 = (c.read_bytes(FLAGS + 0x23, 1)[0] >> 4) & 3
        ai = 4 if f[DC + 4] & 8 else ((d23 >> 1 | d23 << 1) & 3)
        want = [ai, 1, pos(DC, 0, 15, 5), pos(DC, 4, 15, 5), pos(DC + 1, 0, 15, 5), pos(DC + 1, 4, 15, 5), pos(DC + 2, 0, 15, 5),
                pos(DC + 2, 4, 10, 5), pos(DC + 3, 0, 10, 5), min(raw(DC + 3, 4, 3), 5), min(raw(DC + 4, 0, 3), 5)]
        n += 1
        if got != want:
            bad += 1
            if bad <= 5: say(f'  OPEN MISMATCH got {got} want {want}')
    say(f'x018_cfg_open: {n} cases, {bad} wrong')
    bad_total += bad


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--out', default='D:/SF3Sync/runs/dfc/test')
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    c, _ = load(STATE)
    c.stubs.update(COMMON_STUBS)
    rng = random.Random(3)
    part1(c, a.out, rng)
    part2(c, a.out)
    say('PASS' if not bad_total else f'FAIL ({bad_total} wrong)')
    open(os.path.join(a.out, 'report.txt'), 'w').write('\n'.join(lines) + '\n')
    sys.exit(1 if bad_total else 0)


if __name__ == '__main__':
    main()
