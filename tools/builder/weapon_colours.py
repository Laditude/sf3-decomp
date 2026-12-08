"""Writes weapon_colours_gen.h: the data OPT_WEAPON_COLOURS' hook in X014 reads (Quality of life: each weapon drawn in its item's colours;
docs/WEAPON_MODELS.md "Item colours" and "Handover to the decomp"; the owner, 4 Dec 2026).

    python -I tools/builder/weapon_colours.py [--check] [--out FILE] [--disc IMAGE ...]     (default: the S3 and Premium Disc images)
    weapon_colours.item_tables() -> the per-item data (the project's own: data/weapon_models/item_colours.json)
    weapon_colours.models_of(disc_image) -> {hash: model}   (the player's disc: roles by Weapon.roles(), never committed)

What the file holds (C: decomp/include/weapon_colours.h):
  wc_pal[]    the 15-bit colour words (0x8000 | b << 10 | g << 5 | r) the items use, once each
  wc_items[]  one row per item with a spec, a byte array ended by two zero bytes: {id & 0xFF, id >> 8 | mask << 1} then the palette
              indices of blade, guard, grip and, for each set bit of mask (bit 0 blade2, 1 tip, 2 fuller, 3 jewel, 4 pommel,
              5 inner), that colour: what weaponcolour.colour_of() resolves a role to, the rest fall back as it does
  wc_hash[], wc_idx[], wc_off[], wc_roles[]   per weapon model of the player's discs (the hash of the weapon part's points, polygon
              corners and the three attribute words that say what a polygon is made of: x014's record hash, record_hash() here, sorted)
              the index of its role blob (equal blobs are shared), wc_off[index] the blob's offset in wc_roles:
              {polygon count, then runs: (role code << 4 | run - 1), then the texture list (phase 2): the count of entries and per
              entry two bytes (step from the previous texture number << 4 | role code; the texture's reference brightness * 255; wc_t0[model] the
              first number): the weapon's own textures that the body does not draw too, tinted at load by their role}. Role codes: 0 as it is (textured polygons,
              'keep', gems and bands), 1 blade, 2 blade's +y bevels (blade2), 3 tip, 4 tip's +y bevels, 5 middle (the fuller),
              6 grip, 7 guard, 8 jewel, 9 pommel, 10 inner (a flat inner part: the item's jewel)
The file is generated from the player's discs for each build and is not in the repository (.gitignore); x014.c includes it only
when it exists (no file: the switch changes nothing)."""
import os, sys, json, struct, argparse

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.normpath(os.path.join(HERE, '..', '..'))
OUT = os.path.join(REPO, 'decomp', 'include', 'weapon_colours_gen.h')
GEN_NAME = 'weapon_colours_gen.h'
OPTIONAL = ('blade2', 'tip', 'fuller', 'jewel', 'pommel', 'inner')          # the mask's bits 0-5
TYPE_NAMES = 0x81B                                                           # S3's text: weapon type names (rigs.TYPE_NAMES)
M32 = 0xFFFFFFFF


def _wc():
    sys.path[:0] = [p for p in (os.path.join(REPO, 'tools', 'randomizer'), os.path.join(REPO, 'tools', 'data')) if p not in sys.path]
    import weaponcolour
    return weaponcolour


# ---- the items ----------------------------------------------------------------------------------------------------------
_REG = {}


def game_id(iid, name=None):
    """the id an item has in the engine's item table. item_colours.json is keyed by the items workbook's ids, which for S1's and S2's own items are
    SF3X's (0x1D0-0x1DB, 0x1E0-0x1E5: Gladius, Dark Rapier, Pulsar Shot, Negate Cane, Spark Blade ...); every build of the banks pipeline (the S1 and
    S2 Standalones and the all-in-one: OPT_SCENARIO_BANKS, banks_build.py ITEM_REMAP) holds them at the registry's ids (data/registry/items.json, keys
    S1_GLADIUS 0x12C ...), found here by the item's name; an S3-range id (an S1 / S2 item S3 also has) is the same everywhere. NAME: the workbook's
    name of the item (item_colours.json). Without a name or with a registry that lacks the item, the SF3X offset (banks.h BANK_ITEM_S1)."""
    if not (0x1D0 <= iid < 0x200): return iid
    if not _REG:
        import json
        with open(os.path.join(REPO, 'data', 'registry', 'items.json'), encoding='utf-8') as f:
            for it in json.load(f)['items']: _REG[it['key']] = int(it['id'], 16)
    if name:
        key = ('S1_' if iid < 0x1E0 else 'S2_') + ''.join(ch if ch.isalnum() else '_' for ch in name.upper())
        if key in _REG: return _REG[key]
    return iid - 0x1D0 + 0x12C if iid < 0x1E0 else iid - 0x1E0 + 0x138


