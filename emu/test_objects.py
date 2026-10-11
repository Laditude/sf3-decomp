"""Battle map objects in their own table (build 7, cart/objects.c).

The battle scripts use object slots 61..90 by number; extension characters use the same ids. With
the cartridge, objects go to their own table and a request for 61..90 reaches it when it comes from
the scene file (directly or through the script library X022); the engine gets the unit table.
Checked here with the real X007/X022 code and the build's hooks:
  - every Scenario 3 battle with static objects: same slots as the original, characters 61..90 kept;
  - lookups from a scene (direct and through X022), from the engine, from X012's address range;
  - address-of, allocator, clearing, cutscene actors;
  - character loops (widened scene loops) get characters;
  - without the cartridge data: the original behaviour."""
import struct
from sf3xenv import *
D = '/home/claude/sf3/discs/s3/'
fails = 0
def check(cond, msg):
    global fails
    print(('ok:   ' if cond else 'FAIL: ') + msg)
    if not cond: fails += 1
def csym(name):
    for line in open('/home/claude/sf3/patches/sf3x/bin/cart_symbols.txt'):
        a, _, n = line.split()
        if n.lstrip('_') == name: return int(a, 16)
    raise KeyError(name)
TABLE, OBJ = 0x0605DCD0, 0x02463000
BATTLES = ['X1BTL303', 'X1BTL304', 'X1BTL305', 'X1BTL306', 'X1BTL308', 'X1BTL309', 'X1BTL310', 'X1BTL311',
           'X1BTL313', 'X1BTL314', 'X1BTL324', 'X1BTL325', 'X1BTL328', 'X1BTL329']
LOADED[0] = LOADED[0] + [('X007.BIN', 0x06054500)]
CHARS = {i: 0x060FF000 + 4 * (i - 61) for i in range(61, 91)}   # stand-in unit objects for characters 61..90

def trampoline(c, at, target):
    """code at `at` that calls `target` (args r4..r7 untouched); the callee sees PR = at + 8"""
    c.write_bytes(at, bytes.fromhex('4f22' 'd103' '410b' '0009' '4f26' '000b' '0009' '0009') + struct.pack('>I', target))
    return at

def scene(c, fn):
    c.write_bytes(0x0605E000, open(D + fn + '.BIN', 'rb').read())

def obj(c): return [c.rl(OBJ + 4 * k) for k in range(30)]
def main61(c): return [c.rl(TABLE + 4 * i) for i in range(61, 91)]

def place_battle(c, fn, chars=True):
    scene(c, fn)
    c.call(c.rl(0x06055060))                         # clear (hooked literal, as battle start)
    if chars:
        for i, a in CHARS.items(): c.wl(TABLE + 4 * i, a)
    c.call(0x06055114)                               # static objects (hooked allocator and placement)

# 1. every battle with static objects: same slots as the original, characters untouched
for fn in BATTLES:
    a = load_state(0); a.stubs.update(COMMON_STUBS)
    scene(a, fn); a.call(0x0605B9D8); a.call(0x06055114)
    orig = [i for i in range(61, 91) if a.rl(TABLE + 4 * i)]
    b = sf3x_state(0); place_battle(b, fn)
    got = [61 + k for k, v in enumerate(obj(b)) if v]
    check(got == orig and main61(b) == list(CHARS.values()),
          f'{fn}: objects in their own table at {orig[0] if orig else "-"}..{orig[-1] if orig else "-"} as the original slots; characters 61..90 kept')

# 2. lookups (X1BTL304: 7 objects at 61..67, characters at 61..90)
c = sf3x_state(0); place_battle(c, 'X1BTL304')
o = obj(c)
T = trampoline(c, 0x06067F00, 0x0605450C)            # in the scene file's range
check(c.call(T, 62) == o[1] != 0, 'script lookup(62) from the scene file: object 62')
check(c.call(0x0605450C, 62) == CHARS[62], 'lookup(62) from elsewhere (engine, cartridge): character 62')
check(c.call(0x0605B9F4, 62) == CHARS[62], 'X007 internal lookup(62): character 62')
check(c.call(T, 70) == 0, 'script lookup(70), no object there: 0 (character 70 not returned)')
check(c.call(T, 7) == c.rl(TABLE + 28) and c.call(T, 128) == c.rl(TABLE + 128 * 4), 'script lookup of a party id or an enemy: unit table')
check(c.call(T, 91) == c.rl(TABLE + 91 * 4), 'script lookup(91): unit table')
# through the script library: X022 getter 0x06070150 (0x060714D8 -> lookup export)
c.write_bytes(0x06070000, open(D + 'X022.BIN', 'rb').read())
for s_ in (0x060142E8, 0x06014354): c.stubs[s_] = ret(0)
T2 = trampoline(c, 0x06067F40, 0x06070150)
check(c.call(T2, 63) == o[2], 'script -> X022 getter(63): object 63 (X022 frame walked back to the scene)')
T3 = trampoline(c, 0x06067F80, 0x0607015C)           # X022 0x06071518: set an object's position fields
c.call(T3, 64, 0x111, 0x222)
check(c.rl(o[3] + 52) == 0x111 and c.rl(o[3] + 56) == 0x222 and c.rl(CHARS[64] + 52) != 0x111,
      'script -> X022 0x0607015C(64, ...): writes to object 64, not character 64')
