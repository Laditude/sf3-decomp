"""Scenario 1 scene files in Scenario 3's layout (docs/PORT_S1.md §2).

S1 loads scene files at 0x0605F000 and its field scenes have a 7-slot header: 0 init, 1 talk table,
2 actor placement, 3 entry points, 4 scene-start event, 5/6 object lookup. S1's warps are one table
in X002 (0x0602DBB8, sections headed by the scene number) and it has no place-name list. S3 loads
scene files at 0x0605E000 with a 9-slot field header: 0 init, 1 talk, 2 warps, 3 actors, 4 entry
points, 5 start event, 6/7 object lookup, 8 place names; X002's warp resolver reads the scene's own
table through slot 2, in the same word format.

convert_field(data, warps) builds the S3 file: S3's header, then the scene's warp sections and an
empty place-name list, then S1's body (everything after its header). Every pointer into the scene
moves with it: 32-bit code literals and data words whose value lies in the scene's region
(0x0605F000 up to 0x06068000, which includes the work memory past the file's end, so that keeps its
place after the body), and header references by slot. Words in the coordinate fields of actor
placement records are left alone (16.16 values near 1542 would look like scene addresses).
-> (bytes, report dict)."""
import os, sys, struct
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', 'sh2')); sys.path.insert(0, HERE)
from x1scan import Scene

S1_BASE, S3_BASE, SCENE_HI = 0x0605F000, 0x0605E000, 0x06068000
STUB = 0xD001402B
S1_FIELD_SLOTS, S3_FIELD_SLOTS = 7, 9
S1_ACTORS = 2                       # S1 header slot of the actor placement list
FIELD_MAP = {0: 0, 1: 1, 2: 3, 3: 4, 4: 5, 5: 6, 6: 7}   # S1 slot -> S3 slot


def header_slots(d, base):
    """number of header entries (12-byte stubs or data pointers into the file) at the file start"""
    k = 0
    while 12 * k + 12 <= len(d):
        w = struct.unpack_from('>I', d, 12 * k)[0]
        if w != STUB and not base <= w < base + len(d): break
        k += 1
    return k


def actor_coord_words(d, base, lists):
    """offsets of the x, y, z words of every 24-byte actor record in the given lists"""
    out = set()
    for t in lists:
        o = t - base
        while 0 <= o and o + 24 <= len(d):
            if struct.unpack_from('>h', d, o)[0] == -1: break
            out |= {o + 8, o + 12, o + 16}
            o += 24
    return out


