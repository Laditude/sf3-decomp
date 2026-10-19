"""ai_turn.py UNIT: one AI turn of UNIT in sh2emu on aistate/s4600 (X012 export 6, then ai_decide), with slot flag variants;
prints the strategies the trace passed and the action record (16 words)"""
import sys, struct
sys.path.insert(0, r'P:/Projects/Modding - SF3 Project/SF3Sync/sf3sync/emu')
from beetle import load
import os
STATE = os.environ.get('STATE', r'P:/Projects/Modding - SF3 Project/Work/runs/aistate/s4600.state')
U = int(sys.argv[1], 0)
ACT, CTX = 0x002E8000, 0x002EA000
KEYS = {0x06078D48: 'weapon', 0x06078F10: 'spell', 0x06079520: 'magic', 0x0607AEC8: 'planner', 0x0607A284: 'move_and_act',
        0x060781CC: 'follow', 0x06078104: 'order_target', 0x0607A13C: 'approach', 0x0607A538: 'cut2000', 0x0607A548: 'cut4000'}
def w16(c, a, v):
    for k, b in enumerate(struct.pack('>H', v & 0xFFFF)): c.wb(a + k, b)
def r16(c, a): return (c.rb(a) << 8) | c.rb(a + 1)
def stub0(cpu): cpu.r[0] = 0
def run(flags, param, label, setflag=None):
    c, _ = load(STATE)
    c.stubs[0x060111C0] = stub0
    slot = c.call(0x06075818, U)
    w16(c, slot + 48, flags); w16(c, slot + 50, param)
    if setflag is not None: c.wb(0x06030FA0 + (setflag >> 3), c.rb(0x06030FA0 + (setflag >> 3)) | 1 << (setflag & 7))
    for a in range(ACT, ACT + 64): c.wb(a, 0)
    for a in range(CTX, CTX + 0x300): c.wb(a, 0)
    for k, b in enumerate(struct.pack('>I', ACT)): c.wb(CTX + 0xC8 + k, b)
    c.call(0x06070048, U, 0x060B9000, 0x060BA000, 0x060B6000)
    c.trace = []
    r = c.call(0x06070108, U, 0x060BA000, 0x060B6000, ACT, stack_args=(CTX,))
    tr = c.trace; c.trace = None
    seen = []
    for p in tr:
        if p in KEYS and (not seen or seen[-1] != KEYS[p]): seen.append(KEYS[p])
    print(f'{label:26s} slot {slot:#x} ret {r & 0xFFFF:#x} {seen[:12]} act {[hex(r16(c, ACT + 2 * k)) for k in range(16)]}', flush=True)
for spec in sys.argv[2:]:
    f, p, *rest = spec.split(':')
    run(int(f, 0), int(p, 0), spec, int(rest[0], 0) if rest else None)
