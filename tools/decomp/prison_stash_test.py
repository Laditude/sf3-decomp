"""Planted test of S2's X1BTL221 (the Saraband Prison battle) on S3's engine records.

The scene is S2's original X1BTL221.BIN; the engine is S3's original X002.BIN (the record functions run for real:
get_unit_record, record_backup / record_load); the flag, force-nibble, recalc, give-item and depot calls are small
Python stand-ins.  SYNTHETIC state: planted records, not a play state.

    python -I prison_stash_test.py [SCENE.BIN]            the original's prison, as analysed
    python -I prison_stash_test.py --fix OFF.BIN ON.BIN   FIX_PRISON_GLITCH off against on (a built hybrid; its .ovl,
                                                          when there is one, is loaded at its address too)

--fix runs X002's own item code as well: give-item (export 43) and the depot (exports 73, the count table, its rare
index built by 0x0602C0B4), so a full depot refuses as the game's does. X003's message window (export 14, 0x060368A8)
is a stand-in that notes its calls: with the option, Egress, a defeat and the victory show the line PRISON_HQ_MSG
(0x9B0, data/text/added_lines.csv prison_hq) once when HQ took anything (the user, 17 Nov 2026: "a message to clarify"),
and nothing when it took nothing; off, never.
"""
import os, sys, struct
ROOT = 'P:/Projects/Modding - SF3 Project/SF3Sync/sf3sync'
# (1 Dec 2026) the originals' extracted files: Work/<disc> (S3's X002.BIN) and Work/S2/X1 (S2's scene files); the old
# "Disc files/s3" folder no longer exists (the nightly's prison step failed on it)
WORK = os.environ.get('SF3_WORK') or os.path.normpath(os.path.join(ROOT, '..', '..', 'Work'))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
from sh2emu import SH2

CHAR = lambda i: 0x06033BE0 + 0xB0 * i
MON = lambda i: 0x0602BAA0 + 0xB0 * i      # i = 0x80..0xBB
REC = lambda i: CHAR(i) if i < 60 else MON(i)
A = [20, 21, 22, 23, 24, 25, 26, 28, 29, 30, 33, 34, 35]
B = list(range(149, 162))
PRIS = [21, 23, 24, 25, 26, 28, 29, 30, 33, 34]


def build(scene_path):
    cpu = SH2()
    cpu.map(0x06000000, 0x00100000)
    # fill with rts / nop so any unhandled engine call returns 0 at once
    for a in range(0x06010000, 0x06060000, 4):
        cpu.ww(a, 0x000B); cpu.ww(a + 2, 0x0009)
    for a in range(0x0602A000, 0x06036800):        # X002's RAM and data: clear
        cpu.wb(a, 0)
    x2 = open(os.path.join(WORK, 'S3', 'X002.BIN'), 'rb').read()
    cpu.write_bytes(0x0602A000, x2)
    sc = open(scene_path, 'rb').read()
    cpu.write_bytes(0x0605E000, sc)
    cpu.map(0x060FF000, 0x1000)
    if os.path.exists(scene_path + '.ovl'):                  # a hybrid's overflow area: 'OVL1', its address, the code
        ovl = open(scene_path + '.ovl', 'rb').read()
        at = struct.unpack('>I', ovl[4:8])[0]
        cpu.map(at, (len(ovl) - 8 + 0xFFF) & ~0xFFF)
        cpu.write_bytes(at, ovl[8:])
    return cpu


