"""The all-in-one Definitive's debug scene select (x018.c x018_scenes with BANK_ALL: a scenario row; docs/SCENARIO_BANKS.md
17.4) driven with the pad from a field state: each target warped to from the same state, then the scene word, the active
bank and the scene table read.

    python -I emu/debug_scenes_test.py IMAGE.cue STATE OUT_DIR --campaign ADDR [--target BANK:ROW:ENTRY ...] [--cart none]

STATE: a field state where the player has control (banks_s1test base's base.state). ADDR: the layer's campaign block
(BANKSYM_bank_campaign of the build's banks/layer/ALL/banks_map.h; the active bank is its byte + 1).
Each target: the state loaded, debug mode switched on by writing the debug byte 0x06023A1E = 1 (SYNTHETIC: on a retail
game the pad 2 code B + X + Z in Gabriel's room sets it), Start (the options button, which opens the debug menu in debug
mode: X008 x008_field), the menu's first row Scn chosen (RetroPad B = Saturn A); in the scene select DOWN twice (the
scenario row), RIGHT until the target's scenario, DOWN (the scene row), R / L (5) and RIGHT / LEFT (1) to the row, the
entry row and RIGHT to the entry, then B: the warp. Then 1,800 frames: the game state's scene and entry, the active bank,
the scene table X002 reads (0x06030260), the battle id (+0x18: set when X002 reads the row, so the warp happened; a battle
row's must not be 0) and any fault (1ST's error loops, crash_handlers). The menu is closed (RetroPad A, Saturn B) after the
choice: the field takes the exit word only then.
Default targets: S1 field 44.0, S1 battle (its battle 1's row).0, S2 field 54.0, S2 battle 7.0, S3 field 48.0, S3 battle 4.0.
Writes OUT_DIR/debug_scenes.txt and a screenshot a target. Exit status 0 when every target is reached."""
import os, sys, struct, argparse, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from libretro_host import Host, PAD, POKE_CORE
import crash_handlers

GSP, TABLE, S3_TABLE, DEBUG_BYTE, WINDOWS = 0x0602A054, 0x06030260, 0x0602F7D0, 0x06023A1E, 0x0603BEC0
CARTS = {'none': 'None', '4mb': 'Extended RAM (4MB)'}
ROWS = {0: 169, 1: 173, 2: 206}


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('cue'); ap.add_argument('state'); ap.add_argument('out')
    ap.add_argument('--campaign', required=True, type=lambda x: int(x, 0))
    ap.add_argument('--target', action='append', default=[])
    ap.add_argument('--s1-battle-row', type=int, default=None)
    ap.add_argument('--cart', default='none', choices=sorted(CARTS))
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    targets = [tuple(int(x, 0) for x in t.split(':')) for t in a.target] or \
        [(1, 44, 0), (1, a.s1_battle_row if a.s1_battle_row is not None else 8, 0), (2, 54, 0), (2, 7, 0), (0, 48, 0), (0, 4, 0)]
    h = Host(core=POKE_CORE, options={'beetle_saturn_cart': CARTS[a.cart]}, saves=tempfile.mkdtemp(prefix='bram_', dir=os.environ.get('TMP')))
    h.load_game(a.cue)
    blob = open(a.state, 'rb').read()
    lines, bad = [], 0

    def say(t):
        lines.append(t); print(t, flush=True)

    def gs(): return h.r32(GSP)

    def where():
        g = gs()
        return (h.r16(g + 0x10), h.r16(g + 0x12), h.r16(g + 0x18), h.read(a.campaign + 1, 1)[0], h.r32(TABLE))

    def tap(b, n=1, on=4, off=10):
        for _ in range(n):
            h.buttons = {PAD[b]}; h.run(on); h.buttons = set(); h.run(off)

    def windows(): return sum(1 for k in range(12) if h.r32(WINDOWS + 56 * k + 4))
    handlers = None
    for bank, row, entry in targets:
        h.load_state(blob); h.run(2)
        if handlers is None: handlers = crash_handlers.handler_ranges(h.read)
        sc0, en0, _, b0, _ = where()
        h.write(DEBUG_BYTE, b'\x01')
        h.run(10)
        tap('START', 1, 4, 60)
        w1 = windows()
        tap('B', 1, 4, 60)                                   # Scn
        w2 = windows()
        # the scene select starts on the active bank and the current scene: the scenario row, then the scene
        tap('DOWN', 2)
        tap('RIGHT', (bank - b0) % 3)
        tap('DOWN', 1)
        scene = min(sc0, ROWS[bank] - 1)
        d = row - scene
        tap('R2' if d > 0 else 'L2', abs(d) // 5)
        tap('RIGHT' if d > 0 else 'LEFT', abs(d) % 5)
        tap('DOWN', 1)                                       # the entry row (0)
        tap('RIGHT', entry)
        shot = os.path.join(a.out, f'select_b{bank}_r{row}.png')
        try: h.screenshot(shot)
        except Exception: pass
        tap('B', 1, 4, 30)                                   # go (the scene and the exit word set)
        tap('A', 2, 4, 30)                                   # the debug menu closed (Saturn B): the field takes the exit
        fault, seen = None, []
        for f in range(1800):
            h.run(1)
            if f % 30 == 0:
                cur = where()
                if not seen or seen[-1][:2] != cur[:2]: seen.append(cur)
        sc, en, bid, act, table = where()
        try: h.screenshot(os.path.join(a.out, f'after_b{bank}_r{row}.png'))
        except Exception: pass
        h.save_state(os.path.join(a.out, f'after_b{bank}_r{row}.state'))
        import banks_s1test
        pcs = banks_s1test.master_pc(h)
        in_handler = pcs is not None and any(lo <= pcs < hi for lo, hi in list(banks_s1test.CRASH) + handlers)
        battle = (bank, row) in ((1, a.s1_battle_row), (2, 7), (0, 4))
        ok = (sc, en, act) == (row, entry, bank) and (table == S3_TABLE) == (bank == 0) and not in_handler and bool(bid) == battle
        bad += not ok
        say(f'{"OK " if ok else "BAD"} target bank {bank} row {row} entry {entry} (from bank {b0} scene {sc0}.{en0}; debug '
            f'menu windows {w1}, scene select {w2}): scene {sc}.{en}, battle id {bid:#x}, active bank {act}, table {table:08X}'
            + (f', PC {pcs:08X} in a fault handler' if in_handler else '') + f'; scenes seen {[(s[0], s[1], s[3]) for s in seen]}')
    say('SYNTHETIC: debug mode switched on by writing the debug byte; the menu itself driven with the pad')
    say('PASS' if not bad else f'FAIL ({bad})')
    open(os.path.join(a.out, 'debug_scenes.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
