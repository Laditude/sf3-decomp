"""set.json for a pack's sprite set whose frames carry pose names ('<pose> <n>_<direction>.png', the names of
Synival's sprite definitions, which the packs use): the host set's frame order, found by matching the host's own
animation scripts (read from the disc) with the named animations of the host's definition.

    python -I setjson.py IMAGE.cue SET_FOLDER CHARACTER TIER SET [--sprites DIR] [--write]
    python -I setjson.py IMAGE.cue PACKS_DIR --batch REPORT.csv [--write]
        every pack's sprite folders without a set.json, each on a host that fits (batch())

SET is battle, field or leader (packart.HOST_KIND). A definition is `<Name> (<U|P1|P2>).SF3Sprite` in Synival's
sf3tools (SF3Lib/Resources/Sprites, read as data): per direction count, animations as named frames and durations.
A host script {pose x directions, ticks} up to its command matches an animation with the same durations whose frames
the folder has; the poses take the names of one consistent match of all scripts. The frames then run pose after
pose, each pose a frame per direction (SSE, ESE, ENE, NNE, then S and N in 6-direction sets: docs/ENGINE_NOTES.md
"Map sprite frame order").
"""
import os, sys, json, struct, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(HERE, '..', 'port'))

SPRITES = r'P:\Projects\Modding - SF3 Project\Synival\sf3tools\SF3Lib\Resources\Sprites'
DIRS = {6: ['SSE', 'ESE', 'ENE', 'NNE', 'S', 'N'], 4: ['SSE', 'ESE', 'ENE', 'NNE']}
STAGE = ('U', 'P1', 'P2')


