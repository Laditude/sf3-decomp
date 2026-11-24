"""One Continue for every scenario's saves in the all-in-one Definitive (docs/SAVE_FORMAT.md 11.2; built with
SAVE_UNIFIED: tools/builder/build.py definitive --enable unified-save), in real play.

The internal backup RAM is made before the boot (SYNTHETIC, labelled so in the output): the user's real S1 COMPLETE save
SFORCE31_01 and S2 save SFORCE32_01 (Work/saves; 224 + 281 blocks, two unified saves would not fit together) and
SF3GLOBAL (emu/save_stages_play.py's). The boot: the title, Start, the Campaign select (emu/campsel_nav.py: Scenario 3),
Gabriel's room, its file menu's Continue (down, confirm). Checked: the list X032 built (its records at 0x06099CE0, the count
FILES[2] 0x0609F9F2) holds both scenarios' files in the Scenario 3 room; the details of each (a screenshot, cursor down
for the second). SF3GLOBAL's resident copy read at boot.

    python -I emu/save_continue_play.py IMAGE.cue OUT [--frames 20000]"""
import os, sys, struct, argparse, tempfile
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'tools'))
from paths import WORK
import save_unified as U
import save_stages_play as P

MENU = 3660
RECS, FILES, SG_RAM = 0x06099CE0, 0x0609F9F0, 0x060FC444


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('image'); ap.add_argument('out')
    ap.add_argument('--frames', type=int, default=20000)
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    from libretro_host import Host, PAD, POKE_CORE
    import banks_s1test as T
    from campsel_nav import CampselNav
    lines = []
    def say(t):
        lines.append(t); print(t, flush=True)
    files = []
    for fn, pre in (('mednafen_InternalBackupRAM - Sc1 COMPLETE.bkr', 'SFORCE31'), ('mednafen_SFORCE32_01.bkr', 'SFORCE32')):
        f = [x for x in U.bram_files(open(os.path.join(WORK, 'saves', fn), 'rb').read()) if x['name'].startswith(pre)][0]
        files.append((f['name'].encode(), f['comment'], f['date'], f['data']))
    files.append((b'SF3GLOBAL', b'SF3GLOBAL', 0x0113C60D, P.sg_file()))
    say('SYNTHETIC backup RAM: ' + ', '.join(f'{n.decode()} ({len(d)} bytes)' for n, c, t, d in files))
    saves = tempfile.mkdtemp(prefix='bram_', dir=os.environ.get('TMP'))
    open(os.path.join(saves, os.path.splitext(os.path.basename(a.image))[0] + '.bkr'), 'wb').write(P.bram_image(files))
    h = Host(core=POKE_CORE, options={'beetle_saturn_cart': 'None'}, saves=saves)
    h.load_game(a.image)
    k = [0]
    def shot(n):
        try: h.screenshot(os.path.join(a.out, f'{k[0]:02d}_{n}.png'))
        except Exception: pass
        k[0] += 1
    nav = CampselNav(2)
    last, menu, listed, sg = None, None, None, None
    for f in range(a.frames):
        w = T.where(h)
        sc = (w[1], w[2]) if w else None
        b = set()
        if sc == (1, 2): b = {PAD['B']} if f % 120 in range(60, 63) else set()
        elif sc and sc[0] == 0: b = {PAD['START']} if f % 120 in range(60, 63) else set()
        elif sc == (1, 1):                                   # Gabriel's lines, then his file menu: down to Continue (the
            r = f % 150                                      # cursor starts on New Game: Scenario 3 has no saves), confirm
            # (24 Nov 2026) the menu is up from about frame 3,680 and its cursor starts on Begin: one DOWN (a second moves on to
            # Erase), then confirm; before it B only passes Gabriel's lines
            b = ({PAD['DOWN']} if f in range(MENU + 20, MENU + 24) else {PAD['B']} if f in range(MENU + 90, MENU + 93) else set()) if f >= MENU                 else ({PAD['B']} if r in range(100, 103) else set())
        h.buttons = nav.buttons(h, b); h.run(1)
        if sg is None and h.read(SG_RAM, 4) == b'SG01':
            sg = f; say(f'SF3GLOBAL\'s resident copy read at frame {f}')
        if w and w != last:
            last = w; say(f'frame {f}: table {w[0]:08X} scene {w[1]} entry {w[2]}')
        n = h.read(FILES + 2, 1)[0]
        if sc == (1, 1) and (f % 300 == 0 or (MENU + 20 < f < MENU + 200 and f % 40 == 0)): say(f'frame {f}: room, FM_STATE {h.read(0x06090089, 1)[0]}, FM_SCEN {h.read(0x0609008C, 1)[0]}, files {n}'); shot(f'room_{f}')
        recs = [h.read(RECS + 76 * i, 76) for i in range(4)]
        names = [r[:11].split(bytes(1))[0] for r in recs if r[0] and r[27] in (0, 1)]
        # the list open in the one Continue's mode: x032_file_menu's state 1 (FM_STATE 0x06090089), FM_SCEN 4 (0x0609008C)
        if sc == (1, 1) and f >= MENU + 160 and listed is None:   # (the list: Continue chosen at MENU + 90)
            listed = f
            run = lambda m: [h.run(1) for _ in range(m)]
            run(90); shot('continue_list')
            say(f'Continue\'s list in the Scenario 3 room (frame {f}): {n} files: '
                + '; '.join(f'{r[:11].split(bytes(1))[0].decode()} word {struct.unpack(">H", r[74:76])[0]:#x} class {r[70]} level {r[71]} broken {r[35]}'
                            for r in recs if r[0]))
            h.buttons = {PAD['DOWN']}; run(4); h.buttons = set(); run(60); shot('continue_second')
            break
    ok = listed is not None and sg is not None
    say(f'one Continue (every scenario\'s files in one list) {"OK" if listed is not None else "NOT SEEN"}; SF3GLOBAL read at boot '
        f'{"OK" if sg is not None else "NOT SEEN"}; Campaign select choice {nav.choice}')
    open(os.path.join(a.out, 'report.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')
    return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main())
