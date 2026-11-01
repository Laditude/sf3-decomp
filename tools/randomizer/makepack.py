"""A character pack (docs/RANDOMIZER_PACKS.md) built from an SF3 character of the player's disc with recolours: per
stage the base character's combat sub-models (every weapon slot it has at that tier) and its battle-map and town
sprite sets, each recoloured by the recipe's rules, with set.json files (the base's own sets as hosts) and a
character.json. The pack is disc-derived: it stays on the player's machine (Work/), never in the repository.

    python -I makepack.py IMAGE.cue RECIPE.json [RECIPE.json ...] --out PACKS_DIR      (a recipe file may hold a list)

Recipe (JSON):
    {"name": "Shade", "pool": "Shining Force Gaiden", "csv_key": "Shade", "notes": "...",
     "stages": {"U": {"base": "Hayward", "tier": 1}, "P1": {"base": "Hayward", "tier": 2}},
     "weapons": ["Arrow", "Quarrel"],                 (optional: the base's own weapon types)
     "rules": [rule, ...], "stage_rules": {"P1": [rule, ...]}}       (stage rules come first)
A rule changes a 15-bit colour; the first rule that matches a colour decides it:
    {"hue": [lo, hi], "to": deg, "sat": 1.0, "val": 1.0, "smin": 0.15, "vmin": 0.0, "vmax": 1.0}
        colours whose hue (degrees; lo > hi wraps) is in the band, saturation >= smin and value in vmin..vmax:
        hue to `to` (or kept), saturation and value scaled
    {"grey": true, "to": deg, "sat": s, "val": 1.0, "smax": 0.15, "vmin": 0.55, "vmax": 1.0}
        greys (saturation <= smax): tinted to hue `to` at saturation s
    {"from": "#rrggbb", "to": "#rrggbb", "tol": 24}
        colours within tol (per channel, 0-255) of `from`: shifted by the same difference to `to`
  optional on any rule: "on": "models" | "sprites" (default both), "textures": [n, ...] (a model's texture numbers,
  for details on one texture: eyes, a headband), "flat": false (leave flat-coloured polygons) or "only" (only
  them: parts that share a textured part's colour, such as Kate's boots and her top).
"""
import os, sys, json, struct, colorsys, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(HERE, '..', 'port'))
import x8view

KEEP = (0, 0x8000, 0x7FFF)
STAGES = ('U', 'P1', 'P2')


def rgb(v): return ((v & 31) / 31, (v >> 5 & 31) / 31, (v >> 10 & 31) / 31)


def word(r, g, b):
    return 0x8000 | round(max(0, min(1, b)) * 31) << 10 | round(max(0, min(1, g)) * 31) << 5 | round(max(0, min(1, r)) * 31)


def hexrgb(s): s = s.lstrip('#'); return tuple(int(s[i:i + 2], 16) for i in (0, 2, 4))


def rule_fn(rule):
    """a rule -> f(colour) -> new colour or None (no match)"""
    if 'from' in rule:
        src, dst, tol = hexrgb(rule['from']), hexrgb(rule['to']), rule.get('tol', 24)
        def f(v):
            c = tuple(x * 255 for x in rgb(v))
            if all(abs(a - b) <= tol for a, b in zip(c, src)):
                return word(*((a + d - s) / 255 for a, s, d in zip(c, src, dst)))
        return f
    if rule.get('grey'):
        def f(v):
            h, s, val = colorsys.rgb_to_hsv(*rgb(v))
            if s > rule.get('smax', 0.15) or not rule.get('vmin', 0.55) <= val <= rule.get('vmax', 1.0): return None
            return word(*colorsys.hsv_to_rgb(rule['to'] / 360, rule['sat'], min(1, val * rule.get('val', 1.0))))
        return f
    lo, hi = rule['hue']
    def f(v):
        h, s, val = colorsys.rgb_to_hsv(*rgb(v)); hd = h * 360
        inb = lo <= hd <= hi if lo <= hi else (hd >= lo or hd <= hi)
        if not inb or s < rule.get('smin', 0.15) or not rule.get('vmin', 0.0) <= val <= rule.get('vmax', 1.0): return None
        nh = rule['to'] / 360 if 'to' in rule else h
        return word(*colorsys.hsv_to_rgb(nh, min(1, s * rule.get('sat', 1.0)), min(1, val * rule.get('val', 1.0))))
    return f


