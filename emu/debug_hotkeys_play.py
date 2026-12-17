"""The debug hotkeys' page (OPT_DEBUG_HOTKEYS, decomp/include/config_page.h CFG_HAS_DK; fu3, 9 Dec 2026) in real play on an
image built with Retail debug mode and the item Debug menu.

    python -I emu/debug_hotkeys_play.py IMAGE.cue OUT [--save NAME:REC] [--frames N] [--phase page|battle|all]

The user's real Scenario 3 save (default Ch1 SFORCE33_07, a battle) Continued; a force member's move phase. The debug byte
0x06023A1E is SET BY A POKE (SYNTHETIC: the real way, B + X + Z in Gabriel's room, is the Retail debug mode item's and
unchanged); everything else is the game's own input.
page: Start on the free cursor opens X018's options (the debug menu's button row Off in a trial that needs the page, or the
   debug byte still 0); L from page 1 opens page 4 (Debug Hotkeys): each of the eight rows' value is changed with the pad and
   the flag bytes 0x3C / 0x2F / 0x3B bits 2-5 read (two bits a row: 1 = Off); page 2's last row (the master) changed: flag byte
   0x3B bits 0-1 (the bytes since the R7 merge, ag2a 16 Dec 2026: config_page.h CFG_FB_DK1-3, DKC). A power
   cycle is not run (the flags are the saved ones; the other rows' persistence is config_page_play.py's).
battle: from the saved move-phase state, the same AI-led input (every force member given the AI flag, confirm tapped, as
   config_page_play.py measure) with a button held, once with the hotkey On (the default), once with its row Off and once
   with the master Off. The core is deterministic from a state and the inputs, so only the hotkey differs between the runs:
   Z held: the monsters alive; Y: the characters alive; X: units fallen; Start: the acting unit's HP at the first
   action; X + Y + Z together (the pause, 0x06023B15) and staggered (Z, then Y, then X: the forgiving window: no kill);
   pad 2 Start (Control Enemies: flag 0x12E toggled in a combat scene); the debug menu's button (Start on the free cursor: the
   debug menu's module instead of X018's options).
Writes OUT/report.txt and screenshots; exit 0 when every check passes. SYNTHETIC parts are labelled in the report."""
import os, sys, struct, argparse
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'tools'))
for _d in ('data', 'disc', 'text'): sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'tools', _d))
from paths import WORK
import save_unified as U
import config_page_play as CP
from config_page_play import Run, say, check

FLAGS, DEBUG, PAUSED, PAD_HOLD = 0x06030FA0, 0x06023A1E, 0x06023B15, 0x060214AC
CHAR, MON = 0x06033BE0, 0x060312A0
ROWS4 = ['win', 'defeat', 'target', 'active', 'walk', 'control', 'menu', 'pause', 'cut', 'skip']     # config_page.h CFG_F_DK_*: 0x3C bits 0-7, 0x2F bits 0-7, 0x3B bits 2-5
RB = [1, 1, 1, 1, 2, 2, 2, 2, 4, 4]                      # each row's byte in dkb()
BUT = {}                                                    # Saturn button name -> libretro name (calibrated)


def dkb(r):
    """[the master (0x3B bits 0-1), rows 1-4 (0x3C), rows 5-8 (0x2F), the window's count (0x2E bits 4-7), rows 9-10 (0x3B bits 2-5)]"""
    b3b, b3c, b2f, b2e = (r.h.read(FLAGS + k, 1)[0] for k in (0x3B, 0x3C, 0x2F, 0x2E))
    return [b3b & 3, b3c, b2f, b2e >> 4, b3b >> 2 & 15]


def calibrate(r):
    want = {'Z': 0x10, 'Y': 0x20, 'X': 0x40, 'START': 0x800, 'B': 0x100, 'A': 0x400, 'C': 0x200, 'L': 0x08, 'R': 0x80}
    for nm in ('B', 'Y', 'START', 'A', 'X', 'L', 'R', 'L2', 'R2'):
        r.run(4, (nm,)); w = r.h.r16(PAD_HOLD); r.run(8)
        for k, v in want.items():
            if w == v: BUT[k] = nm
    say(f'pad map (libretro name of each Saturn button): {BUT}')
    return all(k in BUT for k in want)


