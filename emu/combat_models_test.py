"""The combat models of chosen monsters in a battle of a Definitive Standalone (S1 or S2; 23 Nov 2026, DECISIONS.md round 22:
S1/S2 characters drawn with S3's party models, tools/port/port_scenes.py party_model): which model each combat scene of
theirs draws, which clips it plays, whether the scene's VDP1 list is sound and whether the game faults.

    python -I emu/combat_models_test.py IMAGE.cue BASE.state OUT_DIR (--battle N | --in-battle) --watch 0x80[,0x54]
                                        [--expect-model 0x20DA] [--frames 60000] [--roster] [--cart none|4mb]
                                        [--clips 0x30,0x80,0x70] [--party-packs]

BASE.state: a field of the image where the game takes a scene request (banks_s1test.py base: the boot's real play to S1's
first field). The row of battle N (the image's scene table in that state) is requested there: a SYNTHETIC entry, as
emu/standalone_battle.py's. --in-battle: BASE is a battle of the game's own play (S2's new game starts in battle 201:
banks_s1test.py boot's boot_end.state), played on with no request. --party-packs: every force unit's model must be an
S3 party model (an id below 0x2000: X014's pack table, S3's X8PCnnX files), else a problem. --roster: S1's 21 characters in force 1, 12 active (banks_s1test's --roster; the records are
the new game's own). The force is AI-led (record +0x96), the auto input answers the text, and every 30 frames the
force's units get 999 HP (record +0x10 and +0x82, so the battle runs on) and attack 250 (+0x14 and +0x85, so a new
game's force clears its way to the watched monsters); SYNTHETIC. The watched monsters (record
+0x78 = an id of --watch) are steered through three phases by their own record (SYNTHETIC): their critical (+0xAA) and
counter (+0xAB) chance bonuses 0 until a scene of theirs plays clip 0x30 (their plain attack), then +0xAA 100 until one
plays 0x80 (the critical's special), then +0xAA 0 and +0xAB 100 until one plays 0x70 (their counter): the clips --clips
lists, each seen once, end the run.

Per combat scene (X014's model-load state machine 0x0609A524 leaving 0): both sides' units (X014 +0x44 of SIDE0 / SIDE1)
and models (+0x46), and once loaded the clips each side plays (0x0609D148 side 0, 0x0609D0B8 side 1, after
x014_anim_pick's fallbacks) with X013's critical and counter bytes (0x06087EA0 / A1: side 1's clip counts only in a
counter); for a scene with a watched monster a state at +120 frames, its VDP1 command list checked
(pd_combat_test.check_vdp1: sources inside VRAM, no zero size), screenshots at +60 and +240. Faults: the image's exception
handlers (crash_handlers) or the master CPU outside RAM, every 600 frames. OUT_DIR/result.txt: the verdict line; exit status 0 when every
--clips clip was seen with --expect-model (when given) and nothing faulted."""
import os, sys, struct, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import banks_s1test as T
import crash_handlers, lockstep
from pd_combat_test import vdp1_commands, check_vdp1

X014_BASE, X014_STATE = 0x06088000, 0x0609A524
SIDE0, SIDE1 = 0x06099E3C, 0x06099E40          # X014: the two sides' model records (+0x44 unit, +0x46 model)
ANIM0, ANIM1 = 0x0609D148, 0x0609D0B8          # X014: the clip each side plays (picked)
CRIT = 0x06087EA0                              # X013 (resident through a battle): the action's critical, counter bytes
SCENE_TABLE = 0x06030260
REC = lambda u: (T.CHARS if u < 0x80 else T.MONS) + 0xB0 * u


def battle_row(h, n):
    t = h.r32(SCENE_TABLE)
    for r in range(256):
        if h.r16(t + 16 * r + 4) == n: return r
    return None


def x014_head(cue):
    """the first 16 bytes of the image's X014.BIN (its export table, at 0x06088000 while X014 is loaded)"""
    sys.path.insert(0, os.path.join(HERE, '..', 'tools', 'disc'))
    import build_disc
    from iso import Iso
    iso = Iso(build_disc.parse_cue(cue)[0]['file'])
    e = next(e for e in iso.walk() if e['name'] == 'X014.BIN')
    return iso.read(e['lba'], 16)