check(c.call(0x06070150, 63) == CHARS[63], 'X022 getter(63) called from outside a scene (engine): character 63')
# X012 loaded at 0x06070000 instead of X022: its calls are engine calls
c2 = sf3x_state(0); place_battle(c2, 'X1BTL304')
c2.write_bytes(0x06070000, open(D + 'X012.BIN', 'rb').read())
check(c2.call(csym('obj_lookup'), 62, 0x06070F00, c2.r[15]) == CHARS[62], 'with X012 at 0x06070000, a call from there: character 62')
# address-of from a scene, then clearing the entry (as X1BTL316 does after destroying an object)
TA = trampoline(c, 0x06067FC0, 0x0605453C)
p = c.call(TA, 65)
check(p == OBJ + 4 * 4, 'script address-of(65): the object table entry')
check(c.call(0x0605453C, 65) == TABLE + 65 * 4, 'address-of(65) from elsewhere: unit table entry')
c.wl(p, 0); check(obj(c)[4] == 0 and c.rl(TABLE + 65 * 4) == CHARS[65], 'clearing it removes the object, character 65 stays')

# 3. allocator (hooked export 0x06054530): after the highest object in use; full at 90
c = sf3x_state(0); place_battle(c, 'X1BTL304')
alloc = lambda: c.call(c.rl(0x06054538))
check(alloc() == 68, 'allocator: 68 after X1BTL304\'s objects 61..67 (characters 61..90 on the field)')
c.wl(OBJ + 4 * 29, 0x060FE000); check(alloc() == 0xFFFFFFFF, 'allocator: full when slot 90 is in use')
c.wl(OBJ + 4 * 29, 0)
c.call(c.rl(0x06055060)); check(alloc() == 61 and not any(obj(c)), 'clearing the unit table clears the objects (allocator back to 61)')

# 4. objects added by a script (X022 0x0607006C: allocator + placement), X1BTL316
c = sf3x_state(0); scene(c, 'X1BTL316'); c.call(c.rl(0x06055060))
for i, a in CHARS.items(): c.wl(TABLE + 4 * i, a)
c.write_bytes(0x06070000, open(D + 'X022.BIN', 'rb').read())
c.call(0x0607006C, 0x0606322C)
check([k for k, v in enumerate(obj(c)) if v] == [0, 1] and main61(c) == list(CHARS.values()),
      'X1BTL316 adds its 2 objects at 61, 62 in the object table; characters kept')

# 5. cutscene actors (0x0605B87C: clears, places the leader and actors from 61)
c = sf3x_state(0); scene(c, 'X1BTL304')
c.write_bytes(0x06070000, open(D + 'X022.BIN', 'rb').read())
lst = 0x060FE800; c.write_bytes(lst, open(D + 'X1BTL304.BIN', 'rb').read()[0x638D8 - 0x5E000:0x638D8 - 0x5E000 + 24 * 2] + b'\xff\xff')
c.call(0x06054524, lst)
check(sum(1 for v in obj(c) if v) == 2 and not any(main61(c)), 'cutscene placement: actors in the object table (from 61)')
check(c.call(T if False else trampoline(c, 0x06067F00, 0x0605450C), 61) == obj(c)[0], 'script lookup(61) in a cutscene: actor 61')

# 6. character loops in widened scene functions get characters: X1BTL303's side-4 loop (0x06061288..)
c = sf3x_state(0); place_battle(c, 'X1BTL303')
check(obj(c)[0] != 0, 'X1BTL303: object 61 placed')
Tl = trampoline(c, 0x06061300, 0x0605450C)          # inside the widened loop's function
check(c.call(Tl, 61) == CHARS[61], 'lookup(61) from X1BTL303\'s character loop: character 61')
Tn = trampoline(c, 0x06067F00, 0x0605450C)
check(c.call(Tn, 61) == obj(c)[0], 'lookup(61) from elsewhere in X1BTL303: object 61')

# 7. without the cartridge data: the original placement in the unit table
c = sf3x_state(0); c.wl(0x060367EC, 0)
scene(c, 'X1BTL304'); c.call(c.rl(0x06055060)); c.call(0x06055114)
check([i for i in range(61, 91) if c.rl(TABLE + 4 * i)] == list(range(61, 68)), 'without the cartridge: objects in the unit table at 61..67, as the original')
print('objects fails:', fails)