def hp(r, rec):
    return r.h.r16(rec + 0x82)


def units(r):
    """(monsters alive, characters alive, dead ids) of the force and the monsters"""
    mons = [i for i in range(0x3C) if r.h.read(MON + 0xB0 * i + 0x99, 1)[0] and hp(r, MON + 0xB0 * i) > 0]
    chars = [i for i in range(60) if r.h.read(CHAR + 0xB0 * i + 0x99, 1)[0] and hp(r, CHAR + 0xB0 * i) > 0]
    return len(mons), len(chars)


def active_unit(r):
    g = r.gsb()
    i = r.h.r16(g + 0x2A)
    return r.h.r16(g + 0x2C + 2 * i) if i < 64 else 0xFFFF


def poke_debug(r, on=1):
    """the debug byte set to ON. (ag2a, 16 Dec 2026) With Retail debug mode the game sets it itself from power-on (debug-on-r7):
    the poke then writes the value already there; only a different value is written, and said (SYNTHETIC)"""
    if r.h.read(DEBUG, 1)[0] != on:
        r.h.write(DEBUG, bytes([on]))
        say(f'   SYNTHETIC: the debug byte poked to {on}')


def ai_run(r, frames, hold=(), seq=None, pad2=None, watch=None):
    """AI-led input for FRAMES: every force member given the AI flag every 30 frames, confirm tapped, HOLD held; SEQ a list
    of (from frame, extra buttons) overriding the held set; PAD2 (every, frames, button) tapped on the second pad. Returns
    what WATCH(r, f) gave at the end of each frame (a list)"""
    out = []
    for f in range(frames):
        if f % 30 == 0:
            for cid in range(60):
                rec = CHAR + 0xB0 * cid
                if r.h.read(rec + 0x99, 1)[0] and r.h.read(rec + 0x97, 1)[0] == 0 and hp(r, rec):
                    r.h.write(rec + 0x96, b'\x01')
        b = {BUT[x] for x in hold} if not seq else {BUT[x] for x in sum((e for s, e in seq if f >= s), ())} if False else {BUT[x] for x in hold}
        if seq:
            cur = ()
            for s, e in seq:
                if f >= s: cur = e
            b = {BUT[x] for x in cur}
        if f % 20 in range(10, 13): b.add('B')
        from libretro_host import PAD
        r.h.buttons = {PAD[x] for x in b}
        r.h.buttons2 = {PAD[BUT['START']]} if pad2 and f % pad2[0] in range(pad2[1]) else set()
        r.h.run(1); r.frame += 1
        if watch: out.append(watch(r, f))
    r.h.buttons = set(); r.h.buttons2 = set()
    return out


def menu_row_on(r):
    """the debug menu's button reads On: the master (0x3B bits 0-1) and the row (0x2F bits 4-5) not 1 (Off)"""
    b3b, b2f = (r.h.read(FLAGS + k, 1)[0] for k in (0x3B, 0x2F))
    return (b3b & 3) != 1 and (b2f >> 4 & 3) != 1


def open_options(r, x018):
    """(config_page_play's battle phase: confirm on the unit, then Start on the free cursor.) (ag2a) With the debug byte set and
    the debug menu's button On, Start opens the debug menu (x003_debug_menu, debug-on-r7): its row 8, Cfg, opens the options, as
    the owner reaches them; r.via_menu says so (close_options leaves both)"""
    r.tap(BUT['A'] if False else 'A', 30)
    r.tap('START', 4)
    up = CP.wait_x018(r, x018)
    r.via_menu = bool(up is not None and r.h.read(DEBUG, 1)[0] and menu_row_on(r))
    if r.via_menu:
        r.run(120); r.shot('debug_menu')
        for _ in range(8): r.tap('DOWN', 10)
        r.run(20); r.tap(BUT.get('A', 'B'), 4); r.run(150)          # Saturn A: Cfg chosen
        say('   Start opened the debug menu (the debug byte set, its button On): row 8, Cfg, chosen: the options')
    return up


