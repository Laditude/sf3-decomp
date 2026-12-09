"""The Blacksmith Gamble's draw counted (bsg2, 9 Dec 2026; the owner's round 99 BS21 B: "every craftable item equally as likely") and the
Request's Orichalcum gate (the owner's BS3: "Orichalcum only in Scn3 chapter 5 onwards"), in sh2emu on the user's real-play field state
(Work/states: GS-9203_V1.001 b10.state3) with X027 built from this tree written at 0x06078000 (its 0x1DC load address).

    python -I emu/blacksmith_share_test.py OUT [--draws 20000] [--no-build]

The Gamble is x027_bs_gamble 0x0607B14C called from behind (back 1) over and over: the UI calls (gold window, message, question answered Yes,
the hand-over x027_deliver) are stubbed, everything else is the built code, the game's own s1st_random 0x060137BC and its flags and gold. After each call
the order kept (x027_order_save's flag bytes 0x600 / 0x610 read back; the stub of x027_deliver reads ORDER) is tallied. The pools:
  S3 before battle 322 won (flag 0x3E6 clear; the real file's flags otherwise): the weapons of the Large / Small Mithril rows
  S3 after (flag 0x3E6 set, SYNTHETIC: set by hand): the weapons of the Orichalcum / Dark Matter rows
  S1 (scen 1): Large / Small Mithril whatever the flags
Each item's share is compared with 1 / pool size (a chi-square with the pool's size - 1 degrees of freedom; PASS under its 99.9 % bound, and no pool
item missing, none outside the pool). The Request (x027_bs_request 0x0607900C, the member picker answering a member then "back", the item picker x027_bs_pick 0x06078D00 stubbed
to read the list the code built, BS_LIST / BS_N, and refuse it): for each of the first 30 characters, the list with flag 0x3E1 (battle 317 won,
chapter 5 on) clear holds no Orichalcum-row weapon, and with it set (SYNTHETIC) holds those the member can equip: the lists differ by exactly
the Orichalcum rows' weapons, for at least one member. The Ch4 state's members cannot equip any (promotion tiers, weapon types), so that last check runs on
SYNTHETIC classes (record +0x78 of characters 0-29 set to 100 by hand); the real state's run only reports its x002_can_equip answers.
Writes OUT/report.txt; exit 1 when a check fails."""
import os, sys, subprocess, argparse, math, collections
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path[:0] = [HERE, os.path.join(ROOT, 'tools'), os.path.join(ROOT, 'tools', 'sh2')]
from beetle import load                      # noqa: E402
from harness import COMMON_STUBS, ret       # noqa: E402
import funcdiff as F                         # noqa: E402