class World:
    def __init__(self, cpu, real_items=False):
        self.cpu = cpu
        self.flags = set()
        self.nib = {}
        self.depot = []
        self.log = []
        self.msgs = []                                       # X003 export 14's calls: (message, x, y, flags)
        s = cpu.stubs = {}
        s[0x060368A8] = lambda c: (self.msgs.append(tuple(c.r[k] for k in (4, 5, 6, 7))), self.ret(c, 0))
        s[0x0602A090] = lambda c: self.ret(c, int(c.r[4] in self.flags))          # flag_test
        s[0x0602A09C] = lambda c: (self.flags.add(c.r[4]), self.ret(c, 1))        # flag_set
        s[0x0602A0FC] = lambda c: self.ret(c, self.nib.get(c.r[4] >> 2, 0))       # force_nibble_get(id << 2)
        s[0x0602A108] = lambda c: (self.nib.__setitem__(c.r[4] >> 2, c.r[5]), self.ret(c, 0))
        s[0x0602A1B0] = lambda c: (self.log.append(('recalc', c.r[4])), self.ret(c, 0))
        if real_items:                                       # X002's own give-item and depot; the rare index built
            cpu.call(0x0602C0B4, sp=0x060FFFF0)
        else:
            s[0x0602A204] = self.give_item
            s[0x0602A36C] = lambda c: (self.depot.append(c.r[4] & 0xFFFF), self.ret(c, 0))
        s[0x0602A330] = lambda c: self.ret(c, 0)
        s[0x0602A33C] = lambda c: self.ret(c, 0)
        s[0x0602A12C] = lambda c: self.ret(c, 0)
        s[0x0602A138] = lambda c: self.ret(c, 0)

    @staticmethod
    def ret(c, v):
        c.r[0] = v & 0xFFFFFFFF

    def give_item(self, c):
        r = REC(c.r[4])
        for k in range(4):
            if c.rw(r + 0x30 + 2 * k) == 0:
                c.ww(r + 0x30 + 2 * k, c.r[5]); return self.ret(c, k)
        return self.ret(c, -1)


def rec(cpu, i, off, n):
    return [cpu.rw(REC(i) + off + 2 * k) for k in range(n)]


def setw(cpu, i, off, vals):
    for k, v in enumerate(vals): cpu.ww(REC(i) + off + 2 * k, v)


