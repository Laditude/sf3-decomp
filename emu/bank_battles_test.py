"""Per-bank battle numbering (OPT_BANK_BATTLES, docs/SCENARIO_BANKS.md section 15): the scenario layer's bank switch
run in sh2emu on a state of S3's engine, with the layer built by tools/decomp/banks_build.py written in.

    python -I emu/bank_battles_test.py LAYER_DIR STATE [--expect off|1|2]

LAYER_DIR holds the layer's _BANKL.BIN and layer.map (banks_build.py layer's output, e.g. <BANKS_DIR>/layer/S2); STATE
a state where X002 is resident (any field or battle state of the engine: the layer is written over whatever is at
0x06024620). --expect: the layer's switch value (default: from the campaign block's size in layer.txt).

SYNTHETIC throughout, labelled so: four banks are given bank files the test makes (1ST's part read, 0x06012510, answers a
BankFile head for the bank whose file id is asked: no scene rows, no swaps, the first game-state bytes of each bank and
one shared flag, 0x386); the layer's file ids (bank_file_ids) are set to those files. Then, as the cut would:
  S1's bank (1) entered from bank 0; battle 5 "won in 7 rounds" there (flag 0x385, game state +0x120 + 5 = 7, as X007's
  battle end writes them), battle 7 won (0x387), story flag 0x500, the shared won flag 0x386;
  S2's bank (2) entered: its first entry; battle 5 won in 3 rounds there, story flag 0x501;
  back to bank 1, then to bank 2 again: each bank's flags, rounds and game-state bytes read back;
  the Bestiary's read (X002 export 12, 0x0602A090, the call bestiary.c makes for "met": flag 0x380 + a battle's id) of
  0x385 and 0x387 in each bank;
  the campaign block's round trip as a save would carry it (the block, the flags and the game state copied, the layer
  reset and the live tables wiped, the copies put back as X002's load does, bank_after_load(block)), then bank 1 again.
Expected: with the switch (1 or 2) every bank keeps its own won flags (2: and rounds); off, the won flags and rounds are
one table for all banks (bank 2 sees bank 1's battle 7, and its rounds overwrite bank 1's). Prints PASS or FAIL lines;
exit 1 on a failure."""
import os, re, sys, struct, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from beetle import load                                     # noqa: E402
from harness import COMMON_STUBS                            # noqa: E402

LAYER_ADDR = 0x06024620
GSP, FLAGS = 0x0602A054, 0x06030FA0
LOAD_AT = 0x06012510                                        # 1ST: part of a file read now (id, to, offset, bytes)
X002_FLAG = 0x0602A090                                      # X002 export 12: a flag's value
FILE_ID = {0x0F70 + b: b for b in range(4)}                 # the test's bank files
FIRST = {0: (0, 3, 3, 0), 1: (0, 1, 1, 0), 2: (20, 2, 2, 0), 3: (0, 3, 3, 0)}   # each bank's first game-state bytes
SHARED = [0x386]


def syms(path):
    out = {}
    for ln in open(path, encoding='utf-8'):
        p = ln.split()
        if len(p) == 3 and p[2].startswith('_'): out[p[2][1:]] = int(p[0], 16)
    return out


