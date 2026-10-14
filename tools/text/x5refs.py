"""Find message-id references in scene files (X1*.BIN) - the sites a converter renumbers.

    python -I x5refs.py TAG [TAG ...] [--all] [--out DIR]

How scenes print dialogue (all scenarios): the scene code loads a 32-bit literal (mov.l
@(disp,PC),Rn) holding the FIRST message id of a conversation and stores it into the
"current message" global (S1 0x06022144, S2 0x06023984, S3 0x06023B04, PD 0x06023AD4, usually
written as mov.l Rn,@(20,Rm) with Rm = global - 20), then calls the talk function of X022
(module at 0x06070000; e.g. S3 X022 0x06070FE4: print *global via X003 slot 14, then
*global += 1) once per message. Only the first id of each run appears in the code; the
following messages are reached by the increment, so a dialogue block must move as a whole
(constant shift). Some ids are passed directly in r4..r7 to X003 print functions or to local
helpers. Flag ids share the numeric range (X002 0x0602A090/0x0602A09C take flag numbers in r4),
so ids are classified by use, never by value alone.

Per scene (from the X002 scene table) every literal load whose value lies in [first, count) of
the scene's X5 bank is reported with its use: 'curmsg' (stored to the global), 'arg rN ->
target' (passed to a call), 'other'. With --all, first = 1 (also shared-range ids); default
first = the bank's dialogue start from ranges_TAG.json (run x5ranges.py first).
Writes DIR/msgrefs_TAG.csv.

apply_shift(data, base, sites, delta) adds delta to the literal-pool words of the given sites
(refusing pool words that are also loaded by non-message sites).
"""
import argparse, collections, csv, json, os, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import x5lib

CURMSG = {'S1': 0x06022144, 'S2': 0x06023984, 'S3': 0x06023B04, 'PD': 0x06023AD4}
X1BASE = {'S1': 0x0605F000, 'S2': 0x0605E000, 'S3': 0x0605E000, 'PD': 0x0605E000}
SCENE_TABLE = {'S1': 0x47A4, 'S2': 0x4BD8, 'S3': 0x57D0, 'PD': 0x58BC}


def literal_loads(d, base):
    """Yield (offset, reg, pool_offset, value, size) for every PC-relative literal load."""
    for o in range(0, len(d) - 1, 2):
        w = struct.unpack_from('>H', d, o)[0]
        pc = base + o
        if w >> 12 == 9:
            a = pc + 4 + (w & 0xFF) * 2 - base
            if a + 2 <= len(d):
                yield o, (w >> 8) & 15, a, struct.unpack_from('>H', d, a)[0], 2
        elif w >> 12 == 0xD:
            a = ((pc + 4) & ~3) + (w & 0xFF) * 4 - base
            if 0 <= a and a + 4 <= len(d):
                yield o, (w >> 8) & 15, a, struct.unpack_from('>I', d, a)[0], 4


def classify(d, base, o, n, regvals, curmsg):
    """Use of register n loaded at offset o: scan forward a few instructions."""
    for k in range(1, 14):
        q = o + 2 * k
        if q + 2 > len(d):
            break
        w = struct.unpack_from('>H', d, q)[0]
        hi = w >> 12
        if hi == 1 and (w >> 4) & 15 == n:                     # mov.l Rn,@(disp,Rm)
            m = (w >> 8) & 15
            if regvals.get((m, q)) is not None and regvals[(m, q)] + (w & 15) * 4 == curmsg:
                return 'curmsg', None
            return 'store', None
        if hi == 2 and w & 15 == 2 and (w >> 4) & 15 == n:     # mov.l Rn,@Rm
            m = (w >> 8) & 15
            if regvals.get((m, q)) == curmsg:
                return 'curmsg', None
            return 'store', None
        if w & 0xF0FF == 0x400B:                               # jsr @Rm (+ delay slot)
            m = (w >> 8) & 15
            ds = struct.unpack_from('>H', d, q + 2)[0] if q + 4 <= len(d) else 0
            # the id stored to the message global in the delay slot, i.e. just before the call runs
            # (S1 X1OP103 0x0605F9D2: jsr @r13; mov.l r1,@(20,r2)); missed until 14 Oct 2026
            if ds >> 12 == 1 and (ds >> 4) & 15 == n:          # mov.l Rn,@(disp,Rm2)
                m2 = (ds >> 8) & 15
                if regvals.get((m2, q + 2)) is not None and regvals[(m2, q + 2)] + (ds & 15) * 4 == curmsg:
                    return 'curmsg', None
            if ds >> 12 == 2 and ds & 15 == 2 and (ds >> 4) & 15 == n and regvals.get(((ds >> 8) & 15, q + 2)) == curmsg:
                return 'curmsg', None                          # mov.l Rn,@Rm2
            reg = n
            if ds >> 12 == 6 and ds & 15 == 3 and (ds >> 4) & 15 == n:   # mov Rn,Rx in delay slot
                reg = (ds >> 8) & 15
            if 4 <= reg <= 7:
                return 'arg r%d' % reg, regvals.get((m, q))
            return 'other', regvals.get((m, q))
        if hi == 6 and w & 15 == 3 and (w >> 4) & 15 == n:     # mov Rn,Rx
            n = (w >> 8) & 15
            continue
        if (w >> 8) & 15 == n and hi in (0xD, 0x9, 0xE, 0x6):  # register overwritten
            return 'other', None
    return 'other', None


