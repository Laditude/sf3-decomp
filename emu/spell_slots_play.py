"""Spell slots phase 1 (OPT_SPELL_SLOTS) in real play: the all-in-one Definitive built with the switch against the same build
without it, in Beetle, from one of the owner's real saves (5 Dec 2026, branch spell-slots-1).

    python -I emu/spell_slots_play.py side IMAGE.cue OUT --bram SAVES.bin --file NAME [--frames N] [--monkey SEED] [--battle ROW]
    python -I emu/spell_slots_play.py compare OUT_OFF OUT_ON

side: the file continued as emu/blacksmith_play.py boots it (the only file in the internal backup RAM; one_room_play's boot:
Gabriel's room, the menu's Load, the file), the field settled (npc_visit's talk / cancel taps until it idles), the random seed set to SEED_FIX
(the same value on both images: their boots take different numbers of frames), the state kept (OUT/loaded.state), then FRAMES played with
emu/lockstep.py play()'s input: --auto (characters on the battlefield given the AI flag, B for the text windows) and, with --monkey,
the same random pad input in game frames as lockstep.py --monkey (a direction held, confirm or cancel tapped: the field menu, the magic and
item menus, the status pages). --battle ROW: that scene row asked for at the state (SYNTHETIC: a scene request, as lockstep --request) so
the run plays a battle. Kept: OUT/run.pkl (the logic hashes and trajectories, lockstep.LOGIC: the character and monster records, the game
state, the event flags), the reservation's 360 bytes at the end (spell_slots.h SS_EXT_AT 0x06020B04) and screenshots.
compare: the two runs' logic as lockstep.py judges a hybrid against the original: identical, identical apart from timing (timing_lag), the
values the same but one run a few frames ahead (speed_only finds nothing), else DIFFERS. The logic at the start must be equal."""
import os, sys, struct, pickle, argparse, hashlib
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)

SS_EXT_AT, SS_EXT_BYTES = 0x06020B04, 360
SEED_FIX = b'\x12\x34\x56\x78'


def compare(a):
    import lockstep as L
    x = pickle.load(open(os.path.join(a.off, 'run.pkl'), 'rb'))
    y = pickle.load(open(os.path.join(a.on, 'run.pkl'), 'rb'))
    out = []
    out.append(f'start logic: off {x["start"][:16]} on {y["start"][:16]}: {"equal" if x["start"] == y["start"] else "DIFFERENT"}')
    la, lb = x['logic'], y['logic']
    ca, cb = L.changes(la), L.changes(lb)
    if ca == cb and la == lb: v = 'identical'
    elif ca == cb: v = 'identical states, in order (frames apart)'
    else:
        t = L.timing_lag(la, lb)
        if t: v = f'identical apart from timing (frames {t})'
        else:
            s = L.speed_only(x['traj'], y['traj'], len(ca), len(cb))
            v = ('the same values, one run ahead (speed only)' if not s else
                 f'DIFFERS: {len(s)} logic bytes, first {[(i, u[:6], w[:6]) for i, u, w in s[:4]]}')
    out.append(f'logic: off {len(ca)} states, on {len(cb)} states: {v}')
    out.append(f'scene at the end: off {x["scene"]} on {y["scene"]}')
    out.append(f'on: reservation after the load {"zeros" if not any(y["ext0"]) else y["ext0"].hex()}; at the end '
               f'{"zeros" if not any(y["ext1"]) else y["ext1"].hex()}')
    print('\n'.join(out))
    bad = x['start'] != y['start'] or v.startswith('DIFFERS')
    sys.exit(1 if bad else 0)


def main():
    ap = argparse.ArgumentParser()
    sub = ap.add_subparsers(dest='op', required=True)
    s = sub.add_parser('side'); s.add_argument('image'); s.add_argument('out')
    s.add_argument('--bram', required=True); s.add_argument('--file', required=True)
    s.add_argument('--frames', type=int, default=6000); s.add_argument('--monkey', type=int, default=None)
    s.add_argument('--battle', type=lambda v: int(v, 0), default=None); s.add_argument('--cart', default='none')
    c = sub.add_parser('compare'); c.add_argument('off'); c.add_argument('on')
    a = ap.parse_args()
    if a.op == 'side':
        os.makedirs(a.out, exist_ok=True)
        frames, a.frames = a.frames, 30000            # blacksmith_play's boot limit is a.frames: the boot gets 30,000
        a.hq = None; a.stand_ins = None; a.join = ''; a.level = ''
        side(a, frames)
    else: compare(a)


def side(a, frames):
    import blacksmith_play as B                 # its boot: one_room_play's (Gabriel's room, the menu's Load, the file)
    import lockstep as L
    r = B.BS(a)
    if not r.boot(): sys.exit(1)
    r.settle(6000)
    h = r.h
    h.write(L.RNG_SEED, SEED_FIX)
    start = b''.join(h.read(x, n) for x, n in L.LOGIC)
    blob = h.state_bytes()
    open(os.path.join(a.out, 'loaded.state'), 'wb').write(blob)
    r.shot('loaded')
    ext0 = h.read(SS_EXT_AT, SS_EXT_BYTES)
    logic, full, _, traj = L.play(h, blob, b'', b'', 0x06000000, frames, True, monkey=a.monkey, request=a.battle)
    r.shot('end')
    ext1 = h.read(SS_EXT_AT, SS_EXT_BYTES)
    gs = h.r32(0x0602A054)
    res = dict(start=hashlib.sha1(start).hexdigest(), logic=logic, traj=traj, ext0=ext0, ext1=ext1,
               scene=(h.r16(gs + 0x10), h.r16(gs + 0x12)), lines=r.lines)
    pickle.dump(res, open(os.path.join(a.out, 'run.pkl'), 'wb'))
    r.say(f'start logic {res["start"][:16]}, {len(L.changes(logic))} logic states in {frames} frames, scene at the end {res["scene"]}')
    r.say(f'reservation 0x{SS_EXT_AT:08X}+{SS_EXT_BYTES} after the load: {"zeros" if not any(ext0) else ext0.hex()}')
    r.say(f'reservation at the end: {"zeros" if not any(ext1) else ext1.hex()}')
    open(os.path.join(a.out, 'report.txt'), 'w').write('\n'.join(r.lines) + '\n')


if __name__ == '__main__':
    main()
