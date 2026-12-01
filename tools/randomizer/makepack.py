"""A character pack (docs/RANDOMIZER_PACKS.md) built from an SF3 character of the player's disc with recolours: per
stage the base character's combat sub-models (every weapon slot it has at that tier) and its battle-map and town
sprite sets, each recoloured by the recipe's rules, with set.json files (the base's own sets as hosts) and a
character.json. The pack is disc-derived: it stays on the player's machine (Work/), never in the repository.

    python -I makepack.py IMAGE.cue RECIPE.json [RECIPE.json ...] --out PACKS_DIR      (a recipe file may hold a list)

Recipe (JSON):
    {"name": "Shade", "pool": "Shining Force Gaiden", "csv_key": "Shade", "notes": "...",
     "stages": {"U": {"base": "Hayward", "tier": 1}, "P1": {"base": "Hayward", "tier": 2}},
     "weapons": ["Arrow", "Quarrel"],                 (optional: the base's own weapon types)
     "slots": [1, 3],                                 (optional, or a stage's: those of the base's weapon slots only,
                                                       in that order, as model1, model2...: Dantares on the Bow
                                                       Knight with its bow and shell, not its crossbow)
     "rules": [rule, ...], "stage_rules": {"P1": [rule, ...]}}       (stage rules come first)
  or another pack as the base: {"name": ..., "pack": "PACK_DIR", "stages": {"U": {"stage": "U"}, ...}, "rules": ...}:
  its models and sprite frames recoloured; set.json from setjson.batch (the monster hosts its notes name); a
  stage may take a head made from nothing, "U": {"stage": "U", "head": {"new": {...}, "drop": [...]}} (after
  the colours, which leave it alone; Pazort's on the modeller's Dark Mage).
A rule changes a 15-bit colour; the first rule that matches a colour decides it:
    {"hue": [lo, hi], "to": deg, "sat": 1.0, "val": 1.0, "smin": 0.15, "smax": 1.0, "vmin": 0.0, "vmax": 1.0}
        colours whose hue (degrees; lo > hi wraps) is in the band, saturation in smin..smax and value in vmin..vmax:
        hue to `to` (or kept), saturation and value scaled
    {"grey": true, "to": deg, "sat": s, "val": 1.0, "smax": 0.15, "vmin": 0.55, "vmax": 1.0}
        greys (saturation <= smax): tinted to hue `to` at saturation s
    {"from": "#rrggbb", "to": "#rrggbb", "tol": 24}
        colours within tol (per channel, 0-255) of `from`: shifted by the same difference to `to`
    {"black": "#rrggbb"}
        pure black (0x8000), which every other rule leaves alone: a black robe recoloured
    "set": "#rrggbb" on a hue or grey rule: the colours it matches all become that one colour (a solid headband
        whose texture draws a pattern: Lyon's, over Frank's)
  A stage may be on a monster's rig: "U": {"monster": 7, "body": {...}} (X8PC707.BIN, the enemy Bow Knight: its
  one model and attack in weapon slot 1; the sprites "sprites": {"base", "tier"} or the body's donor's).
  A stage may take another character's parts on the base's rig: "body": {"base": "Dantares", "tier": 0, "slot": 1,
  "parts": {"host part": donor part | "-n" (the donor's part n mirrored)}, "drop": [host parts folded away]}
  (transplant_body: each part as it lies, for two characters of one skeleton: Dantares's armour on the Bow
  Knight's centaur rig, so the base's animations and weapons move it). "body": {"monster": n, ...} takes the parts
  from a monster's model (X8PC7nn.BIN): Garvin in the enemy High Priest's robe on the Zombie's rig.
  A stage may take another character's head: "U": {"base": "Synbios", "tier": 0, "head": {"base": "Julian",
  "tier": 0, "drop": [parts], "scale": 1.0, "lift": 0.0, "part": n, "host_part": n}} (transplant_head; models only).
  A part may be "largest" instead of a number (head_part: where the topmost part is a bun or a plume, as Jubei's,
  whose numbers differ between weapon slots), and drop may be "group" (the parts beside the head: the bun) or
  list "+n" / "-n" for the part n after or before the head (Kate's back hair is "+1" in every slot). A stage
  without a head swap may "drop" parts too (drop_parts: its textures untouched). A head made from nothing:
  "head": {"new": {...headmodel.py spec...}, "drop": [...], "host_part": n, "chin": [x, y, z]} (new_head: its
  chin on the host's, or on "chin" where the host head hangs a beard below its own).
  "gear": [...] (the recipe's, or a stage's own): new geometry on the head, after the colours (headgear.py);
  "gear_part": n | "largest" puts it on another part than the head.
  optional on any rule: "head": true | false (only a transplanted head's textures, or only the rest),
  "zone": [from, to] (heights, 0 the figure's top to 1 its feet: a model part by its middle, a texture by its
  parts', a sprite pixel by its row; a centaur's horse below its rider),
  "on": "models" | "sprites" (default both), "textures": [n, ...] (a model's texture numbers,
  for details on one texture: eyes, a headband), "flat": false (leave flat-coloured polygons) or "only" (only
  them: parts that share a textured part's colour, such as Kate's boots and her top).
"""
import os, sys, json, struct, colorsys, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(HERE, '..', 'port'))
import x8view

KEEP = (0, 0x8000, 0x7FFF)
STAGES = ('U', 'P1', 'P2')
# polygons (every part's) a sub-model may have: in battle 301 (Beetle, 2 Nov 2026) the unit in Julian's slot
# attacked and was then attacked by the Masked Pegasus; at 483 polygons or fewer both scenes ran, at 510, 514, 521
# and 581 the second went black and never ended, whatever the file, mesh or texture size (480 polygons in a 0x7604
# mesh ran, 521 in 0x6F00 hung). The disc has models of up to 512 (Unoma), so the room presumably depends on the
# other side: a model may have its base's own count or COMBAT_POLYS, whichever is more. 13 Nov, Campbell on the
# enemy Bow Knight's rig in the same battle (scratch hangtest.py; every combat scene timed, and how many of its
# frames showed a new picture): 483, 486, 495 and 506 polygons ran every scene with the same frames and the same
# pictures to the frame (no slowdown at all); 522 and 606 (test models: a band added, polygons drawn twice) ran
# the first scene (he attacks the Masked Monk) as the others did, and froze the second (the Masked Pegasus attacks
# him): black from its first frame, no new picture in 4,637 frames, never ended. So it is a freeze, not slowdown,
# and it depends on the other side: 606 against the Monk ran, 522 against the Pegasus froze.
# 13 Nov, measured (scratch polytest.py, both sides padded with polygons drawn twice, 17 runs): the limit is the
# DEFENDER's: 512 polygons ran, 513 and more crashed as the scene opened (the master CPU in 1ST's error loop
# 0x0601058E; the fault in X014's item walk 0x06098316, its part and item pools at 0x060B8000 and 0x060B0000
# written over with gouraud-like words). Attackers of 579, 630 and 704 ran (X014 numbers at most 512 gouraud tables
# a model, 0x0609623C; past that they share the last). Up to 1,392 polygons counted on screen, the same frame rate
# as the stock scenes; SGL's own cap (1ST.BIN +0xC152, 1500) lowered to 700 dropped stage pieces, no freeze, no
# slowdown. Every unit can be attacked, so 512 is a model's limit
COMBAT_POLYS = 483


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
    if 'black' in rule:          # pure black (0x8000, left alone by every other rule): the enemy High Priest's robe
        to = word(*(x / 255 for x in hexrgb(rule['black'])))
        return lambda v: to if v == 0x8000 else None
    fixed = word(*(x / 255 for x in hexrgb(rule['set']))) if 'set' in rule else None   # "set": one solid colour
    if rule.get('grey'):
        def f(v):
            h, s, val = colorsys.rgb_to_hsv(*rgb(v))
            if s > rule.get('smax', 0.15) or not rule.get('vmin', 0.55) <= val <= rule.get('vmax', 1.0): return None
            if fixed is not None: return fixed
            return word(*colorsys.hsv_to_rgb(rule['to'] / 360, rule['sat'], min(1, val * rule.get('val', 1.0))))
        return f
    lo, hi = rule['hue']
    def f(v):
        h, s, val = colorsys.rgb_to_hsv(*rgb(v)); hd = h * 360
        inb = lo <= hd <= hi if lo <= hi else (hd >= lo or hd <= hi)
        if not inb or not rule.get('smin', 0.15) <= s <= rule.get('smax', 1.0) or not rule.get('vmin', 0.0) <= val <= rule.get('vmax', 1.0):
            return None
        if fixed is not None: return fixed
        nh = rule['to'] / 360 if 'to' in rule else h
        return word(*colorsys.hsv_to_rgb(nh, min(1, s * rule.get('sat', 1.0)), min(1, val * rule.get('val', 1.0))))
    return f


