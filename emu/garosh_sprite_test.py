"""Garosh's map sprite and HUD figure in S1's battle 2 (playtest P11, 25 Nov 2026): what the VDP1 draws, not the screenshots.

    python -I emu/garosh_sprite_test.py map IMAGE.cue BASE.state OUT_DIR [--battle 2] [--frames 40000]
    python -I emu/garosh_sprite_test.py tex IMAGE.cue STATE        (a state saved in a combat scene with Garosh)

map: the battle is requested from BASE.state (banks_s1test.py base: SYNTHETIC entry, as emu/combat_models_test.py), the force
AI-led and kept alive (SYNTHETIC: record +0x96 = 1, HP 999; the enemies untouched), the game's auto input. Every frame the
object of the unit whose record +0x78 is 0x5A (monster Garosh; X007's UNIT_OBJ 0x0605DCD0 by unit id) is read: its place
(+12, +20), its sprite instance (+88: +34 sprite id, +52 / +54 size, +60 animation, +62 frame). While it moves (the place
changes) the animation and frame numbers seen are collected; states are saved at the first 12 moves and the VDP1 command
list of each is searched for a textured command whose texture equals the decoded frame of the set the image holds under that id
(S1's CBE15.CHP: the unpromoted figure; XB101EV.CHR, his first promotion, is the negative control). PASS: the sprite id 0x122,
a 40 x 40 size, at least 6 moving frames, and the VDP1 commands of up to 12 saved moving frames showing, by near-match (3 per colour channel, 0.9 of the opaque pixels), at least 3 different frames of CBE15's set in at least a third of them (a shaded or off-screen command can miss).

tex: the textured commands of a state (combat scene at +120 frames: emu/combat_models_test.py's scene*_120.state) searched for
any frame of CBE15's set (the HUD figure made from it, tools/port/chpset.hud_set, has the same frames), of XB101EV's 0x122 set
(must be absent) and the S3 party Garosh is not looked for (another format)."""
import os, sys, struct, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(HERE, '..', 'tools', 'port'))
sys.path.insert(0, os.path.join(HERE, '..', 'tools', 'disc'))
import chpset

UNIT_OBJ, MONS, CHARS, SCENE_TABLE = 0x0605DCD0, 0x0602BAA0, 0x06033BE0, 0x06030260
SPRITE = 0x122                                      # 0xC8 + S1's alias of monster 0x5A (none: 0x5A)


def image_file(cue, *names):
    import build_disc
    from iso import Iso
    iso = Iso(build_disc.parse_cue(cue)[0]['file'])
    out = {}
    for e in iso.walk():
        if e['name'] in names: out[e['name']] = iso.read(e['lba'], e['size'])
    return out


def set_frames(sheet, entry_id=SPRITE):
    e = next((x for x in chpset.entries(sheet) if x['id'] == entry_id), None)
    if e is None: return None
    return e, [chpset.decode(sheet, f)[0] for f in chpset.offsets(sheet, e['ft'])]


