"""skn1 probe (7 Dec 2026): the Skill Tree's battle without the cartridge ends in an ADDRESS ERROR (the game's CPU exception handler,
vector 9 = 0x06014200, loops at 0x06014224). This replays emu/skill_play.py's battle (the same inputs: --cart none, the AI flag and the
EXP aid) and saves a state every --step frames, keeping the last --keep ones, until the master SH-2's PC is in the handler (or
--battle frames pass); the last --keep states stay for reading the stack and registers (emu/beetle.py).

    python -I emu/skn1_probe.py IMAGE.cue OUT [--battle 9000] [--step 5] [--keep 4] [--aids exp,ai]

--aids names the SYNTHETIC aids kept (default both, as skill_play); 'ai' alone or 'exp' alone, or '' for neither."""
import os, sys, argparse, hashlib
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'tools'))
import options_play as O
import cart_play as CP
import skill_play as SP
import beetle

HANDLER = (0x06014200, 0x06014230)


def pc_of(path):
    s = beetle.sections(path)
    import struct
    return struct.unpack('<I', s['SH2-M']['PC'][:4])[0]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('image'); ap.add_argument('out')
    ap.add_argument('--battle', type=int, default=9000)
    ap.add_argument('--step', type=int, default=5)
    ap.add_argument('--keep', type=int, default=4)
    ap.add_argument('--aids', default='exp,ai')
    ap.add_argument('--frames', type=int, default=30000)
    a = ap.parse_args()
    a.image, a.out = os.path.abspath(a.image), os.path.abspath(a.out)
    os.makedirs(a.out, exist_ok=True)
    aids = set(a.aids.split(','))
    battle = CP.owner_file(CP.BATTLE)
    r = O.Run(a.image, [], a.out, 'p', CP.memory(battle))
    if CP.load(r, a, 'battle', battle) is None:
        return CP.finish(a)
    r.run(300)
    h = r.h
    lv0, cl0 = SP.levels(h)
    force = SP.force_members(h)
    kept, last, combats = [], None, 0
    for f in range(a.battle):
        if f % 30 == 0:
            if 'ai' in aids: CP.ai_force(h)
            if 'exp' in aids:
                for c in force: h.write(CP.CHARS + 0xB0 * c + 0x95, bytes([99]))
        r.run(1, ('B',) if f % 20 in range(10, 13) else ())
        if f % 10 == 0:
            hsh = hashlib.sha1(h.read(CP.SCRIPT, 64)).hexdigest()
            if last is not None and hsh != last and any(h.read(CP.SCRIPT, 64)): combats += 1
            last = hsh
        if f % a.step == 0:
            p = os.path.join(a.out, f'f{f:05d}.state')
            h.save_state(p)
            kept.append(p)
            pc = pc_of(p)
            if HANDLER[0] <= pc < HANDLER[1]:
                O.say(f'frame {f}: the master SH-2 is in the exception handler (PC {pc:#x}); where {r.where()}, combats {combats}')
                break
            while len(kept) > a.keep:
                os.remove(kept.pop(0))
        if f % 1000 == 0: O.say(f'frame {f}: where {r.where()}, combats {combats}')
    else:
        O.say(f'no exception in {a.battle} frames; where {r.where()}, combats {combats}')
    O.say('kept: ' + ', '.join(os.path.basename(p) for p in kept))
    open(os.path.join(a.out, 'report.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(O.lines) + '\n')
    return 0


if __name__ == '__main__':
    sys.exit(main())
