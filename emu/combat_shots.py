"""Screenshots of the combat scenes of a battle, from a state saved in it (smoke_run.py --states): the player's
units get the AI flag every 30 frames and confirm is tapped every 40, so the battle plays itself. A combat scene
is on while X013's first bytes (0x06080000) hold combat data instead of the module's code (ENGINE_NOTES "During
a combat scene"); during one, a screenshot every EVERY frames, named by the scene's number, the attacker
(0x06087E84) and the frame.

    python -I combat_shots.py IMAGE.cue STATE OUT_DIR [--frames 20000] [--every 20] [--unit N] [--scenes 6]

--unit N: only scenes where record N attacks or is attacked (0x06087E98, the target); --scenes: stop after
that many of them.
"""
import os, sys, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(HERE, '..', 'tools', 'randomizer'))
from libretro_host import Host
from smoke_run import track1, RECORDS, BATTLE

ATTACKER, TARGET, X013 = 0x06087E84, 0x06087E98, 0x06080000


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('cue'); ap.add_argument('state'); ap.add_argument('out')
    ap.add_argument('--frames', type=int, default=20000); ap.add_argument('--every', type=int, default=20)
    ap.add_argument('--unit', type=int); ap.add_argument('--scenes', type=int, default=6)
    a = ap.parse_args()
    import s3_swap
    disc = s3_swap.Disc(track1(a.cue))
    tag = next(t for t, f in BATTLE.items() if f in disc.files)
    code = disc.read('X013.BIN')[:16]
    os.makedirs(a.out, exist_ok=True)
    h = Host(saves=os.path.join(a.out, 'bram')); h.load_game(a.cue); h.load_state(a.state)
    log = open(os.path.join(a.out, 'combat.log'), 'w', encoding='utf-8')
    inside, scenes, kept = False, 0, 0
    for f in range(a.frames):
        h.buttons = {0} if f % 40 in range(20, 24) else set()
        if f % 30 == 0:
            for c in range(60):
                r = RECORDS[tag] + 0xB0 * c
                if h.read(r + 0x99, 1)[0] and h.read(r + 0x97, 1)[0] == 0 and h.r16(r + 0x82): h.write(r + 0x96, b'\x01')
        h.run(1)
        now = h.read(X013, 16) != code
        if now and not inside:
            scenes += 1
            att, tgt = h.r32(ATTACKER), h.r32(TARGET)              # u32 unit ids (0x80+ monsters)
            want = a.unit is None or a.unit in (att, tgt)
            kept += want
            log.write(f'frame {f}: combat scene {scenes}, attacker {att}, target {tgt}{"" if want else " (skipped)"}\n'); log.flush()
        inside = now
        if inside and want and f % a.every == 0:
            h.screenshot(os.path.join(a.out, f'c{scenes:02d}_a{att}_t{tgt}_f{f:06d}.png'))
        if not inside and kept >= a.scenes: break
    log.write(f'# {f + 1} frames, {scenes} combat scenes, {kept} kept\n'); log.close()
    print(open(os.path.join(a.out, 'combat.log'), encoding='utf-8').read())


if __name__ == '__main__':
    main()
