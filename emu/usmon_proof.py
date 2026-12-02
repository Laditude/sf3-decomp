"""Unified save, phase 1 (2 Dec 2026): the proof that a battle's monster records rebuild from the battle's placement.

    python -I emu/usmon_proof.py --disc S3|S1|S2|PD --row N [--frames 3000] [--out DIR]
    python -I emu/usmon_proof.py --disc S3|S1|S2 --save FILE:RECORD [--frames 600] [--out DIR]
    python -I emu/usmon_proof.py --disc S3 --list-saves          the user's battle saves (flag 0x103) in Work/saves

What is measured (the game's own code in Beetle, no engine change): the row's scene state (emu/scene_states.py's
sc<N>_load.state: the battle's file just loaded, the deployment still ahead; the monster table cleared) is run on; the
first frame at which the table is non-empty and has stopped changing for 5 frames is M0, "the set-up" (what a load
that enters the battle's row afresh, as the continuation record's resume does, would rebuild). The run goes on
(confirm tapped every 40 frames, as scene_states does) and a snapshot of the table is taken every --sample frames.

--row: the row alone (no save): M0 against each later snapshot: the monster bytes that changed by themselves. The entry
       is the debug scene select's (SYNTHETIC entry; the engine's flow from there is the game's own).
--save: the user's save (real play): its game state, event flags (flags 0x103 and 0x109, the battle save's marks,
        cleared as a fresh entry has them), depot, deals and characters are written into the row's load state, the
        monster table cleared; the set-up M0 is then compared with the save's own 60 monster records. Every byte that
        differs is listed by slot and offset and sorted by the continuation record's coded fields (splitbtl.c) or not.

The output (OUT/<name>.json): per slot the differing offsets (value in M0, value in the other table), and a summary line."""
import os, sys, json, struct, argparse, time, glob, hashlib
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(HERE, '..', 'tools'))
sys.path.insert(0, os.path.join(HERE, '..', 'tools', 'text'))
if 'SF3_WORK' not in os.environ:                    # a worktree under Work/tmp: paths.py would look for Work/tmp/Work
    d = HERE
    while d != os.path.dirname(d) and not (os.path.basename(d) == 'Work' and os.path.isdir(os.path.join(d, 'S3'))): d = os.path.dirname(d)
    os.environ['SF3_WORK'] = d
import paths
from libretro_host import Host, PAD
from sf3trace import blob_of
import scene_states as S

WORK = paths.WORK
MONS, CHARS, FLAGS, GSP = 0x060312A0, 0x06033BE0, 0x06030FA0, 0x0602A054
REC, NMON = 176, 60
# the bytes the continuation record (decomp/s3/splitbtl.c split_next) keeps: +0x01, +0x45, +0x47, the AI word +0x74-+0x77,
# the cell +0x7C-+0x7E, facing +0x80-+0x81, HP and MP +0x82-+0x84, +0x96-+0xAF; the stats block +0x85-+0x94 rides with them
CODED = set([0x01, 0x45, 0x47, 0x74, 0x75, 0x76, 0x77, 0x7C, 0x7D, 0x7E, 0x80, 0x81, 0x82, 0x83, 0x84] + list(range(0x96, 0xB0)))
STATS = set(range(0x85, 0x95))
EXTRA = list(range(0x00, 0x09)) + list(range(0x2C, 0x38)) + list(range(0x54, 0x5A))   # kept in the model beyond the coder's 41: +0x00-+0x08 (the init's 6 and zeros: +0x00 and +0x05 change in play), the item words (a kill drops, an item is used), +0x54-+0x59 (the AI's action slots: a used one is zeroed)
K = sorted(set(CODED) | set(EXTRA))


def stats_on(r):
    return any(r[o] for o in range(0x9B, 0xAD) if o not in (0xA3, 0xA6, 0xAA, 0xAB))


def model_bytes(rec, late):
    """the bytes one unit costs in the proposed record: a unit set up by the deployment: a bitmap over the kept fields (K, and
    one bit for the 16 current-stat bytes) and the non-zero ones; a unit the battle created: a 176-bit bitmap and its non-zero bytes
    (the base is zero)"""
    if late: return 22 + sum(1 for b in rec if b)
    nz = sum(1 for o in K if rec[o])
    so = stats_on(rec)
    return (len(K) + 1 + 7) // 8 + nz + (16 if so else 0)


