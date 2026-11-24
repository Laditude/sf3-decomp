"""O34 on the all-in-one Definitive built with SAVE_UNIFIED (tools/builder/build.py definitive --enable unified-save): a Scenario 1
new game picked on the Campaign select, in real play (no synthetic memory; the church is reached by a scene request, labelled).

    python -I emu/s1_allinone_save_play.py IMAGE.cue OUT [--scenario 1|2]

1. (default) power-on (empty internal memory), the title, Start, the Campaign select: Scenario N chosen, Gabriel's room, Begin (the
   new game): the game state's version word is logged on every change from the portal on. It reads S3's 0xF331 for about 100
   frames after the bank's first scene number is set (X002's new game ran S3's X033, and `bank_new_game` writes the bank's
   word after reading the bank's own X033 build from the disc), then the scenario's own (S1 0xF310, S2 0xF321); checked
   700 frames after the scene number changes. (O34: the options test sampled inside that window.)
With --save (NOT working on the all-in-one, kept for a driver that can play the opening: S1's scene 40 is a long cutscene, S2's
scene 47 a cutscene and scene 7 a battle, and a scene request in a cutscene is cleared without a scene change):
2. SYNTHETIC request: the scenario's Saraband church (S1 row 44, S2 row 54), the leader beside the priest, talk, Save, "make a
   record?" yes, New, System memory. Checked: X032's save buffer word (+8), mark "SF3D", the slot's name on the Saturn's memory
   (0x0602D38C) = SF3DEF<N>_01, the backup RAM's files out of the core.
3. a power cycle with that memory: the title, Start, the Campaign select (Scenario N again), Gabriel's room, Continue: X032's list
   (one Continue, FM_SCEN 4) holds SF3DEF<N>_01 with the scenario's word.
Writes OUT/report.txt and screenshots; exit 0 when every check passes."""
import os, sys, struct, argparse
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'tools'))
for _d in ('data', 'disc', 'text'): sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'tools', _d))
import options_play as O
import banks_s1test as T
import npc_visit
from campsel_nav import CampselNav

SYS, BUF_WORD = 0x0602D38C, 0x06097C54
RECS, FILES = 0x06099CE0, 0x0609F9F0
WORDS = {1: 0xF310, 2: 0xF321}
CHURCH = {1: (44, 30), 2: (54, 60)}