def convert_field(data, warps):
    d = data
    h1 = header_slots(d, S1_BASE)
    if h1 != S1_FIELD_SLOTS: raise ValueError(f'{h1} header slots: not an S1 field scene')
    s = Scene(d, base=S1_BASE)
    body_s1 = S1_BASE + 12 * h1
    extra = b''.join(struct.pack('>I', w) for w in warps) + struct.pack('>hh', -1, -1)   # warps, place names
    body_s3 = S3_BASE + 12 * S3_FIELD_SLOTS + len(extra)
    delta = body_s3 - body_s1

    def reloc(v):
        if S1_BASE <= v < body_s1:
            k, r = divmod(v - S1_BASE, 12)
            return S3_BASE + 12 * FIELD_MAP[k] + r
        return v + delta

    inside = lambda v: S1_BASE <= v < SCENE_HI
    # actor lists: header slot 2 and lists passed in code (any internal literal pointing at a run of
    # 24-byte records ending in -1 is treated as one only via the header here; code-passed lists are
    # found by the retarget/charmap passes later, so only their pointers move, not their fields)
    act = struct.unpack_from('>I', d, 12 * S1_ACTORS)[0]
    skip = actor_coord_words(d, S1_BASE, [act])
    sites = {}                                          # file offset -> (old, new, kind)
    for lit, sz in s.lits.items():
        if sz != 4: continue
        o = lit - S1_BASE; v = struct.unpack_from('>I', d, o)[0]
        if inside(v) and o >= 12 * h1: sites[o] = (v, reloc(v), 'code literal')
    cov = s.covered()
    for o in range(12 * h1, len(d) - 3, 4):
        a = S1_BASE + o
        if a in cov or a + 3 in cov or o in skip or o in sites: continue
        v = struct.unpack_from('>I', d, o)[0]
        if inside(v): sites[o] = (v, reloc(v), 'data word')
    body = bytearray(d[12 * h1:])
    for o, (v, n, kind) in sites.items(): struct.pack_into('>I', body, o - 12 * h1, n)
    hdr = bytearray(12 * S3_FIELD_SLOTS)
    for k in range(h1):
        e = bytearray(d[12 * k:12 * k + 12])
        if struct.unpack_from('>I', e, 0)[0] == STUB: struct.pack_into('>I', e, 8, reloc(struct.unpack_from('>I', e, 8)[0]))
        else: struct.pack_into('>I', e, 0, reloc(struct.unpack_from('>I', e, 0)[0]))
        hdr[12 * FIELD_MAP[k]:12 * FIELD_MAP[k] + 12] = e
    struct.pack_into('>III', hdr, 12 * 2, S3_BASE + 12 * S3_FIELD_SLOTS, 0, 0)             # warps
    struct.pack_into('>III', hdr, 12 * 8, S3_BASE + 12 * S3_FIELD_SLOTS + len(extra) - 4, 0, 0)   # place names
    out = bytes(hdr) + extra + bytes(body)
    top = max([n for v, n, k in sites.values()] + [S3_BASE + len(out)])
    rep = dict(header_s1=h1, delta=delta, size=len(out), code_literals=sum(1 for x in sites.values() if x[2] == 'code literal'),
               data_words=sum(1 for x in sites.values() if x[2] == 'data word'), warps=len(warps), highest=top,
               data_sites=[(S3_BASE + 12 * S3_FIELD_SLOTS + len(extra) + o - 12 * h1, v, n) for o, (v, n, k) in sorted(sites.items()) if k == 'data word'])
    if top >= SCENE_HI: raise ValueError(f'scene reaches {top:08X}')
    return out, rep


S1_BATTLE_SLOTS, S3_BATTLE_SLOTS = 31, 45
BATTLE_MAP = {k: k if k < 2 else k + 1 for k in range(S1_BATTLE_SLOTS)}    # S1 slot -> S3 slot
S1_TABLES = 2                       # S1 battle header slot of P (S3 slot 3): +0 -> 5 placement tables
TABLE_S1, TABLE_S3, SHIFT = 0x142A, 0x101A, 0x410   # 72 / 52 slots of 0x34 from +0x0A; later parts move
SLOTS_AT, SLOT, S1_SLOTS, S3_SLOTS = 0x0A, 0x34, 72, 52
TERRAIN_SLOTS = (37, 38, 39, 40)    # filled in by the port (S1 X012 functions, PORT_S1.md §6)
# S3 battle slots S1 has no source for: the defaults most S3/S2 battles carry
RET0, RETV, RETM1 = bytes.fromhex('000BE000'), bytes.fromhex('000B0009'), bytes.fromhex('000BE0FF')
SLOT42, SLOT44 = bytes.fromhex('E1FF2411000BE000'), bytes.fromhex('000B604F')
DEFAULTS = {33: RET0, 34: RET0, 35: RETV, 36: RET0, 37: RET0, 38: RET0, 39: RET0, 40: RET0,
            41: RETM1, 42: SLOT42, 43: RETM1, 44: SLOT44}
SLOT32 = bytes(16)                  # map objects per active force: none


def tables(d, base, p):
    """placement tables of a battle file: P+0 -> up to 5 table addresses"""
    lst = struct.unpack_from('>I', d, p - base)[0] - base
    return [t for t in struct.unpack_from('>5I', d, lst) if t]