def battle_saves():
    """[(file, record name, data)] of every distinct S1/S2/S3 save with flag 0x103 (byte 0x20 bit 3 of the flags) set"""
    import save_unified as su
    seen, out = set(), []
    for p in sorted(glob.glob(os.path.join(WORK, 'saves', '*')) + glob.glob(os.path.join(WORK, 'incoming', 'saves_2026-11-02', '*'))):
        try: fs = su.bram_files(open(p, 'rb').read())
        except Exception: continue
        for f in fs:
            d = f['data']
            if f['name'][:7] != 'SFORCE3' or len(d) not in (12904, 16248, 24344): continue
            h = hashlib.sha1(d).digest()
            if h in seen: continue
            seen.add(h)
            if (d[0x1AC + 0x20] >> 3) & 1: out.append((os.path.basename(p), f['name'], d))
    return out


LAYOUT = {   # save size: (disc, character records at, count, monster records at, count)
    12904: ('S1', 0x23F8, 21, 0xC98, 34),
    16248: ('S2', 0x23F8, 40, 0xC98, 34),
    24344: ('S3', 0x35D8, 60, 0xC98, 60),
}


def poke_save(h, d):
    """the save's game state, flags (0x103, 0x109 off), depot, deals, characters into RAM as the loader puts them; the
    monster table cleared. Returns the save's monster table (60 slots, zero-filled past its own count)"""
    disc, cat, cn, mat, mn = LAYOUT[len(d)]
    fl = bytearray(d[0x1AC:0x1AC + 0x200])
    fl[0x20] &= ~(1 << 3)                       # flag 0x103
    fl[0x21] &= ~(1 << 1)                       # flag 0x109
    h.write(MONS, bytes(NMON * REC))
    h.write(CHARS, bytes(NMON * REC))
    for ram, data in ((0x06030C50, d[12:12 + 0x1A0]), (FLAGS, bytes(fl)), (0x060311A0, d[0x3AC:0x4AC]), (0x06030DF0, d[0x4AC:0x5AC]),
                      (CHARS, d[cat:cat + cn * REC])):
        h.write(ram, bytes(data))
    poke_save.chars = d[cat:cat + cn * REC] + bytes((NMON - cn) * REC)
    return d[mat:mat + mn * REC] + bytes((NMON - mn) * REC)


def table(h):
    return h.read(MONS, NMON * REC)


def present(t, i):
    return (t[REC * i + 0x10] | t[REC * i + 0x11]) != 0


def diff(a, b):
    """{slot: [(offset, a, b)]} of the bytes that differ, slots present in either"""
    out = {}
    for i in range(NMON):
        ra, rb = a[REC * i:REC * i + REC], b[REC * i:REC * i + REC]
        if ra == rb: continue
        out[i] = [(o, ra[o], rb[o]) for o in range(REC) if ra[o] != rb[o]]
    return out


def classify(df):
    """counts by kind: coded fields, the stats block, uncoded bytes; and the sorted uncoded offsets"""
    coded = stats = 0
    unc = {}
    for i, l in df.items():
        for o, x, y in l:
            if o in CODED: coded += 1
            elif o in STATS: stats += 1
            else: unc.setdefault(o, []).append(i)
    return coded, stats, unc


CAP = 9000                 # frames to wait for the set-up (X1BTL115's intro plays first)
DEPLOY = 0x06074BF8        # x012_battle_deploy (X012 export 8): the whole battle's deployment


def captures(h):
    """[(pc, pr)] the tracing core caught this frame (emu/capture.py's reading of retro_sf3trace_captures_ex)"""
    import ctypes as C
    L = h.lib
    L.retro_sf3trace_captures_ex.restype = C.c_size_t
    n = L.retro_sf3trace_captures_ex(None, 0, 0)
    if not n: return []
    buf = (C.c_uint32 * (14 * n))()
    L.retro_sf3trace_captures_ex(buf, n, 1)
    return [(buf[14 * i] & 0x1FFFFFFF, buf[14 * i + 5] & 0x1FFFFFFF) for i in range(n)]


def start(h, cfg, row, save, pr):
    h.load_state(blob_of(os.path.join(cfg['states'], f'sc{row}_load.state')))
    other = poke_save(h, save) if save is not None else None
    if save is None: h.write(MONS, bytes(NMON * REC))
    h.lib.retro_sf3trace_reset() if hasattr(h.lib, 'retro_sf3trace_reset') else None
    h.lib.retro_sf3trace_watch(DEPLOY, 1)
    if pr: h.lib.retro_sf3trace_watch(pr, 1)
    h.lib.retro_sf3trace_set(4)
    return other