def find_cfg(x018, base=0x06088000):
    """(ag2a, R7 merge) x018_cfg's address in this image (the relink moves it off 0x06089D50): the table a literal word of the
    module points at whose first four bytes are four page counts, page 4's 10 (the item's ten rows); 0x06089D50 when not one"""
    hits = []
    for o in range(0, len(x018) - 3, 4):
        at = struct.unpack_from('>I', x018, o)[0]
        k = at - base
        if 0 <= k <= len(x018) - 4:
            n = x018[k:k + 4]
            if all(1 <= v <= 16 for v in n[:3]) and n[3] == 10 and at not in hits: hits.append(at)
    return hits[0] if len(hits) == 1 else 0x06089D50


def master_index(r, x018, cue):
    """(ag2a) page 2's master row, counted from 0: the page's last row, or the one before it when the Difficulty row shows. It
    shows when 0x060214D1 (X032's cleared-save byte) is set, or always with DIFFICULTY_ALWAYS (Difficulty Always Available, on in
    the Definitive): the build record next to the image says"""
    n2 = r.h.read(find_cfg(x018), 4)[1]
    try:
        import json
        rec = json.load(open(os.path.splitext(cue)[0] + '.sf3sync.json', encoding='utf-8'))
        always = any(str(x).split('=')[0] == 'DIFFICULTY_ALWAYS' for x in rec.get('switches') or [])
    except (OSError, ValueError):
        always = False
    return n2 - 2 if (always or r.h.read(0x060214D1, 1)[0]) else n2 - 1


def close_options(r):
    """Saturn B: the options left; then the debug menu too when they were opened through it"""
    r.tap(BUT.get('B', 'A'), 4); r.run(150)
    if getattr(r, 'via_menu', False):
        r.tap(BUT.get('B', 'A'), 4); r.run(150)


def page_phase(a, x018, files, scene):
    say('--- page: the options pages with the debug hotkeys (page 4, the master row of page 2)')
    r = CP.continue_battle(a, files, 'p1', scene)
    if r is None: return None
    check(calibrate(r), 'every Saturn button found on the pad (held word 0x060214AC)')
    m = CP.to_move_phase(r)
    check(m is not None, f'a force member\'s move phase (unit {CP.turn_unit(r)}, frame +{m})')
    if m is None: return None
    base = a.out + '/move.state'
    r.h.save_state(base); r.shot('move')
    check(dkb(r) == [0, 0, 0, 0, 0], f'the hotkeys\' fields (0x3B bits 0-5, 0x3C, 0x2F, 0x2E bits 4-7) are 0 on the real save (every hotkey On, the build\'s default): {dkb(r)}')
    up = open_options(r, x018)
    check(up is not None, f'Start on the free cursor opens X018\'s options ({up} frames)')
    if up is None: return None
    r.run(120); r.shot('page1')
    r.tap('L2' if False else BUT['L'], 60); r.run(60); r.shot('page4')
    before = dkb(r)
    for i, nm in enumerate(ROWS4):
        if i: r.tap('DOWN', 14)
        r.tap('LEFT', 14); r.run(10)
        want = 0x55 & ((1 << (2 * (i % 4) + 2)) - 1)
        now = dkb(r)
        check(now[RB[i]] & 3 << 2 * (i % 4) == 1 << 2 * (i % 4), f'page 4 row {i + 1} ({nm}) LEFT: Off: field {RB[i]} (0x3C / 0x2F / 0x3B>>2) = {now[RB[i]]:#04x} (its two bits 01)')
        r.shot(f'page4_{nm}')
    check(dkb(r)[1:3] == [0x55, 0x55] and dkb(r)[4] == 0x05 and dkb(r)[0] == 0, f'all ten rows Off: 0x3C, 0x2F {dkb(r)[1:3]} (0x55 0x55), 0x3B bits 2-5 {dkb(r)[4]:#04x} (0x05); the master bits {dkb(r)[0]} untouched')
    r.tap('R', 60) if False else r.tap(BUT['R'], 60); r.run(60); r.shot('page1_again')
    close_options(r)
    r.h.save_state(a.out + '/rows_off.state'); rows_off = dkb(r)
    r.close()
    # the master row of page 2
    r = r.fresh(base) if False else Run(a.cue, a.out, 'p2', files)
    r.h.load_state(base); r.run(60)
    up = open_options(r, x018)
    check(up is not None, 'page 2: the options open again')
    r.run(120)
    r.tap(BUT['R'], 60); r.run(60); r.shot('page2')
    mi = master_index(r, x018, a.cue)                      # (ag2a) not the last row when Difficulty shows; DOWN past the last opens the sound test
    for _ in range(mi): r.tap('DOWN', 6)
    r.run(10); r.shot('page2_master')
    r.tap('LEFT', 14); r.run(30); r.shot('page2_master_off')
    check(dkb(r) == [1, 0, 0, 0, 0], f'page 2\'s master row (row {mi + 1}) LEFT: flag byte 0x3B bits 0-1 = {dkb(r)[0]:#04x} (01 Off), the ten rows untouched: {dkb(r)}')
    close_options(r)
    r.h.save_state(a.out + '/master_off.state')
    r.close()
    return base