def recolourer(rules, on, texno=None, flat=False):
    fns = [(r, rule_fn(r)) for r in rules if r.get('on', on) == on
           and (texno is None or 'textures' not in r or texno in r['textures'])
           and not (flat and r.get('flat', True) is False) and not (flat and 'textures' in r)
           and not (not flat and r.get('flat') == 'only')]
    def f(v):
        if v in KEEP or not v & 0x8000: return v
        for _, fn in fns:
            n = fn(v)
            if n is not None: return n
        return v
    return f


# ---- models --------------------------------------------------------------------------------------------------
def sub_models(disc, t, c, tier):
    """{weapon slot: sub-model bytes} of character c at that tier (the model file holds the mask's set bits in order)"""
    import packart
    fid, stride, mask = packart.model_row(disc, t, c)
    data = disc.read(disc.by_index[fid])
    out = {}
    for w in range(4):
        b = tier * 4 + w
        if not mask >> b & 1: continue
        k = bin(mask & ((1 << b) - 1)).count('1')
        sub = data[k * stride:(k + 1) * stride]
        cs = x8view.chunks(sub)
        end = max(x['off'] + x['size'] for x in cs)
        out[w] = bytes(sub[:end])
    return out


def recolour_model(d, rules):
    """the sub-model with its textures (chunk 1, word-LZSS) and flat polygon colours (chunk 2 attributes) recoloured;
    chunks after a grown texture chunk move along"""
    import wlzss
    cs = x8view.chunks(d)
    o0 = cs[0]['off']
    hs, cnt, _ = struct.unpack_from('>III', d, o0)
    words, _ = wlzss.decompress(d, cs[1]['off'])
    words = list(words)
    for k in range(cnt):
        w, h, off, _ = struct.unpack_from('>HHHH', d, o0 + hs + 8 * k)
        f = recolourer(rules, 'models', texno=k)
        for i in range(off * 4, min(len(words), off * 4 + w * h)): words[i] = f(words[i])
    tex = wlzss.compress(words)
    m = bytearray(d[cs[2]['off']:cs[2]['off'] + cs[2]['size']])
    _, _, table, weapon = struct.unpack_from('>4I', m, 0)
    recs, o = [], table
    while o + 24 <= len(m) and struct.unpack_from('>I', m, o)[0] != 0xFFFFFFFF:
        recs.append(struct.unpack_from('>6I', m, o)); o += 24
    if weapon and weapon + 24 <= len(m): recs.append(struct.unpack_from('>6I', m, weapon))
    flat = recolourer(rules, 'models', flat=True)
    for _pt, _npt, _pl, npl, at, _vn in recs:
        if npl > 4096 or at >= len(m): continue
        for k in range(npl):
            a = at + 12 * k
            colno, dirr = struct.unpack_from('>H', m, a + 6)[0], struct.unpack_from('>H', m, a + 10)[0]
            if dirr & 0xF == 4 and colno & 0x8000: struct.pack_into('>H', m, a + 6, flat(colno))
    # the file again as the disc lays it out: the 0x800 header, then the chunks back to back, each at a 0x800
    # boundary with its size rounded up as its room (the original's layout when nothing grew)
    out = bytearray(d[:0x800])
    for i, c in enumerate(cs):
        body = tex if i == 1 else bytes(m) if i == 2 else d[c['off']:c['off'] + c['size']]
        off, room = len(out), (len(body) + 0x7FF) & ~0x7FF
        struct.pack_into('>III', out, 16 * i, off, len(body), room)
        out += body + bytes(room - len(body))
        end = off + len(body)
    out = out[:end]                                         # no padding after the last chunk, as sub_models cuts
    x8view.Model(bytes(out))                                # it reads back
    return bytes(out)


# ---- sprites -------------------------------------------------------------------------------------------------
def write_png(path, w, h, px):
    import zlib
    rows = b''.join(b'\0' + b''.join(bytes(((v & 31) << 3, (v >> 5 & 31) << 3, (v >> 10 & 31) << 3,
                                           255 if v & 0x8000 else 0)) for v in px[y * w:(y + 1) * w])
                    for y in range(h))
    ch = lambda k, b: struct.pack('>I', len(b)) + k + b + struct.pack('>I', zlib.crc32(k + b) & 0xFFFFFFFF)
    with open(path, 'wb') as f:
        f.write(b'\x89PNG\r\n\x1a\n' + ch(b'IHDR', struct.pack('>IIBBBBB', w, h, 8, 6, 0, 0, 0))
                + ch(b'IDAT', zlib.compress(rows)) + ch(b'IEND', b''))