W = os.environ.get('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
FIELD = W + '/states/GS-9203_V1.001 b10.state3'
BASE, MATERIALS = 0x06078000, 0x0607D830
FLAGS, GSP = 0x06030FA0, 0x0602A054
GAMBLE, REQUEST, DELIVER, QUESTION = 0x0607B14C, 0x0607900C, 0x0607B80C, 0x0607AD08
CAN_EQUIP, RECORD = 0x0602BC84, 0x0602A3F8
UI = (0x0607A66C, 0x0607A298, 0x060368A8, 0x06036914, 0x060369D4)    # gold_draw, windows3_close, x003_say, msg_arg_set, close_all
ORDER = 0x0607F070
MEMBER_PICK, BS_PICK, BS_N, BS_LIST, MEMBERS = 0x06079714, 0x06078D00, 0x0607E4D8, 0x0607E880, 0x0607EFC0
lines, checks = [], []


def say(t):
    lines.append(t); print(t, flush=True)


def check(ok, what):
    say(('ok    ' if ok else 'FAIL  ') + what); checks.append(bool(ok))


def build(out, opts):
    env = dict(os.environ, SF3_WORK=W)
    p = subprocess.run([sys.executable, '-I', os.path.join(ROOT, 'tools', 'decomp', 'build_modules.py'), '--opt', ','.join(opts), '--out', out, 'X027'],
                       cwd=ROOT, env=env, capture_output=True, text=True)
    say('build X027: ' + (p.stdout.strip().splitlines() or ['?'])[-1])
    if p.returncode: say(p.stdout[-2000:] + p.stderr[-2000:]); sys.exit(2)


def table(c):
    """MATERIALS' rows: [(material, [weapons])]; a 40-byte row is the key, the type, then 8 (weapon, weight) halfword pairs (MAT_WEAPON(m, k) =
    m[2 + 2k]: byte 4 + 4k; bsg2 read the weights too, stride 2, and so counted them as items), a 0 weapon ending the list"""
    rows, a = [], MATERIALS
    while c.rw(a) != 0xFFFF:
        ws = []
        for k in range(8):
            w = c.rw(a + 4 + 4 * k)
            if not w: break
            ws.append(w)
        rows.append((c.rw(a), ws))
        a += 40
    return rows


def flag(c, n, on):
    b = c.rb(FLAGS + (n >> 3))
    c.wb(FLAGS + (n >> 3), b | 1 << (n & 7) if on else b & ~(1 << (n & 7)) & 0xFF)


def draws(c, rows, n, scen, mats, tag):
    stubs = dict(c.stubs)
    for u in UI: c.stubs[u] = ret(0)
    c.stubs[QUESTION] = ret(0)                                  # Yes
    got = collections.Counter()

    def deliver(cpu):
        got[c.rw(ORDER)] += 1
        cpu.r[0] = 1
    c.stubs[DELIVER] = deliver
    for _ in range(n):
        flag(c, 0x2D8, False)
        c.wl(c.rl(GSP) + 12, 999999)
        c.steps, c.max_steps = 0, 2_000_000
        c.call(GAMBLE, 1, scen, sp=0x060FF400)
    c.stubs.clear(); c.stubs.update(stubs)
    pool = sorted({w for m, ws in rows if m in mats for w in ws})
    N = sum(got.values())
    exp = N / len(pool)
    chi = sum((got.get(w, 0) - exp) ** 2 / exp for w in pool)
    k = len(pool) - 1
    bound = k + 3.09 * math.sqrt(2 * k) + 2.4 * 1.0 + (3.09 ** 2 - 1) * 2 / 3        # Wilson-Hilferty-style 99.9 % bound (about)
    out = sorted(set(got) - set(pool))
    missing = [w for w in pool if not got.get(w)]
    say(f'{tag}: {N} draws over {len(pool)} items ({", ".join(str(m) for m in sorted(mats))} rows); expected {exp:.1f} each, min {min(got.get(w, 0) for w in pool)}, max {max(got.get(w, 0) for w in pool)}; chi2 {chi:.1f} (bound {bound:.1f})')
    for w in pool: say(f'   item {w:#05x}: {got.get(w, 0):6d}  {100 * got.get(w, 0) / N:5.2f} %  (equal share {100 / len(pool):5.2f} %)')
    check(not out, f'{tag}: no order outside the pool ({[hex(w) for w in out]})')
    check(not missing, f'{tag}: every item of the pool drawn ({len(pool)}, missing {[hex(w) for w in missing]})')
    check(chi <= bound, f'{tag}: equal chance per item (chi2 {chi:.1f} <= {bound:.1f})')


def request_list(c, who, ch5):
    flag(c, 0x3E1, ch5)
    calls = [0]
    seen = []

    def pick(cpu):
        calls[0] += 1
        cpu.r[0] = 0 if calls[0] == 1 else 0xFFFFFFFF          # a member, then back
    def bs_pick(cpu):
        n = c.rl(BS_N)
        seen.append([c.rw(BS_LIST + 2 * k) for k in range(n)])
        cpu.r[0] = 0xFFFFFFFF
    saved = dict(c.stubs)
    for u in UI: c.stubs[u] = ret(0)
    c.stubs[MEMBER_PICK] = pick
    c.stubs[BS_PICK] = bs_pick
    c.ww(MEMBERS, who)
    c.steps, c.max_steps = 0, 2_000_000
    c.call(REQUEST, sp=0x060FF400)
    c.stubs.clear(); c.stubs.update(saved)
    return seen[0] if seen else []


def request(c, rows, reset):
    """The gate on the real-play state (Ch4 save: no member there can equip an Orichalcum weapon, which needs a promoted / twice promoted class and a
    matching weapon type, so the gate cannot show: x002_can_equip's answers are counted below) and then SYNTHETIC: the class byte (record +0x78)
    of characters 0-29 set to 100, above 71 (twice promoted), by hand; nothing else changes (weapon types, sex, the item-use list stay the state's)."""
    ori = {w for m, ws in rows if m == 286 for w in ws}

    def promote(on):
        reset()
        if on:
            for who in range(30):
                r = c.call(RECORD, who, sp=0x060FF400)
                if r: c.wb(r + 0x78, 100)

    for on in (False, True):
        promote(on)
        codes = collections.Counter(c.call(CAN_EQUIP, who, w, sp=0x060FF400) & 0xFFFFFFFF for who in range(30) for w in sorted(ori))
        names = {0: 'yes', 0xFFFFFFFE: 'weapon type', 0xFFFFFFFD: 'not listed', 0xFFFFFFFC: 'sex', 0xFFFFFFFB: 'not promoted', 0xFFFFFFFA: 'not twice promoted'}
        say(('SYNTHETIC (classes of characters 0-29 set to 100 by hand)' if on else 'the real state') + ': x002_can_equip(character 0-29, Orichalcum weapon): '
            + ', '.join(f'{names.get(k, hex(k))} {v}' for k, v in sorted(codes.items())))
        differs, bad, able = 0, [], []
        for who in range(30):
            promote(on); a = request_list(c, who, False)
            promote(on); b = request_list(c, who, True)
            extra = set(b) - set(a)
            if set(a) & ori or extra - ori or set(a) - set(b): bad.append((who, sorted(set(a) & ori), sorted(extra - ori)))
            if extra: differs += 1; able.append(who)
        say(f'Request ({"SYNTHETIC classes" if on else "real state"}): {len(ori)} Orichalcum weapons in the table; {differs} of the first 30 characters get some only '
            f'with flag 0x3E1 set {able}')
        check(not bad, f'Request ({"SYNTHETIC classes" if on else "real state"}): with flag 0x3E1 clear no Orichalcum weapon is listed and the set list adds only Orichalcum ones ({bad})')
        if on: check(differs > 0, 'Request (SYNTHETIC classes): at least one member shows the gate (an Orichalcum weapon it can equip appears only with 0x3E1)')
        else: say('   (real state: no member can equip one, so the gate has nothing to show here; not a check)')


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('out'); ap.add_argument('--draws', type=int, default=20000); ap.add_argument('--no-build', action='store_true')
    ap.add_argument('--opt', default='BLACKSMITH')
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    d = os.path.join(a.out, 'mod')
    if not a.no_build: build(d, a.opt.split(','))
    c, _ = load(FIELD)
    c.stubs.update(COMMON_STUBS)
    p = os.path.join(d, 'X027.BIN')
    c.write_bytes(BASE, open(p, 'rb').read())
    for ad, data in F.overflow(p): c.write_bytes(ad, data)
    rows = table(c)
    say(f'MATERIALS: {len(rows)} rows, materials {sorted({m for m, _ in rows})}')
    say('the state\'s flag 0x3E6 (battle 322 won): ' + str(bool(c.rb(FLAGS + (0x3E6 >> 3)) >> (0x3E6 & 7) & 1)))
    snap = [bytes(r.b) for r in c.regions]
    sparse, regs = dict(c.sparse), list(c.r)

    def reset():
        for r, b in zip(c.regions, snap): r.b[:] = b
        c.sparse, c.r[:] = dict(sparse), list(regs)
    reset(); flag(c, 0x3E6, False)
    draws(c, rows, a.draws, 0, {101, 102}, 'S3 chapters 1-5 (flag 0x3E6 clear)')
    reset(); flag(c, 0x3E6, True)
    say('SYNTHETIC: flag 0x3E6 set by hand (battle 322 won)')
    draws(c, rows, a.draws, 0, {286, 103}, 'S3 chapter 6 on (flag 0x3E6 set, SYNTHETIC)')
    reset(); flag(c, 0x3E6, True)
    draws(c, rows, a.draws, 1, {101, 102}, 'S1 (scen 1; flag 0x3E6 set by hand: no effect)')
    request(c, rows, reset)
    open(os.path.join(a.out, 'report.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')
    say('FAILED' if not all(checks) else 'PASS: every check')
    return 0 if all(checks) else 1


if __name__ == '__main__':
    sys.exit(main())
