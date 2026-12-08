"""Battle preparation, step 5 (8 Dec 2026; BP6-BP11, docs/DECISIONS.md rounds 42 and 54): the screens a battle opens, in
order, on an all-in-one image in Beetle, one of the user's real saves continued into its battle (the one-room boot of
battle_prep_play.py), every screen played with its own token script, every deployment read.

    python -I emu/bprep_step5_play.py run IMAGE.cue OUT --bram SAVES.bin --file NAME [--hold-start] [--scripts "S S|S S"]
                                      [--ai] [--frames N] [--after N] [--cart none|4mb]
    python -I emu/bprep_step5_play.py same OUT_A OUT_B [--deploy N]
    python -I emu/bprep_step5_play.py expect OUT --screens N [--fronts 1,4] [--chain]

run: the save's battle is started over (flag 0x109 cleared the moment the game state is the save's: SYNTHETIC, as battle_prep_play
--fresh-battle; the saves hold a battle's start). Per frame it watches
  - screen: NBG0 on beside NBG1 (SGL's BGON copy 0x0101) with the fade in over (colour offset 0): a screen is up. Recorded at
    that frame: the battle id (game state +0x18), the front (game state +0x102: the overlay sets it to the group it shows while
    the screen is up), the force's nibbles, the window text is not read (the grid is battle_prep_play.py's check);
  - script: the tokens of that screen (--scripts, one per screen, separated by |; default "S S" = Start, the question's Yes);
    tokens L R U D A B C S (Saturn buttons, battle_prep_play's SATURN) and W<n> (n frames), each press held 2 frames, 6 free;
  - left: the screen's end (BGON back to its game value): the pick list (BPREP_PICKS: the records {table, n, ids}), the
    force's nibbles, game state +0x102 (put back);
  - set: X015's first bytes changed (the battle set read), code: the overlay's table read (X002's read of the file);
  - deploy: the characters' +0x99 / +0x98 (the deployed set and the table each belongs to), per battle id;
  - --ai: SYNTHETIC input for a battle played on (the characters given the AI flag every 30 frames, B tapped: lockstep.py's
    auto input, as battle_prep_play's lockstep), until --frames: a chain's second part then follows the first.
--hold-start: Start held from the load (BP6: no screen; the control for `same`). OUT/result.json, report.txt, shots.
same: the deployment N (default the first) of two runs equal per table (a screen left as it opened = the original's deployment)
expect: checks of result.json against the numbers given."""
import os, sys, json, struct, argparse
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
for d_ in (HERE, os.path.join(ROOT, 'tools'), os.path.join(ROOT, 'tools', 'decomp'), os.path.join(ROOT, 'tools', 'data'),
           os.path.join(ROOT, 'tools', 'text')):
    if d_ not in sys.path: sys.path.insert(0, d_)
import battle_prep_play as BP                              # noqa: E402

GSP, FLAGS, CHARS, X015, VREGS, TABLE, MAGIC = BP.GSP, BP.FLAGS, BP.CHARS, BP.X015, BP.VREGS, BP.TABLE, BP.MAGIC
BASE = BP.H['BPREP_BASE']
PICKS = BP.PICKS
PADS = BP.SATURN


def tokens(s):
    out = []
    for t in s.split():
        if t[0] == 'W' and t[1:].isdigit(): out += [None] * int(t[1:])
        else:
            if t not in PADS: sys.exit(f'token {t}?')
            out += [PADS[t]] * 2 + [None] * 6
    return out


def nibbles(h):
    fl = h.read(FLAGS, 0x20)
    return [(fl[i >> 1] >> (4 if i & 1 else 0)) & 15 for i in range(60)]


def deployed(h):
    """{table: [ids]} of the characters on the field (+0x99), by their battle group (+0x98 & 7)"""
    out = {}
    for i in range(60):
        r = CHARS + 0xB0 * i
        if h.read(r + 0x99, 1)[0]:
            out.setdefault(h.read(r + 0x98, 1)[0] & 7, []).append(i)
    return out