def scenario(scene_path, name):
    cpu = build(scene_path)
    w = World(cpu)
    # the planted force: 13 characters; weapon, accessory, 4 items, learnt specials (bytes) in +0x38-+0x43
    for n, i in enumerate(A):
        setw(cpu, i, 0x2C, [0x10 + i, 0x20 + i, 0x100 + i, 0x110 + i, 0x120 + i, 0x130 + i])
        for k in range(12): cpu.wb(REC(i) + 0x38 + k, 0x40 + (i * 3 + k) % 60)       # learnt specials
        cpu.ww(REC(i) + 0x10, 50 + i); cpu.ww(REC(i) + 0x82, 30)                     # max HP, HP
        w.nib[i] = 2 if i in PRIS else (2 if i != 35 else 0)
    spec0 = {i: bytes(cpu.rb(REC(i) + 0x38 + k) for k in range(12)) for i in A}
    sc = lambda: {i: (rec(cpu, i, 0x2C, 6), bytes(cpu.rb(REC(i) + 0x38 + k) for k in range(12))) for i in A}

    out = [f'== {name}']
    cpu.call(0x0605E8D4, 0, sp=0x060FFFF0)                                  # slot 4: the battle's init
    after_init = sc()
    out.append('init: prisoners stripped: ' + str(all(after_init[i][0] == [0] * 6 for i in PRIS)) +
               '; free (20, 22, 35) keep items: ' + str(all(after_init[i][0][0] for i in (20, 22, 35))))
    out.append('init: characters\' +0x38-+0x43 kept: ' + str(all(after_init[i][1] == spec0[i] for i in A)))
    bk = {i: (rec(cpu, b, 0x2C, 6), rec(cpu, b, 0x38, 6)) for i, b in zip(A, B)}
    out.append('init: backup records 149-161 hold the items copy: ' +
               str(all(bk[i][0] == [0x10 + i, 0x20 + i, 0x100 + i, 0x110 + i, 0x120 + i, 0x130 + i] for i in A)) +
               '; their +0x38 stash cleared: ' + str(all(bk[i][1] == [0] * 6 for i in A)))
    # in the prison: the player finds things and uses a stat booster (a base stat is raised: +0x10 max HP)
    setw(cpu, 21, 0x30, [0x300, 0x301, 0x302, 0x303]); setw(cpu, 21, 0x2C, [0x310, 0x311])
    cpu.ww(REC(21) + 0x10, 50 + 21 + 5)
    # path 1: Egress (slot 11 = f_0605EB3C): the backup's items copied over, stats stay
    cpu.call(0x0605F0E8, sp=0x060FFFF0)
    r = sc()
    out.append('egress: items back as the backup: ' + str(all(r[i][0] == [0x10 + i, 0x20 + i, 0x100 + i, 0x110 + i,
                                                                      0x120 + i, 0x130 + i] for i in PRIS)))
    out.append(f'egress: boosted max HP of 21 stays {cpu.rw(REC(21) + 0x10)} (planted 76; the boost is not undone)')
    out.append('egress: +0x38-+0x43 of the characters kept: ' + str(all(r[i][1] == spec0[i] for i in A)))
    # path 2: victory (slot 9) after taking more than the pack holds: a full pack and the stash
    cpu2 = build(scene_path); w2 = World(cpu2)
    for n, i in enumerate(A):
        setw(cpu2, i, 0x2C, [0x10 + i, 0x20 + i, 0x100 + i, 0x110 + i, 0x120 + i, 0x130 + i])
        for k in range(12): cpu2.wb(REC(i) + 0x38 + k, 0x40 + (i * 3 + k) % 60)
        w2.nib[i] = 2 if i in PRIS else (2 if i != 35 else 0)
    cpu2.call(0x0605E8D4, 0, sp=0x060FFFF0)
    setw(cpu2, 21, 0x30, [0x300, 0x301, 0x302, 0x303]); setw(cpu2, 21, 0x2C, [0x310, 0x311])    # a full pack in the prison
    cpu2.call(0x0605E50C, 21, sp=0x060FFFF0)                                 # the key / merge for one prisoner
    b = REC(B[A.index(21)])
    stash = [cpu2.rw(b + 0x38 + 2 * k) for k in range(6)]
    out.append(f'merge of 21: stash words in the backup record (149+idx {B[A.index(21)]}): ' +
               ' '.join('%04X' % v for v in stash))
    out.append('merge of 21: character 21 +0x38-+0x43 kept: ' +
               str(bytes(cpu2.rb(REC(21) + 0x38 + k) for k in range(12)) == spec0[21]) +
               '; all other characters kept: ' + str(all(bytes(cpu2.rb(REC(i) + 0x38 + k) for k in range(12)) == spec0[i]
                                                         for i in A if i != 21)))
    w2.flags.add(0x2A0 + A.index(21))
    cpu2.call(0x0605EA7C, sp=0x060FFFF0)                                     # slot 9: victory, stash to the depot
    out.append('victory: the depot gets ' + ' '.join('%04X' % v for v in w2.depot))
    out.append('victory: characters\' specials kept: ' +
               str(all(bytes(cpu2.rb(REC(i) + 0x38 + k) for k in range(12)) == spec0[i] for i in A)))
    return out


KEY = 0xE5                                    # the Saraband Key, found in the prison
DEPOT = 0x060311A0                            # X002's depot counts (HQ)
X002_COUNT, X002_COUNT_SET = 0x0602C140, 0x0602C1A0
SP = 0x060FFFF0


def orig_of(i):
    """character i's planted things (n = its index in A): weapon 10 + n, accessory 30 + n, items 50 + 4n.. (kinds below
    300, the depot's range; 84-101 are rare items in S3's table, counted to 99). 25 and 26 carry three items."""
    n = A.index(i)
    items = [50 + 4 * n + k for k in range(4)]
    if i in (25, 26):
        items[3] = 0
    return [10 + n, 30 + n] + items


FULL = (167, 168, orig_of(26)[2])             # SYNTHETIC: the depot full for two found kinds and one of 26's own
FOUND = list(range(160, 180)) + [KEY]