def commands(path):
    import beetle
    s = beetle.sections(path)
    vram = beetle.be16_words(s['VDP1']['VRAM'])
    cmds = []
    for k in range(len(vram) // 32):
        w = struct.unpack_from('>16H', vram, 32 * k)
        cmds.append(w)
        if w[0] & 0x8000: break
    return vram, cmds


def textured(vram, cmds):
    """[(command index, width, height, the texture's 16-bit words)] of the RGB sprite commands"""
    out = []
    for k, w in enumerate(cmds):
        ctl, pmod, srca, size = w[0], w[2], w[4], w[5]
        if ctl & 0x8000 or (ctl & 0xF) > 2: continue
        tw, th = ((size >> 8) & 0x3F) * 8, size & 0xFF
        if (pmod >> 3) & 7 != 5 or not tw or not th or srca * 8 + 2 * tw * th > len(vram): continue
        out.append((k, tw, th, struct.unpack_from('>%dH' % (tw * th), vram, srca * 8)))
    return out


def find(tex, frames, w, h):
    """index of the frame whose pixels a command with this size shows (the frame's pixels, a run of the texture), or None"""
    for k, tw, th, px in tex:
        if (tw, th) != (w, h): continue
        for i, fr in enumerate(frames):
            n = min(len(fr), len(px))
            if n and list(px[:n]) == list(fr[:n]) and len(fr) >= tw * th // 2: return k, i
    return None


def near(a, b, t=3):
    """two 15-bit RGB words within t per channel (a shaded sprite's texture is the frame's pixels tinted a little)"""
    return all(abs(((a >> s) & 31) - ((b >> s) & 31)) <= t for s in (0, 5, 10))


def best(tex, frames, w, h, need=0.9):
    """(command index, frame index, share) of the command of this size most like a frame of the set (share of the frame's
    opaque pixels within 3 per colour channel), or None below `need`. Exact equality (find) fails on shaded commands: the
    command shows CBE15's frame only in one state in three (P11, O91), while near-matching reads 1.00."""
    top = None
    for k, tw, th, px in tex:
        if (tw, th) != (w, h): continue
        for i, fr in enumerate(frames):
            m = [(a, b) for a, b in zip(px, fr) if b]
            sc = sum(1 for a, b in m if near(a, b)) / len(m) if m else 0
            if top is None or sc > top[2]: top = (k, i, sc)
    return top if top and top[2] >= need else None


def sets_of(cue):
    f = image_file(cue, *[n for n in ('_SF0037.CHP', '_SF0437.CHR', '_SH0000.CHP')])
    up = set_frames(f['_SF0037.CHP']) if '_SF0037.CHP' in f else None
    p1 = set_frames(f['_SF0437.CHR']) if '_SF0437.CHR' in f else None
    return up, p1, f


def tex_mode(a):
    up, p1, f = sets_of(a.cue)
    vram, cmds = commands(a.state)
    tex = textured(vram, cmds)
    print(f'{len(cmds)} commands, {len(tex)} textured RGB')
    for name, st in (('CBE15 (unpromoted, 40x40)', up), ('XB101EV (first promotion)', p1)):
        if st is None: print(name, ': not in the image'); continue
        e, frames = st
        print(name, f'{len(frames)} frames', 'FOUND' if find(tex, frames, e['w'], e['h']) else 'absent')


def map_mode(a):
    import banks_s1test as T
    import crash_handlers, lockstep
    from combat_models_test import battle_row
    os.makedirs(a.out, exist_ok=True)
    log = open(os.path.join(a.out, 'run.txt'), 'w', encoding='utf-8', newline='\n')

    def say(t): print(t, flush=True); log.write(t + '\n'); log.flush()
    up, p1, files = sets_of(a.cue)
    h = T.host(a.cue, 'none')
    h.load_state(open(a.base, 'rb').read())
    row = battle_row(h, a.battle)
    if row is None: sys.exit(f'battle {a.battle}: no row')
    T.request(h, row); h.buttons = set(); h.run(3)
    if not T.taken(h): sys.exit('request not taken')
    say(f'battle {a.battle} (row {row}) requested: SYNTHETIC entry; force AI-led and kept alive (SYNTHETIC)')
    last, moves, seen, saved, problems = None, 0, {}, [], []
    info = None
    for f in range(a.frames):
        h.buttons = lockstep.auto_buttons(h, f)
        if f % 30 == 0:
            for cid in range(60):
                r = CHARS + 0xB0 * cid
                if h.read(r + 0x99, 1)[0] and h.read(r + 0x97, 1)[0] == 0 and h.r16(r + 0x82):
                    h.write(r + 0x96, b'\x01'); h.write(r + 0x10, struct.pack('>H', 999)); h.write(r + 0x82, struct.pack('>H', 999))
        h.run(1)
        u = next((u for u in range(0x80, 0xBC) if h.read(T.MONS + 0xB0 * u + 0x99, 1)[0] and
                  h.read(T.MONS + 0xB0 * u + 0x78, 1)[0] == 0x5A), None)
        if u is None: continue
        o = h.r32(UNIT_OBJ + 4 * u)
        if not 0x06000000 <= o < 0x06100000 or h.read(o + 92, 1)[0] & 15 != 1: continue
        s = h.r32(o + 88)
        if not 0x06000000 <= s < 0x06100000: continue
        pos = (h.r32(o + 12), h.r32(o + 20))
        sid, w, hh = h.r16(s + 34), h.r16(s + 52), h.r16(s + 54)
        anim, frame = h.read(s + 60, 1)[0], struct.unpack('>h', h.read(s + 62, 2))[0]
        if info is None:
            info = (u, sid, w, hh); say(f'frame {f}: Garosh is unit {u:#x}, sprite id {sid:#x}, size {w} x {hh}')
        if last is not None and pos != last:
            moves += 1
            seen.setdefault(anim, set()).add(frame)
            if len(saved) < 12:
                p = os.path.join(a.out, f'walk{len(saved)}.state'); h.save_state(p); saved.append((frame, anim, p))
        last = pos
        if len(saved) >= 12: break
    say(f'moving frames: {moves}; animations and frames seen while moving: ' +
        '; '.join(f'anim {k}: frames {sorted(v)}' for k, v in sorted(seen.items())))
    if info is None: problems.append('Garosh never had a map object')
    else:
        if info[1] != SPRITE: problems.append(f'sprite id {info[1]:#x}, not {SPRITE:#x}')
        if (info[2], info[3]) != (40, 40): problems.append(f'size {info[2]} x {info[3]}, not 40 x 40')
    if moves < 6: problems.append(f'Garosh moved in only {moves} frames (6 needed): the run cannot show a walk')
    matched, nfound = set(), 0
    for frame, anim, p in saved:
        vram, cmds = commands(p)
        tex = textured(vram, cmds)
        got = best(tex, up[1], 40, 40) if up else None
        neg = best(tex, p1[1], p1[0]['w'], p1[0]['h']) if p1 else None
        if got: matched.add(got[1])
        say(f'  state {os.path.basename(p)}: anim {anim} frame {frame}: CBE15 set frame in VDP1: '
            f'{"command %d shows frame %d (%.2f)" % got if got else "NOT FOUND"}; XB101EV set: {"PRESENT" if neg else "absent"}')
        nfound += 1 if got else 0
        if neg: problems.append(f'{os.path.basename(p)}: a command shows the first-promotion figure')
    if saved and nfound * 3 < len(saved): problems.append(f'only {nfound} of {len(saved)} saved states show a frame of CBE15 (a third needed)')
    if len(matched) < 3: problems.append(f'the saved states show {len(matched)} different frames of CBE15 (3 needed: it walks)')
    line = ('PASS' if not problems else 'FAIL') + ': ' + (', '.join(problems) if problems else 'Garosh walks on the unpromoted set')
    say(line); h.close(); sys.exit(0 if not problems else 1)


if __name__ == '__main__':
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    sp = ap.add_subparsers(dest='mode', required=True)
    m = sp.add_parser('map'); m.add_argument('cue'); m.add_argument('base'); m.add_argument('out')
    m.add_argument('--battle', type=int, default=2); m.add_argument('--frames', type=int, default=40000)
    t = sp.add_parser('tex'); t.add_argument('cue'); t.add_argument('state')
    a = ap.parse_args()
    (map_mode if a.mode == 'map' else tex_mode)(a)
