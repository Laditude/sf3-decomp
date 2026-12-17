"""A pack's attack filmed in Beetle: the pack in a party slot of a test image (packart), the opening battle reached by
the route smoke_run.py takes, a daytime combat stage put in for the opening battle's combats, then the battle played
by the AI until the slot's unit attacks; that scene captured as frames and an animated GIF. A test image only: the
stage change and the MP held at 0 (so the AI attacks rather than casts) are not part of any build.

    python weapontest.py PACK OUT_DIR [--slot 7] [--model N] [--special] [--every 2] [--skip 0] [--ranged ITEM]

--model N: the pack's weapon slot N filmed (put in every weapon slot of a copy, so whatever the unit equips shows it); --special:
keep the unit's MP (it may cast or use a special instead); --skip: pass over the unit's first attacks (a wide camera);
--ranged ITEM (16 Dec 2026, Unoma's thrown anchor): Attack at range filmed: once the battle state is loaded, the unit wears
ITEM (record +0x2C), the item's row in RAM (X002 0x0602D54C + 24 x id) gets its farthest range as its nearest too, so
every attack comes from 2 or more squares (distance > 1: animation 0x60, docs/SPECIALS.md section 2), and the unit's specials
are cleared (record +0x38..+0x43, +0xAE: a special plays 0x80/0x90/0xA0/0xF0 instead). RAM only, a test image only.
-> OUT_DIR/attack.gif, OUT_DIR/frames/, OUT_DIR/result.json. Needs the S3 disc image (GS-9203) and Beetle (emu/)."""
import os, sys, json, struct, shutil, argparse, zlib
HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.normpath(os.path.join(HERE, '..', '..'))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(REPO, 'emu'))
CUE = os.path.join(REPO, '..', 'GS-9203_V1.001.cue')
SCENERY = 0x11EDC                 # X014's combat scenery table in the file (RAM 0x06099EDC): {map, stage, backdrop, ...}
DAY_STAGE, DAY_BACKDROP = 664, 8  # X2ST008 (grass and walls) and BTLENKEI entry 8 (blue sky, trees)
GS, X013, ATTACKER, TARGET = 0x0602A054, 0x06080000, 0x06087E84, 0x06087E98
BATTLE_FRAME = 25300              # the opening battle, its units placed (smoke_run.py's route)
ITEM_ROWS = 0x0602D54C            # X002's item rows (24 bytes; +2 type, +5 range: high nibble farthest, low nearest)


def image(pack, out, slot=7, model=None, cue=CUE):
    """the test image: the pack in the slot, the opening battle's scenery daytime -> its .cue"""
    import packart, importer, cast, randomize
    from s3_swap import Disc, Mod
    img = os.path.join(out, 'img')
    src = pack
    if model:
        # the chosen weapon's model in every weapon slot: the unit holds whatever its own character equips, which
        # needn't be weapon slot 1 (Julian's sword picked Medion's 4th model, his own sword, 14 Nov)
        src = os.path.join(out, 'pack'); shutil.rmtree(src, ignore_errors=True); shutil.copytree(pack, src)
        for st in os.listdir(src):
            chosen = os.path.join(src, st, f'model{model}', 'model.x8')
            if not os.path.isfile(chosen): continue
            data = open(chosen, 'rb').read()
            for k in range(1, 5):
                p = os.path.join(src, st, f'model{k}', 'model.x8')
                if os.path.isfile(p) and k != model: open(p, 'wb').write(data)
    m = importer.load(os.path.join(src, 'character.json'))
    disc = Disc(randomize.track1(cue)); t = cast.Tables(disc); mod = Mod(disc)
    packart.put_models(disc, t, mod, slot, src, m['meta'])
    packart.put_sprites(disc, t, mod, slot, src, m['meta'])
    for k in (0, 1):                          # MUHASI (the fallback for unlisted maps) and map 228: the opening battle
        mod.put('X014.BIN', SCENERY + 16 * k + 4, struct.pack('>IH', DAY_STAGE, DAY_BACKDROP))
    randomize.write_image(cue, mod, img)
    return img + '.cue'


def battle_state(cue, out, frame=BATTLE_FRAME):
    """smoke_run.py's S3 route (the same inputs frame for frame) to the opening battle -> the state's path"""
    from libretro_host import Host
    RECORDS = 0x06033BE0
    path = os.path.join(out, f'battle_{frame}.state')
    if os.path.exists(path): return path
    bram = os.path.join(out, 'bram_route'); os.makedirs(bram, exist_ok=True)
    for n in os.listdir(bram): os.remove(os.path.join(bram, n))
    h = Host(saves=bram); h.load_game(cue)
    last = None
    for f in range(frame):
        if f < 8000 and (last is None or last[0] in (0, 2, 3, 4)):
            h.buttons = ({3} if f % 200 in range(50, 56) else {0} if f % 200 in range(150, 156) else set()) if f > 900 else set()
        else:
            h.buttons = {0} if f % 40 in range(20, 24) else {3} if f % 240 in range(120, 124) else set()
        if f % 30 == 0 and last and last[0] == 4:                     # S3's first battle is scene 4
            for c in range(60):
                r = RECORDS + 0xB0 * c
                if h.read(r + 0x99, 1)[0] and h.read(r + 0x97, 1)[0] == 0 and h.r16(r + 0x82): h.write(r + 0x96, b'\x01')
        h.run(1)
        g = h.r32(GS)
        last = (h.r16(g + 0x10), h.r16(g + 0x12)) if 0x06000000 <= g < 0x06100000 else None
    h.save_state(path); h.close()
    return path


