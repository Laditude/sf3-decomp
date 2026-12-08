"""The accessor check of OPT_EXTENDED_SPELLS (docs/EXTENDED_SPELLS.md section 9, phase 2; xs3, 6 Dec 2026): registry_spells.h and
X002's x002_spell_row.

    python -I tools/decomp/ext_spells_probe.py [--x002-on DIR] [--x002-off DIR] [--out DIR]

1. Probe functions compiled with the decomp's own flags (hybrid.py), once with the switch off and once on. Switch off: SPELL_ROW,
   SPELL_BEH, SPELL_ANIM, SPELL_ANIM_LV, SPELL_NAME_MSG, SPELL_DESC_MSG, SPELL_SPLIT, SPELL_AFTER and SPELL_EXTRA compile to the
   instructions of the original expressions (`0x0602F16C + 20 * id`, the id, bank_spell_msg, 0x35C + id, 0), so a file using them is
   byte-identical.
2. Switch on, in tools/sh2emu.py with the 4 MB cartridge (0x02400000; the interpreter folds the cache-through mirror 0x22400000 onto
   it) and its ID byte (0x24FFFFFF): a block PLANTED at 0x22420000 (SYNTHETIC: our own test values, nothing of the game's: magic
   'SPL1', N = 6 rows for ids 74-79, an id 77 row and extra row with known bytes) reads back through every accessor; the game's ids
   (0-73) answer as before; ids past N, past 127 and negative, a block without the magic and no cartridge (ID byte 0xFF: nothing of
   the cartridge is read) answer with spell 0's row and "behaves as 0, looks as 0, no flags".
3. The real X002: the disc's x002_spell_row (0x0602C3C0) against the packed switch-on module (build_modules.py --pack --opt
   EXTENDED_SPELLS --out DIR; since 8 Dec 2026 it answers ids 74-127 by a call of the cartridge code block's cart_spell_row_ext, so a REAL
   _CART.BIN built here with the switch on (cart_build.py, the spell block appended) is planted at the block's address): the same row address for every id 0-73 and 128-300, ids 74-127 (the planted block) the block's row; the
   switch-off packed module equals the disc's for every id (ids 74-127 too: the original's table read).
4. (phase 3) SPELL_ROWS_INSTALL on a planted code block (SYNTHETIC): the block after the code, found by the header word +12, is copied into
   the SPELL_ROWS range; nothing is written with no offset, no code magic, no cartridge, or an offset past the range. Also through the
   real block's cart_spell_rows_install entry (table entry 3), on the real _CART.BIN with the planted spell block appended.
Exits 1 on any difference."""
import os, re, sys, tempfile, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(ROOT, 'tools'))
sys.path.insert(0, os.path.join(ROOT, 'tools', 'data'))
import hybrid
from sh2emu import SH2
from common import disc

INC = os.path.join(ROOT, 'decomp', 'include')
BLOCK = 0x22420000
MAGIC = 0x53504C31
ROWS0 = 0x0602F16C
SPELL_ROW_ADDR = 0x0602C3C0
X002_BASE = 0x0602A000
CODE = 0x22424000                                   # CART_CODE_ADDR
ENTRY_INSTALL = 3                                   # cart_map.h CART_FUNCS position of cart_spell_rows_install (2: cart_spell_row_ext)

