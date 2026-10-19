"""ai_state.py save F            : test_aiflags (bank 4 scene 6) AI vs AI as aitest.py, to frame F; saves the state
   ai_state.py run F POKES N     : from the saved state at F, apply POKES (JSON {"slot": {"flags": .., "param": ..},
                                  "unit": {"0x1": {"cell": [x, y]}, "0x85": {"af": 1}}}) and run N frames; prints
                                  0x85's cell, +0x74 target byte and every hero HP change
The slot is table 3 slot 17 (unit 0x85) of the built _ZS4006.BIN, in RAM at 0x0605E000 + its offset."""
import os, sys, struct, json
R = r'P:/Projects/Modding - SF3 Project/SF3Sync/sf3sync'
ARGS = sys.argv[1:]
sys.argv = ['server.py']
sys.path.insert(0, R + '/tools/editor'); sys.path.insert(0, R + '/emu'); sys.path.insert(0, R + '/tools/scenes')
import server, build_scenes
W = server.WORK; img = os.path.join(W, 'images', 'editor'); OUT = os.path.join(W, 'runs', 'aistate'); os.makedirs(OUT, exist_ok=True)
from libretro_host import Host
from state_patch import load_blob, upgrade
import smoke_scenes
x1 = open(os.path.join(W, 'scenes', 'mod', '_ZS4006.BIN'), 'rb').read()
off = dict(build_scenes.battle_tables(x1))[3]
SLOT = 0x0605E000 + off + 0x0A + 0x34 * 17
def rec(i): return (0x0602BAA0 if i >= 0x80 else 0x06033BE0) + 0xB0 * i
h = Host(); h.load_game(img + '.cue')
mode, F = ARGS[0], int(ARGS[1])
spath = os.path.join(OUT, f's{F}.state')
def step(f):                                   # aitest's per-frame input and hero AI switch
    h.buttons = {0} if f % 20 in range(10, 14) else set(); h.run(1)
    if f % 30 == 0:
        for i in range(60):
            r = rec(i)
            if h.read(r, 1)[0] and h.read(r + 0x99, 1)[0] and h.read(r + 0x97, 1)[0] == 0: h.write(r + 0x96, b'\x01')
if mode == 'save':
    blob = upgrade(load_blob(os.path.join(W, 'states', 'GS-9203_V1.001 b10.state4')), os.path.join(W, 'build', 'sf3x'), debug=True, image=img + ' (Track 1).bin', verbose=False)
    h.load_state(blob); h.run(2)
    gs = h.r32(0x0602A054)
    def go(s): h.write(gs + 0x10, struct.pack('>HH', s, 0)); h.write(h.r32(0x0602A06C) + 4, struct.pack('>I', 999))
    go(0x1CE); h.run(900)
    h.load_state(smoke_scenes.join_force(h.state_bytes(), [0, 1, 2, 3, 4, 5, 6, 8])); h.run(2)
    go(6); h.run(2)
    marks = [F] + [int(x) for x in os.environ.get('MORE', '').split(',') if x]
    for f in range(max(marks) + 1):
        if f in marks:
            ok = h.r32(0x06070108) == 0xD001402B and h.r32(0x06070110) == 0x06070384
            open(os.path.join(OUT, f's{f}.state'), 'wb').write(h.state_bytes()); print('saved', f, 'X012 resident', ok, flush=True)
        step(f)
    print('saved', spath, 'slot', hex(SLOT), 'monster', hex(struct.unpack('>h', h.read(SLOT, 2))[0]), 'flags', hex(struct.unpack('>H', h.read(SLOT + 48, 2))[0]))
else:
    pokes, N = json.loads(ARGS[2]), int(ARGS[3])
    h.load_state(open(spath, 'rb').read())
    s = pokes.get('slot', {})
    if 'flags' in s: h.write(SLOT + 48, struct.pack('>H', int(str(s['flags']), 0)))
    if 'param' in s: h.write(SLOT + 50, struct.pack('>h', int(str(s['param']), 0)))
    for u, p in pokes.get('unit', {}).items():
        r = rec(int(u, 0))
        if 'cell' in p: h.write(r + 0x7C, struct.pack('>hh', p['cell'][0] << 8, p['cell'][1] << 8))
        if 'af' in p: h.write(r + 0xAF, bytes([int(str(p['af']), 0) & 0xFF]))
        if 'hp' in p: h.write(r + 0x82, struct.pack('>h', p['hp']))
    for a, hx in pokes.get('code', {}).items(): h.write(int(a, 0), bytes.fromhex(hx))   # e.g. return 0: 000BE000
    hp = {i: struct.unpack('>h', h.read(rec(i) + 0x82, 2))[0] for i in range(60) if h.read(rec(i) + 0x99, 1)[0]}
    last = None
    for f in range(F, F + N):
        step(f)
        if f % 5 == 0:
            x, y = struct.unpack('>hh', h.read(rec(0x85) + 0x7C, 4)); t = h.read(rec(0x85) + 0x74, 1)[0]
            cur = (round(x / 256, 1), round(y / 256, 1), t)
            if cur != last: print(f'f{f}: 0x85 at {cur[0]},{cur[1]} target byte {t:#x}'); last = cur
            for i in list(hp):
                v = struct.unpack('>h', h.read(rec(i) + 0x82, 2))[0]
                if v != hp[i]: print(f'f{f}: hero {i:#x} hp {hp[i]} -> {v}'); hp[i] = v
