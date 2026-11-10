"""New battles on an original disc, every base at once (docs/BATTLE_EDITOR_ORIGINAL.md "Checked"): each battle of the
disc copied into its free rows (S3 four at a time, the PD one), led in from a known exit, the image built, and each
copy played in Beetle from the disc's Run in game state as Run in game plays it: its id, the units on the field, the
monsters that count for victory and where they are (a counting monster off the field or off the active front can't be
reached: the copy can't be won), a screenshot; then a forced win (the force played by the AI, every counting monster
at 0 HP: the scene and the won flag after) and, for the bases given with --lost, a forced loss. The first image is
also booted cold, to see the disc itself carry the new rows and the moved files.

    python -I tools/editor/orig_test.py OUT [--disc S3|PD] [--bases 4,5,...] [--lost 6,20]   -> OUT/report.json, *.png

S3: led in from Foothill Village's door (row 56 exit 4: won -> Foothill Indoors 57.1, lost -> back at 56.5). S2: from
Saraband Docks' exit 2 (row 47: won -> the West District 48.14, lost -> back at the docks 47.2). PD: from
Special Battle 1's victory (row 4 exit 1: won -> Special Battle 2, 5.1; lost -> where battle 1's defeat goes, battle
prep 23.4). OUT gets its own project (OUT/proj) and images (OUT/img): the editor's project and image are not touched.
"""
import os, sys, json, struct, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))

