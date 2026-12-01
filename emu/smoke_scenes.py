"""Smoke test of ported scenes: jump to each from a field state, run, look for crashes.

    python -I smoke_scenes.py IMAGE STATE BUILD_OUT SCENES_JSON [--frames 480] [--out DIR] [--only 62,63]
                              [--portal 0x1C0]

IMAGE: test image prefix (IMAGE.cue / "IMAGE (Track 1).bin", from make_image.py). STATE: a field save
state of the base build (e.g. Work/states/... b10.state4). BUILD_OUT: the SF3X patcher folder the
image was made with (its data file and DFRs go into the state, state_patch.upgrade). SCENES_JSON:
tools/port/port_scenes.py's scenes.json: a bank's rows (build 23) or merged rows with "scene" numbers.
With banks, --portal (a campaign.json portal into the bank) is taken once from the field state and
the resulting state is the start for every scene, which is then entered by its own number.

Per scene: the upgraded state is loaded, game state +0x10/+0x12 = scene/entry 0 and mode 999
(*(0x0602A06C)+4) start the scene change, FRAMES frames run with the confirm button tapped every 90
frames (dialogue moves on). Recorded: the master CPU's PC at the end (crash if in 1ST's error loops),
the scene number, the last file id the SF3X loader thunk could not map (PORT_MISS 0x02462220), and
two screenshots (half way, end). Writes DIR/smoke.json, DIR/smoke.txt and contact sheets
DIR/sheet_NN.png (12 scenes per sheet, two shots each, in smoke.txt order).
"""
import os, sys, json, struct, argparse, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from state_patch import load_blob, upgrade, patch
from libretro_host import Host
from beetle import load
from nav import sheet
import crash_handlers


def crash_ranges(read):
    """this image's own handlers from the vector table (16 Nov 2026): vectors 9/10 (address errors) are the 'error loop',
    4/6 (illegal instructions) the 'undefined instruction'. With no table yet: crash_handlers.fault_ranges' floor (1 Dec 2026)"""
    out = []
    for vecs, name in (((9, 10), 'error loop'), ((4, 6), 'undefined instruction')):
        crash_handlers.VECTORS = vecs
        try: out += [(lo, hi, name) for lo, hi in crash_handlers.handler_ranges(read)]
        finally: crash_handlers.VECTORS = (4, 6, 9, 10)
    return out or [(lo, hi, 'error loop' if lo == 0x0601056C else 'undefined instruction') for lo, hi in crash_handlers.fault_ranges(read)]


CODE = [(0x06000000, 0x06100000), (0x00200000, 0x00300000), (0x02400000, 0x02800000), (0x22400000, 0x22800000)]   # WRAM-H, WRAM-L, cart
ENUM, JOIN, BENCH = 0x0602A0F0, 0x0602A114, 0x0602A12C   # X002: list force (mode, out), join, active -> reserve


