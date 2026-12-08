"""Two units on one battle-map cell, and the game's own battle save (shc2, 7 Dec 2026; P0 of the shared-cell plan
Work/runs/agents/2026-12-07_shc1_plan.md, section 4): does a loaded battle save keep two units on one cell?

    python -I emu/stack_cell_probe.py IMAGE.cue OUT --save BRAM:NAME --mover 47 --target 31 [--over] [--cap 20000]

BRAM: a file of Work/incoming/saves_2026-11-02 (the owner's real S3 saves), NAME the save in it. The file is put as it is in the
internal backup RAM (emu/config_page_play.py's harness), Continue, the battle resumes (REAL). Then:
 1. every unit's record read (cell +0x7C / +0x7D / +0x7E, HP +0x82, movement type +0x51) and the occupancy map OCC (the pointer at
    0x0607B9F0, 64 x 64 ids);
 2. SYNTHETIC: the mover's record cell (+0x7C, +0x7D, +0x7E) is made the target's, in RAM, at a force member's move phase (the game
    never does this itself: nothing in it allows a second unit on a cell yet);
 3. the game's own rebuild of the occupancy map is waited for (the player's Attack command: x007_command_range -> X012 export 13,
    which calls x012_occ_build): the cell's id read: ONE id, the second unit missing from the map;
 4. Save from the battle map's menu (config_page_play.save_from_map_menu), the saved file read back out of the memory (the records
    in it), a power cycle (a new core on the memory), Continue: both records' cells read, the map rebuilt and read again.
Prints one line per fact; OUT/report.txt."""
import os, sys, struct, argparse, types
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'tools'))
for _d in ('data', 'disc', 'text'): sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'tools', _d))
import config_page_play as C
import game_lockstep as G
import save_unified as U
import sf3save

CHARS, MONS, OCC_PTR = 0x06033BE0, 0x0602BAA0, 0x0607B9F0
lines = []


def say(t):
    lines.append(t); print(t, flush=True)


def rec(u): return CHARS + 0xB0 * u if u < 0x80 else MONS + 0xB0 * u


def units(h):
    """{id: (x, height, y, hp, mv, side, on_field)} of the force and the monsters"""
    d = {}
    for u in list(range(60)) + list(range(0x80, 0xBC)):
        b = h.read(rec(u), 0xB0)
        if b[0x99]: d[u] = (b[0x7C], b[0x7D], b[0x7E], struct.unpack_from('>h', b, 0x82)[0], b[0x51], b[0x97])
    return d


def occ(h):
    p = h.r32(OCC_PTR)
    if not 0x06000000 <= p < 0x06100000: return p, None
    return p, h.read(p, 4096)


