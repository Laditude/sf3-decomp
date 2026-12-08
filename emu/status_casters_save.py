"""The owner's real Scenario 3 save continued on an image, to a start state for emu/status_casters_play.py (5 Dec 2026).

    python -I emu/status_casters_save.py IMAGE.cue OUT --bram SAVES.bin --file NAME [--frames N] [--cart none|4mb]

The boot is emu/blacksmith_play.py's (copied from main: BS.__init__ and BS.boot; one_room_play's menu Load of the only file in the internal
backup RAM), then reserves_play's settle (the save's own events end). OUT/start.state is the field the save continues in: real play. The
scene requests that follow (status_casters_play.py) are a SYNTHETIC entry, labelled there."""
import os, sys, struct, argparse
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import reserves_play as RP                                 # noqa: E402
import one_room_play as OR                                 # noqa: E402
import config_page_play as C                               # noqa: E402
import save_stages_play as P                               # noqa: E402
import save_unified as U                                   # noqa: E402
from sf3save import decode                                 # noqa: E402


class S(RP.Run):
    def __init__(self, a):
        f = next((f for f in U.bram_files(open(a.bram, 'rb').read()) if f['name'] == a.file), None)
        if not f: sys.exit(f'{a.file}: not in {a.bram}')
        data, _ = decode(f['data'])
        self.save, self.a, self.lines, self.fails, self.k = data, a, [], 0, 0
        os.makedirs(a.out, exist_ok=True)
        a.cue, a.frames_ = os.path.abspath(a.image), a.frames
        C.OUT = a.out
        raw = P.bram_image([(f['name'].encode(), f['comment'], f['date'], data)])
        self.p = OR.Play(a, 'msc', raw=raw)
        self.h = self.p.h
        from libretro_host import PAD
        self.PAD = PAD
        self.scene = struct.unpack_from('>h', data, 12 + 0x10)[0]
        self.say(f'real-play save: the owner save {a.file} from {os.path.basename(a.bram)} (word {struct.unpack_from(">I", data, 8)[0]:#x}, '
                 f'scene {self.scene}), the only file in the internal backup RAM')

    def boot(self):
        p = self.p
        if p.boot_to_room() is None: self.say('NOT LOADED: no Gabriel room'); return False
        OR.to_menu(p); p.run(60); p.run(40)
        p.r.shot('menu_load')
        p.tap('B', 60)
        p.r.shot('files')
        for t in range(self.a.frames_):
            p.step(('B',) if t % 40 in range(20, 24) else ())
            w = p.where()
            if w and w[1] == self.scene and not p.in_room() and t > 200:
                self.say(f'frame {t}: the file scene {self.scene} (entry {w[2]})'); p.run(300); return True
        self.say(f'NOT LOADED: scene {self.scene} not reached'); self.shot('not_loaded')
        return False


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('image'); ap.add_argument('out')
    ap.add_argument('--bram', required=True); ap.add_argument('--file', required=True)
    ap.add_argument('--frames', type=int, default=40000); ap.add_argument('--cart', default='4mb', choices=('none', '4mb'))
    a = ap.parse_args()
    R = S(a)
    ok = R.boot()
    if ok:
        R.say(f'settled: {R.settle()}'); R.shot('loaded')
        open(os.path.join(a.out, 'start.state'), 'wb').write(R.h.state_bytes())
        R.say('start.state written')
    open(os.path.join(a.out, 'report.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(R.lines) + '\n')
    return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main())
