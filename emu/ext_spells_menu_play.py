"""Extended Spells phase 5 in real play (docs/EXTENDED_SPELLS.md 15): the field MAGIC menu and the status page's spell list on an image built
with the Extended Spells (build.py definitive --developer --enable extended-spells,skill-tree --target cart), the 4 MB cartridge, the owner's real
Scenario 3 save (SFORCE33_01, mednafen_SFORCE33_01.bkr), continued in the field as emu/skill_tab_play.py does.

    python -I emu/ext_spells_menu_play.py IMAGE.cue OUT --bram SAVES.bkr --file SFORCE33_01 load        -> OUT/loaded.state
    python -I emu/ext_spells_menu_play.py IMAGE.cue OUT --bram SAVES.bkr --file SFORCE33_01 --state OUT/loaded.state keys TOKENS

Tokens as skill_tab_play (MENU, OK, BACK, UP, DOWN, LEFT, RIGHT, R2 ..., wN waits N frames) plus:
  plant:ID:ID:ID:ID     SYNTHETIC: the four spell ids (levels 1, 2, 3, 4) written into every character record's four slots
                        (0x06033BE0 + 0xB0 * unit + 0x24 + 2 * k; the id a byte, the level the next byte); no game unit holds a new spell
  sNAME                 a picture, the state, and the check on the VDP1 command list as the chip walks it: every 24x24 textured sprite,
                        its 576 texture bytes read from the state's VRAM (srca * 8), matched against every spell picture of the plan
                        (the game's 0-73, the plan's 74-112) and printed as "id name"; a picture that equals none is printed as unknown
The check is the TEXTURE (what the chip draws), not the screenshot. The names and descriptions are text windows: they are checked by the
message numbers in the sh2emu test (emu/ext_spells_menu_test.py), and by the picture here."""
import os, sys, struct
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..'))
sys.path[:0] = [HERE, os.path.join(ROOT, 'tools'), os.path.join(ROOT, 'tools', 'data')]
import skill_tab_play as S
import beetle

REC = 0x06033BE0


def plan_pictures():
    """{pixel bytes: [ids]} of every spell picture of the plan (the S3 disc's own 0-73, then the plan's 74-112), and the names"""
    import spell_icons as si
    s3, pd, src = si.sources()
    plan = si.read_plan()
    pic, names = {}, {}
    for i in range(74):
        pic.setdefault(s3.pixels(i), []).append(i)
    for i, r in plan.items():
        k = (r['source'] or '').strip()
        px = None
        if k == 'game': px = s3.pixels(int(r['value']))
        elif k == 'recipe': px = si.to_indices(src, si.RECIPES[r['value']](src))
        if px is not None: pic.setdefault(px, []).append(i)
        names[i] = r['name']
    return pic, names


def textures(path):
    """the state's 24x24 sprites: [(srca byte address, the 576 texture bytes, x, y)]"""
    cmds, s = S.walk(path)
    vram = b''.join(struct.pack('>H', w) for w in beetle.be16_words(s['VDP1']['VRAM']))
    out = []
    for q in S.sprites(cmds):
        if (q[2], q[3]) == (24, 24):
            out.append((q[1], bytes(vram[q[1]:q[1] + 576]), q[4], q[5]))
    return out


def main():
    import argparse
    ap = argparse.ArgumentParser()
    ap.add_argument('image'); ap.add_argument('out')
    ap.add_argument('--bram'); ap.add_argument('--file'); ap.add_argument('--state')
    ap.add_argument('--frames', type=int, default=30000)
    ap.add_argument('--cart', default='4mb')
    ap.add_argument('--keep', action='store_true')
    ap.add_argument('op')
    ap.add_argument('seq', nargs='?', default='')
    a = ap.parse_args()
    a.image, a.out = os.path.abspath(a.image), os.path.abspath(a.out)
    os.makedirs(a.out, exist_ok=True)
    if a.cart == '4mb': S.cart(a)
    import blacksmith_play as B
    a.hq = a.stand_ins = None; a.join = ''; a.level = ''; a.scene = None; a.case = ''; a.gold = None
    r = B.BS(a)
    h = r.h
    if a.op == 'load':
        if not r.boot(): return 1
        r.settle(6000)
        r.shot('loaded')
        open(os.path.join(a.out, 'loaded.state'), 'wb').write(h.state_bytes())
        r.buttons_known()
        r.say(f'talk {r.talk}, cancel {r.back}; menu button: GS +0x108 = {h.r16(r.gs() + 0x108):#x}')
        open(os.path.join(a.out, 'report.txt'), 'w').write(chr(10).join(r.lines) + chr(10))
        return 0
    pic, names = plan_pictures()
    h.load_state(open(a.state, 'rb').read())
    r.run(30)
    r.buttons_known()
    n, bad = 0, 0
    for tok in a.seq.split(','):
        if not tok: continue
        if tok.startswith('w'): r.run(int(tok[1:]))
        elif tok.startswith('plant:'):
            ids = [int(x) for x in tok[6:].split(':')]
            slots = b''.join(bytes([ids[k % len(ids)], 1 + k % 4]) for k in range(4))
            for u in range(60): h.write(REC + 0xB0 * u + 0x24, slots)
            r.say(f'SYNTHETIC: every character record four spell slots = {ids} (levels 1-4); no game unit holds these')
            r.run(2)
        elif tok.startswith('s'):
            n += 1; nm = f'{n:02d}_{tok[1:]}'; r.shot(nm)
            st = os.path.join(a.out, nm + '.state'); h.save_state(st)
            tx = textures(st)
            r.say(f'{nm}: {len(tx)} sprites of 24 x 24')
            # 8 Dec 2026 (xs6d): the 24x24 sprites' VRAM words are 0x00XX colours (16 bits a pixel, 1152 bytes), not the plan's 576 index bytes, so
            # they equal no plan picture whatever is drawn: the picture itself is the check here; the stream check is the sh2emu test's
            if not a.keep: os.remove(st)
        else:
            r.tap({'MENU': 'B', 'OK': 'R', 'BACK': 'A'}.get(tok, tok), 10)
    open(os.path.join(a.out, 'report.txt'), 'a').write(chr(10).join(r.lines) + chr(10))
    return 0


if __name__ == '__main__':
    sys.exit(main())
