"""The Synchronology's phase-1 switches (docs/SYNC_BATTLES.md "Phase 1"): the scenario layer built with BANK_SYNC run in
sh2emu on a state of S3's engine, over the whole switch table (data/sync/phase1_switches.json), as the cut would run it.

    python -I emu/sync_switch_test.py LAYER_DIR STATE [--table JSON]

LAYER_DIR: the all-in-one's layer with the Synchronology (banks_build.py layer with BANKS_ALL=1 BANKS_SYNC=1: its
_BANKL.BIN, layer.map); STATE: any state where X002 is resident (the layer is written over 0x06024620).

SYNTHETIC throughout, labelled so: the three bank files are the test's (1ST's part read, 0x06012510, answers each with
a BankFile head, its transitions and shared flags written by banks_build.sync_blocks from the table, the first game-state
bytes and the new games: S1 38.1 joins 0, S2 46.1 joins 20, S3 43.4 joins 7, 31, 32, 40, 42); X033 is the test's too
(1ST's file load, 0x060124F4, answers with its start rows, S1's characters 0-20, S2's 0-39, S3's 0-59; its export 0,
0x06078000, is a stand-in that does what x033.c's does to what the layer keeps: each row's character marked in its
record, and noted when that record already had HP (x033_set_class would take it as a promotion: playtest P4), every
name, the version word, gold 500, the options, +0x101/+0x102 3, the play time 0, characters 7, 31, 32, 40 and 42 joined
to force 3). Then:
  the Campaign select's Synchronology (X002's new game armed, scene 0x1F4): the cut's new game in S2's bank;
  every switch of the table in order: the bank plays its stretch (its gold, a depot byte and a story flag 0x700 + the
  switch's number written; S1's stretches set the shared flag 0x412), a later switch's move is tried first and must not
  fire (the chain), then the switch's own move (its scene, then its target, through bank_scene_request as X002's scene
  loop calls it): the bank, scene and entry must be the next stretch's (its resume point, or its new game's start), the
  controlled force, leader and scenario bytes the bank's, the gold, depot byte and story flags the bank's own, the shared
  flag kept; a first entry's new game: its members in its force, the others' kept, X033's rows only for characters in no
  force, those rows' records cleared before it (no record with HP), every other record kept (a force's members', and a
  character in no force whose row the bank's X033 has not: its own scenario's start record), the game state (version
  word, options, play time) and the names kept;
  then a Scenario 2 game from its own new-game portal (after the cut's game): the cut's first switch's move stays a move
  (one scenario: the mode is the portal's, not the last game's).
Prints PASS or FAIL lines; exit 1 on a failure."""
import os, re, sys, json, struct, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(ROOT, 'tools', 'decomp'))
from beetle import load                                     # noqa: E402
from harness import COMMON_STUBS                            # noqa: E402

LAYER_ADDR = 0x06024620
GSP, FLAGS, DEPOT, CHARS = 0x0602A054, 0x06030FA0, 0x060311A0, 0x06033BE0
LOAD_AT, LOAD_FILE, X033, X033_START, FRAMES = 0x06012510, 0x060124F4, 0x06078000, 0x0607D4E6, 0x060214CC
GFS_STOP, GFS_CLOSE = 0x0601A344, 0x06019C98                # banks.c gfs_stop, gfs_close (GFS: wait on the CD block)
X003_PALETTE = 0x060369EC                                    # banks.c bank_x003_palette: X003's export 41 (PWC1)
BANK_FILE = {b: 0x0F70 + b for b in range(4)}               # the test's bank files' ids
X033_FILE = 0x0F7A
FIRST = {0: (7, 3, 3, 0), 1: (0, 1, 1, 0), 2: (20, 2, 2, 0)}
NEW_GAME = {1: (38, 1, 500, 0xF310, X033_FILE, [0]), 2: (46, 1, 500, 0xF321, X033_FILE, [20]),
            0: (43, 4, 500, 0xF331, X033_FILE, [7, 31, 32, 40, 42])}
ROWS = {1: list(range(21)), 2: list(range(31)) + [7] + list(range(32, 40)), 0: list(range(60))}   # X033's start rows by
REC_HP = 0x20                                                # bank (S2's: 31 -> 7); a record's HP (the test's marker)
CHOICE_SYNC = 0x1F4                                          # x002.c BANK_CHOICE_SCENE + 4
SHARED_TEST = 0x412                                          # S1 sets it, S2 reads it (the table's shared list)
DUMMY = 0x1E0                                                # a scene number no table has: no switch leaves it


def syms(path):
    out = {}
    for ln in open(path, encoding='utf-8'):
        p = ln.split()
        if len(p) == 3 and p[2].startswith('_'): out[p[2][1:]] = int(p[0], 16)
    return out


