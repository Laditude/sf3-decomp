"""The Synchronology's save in real play (playtest P14 / P15 of 25 Nov 2026; docs/SAVE_FORMAT.md 11.1.4): a save made in the
cut, a power cycle, Continue, on the all-in-one Definitive built with the Synchronology (BANKS_SYNC=1) and SAVE_UNIFIED.

    python -I emu/sync_save_play.py IMAGE.cue OUT --layer-map BANKS_MAP --from STATE [--church ROW] [--priest-dx DX]
                                    [--tag NAME]

STATE: a state of emu/sync_run.py's run on the same image, in the cut, in a field of the bank whose church is ROW (its
states/switch_03.state: S1 scene 43, Synbios in Saraband, church 44; or its end.state with --frames stopping before switch 1:
S2 scene 47, Medion at the docks, church 54 with --priest-dx 60).
1. From STATE: confirm tapped until the field takes a scene request; then (SYNTHETIC request, as banks_s1test.py's save) the
   bank's Saraband church, the leader put beside the priest, talk, Save, "make a record?" Yes, New, the Saturn's memory.
   Recorded: the campaign block (its bank, mode, done switches) and the game state (leader, scene, word) at the save; X032's
   buffer: the word at +8 and +12, the mark's scenario byte, the place's name, the blocks (the campaign block id 2); the
   slot's name (X002's system bytes), the file in the backup memory.
2. A power cycle (retro_reset, the memory kept): the title, Start, the one Gabriel's room (since 29 Nov 2026, sync8: S3's
   room, S1's wake-up lines, then the Begin / Load / Erase / Copy menu; the Campaign select opens only from Begin, and the
   room's Load lists every scenario's files and the Synchronology's SF3SYNC_nn, x032.c n == 4), Load (left, confirm), the
   list (FM_SCEN 4): its records (name, word, class, level, the place's name) and the details' screenshot; confirm: the
   newest file loads. The Campaign select must not open.
3. After the load: the scene, the bank's table, the campaign block against the one saved (bank, mode, done bits, resume
   points, the inactive banks' bytes and story flags, the stores), the leader, the word; the player's control in the church
   (a request taken), and 3,000 frames on: still the church (no loop), the leader the same.
Checks are what the fix must give; on an image without it they fail where the playtest did (the word S2's, the file
SF3DEF2_nn, the load in S2's bank). Writes OUT/TAG/report.txt, screenshots, save.state, loaded.state."""
import os, sys, re, struct, argparse
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'tools'))
import banks_s1test as T
import npc_visit
from campsel_nav import list_open

GSP, TABLE, S3_TABLE = 0x0602A054, 0x06030260, 0x0602F7D0
SYS_PTR, SAVE_BUF = 0x0602A060, 0x06097C54
RECS, FILES, FM_STATE, FM_SCEN, MENU_REC = 0x06099CE0, 0x0609F9F0, 0x06090089, 0x0609008C, 0x0609F860
PLACES = 0x06096674                                          # x032_list's place names (save_unified.h SU_PLACES); (22 Dec 2026,
PLACES_BIG = 0x06097040                                      # wfw1) 0x06097040 in a build whose save is over 24,344 bytes (SU_BIG:
                                                             # the larger-save layout, SAVE_FORMAT.md 11.5.4): --big-save