def item_tables(specs=None):
    """(palette [word], rows bytes): the items' spec as the header holds it. specs: {'0x001': spec} (default: item_colours.json)"""
    wc = _wc()
    specs = wc.specs() if specs is None else specs
    pal, rows = [], bytearray()
    idx = lambda c: pal.index(wc.word(c)) if wc.word(c) in pal else (pal.append(wc.word(c)) or len(pal) - 1)
    for key in sorted(specs, key=lambda k: game_id(int(k, 16), specs[k].get('name'))):
        s, iid = specs[key], game_id(int(key, 16), specs[key].get('name'))
        if iid >= 0x200: raise ValueError(f'item {key}: ids above 0x1FF do not fit the table')
        mask = sum(1 << i for i, k in enumerate(OPTIONAL) if s.get(k))
        rows += bytes([iid & 0xFF, iid >> 8 | mask << 1, idx(s['blade']), idx(s['guard']), idx(s['grip'])])
        rows += bytes(idx(s[k]) for k in OPTIONAL if s.get(k))
    if len(pal) > 255: raise ValueError('more than 255 colours')
    return pal, bytes(rows) + b'\0\0'


def resolve(spec, code):
    """the colour ('#rrggbb') an item gives a polygon of role code (None: left as it is), as the C resolves it from the row"""
    b, g, gr = spec['blade'], spec['guard'], spec['grip']
    o = lambda k: spec.get(k)
    return {0: None, 1: b, 2: o('blade2') or b, 3: o('tip') or b, 4: o('tip') or o('blade2') or b, 5: o('fuller') or b,
            6: gr, 7: g, 8: o('jewel') or g, 9: o('pommel') or g, 10: o('inner') or b}[code]


# ---- the models ---------------------------------------------------------------------------------------------------------
def record_hash(m, off):
    """the hash x014's weapon_colours.h computes over a part record (6 words: points, count, polygons, count, attributes, normals)
    of a mesh chunk m (offsets in the record are offsets into m): the counts, the points' words, each polygon's corner words
    (+12, +16) and its attribute's texture, colour and type halfwords (+2, +6, +10)"""
    pt, npt, pl, npl, at, _vn = struct.unpack_from('>6I', m, off)
    h = (npt | npl << 16) & M32
    fnv = lambda h, v: ((h ^ v) * 16777619) & M32                  # FNV-1a over words (no rotate: the SH-2's shifts by 27 are a libgcc call)
    for i in range(npt * 3): h = fnv(h, struct.unpack_from('>I', m, pt + 4 * i)[0])
    for i in range(npl):
        a, b = struct.unpack_from('>II', m, pl + 20 * i + 12)
        h = fnv(fnv(h, a), b)
        t, c, k = (struct.unpack_from('>H', m, at + 12 * i + o)[0] for o in (2, 6, 10))
        h = fnv(fnv(h, t << 16 | c), k)
    return h


def role_codes(W, wtype=None):
    """[role code of each polygon] of a Weapon (weaponcolour.Weapon), the weapon type's name for the role overrides"""
    out = []
    for p, r in zip(W.polys, W.roles(wtype)):
        if W.textured(p) or r in ('keep', 'gem', 'band'): out.append(0); continue
        upper = p['n'][1] > 0.05 and abs(p['n'][0]) > 0.3
        if r.startswith('inner'):
            if r.partition(':')[2] not in ('', 'blade'): raise ValueError(f'role {r}: the table has no code for another plate')
            out.append(10)
        else:
            out.append({'blade': 2 if upper else 1, 'tip': 4 if upper else 3, 'middle': 5, 'fuller': 5, 'grip': 6, 'guard': 7,
                        'jewel': 8, 'pommel': 9}[r])
    return out