def join_force(blob, ids):
    """Bench every active member, then join `ids` (active while fewer than 12 are): the calls run in
    sh2emu on the state and their memory writes are replayed into it (S2 battles deploy S2's
    characters only, so a test from an S3 save needs S2's force)."""
    fd, tmp = tempfile.mkstemp(suffix='.state')          # own file: several tests may run at once
    with os.fdopen(fd, 'wb') as f: f.write(blob)
    try: c, _ = load(tmp)
    finally: os.remove(tmp)
    writes = []
    c.write_hook = lambda adr, n, v: writes.append((adr, n, v))
    buf = 0x060FD000
    n = c.call(ENUM, 1, buf)
    for k in [c.rw(buf + 2 * i) for i in range(n)]:
        if k < 60: c.call(BENCH, k)
    for k in ids: c.call(JOIN, k)
    final = {}
    for adr, n_, v in writes:
        if 0x06000000 <= adr < 0x06100000 and not 0x060FC000 <= adr < 0x06100000:   # not the stack / scratch
            for i in range(n_): final[adr + i] = (v >> (8 * (n_ - 1 - i))) & 0xFF
    return patch(blob, [(adr, bytes([b])) for adr, b in sorted(final.items())])


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('image'); ap.add_argument('state'); ap.add_argument('build'); ap.add_argument('scenes')
    ap.add_argument('--frames', type=int, default=480); ap.add_argument('--out'); ap.add_argument('--only'); ap.add_argument('--portal')
    ap.add_argument('--join', help='bench the active members and join these character ids (e.g. S2 battles: 20,21,...)')
    a = ap.parse_args()
    out = a.out or os.path.join(os.path.dirname(a.scenes), 'smoke'); os.makedirs(out, exist_ok=True)
    js = json.load(open(a.scenes, encoding='utf-8'))
    if 'banks' in js:
        (bank, b), = js['banks'].items()
        rows = [dict(r, scene=k) for k, r in enumerate(b['rows']) if 'not ported' not in r.get('note', '')]
    else: rows = js['rows']
    if a.only: rows = [r for r in rows if r['scene'] in {int(x, 0) for x in a.only.split(',')}]
    blob = upgrade(load_blob(a.state), a.build, debug=True, image=a.image + ' (Track 1).bin', verbose=False)
    blob = patch(blob, [(0x02462220, bytes(4))])                    # PORT_MISS clear
    h = Host(); h.load_game(a.image + '.cue')
    if a.portal:                                                    # into the bank once, through a portal
        h.load_state(blob); h.run(2)
        gs = h.r32(0x0602A054)
        h.write(gs + 0x10, struct.pack('>HH', int(a.portal, 0), 0))
        h.write(h.r32(0x0602A06C) + 4, struct.pack('>I', 999))
        h.run(600)
        p = os.path.join(out, 'portal.png'); h.screenshot(p)
        blob = h.state_bytes()
        print(f'portal {a.portal}: now scene {h.r16(gs + 0x10)}', flush=True)
    if a.join:                                                      # a scenario's own force for its battles
        blob = join_force(blob, [int(x, 0) for x in a.join.split(',')])
        print('force: benched the active members, joined', a.join, flush=True)
    res, shots = [], []
    for r in rows:
        h.load_state(blob); h.run(2)
        gs = h.r32(0x0602A054)
        h.write(gs + 0x10, struct.pack('>HH', r['scene'], 0))
        h.write(h.r32(0x0602A06C) + 4, struct.pack('>I', 999))
        pair = []
        for f in range(a.frames):
            if f % 90 == 45: h.buttons = {0}
            if f % 90 == 51: h.buttons = set()
            h.run(1)
            if f in (a.frames // 2, a.frames - 1):
                p = os.path.join(out, f's{r["scene"]}_{f:04d}.png'); h.screenshot(p); pair.append(p)
        tmp = os.path.join(out, f's{r["scene"]}.state'); h.save_state(tmp)       # kept for inspection
        c, s = load(tmp)
        crash = next((n for lo, hi, n in crash_ranges(h.read) if lo <= c.pc <= hi), '')
        if not crash and not any(lo <= c.pc < hi for lo, hi in CODE):
            crash = 'PC outside code memory'               # ran off into data (no exception taken)
        now = h.r16(gs + 0x10)
        if not crash and now != r['scene'] and now >= 0x400:
            crash = f'scene number corrupted ({now})'
        e = dict(scene=r['scene'], note=r.get('note', ''), pc=f'{c.pc:08X}', crash=crash,
                 now=h.r16(gs + 0x10), miss=c.rl(0x02462220))
        if crash in ('error loop', 'undefined instruction'):   # 1ST's handler pushed r8 and pr on the exception frame
            sp = c.r[15]; e['fault_pc'] = f'{c.rl(sp + 8):08X}'; e['fault_pr'] = f'{c.rl(sp):08X}'
            crash += f" at {e['fault_pc']} (pr {e['fault_pr']})"
        res.append(e); shots += pair
        print(f"{e['scene']} {e['note'][:40]:40} pc {e['pc']} {crash or 'ok'} now {e['now']} miss {e['miss']:#x}", flush=True)
    h.close()
    json.dump(res, open(os.path.join(out, 'smoke.json'), 'w', encoding='utf-8'), indent=1)
    with open(os.path.join(out, 'smoke.txt'), 'w', encoding='utf-8') as f:
        for k, e in enumerate(res):
            f.write(f"sheet {k // 12:02d} #{k % 12:2d}  scene {e['scene']}  {e['note']}  pc {e['pc']} {e['crash'] or 'ok'}"
                    f"  scene now {e['now']}  miss {e['miss']:#x}\n")
    for k in range(0, len(shots), 24):
        sheet(shots[k:k + 24], os.path.join(out, f'sheet_{k // 24:02d}.png'), cols=6)
    bad = [e for e in res if e['crash']]
    print(f'{len(res)} scenes, {len(bad)} crashed: ' + ', '.join(str(e['scene']) for e in bad))


if __name__ == '__main__':
    main()
