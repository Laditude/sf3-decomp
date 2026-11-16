"""Combat smoke test: ported battles played AI against AI, counting combat scenes and catching faults.

    python -I combat_test.py IMAGE STATE BUILD_OUT ROWS [--frames 12000] [--portal 0x1C8]
                             [--join 0,1,2,...] [--out DIR]

IMAGE: a unified image without extension (e.g. WORK/images/unified8). STATE: an S3 Beetle state
(Work/states/GS-9203_V1.001 b10.state4). BUILD_OUT: the test-roster patcher folder the state is
upgraded with. ROWS: scene rows of the portal's bank, comma-separated.

For each row: the portal's bank is entered, the --join characters form the force (smoke_scenes.py
join_force), the scene is loaded by number, and every 30 frames the force's deployed units get the
AI-controlled flag (record +0x96, as S3's side-0 guests), so both sides fight without menus;
confirm is tapped every 20 frames for the dialogue. A combat scene is X014's model-load state
machine (0x0609A524) leaving 0 (X014 stays in memory for the whole battle). A fault is the master
CPU in 1ST's error loops or outside work RAM / cartridge. Screenshots of the first three combat
scenes (+60 and +300 frames) and every 2000 frames go to --out.
"""
import os, sys, struct, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from state_patch import load_blob, upgrade, offsets
from libretro_host import Host
import smoke_scenes
import crash_handlers

X014_BASE, X014_STATE = 0x06088000, 0x0609A524


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('image'); ap.add_argument('state'); ap.add_argument('build'); ap.add_argument('rows')
    ap.add_argument('--frames', type=int, default=12000); ap.add_argument('--portal', type=lambda v: int(v, 0), default=0x1C8)
    ap.add_argument('--join', default='0,1,2,3,4,5,6,8,9,10,11,12'); ap.add_argument('--out', default='combat_out')
    ap.add_argument('--x014', help='S3 X014.BIN (default: WORK/S3/X014.BIN next to the image folder)')
    ap.add_argument('--shots', type=int, default=3, help='combat scenes to capture')
    ap.add_argument('--times', default='60,300', help='frames after a combat scene starts to capture')
    ap.add_argument('--states', action='store_true', help='also save a state at each capture')
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    x014 = a.x014 or os.path.join(os.path.dirname(os.path.dirname(a.image)), 'S3', 'X014.BIN')
    head = open(x014, 'rb').read()[:16]
    blob = upgrade(load_blob(a.state), a.build, debug=True, image=a.image + ' (Track 1).bin', verbose=False)
    h = Host(); h.load_game(a.image + '.cue'); h.load_state(blob); h.run(2)
    gs = h.r32(0x0602A054)
    def go(s): h.write(gs + 0x10, struct.pack('>HH', s, 0)); h.write(h.r32(0x0602A06C) + 4, struct.pack('>I', 999))
    go(a.portal); h.run(600)
    h.load_state(smoke_scenes.join_force(h.state_bytes(), [int(x) for x in a.join.split(',')])); h.run(2)
    base = h.state_bytes()
    def mpc():
        st = h.state_bytes()
        if st[:7] == b'RASTATE':
            p = 8
            while p + 8 <= len(st):
                t_, ln = st[p:p + 4], struct.unpack('<I', st[p + 4:p + 8])[0]
                if t_ == b'MEM ': st = st[p + 8:p + 8 + ln]; break
                p += 8 + ((ln + 7) & ~7)
        o = offsets(st); ad, n = o[('SH2-M', 'PC')]; return struct.unpack_from('<I', st, ad)[0]
    total = faults = 0
    times = {int(x) for x in a.times.split(',')}
    for row in [int(x) for x in a.rows.split(',')]:
        h.load_state(base); h.run(2); go(row)
        combats, in_c, first, fault, shots = 0, False, None, None, []
        for f in range(a.frames):
            h.buttons = {0} if f % 20 in range(10, 14) else set(); h.run(1)
            if f % 30 == 0:
                for i in range(60):                          # the force's deployed units: AI-controlled
                    r = 0x06033BE0 + 0xB0 * i
                    if h.read(r, 1)[0] and h.read(r + 0x99, 1)[0] and h.read(r + 0x97, 1)[0] == 0:
                        h.write(r + 0x96, b'\x01')
            if f % 2000 == 1999: h.screenshot(os.path.join(a.out, f'r{row}_{f + 1}.png'))
            if f % 10 == 0:
                st = h.r32(X014_STATE) if h.read(X014_BASE, 16) == head else None
                c = st is not None and st != 0 and st < 0x01000000 and not st & 0xFFFF
                if c and not in_c:
                    combats += 1; shots.append(f)
                    if first is None: first = f
                if shots and len(shots) <= a.shots and f - shots[-1] in times:
                    h.screenshot(os.path.join(a.out, f'r{row}_combat{len(shots)}_{f - shots[-1]}.png'))
                    if a.states: h.save_state(os.path.join(a.out, f'r{row}_combat{len(shots)}_{f - shots[-1]}.state'))
                in_c = c
            if f % 50 == 0 or f == a.frames - 1:
                pc = mpc()
                if 0x0601056C <= pc <= 0x060105A0 or 0x06010610 <= pc <= 0x06010636 or \
                        any(lo <= pc <= hi for lo, hi in crash_handlers.handler_ranges(h.read)) or \
                        not (0x06000000 <= pc < 0x06100000 or 0x02000000 <= pc < 0x02800000):
                    fault = (f, pc); break
        total += combats; faults += bool(fault)
        print(f'row {row}: {combats} combat scenes' + (f' (first at frame {first})' if first is not None else '') + ', '
              + (f'FAULT at frame {fault[0]} pc {fault[1]:08X}' if fault else f'ran {a.frames} frames'), flush=True)
    print(f'{total} combat scenes, {faults} faults')
    h.close()


if __name__ == '__main__':
    main()