def blob(codes, tex=()):
    """a role blob: the polygon count, then runs of up to 16 equal codes (code << 4 | run - 1), then the texture list: its length and
    2 bytes each (tex: [(step << 4 | role code, reference)])"""
    out, i = bytearray([len(codes)]), 0
    while i < len(codes):
        j = i
        while j < len(codes) and codes[j] == codes[i] and j - i < 16: j += 1
        out.append(codes[i] << 4 | (j - i - 1)); i = j
    out.append(len(tex))
    for a, b in tex: out += bytes([a, b])
    return bytes(out)


def unblob(b):
    """(the codes, the texture halfwords) of a role blob (the C's loops)"""
    out, i = [], 1
    while len(out) < b[0]:
        out += [b[i] >> 4] * ((b[i] & 15) + 1); i += 1
    n = b[i]
    return out, [(b[i + 1 + 2 * k], b[i + 2 + 2 * k]) for k in range(n)]


TEX_CODE = {'blade': 1, 'tip': 3, 'middle': 5, 'fuller': 5, 'grip': 6, 'guard': 7, 'jewel': 8, 'pommel': 9}   # (not keep, gem, band, inner)
TINY = 16                              # textures of this many texels or fewer are left as they are
INV_NUM = 33693                       # the C's k (Q8) = (77 r + 151 g + 28 b) * (INV_NUM / reference byte) >> 12 = lum / reference (reference = brightness * 255)


def texture_list(W, roles, d, mine, claimed=None):
    """(t0, [(step << 4 | role code, reference byte)]) of the weapon's own coloured textures: t0 the first one's number, each entry the step
    from the one before (0 for the first; a bigger gap than 15 is bridged by entries of role 0): each texture the commonest role of the textured
    polygons that use it (weaponcolour._colour's rule; ties by name), its reference the brightness at three quarters of its texels
    (weaponcolour._tint's), left out when the body's other parts draw it too, its role takes no colour or an earlier part of the same
    body weapon (claimed, a set filled here) already lists it (the hook would tint it twice)"""
    import x8view
    m0 = x8view.Model(d)
    others = set()
    for i, (_pts, polys) in enumerate(m0.parts):
        if i not in mine: others |= {t for _v, dr, t, _c in polys if dr & 0xF == 2}
    use = {}
    for p, r in zip(W.polys, roles):
        if W.textured(p): use.setdefault(W.texno(p), []).append(r)
    if not use: return 0, []
    out, last, t0 = [], None, 0
    for k in sorted(use):
        rs = use[k]
        code = TEX_CODE.get(sorted(rs, key=lambda r: (-rs.count(r), r))[0], 0) if k not in others and k < len(m0.textures) else 0
        if not code or (claimed is not None and k in claimed): continue
        if len(m0.textures[k][2]) <= TINY: continue                      # (a sliver of a few texels: not worth its two bytes)
        if claimed is not None: claimed.add(k)
        if last is None: t0, step = k, 0
        else:
            step = k - last
            while step > 15: out.append((15 << 4, 0)); step -= 15
        last = k
        lum = lambda v: (0.3 * (v & 31) + 0.59 * (v >> 5 & 31) + 0.11 * (v >> 10 & 31)) / 31
        ls = sorted(lum(v) for v in m0.textures[k][2] if v & 0x8000 and v != 0x8000)
        ref = ls[int(0.75 * (len(ls) - 1))] if ls else 1.0
        out.append((step << 4 | code, max(1, min(255, round(255 * ref)))))
    return t0, out


