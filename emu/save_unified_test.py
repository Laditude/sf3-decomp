"""The unified Definitive save (OPT_SAVE_UNIFIED, decomp/include/save_unified.h) on the user's real S3 saves, in sh2emu
(funcdiff's Runner) on the battle state b10.state5 with the switch-on builds of X002, X032 and X039 put over it:
  save  each save's regions planted in RAM as X002's load leaves them (the original's verbatim load), su_save (X039)
        run into X032's buffer: the buffer against tools/save_unified.py's pack of the same save (the records' 93 bytes,
        the mark, the names) and against RAM (S3's first 0x35D8 bytes, as X002's save copies them);
  load  the unified file in the buffer, the character records cleared, su_load run (X033's file read by a stub that
        writes S3's X033 from the offset asked; the text's names by X003's decoder in the state): the 60 records in RAM
        against the save's own (what the original's load leaves), every other region too;
  list  x032_list (X032 0x06088544) over one file: the switch-off build on the original S3 file against the switch-on
        build on its unified file (the library's directory read and the file read stubbed): the list records;
  write x032_save_write (0x06088B30) of the switch-on build on the unified file: the size and the directory comment.
Needs the builds (python -I tools/decomp/build_modules.py --opt SAVE_UNIFIED --out DIR X002 X032 X039, and the same
without --opt into OFF). PyPy is faster. cont (--cont) takes the X002, X032 and X039 of an all-in-one image with SAVE_UNIFIED
and SPLIT_BATTLE, copied out of its track 1 (21:28, 22 Dec 2026, wfw1): with SPLIT_BATTLE X039 exists only relinked
(x039_map.json: x039_split_resume pinned at 0x060C5DF0 in pcm_spin's slot, layouts ['relinked']), so build_modules.py
builds it neither unpacked (pcm_spin keeps 4 bytes: no room for its jump) nor packed (the HELPER would stay original).
    pypy3 -I emu/save_unified_test.py ON_DIR OFF_DIR [--saves N] [STEP ...]"""
import os, sys, struct, glob, hashlib, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(ROOT, 'tools', 'sh2')); sys.path.insert(0, os.path.join(ROOT, 'tools'))
import funcdiff as F
import save_unified as U
from paths import WORK

STATE = os.path.join(WORK, 'states', 'GS-9203_V1.001 b10.state5')
BUF = 0x0609075C                       # X032's save buffer (SAVE_BUF's word, set by x032_bup_init)
CHARS, MONS, GS = 0x06033BE0, 0x060312A0, 0x06030C50
REGIONS = [(GS, 12, 0x1A0), (0x06030FA0, 0x1AC, 0x200), (0x060311A0, 0x3AC, 0x100), (0x06030DF0, 0x4AC, 0x100),
           (0x060304E0, 0x5AC, 0x6EA), (MONS, 0xC98, 0x2940), (CHARS, 0x35D8, 0x2940)]   # (RAM, save offset, bytes)
HELPER_SAVE, HELPER_LOAD = 0x060C141C, 0x060C2DB0
X032_LIST, X032_WRITE = 0x06088544, 0x06088B30
# X032's addresses: S3's, and the PD's own X032 (decomp/pd/x032.c, the PD Standalone's; its buffer 0xB0 later)
A3 = dict(name='S3', list=0x06088544, write=0x06088B30, dir=0x0608E0C0, read=0x06088E6C, unpack=0x0608E198, pack=0x0608E20C,
          bwrite=0x0608DF90, verify=0x0608E13C, recs=0x06099CE0, buf=0x0609075C, word=0x06097C54, mode=None)
APD = dict(name='PD', list=0x060885A0, write=0x06088BB4, dir=0x0608E16C, read=0x06088EF0, unpack=0x0608E244, pack=0x0608E2B8,
           bwrite=0x0608E03C, verify=0x0608E1E8, recs=0x06099D90, buf=0x0609080C, word=0x06097D04, mode=0x0608E39C)
for _k, _v in F.decomp_nargs(True).items(): F.arg_note(_k, _v)


def saves(n):
    """distinct real S3 saves (the census's): n of them spread over the set, the debug-edited class saves left out"""
    paths = sorted(glob.glob(os.path.join(WORK, 'incoming', 'saves_2026-11-02', '*')) + glob.glob(os.path.join(WORK, 'saves', '*')))
    out, seen = [], set()
    for p in paths:
        if 'class' in os.path.basename(p): continue
        try: fs = U.bram_files(open(p, 'rb').read())
        except Exception: continue
        for f in fs:
            d = f['data']
            if not f['name'].startswith('SFORCE33') or len(d) != U.S3_BYTES or struct.unpack_from('>I', d, 8)[0] & 0xFFF0 != 0xF330: continue
            h = hashlib.sha1(d).digest()
            if h in seen: continue
            seen.add(h); out.append((os.path.basename(p) + ':' + f['name'], d))
    if n and n < len(out): out = [out[round(k * (len(out) - 1) / (n - 1))] for k in range(n)]
    return out


class Env:
    def __init__(self, on, off):
        self.on_dir = on
        self.on = {m: open(os.path.join(on, m + '.BIN'), 'rb').read() for m in ('X002', 'X032', 'X039')}
        self.off = {m: open(os.path.join(off, m + '.BIN'), 'rb').read() for m in ('X002', 'X032', 'X039')}
        self.ovl_on = [x for m in ('X002', 'X032', 'X039') for x in F.overflow(os.path.join(on, m + '.BIN'))]
        self.ovl_off = [x for m in ('X002', 'X032', 'X039') for x in F.overflow(os.path.join(off, m + '.BIN'))]
        self.x033 = open(os.path.join(WORK, 'S3', 'X033.BIN'), 'rb').read()

    def runner(self, mod, base, which='on', a=A3):
        mods = dict(self.on if which == 'on' else self.off)
        if a is APD: mods['X032'] = self.pd[which]
        R = F.Runner(STATE, base, len(mods[mod]), [])
        R.extra = self.ovl_on if which == 'on' else self.ovl_off
        for m, b in (('X002', 0x0602A000), ('X032', 0x06088000), ('X039', 0x060C0100)):
            if m != mod: R.loads.append((b, mods[m]))
        R.loads.append((a['word'], struct.pack('>I', a['buf'])))   # SAVE_BUF
        if a['mode']: R.loads.append((a['mode'], bytes(1)))        # the PD's SAVE_MODE 0: by the game (S3's files here)
        return R, mods[mod]


def final(mem, planted, a, n):
    return bytes(mem.get(a + i, planted.get(a + i, 0)) for i in range(n))


def step_save(env, cases):
    bad = 0
    for name, d in cases:
        R, mod = env.runner('X039', 0x060C0100)
        planted = {}
        for ram, off, n in REGIONS:
            R.loads.append((ram, d[off:off + n]))
            planted.update({ram + i: d[off + i] for i in range(n)})
        r = R.run(mod, HELPER_SAVE, (BUF,), steps=20_000_000)
        mem = r[1][0]
        buf = final(mem, {}, BUF, U.BLOCKS_AT)
        ram_gs = final(mem, planted, GS, 0x1A0)       # x002_save writes the play time and the leader's place first
        model = U.pack(d[:12] + ram_gs + d[12 + 0x1A0:])
        want = model[8:]
        got = buf[8:]
        diffs = [i + 8 for i in range(len(want)) if got[i] != want[i] and i + 8 not in (0xC96, 0xC97)   # (2 spare bytes
                 and not U.PLACE_AT <= i + 8 < U.BLOCKS_AT]                       # X002's save doesn't write; the place)
        # the place's name (su_place): the state's text's message BANK_PLACE_MSG + scene (0x20A + game state +0x10, no
        # scenario layer here), as X003's decoder (export 31) gives it in the same state
        scene = struct.unpack_from('>h', buf, 12 + 0x10)[0]
        R2, mod2 = env.runner('X039', 0x060C0100)
        r2 = R2.run(mod2, 0x06036974, (0x20A + scene, 0x060E0000), steps=5_000_000)
        codes = [struct.unpack('>H', bytes(r2[1][0].get(0x060E0000 + 2 * k + i, 0) for i in range(2)))[0] for k in range(23)]
        want_place = bytes(c & 0xFF for c in codes[:codes.index(0)] if True) if 0 in codes else bytes(c & 0xFF for c in codes)
        place = buf[U.PLACE_AT:U.BLOCKS_AT]
        ok = r[0][0] == 'ret' and r[0][1] == 0 and not diffs and place.split(bytes(1))[0] == want_place and place[len(want_place):] == bytes(U.PLACE - len(want_place))
        bad += not ok
        print(f'  save {name}: {"OK" if ok else "DIFFERENT"} ({r[0]}, {len(diffs)} bytes differ from the model'
              + (f': {[hex(x) for x in diffs[:8]]}' if diffs else '') + f'; battle bit {buf[U.MARK_AT + 7]}; place {place.split(bytes(1))[0]!r} '
              f'(scene {scene}, the text\'s {want_place!r}))')
    return bad


def step_load(env, cases):
    bad = 0
    for name, d in cases:
        u = U.pack(d)
        R, mod = env.runner('X039', 0x060C0100)
        R.loads.append((BUF, u))
        R.loads.append((CHARS, bytes(0x2940)))          # the records cleared: the load must make every byte
        x033 = env.x033
        def load_at(cpu):
            to, off, n = cpu.r[5], cpu.r[6], cpu.r[7]
            cpu.write_bytes(to, x033[off:off + n])
            cpu.r[0] = 16
        R.c.stubs[0x06012510] = load_at
        r = R.run(mod, HELPER_LOAD, (BUF,), steps=40_000_000)
        mem = r[1][0]
        planted = {CHARS + i: 0 for i in range(0x2940)}
        out = []
        for ram, off, n in REGIONS:
            got = final(mem, planted if ram == CHARS else {}, ram, n)
            if ram != CHARS:
                miss = [i for i in range(n) if ram + i not in mem]
                if miss: out.append(f'{hex(ram)}: {len(miss)} bytes not written'); continue
            want = d[off:off + n]
            if ram == GS: got, want = got[:0xFD] + got[0xFE:], want[:0xFD] + want[0xFE:]   # +0xFD: the sound setting
            if ram == CHARS:
                dif = {}
                for c in range(60):
                    for o in range(0xB0):
                        if got[c * 0xB0 + o] != want[c * 0xB0 + o]: dif.setdefault(o, []).append(c)
                # expected: +0x52, the AI class (every battle zeroes it, the rebuild takes the row's; its one reader
                # forces class 0 for characters); +0xAB, the counter bonus of characters 0-19 imported from S1 (S1's
                # value until their first recompute in S3, which the load's recompute is: SAVE_FORMAT.md section 2)
                exp = {o: v for o, v in dif.items() if o == 0x52 or (o == 0xAB and max(v) < 20)}
                names = {o: v for o, v in dif.items() if o < 15}
                other = {o: v for o, v in dif.items() if o not in exp and o not in names}
                if other: out.append('records: ' + ', '.join(f'+{o:#x} chars {v[:6]}' for o, v in sorted(other.items())))
                if names: out.append('names (the state\'s text, not the save\'s game\'s): ' + ', '.join(f'+{o:#x} chars {v[:6]}' for o, v in sorted(names.items())))
                if exp: out.append('(expected: ' + ', '.join(f'+{o:#x} {len(v)} characters' for o, v in sorted(exp.items())) + ')')
            elif got != want:
                out.append(f'{hex(ram)}: {sum(1 for a, b in zip(got, want) if a != b)} bytes differ')
        fails = [x for x in out if not x.startswith('(') and not x.startswith('names')]
        ok = r[0][0] == 'ret' and not fails
        bad += not ok
        print(f'  load {name}: {"OK" if ok else "DIFFERENT"} ({r[0]}) ' + '; '.join(out))
    return bad