PROBE = r'''
#include "sf3.h"
#include "registry_spells.h"
u8 *p_row(s32 id)                    { return SPELL_ROW(id); }
u8 *p_row_ref(s32 id)                { return (u8 *)(0x0602F16C + id * 20); }
const u8 *p_extra(s32 id)            { return SPELL_EXTRA(id); }
const u8 *p_extra_ref(s32 id)        { return 0; }
s32 p_beh(s32 id)                    { return SPELL_BEH(id); }
s32 p_beh_ref(s32 id)                { return id; }
s32 p_anim(s32 id)                   { return SPELL_ANIM(id); }
s32 p_anim_ref(s32 id)               { return id; }
s32 p_animlv(s32 id, s32 lv)         { return SPELL_ANIM_LV(id, lv); }
s32 p_animlv_ref(s32 id, s32 lv)     { return lv; }
s32 p_split(s32 id)                  { return SPELL_SPLIT(id); }
s32 p_after(s32 id)                  { return SPELL_AFTER(id); }
s32 p_zero_ref(s32 id)               { return 0; }
s32 p_name(s32 id)                   { return SPELL_NAME_MSG(id); }
s32 p_name_ref(s32 id)               { return bank_spell_msg(id); }
s32 p_desc(s32 id)                   { return SPELL_DESC_MSG(id); }
s32 p_desc_ref(s32 id)               { return 0x35C + id; }
s32 p_is_ext(s32 id)                 { return SPELL_IS_EXT(id); }
s32 p_x(s32 id, s32 f)               { return spell_x(id, f); }
s32 p_spx_beh(s32 id)                { return SPX_BEH(id); }
s32 p_spx_anim(s32 id)               { return SPX_ANIM(id); }
s32 p_spx_animlv(s32 id, s32 lv)     { return SPX_ANIM_LV(id, lv); }
s32 p_spx_split(s32 id)              { return SPX_SPLIT(id); }
s32 p_spx_after(s32 id, s32 lv)      { return SPX_AFTER(id, lv); }
s32 p_zero2_ref(s32 id, s32 lv)      { return 0; }
void p_install(void)                 { SPELL_ROWS_INSTALL(); }
s32 p_icon(const u32 *g)             { return (s32)SPELL_ICON_TAB(g); }
s32 p_icon_ref(const u32 *g)         { return (s32)g; }
s32 p_icon_blk(const u32 *g)         { return (s32)spell_icon_table(g); }
s32 p_menu_name(s32 id)              { return SPELL_MENU_NAME_MSG(id); }
s32 p_menu_name_ref(s32 id)          { return id + 0x4D2; }
'''
PAIRS = (('p_row', 'p_row_ref'), ('p_extra', 'p_extra_ref'), ('p_beh', 'p_beh_ref'), ('p_anim', 'p_anim_ref'),
         ('p_animlv', 'p_animlv_ref'), ('p_split', 'p_zero_ref'), ('p_after', 'p_zero_ref'), ('p_name', 'p_name_ref'),
         ('p_desc', 'p_desc_ref'), ('p_spx_beh', 'p_beh_ref'), ('p_spx_anim', 'p_anim_ref'), ('p_spx_animlv', 'p_animlv_ref'),
         ('p_spx_split', 'p_zero_ref'), ('p_spx_after', 'p_zero2_ref'), ('p_icon', 'p_icon_ref'), ('p_menu_name', 'p_menu_name_ref'))


def build(opt, work):
    src, obj = os.path.join(work, f'probe{opt}.c'), os.path.join(work, f'probe{opt}.o')
    open(src, 'w', newline='\n').write(PROBE)
    hybrid.run([hybrid.tool('gcc'), *hybrid.CFLAGS, f'-DOPT_EXTENDED_SPELLS={opt}', '-I', INC, '-c', src, '-o', obj])
    return obj


def functions(obj):
    out = hybrid.run([hybrid.tool('objdump'), '-d', obj])
    fn, cur = {}, None
    for ln in out.splitlines():
        m = re.match(r'^[0-9a-f]+ <_?(\w+)>:', ln)
        if m: cur = fn.setdefault(m.group(1), []); continue
        m = re.match(r'^\s*[0-9a-f]+:\s+(?:[0-9a-f]{2} ){2}\s*(.*)$', ln)
        if m and cur is not None:
            ins = re.sub(r'\s+', ' ', m.group(1).split('!')[0].strip())
            cur.append(re.sub(r'\b[0-9a-f]+ <_?\w+(\+0x[0-9a-f]+)?>', lambda t: '<' + (t.group(1) or '+0') + '>', ins))
    return fn


def load(obj, work):
    binp = os.path.join(work, os.path.basename(obj) + '.bin')
    hybrid.run([hybrid.tool('objcopy'), '-O', 'binary', '-j', '.text', obj, binp])
    syms = {}
    for ln in hybrid.run([hybrid.tool('nm'), obj]).splitlines():
        p = ln.split()
        if len(p) == 3 and p[1] in 'Tt': syms[p[2].lstrip('_')] = int(p[0], 16)
    return open(binp, 'rb').read(), syms


