"""A character pack's art written into the game (docs/RANDOMIZER.md "Converter"): its combat models and map sprites.

    python -I packart.py IMAGE.cue PACK SLOT OUT_PREFIX [--no-models] [--no-sprites]
        the slot's character gets the pack's combat models and map sprites: an art test (its stats, class and
        name stay the slot's); writes "OUT_PREFIX (Track 1).bin", "(Track 2).bin" and OUT_PREFIX.cue.
        Sprites need a set.json in each set folder.

Sprites (S3 and the PD: 28-byte sprite rows {u16 character, u16 file, 6 x {u16 sector, u16 size / 16}}, the sets
tier 0-2 x {small, full}): each tier's full set is the set.json host's full set rebuilt with the pack's frames in
the listed order (chpenc.rebuild: its entry and animation scripts kept), its small set the host's small set with
the pack frames its frames copy (small_map; where the host's small set has frames of another size, a small set
cut from the full one as most are: cut_small); both register under the slot. The slot's sprite file is rewritten
with every set of its row (the pack's, or the slot's own where the pack has none) a sector apart, and every table
row of the slot points at them; then every sheet set showing the slot gets the new set of its kind and tier.

Models (S3 and the PD: X014's table, per character {u32 file id, u32 stride, u32 mask}, and its copy in X044 on S3;
the mask has bit tier x 4 + weapon slot set for each sub-model, which lie in the file in bit order, a stride
apart). Every bit of the slot's mask and of the pack's gets the pack's model of that stage and weapon slot: the
stage whose art the pack has (charspec.stage_art: P2 uses P1's), and the stage's first model when the pack has
none for that weapon slot. The sub-models are padded with zeros to a common stride (a multiple of 0x800, as on the
disc) and written over the slot's own model file, whose file id the rows keep. Each one's loadable animations get
one header entry per record that loads, the chunk holding its frames (x8view.fix_loadable: packs on monster rigs
share the attack's chunk among Item and Special 1-3, which crashed X014).
"""
import os, sys, struct, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import charspec, importer, x8view

ROW = 12
TIERS = [s for s, _ in charspec.STAGES]


def model_row(disc, t, c):
    """(file id, stride, mask) of character c's combat models"""
    name, base, size = t.c['models'][0]
    if size != ROW: raise SystemExit(f'{t.tag}: models are {size}-byte rows, not {{file, stride, mask}} (S3 and the PD only)')
    return struct.unpack_from('>III', disc.read(name), base + ROW * c)


def pack_mask(meta):
    """every tier (a missing stage borrows another's art) for each of the pack's weapon slots"""
    w = (1 << min(len(meta.get('weapons', [])) or 1, charspec.MAX_WEAPONS)) - 1
    return w | w << 4 | w << 8