def bank_file(b):
    """a BankFile head (banks.h) for bank b: no rows (X002's own table), no swaps, the shared list at +0x80"""
    h = bytearray(0x100)
    struct.pack_into('>IHBB4BI', h, 0, 0x42414E4B, 1, b, b, *FIRST[b], 0x100)
    struct.pack_into('>H', h, 24, len(SHARED))              # shared
    struct.pack_into('>I', h, 60, 0x80)                     # shared_at
    for k, f in enumerate(SHARED): struct.pack_into('>H', h, 0x80 + 2 * k, f)
    return bytes(h)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('layer'); ap.add_argument('state'); ap.add_argument('--expect', choices=('off', '1', '2'))
    ap.add_argument('--boot', type=int, help='the bank bank_reset leaves active (the layer BANK_BOOT); default: the '
                    'scenario own bank for an S1/S2 layer (own titles, the default since 22 Nov 2026; BANKS_OWN_TITLE=0: 0)')
    a = ap.parse_args()
    S = syms(os.path.join(a.layer, 'layer.map'))
    expect = a.expect
    if not expect:
        m = re.search(r'campaign block (\d+)', open(os.path.join(a.layer, 'layer.txt')).read())
        expect = {'2636': 'off', '2300': '1', '2684': '2'}.get(m.group(1) if m else '', 'off')
    c, _ = load(a.state)
    c.stubs.update(COMMON_STUBS)
    c.write_bytes(LAYER_ADDR, open(os.path.join(a.layer, '_BANKL.BIN'), 'rb').read())
    for b in range(4): c.ww(S['bank_file_ids'] + 2 * b, 0x0F70 + b)

    def load_at(cpu):                                       # the bank file's part, as 1ST would read it
        b = FILE_ID.get(cpu.r[4] & 0xFFFF)
        if b is not None: cpu.write_bytes(cpu.r[5], bank_file(b))
        cpu.r[0] = 0
    c.stubs[LOAD_AT] = load_at
    call = lambda name, *args: c.call(S[name], *args, sp=0x060FF400)
    gs = c.rl(GSP)
    flag = lambda f: (c.rb(FLAGS + (f >> 3)) >> (f & 7)) & 1
    def set_flag(f): c.wb(FLAGS + (f >> 3), c.rb(FLAGS + (f >> 3)) | 1 << (f & 7))
    rounds = lambda i: c.rb(gs + 0x120 + i)
    game = lambda: tuple(c.read_bytes(gs + 0x100, 4))
    fails, lines = [], []
    def check(what, got, want):
        ok = got == want
        lines.append(f'{"ok  " if ok else "FAIL"} {what}: {got}' + ('' if ok else f' (expected {want})'))
        if not ok: fails.append(what)

    call('bank_reset')                                      # bank 0, the campaign cleared
    c.write_bytes(FLAGS + 0x70, bytes(0x190)); c.write_bytes(gs + 0x120, bytes(128))   # a clean start (synthetic)
    boot = a.boot if a.boot is not None else (
        {'S1': 1, 'S2': 2}.get(os.path.basename(os.path.normpath(a.layer)), 0) if os.environ.get('BANKS_OWN_TITLE', '1') != '0' else 0)
    check(f'bank {boot} at the start (BANK_BOOT)', c.rb(S['bank_campaign'] + 1), boot)
    call('bank_enter', 1, 0, 0)                             # S1's bank, first entry
    check('bank 1 entered: its first game-state bytes', game(), FIRST[1])
    set_flag(0x385); c.wb(gs + 0x120 + 5, 7); set_flag(0x387); set_flag(0x500); set_flag(0x386)
    call('bank_enter', 2, 0, 0)                             # S2's bank, first entry
    on, per_rounds = expect != 'off', expect == '2'
    check('bank 2, first entry: battle 5 won (0x385)', flag(0x385), 0 if on else 1)
    check('bank 2, first entry: rounds of battle 5', rounds(5), 0 if per_rounds else 7)
    check('bank 2, first entry: story flag 0x500 (bank 1\'s)', flag(0x500), 0)
    check('bank 2, first entry: the shared won flag 0x386', flag(0x386), 1)
    check('bank 2 entered: its first game-state bytes', game(), FIRST[2])
    set_flag(0x385); c.wb(gs + 0x120 + 5, 3); set_flag(0x501)
    bestiary = lambda f: 1 if call_x002(f) else 0
    def call_x002(f): return c.call(X002_FLAG, f, sp=0x060FF400)
    check('bank 2: the Bestiary\'s read of battle 7 (0x387, won in bank 1 only)', bestiary(0x387), 0 if on else 1)
    call('bank_enter', 1, 0, 0)
    check('bank 1 again: battle 5 won', flag(0x385), 1)
    check('bank 1 again: rounds of battle 5', rounds(5), 7 if per_rounds else 3)
    check('bank 1 again: battle 7 won', flag(0x387), 1)
    check('bank 1 again: story 0x500 / 0x501', (flag(0x500), flag(0x501)), (1, 0))
    check('bank 1 again: its game-state bytes', game(), FIRST[1])
    check('bank 1: the Bestiary\'s read of battle 7', bestiary(0x387), 1)
    call('bank_enter', 2, 0, 0)
    check('bank 2 again: battle 5 won, battle 7', (flag(0x385), flag(0x387)), (1, 0 if on else 1))
    check('bank 2 again: rounds of battle 5', rounds(5), 3)
    check('bank 2 again: story 0x500 / 0x501', (flag(0x500), flag(0x501)), (0, 1))
    check('bank 2 again: its game-state bytes', game(), FIRST[2])
    # the campaign block's round trip, as a save would carry it (the save does not carry the block yet: section 15)
    n = int(re.search(r'campaign block (\d+)', open(os.path.join(a.layer, 'layer.txt')).read()).group(1))
    block, fl, st = c.read_bytes(S['bank_campaign'], n), c.read_bytes(FLAGS, 512), c.read_bytes(gs, 0x1A0)
    call('bank_reset')
    c.write_bytes(FLAGS, bytes(512)); c.write_bytes(gs + 0x100, bytes(0xA0))
    c.write_bytes(FLAGS, fl); c.write_bytes(gs, st)         # X002's load puts the save's flags and game state back
    keep = 0x00280000                                       # (a place for the block's copy: sh2emu's work RAM-L)
    c.write_bytes(keep, block)
    call('bank_after_load', keep, c.rl(gs))
    check('after the round trip: the active bank', c.rb(S['bank_campaign'] + 1), 2)
    call('bank_enter', 1, 0, 0)
    check('after the round trip, bank 1: battle 5, battle 7', (flag(0x385), flag(0x387)), (1, 1))
    check('after the round trip, bank 1: rounds of battle 5', rounds(5), 7 if per_rounds else 3)
    check('after the round trip, bank 1: story 0x500 / 0x501', (flag(0x500), flag(0x501)), (1, 0))
    print(f'SYNTHETIC (test bank files, flags set as X007 writes them): layer {os.path.basename(os.path.normpath(a.layer))}, '
          f'switch {expect}, state {os.path.basename(a.state)}')
    for ln in lines: print('  ' + ln)
    print(('FAIL: ' + ', '.join(fails)) if fails else f'PASS: {len(lines)} checks')
    sys.exit(1 if fails else 0)


if __name__ == '__main__':
    main()