def reg_values(d, base, loads):
    """Very small constant propagation: value of Rm known at offset q if loaded within the
    previous 24 instructions by a literal load and not obviously overwritten."""
    last = {}
    out = {}
    byoff = {o: (n, v) for o, n, a, v, s in loads if s == 4}
    for o in range(0, len(d) - 1, 2):
        for m, (v, at) in list(last.items()):
            if o - at > 48:
                del last[m]
            else:
                out[(m, o)] = v
        if o in byoff:
            n, v = byoff[o]
            last[n] = (v, o)
    return out


def scan_scene(d, base, lo, hi, curmsg):
    loads = list(literal_loads(d, base))
    rv = reg_values(d, base, loads)
    sites = []
    for o, n, a, v, s in loads:
        if lo <= v < hi:
            use, tgt = classify(d, base, o, n, rv, curmsg)
            sites.append(dict(pc=base + o, pool=base + a, value=v, size=s, use=use, target=tgt))
    return sites


def apply_shift(data, base, sites, delta):
    """Add delta to the pool words of message sites. Refuses a pool word that is shared with
    a load not in `sites` (e.g. the same constant used as a flag number)."""
    d = bytearray(data)
    loads = list(literal_loads(data, base))
    users = collections.defaultdict(set)
    for o, n, a, v, s in loads:
        users[a].add(base + o)
    chosen = {s['pool'] - base: s for s in sites}
    pcs = {s['pc'] for s in sites}
    for a, s in chosen.items():
        if not users[a] <= pcs:
            raise ValueError('pool word %08X also loaded at %s' % (base + a, ', '.join('%08X' % p for p in users[a] - pcs)))
        fmt = '>I' if s['size'] == 4 else '>H'
        struct.pack_into(fmt, d, a, struct.unpack_from(fmt, d, a)[0] + delta)
    return bytes(d)


def scan(tag, all_ids=False, ranges_dir=x5lib.WORK):
    iso, files = x5lib.disc_files(tag)
    byidx = {f['dirindex']: f for f in files}
    byname = {f['name']: f for f in files}
    x002 = byname['X002.BIN']
    d2 = iso.read(x002['lba'], x002['size'])
    pairs = []; o = SCENE_TABLE[tag]
    while o + 16 <= len(d2):
        r = struct.unpack_from('>8H', d2, o); o += 16
        a, b = byidx.get(r[1]), byidx.get(r[3])
        if not (a and b and a['name'].startswith('X1') and b['name'].startswith('X5')):
            break
        if (a['name'], b['name']) not in pairs:
            pairs.append((a['name'], b['name']))
    dstart = {}
    rp = os.path.join(ranges_dir, 'ranges_%s.json' % tag)
    if os.path.exists(rp):
        with open(rp, encoding='utf-8') as f:
            dstart = {k: int(v, 16) for k, v in json.load(f)['dialogue_start'].items()}
    counts = {}
    rows = []
    for x1, x5 in pairs:
        if x5 not in counts:
            f = byname[x5]
            counts[x5] = len(x5lib.X5(iso.read(f['lba'], f['size']), x5).strings)
        lo = 1 if all_ids else dstart.get(x5, 1)
        f = byname[x1]
        d = iso.read(f['lba'], f['size'])
        for s in scan_scene(d, X1BASE[tag], lo, counts[x5], CURMSG[tag]):
            s.update(x1=x1, x5=x5, dialogue=s['value'] >= dstart.get(x5, 1 << 30))
            rows.append(s)
    return rows


if __name__ == '__main__':
    ap = argparse.ArgumentParser()
    ap.add_argument('tags', nargs='+')
    ap.add_argument('--all', action='store_true')
    ap.add_argument('--out', default=x5lib.WORK)
    a = ap.parse_args()
    for t in a.tags:
        rows = scan(t, a.all, a.out)
        p = os.path.join(a.out, 'msgrefs_%s.csv' % t)
        with open(p, 'w', newline='', encoding='utf-8') as f:
            w = csv.writer(f)
            w.writerow(['x1', 'x5', 'pc', 'pool', 'value', 'size', 'use', 'target', 'in_dialogue_range'])
            for r in rows:
                w.writerow([r['x1'], r['x5'], '%08X' % r['pc'], '%08X' % r['pool'], '%03X' % r['value'], r['size'],
                            r['use'], r['target'] is not None and '%08X' % r['target'] or '', r['dialogue']])
        c = collections.Counter(r['use'] for r in rows)
        tg = collections.Counter('%s -> %08X' % (r['use'], r['target']) for r in rows if r['target'] is not None)
        print('%s: %d sites in %d scenes: %s' % (t, len(rows), len({r['x1'] for r in rows}), dict(c.most_common())))
        print('   top call targets:', ', '.join('%s (%d)' % kv for kv in tg.most_common(8)))
        print('   ->', p)