CAMP_BYTES = 2636                                            # banks.h BankCampaign without OPT_BANK_BATTLES
C_VERSION, C_BANK, C_MODE, C_ENTERED, C_GAME, C_RESUME, C_DONE = 0, 1, 2, 3, 4, 20, 36
WORDS = {0: 0xF331, 1: 0xF310, 2: 0xF321}
MARK, PLACE_AT, BLOCKS_AT = 0x494C, 0x49A4, 0x49BC


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('image'); ap.add_argument('out')
    ap.add_argument('--layer-map', required=True)
    ap.add_argument('--from', dest='start', required=True)
    ap.add_argument('--church', type=int, default=44)
    ap.add_argument('--priest', type=lambda x: int(x, 0), default=0x3D)
    ap.add_argument('--priest-dx', type=int, default=30)
    ap.add_argument('--tag', default='s1')
    ap.add_argument('--big-save', action='store_true', help='(wfw1) the image\'s save is over 24,344 bytes (SU_BIG): the place '
                    'names at 0x06097040')
    a = ap.parse_args()
    global PLACES
    if a.big_save: PLACES = PLACES_BIG
    out = os.path.join(a.out, a.tag)
    os.makedirs(out, exist_ok=True)
    camp = int(re.search(r'BANKSYM_bank_campaign\s+0x([0-9A-Fa-f]+)', open(a.layer_map, encoding='utf-8').read()).group(1), 16)
    from libretro_host import PAD
    cue = a.image if a.image.endswith('.cue') else a.image + '.cue'
    h = T.host(cue, 'none')
    h.load_state(open(a.start, 'rb').read()); h.run(1)
    lines, checks, k = [], [], [0]

    def say(t):
        lines.append(t); print(t, flush=True)

    def check(ok, what):
        say(('ok    ' if ok else 'FAIL  ') + what); checks.append(bool(ok))

    def shot(name):
        try: h.screenshot(os.path.join(out, f'{k[0]:02d}_{name}.png'))
        except Exception: pass
        k[0] += 1

    def run(n, b=()):
        for _ in range(n): h.buttons = {PAD[x] for x in b}; h.run(1)

    def press(b, wait):
        run(3, (b,)); run(wait)

    def gs(off, n=1):
        return h.read(h.r32(GSP) + off, n)

    def where():
        w = T.where(h)
        return (w[0], w[1], w[2], h.read(camp + C_BANK, 1)[0]) if w else None

    def cb():
        return h.read(camp, CAMP_BYTES)

    def done_bits(c):
        return [8 * i + j for i, x in enumerate(c[C_DONE:C_DONE + 16]) for j in range(8) if x >> j & 1]

    def settle(limit=3000, idle=40):
        n = 0
        for f in range(limit):
            st = npc_visit.text_state(h)
            run(1, ('B',) if st else ())
            n = 0 if st else n + 1
            if n >= idle: return f
        return None

    w = where()
    say(f'# {os.path.basename(cue)}, from {os.path.basename(a.start)}: table {w[0]:08X} scene {w[1]} entry {w[2]}, bank {w[3]}, '
        f'mode {h.read(camp + C_MODE, 1)[0]}, done {done_bits(cb())}')
    bank = w[3]
    # ---- 1. the player's control in the field, then the church (SYNTHETIC request) and the save ------------------------
    got = None
    for f in range(12000):
        run(1, ('B',) if f % 40 in range(20, 23) else ())
        if f >= 300 and f % 100 == 0 and T.where(h) and not npc_visit.text_state(h):
            cand = h.state_bytes()
            for _ in range(90): run(1, ('A',) if _ % 30 in range(10, 14) else ())   # cancel: a field menu the taps opened
            run(30)
            T.request(h, a.church, 0); run(3)
            if T.taken(h):
                got = f; break
            h.load_state(cand)
    check(got is not None, f'the field took the request to the church (row {a.church}) after {got} frames (SYNTHETIC request)')
    if got is None: return finish(out, lines, checks)
    run(600)
    w = where()
    say(f'the church: table {w[0]:08X} scene {w[1]} entry {w[2]}, bank {w[3]}'); shot('church')
    lead = gs(0x100)[0]
    lo, po = h.r32(T.UNIT_OBJ + 4 * lead), h.r32(T.UNIT_OBJ + 4 * a.priest)
    px, pz = (struct.unpack('>i', h.read(po + o, 4))[0] >> 16 for o in (12, 20))
    h.write(lo + 12, struct.pack('>i', (px + a.priest_dx) << 16)); h.write(lo + 20, struct.pack('>i', pz << 16))
    h.write(lo + 8, struct.pack('>H', 0xC000)); h.write(lo + 104, struct.pack('>hh', px + a.priest_dx, pz))
    run(30); press('R', 20)                                  # talk (Saturn C)
    settle(); shot('menu')
    press('DOWN', 20); press('B', 10)                        # Save: "make a record of your adventure?" Yes
    settle(); shot('records')
    at_save = cb()
    g_save = gs(0, 0x120)
    for t in range(4):                                       # New, then the memory (System)
        run(3, ('B',))
        if any(npc_visit.text_state(h) or run(1) for f in range(150)): break
    run(200); shot('saving')
    press('B', 200); shot('saved')
    open(os.path.join(out, 'save.state'), 'wb').write(h.state_bytes())
    buf = h.r32(SAVE_BUF)
    sys_b = h.read(h.r32(SYS_PTR), 13)
    name = sys_b[:11].split(bytes(1))[0].decode('ascii', 'replace')
    b8, b12 = h.r32(buf + 8), h.r32(buf + 12)
    size = h.r32(buf) + 8
    mark = h.read(buf + MARK, 8)
    place = h.read(buf + PLACE_AT, 24).split(bytes(1))[0].decode('ascii', 'replace')
    blocks, p = [], buf + BLOCKS_AT
    while p + 4 <= buf + size:
        hd = h.read(p, 4)
        blocks.append((hd[0], hd[1], hd[2] << 8 | hd[3], p - buf))
        p += 4 + (hd[2] << 8 | hd[3])
        if len(blocks) > 8: break
    say(f'saved: leader {g_save[0x100]}, scene {struct.unpack_from(">H", g_save, 0x10)[0]}, the game state\'s word {struct.unpack_from(">I", g_save, 0)[0]:#x}; '
        f'the campaign: bank {at_save[C_BANK]}, mode {at_save[C_MODE]}, entered {at_save[C_ENTERED]:#x}, done {done_bits(at_save)}')
    say(f'X032\'s buffer: {size} bytes, word +8 {b8:#x}, +12 {b12:#x}, mark {mark[:4]!r} format {mark[4]} scenario {mark[6]}, '
        f'place {place!r}, blocks {[(i, v, n, hex(o)) for i, v, n, o in blocks]}; the slot {name!r}')
    want = WORDS.get(bank)
    check(b8 == want and b12 == want and mark[6] == (want >> 4) & 15,
          f'the file\'s word is the active scenario\'s ({want:#x}, scenario {(want >> 4) & 15}): +8 {b8:#x}, +12 {b12:#x}, mark {mark[6]}')
    check(name.startswith('SF3SYNC_'), f'the file is the Synchronology\'s SF3SYNC_nn (round 31): {name!r}')
    camp_blk = [x for x in blocks if x[0] == 2]
    check(bool(camp_blk) and camp_blk[0][2] == CAMP_BYTES and h.read(buf + camp_blk[0][3] + 4, CAMP_BYTES) == at_save,
          f'the file carries the campaign block (id 2, {CAMP_BYTES} bytes) equal to the layer\'s at the save')
    raw, fs = bram(h)
    say('backup memory: ' + ', '.join(f'{n} ({v["size"]} bytes)' for n, v in sorted(fs.items())))
    check(name in fs, f'the memory holds {name}')
    # ---- 2. power cycle, the one Gabriel's room, its wake-up lines, the menu's Load ------------------------------------
    h.lib.retro_reset()
    menu, listed, loaded, cleared, tries, campsel = None, None, None, False, 0, None
    # the file menu's four commands are the four directions (x032_input: up 0 Begin, left 1 Continue, right 2, down 3 Erase);
    # its record (0x0609F860) lies past X032's file, so a value from before the power cycle stays: cleared at the title
    dirs = ['LEFT', 'RIGHT']                                # (not UP: Begin, the Campaign select)
    for f in range(40000):
        w = T.where(h)
        sc = (w[1], w[2]) if w else None
        b = set()
        if sc and sc[0] == 0 and not cleared:
            h.write(MENU_REC + 0xF4, bytes(8)); cleared = True
        if sc == (1, 2): b = {PAD['B']} if f % 120 in range(60, 63) else set()
        elif sc and sc[0] == 0 and menu is None: b = {PAD['START']} if f % 120 in range(60, 63) else set()
        elif sc == (1, 1):                                   # the room: B through the wake-up lines until its menu
            if menu is None and cleared and h.r32(MENU_REC + 0xF4) == 0x1D and h.r32(MENU_REC + 0xF8) == 0x1E:
                menu = f; say(f'frame {f}: the room\'s file menu')
            if menu is not None and listed is None:
                t = f - menu
                d = dirs[tries % len(dirs)]
                b = {PAD[d]} if t in range(60, 64) else {PAD['B']} if t in range(130, 133) else set()
                if t in range(420, 424) or t in range(480, 484): b = {PAD['A']}   # not the list: back, the next command
                if t == 600:
                    say(f'frame {f}: {d} and confirm gave no list (FM_STATE {h.read(FM_STATE, 1)[0]}, FM_SCEN '
                        f'{h.read(FM_SCEN, 1)[0]}): back, the next direction'); shot(f'not_list_{d}')
                    menu, tries = f - 30, tries + 1
            elif menu is None:
                b = {PAD['B']} if f % 150 in range(100, 103) else set()
        if listed is not None and f > listed + 100:          # loaded: the game state's scene is the save's while Gabriel's
            b = {PAD['B']} if f % 60 in range(30, 33) else set()   # goodnight lines run: B through them
        if campsel is None and list_open(h):                 # Begin taken (the menu not found): a new game would follow
            campsel = f; say(f'frame {f}: the Campaign select opened'); shot('campsel_opened'); break
        h.buttons = b; h.run(1)
        if menu is not None and listed is None and h.read(FM_STATE, 1)[0] == 1 and h.read(FM_SCEN, 1)[0] == 4 and h.read(FILES + 2, 1)[0]:
            listed = f
            run(90); shot('continue_list')
            n = h.read(FILES + 2, 1)[0]
            recs = [h.read(RECS + 76 * i, 76) for i in range(n)]
            rows = []
            for r in recs:
                pl = h.read(PLACES + 24 * (r[26] - 1), 24).split(bytes(1))[0].decode('ascii', 'replace') if r[26] else ''
                rows.append((r[:11].split(bytes(1))[0].decode('ascii', 'replace'), struct.unpack('>H', r[74:76])[0], r[70], r[71], pl, r[35]))
            say(f'Continue\'s list (frame {f}, FM_SCEN {h.read(FM_SCEN, 1)[0]}): ' + '; '.join(
                f'{nm} word {wd:#x} class {c} level {lv} place {pl!r} broken {br}' for nm, wd, c, lv, pl, br in rows))
            mine = [x for x in rows if x[0] == name]
            check(bool(mine) and mine[0][1] == want & 0xFFFF and mine[0][4] == place,
                  f'Continue lists {name} with the word {want:#x} ("Scen. {(want >> 4) & 15}") and its place {place!r}')
            press('B', 10)                                   # the newest record (the cursor's first): loaded
            continue
        if listed is not None and f > listed + 100:
            w = where()
            if w and w[1] == struct.unpack_from('>H', g_save, 0x10)[0] and w[0] != S3_TABLE and w[3] == bank:
                loaded = f; break
    check(menu is not None and campsel is None, f"the room's menu reached (frame {menu}), Load taken, no Campaign select "
          f'(opened at {campsel})')
    check(listed is not None, 'Continue\'s list reached')
    w = where()
    say(f'after Continue ({loaded}): ' + (f'table {w[0]:08X} scene {w[1]} entry {w[2]}, bank {w[3]}' if w else 'no game state'))
    shot('loaded')
    # ---- 3. the load ----------------------------------------------------------------------------------------------------
    after = cb()
    check(loaded is not None, f'the save\'s scene {struct.unpack_from(">H", g_save, 0x10)[0]} entered in bank {bank} (the bank it was saved in)')
    diff = [i for i in range(CAMP_BYTES) if after[i] != at_save[i]]
    say(f'the campaign after the load: bank {after[C_BANK]}, mode {after[C_MODE]}, entered {after[C_ENTERED]:#x}, done {done_bits(after)}; '
        f'{len(diff)} bytes differ from the save\'s' + (f' (offsets {diff[:12]})' if diff else ''))
    check(after[C_MODE] == 1 and after[C_BANK] == bank and done_bits(after) == done_bits(at_save) and
          after[C_RESUME:C_RESUME + 16] == at_save[C_RESUME:C_RESUME + 16] and after[C_GAME:C_GAME + 16] == at_save[C_GAME:C_GAME + 16]
          and after[60:60 + 4 * 384] == at_save[60:60 + 4 * 384],
          'the campaign restored: the cut (mode 1), the bank, the switches done, the resume points, the inactive banks\' '
          'game-state bytes and story flags')
    g = gs(0, 0x120)
    check(g[0x100] == g_save[0x100] and g[0x101] == g_save[0x101] and g[0x102] == g_save[0x102],
          f'leader, scenario and force bytes as saved ({g[0x100]}, {g[0x101]}, {g[0x102]}; saved {g_save[0x100]}, {g_save[0x101]}, {g_save[0x102]})')
    control = None
    for f in range(6000):
        run(1, ('B',) if f % 60 in range(30, 33) and f < 3000 else ('A',) if f % 60 in range(30, 33) and f < 4000 else ())
        if f >= 4000 and f % 40 == 0:
            cand = h.state_bytes()
            T.request(h, a.church, 0); run(3)
            ok = T.taken(h)
            h.load_state(cand)
            if ok: control = f; break
    open(os.path.join(out, 'loaded.state'), 'wb').write(h.state_bytes())
    shot('church_again')
    check(control is not None, f'the player has control in the church {control} frames after the load')
    seen = set()
    for f in range(3000):
        run(1)
        w = where()
        if w: seen.add((w[1], w[3]))
    w = where()
    shot('later')
    check(seen == {(a.church, bank)} and gs(0x100)[0] == g_save[0x100],
          f'3,000 frames on: scenes seen {sorted(seen)} (the church only: no loop), leader {gs(0x100)[0]}')
    return finish(out, lines, checks)


def bram(h):
    import ctypes as C
    import save_unified as U
    L = h.lib
    L.retro_get_memory_data.restype = C.c_void_p; L.retro_get_memory_size.restype = C.c_size_t
    raw = C.string_at(L.retro_get_memory_data(0), L.retro_get_memory_size(0))
    return raw, {f['name']: f for f in U.bram_files(raw)}


def finish(out, lines, checks):
    ok = bool(checks) and all(checks)
    lines.append('PASS' if ok else f'FAIL ({checks.count(False)} of {len(checks)} checks)')
    print(lines[-1])
    open(os.path.join(out, 'report.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')
    return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main())