def run(h, cfg, row, save, frames, sample, name, pr_file, play=False):
    load = os.path.join(cfg['states'], f'sc{row}_load.state')
    if not os.path.exists(load): sys.exit(f'{load}: no state (emu/scene_states.py makes them)')
    pr = int(open(pr_file).read(), 16) if os.path.exists(pr_file) else None
    other = start(h, cfg, row, save, pr)
    m0, f0, snaps, f_in = None, None, [], None
    for f in range(CAP):
        h.buttons = {PAD['B']} if f % (20 if play else 40) in ((10, 11, 12) if play else (0, 1, 2)) else set()
        if play and f % 30 == 0 and m0 is not None:       # the force AI-led, as emu/split_battle_test.py plays it (SYNTHETIC play)
            for cid in range(60):
                r = CHARS + REC * cid
                if h.read(r + 0x99, 1)[0] and h.read(r + 0x97, 1)[0] == 0 and h.r16(r + 0x82): h.write(r + 0x96, b'')
        h.run(1)
        for pc, r in captures(h):
            if pc == DEPLOY and f_in is None:
                f_in = f
                if pr is None:                         # the first run of a disc: the return address; start over with it watched
                    open(pr_file, 'w').write('%08X' % r)
                    return run(h, cfg, row, save, frames, sample, name, pr_file, play)
            elif pr and pc == pr and f_in is not None and m0 is None:
                m0, f0 = table(h), f
                c0 = h.read(CHARS, NMON * REC)
        if m0 is not None and sample and f > f0 and (f - f0) % sample == 0: snaps.append((f - f0, table(h)))
        if m0 is not None and (f - f0 >= (3 if save is not None else frames)): break      # a save: the set-up is all it needs; a row: FRAMES of play after it
    gs = h.r32(GSP)
    res = dict(name=name, disc=cfg['disc'], row=row, battle=h.r16(gs + 0x18), round=h.read(gs + 0x11F, 1)[0], frames=f,
               deploy_entered=f_in, m0_frame=f0)
    if m0 is None:
        res['error'] = 'no set-up seen'
        return res, None
    res['m0_units'] = [i for i in range(NMON) if present(m0, i)]
    res['m0_mid'] = {i: m0[REC * i + 0x78] for i in res['m0_units']}
    res['m0_stable_5'] = None
    if other is not None:
        res['save_units'] = [i for i in range(NMON) if present(other, i)]
        both, late, stale, gone = [], [], [], []
        for i in range(NMON):
            ps, pm = present(other, i), present(m0, i)
            if ps and pm: both.append(i)
            elif ps and (other[REC * i + 0x98] or other[REC * i + 0x99]): late.append(i)     # created after the set-up, in play
            elif ps: stale.append(i)                     # an earlier battle's record, off the field (+0x98, +0x99 0): nothing reads it
            elif pm: gone.append(i)
        unc, coded, stats, detail = {}, 0, 0, {}
        for i in both:
            ra, rb = m0[REC * i:REC * i + REC], other[REC * i:REC * i + REC]
            for o in range(REC):
                if ra[o] == rb[o]: continue
                if o in CODED: coded += 1
                elif o in STATS: stats += 1
                else:
                    unc.setdefault(hex(o), []).append(i)
                    detail.setdefault(i, []).append((hex(o), ra[o], rb[o]))
        model = 8 + sum(model_bytes(other[REC * i:REC * i + REC], False) for i in both) + sum(model_bytes(other[REC * i:REC * i + REC], True) for i in late)
        res['vs_save'] = dict(model_bytes=model, units_both=len(both), coded_bytes=coded, stats_bytes=stats, uncoded=unc, detail=detail,
                              late=dict((i, dict(mid=other[REC * i + 0x78], nonzero=sum(1 for o in range(REC) if other[REC * i + o]),
                                                 side=other[REC * i + 0x97], onfield=other[REC * i + 0x99])) for i in late),
                              stale=stale, gone=gone)
    if other is not None:                               # the deployment's member pass writes the characters: what it leaves different from the save's
        sc = poke_save.chars
        inside, outside_, pres = {}, {}, 0
        for i in range(NMON):
            a, b = sc[REC * i:REC * i + REC], c0[REC * i:REC * i + REC]
            if not (a[0x98] or a[0x99]): continue
            pres += 1
            for o in range(REC):
                if a[o] != b[o]: (inside if (o in K or o in STATS) else outside_).setdefault(hex(o), []).append(i)
        res['chars_vs_save'] = dict(present=pres, in_record=inside, outside=outside_)
    res['vs_later'] = []
    for k, t in snaps + [(f - f0, table(h))]:
        df = diff(m0, t)
        new = [i for i in df if not present(m0, i) and present(t, i)]          # units the battle created (summons, reinforcements)
        df = {i: l for i, l in df.items() if i not in new}
        coded, stats, unc = classify(df)
        res['vs_later'].append(dict(after=k, slots=len(df), coded_bytes=coded, stats_bytes=stats, uncoded={hex(o): v for o, v in sorted(unc.items())},
                                    created=new, created_mid=[t[REC * i + 0x78] for i in new]))
    return res, m0


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--disc', default='S3')
    ap.add_argument('--row', help='N or N,N,...: battle rows of the disc (no save: the debug entry, SYNTHETIC); "all": every battle row')
    ap.add_argument('--save', help='FILE:RECORD, or "all": every battle save of --disc (--shard i/n)')
    ap.add_argument('--shard', default='0/1')
    ap.add_argument('--play', action='store_true', help='the player side AI-led after the set-up (SYNTHETIC play)')
    ap.add_argument('--frames', type=int, default=1500, help='a row: frames played after the set-up (a save: none needed)')
    ap.add_argument('--sample', type=int, default=300)
    ap.add_argument('--out', default=os.path.join(WORK, 'tmp', 'usmon', 'out'))
    ap.add_argument('--list-saves', action='store_true')
    a = ap.parse_args()
    if a.list_saves:
        for p, n, d in battle_saves():
            gs = d[12:12 + 0x1A0]
            print(f'{p}:{n} {LAYOUT[len(d)][0]} row {struct.unpack_from(">H", gs, 0x10)[0]} battle {struct.unpack_from(">h", gs, 0x18)[0]}')
        return 0
    os.makedirs(a.out, exist_ok=True)
    disc = a.disc.upper()
    cfg = S.disc_setup(disc)
    jobs = []                                    # (name, row, save)
    if a.save and a.save != 'all':
        fn, rec = a.save.rsplit(':', 1)
        hit = [d for p, n, d in battle_saves() if p == fn and n == rec]
        if not hit: sys.exit(f'{a.save}: not a battle save')
        disc = LAYOUT[len(hit[0])][0]
        cfg = S.disc_setup(disc)
        jobs.append((f'{os.path.splitext(fn)[0]}_{rec}'.replace(' ', '_'), struct.unpack_from('>H', hit[0], 12 + 0x10)[0], hit[0]))
    elif a.save:
        for p, n, d in battle_saves():
            if LAYOUT[len(d)][0] != disc: continue
            jobs.append((f'{os.path.splitext(p)[0]}_{n}'.replace(' ', '_'), struct.unpack_from('>H', d, 12 + 0x10)[0], d))
    else:
        rows = [r for r, nm in cfg['rows'].items() if 'BTL' in nm.upper() or 'BOCHIM' in nm.upper()] if a.row == 'all' else [int(x) for x in a.row.split(',')]
        jobs = [(f'{disc}_row{r}' + ('_play' if a.play else ''), r, None) for r in sorted(rows)]
    i, n = (int(x) for x in a.shard.split('/'))
    jobs = jobs[i::n]
    h = Host(core=S.CORE, options={'beetle_saturn_cart': 'Extended RAM (4MB)'})
    h.load_game(cfg['cue'])
    for name, row, save in jobs:
        t0 = time.time()
        try:
            res, m0 = run(h, cfg, row, save, a.frames, a.sample, name, os.path.join(a.out, f'pr_{disc}.txt'), a.play)
        except SystemExit as e:
            print(name, 'SKIPPED', e); continue
        res['seconds'] = round(time.time() - t0)
        json.dump(res, open(os.path.join(a.out, name + '.json'), 'w'), indent=1)
        if m0: open(os.path.join(a.out, name + '.m0'), 'wb').write(m0)
        v = res.get('vs_save', {})
        print(f"{name}: row {row} battle {res.get('battle')} units {len(res.get('m0_units', []))}"
              + (f" save {len(res.get('save_units', []))} both {v.get('units_both')} coded {v.get('coded_bytes')} stats {v.get('stats_bytes')} "
                 f"uncoded {sorted(v.get('uncoded', {}))} late {sorted(v.get('late', {}))} stale {len(v.get('stale', []))} gone {v.get('gone')}" if v else '')
              + (' ERROR ' + res['error'] if 'error' in res else '')
              + (f" later {[(x['after'], x['slots'], sorted(x['uncoded']))for x in res.get('vs_later', [])]}" if not v else ''), flush=True)
    return 0


if __name__ == '__main__':
    sys.exit(main())
