"""The scenario layer's state after the boot, from an image (BANK_READ_SKIP, 2 Dec 2026; proof that two reads fewer leave the same state).

    python -I emu/bank_boot_probe.py probe IMAGE.cue OUT [--frames N] [--layer-map PATH/layer.map (a glob)] [--step F]
        runs the image from power-on, N frames (default 4000, past the title), and writes OUT/probe.json + OUT/layer.bin (the layer's
        15,600 bytes at 0x06024620) + OUT/table.bin (GFS's directory table, the descriptor's table and its first `entries` records,
        `entries` the last record with the end-of-directory bit + 1) + OUT/descriptor.bin (0x06024610-0x0602461F). The scene number
        (game state +0x10) and the layer's magic are sampled every --step frames (default 100) into probe.json "samples".
        The layer's variables are named by layer.map (nm -n of the layer, the build's own folder: build_work/*/banks/layer/ALL/layer.map).
    python -I emu/bank_boot_probe.py compare A_OUT B_OUT [--image B.cue]
        A against B (A: main, B: with the switch): every layer variable (static or global, b/B/d/D) by name, bytes equal (the one the
        switch adds, bank_boot_pass, is listed and excluded), GFS's descriptor and table equal, and with --image the table also equal to
        the table baked in _BANK0.BIN of that image (the proof that the skipped read would have brought what GFS held). Exit 0 when all hold.
"""
import os, sys, json, re, struct, argparse, glob
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'tools', 'disc'))

LAYER_ADDR, LAYER_BYTES = 0x06024620, 0x3CF0
GS = 0x0602A054
DESC = 0x06024610


def probe(a):
    import libretro_host as LH
    h = LH.Host()
    h.load_game(a.cue)
    samples = []
    f = 0
    while f < a.frames:
        h.run(a.step); f += a.step
        samples.append({'f': f, 'scene': h.r16(h.r32(GS) + 0x10) if 0x06000000 <= h.r32(GS) < 0x06100000 else None,
                        'magic': h.r32(LAYER_ADDR)})
    os.makedirs(a.out, exist_ok=True)
    layer = h.read(LAYER_ADDR, LAYER_BYTES)
    desc = h.read(DESC, 16)
    ptr = struct.unpack('>I', desc[8:12])[0]
    table = b''
    entries = 0
    if 0x00200000 <= ptr < 0x00300000:
        raw = h.read(ptr, min(0x00300000 - ptr, 2000 * 12))
        for i in range(0, len(raw), 12):             # the last record has attribute bit 0 set (fs_dir_read_short)
            if raw[i + 11] & 1: entries = i // 12 + 1; break
        table = raw[:entries * 12]
    open(os.path.join(a.out, 'layer.bin'), 'wb').write(layer)
    open(os.path.join(a.out, 'descriptor.bin'), 'wb').write(desc)
    open(os.path.join(a.out, 'table.bin'), 'wb').write(table)
    json.dump({'cue': a.cue, 'frames': f, 'samples': samples, 'table_ptr': ptr, 'entries': entries, 'layer_map': (glob.glob(a.layer_map) or [''])[0]},
              open(os.path.join(a.out, 'probe.json'), 'w'), indent=1)
    print(f'probe: {f} frames, scene {samples[-1]["scene"]}, layer magic {samples[-1]["magic"]:08X}, table at {ptr:08X}, {entries} entries')
    return 0 if samples[-1]['magic'] == 0x424E4B4C and entries else 2


def symbols(mapfile):
    """{name: (offset in the layer, size)} of the layer's data symbols (b B d D), sizes from the next symbol's address"""
    syms = []
    for ln in open(mapfile, encoding='utf-8'):
        p = ln.split()
        if len(p) == 3: syms.append((int(p[0], 16), p[1], p[2]))
    syms.sort()
    out = {}
    for i, (ad, t, n) in enumerate(syms):
        if t in 'bBdD':
            nxt = next((s[0] for s in syms[i + 1:] if s[0] > ad), LAYER_ADDR + LAYER_BYTES)
            out[n.lstrip('_')] = (ad - LAYER_ADDR, nxt - ad)
    return out