# the planted block (SYNTHETIC): rows for 74-79 (N = 6); each row's bytes are a function of its id, id 77's are fixed values
def planted(n=6):
    b = bytearray(0x1000)
    b[0:4] = MAGIC.to_bytes(4, 'big'); b[6:8] = n.to_bytes(2, 'big')
    for i in range(54):
        rec = bytes((0xA0 + i + k * 3) & 0xFF for k in range(20))
        b[16 + 20 * i:36 + 20 * i] = rec
        # behaves as, animation spell, animation levels (0, 1, 2, 3), flags (split, after-hit status i % 8)
        # (phase 4) the per-level after-hit bytes: odd ids a status each level (1 + (i + level) % 6), even ids 0 (the flags' status serves)
        per = bytes([1 + (i + k) % 6 for k in range(4)]) if i & 1 else bytes(4)
        b[1096 + 8 * i:1104 + 8 * i] = bytes([(17 + i) & 0x7F, (5 + i) & 0x3F, 0b11100100, ((i % 8) << 1) | (i & 1)]) + per
    return bytes(b)


def machine(img, idbyte, block, base=0x06000000):
    cpu = SH2()
    cpu.map(base, 0x100000)
    cpu.map(0x02400000, 0x400000)
    idr = cpu.map(0x04FFF000, 0x1000)
    idr.b[0xFFF] = idbyte
    cpu.write_bytes(base, img)
    if block is not None: cpu.write_bytes(BLOCK, block)
    return cpu