def drive_new_game(r, nav, a, word):
    """power-on to the first field scene of the scenario; returns the frame the field took a request"""
    from libretro_host import PAD
    seen = []
    last = None
    base = first = None
    for f in range(a.frames):
        w = r.where()
        b = ()
        if w and w[1] in (1, 4) and f % 120 in range(80, 84) and w[0] == O.S3_TABLE: b = ('START',)
        elif w and w[1] == 0 and f % 120 in range(60, 63): b = ('START',)
        elif f % 20 in range(10, 13): b = ('B',)
        from libretro_host import PAD
        r.h.buttons = nav.buttons(r.h, {PAD[x] for x in b}); r.h.run(1); r.frame += 1
        w = r.where(); v = struct.unpack('>I', r.gs(0, 4))[0] if w else None
        if (w and w[1:], v) != last:
            seen.append((f, w, v)); last = (w and w[1:], v)
            O.say(f'frame {f}: table {w[0]:08X} scene {w[1]} entry {w[2]} word {v:#x}' if w else f'frame {f}: no game state')
        if not a.save and w and w[0] != O.S3_TABLE and w[1] not in (0, 1, 2, 3, 4) and first is None:
            first = f
        if not a.save and first is not None and f == first + 700:
            return f, seen
        if a.save and w and w[0] != O.S3_TABLE and w[1] not in (0, 1, 2, 3, 4) and f % 200 == 0 and f > 3000 and v == word:
            # the player's control: the leader's map object moves when RIGHT is held (a cutscene's does not, and a scene
            # request in one is cleared without a scene change: the first version's base was in S2's opening cutscene)
            cand = r.h.state_bytes()
            lead = r.gs(0x100)[0]
            lo = r.h.r32(T.UNIT_OBJ + 4 * lead)
            if 0x06000000 <= lo < 0x06100000:
                p0 = r.h.read(lo + 12, 12)
                r.h.buttons = {PAD['RIGHT']}
                for _ in range(40): r.h.run(1); r.frame += 1
                r.h.buttons = set()
                moved = r.h.read(lo + 12, 12) != p0
            else:
                moved = False
            r.h.load_state(cand)
            if moved:
                open(os.path.join(a.out, 'base.state'), 'wb').write(cand)
                return f, seen
    return None, seen


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('image'); ap.add_argument('out')
    ap.add_argument('--scenario', type=int, default=1, choices=(1, 2))
    ap.add_argument('--frames', type=int, default=80000)
    ap.add_argument('--save', action='store_true', help='also try the church save and Continue (NOT working on the all-in-one: '
                    'the openings are cutscenes and a battle, scene requests are ignored in them; kept for a driver that plays them)')
    a = ap.parse_args()
    a.image, a.out = os.path.abspath(a.image), os.path.abspath(a.out)
    os.makedirs(a.out, exist_ok=True)
    N, word = a.scenario, WORDS[a.scenario]
    O.say(f'all-in-one, Scenario {N} new game from the Campaign select, expected word {word:#x}')
    r = O.Run(a.image, [], a.out, 'a')
    nav = CampselNav(N - 1)
    f, seen = drive_new_game(r, nav, a, word)
    O.check(nav.choice is not None, f'the Campaign select took Scenario {N} (choice byte {nav.choice})')
    portal = [s for s in seen if s[1] and s[1][0] != O.S3_TABLE]
    first = portal[0] if portal else None
    if first: O.say(f'first frame on the bank\'s table: frame {first[0]}, scene {first[1][1]}, word {first[2]:#x} (the new game\'s portal still running)')
    O.check(f is not None, f'the first scene of the scenario is reached and 700 frames pass (frame {f})')
    if f is None: return finish(a)
    O.check(struct.unpack('>I', r.gs(0, 4))[0] == word, f'after the first field scene the version word is {struct.unpack(">I", r.gs(0, 4))[0]:#x} (expected {word:#x})')
    r.shot('field')
    if not a.save: return finish(a)
    # 2. the church save (SYNTHETIC request)
    church, dx = CHURCH[N]
    r.run(2)
    T.request(r.h, church, 0); r.run(600)
    r.shot('church')
    O.say(f'SYNTHETIC request: the church (row {church}): {r.where()}')
    lead = r.gs(0x100)[0]
    h = r.h
    lo, po = h.r32(T.UNIT_OBJ + 4 * lead), h.r32(T.UNIT_OBJ + 4 * 0x3D)
    px, pz = (struct.unpack('>i', h.read(po + o, 4))[0] >> 16 for o in (12, 20))
    h.write(lo + 12, struct.pack('>i', (px + dx) << 16)); h.write(lo + 20, struct.pack('>i', pz << 16))
    h.write(lo + 8, struct.pack('>H', 0xC000)); h.write(lo + 104, struct.pack('>hh', px + dx, pz))
    def settle(limit=3000, idle=40):
        n = 0
        for k in range(limit):
            st = npc_visit.text_state(h)
            r.run(1, ('B',) if st else ())
            n = 0 if st else n + 1
            if n >= idle: return k
        return None
    r.run(30); r.tap('R', 20)
    settle(); r.shot('menu')
    r.tap('DOWN', 20); r.tap('B', 10)
    settle(); r.shot('records')
    for t in range(4):
        r.run(3, ('B',))
        if any(npc_visit.text_state(h) or r.run(1) for k in range(150)): break
    r.run(200); r.shot('saving')
    r.tap('B', 200); r.shot('saved')
    buf = h.r32(BUF_WORD)
    ok_buf = 0x06000000 <= buf < 0x06100000
    bw = h.r32(buf + 8) if ok_buf else None
    mark = h.read(buf + 0x494C, 4) if ok_buf else None
    slot = h.read(SYS, 13)
    name = slot[:11].split(bytes(1))[0]
    O.say(f'saved: buffer word {bw:#x}, mark {mark!r}, the slot {name!r}' if ok_buf else f'no buffer at {buf:08X}')
    O.check(bw == word and mark == b'SF3D', f'the save\'s version word is {word:#x} and it is a unified file')
    O.check(name == f'SF3DEF{N}_01'.encode(), f'the save is named SF3DEF{N}_01 (the slot says {name!r})')
    raw, fs = r.bram_files()
    O.say('backup RAM: ' + ', '.join(f'{k} ({v["size"]} bytes)' for k, v in sorted(fs.items())))
    O.check(f'SF3DEF{N}_01' in fs, f'the memory holds SF3DEF{N}_01')
    h.close()
    # 3. power cycle, Continue
    r2 = O.Run(a.image, [], a.out, 'b', raw)
    nav2 = CampselNav(N - 1)
    from libretro_host import PAD
    listed, menu = None, None
    for f in range(20000):
        w = r2.where()
        sc = (w[1], w[2]) if w else None
        b = set()
        if sc == (1, 2): b = {PAD['B']} if f % 120 in range(60, 63) else set()
        elif sc and sc[0] == 0: b = {PAD['START']} if f % 120 in range(60, 63) else set()
        elif sc == (1, 1):
            rr = f % 150
            b = {PAD['B']} if rr in range(100, 103) else set()
        r2.h.buttons = nav2.buttons(r2.h, b); r2.h.run(1)
        n = r2.h.read(FILES + 2, 1)[0]
        if sc == (1, 1) and r2.h.read(0x06090089, 1)[0] == 1 and n and listed is None:
            listed = f
            r2.run(90); r2.shot('continue_list')
            recs = [r2.h.read(RECS + 76 * i, 76) for i in range(4)]
            rows = [(rec[:11].split(bytes(1))[0], struct.unpack('>H', rec[74:76])[0]) for rec in recs if rec[0]]
            O.say(f'Continue\'s list (frame {f}, scenario mode {r2.h.read(0x0609008C, 1)[0]}): {n} files: {rows}')
            O.check(any(nm == f'SF3DEF{N}_01'.encode() and wd == word for nm, wd in rows), f'Continue lists SF3DEF{N}_01 with word {word:#x}')
            break
    O.check(listed is not None, 'Continue\'s list reached')
    r2.h.close()
    return finish(a)


def finish(a):
    ok = bool(O.checks) and all(O.checks)
    O.say('PASS' if ok else 'FAIL')
    open(os.path.join(a.out, 'report.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(O.lines) + '\n')
    return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main())
