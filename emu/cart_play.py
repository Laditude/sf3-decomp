"""Real play over the owner's Scenario 3 saves on an all-in-one Definitive image (cart1, 6 Dec 2026), for emu/cart_watch.py (the
cartridge's readers and writers) and emu/cart_code_test.py (the code block's test log). One Beetle session, the internal backup RAM
holding one of the owner's real files at a time (Work/incoming/saves_2026-11-02/ExternalBackupRAM-Sc3-Ch1.bin: an S3 file is 421
of the internal memory's 510 blocks, so one at a time; putting the file in the memory is this script's only aid):

 1. power-on, nothing pressed for --idle frames (the logos and the opening film), then the title, Start, Gabriel's room, Load,
    the file (emu/usave_real.py boot_continue / after_load): SFORCE33_02, scene 44 (the church, at the priest);
 2. save: the priest's lines, talk (R), Save, confirms until the file in the memory changes; a power cycle (retro_reset, the
    memory kept), Load again: the saved file, the same scene;
 3. the memory swapped to SFORCE33_14 (scene 53, the HQ), a power cycle, Load; walked about (the directions held in turn) and the
    field menu opened and closed;
 4. the memory swapped to SFORCE33_03 (scene 5, battle 82), a power cycle, Load: the battle resumes; SYNTHETIC aid: every 30
    frames each force member on the field gets the AI flag (record +0x96, as emu/xsp_bank_watch.py), confirm tapped every 20
    frames, so both sides act (moves, attacks, combat scenes) for --battle frames. A combat is counted when the command script
    X013 writes for X014 (0x060C8000) changes.

    python -I emu/cart_play.py IMAGE.cue OUT [--idle 2400] [--battle 15000] [--skip save,hq]

Writes OUT/report.txt, screenshots (OUT/p_*.png) and OUT/end.state (the last frame). Exit 0 when every step reached its scene (and the save changed the file)."""
import os, sys, struct, argparse, hashlib, ctypes as C
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'tools'))
from paths import WORK
import save_unified as U
import options_play as O
import save_stages_play as P
import usave_real as US
import npc_visit

SAVES = 'incoming/saves_2026-11-02/ExternalBackupRAM-Sc3-Ch1.bin'
CHURCH, HQ, BATTLE = 'SFORCE33_02', 'SFORCE33_14', 'SFORCE33_03'
CHARS, SCRIPT = 0x06033BE0, 0x060C8000
MONS = 0x0602BAA0 + 0xB0 * 0x80                # monster 0x80's record (emu/autobattle.py): 0x80..0xBB


def owner_file(name):
    return [x for x in U.bram_files(open(os.path.join(WORK, SAVES), 'rb').read()) if x['name'] == name][0]


def memory(f):
    return P.bram_image([(f['name'].encode(), f['comment'], f['date'], f['data'])])


def scene_of(f):
    return struct.unpack_from('>h', f['data'], 12 + 0x10)[0]


def put_memory(r, raw):
    L = r.h.lib; L.retro_get_memory_data.restype = C.c_void_p
    C.memmove(L.retro_get_memory_data(0), raw, 0x8000)


def settle(r, limit=3000, idle=40):
    n = 0
    for k in range(limit):
        st = npc_visit.text_state(r.h)
        r.run(1, ('B',) if st and k % 10 < 3 else ())          # (taps: a held button turns no page)
        n = 0 if st else n + 1
        if n >= idle: return k
    return None


def load(r, a, tag, f):
    fr, rows = US.boot_continue(r, a, tag, 3)
    O.check(fr is not None, f'{tag}: the Load list reached ({rows[:2]})')
    if fr is None: return None
    sc = US.after_load(r, tag, scene_of(f), a)
    O.check(sc == scene_of(f), f'{tag}: {f["name"]} loaded into its scene ({sc} vs {scene_of(f)})')
    return sc


def ai_force(h):
    for i in range(60):
        rec = CHARS + 0xB0 * i
        if h.read(rec, 1)[0] and h.read(rec + 0x99, 1)[0] and h.read(rec + 0x97, 1)[0] == 0:
            h.write(rec + 0x96, b'\x01')