def run_on(obj, work):
    img, syms = load(obj, work)
    bad, blk = [], planted()

    def mk(idbyte=0x5C, block=blk):
        cpu = machine(img, idbyte, block)
        return cpu, (lambda f, *a: cpu.call(0x06000000 + syms[f], *a, sp=0x060FFFF0) & 0xFFFFFFFF)

    def sgn(v): return v - (1 << 32) if v & 0x80000000 else v
    cpu, call = mk()
    reads = []
    for i in range(54):
        id_ = 74 + i
        rec = bytes((0xA0 + i + k * 3) & 0xFF for k in range(20))
        want_x = [(17 + i) & 0x7F, (5 + i) & 0x3F]
        if i >= 6:                       # past N = 6: spell 0's row, "behaves as 0 / looks as 0 / no flags"
            if call('p_row', id_) != ROWS0: bad.append(f'id {id_} past N: row {call("p_row", id_):#x}, wanted spell 0\'s')
            if (call('p_extra', id_), call('p_beh', id_), call('p_anim', id_), call('p_split', id_), call('p_after', id_)) != (0, 0, 0, 0, 0):
                bad.append(f'id {id_} past N: accessors not neutral')
            continue
        a = call('p_row', id_)
        if a != BLOCK + 16 + 20 * i or cpu.read_bytes(a, 20) != rec: bad.append(f'id {id_}: row at {a:#x}')
        x = call('p_extra', id_)
        if x != BLOCK + 1096 + 8 * i: bad.append(f'id {id_}: extra row at {x:#x}')
        if call('p_beh', id_) != want_x[0]: bad.append(f'id {id_}: beh {call("p_beh", id_)}')
        if call('p_anim', id_) != want_x[1]: bad.append(f'id {id_}: anim {call("p_anim", id_)}')
        for lv in range(4):
            if call('p_animlv', id_, lv) != lv: bad.append(f'id {id_}: anim level {lv} -> {call("p_animlv", id_, lv)}')
        if call('p_split', id_) != (i & 1): bad.append(f'id {id_}: split {call("p_split", id_)}')
        if call('p_after', id_) != (i % 8): bad.append(f'id {id_}: after {call("p_after", id_)}')
        # (phase 4) spell_x, X003's x003_spell_x body: every f code against the planted bytes
        per = [1 + (i + k) % 6 for k in range(4)] if i & 1 else [0] * 4
        want = [(17 + i) & 0x7F, (5 + i) & 0x3F, 0b11100100, ((i % 8) << 1) | (i & 1)] + per + [0, 1, 2, 3] + [p or (i % 8) for p in per]
        got = [call('p_x', id_, f) for f in range(16)]
        if got != want: bad.append(f'id {id_}: spell_x {got} wanted {want}')
    for i in (6, 20, 53):                                   # past N: no row, 0 for every f
        if any(call('p_x', 74 + i, f) for f in range(16)): bad.append(f'id {74 + i} past N: spell_x not 0')
    for i in (-1, 0, 5, 73, 128, 255, 300):                 # outside 74-127: the id as its behaviour and look, the level as it is, no flags
        iw = i & 0xFFFFFFFF
        want = [i, i] + [0] * 6 + [0, 1, 2, 3] + [0] * 4
        got = [sgn(call('p_x', iw, f)) for f in range(16)]
        if got != want: bad.append(f'id {i}: spell_x {got} wanted {want}')
    # id 77 explicitly (the brief's planted row): the 20 bytes read back through the accessor
    r77 = call('p_row', 77)
    if cpu.read_bytes(r77, 20) != bytes((0xA0 + 3 + k * 3) & 0xFF for k in range(20)): bad.append('id 77 row bytes')
    # the game's ids: the original expressions
    for i in range(74):
        if call('p_row', i) != ROWS0 + 20 * i or call('p_beh', i) != i or call('p_anim', i) != i or call('p_extra', i) != 0 \
                or call('p_split', i) or call('p_after', i) or call('p_animlv', i, i & 3) != (i & 3):
            bad.append(f'game id {i}: not the original answer'); break
    for i in (0, 1, 73, 74, 77, 79, 80, 127):
        for f, want in (('p_name', 0x4D2 + i if i < 74 else 0x2D1 + i - 74), ('p_desc', 0x35C + i if i < 74 else 0x307 + i - 74)):
            if sgn(call(f, i)) != want: bad.append(f'{f}({i}) = {call(f, i):#x}, wanted {want:#x}')
    for i in (74, 77, 127):
        if call('p_is_ext', i) != 1: bad.append(f'SPELL_IS_EXT({i})')
    for i in (73, 128, 255, -1):
        if call('p_is_ext', i & 0xFFFFFFFF) != 0: bad.append(f'SPELL_IS_EXT({i})')
    for i in (128, 200, 255, 0xFFFFFFFF):          # past 127 and negative: spell 0's row, neutral
        if call('p_row', i) != ROWS0 or call('p_beh', i) != 0 or call('p_extra', i) != 0:
            bad.append(f'id {sgn(i)}: not neutral ({call("p_row", i):#x})')
    # a block without the magic, and no cartridge: spell 0's row, nothing read from the cartridge past the ID byte
    nomagic = bytearray(blk); nomagic[0] ^= 0xFF
    for tag, idb, b in (('no magic', 0x5C, bytes(nomagic)), ('1 MB cartridge (0x5A)', 0x5A, blk), ('no cartridge', 0xFF, blk)):
        cpu, call = mk(idb, b)
        reads = []
        cpu.read_hook = lambda ad, n, v: reads.append(ad) if 0x02400000 <= ad < 0x02800000 else None
        for i in (74, 77, 127):
            if call('p_row', i) != ROWS0 or call('p_beh', i) != 0 or call('p_extra', i) != 0 or call('p_split', i) != 0                     or any(call('p_x', i, f) for f in range(16)):
                bad.append(f'{tag}: id {i} not neutral')
        if idb != 0x5C and reads: bad.append(f'{tag}: {len(reads)} reads of the cartridge')
        if idb != 0x5C and call('p_row', 5) != ROWS0 + 100: bad.append(f'{tag}: game id 5')
    # phase 5: the menu icon table: the block's (flag 1 at +4, 128 entries at +1536) when the cartridge, the magic and the flag are there, else the game's
    g = 0x0606B980
    withicons = bytearray(blk); withicons[4:6] = (1).to_bytes(2, 'big')
    flag2 = bytearray(blk); flag2[4:6] = (2).to_bytes(2, 'big')
    nomagic2 = bytearray(withicons); nomagic2[0] ^= 0xFF
    for tag, idb, b, want in (('flag 1', 0x5C, bytes(withicons), BLOCK + 1536), ('flag 0', 0x5C, blk, g), ('flag 2', 0x5C, bytes(flag2), g),
                              ('no magic', 0x5C, bytes(nomagic2), g), ('1 MB cartridge', 0x5A, bytes(withicons), g), ('no cartridge', 0xFF, bytes(withicons), g)):
        cpu, call = mk(idb, b)
        reads = []
        cpu.read_hook = lambda ad, n, v: reads.append(ad) if 0x02400000 <= ad < 0x02800000 else None
        if call('p_icon_blk', g) != want: bad.append(f'icon table ({tag}): {call("p_icon_blk", g):#x}, wanted {want:#x}')
        if idb != 0x5C and reads: bad.append(f'icon table ({tag}): {len(reads)} reads of the cartridge')
    for i in (0, 74, 77, 127):
        if sgn(call('p_menu_name', i)) != (0x4D2 + i if i < 74 else 0x2D1 + i - 74): bad.append(f'SPELL_MENU_NAME_MSG({i})')
    # phase 3: SPELL_ROWS_INSTALL copies the block that rides after the code block (cart_map.h header word +12) into the SPELL_ROWS range
    code, tail = 0x22424000, bytes((0x30 + k * 7) & 0xFF for k in range(2048))
    def codeblock(off, magic=0x43525443):
        c = bytearray(0x4000); c[0:4] = magic.to_bytes(4, 'big'); c[12:16] = off.to_bytes(4, 'big')
        c[off:off + 2048] = tail
        return bytes(c)
    for tag, idb, c, ok in (('installed', 0x5C, codeblock(0x2000), True), ('no offset', 0x5C, codeblock(0), False),
                            ('no code magic', 0x5C, codeblock(0x2000, 0x12345678), False), ('no cartridge', 0xFF, codeblock(0x2000), False),
                            ('offset past the range', 0x5C, codeblock(0x1C000), False)):
        cpu = machine(img, idb, bytes(0x1000))
        cpu.write_bytes(code, c)
        cpu.call(0x06000000 + syms['p_install'], sp=0x060FFFF0)
        got = cpu.read_bytes(BLOCK, 2048) if idb == 0x5C else None
        if ok and got != tail: bad.append(f'install ({tag}): the block was not copied')
        if not ok and got is not None and got != bytes(2048): bad.append(f'install ({tag}): wrote the block')
    return bad


