"""Equivalence lockstep of the Base build (no switch on) against the original disc, on the user's real-play states: the
decomp's core guarantee, "the same logic and results; timing may differ" (18 Nov 2026, tools/nightly.py's lockstep step).

    python -I emu/base_lockstep.py MODULES_DIR LOG_DIR [--states 4,6,9,15,11,13,22] [--frames 6000] [--jobs 3]
                                   [--state-dir DIR] [--no-freeze] [--spread N]

MODULES_DIR: tools/decomp/build_modules.py --pack --pack-keep with no switch (the nightly's ident step: ident/modules).
Each state (the user's RetroArch saves of the original S3 disc, STATE_DIR/GS-9203_V1.001.state<N>: battles 4, 6, 9, 15,
towns 11, 13, 22) is played twice by emu/system_lockstep.py's play(): the pure original, and with every resident module's
switch-off build installed (a slot at a time, where RAM holds the original and no stack word points into it) and put in
again whenever the game loads it from the disc; 1ST stays original (system_lockstep --leave: a packed 1ST can't go in
under a running game; bootstep.py tests it from power-on) and so does the scene file (--no-scene: the scene builds are
scene_lockstep's). --auto input (B tapped, the battle's characters AI-led), the random seed written back every frame
(--freeze-rng; --no-freeze leaves it), the logic (records, game state, flags, X005's objects, the current message)
compared as system_lockstep compares it: "identical", "identical apart from timing" and "the same values apart from
speed" are the guarantee; DIFFERS is a logic difference. One log per state (LOG_DIR/state<N>.txt, system_lockstep's
line), a line each here, the last line "N states, K with different logic". Exit status 1 when any state differs or a
worker failed.
--spread N (23 Nov 2026): system_lockstep --spread N: a state that differs is played N times more by the original and
by the Base build with small delays, and counts only when no delay to either removes the difference (the user's parity
rule of 23 Nov 2026; lockstep.spread_verdict); its line then says "within the original's timing spread"."""
import os, re, sys, argparse, subprocess, concurrent.futures
from types import SimpleNamespace
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)

STATE_DIR = 'E:/RetroArch-Win64/states/Beetle Saturn'
STATES = '4,6,9,15,11,13,22'
KIND = {4: 'battle', 6: 'battle', 9: 'battle', 15: 'battle', 11: 'town', 13: 'town', 22: 'town'}


def state_path(d, n):
    return os.path.join(d, f'GS-9203_V1.001.state{n}')


def worker(a, n):
    import system_lockstep, scene_lockstep
    path = state_path(a.state_dir, n)
    scene_lockstep.states_of = lambda file, rows, which: [path]          # this one state, whatever file it is labelled
    ns = SimpleNamespace(input='hold', watch='060FA000-060FC43F,06023B04-06023B05', states='load', only_state=None,
                         modules=a.modules, leave='1ST', no_scene=True, image=None, frames=a.frames,
                         freeze_rng=not a.no_freeze, shots=False, shot_frames=None, log_dir=a.log_dir, spread=a.spread)
    system_lockstep.one(f'state{n}', ns)
    lines = open(os.path.join(a.log_dir, f'state{n}.txt'), encoding='utf-8').read().splitlines()
    print(f'state{n} ({KIND.get(n, "?")}): ' + (lines[0] if lines else 'no result'))


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('modules'); ap.add_argument('log_dir')
    ap.add_argument('--states', default=STATES); ap.add_argument('--frames', type=int, default=6000)
    ap.add_argument('--jobs', type=int, default=3); ap.add_argument('--state-dir', default=STATE_DIR)
    ap.add_argument('--no-freeze', action='store_true'); ap.add_argument('--worker', type=int)
    ap.add_argument('--spread', type=int, default=0, metavar='N', help="a state that differs: N more runs of each side "
                    "with small delays; counted only when no delay removes the difference")
    a = ap.parse_args()
    a.modules, a.log_dir = os.path.abspath(a.modules), os.path.abspath(a.log_dir)
    os.makedirs(a.log_dir, exist_ok=True)
    if a.worker is not None:
        worker(a, a.worker); return
    nums = [int(x) for x in a.states.split(',') if x.strip()]
    missing = [n for n in nums if not os.path.isfile(state_path(a.state_dir, n))]
    if missing: sys.exit(f'missing states: {missing} in {a.state_dir}')
    argv = ([a.modules, a.log_dir, '--frames', str(a.frames), '--state-dir', a.state_dir]
            + (['--no-freeze'] if a.no_freeze else []) + (['--spread', str(a.spread)] if a.spread else []))

    def sub(n):
        r = subprocess.run([sys.executable, '-I', os.path.abspath(__file__)] + argv + ['--worker', str(n)],
                           capture_output=True, text=True, errors='replace')
        out = [l for l in r.stdout.strip().splitlines() if l.startswith(f'state{n} ')]
        return out[-1] if out and r.returncode == 0 else f'state{n} FAILED: ' + (r.stderr.strip() or r.stdout.strip())[-300:]
    bad = 0
    with concurrent.futures.ThreadPoolExecutor(a.jobs) as ex:
        for line in ex.map(sub, nums):
            bad += bool(re.search(r'logic DIFFERS|FAILED', line))
            print(line, flush=True)
    print(f'{len(nums)} states, {bad} with different logic or failures')
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