def hp_scale(h, k):
    """SYNTHETIC aid (as emu/autobattle.py --hp-scale): the monsters' maximum and current HP times k (cap 999), once"""
    n = 0
    for i in range(0x3C):
        r = MONS + 0xB0 * i
        if h.read(r + 0x99, 1)[0] and h.read(r + 0x97, 1)[0] != 0:
            mx = min(999, struct.unpack('>H', h.read(r + 0x10, 2))[0] * k)
            h.write(r + 0x10, struct.pack('>H', mx)); h.write(r + 0x82, struct.pack('>H', mx)); n += 1
    return n


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('image'); ap.add_argument('out')
    ap.add_argument('--idle', type=int, default=2400)
    ap.add_argument('--battle', type=int, default=15000)
    ap.add_argument('--hp-scale', type=int, default=1, help="the monsters' HP times this at the battle's start (SYNTHETIC: the owner's save is near its end, so the battle ends after two combats and no turn ends follow)")
    ap.add_argument('--frames', type=int, default=30000, help='(boot_continue\'s limit)')
    ap.add_argument('--skip', default='')
    a = ap.parse_args()
    a.image, a.out = os.path.abspath(a.image), os.path.abspath(a.out)
    os.makedirs(a.out, exist_ok=True)
    skip = set(a.skip.split(','))
    church, hq, battle = owner_file(CHURCH), owner_file(HQ), owner_file(BATTLE)
    O.say(f'the owner\'s real saves ({SAVES}): {CHURCH} scene {scene_of(church)}, {HQ} scene {scene_of(hq)}, {BATTLE} scene '
          f'{scene_of(battle)} (battle {struct.unpack_from(">h", battle["data"], 12 + 0x18)[0]}); one at a time in the internal memory')
    r = O.Run(a.image, [], a.out, 'p', memory(church))
    # 1. power-on: the logos and the opening film, nothing pressed
    seen = {}
    for f in range(a.idle):
        r.run(1)
        w = r.where()
        k = w[1:] if w else None
        if k not in seen: seen[k] = f
        if f in (600, 1200, 1800): r.shot(f'boot_{f}')
    O.say(f'power-on, {a.idle} frames with nothing pressed: (scene, entry) first seen at frames {sorted(((v, k) for k, v in seen.items()), key=lambda t: t[0])}')
    if load(r, a, 'church', church) is None: return finish(a)
    # 2. save at the priest, then a power cycle and Load
    if 'save' not in skip:
        settle(r); r.run(500); r.shot('church')
        r.tap('R', 20); settle(r); r.shot('priest_menu')
        r.tap('DOWN', 20); r.tap('B', 10)
        before = r.bram_files()[1].get(CHURCH, {}).get('data')
        saved = None
        for t in range(12):
            settle(r, 600, 30); r.run(60)
            fs = r.bram_files()[1]
            saved = next((k for k, v in fs.items() if v['data'] != before), None)     # (the Definitive saves as SF3DEF3_01)
            if saved: break
            r.tap('B', 30)
        r.shot('saved' if saved else 'not_saved')
        fs = r.bram_files()[1]
        O.say('backup RAM after the save: ' + ', '.join(f'{k} ({v["size"]} bytes{", changed" if v["data"] != before else ""})' for k, v in sorted(fs.items())))
        O.check(bool(saved), f'the save wrote the game to the internal memory ({saved})')
        settle(r); r.run(300)
        r.h.lib.retro_reset(); r.frame = 0
        load(r, a, 'reload', dict(church, name=saved or CHURCH))     # (saved in the church: its scene, 44)
        r.run(600); r.shot('reloaded')
    # 3. the HQ
    if 'hq' not in skip:
        put_memory(r, memory(hq)); r.h.lib.retro_reset(); r.frame = 0
        if load(r, a, 'hq', hq) is not None:
            settle(r, 9000, 300); r.run(200)                   # (the file was saved before the HQ's conversation)
            for d in ('UP', 'LEFT', 'DOWN', 'RIGHT', 'UP', 'RIGHT'):
                r.run(90, (d,)); r.run(30)
            r.shot('hq_walked')
            r.tap('B', 60); r.shot('hq_menu'); r.tap('A', 60); settle(r); r.run(300)
    # 4. a battle
    if 'battle' not in skip:
        put_memory(r, memory(battle)); r.h.lib.retro_reset(); r.frame = 0
        if load(r, a, 'battle', battle) is not None:
            last, combats, shots = None, 0, 0
            if a.hp_scale > 1: O.say(f"battle: {hp_scale(r.h, a.hp_scale)} monsters' HP x{a.hp_scale} (SYNTHETIC aid)")
            for f in range(a.battle):
                if f % 30 == 0: ai_force(r.h)
                r.run(1, ('B',) if f % 20 in range(10, 13) else ())
                if f % 10 == 0:
                    hsh = hashlib.sha1(r.h.read(SCRIPT, 64)).hexdigest()
                    if last is not None and hsh != last and any(r.h.read(SCRIPT, 64)):
                        combats += 1
                        if shots < 3: r.run(150); r.shot(f'combat_{combats}'); shots += 1
                    last = hsh
                if f % 3000 == 0: O.say(f'battle frame {f}: where {r.where()}, combat scripts so far {combats}')
            r.shot('battle_end')
            O.say(f'battle: {a.battle} frames, {combats} new command scripts at {SCRIPT:#x} (combat scenes), where {r.where()}')
            O.check(combats > 0, 'combat scenes played in the battle')
    r.h.save_state(os.path.join(a.out, 'end.state'))          # (the cartridge's RAM: emu/beetle.py reads it from the state)
    return finish(a)


def finish(a):
    ok = bool(O.checks) and all(O.checks)
    O.say('PASS' if ok else 'FAIL')
    open(os.path.join(a.out, 'report.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(O.lines) + '\n')
    return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main())