def occ_at(h, x, y):
    p, m = occ(h)
    return None if m is None else m[y * 64 + x]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('cue'); ap.add_argument('out'); ap.add_argument('--save', required=True)
    ap.add_argument('--mover', type=int, required=True); ap.add_argument('--target', type=int, required=True)
    ap.add_argument('--over', action='store_true'); ap.add_argument('--cap', type=int, default=20000)
    a = ap.parse_args()
    a.out = os.path.abspath(a.out); os.makedirs(a.out, exist_ok=True)
    fname, name = a.save.split(':')
    stored, data = G.raw_records(os.path.join(C.WORK, 'incoming', 'saves_2026-11-02', fname))[name]
    save = [f for f in U.bram_files(G.bkr(stored)) if f['name'].startswith('SFORCE33')][0]
    scene = struct.unpack_from('>H', save['data'], 0xC + 0x10)[0]
    say(f"REAL save: the owner's {fname} {name} (scene {scene}, battle {struct.unpack_from('>H', save['data'], 0xC + 0x18)[0]:#x}); image {os.path.basename(a.cue)}")
    files = [(save['name'].encode(), save['comment'], save['date'], save['data'])]
    ns = types.SimpleNamespace(cue=a.cue, out=a.out)
    x032 = C.module_bytes(a.cue, 'X032.BIN')
    r = C.continue_battle(ns, files, 'b1', scene)
    if r is None: say('FAIL: the battle did not resume'); return fin(a)
    h = r.h
    m = C.to_move_phase(r)
    say(f'a force member\'s move phase: unit {C.turn_unit(r):#x}, frame +{m}')
    if m is None: return fin(a)
    u0 = units(h)
    mv, tg = u0[a.mover], u0[a.target]
    say(f'REAL (before the plant): mover {a.mover} cell ({mv[0]},{mv[2]}) height {mv[1]} HP {mv[3]} movement type {mv[4]}; target {a.target} cell ({tg[0]},{tg[2]}) height {tg[1]} HP {tg[3]} type {tg[4]}; {len(u0)} units on the field')
    p, om = occ(h)
    say(f'occupancy map pointer {p:#010x}: ' + ('not a RAM address' if om is None else f'ids at the two cells: mover {om[mv[2] * 64 + mv[0]]:#x}, target {om[tg[2] * 64 + tg[0]]:#x}; {sum(1 for v in om if v != 0xFF)} cells occupied'))
    r.shot('real_before')
    # ---- 2. the plant (SYNTHETIC) --------------------------------------------------------------------------------------
    tr = h.read(rec(a.target), 0xB0)
    h.write(rec(a.mover) + 0x7C, tr[0x7C:0x7F])
    say(f'SYNTHETIC: unit {a.mover}\'s record cell (+0x7C..+0x7E) set to unit {a.target}\'s: ({tr[0x7C]}, h {tr[0x7D]}, {tr[0x7E]}); its object (sprite) not moved')
    # ---- 3. the game's own rebuild: the player's Attack command -------------------------------------------------------------
    stale = occ_at(h, tr[0x7C], tr[0x7E])
    say(f'the map before the game rebuilds it: id at the cell {stale:#x} (the target\'s own: {a.target:#x})')
    seen = set()
    for step, (btn, w) in enumerate((('B', 60), ('B', 90))):       # confirm on the unit: the command menu; confirm on its first entry
        r.tap(btn, w)
        v = occ_at(h, tr[0x7C], tr[0x7E]); seen.add(v)
        r.shot(f'cmd_{step}')
    r.run(120)
    v = occ_at(h, tr[0x7C], tr[0x7E]); seen.add(v)
    say(f'after the Attack command (x012_collect -> x012_occ_build): id at the stacked cell {v:#x}; values seen {sorted(hex(x) for x in seen)}')
    p, om = occ(h)
    ids = sorted(set(om)) if om else None
    say(f'ids present in the map: mover {a.mover in (ids or [])}, target {a.target in (ids or [])}; {sum(1 for x in om if x != 0xFF) if om else None} cells occupied (units on the field {len(u0)})')
    r.tap('A', 40); r.tap('A', 40); r.run(60)          # cancel back to the map
    # ---- 4. the game's Save ----------------------------------------------------------------------------------------------
    before = {n: f_['data'] for n, f_ in r.bram().items()}
    saved = C.save_from_map_menu(r, before, x032, over=a.over)
    say(f'the battle map menu\'s Save wrote a file: {saved}')
    if not saved: r.shot('nosave'); return fin(a)
    now = r.bram()
    for n, f_ in now.items():
        if n.startswith(('SFORCE33', 'SF3DEF', 'SF3SYNC')):
            say(f'  memory file {n}: {len(f_["data"])} bytes')
    u1 = units(h)
    raw = r.bram_raw()
    r.close()
    # ---- the power cycle and Continue --------------------------------------------------------------------------------------
    r2 = C.continue_battle(ns, [], 'b2', scene, raw)
    if r2 is None: say('FAIL: Continue of the new save did not resume the battle'); return fin(a)
    h2 = r2.h
    m2 = C.to_move_phase(r2)
    u2 = units(h2)
    mv2, tg2 = u2.get(a.mover), u2.get(a.target)
    say(f'AFTER the load: unit {a.mover} cell {(mv2[0], mv2[2], mv2[1]) if mv2 else None}, unit {a.target} cell {(tg2[0], tg2[2], tg2[1]) if tg2 else None}; units on the field {len(u2)}; move phase {m2}')
    same = mv2 and tg2 and mv2[0] == tg2[0] and mv2[2] == tg2[2]
    say(f'RESULT: the two units are on one cell after the load: {bool(same)}')
    diff = [(k, u1[k], u2.get(k)) for k in u1 if u2.get(k) is None or u1[k][:3] != u2[k][:3]]
    say(f'units whose cell differs from the one at the save: {diff[:8]} ({len(diff)})')
    p, om = occ(h2)
    cx, cy = (tg2[0], tg2[2]) if tg2 else (0, 0)
    say(f'occupancy map after the load (before any list): pointer {p:#010x}, id at the cell {None if om is None else hex(om[cy * 64 + cx])}')
    r2.tap('A', 40); r2.tap('B', 60); r2.tap('B', 90); r2.run(120)
    p, om = occ(h2)
    say(f'after the Attack command again: id at the cell {None if om is None else hex(om[cy * 64 + cx])}')
    r2.shot('after_load'); r2.close()
    return fin(a)


def fin(a):
    open(os.path.join(a.out, 'report.txt'), 'w').write('\n'.join(lines) + '\n')
    return 0


if __name__ == '__main__':
    sys.exit(main())