def prison_run(scene_path, path, key_to=34, plant=True):
    """FIX_PRISON_GLITCH test, SYNTHETIC planted state (not a play state), X002's own give-item and depot. The 13 with
    their things (orig_of), force nibble 2 (24 and 35: 0), the depot full for FULL; the init (slot 4); then in the prison
    (found things are kinds 160-179 and the key):
      20 Medion (never stripped): a booster (item 1) used, max HP +5; 160 found and put in its slot
      21: things back (the real reclaim 0x0605E50C, then flag 0x2A0+index as 0x0605E830 sets it); a booster (item 0) used,
          max HP +5
      22 (never stripped): item 3 given away, 161 found
      23: not given back; 162, 163 found (pack full once the four come back)
      24: force nibble 0 (flag set by the init), stripped, not in the battle
      25: not given back; found weapon 164 and accessory 165 worn, 166 found (3 items of its own: 1 slot free)
      26: not given back; 167, 168, 169 found, the depot full for 167, 168 and its own item 0 (1 slot free)
      28: found weapon 172 worn, 170, 171 found; then things back: the reclaim's stash holds 170, 171, 172
      29: holding the key, things back: 3 come back, item 3 goes to the stash; then the key is handed to 34
      30: not given back; found weapon 173, accessory 174 worn and 175-178 found (6 found, none fit)
      33: not given back; a found booster used (max HP +5), nothing else
      34: not given back; holds the key (from 29; KEY_TO: another prisoner holds it instead, SYNTHETIC)
      35 (never stripped, nibble 0): nothing done
    path 'egress' (slot 11, 0x0605EB3C), 'defeat' (slot 10, 0x0605EB14) or 'victory' (slot 9, 0x0605EA7C).
    PLANT False: nothing done in the prison (the init, then the slot).
    Returns ({character: (weapon, accessory, 4 items, max HP)}, {character: its backup's stash words},
    {kind: depot count}, {character: force nibble}) after the slot, the records just before it,
    {character: (its backup's six things, its backup's stash words, flag 0x2A0+index set)} just before it, and the
    message windows the slot opened [(message, x, y, flags)]."""
    cpu = build(scene_path)
    w = World(cpu, real_items=True)
    for i in A:
        setw(cpu, i, 0x2C, orig_of(i))
        cpu.ww(REC(i) + 0x10, 50 + i); cpu.ww(REC(i) + 0x82, 30)
        w.nib[i] = 0 if i in (24, 35) else 2
    for k in FULL:
        cpu.call(X002_COUNT_SET, DEPOT, k, 99, sp=SP)                      # clamped to the kind's maximum (9 or 99)
    cpu.call(0x0605E8D4, 0, sp=SP)                                           # slot 4: the init
    if not plant:
        return slot_and_after(cpu, w, path)

    def reclaim(i):
        cpu.call(0x0605E50C, i, sp=SP)
        w.flags.add(0x2A0 + A.index(i))
    reclaim(21); cpu.ww(REC(21) + 0x30, 0); cpu.ww(REC(21) + 0x10, 50 + 21 + 5)
    cpu.ww(REC(20) + 0x32, 160); cpu.ww(REC(20) + 0x10, 50 + 20 + 5)
    cpu.ww(REC(22) + 0x36, 161)
    setw(cpu, 23, 0x30, [162, 163, 0, 0])
    setw(cpu, 25, 0x2C, [164, 165, 166, 0, 0, 0])
    setw(cpu, 26, 0x30, [167, 168, 169, 0])
    setw(cpu, 28, 0x2C, [172, 0, 170, 171, 0, 0]); reclaim(28)
    setw(cpu, 29, 0x30, [KEY, 0, 0, 0]); reclaim(29)
    p = rec(cpu, 29, 0x30, 4); p.remove(KEY); setw(cpu, 29, 0x30, p + [0])  # the key handed on (the bag closes up)
    cpu.call(0x0602A204, key_to, KEY, sp=SP)                                 # X002 export 43: into its first free slot
    setw(cpu, 30, 0x2C, [173, 174, 175, 176, 177, 178])
    cpu.ww(REC(33) + 0x10, 50 + 33 + 5)
    return slot_and_after(cpu, w, path)