CASE = {'S3': dict(frm={'scene': 56, 'exit': 4}, won=(57, 1), lost=(56, 5), way_in_file='X1FUTTO.BIN'),
        'PD': dict(frm={'scene': 4, 'exit': 1}, won=(5, 1), lost=(23, 4), way_in_file='X1BTLP01.BIN'),
        'S2': dict(frm={'scene': 47, 'exit': 2}, won=(48, 14), lost=(47, 2), way_in_file='X1SNIOKI.BIN')}


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('out'); ap.add_argument('--disc', default='S3', choices=sorted(CASE))
    ap.add_argument('--bases', default=''); ap.add_argument('--lost', default='')
    a = ap.parse_args()
    out, disc, case = os.path.abspath(a.out), a.disc, CASE[a.disc]
    os.environ['SF3_ORIG_PROJECT'] = os.path.join(out, 'proj'); os.environ['SF3_ORIG_OUT'] = os.path.join(out, 'img')
    for d in ('tools/disc', 'tools/text', 'tools/editor', 'tools/scenes', 'emu'): sys.path.insert(0, os.path.join(ROOT, d))
    import original
    from libretro_host import Host
    from state_patch import load_blob, patch, gfs_dir_writes
    src = original.Source(disc)
    bases = [int(b) for b in a.bases.split(',') if b] or [b['row'] for b in src.battles()]
    lost = {int(b) for b in a.lost.split(',') if b}
    report = {}
    rp = os.path.join(out, 'report.json')
    if os.path.exists(rp): report = json.load(open(rp))
    # X002's data from the game state (S3 0x06030C50; the PD's 0x920 lower): flags +0x350, records (server.Preview)
    rec_at = lambda gs, u: gs + (0x2F90 if u < 0x80 else -0x51B0) + 0xB0 * u

    def play(img, row, mode, base):
        blob = load_blob(original.STATES[disc])
        blob = patch(blob, gfs_dir_writes(blob, img + ' (Track 1).bin')[1])
        h = Host(); h.load_game(img + '.cue'); h.load_state(blob); h.run(2)
        for r_, data in original.table_rows(disc, src).items(): h.write(h.r32(original.TABLE_PTR[disc]) + 16 * r_, data)
        gs = h.r32(0x0602A054)
        flag = lambda f: h.read(gs + 0x350 + (f >> 3), 1)[0] >> (f & 7) & 1
        scene = lambda: struct.unpack('>HH', h.read(gs + 0x10, 4))
        req = lambda: h.r32(h.r32(0x0602A06C) + 4)
        rec = lambda u: rec_at(gs, u)
        bid = lambda: struct.unpack('>h', h.read(gs + 0x18, 2))[0]
        def wait(cond, frames, tap=True):
            for i in range(0, frames, 10):
                h.run(10)
                if cond(): return i + 10
                if tap and i % 40 == 0 and flag(0x116): h.hold('B', 4, 4)        # through cutscene lines
            return None
        # the copy's inert monsters (slot +48 flag 0x40: X007 leaves them out of the victory count), numbered as X012
        # deploys them (0x80 on in table order, slots with a monster and a cell)
        cx1 = open(os.path.join(os.path.dirname(img), 'files', src.file(row)[0]), 'rb').read()
        inert, u_, slot_ids = set(), 0x80, {}
        for t_, off_ in original.disc_tables(disc, cx1):
            for i_ in range(struct.unpack_from('>h', cx1, off_)[0]):
                so_ = off_ + 0x0A + 0x34 * i_; m_, x_ = struct.unpack_from('>hh', cx1, so_)
                if m_ < 0 or m_ == 0x5B or x_ == -1: continue
                if struct.unpack_from('>H', cx1, so_ + 48)[0] & 0x40: inert.add(u_)
                slot_ids[u_] = m_
                u_ += 1
        def counting():
            res = []
            for u in range(0x80, 0xBC):
                if u in inert: continue
                q = h.read(rec(u), 0xB0)
                if struct.unpack_from('>h', q, 0x82)[0] <= 0 or q[0x97] in (0, 3, 6, 7, 8, 9): continue
                if not 1 <= q[0x98] <= 127: continue
                res.append((u, q[0x98], q[0x99]))
            return res
        r = {'mode': mode}
        before = [h.read(rec(c) + 0x96, 2) for c in range(60)]     # each character's AI and side bytes as the state has them
        bx1 = src.x1(base)[1]                                       # the base's guest slots (0x5B): their character, side
        guests = {bx1[off + 0x0A + 0x34 * i + 12]: bx1[off + 0x0A + 0x34 * i + 17] for t, off in original.disc_tables(disc, bx1)
                  for i in range(struct.unpack_from('>h', bx1, off)[0]) if struct.unpack_from('>h', bx1, off + 0x0A + 0x34 * i)[0] == 0x5B}
        if disc == 'PD':                             # battle prep: YES, the first battle's scene changed to the row
            r['entered'] = original.enter_pd(h, row, 1)
            t = wait(lambda: any(h.read(rec(u) + 0x99, 1)[0] for u in range(0x80, 0xBC)) and bid() > 0, 6000)
        else:
            for tries in range(6):                   # the row asked for as Run in game asks (scene +0x10, 999)
                h.write(gs + 0x10, struct.pack('>HH', row, 1)); h.write(h.r32(0x0602A06C) + 4, struct.pack('>I', 999))
                if wait(lambda: req() != 999, 600): break
                h.hold('B', 4, 4)
            t = wait(lambda: any(h.read(rec(u) + 0x99, 1)[0] for u in range(0x80, 0xBC)), 12000)
        r['placed_after'] = t
        r['battle_id'] = bid()
        r['force'] = [c for c in range(60) if h.read(rec(c) + 0x99, 1)[0] and struct.unpack('>h', h.read(rec(c) + 0x82, 2))[0] > 0]
        for c in r['force']: h.write(rec(c) + 0x96, b'\x01')      # the force played by the AI from its first turn
        # the test's unit numbers checked against the game's (each record's monster id, +0x78, is its slot's)
        r['numbering'] = [f'{u:#x}: slot {m_:#x}, record {h.read(rec(u) + 0x78, 1)[0]:#x}' for u, m_ in slot_ids.items()
                          if h.read(rec(u) + 0x99, 1)[0] and h.read(rec(u) + 0x78, 1)[0] != m_ & 0xFF]
        cnt = counting()                                            # as deployed: who counts for victory, and where
        front = h.read(gs + 0x101, 1)[0]
        r['front'], r['counting'] = front, len(cnt)
        r['out_of_reach'] = [f'{u:#x} front {f}{"" if on else " off the field"}' for u, f, on in cnt if f != front or not on]
        h.run(400)
        h.screenshot(os.path.join(out, f'b{base}_{mode}.png'))
        lead = h.read(gs + 0x100, 1)[0]
        if mode == 'win':                             # every counting monster down (reinforcements too, as they come),
            r['ended_after'] = None                    # the leader and Gracia kept standing, lines tapped through
            for k in range(150):
                for u in range(0x80, 0xBC):           # every hostile monster down (inert ones too)
                    if struct.unpack('>h', h.read(rec(u) + 0x82, 2))[0] > 0 and h.read(rec(u) + 0x97, 1)[0] != 0:
                        h.write(rec(u) + 0x82, struct.pack('>h', 0))
                for c in (lead, 31):                  # topped up to its own maximum (+0x10), never past it
                    hp, top = struct.unpack('>h', h.read(rec(c) + 0x82, 2))[0], struct.unpack('>h', h.read(rec(c) + 0x10, 2))[0]
                    if 0 < hp < top: h.write(rec(c) + 0x82, struct.pack('>h', top))
                h.run(60)
                if scene()[0] != row: r['ended_after'] = 60 * (k + 1); break
                if k % 3 == 2: h.hold('B', 4, 4)
            wait(lambda: req() != 999 and scene()[0] != row, 600)
            r['scene_after'] = list(scene())
            r['won_flag'] = flag(0x380 + (r['battle_id'] & 0x7F)) if r['battle_id'] > 0 else None
            # no character left on another side or under the AI that wasn't so before the battle (a copy's setup may
            # move members to the enemy; a story's guests are AI-led already; the test's own AI flags on the force)
            r['changed_members'] = [c for c in range(60) if h.read(rec(c) + 0x96, 2) != before[c]
                                    and not (c in r['force'] and h.read(rec(c) + 0x97, 1) == before[c][1:])
                                    and h.read(rec(c) + 0x97, 1)[0] != guests.get(c)]   # (a guest keeps its slot's side)
            r['ok'] = (tuple(r['scene_after']) == case['won'] and r['won_flag'] == 1 and not r['out_of_reach']
                       and not r['changed_members'] and not r['numbering'])
        else:
            r['ended_after'] = None
            for k in range(150):                      # the leader down (again after a combat scene writes its results
                if struct.unpack('>h', h.read(rec(lead) + 0x82, 2))[0] > 0:            # back); the defeat line waits
                    h.write(rec(lead) + 0x82, struct.pack('>h', 0))                     # for a button
                h.run(60)
                if scene()[0] != row: r['ended_after'] = 60 * (k + 1); break
                h.hold('B', 4, 4)
            r['scene_after'] = list(scene())
            r['ok'] = tuple(r['scene_after']) == case['lost']
        h.run(300); h.screenshot(os.path.join(out, f'b{base}_{mode}_end.png'))
        h.close()
        return r

    def cold(img, rows):
        """the image booted with no state: the rows X002 read at boot, and GFS's record of each moved file"""
        from iso import Iso
        h = Host(); h.load_game(img + '.cue'); h.run(3000)
        files = {e['name']: e for e in Iso(img + ' (Track 1).bin').walk()}
        r = {'rows': all(h.read(h.r32(original.TABLE_PTR[disc]) + 16 * k, 16) == v for k, v in rows.items())}
        ram = h.read(0x06000000, 0x100000)            # GFS's directory: 12-byte records {FAD, size, ...} by file id
        x2 = files['X002.BIN']; at = ram.find(struct.pack('>II', x2['lba'] + 150, x2['size']))
        base = 0x06000000 + at - 12 * x2['dirindex'] if at >= 0 else None
        bad = []
        for n in ('X002.BIN', case['way_in_file']) + tuple(src.file(k)[0] for k in rows):
            e = files[n]
            if base is None or struct.unpack('>II', h.read(base + 12 * e['dirindex'], 8)) != (e['lba'] + 150, e['size']): bad.append(n)
        r['gfs'] = bad or 'all as on the image'
        h.screenshot(os.path.join(out, 'cold_boot.png')); h.close()
        return r

    per = len(original.FREE_ROWS[disc])
    for k in range(0, len(bases), per):
        batch = bases[k:k + per]
        if all(str(b) in report for b in batch): continue
        original.write(disc, {'battles': {}, 'new': {}})
        rows = {}
        for row, b in zip(original.FREE_ROWS[disc], batch):
            original.create_new(disc, src, row, b, {'from': case['frm']})
            rows[row] = b
        res = original.build(disc)
        if not res['ok']:
            for b in batch: report[str(b)] = {'build': res['output'][-400:]}
            continue
        img = res['image']
        if 'cold boot' not in report: report['cold boot'] = cold(img, original.table_rows(disc, src))
        for row, b in rows.items():
            for mode in ('win', 'lost') if b in lost else ('win',):
                try: r = play(img, row, mode, b)
                except Exception as x: r = {'mode': mode, 'error': repr(x)}
                r['base'] = b; r['file'] = src.file(b)[0]
                report.setdefault(str(b), {})[mode] = r
                print(b, src.file(b)[0], mode, {q: r.get(q) for q in ('ok', 'battle_id', 'counting', 'out_of_reach', 'scene_after', 'error')}, flush=True)
            json.dump(report, open(rp, 'w'), indent=1)
    json.dump(report, open(rp, 'w'), indent=1)
    bad = [b for b, v in report.items() if b != 'cold boot' and ('build' in v or not all(m.get('ok') for m in v.values()))]
    print('cold boot:', report.get('cold boot'))
    print(f'{len(report) - 1} bases, {len(bad)} not ok: {bad}')


if __name__ == '__main__':
    main()
