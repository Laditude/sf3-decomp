"""One Continue for every scenario's saves in the all-in-one Definitive (docs/SAVE_FORMAT.md 11.2; built with
SAVE_UNIFIED: tools/builder/build.py definitive --enable unified-save), in real play.

The internal backup RAM is made before the boot (SYNTHETIC, labelled so in the output): the user's real S1 COMPLETE save
SFORCE31_01 and S2 save SFORCE32_01 (Work/saves; 224 + 281 blocks, two unified saves would not fit together) and
SF3GLOBAL (emu/save_stages_play.py's). The boot: the title, Start, the one Gabriel's room (28 Nov 2026: wake-up lines, the
Begin / Load / Erase / Copy menu), Load (the cursor on Begin: LEFT; usave_real.boot_continue). Checked: the list X032 built (its records at 0x06099CE0, the count
FILES[2] 0x0609F9F2) holds both scenarios' files in the Scenario 3 room; the details of each (a screenshot, cursor down
for the second). SF3GLOBAL's resident copy read at boot.

    python -I emu/save_continue_play.py IMAGE.cue OUT [--frames 20000]"""
import os, sys, struct, argparse
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'tools'))
from paths import WORK
for _d in ('data', 'disc', 'text'): sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'tools', _d))
import save_unified as U
import save_stages_play as P

SG_RAM = 0x060FC444


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('image'); ap.add_argument('out')
    ap.add_argument('--frames', type=int, default=20000)
    a = ap.parse_args()
    a.image, a.out = os.path.abspath(a.image), os.path.abspath(a.out)
    os.makedirs(a.out, exist_ok=True)
    import options_play as O
    import usave_real as UR
    files = []
    for fn, pre in (('mednafen_InternalBackupRAM - Sc1 COMPLETE.bkr', 'SFORCE31'), ('mednafen_SFORCE32_01.bkr', 'SFORCE32')):
        f = [x for x in U.bram_files(open(os.path.join(WORK, 'saves', fn), 'rb').read()) if x['name'].startswith(pre)][0]
        files.append((f['name'].encode(), f['comment'], f['date'], f['data']))
    files.append((b'SF3GLOBAL', b'SF3GLOBAL', 0x0113C60D, P.sg_file()))
    O.say('SYNTHETIC backup RAM: ' + ', '.join(f'{n.decode()} ({len(d)} bytes)' for n, c, t, d in files))
    r = O.Run(a.image, files, a.out, 'c')
    # the room's Load with no S3 file in the memory: the cursor starts on Begin, LEFT reaches Load (usave_real.boot_continue)
    fr, rows = UR.boot_continue(r, a, 'cont', left=True)
    names = {nm for nm, *_ in rows}
    sg = r.h.read(SG_RAM, 4) == b'SG01'
    O.check(fr is not None, 'the Load list of the room opened')
    O.check({'SFORCE31_01', 'SFORCE32_01'} <= names, f'one Continue: all scenarios files in one list ({sorted(names)})')
    O.check(sg, 'SF3GLOBAL resident copy read at boot (SG01 at 0x060FC444)')
    open(os.path.join(a.out, 'report.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(O.lines) + '\n')
    ok = bool(O.checks) and all(O.checks)
    O.say('PASS' if ok else 'FAIL')
    return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main())