def models_of(image, names=None, body=None):
    """{hash: {'blob', 'type', 'sig', 'users', 't0'}} of every party sub-model of a Scenario 3 or Premium Disc image that has a weapon part
    (the first record of the sub-model's list 1, weaponcolour.Weapon); the weapon type from the class table's row of that tier and slot.
    names: {type id: name} filled from the disc's text (the Premium Disc's text has no type names: S3's, read first, stand for them).
    body: a dict filled with the weapons built into a body (weapon_roles.json "body": Turk's anchor, parts 15, 17 and 36 of his
    sub-model): {'ids': [model numbers], 'recs': [part numbers]}; their parts are in the table under their own hashes too"""
    names = {} if names is None else names
    wc = _wc()
    import randomize, cast, scenario, makepack
    from s3_swap import Disc
    disc = Disc(randomize.track1(image)); t = cast.Tables(disc); game = scenario.Game(disc)
    out = {}
    for c in t.cast():
        for tier in (0, 1, 2):
            try: subs = makepack.sub_models(disc, t, c, tier)
            except Exception: continue
            row = next((r for r in t.stats(c) if cast.tier_of(r[1]) == tier), None)
            for w, d in subs.items():
                try: W = wc.Weapon(d)
                except ValueError: continue
                wt = row[0x73 + w] if row else None
                if wt and wt not in names:
                    names[wt] = game.text(TYPE_NAMES + wt) or ''
                tname = names.get(wt) or ''
                _recs, wr = wc._records(W.m)
                h = record_hash(W.m, wr)
                e = out.setdefault(h, dict(type=tname, sig=W.sig(), users=[], codes=None))
                if tname and not e['type']: e['type'] = tname
                e['users'].append((c, tier, w))
    for h, e in out.items():                             # roles last, once the type is known (one model, several users)
        d = None
        for c, tier, w in e['users'][:1]:
            d = makepack.sub_models(disc, t, c, tier)[w]
        Wp = wc.Weapon(d)
        e['codes'] = role_codes(Wp, e['type'] or None)
        e['t0'], tex = texture_list(Wp, Wp.roles(e['type'] or None), d, {Wp.index})
        e['blob'] = blob(e['codes'], tex)
    if body is not None:
        for name, ent in wc.body_weapons().items():
            # by the character's id when the entry has one (4 Dec 2026: the translated names differ from the original discs', and a build's input is the original), else by the text name
            c = ent.get('character')
            if c is None: c = next((c for c in t.cast() if game.text(t.c['name_base'] + c) == name), None)
            if c is None: continue
            for tier in ent.get('tiers', [1]):
                try: subs = makepack.sub_models(disc, t, c, tier)
                except Exception: continue
                d = subs.get(ent['slot'] - 1)
                if d is None: continue
                body.setdefault('ids', []).append(c * 16 + tier * 4 + ent['slot'] - 1)
                body['recs'] = sorted(int(k) for k in ent['parts'])
                group = wc.body_group(d, ent)
                mine, claimed = {Wp.index for Wp, _r in group}, set()
                for Wp, roles in group:
                    _recs, _w = wc._records(Wp.m)
                    h = record_hash(Wp.m, _recs[Wp.index])
                    codes = []
                    for p, r in zip(Wp.polys, roles):
                        codes.append(0 if (Wp.textured(p) or r in ('keep', 'gem', 'band') or r.startswith('inner'))
                                     else {'blade': 1, 'tip': 3, 'middle': 5, 'fuller': 5, 'grip': 6, 'guard': 7, 'jewel': 8, 'pommel': 9}[r])
                    t0, tex = texture_list(Wp, roles, d, mine, claimed)
                    b = blob(codes, tex)
                    if h in out and out[h]['blob'] != b: raise ValueError(f'body part hash {h:08X}: two tiers give it different roles')
                    out.setdefault(h, dict(type=ent['type'], sig=f'{name} (body) part {Wp.index}', users=[(c, tier, ent['slot'] - 1)],
                                           codes=codes, t0=t0, blob=b))
        body['ids'] = sorted(set(body.get('ids', [])))
    return out


def merge(*tables):
    """the models of several discs in one table; the same hash must have the same roles"""
    out = {}
    for tb in tables:
        for h, e in tb.items():
            if h in out and out[h]['blob'] != e['blob']: raise ValueError(f'weapon hash {h:08X}: two discs give it different roles')
            out.setdefault(h, e)
    return out