def scripts(s):
    """(directions, frame count, [[(pose, ticks)] per script]) of a one-entry set"""
    import chpset
    e = chpset.entries(s)[0]
    nd = s[e['at'] + 6]
    out = []
    for o in chpset.offsets(s, e['at_']):
        seq = []
        while True:
            f, tm = struct.unpack_from('>HH', s, o); o += 4
            if f >= 0xF0: break
            seq.append((f // nd, tm))
        out.append(seq)
    return nd, len(chpset.offsets(s, e['ft'])), out


def animations(path, nd):
    """[(name, [(frame name, ticks)])] of a definition's animations for nd directions (per-direction frames left out)"""
    with open(path, encoding='utf-8-sig') as f:
        d = json.load(f)
    out = []
    for sheet in d['Spritesheets'].values():
        for name, steps in sheet.get('AnimationByDirections', {}).get(str(nd), {}).items():
            fr = [(x['Frame'], x['Duration']) for x in steps if 'Frame' in x]
            if fr and all(isinstance(f, str) for f, _ in fr): out.append((name, fr))
    return out


def order(nd, nframes, host_scripts, anims, have):
    """the frame names in the host's order, or raise ValueError"""
    cands = []
    for seq in host_scripts:
        c = [(n, fr) for n, fr in anims if len(fr) == len(seq) and [t for _, t in fr] == [t for _, t in seq]
             and all(f in have for f, _ in fr)]
        cands.append(c)

    def solve(i, pose_name):
        if i == len(host_scripts): return pose_name
        for n, fr in cands[i]:
            m = dict(pose_name); ok = True
            for (pose, _), (f, _) in zip(host_scripts[i], fr):
                if m.get(pose, f) != f or (f in m.values() and m.get(pose) != f): ok = False; break
                m[pose] = f
            if ok:
                r = solve(i + 1, m)
                if r: return r
        return None

    names = solve(0, {})
    if names is None:
        raise ValueError('no consistent match of the host scripts with the definition\'s animations: ' +
                         '; '.join(f'script {i} {seq}: {len(c)} candidate(s)' for i, (seq, c) in enumerate(zip(host_scripts, cands))))
    npose = nframes // nd
    missing = [p for p in range(npose) if p not in names]
    if missing: raise ValueError(f'poses {missing} play in no script, so they have no name')
    return [f'{names[p]}_{d}' for p in range(npose) for d in DIRS[nd]]


def png_size(path):
    """(width, height) from a PNG's IHDR"""
    with open(path, 'rb') as f:
        head = f.read(24)
    if head[:8] != b'\x89PNG\r\n\x1a\n' or head[12:16] != b'IHDR': raise ValueError(f'{path}: not a PNG')
    return struct.unpack('>II', head[16:24])


def noted_hosts(notes, names):
    """{stage: (character, tier)} a pack's notes name ("U on Robby tier 1; P on Masqurin tier 2": P is P1)"""
    import re
    out = {}
    for st, who, k in re.findall(r'\b(U|P1|P2|P)\b on ([A-Z][\w\']*(?: [A-Z][\w\']*)?) tier (\d)', notes):
        if who in names: out[{'P': 'P1'}.get(st, st)] = (names[who], int(k))
    return out


def noted_monsters(notes):
    """{stage: (monster, name)} a pack's notes name ("U on Dwarf (monster 20); P on Dwarf (monster 20)": P is P1)"""
    import re
    return {{'P': 'P1'}.get(st, st): (int(m), who.strip())
            for st, who, m in re.findall(r'\b(U|P1|P2|P)(?:-\w+)? on ([A-Z][\w\' ]*?) \(monster (\d+)\)', notes)}


def monster_host(disc, t, m, name, sprites):
    """(directions, frames, scripts, animations, (w, h)) of monster m's HUD figure named by `name`'s definition, or None"""
    import packart, chpset
    path = os.path.join(sprites, f'{name}.SF3Sprite')
    if not os.path.isfile(path) or t.tag != 'S3': return None
    import re
    small, full = packart.monster_sets(disc, m)
    e = chpset.entries(full)[0]
    nd, nframes, sc = scripts(full)
    # the packs name a monster definition's 'Idle n' frames 'Idle (Battle) n' in battle folders (their README)
    ren = lambda f: re.sub(r'^Idle (\d+)$', r'Idle (Battle) \1', f)
    anims = [(n, [(ren(f), d) for f, d in fr]) for n, fr in animations(path, nd)]
    return nd, nframes, sc, anims, (e['w'], e['h'])


def batch(disc, t, packs, write=False, sprites=SPRITES):
    """set.json for every sprite folder of the packs in PACKS (<pack>/<stage>/sprites/<battle|field>) that has none,
    on a party host whose scripts the folder's pose names fit (order()) with no frame left over and whose frames
    are the folder's size: the host the pack's notes name for that stage when it fits, else one of the stage's
    tier, else any (hosts of one script shape give the same order). -> [(pack, stage, set, host or '', note)]"""
    import cast, packart, scenario, chpset
    game = scenario.Game(disc)
    names = {game.text(t.c['name_base'] + c): c for c in t.cast()}
    hosts = {}
    for c in t.cast():
        name = game.text(t.c['name_base'] + c)
        for k in sorted({cast.tier_of(r[1]) for r in t.stats(c)}):
            path = os.path.join(sprites, f'{name} ({STAGE[k]}).SF3Sprite')
            if not os.path.isfile(path): continue
            for kind in ('battle', 'field'):
                small, full = packart.host_sets(disc, t, {'disc': t.tag, 'kind': 'party', 'character': c, 'tier': k, 'set': kind})
                e = chpset.entries(full)[0]
                nd, nframes, sc = scripts(full)
                hosts[(c, k, kind)] = (nd, nframes, sc, animations(path, nd), (e['w'], e['h']))
    out = []
    for d in sorted(os.listdir(packs), key=str.lower):
        p = os.path.join(packs, d, 'character.json')
        if not os.path.isfile(p): continue
        with open(p, encoding='utf-8') as f: meta = json.load(f)['meta']
        noted = noted_hosts(meta.get('notes', ''), names)
        for stage in meta.get('stages', []):
            for kind in ('battle', 'field'):
                folder = os.path.join(packs, d, stage, 'sprites', kind)
                if not os.path.isdir(folder): continue
                if os.path.isfile(os.path.join(folder, 'set.json')):
                    out.append((d, stage, kind, '', 'has a set.json')); continue
                pngs = [f for f in os.listdir(folder) if f.lower().endswith('.png')]
                stems = {f[:-4] for f in pngs}
                size = {png_size(os.path.join(folder, f)) for f in pngs}
                have = {f[:-4].rsplit('_', 1)[0] for f in pngs}
                fits = []
                for (c, k, kd), (nd, nframes, sc, anims, wh) in hosts.items():
                    if kd != kind or {wh} != size: continue
                    try:
                        frames = order(nd, nframes, sc, anims, have)
                    except ValueError:
                        continue
                    if set(frames) <= stems:     # (a pose a host plays twice lists its frames twice)
                        fits.append(((c, k) != noted.get(stage), len(stems - set(frames)), k != STAGE.index(stage), c, k, frames))
                mon = noted_monsters(meta.get('notes', '')).get(stage) if kind == 'battle' else None
                mh = monster_host(disc, t, mon[0], mon[1], sprites) if mon else None
                if mh and {mh[4]} == size:                   # the monster the notes name: its HUD figure
                    try:
                        frames = order(*mh[:4], have)
                        if set(frames) <= stems:
                            host = {'disc': t.tag, 'kind': 'monster', 'monster': mon[0]}
                            if write:
                                with open(os.path.join(folder, 'set.json'), 'w', encoding='utf-8') as f:
                                    json.dump({'host': host, 'frames': frames}, f, indent=1)
                            left = len(stems - set(frames))
                            out.append((d, stage, kind, f'{mon[1]} (monster {mon[0]})', 'the noted monster host'
                                        + (f'; {left} frames the host has no place for' if left else '')))
                            continue
                    except ValueError:
                        pass
                if not fits:
                    out.append((d, stage, kind, '', f'no party host fits: {len(pngs)} frames of {sorted(size)}, poses '
                                + ', '.join(sorted(have)))); continue
                _, left, _, c, k, frames = min(fits, key=lambda x: x[:5])
                host = {'disc': t.tag, 'kind': 'party', 'character': c, 'tier': k, 'set': kind}
                if write:
                    with open(os.path.join(folder, 'set.json'), 'w', encoding='utf-8') as f:
                        json.dump({'host': host, 'frames': frames}, f, indent=1)
                why = ('the noted host' if (c, k) == noted.get(stage) else
                       f'{len(fits)} hosts fit' + (f' (not the noted {noted[stage]})' if stage in noted else '')) + \
                    (f'; {left} frames the host has no place for' if left else '')
                out.append((d, stage, kind, f'{game.text(t.c["name_base"] + c)} {c}/{k}', why))
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('image'); ap.add_argument('folder'); ap.add_argument('character', type=int, nargs='?')
    ap.add_argument('tier', type=int, nargs='?'); ap.add_argument('set', choices=['battle', 'field', 'leader'], nargs='?')
    ap.add_argument('--sprites', default=SPRITES); ap.add_argument('--write', action='store_true')
    ap.add_argument('--batch', metavar='REPORT.csv', help='FOLDER is a packs folder: every sprite folder without a set.json')
    a = ap.parse_args()
    import cast, randomize, packart, scenario
    from s3_swap import Disc
    disc = Disc(randomize.track1(a.image))
    t = cast.Tables(disc)
    if a.batch:
        import csv
        rows = batch(disc, t, a.folder, a.write, a.sprites)
        with open(a.batch, 'w', encoding='utf-8-sig', newline='') as f:
            w = csv.writer(f); w.writerow(['pack', 'stage', 'set', 'host', 'note']); w.writerows(rows)
        done = sum(1 for r in rows if r[3])
        print(f'{done} of {len(rows)} sprite folders ' + ('given' if a.write else 'can have') + f' a set.json; report {a.batch}')
        return
    if a.set is None: ap.error('CHARACTER TIER SET, or --batch')
    host = {'disc': t.tag, 'kind': 'party', 'character': a.character, 'tier': a.tier, 'set': a.set}
    small, full = packart.host_sets(disc, t, host)
    nd, nframes, sc = scripts(full)
    name = scenario.Game(disc).text(t.c['name_base'] + a.character)
    path = os.path.join(a.sprites, f'{name} ({STAGE[a.tier]}).SF3Sprite')
    have = {f[:-4].rsplit('_', 1)[0] for f in os.listdir(a.folder) if f.lower().endswith('.png')}
    try:
        frames = order(nd, nframes, sc, animations(path, nd), have)
    except ValueError as e:
        raise SystemExit(f'{a.folder}: {e}')
    extra = sorted({f[:-4] for f in os.listdir(a.folder) if f.lower().endswith('.png')} - set(frames))
    print(f'{os.path.basename(path)}: {nd} directions, {nframes} frames' +
          (f'; the folder\'s frames the host has no place for: {extra}' if extra else ''))
    out = {'host': host, 'frames': frames}
    if a.write:
        with open(os.path.join(a.folder, 'set.json'), 'w', encoding='utf-8') as f: json.dump(out, f, indent=1)
        print('written', os.path.join(a.folder, 'set.json'))
    else:
        print(json.dumps(out))


if __name__ == '__main__':
    main()
