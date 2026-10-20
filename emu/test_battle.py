"""Battle support for extension characters (build 4), in the Battle 2 state (0): sprite preload,
spawn, turn order, HUD face, combat snapshot, deploy and the combat-scene model."""
import struct
from sf3xenv import *
import roster_fixture as R
MM = R.MASKED_MAGE    # build 81: build 3-10's Masked Mage (91), defined by the test at a free id
def csym(name):
    for line in open(os.path.join(paths.SF3X, 'bin', 'cart_symbols.txt')):
        a, _, n = line.split()
        if n.lstrip('_') == name: return int(a, 16)
    raise KeyError(name)
fails = 0
def check(cond, msg):
    global fails
    print(('ok:   ' if cond else 'FAIL: ') + msg)
    if not cond: fails += 1
LOADED[0] = [('X002.BIN', 0x0602A000), ('X003.BIN', 0x06036800), ('X1BTL302.BIN', 0x0605E000),
             ('X007.BIN', 0x06054500), ('X011.BIN', 0x06068000), ('X012.BIN', 0x06070000), ('X013.BIN', 0x06080000)]
FILES[0x68] = 'CBP00.CHP'       # Synbios's field sprites (party sprite table row 0)
ENEMYS = paths.disc_file('ENEMYS.CHP')

def setup(look=0x9F):
    c = sf3x_state(0)
    for a in (0x0601276c, 0x060369d4, 0x0607000c, 0x06070018, 0x060368a8): c.stubs[a] = ret(0)
    # build 81: the test's own Masked Mage (builds 3-10 recruited him through the battle 2 rule, which is
    # Piper's now: test_build3.py), made as that rule made him (Synbios's rows at the boss's level) and in
    # Julian's force with 7, 31, 32, 40 and 42 as the sandbox's state had it; then on the field next to Julian
    boss = c.call(0x0602A084, 128); jul = c.call(0x0602A084, 7)
    R.masked_mage(c)
    if look != 0x9F: c.wb(R.meta_at(c, MM) + 2, look)          # M_LOOK
    c.call(csym('create_char'), MM, c.rb(boss + 0x13))
    R.set_force(c, 3, active=[7, 31, 32, 40, 42, MM])
    r = c.call(0x0602A084, MM)
    gs = c.rl(0x0602A054)
    c.wb(r + 0x98, c.rb(gs + 0x101)); c.wb(r + 0x99, 1); c.wb(r + 0x7C, c.rb(jul + 0x7C) + 1); c.wb(r + 0x7E, c.rb(jul + 0x7E))
    return c, r, gs

# 1. preload: his own sprite, registered as id MM
c, r, gs = setup()
LOADS.clear()
alloc0 = c.rl(0x0605DBB4)
c.call(c.rl(0x06057030))                      # through the patched literal (hook)
print('loads', LOADS, 'alloc', hex(alloc0), '->', hex(c.rl(0x0605DBB4)))
spr = c.call(0x0603C90C, MM)
idx = c.call(0x0603CAD4, 0x9F); sec, sz = c.rw(0x0605CFE0 + idx * 4), c.rw(0x0605CFE2 + idx * 4)
check(spr != 0, f'sprite id {MM} registered (0x{spr:08X})')
# the set goes where the allocation pointer ends up (build 4: just below the party sprites; today's
# preload places it at the pointer it leaves, 0x0605DBB4)
dst = c.rl(0x0605DBB4)
check(('0xc4', 'ENEMYS.CHP', hex(dst), hex(sec * 0x800), hex(sz * 16)) in LOADS, 'loaded the masked monk sprite set from ENEMYS.CHP at the allocation pointer')
check(c.rw(dst) == MM and c.read_bytes(dst + 2, 0xE) == ENEMYS[sec * 0x800 + 2: sec * 0x800 + 0x10], f'sprite entry id patched to {MM}, rest as on disc (pointers relocated by the game)')
check(dst in [c.rl(0x0605D930 + 4 * i) for i in range(16)], 'kept in a sprite-set slot (re-registered after scenes)')
check(c.rb(r) != 0, 'name restored after the preload')
check(c.call(0x0603C90C, 0xC8 + idx) != 0, 'enemy masked monk sprite (bundle) still registered')

# 2. spawn and despawn
c.call(0x06054E44, MM)
act = c.rl(0x0605DCD0 + MM * 4)
check(act != 0, f'unit {MM} spawned (actor 0x{act:08X})')
c.call(0x06055070, MM); check(c.rl(0x0605DCD0 + MM * 4) == 0, 'unit MM removed')
c.call(0x06054E44, MM)