def layout(models):
    """(hashes sorted, index of each hash's blob, blobs, offsets of the blobs, the blobs joined): equal role blobs shared. The C compares the
    hash's high halfword: two different models with the same one cannot both be found, so it is an error"""
    hs = sorted(models, key=lambda h: (not unblob(models[h]['blob'])[1], h))        # (the models with textures first: wc_t0[] holds only theirs)
    seen = {}
    for h in hs:
        if seen.setdefault(h >> 16, h) != h: raise ValueError(f'weapon models {seen[h >> 16]:08X} and {h:08X} share the hash halfword {h >> 16:04X}')
    blobs = sorted({models[h]['blob'] for h in hs})
    offs, roles = [], bytearray()
    for b in blobs: offs.append(len(roles)); roles += b
    return hs, [blobs.index(models[h]['blob']) for h in hs], blobs, offs, bytes(roles)


def header_text(pal, rows, models, body=None):
    hs, idx, blobs, offs, roles = layout(models)
    body = body or {}
    ids = body.get('ids') or [-2]
    if len(ids) > 2: raise ValueError('the hook knows two body weapon models (WC_BODY_ID_A, _B)')
    lines = ["/* generated by tools/builder/weapon_colours.py from item_colours.json and the player's discs: OPT_WEAPON_COLOURS data */",
             f'#define WC_MODELS {len(hs)}',
             '#define WC_PAL_INIT ' + ', '.join(f'0x{v:04X}' for v in pal),
             '#define WC_ITEMS_INIT ' + ', '.join(str(b) for b in rows),
             '#define WC_HASH_INIT ' + ', '.join(f'0x{h >> 16:04X}' for h in hs),
             '#define WC_IDX_INIT ' + ', '.join(str(i) for i in idx),
             '#define WC_OFF_INIT ' + ', '.join(str(o) for o in offs),
             f'#define WC_TEXN {sum(1 for h in hs if unblob(models[h]["blob"])[1])}',
             '#define WC_T0_INIT ' + ', '.join(str(models[h]['t0']) for h in hs if unblob(models[h]['blob'])[1]),
             f'#define WC_BODY_ID_A {ids[0]}', f'#define WC_BODY_ID_B {ids[-1]}',
             '#define WC_ROLES_INIT ' + ', '.join(str(b) for b in roles), '']
    return '\n'.join(lines)


def write_header(pal, rows, models, path, body=None):
    os.makedirs(os.path.dirname(os.path.abspath(path)), exist_ok=True)
    with open(path, 'w', encoding='utf-8', newline='\n') as f: f.write(header_text(pal, rows, models, body))


def sizes(pal, rows, models, body=None):
    hs, idx, blobs, offs, roles = layout(models)
    return dict(palette=2 * len(pal), items=len(rows), models=len(hs), hashes=2 * len(hs), index=len(hs), t0=sum(1 for h in hs if unblob(models[h]['blob'])[1]), blobs=len(blobs), offsets=2 * len(blobs),
                roles=len(roles), total=2 * len(pal) + len(rows) + 3 * len(hs) + sum(1 for h in hs if unblob(models[h]['blob'])[1]) + 2 * len(blobs) + len(roles))


def default_images():
    sys.path.insert(0, os.path.join(REPO, 'emu'))
    import paths
    img = [paths.DISC]
    pd = os.path.join(os.path.dirname(paths.DISC), 'Shining Force III Premium Disc (Japan) (Track 1).bin')
    if os.path.isfile(pd): img.append(pd)
    return img


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--check', action='store_true', help='exit 1 when the file differs from what would be written')
    ap.add_argument('--out', default=OUT)
    ap.add_argument('--disc', nargs='*', help='Scenario 3 / Premium Disc images (default: the project\'s)')
    a = ap.parse_args()
    pal, rows = item_tables()
    names, tabs, body = {}, [], {}
    for i in (a.disc or default_images()): tabs.append(models_of(i, names, body))
    models = merge(*tabs)
    print(sizes(pal, rows, models))
    if a.check:
        old = open(a.out, encoding='utf-8').read() if os.path.exists(a.out) else ''
        sys.exit(0 if old == header_text(pal, rows, models) else 1)
    write_header(pal, rows, models, a.out, body)
    print(f'wrote {a.out}')


if __name__ == '__main__':
    main()
