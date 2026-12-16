"""Difficulty Config in real play (dfc1, 16 Dec 2026; config_page.h CFG_FB_DC1-5, x018.c's Difficulty page, banks.c BANK_KEEP_TAIL) on
the all-in-one Definitive built the owner's way with the item (build.py definitive --developer --enable difficulty-config, the
owner's plan, the item Debug menu: with Retail debug mode Start opens the debug menu, whose row 8, Cfg, opens the options).

    python -I emu/dcfg_play.py IMAGE.cue OUT --phase battle [--save NAME:REC]
    python -I emu/dcfg_play.py IMAGE.cue OUT --phase set --from STATE --layer-map BANKS_MAP_H
    python -I emu/dcfg_play.py IMAGE.cue OUT --phase check --from STATE --layer-map BANKS_MAP_H

battle: the owner's real Scenario 3 save (default Ch1 SFORCE33_07, a battle) Continued; a force member's move phase; Start on the
   free cursor opens the options; L: the last page, Difficulty; the rows changed (STEPS: the AI row to Custom, All Stats one step
   right, then single rows left or right), after every press the five bytes 0x1FB-0x1FF and the difficulty flags 0x11C / 0x11D
   (flag byte 0x23 bits 4-5) compared with the row model (x018_cfg_store: a field holds its slider position XOR its default; the
   AI row's Custom is Standard's flags and bit 3 of 0x1FF; All Stats moves the five percent rows and stores nothing of its own);
   the options left; the game saved from the battle map's menu (Save over the file: the all-in-one's memory is full with the
   owner's file), a power cycle (the memory out of the core, a new core) and Continue: the bytes as set; the options opened again
   on the Difficulty page (a screenshot, then one with the cursor on each row: its help line at the top) and left: nothing written.
set: from STATE (a state of emu/sync_run.py's run of the Synchronology, saved at a switch): confirm tapped, and every 300 frames
   Saturn B then Start, until Start opens the options (the player has control in a field); the same changes; the options left;
   OUT/set.state and OUT/set.json (the five bytes, the flags, the campaign's bank).
check: from STATE (sync_run's state at the next switch, its run continued from set.state): the five bytes as set.json has them,
   the campaign's bank another scenario's and the story flags swapped (flag bytes 0x80-0x1FA differ from set.json's); then the
   options opened in that scenario's field: the Difficulty page (a screenshot), left with nothing written.
Writes OUT/report_PHASE.txt and screenshots; exit 0 when every check passes. SYNTHETIC parts are labelled in the report (none in this
script; sync_run's guide logs its own aids)."""
import os, sys, re, json, struct, argparse
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'tools'))
for _d in ('data', 'disc', 'text'): sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'tools', _d))
from paths import WORK
import save_unified as U
import config_page_play as CP
from config_page_play import say, check
import debug_hotkeys_play as D

FLAGS, DC, DIFF_BYTE = 0x06030FA0, 0x1FB, 0x23
C_BANK = 1                                              # the campaign block's active bank (banks.h BankCampaign +1)
# the digital pad as Beetle maps it (libretro_host.py): RetroPad B -> Saturn A, A -> B, R -> C, Y -> X, X -> Y, L -> Z, L2 -> L, R2 -> R
D.BUT.update({'A': 'B', 'B': 'A', 'C': 'R', 'X': 'Y', 'Y': 'X', 'Z': 'L', 'L': 'L2', 'R': 'R2', 'START': 'START'})
ROWS = ['ai', 'all', 'hp', 'mp', 'atk', 'def', 'agi', 'luck', 'move', 'hpreg', 'mpreg']    # x018.c OPR_DCFG
FIELD = {'hp': (0, 0, 4, 15, 5), 'mp': (0, 4, 4, 15, 5), 'atk': (1, 0, 4, 15, 5), 'def': (1, 4, 4, 15, 5), 'agi': (2, 0, 4, 15, 5),
         'luck': (2, 4, 4, 10, 5), 'move': (3, 0, 4, 10, 5), 'hpreg': (3, 4, 3, 5, 0), 'mpreg': (4, 0, 3, 5, 0)}
#        row: (byte from 0x1FB, shift, width, last position, default position)   (config_page.h CFG_F_DC_*, CFG_DC_LAST_*/DEF_*)
PCT = ['hp', 'mp', 'atk', 'def', 'agi']                 # All Stats' five rows
CUSTOM = 8                                              # CFG_DC_CUSTOM, bit 3 of 0x1FF
STEPS = [('ai', 'RIGHT', 0), ('all', 'RIGHT', 1), ('hp', 'RIGHT', 2), ('mp', 'LEFT', 3), ('def', 'LEFT', 1), ('luck', 'LEFT', 1),
         ('move', 'RIGHT', 2), ('hpreg', 'RIGHT', 3), ('mpreg', 'RIGHT', 1)]     # (the AI row: to Custom, however many presses)


