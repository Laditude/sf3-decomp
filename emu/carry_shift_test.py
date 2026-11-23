"""FIX_CARRY_ITEM_SHIFT (X1DREAM's import of a finished game's carried items), sh2emu, funcdiff's Runner.

Two real finished saves from Work/saves (a byte per item id, depot at +0x3AC and deals at +0x4AC of the file):
  S1 COMPLETE (SFORCE31_01) into S2: S2's X1DREAM f_0605F84C (kind 1's flags 0x6C0-0x6D8)
  S2 COMPLETE (SFORCE32_01) into S3: S3's X1DREAM 0x06060584 with kind 2 (flags 0x9E0-0x9F8)  [and the PD's, the same code]
The routine runs three ways: the original's bytes, the C with the switch off and the C with it on (the builds in OUT,
python -I tools/decomp/scenes.py build with SCENES_OUT, SCENES_PACK=1, HYBRID_EXTRA_CFLAGS=-DOPT_FIX_CARRY_ITEM_SHIFT=1 for
on). The call is set up by hand (SYNTHETIC: the engine state is a battle state of the original S3 with the save's tables
planted at X002's table pointers 0x0602A390 / 0x0602A39C, the routine called as the scene calls it); the saves are real.
The expected result is computed from the save and X002's item prices, independently of the routine:
  each carry-table item k (list of {item, flag, limit} words): min(total, limit) given to flag setter 0x0602A108 (limit < 16)
  or 0x0602A0CC, the rest, or all of an item not in the list, sold at price * count * 4 / 3 on top of the gold, which is
  then written to the four flag bytes.
    python -I emu/carry_shift_test.py OUT"""
import sys, os
ROOT = os.environ.get('SF3SYNC_ROOT', 'P:/Projects/Modding - SF3 Project/SF3Sync/sf3sync')
sys.path.insert(0, ROOT + '/emu'); sys.path.insert(0, ROOT + '/tools/sh2'); sys.path.insert(0, ROOT + '/tools')
import funcdiff as F
import save_unified as su
os.chdir(ROOT)
for _k, _v in F.decomp_nargs(True).items(): F.arg_note(_k, _v)
W = 'P:/Projects/Modding - SF3 Project/Work'
OUT = sys.argv[1] if len(sys.argv) > 1 else W + '/tmp/carryfix/out'
STATE = W + '/states/GS-9203_V1.001 b10.state5'
BASE = 0x0605E000
T_SET, T_LIM = 0x0602A5C4, 0x0602A678     # what the thunks 0x0602A0CC (flag byte set) and 0x0602A108 (the limit-below-16 setter) jump to


def save(name):
    for f in su.bram_files(open(f'{W}/saves/{name}', 'rb').read()):
        return f['data'] if isinstance(f['data'], (bytes, bytearray)) else None
    raise SystemExit('no file in ' + name)


def u16(b, o): return int.from_bytes(b[o:o + 2], 'big')