def run_cart_install(cart, obj, work):
    """the real block's install entry on a planted block with the spell rows appended; nothing without a cartridge or the code magic"""
    img, syms = load(obj, work)
    bad, want = [], planted()[:2048]
    for tag, idb, magic_ok, ok in (('installed', 0x5C, True, True), ('no code magic', 0x5C, False, False), ('no cartridge', 0xFF, True, False)):
        cpu = machine(img, idb, bytes(0x1000))
        c = bytearray(cart)
        if not magic_ok: c[0] ^= 0xFF
        cpu.write_bytes(CODE, bytes(c))
        a = int.from_bytes(c[64 + 4 * ENTRY_INSTALL:68 + 4 * ENTRY_INSTALL], 'big')
        cpu.call(a, sp=0x060FFFF0)
        got = cpu.read_bytes(BLOCK, 2048) if idb == 0x5C else None
        if ok and got != want: bad.append(f'cart_spell_rows_install ({tag}): the block was not copied')
        if not ok and got is not None and got != bytes(2048): bad.append(f'cart_spell_rows_install ({tag}): wrote the block')
    return bad


def real_cart(work):
    """the real code block with the Extended Spells on (cart_build.py in its own process: hybrid reads the flags at import), the planted
    spell block (one sector) appended -> its bytes"""
    import subprocess
    rows = os.path.join(work, 'rows.bin'); open(rows, 'wb').write(planted()[:2048])
    out = os.path.join(work, 'cart')
    code = f'import sys; sys.path.insert(0, {HERE!r}); import cart_build; cart_build.build({out!r}, spells={rows!r})'
    env = dict(os.environ, HYBRID_EXTRA_CFLAGS='-DOPT_EXTENDED_SPELLS=1')
    r = subprocess.run([sys.executable, '-I', '-c', code], env=env, capture_output=True, text=True)
    if r.returncode: sys.exit('cart_build failed:\n' + r.stdout + r.stderr)
    return open(os.path.join(out, '_CART.BIN'), 'rb').read()