def slot_and_after(cpu, w, path):
    """prison_run's end: the records and backups before the slot, the slot, what it left (prison_run's returns)"""
    before = {i: tuple(rec(cpu, i, 0x2C, 6)) + (cpu.rw(REC(i) + 0x10),) for i in A}
    backups = {i: (tuple(rec(cpu, b, 0x2C, 6)), tuple(rec(cpu, b, 0x38, 6)), (0x2A0 + n) in w.flags)
               for n, (i, b) in enumerate(zip(A, B))}
    if path == 'victory':
        cpu.call(0x0605EA7C, sp=SP)
    else:
        cpu.call(0x0605EB3C if path == 'egress' else 0x0605EB14, sp=SP)
    recs = {i: tuple(rec(cpu, i, 0x2C, 6)) + (cpu.rw(REC(i) + 0x10),) for i in A}
    stash = {i: tuple(rec(cpu, b, 0x38, 6)) for i, b in zip(A, B)}
    kinds = sorted({k for i in A for k in orig_of(i) if k} | set(FOUND))
    depot = {k: struct.unpack('>i', struct.pack('>I', cpu.call(X002_COUNT, DEPOT, k, sp=SP)))[0] for k in kinds}
    return recs, stash, depot, dict(w.nib), before, backups, list(w.msgs)


def victory_check(chk, off, soff, doff, on, son, don, nib, before, backups, full):
    """victory (slot 9: 0x0605F1CC gives back the things of every prisoner still in the force whose flag 0x2A0+index
    is clear, then 0x0605EA7C sends the stash of the flagged to HQ). The user, 16 Nov 2026: "Overflow to HQ also":
    on, a prisoner given his things back only at victory sends what didn't fit his bag to HQ too; off (the original) it
    stays in the backup record, lost. The key stays as the reclaim keeps it ("Keep the key")."""
    from collections import Counter
    late = [i for i in A if i not in (20, 22, 35) and not backups[i][2] and nib[i] in (2, 10)]
    flagged = [i for i in A if i not in (20, 22, 35) and backups[i][2]]
    words = lambda ws: Counter(k for k in ws if k)
    gain = lambda d: Counter({k: v - full.get(k, 0) for k, v in d.items() if v - full.get(k, 0)})
    held = lambda r: words(k for i in A for k in r[i][:6])
    chk('victory: records and stashes the same, on and off (the option changes only what HQ gets)', (on, son) == (off, soff))
    chk(f'victory: the prisoners given their things back only at victory: {late} (flag clear, in the force); '
        f'flagged: {flagged} (24 by the init, force nibble 0)', late == [23, 25, 26, 30, 33, 34] and flagged == [21, 24, 28, 29])
    stash_late = words(k for i in late for k in son[i])
    stash_flag = words(k for i in flagged for k in son[i])
    refused = Counter({k: v for k, v in (stash_late + stash_flag).items() if k in full})
    chk('victory: off, HQ gets the stashes of the flagged only (the original): ' + str(sorted(gain(doff).elements())),
        gain(doff) == stash_flag - Counter({k: v for k, v in stash_flag.items() if k in full}))
    chk('victory: on, HQ also gets what didn\'t fit the bags of those given their things back at victory: '
        + str(sorted((gain(don) - gain(doff)).elements())), gain(don) - gain(doff) == stash_late - refused
        and gain(doff) - gain(don) == Counter())
    world = held(before) + words(k for i in late for k in backups[i][0]) + words(k for i in flagged for k in backups[i][1])
    chk('victory: on, nothing lost but what HQ refuses with the bag full (as the merge\'s rule): every item before the '
        'slot (records, the backups of those given back now, the stashes) is in a record or HQ; refused '
        + str(sorted(refused.elements())), held(on) + gain(don) + refused == world)
    chk('victory: off, the stashes of those given back at victory lost: ' + str(sorted(stash_late.elements())),
        held(off) + gain(doff) + stash_late + Counter({k: v for k, v in stash_flag.items() if k in full}) == world)
    chk('victory: on, 23 (a full pack, things back only now): 162 and 163 to HQ (off: lost)',
        don[162] == 1 and don[163] == 1 and doff[162] == 0 and doff[163] == 0 and on[23][:6] == tuple(orig_of(23)))
    chk('victory: on, 34 (holds the key, things back only now): the key stays in its bag, its own item that didn\'t '
        'fit to HQ', KEY in on[34][2:6] and set(orig_of(34)) - set(on[34][:6]) == {k for k in son[34] if k}
        and all(don[k] == 1 for k in son[34] if k))
    for i in late:
        print(f'info victory on, {i}: own {orig_of(i)}, held before {list(before[i][:6])}, after {list(on[i][:6])}, '
              f'to HQ {[k for k in son[i] if k and k not in full]}' +
              (f', refused by HQ (bag full) {[k for k in son[i] if k in full]}' if any(k in full for k in son[i]) else ''))