def bios_stubs(R, a=A3):
    """the BIOS's backup library calls the test state can't make (its vector table isn't set up in a battle): the date
    unpacked (zeros) and packed (0), the system call around the library"""
    def unpack(cpu):
        for i in range(5): cpu.wb(cpu.r[5] + i, 0)
        cpu.r[0] = 0
    R.c.stubs[a['unpack']] = unpack
    R.stub(a['pack'], [0])
    R.stub(0x06004EA0, [0])


def list_record(env, which, data, a=A3, places=False):
    R, mod = env.runner('X032', 0x06088000, which, a)
    R.loads.append((a['buf'], data))
    def bup_dir(cpu):
        n, buf = cpu.r[6] & 0xFFFF, cpu.r[7]
        if cpu.r[4] == 0:
            for i, b in enumerate(b'SFORCE33_01' + bytes(13) + struct.pack('>I', 0x0B000000) + bytes(8)): cpu.wb(buf + i, b)
            cpu.r[0] = 1
        else:
            cpu.r[0] = 0
    R.c.stubs[a['dir']] = bup_dir
    R.stub(a['read'], [0])                               # the file read: the buffer as planted, sum good
    bios_stubs(R, a)
    r = R.run(mod, a['list'], (3,), steps=20_000_000)
    if places: return r, final(r[1][0], {}, a['recs'], 76), final(r[1][0], {}, 0x06096674, 24)
    return r, final(r[1][0], {}, a['recs'], 76)


def step_list(env, cases):
    bad = 0
    for ad in env.addrs:
      for name, d in cases:
        ro, a = list_record(env, 'off', d, ad)
        if ad is A3:                                     # (S3's X032: the place's name kept for the details, +26)
            rn, b, pl = list_record(env, 'on', U.pack(d, b'Test Place'), ad, places=True)
            ok = a[:26] + a[27:] == b[:26] + b[27:] and a[12] != 0 and b[26] == 1 and pl == b'Test Place' + bytes(14)
        else:
            rn, b = list_record(env, 'on', U.pack(d), ad)
            ok = a == b and a[12] != 0
        bad += not ok
        print(f'  list {ad["name"]} {name}: {"OK" if ok else "DIFFERENT"}: leader {a[12:26].split(bytes(1))[0]!r} / {b[12:26].split(bytes(1))[0]!r}, '
              f'class {a[70]:#x}/{b[70]:#x}, level {a[71]}/{b[71]}, members {a[68]}/{b[68]}'
              + ('' if a == b else f'; differ at {[i for i in range(76) if a[i] != b[i]]}'))
    return bad


def step_write(env, cases):
    bad = 0
    for ad in env.addrs:
      for name, d in cases[:3]:
        u = U.pack(d)
        R, mod = env.runner('X032', 0x06088000, 'on', ad)
        R.loads.append((ad['buf'], u))
        seen = {}
        def bup_write(cpu):
            dr = cpu.r[5]
            seen['name'] = bytes(cpu.rb(dr + i) for i in range(11)).split(bytes(1))[0]
            seen['comment'] = bytes(cpu.rb(dr + 12 + i) for i in range(10)).split(bytes(1))[0]
            seen['size'] = struct.unpack('>I', bytes(cpu.rb(dr + 28 + i) for i in range(4)))[0]
            cpu.r[0] = 0
        R.c.stubs[ad['bwrite']] = bup_write
        R.stub(ad['verify'], [0])                        # verify
        bios_stubs(R, ad)
        nm, date = 0x060E0000, 0x060E0040
        R.loads.append((nm, b'SF3DEF3_01' + bytes(1)))
        R.loads.append((date, bytes([26, 11, 23, 12, 0])))
        r = R.run(mod, ad['write'], (0, nm, date), steps=20_000_000)
        head = final(r[1][0], {}, ad['buf'], 8)
        size_word, total = struct.unpack('>II', head)
        lead = d[0x35D8 + 0xB0 * d[12 + 0x100]:][:10].split(bytes(1))[0]
        ok = seen.get('size') == U.size() and size_word == U.size() - 8 and total == sum(u[8:]) and seen.get('comment', b'').rstrip(b' ').lower() == lead.lower()
        bad += not ok
        print(f'  write {ad["name"]} {name}: {"OK" if ok else "DIFFERENT"}: size {seen.get("size")} (+0 {size_word}), sum {"right" if total == sum(u[8:]) else "wrong"}, '
              f'comment {seen.get("comment")!r} (leader {lead!r})')
    return bad


def step_sum(env, cases):
    """stage f: a Special Battle game's unified file (word 0xF332) written by the switch-on X032 gets the byte sum plus
    "SF3D"; the switch-on X032's read takes it (0) and an original-sum file of the same word in S3's layout too; the
    switch-off X032 (the original's rule) finds the unified file's sum wrong (8: its broken entry)"""
    bad = 0
    name, d = cases[0]
    d = bytearray(d); struct.pack_into('>I', d, 8, 0xF332)
    struct.pack_into('>I', d, 4, sum(d[8:]))                              # an original SF3_PREM file: the original's sum
    for ad in env.addrs:
        u = bytearray(U.pack(bytes(d)))
        R, mod = env.runner('X032', 0x06088000, 'on', ad)
        R.loads.append((ad['buf'], bytes(u)))
        R.stub(ad['bwrite'], [0]); R.stub(ad['verify'], [0]); bios_stubs(R, ad)
        nm, date = 0x060E0000, 0x060E0040
        R.loads.append((nm, b'SF3_PREM_01' + bytes(1))); R.loads.append((date, bytes(5)))
        r = R.run(mod, ad['write'], (0, nm, date), steps=20_000_000)
        written = final(r[1][0], {}, ad['buf'], 8)
        want = (sum(u[8:]) + 0x53463344) & 0xFFFFFFFF
        struct.pack_into('>I', u, 0, len(u) - 8); struct.pack_into('>I', u, 4, want)
        got = {}
        for which, data in (('on', bytes(u)), ('on', bytes(d)), ('off', bytes(u))):
            R, mod = env.runner('X032', 0x06088000, which, ad)
            R.loads.append((ad['buf'], data))
            R.stub(0x0608E00C if ad is A3 else 0x0608E0B8, [0])     # x032_bup_read: the buffer as planted
            r = R.run(mod, ad['read'], (0, 0x060E0000), steps=20_000_000)
            got[(which, data is not None and data[U.MARK_AT:U.MARK_AT + 4] == b'SF3D')] = r[0][1] if r[0][0] == 'ret' else r[0]
        ok = struct.unpack('>I', written[4:8])[0] == want and got[('on', True)] == 0 and got[('on', False)] == 0 and got[('off', True)] == 8
        bad += not ok
        print(f'  sum {ad["name"]}: {"OK" if ok else "DIFFERENT"}: written {struct.unpack(">I", written[4:8])[0]:#x} (want {want:#x}); '
              f'read on unified {got[("on", True)]}, on original {got[("on", False)]}, off on unified {got[("off", True)]}')
    return bad


def step_names(env, cases):
    """stage c, names by game (S3's X032): a new file's name (x032_free_name 0x06088FC0) SF3DEF<n>_nn, the first free;
    the count (x032_count_files 0x0608849C) the Definitive's SF3DEF<n> files and the originals' SFORCE3<n>; the list
    (x032_list) both on a device: a unified SF3DEF3_01 and an original SFORCE33_01, each read into the buffer by a stub of
    the library's read, both valid, their leaders' names"""
    bad = 0
    name, d = cases[0]
    files = {b'SF3DEF3_01': U.pack(d), b'SFORCE33_01': d}
    def asked_name(cpu, a):
        return bytes(cpu.rb(a + i) for i in range(12)).split(bytes(1))[0]
    # a new file's name: SF3DEF1_01 when none exists, SF3DEF1_02 when _01 does
    for exist, want in ((set(), b'SF3DEF1_01'), ({b'SF3DEF1_01'}, b'SF3DEF1_02')):
        R, mod = env.runner('X032', 0x06088000, 'on')
        def bdir(cpu, exist=exist):
            cpu.r[0] = 1 if asked_name(cpu, cpu.r[5]) in exist else 0
        R.c.stubs[0x0608E0C0] = bdir
        r = R.run(mod, 0x06088FC0, (0, 1), steps=2_000_000)
        got = final(r[1][0], {}, 0x06096E8C, 12).split(bytes(1))[0]
        ok = got == want
        bad += not ok
        print(f'  names: free name with {sorted(exist)} existing: {got!r} ({"OK" if ok else "want " + repr(want)})')
    # the count: 3 SF3DEF3 files and 2 SFORCE33 files on the device
    R, mod = env.runner('X032', 0x06088000, 'on')
    seen = []
    def bdir(cpu):
        nm = asked_name(cpu, cpu.r[5]); seen.append(nm)
        cpu.r[0] = {b'SF3DEF3': -3, b'SFORCE33': -2}.get(nm, 0) & 0xFFFFFFFF
    R.c.stubs[0x0608E0C0] = bdir
    r = R.run(mod, 0x0608849C, (0, 3), steps=2_000_000)
    ok = r[0] == ('ret', 5) and seen == [b'SF3DEF3', b'SFORCE33']
    bad += not ok
    print(f'  names: count asks for {seen}, returns {r[0]} ({"OK" if ok else "want 5"})')
    # the list: one file of each kind on the Saturn's memory
    R, mod = env.runner('X032', 0x06088000, 'on')
    def bdir2(cpu):
        nm, buf = asked_name(cpu, cpu.r[5]), cpu.r[7]
        fn = {b'SF3DEF3': b'SF3DEF3_01', b'SFORCE33': b'SFORCE33_01'}.get(nm) if cpu.r[4] == 0 else None
        if fn:
            for i, b in enumerate(fn + bytes(24 - len(fn)) + struct.pack('>I', 0x0B000000) + bytes(8)): cpu.wb(buf + i, b)
        cpu.r[0] = 1 if fn else 0
    def read(cpu):
        cpu.write_bytes(BUF, files[asked_name(cpu, cpu.r[5])])
        cpu.r[0] = 0
    R.c.stubs[0x0608E0C0] = bdir2
    R.c.stubs[0x06088E6C] = read
    bios_stubs(R)
    r = R.run(mod, X032_LIST, (3,), steps=20_000_000)
    recs = [final(r[1][0], {}, 0x06099CE0 + 76 * k, 76) for k in range(3)]
    got = sorted((x[:11].split(bytes(1))[0], x[12:26].split(bytes(1))[0], x[35], x[71]) for x in recs if x[0])
    lead = d[0x35D8 + 0xB0 * d[12 + 0x100]:][:14].split(bytes(1))[0]
    lvl = d[0x35D8 + 0xB0 * d[12 + 0x100] + 0x13]
    ok = got == [(b'SF3DEF3_01', lead, 0, lvl), (b'SFORCE33_01', lead, 0, lvl)]
    bad += not ok
    print(f'  names: list records {got} ({"OK" if ok else "DIFFERENT"})')
    # the slot (x032_load 0x06088EC4, export 20): a unified file's device kept, an original file's none (99), so the
    # save menu goes to the file menu and the original is never written over
    for fname in (b'SF3DEF3_01', b'SFORCE33_01'):
        R, mod = env.runner('X032', 0x06088000, 'on')
        R.c.stubs[0x06088E6C] = read
        nm = 0x060E0000
        R.loads.append((nm, fname + bytes(1)))
        r = R.run(mod, 0x06088EC4, (1, nm), steps=2_000_000)
        mem = r[1][0]
        sb = struct.unpack('>I', bytes(R.c.rb(0x0602A060 + i) for i in range(4)))[0]
        got_slot = mem.get(sb + 12)
        want = 1 if fname.startswith(b'SF3DEF') else 99
        ok = got_slot == want
        bad += not ok
        print(f'  names: slot after loading {fname!r}: {got_slot} ({"OK" if ok else "want " + str(want)})')
    return bad


