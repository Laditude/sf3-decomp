"""Item ids of a ported scenario on the merged engine (SF3X build 39; scratch report s1items_report.md).

S3 has 300 items (ids 1-299, 0 = the empty slot); SF3X allows 511. A source item keeps its id when S3
has the same name and the same data at that id (228 of S1's, all of S2's but its six ruin maps); it
maps to another S3 id with the same name and data; otherwise it becomes a new item (its own row,
name and description from the source disc, built at port time) at an id from the bank's range
(NEW_BASE, or item_ids.json). S1: Gladius, Dark Rapier, Pulsar Shot, Negate Cane, Spark Blade, the
bound Elbesem Orb (S3's 0xEF Orb row plus flag 0x08: X1Z_AS takes it from Kahn by clearing his
accessory word, which only works while it cannot be unequipped) and six ruin maps; S2: its six ruin
maps (each scenario's ruins test for their own maps).

Remapped where the port finds item ids: treasure rows of every scene (event table at header +0x0C:
12-byte rows, type 0x100 chest / 0x101 hidden, item at +0x0A), the bank's monster records (X019:
weapon +28, accessory +30, items +32..+38, drop +58), code literals at listed sites (16-bit pool
words; found by the bytes around the site in the source file: S1's bound Orb and ruin-map checks, S2's
ruin-map checks in its story battles and X1AIRO's gift, build 50) and the shop lists (X023). Ids the
item audit found elsewhere were left alone on purpose (battle-placement held items use no remapped
id; other matches are not items)."""
import json, os, struct

HERE = os.path.dirname(os.path.abspath(__file__))
S3_NAMES, S3_ROWS, ROW = 0x51C, 0x0602D54C, 24
NEW_BASE = {'S1': 0x1D0, 'S2': 0x1E0}
X019_FIELDS = (28, 30, 32, 34, 36, 38, 58)
TYPE_CHEST = (0x100, 0x101)
SHOPS = 41


def rows(x002, base, table, n):
    return [x002[table - base + ROW * i:table - base + ROW * (i + 1)] for i in range(n)]


def pinned_remap(tag, n):
    """{source id: merged id} of the scenario's items that don't keep their id, from tools/port/item_remap.json (ids only,
    made by this module's name rule on the translated discs; 30 Nov 2026, SF3PC request 44). The rule below compares the
    source's item names with S3's, which only works when both discs are in the same language: S1's US names against the
    translation's S3 made 102 "new" items instead of 12 (0xEA, a ruin map, 0x22F instead of 0x1D7), and with a Japanese S3
    241. The item data of a scenario's disc is one game whatever the language, so its ids don't come from the names.
    None when the file has no entry for TAG or the table isn't the 256 items."""
    p = os.path.join(HERE, 'item_remap.json')
    if n != 256 or not os.path.exists(p): return None
    t = json.load(open(p, encoding='utf-8')).get(tag)
    return {int(k, 0): int(v, 0) for k, v in t.items()} if t else None


def item_map(tag, src_rows, src_names, src_descs, s3_rows, s3_names):
    """-> (remap {source id: merged id}, new items [{id, src, row, name, desc}])"""
    over = {}
    p = os.path.join(HERE, 'item_ids.json')
    if os.path.exists(p):
        over = {int(k, 0): int(v, 0) for k, v in json.load(open(p, encoding='utf-8')).get(tag, {}).items()}
    by_name = {}
    for i, nm in enumerate(s3_names):
        if nm.strip(): by_name.setdefault(nm, []).append(i)
    pinned = pinned_remap(tag, len(src_rows))
    if pinned:                                   # (30 Nov 2026) the ids of the project's own run, whatever the discs' language
        new = []
        for i, nid in sorted(pinned.items()):
            if not any(src_rows[i]): raise SystemExit(f'{tag} item {i:#x}: an empty row, not the item table of the game')
            if nid >= NEW_BASE[tag]: new.append(dict(id=nid, src=i, row=src_rows[i].hex(), name=src_names[i], desc=src_descs[i]))
        return dict(pinned), new
    remap, new, nxt = {}, [], NEW_BASE[tag]
    for i, nm in enumerate(src_names):
        if i == 0 or not nm.strip() or 'NOT SET' in nm.upper(): continue
        if i < len(s3_names) and s3_names[i] == nm: continue                 # same item, same id
        same = [j for j in by_name.get(nm, []) if s3_rows[j] == src_rows[i]]
        if same: remap[i] = same[0]; continue
        nid = over.get(i)
        if nid is None:
            while nxt in over.values(): nxt += 1
            nid = nxt; nxt += 1
        remap[i] = nid
        new.append(dict(id=nid, src=i, row=src_rows[i].hex(), name=nm, desc=src_descs[i]))
    return remap, new


