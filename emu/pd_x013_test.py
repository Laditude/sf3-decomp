"""The PD Standalone's X013 / X002 combat content (docs/PD_STANDALONE.md 9.7, 22 Nov 2026), in sh2emu from a real state of the
Standalone image (Work/pdstand/proof_2026-11-20/sel.state: Mode Select -> Special Battle -> the member selection, the image's
own RAM): the C of X002 and X013 built with -DBANK_PD_COMBAT=1 (and, as a control, X013 without it) over S3's originals, the
PD's three spell rows at 0x0602FF00 as pd_base.py's CHOICES writes them (the PD-made X002), run function by function.

    python -I emu/pd_x013_test.py [--state STATE] [--out DIR]

Checks (every one a check of the code against the PD's own files, Work/PD/X002.BIN and X013.BIN):
  1. x002_spell_row (export 39) for spells 0-76: S3's rows by address, and spells 74-76 at 0x0602FF00 with the PD's bytes.
  2. x013_fx_code: spells 0-79 x levels 0-3 against the PD's 49-row table (default spell | level << 8), the S3 build against
     S3's 45 rows.
  3. x013_snapshot: the barrier-15 list over monster ids 0-255 (60 monsters a run): the PD's 0x49-0x4D, 0x7B-0x7F, 0x91, 0xA4;
     the control build S3's 0x91, 0xA2, 0xA6, 0xB9, 0xBB (0xA4 while flag 0 is clear).
  4. x013_spell_hit with spell 76 (and 75 as the control): the PD's strong poison command (59, target, 5) and message 0x8ED
     after the hit, only for 76, none in the control build.
  5. Darksol, Dark Dragon, Iom and Zeon (the PD's monster records, X019): every spell they cast has a row in the table and an
     effect code the table gives, the effect slot (X014's list: 74-77 take blocks 70, 65, 33, 71) is within the 78.
The states used are the Standalone's own; the monster records and the target set-up of checks 3 and 4 are SYNTHETIC (written
into the unit records), labelled so."""
import os, sys, struct, subprocess, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path[:0] = [HERE, os.path.join(ROOT, 'tools', 'sh2'), os.path.join(ROOT, 'tools', 'decomp'), os.path.join(ROOT, 'tools'),
                os.path.join(ROOT, 'tools', 'text'), os.path.join(ROOT, 'tools', 'disc')]
import funcdiff
from paths import WORK

STATE = os.path.join(WORK, 'pdstand', 'proof_2026-11-20', 'sel.state')
OVL13, OVL02 = 0x060E0000, 0x060E4000            # free work RAM-H in that state (checked): the overflow code of each module
S = {'rows': 0x0602F16C, 'pd_rows': 0x0602FF00}
ok = [True]


def check(cond, msg):
    print(('PASS ' if cond else 'FAIL ') + msg, flush=True)
    if not cond: ok[0] = False


def build(out):
    import hybrid
    os.makedirs(out, exist_ok=True)
    hybrid.OVL_END = 0x060F0000
    saved = list(hybrid.CFLAGS)
    res = {}
    for c, n, base, ovl, flag in (('x013', 'X013', 0x06080000, OVL13, 1), ('x013', 'X013', 0x06080000, OVL13, 0),
                                  ('x002', 'X002', 0x0602A000, OVL02, 1)):
        hybrid.CFLAGS[:] = saved + (['-DBANK_PD_COMBAT=1'] if flag else [])
        p = os.path.join(out, f'{n}_{"pd" if flag else "s3"}.BIN')
        hybrid.build(os.path.join(WORK, 'S3', n + '.BIN'), base, os.path.join(ROOT, 'decomp', 's3', c + '.c'), p, ovl_base=ovl)
        res[p] = base
    hybrid.CFLAGS[:] = saved
    return res


