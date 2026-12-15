"""Real combat models over 512 polygons in play (OPT_COMBAT_POLYS_552; 15 Dec 2026, the owner's sheet answer WP1 A "A), if stable"):
weapon builds of the weapon pool (tools/randomizer/weaponmodel.py generate: a character's look on a rig with that rig's weapon) in
party slots of a test image of the S3 disc whose X014 is a COMBAT_POLYS_552 build, the opening battle reached by smoke_run.py's
route (tools/randomizer/weapontest.py battle_state) and played by the AI on both sides under emu/combat_polys_watch.py --layout 552.

    python -I emu/combat_polys_models.py COMBOS.json OUT_DIR --x014 X014.bin --slots 0,1,2,... [--first 0] [--cue S3.cue]
                                          [--scenes 40] [--frames 60000]

COMBOS.json: [{name, tier, cls, rig}] (the rig a weapon-rig key such as Kate:1:1); --first: the entry the slots start from (slot k
gets entry first + k). A slot's pack holds the build in every weapon slot (the unit shows it whatever it equips) and, as a pack
with one stage, at every tier (packart.pack_mask: a missing stage borrows the other's). The image is a test image only (not a
build): the packs' map sprites stay the slots' own. OUT_DIR/builds.json: each slot's build and its polygons; OUT_DIR/watch: the
watch's result.txt (per scene the units, each side's polygons of all variants and the records numbered, the layout, VDP1 and
faults). The image is deleted at the end."""
import os, sys, json, shutil, argparse, subprocess
HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.normpath(os.path.join(HERE, '..'))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(REPO, 'tools', 'randomizer'))
PICK = {'sword': 11, 'polearm': 21, 'axe': 30, 'ranged': 70}     # the weapon type each class's rigs are built for (sweep.py)
WORK = os.environ.get('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('combos'); ap.add_argument('out')
    ap.add_argument('--x014', required=True); ap.add_argument('--slots', required=True)
    ap.add_argument('--first', type=int, default=0)
    ap.add_argument('--cue', default=os.path.join(REPO, '..', 'GS-9203_V1.001.cue'))
    ap.add_argument('--scenes', type=int, default=40); ap.add_argument('--frames', type=int, default=60000)
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    import weaponmodel, packart, randomize, cast, scenario, importer, weapontest
    from s3_swap import Disc, Mod
    combos = json.load(open(a.combos, encoding='utf-8'))
    slots = [int(x) for x in a.slots.split(',')]
    disc = Disc(randomize.track1(a.cue)); t = cast.Tables(disc); game = scenario.Game(disc); mod = Mod(disc)
    R = json.load(open(os.path.join(WORK, 'rigs', 'rigs.json'), encoding='utf-8'))
    builds = []
    for k, slot in enumerate(slots):
        if a.first + k >= len(combos): break
        c = combos[a.first + k]
        where = os.path.join(a.out, 'packs', f'slot{slot}')
        shutil.rmtree(where, ignore_errors=True)
        pack, reps = weaponmodel.make_pack(disc, t, game, R, c['name'], c['tier'], [{'type': PICK[c['cls']], 'rig': c['rig']}], where)
        meta_path = os.path.join(pack, 'character.json')
        doc = json.load(open(meta_path, encoding='utf-8'))
        st = weaponmodel.STAGE_OF[c['tier']]
        one = open(os.path.join(pack, st, 'model1', 'model.x8'), 'rb').read()
        for w in (2, 3, 4):                   # the build in every weapon slot
            os.makedirs(os.path.join(pack, st, f'model{w}'), exist_ok=True)
            open(os.path.join(pack, st, f'model{w}', 'model.x8'), 'wb').write(one)
        doc['meta']['weapons'] = doc['meta']['weapons'] * 4
        json.dump(doc, open(meta_path, 'w', encoding='utf-8'), indent=2)
        m = importer.load(meta_path)
        packart.put_models(disc, t, mod, slot, pack, m['meta'])
        b = dict(slot=slot, **{k_: c[k_] for k_ in ('name', 'tier', 'cls', 'rig')}, polygons=reps[0].get('polygons'),
                 problems=reps[0].get('problems'), bytes=len(one))
        builds.append(b); print(json.dumps(b), flush=True)
    x014 = bytearray(open(a.x014, 'rb').read())
    orig = disc.read('X014.BIN')
    assert len(x014) == len(orig), 'the X014 build is not the size of the disc\'s'
    # (15 Dec 2026) the model rows put_models wrote in X014.BIN (0x12A00 on, 12 B a slot: file, stride, mask) go into the build: a whole
    # file drops its puts (s3_swap.Mod.write, randomize.write_image), and the build's own rows sent the game to the packs' files at the
    # old strides (job cp552_m1: a junk header, model id 0xFBC2, the texture table read of 0x4AC0000 bytes never ended)
    put = mod.new.get('X014.BIN')
    if put is not None:
        diff = [k for k in range(len(orig)) if put[k] != orig[k]]
        assert all(x014[k] == orig[k] for k in diff), 'the build differs from the disc where the pack rows go'
        for k in diff: x014[k] = put[k]
        print(f'X014.BIN: {len(diff)} bytes of the pack rows put into the build', flush=True)
    mod.whole['X014.BIN'] = bytes(x014)
    json.dump(builds, open(os.path.join(a.out, 'builds.json'), 'w', encoding='utf-8'), indent=1)
    img = os.path.join(a.out, 'img')
    randomize.write_image(a.cue, mod, img)
    print('image written; the route to the opening battle', flush=True)
    st = weapontest.battle_state(img + '.cue', a.out)
    print(f'state {st}; the battle under the watch', flush=True)
    rc = subprocess.call([sys.executable, '-I', os.path.join(HERE, 'combat_polys_watch.py'), img + '.cue', st,
                          os.path.join(a.out, 'watch'), '--layout', '552', '--scenes', str(a.scenes), '--frames', str(a.frames)])
    for f in os.listdir(a.out):              # the image is large: the results stay
        if f.startswith('img'): os.remove(os.path.join(a.out, f))
    return rc


if __name__ == '__main__':
    sys.exit(main())