def pack_models(folder, meta, mask, notes=None):
    """[(bit, model bytes, path)] for every set bit of mask, the pack's model of that stage and weapon slot, its
    loadable animations paired as X014 reads them (x8view.fix_loadable; notes, a list, gets what that changed)"""
    out, fixed = [], {}
    for b in range(12):
        if not mask >> b & 1: continue
        stage = charspec.stage_art(meta, TIERS[b // 4])
        if stage is None: raise SystemExit(f'{folder}: the pack has no stage')
        paths = [os.path.join(folder, stage, f'model{b % 4 + 1}', 'model.x8'), os.path.join(folder, stage, 'model1', 'model.x8')]
        p = next((q for q in paths if os.path.isfile(q)), None)
        if p is None: raise SystemExit(f'{folder}: no combat model in stage {stage}')
        if p not in fixed:
            with open(p, 'rb') as f:
                d = f.read()
            try:
                fixed[p] = x8view.fix_loadable(d)       # it has to read as an X8PC sub-model, too
            except ValueError as e:
                raise SystemExit(f'{p}: {e}')
            if fixed[p][1] and notes is not None: notes.append(f'{os.path.relpath(p, folder)}: {fixed[p][1]}')
        out.append((b, fixed[p][0], p))
    return out


def model_file(subs):
    """(stride, file bytes): the sub-models in bit order, each padded with zeros to the stride"""
    stride = (max(len(d) for _, d, _ in subs) + 0x7FF) & ~0x7FF
    return stride, b''.join(d + bytes(stride - len(d)) for _, d, _ in subs)


def file_id(disc, name):
    return next(i for i, n in disc.by_index.items() if n == name)


def put_models(disc, t, mod, slot, folder, meta, file=None):
    """the pack's combat models in file (default: the slot's own model file), every model row of the slot pointed
    at them"""
    fid, _, mask0 = model_row(disc, t, slot)
    if file: fid = file_id(disc, file)
    name = disc.by_index.get(fid)
    if name is None: raise SystemExit(f'slot {slot}: its model row names no file ({fid:#x})')
    mask = mask0 | pack_mask(meta)
    notes = []
    subs = pack_models(folder, meta, mask, notes)
    stride, data = model_file(subs)
    mod.whole[name] = data
    for tab, base, size in t.c['models']:
        mod.put(tab, base + size * slot, struct.pack('>III', fid, stride, mask))
    mod.rep.append(f'models: slot {slot} ({name}) <- {os.path.basename(folder)}: {len(subs)} sub-models at stride '
                   f'{stride:#x}, mask {mask:#05x}' + ''.join(f'; {n}' for n in notes))
    return name, stride, mask, subs


# ---- map sprites ----------------------------------------------------------------------------------------------
SET_OF_KIND = {'P': 'battle', 'F': 'field', 'W': 'field6'}     # sprite table kind -> the pack's set
HOST_KIND = {'battle': 'P', 'field': 'F', 'leader': 'W'}       # set.json host "set" -> sprite table kind
PACK = 'pack'                                                  # the newcomer's key in cast.sheet_sets


def set_folder(folder, stage, set_key):
    """the pack's folder of that set at that stage (or its older name), when it holds frames"""
    for k in [set_key] + [a for a, s in charspec.SET_ALIASES.items() if s == set_key]:
        p = os.path.join(folder, stage, 'sprites', k)
        if importer.frames_in(p): return p
    return None


def monster_sets(disc, m):
    """(map sprite set, HUD figure) of S3 monster m, one-entry sets: ENEMYS.CHP and ENEMY.CHP at X007's tables by
    the monster's sprite index (s3_enemies.Monsters), sprite id 0xC8 + index"""
    import scenario, s3_enemies, chpenc
    mons = s3_enemies.Monsters(scenario.Game(disc))
    idx, sid = mons.idx(m), mons.sprite(m)
    x007 = disc.read('X007.BIN')
    out = []
    for fname, table in (('ENEMYS.CHP', s3_enemies.SETS_RAM), ('ENEMY.CHP', cast_hud())):
        sec, size = struct.unpack_from('>HH', x007, table - s3_enemies.X007_RAM + 4 * idx)
        if not size: raise SystemExit(f'monster {m}: no set in {fname}')
        out.append(chpenc.extract(disc.read(fname)[sec * 0x800:sec * 0x800 + size * 16], sid))
    return tuple(out)


def cast_hud():
    import cast
    return cast.HUD_SETS


def host_sets(disc, t, host):
    """(small set, full set) bytes of a set.json host: {"disc", "kind": "party", "character", "tier", "set"} (a party
    row's sets of that tier), or {"disc", "kind": "monster", "monster"} (S3: the monster's map sprite set and HUD
    figure, which play the party row's small and full sets)"""
    if host.get('disc', t.tag) != t.tag: raise SystemExit(f'host {host}: a set of another disc ({t.tag} only so far)')
    if host.get('kind', 'party') == 'monster':
        if t.tag != 'S3': raise SystemExit(f'host {host}: monster hosts on S3 only so far')
        return monster_sets(disc, int(host['monster']))
    name, fmt, rows = t.sprite[HOST_KIND[host['set']]][0]
    sets = t.row_sets(name, fmt, rows[host['character']])
    (f0, o0, s0), (f1, o1, s1) = sets[2 * host['tier']], sets[2 * host['tier'] + 1]
    return disc.read(f0)[o0:o0 + s0], disc.read(f1)[o1:o1 + s1]


def small_map(small, full):
    """for each frame of the small set, the full set's frame it copies (in 310 of S3's 363 tiers every one is a
    copy), else the nearest by differing pixels"""
    import chpset
    def frames(s):
        e = chpset.entries(s)[0]
        return [tuple(chpset.decode(s, o)[0][:e['w'] * e['h']]) for o in chpset.offsets(s, e['ft'])]
    fs, ff = frames(small), frames(full)
    index = {f: i for i, f in reversed(list(enumerate(ff)))}
    return [index[f] if f in index else
            min(range(len(ff)), key=lambda i: sum(a != b for a, b in zip(f, ff[i])) if len(ff[i]) == len(f) else 1 << 30)
            for f in fs]


def idle_poses(s):
    """the poses of a one-entry set's script 1 (the idle in party sets) in order of first appearance"""
    import chpset
    e = chpset.entries(s)[0]
    nd, sc, out = s[e['at'] + 6], chpset.offsets(s, e['at_']), []
    o = sc[1] if len(sc) > 1 else None
    while o is not None:
        f, _ = struct.unpack_from('>HH', s, o); o += 4
        if f >= 0xF0: break
        if f // nd not in out: out.append(f // nd)
    return out


def cut_small(disc, t, kind, full, slot, tier):
    """(small set, the full-set frame each of its frames copies, where it lies) for a host whose own small set has
    another frame size than its full set, so that no pack frame fits it (6 of S3's 369 party tiers; Unoma's three
    field tiers, 48 x 32, show him sitting at a bowl). The small set is a template cut from its full set as most
    are: 3 poses in the host's directions and frame size, the idle on script 1; the slot's own small set at that
    tier when it is one, else the first such small set of the party rows (the host's kind first). Its poses take
    the host's in their order of first appearance in each set's script 1: in 269 of S3's 310 tiers whose small
    set is a cut, its script 1 plays the full set's script-1 poses step for step."""
    import chpset
    e = chpset.entries(full)[0]
    nd, n = full[e['at'] + 6], len(chpset.offsets(full, e['ft']))
    host = idle_poses(full)[:3]
    if len(host) < 3:
        raise SystemExit(f'the host\'s small set has frames of another size than its full set ({e["w"]} x {e["h"]}), '
                         f'whose idle (script 1) has {len(host)} poses, not 3: no small set can be cut from it')
    def fits(s):
        es = chpset.entries(s)
        if len(es) != 1 or (es[0]['w'], es[0]['h'], s[es[0]['at'] + 6]) != (e['w'], e['h'], nd): return None
        if len(chpset.offsets(s, es[0]['ft'])) != 3 * nd or sorted(idle_poses(s)) != [0, 1, 2]: return None
        return idle_poses(s)
    name, fmt, rows = t.sprite[kind][0]
    own = [t.row_sets(name, fmt, rows[slot])[2 * tier]] if slot in rows else []
    others = [st for k in sorted(t.sprite, key=lambda k: (k != kind, 'PFW'.index(k))) for nm, ft, rs in t.sprite[k][:1]
              for c in sorted(rs) for st in t.row_sets(nm, ft, rs[c])[0::2]]
    for f, o, size in own + others:
        if size < 0x30: continue
        s = disc.read(f)[o:o + size]
        poses = fits(s)
        if poses is None: continue
        smap = [host[poses.index(k // nd)] * nd + k % nd for k in range(3 * nd)]
        if max(smap) < n: return s, smap, f'{f} {o:#x}'
    raise SystemExit(f'no small set of {e["w"]} x {e["h"]} frames in {nd} directions to cut the host\'s from')


def tier_filters(disc, t, kind, tier, slot):
    """(small, full): the class-tier filter byte (entry +0x0A) of the slot's own sets of that kind and tier. X005
    0x0603D194 registers a character's set only when the byte is 0 or the character's class tier (X002 export
    37), so a set taking their place keeps it: a host's set of another tier would never register (no sprite)"""
    name, fmt, rows = t.sprite[kind][0]
    sets = t.row_sets(name, fmt, rows[slot])
    return tuple(disc.read(f)[o + 0x0A] if size >= 0x30 else 0 for f, o, size in sets[2 * tier:2 * tier + 2])


def build_sets(disc, t, folder, meta, kind, tier, slot, notes=None):
    """(small, full) set bytes of the pack's set for a sprite table kind and tier, in its host's shape (the small
    one cut_small's where the host's own is of another frame size; notes gets a line then), registered under the
    slot with the slot's class-tier filters (tier_filters), or None when the pack has no such set"""
    import json, chpset, chpenc
    stage = charspec.stage_art(meta, TIERS[tier])
    sf = set_folder(folder, stage, SET_OF_KIND[kind]) if stage else None
    if sf is None: return None
    frames = importer.frames_in(sf)
    prob, order = importer.set_order(sf, frames)
    if prob: raise SystemExit(f'{sf}: {prob}')
    if not order: return None                        # no set.json yet: the slot keeps its own (randomize.py
                                                     # draws only packs whose sets all have one)
    with open(os.path.join(sf, 'set.json'), encoding='utf-8') as f:
        host = json.load(f)['host']
    small, full = host_sets(disc, t, host)
    e = chpset.entries(full)[0]
    if len(order) != len(chpset.offsets(full, e['ft'])):
        raise SystemExit(f'{sf}: set.json lists {len(order)} frames, the host set has {len(chpset.offsets(full, e["ft"]))}')
    px = []
    for nm in order:
        w, h, p = chpenc.png_pixels(os.path.join(sf, nm if nm.lower().endswith('.png') else nm + '.png'))
        if (w, h) != (e['w'], e['h']): raise SystemExit(f'{sf}/{nm}: {w} x {h}, the host set\'s frames are {e["w"]} x {e["h"]}')
        px.append(p)
    es = chpset.entries(small)[0]
    if (es['w'], es['h']) == (e['w'], e['h']): smap = small_map(small, full)
    else:
        small, smap, where = cut_small(disc, t, kind, full, slot, tier)
        if notes is not None:
            notes.append(f'{kind} tier {tier}: the host\'s small set is {es["w"]} x {es["h"]}, its full set '
                         f'{e["w"]} x {e["h"]}: small set cut on {where}')
    out = []
    for st, frs, tf in zip((small, full), ([px[j] for j in smap], px), tier_filters(disc, t, kind, tier, slot)):
        new = bytearray(chpenc.rebuild(st, frs))
        for en in chpset.entries(bytes(new)): struct.pack_into('>H', new, en['at'], slot); new[en['at'] + 0x0A] = tf
        out.append(bytes(new))
    return tuple(out)


def pack_kinds(folder, meta, t):
    """the sprite table kinds (P, F, W) the pack can fill at every tier: a set with set.json at the stage whose
    art each tier uses"""
    out = set()
    for kind, key in SET_OF_KIND.items():
        ok = True
        for tier in range(t.tiers):
            stage = charspec.stage_art(meta, TIERS[tier])
            sf = set_folder(folder, stage, key) if stage else None
            if not sf or importer.set_order(sf, importer.frames_in(sf))[1] is None: ok = False; break
        if ok: out.add(kind)
    return out


def put_sprites(disc, t, mod, slot, folder, meta, files=None, key=PACK, sheets=True):
    """the pack's map sprites in the slot's sprite files (files {kind: name}; default the slot's own) with every
    sprite row of the slot pointed at them, then on every room, cutscene and battle sheet that shows the slot
    (cast.sheet_sets, the newcomer under key; sheets=False leaves that to the caller, who gets the new sets:
    -> (report lines, {(key, kind, tier, variant): (file, set bytes)})); a tier or kind the pack has no set for keeps the slot's own,
    except a leader's walking row (W), which without a 6-direction set gets the pack's field row (as
    cast.move_sprites gives a newcomer who never led) and with one needs a file of its own in files"""
    import cast
    new_sets, done, field_row, notes = {}, [], None, []
    for kind in sorted(t.sprite, key='PFW'.index):
        tabs = t.sprite[kind]
        name, fmt, rows = tabs[0]
        if slot not in rows: continue
        if fmt != 28: raise SystemExit(f'{t.tag}: {fmt}-byte sprite rows (S3 and the PD only so far)')
        built = {}
        if kind != 'W' or not files or files.get('W'):
            built = {tier: build_sets(disc, t, folder, meta, kind, tier, slot, notes) for tier in range(t.tiers)}
        if kind == 'W' and not any(built.values()) and field_row:
            for tab, f2, rows2 in tabs:
                if slot in rows2: mod.put(tab, rows2[slot] + 2, field_row)
            done.append('W (the field row)'); continue
        if not any(built.values()): continue
        old = t.row_sets(name, fmt, rows[slot])
        fname = (files or {}).get(kind) or old[0][0]
        data, row = bytearray(), []
        for k, (f, o, size) in enumerate(old):
            st = built[k // 2][k % 2] if built.get(k // 2) else disc.read(f)[o:o + size]
            if not st: row += [0, 0]; continue
            row += [len(data) // 0x800, len(st) // 16]
            data += st + bytes(-len(st) % 0x800)
            if built.get(k // 2): new_sets[(key, kind, k // 2, k % 2)] = (fname, st)
        mod.whole[fname] = bytes(data)
        packed = struct.pack('>H12H', file_id(disc, fname), *row)
        if kind == 'F': field_row = packed
        for tab, f2, rows2 in tabs:
            if slot in rows2: mod.put(tab, rows2[slot] + 2, packed)
        done.append(f'{kind} ({fname}: tiers {[k for k, v in built.items() if v]})')
    if new_sets and sheets:
        cast.sheet_sets(disc, t, {slot: key}, mod, new_sets=new_sets)
    mod.rep.append(f'sprites: slot {slot} <- {os.path.basename(folder)}: ' + '; '.join(done))
    mod.rep += [f'sprites: {x}' for x in notes]
    return done, new_sets


def main():
    ap = argparse.ArgumentParser(description='a pack\'s art in a slot (an art test: stats, class and name stay)')
    ap.add_argument('image'); ap.add_argument('pack'); ap.add_argument('slot', type=lambda s: int(s, 0)); ap.add_argument('out')
    ap.add_argument('--no-models', action='store_true'); ap.add_argument('--no-sprites', action='store_true')
    a = ap.parse_args()
    from s3_swap import Disc, Mod
    import cast, randomize
    m = importer.load(os.path.join(a.pack, 'character.json'))
    disc = Disc(randomize.track1(a.image))
    t = cast.Tables(disc)
    mod = Mod(disc)
    if not a.no_models:
        name, stride, mask, subs = put_models(disc, t, mod, a.slot, a.pack, m['meta'])
        for b, d, p in subs:
            print(f'  bit {b:2} ({TIERS[b // 4]} weapon slot {b % 4}): {os.path.relpath(p, a.pack)} {len(d):#x}')
        print(f'{name}: {len(subs)} sub-models, stride {stride:#x}, mask {mask:#05x}')
    if not a.no_sprites:
        print('sprites:', '; '.join(put_sprites(disc, t, mod, a.slot, a.pack, m['meta'])[0]) or 'none')
    for line in mod.rep: print(' ', line)
    files = randomize.write_image(a.image, mod, a.out)
    print('written', a.out, '(changed:', ', '.join(files) + ')')


if __name__ == '__main__':
    main()
