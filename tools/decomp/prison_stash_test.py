"""Planted test of S2's X1BTL221 (the Saraband Prison battle) on S3's engine records.

The scene is S2's original X1BTL221.BIN; the engine is S3's original X002.BIN (the record functions run for real:
get_unit_record, record_backup / record_load); the flag, force-nibble, recalc, give-item and depot calls are small
Python stand-ins.  SYNTHETIC state: planted records, not a play state.

    python -I prison_test.py
"""
import os, sys, struct
ROOT = 'P:/Projects/Modding - SF3 Project/SF3Sync/sf3sync'
DISC = "P:/Projects/Modding - SF3 Project/Disc files"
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
    x2 = open(os.path.join(DISC, 's3', 'X002.BIN'), 'rb').read()
    cpu.write_bytes(0x0602A000, x2)
    sc = open(scene_path, 'rb').read()
    cpu.write_bytes(0x0605E000, sc)
    cpu.map(0x060FF000, 0x1000)
    return cpu


class World:
    def __init__(self, cpu):
        self.cpu = cpu
        self.flags = set()
        self.nib = {}
        self.depot = []
        self.log = []
        s = cpu.stubs = {}
        s[0x0602A090] = lambda c: self.ret(c, int(c.r[4] in self.flags))          # flag_test
        s[0x0602A09C] = lambda c: (self.flags.add(c.r[4]), self.ret(c, 1))        # flag_set
        s[0x0602A0FC] = lambda c: self.ret(c, self.nib.get(c.r[4] >> 2, 0))       # force_nibble_get(id << 2)
        s[0x0602A108] = lambda c: (self.nib.__setitem__(c.r[4] >> 2, c.r[5]), self.ret(c, 0))
        s[0x0602A1B0] = lambda c: (self.log.append(('recalc', c.r[4])), self.ret(c, 0))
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


def prison_run(scene_path, path):
    """FIX_PRISON_GLITCH test, SYNTHETIC planted state (not a play state): the 13 characters with weapon, accessory and four
    items, the battle's init (slot 4), then in the prison:
      21: things returned by the real reclaim 0x0605E50C (flag 0x2A0+1 set), then a stat booster (pack word 0, 0x115) used up
          (word cleared, max HP raised);
      20 (Medion, never stripped): booster used the same (pack word 1);
      23: nothing returned yet, two things found in the pack words (0x300, 0x301);
      24: force nibble 0 at the init (flag set by the init, not by a reclaim), stripped;
      25: nothing returned, no finds (victory path: reclaimed there).
    path 'egress' (slot 11, 0x0605EB3C), 'defeat' (slot 10, 0x0605EB14) or 'victory' (slot 9, 0x0605EA7C).
    Returns {character: (weapon, accessory, 4 pack words, max HP)} and the depot."""
    cpu = build(scene_path)
    w = World(cpu)
    for i in A:
        setw(cpu, i, 0x2C, [0x10 + i, 0x20 + i, 0x100 + i, 0x110 + i, 0x120 + i, 0x130 + i])
        cpu.ww(REC(i) + 0x10, 50 + i); cpu.ww(REC(i) + 0x82, 30)
        w.nib[i] = 0 if i in (24, 35) else 2
    cpu.call(0x0605E8D4, 0, sp=0x060FFFF0)                                   # slot 4: the init
    cpu.call(0x0605E50C, 21, sp=0x060FFFF0)                                  # the reclaim for 21 (the real function)
    w.flags.add(0x2A0 + A.index(21))
    cpu.ww(REC(21) + 0x30, 0); cpu.ww(REC(21) + 0x10, 50 + 21 + 5)           # booster used: gone from the pack, stat up
    cpu.ww(REC(20) + 0x32, 0); cpu.ww(REC(20) + 0x10, 50 + 20 + 5)           # Medion's too
    setw(cpu, 23, 0x30, [0x300, 0x301, 0, 0])                                 # found in the prison
    if path == 'victory':
        cpu.call(0x0605E50C, 25, sp=0x060FFFF0); w.flags.add(0x2A0 + A.index(25))
        cpu.call(0x0605EA7C, sp=0x060FFFF0)
    else:
        cpu.call(0x0605EB3C if path == 'egress' else 0x0605EB14, sp=0x060FFFF0)
    return {i: tuple(rec(cpu, i, 0x2C, 6)) + (cpu.rw(REC(i) + 0x10),) for i in A}, list(w.depot)


def fix_check(off_path, on_path):
    ok = True

    def chk(msg, cond):
        nonlocal ok
        ok = ok and bool(cond)
        print(('PASS ' if cond else 'FAIL ') + msg)
    orig = lambda i: (0x10 + i, 0x20 + i, 0x100 + i, 0x110 + i, 0x120 + i, 0x130 + i, 50 + i)
    for path in ('egress', 'defeat', 'victory'):
        off, doff = prison_run(off_path, path)
        on, don = prison_run(on_path, path)
        chk(f'{path}: the depot is the same, on and off', don == doff)
        if path == 'victory':
            chk('victory: every record the same, on and off', on == off)
            continue
        chk(f'{path}: off, the used booster of 21 comes back (the glitch)', off[21][2] == 0x100 + 21)
        chk(f'{path}: off, Medion\'s used booster comes back', off[20][3] == 0x110 + 20)
        chk(f'{path}: on, the booster of 21 stays used, weapon, accessory and the other three items as before',
            on[21][:2] == orig(21)[:2] and on[21][2] == 0 and on[21][3:6] == orig(21)[3:6])
        chk(f'{path}: on, Medion\'s booster stays used, the rest as before',
            on[20][3] == 0 and on[20][:3] == orig(20)[:3] and on[20][4:6] == orig(20)[4:6])
        chk(f'{path}: on, the boosted max HP stays (21: {on[21][6]}, 20: {on[20][6]})', on[21][6] == 76 and on[20][6] == 75)
        chk(f'{path}: on, 23 (nothing returned, finds in the pack): as off, the backup over the finds',
            on[23] == off[23] and on[23][:6] == orig(23)[:6])
        chk(f'{path}: on, 24 (force nibble 0): as off, restored', on[24] == off[24] and on[24][:6] == orig(24)[:6])
        chk(f'{path}: on, everyone else as off', all(on[i] == off[i] for i in A if i not in (20, 21)))
    return ok


if __name__ == '__main__':
    if len(sys.argv) > 1 and sys.argv[1] == '--fix':          # --fix OFF.BIN ON.BIN: FIX_PRISON_GLITCH off against on
        sys.exit(0 if fix_check(sys.argv[2], sys.argv[3]) else 1)
    scene = sys.argv[1] if len(sys.argv) > 1 else os.path.join(DISC, 's2', 'X1BTL221.BIN')
    print('\n'.join(scenario(scene, os.path.basename(scene))))
