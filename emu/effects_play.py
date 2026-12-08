"""Real play with EFFECT.BIN built from C (dcp1, 8 Dec 2026; the effects-from-c item, tools/decomp/effects_all.py): one of the
owner's real Scenario 3 files loaded on an image, its battle played on (the AI flag on every force member, as cart_play.py: a
SYNTHETIC aid so both sides act), and every effect block the game loads into 0x06048D00 is named. A combat scene is counted when
the command script X013 writes for X014 (0x060C8000) changes, as cart_play.py does. Exit 0 when the file loaded into its battle,
combat scenes played, and the battle's frames ran without the game stopping (the scene number and the frame counter are logged).

    python -I emu/effects_play.py IMAGE.cue OUT --bram EXTERNAL.bin --file SFORCE33_05 [--battle 15000] [--hp-scale 1]

Blocks are named by the first 0x200 bytes of the code the game loads (stubs, "EFC-ERR", the library's first functions: their
literals name each block's own variables), compared with the same bytes of every slot of the image's own EFFECT.BIN (read from the image's first track): the area's other contents (other code or data between effects) are counted, not an error."""
import os, sys, struct, argparse, hashlib
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'tools'))
for _d in ('disc', 'text'): sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'tools', _d))
import cart_play as C
import options_play as O

BASE, SLOT, SIG = 0x06048D00, 0x8000, 0x200


def image_effect_bins(cue):
    """every EFFECT.BIN's bytes in the image's first track (the all-in-one may carry one a scenario)"""
    import iso, build_disc
    d = iso.Iso(build_disc.parse_cue(cue)[0]['file'])
    try:
        return [d.read(f['lba'], f['size']) for f in d.walk() if f['name'] == 'EFFECT.BIN']
    finally:
        d.f.close()


def slot_table(datas):
    """{sha1 of a slot's first SIG bytes: [slot, ...]} of the EFFECT.BIN files DATAS"""
    t = {}
    for d in datas:
        for s in range(len(d) // SLOT):
            k = hashlib.sha1(d[s * SLOT:s * SLOT + SIG]).hexdigest()
            if s not in t.setdefault(k, []): t[k].append(s)
    return t


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('image'); ap.add_argument('out')
    ap.add_argument('--bram', required=True); ap.add_argument('--file', required=True)
    ap.add_argument('--battle', type=int, default=15000)
    ap.add_argument('--hp-scale', type=int, default=1)
    a = ap.parse_args()
    a.image, a.out = os.path.abspath(a.image), os.path.abspath(a.out)
    os.makedirs(a.out, exist_ok=True)
    import save_unified as U
    f = [x for x in U.bram_files(open(a.bram, 'rb').read()) if x['name'] == a.file][0]
    table = slot_table(image_effect_bins(a.image))
    sc = C.scene_of(f)
    O.say(f'owner file {a.file} from {a.bram}: scene {sc}, battle {struct.unpack_from(">h", f["data"], 12 + 0x18)[0]}')
    r = O.Run(a.image, [], a.out, 'p', C.memory(f))
    for k in range(2400): r.run(1)                                  # power-on: logos and film, nothing pressed
    a.idle, a.frames = 2400, 30000
    ok = C.load(r, a, 'play', f) is not None
    if not ok: print('FAIL: the file did not load'); sys.exit(1)
    if a.hp_scale > 1: O.say(f"{C.hp_scale(r.h, a.hp_scale)} monsters' HP x{a.hp_scale} (SYNTHETIC aid)")
    last, combats, seen, cur, shots, other = None, 0, [], None, 0, 0
    for fr in range(a.battle):
        if fr % 30 == 0: C.ai_force(r.h)
        r.run(1, ('B',) if fr % 20 in range(10, 13) else ())
        if fr % 5 == 0:
            blk = r.h.read(BASE, SIG)
            if any(blk):
                k = hashlib.sha1(blk).hexdigest()
                if k != cur:
                    cur = k
                    s = table.get(k)
                    if s: seen.append((fr, 'E%02d' % s[0] if len(s) == 1 else 'E?' + '/'.join('%02d' % x for x in s)))
                    else: other += 1                              # (other code or data in the effect area: field, the 3D engine, a load part-way)
        if fr % 10 == 0:
            hsh = hashlib.sha1(r.h.read(C.SCRIPT, 64)).hexdigest()
            if last is not None and hsh != last and any(r.h.read(C.SCRIPT, 64)):
                combats += 1
                if shots < 3: r.run(150); r.shot(f'combat_{combats}'); shots += 1
            last = hsh
        if fr % 3000 == 0: O.say(f'battle frame {fr}: where {r.where()}, combat scripts {combats}, effect blocks so far {[b for _, b in seen]}')
    r.shot('battle_end')
    end_where = r.where()
    blocks = sorted({b for _, b in seen})
    O.say(f'battle {a.battle} frames: {combats} combat scripts, where {end_where}; effect blocks loaded: {len(seen)} loads, '
          f'{len(blocks)} distinct: {" ".join(blocks)}; sequence {seen}')
    O.say(f"{other} sampled changes of the effect area matched no slot of the image's EFFECT.BIN (other code or data there between effects, or a load part-way)")
    O.check(combats > 0, 'combat scenes played in the battle')
    O.check(bool(seen), "at least one effect block of the image's EFFECT.BIN was loaded")
    r.h.save_state(os.path.join(a.out, 'end.state'))
    print(f'RESULT {a.file}: combats {combats}, effect blocks {len(blocks)} ({" ".join(blocks)}), other area contents {other}, where {end_where}')
    return 0 if combats > 0 and seen else 1


if __name__ == '__main__':
    sys.exit(main())
