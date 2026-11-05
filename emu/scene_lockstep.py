"""Whole scenes played in lockstep (emu/lockstep.py), original against the hybrid tools/decomp/scenes.py built: each
file in every load state of its rows (sc<N>_load.state from the debug scene select, sc<N>_s<min>_load and
sc<N>_complete_load with the user's saves applied: emu/scene_states.py, emu/story_states.py), confirm tapped and
battles played by the AI (--auto), the records, game state, flags, X005's object pool and the current message
compared frame by frame.

    python -I emu/scene_lockstep.py [FILE...] [--disc S1|S2|PD [--image IMAGE]] [--jobs 3] [--frames 3000]
                                    [--states load|all] [--freeze-rng] [--visit]

FILE: X1*.BIN names (default: every file with a built hybrid). One log per file in
Work/decomp_build/S3/scenes/lockstep/<FILE>.txt, a summary line per file here. The function tests (scene_test.py)
call each function on its own; this plays the scene: the functions as the game calls them, in order, with the state
they really see (4 Nov 2026: most scene functions had only grid tests).
--disc S1|S2|PD (or SCENES_DISC): that disc's ported scene files in the unified image (IMAGE.cue, default
Work/images/unified131): originals, hybrids, rows and states as scene_test.py --disc takes them (the load states of
emu/scene_states.py --disc, sc<N>_load and with --states all the story ones sc<N>_st<NNN>_load), logs in the build's
lockstep/.
--visit: lockstep.py --visit: in field rooms every talk target (people, shopkeepers, priests, examined cells) talked
to in turn (emu/npc_visit.py), the menus backed out of; logs in lockstep_visit/ (5 Nov 2026).
"""
import os, re, sys, glob, argparse, subprocess, concurrent.futures
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(HERE, '..', 'tools', 'text'))
from paths import WORK
import scene_states, x5lib

BUILD = os.environ.get('SCENES_OUT') or os.path.join(WORK, 'decomp_build', 'S3', 'scenes')
STATES = os.path.join(WORK, 'runs', 'scenes')
ORIGINALS = os.path.join(WORK, 'S3', 'scenes')
CUE = None                                           # S3's disc (x5lib.DISCS), or the unified image with --disc
WATCH = '060FA000-060FC43F,06023B04-06023B05'        # X005's 80 objects (0x74 bytes), the current message id


def states_of(file, rows, which):
    out = []
    for n in sorted(k for k, f in rows.items() if f == file):
        pat = rf'sc{n}(_\w+?)?_load\.state' if which == 'all' else rf'sc{n}_load\.state'
        out += sorted(os.path.join(STATES, x) for x in os.listdir(STATES) if re.fullmatch(pat, x))
    return out


def run(file, rows, a):
    sts = states_of(file, rows, a.states)
    if not sts: return file, 'no state (no scene row loads this file)'
    cue = CUE or os.path.splitext(x5lib.DISCS['S3'])[0] + '.cue'
    cmd = [sys.executable, '-I', os.path.join(HERE, 'lockstep.py'), cue, os.path.join(ORIGINALS, file),
           os.path.join(BUILD, file), '0605E000', *sts, '--frames', str(a.frames), '--auto', '--watch', WATCH]
    if a.freeze_rng: cmd.append('--freeze-rng')
    if a.visit: cmd.append('--visit')
    r = subprocess.run(cmd, capture_output=True, text=True)
    out = r.stdout + r.stderr
    logs = os.path.join(BUILD, 'lockstep_visit' if a.visit else 'lockstep')
    os.makedirs(logs, exist_ok=True)
    open(os.path.join(logs, file + '.txt'), 'w', encoding='utf-8', newline='\n').write(out)
    last = [l for l in out.splitlines() if re.match(r'\d+ states, \d+ with different logic', l)]
    worst = [l.split(':')[0] for l in out.splitlines() if 'DIFFERS' in l]
    return file, (last[-1] if last else 'FAILED: ' + (out.strip().splitlines() or ['?'])[-1]) + (
        f' ({", ".join(worst)})' if worst else '')


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('files', nargs='*'); ap.add_argument('--jobs', type=int, default=3)
    ap.add_argument('--frames', type=int, default=3000); ap.add_argument('--states', default='all', choices=['load', 'all'])
    ap.add_argument('--freeze-rng', action='store_true', help="1ST's random seed held (lockstep.py): battles where the C's "
                    "other timing draws random numbers on other frames")
    ap.add_argument('--disc', default=os.environ.get('SCENES_DISC') or 'S3',
                    help='S3 (default), or S1, S2, PD: the scene files the unified build ports (scenes.py --disc)')
    ap.add_argument('--image', help='--disc: the unified image (IMAGE.cue; default Work/images/unified131)')
    ap.add_argument('--visit', action='store_true', help='lockstep.py --visit: every talk target of a field room '
                    'talked to in turn (emu/npc_visit.py); logs in lockstep_visit/')
    a = ap.parse_args()
    global BUILD, STATES, ORIGINALS, CUE
    if a.disc.upper() != 'S3':
        s = scene_states.disc_setup(a.disc, a.image)
        rows, BUILD, STATES, ORIGINALS, CUE = s['rows'], s['build'], s['states'], s['originals'], s['cue']
    else: rows = scene_states.scene_files()
    files = [f if f.endswith('.BIN') else f + '.BIN' for f in a.files] or sorted(
        f[:-2] + '.BIN' for f in os.listdir(os.path.join(BUILD, 'src')) if f.endswith('.c'))
    bad = 0
    with concurrent.futures.ThreadPoolExecutor(a.jobs) as ex:
        for file, line in ex.map(lambda f: run(f, rows, a), files):
            bad += not re.match(r'\d+ states, 0 with', line) and not line.startswith('no state')
            print(f'{file:14s} {line}', flush=True)
    print(f'{len(files)} files, {bad} with different logic or failures')
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
