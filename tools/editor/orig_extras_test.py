"""A battle's extras on an original disc (docs/BATTLE_EDITOR_ORIGINAL.md "Light, weather, a unit's stats"): one of
the disc's battles given a unit with stats of its own, a light (the screen's tint, the map light's brightness, tint and
direction) and weather, the image built, the battle played in Beetle from the disc's Run in game state: the unit's
record against a twin of the same monster, the light table, the screen's colour and the weather's job after
deployment, again after the first combat scene (the field set up again: nothing doubled), and the screen's colour
after a forced win (taken off, or the next scene would keep it). Screenshots on the field.

    python -I tools/editor/orig_extras_test.py OUT [--disc S3|PD|S2|S1] [--row N] [--weather rain|snow|storm]
"""
import os, sys, json, struct, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))

ROW = {'S3': 4, 'PD': 4, 'S2': 7, 'S1': None}            # each disc's first battle (S1: its first listed)
JOBS = {'S3': 0x06024340, 'PD': 0x06024310, 'S2': 0x060241C0, 'S1': 0x06022980}   # 1ST's frame jobs (20 x {fn, state, level})


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('out'); ap.add_argument('--disc', default='S3', choices=sorted(ROW))
    ap.add_argument('--row', type=int); ap.add_argument('--weather', default='rain')
    a = ap.parse_args()
    out, disc = os.path.abspath(a.out), a.disc
    row = a.row or ROW[disc]
    os.makedirs(out, exist_ok=True)
    os.environ['SF3_ORIG_PROJECT'] = os.path.join(out, 'proj'); os.environ['SF3_ORIG_OUT'] = os.path.join(out, 'img')
    for d in ('tools/disc', 'tools/text', 'tools/editor', 'tools/scenes', 'emu'): sys.path.insert(0, os.path.join(ROOT, d))
    import original, build_scenes
    from libretro_host import Host
    from state_patch import load_blob, patch, gfs_dir_writes
    src = original.Source(disc)
    row = row or src.battles()[0]['row']
    at = build_scenes.EXTRAS_AT[disc]
    name, x1 = src.x1(row)
    # the units as X012 numbers them; the first monster placed twice: one of them gets its own stats
    units, u = [], 0x80
    for t, off in original.disc_tables(disc, x1):
        for i in range(struct.unpack_from('>h', x1, off)[0]):
            so = off + 0x0A + 0x34 * i; m, x = struct.unpack_from('>hh', x1, so)
            if m < 0 or m == 0x5B or x == -1: continue
            units.append((u, t, i, m, x1[so + 13] & 0x7F)); u += 1
    on = [q for q in units if q[4] <= 1]
    pick = next(q for q in on if sum(1 for p in on if p[3] == q[3]) > 1)
    twin = next(p for p in on if p[3] == pick[3] and p != pick)
    row_ = original.monster_rows(src)[pick[3]]
    own = {'hp': struct.unpack_from('>H', row_, 0)[0], 'level': row_[3], 'attack': row_[4], 'agility': row_[6], 'move': row_[7]}
    want = {'hp': own['hp'] * 3, 'level': min(99, own['level'] + 10), 'attack': own['attack'] + 15, 'agility': own['agility'] + 5,
            'move': min(15, own['move'] + 1)}
    light = {'screen': [-40, -40, 24], 'level': 85, 'tint': [0, 0, 2], 'angles': [40, 120]}   # night (editor.js)
    bt = {'slots': {f'{pick[1]}:{pick[2]}': {'stats': want}}, 'light': light, 'weather': a.weather}
    original.write(disc, {'battles': {str(row): {'battle': bt}}})
    res = original.build(disc)
    rep = {'disc': disc, 'row': row, 'file': name, 'unit': f'{pick[0]:#x}', 'twin': f'{twin[0]:#x}',
           'monster': f'{pick[3]:#x}', 'own': own, 'want': want, 'build': res['output'].splitlines()[-3:]}
    print(json.dumps(rep, indent=1), flush=True)
    if not res['ok']: return
    img = res['image']
    blob = load_blob(original.STATES[disc])
    blob = patch(blob, gfs_dir_writes(blob, img + ' (Track 1).bin')[1])
    h = Host(); h.load_game(img + '.cue'); h.load_state(blob); h.run(2)
    for r_, data in original.table_rows(disc, src).items(): h.write(h.r32(original.TABLE_PTR[disc]) + 16 * r_, data)
    gs = h.r32(original.gs_ptr(disc))
    rec = lambda u: gs + (0x2F90 if u < 0x80 else -0x51B0) + 0xB0 * u
    scene = lambda: struct.unpack('>HH', h.read(gs + 0x10, 4))
    flag = lambda f: h.read(gs + 0x350 + (f >> 3), 1)[0] >> (f & 7) & 1
    base = lambda: list(struct.unpack('>3h', h.read(at['FADE_BASE'], 6)))
    shown = lambda: list(struct.unpack('>3h', h.read(at['FADE_BASE'] - 0x1A, 6)))     # the fade's target
    tab = lambda: list(struct.unpack('>32H', h.read(at['LIGHT_TAB'], 64)))
    ang = lambda: list(struct.unpack('>2h', h.read(at['LIGHT_ANG'], 4)))
    code = (original.SCENE_END - 0x1000, original.SCENE_END)
    job = lambda: any(code[0] <= h.r32(JOBS[disc] + 8 * k) < code[1] for k in range(20))
    def wait(cond, frames):
        for i in range(0, frames, 10):
            h.run(10)
            if cond(): return i + 10
            if i % 40 == 0 and flag(0x116): h.hold('B', 4, 4)           # through cutscene lines
        return None
    if disc in original.SWITCH:
        rep['entered'] = original.enter_switch(h, disc, row, 1)
    else:
        for tries in range(6):
            h.write(gs + 0x10, struct.pack('>HH', row, 1)); h.write(h.r32(0x0602A06C) + 4, struct.pack('>I', 999))
            if wait(lambda: h.r32(h.r32(0x0602A06C) + 4) != 999, 600): break
            h.hold('B', 4, 4)
    rep['placed_after'] = wait(lambda: any(h.read(rec(u) + 0x99, 1)[0] for u in range(0x80, 0xBC)), 12000)
    calm = 0                                             # the story's intro tapped through: 120 frames without a cutscene
    for i in range(600):
        h.run(10)
        calm = 0 if flag(0x116) else calm + 10
        if calm >= 120: break
        if i % 4 == 3: h.hold('B', 4, 4)
    h.run(60)
    def unit(u):
        q = h.read(rec(u), 0xB0)
        return {'hp': struct.unpack_from('>h', q, 0x10)[0], 'cur_hp': struct.unpack_from('>h', q, 0x82)[0], 'level': q[0x13],
                'attack': q[0x14], 'cur_attack': q[0x85], 'agility': q[0x16], 'move': q[0x17], 'mark': q[0x0E], 'id': q[0x78]}
    rep['after_deploy'] = {'unit': unit(pick[0]), 'twin': unit(twin[0]), 'base': base(), 'shown': shown(), 'angles': ang(), 'job': job(),
                           'table': [f'{c:04X}' for c in tab()[:8]]}
    first = tab()
    h.screenshot(os.path.join(out, f'{disc}_{row}_field.png'))
    lead = h.read(gs + 0x100, 1)[0]
    force = [c for c in range(60) if h.read(rec(c) + 0x99, 1)[0]]
    for c in force: h.write(rec(c) + 0x96, b'\x01')         # the force played by the AI: combat scenes come
    for c in force:                                      # (the test's own: 999 HP, so nobody falls and the battle goes on)
        h.write(rec(c) + 0x10, struct.pack('>h', 999)); h.write(rec(c) + 0x82, struct.pack('>h', 999))
    seen_off, back = None, None
    top = lambda c: struct.unpack('>h', h.read(rec(c) + 0x10, 2))[0]
    for k in range(800):
        h.run(30)
        for c in force:                                  # nobody of the force falls (a lost battle ends the test)
            if 0 < struct.unpack('>h', h.read(rec(c) + 0x82, 2))[0] < top(c): h.write(rec(c) + 0x82, struct.pack('>h', top(c)))
        if seen_off is None and not job(): seen_off = k
        if seen_off is not None and job(): back = k; break
        if k % 4 == 3: h.hold('B', 4, 4)
    h.run(200)
    rep['after_combat'] = {'job_left_at': seen_off, 'back_at': back, 'base': base(), 'angles': ang(),
                           'table_same': tab() == first, 'unit': unit(pick[0])}
    h.screenshot(os.path.join(out, f'{disc}_{row}_after_combat.png'))
    row_now = scene()[0]
    for k in range(150):                                 # every hostile monster down: the battle won
        for u in range(0x80, 0xBC):
            if struct.unpack('>h', h.read(rec(u) + 0x82, 2))[0] > 0 and h.read(rec(u) + 0x97, 1)[0] != 0:
                h.write(rec(u) + 0x82, struct.pack('>h', 0))
        hp, top = struct.unpack('>h', h.read(rec(lead) + 0x82, 2))[0], struct.unpack('>h', h.read(rec(lead) + 0x10, 2))[0]
        if 0 < hp < top: h.write(rec(lead) + 0x82, struct.pack('>h', top))
        h.run(60)
        if scene()[0] != row_now: break
        if k % 3 == 2: h.hold('B', 4, 4)
    h.run(600)
    rep['after_battle'] = {'scene': list(scene()), 'base': base(), 'job': job()}
    h.screenshot(os.path.join(out, f'{disc}_{row}_after_battle.png'))
    h.close()
    d, t = rep['after_deploy'], rep['after_combat']
    rep['ok'] = (d['unit']['hp'] == want['hp'] and d['unit']['level'] == want['level'] and d['unit']['agility'] == want['agility']
                 and d['unit']['move'] == want['move'] and d['twin']['hp'] == own['hp'] and d['unit']['mark'] == 0xA5
                 and d['base'] == light['screen'] and d['shown'] == light['screen'] and d['job'] and t['table_same'] and t['base'] == light['screen']
                 and t['back_at'] is not None and rep['after_battle']['base'] == [0, 0, 0])
    print(json.dumps({k: rep[k] for k in ('after_deploy', 'after_combat', 'after_battle', 'ok')}, indent=1))
    json.dump(rep, open(os.path.join(out, f'{disc}_{row}.json'), 'w'), indent=1)


if __name__ == '__main__':
    main()