def originals(digits, n):
    """distinct real original S1 / S2 saves (SFORCE31 / SFORCE32 of the user's, Work/saves and the 2 Nov set): n of each
    digit spread over the set"""
    paths = sorted(glob.glob(os.path.join(WORK, 'incoming', 'saves_2026-11-02', '*')) + glob.glob(os.path.join(WORK, 'saves', '*')))
    out = []
    for dg in digits:
        got, seen = [], set()
        for p in paths:
            try: fs = U.bram_files(open(p, 'rb').read())
            except Exception: continue
            for f in fs:
                d = f['data']
                if not f['name'].startswith('SFORCE3%d' % dg) or len(d) != U.ORIG_SIZE[dg]: continue
                h = hashlib.sha1(d).digest()
                if h in seen: continue
                seen.add(h); got.append((os.path.basename(p) + ':' + f['name'], d))
        if n and n < len(got): got = [got[round(k * (len(got) - 1) / (n - 1))] for k in range(n)]
        out += got
    return out


def step_widen(env, cases):
    """stage c: an original S1 or S2 file loaded (su_load 0x060C2DB0 -> su_widen, then X002's load): the switch-on X039
    with the scenario banks and the S1 Standalone image's relinked X002 (--widen-x002); the records past the file's
    planted in RAM (an S3 save's: the game's as they are). Every region in RAM against tools/save_unified.py's widen()
    of the same file (the records moved, monsters 34-59 0, the own items' ids, the depot and deals into the build's
    counts), then the list record of the file (x032_list, S3's switch-on X032: the leader, class, level, members as the
    switch-off X032 lists the original). Two SYNTHETIC files more: an S1 and an S2 save with one of every item id 1-255 in
    the depot and deals, and an S1 save of another size (refused: su_refused 0x060C1CB0)"""
    bad = 0
    x002 = open(env.widen_x002, 'rb').read()
    x039 = open(os.path.join(env.widen_on, 'X039.BIN'), 'rb').read()
    rare = U.rare_index(open(os.path.join(WORK, 'S3', 'X002.BIN'), 'rb').read())
    own = U.own_items()
    chars = cases[0][1][U.CHARS_AT:U.CHARS_AT + 60 * U.REC]          # an S3 save's records: the game's as they are
    origs = originals((1, 2), env.n_orig)
    syn = []
    for name, d in (origs[0], origs[-1]):
        d = bytearray(d)
        d[0x3AC:0x4AC] = bytes([0] + [1] * 255); d[0x4AC:0x5AC] = bytes([0] + [2] * 255)
        syn.append(('SYNTHETIC every id ' + name, bytes(d)))
    for name, d in origs + syn:
        R = F.Runner(STATE, 0x060C0100, len(x039), [])
        R.extra = list(F.overflow(os.path.join(env.widen_on, 'X039.BIN')))
        R.loads.append((0x0602A000, x002))
        R.loads.append((BUF, d))
        R.loads.append((CHARS, chars))
        r = R.run(x039, HELPER_LOAD, (BUF,), steps=40_000_000)
        mem = r[1][0]
        want = U.widen(d, chars, rare, own)
        out = []
        for ram, off, n in REGIONS:
            got = final(mem, {CHARS + i: chars[i] for i in range(len(chars))} if ram == CHARS else {}, ram, n)
            w = want[off:off + n]
            if ram == GS: got, w = got[:0xFD] + got[0xFE:], w[:0xFD] + w[0xFE:]   # +0xFD: the sound setting
            if got != w:
                dif = [i for i in range(n) if got[i] != w[i]]
                out.append(f'{hex(ram)}: {len(dif)} bytes differ (first +{dif[0]:#x}: {got[dif[0]]:#x}, want {w[dif[0]]:#x})')
        dg = d[11] >> 4
        own_n = sum(1 for c in range(40 if dg == 2 else 21) for o in range(0x2C, 0x38, 2)
                    if (k := struct.unpack_from('>H', d, U.ORIG_CHARS + U.REC * c + o)[0]) and (dg, k & 0x1FF) in own)
        ok = r[0][0] == 'ret' and not out
        bad += not ok
        print(f'  widen {name}: {"OK" if ok else "DIFFERENT"} ({r[0]}; {own_n} own-item words in its records) ' + '; '.join(out))
    # the list: an original S1 / S2 file listed as the switch-off X032 lists it (S1's, S2's records at +0x23F8)
    for name, d in (origs[0], origs[-1]):
        dg = d[11] >> 4
        recs = []
        for which in ('off', 'on'):
            R, mod = env.runner('X032', 0x06088000, which)
            R.loads.append((A3['buf'], d))
            def bup_dir(cpu, dg=dg):
                buf = cpu.r[7]
                nm = bytes(cpu.rb(cpu.r[5] + i) for i in range(12)).split(bytes(1))[0]
                if cpu.r[4] == 0 and nm == b'SFORCE3%d' % dg:
                    for i, b in enumerate(b'SFORCE3%d_01' % dg + bytes(13) + struct.pack('>I', 0x0B000000) + bytes(8)): cpu.wb(buf + i, b)
                    cpu.r[0] = 1
                else:
                    cpu.r[0] = 0
            R.c.stubs[A3['dir']] = bup_dir
            R.stub(A3['read'], [0])
            bios_stubs(R)
            rr = R.run(mod, A3['list'], (dg,), steps=20_000_000)
            recs.append(final(rr[1][0], {}, A3['recs'], 76))
        a, b = recs
        ok = a == b and a[12] != 0 and not a[35]
        bad += not ok
        print(f'  widen list {name}: {"OK" if ok else "DIFFERENT"}: leader {a[12:26].split(bytes(1))[0]!r} / {b[12:26].split(bytes(1))[0]!r}, '
              f'class {a[70]:#x}/{b[70]:#x}, level {a[71]}/{b[71]}, members {a[68]}/{b[68]}, broken {a[35]}/{b[35]}')
    # su_refused: an original file of its word's size taken, of another size refused, a unified one taken
    for label, d, want in (('S1 original', origs[0][1], 0), ('S1, SYNTHETIC 4 bytes short', origs[0][1][:-4], 1),
                           ('S3 original', cases[0][1], 0), ('S3 unified', U.pack(cases[0][1]), 0)):
        d = bytearray(d); struct.pack_into('>I', d, 0, len(d) - 8)
        R = F.Runner(STATE, 0x060C0100, len(x039), [])
        R.loads.append((BUF, bytes(d)))
        r = R.run(x039, 0x060C1CB0, (BUF,), steps=1_000_000)
        ok = r[0] == ('ret', want)
        bad += not ok
        print(f'  widen refused {label}: {r[0]} ({"OK" if ok else "want " + str(want)})')
    return bad


def completes():
    """the user's real COMPLETE saves (+0x10B set), one per scenario digit (the first found): {digit: (name, data)}"""
    paths = sorted(glob.glob(os.path.join(WORK, 'saves', '*')) + glob.glob(os.path.join(WORK, 'incoming', 'saves_2026-11-02', '*')))
    out = {}
    for p in paths:
        try: fs = U.bram_files(open(p, 'rb').read())
        except Exception: continue
        for f in fs:
            d = f['data']
            if not f['name'].startswith('SFORCE3') or not d[0x10B]: continue
            dg = d[11] >> 4
            if dg in U.ORIG_SIZE and len(d) == U.ORIG_SIZE[dg] and dg not in out: out[dg] = (os.path.basename(p) + ':' + f['name'], d)
    return out


def nibble_set(d, c, v):
    d = bytearray(d); o = 0x1AC + (c >> 1)
    d[o] = (d[o] & 0x0F) | (v << 4) if c & 1 else (d[o] & 0xF0) | v
    return bytes(d)


def char_diffs(got, want, cs=range(60)):
    """{offset: [characters]} of the records' differing bytes"""
    dif = {}
    for c in cs:
        for o in range(0xB0):
            if got[c * 0xB0 + o] != want[c * 0xB0 + o]: dif.setdefault(o, []).append(c)
    return dif


