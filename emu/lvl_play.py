"""FIX_LEVEL_LABEL in real play (round 92 BS14, 5 Dec 2026): one of the owner's real Scenario 3 saves loaded on an all-in-one Definitive
image (emu/blacksmith_play.py's boot), then a list of button steps with a screenshot after each and, after each, the level label strings read from
RAM (the engine's own ASCII data in every module that is loaded at that moment).

    python -I emu/lvl_play.py IMAGE.cue OUT --bram SAVES.bin --file NAME [--steps A,DOWN,...] [--resume OUTFOLDER] [--frames N]

A step is a button name (A B C X Y Z UP DOWN LEFT RIGHT L R START; the Beetle pad as emu/libretro_host.PAD), 'talk' / 'back' (the scene's own
confirm and cancel, emu/npc_visit.py), 'wN' (run N frames) or 'shot'. The boot's file list picture (the file menu's "L" and level) is OUT/*_files.png.
Prints, after each step, the strings at the addresses of STRINGS (what the RAM holds there: only meaningful while the module is resident)."""
import os, sys, argparse
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import blacksmith_play as BP                               # noqa: E402

# (module, address, what it labels): the data strings FIX_LEVEL_LABEL changes (S3 addresses; X007, X008's, X011 and X017's summary already read "L")
STRINGS = [('X008', 0x06058B98, 'member list heading'), ('X015', 0x0609F3B4, 'combat window level line'),
           ('X017', 0x06088C9C, 'list pages heading'), ('X017', 0x0608B560, 'status pages'), ('X017', 0x060894D8, 'summary (already L)'),
           ('X018', 0x060883CC, 'member table heading'), ('X026', 0x06079870, 'HQ face info'), ('X032', 0x0608B920, 'file menu details'),
           ('X035', 0x06088554, 'item window'), ('X007', 0x0605B2A8, 'item info (already L)'), ('X011', 0x0606A290, 'unit window (already L)')]


def cstr(h, a):
    b = h.read(a, 8)
    return b.split(b'\0')[0].decode('latin1')


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('image'); ap.add_argument('out')
    ap.add_argument('--bram', required=True); ap.add_argument('--file', required=True)
    ap.add_argument('--steps', default='shot'); ap.add_argument('--resume')
    ap.add_argument('--frames', type=int, default=40000); ap.add_argument('--cart', default='none', choices=('none', '4mb'))
    a = ap.parse_args()
    R = BP.BS(a)
    h = R.h
    if a.resume:
        h.load_state(open(os.path.join(a.resume, 'loaded.state'), 'rb').read()); R.run(20)
    else:
        if not R.boot(None): R.say('boot failed'); return 1
        R.settle(); R.shot('loaded')
        open(os.path.join(a.out, 'loaded.state'), 'wb').write(h.state_bytes())
    R.buttons_known()
    R.say('strings now: ' + ', '.join(f'{m} {x:#x} {cstr(h, x)!r}' for m, x, _ in STRINGS))
    for st in a.steps.split(','):
        st = st.strip()
        if st == 'talk': R.tap(R.talk, 12)
        elif st == 'back': R.tap(R.back, 12)
        elif st.startswith('w') and st[1:].isdigit(): R.run(int(st[1:]))
        elif st == 'shot': pass
        else: R.tap(st, 14)
        R.run(20)
        R.shot(st)
        R.say(f'after {st}: ' + ', '.join(f'{m} {x:#x} {cstr(h, x)!r}' for m, x, _ in STRINGS))
    open(os.path.join(a.out, 'report.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(R.lines) + '\n')
    h.close()
    return 0


if __name__ == '__main__':
    sys.exit(main())
