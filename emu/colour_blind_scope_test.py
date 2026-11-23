"""COLOUR_BLIND_PALETTE's scope on a battle state (23 Nov 2026, playtest P5; decomp/include/magic_range.h CB_STATE): the turn
unit's own move range in the original colours, the same unit's range in the free cursor's C display in the palette's.

    python -I emu/colour_blind_scope_test.py IMAGE.cue STATE OUT_DIR [--cart none] [--frames 20000]

From STATE (a battle of the image's own play, e.g. emu/definitive_test.py's boot/scene_<k>.state at the battle's start),
confirm is tapped until a force member's turn shows its move range (the turn list, game state +0x2C at index +0x2A, names a
character, and the range map 0x060B9000 has move cells): no input from then on. Then, each for 60 frames:
  1. turn:      the turn unit's own move range (x007_player_turn);
  2. cursor:    Saturn B: the free cursor (x007_map_look; with TURN_ORDER_STRIP its strip at the bottom: cursor.png);
  3. cdisplay:  Saturn C on the cursor's cell (the turn unit): its range in the C display (x007_map_look's pick);
  4. back:      Saturn B: the display ends, the cursor leaves, the turn's move range again.
Each phase reads CB_STATE (0x060FC4B8), shade 4's colour (0x060489E8, the move glow's middle shade, written each frame
from the shade colours), the colours of every cell corner the range map marks as move (1) or reach (2) in X006's cell
colour buffer (*0x06048964: 64 placed blocks of 4 x 4 cells, 4 corners each, 15-bit BGR) and in its copy in VDP1's
Gouraud table (*0x060489CC), and CB_RGB (0x060FC4BC, 33 colours) in the cdisplay phase; a screenshot each. A move-range
colour is "grey" when its three channels are equal (the original glow; flag 0x158's red glow: G = B = R / 2).
Writes OUT_DIR/result.txt; PASS when the turn and back phases show no palette colour, CB_STATE 0, and the cdisplay phase
CB_SHOW with the range's move colours among CB_RGB's."""
import os, sys, struct, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import banks_s1test as T
from libretro_host import PAD

CB_STATE, CB_RGB, CB_SHOW = 0x060FC4B8, 0x060FC4BC, 0x43425331
SHADE4, CELL_COLOURS, VDP1_COPY = 0x060489E8, 0x06048964, 0x060489CC
BLOCK_PLACES, RANGE = 0x06048000, 0x060B9000
SAT_B, SAT_C = PAD['A'], PAD['R']             # Beetle's RetroPad A = Saturn B, R = Saturn C


def turn_unit(h):
    gs = h.r32(T.GS)
    i = h.r16(gs + 0x2A)
    return h.r16(gs + 0x2C + 2 * i) if i < 64 else 0xFFFF


def move_cells(h):
    r = h.read(RANGE, 4096)
    return sum(1 for v in r if v == 1), sum(1 for v in r if v == 2)


def rgb(v):
    return v & 31, (v >> 5) & 31, (v >> 10) & 31


def grey(v):
    r, g, b = rgb(v)
    return r == g == b or (g == b == r >> 1)


def phase(h, name, out, frames=60, also_rgb=False):
    vals, states = set(), set()
    for _ in range(frames):
        h.run(1)
        vals.add(h.r16(SHADE4))
        states.add(h.r32(CB_STATE))
    try: h.screenshot(os.path.join(out, name + '.png'))
    except Exception: pass
    st = os.path.join(out, name + '.state')
    h.save_state(st)
    cells = h.read(h.r32(CELL_COLOURS), 0x2000)
    vdp = b''
    va = h.r32(VDP1_COPY) & 0x0FFFFFFF                  # VDP1 VRAM: read from the saved state (the host maps work RAM only)
    if 0x05C00000 <= va < 0x05C7E000:
        from beetle import load
        c = load(st)
        c = c[0] if isinstance(c, tuple) else c
        vdp = c.read_bytes(va, 0x2000)
    res = {'name': name, 'shade4': sorted(vals), 'cb_state': sorted(states), 'cells': cells, 'vdp1': vdp,
           'moves': move_cells(h), 'unit': turn_unit(h)}
    if also_rgb: res['cb_rgb'] = [h.r16(CB_RGB + 2 * k) for k in range(33)]
    return res