def master_pc(h, path):
    import beetle
    h.save_state(path)
    c, _ = beetle.load(path)
    return c.pc


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('cue'); ap.add_argument('base'); ap.add_argument('out')
    ap.add_argument('--battle', type=int); ap.add_argument('--in-battle', action='store_true')
    ap.add_argument('--watch', required=True); ap.add_argument('--party-packs', action='store_true')
    ap.add_argument('--expect-model'); ap.add_argument('--frames', type=int, default=60000)
    ap.add_argument('--roster', action='store_true'); ap.add_argument('--cart', default='none', choices=sorted(T.CARTS))
    ap.add_argument('--clips', default='0x30,0x80,0x70')
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    watch = {int(x, 0) for x in a.watch.split(',')}
    want = [int(x, 0) for x in a.clips.split(',') if x]
    if (a.battle is None) == (not a.in_battle): ap.error('--battle N or --in-battle')
    expect = int(a.expect_model, 0) if a.expect_model else None
    log = open(os.path.join(a.out, 'run.txt'), 'w', encoding='utf-8', newline='\n')
    def say(t):
        print(t, flush=True); log.write(t + '\n'); log.flush()
    h = T.host(a.cue, a.cart)
    h.load_state(open(a.base, 'rb').read())
    row = None if a.in_battle else battle_row(h, a.battle)
    if row is None and not a.in_battle: sys.exit(f'battle {a.battle}: no row in the scene table')
    if a.roster:                                       # banks_s1test battle_play's --roster
        f0 = bytearray(h.read(0x06030FA0, 30))
        for i in T.ROSTER:
            sh = 4 if i & 1 else 0
            v = 1 if i < T.ACTIVE else 9
            f0[i >> 1] = (f0[i >> 1] & ~(15 << sh) & 0xFF) | (v << sh)
        h.write(0x06030FA0, bytes(f0))
    if a.in_battle:
        h.run(1); say(f'the battle of {os.path.basename(a.base)} played on (the game\'s own entry)')
    else:
        T.request(h, row); h.buttons = set(); h.run(3)
        if not T.taken(h): sys.exit(f'the request for row {row} was not taken')
        say(f'battle {a.battle} (row {row}) requested from {os.path.basename(a.base)}: SYNTHETIC entry'
            + (', S1\'s roster in force 1 (SYNTHETIC)' if a.roster else ''))
    handlers = list(T.CRASH) + crash_handlers.handler_ranges(h.read)
    head = x014_head(a.cue)                            # X014 in memory: its file's first bytes (the base is a field)
    phase, seen, scenes, problems, fault = 0, {}, [], [], None
    in_c, idle, start, cur = False, 0, None, None
    for f in range(a.frames):
        h.buttons = lockstep.auto_buttons(h, f)
        if f % 30 == 0:
            for cid in range(60):                      # the force: AI-led, HP kept up
                r = REC(cid)
                if h.read(r + 0x99, 1)[0] and h.read(r + 0x97, 1)[0] == 0 and h.r16(r + 0x82):
                    h.write(r + 0x96, b'\x01')
                    h.write(r + 0x10, struct.pack('>H', 999)); h.write(r + 0x82, struct.pack('>H', 999))
                    h.write(r + 0x14, bytes([250])); h.write(r + 0x85, bytes([250]))
            for u in range(0x80, 0xBC):                # the watched monsters' phase
                r = REC(u)
                if h.read(r + 0x99, 1)[0] and h.read(r + 0x78, 1)[0] in watch:
                    h.write(r + 0xAA, bytes([100 if phase == 1 else 0]))
                    h.write(r + 0xAB, bytes([100 if phase == 2 else 0]))
        h.run(1)
        x014 = h.read(X014_BASE, 16) == head
        st = h.r32(X014_STATE) if x014 else None
        c = st is not None and st != 0 and st < 0x01000000 and not st & 0xFFFF
        idle = 0 if c else idle + 1
        if in_c and not c and idle < 60: c = True
        if c and not in_c:
            start = f; cur = dict(frame=f, units=None, models=None, clips=None, watched=False)
            scenes.append(cur)
        if c and cur is not None and f - start == 60:  # loaded: units, models, clips
            m0, m1 = h.r32(SIDE0), h.r32(SIDE1)
            units = tuple(h.r16(m + 0x44) if m else 0xFFFF for m in (m0, m1))
            models = tuple(h.r16(m + 0x46) if m else 0xFFFF for m in (m0, m1))
            clips = (h.r16(ANIM0), h.r16(ANIM1))
            crit, counter = h.read(CRIT, 2)
            ids = tuple(h.read(REC(u) + 0x78, 1)[0] if 0x80 <= u < 0xBC else None for u in units)
            cur.update(units=units, models=models, clips=clips, ids=ids, watched=any(i in watch for i in ids if i is not None))
            say(f'frame {f}: combat scene {len(scenes)}: units {units[0]:#x} / {units[1]:#x} (monster ids '
                f'{ids[0] if ids[0] is None else hex(ids[0])} / {ids[1] if ids[1] is None else hex(ids[1])}), models '
                f'{models[0]:#x} / {models[1]:#x}, clips {clips[0]:#x} / {clips[1]:#x}, critical {crit}, counter {counter}'
                + (' [watched]' if cur['watched'] else ''))
            if a.party_packs:
                for s_, u_ in enumerate(units):
                    if u_ < 0x80 and models[s_] > 0x1FFF:
                        problems.append(f'scene {len(scenes)}: force unit {u_:#x} drawn with model {models[s_]:#x}')
            if cur['watched']:
                for s_, i_ in enumerate(ids):
                    if i_ not in watch: continue
                    if expect is not None and models[s_] != expect:
                        problems.append(f'scene {len(scenes)}: model {models[s_]:#x}, not {expect:#x}')
                    if s_ == 0 or counter:            # side 1 acts only when it counters
                        if clips[s_] not in seen: seen[clips[s_]] = len(scenes)
                if phase == 0 and 0x30 in seen: phase = 1
                if phase == 1 and 0x80 in seen: phase = 2
        if cur is not None and cur.get('watched') and f - start in (60, 240):
            h.screenshot(os.path.join(a.out, f'scene{len(scenes)}_{f - start}.png'))
        if cur is not None and cur.get('watched') and f - start == 120:
            p = os.path.join(a.out, f'scene{len(scenes)}_120.state')
            h.save_state(p)
            n, tex, pr = check_vdp1(vdp1_commands(p))
            cur['vdp1'] = (n, tex, len(pr))
            say(f'  +120: VDP1 {n} commands, {tex} textured, {len(pr)} problems')
            problems += [f'scene {len(scenes)}: {x}' for x in pr[:5]]
        in_c = c
        if f % 600 == 599:                             # (a state save each time: not every frame)
            pc = master_pc(h, os.path.join(a.out, '_pc.state'))
            if any(lo <= pc <= hi for lo, hi in handlers) or not (0x06000000 <= pc < 0x06100000 or 0x02000000 <= pc < 0x02800000):
                fault = (f, pc); break
        if want and all(k in seen for k in want) and not c and idle > 120: break
    h.screenshot(os.path.join(a.out, 'end.png')); h.save_state(os.path.join(a.out, 'end.state'))
    # (23 Nov 2026) a watched scene must have had its VDP1 check (the first runs took it while X014's load state machine
    # was busy only: a quick load skipped it)
    problems += [f'scene {k + 1}: no VDP1 check' for k, s in enumerate(scenes) if s.get('watched') and 'vdp1' not in s]
    ok = not fault and all(k in seen for k in want) and not problems
    line = (f'{"PASS" if ok else "FAIL"} ' + (f'battle {a.battle} (SYNTHETIC entry and phases)' if not a.in_battle else
                                               'the battle of the base state (SYNTHETIC phases)')
            + f': {len(scenes)} combat scenes, '
            f'{sum(1 for s in scenes if s.get("watched"))} with {a.watch}; clips seen '
            + ', '.join(f'{k:#x} (scene {v})' for k, v in sorted(seen.items()))
            + (f'; not seen {[hex(k) for k in want if k not in seen]}' if any(k not in seen for k in want) else '')
            + (f'; FAULT at frame {fault[0]} pc {fault[1]:08X}' if fault else f'; {f + 1} frames, no fault')
            + (f'; problems {problems[:6]}' if problems else ''))
    say(line)
    open(os.path.join(a.out, 'result.txt'), 'w', encoding='utf-8', newline='\n').write(line + '\n')
    h.close()
    sys.exit(0 if ok else 1)


if __name__ == '__main__':
    main()
