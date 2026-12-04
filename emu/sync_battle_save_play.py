"""The Synchronology's mid-battle save in real play (O116, 4 Dec 2026): S1's battle B3 saved from the battle map's menu while a
generals' cut mark is due, a power cycle, Continue, and the battle goes on to its cut (docs/SYNC_BATTLES.md "S1's battle B3 in
two"; docs/SAVE_FORMAT.md 11.1).

    python -I emu/sync_battle_save_play.py IMAGE.cue OUT --layer-map BANKS_MAP --from STATE [--kill 0x87] [--first 0x9A1]
                                          [--cut-mark 7] [--tag NAME]

STATE: a state of emu/sync_run.py's run (--states) on the same image: switch_07.state (S1 scene 8 entry 1, the battle's start,
switches 1-7 done, the cut mark 7 due: the generals' first half was seen in S2, its second half waits for the cut) or
switch_09.state (B3 back from its record, the mark 9 due). The force's AI flags (record +0x96, which sync_run's guide sets) are
cleared at the load (SYNTHETIC: a player's units are manual), nothing else is touched.
1. From STATE: confirm tapped until a force member's move phase (emu/config_page_play.py to_move_phase), the free cursor on an
   empty cell, A: the battle map's menu (x007_map_menu), Down, B: Save (X032, export 9 under flag 0x109), the file chosen
   (New) and written to the Saturn's memory. Recorded: the campaign block (bank, mode, done bits, the cut mark at +58), the game
   state (scene, battle id, leader), the force's and the enemies' records (HP, cell), X032's buffer (word, blocks).
2. A power cycle (retro_reset, the memory kept): the title, Start, the Campaign select's Synchronology, Gabriel's room, the file
   menu's Continue, the list, the newest record: loaded (as emu/sync_save_play.py).
3. After the load: the scene and battle, the campaign block against the saved one, the mark, the units' HP and cells against the
   saved ones, the player's move phase again. Then the cut: the first boss's HP (--kill, SYNTHETIC like every forced fall) set to 0
   and the force put on AI; the battle's own slot 8 cuts (switch 8: S2's scene 56, entry 1, the mark consumed) and the second
   half's first line shown is --first (the message counter once the skip flag is down).
Writes OUT/TAG/report.txt, screenshots, save.state, loaded.state. SYNTHETIC parts are labelled in the report."""
import os, sys, re, struct, argparse
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'tools'))
for _d in ('data', 'disc', 'text'): sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'tools', _d))
import banks_s1test as T
import config_page_play as CP
import sync_save_play as SP
from campsel_nav import CampselNav
from libretro_host import PAD

CHARS, MONS, MSG, SKIP = 0x06033BE0, 0x0602BAA0, 0x06023B04, 0x06023AF8
CUT_AT = 58                                                  # BankCampaign.cut (banks.h)