def recolourer(rules, on, texno=None, flat=False, head=None, zone=None):
    """head: whether the texture is the new head's (transplant_head), None where that doesn't apply (sprites); zone:
    the height (0 the top of the figure, 1 its feet) of the part or sprite row being recoloured, None if unknown
    (rules with a "zone" then pass it by)"""
    fns = [(r, rule_fn(r)) for r in rules if r.get('on', on) == on
           and ('zone' not in r or zone is not None and r['zone'][0] <= zone <= r['zone'][1])
           and (texno is None or 'textures' not in r or texno in r['textures'])
           and not (flat and r.get('flat', True) is False) and not (flat and 'textures' in r)
           and not (not flat and r.get('flat') == 'only')
           and not ('head' in r and head is not None and r['head'] != head)
           and not ('head' in r and head is None and flat and r['head'])]
    blacks = [fn for r, fn in fns if 'black' in r]
    def f(v):
        if v == 0x8000 and blacks: return blacks[0](v)
        if v in KEEP or not v & 0x8000: return v
        for _, fn in fns:
            n = fn(v)
            if n is not None: return n
        return v
    return f


def recolour_frame(rules, px, w, h):
    """a sprite frame's pixels recoloured; rules with a "zone" by the row's height in the frame's figure (its opaque
    rows, top 0 to bottom 1)"""
    if not any('zone' in r for r in rules):
        f = recolourer(rules, 'sprites')
        return [f(v) for v in px[:w * h]]
    rows = [y for y in range(h) if any(v & 0x8000 for v in px[y * w:(y + 1) * w])]
    if not rows: return list(px[:w * h])
    top, span = rows[0], max(1, rows[-1] - rows[0])
    fs = {}
    out = []
    for y in range(h):
        z = round((y - top) / span, 2)
        f = fs.get(z) or fs.setdefault(z, recolourer(rules, 'sprites', zone=min(1.0, max(0.0, z))))
        out += [f(v) for v in px[y * w:(y + 1) * w]]
    return out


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


def recolour_model(d, rules, head_tex=None, head_part=None):
    """the sub-model with its textures (chunk 1, word-LZSS) and flat polygon colours (chunk 2 attributes) recoloured;
    chunks after a grown texture chunk move along. head_tex: the texture numbers of a transplanted head (rules
    with "head": true touch only those, "head": false only the others); head_part: its part, whose flat polygons
    count as the head's too"""
    import wlzss
    cs = x8view.chunks(d)
    o0 = cs[0]['off']
    hs, cnt, _ = struct.unpack_from('>III', d, o0)
    words, _ = wlzss.decompress(d, cs[1]['off'])
    words = list(words)
    zones, tex_zone = part_zones(d), {}                     # zone rules: each part's height, a texture's parts'
    if any('zone' in r for r in rules):
        cm = d[cs[2]['off']:cs[2]['off'] + cs[2]['size']]
        for i, (_o, (_pt, _npt, _pl, npl, at, _vn)) in enumerate(part_records(cm)[0]):
            if npl > 4096 or at >= len(cm): continue
            for q in range(npl):
                if struct.unpack_from('>H', cm, at + 12 * q + 10)[0] & 0xF == 2:
                    tex_zone.setdefault(struct.unpack_from('>H', cm, at + 12 * q + 2)[0], []).append(zones[i])
    for k in range(cnt):
        w, h, off, _ = struct.unpack_from('>HHHH', d, o0 + hs + 8 * k)
        tz = tex_zone.get(k)
        f = recolourer(rules, 'models', texno=k, head=(k in head_tex) if head_tex is not None else None,
                       zone=sum(tz) / len(tz) if tz else None)
        for i in range(off * 4, min(len(words), off * 4 + w * h)): words[i] = f(words[i])
    tex = wlzss.compress_optimal(words)                     # the fewest bytes: a sub-model's size can matter
    m = bytearray(d[cs[2]['off']:cs[2]['off'] + cs[2]['size']])
    _, _, table, weapon = struct.unpack_from('>4I', m, 0)
    recs, o = [], table
    while o + 24 <= len(m) and struct.unpack_from('>I', m, o)[0] != 0xFFFFFFFF:
        recs.append(struct.unpack_from('>6I', m, o)); o += 24
    if weapon and weapon + 24 <= len(m): recs.append(struct.unpack_from('>6I', m, weapon))
    flats = {}
    for i, (_pt, _npt, _pl, npl, at, _vn) in enumerate(recs):
        key = (None if head_part is None else i == head_part, zones[i] if i < len(zones) else None)
        flat = flats.get(key) or flats.setdefault(key, recolourer(rules, 'models', flat=True, head=key[0], zone=key[1]))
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


def polygons(d):
    """a sub-model's polygons, every part's (the weapon's and alternates' included)"""
    return sum(len(polys) for _, polys in x8view.Model(d).parts)


def part_zones(d):
    """[height of each part's middle: 0 the model's top, 1 its feet (y = 0)] of a sub-model, as stored at rest; None
    for the weapon (no zone rule touches it)"""
    m = x8view.Model(d)
    tops = [min(p[1] for p in pts) for i, (pts, _) in enumerate(m.parts) if pts and i != m.weapon_part]
    top = min(tops) if tops else -1.0
    return [((min(p[1] for p in pts) + max(p[1] for p in pts)) / 2 - top) / (0 - top)
            if pts and top < 0 and i != m.weapon_part else None for i, (pts, _) in enumerate(m.parts)]