def fmt(v):
    r, g, b = rgb(v)
    return f'{v:04X}({r},{g},{b})'


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('cue'); ap.add_argument('state'); ap.add_argument('out')
    ap.add_argument('--cart', default='none'); ap.add_argument('--frames', type=int, default=20000)
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    h = T.host(a.cue, a.cart)
    h.load_state(open(a.state, 'rb').read())
    lines = [f'{a.cue}, from {a.state}']
    found, still = None, 0
    for f in range(a.frames):
        u = turn_unit(h)
        mv, _ = move_cells(h) if f % 10 == 0 else (0, 0)
        if f % 10 == 0 and u < 60 and mv:
            still += 10
            if still >= 60: found = f; break
        else:
            if f % 10 == 0: still = 0
        h.buttons = {PAD['B']} if (f % 20 in range(10, 13) and not (u < 60 and still)) else set()
        h.run(1)
    if found is None:
        lines.append(f'FAIL: no force member\'s move phase in {a.frames} frames'); print('\n'.join(lines))
        open(os.path.join(a.out, 'result.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n'); sys.exit(1)
    h.buttons = set()
    lines.append(f'frame {found}: unit {turn_unit(h)}\'s turn, its move range shown ({move_cells(h)[0]} move cells)')
    P = [phase(h, 'turn', a.out)]
    h.buttons = {SAT_B}; h.run(4); h.buttons = set(); h.run(30)
    P.append(phase(h, 'cursor', a.out))
    h.buttons = {SAT_C}; h.run(4); h.buttons = set(); h.run(30)
    P.append(phase(h, 'cdisplay', a.out, also_rgb=True))
    h.buttons = {SAT_B}; h.run(4); h.buttons = set(); h.run(90)
    P.append(phase(h, 'back', a.out))
    ok = True
    table = set(P[2].get('cb_rgb') or [])
    pal = {v for v in table if not grey(v)}          # the palette's colours no original glow has (blue / orange: all but level 0)
    for p in P:
        p['set'] = set(struct.unpack('>4096H', p['cells']))
    turn_only = P[0]['set'] - P[2]['set']
    cd_only = P[2]['set'] - P[0]['set']
    lines.append('phase     unit  CB_STATE      shade 4 (0x060489E8) colours over 60 frames            range cells (move, reach)')
    for p in P:
        lines.append(f'{p["name"]:9s} {p["unit"]:4d}  {",".join(f"{s:08X}" for s in p["cb_state"]):12s}  '
                     f'{" ".join(fmt(v) for v in p["shade4"][:6])}{" ..." if len(p["shade4"]) > 6 else ""}  {p["moves"]}')
    lines.append(f'CB_RGB (cdisplay): move 0-15 {" ".join(fmt(v) for v in P[2]["cb_rgb"][:16])}')
    lines.append(f'                   attack 0-16 {" ".join(fmt(v) for v in P[2]["cb_rgb"][16:])}')
    lines.append(f'cell colour buffer: {len(cd_only)} colours only in cdisplay (e.g. {" ".join(fmt(v) for v in sorted(cd_only)[:6])}), '
                 f'{len(turn_only)} only in turn (e.g. {" ".join(fmt(v) for v in sorted(turn_only)[:6])})')
    in_table = sorted(v for v in P[2]['set'] if v in pal)
    lines.append(f'  palette colours (CB_RGB entries no original glow has) in the buffer: turn {len(P[0]["set"] & pal)}, '
                 f'cursor {len(P[1]["set"] & pal)}, cdisplay {len(in_table)}, back {len(P[3]["set"] & pal)}')
    if P[0]['vdp1'] and P[2]['vdp1']:
        v0, v2 = set(struct.unpack('>4096H', P[0]['vdp1'])), set(struct.unpack('>4096H', P[2]['vdp1']))
        lines.append(f'VDP1 Gouraud copy: {len(v2 - v0)} colours only in cdisplay, of them {len([v for v in v2 - v0 if v in table])} '
                     f'CB_RGB entries; {len(v0 - v2)} only in turn')
    checks = [('turn: CB_STATE 0', P[0]['cb_state'] == [0]),
              ('turn: shade 4 grey (original glow)', all(grey(v) for v in P[0]['shade4'])),
              ('turn: no palette colour in the cell buffer', not (P[0]['set'] & pal)),
              ('cdisplay: CB_STATE CB_SHOW', CB_SHOW in P[2]['cb_state']),
              ('cdisplay: shade 4 a CB_RGB colour', all(v in table for v in P[2]['shade4'])),
              ('cdisplay: palette colours in the cell buffer', len(in_table) > 0),
              ('back: CB_STATE 0', P[3]['cb_state'] == [0]),
              ('back: shade 4 grey again', all(grey(v) for v in P[3]['shade4'])),
              ('back: no palette colour in the cell buffer', not (P[3]['set'] & pal))]
    for n, c in checks:
        lines.append(f'  {"ok  " if c else "FAIL"} {n}')
        ok &= c
    lines.append('PASS' if ok else 'FAIL')
    print('\n'.join(lines))
    open(os.path.join(a.out, 'result.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')
    sys.exit(0 if ok else 1)


if __name__ == '__main__':
    main()