class R:
    """the little of config_page_play.Run its battle helpers use, on one core"""
    def __init__(self, h, out, tag):
        self.h, self.out, self.tag, self.k, self.frame = h, out, tag, 0, 0

    def run(self, n, b=()):
        for _ in range(n):
            self.h.buttons = {PAD[x] for x in b}; self.h.run(1); self.frame += 1

    def tap(self, b, wait=12):
        self.run(4, (b,)); self.run(wait)

    def shot(self, name):
        try: self.h.screenshot(os.path.join(self.out, f'{self.k:02d}_{name}.png'))
        except Exception: pass
        self.k += 1

    def gsb(self):
        return self.h.r32(CP.GSP)

    def bram(self):
        raw, fs = SP.bram(self.h)
        return fs


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('image'); ap.add_argument('out')
    ap.add_argument('--layer-map', required=True)
    ap.add_argument('--from', dest='start', required=True)
    ap.add_argument('--kill', type=lambda x: int(x, 0), default=0x87, help='the enemy whose fall makes the cut')
    ap.add_argument('--first', type=lambda x: int(x, 0), default=0x9A1, help='the first line shown in S2 after the cut')
    ap.add_argument('--cut-mark', type=int, default=7, help='the mark due at the save (BankCampaign.cut)')
    ap.add_argument('--tag', default='b3')
    a = ap.parse_args()
    out = os.path.join(a.out, a.tag)
    os.makedirs(out, exist_ok=True)
    camp = int(re.search(r'BANKSYM_bank_campaign\s+0x([0-9A-Fa-f]+)', open(a.layer_map, encoding='utf-8').read()).group(1), 16)
    cue = a.image if a.image.endswith('.cue') else a.image + '.cue'
    h = T.host(cue, 'none')
    h.load_state(open(a.start, 'rb').read()); h.run(1)
    r = R(h, out, a.tag)
    say, check = CP.say, CP.check
    say_ = say

    def cb(): return h.read(camp, SP.CAMP_BYTES)

    def done_bits(c):
        return [8 * i + j for i, x in enumerate(c[SP.C_DONE:SP.C_DONE + 16]) for j in range(8) if x >> j & 1]

    def where():
        w = T.where(h)
        return (w[0], w[1], w[2], h.read(camp + SP.C_BANK, 1)[0]) if w else None

    def gs(off, n=1): return h.read(h.r32(CP.GSP) + off, n)

    def units():
        """HP (+0x82), cell (+0x7C, +0x7E) and alive (+0x99) of the force's records and the enemies'"""
        d = {}
        for k in range(60):
            rec = CHARS + 0xB0 * k
            if h.read(rec + 0x99, 1)[0]: d[('c', k)] = (h.r16(rec + 0x82), h.read(rec + 0x7C, 1)[0], h.read(rec + 0x7E, 1)[0])
        for k in range(0x80, 0xBC):
            rec = MONS + 0xB0 * k
            if h.read(rec + 0x99, 1)[0]: d[('m', k)] = (h.r16(rec + 0x82), h.read(rec + 0x7C, 1)[0], h.read(rec + 0x7E, 1)[0])
        return d

    def ai(on):
        for k in range(60):
            rec = CHARS + 0xB0 * k
            if h.read(rec + 0x99, 1)[0]: h.write(rec + 0x96, bytes([1 if on else 0]))

    w = where()
    say(f'# {os.path.basename(cue)}, from {os.path.basename(a.start)}: table {w[0]:08X} scene {w[1]} entry {w[2]}, bank {w[3]}, '
        f'mode {h.read(camp + SP.C_MODE, 1)[0]}, done {done_bits(cb())}, cut mark {cb()[CUT_AT]}')
    bank, scene0 = w[3], w[1]
    # ---- 1. the move phase, the battle map's menu, Save --------------------------------------------------------------
    ai(False)
    say('SYNTHETIC: the force\'s AI flags cleared at the load (sync_run\'s guide sets them; a player\'s units are manual)')
    m = CP.to_move_phase(r)
    check(m is not None, f'a force member\'s move phase (unit {CP.turn_unit(r)}, frame +{m})')
    if m is None: return finish(out)
    r.shot('move')
    at_save, g_save, u_save = cb(), gs(0, 0x120), units()
    before = {n: v['data'] for n, v in r.bram().items()}
    saved = _save(r, before)
    check(saved, 'the battle map menu\'s Save wrote a file to the Saturn\'s memory')
    if not saved: return finish(out)
    open(os.path.join(out, 'save.state'), 'wb').write(h.state_bytes())
    buf = h.r32(SP.SAVE_BUF)
    sys_b = h.read(h.r32(SP.SYS_PTR), 13)
    name = sys_b[:11].split(bytes(1))[0].decode('ascii', 'replace')
    b8, b12, size = h.r32(buf + 8), h.r32(buf + 12), h.r32(buf) + 8
    blocks, p = [], buf + SP.BLOCKS_AT
    while p + 4 <= buf + size:
        hd = h.read(p, 4)
        blocks.append((hd[0], hd[1], hd[2] << 8 | hd[3], p - buf))
        p += 4 + (hd[2] << 8 | hd[3])
        if len(blocks) > 8: break
    s_scene, s_battle = struct.unpack_from('>H', g_save, 0x10)[0], struct.unpack_from('>H', g_save, 0x18)[0]
    say(f'saved: scene {s_scene}, battle {s_battle}, leader {g_save[0x100]}, word {struct.unpack_from(">I", g_save, 0)[0]:#x}; the campaign: '
        f'bank {at_save[SP.C_BANK]}, mode {at_save[SP.C_MODE]}, done {done_bits(at_save)}, cut mark {at_save[CUT_AT]}')
    say(f'X032\'s buffer: {size} bytes, word +8 {b8:#x}, +12 {b12:#x}, blocks {[(i, v, n, hex(o)) for i, v, n, o in blocks]}; the slot {name!r}')
    want = SP.WORDS.get(bank)
    check(b8 == want and b12 == want, f'the file\'s word is the active scenario\'s ({want:#x}): +8 {b8:#x}, +12 {b12:#x}')
    check(name.startswith('SF3SYNC_'), f'the file is the Synchronology\'s SF3SYNC_nn: {name!r}')
    check(at_save[CUT_AT] == a.cut_mark, f'the cut mark due at the save is {a.cut_mark} (BankCampaign.cut +{CUT_AT}): {at_save[CUT_AT]}')
    camp_blk = [x for x in blocks if x[0] == 2]
    check(bool(camp_blk) and camp_blk[0][2] == SP.CAMP_BYTES and h.read(buf + camp_blk[0][3] + 4, SP.CAMP_BYTES) == at_save,
          f'the file carries the campaign block (id 2, {SP.CAMP_BYTES} bytes) equal to the layer\'s at the save, the mark in it')
    raw, fs = SP.bram(h)
    check(name in fs, f'the memory holds {name} ({fs[name]["size"] if name in fs else 0} bytes)')
    # ---- 2. power cycle, the Campaign select's Synchronology, Gabriel's room, Continue ---------------------------------
    h.lib.retro_reset()
    nav = CampselNav(SP.SYNC_DOWNS)
    menu, listed, loaded, cleared, tries = None, None, None, False, 0
    dirs = ['LEFT', 'RIGHT', 'UP']
    for f in range(60000):
        w = T.where(h)
        sc = (w[1], w[2]) if w else None
        b = set()
        if sc and sc[0] == 0 and not cleared:
            h.write(SP.MENU_REC + 0xF4, bytes(8)); cleared = True
        if sc == (1, 2): b = {PAD['B']} if f % 120 in range(60, 63) else set()
        elif sc and sc[0] == 0 and nav.chosen is None: b = {PAD['START']} if f % 120 in range(60, 63) else set()
        elif listed is not None and f > listed + 100:
            b = {PAD['B']} if f % 60 in range(30, 33) else set()
        elif sc == (1, 1) and nav.chosen is not None:
            if menu is None and cleared and h.r32(SP.MENU_REC + 0xF4) == 0x1D and h.r32(SP.MENU_REC + 0xF8) == 0x1E:
                menu = f; say(f'frame {f}: the room\'s file menu')
            if menu is not None and listed is None:
                t = f - menu
                d = dirs[tries % len(dirs)]
                b = {PAD[d]} if t in range(60, 64) else {PAD['B']} if t in range(130, 133) else set()
                if t in range(420, 424) or t in range(480, 484): b = {PAD['A']}
                if t == 600: menu, tries = f - 30, tries + 1
            elif menu is None:
                b = {PAD['B']} if f % 150 in range(100, 103) else set()
        h.buttons = nav.buttons(h, b); h.run(1)
        if menu is not None and listed is None and h.read(SP.FM_STATE, 1)[0] == 1 and h.read(SP.FM_SCEN, 1)[0] == 4 and h.read(SP.FILES + 2, 1)[0]:
            listed = f
            r.run(90); r.shot('continue_list')
            n = h.read(SP.FILES + 2, 1)[0]
            rows = [(h.read(SP.RECS + 76 * i, 76)[:11].split(bytes(1))[0].decode('ascii', 'replace'),
                     struct.unpack('>H', h.read(SP.RECS + 76 * i + 74, 2))[0]) for i in range(n)]
            say(f'Continue\'s list (frame {f}): {rows}')
            check(any(x[0] == name and x[1] == want & 0xFFFF for x in rows), f'Continue lists {name} with the word {want:#x}')
            r.tap('B', 10)
            continue
        if listed is not None and f > listed + 100:
            h.buttons = nav.buttons(h, {PAD['B']} if f % 60 in range(30, 33) else set());
            w = where()
            if w and w[1] == s_scene and w[0] != SP.S3_TABLE and w[3] == bank:
                loaded = f; break
    check(nav.choice == 0x30, f'the Campaign select took the Synchronology (choice {nav.choice})')
    check(loaded is not None, f'Continue loaded the save\'s scene {s_scene} in bank {bank} (frame {loaded})')
    if loaded is None: return finish(out)
    # ---- 3. the load, then the cut -------------------------------------------------------------------------------------
    r.run(60); r.shot('loaded')
    after = cb()
    diff = [i for i in range(SP.CAMP_BYTES) if after[i] != at_save[i]]
    say(f'the campaign after the load: bank {after[SP.C_BANK]}, mode {after[SP.C_MODE]}, done {done_bits(after)}, cut mark {after[CUT_AT]}; '
        f'{len(diff)} bytes differ from the save\'s' + (f' (offsets {diff[:12]})' if diff else ''))
    check(after[SP.C_MODE] == 1 and after[SP.C_BANK] == bank and done_bits(after) == done_bits(at_save) and after[CUT_AT] == a.cut_mark
          and after[SP.C_RESUME:SP.C_RESUME + 16] == at_save[SP.C_RESUME:SP.C_RESUME + 16],
          'the campaign restored: the cut (mode 1), the bank, the switches done, the resume points and the cut mark')
    g = gs(0, 0x120)
    check(struct.unpack_from('>H', g, 0x10)[0] == s_scene and struct.unpack_from('>H', g, 0x18)[0] == s_battle
          and g[0x100] == g_save[0x100] and g[0x101] == g_save[0x101],
          f'scene {struct.unpack_from(">H", g, 0x10)[0]}, battle {struct.unpack_from(">H", g, 0x18)[0]}, leader and scenario bytes as saved')
    ai(False)
    m = CP.to_move_phase(r)
    check(m is not None, f'the battle is on again: a force member\'s move phase (unit {CP.turn_unit(r)}, frame +{m})')
    r.shot('move_again')
    u_now = units()
    gone = sorted(set(u_save) - set(u_now)); new = sorted(set(u_now) - set(u_save))
    chg = [(k, u_save[k], u_now[k]) for k in u_save if k in u_now and u_save[k] != u_now[k]]
    say(f'units at the save {len(u_save)}, after the load {len(u_now)}: missing {gone}, new {new}, changed {chg[:6]}')
    check(not gone and not new and not chg, 'every unit\'s HP and cell are the saved ones (the battle is where it was saved)')
    # the cut: the first boss falls (SYNTHETIC), the force on AI
    rec = MONS + 0xB0 * a.kill
    check(h.read(rec + 0x99, 1)[0] != 0 and h.r16(rec + 0x82) > 0, f'enemy {a.kill:#x} stands with {h.r16(rec + 0x82)} HP')
    h.write(rec + 0x82, b'\x00\x00')
    ai(True)
    say(f'SYNTHETIC: enemy {a.kill:#x} to 0 HP and the force on AI (a forced fall, as sync_run --kill-first)')
    first = None; into = None; skip_seen = False
    for f in range(30000):
        run_b = {PAD['B']} if f % 40 in range(20, 23) else set()
        h.buttons = run_b; h.run(1)
        w = where()
        if f % 200 == 0: ai(True)
        if w and w[3] != bank and into is None:
            into = f; say(f'frame {f}: the switch: bank {w[3]} scene {w[1]} entry {w[2]}; done {done_bits(cb())}, cut mark {cb()[CUT_AT]}')
        if into is not None:
            if h.r16(SKIP) or h.r32(SKIP) >> 16: skip_seen = True
            mval = h.r32(MSG)
            if first is None and a.first <= mval < a.first + 0x40 and not (h.r32(SKIP) >> 16):
                first = (f, mval)
                break
    check(into is not None, f'the cut fired: the boss\'s fall ended the battle\'s part (bank changed after {into} frames)')
    if into is not None:
        w = where(); c2 = cb()
        check(w[3] == 2 and w[1] == 56, f'S2\'s scene 56 entered (bank {w[3]}, scene {w[1]}, entry {w[2]})')
        check(c2[CUT_AT] == 0, f'the mark is consumed by the second half entering (bank_cut_in): {c2[CUT_AT]}')
        check(set(done_bits(at_save)) < set(done_bits(c2)) and len(done_bits(c2)) == len(done_bits(at_save)) + 1,
              f'one more switch done: {done_bits(c2)} (saved {done_bits(at_save)})')
        check(first is not None and first[1] == a.first, f'the second half\'s first line shown is {a.first:#x}: {first}')
        r.shot('s2_second_half')
    return finish(out)