def compare(a):
    A = os.path.abspath(a.a); B = os.path.abspath(a.b)
    ja, jb = (json.load(open(os.path.join(d, 'probe.json'))) for d in (A, B))
    la, lb = (open(os.path.join(d, 'layer.bin'), 'rb').read() for d in (A, B))
    sa, sb = symbols(ja['layer_map']), symbols(jb['layer_map'])
    ok = True
    print('only in A:', sorted(set(sa) - set(sb)), ' only in B:', sorted(set(sb) - set(sa)))
    diff = []
    for n in sorted(set(sa) & set(sb)):
        (oa, za), (ob, zb) = sa[n], sb[n]
        if za != zb: diff.append((n, 'size', za, zb)); continue
        if la[oa:oa + za] != lb[ob:ob + zb]: diff.append((n, 'bytes'))
    # variables compared: the data and bss both builds have; reported with counts
    print(f'layer variables compared: {len(set(sa) & set(sb))}; differing: {diff}')
    extra = [n for n in sorted(set(sb) - set(sa))]
    if diff and any(d[0] not in ('bank_buffer',) for d in diff): ok = False
    da, db = (open(os.path.join(d, 'descriptor.bin'), 'rb').read() for d in (A, B))
    print('descriptor equal:', da == db)
    ok &= da == db
    ta, tb = (open(os.path.join(d, 'table.bin'), 'rb').read() for d in (A, B))
    print(f'GFS table equal: {ta == tb} ({len(ta) // 12} and {len(tb) // 12} entries)')
    ok &= ta == tb
    # the buffer: both hold the bank's block (the read's or the prefill's)
    ba = la[sa['bank_buffer'][0]:sum(sa['bank_buffer'])]; bb = lb[sb['bank_buffer'][0]:sum(sb['bank_buffer'])]
    print('bank_buffer equal:', ba == bb)
    ok &= ba == bb
    if a.image:
        from iso import Iso
        c = a.image if a.image.endswith('.cue') else a.image + '.cue'
        t1 = next(ln.split('"')[1] for ln in open(c, encoding='utf-8') if ln.startswith('FILE'))
        iso = Iso(os.path.join(os.path.dirname(os.path.abspath(c)), t1))
        f = next(x for x in iso.walk() if x['name'] == '_BANK0.BIN')
        head = iso.read(f['lba'], 2048 * 3)
        # BankFile.dirtab_at / dirtab_n are the head's last two words (banks_build.HEAD = sizeof(BankFile) = 84)
        at, n = struct.unpack('>II', head[84 - 8:84])
        baked = iso.read(f['lba'] + at // 2048, n * 12)
        print(f'_BANK0.BIN baked table: {n} entries at +{at}; equal to GFS\'s in B: {baked == tb}, in A: {baked == ta}')
        ok &= baked == tb and baked == ta
    print('PASS' if ok else 'FAIL')
    return 0 if ok else 2


def main():
    ap = argparse.ArgumentParser()
    sub = ap.add_subparsers(dest='cmd', required=True)
    p = sub.add_parser('probe'); p.add_argument('cue'); p.add_argument('out'); p.add_argument('--frames', type=int, default=4000)
    p.add_argument('--step', type=int, default=100); p.add_argument('--layer-map', default='')
    c = sub.add_parser('compare'); c.add_argument('a'); c.add_argument('b'); c.add_argument('--image')
    a = ap.parse_args()
    if a.cmd == 'probe':
        a.cue = os.path.abspath(a.cue); a.out = os.path.abspath(a.out)
        return probe(a)
    return compare(a)


if __name__ == '__main__':
    sys.exit(main())