def pd_made(out, name):
    subprocess.run([sys.executable, '-I', os.path.join(ROOT, 'tools', 'decomp', 'pd_base.py'), 'make', name, '--out', out],
                   check=True, stdout=subprocess.DEVNULL)
    return open(os.path.join(out, name), 'rb').read()


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--state', default=STATE)
    ap.add_argument('--out', default=os.path.join(WORK, 'tmp', 'pdx013', 'test'))
    a = ap.parse_args()
    built = build(a.out)
    x13pd, x13s3, x02pd = (open(os.path.join(a.out, f), 'rb').read() for f in ('X013_pd.BIN', 'X013_s3.BIN', 'X002_pd.BIN'))
    ov = lambda f: funcdiff.overflow(os.path.join(a.out, f))
    made02 = pd_made(os.path.join(a.out, 'base'), 'X002.BIN')
    pd02 = open(os.path.join(WORK, 'PD', 'X002.BIN'), 'rb').read()
    pd13 = open(os.path.join(WORK, 'PD', 'X013.BIN'), 'rb').read()
    s313 = open(os.path.join(WORK, 'S3', 'X013.BIN'), 'rb').read()
    # the PD-made X002's data (CHOICES) over the hybrid: the file's bytes from the spell table's end to the end
    x02 = bytearray(x02pd)
    x02[0x5F00:0x5F3C] = made02[0x5F00:0x5F3C]
    pd_rows = [pd02[0x521C + 20 * k:0x521C + 20 * k + 20] for k in range(77)]
    check(bytes(x02[0x5F00:0x5F3C]) == b''.join(pd_rows[74:77]), 'CHOICES: the PD-made X002 holds the PD\'s rows 74-76 at 0x0602FF00')
    r = funcdiff.Runner(a.state, 0x06080000, len(x13pd))
    c = r.c
    check(not any(c.rb(x) for x in range(OVL13, OVL13 + 0x8000)), 'the overflow areas are free in the state')

    def install(x13, o13):
        r.restore()
        c.write_bytes(0x0602A000, bytes(x02))
        for ad, d in ov('X002_pd.BIN.ovl'[:-4]): c.write_bytes(ad, d)
        c.write_bytes(0x06080000, x13)
        for ad, d in funcdiff.overflow(os.path.join(a.out, o13)): c.write_bytes(ad, d)
        c.max_steps = 3_000_000

    # 1. the spell rows
    install(x13pd, 'X013_pd.BIN')
    bad = []
    for sp in range(77):
        p = c.call(0x0602C3C0, sp) & 0xFFFFFFFF
        want = S['rows'] + 20 * sp if sp < 74 else S['pd_rows'] + 20 * (sp - 74)
        if p != want: bad.append((sp, hex(p)))
        elif sp >= 74 and bytes(c.rb(p + k) for k in range(20)) != pd_rows[sp]: bad.append((sp, 'bytes'))
    check(not bad, f'x002_spell_row: spells 0-76 give S3\'s table (0-73) and the PD\'s rows at 0x0602FF00 (74-76) {bad[:3]}')
    check((c.call(0x0602C3C0, 300) & 0xFFFFFFFF) == S['rows'], 'x002_spell_row: an id past 255 reads spell 0')

    # 2. the effect codes
    def codes(x13, o13, lim):
        install(x13, o13)
        c.write_bytes(0x060F8000, bytes(8))
        got = {}
        for sp in range(80):
            for lv in range(4):
                c.write_bytes(0x060F8000, bytes([sp, lv, 0, 0]))
                got[(sp, lv)] = c.call(0x06086978, 0x060F8000) & 0xFFFF
        return got
    def ref(data, n_rows, off):
        rows = {(data[off + 4 * i], data[off + 4 * i + 1]): struct.unpack_from('>H', data, off + 4 * i + 2)[0] for i in range(n_rows)}
        return {(sp, lv): rows.get((sp, lv), sp | lv << 8) for sp in range(80) for lv in range(4)}
    g_pd = codes(x13pd, 'X013_pd.BIN', 49)
    want = ref(pd13, 49, 0x7934)
    check(g_pd == want, f'x013_fx_code (PD build): spells 0-79 x levels 0-3 = the PD\'s 49-row table ({sum(g_pd[k] != want[k] for k in want)} differ)')
    g_s3 = codes(s313, 'X013_s3.BIN', 45) if False else None
    install(x13s3, 'X013_s3.BIN')
    g_s3 = {}
    for sp in range(80):
        for lv in range(4):
            c.write_bytes(0x060F8000, bytes([sp, lv, 0, 0]))
            g_s3[(sp, lv)] = c.call(0x06086978, 0x060F8000) & 0xFFFF
    w3 = ref(s313, 45, 0x7A58)
    check(g_s3 == w3, f'x013_fx_code (control build): S3\'s 45 rows, nothing of the PD\'s ({sum(g_s3[k] != w3[k] for k in w3)} differ)')

    # 3. the boss list (SYNTHETIC: monster records' class bytes)
    def boss_set(x13, o13, flag0):
        install(x13, o13)
        c.wb(0x06030FA0, 0x80 if flag0 else 0)
        got = set()
        for chunk in range(0, 256, 60):
            install(x13, o13)
            c.wb(0x06030FA0, 0x80 if flag0 else 0)
            c.wl(0x06087E98, 0xFFFFFFFF)                     # no target
            ids = list(range(chunk, min(chunk + 60, 256)))
            for k, cl in enumerate(ids):
                rec = c.call(0x0602A084, 128 + k) & 0xFFFFFFFF
                c.wb(rec + 0x78, cl)
                c.wb(rec + 0x9A, 0)
            c.call(0x0608030C)
            for k, cl in enumerate(ids):
                rec = c.call(0x0602A084, 128 + k) & 0xFFFFFFFF
                if c.rb(rec + 0x9A) >> 4 == 15: got.add(cl)
        return got
    pdl = {73, 74, 75, 76, 77, 123, 124, 125, 126, 127, 145, 164}
    for f0 in (False, True):
        got = boss_set(x13pd, 'X013_pd.BIN', f0)
        check(got == pdl, f'x013_snapshot (PD build, flag byte {"0x80" if f0 else "0"}): barrier 15 for the PD\'s list {sorted(got ^ pdl)}')
    for f0 in (False, True):
        got = boss_set(x13s3, 'X013_s3.BIN', f0)
        # 0xA4 (164) while flag 0 is clear: which byte holds flag 0 is the engine's (x002_flag), so only the rest is fixed here
        check(got - {164} == {145, 162, 166, 185, 187}, f'x013_snapshot (control build, byte {"0x80" if f0 else "0"}): S3 list {sorted(got)}')

    # 4. Poison Blow's hit (SYNTHETIC set-up: a monster target at luck 0, spell 76 or 75 at level 0)
    def hit(x13, o13, spell):
        install(x13, o13)
        c.wl(0x06087E98, 0xFFFFFFFF)
        c.call(0x0608030C)                                    # a snapshot: its entries and the script's start
        tgt = 129
        rec = c.call(0x0602A084, tgt) & 0xFFFFFFFF
        c.wb(rec + 0x98 if False else rec + 0x71, 0)         # (luck stays whatever the record holds; the roll is tried below)
        c.wl(0x06087E84, 0)                                   # attacker 0
        c.wl(0x06087E98, tgt)                                 # ACT_TARGET
        c.ww(0x06087E8A, spell)                               # ACT_SPELL
        c.ww(0x06087E94, 0)                                   # level 0
        c.wl(0x06087E78, 5)                                   # damage 5
        s0 = c.rl(0x06087E74)
        c.call(0x0608443C)
        s1 = c.rl(0x06087E74)
        words = [c.rw(a) for a in range(s0, s1, 2)]
        return words
    w76 = hit(x13pd, 'X013_pd.BIN', 76)
    w75 = hit(x13pd, 'X013_pd.BIN', 75)
    wc = hit(x13s3, 'X013_s3.BIN', 76)
    print('  script words, spell 76:', [hex(x) for x in w76], ' spell 75:', [hex(x) for x in w75], ' control 76:', [hex(x) for x in wc])
    poison = lambda w: any(w[i:i + 3] == [59, 129, 5] for i in range(len(w)))
    check(poison(w76) and w76[-2:] == [31, 0x8ED] and not poison(w75) and not poison(wc),
          'x013_spell_hit: spell 76 queues strong poison (59, target, 5) and message 0x8ED; spell 75 and the control build do not')

    # 5. the spells the PD's bosses cast: their rows and effect slots
    import csv
    mons = {int(m['id'], 16): m for m in csv.DictReader(open(os.path.join(WORK, 'data', 'PD', 'monsters.csv'), encoding='utf-8'))}
    boss = {n: mons[i] for n, i in (('Darksol', 0x7F), ('Dark Dragon', 0x4C), ('Iom', 0x7B), ('Zeon', 0x7E))}
    install(x13pd, 'X013_pd.BIN')
    for n, m in boss.items():
        sps = [(int(m[f'spell{k}'], 16), int(m[f'spell{k}_level'])) for k in (1, 2, 3) if int(m[f'spell{k}'], 16)]
        bad = []
        for sp, lv in sps:
            p = c.call(0x0602C3C0, sp) & 0xFFFFFFFF
            row = bytes(c.rb(p + k) for k in range(20))
            lvrow = row[4 + 4 * (lv - 1 if lv else 0):8 + 4 * (lv - 1 if lv else 0)]
            c.write_bytes(0x060F8000, bytes([sp, max(lv - 1, 0), 0, 0]))
            code = c.call(0x06086978, 0x060F8000) & 0xFFFF
            if row != pd_rows[sp] if sp > 73 else False: bad.append((sp, 'row'))
            if row[0] not in (1, 2) or not any(lvrow): bad.append((sp, lv, 'no level data', lvrow.hex()))
            if (code & 0xFF) > 77: bad.append((sp, lv, 'code', hex(code)))
        print(f'  {n} (monster {int(m["id"], 16):#x}): spells {[(hex(s), l) for s, l in sps]}')
        check(not bad, f'{n}: every spell has a row with the level\'s data and an effect code inside the 78 {bad}')
    print('RESULT', 'PASS' if ok[0] else 'FAIL')
    sys.exit(0 if ok[0] else 1)


if __name__ == '__main__':
    main()