# 3. turn order includes him
n = c.call(0x06056B18)
order = [struct.unpack('>h', c.read_bytes(gs + 0x2C + 2 * k, 2))[0] for k in range(n)]
print('turn order', order)
check(MM in order and 60 in order, 'turn order lists MM (and the end-of-round marker 60)')

# 4. HUD face
LOADS.clear(); c.call(c.rl(0x0605A6D0), MM)
fidx = idx; fs, fz = c.rw(0x0605CCE0 + fidx * 4), c.rw(0x0605CCE2 + fidx * 4)
print('hud', LOADS)
check(LOADS == [('0xc3', 'ENEMY.CHP', '0x2e8000', hex(fs * 0x800), hex(fz * 16))], 'HUD face: masked monk face from ENEMY.CHP')
LOADS.clear(); c.call(c.rl(0x0605A6D0), 7); check(len(LOADS) == 1 and LOADS[0][2] == '0x2e8000', 'HUD face for Julian unchanged path')

# 5. combat snapshot
c.call(c.rl(0x06080D08))
k = c.call(0x060813DC, MM)
tab = c.rl(0x06086A0C)
print('snapshot index', k)
check(k < 120 and c.rw(tab + k * 0x18) == MM and c.rw(tab + k * 0x18 + 2) == c.rw(r + 0x82), 'snapshot has MM (current HP)')
check(k < 60 and c.call(0x0602A630, k * 4) & 7 == 0, f'it took the entry of character {k}, who has not joined')
check(c.call(0x060813DC, 128) < 120 and c.call(0x060813DC, 7) == 7, 'snapshot still finds Julian and the boss')

# 5b. battle map objects keep the original unit-object slots 61..90 (battle scripts use them by
# number); extension characters are MM..126, outside the allocator's range
objs = {i: c.rl(0x0605DCD0 + i * 4) for i in range(61, 91)}       # this battle's own objects (69, 70) aside
for i in objs: c.wl(0x0605DCD0 + i * 4, 0)
check(c.call(0x0605B998) == 61, 'object slot allocator starts at 61, as the original (unit MM on the field)')
c.wl(0x0605DCD0 + 65 * 4, 0x060FF000); check(c.call(0x0605B998) == 66, 'allocator: after the highest object in use')
c.wl(0x0605DCD0 + 90 * 4, 0x060FF000); check(c.call(0x0605B998) == 0xFFFFFFFF, 'allocator: full at 90')
for i, v in objs.items(): c.wl(0x0605DCD0 + i * 4, v)
check(c.rl(0x0605DCD0 + MM * 4) != 0, 'unit MM keeps its own object slot')

# 6. party tests in combat rules
check(c.call(0x06081474, MM) == 1 and c.call(0x06081474, 7) == 1 and c.call(0x06081474, 128) == 0, 'X013 is-party: MM yes, 7 yes, 128 no')

# 7. deploy: force 3 active members on the battle's start tiles, Masked Mage included
def deploy():
    for i in list(range(60)) + [MM]:
        q = c.call(0x0602A084, i); c.wb(q + 0x99, 0); c.wb(q + 0x98, 0)
    n1 = c.call(0x0602A0F0, 1, 0x060FF000); act1 = [c.rw(0x060FF000 + 2 * i) for i in range(n1)]
    c.call(0x06074CD0, 3)
    placed = [i for i in act1 if c.rb(c.call(0x0602A084, i) + 0x99)]
    return act1, placed
act1, placed = deploy()
print('active', act1, 'placed', placed, 'MM nibble', hex(c.call(0x0602A630, MM * 4)))
check(len(placed) == 5 and MM not in placed and c.call(0x0602A630, MM * 4) == 0xB,
      'deploy with 6 active and 5 start tiles: the 6th (Masked Mage, last by id) goes to reserve, as the game does')
c.call(0x0602A678, MM * 4, 3); c.call(0x0602A12C, 42)          # player benched 42 in HQ instead
act1, placed = deploy()
print('active', act1, 'placed', placed)
check(MM in placed and 42 not in placed, 'with 42 benched, the Masked Mage is deployed')

# 8. combat-scene model (X014 loaded where it runs in battle)
c.write_bytes(0x06088000, open(file_path('X014.BIN'), 'rb').read())
m91 = c.call(c.rl(0x06089DCC), MM); m128 = c.call(0x06098AC8, 128); m7 = c.call(0x06098AC8, 7)
print('models', hex(m91), hex(m128), hex(m7))
check(m91 == m128 and m91 & 0x2000, 'model for MM = the masked monk enemy model')
check(c.call(c.rl(0x06089DCC), 7) == m7, 'Julian model unchanged')
# 8b. combat-scene kind flag (X014 0x06098E3C): by look monster's model for MM
flag = lambda i: c.call(c.rl(0x06091090), i)
check(all(flag(i) == c.call(0x06098E3C, i) for i in list(range(60)) + [128]), 'kind flag: ids 0..59 and the boss as the original')
check(flag(MM) == c.call(0x06098E3C, 128), f'kind flag for MM = the masked monk\'s ({flag(MM)})')
sizes = [c.rw(0x0609AEFC + 2 * k) for k in range(80)]; sizes = sizes[:sizes.index(0xFFFF)]
big = next((mon for mon in range(0x100) if c.call(0x06099DE0, mon) in sizes), None)
meta61 = R.meta_at(c, MM)
c.wb(meta61 + 2, big); f_big = flag(MM); c.wb(meta61 + 2, 0x9F)
check(big is not None and f_big == 1, f'kind flag 1 with a large look monster (monster 0x{big:02X})')