def fix_check(off_path, on_path):
    ok = True

    def chk(msg, cond):
        nonlocal ok
        ok = ok and bool(cond)
        print(('PASS ' if cond else 'FAIL ') + msg)
    o = lambda i: tuple(orig_of(i))
    maxhp = lambda i: 50 + i + (5 if i in (20, 21, 33) else 0)
    full = {k: (99 if k in range(84, 102) else 9) for k in FULL}
    # on: to HQ, one each; 34 keeps the key in its bag, its last own item goes in its place (the user, 17 Nov 2026:
    # "held key should stay in bag")
    sent = {162, 163, 164, 165, 169, 170, 171, 172, 173, 174, 175, 176, 177, 178, orig_of(34)[5]}
    say = [(0x9B0, 0xA0, 0x58, 1)]                  # PRISON_HQ_MSG at (160, 88), typed, closed by a button
    res = {}
    for path in ('egress', 'defeat', 'victory'):
        off, soff, doff, noff, boff, kbo, moff = prison_run(off_path, path)
        on, son, don, non, bon, kbn, mon = prison_run(on_path, path)
        res[path] = (on, son, don, non, mon)
        chk(f'{path}: the planted state before the slot is the same, on and off', bon == boff and kbn == kbo)
        chk(f'{path}: force nibbles the same, on and off (prisoners in the force parked: 3)', non == noff)
        chk(f'{path}: the message: on, once, line 0x9B0 at (0xA0, 0x58), flags 1 (HQ took things); off, none: '
            f'on {[tuple(hex(v) for v in m) for m in mon]}, off {moff}', mon == say and moff == [])
        if path == 'victory':
            victory_check(chk, off, soff, doff, on, son, don, non, bon, kbn, full)
            continue
        base = {k: (full.get(k, 0)) for k in doff}
        chk(f'{path}: off, the depot untouched; everyone gets the backup (the glitch: used boosters of 20 and 21 back, '
            'found things lost)', doff == base and all(off[i][:6] == o(i) for i in A))
        chk(f'{path}: on, 20 Medion, 22 and 35 keep what they hold (20\'s booster stays used, 160 and 161 kept)',
            all(on[i] == bon[i] for i in (20, 22, 35)) and on[20][3] == 160 and on[22][5] == 161)
        chk(f'{path}: on, 21 (things back, a booster used) keeps its record: booster gone, max HP {on[21][6]}',
            on[21] == bon[21] and on[21][2] == 0 and on[21][6] == maxhp(21) and on[20][6] == maxhp(20))
        chk(f'{path}: on, 23 (a full pack): its own six back, 162 and 163 to HQ', on[23][:6] == o(23))
        chk(f'{path}: on, 25 (found weapon and accessory worn): its own worn back, 164 and 165 to HQ, 166 in the free slot',
            on[25][:6] == o(25)[:5] + (166,))
        chk(f'{path}: on, 26 (depot full, synthetic): its own back (item 0 too, its kind full in HQ), 167 in the free slot, '
            '169 to HQ, 168 left out', on[26][:6] == o(26)[:5] + (167,) and
            all(168 not in on[i][:6] for i in A) and all(don[k] == full[k] for k in FULL))
        chk(f'{path}: on, 28 (things back, pack full then): record kept, the stash 170, 171, 172 to HQ, stash cleared',
            on[28] == bon[28] and on[28][:6] == o(28) and son[28] == (0,) * 6 and soff[28][2:5] == (170, 171, 172))
        chk(f'{path}: on, 29 (things back with the key, key handed on): the stashed item 3 fills the free slot',
            on[29][:6] == o(29) and bon[29][5] == 0 and son[29] == (0,) * 6)
        chk(f'{path}: on, 30 (6 found, none fit): its own six back, all six found to HQ', on[30][:6] == o(30))
        chk(f'{path}: on, 33 (a found booster used): its own back, max HP {on[33][6]} stays', on[33] == o(33) + (maxhp(33),))
        chk(f'{path}: on, 34 (holds the key, its own four fill the bag): its own weapon, accessory and first three '
            f'items back, the key in the last slot, its last own item ({o(34)[5]}) to HQ (off: the key lost)',
            on[34][:6] == o(34)[:5] + (KEY,) and don[o(34)[5]] == 1 and KEY not in off[34][:6])
        chk(f'{path}: on, 24 (force nibble 0, not in the battle): restored as off', on[24] == off[24] and on[24][:6] == o(24))
        exp = dict(base)
        for k in sent: exp[k] += 1
        chk(f'{path}: on, HQ gets exactly the {len(sent)} expected items, one each; no own item of anyone goes there '
            'but 34\'s in the key\'s place', don == exp and don.get(KEY, 0) == 0)
        chk(f'{path}: on, the reclaimed prisoners\' stashes cleared; off they stay',
            all(son[i] == (0,) * 6 for i in A) and soff[28] != (0,) * 6)
    chk('defeat: the same result as Egress (on)', res['defeat'] == res['egress'])
    # the key with a free slot (SYNTHETIC: 25 holds it, not 34): 25's three own items back, the key in the fourth slot,
    # what it found (164, 165 worn, 166) to HQ; 34's own four back, nothing of 34's to HQ
    on, son, don, non, bon, kbn, mon = prison_run(on_path, 'egress', key_to=25)
    chk('egress, the key held by 25 (3 own items, SYNTHETIC): its own back, the key in the free slot, 164, 165 and 166 '
        f'to HQ; 34\'s own four back; the message once: {on[25][:6]}',
        on[25][:6] == o(25)[:5] + (KEY,) and all(don[k] == 1 for k in (164, 165, 166)) and on[34][:6] == o(34)
        and don[o(34)[5]] == 0 and mon == say)
    # nothing found and nothing given back in the prison (the init, then the slot): nothing to HQ, no message (the
    # victory gives back only to those in the force, as the original: 24, force nibble 0, keeps nothing either way)
    for path in ('egress', 'victory'):
        on, son, don, non, bon, kbn, mon = prison_run(on_path, path, plant=False)
        off, soff, doff, noff, boff, kbo, moff = prison_run(off_path, path, plant=False)
        back = [i for i in A if path == 'egress' or i != 24]
        chk(f'{path}, nothing found: on, the own things back ({len(back)} of the 13), HQ as before, no message; off the '
            'same records', all(on[i][:6] == o(i) for i in back) and don == doff and mon == [] and moff == [] and on == off)
    return ok


if __name__ == '__main__':
    if len(sys.argv) > 1 and sys.argv[1] == '--fix':          # --fix OFF.BIN ON.BIN: FIX_PRISON_GLITCH off against on
        sys.exit(0 if fix_check(sys.argv[2], sys.argv[3]) else 1)
    scene = sys.argv[1] if len(sys.argv) > 1 else os.path.join(WORK, 'S2', 'X1', 'X1BTL221.BIN')
    print('\n'.join(scenario(scene, os.path.basename(scene))))