def convert_battle(data, warps):
    """S1 battle file -> S3 layout: a 45-slot header (S1 slot k -> k for k < 2, else k + 1; slot 2 =
    warps; slots 32-44 the defaults above, 37-40 to be pointed at the terrain functions by the port),
    placement tables from 72 to 52 slots in place (the parts after the slots move 0x410 earlier;
    0x410 zero bytes stay at each table's end, so nothing else in the body moves). An S1 table is
    0x142A bytes (spawn points: 72 x 4 from +0x130A); converted, 0x101A of S3's layout.
    -> (bytes, report dict)"""
    d = data
    h1 = header_slots(d, S1_BASE)
    if h1 != S1_BATTLE_SLOTS: raise ValueError(f'{h1} header slots: not an S1 battle scene')
    s = Scene(d, base=S1_BASE)
    body_s1 = S1_BASE + 12 * h1
    stub = next(d[12 * k:12 * k + 8] for k in range(h1) if struct.unpack_from('>I', d, 12 * k)[0] == STUB)
    extra = bytearray(b''.join(struct.pack('>I', w) for w in warps))
    blobs = {}
    for k, c in sorted(DEFAULTS.items()):               # one copy of each distinct stub body
        if c not in blobs: blobs[c] = len(extra); extra += c
    while len(extra) % 4: extra += bytes.fromhex('0009')
    s32 = len(extra); extra += SLOT32
    hdr_len = 12 * S3_BATTLE_SLOTS
    body_s3 = S3_BASE + hdr_len + len(extra)
    delta = body_s3 - body_s1
    tabs = tables(d, S1_BASE, struct.unpack_from('>I', d, 12 * S1_TABLES)[0])

    def reloc(v):
        if S1_BASE <= v < body_s1:
            k, r = divmod(v - S1_BASE, 12)
            return S3_BASE + 12 * BATTLE_MAP[k] + r
        for t in tabs:
            if t + SLOTS_AT + S3_SLOTS * SLOT <= v < t + TABLE_S1:
                if v < t + SLOTS_AT + S1_SLOTS * SLOT:
                    raise ValueError(f'reference into slots 52-71 of table {t:08X}: {v:08X}')
                return v - SHIFT + delta
        return v + delta

    inside = lambda v: S1_BASE <= v < SCENE_HI
    skip = set()
    for t in tabs: skip |= set(range(t - S1_BASE, t - S1_BASE + TABLE_S1))
    sites = {}
    for lit, sz in s.lits.items():
        if sz != 4: continue
        o = lit - S1_BASE; v = struct.unpack_from('>I', d, o)[0]
        if inside(v) and o >= 12 * h1: sites[o] = (v, reloc(v), 'code literal')
    cov = s.covered()
    for o in range(12 * h1, len(d) - 3, 4):
        a = S1_BASE + o
        if a in cov or a + 3 in cov or o in skip or o in sites: continue
        v = struct.unpack_from('>I', d, o)[0]
        if inside(v): sites[o] = (v, reloc(v), 'data word')
    body = bytearray(d[12 * h1:])
    for o, (v, n, kind) in sites.items(): struct.pack_into('>I', body, o - 12 * h1, n)
    used = 0
    for t in tabs:                                      # 72 -> 52 slots, in place
        o = t - body_s1; tb = bytes(body[o:o + TABLE_S1])
        n = struct.unpack_from('>h', tb, 0)[0]
        if n > S3_SLOTS: raise ValueError(f'table {t:08X}: {n} slots')
        used = max(used, n)
        nt = tb[:SLOTS_AT + S3_SLOTS * SLOT] + tb[SLOTS_AT + S1_SLOTS * SLOT:]
        assert len(nt) == TABLE_S3
        body[o:o + TABLE_S1] = nt + bytes(SHIFT)
    hdr = bytearray(hdr_len)
    for k in range(h1):
        e = bytearray(d[12 * k:12 * k + 12])
        if struct.unpack_from('>I', e, 0)[0] == STUB: struct.pack_into('>I', e, 8, reloc(struct.unpack_from('>I', e, 8)[0]))
        else: struct.pack_into('>I', e, 0, reloc(struct.unpack_from('>I', e, 0)[0]))
        hdr[12 * BATTLE_MAP[k]:12 * BATTLE_MAP[k] + 12] = e
    struct.pack_into('>III', hdr, 12 * 2, S3_BASE + hdr_len, 0, 0)                     # warps
    struct.pack_into('>III', hdr, 12 * 32, S3_BASE + hdr_len + s32, 0, 0)              # map objects
    for k, c in DEFAULTS.items():
        hdr[12 * k:12 * k + 8] = stub; struct.pack_into('>I', hdr, 12 * k + 8, S3_BASE + hdr_len + blobs[c])
    out = bytes(hdr) + bytes(extra) + bytes(body)
    top = max([n for v, n, k in sites.values()] + [S3_BASE + len(out)])
    rep = dict(header_s1=h1, delta=delta, size=len(out), tables=len(tabs), most_slots=used,
               code_literals=sum(1 for x in sites.values() if x[2] == 'code literal'),
               data_words=sum(1 for x in sites.values() if x[2] == 'data word'), warps=len(warps), highest=top)
    if top >= SCENE_HI: raise ValueError(f'scene reaches {top:08X}')
    return out, rep