def textures_of(m, parts=None):
    """the texture numbers a mesh's parts (all, the weapon's included, or those given) draw with"""
    recs, wr = part_records(m)
    allrec = [r for _, r in recs] + ([struct.unpack_from('>6I', m, wr)] if wr is not None else [])
    out = set()
    for i, (_pt, _n, _pl, npl, at, _vn) in enumerate(allrec):
        if parts is not None and i not in parts or npl > 4096: continue
        for q in range(npl):
            if struct.unpack_from('>H', m, at + 12 * q + 10)[0] & 0xF == 2:
                out.add(struct.unpack_from('>H', m, at + 12 * q + 2)[0])
    return out


TEX_SIDE = 0x1C000    # texture bytes a combat side holds (X014 0x060948CC step 4: past it the rest is copied to a
                      # second area, 0x0609D0C8, while every texture keeps its address from the first): Medion's
                      # parts on Kate's rig at 0x231C0 drew his lower half with other texels in Beetle, 13 Nov


def compact_textures(d):
    """a sub-model's textures that nothing draws left out, and textures of the same texels drawn by more than one
    polygon kept once (a transplanted body brings its donor's, and its left and right limbs often draw the same)
    -> bytes"""
    import wlzss
    cs = x8view.chunks(d)
    m = bytes(d[cs[2]['off']:cs[2]['off'] + cs[2]['size']])
    words, _ = wlzss.decompress(d, cs[1]['off']); words = list(words)
    o0 = cs[0]['off']
    hs, cnt, _ = struct.unpack_from('>III', d, o0)
    ent = [struct.unpack_from('>HHHH', d, o0 + hs + 8 * k) for k in range(cnt)]
    new_no, seen, kept = {}, {}, []
    for k in sorted(textures_of(m)):
        if k >= cnt: continue
        w, h, off, size = ent[k]
        key = (w, h, tuple(words[off * 4:off * 4 + w * h]))
        if key in seen: new_no[k] = seen[key]; continue
        seen[key] = new_no[k] = len(kept); kept.append(k)
    if len(kept) == cnt and all(new_no[k] == k for k in kept): return d
    out_words, hdr = [], []
    for k in kept:
        w, h, off, size = ent[k]
        while len(out_words) % 4: out_words.append(0)
        hdr.append(struct.pack('>HHHH', w, h, len(out_words) // 4, size))
        out_words += words[off * 4:off * 4 + w * h]
    while len(out_words) % 4: out_words.append(0)
    c0 = bytearray(d[o0:o0 + hs]) + b''.join(hdr)
    struct.pack_into('>II', c0, 4, len(hdr), 2 * len(out_words))
    out = replace_chunk(d, 2, bytes(renumber_textures(m, new_no)))
    out = replace_chunk(out, 1, wlzss.compress(out_words))
    return replace_chunk(out, 0, bytes(c0))


def renumber_textures(m, new_no):
    """the mesh with its textured attributes' numbers mapped by new_no"""
    m = bytearray(m)
    recs, wr = part_records(m)
    allrec = [r for _, r in recs] + ([struct.unpack_from('>6I', m, wr)] if wr is not None else [])
    for _pt, _n, _pl, npl, at, _vn in allrec:
        if npl > 4096: continue
        for q in range(npl):
            if struct.unpack_from('>H', m, at + 12 * q + 10)[0] & 0xF == 2:
                tx = struct.unpack_from('>H', m, at + 12 * q + 2)[0]
                struct.pack_into('>H', m, at + 12 * q + 2, new_no.get(tx, tx))
    return m


def part_records(m):
    """([(record offset, (points, n, polygons, n, attributes, normals))], weapon record offset or None) of a mesh"""
    _, _, table, weapon = struct.unpack_from('>4I', m, 0)
    recs, o = [], table
    while o + 24 <= len(m) and struct.unpack_from('>I', m, o)[0] != 0xFFFFFFFF:
        recs.append((o, struct.unpack_from('>6I', m, o))); o += 24
    return recs, (weapon if weapon and weapon + 24 <= len(m) else None)


def rebuild_mesh(m, replace, empty=()):
    """a mesh chunk laid out again with some parts' data replaced: replace {part: (points, polygons, (point bytes,
    normal bytes, polygon bytes, attribute bytes))}; empty: parts drawn as nothing, their points all moved to their
    centre and only their first polygon kept (no part on the disc has none, and Beetle's combat hung on one that
    had; one is enough, as some disc parts have, and every polygon counts against a combat's budget)"""
    h0, hier, table, weapon = struct.unpack_from('>4I', m, 0)
    recs, wr = part_records(m)
    # the part lists past the weapon's (Kahn's glove, a monk's unarmed arm: list table entries after the weapon's,
    # their records after the weapon record): laid out and repointed with the rest. Left out, their data was dropped
    # and their records pointed into the new layout's middle (Produn on Kahn's glove, 27 Nov)
    extra = []                                   # (list table entry offset, [(record offset, record)])
    o = 16
    while wr is not None and h0 == 8 and o + 4 <= len(m) and struct.unpack_from('>I', m, o)[0] != 0xFFFFFFFF:
        lo, rs = struct.unpack_from('>I', m, o)[0], []
        while lo + 24 <= len(m) and struct.unpack_from('>I', m, lo)[0] != 0xFFFFFFFF:
            rs.append((lo, struct.unpack_from('>6I', m, lo))); lo += 24
        extra.append((o, rs)); o += 4
    xrecs = [x for _, rs in extra for x in rs]
    allrec = [r for _, r in recs] + ([struct.unpack_from('>6I', m, wr)] if wr is not None else []) + [r for _, r in xrecs]
    first = min(p for r in allrec for p in (r[0], r[2], r[4], r[5]) if p)
    out = bytearray(m[:first])
    new = []
    starts = {len(recs) + 1 + sum(len(r) for _, r in extra[:j]) for j in range(len(extra))}   # each extra list's first
    for i, (pt, npt, pl, npl, at, vn) in enumerate(allrec):
        if i in starts and pt >= 4 and m[pt - 4:pt] == bytes([0xFF] * 4):     # the disc ends the list before with -1
            while len(out) % 4: out.append(0)
            out += bytes([0xFF] * 4)
        if i in replace:
            npt, npl, (bp, bn, bl, ba) = replace[i]
        else:
            bp, bn, bl, ba = m[pt:pt + 12 * npt], (m[vn:vn + 6 * npt] if vn else b''), m[pl:pl + 20 * npl], m[at:at + 12 * npl]
        if i in empty and npt:
            xyz = [struct.unpack_from('>3i', bp, 12 * k) for k in range(npt)]
            bp = struct.pack('>3i', *(sum(p[j] for p in xyz) // npt for j in range(3))) * npt
            if npl > 1: npl, bl, ba = 1, bl[:20], ba[:12]
        ptrs = []
        for b in (bp, bn, bl, ba):
            while len(out) % 4: out.append(0)
            ptrs.append(len(out) if b else 0); out += b
        p_at, n_at, l_at, a_at = ptrs
        new.append((p_at, npt, l_at, npl, a_at, n_at))
    # the tail (from the end of the part data: what lies before the table, the table, weapon record and hierarchy)
    # as it is, its records repointed, moved by a multiple of 16 (the table keeps its alignment)
    data_end = max(max(r[0] + 12 * r[1], r[2] + 20 * r[3], r[4] + 12 * r[3], (r[5] + 6 * r[1]) if r[5] else 0)
                   for r in allrec)
    tail_from = (data_end + 3) & ~3
    while len(out) % 4 or (len(out) - tail_from) % 16: out.append(0)
    shift = len(out) - tail_from
    tail = bytearray(m[tail_from:])
    for (o, _), r in zip(recs, new): struct.pack_into('>6I', tail, o - tail_from, *r)
    if wr is not None: struct.pack_into('>6I', tail, wr - tail_from, *new[len(recs)])
    for (o, _), r in zip(xrecs, new[len(recs) + 1:]):
        if o < tail_from: raise ValueError('a part list record lies among the part data')
        struct.pack_into('>6I', tail, o - tail_from, *r)
    out += tail
    struct.pack_into('>4I', out, 0, h0, hier + shift, table + shift, weapon + shift if wr is not None else weapon)
    for e, rs in extra:
        struct.pack_into('>I', out, e, struct.unpack_from('>I', m, e)[0] + shift)
    return out


def head_group(model):
    """[(part, top, bottom, polygons)] of the parts of 20 polygons or more (the weapon and alternates left out) that
    reach above the topmost one's bottom: the head and what sits beside it (a bun, a plume, shoulders), topmost first"""
    c = sorted((min(p[1] for p in pts), i, max(p[1] for p in pts), len(polys)) for i, (pts, polys) in enumerate(model.parts)
               if i != model.weapon_part and i not in model.alternates and len(polys) >= 20 and pts)
    if not c: raise ValueError('no head part (no part of 20 polygons or more)')
    return [(i, top, bottom, n) for top, i, bottom, n in c if top < c[0][2]]


def head_part(model, mode=None):
    """the head: the topmost part (least y, y down) of 20 polygons or more, the weapon and alternates left out;
    mode "largest": the one of most polygons among head_group's (the head under a topmost bun); a number: itself"""
    if isinstance(mode, int): return mode
    g = head_group(model)
    if mode == 'largest': return max(g, key=lambda x: x[3])[0]
    if mode is not None: raise ValueError(f'head part {mode!r}: a number or "largest"')
    return g[0][0]


def drop_parts(d, drop, head=None):
    """the sub-model with parts folded away (rebuild_mesh's empty): numbers, "+n" / "-n" from the head (head_part,
    mode head), or "group"; the textures stay as they are, so texture-numbered rules still fit"""
    M = x8view.Model(d)
    hp = head_part(M, head)
    if drop == 'group': drop = [i for i, *_ in head_group(M) if i != hp]
    drop = [hp + int(i) if isinstance(i, str) else i for i in drop]
    for i in drop:
        if not 0 <= i < len(M.parts): raise ValueError(f'no part {i} ({len(M.parts)} parts)')
    cs = x8view.chunks(d)
    m = rebuild_mesh(d[cs[2]['off']:cs[2]['off'] + cs[2]['size']], {}, set(drop))
    out = bytearray(d[:0x800])
    for i, c in enumerate(cs):
        body = bytes(m) if i == 2 else d[c['off']:c['off'] + c['size']]
        off, room = len(out), (len(body) + 0x7FF) & ~0x7FF
        struct.pack_into('>III', out, 16 * i, off, len(body), room)
        out += body + bytes(room - len(body)); end = off + len(body)
    out = bytes(out[:end])
    x8view.Model(out)
    return out


def transplant_head(host, donor, host_part=None, donor_part=None, drop=(), scale=1.0, lift=0.0):
    """host's sub-model with donor's head part in place of its own (-> (bytes, the new texture numbers, the head
    part)): the donor's points moved so the bottom centre of its head sits on the host head's (scaled about it),
    its polygons, attributes and vertex normals and the textures they draw with put in by put_head. drop: host
    parts emptied (extra hair parts behind the head). The part keeps its slot, so the host's animations move the
    new head"""
    import wlzss
    H, D = x8view.Model(host), x8view.Model(donor)
    hp, dp = head_part(H, host_part), head_part(D, donor_part)
    if not 0 <= hp < len(H.parts): raise ValueError(f'host has no part {hp} ({len(H.parts)} parts)')
    if not 0 <= dp < len(D.parts): raise ValueError(f'donor has no part {dp} ({len(D.parts)} parts)')
    dc = x8view.chunks(donor)
    dm = donor[dc[2]['off']:dc[2]['off'] + dc[2]['size']]
    drecs, _ = part_records(dm)
    _, (dpt, dnpt, dpl, dnpl, dat, dvn) = drecs[dp]
    # anchor: the bottom centre of each head at rest
    def anchor(pts):
        xs, ys, zs = zip(*pts)
        return ((min(xs) + max(xs)) / 2, max(ys), (min(zs) + max(zs)) / 2)
    ha, da = anchor(H.parts[hp][0]), anchor(D.parts[dp][0])
    pts = []
    for k in range(dnpt):
        x, y, z = (v / 65536 for v in struct.unpack_from('>3i', dm, dpt + 12 * k))
        p = ((x - da[0]) * scale + ha[0], (y - da[1]) * scale + ha[1] - lift, (z - da[2]) * scale + ha[2])
        pts.append(struct.pack('>3i', *(round(v * 65536) for v in p)))
    # the textures the donor head draws with, numbered from 0 for put_head
    dwords, _ = wlzss.decompress(donor, dc[1]['off'])
    do0 = dc[0]['off']
    dhs, _, _ = struct.unpack_from('>III', donor, do0)
    used = sorted({struct.unpack_from('>H', dm, dat + 12 * k + 2)[0] for k in range(dnpl)
                   if struct.unpack_from('>H', dm, dat + 12 * k + 10)[0] & 0xF == 2})
    textures = []
    for tx in used:
        w, h, off, size = struct.unpack_from('>HHHH', donor, do0 + dhs + 8 * tx)
        px = list(dwords[off * 4:off * 4 + w * h])
        textures.append((w, h, px + [0] * (w * h - len(px)), size))
    local = {tx: n for n, tx in enumerate(used)}
    attrs = bytearray(dm[dat:dat + 12 * dnpl])
    for k in range(dnpl):
        texno, dirr = struct.unpack_from('>H', attrs, 12 * k + 2)[0], struct.unpack_from('>H', attrs, 12 * k + 10)[0]
        if dirr & 0xF == 2: struct.pack_into('>H', attrs, 12 * k + 2, local[texno])
    head_data = (b''.join(pts), dm[dvn:dvn + 6 * dnpt] if dvn else b'', dm[dpl:dpl + 20 * dnpl], bytes(attrs))
    out, new_tex = put_head(host, hp, drop, dnpt, dnpl, head_data, textures)
    return out, new_tex, hp


def anchor_of(pts, how):
    """a part's anchor at rest: "top" (the middle of its top end: a limb's joint), "bottom" (of its lower end: a
    head on its neck) or "centre" (its box's middle)"""
    xs, ys, zs = zip(*pts)
    cx, cz = (min(xs) + max(xs)) / 2, (min(zs) + max(zs)) / 2
    y = {'top': min(ys), 'bottom': max(ys)}.get(how, (min(ys) + max(ys)) / 2)       # y runs down
    return cx, y, cz


def transplant_part(host, donor, hp, dp, mirror=False, fit=None, scale=1.0, ref=None):
    """host's sub-model with its part hp's geometry replaced by the donor's part dp as it lies (the same frame: two
    characters of one skeleton, Dantares's centaur parts on the Bow Knight's), or mirrored left to right (mirror:
    x negated, each polygon's corners the other way round so it still faces out), or fitted (fit "top" / "bottom" /
    "centre": scaled by scale about that anchor and put on the host part's: one character's parts on another's
    rig of other proportions, Medion's on Kate's) -> (bytes, its new textures). The part keeps its slot, so the
    host's animations move it; textures put in as put_head does"""
    import wlzss
    D = x8view.Model(donor)
    if not 0 <= dp < len(D.parts): raise ValueError(f'donor has no part {dp} ({len(D.parts)} parts)')
    dc = x8view.chunks(donor)
    dm = donor[dc[2]['off']:dc[2]['off'] + dc[2]['size']]
    drecs, dwr = part_records(dm)
    allrec = [r for _, r in drecs] + ([struct.unpack_from('>6I', dm, dwr)] if dwr is not None else [])
    dpt, dnpt, dpl, dnpl, dat, dvn = allrec[dp]
    sx = -1 if mirror else 1
    raw = [struct.unpack_from('>3i', dm, dpt + 12 * k) for k in range(dnpt)]
    if fit or ref:
        H = x8view.Model(host)
        src = [(sx * x / 65536, y / 65536, z / 65536) for x, y, z in raw]
        if ref:      # (donor part, host part, fit): moved as that part was, keeping its place against it (a head on
            rd, rh, rf = ref                                   # its own chest, not sunk in it: Medion's on Kate's)
            rs = [(sx * x, y, z) for x, y, z in D.parts[rd][0]]
            da, ha = anchor_of(rs, rf), anchor_of(H.parts[rh][0], rf)
        else:
            da, ha = anchor_of(src, fit), anchor_of(H.parts[hp][0], fit)
        raw = [tuple(round(((p[i] - da[i]) * scale + ha[i]) * 65536) for i in range(3)) for p in src]
        sx = 1
    pts = b''.join(struct.pack('>3i', sx * x, y, z) for x, y, z in raw)
    nrm = b''.join(struct.pack('>3h', (-1 if mirror else 1) * a, b, c) for a, b, c in
                   (struct.unpack_from('>3h', dm, dvn + 6 * k) for k in range(dnpt))) if dvn else b''
    polys = bytearray(dm[dpl:dpl + 20 * dnpl])
    attrs = bytearray(dm[dat:dat + 12 * dnpl])
    dwords, _ = wlzss.decompress(donor, dc[1]['off'])
    do0 = dc[0]['off']
    dhs, _, _ = struct.unpack_from('>III', donor, do0)
    used = sorted({struct.unpack_from('>H', attrs, 12 * k + 2)[0] for k in range(dnpl)
                   if struct.unpack_from('>H', attrs, 12 * k + 10)[0] & 0xF == 2})
    textures = []
    for tx in used:
        w, h, off, size = struct.unpack_from('>HHHH', donor, do0 + dhs + 8 * tx)
        px = list(dwords[off * 4:off * 4 + w * h]) + [0] * w * h
        px = px[:w * h]
        if mirror: px = [px[j * w + (w - 1 - i)] for j in range(h) for i in range(w)]   # turned over with the part
        textures.append((w, h, px, size))
    local = {tx: n for n, tx in enumerate(used)}
    for k in range(dnpl):
        a, b, c = struct.unpack_from('>3i', polys, 20 * k)
        if mirror:
            struct.pack_into('>3i', polys, 20 * k, -a, b, c)
            v = struct.unpack_from('>4H', polys, 20 * k + 12)
            # b a d c: the turning reversed and, for a texture, its left edge on the mirrored left (reversed rows)
            struct.pack_into('>4H', polys, 20 * k + 12, v[1], v[0], v[3], v[2])
        texno, dirr = struct.unpack_from('>H', attrs, 12 * k + 2)[0], struct.unpack_from('>H', attrs, 12 * k + 10)[0]
        if dirr & 0xF == 2: struct.pack_into('>H', attrs, 12 * k + 2, local[texno])
    return put_head(host, hp, (), dnpt, dnpl, (pts, nrm, bytes(polys), bytes(attrs)), textures)


def monster_model(disc, n):
    """a monster's combat model (X8PC7nn.BIN, n its model number) as {0: sub-model}: one model, its own attack"""
    data = disc.read(f'X8PC{700 + n:03d}.BIN')
    return {0: bytes(data[:max(c['off'] + c['size'] for c in x8view.chunks(data))])}


def transplant_body(host, donor, parts, drop=(), scale=1.0):
    """host's sub-model with several parts' geometry from the donor (transplant_part): parts {host part: donor part,
    or "-n": the donor's part n mirrored, or {"part": n, "mirror": false, "fit": "top" | "bottom" | "centre", "with": m}: fitted
    onto the host part, scaled by scale; "with": placed as donor part m was, keeping its place against it}; drop: host parts folded away (rebuild_mesh's empty) -> (bytes, every new
    texture number)"""
    out, tex = host, set()
    if drop:                     # first, so the mesh never passes its buffer on the way (Medion's parts on Kate's)
        out = fold_parts(out, drop)
    for hp, dp in sorted(parts.items(), key=lambda kv: int(kv[0])):
        if isinstance(dp, dict):
            ref = None
            if 'with' in dp:          # placed as the donor part "with" was (where it went, how it was fitted)
                rh, rv = next((int(k), v) for k, v in parts.items() if isinstance(v, dict) and int(v['part']) == int(dp['with']))
                ref = (int(dp['with']), rh, rv.get('fit', 'centre'))
            out, new = transplant_part(out, donor, int(hp), int(dp['part']), dp.get('mirror', False), dp.get('fit'), scale, ref)
        else:
            mir = isinstance(dp, str) and dp.startswith('-')
            out, new = transplant_part(out, donor, int(hp), abs(int(dp)), mir)
        tex |= new
    # the host's textures its folded and replaced parts no longer draw, and the donor's drawn twice, out: past
    # TEX_SIDE bytes a combat draws the last ones wrong
    return compact_textures(out), tex


def fold_parts(d, parts):
    """a sub-model with those parts folded to one point and one flat polygon on it (all its corners there: nothing
    drawn); smaller than rebuild_mesh's empty, which keeps every point (a body transplant's mesh near its 0x8000
    buffer: Medion's parts on Kate's rig)"""
    cs = x8view.chunks(d)
    m = d[cs[2]['off']:cs[2]['off'] + cs[2]['size']]
    recs, wr = part_records(m)
    allrec = [r for _, r in recs] + ([struct.unpack_from('>6I', m, wr)] if wr is not None else [])
    # the one polygon flat-coloured (a flat polygon's attributes from the model), so no texture is squeezed onto a
    # point
    flat = next((m[r[4] + 12 * k:r[4] + 12 * k + 12] for r in allrec for k in range(r[3])
                 if struct.unpack_from('>H', m, r[4] + 12 * k + 10)[0] & 0xF != 2), None)
    rep = {}
    for i in parts:
        pt, npt, pl, npl, at, vn = allrec[i]
        if not npt or not npl: continue
        xyz = [struct.unpack_from('>3i', m, pt + 12 * k) for k in range(npt)]
        # the point nearest the body's upright middle (x 0, z 0): a wing's root, a bow's grip, in or behind the body,
        # where the dot a folded polygon may still draw is hidden (its middle drew specks out by the wing tips)
        c = struct.pack('>3i', *min(xyz, key=lambda p: p[0] * p[0] + p[2] * p[2]))
        poly = bytearray(m[pl:pl + 20]); struct.pack_into('>4H', poly, 12, 0, 0, 0, 0)
        rep[i] = (1, 1, (c, b'\x00\x00\x10\x00\x00\x00' if vn else b'', bytes(poly), flat or m[at:at + 12]))
    return replace_chunk(d, 2, rebuild_mesh(m, rep))


def replace_chunk(d, i, body):
    """a sub-model with chunk i's body replaced, the chunks after it moved (each starts on a 0x800 boundary)"""
    cs = x8view.chunks(d)
    out = bytearray(d[:0x800])
    for k, c in enumerate(cs):
        b = body if k == i else d[c['off']:c['off'] + c['size']]
        off, room = len(out), (len(b) + 0x7FF) & ~0x7FF
        struct.pack_into('>III', out, 16 * k, off, len(b), room)
        out += b + bytes(room - len(b)); end = off + len(b)
    out = bytes(out[:end])
    x8view.Model(out)
    return out


def chin_anchor(pts, polys=None):
    """a head part's chin: among its points in the lowest quarter of its height (chin, jaw, the stub of neck) those
    in the front three tenths of their depth, the lowest of them; x the middle of its textured face's (polys
    given), else of the lowest quarter's. The disc's head parts end about there, the body's collar or scarf
    bringing the neck. (By the lowest quarter alone, hair swept to one side drew the middle aside: Synbios P2's
    0.35 units, and a new head on his body sat that far off his neck)"""
    ymax = max(p[1] for p in pts); h = ymax - min(p[1] for p in pts)
    low = [p for p in pts if p[1] >= ymax - 0.25 * h]
    zf, zb = min(p[2] for p in low), max(p[2] for p in low)
    chin = max((p for p in low if p[2] <= zf + 0.3 * (zb - zf)), key=lambda p: p[1])
    face = [pts[v] for vs, d, tx, c in (polys or []) if d & 0xF == 2 for v in vs]
    xs = [p[0] for p in face] or [p[0] for p in low]
    return (min(xs) + max(xs)) / 2, chin[1], chin[2]


def face_shapes(disc, t, ids, spec):
    """spec with its "face" (a disc character's name, "Name:tier", or {name: weight}) read into "_face" for
    headmodel: each face's shape (headmodel.face_ref) from the head part of its combat model (its lowest tier
    unless said); "_face_mesh" their polygons in the order to try; "_eye_lift" where their eyes sit against their
    eye line, weighted"""
    if 'face' not in spec: return spec
    faces = spec['face'] if isinstance(spec['face'], dict) else {spec['face']: 1.0}
    out, meshes, lifts = [], [], []
    for name, w in faces.items():
        nm, _, tier = name.partition(':')
        if nm not in ids: raise SystemExit(f'face: no character {nm!r}')
        subs = next((s for s in (sub_models(disc, t, ids[nm], k) for k in ([int(tier)] if tier else range(4))) if s), None)
        if not subs: raise SystemExit(f'face: {nm} has no combat model' + (f' at tier {tier}' if tier else ''))
        import headmodel
        m = x8view.Model(subs[min(subs)])
        pts, polys = m.parts[head_part(m, 'largest')]
        tris, rep = headmodel.face_ref(pts, polys, m.textures)
        out.append((w, tris)); meshes.append((name, w, rep['mesh'] + (rep['eye_at'],))); lifts.append((w, rep['eye_mid']))
    # the face's polygons: a face's own (headmodel.disc_face), tried in turn until one fits our head: "face_mesh"
    # its name, else the heaviest first, of equals the first named; false: the lattice's
    pick = spec.get('face_mesh', True)
    if pick is True: order = [m[2] for m in sorted(meshes, key=lambda m: -m[1])]
    elif pick:
        order = [m[2] for m in meshes if pick in (m[0], m[0].partition(':')[0])]
        if not order: raise SystemExit(f'face_mesh: {pick!r} is not one of "face"')
    else: order = []
    # the eyes painted where the faces' own are against their eye line (headmodel.face_ref "eye_mid"), weighted
    lift = sum(w * v for w, v in lifts) / sum(w for w, _ in lifts)
    return dict(spec, _face=out, _face_mesh=order, _eye_lift=round(lift, 3))


def new_head(host, spec, host_part=None, drop=(), chin=None):
    """host's sub-model with a head made from nothing (headmodel.py: spec) in place of its own, its chin on the
    host head's, or on chin ([x, y, z], model units: where the host's head part hangs a beard below its chin, as
    Obright's and the modeller's Gort's do, chin_anchor finds the beard's point) (-> (bytes, the new texture
    numbers, the head part))"""
    import headmodel, headgear
    H = x8view.Model(host)
    hp = head_part(H, host_part)
    if not 0 <= hp < len(H.parts): raise ValueError(f'host has no part {hp} ({len(H.parts)} parts)')
    M, tex = headmodel.placed(spec, tuple(chin) if chin else chin_anchor(*H.parts[hp]))
    head_data = headgear.encode(M, 0)
    textures = [(w, h, px, (w // 8) << 8 | h) for w, h, px in tex]
    out, new_tex = put_head(host, hp, drop, len(M.pts), len(M.faces), head_data, textures)
    return out, new_tex, hp


def put_head(host, hp, drop, npt, npl, head_data, textures):
    """host's sub-model with part hp's data replaced by head_data (point, vertex normal, polygon and attribute
    bytes; its textured attributes numbered from 0 into textures [(w, h, words, VDP1 CMDSIZE)]) -> (bytes, the
    textures' new numbers): the textures appended after the host's; drop: host parts folded away (rebuild_mesh's
    empty): numbers, "+n" / "-n" from the head, or "group"; the host head's own textures, now drawn by nothing,
    left out"""
    import wlzss
    H = x8view.Model(host)
    if drop == 'group': drop = [i for i, *_ in head_group(H) if i != hp]
    drop = [hp + int(i) if isinstance(i, str) else i for i in drop]     # "+1": the part after the head
    for i in (hp, *drop):
        if not 0 <= i < len(H.parts): raise ValueError(f'host has no part {i} ({len(H.parts)} parts)')
    hc = x8view.chunks(host)
    hm = bytearray(host[hc[2]['off']:hc[2]['off'] + hc[2]['size']])
    words, _ = wlzss.decompress(host, hc[1]['off']); words = list(words)
    ho0 = hc[0]['off']
    hhs, hcnt, _ = struct.unpack_from('>III', host, ho0)
    remap, entries = {}, []
    for n, (w, h, px, size) in enumerate(textures):
        while len(words) % 4: words.append(0)
        entries.append(struct.pack('>HHHH', w, h, len(words) // 4, size))
        words += list(px[:w * h]) + [0] * max(0, w * h - len(px))
        remap[n] = hcnt + n
    bp, bn, bl, ba = head_data
    attrs = bytearray(ba)
    for k in range(npl):
        texno, dirr = struct.unpack_from('>H', attrs, 12 * k + 2)[0], struct.unpack_from('>H', attrs, 12 * k + 10)[0]
        if dirr & 0xF == 2: struct.pack_into('>H', attrs, 12 * k + 2, remap[texno])
    # the mesh again (the disc's layout: header, each part's points, normals, polygons and attributes back to back,
    # the part table, the weapon record, the hierarchy stream), the new head's data in the host head's place
    old_head_tex = textures_of(hm, [hp, *drop])
    hm = rebuild_mesh(hm, {hp: (npt, npl, (bp, bn, bl, bytes(attrs)))}, set(drop))
    # the host head's own textures, now drawn by nothing, are left out (the rest renumbered): a sub-model larger
    # than its base's hung Beetle's combat (Campbell with Masqurin's or Unoma's head against the Masked Pegasus)
    gone = sorted(old_head_tex - textures_of(hm))
    if gone:
        keep = [k for k in range(hcnt) if k not in set(gone)]
        new_no = {k: i for i, k in enumerate(keep)}
        new_no.update({hcnt + n: len(keep) + n for n in range(len(entries))})
        hm = renumber_textures(hm, new_no)
        new_from = min(struct.unpack('>HHHH', e)[2] for e in entries) * 4 if entries else len(words)   # their words
        hdr_entries, kept = [], []
        for k in keep:                                       # the host's textures still drawn, packed again
            w, h, off, size = struct.unpack_from('>HHHH', host, ho0 + hhs + 8 * k)
            while len(kept) % 4: kept.append(0)
            hdr_entries.append(struct.pack('>HHHH', w, h, len(kept) // 4, size))
            kept += words[off * 4:off * 4 + w * h]
        while len(kept) % 4: kept.append(0)
        for e in entries:                                    # the new head's, after them
            w, h, off, size = struct.unpack('>HHHH', e)
            hdr_entries.append(struct.pack('>HHHH', w, h, (off * 4 - new_from + len(kept)) // 4, size))
        words = kept + words[new_from:]
        remap = {n: new_no[v] for n, v in remap.items()}
    else:
        hdr_entries = [host[ho0 + hhs + 8 * k:ho0 + hhs + 8 * k + 8] for k in range(hcnt)] + entries
    if len(hm) > x8view.MESH_MAX:
        raise ValueError(f'mesh {len(hm):#x} bytes with the new head, over {x8view.MESH_MAX:#x} (0x80B8 crashed)')
    # chunk 0 again: the host's header, its entries kept, then the new ones
    c0 = bytearray(host[ho0:ho0 + hhs]) + b''.join(hdr_entries)
    struct.pack_into('>II', c0, 4, len(hdr_entries), 2 * len(words))
    bodies = {0: bytes(c0), 1: wlzss.compress(words), 2: bytes(hm)}
    out = bytearray(host[:0x800])
    for i, c in enumerate(hc):
        body = bodies.get(i, host[c['off']:c['off'] + c['size']])
        off, room = len(out), (len(body) + 0x7FF) & ~0x7FF
        struct.pack_into('>III', out, 16 * i, off, len(body), room)
        out += body + bytes(room - len(body)); end = off + len(body)
    out = bytes(out[:end])
    x8view.Model(out)
    return out, set(remap.values())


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
    os.makedirs(folder, exist_ok=True)
    nd = full[e['at'] + 6]                       # directions; frames run pose after pose, a frame per direction
    dirs = setjson.DIRS.get(nd) or [f'D{k}' for k in range(nd)]
    names = []
    for i, off in enumerate(chpset.offsets(full, e['ft'])):
        px, _ = chpset.decode(full, off)
        px = recolour_frame(rules, px, e['w'], e['h'])
        nm = f'Pose {i // nd + 1}_{dirs[i % nd]}'     # the importer's frame names: '<pose> <n>_<direction>'
        write_png(os.path.join(folder, nm + '.png'), e['w'], e['h'], px)
        names.append(nm)
    with open(os.path.join(folder, 'set.json'), 'w', encoding='utf-8') as fh:
        json.dump({'host': host, 'frames': names}, fh, indent=1)
    return len(names)


def from_pack(src, stage_from, pack, stage, rules, gear=None, head=None, log=None):
    """a stage of another pack (the modeller's, say a dwarf on the Dwarf monster's body) recoloured: its models and
    every sprite folder's frames; set.json comes from setjson.batch afterwards (the source's notes name its hosts).
    head: {"new": spec with "_face" read (face_shapes), "drop", "host_part", "chin"}: a head made from nothing in
    place of the stage's own, after the colours (so they leave it alone)"""
    import chpenc
    n = {}
    for k in range(1, 5):
        p = os.path.join(src, stage_from, f'model{k}', 'model.x8')
        if not os.path.isfile(p): continue
        os.makedirs(os.path.join(pack, stage, f'model{k}'), exist_ok=True)
        with open(p, 'rb') as f: d = f.read()
        data = recolour_model(d, rules)
        if head:
            data, _, _ = new_head(data, head['new'], head.get('host_part'), head.get('drop', ()), head.get('chin'))
        if gear:
            import headgear
            data = headgear.add_gear(data, gear)
        if log is not None:
            n_polys, budget = polygons(data), max(COMBAT_POLYS, polygons(d))
            if n_polys > budget:
                log.append(f'{stage} model{k}: {n_polys} polygons, over {budget} (may hang a combat)')
        with open(os.path.join(pack, stage, f'model{k}', 'model.x8'), 'wb') as f: f.write(data)
    sprites = os.path.join(src, stage_from, 'sprites')
    for kind in (sorted(os.listdir(sprites)) if os.path.isdir(sprites) else []):
        out = os.path.join(pack, stage, 'sprites', kind); os.makedirs(out, exist_ok=True)
        pngs = [x for x in os.listdir(os.path.join(sprites, kind)) if x.lower().endswith('.png')]
        for x in pngs:
            w, h, px = chpenc.png_pixels(os.path.join(sprites, kind, x))
            write_png(os.path.join(out, x), w, h, recolour_frame(rules, px, w, h))
        n[kind] = len(pngs)
    return n


def build(disc, t, recipe, out_dir):
    import scenario, cast, roster
    game = scenario.Game(disc)
    ids = {game.text(t.c['name_base'] + c): c for c in t.cast()}
    types = roster.Game(disc).types
    pack = os.path.join(out_dir, recipe['name'])
    os.makedirs(pack, exist_ok=True)
    weapons = recipe.get('weapons')
    log = []
    if 'pack' in recipe:                                  # another pack as the base, stage by stage
        src = recipe['pack']
        with open(os.path.join(src, 'character.json'), encoding='utf-8') as f: smeta = json.load(f)['meta']
        for stage, s in recipe['stages'].items():
            rules = recipe.get('stage_rules', {}).get(stage, []) + recipe.get('rules', [])
            hd = s.get('head')
            if hd and 'new' in hd: hd = dict(hd, new=face_shapes(disc, t, ids, hd['new']))
            elif hd: raise SystemExit(f'{stage}: a pack stage takes only a new head ("head": {{"new": ...}})')
            n = from_pack(src, s['stage'], pack, stage, rules, s.get('gear', recipe.get('gear')), hd, log)
            log.append(f'{stage}: {os.path.basename(src)} {s["stage"]}, sprites {n}' + (', a new head' if hd else ''))
        # the source's hosts, said in its notes as the source's stages ("U on Dwarf (monster 20)"): ours
        import setjson
        src_hosts = setjson.noted_monsters(smeta.get('notes', ''))
        host_notes = '; '.join(f'{st} on {src_hosts[s["stage"]][1]} (monster {src_hosts[s["stage"]][0]})'
                               for st, s in recipe['stages'].items() if s['stage'] in src_hosts)
        meta = {'name': recipe['name'], 'pool': recipe.get('pool', ''), 'csv_key': recipe.get('csv_key', recipe['name']),
                'stages': [s for s in STAGES if s in recipe['stages']], 'weapons': weapons or smeta.get('weapons', []),
                'options': recipe.get('options', smeta.get('options', {})),
                'notes': f'{host_notes}. ' + recipe.get('notes', '') + ' Built by makepack.py: ' + '; '.join(log)}
        with open(os.path.join(pack, 'character.json'), 'w', encoding='utf-8') as f:
            json.dump({'format': 'sf3-randomizer-character/2', 'meta': meta, 'files': {}}, f, indent=2)
        return pack, log
    for stage, s in recipe['stages'].items():
        rules = recipe.get('stage_rules', {}).get(stage, []) + recipe.get('rules', [])
        if 'monster' in s:
            # a monster's combat model as the rig (one model, its own attack: packs on monster rigs fill weapon slot
            # 1); the sprites, the class's weapon types and the like come from "sprites": a cast character, tier
            subs = monster_model(disc, s['monster'])
            sp = s.get('sprites') or s.get('body', {})
            c, tier = ids[sp['base']], sp['tier']
        else:
            c, tier = ids[s['base']], s['tier']
            subs = sub_models(disc, t, c, tier)
        if not subs: raise SystemExit(f'{s.get("base")} has no combat model at tier {tier}')
        slots = s.get('slots', recipe.get('slots'))      # some of the base's weapon slots, in this order
        if slots:
            missing = [k for k in slots if k - 1 not in subs]
            if missing: raise SystemExit(f'{s["base"]} tier {tier} has no weapon slot {missing}')
            orig = {i: k - 1 for i, k in enumerate(slots)}
            subs = {i: subs[k - 1] for i, k in enumerate(slots)}
        else:
            orig = {w: w for w in subs}
        hd = s.get('head')                               # another character's head on the base's body
        donor = sub_models(disc, t, ids[hd['base']], hd['tier']) if hd and 'new' not in hd else None
        bd = s.get('body')                               # another character's parts on the base's rig
        bdonor = (monster_model(disc, bd['monster']) if 'monster' in bd else sub_models(disc, t, ids[bd['base']], bd['tier'])) if bd else None
        for w, d in subs.items():
            head_tex = head_p = None
            if bd:
                d, _ = transplant_body(d, bdonor[bd.get('slot', min(bdonor) + 1) - 1], bd['parts'], bd.get('drop', ()),
                                       bd.get('scale', 1.0))
            if hd:
                try:
                    if 'new' in hd:                      # a head made from nothing (headmodel.py)
                        d, head_tex, head_p = new_head(d, face_shapes(disc, t, ids, hd['new']), hd.get('host_part'),
                                                       hd.get('drop', ()), hd.get('chin'))
                    else:
                        d, head_tex, head_p = transplant_head(d, donor[min(donor)], hd.get('host_part'), hd.get('part'),
                                                              hd.get('drop', ()), hd.get('scale', 1.0), hd.get('lift', 0.0))
                except ValueError as e:                  # the slot takes model1 (packart.pack_models)
                    log.append(f'{stage} weapon slot {w + 1} left out: {e}')
                    if w == min(subs): raise
                    continue
            if s.get('drop') and not hd:                  # parts folded away, the textures as they were
                d = drop_parts(d, s['drop'], s.get('gear_part', recipe.get('gear_part')))
            p = os.path.join(pack, stage, f'model{w + 1}')
            os.makedirs(p, exist_ok=True)
            data = recolour_model(d, rules, head_tex, head_p)
            gear = s.get('gear', recipe.get('gear'))       # new geometry on the head (headgear.py), after the colours
            if gear:
                import headgear
                try:                                     # gear_part: the head where head_part picks a bun or plume
                    data = headgear.add_gear(data, gear, s.get('gear_part', recipe.get('gear_part', head_p)))
                except ValueError as e:
                    log.append(f'{stage} weapon slot {w + 1}: no gear ({e})')
            tb = x8view.Model(data).tex_bytes
            if tb > TEX_SIDE:
                log.append(f'{stage} weapon slot {w + 1}: textures {tb:#x} bytes, over {TEX_SIDE:#x} (drawn wrong in a combat)')
            n_polys, budget = polygons(data), max(COMBAT_POLYS, polygons(subs[w]))
            if n_polys > budget:
                log.append(f'{stage} weapon slot {w + 1}: {n_polys} polygons, over {budget} (may hang a combat)')
            with open(os.path.join(p, 'model.x8'), 'wb') as f: f.write(data)
        if hd: log.append(f'{stage}: ' + ('a new head' if 'new' in hd else f'head of {hd["base"]} tier {hd["tier"]}')
                          + " (models; the sprites are the base's)")
        if weapons is None:
            row = next(r for r in t.stats(c) if cast.tier_of(r[1]) == tier)
            weapons = [types[row[0x73 + orig[w]]] for w in sorted(subs)]
        n = {k: write_set(disc, t, c, tier, k, os.path.join(pack, stage, 'sprites', k), rules) for k in ('battle', 'field')}
        log.append(f'{stage}: ' + (f'monster {s["monster"]}, sprites of ' if 'monster' in s else '')
                   + f'{s.get("base") or sp["base"]} tier {tier}, models for weapon slots {[w + 1 for w in subs]}'
                   + (f' (the base\'s {[orig[w] + 1 for w in sorted(subs)]})' if slots else '') + f', sprites {n}')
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
            try:
                pack, log = build(disc, t, rc, a.out)
            except (ValueError, SystemExit) as e:
                print(f'{rc["name"]}: not built: {e}'); continue
            print(pack); [print('  ', x) for x in log]
    import setjson                                       # packs built on other packs: their set.json files
    for pack, stage, kind, host, note in setjson.batch(disc, t, a.out, write=True):
        if note != 'has a set.json': print(f'  set.json {pack} {stage} {kind}: {host or "none"} ({note[:80]})')
        drop_unplaced(os.path.join(a.out, pack, stage, 'sprites', kind))


def drop_unplaced(folder):
    """the frames a written set.json's host has no place for (a source pack's fifth walking frame on a host that
    walks in four) out of the built folder: the importer takes a set.json only when it orders every frame"""
    p =os.path.join(folder, 'set.json')
    if not os.path.isfile(p): return
    with open(p, encoding='utf-8') as f: keep = {x.lower().removesuffix('.png') for x in json.load(f)['frames']}
    for fn in os.listdir(folder):
        if fn.lower().endswith('.png') and fn[:-4].lower() not in keep:
            os.remove(os.path.join(folder, fn))


if __name__ == '__main__':
    main()