class Model:
    """the Difficulty page's values as x018_cfg_open reads them, and the bytes x018_cfg_store makes of them"""
    def __init__(self, b, diff_byte, swap):
        self.swap = swap
        self.pos = {k: ((b[i] >> sh) & ((1 << w) - 1)) ^ d for k, (i, sh, w, last, d) in FIELD.items()}
        x = diff_byte >> 4 & 3
        self.ai = 4 if b[4] & CUSTOM else ((x >> 1 | x << 1) & 3 if swap else x)
        self.diff_byte = diff_byte

    def press(self, row, button):
        step = 1 if button == 'RIGHT' else -1
        if row == 'ai':
            self.ai = min(max(self.ai + step, 0), 4)
        elif row == 'all':
            for k in PCT:
                nv = self.pos[k] + step
                if 0 <= nv <= FIELD[k][3]: self.pos[k] = nv
        else:
            self.pos[row] = min(max(self.pos[row] + step, 0), FIELD[row][3])

    def bytes5(self):
        b = [0] * 5
        for k, (i, sh, w, last, d) in FIELD.items(): b[i] |= (self.pos[k] ^ d) << sh
        if self.ai == 4: b[4] |= CUSTOM
        return b

    def diff(self):
        x = 0 if self.ai == 4 else self.ai
        if self.swap: x = (x >> 1 | x << 1) & 3
        return (self.diff_byte & ~0x30) | x << 4


def five(r):
    return list(r.h.read(FLAGS + DC, 5))


def record_switches(cue):
    try:
        return {str(x).split('=')[0] for x in json.load(open(os.path.splitext(cue)[0] + '.sf3sync.json', encoding='utf-8')).get('switches') or []}
    except (OSError, ValueError):
        return set()


def campaign_bank(r, layer_map):
    m = re.search(r'BANKSYM_bank_campaign\s+0x([0-9A-Fa-f]+)', open(layer_map, encoding='utf-8').read())
    return r.h.read(int(m.group(1), 16) + C_BANK, 1)[0] if m else None


def via_menu(r):
    """(debug_hotkeys_play.open_options' second half) with the debug byte set and the debug menu's button On, Start opened the debug
    menu: its row 8, Cfg, chosen: the options"""
    r.via_menu = bool(r.h.read(D.DEBUG, 1)[0] and D.menu_row_on(r))
    if r.via_menu:
        r.run(120); r.shot('debug_menu')
        for _ in range(8): r.tap('DOWN', 10)
        r.run(20); r.tap(D.BUT['A'], 4); r.run(150)
        say('   Start opened the debug menu (Retail debug mode, its button On): row 8, Cfg, chosen: the options')


def field_open(r, x018, limit=60000):
    """confirm tapped (dialogue, cutscenes) and every 300 frames Saturn B (a field menu closed) then Start, until X018 comes up: the
    player has control in a field. Returns the frames it took, or None"""
    for f in range(0, limit, 300):
        for t in range(240):
            r.run(1, ('B',) if t % 40 in range(20, 24) else ())
        r.tap(D.BUT['B'], 30)
        r.tap('START', 4)
        up = CP.wait_x018(r, x018, limit=400)
        if up is not None:
            via_menu(r)
            return f + up
    return None


def difficulty_page(r, model, tag):
    """L from page 1: the last page, Difficulty; the STEPS, each press checked against the model. Returns the bytes after"""
    b0 = five(r)
    r.run(120); r.shot(f'{tag}_page1')
    r.tap(D.BUT['L'], 60); r.run(30); r.shot(f'{tag}_difficulty')
    check(five(r) == b0, f'{tag}: L opens the last page, Difficulty; nothing written on opening ({fmt(b0)})')
    cur = 0
    for row, button, n in STEPS:
        k = ROWS.index(row)
        while cur < k: r.tap('DOWN', 14); cur += 1
        if row == 'ai': n = 4 - model.ai
        for _ in range(n):
            r.tap(button, 20)
            model.press(row, button)
        r.run(20)
        got, want = five(r), model.bytes5()
        gd = r.h.read(FLAGS + DIFF_BYTE, 1)[0]
        ok = got == want and gd == model.diff()
        check(ok, f'{tag}: {row} {button} x{n}: 0x1FB-0x1FF {fmt(got)} (model {fmt(want)}), flag byte 0x23 {gd:#04x} (model {model.diff():#04x})')
        if row in ('ai', 'all', 'mpreg'): r.shot(f'{tag}_{row}')
    r.shot(f'{tag}_set')
    check(not (five(r)[4] & 0xF0) and not (five(r)[3] & 0x80), f'{tag}: bits 4-7 of 0x1FF and bit 7 of 0x1FE clear (All Stats\' knob never '
          f'stored; flag 0xFFF, the warp tables\' "no guard" flag, clear): {five(r)[4]:#04x} {five(r)[3]:#04x}')
    return five(r)