def run_x002(dir_on, dir_off, cart):
    bad, out = [], []
    orig = disc('S3').read('X002.BIN')
    blk = planted()
    mods = {'disc': orig, 'on': open(os.path.join(dir_on, 'X002.BIN'), 'rb').read(), 'off': open(os.path.join(dir_off, 'X002.BIN'), 'rb').read()}
    cpus = {k: machine(v, 0x5C, blk, X002_BASE) for k, v in mods.items()}
    cpus['on'].write_bytes(CODE, cart)                              # (the block x002_main loads: x002_spell_row calls its cart_spell_row_ext)
    # the module image is the whole X002 file at its base: 0x0602A000; machine() maps 0x06000000 + 1 MB
    for k, cpu in cpus.items():
        cpu.write_bytes(X002_BASE, mods[k])
        for d in (dir_on, dir_off) if k in ('on', 'off') else ():     # (phase 4) a build with an overflow area (X002 no longer packs): its code over the cartridge
            p = os.path.join(d, 'X002.BIN.ovl')
            if d == (dir_on if k == 'on' else dir_off) and os.path.exists(p):
                o = open(p, 'rb').read(); assert o[:4] == b'OVL1'
                cpu.write_bytes(int.from_bytes(o[4:8], 'big'), o[8:])

    def row(k, i): return cpus[k].call(SPELL_ROW_ADDR, i & 0xFFFF, sp=0x060FFFF0) & 0xFFFFFFFF
    n = 0
    for i in list(range(0, 74)) + list(range(128, 301)) + [0xFFFF]:
        n += 1
        if row('on', i) != row('disc', i) or row('off', i) != row('disc', i):
            bad.append(f'x002_spell_row({i}): disc {row("disc", i):#x}, off {row("off", i):#x}, on {row("on", i):#x}')
    out.append(f'ids 0-73 and 128-300 (and 0xFFFF): {n} ids, the same row address from the disc\'s X002, the switch-off and the switch-on modules')
    for i in range(74, 128):
        if row('off', i) != row('disc', i): bad.append(f'switch off: x002_spell_row({i}) differs from the disc\'s')
        j = i - 74
        want = BLOCK + 16 + 20 * j if j < 6 else ROWS0
        if row('on', i) != want: bad.append(f'switch on: x002_spell_row({i}) = {row("on", i):#x}, wanted {want:#x}')
    r = row('on', 77)
    if cpus['on'].read_bytes(r, 20) != bytes((0xA0 + 3 + k * 3) & 0xFF for k in range(20)): bad.append('switch on: id 77 row bytes')
    out.append(f'ids 74-127: the switch-off module reads the original table; the switch-on module answers the planted block (id 77 at {r:#x}, '
               f'20 bytes equal), spell 0\'s row past N')
    cpu = machine(mods['on'], 0xFF, blk, X002_BASE); cpu.write_bytes(X002_BASE, mods['on']); cpu.write_bytes(CODE, cart)
    po = os.path.join(dir_on, 'X002.BIN.ovl')
    if os.path.exists(po):
        o = open(po, 'rb').read(); cpu.write_bytes(int.from_bytes(o[4:8], 'big'), o[8:])
    if cpu.call(SPELL_ROW_ADDR, 77, sp=0x060FFFF0) & 0xFFFFFFFF != ROWS0: bad.append('switch on, no cartridge: id 77 not spell 0\'s row')
    out.append('no cartridge (ID byte 0xFF): id 77 answers spell 0\'s row')
    return bad, out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--x002-on', default='D:/SF3Sync/tmp/xs3/on')
    ap.add_argument('--x002-off', default='D:/SF3Sync/tmp/xs3/off')
    a = ap.parse_args()
    bad = []
    with tempfile.TemporaryDirectory(dir=os.environ.get('TMP')) as work:
        off, on = build(0, work), build(1, work)
        f0, f1 = functions(off), functions(on)
        for x, y in PAIRS:
            if f0[x] != f0[y]: bad.append(f'switch off: {x} differs from {y}:\n  {f0[x]}\n  {f0[y]}')
        print('switch off: the accessors compile to the original expressions\' instructions:', 'yes' if not bad else 'NO')
        calls = [n for n, ins in f1.items() if n not in ('p_install', 'p_icon') and not n.startswith('p_spx_') and any(i.startswith(('jsr', 'bsr')) for i in ins)]   # (p_install: the literal pool after its rts reads as a bsr; the loop is a dt / bf.s)
        if calls: bad.append(f'switch on: a call (libgcc is not linked) in {calls}')
        b1 = run_on(on, work)
        print('switch on, planted block (SYNTHETIC), every accessor:', 'all as expected' if not b1 else f'{len(b1)} wrong')
        bad += b1
        cart = real_cart(work)
        b3 = run_cart_install(cart, on, work)
        print('the real code block (SYNTHETIC rows): cart_spell_rows_install:', 'as expected' if not b3 else f'{len(b3)} wrong')
        bad += b3
    b2, out = run_x002(a.x002_on, a.x002_off, cart)
    for o in out: print('x002_spell_row:', o)
    bad += b2
    print('RESULT: ' + ('PASS' if not bad else f'FAIL, {len(bad)} wrong'))
    for b in bad: print(' ', b)
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