def _save(r, before, limit=9000):
    """CP.save_from_map_menu's walk (the free cursor to an empty cell, A: the map menu, Down, B: Save) and its wait for a file
    of the memory to change, here for any file"""
    import ctypes
    from libretro_host import PAD as PD
    r.tap('A', 40)
    used = set()
    for base, n in ((0x06033BE0, 60), (0x060312A0, 60)):
        for k in range(n):
            rec = base + 0xB0 * k
            if r.h.read(rec + 0x99, 1)[0]: used.add((r.h.read(rec + 0x7C, 1)[0], r.h.read(rec + 0x7E, 1)[0]))

    def cell():
        g = r.h.r32(r.h.r32(CP.MAP_OBJ) + 108)
        return r.h.r32(g + 12) >> 21, r.h.r32(g + 20) >> 21
    c0 = cell(); got = None
    for d in ('LEFT', 'RIGHT', 'UP', 'DOWN'):
        for f in range(90):
            r.h.buttons = {PD[d]}; r.h.run(1)
            if cell() not in used and cell() != c0: break
        r.h.buttons = set(); r.run(30)
        if cell() not in used: got = cell(); break
        for f in range(90):
            r.h.buttons = {PD[{'LEFT': 'RIGHT', 'RIGHT': 'LEFT', 'UP': 'DOWN', 'DOWN': 'UP'}[d]]}; r.h.run(1)
            if cell() == c0: break
        r.h.buttons = set(); r.run(20)
    CP.say(f'the free cursor walked from cell {c0} to {got} (no unit there)')
    r.shot('cursor_empty_cell')
    r.tap('B', 90); r.shot('map_menu')
    r.tap('DOWN', 30); r.shot('map_menu_down')
    r.tap('B', 4)
    r.run(240); r.shot('save_screen')
    for f in range(limit):
        r.run(1, ('B',) if f % 60 in range(30, 34) else ())
        if f % 60 == 0:
            now = {n: x_['data'] for n, x_ in r.bram().items()}
            if any(now.get(n) != before.get(n) for n in now):
                r.run(120); r.shot('saved'); return True
            if f % 600 == 0: r.shot(f'saving_{f}')
    r.shot('not_saved')
    return False


def finish(out):
    ok = bool(CP.checks) and all(CP.checks)
    CP.lines.append('PASS' if ok else f'FAIL ({CP.checks.count(False)} of {len(CP.checks)} checks)')
    print(CP.lines[-1])
    open(os.path.join(out, 'report.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(CP.lines) + '\n')
    return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main())
