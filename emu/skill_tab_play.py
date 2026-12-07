"""The Skill Tree's SKILL tab in real play (st3, 7 Dec 2026; decomp/include/skill_tab.h), on an image built with the Skill Tree
(build.py definitive --developer --enable skill-tree) and the 4 MB cartridge: the owner's real Scenario 3 save (SFORCE33_03 in
ExternalBackupRAM-Sc3-Ch4.bin) continued in the field (blacksmith_play's boot), the field menu opened with the pad's menu button, the
status window opened for a member, the tab bar's last tab selected (right from the status page; four times), pictures and RAM reads
for each member shown. The tab's content is checked against the state (cartridge 0x22421000) and the data (data/skills/characters.csv),
not against a picture.

    python -I emu/skill_tab_play.py IMAGE.cue OUT --bram SAVES.bin --file NAME load            -> OUT/loaded.state (the field after the load)
    python -I emu/skill_tab_play.py IMAGE.cue OUT --state OUT/loaded.state keys A,w30,DOWN,...   one tap a name (wN waits N frames, sNAME a picture)

SYNTHETIC aids are named where used (a bought step written into the cartridge's state to see a drawn gem: the game cannot buy yet)."""
import os, sys, argparse
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'tools'))
import libretro_host as LH

SK = 0x22421000
PAGE_MODE = 0x0608F250
SKT_STATE = SK + 0x280


def cart(a):
    _init = LH.Host.__init__

    def init(self, *args, **k):
        opts = dict(k.pop('options', None) or {})
        opts['beetle_saturn_cart'] = 'Extended RAM (4MB)'
        _init(self, *args, options=opts, **k)
    LH.Host.__init__ = init


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('image'); ap.add_argument('out')
    ap.add_argument('--bram'); ap.add_argument('--file'); ap.add_argument('--state')
    ap.add_argument('--frames', type=int, default=30000)
    ap.add_argument('--cart', default='4mb')
    ap.add_argument('op')
    ap.add_argument('seq', nargs='?', default='')
    a = ap.parse_args()
    a.image, a.out = os.path.abspath(a.image), os.path.abspath(a.out)
    os.makedirs(a.out, exist_ok=True)
    if a.cart == '4mb': cart(a)
    if a.op == 'load':
        import blacksmith_play as B
        a.hq = a.stand_ins = None; a.join = ''; a.level = ''; a.scene = None; a.case = ''; a.gold = None
        r = B.BS(a)
        if not r.boot(): sys.exit(1)
        r.settle(6000)
        r.shot('loaded')
        open(os.path.join(a.out, 'loaded.state'), 'wb').write(r.h.state_bytes())
        r.buttons_known()
        r.say(f'talk {r.talk}, cancel {r.back}; menu button: GS +0x108 = {r.h.r16(r.gs() + 0x108):#x}')
        open(os.path.join(a.out, 'report.txt'), 'w').write('\n'.join(r.lines) + '\n')
        return 0
    import options_play as O
    r = O.Run(a.image, [], a.out, 'p', open(a.state, 'rb').read() if False else None)
    h = r.h
    h.load_state(a.state)
    r.run(30)
    n = 0
    for tok in a.seq.split(','):
        if tok.startswith('w'): r.run(int(tok[1:]))
        elif tok.startswith('s'):
            n += 1; r.shot(f'{n:02d}_{tok[1:]}')
            O.say(f'{tok[1:]}: PAGE_MODE {h.read(PAGE_MODE, 1)[0]}, tab state {h.read(SKT_STATE, 16).hex()}')
        elif tok.startswith('p'):                       # pNAME: SYNTHETIC: a bought step written into the state (p<char>:<slot>:<nibble>)
            c, s, v = (int(x) for x in tok[1:].split(':'))
            o = SK + 4 + 9 * c + (s >> 1)
            b = h.read(o, 1)[0]
            b = (b & 0x0F) | v << 4 if not s & 1 else (b & 0xF0) | v
            h.write(o, bytes([b]))
            O.say(f'SYNTHETIC: character {c} slot {s} set to {v}')
        else:
            r.tap(tok, 10)
    return 0


if __name__ == '__main__':
    sys.exit(main())
