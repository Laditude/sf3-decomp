"""The options pages' phase 2a (options2a, 27 Nov 2026) in real play: Auto Zoom and Auto Orientate on the battle map of the
user's real Scenario 3 save, on an image built with the rows (the Definitive preset has them since options2a).

    python -I emu/options2a_play.py IMAGE.cue OUT [--save FILE:REC] [--frames N]

The save (default ExternalBackupRAM-Sc3-Ch1.bin:SFORCE33_07, a battle) continued three times (emu/config_page_play.py's
Run, boot_continue, to_move_phase, wait_x018, save_from_map_menu):
  a: the save as it is (its option bytes 0: Auto Zoom Normal, Auto Orientate Off): as the map opens the camera mode GS +0x11E
     and the distance it eases to (X005 0x060418A4: Normal 0 -512.0, Close 1 -384.0, Far 2 -768.0); the view turned with the
     R trigger; then AI-led (every force member given the AI flag, confirm tapped): at each combat scene (1ST 0x0601621C set)
     the yaw kept (GS +0x116 + 0x800) and, after it, the camera block's yaw (0x0603CA80 +2) as x007_map_return set it: Off
     keeps your angle (camera memory: + 0x800; the original's + 0x400 left it 0x400 off).
  b: a force member's move phase, Saturn B (the free cursor), Start (the options), R (page 2): Auto Zoom one step right (Far)
     and Auto Orientate one step right (On) (flag byte 0x38: zoom bits 4-5 = 3, orientate bits 6-7 = 2); B; Save on the battle
     map's menu.
  c: a power cycle and Continue of that save: the mode Far (2) and its distance as the map opens, the yaw the Y button's angle
     (GS +0x114, 0 in a battle); the view turned again; AI-led: after each combat scene the block's yaw is the Y angle again,
     and the zoom stays Far (flag 0x137).
Writes OUT/report.txt and screenshots; exit 0 when every check passes."""
import os, sys, argparse, struct
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import config_page_play as C                # noqa: E402

COMBAT, DIST_T, YAW, BLOCKP = 0x0601621C, 0x060418A4, 0x060418C2, 0x0603CA80
MODES = {0: 0xFE000000, 1: 0xFE800000, 2: 0xFD000000}       # x005_camera_mode's distance per mode


def cam(r):
    g = r.gsb()
    return dict(mode=r.h.read(g + 0x11E, 1)[0], dist=r.h.r32(DIST_T), yaw=r.h.r16(YAW), block=r.h.r16(r.h.r32(BLOCKP) + 2),
                y114=r.h.r16(g + 0x114), y116=r.h.r16(g + 0x116), combat=r.h.r32(COMBAT))


def turn_view(r, frames=3):
    """the R trigger held (Saturn R: the block's yaw + 0x400 a frame), then the view settled"""
    r.run(frames, ('R2',)); r.run(90)


def combats(r, frames, tag):
    """AI-led play (config_page_play.measure's input); for each combat scene: the yaw kept before it (GS +0x116 + 0x800), and
    the camera block's yaw values after it (each value and the frames it held, 600 frames)"""
    out, cur, after = [], None, None
    for f in range(frames):
        if f % 30 == 0:
            for cid in range(60):
                rec = 0x06033BE0 + 0xB0 * cid
                if r.h.read(rec + 0x99, 1)[0] and r.h.read(rec + 0x97, 1)[0] == 0 and r.h.r16(rec + 0x82):
                    r.h.write(rec + 0x96, b'\x01')
        r.run(1, ('B',) if f % 20 in range(10, 13) else ())
        k = cam(r)
        if k['combat'] and cur is None:
            cur = dict(kept=(k['y116'] + 0x800) & 0xFFFF, mode=k['mode'], seen=[], start=f)
            if after is not None: out.append(after); after = None
        elif not k['combat'] and cur is not None:
            after, cur = cur, None
            after['end'] = f
        if after is not None:
            s = after['seen']
            if s and s[-1][0] == k['block']: s[-1][1] += 1
            else: s.append([k['block'], 1])
            after['modes'] = after.get('modes', set()) | {k['mode']}
            if f - after['end'] >= 600: out.append(after); after = None
        if f % 1500 == 0: r.shot(f'{tag}_{f:05d}')
    if after is not None: out.append(after)
    for i, c in enumerate(out):
        C.say(f'{tag}: combat {i + 1} (frames {c["start"]}-{c["end"]}): the yaw kept {c["kept"]:#06x}; the block\'s yaw after it '
              f'{[(hex(v), n) for v, n in c["seen"][:8]]}; camera modes after {sorted(c.get("modes", []))}')
    return out