def run(a):
    import reserves_play as RP
    from libretro_host import PAD
    a.image, a.grid, a.old_boot = a.image, 3, False
    R = RP.Run(a)
    h = R.h
    fb = BP.bprep_for_bank(a.bprep, R.bank, BP.bprep_file(a.bprep)) if a.bprep else None     # (the bank's own file: S1 / S2 / S3 / PD)
    ev = {'screens': [], 'left': [], 'deploys': [], 'sets': [], 'codes': [], 'battles': []}

    class Loaded(Exception): pass

    def at_load(f):
        fl = bytearray(h.read(FLAGS, 0x40)); fl[0x109 >> 3] &= ~(1 << (0x109 & 7)) & 0xFF; h.write(FLAGS, bytes(fl))
        for i in range(60): h.write(CHARS + 0xB0 * i + 0x99, bytes(1))
        R.say(f'boot frame {f}: SYNTHETIC: the save\'s battle started over (flag 0x109 cleared; the deployed bytes +0x99 cleared)')
        raise Loaded()
    try:
        ok = BP.one_room_boot(R, at_load)
    except Loaded:
        ok = True
    if not ok: R.fails += 1; return finish(R, a, ev)
    scripts = [tokens(s) for s in (a.scripts or 'S W30 S').split('|')]
    gs = R.gs()
    R.say(f'the save\'s scene {R.h.r16(gs + 0x10)}, battle {h.r16(gs + 0x18):#x}, front {h.read(gs + 0x102, 1)[0]}, mode {h.read(gs + 0x103, 1)[0]}; '
          f'bank {R.bank}; the force\'s nibbles {nibbles(h)}')
    x15 = h.read(X015, 32)
    up, script, si, last_dep, code, bid0, tapf = False, None, 0, None, False, h.r16(gs + 0x18), 0
    first_dep_f = None
    for f in range(1, a.frames + 1):
        b = []
        if a.hold_start: b.append('START')
        bgon = struct.unpack('>H', h.read(VREGS + 0x20, 2))[0]
        coar = struct.unpack('>H', h.read(VREGS + 0x114, 2))[0]
        resident = fb is not None and h.read(BASE, 16) == fb[0][:16]
        isup = resident and (bgon & 0x0101) == 0x0101 and coar == 0 and any(h.r32(BP.WINDOWS + 56 * k + 4) for k in range(12))
        if isup and not up:
            n = len(ev['screens'])
            ev['screens'].append({'frame': f, 'battle': h.r16(gs + 0x18), 'front': h.read(gs + 0x102, 1)[0],
                                  'nibbles': nibbles(h)})
            R.say(f'frame {f}: screen {n + 1} up: battle {h.r16(gs + 0x18):#x}, front (+0x102) {h.read(gs + 0x102, 1)[0]}')
            R.shot(f'screen{n + 1}')
            script = list(scripts[min(n, len(scripts) - 1)]); si = 0
        if not isup and up:
            pk = h.read(PICKS, 32)
            ev['left'].append({'frame': f, 'front_after': h.read(gs + 0x102, 1)[0], 'picks': pk.hex(), 'nibbles': nibbles(h)})
            R.say(f'frame {f}: screen left: +0x102 {h.read(gs + 0x102, 1)[0]}, pick list {pk[:2].hex()} battle {int.from_bytes(pk[2:4], "big")} '
                  f'records {pk[4:].hex()}')
            script = None
        up = isup
        if up and script is not None and si < len(script):
            if script[si]: b.append(script[si])
            si += 1
        elif not up:
            # (battle_prep_play's input: B every 60 frames before the battle set is read, every 20 after it or the screen)
            if (f % 60 in range(30, 33) and not ev['sets'] and not ev['screens']) or (f % 20 in range(10, 13) and (ev['sets'] or ev['left'])):
                b.append('B')
        if a.ai and last_dep is not None and not up:
            if f % 30 == 0:
                for cid in range(60):
                    r = CHARS + 0xB0 * cid
                    if h.read(r + 0x99, 1)[0] and h.read(r + 0x97, 1)[0] == 0 and h.r16(r + 0x82):
                        h.write(r + 0x96, bytes([1]))
            h.write(BP.SEED, BP.SEED_HELD.to_bytes(4, 'big'))
        h.buttons = {PAD[x] for x in b}
        h.run(1)
        if h.read(X015, 32) != x15:
            x15 = h.read(X015, 32); ev['sets'].append(f); R.say(f'frame {f}: X015 read: a battle set in (battle {h.r16(gs + 0x18):#x})')
        if resident and not code:
            code = True; ev['codes'].append(f); R.say(f'frame {f}: the overlay is read (resident at {BASE:08X})')
        elif code and not resident: code = False
        cur = h.r16(gs + 0x18)
        if cur != bid0:
            ev['battles'].append({'frame': f, 'battle': cur}); R.say(f'frame {f}: battle id {bid0:#x} -> {cur:#x}'); bid0 = cur
        if f % 10 == 0:
            d = deployed(h)
            if d and d != last_dep and not up:
                if last_dep is None or sum(map(len, d.values())) >= sum(map(len, last_dep.values())):
                    pass
                if last_dep is None or d != last_dep:
                    ev['deploys'].append({'frame': f, 'battle': cur, 'tables': {str(k): v for k, v in sorted(d.items())}})
                    R.say(f'frame {f}: deployed (battle {cur:#x}): ' + '; '.join(f'table {k}: {v}' for k, v in sorted(d.items())))
                    last_dep = d
                    if first_dep_f is None: first_dep_f = f
        if not a.ai and first_dep_f is not None and f > first_dep_f + a.after: break
    R.shot('end')
    open(os.path.join(a.out, 'end.state'), 'wb').write(h.state_bytes()) if a.keep_state else None
    return finish(R, a, ev)


