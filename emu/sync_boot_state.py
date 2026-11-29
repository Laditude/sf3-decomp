"""A state of the Synchronology's start on an image with the one Gabriel's room (28 Nov 2026, DECISIONS round 52 IN1-IN8): the
boot, Start, the room's wake-up lines, Begin opening the Campaign select, the Synchronology chosen, the three name
entries, the farewell and the fade into the cut's first scene (S2's 46.1), as emu/one_room_play.py plays them (--case sync);
the state is saved there for emu/sync_run.py --from STATE --done 0 (--layer-map of the same image), whose own boot expects
the Campaign select at the title and stops at the room.

    python -I emu/sync_boot_state.py IMAGE.cue OUT [--frames N]

Writes OUT/boot.state (and one_room_play's report and screenshots in OUT). Exit 0 when the checks pass."""
import os, sys, argparse
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import one_room_play as O                              # noqa: E402

made = []


class Play(O.Play):
    def __init__(self, *a, **k):
        super().__init__(*a, **k)
        made.append(self)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('cue'); ap.add_argument('out')
    ap.add_argument('--frames', type=int, default=30000)
    a = ap.parse_args()
    a.cue, a.out = os.path.abspath(a.cue), os.path.abspath(a.out)
    a.instant = False
    os.makedirs(a.out, exist_ok=True)
    O.C.OUT = a.out
    O.C.checks[:] = []
    O.C.lines[:] = []
    O.Play = Play
    ok = O.run_campaign(a, 'sync')
    p = made[0]
    p.h.save_state(os.path.join(a.out, 'boot.state'))
    print('state:', os.path.join(a.out, 'boot.state'), 'scene', p.where())
    return O.finish(a, ok and all(O.C.checks))


if __name__ == '__main__':
    sys.exit(main())