# 9. base-graphics character (no look monster): Synbios's sprite under id MM
c, r, gs = setup(look=0xFF)
LOADS.clear(); c.call(c.rl(0x06057030))
print('base loads', LOADS)
row = [c.rw(0x0605C650 + 28 * i) for i in range(60)].index(0)
check(c.call(0x0603C90C, MM) != 0 and LOADS and LOADS[-1][0] == hex(c.rw(0x0605C650 + 28 * row + 2)), 'base look: Synbios sprite file loaded and registered as MM')

# 10. a look monster whose sprite set in ENEMYS.CHP is empty (0x5F): falls back to the base's
c, r, gs = setup(look=0x5F)
LOADS.clear(); c.call(c.rl(0x06057030))
print('empty-set loads', LOADS)
check(c.call(0x0603C90C, MM) != 0 and LOADS[-1][0] == '0x68', 'empty monster sprite set: base character sprite used instead')

# 10. a sprite-set load that doesn't give a valid set (seen in a real game: the data at the load
# address was something else and REGISTER stopped with an address error): checked, retried, then
# the base character's set is used instead (build 7)
import sf3xenv as _env
c, r, gs = setup()
_orig = _env.fake_load_part
def bad_enemys(cpu):
    if cpu.r[4] == 0xC4:                        # ENEMYS.CHP: fill the buffer with colour words
        cpu.write_bytes(cpu.r[5], bytes([0x98, 0xAD]) * (cpu.r[7] // 2)); cpu.r[0] = 0
    else: _orig(cpu)
for a_ in (0x06012510, 0x060124DC): c.stubs[a_] = bad_enemys
c.call(c.rl(0x06057030))
diag = [c.rl(0x02463100 + 4 * k) for k in range(4)]
check(diag[1] == 2 and c.call(0x0603C90C, MM) != 0, f'bad set: retried, not registered, base sprite used instead (counters {diag})')

# 11. CD reads wait until the file's GFS handle is idle (build 9, cart/cdload.c): a read issued on a
# busy handle never starts (seen in the game under Mednafen); the preload waits frames first
LOADS.clear()
H = 0x060FE900
for k in range(8): c.wl(0x060237E4 + 12 * k, 0); c.wl(0x060237E4 + 12 * k + 8, 0)
c.wl(0x060237E4, 0xC4); c.wl(0x060237E4 + 8, H); c.wl(H + 4, 1)          # ENEMYS.CHP open, GFS busy
c.wb(0x06021971, 0)
frames = []
def wait_frame(cpu):
    frames.append(len(LOADS))
    if len(frames) == 3: cpu.wl(H + 4, 0)                                   # idle after 3 frames
    cpu.r[0] = 0
c.stubs[0x060111C0] = wait_frame
def load_part(cpu):
    LOADS.append(('busy' if cpu.rl(H + 4) and cpu.r[4] == 0xC4 else 'idle', hex(cpu.r[4])))
    cpu.r[0] = 0
for a_ in (0x06012510, 0x060124DC): c.stubs[a_] = load_part
c.call(csym('cd_load_sync'), 0xC4, 0x00280000, 0x1000, 0x800)
check(len(frames) == 3 and LOADS == [('idle', '0xc4')], f'read waits for the busy ENEMYS.CHP handle ({len(frames)} frames), then loads')
frames.clear(); LOADS.clear(); c.wl(H + 4, 1)
c.call(csym('cd_load_sync'), 0xC5, 0x00280000, 0x1000, 0x800)
check(not frames and LOADS == [('idle', '0xc5')], 'a file whose handle is not busy (ENEMYS2.CHP) loads at once')
c.wl(H + 4, 1); frames.clear(); c.stubs[0x060111C0] = lambda cpu: frames.append(1)
c.call(csym('cd_load_sync'), 0xC4, 0x00280000, 0x1000, 0x800)
check(len(frames) == 300, 'a handle that stays busy: gives up after 300 frames (no endless wait)')
print(f'{fails} failures')