def bank_files(table):
    """{bank: the test's bank file} with the table's transitions and shared flags (banks_build.sync_blocks)"""
    os.environ['BANKS_ALL'] = '1'; os.environ['BANKS_SYNC'] = '1'
    import banks_build as bb
    bb.SYNC_TABLE = table
    j = json.load(open(table, encoding='utf-8'))
    out = {}
    for b in (0, 1, 2):
        trb, ntr, shb, nsh = bb.sync_blocks(b)
        sc, en, gold, ver, x33, joins = NEW_GAME[b]
        ng = struct.pack('>HHIIHB', sc, en, gold, ver, x33, len(joins)) + bytes(joins)
        ptl = struct.pack('>HBBHH', CHOICE_SYNC, j['start']['bank'], 1 | 2, j['start']['scene'], j['start']['entry']) \
            + struct.pack('>HBBHH', 0x1F2, 2, 1, *NEW_GAME[2][:2]) if b == 0 else b''
        o, at = bb.HEAD, {}
        for n, blk in (('portals', ptl), ('transitions', trb), ('shared', shb), ('ng', ng)):
            at[n] = o if blk else 0
            o += len(blk) + (-len(blk) % 4)
        head = bb.bank_head(b, b, FIRST[b], at['ng'], 0, ntr, len(ptl) // 8, 0, nsh, **{k: v for k, v in at.items() if v})
        f = bytearray(head)
        for n, blk in (('portals', ptl), ('transitions', trb), ('shared', shb), ('ng', ng)):
            if blk: f += bytes(at[n] - len(f)) + blk
        f += bytes(-len(f) % 2048)
        # (4 Dec 2026, sy34fix) the all-in-one layer takes a bank file only with its directory's table baked in (1 Dec,
        # bank-dir-in-bank: head dirtab_at, dirtab_n; 0 entries = no bank file): one sector at the end, which load_at
        # below does not copy (the state's own directory stays GFS's table)
        f[bb.HEAD - 8:bb.HEAD] = struct.pack('>II', len(f), 1)
        out[b] = bytes(f) + bytes(2048)
    return out, j


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('layer'); ap.add_argument('state')
    ap.add_argument('--table', default=os.path.join(ROOT, 'data', 'sync', 'phase1_switches.json'))
    a = ap.parse_args()
    S = syms(os.path.join(a.layer, 'layer.map'))
    files, table = bank_files(a.table)
    c, _ = load(a.state)
    c.stubs.update(COMMON_STUBS)
    c.write_bytes(LAYER_ADDR, open(os.path.join(a.layer, '_BANKL.BIN'), 'rb').read())
    for b in range(4): c.ww(S['bank_file_ids'] + 2 * b, BANK_FILE[b])
    by_id = {BANK_FILE[b]: b for b in files}
    seen = {}                                                # the start rows X033's stand-in got, by bank
    twice = {}                                               # the rows whose record already had HP, by bank

    def load_at(cpu):                                       # a bank file's part, as 1ST would read it
        b = by_id.get(cpu.r[4] & 0xFFFF)
        if b is not None and cpu.r[6] == 0:                 # the head and resident part (the directory's table, at its
            cpu.write_bytes(cpu.r[5], files[b][:cpu.r[7]])  # offset: not copied, see bank_files)
        cpu.r[0] = 0
    loading = {}

    def load_file(cpu):                                     # X033's file: its start rows (the bank's own, by the active bank)
        if cpu.r[4] & 0xFFFF == X033_FILE and cpu.r[5] == X033:
            bank = c.rb(S['bank_campaign'] + 1)
            rows = b''.join(bytes([k]) + bytes(31) for k in ROWS[bank]) + b'\xff'
            cpu.write_bytes(X033_START, rows)
            loading['bank'] = bank
        cpu.r[0] = 0

    def x033(cpu):                                          # the stand-in for X033's export 0 (SYNTHETIC)
        g = cpu.rl(GSP)
        ids, p = [], X033_START
        while cpu.rb(p) != 0xFF:
            ids.append(cpu.rb(p)); p += 32
        seen[loading.get('bank')] = ids
        twice[loading.get('bank')] = [k for k in ids if cpu.rb(CHARS + 0xB0 * k + REC_HP)]
        for k in ids:
            cpu.wb(CHARS + 0xB0 * k + 0x13, 0x10 * loading.get('bank', 0) + 1)     # the row's level, marked
            cpu.wb(CHARS + 0xB0 * k + REC_HP, 1)
        for k in range(60): cpu.write_bytes(CHARS + 0xB0 * k, b'XXXXXXXXXXXXXX\0')        # every name
        cpu.wl(g, 0xF331); cpu.wl(g + 12, 500); cpu.wl(g + 4, 0); cpu.wl(g + 8, 0)
        cpu.wb(g + 0x101, 3); cpu.wb(g + 0x102, 3); cpu.wb(g + 0x100, 7); cpu.wb(g + 0xFC, 2); cpu.wb(g + 0xF5, 12)
        cpu.wl(FRAMES, 0)
        for k in (7, 31, 32, 40, 42):
            v = cpu.rb(FLAGS + k // 2)
            cpu.wb(FLAGS + k // 2, (v & 0x0F) | 0x30 if k & 1 else (v & 0xF0) | 3)
        cpu.r[0] = 0
    c.stubs[LOAD_AT] = load_at
    c.stubs[LOAD_FILE] = load_file
    c.stubs[X033] = x033
    # (4 Dec 2026, sy34fix) the all-in-one layer's slots_forget(0, 0) (bank_load_block) closes every load slot with a GFS
    # handle; the walk's states hold half-read slots (switch_02: files 0x555, 0x5CB, 0x23F), and GFS's stop then polls the
    # CD block (HIRQ 0x25890008, CR1-4), which sh2emu reads as 0: bank_reset never returned ("step limit at 0601F7C6").
    # The test has no drive: the stop and close return, and the layer's C still clears the slots
    c.stubs[GFS_STOP] = c.stubs[GFS_CLOSE] = lambda cpu: None
    # (22 Dec 2026, wfd1) a layer with OPT_SCENARIO_COLOURS (PWC1, the owner's plan) reads the chapter's palette when the
    # scenario's colour comes in (bank_scene_request: s1st_load_part of BANK_CHAPTER_IDS[], then X003's export 41). The
    # test has no chapter files (load_at answers its bank files only), so export 41 decompressed what 0x06097040 held
    # (1ST's decompress at 0x06012244, its source 0x5A62B94B) until the step limit ("step limit at 0601234E", the cut's
    # new game). The windows' palette is not what this test checks: export 41 returns
    c.stubs[X003_PALETTE] = lambda cpu: None
    call =lambda name, *args: c.call(S[name], *args, sp=0x060FF400)
    gs = c.rl(GSP)
    flag = lambda f: (c.rb(FLAGS + (f >> 3)) >> (f & 7)) & 1
    def set_flag(f, on=1):
        v = c.rb(FLAGS + (f >> 3))
        c.wb(FLAGS + (f >> 3), v | 1 << (f & 7) if on else v & ~(1 << (f & 7)))
    nib = lambda k: (c.rb(FLAGS + k // 2) >> (4 if k & 1 else 0)) & 15
    bank = lambda: c.rb(S['bank_campaign'] + 1)
    scene = lambda: (c.rw(gs + 0x10), c.rw(gs + 0x12))
    game = lambda: tuple(c.read_bytes(gs + 0x100, 3))
    fails, lines, n_checks = [], [], [0]

    def check(what, got, want):
        ok = got == want; n_checks[0] += 1
        if not ok or len(lines) < 400 or what.startswith('merge'): lines.append(f'{"ok  " if ok else "FAIL"} {what}: {got}' + ('' if ok else f' (expected {want})'))
        if not ok: fails.append(what)

    def request(sc, en):                                    # X002's scene loop: the next scene asked, then the layer
        c.ww(gs + 0x10, sc); c.ww(gs + 0x12, en)
        return call('bank_scene_request')

    # power-on, then the Campaign select's Synchronology: X002's new game in S3's room (S3's X033 has run: every record
    # has HP)
    call('bank_reset')
    c.write_bytes(FLAGS, bytes(0x200)); c.write_bytes(DEPOT, bytes(256))
    for k in range(60):
        c.write_bytes(CHARS + 0xB0 * k, b'Name%02d\0' % k + bytes(8)); c.wb(CHARS + 0xB0 * k + 0x13, 0)
        c.wb(CHARS + 0xB0 * k + REC_HP, 1)
    c.wb(gs + 0xFC, 5); c.wl(FRAMES, 123456)
    call('bank_new_game_arm')
    request(CHOICE_SYNC, 4)
    start = table['start']
    check('the Synchronology\'s new game: bank, scene', (bank(), scene()), (start['bank'], (start['scene'], start['entry'])))
    check('the cut\'s mode (BANK_MODE_CUT)', c.rb(S['bank_campaign'] + 2), 1)
    check('S2\'s force: Medion (20) alone', [k for k in range(60) if nib(k)], [20])
    check('S2\'s game-state bytes', game(), FIRST[2][:3])
    check('S2\'s X033 rows (all, a new game)', seen.get(2), ROWS[2])
    check('S2\'s X033 on cleared records (none with HP)', twice.get(2), [])
    names_ok = all(c.read_bytes(CHARS + 0xB0 * k, 7) == b'Name%02d\0' % k for k in range(60))
    check('the names kept through X033', names_ok, True)
    check('the cut\'s new game: X033\'s game state (its options, play time 0)', (c.rb(gs + 0xFC), c.rl(FRAMES)), (2, 0))
    c.wb(gs + 0xFC, 5); c.wl(FRAMES, 123456)              # the player's option and the play time from here on
    # the stretches and their switches
    want = {2: dict(gold=500, depot=0, flags=set(), at=None)}    # the model: each bank's own as it was left
    left = {}
    played = {2}
    sws = table['switches']
    snaps = {}                                              # (27 Nov 2026) work RAM-H before a switch, by seq
    retry = (table.get('retry') or [None])[0]
    for k, sw in enumerate(sws):
        b = sw['bank_out']
        if retry and k in (retry['group'][0], retry['group'][0] + 3):   # (the waterfall's first switch; before its fourth,
            snaps[k] = c.read_bytes(0x06000000, 0x100000)    # W4: S2 at part A's end, B15 waiting in its record)
        check(f'#{k + 1} before: the bank playing', bank(), b)
        # the stretch: its gold, depot byte and a story flag of its own; S1 sets the shared flag
        c.wl(gs + 0x0C, 1000 * (k + 1) + b); c.wb(DEPOT, k + 1)
        set_flag(0x700 + k)
        if b == 1: set_flag(SHARED_TEST)
        want[b].update(gold=1000 * (k + 1) + b, depot=k + 1)
        want[b]['flags'].add(0x700 + k)
        # the chain: a later switch of this bank tried first must stay a move
        later = next((s for s in sws[k + 1:] if s['bank_out'] == b and s['from'] != sw['from']
                      and not (s.get('armed_with') and s['armed_with'] <= k + 1)), None)   # (one armed early: the fallback's)
        if later and later['to'] != 'any':
            request(DUMMY, 1)                               # (from a scene no switch leaves)
            request(later['from'], 1)
            request(later['to'], 1)
            check(f'#{k + 1}: switch #{later["seq"] + 1}\'s move ({later["from"]} -> {later["to"]}) before its turn: no switch',
                  bank(), b)
        # the switch's own move: its scene, then its target
        to = sw['to'] if sw['to'] != 'any' else sw['from'] + 1
        in_force = {j for j in range(60) if nib(j) & 7}
        marks = {j: c.rb(CHARS + 0xB0 * j + 0x13) for j in range(60)}
        request(DUMMY, 1)
        request(sw['from'], 1)
        en = 3
        request(to, en)
        into = sw['bank_into']
        left[b] = tuple(sw['hold']) if sw.get('hold') else (to, en)   # (phase 3) a held switch: the leaving bank comes back there
        new = into not in played
        if new:
            exp_at = tuple(sw['at'])
            played.add(into)
            want[into] = dict(gold=NEW_GAME[into][2], depot=0, flags=set())
        elif sw['target'] == 'scene':                   # (phase 2) a set place: a line cut's other half
            exp_at = tuple(sw['at'])
        else:
            exp_at = left[into]
        what = f'#{k + 1} {sw["out"]} {sw["from"]} -> {sw["to"]}: into {sw["into"]}'
        check(what + ': bank, scene, entry', (bank(), scene()), (into, exp_at))
        check(what + ': force, leader, scenario', (c.rb(gs + 0x102), c.rb(gs + 0x100), c.rb(gs + 0x101)),
              (FIRST[into][2], FIRST[into][0], FIRST[into][1]))
        check(what + ': its gold and depot', (c.rl(gs + 0x0C), c.rb(DEPOT)), (want[into]['gold'], want[into]['depot']))
        check(what + ': its story flags 0x700-0x77F', {f for f in range(0x700, 0x780) if flag(f)}, want[into]['flags'])
        if any(s['bank_out'] == 1 for s in sws[:k + 1]) and want.get(1, {}).get('flags'):
            check(what + ': the shared flag 0x412 (S1\'s) kept', flag(SHARED_TEST), 1)
        if new:
            sc_, en_, gold, ver, x33, joins = NEW_GAME[into]
            check(what + ': its members in its force', [nib(j) & 7 for j in joins], [FIRST[into][2]] * len(joins))
            check(what + ': the forces\' members still in them', {j for j in in_force if nib(j) & 7} == in_force, True)
            check(what + ': the version word kept (the cut\'s)', c.rl(gs), NEW_GAME[2][3])
            check(what + ': the options and play time kept', (c.rb(gs + 0xFC), c.rl(FRAMES)), (5, 123456))
            check(what + ': the names kept', all(c.read_bytes(CHARS + 0xB0 * j, 7) == b'Name%02d\0' % j for j in range(60)), True)
            rows = [r for r in ROWS[into] if r not in in_force]            # the forces' members left out
            check(what + ': X033\'s rows only for characters in no force', seen.get(into), rows)
            check(what + ': those rows\' records cleared first (none with HP)', twice.get(into), [])
            kept = {j: c.rb(CHARS + 0xB0 * j + 0x13) for j in range(60) if j not in rows}
            check(what + f': every other record kept ({len(kept)}: the forces\' and the rowless)', kept,
                  {j: marks[j] for j in kept})
    # (27 Nov 2026) the waterfall's fallback and retry (docs/SYNC_BATTLES.md "Phase 3"), from the RAM before their switches
    C_RESUME, C_DONE, C_CUT = 20, 36, 58                     # (sync_run.py's offsets of the campaign block)
    camp = S['bank_campaign']
    done_bits = lambda: [8 * i + j for i, v in enumerate(c.read_bytes(camp + C_DONE, 16)) for j in range(8) if v >> j & 1]
    resume = lambda bk: (c.rw(camp + C_RESUME + 4 * bk) - 1, c.rw(camp + C_RESUME + 4 * bk + 2))
    def setbit(k_, on):
        v = c.rb(camp + C_DONE + (k_ >> 3))
        c.wb(camp + C_DONE + (k_ >> 3), v | 1 << (k_ & 7) if on else v & ~(1 << (k_ & 7)))
    end_ram = c.read_bytes(0x06000000, 0x100000)             # (the walk's end: S3 active, for the portal test below)
    if retry:
        first, last = retry['group']
        # the fallback: the switch armed from the first switch on (28 Nov 2026, round 48 WF2 "B)": S1's chapter cut, so
        # S1's chapter end also plays after Medion's part D), then the waterfall's own switches to its end and the next
        fb = next(s for s in sws[first:last + 1] if s.get('armed_with') == first + 1)
        c.write_bytes(0x06000000, snaps[first])
        s2_at = resume(2)
        check(f'fallback: before switch #{first + 1}, S1 playing', bank(), 1)
        request(DUMMY, 1); request(fb['from'], 1); request(fb['to'], 1)
        check(f'fallback: S1 {fb["from"]} -> {fb["to"]} (battle B15 won before its cut): switch #{fb["seq"] + 1} '
              'into S2 at its resume point', (bank(), scene()), (2, s2_at))
        check('fallback: the done bits (switch #{0} set, #{1}-#{2} not)'.format(fb['seq'] + 1, first + 1, fb['seq']),
              [d for d in done_bits() if d >= first], [fb['seq']])
        at_ = {1: tuple(fb['hold']) if fb.get('hold') else (fb['to'], 1), 2: None}
        for nx in sws[fb['seq'] + 1:last + 2]:
            request(DUMMY, 1); request(nx['from'], 1); request(nx['to'] if nx['to'] != 'any' else nx['from'] + 1, 1)
            got = (bank(), scene()) if at_[nx['bank_into']] else (bank(), None)
            check(f'fallback: then switch #{nx["seq"] + 1} ({nx["out"]} {nx["from"]} -> {nx["to"]}) into {nx["into"]} at '
                  f'{at_[nx["bank_into"]] or "its resume point"}', got, (nx['bank_into'], at_[nx['bank_into']]))
            at_[nx['bank_out']] = tuple(nx['hold']) if nx.get('hold') else (nx['to'], 1)
        check('fallback: the done bits after the waterfall\'s end', [d for d in done_bits() if d >= first],
              list(range(fb['seq'], last + 2)))
        # (22 Dec 2026, wfp1: the owner's new order) the waterfall's ends (the table's `ends`, out of the chain), from the RAM
        # before W4 (switch first + 4: S2 at part A's end, S1's B15 waiting in its record)
        ends = {e['name']: e for e in table.get('ends', [])}
        w4 = sws[first + 3]
        ch = sws[first + 4]                                  # S1's scene 97 cut (switch 28), the chain's next after the ends
        if ends:
            # phase 1's order: W4, B15 won first (E1'), B10 won after it (E2'), then scene 97's cut into S2 at 103
            c.write_bytes(0x06000000, snaps[first + 3])
            check(f'ends: before switch #{first + 4} (W4), S2 playing', bank(), 2)
            request(DUMMY, 1); request(w4['from'], 1); request(w4['to'], 1)
            check(f'ends: W4 S2 {w4["from"]} -> {w4["to"]} into S1 at its held point', (bank(), scene()), (1, tuple(sws[first + 2]['hold'])))
            s2_w4 = resume(2)
            check('ends: S2 left at battle B10\'s start (W4\'s target)', s2_w4, (w4['to'], 1))
            e1p, e2p, e1 = ends["E1'"], ends["E2'"], ends['E1']
            request(DUMMY, 1); request(e1p['from'], 1); request(e1p['to'], 1)
            check(f'ends: E1\' S1 {e1p["from"]} -> {e1p["to"]} (B15 won first) into S2 at its resume point', (bank(), scene()), (2, s2_w4))
            check('ends: E1\' leaves S1 at scene 97', resume(1), (e1p['to'], 1))
            check('ends: E1\'s bit set (E1 disarmed with it)', [d for d in done_bits() if d > last and d < 120], [e1p['seq']])
            request(DUMMY, 1); request(e2p['from'], 1); request(e2p['to'], 1)
            check(f'ends: E2\' S2 {e2p["from"]} -> {e2p["to"]} (B10 won after B15) into S1 at 97.1', (bank(), scene()), (1, (e1p['to'], 1)))
            check('ends: S2 left at scene 103', resume(2), (e2p['to'], 1))
            request(DUMMY, 1); request(ch['from'], 1); request(ch['to'], 1)
            check(f'ends: then switch #{ch["seq"] + 1} S1 {ch["from"]} -> {ch["to"]} into S2 at 103.1', (bank(), scene()), (2, (e2p['to'], 1)))
            request(DUMMY, 1); request(e1['from'], 1); request(e1['to'], 1)
            check('ends: S2 16 -> 103 again: no switch (E1 disarmed, E2\' done)', (bank(), scene()[0]), (2, e1['to']))
            # B10 won first (E1, phase 2's alternation; here SYNTHETIC: W4's bit set with S2 still in B10), then B15 lost:
            # X1BTL115's hook keeps B10 won (sync_fall.h: SYNC_FALL_WON, E1's bit), B15 whole again, scene 97's cut into S2 at 103
            c.write_bytes(0x06000000, snaps[first + 3])
            setbit(w4['seq'], 1)
            request(DUMMY, 1); request(e1['from'], 1); request(e1['to'], 1)
            check(f'ends: E1 S2 {e1["from"]} -> {e1["to"]} (B10 won first, SYNTHETIC: W4 marked done in S2) into S1 at its held point',
                  (bank(), scene()), (1, tuple(sws[first + 2]['hold'])))
            bits0 = done_bits()
            # (22 Dec 2026, wfd1) no longer the ambush's cut move S1 20 -> 255 here: since phase 2 that move is the alternation's
            # A1 (SYNC_ALT_S1, armed by W4's bit), so the test's own move fired it into S2 (and the two checks after it failed
            # with it). The game makes no such move after E1: x007_split_alt returns once SYNC_FALL_END1 is set, and the
            # ambush's bank_cut_out(SYNC_CUT_S1_EDMUND) is 0 with its done bit 25 set (banks.h BANK_CUT_NEXT)
            for a_, b_, why in ((20, 98, 'B15 lost: its defeat exit to Vagabond'), (98, 20, 'back to B15'),
                                (20, 97, 'B15 won (whole): E1\' shares E1\'s bit')):
                request(DUMMY, 1); request(a_, 1); request(b_, 1)
                check(f'ends: after E1, S1 {a_} -> {b_} ({why}): no switch', (bank(), scene()[0], done_bits()), (1, b_, bits0))
            request(DUMMY, 1); request(ch['from'], 1); request(ch['to'], 1)
            check(f'ends: after E1, switch #{ch["seq"] + 1} into S2 at 103.1', (bank(), scene()), (2, (e1['to'], 1)))
        # (22 Dec 2026, wfp2) the alternation (the table's `alternation`, out of the chain), from the RAM before W4: a round's
        # end as X007's x007_split_alt makes it (both alternation bits cleared, then the move to 255; SYNTHETIC: the test does
        # what the C does), three rounds each way, then the ends from a round of each (E1 from B10; E1' from B15, then E2')
        alts = {a_['name']: a_ for a_ in table.get('alternation', [])}
        if ends and alts:
            a1, a2 = alts['A1'], alts['A2']
            abits = (a1['seq'], a2['seq'])

            def alt_move(a_):
                for k_ in abits: setbit(k_, 0)
                request(DUMMY, 1); request(a_['from'], 1); request(a_['to'], 1)
            c.write_bytes(0x06000000, snaps[first + 3])
            request(DUMMY, 1); request(a2['from'], 1); request(a2['to'], 1)
            check(f'alternation: before W4, S2 {a2["from"]} -> {a2["to"]}: no switch (A2 armed by W4 only)',
                  (bank(), scene()[0], [d for d in done_bits() if d in abits]), (2, a2['to'], []))
            c.write_bytes(0x06000000, snaps[first + 3])
            request(DUMMY, 1); request(w4['from'], 1); request(w4['to'], 1)
            s2_w4 = resume(2)
            check('alternation: W4 into S1 at B15 (held)', (bank(), scene()), (1, tuple(a1['hold'])))
            for rnd in range(1, 4):
                s1_at, s2_at = resume(1), resume(2)
                alt_move(a1)
                check(f'alternation: round {rnd}: A1 S1 {a1["from"]} -> {a1["to"]} (B15\'s round end) into S2 at its resume point '
                      f'{s2_at}, S1 held at {tuple(a1["hold"])}, bit {a1["seq"]} alone', (bank(), scene(), resume(1),
                      [d for d in done_bits() if d in abits]), (2, s2_at, tuple(a1['hold']), [a1['seq']]))
                if rnd == 1: check('alternation: round 1: B10 from its start (W4\'s target)', scene(), s2_w4)
                alt_move(a2)
                check(f'alternation: round {rnd}: A2 S2 {a2["from"]} -> {a2["to"]} (B10\'s round end) into S1 at B15 {tuple(a1["hold"])}, '
                      f'S2 held at {tuple(a2["hold"])}, bit {a2["seq"]} alone', (bank(), scene(), resume(2),
                      [d for d in done_bits() if d in abits]), (1, tuple(a1['hold']), tuple(a2['hold']), [a2['seq']]))
                if rnd == 2: snaps['alt'] = c.read_bytes(0x06000000, 0x100000)    # (S1 playing B15, B10 held: for E1' below)
            alt_move(a1)
            setbit(a2['seq'], 1)                                 # (a stale bit: X039 clears both before its move)
            request(DUMMY, 1); request(a2['from'], 1); request(a2['to'], 1)
            check(f'alternation: S2 {a2["from"]} -> {a2["to"]} with A2\'s bit set (not cleared first): no switch', (bank(), scene()[0]), (2, a2['to']))
            request(DUMMY, 1); request(e1['from'], 1); request(e1['to'], 1)
            check(f'alternation: E1 S2 {e1["from"]} -> {e1["to"]} (B10 won in its round) into S1 at B15 {tuple(a1["hold"])}, S2 left at '
                  f'{e1["to"]}.1', (bank(), scene(), resume(2)), (1, tuple(a1['hold']), (e1['to'], 1)))
            c.write_bytes(0x06000000, snaps['alt'])
            request(DUMMY, 1); request(e1p['from'], 1); request(e1p['to'], 1)
            check(f'alternation: E1\' S1 {e1p["from"]} -> {e1p["to"]} (B15 won in its round) into S2 at B10 {tuple(a2["hold"])} '
                  '(held: from its record)', (bank(), scene(), resume(1)), (2, tuple(a2['hold']), (e1p['to'], 1)))
            request(DUMMY, 1); request(e2p['from'], 1); request(e2p['to'], 1)
            check(f'alternation: then E2\' S2 {e2p["from"]} -> {e2p["to"]} (B10 won alone) into S1 at {e1p["to"]}.1',
                  (bank(), scene()), (1, (e1p['to'], 1)))
        # (22 Dec 2026, wfp3: the owner's WO3 "B)") B10 lost while both battles are on: from the RAM before W4, W4 and a round's
        # A1 (S2 in B10), then X1BTL210's defeat hook as the scene C does it (sync_fall.h: no done bit changed, the restart's
        # mark, S2's resume point at B10's start, the retry switch armed); the retry switch into S1 at B15 (held), S2 held at
        # 16.0, then the alternation on (A1 into S2 at B10's start); a second fall the same
        alts_ = {a_['name']: a_ for a_ in table.get('alternation', [])}
        if alts_:
            a1 = alts_['A1']
            c.write_bytes(0x06000000, snaps[first + 3])
            request(DUMMY, 1); request(w4['from'], 1); request(w4['to'], 1)
            s1_at = resume(1)
            for k_ in (a1['seq'], alts_['A2']['seq']): setbit(k_, 0)
            request(DUMMY, 1); request(a1['from'], 1); request(a1['to'], 1)
            check('retry: W4, then A1 into S2 at B10', (bank(), scene()), (2, (w4['to'], 1)))
            bits_ = [d for d in done_bits() if first <= d < 120]
            for n_ in (1, 2):
                c.wb(camp + C_CUT, retry['seq'] + 1)
                c.ww(camp + C_RESUME + 8, retry['hold'][0] + 1); c.ww(camp + C_RESUME + 10, retry['hold'][1])
                setbit(retry['seq'], 0); setbit(retry['after'] - 1, 1)
                request(DUMMY, 1); request(retry['from'], 1); request(retry['to'], 1)
                check(f'retry {n_}: S2 {retry["from"]} -> {retry["to"]} (B10 lost) into S1 at B15 (held)', (bank(), scene()), (1, s1_at))
                check(f'retry {n_}: S2 held at B10\'s start', resume(2), tuple(retry['hold']))
                check(f'retry {n_}: the done bits kept, the retry\'s set', [d for d in done_bits() if first <= d < 120 and d != retry['after'] - 1],
                      sorted(set(bits_) | {retry['seq']}))
                check(f'retry {n_}: the restart\'s mark kept for B15\'s slot 16', c.rb(camp + C_CUT), retry['seq'] + 1)
                c.wb(camp + C_CUT, 0)                        # (X1BTL115's slot 16 takes it: bank_cut_in)
                for k_ in (a1['seq'], alts_['A2']['seq']): setbit(k_, 0)
                request(DUMMY, 1); request(a1['from'], 1); request(a1['to'], 1)
                check(f'retry {n_}: then A1 into S2 at B10\'s start', (bank(), scene(), resume(1)), (2, tuple(retry['hold']), tuple(a1['hold'])))
            request(DUMMY, 1); request(retry['from'], 1); request(retry['to'], 1)
            check('retry: B10 lost with the retry not armed (no hook): no switch', (bank(), scene()[0]), (2, retry['to']))
        c.write_bytes(0x06000000, end_ram)
    # (4 Dec 2026, SY4) the forces' gold and storage merge at Remotest: S3's move 30 -> 150 (Remotest Gate to X1LEMON), a detour
    # that keeps its scene and entry; SYNTHETIC stores: a gold amount and one item count in each force's store
    for m in table.get('merges', []):
        mv = (m['from'], m['to'])
        blk = c.read_bytes(camp, 4096)
        C_BIND, C_STORES = 52, 1596                          # (sync_run.py's offsets: bind[0..4], store[0..3] of 260 bytes)
        check("merge: the stores found (store 1 = S2's gold 260 bytes on)", struct.unpack('>I', blk[C_STORES + 260:C_STORES + 264])[0],
              want[2]['gold'])
        stores = [camp + C_STORES + 260 * s_ for s_ in range(4)]
        cnt = lambda addr, k_: c.call(0x0602C140, addr, k_, sp=0x060FF400)
        setc = lambda addr, k_, n_: c.call(0x0602C1A0, addr, k_, n_, sp=0x060FF400)
        item = 5
        def stage(golds, items):                             # S3 playing (Julian's force 3, store 2 live): the stores' contents
            c.wl(gs + 0x0C, golds[2]); c.write_bytes(DEPOT, bytes(256)); setc(DEPOT, item, items[2])
            for s_ in (0, 1):
                c.wl(stores[s_], golds[s_]); c.write_bytes(stores[s_] + 4, bytes(256)); setc(stores[s_] + 4, item, items[s_])
        cap = (setc(DEPOT, item, 99), cnt(DEPOT, item))[1]   # the item's limit (9, or 99 for a flagged row)
        for label, golds, items in (('plain', (30000, 20000, 10000), (2, 3, 1)),
                                    ('overflow', (700000, 800000, 500000), (cap - 2, cap - 1, cap - 3))):
            c.write_bytes(0x06000000, end_ram)
            check(f'merge ({label}): S3 playing, the merge not yet done', (bank(), m['seq'] in done_bits()), (0, False))
            stage(golds, items)
            check(f'merge ({label}) before: the three purses', (c.rl(gs + 0x0C), c.rl(stores[0]), c.rl(stores[1])),
                  (golds[2], golds[0], golds[1]))
            check(f'merge ({label}) before: the item counts (Julian, Synbios, Medion)',
                  (cnt(DEPOT, item), cnt(stores[0] + 4, item), cnt(stores[1] + 4, item)), (items[2], items[0], items[1]))
            camp_bind = lambda: tuple(c.read_bytes(camp + C_BIND + 1, 3))
            check(f'merge ({label}) before: each force its own store', camp_bind(), (0, 1, 2))
            request(DUMMY, 1); request(mv[0], 1); request(mv[1], 5)
            check(f'merge ({label}): the move {mv[0]} -> {mv[1]} stays in S3, scene and entry kept', (bank(), scene()), (0, (mv[1], 5)))
            g_all = sum(golds)
            want_g = min(g_all, 999999)
            check(f"merge ({label}) after: Julian's purse (the live gold)", c.rl(gs + 0x0C), want_g)
            n_all = sum(items)
            want_n = min(n_all, cap)
            check(f'merge ({label}) after: the item count in the live storage', cnt(DEPOT, item), want_n)
            # what does not fit stays in the force's own store (Synbios's first, then Medion's: forces 1 then 2)
            r0 = max(0, golds[2] + golds[0] - 999999); r1 = max(0, min(999999, golds[2] + golds[0]) + golds[1] - 999999)
            i0 = max(0, items[2] + items[0] - cap); i1 = max(0, min(cap, items[2] + items[0]) + items[1] - cap)
            check(f"merge ({label}) after: the rest left in Synbios's and Medion's stores (gold)", (c.rl(stores[0]), c.rl(stores[1])), (r0, r1))
            check(f'merge ({label}) after: the rest left in their stores (items)',
                  (cnt(stores[0] + 4, item), cnt(stores[1] + 4, item)), (i0, i1))
            check(f'merge ({label}) after: every force on the one store, done bit set', (camp_bind(), m['seq'] in done_bits()),
                  ((2, 2, 2), True))
            before_ = (c.rl(gs + 0x0C), c.rl(stores[0]), c.rl(stores[1]))
            request(DUMMY, 1); request(mv[0], 1); request(mv[1], 6)
            check(f'merge ({label}): the move again: fired once only (purses unchanged, entry 6 as the game chose)',
                  ((c.rl(gs + 0x0C), c.rl(stores[0]), c.rl(stores[1])), scene()), (before_, (mv[1], 6)))
        c.write_bytes(0x06000000, end_ram)
        stage((30000, 20000, 10000), (2, 3, 1))
        request(DUMMY, 1); request(mv[0], 1); request(mv[1] + 1, 1)
        check('merge: another move out of the scene (not 30 -> 150): no merge', (bank(), c.rl(gs + 0x0C), camp_bind()), (0, 10000, (0, 1, 2)))
    # a Scenario 2 game from the Campaign select (its own portal, after the cut's game): one scenario, no switch
    call('bank_new_game_arm')
    request(0x1F2, 4)
    check('Scenario 2\'s own new game after the cut: bank, mode (one scenario)', (bank(), c.rb(S['bank_campaign'] + 2)), (2, 0))
    s0 = sws[0]
    request(DUMMY, 1); request(s0['from'], 1); request(s0['to'], 1)
    check(f'one scenario: S2\'s move {s0["from"]} -> {s0["to"]} (the cut\'s first switch) stays a move', (bank(), scene()[0]),
          (2, s0['to']))
    print(f'SYNTHETIC (test bank files and X033): layer {a.layer}, table {len(sws)} switches, state {os.path.basename(a.state)}')
    for ln in lines: print('  ' + ln)
    print(('FAIL: ' + '; '.join(fails[:20])) if fails else f'PASS: {n_checks[0]} checks ({len(lines)} listed)')
    sys.exit(1 if fails else 0)


if __name__ == '__main__':
    main()