def fmt(b):
    return ' '.join(f'{x:02x}' for x in b)


def leave(r):
    D.close_options(r)
    r.run(60)


def phase_battle(a, x018, swap):
    import game_lockstep as G
    fname, rec = a.save.split(':')
    stored, data = G.raw_records(os.path.join(WORK, 'incoming', 'saves_2026-11-02', fname))[rec]
    save = [f for f in U.bram_files(G.bkr(stored)) if f['name'].startswith('SFORCE33')][0]
    scene = struct.unpack_from('>H', save['data'], 0xC + 0x10)[0]
    sv = list(save['data'][0x1AC + DC:0x1AC + DC + 5])
    say(f'--- battle: the owner\'s real save {fname} {rec} (scene {scene}); its flag bytes 0x1FB-0x1FF {fmt(sv)}')
    check(sv == [0] * 5, 'the owner\'s save holds 0 in the five bytes (an original save: every value the default)')
    files = [(save['name'].encode(), save['comment'], save['date'], save['data'])]
    r = CP.continue_battle(a, files, 'b1', scene)
    if r is None: return
    check(five(r) == [0] * 5, f'Continued: the five bytes 0 in the game ({fmt(five(r))})')
    m = CP.to_move_phase(r)
    check(m is not None, f'a force member\'s move phase (unit {CP.turn_unit(r)}, frame +{m})')
    if m is None: return
    r.tap(D.BUT['B'], 30); r.tap('START', 4)
    up = CP.wait_x018(r, x018)
    check(up is not None, f'Start on the free cursor opens X018 ({up} frames)')
    if up is None: return
    via_menu(r)
    model = Model(five(r), r.h.read(FLAGS + DIFF_BYTE, 1)[0], swap)
    say(f'the page\'s starting values: AI row {model.ai}, positions {model.pos}')
    got = difficulty_page(r, model, 'b1')
    leave(r)
    check(five(r) == got, f'the options left: the bytes kept ({fmt(five(r))})')
    r.tap('R', 30); r.run(60); r.tap('A', 30); r.run(60)         # (as config_page_play / options2a_play before the map menu)
    x032 = CP.module_bytes(a.cue, 'X032.BIN')
    before = {n: f_['data'] for n, f_ in r.bram().items()}
    saved = CP.save_from_map_menu(r, before, x032, over=True)
    check(saved, 'the battle map menu\'s Save wrote the save file (Save over the owner\'s file: the memory is full)')
    if not saved: r.close(); return
    files_now = r.bram()
    sf = [f for n, f in files_now.items() if n.startswith(('SFORCE33', 'SF3DEF'))]
    for f in sf:
        say(f'   the save file {f["name"]}: {len(f["data"])} bytes; flag bytes 0x1FB-0x1FF in it {fmt(f["data"][0x1AC + DC:0x1AC + DC + 5])}')
    check(any(list(f['data'][0x1AC + DC:0x1AC + DC + 5]) == got for f in sf), 'the save file holds the five bytes as set (+0x3A7-+0x3AB)')
    raw = r.bram_raw(); r.close()
    say('--- a power cycle (the memory out of the core, a new core) and Continue')
    r = CP.continue_battle(a, [], 'b2', scene, raw)
    if r is None: return
    check(five(r) == got, f'after the power cycle and Continue: the five bytes as set ({fmt(five(r))}; set {fmt(got)})')
    m = CP.to_move_phase(r)
    check(m is not None, f'b2: a force member\'s move phase (unit {CP.turn_unit(r)})')
    if m is not None:
        r.tap(D.BUT['B'], 30); r.tap('START', 4)
        up = CP.wait_x018(r, x018)
        check(up is not None, f'b2: the options open again ({up} frames)')
        if up is not None:
            via_menu(r)
            r.run(120); r.tap(D.BUT['L'], 60); r.run(60); r.shot('b2_difficulty_reloaded')
            check(five(r) == got, f'b2: the Difficulty page opened: nothing written ({fmt(five(r))})')
            for k in range(1, len(ROWS)):               # (each row's help line at the top: a screenshot each, b2_row_NN)
                r.tap('DOWN', 14); r.run(20); r.shot(f'b2_row_{k:02d}_{ROWS[k]}')
            check(five(r) == got, f'b2: the cursor down the page\'s rows: nothing written ({fmt(five(r))})')
            leave(r)
            check(five(r) == got, f'b2: the options left: nothing written ({fmt(five(r))})')
    r.close()