def film(cue, state, out, slot=7, every=2, skip=0, frames=20000, keep_mp=False, scale=2, ranged=None):
    """the battle played until the slot's unit attacks (after skip of its attacks): its combat scene's frames and a
    GIF -> result {frames, gif, scenes: [(frame, attacker, target)]}; ranged: an item id (see --ranged)"""
    from libretro_host import Host
    from smoke_run import track1, RECORDS, BATTLE
    import s3_swap
    disc = s3_swap.Disc(track1(cue))
    tag = next(t for t, f in BATTLE.items() if f in disc.files)
    code = disc.read('X013.BIN')[:16]
    h = Host(saves=os.path.join(out, 'bram')); h.load_game(cue); h.load_state(state)
    shots = os.path.join(out, 'frames'); shutil.rmtree(shots, ignore_errors=True); os.makedirs(shots)
    rec = RECORDS[tag] + 0xB0 * slot
    setup = None
    if ranged is not None:
        row = ITEM_ROWS + 24 * ranged
        was = dict(weapon=h.r16(rec + 0x2C), range=h.read(row + 5, 1)[0], type=h.read(row + 2, 1)[0],
                   specials=h.read(rec + 0x38, 12).hex(), granted=h.read(rec + 0xAE, 1)[0])
        far = was['range'] >> 4
        if far < 2: raise ValueError(f'item {ranged:#x} reaches {far} square(s): no ranged attack')
        h.write(rec + 0x2C, struct.pack('>H', ranged)); h.write(row + 5, bytes([far << 4 | far]))
        h.write(rec + 0x38, bytes(12)); h.write(rec + 0xAE, b'\x00')
        setup = dict(item=ranged, was=was, range=far << 4 | far)
    inside, taking, n, scenes = h.read(X013, 16) != code, False, 0, []
    for f in range(frames):
        h.buttons = {0} if f % 40 in range(20, 24) else set()
        if not keep_mp: h.write(rec + 0x84, b'\x00')
        if f % 30 == 0:
            for c in range(60):
                r = RECORDS[tag] + 0xB0 * c
                if h.read(r + 0x99, 1)[0] and h.read(r + 0x97, 1)[0] == 0 and h.r16(r + 0x82): h.write(r + 0x96, b'\x01')
        h.run(1)
        now = h.read(X013, 16) != code
        if now and not inside:
            att, tgt = h.r32(ATTACKER), h.r32(TARGET)
            scenes.append((f, att, tgt))
            taking = att == slot and skip <= 0
            if att == slot: skip -= 1
        inside = now
        if inside and taking and f % every == 0:
            h.screenshot(os.path.join(shots, f'{n:05d}.png')); n += 1
        if not inside and taking and n: break
    h.close()
    res = dict(frames=n, scenes=scenes, gif=None, ranged=setup)
    if n:
        from PIL import Image
        ims = []
        for k in range(n):
            im = Image.open(os.path.join(shots, f'{k:05d}.png')).convert('RGB')
            ims.append(im.resize((im.width * scale, im.height * scale), Image.NEAREST).quantize(colors=255, method=Image.Quantize.MEDIANCUT))
        gif = os.path.join(out, 'attack.gif')
        ims[0].save(gif, save_all=True, append_images=ims[1:], duration=round(1000 * every / 60), loop=0)
        res['gif'] = gif
    return res


def run(pack, out, slot=7, model=None, every=2, skip=0, keep_mp=False, cue=CUE, log=print, ranged=None):
    os.makedirs(out, exist_ok=True)
    log('building the test image'); img = image(pack, out, slot, model, cue)
    log('playing to the opening battle'); st = battle_state(img, out)
    log('filming the attack'); res = film(img, st, out, slot, every, skip, keep_mp=keep_mp, ranged=ranged)
    for f in os.listdir(out):                 # the image is large: only the frames and the GIF stay
        if f.startswith('img'): os.remove(os.path.join(out, f))
    json.dump(res, open(os.path.join(out, 'result.json'), 'w'), indent=1)
    return res


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('pack'); ap.add_argument('out'); ap.add_argument('--slot', type=int, default=7)
    ap.add_argument('--model', type=int); ap.add_argument('--every', type=int, default=2)
    ap.add_argument('--skip', type=int, default=0); ap.add_argument('--special', action='store_true')
    ap.add_argument('--cue', default=CUE); ap.add_argument('--ranged', type=lambda v: int(v, 0))
    a = ap.parse_args()
    print(json.dumps(run(a.pack, a.out, a.slot, a.model, a.every, a.skip, a.special, a.cue, ranged=a.ranged)))


if __name__ == '__main__':
    main()