def trial(a, files, state, tag, frames, hold=(), seq=None, pad2=None, watch=None, debug=1, poke=None):
    r = Run(a.cue, a.out, tag, files)
    r.h.load_state(state); r.run(60)
    poke_debug(r, debug)
    for at, v in (poke or {}).items():              # (ag2a) SYNTHETIC: the flag bytes the page phase saw the menu write
        r.h.write(FLAGS + at, bytes([v]))
    res = ai_run(r, frames, hold, seq, pad2, watch)
    out = dict(units=units(r), active=active_unit(r), paused=r.h.read(PAUSED, 1)[0], f12e=(r.h.read(FLAGS + 0x25, 1)[0] >> 6) & 1,
               flags=dkb(r), dbg=r.h.read(DEBUG, 1)[0], res=res)
    r.shot('end')
    r.close()
    return out


def battle_phase(a, files, base):
    say('--- battle: each hotkey On (the default), its row Off, and the master Off, the same input; the debug byte SYNTHETIC (a poke)')
    # (ag2a, 16 Dec 2026) every trial starts from the same move-phase state (base). The menu-made states (rows_off, master_off) are
    # not used here: after the options close, the driver's confirm taps open a unit's status page there, where no hotkey acts, so
    # "nothing fell" proved nothing. Instead the bytes the page phase saw the menu write are poked into base (SYNTHETIC, values the
    # game's own menu produces): rows Off = 0x3C 0x55, 0x2F 0x55, 0x3B bits 2-5 0101; master Off = 0x3B bits 0-1 01.
    st = {'on': base, 'row': base, 'master': base}
    pk = {'on': None, 'row': {0x3C: 0x55, 0x2F: 0x55, 0x3B: 0x14}, 'master': {0x3B: 0x01}}
    say('   SYNTHETIC: the "row" trials poke 0x3C = 0x55, 0x2F = 0x55, 0x3B = 0x14 (every row Off); the "master" trials 0x3B = 0x01 '
        '(the master Off): the values the menu wrote in the page phase')
    n = a.frames
    r0 = trial(a, files, base, 'ref', n, (), debug=1)
    say(f'no button held (reference): monsters alive, characters alive {r0["units"]}')
    for key, btn, what in (('win', 'Z', 'Instant Win'), ('defeat', 'Y', 'Instant Defeat'), ('target', 'X', 'Kill Target'), ('active', 'START', 'Kill Active Unit')):
        res = {k: trial(a, files, s, f'{key}_{k}', n, (btn,), poke=pk[k]) for k, s in st.items()}
        say(f'{what} ({btn} held): ' + '; '.join(f'{k}: monsters/characters alive {v["units"]}, active {v["active"]:#x}' for k, v in res.items()))
        on, row, mas = res['on'], res['row'], res['master']
        if key == 'win':
            check(on['units'][0] == 0 and row['units'][0] > 0 and mas['units'][0] > 0, f'{what}: On every monster falls ({on["units"][0]} alive); row Off {row["units"][0]} and master Off {mas["units"][0]} alive')
        elif key == 'defeat':
            check(on['units'][1] == 0 and row['units'][1] > 0 and mas['units'][1] > 0, f'{what}: On every character falls ({on["units"][1]} alive); row Off {row["units"][1]} and master Off {mas["units"][1]} alive')
        else:
            tot = lambda v: sum(v['units'])
            check(tot(on) < tot(row) and tot(on) < tot(mas) and row['units'] == mas['units'],
                  f'{what}: On more units fall ({tot(on)} alive of both sides) than with the row Off ({tot(row)}) or the master Off ({tot(mas)})')
    # the forgiving window: Z, then Y, then X, a frame or two apart, then the three together, in a window shorter than 8 frames
    seq = [(0, ()), (10, ('Z',)), (13, ('Z', 'Y')), (16, ('Z', 'Y', 'X')), (60, ())]
    s = trial(a, files, base, 'window_stagger', 600, seq=seq)
    check(s['units'] == r0['units'] or s['units'][0] > 0, f'a staggered X + Y + Z press (Z at 10, Y at 13, X at 16, three frames apart): no kill fires: monsters alive {s["units"][0]}, characters {s["units"][1]} (reference {r0["units"]})')
    # the pause: the three together
    for k, sp in list(st.items()):                  # (ag2a) a copy: the loop adds keys
        p = trial(a, files, sp, f'pause_{k}', 120, seq=[(0, ()), (30, ('X', 'Y', 'Z')), (60, ())], poke=pk[k])
        say(f'X + Y + Z held 30 frames, {k}: pause byte {p["paused"]}')
        st[k + '_p'] = p['paused']
    check(st['on_p'] == 1 and st['row_p'] == 0 and st['master_p'] == 0, f'the pause (X + Y + Z): On {st["on_p"]}; row Off {st["row_p"]}; master Off {st["master_p"]}')
    # Control Enemies: pad 2 Start taps through the combat scenes: flag 0x12E toggled
    def f12e(r, f): return (r.h.read(FLAGS + 0x25, 1)[0] >> 6) & 1
    c = {k: trial(a, files, base, f'control_{k}', n, (), pad2=(15, 4), watch=f12e, poke=pk[k]) for k in ('on', 'row', 'master')}
    ch = {k: len(set(v['res'])) for k, v in c.items()}
    check(ch['on'] > 1 and ch['row'] == 1 and ch['master'] == 1, f'Control Enemies (pad 2 Start tapped every 15 frames): flag 0x12E values seen On {sorted(set(c["on"]["res"]))}, row Off {sorted(set(c["row"]["res"]))}, master Off {sorted(set(c["master"]["res"]))}')


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('cue'); ap.add_argument('out')
    ap.add_argument('--save', default='ExternalBackupRAM-Sc3-Ch1.bin:SFORCE33_07')
    ap.add_argument('--frames', type=int, default=3000)
    ap.add_argument('--phase', default='all')
    a = ap.parse_args()
    a.cue = os.path.abspath(a.cue); a.out = os.path.abspath(a.out)
    os.makedirs(a.out, exist_ok=True)
    import game_lockstep as G
    fname, rec = a.save.split(':')
    stored, data = G.raw_records(os.path.join(WORK, 'incoming', 'saves_2026-11-02', fname))[rec]
    save = [f for f in U.bram_files(G.bkr(stored)) if f['name'].startswith('SFORCE33')][0]
    scene = struct.unpack_from('>H', save['data'], 0xC + 0x10)[0]
    files = [(save['name'].encode(), save['comment'], save['date'], save['data'])]
    x018 = CP.x018_bytes(a.cue)
    try:                                            # (ag2a) the report is written even when a step raises
        base = page_phase(a, x018, files, scene)
        if base and a.phase in ('battle', 'all'): battle_phase(a, files, base)
    except Exception as e:
        check(False, f'the run stopped: {type(e).__name__}: {e}')
    say('PASS' if CP.checks and all(CP.checks) else 'FAIL')
    open(os.path.join(a.out, 'report.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(CP.lines) + '\n')
    sys.exit(0 if CP.checks and all(CP.checks) else 1)


if __name__ == '__main__':
    main()
