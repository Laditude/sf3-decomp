"""Regression checks of SF3X on the owner's Beetle save states (emulator: tools/sh2emu.py via emu/beetle.py).

    python test_states.py [BUILD_OUT] [STATES_DIR]

BUILD_OUT: a test-roster build's out folder (default Work/build/sf3x, which build_unified --test-roster
writes). STATES_DIR: the save states (default P:/Projects/Modding - SF3 Project/Work/states). Uses state 5 (Battle 2, boss alive)
and state 7 (Reserves screen, page 4). The build's data file, WRAM code and module edits are
written into the state's memory, so any build can be checked against the same states.
"""
import sys, struct, os, json
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(HERE, '..', 'tools', 'disc'))
from beetle import load
from iso import Iso
from state_patch import sf3x_block_writes

SF3X = os.path.join(HERE, '..', 'patches', 'sf3x')
OUT = sys.argv[1] if len(sys.argv) > 1 else os.path.normpath(os.path.join(HERE, '..', '..', '..', 'Work', 'build', 'sf3x'))
STATES = sys.argv[2] if len(sys.argv) > 2 else 'P:/Projects/Modding - SF3 Project/Work/states'
DISC = 'P:/Projects/Modding - SF3 Project/SF3Sync/GS-9203_V1.001.bin'
CANARY = bytes([0xAB, 0xCD]) * 64
X033_CART = 0x02580000                 # cart/boot.c x033_copy (build 63; 0x02442000 before)
fails = 0
_iso = Iso(DISC); _e = next(e for e in _iso.walk() if e['name'] == 'X011.BIN'); X011 = _iso.read(_e['lba'], _e['size'])


def ok(cond, msg):
    global fails
    print(('ok:   ' if cond else 'FAIL: ') + msg)
    fails += 0 if cond else 1


def state(n): return os.path.join(STATES, f'GS-9203_V1.001 b10.state{n}')


def x033_copy(c):
    """the cart's X033 copy as this build's boot makes it (cart/boot.c x033_copy): the state's copy is
    from the build that saved it, and its hooks point into that build's WRAM code"""
    x = bytearray(open(os.path.join(OUT, 'X033.BIN'), 'rb').read()[:0x5C90])
    df = open(os.path.join(OUT, 'BIBLIOGR.TXT'), 'rb').read(); r = struct.unpack_from('>I', df, 0x30)[0]
    while (n := struct.unpack_from('>H', df, r)[0]) != 0xFFFF:
        struct.pack_into('>I', x, n, struct.unpack_from('>I', x, n)[0] - 0x06078000 + X033_CART); r += 2
    c.write_bytes(X033_CART, bytes(x))


def fresh(n):
    """State n with this build's SF3X data file, WRAM code and (state 5) X002/X003/X007/X013 edits."""
    c, _ = load(state(n))
    c.write_bytes(0x02431000, open(os.path.join(OUT, 'BIBLIOGR.TXT'), 'rb').read())
    for a, d in sf3x_block_writes(OUT, os.path.join(SF3X, 'bin'), c.read_bytes(0x0602D54C, 300 * 24), X011):
        c.write_bytes(a, d)                                         # X001 block + item tables (build 37)
    c.wl(0x060367EC, 0x02431000 + c.rl(0x02431000 + 0x0C))          # XV_META for this data file
    x033_copy(c)
    if n == 5:
        for mod, base in (('X002.BIN', 0x0602A000), ('X003.BIN', 0x06036800), ('X007.BIN', 0x06054500), ('X013.BIN', 0x06080000)):
            for ln in open(os.path.join(OUT, mod + '.DFR'), encoding='utf-8'):
                f = ln.split(';')[0].strip().split(',')
                if len(f) == 3 and f[1]: c.write_bytes(base + int(f[0], 16), bytes.fromhex(f[2]))
    for a in (0x060111C0, 0x060128E8): c.stubs[a] = lambda cpu: cpu.r.__setitem__(0, 0)
    return c


def hp(c, unit): return struct.unpack('>h', c.read_bytes(c.call(0x0602A084, unit) + 0x82, 2))[0]


# 1. battle start: the map loader waits for the CD read queue first (PD fix, build 13)
c = fresh(5); calls = []
c.stubs[0x060120D8] = lambda cpu: (calls.append(('wait',)), cpu.r.__setitem__(0, 0))
c.stubs[0x0602A00C] = lambda cpu: (calls.append(('map', cpu.r[4], cpu.r[5])), cpu.r.__setitem__(0, 7))
r = c.call(c.rl(0x0605A380), 1, 0x55)
ok(calls == [('wait',), ('map', 1, 0x55)] and r == 7, f'battle start: wait, then map loader with its arguments ({calls})')

# 2. defeated-units list stays inside the turn list's 78-halfword buffer (build 13)
c = fresh(5); c.ww(c.call(0x0602A084, 128) + 0x82, 0)
buf = 0x060FC000
c.write_bytes(buf + 2 * 78, CANARY)
n = c.call(c.rl(0x0605AE38), buf)
ok(n == 1 and c.rw(buf) == 128 and c.rw(buf + 2) == 0xFFFF, 'defeated list with the boss down: [128]')
ok(c.call(c.rl(0x0605AE38), 0) == 1, 'defeated list with no buffer only counts')
x007 = [e for e in Iso(DISC).walk() if e['name'] == 'X007.BIN'][0]
d = Iso(DISC).read(x007['lba'], x007['size'])
side_off, gs_off, hp_off, flag_off = (struct.unpack_from('>h', d, a - 0x06054500)[0]
                                      for a in (0x06059C00, 0x06059C02, 0x06059C04, 0x06059C06))
side = c.rb(c.rl(0x0602A054) + gs_off)
for u in list(range(0, 60)) + list(range(128, 188)):
    r_ = c.call(0x0602A084, u); c.wb(r_ + side_off, side); c.ww(r_ + hp_off, 0); c.wb(r_ + flag_off, 1)
n = c.call(c.rl(0x0605AE38), buf)
ok(n == 77 and c.rw(buf + 2 * 77) == 0xFFFF and c.read_bytes(buf + 2 * 78, len(CANARY)) == CANARY,
   f'120 defeated units: capped at {n} + end mark, nothing past the buffer')

# 3. poison: negative HP is clamped before the unit-down call (PD fix, build 13)
c = fresh(5); seen = []
c.stubs[0x0608116C] = lambda cpu: (seen.append((cpu.r[4], cpu.r[5], hp(c, cpu.r[4]))), cpu.r.__setitem__(0, 0))
c.ww(c.call(0x0602A084, 129) + 0x82, (-5) & 0xFFFF)
c.call(c.rl(0x06081168), 129, 0)
ok(seen == [(129, 0, 0)], f'poison down: unit down called with HP 0 ({seen})')

# 4. victory list: force list + allied guests within the buffer (build 11)
c = fresh(5); c.ww(c.call(0x0602A084, 128) + 0x82, 0)
for a in (0x060120D8, 0x060124F4, 0x060124BC, 0x060124DC, 0x06012238, 0x06012510):
    c.stubs[a] = lambda cpu: cpu.r.__setitem__(0, 0)
n1 = c.call(0x0602A0F0, 0, buf)
c.write_bytes(buf + 2 * 78, CANARY); c.r[15] = buf
n2 = c.call(c.rl(0x0605AE48), buf + 2 * n1)
ok(n1 + n2 + 1 <= 78 and c.rw(buf + 2 * (n1 + n2)) == 0xFFFF and c.read_bytes(buf + 2 * 78, len(CANARY)) == CANARY,
   f'victory list: force {n1} + guests {n2} + end mark within 78')
for u in range(0x80 + 12, 0x80 + 62):
    r_ = c.call(0x0602A084, u); c.wb(r_ + 0x97, 0); c.ww(r_ + 0x82, 10)
c.r[15] = buf
n2 = c.call(c.rl(0x0605AE48), buf + 2 * n1)
ok(n1 + n2 == 77 and c.read_bytes(buf + 2 * 78, len(CANARY)) == CANARY, f'50 live guests: capped at {n2}')

# 5. Reserves faces: every page of the test roster gets a valid face (build 12)
disc = Iso(DISC); files = {e['dirindex']: e for e in disc.walk()}
def fdata(i): e = files[i]; return disc.read(e['lba'], e['size'])
c = fresh(7)
def file_load(cpu): cpu.write_bytes(cpu.r[5], fdata(cpu.r[4])); cpu.r[0] = 0
def part_load(cpu): cpu.write_bytes(cpu.r[5], fdata(cpu.r[4])[cpu.r[6]:cpu.r[6] + cpu.r[7]]); cpu.r[0] = 0
for a in (0x060120D8, 0x0607837C): c.stubs[a] = lambda cpu: cpu.r.__setitem__(0, 0)
c.stubs[0x060124F4] = c.stubs[0x060124BC] = file_load
c.stubs[0x06012510] = c.stubs[0x060124DC] = part_load
c.wl(0x0249F000, 0)                                   # empty the halved-portrait cache
sym = {l.split()[2].lstrip('_'): int(l.split()[0], 16) for l in open(os.path.join(SF3X, 'bin', 'cart_symbols.txt'))}
c.max_steps = 200_000_000
# build 32: ids the roster no longer defines leave the force when a save is read (the state's test
# roster may hold ids since removed from characters_ext.json)
c.call(sym['retire_undefined'], c.rl(0x060367F4) + 0x1000)
c.call(sym['x026_lists'])
full = []
for k in range(127):
    v = struct.unpack('>h', c.read_bytes(0x02462000 + 2 * k, 2))[0]
    if v <= 0: break
    full.append(v)
for p in range(0, len(full), 9):
    for k, v in enumerate(full[p:p + 9] + [-1]): c.write_bytes(0x0607E580 + 2 * k, struct.pack('>h', v))
    c.call(sym['x026_faces'])
missing = [cid for cid in full if struct.unpack('>i', c.read_bytes(0x02450000 + cid * 16, 4))[0] <= 0]
n_ext = len(__import__('json').load(open(os.path.join(SF3X, 'characters_ext.json'), encoding='utf-8'))['characters'])
ok(len(full) == n_ext and not missing, f'Reserves faces: {len(full)} members (of {n_ext}) over {(len(full) + 8) // 9} pages; without a face: {missing}')

# 6. force lists for 120-byte buffers (X002 0x0602B7FC at battle end, four X008 callers): at most
#    60 halfwords, no end mark when full (build 14; the end mark had hit 0x0602B7FC's saved PR)
c = fresh(5)
hook = c.rl(0x0602B90C)
big = 0x060FC400; c.write_bytes(big, bytes([0xFF]) * 0x200)
nfull = c.call(0x0602A0F0, 0, big)
c.write_bytes(buf, bytes(120) + CANARY)
n = c.call(hook, 0, buf)
same = c.read_bytes(buf, 120) == c.read_bytes(big, 120)
ok(hook != 0x0602A0F0 and nfull >= 60 and n == 60 and same and c.read_bytes(buf + 120, len(CANARY)) == CANARY,
   f'battle-end list: {nfull} members -> {n} listed in 120 bytes, nothing past the buffer')
n4 = c.call(hook, 4, buf); full4 = c.call(0x0602A0F0, 4, big)
ok(n4 == full4 < 60 and struct.unpack('>h', c.read_bytes(buf + 2 * n4, 2))[0] == -1,
   f'short list ({n4} deployed) keeps its end mark')
scn_ = {}                                              # build 84: the two S3 scenes with 120-byte buffers
for f_, off_ in (('X1BTL310.BIN', 0x117C), ('X1LECHA2.BIN', 0x2838)):
    p_ = os.path.join(OUT, f_ + '.DFR')
    e_ = {int(x[0], 16): x[2] for x in (ln.split(';')[0].strip().split(',') for ln in open(p_, encoding='utf-8')) if len(x) == 3} if os.path.exists(p_) else {}
    scn_[f_] = e_.get(off_, '')
ok(all(v.lower() == f'{hook:08x}' for v in scn_.values()), f'scene force lists through the same hook {hook:#x}: {scn_}')

# 7. class names (build 15): an extra class's name comes from the data file through the text reader,
#    the game's classes from the game's messages; the class shown (+0x72) follows the class block
wsym = {l.split()[2].lstrip('_'): int(l.split()[0], 16) for l in open(os.path.join(SF3X, 'bin', 'symbols.txt'))}
c = fresh(5)
def read_msg(mid):
    c.call(wsym['sf3x_msg_open'], mid)
    out = ''
    for _ in range(24):
        code = c.call(0x060392CC) & 0xFFFF
        if code == 0: break
        out += chr(code) if 0x20 <= code < 0x7F else '{%04X}' % code
    return out
_cls = json.load(open(os.path.join(SF3X, 'classes_ext.json'), encoding='utf-8'))['classes']   # the first new class id's
CLASS_6B = next(c['name'] for c in _cls if int(c.get('id', '0x6B'), 16) == 0x6B)       # name (build 81: Jane's, 0x6B)
names = (read_msg(0xB00 + 0x6B), read_msg(0xB00 + 0x20), read_msg(0x19F + 0x20))
ok(names[0] == CLASS_6B and names[1] == names[2] == 'Hero', f'class names read: {names}')
c.call(wsym['sf3x_class_refresh_all'])
# roster.csv (12 Oct 2026): Synbios and Julian show Swordsman (game class 0x00) at their first
# promotion, Gracia her game class (Godchild 0x34)
shown = [c.rb(0x06033BE0 + 0xB0 * i + 0x72) for i in (0, 7, 31)]
ok(shown == [0x00, 0x00, 0x34], f'class shown after a load: Synbios/Julian/Gracia {[hex(x) for x in shown]}')

# 8. specials 0x100..0x1FF (build 16): override rows, power, effect, status flags and names; units
#    without overrides get exactly the original lists
csym = {l.split()[2].lstrip('_'): int(l.split()[0], 16) for l in open(os.path.join(SF3X, 'bin', 'cart_symbols.txt'))}
c = fresh(5)
for a in (0x060137BC,): c.stubs[a] = lambda cpu: cpu.r.__setitem__(0, 3)       # rand(8) -> 3
b1, b2 = 0x060FC000, 0x060FC100
same = True
for u in [i for i in range(60) if c.rb(0x06033BE0 + 0xB0 * i)] + [0x80, 0x83]:
    if u == 7: continue
    for mask in (1, 2):
        n1 = c.call(0x060839D4, u, mask, b1); n2 = c.call(csym['sp_candidates'], u, mask, b2)
        if n1 != n2 or c.read_bytes(b1, 4 * n1) != c.read_bytes(b2, 4 * n2): same = False