def filled_slots(src_rows, s3_rows, src_names, src_descs):
    """items a source disc adds in slots S3 leaves empty (S3's row all zero, the source's not): they keep
    their id (build 81: the PD's Thunder Wand, 0x12B, Jane's starting weapon) -> [{id, src, row, name, desc}]"""
    return [dict(id=i, src=i, row=src_rows[i].hex(), name=src_names[i], desc=src_descs[i])
            for i in range(1, min(len(src_rows), len(s3_rows)))
            if not any(s3_rows[i]) and any(src_rows[i])]


def icon_from(row, s3_rows):
    """an S3 item to borrow the icon of: the same item type with the nearest attack (maps: S3's at the
    same id, set by the caller)"""
    t, at = row[2], row[6]
    c = [(abs(r[6] - at), j) for j, r in enumerate(s3_rows) if j and r[2] == t and any(r)]
    return min(c)[1] if c else 0


def _fix(word, remap):
    i = word & 0x1FF
    return (word & ~0x1FF) | remap[i] if i in remap and word not in (0xFFFF,) else word


def remap_treasure(d, base, remap):
    """event table (header +0x0C) chest / hidden-item rows -> number changed"""
    if len(d) < 16: return 0
    p = struct.unpack_from('>I', d, 0x0C)[0]
    if not base <= p < base + len(d): return 0
    o, k, n = p - base, 0, 0
    while o + 12 <= len(d) and k < 256:
        r = struct.unpack_from('>6H', d, o)
        if r[0] == 0xFFFF: break
        if r[4] in TYPE_CHEST and (r[5] & 0x1FF) in remap:
            struct.pack_into('>H', d, o + 10, _fix(r[5], remap)); n += 1
        o += 12; k += 1
    return n


def remap_sites(d, src, src_base, sites, fn, remap):
    """code literals: sites [(file, source address, old id)] (mov.w @(disp,PC) pool words), found in d by
    the 16 source bytes from 4 before the site (12 Nov 2026: no overrides, the remap only).
    -> list of (address, old, new) changed; raises if a site is not found or not as expected"""
    out = []
    for f, a, old in sites:
        if f != fn: continue
        o = a - src_base
        ctx = src[o - 4:o + 12]
        hits, i = [], d.find(ctx)
        while i >= 0: hits.append(i); i = d.find(ctx, i + 1)
        if len(hits) != 1: raise SystemExit(f'{fn} {a:08X}: item site found {len(hits)} times')
        at = hits[0] + 4
        op = struct.unpack_from('>H', d, at)[0]
        if op >> 12 != 9: raise SystemExit(f'{fn} {a:08X}: not mov.w @(disp,PC) ({op:04X})')
        pool = at + 4 + 2 * (op & 0xFF)
        v = struct.unpack_from('>H', d, pool)[0]
        if v != old: raise SystemExit(f'{fn} {a:08X}: literal {v:#x}, expected {old:#x}')
        new = remap.get(old, old)
        struct.pack_into('>H', d, pool, new); out.append((a, old, new))
    return out


def remap_x019(stats, n, remap):
    """monster records (0x4C bytes): weapon, accessory, items, drop -> number changed"""
    s, k = bytearray(stats), 0
    for m in range(n):
        for f in X019_FIELDS:
            o = 0x4C * m + f
            w = struct.unpack_from('>H', s, o)[0]
            if w and w != 0xFFFF and (w & 0x1FF) in remap:
                struct.pack_into('>H', s, o, _fix(w, remap)); k += 1
    return bytes(s), k


def shop_lists(x023, base, table, remap):
    """X023 shop table (41 pointers to 0-ended u32 item lists) -> [list or None] with remapped ids"""
    out = []
    for i in range(SHOPS):
        p = struct.unpack_from('>I', x023, table - base + 4 * i)[0]
        if not p: out.append(None); continue
        o, lst = p - base, []
        while True:
            v = struct.unpack_from('>I', x023, o)[0]
            if not v: break
            lst.append(remap.get(v & 0x1FF, v & 0x1FF) | (v & ~0x1FF)); o += 4
        out.append(lst)
    return out


def shop_block(lists, at):
    """bank data block at cart cache-through address `at`: 41 u32 pointers (0 = none), then the lists"""
    head, body = bytearray(4 * SHOPS), bytearray()
    for i, lst in enumerate(lists):
        if lst is None: continue
        struct.pack_into('>I', head, 4 * i, at + 4 * SHOPS + len(body))
        body += b''.join(struct.pack('>I', v) for v in lst) + bytes(4)
    return bytes(head + body)
