"""The slowdown measurement for the places of the "Remove Slowdown" item, one command each (15 Nov 2026).

    python -I emu/slowdown_places.py PLACE[,PLACE...] [--out DIR] [--drive 6000] [--frames 600] [--modes still,spin]
    python -I emu/slowdown_places.py --list

For each place: the scene row's load state (Work/decomp_build/<disc>/scenes/states, emu/scene_states.py: the scene
entered through the debug scene select from a story state; S3's from Work/runs/scenes) is played forward --drive
V-blanks with confirm tapped (emu/slowdown_drive.py), states are kept at DRIVE/2 and DRIVE, and emu/slowdown_probe.py
runs --frames V-blanks from each in each mode (still: no input; spin: R2 then L2, the camera's rotation) and writes
OUT/<place>_<state>_<mode>.pkz, .png and the report .txt. One emulator process at a time. The reports are in
Work/analysis/slowdown_measure_2026-11-15.md. These are scene-row states autoplayed by the game's own code, not saves
from real play: say so wherever their numbers are quoted.
"""
import sys, os, subprocess, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
W = 'P:/Projects/Modding - SF3 Project/Work'
UNIFIED = W + '/images/unified131.cue'
S3DISC = 'P:/Projects/Modding - SF3 Project/SF3Sync/GS-9203_V1.001.cue'
S1, S2 = W + '/decomp_build/S1/scenes/states/sc%d_load.state', W + '/decomp_build/S2/scenes/states/sc%d_load.state'
S3 = W + '/runs/scenes/sc%d_load.state'
# name: (image, load state, what it is)
PLACES = {
    'waterfall': (UNIFIED, S2 % 14, 'S2 battle 8, X1BTL208, TAID00 Waterfall Cave, id 0x30'),
    'train': (UNIFIED, S1 % 14, 'S1 battle 9, X1BTL109, GDI5 Aboard Train, id 0x09'),
    'trainroof': (UNIFIED, S1 % 15, 'S1 battle 10, X1BTL110, GDI Train Roof, id 0x0A'),
    'docks1': (UNIFIED, S2 % 7, 'S2 battle 1, X1BTL201, SNIOKI Saraband Docks, id 0x29'),
    'docks6': (UNIFIED, S2 % 12, 'S2 battle 6, X1BTL206, HASBTL Anafect Docks, id 0x2E'),
    'seagate': (UNIFIED, S2 % 25, 'S2 battle 17, X1BTL219, HNSN00 Seagate ship, id 0x3B'),
    'seagate2': (UNIFIED, S2 % 26, 'S2 battle 18, X1BTL220, HNSN02 Seagate and Executor, id 0x3C'),
    'archipelago': (S3DISC, S3 % 12, 'S3 battle 9, X1BTL309, BTL89 Guarder Archipelago, id 0x59'),
    'frozensea': (S3DISC, S3 % 29, 'S3 battle 26, X1BTL326, REMOTE Frozen Sea, id 0x6A'),
    's3ship': (S3DISC, S3 % 4, 'S3 battle 1, X1BTL301, HNSNOP Flagship Deck, id 0x51'),
    'garzel': (UNIFIED, S1 % 20, 'S1 battle 15, X1BTL115, Garzel on a waterfall map (the far camera: emu/slowdown_far.py on the driven states, 15 Nov 2026)'),
    'titan': (UNIFIED, S1 % 33, 'S1 battle 28, X1BTL128, Z_AS The Titan of Aspia, id 0x1C (the Titan is not reached by autoplay)'),
}


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('places', nargs='?'); ap.add_argument('--list', action='store_true')
    ap.add_argument('--out', default=W + '/tmp/slowdown/places'); ap.add_argument('--drive', type=int, default=6000)
    ap.add_argument('--frames', type=int, default=600); ap.add_argument('--modes', default='still,spin')
    a = ap.parse_args()
    if a.list or not a.places:
        for k, (img, st, what) in PLACES.items(): print(f'{k:12s} {what}\n{"":12s} {os.path.basename(img)} {st}')
        return
    py = sys.executable
    for name in a.places.split(','):
        img, st, what = PLACES[name]
        d = os.path.join(a.out, name); os.makedirs(d, exist_ok=True)
        print(f'{name}: {what}', flush=True)
        subprocess.run([py, '-I', os.path.join(HERE, 'slowdown_drive.py'), img, st, d + '/a', str(a.drive), '--every', str(a.drive // 2)], check=True)
        for n in (a.drive // 2, a.drive):
            for m in a.modes.split(','):
                base = f'{d}/{name}_{n}_{m}'
                subprocess.run([py, '-I', os.path.join(HERE, 'slowdown_probe.py'), 'run', img, f'{d}/a_{n}.state', base + '.pkz',
                                '--frames', str(a.frames), '--shot', base + '.png'] + (['--spin'] if m == 'spin' else []), check=True)
                r = subprocess.run([py, '-I', os.path.join(HERE, 'slowdown_probe.py'), 'report', base + '.pkz'], capture_output=True, text=True)
                open(base + '.txt', 'w').write(r.stdout)
                print('  ', base, [l for l in r.stdout.split('\n') if l.startswith('slow frames (3')], flush=True)


if __name__ == '__main__':
    main()