def write_set(disc, t, c, tier, kind, folder, rules):
    """the base's full set of that kind and tier as recoloured PNG frames and a set.json naming it the host"""
    import packart, chpset
    host = {'disc': t.tag, 'kind': 'party', 'character': c, 'tier': tier, 'set': kind}
    small, full = packart.host_sets(disc, t, host)
    e = chpset.entries(full)[0]
    import setjson
    f = recolourer(rules, 'sprites')
    os.makedirs(folder, exist_ok=True)
    nd = full[e['at'] + 6]                       # directions; frames run pose after pose, a frame per direction
    dirs = setjson.DIRS.get(nd) or [f'D{k}' for k in range(nd)]
    names = []
    for i, off in enumerate(chpset.offsets(full, e['ft'])):
        px, _ = chpset.decode(full, off)
        px = [f(v) for v in px[:e['w'] * e['h']]]
        nm = f'Pose {i // nd + 1}_{dirs[i % nd]}'     # the importer's frame names: '<pose> <n>_<direction>'
        write_png(os.path.join(folder, nm + '.png'), e['w'], e['h'], px)
        names.append(nm)
    with open(os.path.join(folder, 'set.json'), 'w', encoding='utf-8') as fh:
        json.dump({'host': host, 'frames': names}, fh, indent=1)
    return len(names)


def build(disc, t, recipe, out_dir):
    import scenario, cast, roster
    game = scenario.Game(disc)
    ids = {game.text(t.c['name_base'] + c): c for c in t.cast()}
    types = roster.Game(disc).types
    pack = os.path.join(out_dir, recipe['name'])
    os.makedirs(pack, exist_ok=True)
    weapons = recipe.get('weapons')
    log = []
    for stage, s in recipe['stages'].items():
        c, tier = ids[s['base']], s['tier']
        rules = recipe.get('stage_rules', {}).get(stage, []) + recipe.get('rules', [])
        subs = sub_models(disc, t, c, tier)
        if not subs: raise SystemExit(f'{s["base"]} has no combat model at tier {tier}')
        for w, d in subs.items():
            p = os.path.join(pack, stage, f'model{w + 1}')
            os.makedirs(p, exist_ok=True)
            with open(os.path.join(p, 'model.x8'), 'wb') as f: f.write(recolour_model(d, rules))
        if weapons is None:
            row = next(r for r in t.stats(c) if cast.tier_of(r[1]) == tier)
            weapons = [types[row[0x73 + w]] for w in sorted(subs)]
        n = {k: write_set(disc, t, c, tier, k, os.path.join(pack, stage, 'sprites', k), rules) for k in ('battle', 'field')}
        log.append(f'{stage}: {s["base"]} tier {tier}, models for weapon slots {[w + 1 for w in subs]}, sprites {n}')
    meta = {'name': recipe['name'], 'pool': recipe.get('pool', ''), 'csv_key': recipe.get('csv_key', recipe['name']),
            'stages': [s for s in STAGES if s in recipe['stages']], 'weapons': weapons,
            'options': recipe.get('options', {'leader': False, 'flies': False, 'melee': True, 'ranged': False,
                                              'magic': False, 'counter': True, 'weapon_special': False}),
            'notes': recipe.get('notes', '') + ' Built by makepack.py: ' + '; '.join(log)}
    with open(os.path.join(pack, 'character.json'), 'w', encoding='utf-8') as f:
        json.dump({'format': 'sf3-randomizer-character/2', 'meta': meta, 'files': {}}, f, indent=2)
    return pack, log


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('image'); ap.add_argument('recipe', nargs='+'); ap.add_argument('--out', required=True)
    a = ap.parse_args()
    import cast, randomize
    from s3_swap import Disc
    disc = Disc(randomize.track1(a.image)); t = cast.Tables(disc)
    for r in a.recipe:
        with open(r, encoding='utf-8') as f: recipe = json.load(f)
        recipes = recipe if isinstance(recipe, list) else [recipe]
        for rc in recipes:
            pack, log = build(disc, t, rc, a.out)
            print(pack); [print('  ', x) for x in log]


if __name__ == '__main__':
    main()
