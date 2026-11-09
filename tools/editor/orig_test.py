"""New battles on an original disc, every base at once (docs/BATTLE_EDITOR_ORIGINAL.md "Checked"): each S3 battle
copied into the free rows four at a time (led in from Foothill Village's door, row 56 exit 4), the image built, and
each copy played in Beetle from the town state as Run in game plays it: its id, the units on the field, the monsters
that count for victory and where they are (a counting monster off the field or off the active front can't be
reached: the copy can't be won), a screenshot; then a forced win (the force played by the AI, every counting monster
at 0 HP: the scene and the won flag after) and, for the bases given with --lost, a forced loss. The first image is
also booted cold, to see the disc itself carry the new rows and the moved files.

    python -I tools/editor/orig_test.py OUT [--bases 4,5,...] [--lost 6,20]     -> OUT/report.json, OUT/*.png

OUT gets its own project (OUT/proj) and images (OUT/img): the editor's project and image are not touched.
"""
import os, sys, json, struct, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))

FLAGS, CHR, MON = 0x06030FA0, 0x06033BE0, 0x0602BAA0
FROM = {'scene': 56, 'exit': 4}
WON_AT, LOST_AT = (57, 1), (56, 5)                  # where the door leads; back at the village (default_lost)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('out'); ap.add_argument('--bases', default=''); ap.add_argument('--lost', default='')
    a = ap.parse_args()
    out = os.path.abspath(a.out)
    os.environ['SF3_ORIG_PROJECT'] = os.path.join(out, 'proj'); os.environ['SF3_ORIG_OUT'] = os.path.join(out, 'img')
    for d in ('tools/disc', 'tools/text', 'tools/editor', 'tools/scenes', 'emu'): sys.path.insert(0, os.path.join(ROOT, d))
    import original
    from libretro_host import Host
    from state_patch import load_blob, patch, gfs_dir_writes
    src = original.Source('S3')
    bases = [int(b) for b in a.bases.split(',') if b] or [b['row'] for b in src.battles()]
    lost = {int(b) for b in a.lost.split(',') if b}
    report = {}
    rp = os.path.join(out, 'report.json')
    if os.path.exists(rp): report = json.load(open(rp))

    def flag(h, f): return h.read(FLAGS + (f >> 3), 1)[0] >> (f & 7) & 1

    def wait(h, cond, frames, tap=True):
        for i in range(0, frames, 10):
            h.run(10)
            if cond(): return i + 10
            if tap and i % 40 == 0 and flag(h, 0x116): h.hold('B', 4, 4)        # through cutscene lines
        return None

    def play(img, row, mode, base):
        blob = load_blob(original.STATES['S3'])
        blob = patch(blob, gfs_dir_writes(blob, img + ' (Track 1).bin')[1])
        h = Host(); h.load_game(img + '.cue'); h.load_state(blob); h.run(2)
        for r, data in original.table_rows('S3', src).items(): h.write(h.r32(0x06030260) + 16 * r, data)
        gs = h.r32(0x0602A054)
        scene = lambda: struct.unpack('>HH', h.read(gs + 0x10, 4))
        req = lambda: h.r32(h.r32(0x0602A06C) + 4)
        rec = lambda u: (MON + 0xB0 * u) if u >= 0x80 else (CHR + 0xB0 * u)
        def counting():
            out = []
            for u in range(0x80, 0xBC):
                q = h.read(rec(u), 0xB0)
                if struct.unpack_from('>h', q, 0x82)[0] <= 0 or q[0x97] in (0, 3, 6, 7, 8, 9): continue
                if not 1 <= q[0x98] <= 127: continue
                out.append((u, q[0x98], q[0x99]))
            return out
        r = {'mode': mode}
        for tries in range(6):                       # the row asked for as Run in game asks (scene +0x10, 999)
            h.write(gs + 0x10, struct.pack('>HH', row, 1)); h.write(h.r32(0x0602A06C) + 4, struct.pack('>I', 999))
            if wait(h, lambda: req() != 999, 600): break
            h.hold('B', 4, 4)
        t = wait(h, lambda: any(h.read(rec(u) + 0x99, 1)[0] for u in range(0x80, 0xBC)), 12000)
        r['placed_after'] = t
        r['battle_id'] = struct.unpack('>h', h.read(gs + 0x18, 2))[0]
        r['force'] = [c for c in range(60) if h.read(rec(c) + 0x99, 1)[0] and struct.unpack('>h', h.read(rec(c) + 0x82, 2))[0] > 0]
        for c in r['force']: h.write(rec(c) + 0x96, b'\x01')      # the force played by the AI from its first turn
        cnt = counting()                                            # as deployed: who counts for victory, and where
        front = h.read(gs + 0x101, 1)[0]
        r['front'], r['counting'] = front, len(cnt)
        r['out_of_reach'] = [f'{u:#x} front {f}{"" if on else " off the field"}' for u, f, on in cnt if f != front or not on]
        h.run(400)
        h.screenshot(os.path.join(out, f'b{base}_{mode}.png'))
        cnt = counting()
        if mode == 'win':                             # every counting monster down (reinforcements too, as they come),
            lead = h.read(gs + 0x100, 1)[0]            # the leader and Gracia kept standing, lines tapped through
            r['ended_after'] = None
            for k in range(150):
                for u, f, on in counting(): h.write(rec(u) + 0x82, struct.pack('>h', 0))
                for c in (lead, 31):
                    if 0 < struct.unpack('>h', h.read(rec(c) + 0x82, 2))[0] < 300: h.write(rec(c) + 0x82, struct.pack('>h', 300))
                h.run(60)
                if scene()[0] != row: r['ended_after'] = 60 * (k + 1); break
                if k % 3 == 2: h.hold('B', 4, 4)
            wait(h, lambda: req() != 999 and scene()[0] != row, 600)
            r['scene_after'] = list(scene())
            r['won_flag'] = flag(h, 0x380 + (r['battle_id'] & 0x7F)) if r['battle_id'] > 0 else None
            # no character left on another side or under the AI (a copy's setup may move members to the enemy)
            r['changed_members'] = [c for c in range(60) if h.read(rec(c) + 0x97, 1)[0]
                                    or (h.read(rec(c) + 0x96, 1)[0] and c not in r['force'])]   # (the test's own AI flag)
            r['ok'] = (tuple(r['scene_after']) == WON_AT and r['won_flag'] == 1 and not r['out_of_reach']
                       and not r['changed_members'])
        else:
            lead = h.read(gs + 0x100, 1)[0]
            h.write(rec(lead) + 0x82, struct.pack('>h', 0))
            r['ended_after'] = None
            for k in range(150):                      # the defeat line waits for a button
                h.run(60)
                if scene()[0] != row: r['ended_after'] = 60 * (k + 1); break
                h.hold('B', 4, 4)
            r['scene_after'] = list(scene())
            r['ok'] = tuple(r['scene_after']) == LOST_AT
        h.run(300); h.screenshot(os.path.join(out, f'b{base}_{mode}_end.png'))
        h.close()
        return r

    def cold(img, rows):
        """the image booted with no state: the rows X002 read at boot, and GFS's record of each moved file"""
        from iso import Iso
        h = Host(); h.load_game(img + '.cue'); h.run(3000)
        files = {e['name']: e for e in Iso(img + ' (Track 1).bin').walk()}
        r = {'rows': all(h.read(h.r32(0x06030260) + 16 * k, 16) == v for k, v in rows.items())}
        bad = []
        for n in ('X002.BIN', 'X1FUTTO.BIN') + tuple(src.file(k)[0] for k in rows):
            e = files[n]; fad, size = struct.unpack('>II', h.read(0x06024620 + 12 * e['dirindex'], 8))
            if (fad, size) != (e['lba'] + 150, e['size']): bad.append(n)
        r['gfs'] = bad or 'all as on the image'
        h.screenshot(os.path.join(out, 'cold_boot.png')); h.close()
        return r

    for k in range(0, len(bases), 4):
        batch = bases[k:k + 4]
        if all(str(b) in report for b in batch): continue
        pj = {'battles': {}, 'new': {}}
        original.write('S3', pj)
        rows = {}
        for row, b in zip(original.FREE_ROWS['S3'], batch):
            nb = original.create_new('S3', src, row, b, {'from': FROM})
            rows[row] = b
        res = original.build('S3')
        if not res['ok']:
            for b in batch: report[str(b)] = {'build': res['output'][-400:]}
            continue
        img = res['image']
        if 'cold boot' not in report: report['cold boot'] = cold(img, original.table_rows('S3', src))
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