def run_from(a, tag):
    r = CP.Run(a.cue, a.out, tag)
    r.h.load_state(open(a.start, 'rb').read())
    r.run(60)
    return r


def phase_set(a, x018, swap):
    say(f'--- set: from {a.start} (sync_run\'s state at a switch)')
    r = run_from(a, 's1')
    bank = campaign_bank(r, a.layer_map)
    say(f'the campaign\'s bank {bank}, scene {r.where()}; the five bytes {fmt(five(r))}')
    up = field_open(r, x018)
    check(up is not None, f'the player has control: Start in the field opens X018 ({up} frames)')
    if up is None: r.close(); return
    say(f'   in scene {r.where()}')
    model = Model(five(r), r.h.read(FLAGS + DIFF_BYTE, 1)[0], swap)
    got = difficulty_page(r, model, 's1')
    leave(r)
    check(five(r) == got, f'the options left: the bytes kept ({fmt(five(r))})')
    r.run(120)
    st = os.path.join(a.out, 'set.state'); r.h.save_state(st)
    json.dump({'five': got, 'flags': r.h.read(FLAGS, 0x200).hex(), 'bank': bank, 'where': r.where()},
              open(os.path.join(a.out, 'set.json'), 'w'), indent=1)
    say(f'wrote {st} and set.json (bank {bank})')
    r.close()


def phase_check(a, x018):
    s = json.load(open(os.path.join(a.out, 'set.json')))
    say(f'--- check: from {a.start} (sync_run\'s state at the next switch, its run continued from set.state)')
    r = run_from(a, 's2')
    bank = campaign_bank(r, a.layer_map)
    fl = r.h.read(FLAGS, 0x200); old = bytes.fromhex(s['flags'])
    diff = [k for k in range(0x80, DC) if fl[k] != old[k]]
    say(f'the campaign\'s bank {bank} (set in bank {s["bank"]}), scene {r.where()}')
    check(bank is not None and bank != s['bank'], f'the switch went into another scenario\'s bank ({s["bank"]} -> {bank})')
    check(len(diff) > 0, f'the story flags swapped: {len(diff)} of flag bytes 0x80-0x1FA differ from the set state\'s')
    check(five(r) == s['five'], f'the five bytes kept across the switch: {fmt(five(r))} (set {fmt(s["five"])})')
    up = field_open(r, x018)
    check(up is not None, f'Start in the field opens X018 ({up} frames)')
    if up is not None:
        say(f'   in scene {r.where()}')
        r.run(120); r.tap(D.BUT['L'], 60); r.run(60); r.shot('s2_difficulty_after_switch')
        check(five(r) == s['five'], f'the Difficulty page opened in the other scenario: nothing written ({fmt(five(r))})')
        leave(r)
        check(five(r) == s['five'], f'the options left: nothing written ({fmt(five(r))})')
    r.close()


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('cue'); ap.add_argument('out')
    ap.add_argument('--phase', choices=('battle', 'set', 'check'), required=True)
    ap.add_argument('--save', default='ExternalBackupRAM-Sc3-Ch1.bin:SFORCE33_07')
    ap.add_argument('--from', dest='start'); ap.add_argument('--layer-map')
    a = ap.parse_args()
    a.cue = os.path.abspath(a.cue); a.out = os.path.abspath(a.out)
    os.makedirs(a.out, exist_ok=True)
    sw = record_switches(a.cue)
    say(f'image {a.cue}: DIFFICULTY_CONFIG {"DIFFICULTY_CONFIG" in sw}, FIX_DIFFICULTY_ORDER {"FIX_DIFFICULTY_ORDER" in sw}, '
        f'RETAIL_DEBUG {"RETAIL_DEBUG" in sw or "DEBUG_ROOM" in sw}')
    check('DIFFICULTY_CONFIG' in sw, 'the image\'s build record has DIFFICULTY_CONFIG')
    x018 = CP.x018_bytes(a.cue)
    swap = 'FIX_DIFFICULTY_ORDER' in sw
    if a.phase == 'battle': phase_battle(a, x018, swap)
    elif a.phase == 'set': phase_set(a, x018, swap)
    else: phase_check(a, x018)
    ok = bool(CP.checks) and all(CP.checks)
    say('PASS' if ok else 'FAIL')
    open(os.path.join(a.out, f'report_{a.phase}.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(CP.lines) + '\n')
    sys.exit(0 if ok else 1)


if __name__ == '__main__':
    main()