def run_case(label, saves_name, orig_path, c_dir, fn, args, list_addr, flag_base):
    data = save(saves_name)
    depot, deals = bytes(data[0x3AC:0x3AC + 256]), bytes(data[0x4AC:0x4AC + 256])
    orig = open(orig_path, 'rb').read()
    cur = {'off': open(f'{c_dir}_off/X1DREAM.BIN', 'rb').read(), 'on': open(f'{c_dir}_on/X1DREAM.BIN', 'rb').read()}
    ovl = {k: F.overflow(f'{c_dir}_{k}/X1DREAM.BIN') for k in cur}
    R = F.Runner(STATE, BASE, len(orig), [])
    c = R.c
    pa, pb = int.from_bytes(bytes(c.rb(0x0602A390 + i) for i in range(4)), 'big'), \
        int.from_bytes(bytes(c.rb(0x0602A39C + i) for i in range(4)), 'big')
    R.fixed += [(pa + i, b) for i, b in enumerate(depot)] + [(pb + i, b) for i, b in enumerate(deals)]
    # the carry table and the prices, from the original file and the engine state
    lst = []
    o = list_addr - BASE
    while u16(orig, o) != 0xFFFF and len(lst) < 256:
        lst.append((u16(orig, o), u16(orig, o + 2), u16(orig, o + 4))); o += 6
    R.restore(); c.write_bytes(BASE, orig)
    gs0 = int.from_bytes(bytes(c.rb(0x0602A054 + i) for i in range(4)), 'big')
    g0 = int.from_bytes(bytes(c.rb(gs0 + 0xC + i) for i in range(4)), 'big')      # the game's gold before the import
    price = {}
    for k in range(1, 255):
        c.r[15] = 0x060FF400
        p = c.call(0x0602A1EC, k, sp=0x060FF400) & 0xFFFFFFFF
        price[k] = (c.rb(p) << 8) | c.rb(p + 1)
    def expect(shift):
        calls = []
        g = g0
        for k in range(1, 255):
            j = k - 1 if shift else k            # shift: the original reads byte k - 1 for item k
            tot = depot[j] + deals[j]
            ent = next((e for e in lst if e[0] == k), None)
            if ent:
                use = min(tot, ent[2])
                calls.append((T_LIM if ent[2] < 0x10 else T_SET, (ent[1], use)))
                tot -= use
                if tot > 0: g += tot * price[k] * 4 // 3
            else:
                g += tot * price[k] * 4 // 3
        return calls, g & 0xFFFFFFFF
    print(f'== {label}: depot ids 100-103 {list(depot[100:104])}, deals {list(deals[100:104])}, byte 0 {depot[0]}/{deals[0]}; '
          f'{len(lst)} carry-table items (SYNTHETIC call, real save)')
    res = {}
    for tag, mod, ex in (('original', orig, []), ('C off', cur['off'], ovl['off']), ('C on', cur['on'], ovl['on'])):
        R.extra = ex
        r = R.run(mod, fn, args)
        allc = [(t, a[:2]) for t, a in r[2] if t in (T_LIM, T_SET)]
        first = next(i for i, (t, a) in enumerate(allc) if t == T_SET and a[0] == flag_base)   # the gold's four bytes
        calls = allc[:first]
        flags = {a[0]: a[1] & 0xFF for t, a in allc[first:first + 4]}
        g = sum(flags.get(flag_base + 8 * i, 0) << (8 * i) for i in range(4))
        mem = r[1][0]
        left = sum(1 for i in range(256) if mem.get(pa + i, depot[i]) not in (0,) or mem.get(pb + i, deals[i]) not in (0,))
        res[tag] = (calls, g)
        print(f'  {tag:9s} ret {r[0]}; {len(calls)} carry-table calls, gold {g}; table bytes left nonzero {left}')
    for shift, tags in ((True, ('original', 'C off')), (False, ('C on',))):
        e = expect(shift)
        for t in tags:
            ok = res[t][0] == [(a, b) for a, b in e[0]] and res[t][1] == e[1]
            print(f'  {t:9s} vs the {"shifted (byte k-1)" if shift else "real (byte k)"} expectation: {"PASS" if ok else "FAIL"}'
                  f' (expected {len(e[0])} calls, gold {e[1]})')
            if not ok:
                print('     got', res[t][0][:6], res[t][1], 'expected', e[0][:6], e[1])
    given = lambda t: sorted(a[0] for _, a in res[t][0] if a[1])
    print(f'  carried ids in the save (depot+deals > 0): {[k for k in range(256) if depot[k] + deals[k]][:24]}...; carry-table flags given: '
          f'original {len(given("original"))}, off {len(given("C off"))}, on {len(given("C on"))}; off == original: '
          f'{res["original"] == res["C off"]}; flags given on != off: {given("C on") != given("C off")}')



S3O = W + '/S3/scenes/X1DREAM.BIN'
S2O = W + '/decomp_build/S2/originals/X1DREAM.BIN'
# S2 into S3: S3's routine, kind 2 (the S2 list at 0x06061F28, gold flags 0x9E0)
run_case('S2 COMPLETE into S3 (X1DREAM 0x06060584, kind 2)', 'mednafen_SFORCE32_01.bkr', S3O, OUT + '/S3', 0x06060584, (2,), 0x06061F28, 0x9E0)
run_case('S2 COMPLETE into the PD (same code, PD X1DREAM)', 'mednafen_SFORCE32_01.bkr', W + '/decomp_build/PD/originals/X1DREAM.BIN', OUT + '/PD', 0x06060584, (2,), 0x06061F28, 0x9E0)
# S1 into S2: S2's routine (kind 1's list: S1's, at its own address; the routine's list pointer 0x06060F34, flags 0x6C0)
run_case('S1 COMPLETE into S2 (X1DREAM 0x0605F84C)', 'mednafen_InternalBackupRAM - Sc1 COMPLETE.bkr', S2O, OUT + '/S2', 0x0605F84C, (), 0x06060F34, 0x6C0)
