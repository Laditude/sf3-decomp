"""set.json for a pack's sprite set whose frames carry pose names ('<pose> <n>_<direction>.png', the names of
Synival's sprite definitions, which the packs use): the host set's frame order, found by matching the host's own
animation scripts (read from the disc) with the named animations of the host's definition.

    python -I setjson.py IMAGE.cue SET_FOLDER CHARACTER TIER SET [--sprites DIR] [--write]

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


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('image'); ap.add_argument('folder'); ap.add_argument('character', type=int)
    ap.add_argument('tier', type=int); ap.add_argument('set', choices=['battle', 'field', 'leader'])
    ap.add_argument('--sprites', default=SPRITES); ap.add_argument('--write', action='store_true')
    a = ap.parse_args()
    import cast, randomize, packart, scenario
    from s3_swap import Disc
    disc = Disc(randomize.track1(a.image))
    t = cast.Tables(disc)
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