def step_carry(env, cases):
    """stage d, the carry-over as unity (SAVE_FORMAT.md 11.2, 11.3; save_unified.h su_carry, su_import), in sh2emu with
    the switch-on X002, X032, X039 (no scenario banks: no item ids change) and the user's real COMPLETE saves:
      carry  (X032's fm_do k 9: S3's X1DREAM, the PD) each real COMPLETE save (S1, S2 with its S1 import, S3), as the
             original file and as the unified file a Standalone writes for that game (the S1/S2 file widened, packed),
             through su_carry (0x060C37C8): RAM against the switch-off X002's export 32 on the original file;
      import (fm_do k 0: S2's new game taking S1's) the real S1 COMPLETE save, original and unified, through su_import
             (0x060C1BF0): records 0-20 the file's, 21-59 the new game's, the rest the file's;
      unity  (SYNTHETIC: the unified S1 file with character 45 in force 1) su_carry and su_import take 45's record (and
             su_carry its force nibble), which the originals' ranges leave out.
    The new game's state before each: an S3 save's regions planted (SYNTHETIC: the state the new game leaves stands in).
    Expected differences in the records, as in the load step: the names of all but the heroes (the state's text) and
    the recompute's bytes of the carried characters (the original copies them as saved; su_rebuild recomputes, the
    S3 rule of 11 Nov 2026)"""
    bad = 0
    base = cases[0][1]
    other = cases[-1][1][U.CHARS_AT:U.CHARS_AT + 60 * U.REC]   # the S1 game's records of S3's characters (another save's)
    comp = completes()
    def planted_runner(mod, which):
        R, m = env.runner(mod, 0x060C0100 if mod == 'X039' else 0x0602A000, which)
        for ram, off, n in REGIONS:
            R.loads.append((ram, base[off:off + n]))
        return R, m
    def ram_regions(r):
        mem = r[1][0]
        return {ram: final(mem, {ram + i: base[off + i] for i in range(n)}, ram, n) for ram, off, n in REGIONS}
    def compare(label, got, want, carried, s1_medion=False, s1_item0=False, s2_gracia=False):
        out = []
        for ram, off, n in REGIONS:
            g, w = got[ram], want[ram]
            if ram == CHARS:
                dif = char_diffs(g, w)
                names = {o: v for o, v in dif.items() if o < 15 and not set(v) & {0, 7, 20}}
                rec = {o: v for o, v in dif.items() if o in U.RECOMPUTE and set(v) <= set(carried)}
                # S1_MEDION: an original S1 file's character 20 (Medion's record on the S1 disc, never in S1's force) has
                # class-row bytes of S1's own; the unified file rebuilds them from the build's row for him (which the
                # Standalone S1's own games have: its X033 keeps S3's rows)
                med = {o: v for o, v in dif.items() if s1_medion and v == [20] and (0x19 <= o < 0x24 or 0x4E <= o < 0x62)}
                if med: out.append(f'(S1 character 20\'s class-row bytes: {len(med)})')
                # (dfx1, 22 Dec 2026) S2_GRACIA: a unified S2 file's 31 is S3's Gracia (never in S2's force; its Julian is 7). In an
                # S2 game su_fix_row takes 7's class rows for 31 (main's rule, for a file whose Julian is still at 31), where X033 has
                # none of her class: her class-row bytes (su_fix_row's: +0x19-+0x23, the specials +0x38-+0x43, +0x4E-+0x61) stay 0
                # in the S2 game, unseen there; a carry into S3 gives 31 S3's own record (X002's F320)
                gra = {o: v for o, v in dif.items() if s2_gracia and v == [31] and (0x19 <= o < 0x24 or 0x38 <= o < 0x44 or 0x4E <= o < 0x62)}
                if gra: out.append(f'(S2 character 31\'s class-row bytes, S3\'s Gracia: {len(gra)})')
                other_ = {o: v for o, v in dif.items() if o not in names and o not in rec and o not in med and o not in gra}
                if other_: out.append('records: ' + ', '.join(f'+{o:#x} chars {v[:6]}' for o, v in sorted(other_.items())))
                if rec: out.append('(recompute: ' + ', '.join(f'+{o:#x} {len(v)}' for o, v in sorted(rec.items())) + ')')
                if names: out.append(f'(names of {len(set(c for v in names.values() for c in v))} non-heroes: the text)')
            elif g != w:
                dif = [i for i in range(n) if g[i] != w[i]]
                if s1_item0 and ram in (0x060311A0, 0x06030DF0) and dif == [0] and g[0] == 0:
                    # an S1 file's byte 0 (the count of item 0, "no item": 10 in four of the user's late S1 saves) has no
                    # place in the build's counts, so a unified file's carries 0
                    out.append(f'({hex(ram)}: item 0\'s byte, {w[0]} in the S1 file)')
                else:
                    out.append(f'{hex(ram)}: {len(dif)} bytes differ (first +{dif[0]:#x})')
        fails = [x for x in out if not x.startswith('(')]
        print(f'  {label}: {"OK" if not fails else "DIFFERENT"} ' + '; '.join(out))
        return 1 if fails else 0
    rare = U.rare_index(open(os.path.join(WORK, 'S3', 'X002.BIN'), 'rb').read())
    def unified_of(d):
        """the unified file a Standalone writes for the game of an original file: an S1 / S2 file widened (its depot and
        deals into the build's counts, no item ids changed: no scenario banks here), packed"""
        dg = d[11] >> 4
        return U.pack(U.widen(d, other, rare, {}) if dg < 3 else d)
    for dg in sorted(comp):
        name, d = comp[dg]
        R, m = planted_runner('X002', 'off')
        R.loads.append((BUF, d))
        ref = R.run(m, 0x0602A180, (BUF,), steps=20_000_000)
        want = ram_regions(ref)
        carried = range(60) if dg == 3 else range(21) if dg == 1 else range(40)
        for form, data in (('original', d), ('unified', unified_of(d))):
            R, m = planted_runner('X039', 'on')
            R.loads.append((BUF, data))
            x033 = env.x033
            def load_at(cpu):
                to, off, n = cpu.r[5], cpu.r[6], cpu.r[7]
                cpu.write_bytes(to, x033[off:off + n]); cpu.r[0] = 16
            R.c.stubs[0x06012510] = load_at
            r = R.run(m, 0x060C37C8, (BUF,), steps=60_000_000)
            got = ram_regions(r)
            if r[0][0] != 'ret' or r[0][1] != ref[0][1]:
                print(f'  carry S{dg} {form} {name}: DIFFERENT result {r[0]} (export 32: {ref[0]})'); bad += 1; continue
            bad += compare(f'carry S{dg} {form} {name}', got, want, carried, s1_item0=form == 'unified' and dg == 1)
    # import (k 0): the S1 COMPLETE save into a new game
    if 1 in comp:
        name, d = comp[1]
        want_s3 = bytearray(U.widen(d, base[U.CHARS_AT:U.CHARS_AT + 60 * U.REC], rare, {}))
        want_s3[0x3AC:0x5AC] = d[0x3AC:0x5AC]       # (a carry-over: the depot and deals a byte per id, as the file has)
        want = {ram: bytes(want_s3[off:off + n]) for ram, off, n in REGIONS}
        for form, data in (('original', d), ('unified', unified_of(d))):
            R, m = planted_runner('X039', 'on')
            R.loads.append((BUF, data))
            R.c.stubs[0x06012510] = load_at
            r = R.run(m, 0x060C1BF0, (BUF,), steps=60_000_000)
            got = ram_regions(r)
            got[GS] = got[GS][:0xFD] + bytes(1) + got[GS][0xFE:]
            w = dict(want); w[GS] = w[GS][:0xFD] + bytes(1) + w[GS][0xFE:]
            bad += compare(f'import S1 {form} {name}', got, w, range(21), s1_medion=form == 'unified', s1_item0=form == 'unified') if r[0][0] == 'ret' else 1
    # Continue of a unified S1 / S2 file (su_load): every record as the original file's game has it (widened with the
    # build's counts); S2's Julian is at 7 since dfx1 (the widen moves him), so 31's class-row bytes (S3's Gracia's) are
    # left as su_fix_row leaves them in an S2 game (S2_GRACIA above)
    for dg in (1, 2):
        if dg not in comp: continue
        name, d = comp[dg]
        want_s3 = U.widen(d, other, rare, {})
        want = {ram: want_s3[off:off + n] for ram, off, n in REGIONS}
        R, m = planted_runner('X039', 'on')
        R.loads.append((BUF, U.pack(want_s3)))
        R.c.stubs[0x06012510] = load_at
        r = R.run(m, HELPER_LOAD, (BUF,), steps=60_000_000)
        got = ram_regions(r)
        got[GS] = got[GS][:0xFD] + bytes(1) + got[GS][0xFE:]
        w = dict(want); w[GS] = w[GS][:0xFD] + bytes(1) + w[GS][0xFE:]
        bad += compare(f'continue S{dg} unified {name}', got, w, range(21 if dg == 1 else 40), s1_medion=dg == 1,
                       s2_gracia=dg == 2) if r[0][0] == 'ret' else 1
    # the chain, unified throughout: the real S1 COMPLETE save (its unified file) into an S2 new game (su_import), that
    # game saved as S2 COMPLETE (su_save; SYNTHETIC: word 0xF321, COMPLETE and flag 0x160, the S1 import's mark, set by
    # hand, as the S2 game was not played to its end), then into an S3 new game (su_carry): S1's characters 0-19 arrive as
    # the S1 COMPLETE file has them. (dfx1, 22 Dec 2026) 7 too: the S2 game's Julian is its 7 (S1's, as the S2 bank's new game
    # with the import keeps him; tools/port/charmap.py), which S3's 7 must be, not the S2 game's 31 (S3's Gracia's record)
    if 1 in comp:
        name, d = comp[1]
        R, m = planted_runner('X039', 'on')
        R.loads.append((BUF, unified_of(d)))
        R.c.stubs[0x06012510] = load_at
        r1 = R.run(m, 0x060C1BF0, (BUF,), steps=60_000_000)
        s2 = ram_regions(r1)
        gs = bytearray(s2[GS]); struct.pack_into('>I', gs, 0, 0xF321); gs[0xFF] = 1
        fl = bytearray(s2[0x06030FA0]); fl[0x160 >> 3] |= 1
        s2[GS], s2[0x06030FA0] = bytes(gs), bytes(fl)
        R, m = env.runner('X039', 0x060C0100, 'on')
        for ram, off, n in REGIONS: R.loads.append((ram, s2[ram]))
        r2 = R.run(m, HELPER_SAVE, (BUF,), steps=20_000_000)
        s2file = final(r2[1][0], {}, BUF, U.BLOCKS_AT)
        R, m = planted_runner('X039', 'on')
        R.loads.append((BUF, s2file))
        R.c.stubs[0x06012510] = load_at
        r3 = R.run(m, 0x060C37C8, (BUF,), steps=60_000_000)
        s3 = ram_regions(r3)[CHARS]
        src = U.widen(d, other, rare, {})[U.CHARS_AT:U.CHARS_AT + 20 * U.REC]
        cs = list(range(20))
        dif = {o: v for o, v in char_diffs(s3, src + bytes(40 * U.REC), cs).items()
               if not (o < 15 and not set(v) & {0, 20}) and o not in U.RECOMPUTE}
        ok = r1[0][0] == 'ret' and r2[0] == ('ret', 0) and r3[0][0] == 'ret' and s2file[U.MARK_AT:U.MARK_AT + 4] == b'SF3D' and not dif
        bad += not ok
        print(f'  chain S1 COMPLETE {name} -> S2 new game -> S2 COMPLETE (SYNTHETIC) -> S3 new game: {"OK" if ok else "DIFFERENT"}: '
              f'S2 file word {struct.unpack_from(">I", s2file, 8)[0]:#x}, {len(s2file)} bytes; S3 records 0-19 (7 S2\'s Julian, S1\'s) '
              + ('as the S1 file has them (names of non-heroes from the text, the recompute\'s bytes aside)' if not dif else
                 'differ: ' + ', '.join(f'+{o:#x} {v[:6]}' for o, v in sorted(dif.items())[:8])))
    # unity (SYNTHETIC): character 45 in force 1 in the S1 game
    if 1 in comp:
        name, d = comp[1]
        s3 = nibble_set(U.widen(d, other, rare, {}), 45, 1)
        u = U.pack(s3)
        for label, entry in (('carry', 0x060C37C8), ('import', 0x060C1BF0)):
            R, m = planted_runner('X039', 'on')
            R.loads.append((BUF, u))
            R.c.stubs[0x06012510] = load_at
            r = R.run(m, entry, (BUF,), steps=60_000_000)
            got = ram_regions(r)
            rec = got[CHARS][45 * 0xB0:46 * 0xB0]
            src = s3[U.CHARS_AT + 45 * 0xB0:U.CHARS_AT + 46 * 0xB0]
            dif = [o for o in range(0xB0) if rec[o] != src[o] and o >= 15 and o not in U.RECOMPUTE]
            nib = got[0x06030FA0][22] >> 4
            ok = r[0][0] == 'ret' and not dif and nib == 1
            bad += not ok
            print(f'  unity {label} (SYNTHETIC: character 45 in force 1 in the S1 game): {"OK" if ok else "DIFFERENT"}: '
                  f'record 45 {"the file's" if not dif else "differs at " + str([hex(o) for o in dif[:6]])}, its nibble {nib}')
    return bad


def step_storage(env, cases):
    """stage h, the Storage Extension (save_unified.h SU_KEEP; the builds of --storage DIR: DIR/w_h0 the floor, DIR/w_hall
    every group, DIR/w_hk_<GROUP> one group each, X002/X032/X039 built with SAVE_UNIFIED and SAVE_KEEP_<GROUP>). An S3
    save's state with every left-out field changed by hand (SYNTHETIC, as a mod's story event would: names, specials,
    turns and regeneration, resistances, element row, weapon and accessory types, the rest of the class row's block, each
    to values the class row doesn't give), saved by su_save: its storage block against tools/save_unified.py's, the mark's
    groups; loaded by su_load into cleared records: the stored groups as changed, the others the class row's (the floor);
    su_refused: a file with groups the build lacks refused, one with fewer accepted"""
    bad = 0
    name, d = cases[0]
    x033 = env.x033
    def load_at(cpu):
        to, off, n = cpu.r[5], cpu.r[6], cpu.r[7]
        cpu.write_bytes(to, x033[off:off + n]); cpu.r[0] = 16
    mods = {}
    def build(tag):
        if tag not in mods:
            mods[tag] = {m: open(os.path.join(env.storage, tag, m + '.BIN'), 'rb').read() for m in ('X002', 'X032', 'X039')}
        return mods[tag]
    def runner(tag):
        ms = build(tag)
        R = F.Runner(STATE, 0x060C0100, len(ms['X039']), [])
        R.extra = [x for m in ('X002', 'X032', 'X039') for x in F.overflow(os.path.join(env.storage, tag, m + '.BIN'))]   # (the overflow areas, as env.runner)
        R.loads.append((0x0602A000, ms['X002'])); R.loads.append((0x06088000, ms['X032']))
        R.c.stubs[0x06012510] = load_at
        return R, ms['X039']
    # the changed state (SYNTHETIC): every character's left-out fields to values no class row gives
    s3 = bytearray(d)
    for c in range(60):
        b = U.CHARS_AT + U.REC * c
        if c not in U.HEROES: s3[b:b + 15] = (b'Mod%02d' % c).ljust(14, b'\0') + b'\0'
        for o in range(0x38, 0x44): s3[b + o] = 0x90 + (o - 0x38)            # specials (ids past the classes' own)
        for o in range(0x19, 0x1C): s3[b + o] = (s3[b + o] + 3) & 0xFF        # turns, regeneration
        for o in range(0x1C, 0x24): s3[b + o] = (s3[b + o] + 25) & 0xFF       # resistances
        s3[b + 0x50] ^= 0x07                                                  # the element row
        s3[b + 0x5A:b + 0x5E] = bytes([0x1E, 0x28, 0x32, 0x3C])              # weapon types
        s3[b + 0x5E:b + 0x62] = bytes([0x64, 0x6E, 0x78, 0x82])              # accessory types
        for o in (0x4E, 0x4F, 0x51, 0x53, 0x54, 0x55): s3[b + o] = (s3[b + o] + 11) & 0xFF   # slow, boost, move, AI
    s3 = bytes(s3)
    planted = lambda R: [R.loads.append((ram, s3[off:off + n])) for ram, off, n in REGIONS]
    files = {}
    for tag, bits in [('w_hall', 0xFF), ('w_h0', 0)] + [('w_hk_' + g.upper(), b) for g, b, _, _ in U.KEEP_GROUPS]:
        R, m = runner(tag); planted(R)
        r = R.run(m, HELPER_SAVE, (BUF,), steps=30_000_000)
        n = U.BLOCKS_AT + (U.STORAGE_HEAD + U.keep_bytes(bits) if bits else 0)
        f = final(r[1][0], {}, BUF, n)
        files[tag] = (bits, f)
        want = U.storage_block(s3, bits) if bits else b''
        ok = r[0] == ('ret', 0) and f[U.MARK_AT + 8] == bits and f[U.BLOCKS_AT:] == want
        bad += not ok
        print(f'  storage save {tag}: {"OK" if ok else "DIFFERENT"}: {n} bytes, the mark\'s groups {f[U.MARK_AT + 8]:#04x}, run {r[0]}'
              + ('' if f[U.BLOCKS_AT:] == want else ' (the block differs from the model)'))
    # loads: each file in its own build, and in the builds of more groups; refusals
    def load(tag, f):
        R, m = runner(tag)
        R.loads.append((BUF, f)); R.loads.append((CHARS, bytes(0x2940)))
        r = R.run(m, HELPER_LOAD, (BUF,), steps=60_000_000)
        return r, final(r[1][0], {CHARS + i: 0 for i in range(0x2940)}, CHARS, 0x2940)
    floor_tag = 'w_h0'
    _, floor = load(floor_tag, files[floor_tag][1])             # the floor: every field the class row's
    for tag, (bits, f) in files.items():
        for into in (tag, 'w_hall'):
            r, got = load(into, f)
            exp_changed = [(o, n) for g, b, runs, who in U.KEEP_GROUPS if bits & b for o, n in runs]
            bad_runs = []
            for g, b, runs, who in U.KEEP_GROUPS:
                for o, n in runs:
                    for c in U.keep_chars(who):
                        gv = got[U.REC * c + o:U.REC * c + o + n]
                        want = s3[U.CHARS_AT + U.REC * c + o:][:n] if bits & b else floor[U.REC * c + o:U.REC * c + o + n]
                        if gv != want: bad_runs.append((g, c))
            ok = r[0][0] == 'ret' and not bad_runs
            bad += not ok
            print(f'  storage load {tag} file into {into}: {"OK" if ok else "DIFFERENT"}: '
                  + (f'the stored groups ({bits:#04x}) as changed, the others the class row\'s' if not bad_runs else
                     f'{len(bad_runs)} runs differ, first {bad_runs[:4]}'))
    for tag, fb, want in (('w_h0', 'w_hall', 1), ('w_hk_RESISTANCES', 'w_hall', 1), ('w_hk_RESISTANCES', 'w_hk_ELEMENT', 1),
                          ('w_hall', 'w_hk_RESISTANCES', 0), ('w_hall', 'w_h0', 0), ('w_hk_RESISTANCES', 'w_hk_RESISTANCES', 0)):
        R, m = runner(tag)
        f = bytearray(files[fb][1]); struct.pack_into('>I', f, 0, len(f) - 8)
        R.loads.append((BUF, bytes(f)))
        r = R.run(m, 0x060C1CB0, (BUF,), steps=1_000_000)
        ok = r[0] == ('ret', want)
        bad += not ok
        print(f'  storage refused: {fb}\'s file in {tag}: {r[0]} ({"OK" if ok else "want " + str(want)})')
    return bad


SYS = 0x0602D38C                        # X002's system bytes (*0x0602A060): +0 the slot's file name, +12 its device (99 none)


def step_slot(env, cases):
    """stage e, the COMPLETE file as a save slot (S3's X032): x032_save_menu (0x0608A340) with a slot, "save here?"
    answered (x032_answer0 stubbed): a slot SF3DEF<m>_nn of another scenario than the game's word (the COMPLETE file its
    new game imported) is deleted and the game written under the game's own next free name, which becomes the slot; a
    slot of the game's own scenario is written as it is; "No" deletes and writes nothing (the file menu, stubbed to back
    out). Then x032_fm_do (0x0608B124) k 9, the carry-over, on a unified file keeps its slot and on an original file
    leaves none (99)"""
    bad = 0
    name, d = cases[0]
    u = U.pack(d)
    for slot, word, ans, want_del, want_write in ((b'SF3DEF1_01', 0xF321, 0, b'SF3DEF1_01', b'SF3DEF2_01'),
                                                  (b'SF3DEF2_03', 0xF331, 0, b'SF3DEF2_03', b'SF3DEF3_01'),
                                                  (b'SF3DEF2_01', 0xF321, 0, None, b'SF3DEF2_01'),
                                                  (b'SF3DEF3_02', 0xF331, 0, None, b'SF3DEF3_02'),
                                                  (b'SF3DEF1_01', 0xF321, 1, None, None)):
        R, mod = env.runner('X032', 0x06088000, 'on')
        seen = {'del': [], 'write': []}
        def bdel(cpu):
            seen['del'].append((cpu.r[4], bytes(cpu.rb(cpu.r[5] + i) for i in range(12)).split(bytes(1))[0])); cpu.r[0] = 0
        def bwrite(cpu):
            seen['write'].append((cpu.r[4], bytes(cpu.rb(cpu.r[5] + i) for i in range(11)).split(bytes(1))[0])); cpu.r[0] = 0
        R.c.stubs[0x0608E068] = bdel
        R.c.stubs[0x0608DF90] = bwrite
        R.stub(0x0608E0C0, [0])                          # x032_bup_dir: no file of the name (the free name _01)
        R.stub(0x0608E13C, [0])                          # verify
        R.stub(0x0608DCA8, [0])                          # the library's set-up
        R.stub(0x0608B7AC, [0]); R.stub(0x0608BEEC, [ans])   # the label, the answer
        R.stub(0x060368A8, [0]); R.stub(0x060369D4, [0])     # X003's message and close-all
        R.stub(0x0608916C, [-1])                         # the save file menu (after "No"): backed out
        bios_stubs(R)
        R.loads.append((SYS, slot + bytes(12 - len(slot)) + bytes([0])))
        R.loads.append((GS, struct.pack('>I', word)))
        r = R.run(mod, 0x0608A340, (), steps=60_000_000)
        mem = r[1][0]
        got_slot = bytes(mem.get(SYS + i, R.c.rb(SYS + i)) for i in range(12)).split(bytes(1))[0]
        got_dev = mem.get(SYS + 12, 0)
        dels = [n for dv, n in seen['del']]
        writes = [n for dv, n in seen['write']]
        ok = (dels == ([want_del] if want_del else []) and writes == ([want_write] if want_write else [])
              and (not want_write or (got_slot == want_write and got_dev == 0)) and r[0][0] == 'ret')
        bad += not ok
        print(f'  slot {slot.decode()} in a {word:#x} game, answer {"yes" if not ans else "no"}: deleted {dels}, written {writes}, '
              f'slot after {got_slot.decode()} ({"OK" if ok else "want " + repr((want_del, want_write))}; {r[0]})')
    # the carry-over's slot (fm_do k 9): list[FILES[4]] the record, its device +27 0
    for label, f, want in (('unified', u, 0), ('original', d, 99)):
        R, mod = env.runner('X032', 0x06088000, 'on')
        rec, lst = 0x060E0000, 0x060E0100
        R.loads.append((rec, b'SF3DEF2_01' + bytes(17) + bytes([0]) + bytes(48)))
        R.loads.append((lst, struct.pack('>I', rec)))
        R.loads.append((0x0609F9F4, bytes([0])))          # FILES[4]: the first record
        R.loads.append((SYS, bytes(12) + bytes([99])))
        def read(cpu, f=f):
            cpu.write_bytes(BUF, f); cpu.r[0] = 0
        R.c.stubs[0x06088E6C] = read
        R.stub(0x060C37C8, [0])                          # su_carry: the carry itself is the carry step's
        r = R.run(mod, 0x0608B124, (0, 9, lst, 0), steps=20_000_000)
        mem = r[1][0]
        got = mem.get(SYS + 12, R.c.rb(SYS + 12))
        ok = got == want and r[0] == ('ret', 0)
        bad += not ok
        print(f'  carry-over of an {label} file (fm_do k 9): slot device {got} ({"OK" if ok else "want " + str(want)})')
    return bad


def step_places(env, cases):
    """the place names (S3's X032): x032_fm_detail (0x0608B948) for a listed unified file draws its stored place's name
    (SU_PLACES + 24 x (+26 - 1), x032_list's copy) right-aligned at x 0xC4, row 13 (su_place_out, X039: X003's string
    export 16, its width from the loaded font), not S3's message 0x20A + scene; an S1 / S2 COMPLETE file shows COMPLETE
    instead (as their originals); an original S3 file (+26 0) S3's message as before"""
    bad = 0
    font = None
    for label, word, complete, slot26, want_place in (('unified S3', 0xF331, 0, 1, True), ('unified S1', 0xF310, 0, 1, True),
                                                      ('unified S1 COMPLETE', 0xF310, 1, 1, False), ('original S3', 0xF331, 0, 0, False)):
        R, mod = env.runner('X032', 0x06088000, 'on')
        rec, lst = 0x060E0000, 0x060E0100
        r = bytearray(76)
        r[:10] = b'SF3DEF3_01'; r[12:20] = b'Synbios\0'; r[26] = slot26; r[27] = 0; r[34] = complete
        r[70], r[71] = 2, 12; struct.pack_into('>H', r, 72, 54); struct.pack_into('>H', r, 74, word)
        R.loads.append((rec, bytes(r))); R.loads.append((lst, struct.pack('>I', rec)))
        R.loads.append((0x0609F9F4, bytes([0])))
        R.loads.append((0x06096674, b'Destonia Church' + bytes(9)))
        seen = {'str': [], 'msg': []}
        def xstr(cpu):
            seen['str'].append((bytes(cpu.rb(cpu.r[4] + i) for i in range(24)).split(bytes(1))[0], cpu.r[6] & 0xFFFFFFFF, cpu.r[7])); cpu.r[0] = 0
        def xmsg(cpu):
            seen['msg'].append((cpu.r[4], cpu.r[6] & 0xFFFFFFFF, cpu.r[7])); cpu.r[0] = 0
        R.c.stubs[0x060368C0] = xstr; R.c.stubs[0x060368D8] = xmsg
        for a in (0x060368E4, 0x06036848, 0x06036920, 0x0608BE4C): R.stub(a, [0])
        R.stub(0x0603695C, [80])                         # x003_msg_width
        res = R.run(mod, 0x0608B948, (lst, 0x060E0200), steps=5_000_000)
        if font is None:
            fb = struct.unpack('>I', bytes(R.c.rb(0x00200000 + i) for i in range(4)))[0]
            font = lambda t: sum(struct.unpack('>H', bytes(R.c.rb(fb + (c - 32) * 26 + i) for i in range(2)))[0] for c in t)
        placed = [x for x in seen['str'] if x[0] == b'Destonia Church']
        s3msg = [m for m in seen['msg'] if m[0] == 0x20A + 54]
        if want_place:
            ok = len(placed) == 1 and placed[0][1] == 0xC4 - font(b'Destonia Church') and placed[0][2] == 13 and not s3msg
        else:
            ok = not placed and (bool(s3msg) == (label == 'original S3'))
        # (25 Nov 2026, playtest P14) the first row: the class (message 0x19F + class) at 12, "Lv" at 109, "Scen." (message
        # 0x2D) at 147, so the widest translated class name (93 pixels, x032.c FM_LV_X) ends before "Lv"
        lv = [x for t, x, y in seen['str'] if t == b'Lv']
        cls = [x for m, x, y in seen['msg'] if m == 0x19F + 2]
        scn = [x for m, x, y in seen['msg'] if m == 0x2D]
        ok = ok and lv == [109] and cls == [12] and scn == [147] and 12 + 93 < 109
        ok = ok and res[0][0] == 'ret'
        bad += not ok
        print(f'  places {label}: strings {[(t, x, y) for t, x, y in seen["str"]]}, S3 place message {"yes" if s3msg else "no"}, '
              f'class at {cls}, "Lv" at {lv}, "Scen." at {scn} ({"OK" if ok else "DIFFERENT"})')
    return bad


def step_continue(env, cases):
    """the all-in-one's one Continue (S3's X032 built with BANK_ALL, --all): x032_fm_setup (0x0608AF1C) load k 1 lists
    every scenario's games (FM_SCEN 4, the count x032_files_count which 4); x032_list(4) over a device holding SF3DEF1_01
    and SF3DEF3_01 (unified; the S1 one's word set by hand: SYNTHETIC), SFORCE32_01 (an original S2 save of the user's)
    and SFORCE39_01 (the secret file, 0xF390): the three games listed whole, the secret file broken; save k 1 keeps the
    scenario's own (FM_SCEN 3)"""
    if not env.all_dir:
        print('  (needs --all: the switch-on X032 built with BANK_ALL)'); return 1
    bad = 0
    x032 = open(os.path.join(env.all_dir, 'X032.BIN'), 'rb').read()
    ovl = F.overflow(os.path.join(env.all_dir, 'X032.BIN'))
    def runner():
        R = F.Runner(STATE, 0x06088000, len(x032), [])
        R.extra = [x for x in env.ovl_on if not 0x025A1000 <= x[0] < 0x025B0000] + ovl
        for m, b in (('X002', 0x0602A000), ('X039', 0x060C0100)): R.loads.append((b, env.on[m]))
        R.loads.append((0x06097C54, struct.pack('>I', BUF)))
        return R
    name, d = cases[0]
    u3 = U.pack(d, b'Destonia Church')
    u1 = bytearray(u3); struct.pack_into('>I', u1, 8, 0xF310); struct.pack_into('>I', u1, 12, 0xF310); u1 = bytes(u1)
    s2 = originals([2], 2)
    s2 = s2[0][1] if s2 else None
    sec = bytearray(0x1BC); struct.pack_into('>I', sec, 8, 0xF390)
    files = {b'SF3DEF1_01': u1, b'SF3DEF3_01': u3, b'SFORCE39_01': bytes(sec)}
    if s2: files[b'SFORCE32_01'] = s2
    def asked(cpu, a): return bytes(cpu.rb(a + i) for i in range(12)).split(bytes(1))[0]
    def bdir(cpu):
        nm, buf = asked(cpu, cpu.r[5]), cpu.r[7]
        got = sorted(f for f in files if f.startswith(nm)) if cpu.r[4] == 0 else []
        for k, fn in enumerate(got[:cpu.r[6]]):
            for i, b in enumerate(fn + bytes(24 - len(fn)) + struct.pack('>I', 0x0B000000 + k) + bytes(8)): cpu.wb(buf + 36 * k + i, b)
        cpu.r[0] = len(got)
    def read(cpu):
        cpu.write_bytes(BUF, files[asked(cpu, cpu.r[5])]); cpu.r[0] = 0
    R = runner()
    R.c.stubs[0x0608E0C0] = bdir; R.c.stubs[0x06088E6C] = read
    bios_stubs(R)
    r = R.run(x032, X032_LIST, (4,), steps=40_000_000)
    recs = [final(r[1][0], {}, 0x06099CE0 + 76 * k, 76) for k in range(6)]
    got = sorted((x[:11].split(bytes(1))[0], x[35], struct.unpack('>H', x[74:76])[0]) for x in recs if x[0])
    want = sorted([(b'SF3DEF1_01', 0, 0xF310), (b'SF3DEF3_01', 0, 0xF331), (b'SFORCE39_01', 1, 0)]
                  + ([(b'SFORCE32_01', 0, struct.unpack('>I', s2[8:12])[0] & 0xFFFF)] if s2 else []))
    ok = got == want and r[0][0] == 'ret'
    bad += not ok
    print(f'  continue: list(4) records {got} ({"OK" if ok else "want " + repr(want)})')
    # x032_fm_setup: load k 1 -> FM_SCEN 4 (the count of every scenario's); save k 1 -> the scenario's own
    for mode, want_scen in ((0, 4), (1, 3)):
        R = runner()
        seen = []
        def bdir2(cpu):
            seen.append(asked(cpu, cpu.r[5])); cpu.r[0] = 1
        R.c.stubs[0x0608E0C0] = bdir2
        R.stub(0x0608DF34, [0])                          # x032_bup_stat: room
        R.loads.append((0x0609F9F8, struct.pack('>I', 3)))   # SCENARIO 3
        r = R.run(x032, 0x0608AF1C, (mode, 1, 0, 0), steps=20_000_000)
        scen = r[1][0].get(0x0609008C, R.c.rb(0x0609008C))
        ok = scen == want_scen and r[0] == ('ret', 0) and all(n in (b'SF3DEF', b'SFORCE3') if mode == 0 else n in (b'SF3DEF3', b'SFORCE33') for n in seen)
        bad += not ok
        print(f'  continue: fm_setup {"load" if mode == 0 else "save"} k 1: FM_SCEN {scen}, names asked {sorted(set(seen))} ({"OK" if ok else "DIFFERENT"})')
    return bad


def step_cont(env, cases):
    """stage g, the waiting battle's continuation record in the save (X039 built with SPLIT_BATTLE, --cont): a record
    (SYNTHETIC bytes: a version byte and a pattern, 1,600) planted at its home 0x060C6D4C and a restart copy (SYNTHETIC, another
    pattern, 1,600) at split.h's SPLIT_RST_ADDR 0x06001640; su_save writes the block {3, 2, 3200} after the names (no storage
    block in this build; version 2 since 22 Dec 2026, wfw1, the owner's WX3 A: the record, then the restart copy) and the file is
    18,876 + 3,204 bytes; both cleared, su_load of that file puts both back; su_import (a carry-over) clears both; a file without
    the block (the build without SPLIT_BATTLE's) clears both on a Continue; a file with a version 1 block {3, 1, 1600} (saved
    before) puts the record back and clears the copy"""
    if not env.cont_dir:
        print("  (needs --cont: X002, X032, X039 of an all-in-one image with SAVE_UNIFIED and SPLIT_BATTLE: the relink's)"); return 1
    bad = 0
    HOME, RST, N = 0x060C6D4C, 0x06001640, 1600
    mods = {m: open(os.path.join(env.cont_dir, m + '.BIN'), 'rb').read() for m in ('X002', 'X032', 'X039')}
    ovl = [x for m in ('X002', 'X032', 'X039') for x in F.overflow(os.path.join(env.cont_dir, m + '.BIN'))]
    rec = bytes([1, 0]) + struct.pack('>H', N) + bytes((k * 7 + 3) & 0xFF for k in range(N - 4))
    rst = bytes([2, 0x0F]) + struct.pack('>H', N) + bytes((k * 11 + 5) & 0xFF for k in range(N - 4))
    def runner():
        R = F.Runner(STATE, 0x060C0100, len(mods['X039']), [])
        R.extra = ovl
        for m, b in (('X002', 0x0602A000), ('X032', 0x06088000)): R.loads.append((b, mods[m]))
        R.loads.append((0x06097C54, struct.pack('>I', BUF)))
        return R
    name, d = cases[0]
    R = runner()
    for ram, off, n in REGIONS: R.loads.append((ram, d[off:off + n]))
    R.loads.append((RST, rst))
    R.fixed += [(HOME + i, v) for i, v in enumerate(rec)]   # (inside X039's file: written after the module)
    r = R.run(mods['X039'], HELPER_SAVE, (BUF,), steps=20_000_000)
    f = bytes(R.c.rb(BUF + i) for i in range(U.BLOCKS_AT + 4 + 2 * N))
    blk = f[U.BLOCKS_AT:]
    ok = r[0] == ('ret', 0) and blk[:4] == bytes([3, 2]) + struct.pack('>H', 2 * N) and blk[4:4 + N] == rec and blk[4 + N:] == rst
    bad += not ok
    print(f'  cont save: block head {blk[:4].hex()}, record {"copied" if blk[4:4 + N] == rec else "DIFFERENT"}, restart copy '
          f'{"copied" if blk[4 + N:] == rst else "DIFFERENT"} ({"OK" if ok else "DIFFERENT"}; {r[0]})')
    f = bytearray(f); struct.pack_into('>I', f, 0, len(f) - 8)
    v1 = bytearray(f[:U.BLOCKS_AT]) + bytes([3, 1]) + struct.pack('>H', N) + rec
    x033 = env.x033
    def load_at(cpu):
        to, off, n = cpu.r[5], cpu.r[6], cpu.r[7]
        cpu.write_bytes(to, x033[off:off + n]); cpu.r[0] = 16
    for label, fn, data, want_rec, want_rst in (
            ('Continue', HELPER_LOAD, bytes(f), True, True),
            ('carry-over (su_import)', 0x060C1BF0, bytes(f), False, False),
            ('Continue of a file without the block', HELPER_LOAD, bytes(f[:U.BLOCKS_AT]), False, False),
            ('Continue of a version 1 block (the record only)', HELPER_LOAD, bytes(v1), True, False)):
        R = runner()
        data = bytearray(data); struct.pack_into('>I', data, 0, len(data) - 8)
        R.loads.append((BUF, bytes(data)))
        cont_ = label.startswith('Continue')
        R.loads.append((RST, bytes([0xFE]) + bytes(N - 1) if cont_ else rst))
        R.fixed += [(HOME + i, v) for i, v in enumerate(bytes([0xFE]) + bytes(N - 1) if cont_ else rec)]
        R.c.stubs[0x06012510] = load_at
        r = R.run(mods['X039'], fn, (BUF,), steps=60_000_000)
        home = bytes(R.c.rb(HOME + i) for i in range(N))
        rs_ = bytes(R.c.rb(RST + i) for i in range(N))
        ok = (r[0][0] == 'ret' and (home == rec if want_rec else home[:1] == b'\0')
              and (rs_ == rst if want_rst else rs_[:1] == b'\0'))
        bad += not ok
        print(f'  cont {label}: the home\'s state byte {home[0]:#x}, {"the record back whole" if home == rec else "not the record"}; '
              f'the restart copy\'s byte {rs_[0]:#x}, {"back whole" if rs_ == rst else "not the copy"} '
              f'({"OK" if ok else "DIFFERENT"}; {r[0]})')
    return bad


def step_bankplace(env, cases):
    """the place names in S1's and S2's banks (X039 built with SAVE_UNIFIED,SCENARIO_BANKS, --banks): su_place (0x060C1524)
    with the layer's magic and the active bank (bank_campaign + 1, banks_map.h's 0x06025F04) planted (SYNTHETIC) reads the
    block the bank's X033 build carries at 0x6000 (tools/decomp/banks_build.py place_block from the S1 / S2 ports' data;
    1ST's part load stubbed to serve that X033): S1 row 44 "Saraband Church", row 6 "Central Saraband", S2 row 54
    "Saraband Church", 46 "Opening Title"; in the S3 bank (0) the text's message 0x20A + scene"""
    if not env.banks_dir or not env.camp:
        print('  (needs --banks and --layer: the layer map that X039 was built with)'); return 1
    import re
    bad = 0
    src = open(os.path.join(ROOT, 'tools', 'decomp', 'banks_build.py'), encoding='utf-8').read()
    ns = {'struct': struct}
    exec(re.search(r'def place_block\(bd, off\):.*?\n    return [^\n]+\n', src, re.S).group(0), ns)
    x039 = open(os.path.join(env.banks_dir, 'X039.BIN'), 'rb').read()
    ovl = F.overflow(os.path.join(env.banks_dir, 'X039.BIN'))
    blocks = {}
    for b, port in ((1, 'S1bank'), (2, 'S2bank')):
        d = os.path.join(WORK, 'port', port, 'mod')
        bd = [open(os.path.join(d, f), 'rb').read() for f in os.listdir(d) if open(os.path.join(d, f), 'rb').read(4) == b'SF3B'][0]
        x = bytearray(env.x033) + bytes(0x6000 - len(env.x033))
        x += ns['place_block'](bd, struct.unpack_from('>10I', bd, 40)[9]); x += bytes(-len(x) % 2048 + 2048)
        blocks[b] = bytes(x)
    name, d = cases[0]
    for bank, row, want in ((1, 44, b'Saraband Church'), (1, 6, b'Central Saraband'), (2, 54, b'Saraband Church'),
                            (2, 46, b'Opening Title'), (0, 54, None)):
        R = F.Runner(STATE, 0x060C0100, len(x039), [])
        R.extra = [x for x in env.ovl_on if not 0x025B8000 <= x[0] < 0x025C0000] + ovl
        for m, base in (('X002', 0x0602A000), ('X032', 0x06088000)): R.loads.append((base, env.on[m]))
        f = bytearray(U.pack(d)); struct.pack_into('>h', f, 12 + 0x10, row)
        R.loads.append((BUF, bytes(f)))
        R.loads.append((0x06024620, struct.pack('>I', 0x424E4B4C)))          # the layer's magic
        R.loads.append((env.camp + 1, bytes([bank])))                        # bank_campaign.bank (the layer map's address: a
                                                                             # fixed 0x06025F05 here missed it since the map moved it
                                                                             # to 0x06025C28 and the state's byte there made bank 0 a bank)
        x = blocks.get(bank, env.x033)
        def load_at(cpu, x=x):
            to, off, n = cpu.r[5], cpu.r[6], cpu.r[7]
            cpu.write_bytes(to, x[off:off + n]); cpu.r[0] = 16
        if bank: R.c.stubs[0x06012510] = load_at                            # (the S3 bank decodes the text: no stub, as R2 below)
        r = R.run(x039, 0x060C1524, (BUF,), steps=10_000_000)
        got = bytes(R.c.rb(BUF + U.PLACE_AT + i) for i in range(U.PLACE)).split(bytes(1))[0]
        if want is None:                                                    # the text's (X003's decoder in the state)
            R2 = F.Runner(STATE, 0x060C0100, len(x039), []); R2.extra = R.extra
            r2 = R2.run(x039, 0x06036974, (0x20A + row, 0x060E0000), steps=5_000_000)
            codes = [struct.unpack('>H', bytes(r2[1][0].get(0x060E0000 + 2 * k + i, 0) for i in range(2)))[0] for k in range(23)]
            want = bytes(c & 0xFF for c in codes[:codes.index(0)])
        ok = r[0][0] == 'ret' and got == want
        bad += not ok
        print(f'  bank place: bank {bank} row {row}: {got!r} ({"OK" if ok else "want " + repr(want) + f"; run {r[0]}"})')
    return bad


SG_RAM = 0x060FC444                     # SF3GLOBAL's resident copy (decomp/include/save_global.h)
SG_OPT = [0xFC, 0xF8, 0xF5, 0xF6, 0xF9, 0xFD, 0xFA, 0x11B, 0x11D, 0xFB]   # options 1-10's game-state offsets
SG_CFG = [0x112, 0x113, 0x11A, 0x118, 0xF7]   # the second page's bytes (config_page.h CFG_B_A .. CFG_B_E): block +11..+15
FLAGS = 0x06030FA0


def step_global(env, cases):
    """stage i, SF3GLOBAL (X032 export 2 = x032_global 0x0608A144 with the option; X039's sg_prep, sg_done, sg_apply;
    X033's new game): WRITE the game state's options (set by hand: SYNTHETIC values) into the file (the library's write
    stubbed: its name, size, comment and bytes checked, the sum, the slot cleared), the first device's failure taking the
    other; READ the file back into the resident copy and the game state, none found leaving the game state; SHOW; the Sound
    following the Saturn's setting until the menu changed it; X033's new game taking the stored options (the Sound too
    once set), the hard-wired ones with no file, and with X039 not in memory (its first word cleared)"""
    bad = 0
    gsv = [3, 0, 17, 11, 5, 0, 0, 0, 0, 0]        # speed 3, shadow 0, colour 17, brightness 11, transparence 5, mono, no voice,
    diff = 0x20                                  # auto camera off, no guide, no battle message; difficulty: flag 0x11D
    cfgv = [0x11, 0x24, 120, 0, 0]               # the second page (SYNTHETIC values as it writes them): cursor normal, tints off;
                                                 # enemies 3x, palette white / red; Walcuray's byte 120 (a level + 1)
    def x032_runner():
        R, mod = env.runner('X032', 0x06088000, 'on')
        R.stub(0x0608DCA8, [0]); R.stub(0x0608E13C, [0]); bios_stubs(R)
        return R, mod
    def plant_gs(R, vals, sound_shown=None, resident=None, cfg=None):
        gs = bytearray(R.c.rb(GS + i) for i in range(0x120))
        for o, v in zip(SG_OPT, vals): gs[o] = v
        for o, v in zip(SG_CFG, cfg or [0] * 5): gs[o] = v
        R.loads.append((GS, bytes(gs)))
        fl = R.c.rb(FLAGS + 0x23)
        R.loads.append((FLAGS + 0x23, bytes([(fl & 0xCF) | diff])))
        R.loads.append((SG_RAM, resident if resident is not None else bytes(4) + bytes(6) + bytes([sound_shown or 0]) + bytes(13) + bytes([0xFF])))
        R.loads.append((SYS, b'SF3DEF3_01' + bytes(2) + bytes([0])))
    written = {}
    for fail0 in (False, True):
        R, mod = x032_runner()
        plant_gs(R, gsv, sound_shown=1, cfg=cfgv)   # the menu showed stereo; the player set mono: the Sound is set
        seen = []
        def bwrite(cpu, fail0=fail0):
            dr, data = cpu.r[5], cpu.r[6]
            size = struct.unpack('>I', bytes(cpu.rb(dr + 28 + i) for i in range(4)))[0]
            seen.append((cpu.r[4], bytes(cpu.rb(dr + i) for i in range(11)).split(bytes(1))[0],
                         bytes(cpu.rb(dr + 12 + i) for i in range(10)).split(bytes(1))[0], size, bytes(cpu.rb(data + i) for i in range(size))))
            cpu.r[0] = 1 if fail0 and cpu.r[4] == 0 else 0
        R.c.stubs[0x0608DF90] = bwrite
        r = R.run(mod, 0x0608A144, (2,), steps=20_000_000)
        mem = r[1][0]
        dev, nm, comment, size, f = seen[-1] if seen else (None, None, None, 0, b'')
        res = bytes(R.c.rb(SG_RAM + i) for i in range(28))   # (inside the runner's stack window: not recorded)
        want_opt = bytes([3]) + bytes(gsv) + bytes(cfgv) + bytes([diff]) + bytes(3)
        ok = (r[0] == ('ret', 0) and nm == b'SF3GLOBAL' and comment.rstrip(b' ') == b'SF3GLOBAL' and size == 48 and len(f) == 48
              and struct.unpack('>I', f[:4])[0] == 40 and struct.unpack('>I', f[4:8])[0] == sum(f[8:])
              and struct.unpack('>I', f[8:12])[0] == 0xF3A0 and f[12:24] == b'SF3GLOBAL' + bytes(3) and f[24:28] == bytes([2, 1, 0, 0])
              and f[28:48] == want_opt and res[:4] == b'SG01' and res[4:24] == want_opt and mem.get(SYS + 12) == 99
              and [s[0] for s in seen] == ([0, 1] if fail0 else [0]))
        bad += not ok
        written[fail0] = f
        print(f'  global write{" (the Saturn memory failing)" if fail0 else ""}: devices {[s[0] for s in seen]}, {nm}, {size} bytes, '
              f'options {f[28:48].hex()} (want {want_opt.hex()}), slot {mem.get(SYS + 12)} ({"OK" if ok else "DIFFERENT"}; {r[0]})')
    f = written[False]
    # READ: the file on the cartridge (the Saturn's memory has none): the resident copy and the game state; none found
    for label, files in (('on the cartridge', {1: f}), ('none', {})):
        R, mod = x032_runner()
        plant_gs(R, [2, 1, 12, 8, 8, 1, 1, 1, 1, 1])
        R.loads.append((FLAGS + 0x23, bytes([0])))
        def read(cpu, files=files):
            d = files.get(cpu.r[4])
            if d: cpu.write_bytes(BUF, d)
            cpu.r[0] = 0 if d else 1
        R.c.stubs[0x06088E6C] = read
        r = R.run(mod, 0x0608A144, (0,), steps=20_000_000)
        mem = r[1][0]
        g = [mem.get(GS + o, R.c.rb(GS + o)) for o in SG_OPT]
        gc = [mem.get(GS + o, R.c.rb(GS + o)) for o in SG_CFG]
        res = bytes(R.c.rb(SG_RAM + i) for i in range(28))   # (inside the runner's stack window: not recorded)
        fl = mem.get(FLAGS + 0x23, 0)
        if files:
            ok = (res[:4] == b'SG01' and res[24] == 1 and g == gsv and gc == cfgv and fl & 0x30 == diff
                  and mem.get(FLAGS + 0x24, 0) & 0x20)
        else:
            ok = res[:4] != b'SG01' and g == [2, 1, 12, 8, 8, 1, 1, 1, 1, 1]
        bad += not ok
        print(f'  global read ({label}): resident {res[:4]!r} device {res[24]}, game state options {g}, page bytes {gc}, '
              f'difficulty bits {fl & 0x30:#x} ({"OK" if ok else "DIFFERENT"})')
    # the Sound not set in the main menu: written with the Sound as shown (stereo shown, stereo kept) -> a READ leaves the
    # game state's (the Saturn's) Sound
    R, mod = x032_runner()
    plant_gs(R, gsv[:5] + [1] + gsv[6:], sound_shown=1)
    keep = {}
    def bwrite2(cpu):
        keep['f'] = bytes(cpu.rb(cpu.r[6] + i) for i in range(48)); cpu.r[0] = 0
    R.c.stubs[0x0608DF90] = bwrite2
    R.run(mod, 0x0608A144, (2,), steps=20_000_000)
    f2 = keep.get('f', bytes(48))
    R, mod = x032_runner()
    plant_gs(R, [2, 1, 12, 8, 8, 0, 1, 1, 1, 1])  # the Saturn's setting mono at this boot
    R.c.stubs[0x06088E6C] = lambda cpu: (cpu.write_bytes(BUF, f2), cpu.r.__setitem__(0, 0))
    r = R.run(mod, 0x0608A144, (0,), steps=20_000_000)
    snd = r[1][0].get(GS + 0xFD, R.c.rb(GS + 0xFD))
    ok = f2[28] & 2 == 0 and snd == 0
    bad += not ok
    print(f'  global: the Sound not set in the menu (set byte {f2[28]:#x}): after a read the game state\'s {snd} (the Saturn\'s 0) '
          f'({"OK" if ok else "DIFFERENT"})')
    # X033's new game (x033_new_game 0x0607807C): the stored options, none, X039 absent
    x033 = open(os.path.join(env.on_dir, 'X033.BIN'), 'rb').read()
    ovl = F.overflow(os.path.join(env.on_dir, 'X033.BIN'))
    resident = b'SG01' + f[28:48] + bytes([0, 0, 0, 0])
    hard = [2, 1, 12, 8, 8, None, 1, 1, 1, 1]
    for label, res, x039_in, want, wantc in (('stored', resident, True, gsv, cfgv), ('no file', bytes(28), True, hard, [0] * 5),
                                             ('X039 not in', resident, False, hard, [0] * 5)):
        R = F.Runner(STATE, 0x06078000, len(x033), [])
        R.extra = env.ovl_on + ovl
        for m, b in (('X002', 0x0602A000), ('X032', 0x06088000), ('X039', 0x060C0100)):
            R.loads.append((b, env.on[m]))
        if not x039_in: R.loads.append((0x060C0100, bytes(4)))
        R.loads.append((SG_RAM, res))
        r = R.run(x033, 0x0607807C, (), steps=60_000_000)
        mem = r[1][0]
        g = [mem.get(GS + o, R.c.rb(GS + o)) for o in SG_OPT]
        gc = [mem.get(GS + o, R.c.rb(GS + o)) for o in SG_CFG]
        sat = 0 if R.c.rb((struct.unpack('>I', bytes(R.c.rb(0x06004F10 + i) for i in range(4)))[0]) + 18) & 2 else 1
        w = [sat if v is None else v for v in want]
        ok = (r[0][0] == 'ret' and g == w and gc == wantc
              and (label != 'stored' or mem.get(FLAGS + 0x23, R.c.rb(FLAGS + 0x23)) & 0x30 == diff))
        bad += not ok
        print(f'  X033 new game ({label}): options {g} (want {w}), page bytes {gc} (want {wantc}) ({"OK" if ok else "DIFFERENT"}; {r[0]})')
    return bad


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('on'); ap.add_argument('off'); ap.add_argument('steps', nargs='*', default=['save', 'load', 'list', 'write'])
    ap.add_argument('--saves', type=int, default=8)
    ap.add_argument('--pd', nargs=2, metavar=('ON_X032', 'OFF_X032'), help="the PD's own X032 builds (pd_base.own): list and write too")
    ap.add_argument('--widen-on', help='widen: the switch-on build with the scenario banks (X039: --opt SAVE_UNIFIED,SCENARIO_BANKS)')
    ap.add_argument('--widen-x002', help='widen: a relinked X002 of a unified S1 / S2 Standalone image (banks/new_opt/relinked)')
    ap.add_argument('--originals', type=int, default=6, help='widen: real S1 and S2 saves, this many of each')
    ap.add_argument('--storage', help='storage: the folder of the Storage Extension builds (w_h0, w_hall, w_hk_<GROUP>)')
    ap.add_argument('--all', help='continue: the folder of the switch-on X032 built with BANK_ALL (the all-in-one)')
    ap.add_argument('--cont', help="cont: the folder of X002, X032, X039 out of an all-in-one image with SAVE_UNIFIED and "
                                   "SPLIT_BATTLE (with SPLIT_BATTLE X039 exists only relinked: the module docstring)")
    ap.add_argument('--layer', help='bankplace: banks_map.h the --banks X039 was built with (BANKSYM_bank_campaign: where the active bank is planted)')
    ap.add_argument('--banks', help='bankplace: the folder of X039 built with SAVE_UNIFIED,SCENARIO_BANKS (the layer map in decomp/include)')
    a = ap.parse_args()
    env = Env(a.on, a.off)
    env.widen_on, env.widen_x002, env.n_orig, env.storage = a.widen_on, a.widen_x002, a.originals, a.storage
    env.all_dir, env.cont_dir, env.banks_dir = a.all, a.cont, a.banks
    env.camp = None
    if a.layer:
        import re
        env.camp = int(re.search(r'#define BANKSYM_bank_campaign\s+(0x[0-9A-Fa-f]+)', open(a.layer, encoding='utf-8').read()).group(1), 16)
    env.addrs = [A3]
    if a.pd:
        env.pd = {'on': open(a.pd[0], 'rb').read(), 'off': open(a.pd[1], 'rb').read()}
        env.addrs.append(APD)
    cases = saves(a.saves)
    print(f'{len(cases)} real S3 saves')
    bad = 0
    if not cases and set(a.steps) & {'save', 'load', 'list', 'write'}:     # (13 Dec 2026, review) no saves read: those steps test nothing
        print('FAIL (no saves found: WORK/incoming/saves_2026-11-02, WORK/saves)')
        return 1
    for s in a.steps:
        print(f'[{s}]')
        bad += {'save': step_save, 'load': step_load, 'list': step_list, 'write': step_write, 'sum': step_sum, 'names': step_names,
                'widen': step_widen, 'carry': step_carry, 'storage': step_storage, 'slot': step_slot,
                'global': step_global, 'places': step_places, 'continue': step_continue,
                'cont': step_cont, 'bankplace': step_bankplace}[s](env, cases)
    print('PASS' if not bad else f'FAIL ({bad})')
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