ok(same, 'specials: units without overrides get the original candidate lists')
n = c.call(csym['sp_candidates'], 7, 1, b2)
lst = [c.rl(b2 + 4 * k) for k in range(n)]
ok(0x100 in lst, f'specials: Julian (override) can fire {[hex(x) for x in lst]}')
c.ww(0x06087EB4, 0x100); c.wl(0x06087E98, 0x80)
pw = c.call(csym['sp_power'], 0) & 0xFFFF
res = (c.rb(c.call(0x0602A084, 0x80) + 0x8D) ^ 0x80) - 0x80
ok(pw == 40 * (100 - res) // 100 + (c.call(0x0608288C, 0x100) & 0xFFFF) or pw == 40 * (100 - res) // 100, f'specials: fixed power 40 vs resist {res} -> {pw}')
ok(c.call(csym['sp_effect'], 0x100) == 0x8300 and c.call(csym['sp_effect'], 0x1FF) == 0xFFFFFFFF, 'specials: effect descriptor 0x8300, none for an undefined id')
ok(c.call(csym['sp_member'], 0x100, 0x06087158) == 1 and c.call(csym['sp_member'], 0x100, 0x060871B4) == 0,
   'specials: status flags (sleep yes, poison no)')
ok(read_msg(0xC00 + 0x100) == 'Test Wave' and read_msg(0xC00 + 0x1C) == read_msg(0x71B + 0x1C), f'special names: {read_msg(0xC00 + 0x100)!r}, {read_msg(0xC00 + 0x1C)!r}')

# 9. names inside messages (text codes 7 and 0x13) use X003's nested reader: same virtual ids
def read_msg2(mid):
    c.call(wsym['sf3x_msg_open2'], mid)
    out = ''
    for _ in range(24):
        code = c.call(0x06039470) & 0xFFFF
        if code == 0: break
        out += chr(code) if 0x20 <= code < 0x7F else '{%04X}' % code
    return out
n2 = (read_msg2(0xC00 + 0x100), read_msg2(0xC00 + 0x1C), read_msg2(0xB00 + 0x6B), read_msg2(0xB00 + 0x20))
ok(n2 == ('Test Wave', 'Thunder Shock', CLASS_6B, 'Hero'), f'names in messages (nested reader): {n2}')

# 10. item names and descriptions (build 20): items 300+ named from the data file (they used to show
#     monster names), game items through the new bases unchanged
it = (read_msg(0xE00 + 0x0C) == read_msg(0x51C + 0x0C), read_msg(0xE00 + 300), read_msg2(0xE00 + 301),
      read_msg(0x1000 + 300)[:15], read_msg(0x1000 + 0x0C) == read_msg(0x3A6 + 0x0C))
ok(it == (True, 'Test Blade', 'Test Herb', 'SF3X test item:', True), f'item names/descriptions: {it}')

# 11. monster-look characters (build 21): specials use the normal attack animation (their combat
#     model is the monster's, without weapon-slot special animations); party models keep 0x80..
c = fresh(5)
c.wl(0x06087E84, 69); c.wb(0x06087F40, 0); c.ww(0x06087F50, 0)
s69 = c.call(csym['sp_slot'], 0, 5, 0) & 0xFFFFFFFF; a69 = c.rw(0x06087F50)
c.wl(0x06087E84, 7); c.ww(0x06087F50, 0)
s7 = c.call(csym['sp_slot'], 0, 0x100, 0); a7 = c.rw(0x06087F50)
ok(s69 == 0xFFFFFFFF and a69 in (0x30, 0x60, 0x70) and s7 == 0 and a7 == 0x80,
   f'special animation: Brute (monster look) slot {s69:#x} anim {a69:#x}; Julian slot {s7} anim {a7:#x}')

# 12. file loads of ported scenes (build 22, cart/hooks.s port_load): thunk 0x02431200 + 8 * loader
#     maps the scene's (S2) file id through the data file's port map, other arguments and the stack
#     untouched; without a map, or for an unmapped id, the id goes through unchanged
c = fresh(5); got = []
for k, a in enumerate((0x06012238, 0x0601249C, 0x060124BC, 0x060124DC, 0x060124F4, 0x06012510)):
    c.stubs[a] = lambda cpu, k=k: (got.append((k, cpu.r[4], cpu.r[5], cpu.r[6], cpu.r[7])), cpu.r.__setitem__(0, 0))
df = open(os.path.join(OUT, 'BIBLIOGR.TXT'), 'rb').read()
pm = struct.unpack_from('>I', df, 0x44)[0]
tab = struct.unpack_from('>I', df, pm)[0] if pm else 0
cnt = struct.unpack_from('>H', df, tab)[0] if tab else 0
probe = [i for i in range(cnt) if struct.unpack_from(">H", df, tab + 2 + 2 * i)[0] not in (0xFFFF, i)][:1] or [0x81]
want = [struct.unpack_from('>H', df, tab + 2 + 2 * i)[0] if i < cnt else i for i in probe]
c.call(0x02431200 + 8 * 2, probe[0], 0x11, 0x22, 0x33)
c.call(0x02431200 + 8 * 5, 0x7FFF, 0x44, 0, 0)
ok(got == [(2, want[0], 0x11, 0x22, 0x33), (5, 0x7FFF, 0x44, 0, 0)],
   f'port loads: {"map" if cnt else "no map"}; S2 id {probe[0]:#x} -> {got[0][1]:#x} via loader 2, out-of-range id unchanged ({got})')

# 12b. voice clips (build 57): thunk entry 7 of a source goes to X039 0 (0x060C0100, r4 file id, r5 sector
#      offset) with the id mapped like a file load: S1's VOICE.DAT (S1 file 0x145) is the merged disc's copy
voice = []
c.stubs[0x060C0100] = lambda cpu: (voice.append((cpu.r[4], cpu.r[5])), cpu.r.__setitem__(0, 0))
t1 = struct.unpack_from('>I', df, pm + 4)[0] if pm else 0
n1 = struct.unpack_from('>H', df, t1)[0] if t1 else 0
want_v = struct.unpack_from('>H', df, t1 + 2 + 2 * 0x145)[0] if 0x145 < n1 else None
got.clear(); c.call(0x02431200 + 8 * (8 * 1 + 7), 0x145, 0x57B); c.call(0x02431200 + 8 * (8 * 1 + 0), 0x145, 0)
ok(want_v not in (None, 0xFFFF) and voice == [(want_v, 0x57B)] and got and got[0][1] == want_v,
   f'voice clip thunk (S1): file 0x145 -> {voice} (map {want_v if want_v is None else hex(want_v)}; loader thunk gives {got[:1]})')

# 13. scenario banks (build 23, cart/banks.c): a portal scene number switches the bank before the
#     scene loads (table pointer, scene/entry, flags swapped except the shared ones); back again
c = fresh(5); loads = []
c.stubs[0x0602CE78] = lambda cpu: (loads.append((cpu.r[4], c.rw(c.rl(0x0602A054) + 0x10), c.rw(c.rl(0x0602A054) + 0x12))), cpu.r.__setitem__(0, 0))
c.wl(0x060367F4, 0x02400000)                                       # XV_CART (set at boot on the real run)
bo = struct.unpack_from('>I', df, 0xF0)[0]
gs = c.rl(0x0602A054); flag = lambda n: c.rb(0x06030FA0 + (n >> 3)) >> (n & 7) & 1
def setflag(n, v): c.wb(0x06030FA0 + (n >> 3), (c.rb(0x06030FA0 + (n >> 3)) & ~(1 << (n & 7))) | (v << (n & 7)))
setflag(0x250, 1); setflag(0x110, 1); setflag(0x111, 0); setflag(0x54, 1); setflag(0x423, 1); setflag(0x88A, 1); before = c.rl(0x06030260)
c.ww(gs + 0x10, 0x1C0); c.call(csym['scene_load'], 2)
if bo:
    nb, npt = struct.unpack_from('>HH', df, bo)
    pt = struct.unpack_from('>BBHH', df, bo + 8 + 12 * nb)                # portal 0x1C0 (bank entries: 12 bytes)
    tab = next((struct.unpack_from('>I', df, bo + 8 + 12 * i + 4)[0] for i in range(nb) if df[bo + 8 + 12 * i] == pt[0]), None)
    bank0 = 0x027E0000 if struct.unpack_from('>I', df, 0x3C)[0] else 0x0602F7D0
    there = (loads[-1], c.rb(0x02401000 + 0x6000), c.rl(0x06030260), flag(0x250), flag(0x110) and flag(0x54) and flag(0x423) and flag(0x88A))
    # build 78: a scenario bank's table is its cart copy (cart/banks.c portal_rows, 512 rows a bank)
    want = ((2, pt[2], pt[3]), pt[0], 0x02680000 + 0x2000 * (pt[0] - 1), 0, 1) if tab else ((2, pt[2], pt[3]), 0, before, 1, 1)
    ok(there == want,
       f'banks: portal 0x1C0 -> bank {there[1]} scene {there[0][1]} entry {there[0][2]}, table {there[2]:#x}, own flag {there[3]}, shared flags (system, force value, S1/S2 story outcomes 0x423/0x88A) {there[4]}')
    # the leader / scenario bytes (game state +0x100..+0x102) follow the bank: the bank entry's defaults
    # on first entry, the old bank's own values back on return
    ent = next((df[bo + 8 + 12 * i:bo + 20 + 12 * i] for i in range(nb) if df[bo + 8 + 12 * i] == pt[0]), bytes(12))
    s3gs = (7, 3, 3); lead = struct.unpack_from('>H', ent, 10)[0]
    want_gs = ((lead & 0xFF) if lead & 0x8000 else 7, ent[1] or 3, ent[1] or 3)
    in2 = tuple(c.rb(gs + 0x100 + i) for i in range(3))
    ok(in2 == want_gs, f'banks: in bank {pt[0]} leader/scenario {in2} (want {want_gs})')
    setflag(0x111, 1); c.ww(gs + 0x10, 0x1C1); c.call(csym['scene_load'], 0)
    back = (c.rb(0x02401000 + 0x6000), c.rl(0x06030260) in (before, bank0), flag(0x250), flag(0x110), flag(0x111))
    ok(back == (0, True, 1, 1, 1), f'banks: portal 0x1C1 back to bank 0: (bank, table, flag 0x250, 0x110, 0x111 set in bank 2) {back}')
    gs0 = tuple(c.rb(gs + 0x100 + i) for i in range(3))
    g31 = c.call(0x0602A084, 31); c.wb(g31 + 0x98, 3)
    own = c.call(csym['x007_unit_req'], 31) == g31
    c.wb(g31 + 0x98, 0); c.ww(g31 + 0x82, 0)
    standin = c.call(csym['x007_unit_req'], 31) != g31 and c.rw(c.call(csym['x007_unit_req'], 31) + 0x82) > 0
    ok(gs0 == s3gs and own and standin, f'banks: back in bank 0 leader/scenario {gs0}; Gracia check: deployed -> her record {own}, not deployed -> alive stand-in {standin}')
else:
    ok(loads == [(2, 0x1C0, 0)] and c.rl(0x06030260) == before and flag(0x50) == 1,
       f'banks: no bank block, a portal number passes through unchanged ({loads})')

# 13b. portal rows (build 78, cart/banks.c portal_rows): X002's scene loop reads the row of the scene number
#      before the scene loader resolves a portal (battle or room, battle id, map), so at boot every bank's
#      table gets, at 0x1C0 + k, a copy of portal k's target row (bank 0: its cart table; banks 1-5: cart copies)
c = fresh(5); c.wl(0x060367F4, 0x02400000)
if bo and struct.unpack_from('>I', df, 0x3C)[0]:
    c.stubs[0x060124F4] = lambda cpu: cpu.r.__setitem__(0, 0xFFFFFFFF)     # no disc reads (the banks' data files)
    nb, npt = struct.unpack_from('>HH', df, bo)
    ents = {df[bo + 8 + 12 * i]: (struct.unpack_from('>H', df, bo + 10 + 12 * i)[0], struct.unpack_from('>I', df, bo + 12 + 12 * i)[0])
            for i in range(nb)}
    c.write_bytes(0x02680000, bytes(0xA000))
    for k in range(npt): c.write_bytes(0x027E0000 + 16 * (0x1C0 + k), bytes(16))
    c.call(csym['bank_boot'])
    tab_at = lambda b: 0x027E0000 if b == 0 else 0x02680000 + 0x2000 * (b - 1)
    rows_ok, copies_ok, n_ = True, True, 0
    for b, (rows, off) in ents.items():
        if b and c.read_bytes(tab_at(b), 16 * min(rows, 0x1C0)) != df[off:off + 16 * min(rows, 0x1C0)]: copies_ok = False
    for k in range(npt):
        pb, _, sc, _ = struct.unpack_from('>BBHH', df, bo + 8 + 12 * nb + 8 * k)
        if pb not in ents and pb != 0: continue
        want_row = c.read_bytes(tab_at(pb) + 16 * sc, 16)
        for b in [0] + [x for x in ents if x]:
            if c.read_bytes(tab_at(b) + 16 * (0x1C0 + k), 16) != want_row: rows_ok = False
        n_ += 1
    ok(rows_ok and copies_ok and n_ > 0, f'portal rows: {n_} portals, banks {sorted(ents)}: tables copied {copies_ok}, '
                                         f'rows at the portal numbers = the targets\' rows {rows_ok}')

# 13c. a mixed monster bank's origins (build 78, cart/banks.c mon_origin; tools/monsters/mixbank.py): bank data
#      version 12, +0x50: {u8 scenario bank, u8 id} per id, 0xFF = none; other banks: (bank, id)
c = fresh(5); c.wl(0x060367F4, 0x02400000)
if bo:
    bd_ = bytearray(0x60); bd_[0:4] = b'SF3B'; struct.pack_into('>II', bd_, 4, 12, 3); struct.pack_into('>I', bd_, 0x50, 0x54)
    bd_[0x54:0x5A] = bytes([1, 0x6A, 0xFF, 0xFF, 2, 0xBB])
    c.write_bytes(0x02740000, bytes(bd_)); c.wb(0x02401000 + 0x6000, 4)
    got = [c.call(csym['mon_origin'], i) & 0xFFFFFFFF for i in range(4)]
    c.wb(0x02401000 + 0x6000, 2); own = c.call(csym['mon_origin'], 0x91) & 0xFFFFFFFF
    c.wb(0x02401000 + 0x6000, 0)
    ok(got == [0x16A, 0xFFFFFFFF, 0x2BB, 0xFFFFFFFF] and own == 0x291,
       f'monster origins: mixed bank ids 0-3 -> {[hex(x) for x in got]} (S1 Titan, none, S2 0xBB, past the count); bank 2 id 0x91 -> {own:#x}')

# 13d. monster portraits per bank (build 78; data file +0xD8, src/sf3x.c sf3x_face_select, cart banks.c
#      bank_face_file): a bank's monster gets its bank's portrait 64 + k (k: its group in the bank's list) and
#      the face file is the bank's; bank 0 keeps S3's list and FACE64M
c = fresh(5); c.wl(0x060367F4, 0x02400000)
po = struct.unpack_from('>I', df, 0xD8)[0] if len(df) > 0xDC else 0
if po:
    res = []
    rec = c.call(0x0602A084, 0x80)
    for k in range(struct.unpack_from('>H', df, po)[0]):
        b_, _, fid_, lo = struct.unpack_from('>BBHI', df, po + 4 + 8 * k)
        words, o_ = [], po + lo
        while struct.unpack_from('>H', df, o_)[0] != 0xFFFF: words.append(struct.unpack_from('>H', df, o_)[0]); o_ += 2
        g, want = 0, None
        for w_ in words:
            if w_ == 999: g += 1
            elif want is None: want = (w_, g)
        c.wb(0x02401000 + 0x6000, b_); c.wb(rec + 0x78, want[0])
        got = c.call(wsym['sf3x_face_select'], 0x80, 0x0608E8C8) & 0xFFFFFFFF
        res.append((b_, want[0], got == (0x80 | (64 + want[1])), c.call(csym['bank_face_file']) == fid_))
    c.wb(0x02401000 + 0x6000, 0); c.wb(rec + 0x78, 0x73)
    c.write_bytes(0x060FD000, struct.pack('>4H', 999, 999, 0x73, 0xFFFF))     # a list as X017's (X017 isn't loaded here)
    s3 = c.call(wsym['sf3x_face_select'], 0x80, 0x060FD000) & 0xFFFFFFFF
    c.wb(rec + 0x78, 0x01)                                                    # in no list: a made portrait (flag +0x20 bit 1)
    made = c.call(wsym['sf3x_face_select'], 0x80, 0x060FD000) & 0xFFFFFFFF
    want_made = 0x180 if df[0x23] & 2 else 0xFFFFFFFF
    ok(all(r[2] and r[3] for r in res) and s3 == 0x82 and c.call(csym['bank_face_file']) == 0 and made == want_made,
       f'monster portraits per bank: (bank, monster, portrait from its list, face file) {res}; bank 0 monster 0x73 -> {s3:#x} '
       f'(S3 group 2); a monster with none -> {made:#x} (want {want_made:#x}: made from its figure)')

# 14. ported scenes' force lists (build 23, cart/hooks.s port_enum): thunk entry 6 lists at most 60
#     members into the scene's 120-byte buffer (S2 HQs, churches and battles list the force on the stack)
c = fresh(5); buf = 0x060FC000
c.write_bytes(buf + 120, CANARY)
n = c.call(0x02431200 + 8 * 6, 0, buf)
full = c.call(0x0602A0F0, 0, 0x060FD000)
ok(n <= 60 and c.read_bytes(buf + 120, len(CANARY)) == CANARY and n == min(full, 60),
   f'port force list: {n} of {full} members listed, nothing past 120 bytes')

# 15. monster banks (build 23, cart/banks.c): after X007 loads X019 a ported scenario's bank points the
#     stats table at its bank data ('SF3B' at 0x02700000 + 0x10000 * bank); at battle start
#     (x007_preload) X005's alias and X007's music list, sprite sets, HUD figures and ENEMY*.CHP ids
#     follow the bank; bank 0 gets S3's alias back
c = fresh(5); c.wl(0x060367F4, 0x02400000)
c.stubs[0x060124F4] = lambda cpu: (c.wl(0x060A0000, 0x060A0EB0), cpu.r.__setitem__(0, 100))
c.write_bytes(0x02720000, b'SF3B' + struct.pack('>IIIIIII', 3, 191, 0x28, 0x100, 0x200, 0x300, 0x400) + struct.pack('>HHHH', 1360, 1361, 1362, 0))
c.write_bytes(0x02720200, bytes([0x9C, 0x42, 0xFF, 0]))
WORDS = (0x060A0000, 0x06056750, 0x0604141C, 0x06054D70, 0x06054C74, 0x06054D74, 0x06054CD0, 0x06054CD4)
s3w = tuple(c.rl(a) for a in WORDS[1:])
res = []
for bank in (2, 0):
    c.wb(0x02401000 + 0x6000, bank); c.call(csym['x019_load'], 0x1D5, 0x060A0000, 0, 0); c.call(csym['bank_battle_start'])
    res.append(tuple(c.rl(a) for a in WORDS))
banked = struct.unpack_from('>I', df, 0xF0)[0] != 0
want2 = (0x02720028, 0x02720100, 0x02720200, 0x02720300, 0x02720400, 1360, 1361, 1362) if banked else (0x060A0EB0,) + s3w
ok(res[0] == want2 and res[1][0] == 0x060A0EB0 and res[1][2] == 0x06041824 and s3w[1] == 0x06041824,
   'monster banks: bank 2 ' + ' '.join(f'{v:#x}' for v in res[0]) + '; bank 0 stats/alias ' + f'{res[1][0]:#x}/{res[1][2]:#x}')

# 16. battle sprite sheets (build 25, cart/banks.c chr_register): a sheet whose frames reach past S3's
#     largest is registered in place, and its frames from 0x4A000 on are copied to the cart and the
#     frame tables point there; a small sheet, or one outside battle, is registered as the game does
def sheet(far):
    d = bytearray(0x60000)
    for k, (fr, tab) in enumerate(((0x1000, 0x100), (far, 0x140))):     # two entries, one frame each
        struct.pack_into('>HHHHHHHHII', d, 0x18 * k, 0x1F0 + k, 40, 40, 0x400, 0x1428, 0, 0, 0, tab, 0x180)
        struct.pack_into('>II', d, tab, fr, 0)
        d[fr:fr + 8] = bytes([0x11 * (k + 1)] * 8)
    struct.pack_into('>H', d, 0x30, 0xFFFF)
    return bytes(d)
res = []
for far, battle in ((0x50000, 1), (0x40000, 1), (0x50000, 0)):
    c = fresh(5); c.wl(0x060367F4, 0x02400000)
    c.ww(c.rl(0x0602A054) + 0x18, battle)
    c.write_bytes(0x00210000, sheet(far)); c.write_bytes(0x02600000 + far, bytes(8))
    c.call(csym['chr_register'], 0x00210000)
    near, farp = c.rl(c.rl(0x00210000 + 16)), c.rl(c.rl(0x00210000 + 0x18 + 16))
    res.append((near, farp, c.read_bytes(farp, 8) == bytes([0x22] * 8)))
ok(res == [(0x00211000, 0x02650000, True), (0x00211000, 0x00250000, True), (0x00211000, 0x00260000, True)],
   'battle sprite sheets: big sheet ' + ', '.join(f'{a:#x}/{b:#x}' for a, b, _ in res[:1]) + ' (frame past 0x4A000 on the cart); '
   'small sheet and outside battle stay in place ' + str(res[1:]))

# 17. force context (build 27, cart/force.c): stores follow the controlled force; ctx push/set/pop;
#     store_merge adds the stores together
c = fresh(5); c.wl(0x060367F4, 0x02400000)
gs = c.rl(0x0602A054); gold = lambda: c.rl(gs + 0x0C)
c.write_bytes(0x02401000 + 0x6910, bytes(0x1700))                     # no force-context data yet
c.wl(gs + 0x0C, 1000); c.call(csym['store_sync'])                      # adopted as force 3's store
c.call(csym['ctx_push']); c.call(csym['store_bind'], 5, 5); c.call(csym['ctx_set'], 5, 0x30)
inside = (gold(), c.rb(gs + 0x100), c.rb(gs + 0x102)); c.wl(gs + 0x0C, 77)
c.call(csym['ctx_pop']); after = (gold(), c.rb(gs + 0x100), c.rb(gs + 0x102))
c.call(csym['store_merge']); merged = gold()
ok(inside == (0, 0x30, 5) and after[0] == 1000 and after[2] == 3 and merged == 1077,
   f'force context: inside {inside}, after pop {after}, merged gold {merged}')

# 17b. one purse from Scenario 3 on (build 57, cart/banks.c scene_load): a scene load in S1's or S2's
#      bank keeps the forces' stores apart; in S3's bank (bank 0) the title (0), Gabriel's room (1) and
#      a pending new game don't merge, the first story scene does (force 1's 300 gold + force 3's 1000)
def purse(bank, scene, pending):
    c = fresh(5); c.wl(0x060367F4, 0x02400000); g_ = c.rl(0x0602A054)
    c.stubs[0x0602CE78] = lambda cpu: cpu.r.__setitem__(0, 0)
    c.write_bytes(0x02401000 + 0x6910, bytes(0x1700)); c.wb(0x02401000 + 0x6000, bank)
    c.wl(0x02560D04, pending); c.wl(0x02560D00, 0xFFFFFFFF)
    c.wb(g_ + 0x102, 1); c.wl(g_ + 0x0C, 300); c.call(csym['store_sync'])
    c.wb(g_ + 0x102, 3); c.call(csym['store_sync']); c.wl(g_ + 0x0C, 1000)
    c.ww(g_ + 0x10, scene); c.ww(g_ + 0x12, 1); c.call(csym['scene_load'], 0)
    return c.rb(0x02401000 + 0x6910 + 1), c.rl(g_ + 0x0C)
pr = {k: purse(*k) for k in ((1, 0x26, 0), (2, 0x2E, 0), (0, 0, 0), (0, 1, 0), (0, 0x2B, 1), (0, 0x2B, 0))}
ok(pr[(0, 0x2B, 0)] == (1, 1300) and all(v[0] == 0 for k, v in pr.items() if k != (0, 0x2B, 0)),
   f'one purse from Scenario 3 on: (bank, scene, new game pending) -> (merged, gold) {pr}')

# 17c. combat backdrop layer (build 59, cart/banks.c x006_map_view): in S1's bank a map loaded for a
#      battle gets map-header bit 0x08 (NBG0 bitmap for X007's backdrop) before X006's display set-up;
#      S1 field scenes on the same map and other banks' maps are left as they are
def mapview(bank, battle, b0=0x27):
    c = fresh(5); c.wl(0x060367F4, 0x02400000); g_ = c.rl(0x0602A054); seen = []
    c.stubs[0x06045504] = lambda cpu: (seen.append(cpu.rb(cpu.rl(0x06048700))), cpu.r.__setitem__(0, 0))
    c.wb(0x02401000 + 0x6000, bank); c.ww(g_ + 0x18, battle)
    c.wl(0x06048700, 0x002F0000); c.wb(0x002F0000, b0)
    c.call(csym['x006_map_view'])
    return seen
mv = [mapview(1, 1), mapview(1, 0), mapview(0, 81, 0x0F), mapview(2, 41, 0x07)]
ok(mv == [[0x2F], [0x27], [0x0F], [0x07]], f'combat backdrop layer: S1 battle, S1 field, S3 battle, S2 battle -> header byte 0 seen by X006 {mv}')

# 18. required units (build 27, cart/rules.c): S3's protagonist checks count only deployed units
c = fresh(5); r7 = c.call(0x0602A084, 7)
c.wb(r7 + 0x98, 0); c.ww(r7 + 0x82, 0)
und = c.rw(c.call(csym['x007_unit_after'], 7) + 0x82)                 # not deployed: alive
c.wb(r7 + 0x98, 3)
dep = c.rw(c.call(csym['x007_unit_after'], 7) + 0x82)                 # deployed and down: down
ok(und > 0 and dep == 0, f'required units: Julian down but not deployed -> HP {und}; deployed -> HP {dep}')

# 19. portraits in ported banks (build 29, cart/faces.c): with bank data version 4 the bank's face
#     table replaces X022's in memory (S3's comes back in other banks), X002 slot 67 reads the bank's
#     NPC table and gives bank numbers for second-tier characters (256 + c) and the leader
c = fresh(5); c.wl(0x060367F4, 0x02400000); gs = c.rl(0x0602A054)
bank = lambda b: c.wb(0x02401000 + 0x6000, b)
tab = b''.join(struct.pack('>III', 0xED if k == 0 else 1000 + k, 0, 0x1000) for k in range(300))
c.write_bytes(0x02720000, b'SF3B' + struct.pack('>IIIIIII', 4, 0, 0x34, 0, 0, 0, 0) + bytes(8)
              + struct.pack('>III', 0x100, 0x1000, 0x1100))
c.write_bytes(0x02720100, tab)
c.write_bytes(0x02721000, struct.pack('>hBBhBB', 5, 130, 0, -1, 0, 0))
c.write_bytes(0x02721100, struct.pack('>HHHH', 0xF0, 180, 0xFFFF, 0))
s3tab = b''.join(struct.pack('>III', 0xED + k % 60, 0, 0x1000) for k in range(300))
c.write_bytes(0x060765B0, s3tab)                                         # X022 in memory, S3's layout
e120 = lambda: c.rl(0x060765B0 + 12 * 120)
r3 = c.call(0x0602A084, 3); c.wb(r3 + 0x78, 80)                         # character 3, second promotion
c.wb(gs + 0x102, 2)
res = []
for b in (2, 0):
    bank(b); c.call(csym['faces_sync'])
    res.append((e120(), c.call(csym['x002_actor_face'], 3), c.call(csym['x002_actor_face'], 60), c.rl(0x0602B9F8)))
banked = struct.unpack_from('>I', df, 0xF0)[0] != 0
ok(not banked or res == [(1120, 259, 180, 0x02721000), (0xED, 123, 0xF0, 0x0602D3B0)],
   f'portraits: bank 2 (face 120 file, tier-2 char 3, leader, NPC table) {res[0]}; bank 0 {res[1]}')

# 20. dialogue faces 300-511 (build 31, cart/faces.c): with X022 in memory faces_sync points X022's
#     four table literals and four limits at the cart table; the data file's +0xF8 block fills 300+
c = fresh(7)
x022_in = c.rl(0x060765B0) == 0xED and c.rl(0x06074CB4) == 0x060765B0
dsize = c.rl(0x02431000 + 8); at = (dsize + 3) & ~3
c.write_bytes(0x02431000 + at, struct.pack('>HH', 300, 1) + c.read_bytes(0x060765B0 + 12 * 3, 12))
c.wl(0x02431000 + 0xF8, at)
c.call(csym['faces_sync'])
lits = [c.rl(a) for a in (0x06073D60, 0x06074C30, 0x06074CB4, 0x06074D3C)]
lims = [c.rw(a) for a in (0x0607391A, 0x06074C2A, 0x06074CB0, 0x06074D36)]
st = [c.call(0x06074C44, f) & 0xFFFFFFFF for f in (3, 300, 301, 511, 512)]
same3 = c.read_bytes(0x02562000 + 12 * 300, 12) == c.read_bytes(0x060765B0 + 12 * 3, 12)
ok(x022_in and lits == [0x02562000] * 4 and lims == [511] * 4 and same3 and st[1] != 0xFFFFFFFF
   and st[2] == st[3] == 0xFFFFFFFF and st[4] == 0xFFFFFFFD,
   f'dialogue faces: X022 in memory {x022_in}, literals {[hex(x) for x in lits]}, limits {lims}, '
   f'state of faces 3/300/301/511/512 {[hex(x) for x in st]}')

# 21. movement types (build 32): an extension character's own movement type (characters_ext.json
#     'movement', character table byte 7) replaces its stats row's at battle start (X007 preload)
c = fresh(5)
for a in (0x060120D8, 0x060124F4, 0x060124BC, 0x060124DC, 0x06012238, 0x06012510):
    c.stubs[a] = lambda cpu: cpu.r.__setitem__(0, 0)
cx = __import__('json').load(open(os.path.join(SF3X, 'characters_ext.json'), encoding='utf-8'))
want = {ch['id']: ['Unknown', 'Normal', 'Centaur', 'Beast', 'Tank', 'Flying', 'Floating', 'Aquatic', 'Archer',
                   'Bowknight', 'Elf', 'Mage', 'Healer'].index(ch['movement']) for ch in cx['characters'] if 'movement' in ch}
s3_before = [c.rb(0x06033BE0 + 0xB0 * i + 0x51) for i in range(60)]
c.call(csym['x007_preload'])
got = {i: c.rb(c.call(0x0602A084, i) + 0x51) for i in want}
bad = {i: (got[i], v) for i, v in want.items() if got[i] != v}
ok(not bad and [c.rb(0x06033BE0 + 0xB0 * i + 0x51) for i in range(60)] == s3_before,
   f'movement types: {len(want)} extension characters set ({sum(1 for v in want.values() if v == 6)} floating, '
   f'{sum(1 for v in want.values() if v == 5)} flying); wrong {bad}; S3 characters unchanged')

# 22. combat scenery (build 33, cart/banks.c scenery): at battle start a version-6 bank points X014's
#     scenery table (literal 0x060904A0) and background file (0x06090548 / 0x060905D0) at its own;
#     X014's lookup then finds the bank's record; bank 0 gets S3's back
c = fresh(5); c.wl(0x060367F4, 0x02400000)
x014_in = c.rl(0x060904A0) == 0x06099EDC and c.rl(0x06090548) == 0x22
blk = struct.pack('>HH', 1, 1234) + struct.pack('>IIHHHH', 999, 700, 5, 2, 0, 0xFFFF) + bytes([0xFF] * 4) + bytes(12)
c.write_bytes(0x02720000, b'SF3B' + struct.pack('>IIIIIII', 7, 0, 0x40, 0, 0, 0, 0) + bytes(8) + struct.pack('>IIIIII', 0, 0, 0, 0, 0x100, 0x200))
c.write_bytes(0x02720100, blk)
c.write_bytes(0x02720200, bytes([0x31, 0x12, 0xFF, 0]))          # version 7: monster 0x31 shows model 0x12
res = []
for bank in (2, 0):
    c.wb(0x02401000 + 0x6000, bank); c.call(csym['bank_battle_start'])
    c.wl(c.rl(0x0602A054) + 0x18, 0); c.ww(c.rl(0x0602A054) + 0x1A, 999)
    res.append((c.rl(0x060904A0), c.rl(0x06090548), c.rl(0x060905D0), c.call(0x06090468, 999), c.call(0x0609050C, 999) & 0xFFFF,
                c.call(0x06099DE0, 0x31), c.call(0x06099DE0, 0x7B)))
banked = struct.unpack_from('>I', df, 0xF0)[0] != 0
ok(x014_in and (not banked or (res[0] == (0x22720104, 1234, 1234, 0x22720104, 5, 0x12, 0x7B)
                               and res[1][:3] == (0x06099EDC, 0x22, 0x22) and res[1][3] == 0x06099EDC and res[1][5:] == (0x31, 0x47))),
   f'combat scenery and models: bank 2 {[hex(x) for x in res[0]]}; bank 0 {[hex(x) for x in res[1]]}')

# 23. a bank's own combat models (build 35, bank data version 8 +0x40): models past S3's 0xD2 are the
#     bank's files; X014's model count grows and its model -> file step calls the cart (hooks.s
#     x014_model_file); bank 0 gets S3's code, literal and count back
c.write_bytes(0x02720000, b'SF3B' + struct.pack('>IIIIIII', 8, 0, 0x44, 0, 0, 0, 0) + bytes(8) + struct.pack('>IIIIIII', 0, 0, 0, 0, 0x100, 0x200, 0x300))
c.write_bytes(0x02720300, struct.pack('>HHHH', 0xD2, 2, 2001, 2002))
res = []
for bank in (2, 0):
    c.wb(0x02401000 + 0x6000, bank); c.call(csym['bank_battle_start'])
    res.append((c.read_bytes(0x06098CF0, 6).hex(), c.rl(0x06098D24), c.call(0x06098D3C),
                c.call(c.rl(0x06098D24), 0x20D2) if bank else None, c.call(csym['model_file_c'], 0x20D3), c.call(csym['model_file_c'], 0x2005)))
ok(not banked or (res[0] == ('d10c410b6403', csym['x014_model_file'], 0xD4, 2001, 2002, 0x358)
                  and res[1] == ('d10c6803381c', 0xFFFFE353, 0xD2, None, 0x20D3 - 0x1CAD, 0x358)),
   f'bank combat models: bank 2 {res[0]}; bank 0 {res[1]}')

# 24. a bank's own HUD figures (build 36, cart/banks.c bank_hud_face): a monster whose entry in the bank's
#     HUD table has sector bit 15 loads its figure from the bank's figure file (bank data +0x26); other
#     monsters and bank 0 go to X007's own loader
c = fresh(5); c.wl(0x060367F4, 0x02400000)
loads, own = [], []
c.stubs[0x060124DC] = lambda cpu: (loads.append((cpu.r[4], cpu.r[5], cpu.r[6], cpu.r[7])), cpu.r.__setitem__(0, 0))
c.stubs[0x06054CE0] = lambda cpu: (own.append(cpu.r[4]), cpu.r.__setitem__(0, 0))
c.stubs[0x0603CAD4] = lambda cpu: cpu.r.__setitem__(0, {0x32: 7, 0x15: 8}.get(cpu.r[4], 0))
hudt = bytearray(0x300); struct.pack_into('>HH', hudt, 4 * 7, 0x8003, 0x3A0); struct.pack_into('>HH', hudt, 4 * 8, 0x0123, 0x200)
c.write_bytes(0x02720000, b'SF3B' + struct.pack('>IIIIIII', 8, 0, 0x44, 0, 0, 0x100, 0) + struct.pack('>HHHH', 0, 0, 0, 2050) + bytes(0x1C))
c.write_bytes(0x02720100, bytes(hudt))
unit = next(i for i in range(128, 188) if c.rb(c.call(0x0602A084, i)) or True)
rec = c.call(0x0602A084, unit)
res = []
for bank, mon in ((2, 0x32), (2, 0x15), (0, 0x32)):
    del loads[:], own[:]
    c.wb(0x02401000 + 0x6000, bank); c.call(csym['bank_battle_start']); c.wb(rec + 0x78, mon)
    c.call(csym['x007_hud_face'], unit)
    res.append((list(loads), list(own)))
ok(not banked or res == [([(2050, 0x002E8000, 3 * 0x800, 0x3A00)], []), ([], [unit]), ([], [unit])],
   f'bank HUD figures: own figure, S3 figure, bank 0: {res}')

# 25. 512 items (build 37): getItem (X002 0x0602BC48 -> the X001-block stub) reads the cartridge's rows
#     (0x02570000, X002's 300 + the recipe's, as sf3x_boot fills them); without them (rows word 0) X002's
#     own 300 rows, ids from 300 as item 0
c = fresh(5)
ROWS = 0x02570000
res = [c.call(0x0602BC48, i) for i in (5, 299, 300, 511, 0x4000 | 450)]
same = c.read_bytes(ROWS + 5 * 24, 24) == c.read_bytes(0x0602D54C + 5 * 24, 24)
c.wl(0x060F8028, 0)                    # the stub's rows word (build_sf3x.py STUB_ADDR + 0x28; 0x060F6728 to SF3X build 81)
old = [c.call(0x0602BC48, i) for i in (5, 350)]
ok(res == [ROWS + 5 * 24, ROWS + 299 * 24, ROWS + 300 * 24, ROWS + 511 * 24, ROWS + 450 * 24] and same
   and old == [0x0602D54C + 5 * 24, 0x0602D54C],
   f'512 items: cartridge rows {[hex(x) for x in res]} (row 5 = X002 row 5: {same}); without: {[hex(x) for x in old]}')

# 26. storage and "deals" counters for items 300-511 (build 38, cart/force.c item_count_get/_set through
#     X002's counter wrappers): an item 300+ can be deposited, counted and taken out; its count follows
#     the controlled force's store like S3's own counters (items below 300 still use S3's)
c = fresh(5); c.wl(0x060367F4, 0x02400000)
gs = c.rl(0x0602A054)
DEP_ADD, DEP_GET, DEP_DEL, DEAL_GET = 0x0602C2F8, 0x0602C32C, 0x0602C38C, 0x0602C270
c.call(csym['store_sync'])
c.call(DEP_ADD, 350); c.call(DEP_ADD, 350); c.call(DEP_ADD, 0x54)
r1 = (c.call(DEP_GET, 350, 0), c.call(DEP_GET, 0x54, 0) >= 1)
c.call(DEP_DEL, 350); r2 = c.call(DEP_GET, 350, 0)
for _ in range(12): c.call(DEP_ADD, 511)
r3 = c.call(DEP_GET, 511, 0)
f0 = c.rb(gs + 0x102); c.wb(gs + 0x102, (f0 + 1) & 15); c.call(csym['store_sync'])
r4 = c.call(DEP_GET, 350, 0)                         # the other force's store: none
c.wb(gs + 0x102, f0); c.call(csym['store_sync'])
r5 = c.call(DEP_GET, 350, 0)
ok(r1 == (2, True) and r2 == 1 and r3 == 9 and r4 == 0 and r5 == 1 and c.call(DEAL_GET, 350, 0) == 0,
   f'items 300+ in storage: 2 deposited {r1}, one taken {r2}, capped at 9 {r3}, other force {r4}, back {r5}')

# 27. shops per scenario bank (build 39, cart/banks.c shops_sync): X023's shop table literal points at the
#     cart's copy (0x02560C00), which holds the current bank's lists (bank data version 9, +0x44) or S3's
#     own pointers (data file +0xFC)
c = fresh(5); c.wl(0x060367F4, 0x02400000)
x023 = open(os.path.join(OUT, 'X023.BIN'), 'rb').read()
lit = struct.unpack_from('>I', x023, 0x0607AF70 - 0x06078000)[0]
s3ptr = list(struct.unpack_from('>41I', x023, 0x0607D718 - 0x06078000))
blk = bytearray(0x200); struct.pack_into('>I', blk, 4 * 2, 0x22720144 + 0x100)
struct.pack_into('>III', blk, 0x100, 0x1D0, 0x54, 0)
c.write_bytes(0x02720000, b'SF3B' + struct.pack('>IIIIIII', 9, 0, 0x48, 0, 0, 0, 0) + bytes(8)
              + struct.pack('>IIIIIIII', 0, 0, 0, 0, 0, 0, 0, 0x144))
c.write_bytes(0x02720144, bytes(blk))
res = []
for bank in (2, 0):
    c.wb(0x02401000 + 0x6000, bank); c.call(csym['bank_apply'])
    res.append([c.rl(0x02560C00 + 4 * i) for i in range(41)])
ok(lit == 0x02560C00 and (not banked or (res[0][2] == 0x22720244 and res[0][0] == 0 and res[1] == s3ptr)),
   f'shops: X023 literal {lit:#x}; bank 2 shop 2 list at {res[0][2]:#x}; bank 0 = S3 pointers {res[1] == s3ptr}')

# 28. S1's Titan (build 40, cart/rules.c x013_after_hit, through S3's empty after-hit call in X013): in
#     bank 1, a hit leaving monster 0x6A at <= 5000 HP breaks the right arm (flag 0x2F0), at <= 4000 the
#     left (0x2F1) and raises the "no damage" barrier (+0x9A low nibble 7), once; other banks: nothing
c = fresh(5); c.wl(0x060367F4, 0x02400000)
fx = []
c.stubs[0x0608151C] = lambda cpu: (fx.append(('fx', cpu.r[4])), cpu.r.__setitem__(0, 0))
c.stubs[0x060815C4] = lambda cpu: (fx.append(('msg', cpu.r[4])), cpu.r.__setitem__(0, 0))
c.stubs[0x060813DC] = lambda cpu: cpu.r.__setitem__(0, 0)
snap = 0x060A8000; c.wl(0x06086A0C, snap)
unit = 0x80; rec = c.call(0x0602A084, unit); c.wb(rec + 0x78, 0x6A); c.wb(rec + 0x9A, 0x20); c.wl(0x06087E98, unit)
flag = lambda n: c.rb(0x06030FA0 + (n >> 3)) >> (n & 7) & 1
for n in (0x2F0, 0x2F1): c.wb(0x06030FA0 + (n >> 3), c.rb(0x06030FA0 + (n >> 3)) & ~(1 << (n & 7)))
res = []
for bank, hp in ((0, 3000), (1, 6000), (1, 4500), (1, 3900), (1, 3000)):
    c.wb(0x02401000 + 0x6000, bank); c.ww(snap + 2, hp); c.call(csym['x013_after_hit'])
    res.append((flag(0x2F0), flag(0x2F1), c.rb(rec + 0x9A)))
ok(res == [(0, 0, 0x20), (0, 0, 0x20), (1, 0, 0x20), (1, 1, 0x27), (1, 1, 0x27)] and [m for m in fx if m[0] == 'msg'] == [('msg', 0x94E), ('msg', 0x94F)],
   f'Titan: (right arm, left arm, +0x9A) after hits {res}; messages {[hex(m[1]) for m in fx if m[0] == "msg"]}')

# 29. S1 battle 28's dam team (build 40, cart/rules.c): with front mode 2 in bank 1, a benched member of the
#     controlled force counts as a member of table 4 while it deploys (S1's engine rule; S2 battle 68 too)
c = fresh(5); c.wl(0x060367F4, 0x02400000)
gs = c.rl(0x0602A054); f0 = c.rb(gs + 0x102)
a13 = 0x06030FA0 + (13 >> 1); c.wb(a13, (c.rb(a13) & 0x0F) | (f0 | 8) << 4)   # character 13: benched in the force
res = []
for bank, front in ((1, 2), (1, 0), (0, 2)):
    c.wb(0x02401000 + 0x6000, bank); c.wb(gs + 0x103, front); c.wl(0x02560400, 4)
    res.append(c.call(csym['deploy_nibble'], 13 * 4) & 0xFF)
ok(res[0] == 4 and res[1] != 4 and res[2] != 4, f'battle 28 dam team: benched member as table 4 (bank 1, mode 2 / mode 0 / bank 0): {res}')

# 30. hand-overs (build 41, cart/banks.c, campaign.json "handovers"): the data file's list, run in order
#     through scene_load (X002's loader stubbed): each listed move goes to its target, a resume to where
#     the target bank was left; a done hand-over does not fire again; the prefetch path skips portals
c = fresh(5); c.wl(0x060367F4, 0x02400000); loads = []
c.stubs[0x0602CE78] = lambda cpu: (loads.append((c.rb(0x02401000 + 0x6000), c.rw(c.rl(0x0602A054) + 0x10), c.rw(c.rl(0x0602A054) + 0x12))), cpu.r.__setitem__(0, 0))
bo = struct.unpack_from('>I', df, 0xF0)[0]
hands = []
if bo:
    nb, npt, nsh, nh = struct.unpack_from('>HHHH', df, bo)
    ho = bo + 8 + 12 * nb + 8 * npt + 2 * nsh
    hands = [struct.unpack_from('>BBHHHH', df, ho + 12 * i) for i in range(nh)]
if hands:
    gs = c.rl(0x0602A054); c.write_bytes(0x02401000 + 0x6010, bytes(0x20)); c.wl(0x02560D00, 0xFFFFFFFF)
    c.wb(0x02401000 + 0x6000, hands[0][0]); resume = {}; got, want = [], []
    def go(scene, entry):
        c.ww(gs + 0x10, scene); c.ww(gs + 0x12, entry); c.call(csym['scene_load'], 0)
        return loads[-1]
    for b, t, fr, to, sc, en in hands[:3]:
        if c.rb(0x02401000 + 0x6000) != b: break
        go(fr, 1); got.append(go(to, 7))
        want.append((t & 0x7F,) + (resume[t & 0x7F] if t & 0x80 else (sc, en))); resume[b] = (to, 7)
    b, t, fr, to = hands[0][:4]
    c.wb(0x02401000 + 0x6000, b); c.wl(0x02560D00, b << 16 | fr); c.ww(gs + 0x10, to); c.call(csym['scene_load'], 0)
    again = loads[-1][:2] == (b, to)
    c.ww(gs + 0x10, 0x1C0); n0 = len(loads); r0 = c.call(csym['scene_prefetch'], 0)
    c.ww(gs + 0x10, 5); c.call(csym['scene_prefetch'], 0)
    pre = r0 == 0 and len(loads) == n0 + 1 and loads[-1][1] == 5
    # build 53: a game started from the scenario select (persistent +0x6030 = 1) plays one scenario: the
    # same first move, not done yet, stays the move
    c.write_bytes(0x02401000 + 0x6010, bytes(0x20)); c.wb(0x02401000 + 0x6030, 1)
    c.wb(0x02401000 + 0x6000, b); c.wl(0x02560D00, b << 16 | fr); c.ww(gs + 0x10, to); c.call(csym['scene_load'], 0)
    single = loads[-1][:2] == (b, to); c.wb(0x02401000 + 0x6030, 0)
    ok(got == want and again and pre and single, f'hand-overs: {len(hands)} listed; first {len(got)}: (bank, scene, entry) {got} (want {want}); '
                                      f'a done one stays the move {again}; prefetch: portal skipped, scene loaded {pre}; '
                                      f'single-scenario game: no hand-over {single}')
else:
    ok(not bo, 'hand-overs: none listed')

# 30b. conditional detours (build 44): a hand-over to its own bank with a flag (last word = flag + 1)
#      lets the move through while the flag is clear (and stays armed), goes to its scene and entry
#      once the flag is set, and is done after that (campaign.json: the Masked Mage after battle 302)
dets = [(i,) + struct.unpack_from('>BBHHHHH', df, ho + 12 * i) for i in range(len(hands))] if hands else []
dets = [d for d in dets if d[2] == d[1] and d[7]]
if dets:
    i, b, t, fr, to, sc, en, fw = dets[0]
    fl = fw - 1; fa = 0x06030FA0 + (fl >> 3); done = lambda: c.rb(0x02401000 + 0x6010 + (i >> 3)) >> (i & 7) & 1
    c.write_bytes(0x02401000 + 0x6010, bytes(0x20)); c.wb(0x02401000 + 0x6000, b)
    def move():
        c.wl(0x02560D00, b << 16 | fr); c.ww(gs + 0x10, to); c.ww(gs + 0x12, 5); c.call(csym['scene_load'], 0)
        return loads[-1]
    c.wb(fa, c.rb(fa) & ~(1 << (fl & 7))); r_clear = move(); d_clear = done()
    c.wb(fa, c.rb(fa) | 1 << (fl & 7)); r_set = move(); d_set = done()
    r_again = move()
    # build 77: in a single-scenario game (the scenario select) a detour still applies (moves between banks don't)
    c.write_bytes(0x02401000 + 0x6010, bytes(0x20)); c.wb(0x02401000 + 0x6030, 1)
    r_single = move(); c.wb(0x02401000 + 0x6030, 0)
    ok(r_clear == (b, to, 5) and not d_clear and r_set == (b, sc, en) and d_set and r_again == (b, to, 5)
       and r_single == (b, sc, en),
       f'detour {i} (bank {b}, {fr} -> {to}, flag {fl:#x}): flag clear {r_clear} armed {not d_clear}; '
       f'set {r_set} (want {(b, sc, en)}) done {bool(d_set)}; again {r_again}; single-scenario game {r_single}')
else:
    ok(not any(h[0] == h[1] for h in hands), 'detours: none listed')

# 30c. the scenario select (builds 54-57, cart/banks.c dream_ask / dream_fade): with a new game pending and S3's
#      new-game scene (0x2B.4) still set, Gabriel asks each choice in turn (speech X022 19, Yes/No X1DREAM
#      0x0605E480, 0 = Yes; "again" after the last No); a portal becomes the exit's scene, S3's 0 keeps 0x2B.4;
#      single-scenario byte set, pending cleared. dream_ask (X1DREAM's call before its synchronicity question,
#      X033 slot 6 first) returns nonzero for S3's choice only (the question's condition, build 57); a choice
#      clears the shared outcome flags from its id up and asks its own quiz (Medion: S1's outcomes). dream_fade
#      (the exits) asks only if dream_ask did not; the title exit and a loaded save only fade
sel = struct.unpack_from('>I', df, 0xE8)[0]
if sel:
    gs = c.rl(0x0602A054); c.wb(0x02401000 + 0x6000, 0)
    m0, nch, spk = struct.unpack_from('>HHH', df, sel)
    rows = [struct.unpack_from('>HHHH', df, sel + 8 + 8 * i) for i in range(nch)]
    portals = [r[0] for r in rows]
    nb, npt, nsh = struct.unpack_from('>HHH', df, bo)
    shared = [struct.unpack_from('>H', df, bo + 8 + 12 * nb + 8 * npt + 2 * i)[0] & 0xFFF for i in range(nsh)]
    said, fades, answers, preps = [], [], [], []
    c.stubs[0x060700E4] = lambda cpu: (said.append(c.rl(0x06023B04)), cpu.r.__setitem__(0, 0))
    c.stubs[0x0605E480] = lambda cpu: cpu.r.__setitem__(0, answers.pop(0) if answers else 0)
    c.stubs[0x060128E8] = lambda cpu: (fades.append(cpu.r[4]), cpu.r.__setitem__(0, 0))
    c.stubs[0x06078048] = lambda cpu: (preps.append(1), cpu.r.__setitem__(0, 0x102))
    flag = lambda f: c.call(0x0602A090, f) != 0
    def start(pending, scene, entry, ans):
        said.clear(); fades.clear(); preps.clear(); answers[:] = ans
        c.wl(0x02560D04, pending); c.wb(0x02401000 + 0x6030, 0); c.ww(gs + 0x10, scene); c.ww(gs + 0x12, entry)
        for f in shared:
            if f >= 0x400: c.call(0x0602A09C, f)            # S3's defaults stand in: every outcome set
    def fade(pending, scene, entry, ans):
        start(pending, scene, entry, ans); c.call(csym['dream_fade'], 0xF5)
        return list(said), list(fades), (c.rw(gs + 0x10), c.rw(gs + 0x12)), c.rl(0x02560D04), c.rb(0x02401000 + 0x6030)
    def ask(ans):
        start(1, 0x2B, 4, ans); r = c.call(csym['dream_ask']); n = len(said)
        c.call(csym['dream_fade'], 0xF5)
        return r, list(said[:n]), len(said) - n, (c.rw(gs + 0x10), c.rw(gs + 0x12)), len(preps)
    second = fade(1, 0x2B, 4, [1, 0])
    again = fade(1, 0x2B, 4, [1] * nch + [0])
    title, cont = fade(1, 0, 1, []), fade(0, 0x2B, 4, [])
    ok(second[0][:3] == [m0, m0 + 2, m0 + 3] and second[1:] == ([0xF5], (portals[1], 0), 0, 1)
       and again[0][-2:] == [m0 + 1, m0 + 2] and again[2] == (portals[0], 0)
       and title == ([], [0xF5], (0, 1), 1, 0) and cont == ([], [0xF5], (0x2B, 4), 0, 0),
       f'scenario select in Gabriel\'s room: {nch} choices, portals {[hex(x) for x in portals]}; No, Yes -> {second[2]}; '
       f'none, then the first -> {again[0][-2:]} {again[2]}; title exit {title}; loaded save {cont}')
    res = []
    for i, (portal, clr, quiz, _) in enumerate(rows):
        r, s_, more, scene, prep = ask([1] * i + [0] + [0] * 40)        # this choice, then Yes to every quiz question
        cleared_ok = all(not flag(f) for f in shared if clr and f >= clr)   # from the choice's id up: clear
        res.append((i, r, scene, more, prep, cleared_ok, len(s_) - (i + 2)))
    ok(all((x[1] != 0) == (portals[x[0]] == 0) and x[3] == 0 and x[4] == 1 and x[5] for x in res)
       and all(x[2] == ((portals[x[0]], 0) if portals[x[0]] else (0x2B, 4)) for x in res),
       f'select before the synchronicity question: per choice (index, X1DREAM asks, scene, exit asks again, '
       f'X033 slot 6 ran, outcomes cleared, quiz lines) {res}')
    qi = next((i for i, r_ in enumerate(rows) if r_[2]), None)
    if qi is not None:                                    # Medion's quiz: X1DREAM's S1 part, flags only
        def quiz(ans):
            ask([1] * qi + [0] + ans)
            return {f: int(flag(f)) for f in (0x405, 0x412, 0x413, 0x423, 0x427, 0x42E, 0x45E, 0x461, 0x463, 0x46D, 0x46F, 0x489, 0x518, 0x52D)}
        allyes = quiz([0] * 30)
        allno = quiz([0] + [1] * 30)                      # remind me: Yes; every question No
        refuse = quiz([1])                                # remind me: No -> S2's own defaults stay
        want_yes = {0x405: 1, 0x412: 0, 0x413: 0, 0x423: 0, 0x427: 0, 0x42E: 1, 0x45E: 1, 0x461: 1, 0x463: 1, 0x46D: 1,
                    0x46F: 1, 0x489: 1, 0x518: 1, 0x52D: 1}
        want_no = {0x405: 0, 0x412: 1, 0x413: 1, 0x423: 1, 0x427: 1, 0x42E: 0, 0x45E: 0, 0x461: 1, 0x463: 0, 0x46D: 0,
                   0x46F: 0, 0x489: 0, 0x518: 0, 0x52D: 0}
        ok(allyes == want_yes and allno == want_no and all(v == 1 for v in refuse.values()),
           f'Medion\'s quiz: all Yes {allyes == want_yes} ({allyes}); all No {allno == want_no} ({allno}); '
           f'"remind me" No keeps S2\'s defaults {refuse}')
else:
    ok(True, 'scenario select: none in this build')

# 31. S3 bug fixes (build 42): kill EXP tier step at class > 0x47 (+30); Elbesem Staff blunt sparks; boss
#     rules only for enemy units; party resize never refills; the leader is put back in the active party;
#     map-cursor mode from the action menu restores the sprite and the HUD face (the PD's fix)
def apply_dfr(c, mod, base):
    for ln in open(os.path.join(OUT, mod + '.DFR'), encoding='utf-8'):
        f = ln.split(';')[0].strip().split(',')
        if len(f) == 3 and f[1]: c.write_bytes(base + int(f[0], 16), bytes.fromhex(f[2]))

c = fresh(5); c.wl(0x060367F4, 0x02400000)
from sh2emu import MAGIC_RET
def stop(tag, out):
    def f(cpu): out.append(tag); cpu.pr = MAGIC_RET
    return f
# kill EXP (X013 0x06082268): attacker *0x06087E84, target *0x06087E98, table index = attacker's
# effective level - target's level + 2 (0..7); 0x06020E14 stubbed to pass the table value through
c.stubs[0x06020E14] = lambda cpu: cpu.r.__setitem__(0, cpu.r[4])
a_rec, t_rec = c.call(0x0602A084, 0), c.call(0x0602A084, 0x80)
c.wl(0x06087E84, 0); c.wl(0x06087E98, 0x80); c.wl(0x06087E78, 1); c.ww(t_rec + 0x82, 5)
kill = []
for cls, alv, tlv in ((0x44, 10, 20), (0x50, 1, 30), (0x10, 20, 20)):
    c.wb(a_rec + 0x78, cls); c.wb(a_rec + 0x13, alv); c.wb(t_rec + 0x13, tlv); c.wl(0x06087E90, 0)
    c.call(0x06082268); kill.append(c.rl(0x06087E90))
# boss rule, both sites: from the patched compare to the boss path (flag 0x135 test) or the normal one
boss = []
for unit, cls in ((0, 0x56), (0, 0x6A), (0x80, 0x56), (0x80, 0xA4), (0x80, 0x60)):
    rec = c.call(0x0602A084, unit); c.wb(rec + 0x78, cls); c.wl(0x06087E98, unit)
    out = []
    c.stubs[0x06080446] = stop('boss', out); c.stubs[0x060804C4] = stop('normal', out)
    c.r[9] = 0x06087E98; c.r[2] = rec; c.r[12] = 0xA4; c.call(0x06080430)
    c.stubs[0x06083BB0] = stop('boss', out); c.stubs[0x06083C00] = stop('normal', out)
    c.r[13] = rec; c.call(0x06083B98)
    boss.append(tuple(out))
for a in (0x06080446, 0x060804C4, 0x06083BB0, 0x06083C00): del c.stubs[a]
want_boss = [('normal', 'normal'), ('normal', 'normal'), ('boss', 'boss'), ('boss', 'boss'), ('normal', 'normal')]
# hit sparks (X014 0x060907B0): a scene unit (+68 = character id) whose weapon has the type under test
apply_dfr(c, 'X014.BIN', 0x06088000)
unitobj = 0x060A9000; c.ww(unitobj + 68, 0); c.ww(a_rec + 0x2C, 300)
row = c.call(0x0602A1EC, 300)
sparks = []
for t in (0x3F, 0x3C, 0x3E, 0x0B, 0x48, 0x40):
    c.wb(row + 2, t); sparks.append(c.call(0x060907B0, unitobj))
ok(kill == [500, 440, 0x1F4] and boss == want_boss and sparks == [2, 2, 2, 1, 3, 1],
   f'bug fixes: kill EXP (P1 0x44 lv10 vs 20, P2 0x50 lv1 vs 30, base) {kill} (want [500, 440, 500]); '
   f'boss rule (party 0x56/0x6A, enemy 0x56/0xA4/0x60) {boss}; sparks (Elbesem, Rod, Ankh, Sword, Shell, 0x40) {sparks}')

# party: no refill, the leader always active
c = fresh(5); c.wl(0x060367F4, 0x02400000)
gs = c.rl(0x0602A054); force = c.rb(gs + 0x102); lead = c.rb(gs + 0x100)
buf = 0x060A9100
def active(): return c.call(0x0602A9AC, 1, buf)
members = [c.rw(buf + 2 * i) for i in range(active())]
others = [m for m in members if m not in (lead, 0x1F)]
n0 = len(members)
for m in others[:2]: c.call(0x0602A12C, m)                # bench two
n1 = active(); c.call(0x0602A138, 12); n2 = active()           # resize: no refill
c.call(0x0602A12C, lead); benched = c.call(0x0602A0FC, lead * 4) & 8 != 0
c.call(csym['leader_active']); back = c.call(0x0602A0FC, lead * 4) & 8 == 0
ok(n1 == n0 - 2 and n2 == n1 and benched and back,
   f'party: {n0} active, 2 benched -> {n1}; resize(12) -> {n2} (no refill); leader {lead:#x} benched {benched}, back {back}')

# map-cursor mode from the action menu (cart/battle.c x007_cursor_mode_c)
c = fresh(5); c.wl(0x060367F4, 0x02400000); seq = []
c.stubs[0x06054E14] = lambda cpu: (seq.append(('sprite', cpu.r[4])), cpu.r.__setitem__(0, 0))
c.stubs[0x0603C948] = lambda cpu: (seq.append(('obj', cpu.r[4], cpu.r[5])), cpu.r.__setitem__(0, 0))
c.stubs[0x06054CE0] = lambda cpu: (seq.append(('face', cpu.r[4])), cpu.r.__setitem__(0, 0))
frame = 0x060A9200; c.wl(frame + 0xA0, 0x060ABCD0); res = []
for ret in (5, 999):
    c.stubs[0x06058EB8] = lambda cpu, ret=ret: (seq.append(('cursor', cpu.r[4])), cpu.r.__setitem__(0, ret))
    seq.clear(); r = c.call(csym['x007_cursor_mode_c'], 3, frame); res.append((r, list(seq)))
ok(res == [(5, [('sprite', 3), ('obj', 0x060ABCD0, 1), ('cursor', 3), ('face', 3)]),
           (999, [('sprite', 3), ('obj', 0x060ABCD0, 1), ('cursor', 3)])],
   f'map-cursor mode: {res}')

# 32. hook dispatch (build 42): hooks 64 and up come from the data file's second table (+0xEC holds its
#     address - 0x100); r0 stays 4 x k (cart_event reads it); below 64 the first table as before
c = fresh(5); seen = []
hc = int(next(l.split()[0] for l in open(os.path.join(SF3X, 'bin', 'symbols.txt')) if l.split()[-1].lstrip('_') == 'hook_common'), 16)
tab2 = 0x060A9400
c.wl(0x024310EC, tab2 - 0x100); c.wl(tab2 + 4 * (70 - 64), 0x060A9600); c.wl(0x02431100 + 4 * 5, 0x060A9604)
c.stubs[0x060A9600] = lambda cpu: (seen.append(('second', cpu.r[0], cpu.r[4])), cpu.r.__setitem__(0, 1))
c.stubs[0x060A9604] = lambda cpu: (seen.append(('first', cpu.r[0], cpu.r[4])), cpu.r.__setitem__(0, 2))
c.r[0] = 70; r70 = c.call(hc, 0x1234); c.r[0] = 5; r5 = c.call(hc, 0x55)
ok(seen == [('second', 280, 0x1234), ('first', 20, 0x55)] and (r70, r5) == (1, 2),
   f'hook dispatch: hook 70 -> second table, hook 5 -> first table: {seen}')
# 32b. the built data file's second table (build 54: builds 51-53 put the music block's offset at +0xEC, so
#      hooks 64 and up - the ruins rewards and the join-rule events - jumped through music data)
sys.path.insert(0, os.path.join(SF3X, 'src')); from hooklist import HOOKS as _HOOKS
dfb = open(os.path.join(OUT, 'BIBLIOGR.TXT'), 'rb').read(); ext = struct.unpack_from('>I', dfb, 0xEC)[0]
got2 = [struct.unpack_from('>I', dfb, ext - 0x02431000 + 4 * k)[0] if 0x02431000 <= ext + 0x100 < 0x02431000 + len(dfb) else None
        for k in range(64, len(_HOOKS))]
want2 = [csym[n] for n, _, _ in _HOOKS[64:]]
ok(got2 == want2, f'data file hooks 64-{len(_HOOKS) - 1}: +0xEC {ext:#x}; table {[hex(x) if x is not None else None for x in got2]} (want {[hex(x) for x in want2]})')

# 33. S2 battle 69 (build 43, cart/rules.c): stand-in mapping for X012 0x06075AC0, the S1 characters'
#     spell filter, the front-mode-7 sprite list, and the after-action check counting the player's side
c = fresh(5); c.wl(0x060367F4, 0x02400000)
gs = c.rl(0x0602A054)
def in_bank(b, battle): c.wb(0x02401000 + 0x6000, b); c.ww(gs + 0x18, battle)
seen = []
c.stubs[0x06075AC0] = lambda cpu: (seen.append(cpu.r[4]), cpu.r.__setitem__(0, 0))
c.stubs[0x0607AE64] = lambda cpu: cpu.r.__setitem__(0, 1 if (cpu.r[5] == 23 and cpu.r[4] >= 0x80) else 0)
for s in range(0x84, 0x8B): c.wb(c.call(0x0602A084, s) + 8, 0xFF)
c.wb(c.call(0x0602A084, 0x86) + 8, 9)                         # Eldar stands in for 0x86
for b, bt in ((2, 69), (2, 68), (0, 69)):
    in_bank(b, bt)
    for u in (9, 0x86, 0x90, 22): c.call(csym['x012_unit_index'], u)
want_map = [0x86, 0x86, 0x90, 22] + [9, 0x86, 0x90, 22] * 2
def spells_stub(cpu):
    for k, v in enumerate((5, 2, 1, 4, 0x0D, 3)): c.wb(cpu.r[6] + k, v)
    cpu.r[0] = 3
c.stubs[0x0607792C] = spells_stub
buf = 0x060A9800; sp = []
for b, bt, u in ((2, 69, 9), (2, 69, 25), (2, 68, 9)):
    in_bank(b, bt); n = c.call(csym['x012_spells'], u, 0, buf); sp.append([c.rb(buf + k) for k in range(2 * n)])
want_sp = [[1, 3, 0x0D, 3], [5, 2, 1, 4, 0x0D, 3], [5, 2, 1, 4, 0x0D, 3]]
# E7: during the original preload the S1 characters (force 1) list as active members of force 2
in_bank(2, 69); c.wb(gs + 0x103, 7); c.wb(gs + 0x102, 2)
nib = lambda i: c.call(0x0602A0FC, i * 4) & 15
before = [nib(i) for i in range(20)]
listed = []
c.stubs[0x06054A30] = lambda cpu: (listed.append([c.rw(0x060A9A00 + 2 * k) for k in range(c.call(0x0602A0F0, 1, 0x060A9A00))]), cpu.r.__setitem__(0, 0))
c.call(csym['preload_rules'])
after = [nib(i) for i in range(20)]
s1 = [i for i in range(20) if before[i] & 7 == 1]
e7 = bool(listed) and all(i in listed[0] for i in s1) and after == before and c.rb(gs + 0x103) == 7
# the after-action check: Synbios on the enemy side (+0x97 = 1) at 0 HP doesn't lose the battle
r0 = c.call(0x0602A084, 0); c.wb(r0 + 0x98, 2); c.wb(r0 + 0x97, 1); c.ww(r0 + 0x82, 0)
enemy_ok = struct.unpack('>h', c.read_bytes(c.call(csym['x007_unit_after'], 0) + 0x82, 2))[0] > 0
c.wb(r0 + 0x97, 0)
own_lost = struct.unpack('>h', c.read_bytes(c.call(csym['x007_unit_after'], 0) + 0x82, 2))[0] <= 0
ok(seen == want_map and sp == want_sp and e7 and enemy_ok and own_lost,
   f'battle 69: unit index {[hex(x) for x in seen]}; spells {sp}; mode-7 sprite list has S1 force {s1} {e7}; '
   f'enemy Synbios down -> no loss {enemy_ok}, own Synbios down -> loss {own_lost}')

# 34. S3's effect immunity for its own boss ids (snapshot, +0x9A |= 0xF0) is undone in banks 1 and 2
c = fresh(5); c.wl(0x060367F4, 0x02400000)
imm = []
for bank in (0, 2, 1):
    c.wb(0x02401000 + 0x6000, bank)
    r = c.call(0x0602A084, 0x80); c.wb(r + 0x78, 0x91); c.wb(r + 0x9A, 0x05)
    c.call(csym['x013_snapshot']); imm.append(c.rb(r + 0x9A))
ok(imm == [0xF5, 0x05, 0x05], f'S3 immunity ids: +0x9A after the snapshot in banks 0/2/1 {[hex(x) for x in imm]} (want 0xf5, 0x5, 0x5)')

# 35. after battle 69 (build 43, cart/rules.c x007_battle_heal): the guests listed by the scene (flag
#     byte 0x50 count, ids from 0x51) get the force heal if alive, stay down if not, keep their force
#     values and leave the battle (+0x96..+0x99 cleared); other battles: the original heal only
c = fresh(5); c.wl(0x060367F4, 0x02400000)
gs = c.rl(0x0602A054); flags = 0x06030FA0
nib = lambda i: c.call(0x0602A0FC, i * 4) & 15
res = []
for bank, battle in ((2, 69), (2, 68)):
    c.wb(0x02401000 + 0x6000, bank); c.ww(gs + 0x18, battle); c.wb(gs + 0x102, 2)
    c.wb(flags + 0x50, 2); c.wb(flags + 0x51, 9); c.wb(flags + 0x52, 3)
    alive, dead = c.call(0x0602A084, 9), c.call(0x0602A084, 3)
    c.ww(alive + 0x82, 5); c.wb(alive + 0x84, 0); c.ww(dead + 0x82, 0)
    for r_ in (alive, dead): c.write_bytes(r_ + 0x96, bytes([1, 1, 2, 1]))
    before = (nib(9), nib(3))
    c.call(csym['x007_battle_heal'], 0xFFFFFFFF)
    res.append((c.rw(alive + 0x82) == c.rw(alive + 0x10), c.rb(alive + 0x84) == c.rb(alive + 0x12), c.rw(dead + 0x82),
                (nib(9), nib(3)) == before, bytes(c.read_bytes(alive + 0x96, 4)).hex()))
ok(res[0] == (True, True, 0, True, '00000000') and not res[1][0] and res[1][2] == 0 and res[1][4] == '01010201',
   f'after battle 69: (alive at max HP, MP, dead HP, force values kept, battle fields) {res[0]}; battle 68 {res[1]}')

# 36. Irene Healer XP fix (build 45, cart/rules.c x013_healer): X013's healer-class list (0x060825CC) through
#     its three callers' literals, plus Irene's final class 0x4E
c = fresh(5); c.wl(0x060367F4, 0x02400000)
dfr = {int(f[0], 16): f[2] for f in (ln.split(';')[0].strip().split(',') for ln in open(os.path.join(OUT, 'X013.BIN.DFR'), encoding='utf-8')) if len(f) == 3}
lits = [dfr.get(o, '').upper() for o in (0x1F90, 0x2428, 0x4B64)]
hl = {cls: c.call(csym['x013_healer'], cls) for cls in (0x4E, 0x03, 0x26, 0x50, 0x07, 0x4F)}
ok(len(set(lits)) == 1 and lits[0] and lits[0] != '060825CC' and hl == {0x4E: 1, 0x03: 1, 0x26: 1, 0x50: 1, 0x07: 0, 0x4F: 0},
   f'Irene healer XP: callers -> {lits}; healer by class {hl}')

# 37. X019's room for Pappets' beasts (build 46, cart/rules.c x019_force2_count): every member of force 2,
#     not only ids 20-39; X019's one call (literal 0x060A0B54) goes through the cart
c = fresh(5); c.wl(0x060367F4, 0x02400000)
dfr19 = {int(f[0], 16): f[2] for f in (ln.split(';')[0].strip().split(',') for ln in open(os.path.join(OUT, 'X019.BIN.DFR'), encoding='utf-8')) if len(f) == 3} if os.path.exists(os.path.join(OUT, 'X019.BIN.DFR')) else {}
nib = lambda i: c.call(0x0602A0FC, i << 2) & 0xF
ref = sum(1 for i in list(range(60)) + [i for i in range(61, 127) if c.rb(c.call(0x0602A084, i))] if nib(i) & 7 == 2)
old = sum(1 for i in range(20, 40) if nib(i) & 7 == 2)
ext = next((i for i in range(61, 127) if c.rb(c.call(0x0602A084, i)) and nib(i) & 7 != 2), None)
before = c.call(csym['x019_force2_count'])
if ext is not None: c.call(0x0602A108, ext << 2, 2 | 8)       # an extension character benched in force 2
after = c.call(csym['x019_force2_count'])
ok(dfr19.get(0x0B54, '') not in ('', '060A0E68') and before == ref and (ext is None or after == before + 1),
   f'X019 force-2 count: call -> {dfr19.get(0x0B54)}; count {before} (members of force 2: {ref}; ids 20-39 only: {old}); '
   f'+ extension {ext} benched in force 2: {after}')

# 38. Ruins of the Wise reward (build 47, cart/rules.c ruins_reward_*): a monster receiver becomes the force
#     leader; a character receiver is kept. The battle file's reward functions are stubbed (not loaded here)
c = fresh(5); c.wl(0x060367F4, 0x02400000)
gs = c.rl(0x0602A054); lead = c.rb(gs + 0x100); got = []
for t in (0x0605E404, 0x0605E5A0, 0x0605E73C):
    c.stubs[t] = (lambda t_: lambda cpu: got.append((t_, cpu.r[4], cpu.r[5] & 0xFFFF)))(t)
c.call(csym['ruins_reward_s'], 3, 0x85); c.call(csym['ruins_reward_m'], 4, 21); c.call(csym['ruins_reward_j'], 10, 0x80)
ok(got == [(0x0605E404, 3, lead), (0x0605E5A0, 4, 21), (0x0605E73C, 10, lead)],
   f'Ruins reward receiver: {[(hex(a), b, c_) for a, b, c_ in got]} (leader {lead})')

# 39. New music (build 51, cart/boot.c music_tables): with a music block (data file +0xE4) the sound pump's
#     four tables move to the cart with the game's entries first, and one group, tone, id-map run and
#     volume per new id; the five 1ST pool words point at them. Skipped for builds without --music
c = fresh(5); c.wl(0x060367F4, 0x02400000)
df = open(os.path.join(OUT, 'BIBLIOGR.TXT'), 'rb').read(); mo = struct.unpack_from('>I', df, 0xE4)[0]
if mo:
    n, first = struct.unpack_from('>HH', df, mo); ent = [struct.unpack_from('>HHB', df, mo + 4 + 6 * k) for k in range(n)]
    game = [c.rl(a) for a in (0x06012EE0, 0x06012EEC, 0x06012FC8, 0x06012FDC)]
    g0 = bytes(c.read_bytes(0x06021558, 31 * 8)); t0 = bytes(c.read_bytes(0x06021650, 48)); v0 = bytes(c.read_bytes(0x0602182C, 0x48))
    c.wb(0x24FFFFFF, 0x5C)            # the 4 MB cartridge's id byte (not in the state's memory map)
    c.call(csym['music_tables'])
    idm, vol, grp, ton = (c.rl(a) for a in (0x06012EE0, 0x06012EEC, 0x06012FC8, 0x06012FDC))
    def lookup(mid):                  # the pump's search: first group listing the id -> (group, song)
        p = idm
        while (g := c.rw(p)) != 0xFFFF:
            p += 2
            while (i := c.rw(p)) != 0xFFFF:
                if i == mid: return g, c.rw(p + 2)
                p += 4
            p += 2
        return None
    look = {mid: lookup(mid) for mid in (0x01, 0x1D, 0x47, first, first + n - 1, first + n)}
    last = n - 1
    ok(game == [0x06021680, 0x0602182C, 0x06021558, 0x06021650] and c.rl(0x06012FC0) == vol and grp >> 20 == 0x025
       and bytes(c.read_bytes(grp, 31 * 8)) == g0 and bytes(c.read_bytes(ton, 48)) == t0 and bytes(c.read_bytes(vol, 0x48)) == v0
       and look[0x01] is not None and look[0x1D] is not None and look[0x47] is not None
       and look[first] == (31, 0) and look[first + n - 1] == (31 + last, 0) and look[first + n] is None
       and c.rl(grp + 8 * (31 + last)) == ent[last][0] and c.rl(grp + 8 * (31 + last) + 4) == 12 + last
       and c.rl(ton + 4 * (12 + last)) == ent[last][1] and c.rb(vol + first + last) == ent[last][2],
       f'music tables: pool words {[hex(x) for x in game]} -> {[hex(x) for x in (idm, vol, grp, ton)]}; '
       f'lookup {dict((hex(k), v) for k, v in look.items())}; last group {hex(c.rl(grp + 8 * (31 + last)))}/'
       f'{c.rl(grp + 8 * (31 + last) + 4)}, tone {hex(c.rl(ton + 4 * (12 + last)))}, volume {c.rb(vol + first + last)}')
else:
    print('skip: music tables (no music block in this build)')

# 40. The PD's X013 changes (build 52, docs/pd_changes/README.md 6, 14, 15):
#     6: status 0x40 (X013 0x06085D00) spares movement types 5 and 6, and spell 68 goes through that check;
#     14: party units' status nibbles (+0x9A) are 0 after each combat snapshot (cart/battle.c x013_snapshot);
#     15: the Confuse-family level index tests > 0
c = fresh(5); c.wl(0x060367F4, 0x02400000)
calls = []
for t in (0x06081538, 0x0608151C, 0x060815C4):
    c.stubs[t] = (lambda t_: lambda cpu: calls.append((t_, cpu.r[4] & 0xFFFF)))(t)
unit = 0; rec = c.call(0x0602A084, unit); c.wl(0x06087E98, unit)
got = {}
for mt in (0, 5, 6, 7):
    c.wb(rec + 0x51, mt); calls.clear(); c.call(0x06085D00, 1)
    got[mt] = any(t == 0x06081538 and a == 64 for t, a in calls)
x013 = bytes(c.read_bytes(0x06084508, 12)) + bytes(c.read_bytes(0x0608459C, 4))
conf = [c.rw(a) for a in (0x0608547C, 0x060854BC, 0x060854FC)]
c.stubs[0x0608030C] = lambda cpu: None                 # the game's snapshot itself (not under test)
for i in (0, 7, 59): c.wb(c.call(0x0602A084, i) + 0x9A, 0x37)
mon = c.call(0x0602A084, 0x80); c.wb(mon + 0x9A, 0xF7)
c.call(csym['x013_snapshot'])
nib = [c.rb(c.call(0x0602A084, i) + 0x9A) for i in (0, 7, 59)] + [c.rb(mon + 0x9A)]
ok(got == {0: True, 5: False, 6: False, 7: True} and x013[:6] == bytes.fromhex('d024400be401') and
   x013[12:] == bytes.fromhex('06085d00') and conf == [0x4015] * 3 and nib == [0, 0, 0, 0xF7],
   f'PD X013: status 0x40 by movement type {got}; spell 68 -> {x013.hex()}; Confuse tests {[hex(x) for x in conf]}; '
   f'+0x9A after snapshot (party 0, 7, 59; monster 0x80) {[hex(x) for x in nib]}')

# 41. File menu save slots (build 61, cart/save.c sf3x_slot_draw): reading a save notes its scenario bank
#     under its file name (a save written and read back through sf3x_hook_write / sf3x_hook_read); the
#     slot draw (X032 0x0608B948) then names a bank 1-3 save's place from the bank's virtual place names
#     (0x1300 + 0x100 (bank - 1) + scene: names block range 5, from the source disc) and its scenario
#     ("1", "2", "PD"); S3's saves keep message 0x20A + scene and "3"; X032's literals come back after
def slot_draw(bank, scene=6, name=b'SHINING3_01'):
    c = fresh(5); c.wl(0x060367F4, 0x02400000)
    c.write_bytes(0x06088000, open(os.path.join(OUT, 'X032.BIN'), 'rb').read())
    buf, dr, back = 0x02600000, 0x02608000, 0x02610000
    c.write_bytes(buf, bytes(0x5F18)); c.wl(buf + 8, 0xF331)
    c.write_bytes(dr, name + bytes(1)); c.wl(dr + 28, 0x5F18)
    c.wb(0x02401000 + 0x6000, bank)
    saved = []
    c.stubs[0x0608DF90] = lambda cpu: (saved.append(cpu.read_bytes(cpu.r[6], cpu.rl(cpu.r[5] + 28))), cpu.r.__setitem__(0, 0))
    c.call(csym['sf3x_hook_write'], 0, dr, buf, 0)
    c.wb(0x02401000 + 0x6000, 9)                       # the bank now (another game's) does not matter
    c.stubs[0x0608E00C] = lambda cpu: (cpu.write_bytes(cpu.r[6], saved[0]), cpu.r.__setitem__(0, 0))
    r = c.call(csym['sf3x_hook_read'], 0, dr, back)
    rec, tab = 0x060FC100, 0x060FC000
    c.write_bytes(rec, name + bytes(76 - len(name))); c.wb(rec + 70, 1); c.wb(rec + 71, 5)
    c.ww(rec + 72, scene); c.ww(rec + 74, 0xF331); c.wl(tab, rec); c.wb(0x0609F9F4, 0)
    seen = []
    cstr = lambda a: bytes(c.read_bytes(a, 16)).split(b'\0')[0].decode('latin1')
    for a in (0x06036848, 0x06036920, 0x060368E4, 0x0608BE4C): c.stubs[a] = lambda cpu: cpu.r.__setitem__(0, 0)
    c.stubs[0x060368D8] = lambda cpu: (seen.append(cpu.r[4]), cpu.r.__setitem__(0, 0))
    c.stubs[0x060368C0] = lambda cpu: (seen.append(cstr(cpu.r[4])), cpu.r.__setitem__(0, 0))
    c.stubs[0x0603695C] = lambda cpu: (seen.append(('width', cpu.r[4])), cpu.r.__setitem__(0, 40))
    c.call(csym['sf3x_slot_draw'], tab, 3)
    return r, seen[2:], (c.rl(0x0608BB88), c.rl(0x0608BB90))   # after "Lv" and the class name
sd = {b: slot_draw(b) for b in (0, 1, 2, 3)}
# build 62: a scenario bank's completed save (+0xFF = save +0x10B, set while S1's Gabriel saves) reads back
# without it, and the game's checksum (+4: byte sum from +8 over +0 bytes) still holds; S3's keep it
def complete_back(bank):
    c = fresh(5); c.wl(0x060367F4, 0x02400000)
    buf, dr, back = 0x02600000, 0x02608000, 0x02610000
    body = bytearray(0x5F18); body[8:12] = (0xF331).to_bytes(4, 'big'); body[0x10B] = 1; body[0x40] = 7
    body[0:4] = (0x200).to_bytes(4, 'big'); body[4:8] = sum(body[8:8 + 0x200]).to_bytes(4, 'big')
    c.write_bytes(buf, bytes(body)); c.write_bytes(dr, b'SFORCE33_01' + bytes(1)); c.wl(dr + 28, 0x5F18)
    c.wb(0x02401000 + 0x6000, bank); saved = []
    c.stubs[0x0608DF90] = lambda cpu: (saved.append(cpu.read_bytes(cpu.r[6], cpu.rl(cpu.r[5] + 28))), cpu.r.__setitem__(0, 0))
    c.call(csym['sf3x_hook_write'], 0, dr, buf, 0)
    c.stubs[0x0608E00C] = lambda cpu: (cpu.write_bytes(cpu.r[6], saved[0]), cpu.r.__setitem__(0, 0))
    c.call(csym['sf3x_hook_read'], 0, dr, back)
    r = bytes(c.read_bytes(back, 0x210))
    return r[0x10B], int.from_bytes(r[4:8], 'big') == sum(r[8:8 + 0x200])
cb = {b: complete_back(b) for b in (0, 1)}
ok(cb == {0: (1, True), 1: (0, True)}, f'completed save read back: bank -> (+0x10B, checksum holds) {cb}')
lits = all(v[2] == (0x20A, 0x0608B938) for v in sd.values())
want = {0: 0x20A + 6, 1: 0x1306, 2: 0x1406, 3: 0x1506}
num = {0: '3', 1: '1', 2: '2', 3: 'PD'}
ok(lits and all(v[0] == 0 and v[1] == [('width', want[b]), want[b], 0x2D, num[b]] for b, v in sd.items()),
   f'file menu slots: bank -> (read, place width/place/Scenario/number, literals after) {sd}')
W_ = os.path.dirname(os.path.dirname(os.path.abspath(OUT)))       # the build's work folder (port/ banks)
c = fresh(5)
for b_, (t_, f_) in enumerate((('S1bank', '_SB0000.BIN'), ('S2bank', '_2B0000.BIN'), ('PDbank', '_PB0000.BIN')), 1):
    c.write_bytes(0x02700000 + 0x10000 * b_, open(os.path.join(W_, 'port', t_, 'mod', f_), 'rb').read())
pl = {hex(k): read_msg(k) for k in (0x1306, 0x1359, 0x143E, 0x1445, 0x1501)}
ok(pl == {'0x1306': 'Central Saraband', '0x1359': 'Quonus HQ', '0x143e': 'Balsamo', '0x1445': 'Balsamo Republic HQ',
          '0x1501': 'Sleepy Wise Man'} and read_msg(0x15FF) == read_msg(0x20A),
   f'place names from the bank data files (version 11): {pl}; a scene beyond the PD\'s table -> message 0x20A')

# 42. Finished scenarios (build 62, cart/banks.c finished): Continue on a completed S1 record loads S1's
#     scene 160 in bank 1; that becomes S2's new-game portal with characters 0-19 (records and force
#     nibbles) as the S1 game left them, the shared outcomes kept (S2's cleared), flag 0x160 set and +0xFF
#     clear; S2's own start joins Medion. A bank's own title (scene 2) is S3's title (bank 0, 0.1)
def gabriel_ctx():
    # Gabriel's room, where Continue reads the record: the field state with X033 at 0x06078000 (its
    # set-class, which the cart copy's rows reach through sf3x_set_class33)
    c = fresh(4); c.wl(0x060367F4, 0x02400000); g_ = c.rl(0x0602A054); loads_ = []
    c.write_bytes(0x06078000, open(os.path.join(OUT, 'X033.BIN'), 'rb').read())
    for ln in open(os.path.join(OUT, 'X033.BIN.DFR'), encoding='utf-8'):
        f = ln.split(';')[0].strip().split(',')
        if len(f) == 3 and f[1]: c.write_bytes(0x06078000 + int(f[0], 16), bytes.fromhex(f[2]))
    for b_, (t_, f_) in enumerate((('S1bank', '_SB0000.BIN'), ('S2bank', '_2B0000.BIN'), ('PDbank', '_PB0000.BIN')), 1):
        c.write_bytes(0x02700000 + 0x10000 * b_, open(os.path.join(W_, 'port', t_, 'mod', f_), 'rb').read())
    c.stubs[0x0602CE78] = lambda cpu: (loads_.append((c.rb(0x02401000 + 0x6000), c.rw(g_ + 0x10), c.rw(g_ + 0x12))), cpu.r.__setitem__(0, 0))
    return c, g_, loads_
def finished_run(bank, scene, entry):
    c, g_, loads_ = gabriel_ctx()
    c.wb(0x02401000 + 0x6000, bank); c.wl(0x02560D00, 0xFFFFFFFF); c.wl(0x02560D04, 0); c.wb(0x02401000 + 0x6030, 1)
    for i in range(20): c.wb(c.call(0x0602A084, i) + 0x40, 0x5A ^ i)          # marks in S1's records
    c.write_bytes(0x06030FA0, bytes([0x11] * 10) + bytes(20))                 # 0-19 in force 1, the rest none
    for f in (0x412, 0x831): c.call(0x0602A09C, f)
    c.call(0x0602A0A8, 0x160); c.wb(g_ + 0xFF, 1)
    c.ww(g_ + 0x10, scene); c.ww(g_ + 0x12, entry); c.call(csym['scene_load'], 0)
    fl = lambda n: c.call(0x0602A090, n) != 0
    recs = all(c.rb(c.call(0x0602A084, i) + 0x40) == 0x5A ^ i for i in range(20))
    nibs = bytes(c.read_bytes(0x06030FA0, 10)) == bytes([0x11] * 10)
    medion = (c.rb(0x06030FA0 + 10) & 0xF)                                    # character 20 (Medion)
    return loads_[-1], recs, nibs, medion, (fl(0x412), fl(0x831), fl(0x160)), c.rb(g_ + 0xFF), c.rb(g_ + 0x102), c.rl(g_ + 0x0C)
bo_ = struct.unpack_from('>I', df, 0xF0)[0]
nb_, npt_ = struct.unpack_from('>HH', df, bo_)
pts = [struct.unpack_from('>BBHH', df, bo_ + 8 + 12 * nb_ + 8 * i) for i in range(npt_)]
s2ng = next((b, sc, en) for b, fl_, sc, en in pts if b == 2 and fl_ & 1)
fin = finished_run(1, 160, 10)
ok(fin == (s2ng, True, True, 2, (True, False, True), 0, 2, 500),
   f'completed S1 record -> S2 new game {s2ng}: (load, S1 records kept, nibbles kept, Medion force, '
   f'flags 0x412/0x831/0x160, +0xFF, +0x102, gold) {fin}')
ttl = [finished_run(b, 2, 1)[0] for b in (1, 2)] + [finished_run(0, 2, 1)[0]]
ok(ttl == [(0, 0, 1), (0, 0, 1), (0, 2, 1)], f'a bank\'s own title -> S3\'s title (banks 1, 2; bank 0 untouched): {ttl}')

# 42b. Gabriel's question after S1's COMPLETE save (build 63, cart/banks.c complete_ask, called by the ported
#      X1DREAM in place of X032 slot 9): entry 10, the save menu with +0xFF set, +0xFF cleared, the line 0x1210
#      while his talking flag is up, Yes/No; Yes: the scene's exit to 2.1 becomes S2's new game with S1's
#      force; No: S3's title. The ported X1DREAM holds the three patches
def ask_run(yes):
    c, g_, loads_ = gabriel_ctx(); talk = 0x060FC000; calls = []
    c.stubs[0x0608806C] = lambda cpu: (calls.append(('save', c.rb(g_ + 0xFF), c.rw(g_ + 0x12))), cpu.r.__setitem__(0, 0))
    c.stubs[0x060700E4] = lambda cpu: (calls.append(('say', c.rl(0x06023B04), c.rl(talk))), cpu.r.__setitem__(0, 0))
    c.stubs[0x06068090] = lambda cpu: cpu.r.__setitem__(0, 0 if yes else 1)
    c.stubs[0x060369D4] = lambda cpu: cpu.r.__setitem__(0, 0)
    c.wb(0x02401000 + 0x6000, 1); c.wl(0x02560D00, 0xFFFFFFFF); c.wl(0x02560D04, 0)
    c.wl(talk, 0); c.ww(g_ + 0x10, 160); c.wb(g_ + 0xFF, 1)
    r = c.call(csym['complete_ask'], talk)
    after = (c.rb(g_ + 0xFF), c.rl(talk))
    c.ww(g_ + 0x10, 2); c.ww(g_ + 0x12, 1); c.call(csym['scene_load'], 0)
    return r, calls, after, loads_[-1]
ay, an = ask_run(True), ask_run(False)
x1d = open(os.path.join(W_, 'port', 'S1bank', 'mod', '_SS01B2.BIN'), 'rb').read()
pat = (x1d[0x1456:0x1458].hex(), x1d[0x1620:0x1624].hex(), x1d[0x145C:0x1468].hex())
ok(ay == (1, [('save', 1, 10), ('say', 0x1210, 1)], (0, 0), s2ng) and an[0] == 0 and an[3] == (0, 0, 1)
   and pat == ('d468', '0243132c', 'e40f20088901a09f00090009'),
   f'after the COMPLETE save: Yes -> {ay}; No -> (answer {an[0]}, load {an[3]}); ported X1DREAM patches {pat}')

# 42c. S2 -> S3 (build 64, cart/banks.c s3_new_game): a completed S2 record (bank 2, scene 5) starts S3 in its
#      bank at the opening (0x2B.4): Medion's force (records and nibbles 20-39) kept, Synbios's (0-19) only
#      when the game came from S1 (0x160); 0x161 set; 7/31/32 in force 3; Julian leads, scenario 3; the
#      game's S1/S2 outcome flags as they were (X033 slot 6 only joins)
def s3_run(from_s1):
    c, g_, loads_ = gabriel_ctx()
    c.wb(0x02401000 + 0x6000, 2); c.wl(0x02560D00, 0xFFFFFFFF); c.wl(0x02560D04, 0); c.wb(0x02401000 + 0x6030, 1)
    for i in range(40): c.wb(c.call(0x0602A084, i) + 0x40, 0x5A ^ i)
    c.write_bytes(0x06030FA0, bytes([0x11] * 10) + bytes([0x22] * 10) + bytes(10))
    for f in (0x412, 0x831): c.call(0x0602A09C, f)
    for f in (0x45E, 0x52D): c.call(0x0602A0A8, f)                          # S1 defaults S3's slot 6 would set
    (c.call(0x0602A09C, 0x160) if from_s1 else c.call(0x0602A0A8, 0x160)); c.call(0x0602A0A8, 0x161)
    c.ww(g_ + 0x10, 5); c.ww(g_ + 0x12, 10); c.wb(g_ + 0xFF, 1); c.call(csym['scene_load'], 0)
    fl = lambda n: c.call(0x0602A090, n) != 0
    nib = lambda i: (c.rb(0x06030FA0 + (i >> 1)) >> ((i & 1) * 4)) & 0xF
    kept = lambda a, b: all(c.rb(c.call(0x0602A084, i) + 0x40) == 0x5A ^ i for i in range(a, b))
    return (loads_[-1], kept(20, 40), kept(0, 20), [nib(i) for i in (0, 7, 20, 25, 31, 32)],
            (fl(0x161), fl(0x412), fl(0x831), fl(0x45E), fl(0x52D)), c.rb(g_ + 0x100), c.rb(g_ + 0x101), c.rb(g_ + 0x102), c.rb(g_ + 0xFF))
s3a, s3b = s3_run(True), s3_run(False)
ok(s3a[0] == (0, 0x2B, 4) and s3a[1] and s3a[2] and s3a[3] == [1, 3, 2, 2, 3, 3] and s3a[4] == (True, True, True, False, False)
   and s3a[5:] == (7, 3, 3, 0) and s3b[0] == (0, 0x2B, 4) and s3b[1] and not s3b[2] and s3b[3][1:] == [3, 2, 2, 3, 3]
   and s3b[4] == (True, True, True, False, False),
   f'completed S2 record -> S3 opening: from S1 {s3a}; S2 only {s3b} (load, 20-39 kept, 0-19 kept, nibbles 0/7/20/25/31/32, '
   f'flags 0x161/0x412/0x831/0x45E/0x52D, leader, scenario bytes, +0xFF)')

# 43. HP per level (build 63, cart/battle.c x012_give_item): a unit placed holding an item with stat type
#     0x20 gets max HP + level x value (to 9999) and full HP; giving the item it already holds again adds
#     nothing; a character's bonus is taken back once the game is in another scene, a monster's isn't
#     noted; X012's placement pool word goes through the hook
c = fresh(5); c.wl(0x060367F4, 0x02400000); g_ = c.rl(0x0602A054)
c.stubs[0x0602A204] = lambda cpu: cpu.r.__setitem__(0, 0)                  # the game's give-item itself
row = c.call(0x0602BC48, 300); c.wb(row + 0x0E, 0x20); c.wb(row + 0x0F, 10)
def unit(u, lv, mx):
    r = c.call(0x0602A084, u); c.wb(r + 0x13, lv); c.ww(r + 0x10, mx); c.ww(r + 0x82, mx // 2); c.ww(r + 0x4A, 0)
    return r
hpl = lambda r: (c.rw(r + 0x10), c.rw(r + 0x82))
c.write_bytes(0x02401000 + 0x6040, bytes(60)); c.ww(g_ + 0x10, 0x55)
m = unit(0x80, 30, 500); c.call(csym['x012_give_item'], 0x80, 300); mon = hpl(m)
c.ww(m + 0x4A, 300); c.call(csym['x012_give_item'], 0x80, 300); again = hpl(m)
big = unit(0x81, 99, 9500); c.call(csym['x012_give_item'], 0x81, 300); cap = hpl(big)
plain = unit(0x82, 30, 500); c.call(csym['x012_give_item'], 0x82, 0x54); none = hpl(plain)
ch = unit(7, 20, 100); c.call(csym['x012_give_item'], 7, 300); chb = hpl(ch)
noted = bytes(c.read_bytes(0x02401000 + 0x6040, 12))
c.call(csym['hp_bonus_return']); same = hpl(ch)
c.ww(g_ + 0x10, 0x56); c.call(csym['hp_bonus_return']); back = hpl(ch); left = bytes(c.read_bytes(0x02401000 + 0x6040, 6))
x12 = {int(f.split(',')[0], 16) for f in (ln.split(';')[0].strip() for ln in open(os.path.join(OUT, 'X012.BIN.DFR'), encoding='utf-8')) if f.count(',') == 2}
ok(mon == (800, 800) and again == (800, 800) and cap == (9999, 9999) and none == (500, 250) and chb == (300, 300)
   and noted[:6] == bytes([7, 0, 0, 0x55, 0, 200]) and noted[6:] == bytes(6) and same == (300, 300) and back == (100, 100)
   and left == bytes(6) and 0x5130 in x12,
   f'HP per level: monster L30 500 -> {mon}, again {again}; L99 9500 -> {cap}; other item {none}; character L20 100 -> {chb} '
   f'noted {noted.hex()}, same scene {same}, next scene {back}; X012 pool word hooked {0x5130 in x12}')

# 44. S1's actor numbering (build 66, cart/objects.c s1_list): in the S1 bank an actor list reaches the
#     game's placement (X008 slot 2, X007's) without the NPC records whose condition fails, so the rest
#     are numbered as S1's engine numbers them (only actors placed take an id); characters stay, other
#     banks' lists go through untouched; the copy goes to the cart buffer of the entry the game will keep
#     it in (0x06023AA0[0..3]); X008's stub and field_actors_init's pool word are hooked
c = fresh(5); c.wl(0x060367F4, 0x02400000)
got = []
for orig in (0x06055FE8, 0x0605B67C):
    c.stubs[orig] = lambda cpu, o=orig: got.append((o, cpu.r[4], cpu.r[5]))
rec = lambda code, cond: struct.pack('>hhIiiihh', code, cond, 0x06061420, 1 << 16, 0, 2 << 16, 0, 0)
F = 0x2F0
lst = rec(0x4E, -1) + rec(0x52, 0x1000 | F) + rec(7, 0x1000 | F) + rec(0x4C, F) + rec(0x10A, -1) + struct.pack('>h', -1) + bytes(22)
LST = 0x025F0000
c.write_bytes(LST, lst)
c.wb(0x06030FA0 + (F >> 3), c.rb(0x06030FA0 + (F >> 3)) & ~(1 << (F & 7)))       # flag F clear
def codes(a):
    out = []
    while c.rw(a) != 0xFFFF: out.append(c.rw(a)); a += 24
    return out
res = {}
for bank_, keep in ((0, 0), (1, 0), (1, 2), (2, 0)):
    c.wb(0x02401000 + 0x6000, bank_)
    for k in range(4): c.wl(0x06023AA0 + 4 * k, 0x06061000 if k < keep else 0)
    got.clear(); c.call(csym['x008_place'], LST, 61); c.call(csym['x007_place'], LST, 61)
    res[(bank_, keep)] = [(hex(l_), codes(l_), st_) for o_, l_, st_ in got]
x8 = {int(f.split(',')[0], 16) for f in (ln.split(';')[0].strip() for ln in open(os.path.join(OUT, 'X008.BIN.DFR'), encoding='utf-8')) if f.count(',') == 2}
full = [0x4E, 0x52, 7, 0x4C, 0x10A]
ok(all(r == [(hex(LST), full, 61)] * 2 for r in (res[(0, 0)], res[(2, 0)]))
   and res[(1, 0)] == [(hex(0x02586000), [0x4E, 7, 0x4C, 0x10A], 61)] * 2
   and res[(1, 2)] == [(hex(0x02588000), [0x4E, 7, 0x4C, 0x10A], 61)] * 2
   and {0x20, 0x1DDC} <= x8,
   f"S1 actor numbering: (bank, lists kept) -> (list, codes, first id) {res}; X008 stub / pool word hooked {sorted(hex(o) for o in x8 & {0x20, 0x1DDC})}")

# 45. The location banner (build 67, src/sf3x.c virtual_name): X003's place base 0x1600 + scene reads the
#     current bank's place from its data file; S3's message 0x20A + scene in bank 0, without a cart, and
#     for scene numbers past 0xFF (build 68: they read past every bank)
c = fresh(5)
for b_, (t_, f_) in enumerate((('S1bank', '_SB0000.BIN'), ('S2bank', '_2B0000.BIN'), ('PDbank', '_PB0000.BIN')), 1):
    c.write_bytes(0x02700000 + 0x10000 * b_, open(os.path.join(W_, 'port', t_, 'mod', f_), 'rb').read())
def banner(bank_, scene, cart=True):
    c.wl(0x060367F4, 0x02400000); c.wb(0x02401000 + 0x6000, bank_)
    if not cart: c.wl(0x060367F4, 0)
    return read_msg(0x1600 + scene)
bn = {'1.6': banner(1, 6), '2.3E': banner(2, 0x3E), '0.6': banner(0, 6), '1.1C0': banner(1, 0x1C0), 'no cart 1.6': banner(1, 6, False)}
c.wl(0x060367F4, 0x02400000)
ok(bn['1.6'] == 'Central Saraband' and bn['2.3E'] == 'Balsamo' and bn['0.6'] == bn['no cart 1.6'] == read_msg(0x20A + 6)
   and bn['1.1C0'] == read_msg(0x20A + 0x1C0), f'location banner: bank.scene -> {bn}')

# 46. Battle-cutscene NPC portraits (build 67, hooks.s x002_actor_face / cart/objects.c obj_lookup): the
#     slot 67 hook notes its caller's PR for the actor lookup inside the call and clears it afterwards
#     (build 68); a lookup from slot 67 called by cart code without that note goes to the game's lookup
c = fresh(5); c.wl(0x060367F4, 0x02400000)
ctx = []
c.stubs[0x0602B918] = lambda cpu: (ctx.append(cpu.rl(0x02560D20)), cpu.r.__setitem__(0, 7))
c.wl(0x02560D20, 0x12345678)
c.call(csym['x002_actor_face'], 3)
after = c.rl(0x02560D20)
lk = []
c.stubs[0x0605B9F4] = lambda cpu: (lk.append(cpu.r[4]), cpu.r.__setitem__(0, 0x06099990))
sp_ = (c.r[15] - 0x100) & ~3; c.wl(sp_, 0x02431234)          # slot 67's frame: its caller, cart code
got = c.call(csym['obj_lookup'], 65, 0x0602B99C, sp_)
ok(ctx == [MAGIC_RET] and after == 0 and got == 0x06099990 and lk == [65],
   f'face context: noted {[hex(x) for x in ctx]}, after the call {after:#x}; a lookup without it -> {got:#x} {lk}')

# 47. Weapon types (build 69, weapon_types.json, cart/weapons.c): a new type's name is virtual message
#     0x1800 + type (X017's status page literal), the game's names come through for the others; the hit
#     class comes from the data file's table for a type it lists, from the game's compares otherwise
c = fresh(5); c.wl(0x060367F4, 0x02400000)
x017 = {int(f.split(',')[0], 16): f for f in (ln.split(';')[0].strip() for ln in open(os.path.join(OUT, 'X017.BIN.DFR'), encoding='utf-8')) if f.count(',') == 2}
tn = (read_msg(0x1800 + 0x40), read_msg(0x1800 + 0x41), read_msg(0x1800 + 0x0C) == read_msg(0x81B + 0x0C), read_msg(0x1800 + 0x0C))
row = 0x060FC200; c.write_bytes(row, bytes(24))
c.stubs[0x0602A1EC] = lambda cpu: cpu.r.__setitem__(0, row)                  # item_ptr: the test row
c.stubs[0x060907B0] = lambda cpu: cpu.r.__setitem__(0, 9)                    # the game's compares
unit = 0x060FC300; c.write_bytes(unit, bytes(0x50)); c.ww(unit + 0x44, 3)
hc = {}
for t in (0x40, 0x41, 0x0C):
    c.wb(row + 2, t); hc[hex(t)] = c.call(csym['x014_hit_class'], unit)
hc['none'] = c.call(csym['x014_hit_class'], 0)
ok(tn[:3] == ('Cane', 'Orb', True) and hc == {'0x40': 2, '0x41': 2, '0xc': 9, 'none': 9} and 0x3ECC in x017,
   f'weapon types: names {tn}; hit class (2 blunt, 9 = the game\'s) {hc}; X017 name base patched {0x3ECC in x017}')

# 48. A fifth weapon type (build 69, cart/weapons.c x002_weapon_entry): when the game's look-up finds no
#     weapon-level entry (all four taken by other types) the callers get a spare one (the weapon's type,
#     level 0) instead of NULL; an entry the game finds goes through
c = fresh(5); c.wl(0x060367F4, 0x02400000)
row = 0x060FC200; c.write_bytes(row, bytes(24)); c.wb(row + 2, 0x41)
c.stubs[0x0602A1EC] = lambda cpu: cpu.r.__setitem__(0, row)
c.wb(0x02560D29, 7)
c.stubs[0x0602C008] = lambda cpu: cpu.r.__setitem__(0, 0)
spare = c.call(csym['x002_weapon_entry'], 3); sp_b = bytes(c.read_bytes(spare, 4))
c.stubs[0x0602C008] = lambda cpu: cpu.r.__setitem__(0, 0x06033C42)
found = c.call(csym['x002_weapon_entry'], 3)
x2 = {int(f.split(',')[0], 16): f for f in (ln.split(';')[0].strip() for ln in open(os.path.join(OUT, 'X002.BIN.DFR'), encoding='utf-8')) if f.count(',') == 2}
ok(spare == 0x02560D28 and sp_b == bytes([0x41, 0, 0, 0]) and found == 0x06033C42 and {0x284, 0xEEC, 0x2090} <= set(x2),
   f'fifth weapon type: spare entry {spare:#x} {sp_b.hex()}, found entry passed through {found:#x}, X002 pool words hooked')

# 49. Spells past 0x49 (build 70, spells_ext.json, cart/spells.c): the boot copies the data file's spell block
#     to 0x0258B000; spell_data (X002 slot 39, its pool word patched) gives the game's row for an old id and
#     the block's row for a new one; X014's effect-slot hook gives a new spell its animation's slot and a
#     special's effect type the game's slot; names are virtual messages 0x1900 + id
c = fresh(5); c.wl(0x060367F4, 0x02400000)
df_ = open(os.path.join(OUT, 'BIBLIOGR.TXT'), 'rb').read()
sb_ = struct.unpack_from('>I', df_, 0xDC)[0]
c.call(csym['spells_boot'])
rows_ok = all(bytes(c.read_bytes(c.call(0x0602C3C0, i), 20)) == df_[sb_ + 20 * i:sb_ + 20 * i + 20] for i in (1, 0x11, 0x4A, 0x6B, 0x7F))
blaze_game = bytes(c.read_bytes(0x0258B000 + 20, 20)) == bytes.fromhex('0100010021010208210205 0a2102080f21010828'.replace(' ', ''))
fx_new = c.call(csym['x014_effect_slot'], 0x6B); fx_old = c.call(csym['x014_effect_slot'], 3)
fx_sp = c.call(csym['x014_effect_slot'], 0x8000 | 40) & 0xFFFF
fx_sp_game = c.rw(0x0609B164 + 2 * (40 % 37)) if c.rw(0x06088000) else None
names_ = (read_msg(0x1900 + 0x6B), read_msg(0x1900 + 0x7F), read_msg(0x1900 + 1) == read_msg(0x4D2 + 1), read_msg(0x1900 + 0x4A))
x2 = {int(f.split(',')[0], 16): f for f in (ln.split(';')[0].strip() for ln in open(os.path.join(OUT, 'X002.BIN.DFR'), encoding='utf-8')) if f.count(',') == 2}
x11 = {int(f.split(',')[0], 16): f for f in (ln.split(';')[0].strip() for ln in open(os.path.join(OUT, 'X011.BIN.DFR'), encoding='utf-8')) if f.count(',') == 2}
x12p_ = os.path.join(OUT, 'X012.BIN.DFR')   # X012's two mov.w 0x04D2 words are stack offsets: never patched (build 72)
x12_ok = not os.path.exists(x12p_) or not ({0x9504, 0x9954} & {int(f.split(',')[0], 16) for f in (ln.split(';')[0].strip() for ln in open(x12p_, encoding='utf-8')) if f.count(',') == 2})
ok(rows_ok and blaze_game and fx_new == fx_old == 48 and (fx_sp_game is None or fx_sp == fx_sp_game)
   and names_ == ('Ember Bolt', 'Sanctuary', True, 'Demon Breath') and 0x23DC in x2 and {0x30, 0x1108} <= set(x11) and x12_ok,
   f'spells past 0x49: rows {rows_ok}, Blaze unchanged {blaze_game}, effect slots new/Spark {fx_new}/{fx_old}, '
   f'special type {fx_sp} (game {fx_sp_game}), names {names_}, X002/X011 words patched, X012 stack offsets untouched {x12_ok}')

# 50. A new spell's id-keyed battle code (build 71, cart/spells.c): X013's effect handlers (hooked) run a new
#     spell under its behaviour id (Mend 0x7E: Heal 0x11), with its own record in that id's slot, then put the
#     id and the slot back; a game spell runs the handler as it was
c = fresh(5); c.wl(0x060367F4, 0x02400000)
c.call(csym['spells_boot'])
seen_ = []
c.stubs[0x06084A38] = lambda cpu: seen_.append((cpu.rw(0x06087E8A), cpu.read_bytes(0x0258B000 + 20 * 0x11, 20)))
row5d, row11 = c.read_bytes(0x0258B000 + 20 * 0x7E, 20), c.read_bytes(0x0258B000 + 20 * 0x11, 20)
c.ww(0x06087E8A, 0x7E); c.call(csym['spell_heal'])
after_ = (c.rw(0x06087E8A), c.read_bytes(0x0258B000 + 20 * 0x11, 20) == row11)
c.ww(0x06087E8A, 0x11); c.call(csym['spell_heal'])
beh_ = (c.rb(0x0258B000 + 0x1A04 + 0x7E), c.rb(0x0258B000 + 0x1A04 + 0x6B), c.rb(0x0258B000 + 0x1A04 + 0x11))
x13 = {int(f.split(',')[0], 16): f for f in (ln.split(';')[0].strip() for ln in open(os.path.join(OUT, 'X013.BIN.DFR'), encoding='utf-8')) if f.count(',') == 2}
ok(len(seen_) == 2 and seen_[0] == (0x11, row5d) and seen_[1] == (0x11, row11) and after_ == (0x7E, True)
   and row5d != row11 and beh_ == (0x11, 0x01, 0x11) and {0x3F2C, 0x3F30, 0x3F58, 0x3F5C, 0x410C, 0x4110, 0x4114, 0x4118} <= set(x13),
   f'behaviour ids: handler saw {[(hex(i), r == row5d) for i, r in seen_]}, after {after_}, table {beh_}, X013 pool words hooked')

# 51. Build 73 (cart/spells.c): Drain (behaviour 0x10) at L3 runs the game's hit as L1 (HP drain), at L4 as L1 then
#     L2 (MP drain) with the damage put back between, L2 unchanged; the PD's Poison Blow (0x4C) adds strong poison
#     after its hit; the combat snapshot gets the presentation id (Hell Wyrm 0x78 -> Hell Dragon 0x37; Heal itself)
c = fresh(5); c.wl(0x060367F4, 0x02400000)
c.call(csym['spells_boot'])
hits_, pois_ = [], []
def hit_(cpu): hits_.append((cpu.rw(0x06087E94), cpu.rl(0x06087E78))); cpu.wl(0x06087E78, 1)
c.stubs[0x0608443C] = hit_
c.stubs[0x06085C74] = lambda cpu: pois_.append(cpu.r[4])
c.stubs[0x06083D7C] = lambda cpu: None
drain_ = {}
c.wl(0x06087E98, 0); c.wb(0x06033BE0 + 0x84, 10)   # target: unit 0, with MP (L4's MP drain needs some)
for lv in (1, 2, 3):
    c.ww(0x0258B000 + 0x1E00, 0x10); c.ww(0x06087E8A, 0x10); c.wl(0x06087E78, 77); c.ww(0x06087E94, lv)
    c.call(csym['spell_hit']); drain_[lv + 1] = (list(hits_), c.rw(0x06087E94)); hits_.clear()
c.wb(0x06033BE0 + 0x84, 0); c.ww(0x0258B000 + 0x1E00, 0x10); c.ww(0x06087E8A, 0x10); c.ww(0x06087E94, 3); c.wl(0x06087E78, 77)
c.call(csym['spell_hit']); drain_['4 no MP'] = list(hits_); hits_.clear()
c.ww(0x0258B000 + 0x1E00, 0x4C); c.ww(0x06087E8A, 0x22); c.ww(0x06087E94, 0); c.call(csym['spell_hit'])
c.ww(0x06087E8A, 0x78); c.call(csym['spell_cast'], 0); snap_new = c.rw(0x0258B000 + 0x1E02)
c.ww(0x06087E8A, 0x11); c.call(csym['spell_cast'], 0); snap_game = c.rw(0x0258B000 + 0x1E02)
pd_ = c.read_bytes(0x0258B000 + 20 * 0x4C, 8).hex()
x13b_ = open(os.path.join(OUT, 'X013.BIN'), 'rb').read(); c.write_bytes(0x06087A58, x13b_[0x7A58:0x7A58 + 180])
splt_ = []
for sp_ in (38, 0x01, 0x6A, 0x4C):            # Phoenix, Blaze, Mass Drain (test: Drain + split), Poison Blow
    c.ww(0x0258B000 + 0x1E00, sp_); splt_.append(c.call(csym['spell_split'], 0) & 1)
fxc_ = []
for sp_, lv_ in ((0x78, 1), (0x78, 3), (0x37, 1), (0x01, 2), (0x43, 2), (0x6B, 3)):
    c.ww(0x06087E8A, sp_); c.ww(0x06087E94, lv_); fxc_.append(c.call(csym['spell_fxcode']) & 0xFFFF)
x13 = {int(f.split(',')[0], 16): f for f in (ln.split(';')[0].strip() for ln in open(os.path.join(OUT, 'X013.BIN.DFR'), encoding='utf-8')) if f.count(',') == 2}
ok(drain_ == {2: ([(1, 77)], 1), 3: ([(0, 77)], 2), 4: ([(0, 77), (1, 77)], 3), '4 no MP': [(0, 77)]} and pois_ == [1] and snap_new == 0x37
   and snap_game == 0x11 and pd_ == '010004013102001e' and {0x47DC, 0x0D44, 0x0D58, 0x0D4C, 0x3EF4, 0x40EC, 0x4334} <= set(x13)
   and fxc_ == [0x537, 0x537, 0x537, 0x201, 0x304, 0x303] and splt_ == [1, 0, 1, 0],
   f'build 73: Drain hits by level {drain_}, after-hit poison {pois_}, snapshot ids {snap_new:#x}/{snap_game:#x}, '
   f'Poison Blow row {pd_}, effect codes {[hex(x) for x in fxc_]}, split {splt_}, X013 pool words patched')

# 52. Status AI (build 76, cart/ai_status.c): the option word is on; a monster that knows a status spell gets a
#     kind-5 action slot when its record is made (last slot), one that already has one or knows none doesn't,
#     party units never; X012's kind-5 pool word and the record maker's two callers are hooked
c = fresh(5); c.wl(0x060367F4, 0x02400000)
c.call(csym['spells_boot'])
opt_ = c.rl(0x0258B000 + 0x1D04)
c.stubs[0x0607534C] = lambda cpu: None
rec_ = lambda u: 0x06033BE0 + 0xB0 * u if u < 60 else 0x0602BAA0 + 0xB0 * u
def load_(u, spells, kinds):
    c.write_bytes(rec_(u) + 0x24, bytes(spells)); c.write_bytes(rec_(u) + 0x54, bytes(kinds))
    c.call(csym['ai_monster_load'], u, 0x38)
    return c.read_bytes(rec_(u) + 0x54, 6).hex()
kinds_ = [load_(0x80, [14, 1, 0, 0, 0, 0], [1, 1, 1, 1, 1, 0]),          # Sleep: last slot -> 5
          load_(0x81, [1, 2, 13, 2, 0, 0], [0, 0, 1, 0, 5, 0]),          # Confuse, already kind 5: unchanged
          load_(0x82, [1, 2, 3, 1, 0, 0], [1, 1, 1, 1, 1, 0]),           # Blaze, Spark: unchanged
          load_(0x83, [0x6A, 1, 0, 0, 0, 0], [1, 1, 1, 1, 1, 0]),        # Mass Drain (behaves as Drain): unchanged
          load_(5, [14, 1, 0, 0, 0, 0], [1, 1, 1, 1, 1, 0])]             # a party unit: unchanged
x12_ = {int(f.split(',')[0], 16) for f in (ln.split(';')[0].strip() for ln in open(os.path.join(OUT, 'X012.BIN.DFR'), encoding='utf-8')) if f.count(',') == 2}
ok(opt_ & 1 and kinds_ == ['010101010105', '000001000500', '010101010100', '010101010100', '010101010100']
   and {0x80B0, 0x501C, 0x0350} <= x12_,
   f'status AI: option {opt_:#x}, slots after load {kinds_}, X012 pool words hooked')

# 53. Made portraits framed (build 83, cart/facegen.c make_from; the owner: the figure was zoomed in with its lower
#     half cut off): a monster's 64x64 portrait is its whole battle figure, centred on its outline, scaled 1.6 (a
#     40-pixel window, larger for a larger figure); the 32x32 face stays the head-and-shoulders window. The
#     figure is read from the disc (cd_load_sync answered from the image) and both pictures are compared pixel
#     by pixel with a reference made from the decoded frame the cart code left behind.
c = fresh(5); c.wl(0x060367F4, 0x02400000)
c.max_steps = 200_000_000
c.stubs[csym['cd_load_sync']] = lambda cpu: (cpu.write_bytes(cpu.r[5], fdata(cpu.r[4])[cpu.r[6]:cpu.r[6] + cpu.r[7]]),
                                             cpu.r.__setitem__(0, 0))
cb_ = []
c.stubs[0x060FF800] = lambda cpu: cb_.append(cpu.r[4])
c.wl(0x02462208, 0x80)                                                   # PENDING: unit 0x80's made portrait
c.call(csym['face_queue'], 0xD2, 0x002F8000, 0, 0x2000, stack_args=(0x060FF800, 0x1234))   # callback, argument
w_, h_ = c.rw(0x02766002), c.rw(0x02766004)
px_ = [c.rw(0x02779000 + 2 * i) for i in range(w_ * h_)]
op_ = [(i % w_, i // w_) for i, v in enumerate(px_) if v & 0x8000]
bd_ = lambda y: 0x8000 | (12 - y // 8) << 10 | (6 - y // 16) << 5 | (4 - y // 16)
x0_, x1_ = min(x for x, _ in op_), max(x for x, _ in op_); y0_, y1_ = min(y for _, y in op_), max(y for _, y in op_)
n_ = min(64, max(40, x1_ - x0_ + 3, y1_ - y0_ + 3)); sx_, sy_ = (x0_ + x1_ + 1 - n_) >> 1, (y0_ + y1_ + 1 - n_) >> 1
def at_(x, y): return px_[y * w_ + x] if 0 <= x < w_ and 0 <= y < h_ else 0
want64_ = [(lambda v: v if v & 0x8000 else bd_(y))(at_(sx_ + (x * n_ >> 6), sy_ + (y * n_ >> 6))) for y in range(64) for x in range(64)]
fx_ = max(0, min((x0_ + x1_) // 2 - 16, w_ - 32)); fy_ = max(0, min(y0_ - 2, h_ - 32))
want32_ = [(lambda v: (v if v & 0x8000 else bd_(2 * y)) & 0x7FFF)(at_(fx_ + x, fy_ + y)) for y in range(32) for x in range(32)]
got64_ = [c.rw(0x002F8000 + 2 * i) for i in range(64 * 64)]
got32_ = [c.rw(0x026F2000 + 0x2000 + 2 * i) for i in range(32 * 32)]
cols_ = [x for x in range(64) if any(got64_[y * 64 + x] != bd_(y) for y in range(64))]
rows_ = [y for y in range(64) if any(got64_[y * 64 + x] != bd_(y) for x in range(64))]
ok(cb_ == [0x1234] and got64_ == want64_ and got32_ == want32_ and sx_ <= x0_ and sx_ + n_ > x1_ and sy_ <= y0_
   and sy_ + n_ > y1_ and abs(cols_[0] - (63 - cols_[-1])) <= 2 and abs(rows_[0] - (63 - rows_[-1])) <= 2,
   f'made portrait framing: figure {w_}x{h_}, outline x {x0_}-{x1_} y {y0_}-{y1_}, window {n_} at ({sx_},{sy_}); '
   f'portrait {"as the reference" if got64_ == want64_ else "DIFFERS"}, face {"as before" if got32_ == want32_ else "DIFFERS"}, '
   f'margins left/right {cols_[0]}/{63 - cols_[-1]}, top/bottom {rows_[0]}/{63 - rows_[-1]}; callback {cb_}')

print('all passed' if not fails else f'{fails} FAILED')
sys.exit(1 if fails else 0)