def settled(c, want, n=30):
    return any(v == want and k >= n for v, k in c['seen'])


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('cue'); ap.add_argument('out')
    ap.add_argument('--save', default='ExternalBackupRAM-Sc3-Ch1.bin:SFORCE33_07')
    ap.add_argument('--frames', type=int, default=6000)
    a = ap.parse_args()
    a.cue = os.path.abspath(a.cue); a.out = os.path.abspath(a.out)
    os.makedirs(a.out, exist_ok=True)
    import game_lockstep as G
    import save_unified as U
    fname, rec = a.save.split(':')
    stored, data = G.raw_records(os.path.join(C.WORK, 'incoming', 'saves_2026-11-02', fname))[rec]
    save = [f for f in U.bram_files(G.bkr(stored)) if f['name'].startswith('SFORCE33')][0]
    scene = struct.unpack_from('>H', save['data'], 0xC + 0x10)[0]
    files = [(save['name'].encode(), save['comment'], save['date'], save['data'])]
    x018, x032 = C.x018_bytes(a.cue), C.module_bytes(a.cue, 'X032.BIN')
    C.say(f'--- a: the user\'s {fname} {rec} (scene {scene}) continued; its option bytes as saved (flag byte 0x38 the default)')
    r = C.continue_battle(a, files, 'a', scene)
    if r is None: return finish(a)
    m = C.to_move_phase(r)
    k = cam(r)
    C.check(m is not None and k['mode'] == 0 and k['dist'] == MODES[0],
            f'a: as the map opens (move phase at +{m}): Auto Zoom Normal: camera mode {k["mode"]}, distance {k["dist"]:#010x} (-512.0); '
            f'flag byte 0x38 {r.h.read(C.FLAGS + 0x38, 1)[0]:#04x}')
    C.say(f'a: the yaw {k["yaw"]:#06x}, the block\'s {k["block"]:#06x} (GS +0x116 {k["y116"]:#06x}: camera memory\'s + 0x800 on Continue)')
    turn_view(r); k = cam(r); r.shot('a_turned')
    C.say(f'a: the view turned with R: the block\'s yaw {k["block"]:#06x}')
    cs = combats(r, a.frames, 'a')
    C.check(cs and all(settled(c, c['kept']) for c in cs),
            f'a: Auto Orientate Off: after each of {len(cs)} combat scenes the view at the yaw kept before it (your angle, '
            f'camera memory), not + 0x400 short of it')
    C.check(cs and all(c.get('modes') == {0} for c in cs), 'a: the zoom stays Normal through the combat scenes')
    r.close()

    C.say('--- b: the options in battle: page 2\'s Auto Zoom Far and Auto Orientate On; Save')
    r = C.continue_battle(a, files, 'b', scene)
    if r is None: return finish(a)
    m = C.to_move_phase(r)
    C.check(m is not None, f'b: a force member\'s move phase (+{m})')
    r.tap('A', 30); r.tap('START', 4)
    up = C.wait_x018(r, x018)
    C.check(up is not None, f'b: Start on the free cursor opens X018\'s options ({up} frames)')
    if up is None: return finish(a)
    r.run(120); r.tap('R2', 60); r.shot('b_page2')
    for _ in range(7): r.tap('DOWN', 14)
    r.tap('RIGHT', 14); r.run(10); r.shot('b_zoom')
    for _ in range(2): r.tap('DOWN', 14)
    r.tap('RIGHT', 14); r.run(10); r.shot('b_orientate')
    fb = r.h.read(C.FLAGS + 0x38, 1)[0]
    C.check(fb & 0xF0 == 0xB0, f'b: flag byte 0x38 = {fb:#04x}: Auto Zoom Far (bits 4-5: 2 + 1), Auto Orientate On (bits 6-7: 1 + 1)')
    r.tap('A', 4); r.run(120)
    r.tap('R', 30); r.run(60); r.tap('A', 30); r.run(60)
    before = {n: f_['data'] for n, f_ in r.bram().items()}
    saved = C.save_from_map_menu(r, before, x032, over=True)   # (the all-in-one with the user's 381-block file: the file menu opens on New, no room: LEFT picks Save over)
    C.check(saved, 'b: the battle map menu\'s Save wrote the save file')
    raw = r.bram_raw() if saved else None
    r.close()
    if not raw: return finish(a)

    C.say('--- c: a power cycle and Continue of that save')
    r = C.continue_battle(a, [], 'c', scene, raw)
    if r is None: return finish(a)
    m = C.to_move_phase(r)
    k = cam(r)
    C.check(m is not None and k['mode'] == 2 and k['dist'] == MODES[2],
            f'c: as the map opens: Auto Zoom Far: camera mode {k["mode"]}, distance {k["dist"]:#010x} (-768.0)')
    C.check(k['block'] == k['y114'], f'c: Auto Orientate On: the view at the Y angle on Continue: the block\'s yaw {k["block"]:#06x} '
            f'(GS +0x114 {k["y114"]:#06x})')
    turn_view(r); k = cam(r); r.shot('c_turned')
    C.say(f'c: the view turned with R: the block\'s yaw {k["block"]:#06x}')
    cs = combats(r, a.frames, 'c')
    C.check(cs and all(settled(c, k['y114']) for c in cs),
            f'c: Auto Orientate On: after each of {len(cs)} combat scenes the view at the Y angle {k["y114"]:#06x}')
    C.check(cs and all(c.get('modes') == {2} for c in cs), 'c: the zoom stays Far through the combat scenes (flag 0x137)')
    r.close()
    return finish(a)


def finish(a):
    C.say('PASS' if C.checks and all(C.checks) else 'FAIL')
    open(os.path.join(a.out, 'report.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(C.lines) + '\n')
    sys.exit(0 if C.checks and all(C.checks) else 1)


if __name__ == '__main__':
    main()