def warp_sections(x002, base, table, scenes):
    """S1 X002's warp table (word list, sections headed by a scene number, bits 14..9 zero) -> the
    sections of `scenes`, ended by a 0x1FF section"""
    o = table - base; out = []; cur = None
    while o + 4 <= len(x002):
        w = struct.unpack_from('>I', x002, o)[0]; o += 4
        if w == 0xFFFFFFFF: break
        if (w >> 9) & 0x3F == 0:
            cur = w & 0x1FF
            if cur == 0x1FF: break
        if cur in scenes: out.append(w)
    return out + [0x1FF]


S1_X002 = 0x06028800
S1_WARPS = 0x0602DBB8               # S1 X002: every scene's warps
S1_SCENES = (0x47A4, 173)           # S1 X002 offset and rows of the scene table (S3's 16-byte layout)


def main():
    """python -I s1layout.py WORK: every S1 field scene in S3's layout -> WORK/S1/X1S3 (report.txt)"""
    import json, argparse, collections
    ap = argparse.ArgumentParser(); ap.add_argument('work'); a = ap.parse_args()
    src = os.path.join(a.work, 'S1'); out = os.path.join(src, 'X1S3'); os.makedirs(out, exist_ok=True)
    x002 = open(os.path.join(src, 'X002.BIN'), 'rb').read()
    names = {f['dirindex']: f['name'] for f in json.load(open(os.path.join(src, 'files.json'), encoding='utf-8'))}
    rows = collections.defaultdict(set)
    for r in range(S1_SCENES[1]):
        rows[names.get(struct.unpack_from('>H', x002, S1_SCENES[0] + 16 * r + 2)[0])].add(r)
    rep = []
    for fn in sorted(os.listdir(os.path.join(src, 'X1'))):
        d = open(os.path.join(src, 'X1', fn), 'rb').read()
        h = header_slots(d, S1_BASE)
        if h not in (S1_FIELD_SLOTS, S1_BATTLE_SLOTS):
            rep.append(f'{fn}: {h} header slots, neither a field nor a battle scene (not converted)'); continue
        w = warp_sections(x002, S1_X002, S1_WARPS, rows.get(fn, set()))
        try: data, r = (convert_field if h == S1_FIELD_SLOTS else convert_battle)(d, w)
        except ValueError as e:
            rep.append(f'{fn}: not converted: {e}'); continue
        open(os.path.join(out, fn), 'wb').write(data)
        kind = 'field' if h == S1_FIELD_SLOTS else f"battle, {r['tables']} tables, up to {r['most_slots']} slots"
        rep.append(f"{fn} ({kind}): rows {sorted(rows.get(fn, []))}, moved {r['delta']:+#x}, {r['code_literals']} code literals, "
                   f"{r['data_words']} data words, {len(w) - 1} warp words, {r['size']} bytes, reaches {r['highest']:08X}")
    open(os.path.join(out, 'report.txt'), 'w', encoding='utf-8').write('\n'.join(rep) + '\n')
    print(f"{sum(1 for x in rep if '(field)' in x)} S1 field and {sum(1 for x in rep if '(battle' in x)} battle scenes -> {out}")


if __name__ == '__main__':
    main()
