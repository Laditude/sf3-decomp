"""Writes decomp/include/reserve_limits.h: the deployment limits OPT_RESERVES_ALWAYS keeps the active force to (Reserves always
accessible; the user, 26 Nov 2026, round 41: "keeping the active force size to the deployment limit of the next battle").

    python -I tools/decomp/gen_reserve_limits.py [--check]     (--check: exit 1 when the header differs from what would be written)

A battle's limit for a force is the count of its placement table's "force member" slots (id -1) whose x is not -1 (the slots
x012_deploy_members fills; the padding slots with x -1 take nobody), table g for force group g (S1 1, S2 2, S3 3: tables 1-3 are
Synbios's, Medion's and Julian's force). From Work/data/<S>/battle_units.csv and scenes.csv (tools/data, from the player's
discs: game data, never in the repository; only these counts are written).

Per bank (0 S3, 1 S1, 2 S2; the PD's battles all take 12, so it has none): the scenario's battles from its first battle id
upwards while the force's own table takes fewer than 12 (S1 battles 1-11, S2 0x29-0x35, S3 0x51-0x58). After them every story
battle of the scenario takes 12 on that table. The story fights these in id order: the battle-won flags (0x380 + id) of every
real-play save of the user's (Work/saves, Work/incoming/saves_2026-11-02: S1 76, S2 138, S3 83 files) are a prefix of each run
(emu/reserves_test.py saves). So the engine takes the first battle of the run whose won flag is clear as the next battle, and
12 when every one is won (or the controlled force is not the scenario's own group). The limits are 4 bits each, eight to a
32-bit word (the hybrid linker has no data sections: X002 holds them as literals of the function that reads them)."""
import os, sys, csv, argparse

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.normpath(os.path.join(HERE, '..', '..'))
OUT = os.path.join(REPO, 'decomp', 'include', 'reserve_limits.h')
sys.path.insert(0, os.path.join(REPO, 'emu'))
from paths import WORK                                                     # noqa: E402

BANKS = [(0, 'S3', 3), (1, 'S1', 1), (2, 'S2', 2)]                         # (bank, scenario, the force's table)


def limits(scen, group):
    """{battle id: usable force slots of table GROUP} for the scenario's battles (scenes.csv rows with a battle id)"""
    d = os.path.join(WORK, 'data', scen)
    files = {}
    for r in csv.DictReader(open(os.path.join(d, 'scenes.csv'), encoding='utf-8')):
        b = int(r['battle'], 16)
        if r['x1_name'].startswith('X1BTL') and b:
            files.setdefault(b, r['x1_name'])
    cnt = {}
    for r in csv.DictReader(open(os.path.join(d, 'battle_units.csv'), encoding='utf-8')):
        if r['unit_name'] == 'force member' and int(r['table']) == group and r['x'] not in ('-1', '65535', '0xFFFF'):
            cnt[r['file']] = cnt.get(r['file'], 0) + 1
    return {b: cnt.get(f, 0) for b, f in files.items()}


def run(scen, group):
    """(first id, [limits]) of the scenario's opening run of battles below 12"""
    lim = limits(scen, group)
    first = min(b for b in lim if b < 0x79 or scen != 'S1')
    out = []
    b = first
    while b in lim and lim[b] < 12:
        out.append(lim[b]); b += 1
    return first, out


def header():
    lines = ['/* reserve_limits.h: written by tools/decomp/gen_reserve_limits.py (do not edit). The deployment limits of each',
             ' * scenario\'s opening run of battles whose force table takes fewer than 12 members (OPT_RESERVES_ALWAYS, X002',
             ' * x002_force_fit_export): RL_FIRST_b the run\'s first battle id, RL_GROUP_b the force group (its table), RL_N_b the',
             ' * battles, RL_W0_b / RL_W1_b their limits 4 bits each, the first battle in the low bits of W0. Bank b: 0 S3, 1 S1,',
             ' * 2 S2 (the PD and other banks: none, 12). */',
             '#ifndef RESERVE_LIMITS_H', '#define RESERVE_LIMITS_H']
    for bank, scen, group in BANKS:
        first, lim = run(scen, group)
        assert len(lim) <= 16 and all(0 < v < 16 for v in lim), (scen, lim)
        w = [0, 0]
        for i, v in enumerate(lim):
            w[i // 8] |= v << (4 * (i % 8))
        lines.append(f'/* {scen}: battles {first:#04x}-{first + len(lim) - 1:#04x}: {", ".join(map(str, lim))} */')
        lines += [f'#define RL_FIRST_{bank} {first:#04x}', f'#define RL_GROUP_{bank} {group}', f'#define RL_N_{bank} {len(lim)}',
                  f'#define RL_W0_{bank} 0x{w[0]:08X}u', f'#define RL_W1_{bank} 0x{w[1]:08X}u']
    lines.append('#endif')
    return '\n'.join(lines) + '\n'


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--check', action='store_true')
    a = ap.parse_args()
    text = header()
    if a.check:
        old = open(OUT, encoding='utf-8').read() if os.path.exists(OUT) else ''
        print('reserve_limits.h: ' + ('the same' if old == text else 'DIFFERS'))
        sys.exit(0 if old == text else 1)
    open(OUT, 'w', encoding='utf-8', newline='\n').write(text)
    print(text)


if __name__ == '__main__':
    main()