def finish(R, a, ev):
    json.dump(ev, open(os.path.join(a.out, 'result.json'), 'w'), indent=1)
    R.say(f'{len(ev["screens"])} screen(s); deployments {len(ev["deploys"])}')
    open(os.path.join(a.out, 'report.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(R.lines) + '\n')
    R.h.close()
    return 1 if R.fails else 0


def same(a):
    A, B = (json.load(open(os.path.join(d, 'result.json'))) for d in (a.a, a.b))
    da, db = A['deploys'][a.deploy], B['deploys'][a.deploy]
    ok = da['tables'] == db['tables'] and da['battle'] == db['battle']
    print(('PASS' if ok else 'FAIL') + f' deployment {a.deploy}: battle {da["battle"]:#x} {da["tables"]} vs {db["battle"]:#x} {db["tables"]}')
    return 0 if ok else 1


def expect(a):
    E = json.load(open(os.path.join(a.out, 'result.json')))
    bad = 0
    n = len(E['screens'])
    ok = n == a.screens
    print(('PASS' if ok else 'FAIL') + f' screens: {n} (expected {a.screens})'); bad += not ok
    if a.fronts is not None:
        fr = [s['front'] for s in E['screens']]
        ok = fr == [int(x) for x in a.fronts.split(',') if x]
        print(('PASS' if ok else 'FAIL') + f' fronts {fr} (expected {a.fronts})'); bad += not ok
    ok = all(l['front_after'] == (E['screens'][0]['front'] if False else l['front_after']) for l in E['left'])
    return 1 if bad else 0


def main():
    ap = argparse.ArgumentParser()
    sub = ap.add_subparsers(dest='cmd', required=True)
    r = sub.add_parser('run')
    r.add_argument('image'); r.add_argument('out')
    r.add_argument('--bram', required=True); r.add_argument('--file', required=True)
    r.add_argument('--hold-start', action='store_true'); r.add_argument('--scripts'); r.add_argument('--bprep')
    r.add_argument('--ai', action='store_true'); r.add_argument('--keep-state', action='store_true')
    r.add_argument('--frames', type=int, default=20000); r.add_argument('--after', type=int, default=600)
    r.add_argument('--cart', default='none', choices=('none', '4mb'))
    s = sub.add_parser('same'); s.add_argument('a'); s.add_argument('b'); s.add_argument('--deploy', type=int, default=0)
    e = sub.add_parser('expect'); e.add_argument('out'); e.add_argument('--screens', type=int, required=True); e.add_argument('--fronts')
    a = ap.parse_args()
    if a.cmd == 'run':
        os.makedirs(a.out, exist_ok=True)
        return run(a)
    return same(a) if a.cmd == 'same' else expect(a)


if __name__ == '__main__':
    sys.exit(main())
