"""POISON_ELEMENT (6 Dec 2026, branch poison-element) in Beetle, from one of the owner's real saves: the status page's eighth resistance
(the Poison icon checked in VDP1's command list and VRAM) and the Poison spells cast in a battle, on an image with the switch and on one
without it (the same save, the same request), so the damage can be set side by side.

    python -I emu/poison_element_play.py IMAGE.cue OUT --bram SAVES.bin --file NAME [--row N] [--status] [--branch] [--frames N]
                                         [--cart 4mb|none] [--casts N] [--fill on|off] [--bestiary ROW]

The boot is emu/blacksmith_play.py's (the file the only one in the internal backup RAM: the title, S3's Gabriel's room, Load, the file),
the field settled; the random seed set to SEED_FIX (both images reach the field in different frame counts); OUT/loaded.state.
--status: the field menu (talk where nothing is in front), Member, the first member, the status pages one RIGHT at a time; on each page
the state is read through sh2emu (emu/beetle.py load): the text bank's icon block (*0x0020000C, text_icons.h: 'ELIC', +4 count, +5 LUT
rows, +7 the ninth icon's row) gives each icon's 128 bytes and LUT row; a page passes when VDP1's command list (walked from VRAM 0) draws
a sprite whose texture (CMDSRCA x 8) holds the Poison icon (code 0x108) with the block's row as its look-up table (CMDCOLR x 8), the
other icons drawn are named, and the row's colours are read from colour RAM. OUT/status_*.png.
--row N: that S3 scene row asked for from the field (a SYNTHETIC entry, labelled: the force is the owner's, the battle not where the save
stands; 26 X1BTL323 two Earth Dragons, 36 X1BTL333 three, 25 X1BTL322 one, 16 X1BTL313 a Kudan), played AI against AI (every force unit
given the AI flag +0x96, lockstep's auto input), the seed left to run. Every Poison spell cast (Charm 0x0F, Antidote 0x14, Acid Breath
0x24, Demon King 0x3F) is logged: caster, level, its element row (+0x50) and that row's bonus for the spell's element and for 6 / 7
(0x06086A40 + 8 row + k, X013's table), the spell's element byte in RAM (0x0602F16C + 20 id + 2), each hit X013 resolves (ACT_TARGET
0x06087E98, ACT_AMOUNT 0x06087E78) and each target's eight resistances (+0x8D..+0x94) and HP before and after.
--branch (SYNTHETIC, labelled): at the first Poison damage spell's decision (the action record 0x0605DC00 holds it, X013 has not run) the
state is kept and the turn played twice from it: as it is, and with every target's Poison resistance (+0x94) set to 50; the hits'
amounts side by side (the same state: the same seed; the rolls are 15 % of a different power, so the halving is within them).
The run ends after --casts Poison casts, when the battle is over, at a fault or after --frames. OUT/report.txt.
--fill on|off: the load's Poison fill (x002_load, POISON_ELEMENT; the owner's SPL9), right after the save is loaded: each of the 60
character records' base Ice, Wind and Dark (+0x1E, +0x20, +0x22) give the formula's value (tools/data/poison_res.py); with the switch
('on') base Poison +0x23 must equal it for every character, and the current +0x94 must be +0x23 (x002_recompute: only a Poison item modifier or status +0x9B add to it, not Dark's equipment); without it ('off') +0x23 is the save's own, 0 for every character (a save made before the mod).
--bestiary ROW (an image with HQ_BESTIARY; 7 Dec 2026, the owner's round 95, 2A): the HQ scene row asked for from the field (SYNTHETIC,
labelled; S3 53 X1DST_J), the leader placed behind the bookcase facing it and C pressed (emu/bestiary_test.py's way in): the main
screen's resistance row (the Poison icon in VDP1, as --status checks it; OUT/bestiary_main.png) and the first entry's record, MAGIC tab
(the element row's eighth word "Psn"; OUT/bestiary_record_magic.png)."""
import os, sys, struct, argparse, hashlib
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'tools'))

CUR_UNIT, ACTION = 0x0605DC88, 0x0605DC00
CHARS, MONS = 0x06033BE0, 0x0602BAA0
ACT_AMOUNT, ACT_ATTACKER, ACT_SPELL, ACT_TARGET = 0x06087E78, 0x06087E84, 0x06087E8A, 0x06087E98
SPELLS, BONUS = 0x0602F16C, 0x06086A40
POISON = {0x0F: 'Charm', 0x14: 'Antidote', 0x24: 'Acid Breath', 0x3F: 'Demon King'}
DAMAGE = (0x24, 0x3F)
WATCH = (0x68, 0x6F, 0x83)                              # the S3 monsters whose spells hold Acid Breath: Queen Worm, Kudan, Earth Dragon
ELEM = ('Earth', 'Fire', 'Ice', 'Spark', 'Wind', 'Light', 'Dark', 'Poison')
ICON_NAMES = ('Fire', 'Ice', 'Spark', 'Wind', 'Light', 'Dark', 'Curse', 'Earth', 'Poison')
SEED_FIX = b'\x12\x34\x56\x78'
CARTS = {'none': 'None', '4mb': 'Extended RAM (4MB)'}


def rec(u):
    return CHARS + 0xB0 * u if u < 0x80 else MONS + 0xB0 * u


def s8(v): return v - 256 if v > 127 else v


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('image'); ap.add_argument('out')
    ap.add_argument('--bram', required=True); ap.add_argument('--file', required=True)
    ap.add_argument('--row', type=int); ap.add_argument('--status', action='store_true'); ap.add_argument('--branch', action='store_true')
    ap.add_argument('--frames', type=int, default=40000); ap.add_argument('--casts', type=int, default=3)
    ap.add_argument('--cart', default='4mb', choices=sorted(CARTS))
    ap.add_argument('--fill', choices=('on', 'off'), help="the load's Poison fill expected (switch on) or not (off)")
    ap.add_argument('--bestiary', type=int, help='an HQ scene row with the bookcase (S3: 53 X1DST_J): the Bestiary opened there (HQ_BESTIARY)')
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    import libretro_host
    _H = libretro_host.Host

    class CartHost(_H):                                 # config_page_play's Run makes the host without a cartridge: this one has --cart's
        def __init__(self, *x, **k):
            k['options'] = dict(k.get('options') or {}, beetle_saturn_cart=CARTS[a.cart]); super().__init__(*x, **k)
    libretro_host.Host = CartHost
    import blacksmith_play as B
    import lockstep as L
    frames, a.frames = a.frames, 30000                 # the boot's limit
    a.hq = None; a.stand_ins = None; a.join = ''; a.level = ''
    R = B.BS(a)
    R.say(f'image {a.image}; cartridge {CARTS[a.cart]}')
    if not R.boot(): R.fails += 1; return done(R, a)
    R.settle(6000)
    h = R.h
    h.write(L.RNG_SEED, SEED_FIX)
    blob = h.state_bytes()
    open(os.path.join(a.out, 'loaded.state'), 'wb').write(blob)
    R.shot('loaded')
    R.say(f'the field: scene {R.p.where()}; random seed set to {SEED_FIX.hex()}')
    if a.fill:
        savefill(R, a)
    if a.status:
        status(R, a)
        h.load_state(blob); R.run(5)
    if a.bestiary is not None:
        bestiary(R, a)
        h.load_state(blob); R.run(5)
    if a.row is not None:
        battle(R, a, frames)
    return done(R, a)


def done(R, a):
    open(os.path.join(a.out, 'report.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(R.lines) + '\n')
    R.h.close()
    return 1 if R.fails else 0


# ---- the load's Poison fill ------------------------------------------------------------------------------------------
def savefill(R, a):
    sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'tools', 'data'))
    import poison_res
    h = R.h
    R.say(f"--- the load's Poison fill (switch {a.fill}): the 60 character records after the save {a.file} loaded")
    bad, nz, rows = 0, 0, []
    for c in range(60):
        r = h.read(CHARS + 0xB0 * c, 0xB0)
        ice, wind, dark, base = s8(r[0x1E]), s8(r[0x20]), s8(r[0x22]), s8(r[0x23])
        v = poison_res.value(dark, wind, ice)
        cur, cur_dark = s8(r[0x94]), s8(r[0x93])
        nz += v != 0
        want = v if a.fill == 'on' else 0
        # on: the recompute carries Dark's modifier to Poison (cur - base == cur_dark - dark); off: the save's own bytes, which predate the
        # mod: base 0 and current 0 (a Dark modifier from equipment does not reach +0x94 there: mrg8 8 Dec, character 0's +20 Dark)
        # 9 Dec (psnfix): not Dark's modifier. x002_recompute adds an item's modifier of the SAME stat (kind 16 for Poison, +0x94) and the
        # status +0x9B (+30); an item's Dark modifier (kind 15) goes to +0x93 only (characters 0, 3, 10 ... wear Dark gear). So +0x94 = base
        # (+30 under +0x9B, clamped), as the code writes it
        exp_cur = max(-100, min(100, base + (30 if r[0x9B] else 0)))
        ok = (base == want and cur == exp_cur) if a.fill == 'on' else (base == 0 and cur == 0)
        bad += not ok
        if v or not ok: rows.append(f'  character {c:2d}: base Ice {ice}, Wind {wind}, Dark {dark} -> formula {v}; base Poison +0x23 {base}, '
                                    f'current +0x94 {cur} (Dark +0x22 {dark} / +0x93 {cur_dark}){"" if ok else "  WRONG"}')
    for ln in rows[:24]: R.say(ln)
    if len(rows) > 24: R.say(f'  ... {len(rows) - 24} more')
    R.check(not bad, f'fill {a.fill}: {60 - bad} of 60 characters as expected ({nz} with a non-zero formula value; '
            + ('base Poison = the average of Dark, Wind and Ice, current +0x94 = base (no Poison equipment or status)' if a.fill == 'on'
               else "base Poison 0, the save's own") + ')')


# ---- the status page ------------------------------------------------------------------------------------------------
def vdp1(R, tag):
    """the state through sh2emu: {icon index: [(command address, LUT ok)]}, the block's facts, the Poison row's colours"""
    from beetle import load
    f = os.path.join(R.a.out, f'{tag}.state')
    open(f, 'wb').write(R.h.state_bytes())
    c = load(f); c = c[0] if isinstance(c, tuple) else c
    rb = lambda x, n: bytes(c.read_bytes(x, n))
    w16 = lambda b, o: struct.unpack_from('>H', b, o)[0]
    blk = struct.unpack('>I', rb(0x0020000C, 4))[0]
    hd = rb(blk, 16)
    if hd[:4] != b'ELIC': return None, f'no icon block at {blk:#x} ({hd[:4]!r})', None
    count, rows, extra, ninth = hd[4], hd[5], hd[6], hd[7]
    row_of = lambda k: hd[8 + k] if k < 8 else ninth
    luts = rb(blk + 16, rows * 32)
    icons = {k: rb(blk + 16 + rows * 32 + 128 * k, 128) for k in range(count) if row_of(k) < rows}
    vram = rb(0x05C00000, 0x80000)
    found, a_, seen, ret = {}, 0, set(), None
    while a_ not in seen and len(seen) < 8000 and a_ + 32 <= len(vram):
        seen.add(a_)
        ctrl = w16(vram, a_)
        if ctrl & 0x8000: break
        jp, kind = (ctrl >> 12) & 7, ctrl & 15
        if not jp & 4 and kind <= 2:
            tex, lut = w16(vram, a_ + 8) * 8, w16(vram, a_ + 6) * 8
            for k, ic in icons.items():
                if vram[tex:tex + 128] == ic:
                    found.setdefault(k, []).append((a_, vram[lut:lut + 32] == luts[row_of(k) * 32:row_of(k) * 32 + 32]))
        link, j = w16(vram, a_ + 2) * 8, jp & 3          # jump next, assign, call, return (the skip forms the same)
        if j == 0: a_ += 32
        elif j == 1: a_ = link
        elif j == 2: ret, a_ = a_ + 32, link
        else: a_, ret = (ret if ret is not None else a_ + 32), None
    cram = rb(0x05F00000, 0x1000)
    cols = []
    if 8 in icons:
        r = ninth
        for i in range(16):
            v = w16(luts, r * 32 + 2 * i)
            if v:
                idx = v & 0x7FF
                x = w16(cram, idx * 2)
                cols.append((idx, ((x & 31) << 3, ((x >> 5) & 31) << 3, ((x >> 10) & 31) << 3)))
    facts = f'icon block at {blk:#x}: {count} icons, {rows} LUT rows, {extra} added colours, the ninth (Poison) icon\'s row {ninth}'
    return found, facts, cols


def status(R, a):
    h = R.h
    import npc_visit as NV
    R.buttons_known()
    R.say('--- status page')
    for turn in ('DOWN', 'LEFT', 'UP', 'RIGHT'):
        R.pump(lambda: NV.is_idle(h), 900, 'idle')
        R.tap(turn, 20); R.run(20)
        R.tap(R.talk, 40); R.run(40)
        if not NV.text_state(h) and not NV.is_idle(h): break         # a menu, not a talk
        R.say(f'  facing {turn}: a talk or nothing; cancel and turn')
        for _ in range(6): R.tap(R.back, 20)
    R.shot('status_field_menu')
    R.tap('DOWN', 20); R.shot('status_field_menu_member')             # the field menu's lower icon: Member (as blacksmith_play's status case)
    R.tap(R.talk, 60); R.run(90); R.shot('status_member_list')
    R.tap(R.talk, 60); R.run(90)
    best = None
    for k in range(5):
        found, facts, cols = vdp1(R, f'status_page_{k}')
        R.shot(f'status_page_{k}')
        if found is None: R.say(f'  page {k}: {facts}'); break
        names = [ICON_NAMES[i] for i in sorted(found)]
        R.say(f'  page {k}: icons drawn by VDP1: {names or "none"}')
        if 8 in found:
            best = (k, found, facts, cols)
            break
        R.tap('RIGHT', 40); R.run(30)
    if not best:
        R.check(False, 'status: no page drew the Poison icon'); return
    k, found, facts, cols = best
    R.say(f'  {facts}')
    R.check(all(ok for _, ok in found[8]), f'status: page {k} draws the Poison icon (code 0x108) at VDP1 command(s) '
            f'{[hex(x) for x, _ in found[8]]} with the block\'s LUT row; the page\'s icons {[ICON_NAMES[i] for i in sorted(found)]}')
    R.say(f'  the Poison icon\'s colours (CRAM index: RGB): {cols}')
    want = {i for i in (0, 1, 2, 3, 4, 5)}
    R.check(want <= set(found), f'status: the seven element icons beside it (Earth only with the owner\'s tile): {sorted(set(found) & want)}')
    open(os.path.join(a.out, 'status.state'), 'wb').write(h.state_bytes())


# ---- the Bestiary (HQ_BESTIARY) -----------------------------------------------------------------------------------------
def bestiary(R, a):
    """the HQ scene row a.bestiary asked for from the field (SYNTHETIC, labelled), the leader placed behind the bookcase facing it
    and C pressed (emu/bestiary_test.py's way in); the main screen (its resistance row: the Poison icon in VDP1, as the status
    page's check) and the first entry's record, MAGIC tab (its element row: "Psn" eighth)"""
    h = R.h
    R.buttons_known()
    st0 = h.state_bytes()
    found = None
    import npc_visit as NV
    # (9 Dec, round 2: no row opened it with the back at z 975; so each row also tries the FRONT first (bookcase_play.py's proven placement: 944, 910,
    # facing 0: the records question, a talk text), to tell a broken talk path from the back's placement, then the back at several z)
    variants = [('front', 910, 0x0000), ('back', 975, 0x8000)]
    for row in dict.fromkeys([a.bestiary, 59]):
        for name, z, ang in variants:
            h.load_state(st0)
            at = R.request(row, 0)
            R.settle()                                  # (the field loop idle 30 frames, as bookcase_play.py: an arrival event holds the leader)
            gs = h.r32(0x0602A054)
            lead = h.r32(0x0605C5B0 + 4 * h.read(gs + 0x100, 1)[0])
            for _ in range(12):                         # (written every frame for 12: a walk or a camera follow that moves the leader back is held off)
                h.write(lead + 12, struct.pack('>i', 944 << 16))
                h.write(lead + 20, struct.pack('>i', z << 16))
                h.write(lead + 8, struct.pack('>H', ang))
                R.run(1)
            R.run(30)
            idle = NV.is_idle(h)
            ov0, tr = h.read(0x06078000, 8).hex(), []
            for f in range(160):                        # (what the tap sets: X008's regions [3] (the examine key), [6] (the event), [2] (the menu), the leader's angle, the overlay slot's head)
                rg = h.r32(0x0602A06C)
                cur = (h.r32(rg + 12), h.r32(rg + 24), h.r32(rg + 8), h.r16(lead + 8), h.read(0x06078000, 8).hex(), NV.is_idle(h), h.read(NV.FLAGS + (0x104 >> 3), 1)[0] >> (0x104 & 7) & 1)
                if not tr or cur != tr[-1][1]: tr.append((f, cur))
                R.run(1, (R.talk,) if f < 3 else ())
                if f in (20, 45, 90): R.shot(f'bestiary_{row}_{name}_f{f}')
            R.say(f'    trace after C (frame, [3], [6], [2], angle, slot head; first {ov0}): {[(f, c[0], c[1], c[2], hex(c[3]), c[4][:8], c[5], c[6]) for f, c in tr[:40]]} (idle, flag 0x104)')
            R.run(60)
            found, facts, cols = vdp1(R, 'bestiary_main')
            R.say(f'  SYNTHETIC row {row} (now {at}) {name} at (944, {z}) facing {ang:#x}: idle before C {idle}; leader ({h.r32(lead + 12) / 65536:.1f}, '
                  f'{h.r32(lead + 20) / 65536:.1f}) facing {h.r16(lead + 8):#x}; talk text {NV.text_state(h)}; region words {h.read(h.r32(0x0602A06C), 12).hex()}; '
                  f'icons by VDP1: {[ICON_NAMES[i] for i in sorted(found)] if found else "none"}')
            R.shot(f'bestiary_{row}_{name}_{z}_{ang:x}')
            if found: break
        if found: break
    found, facts, cols = vdp1(R, 'bestiary_main')
    R.shot('bestiary_main')
    if found is None:
        R.check(False, f'Bestiary: {facts}'); return
    R.say(f'  {facts}; icons drawn by VDP1: {[ICON_NAMES[i] for i in sorted(found)] or "none"}')
    R.check(8 in found and all(ok for _, ok in found[8]), f'Bestiary main screen: the Poison icon (code 0x108) drawn at VDP1 command(s) '
            f'{[hex(x) for x, _ in found.get(8, [])]} with the block\'s LUT row')
    h.hold('R', 4, 4)                                   # the record (A or C on the entry)
    R.run(200)
    h.hold('RIGHT', 4, 4)                               # the MAGIC tab
    R.run(120)
    R.shot('bestiary_record_magic')
    h.hold('LEFT', 4, 4)
    R.run(60)
    for _ in range(3):
        h.hold('B', 4, 4)
        R.run(60)


# ---- the battle ----------------------------------------------------------------------------------------------------------
def battle(R, a, frames):
    import lockstep, crash_handlers
    import banks_s1test as T
    h = R.h
    at = R.request(a.row, 0)
    R.say(f'--- battle: SYNTHETIC entry: scene row {a.row} asked for from the owner\'s field (now {at}); the force is the save\'s own')
    handlers = crash_handlers.fault_ranges(h.read)
    casts = []
    log = play(R, h, a, frames, T, lockstep, handlers, casts)
    R.say(log)
    if a.branch and casts:
        first = next((c for c in casts if c['spell'] in DAMAGE), None)
        if first:
            R.say(f'--- SYNTHETIC branch: the {POISON[first["spell"]]} cast of frame {first["frame"]}: the turn from its decision, as it is and '
                  f'with every target\'s Poison resistance (+0x94) set to 50 (the same state, the same seed)')
            res = {}
            for lab, plant in (('as it is', None), ('+0x94 = 50', 50)):
                h.load_state(first['state'])
                if plant is not None:
                    for t in first['targets']: h.write(rec(t) + 0x94, bytes([plant]))
                got = turn_hits(h, first['unit'], first['spell'], 4000, R)
                res[lab] = got
                if plant is None: r0 = {t: s8(h.read(rec(t) + 0x94, 1)[0]) for t in first['targets']}
                R.say(f'    {lab}: hits {[(hex(t), amt) for t, amt in got]}; targets\' +0x94 {[s8(h.read(rec(t) + 0x94, 1)[0]) for t in first["targets"]]}')
            x, y = dict(res['as it is']), dict(res['+0x94 = 50'])
            for t in x:
                if t in y: R.say(f'    target {t:#x}: {x[t]} -> {y[t]} ({y[t] / x[t]:.2f} of it)' if x[t] else f'    target {t:#x}: {x[t]} -> {y[t]}')
                if t in y and x[t] and t in r0:
                    # X013 (x013_spell5_fx / RESISTED): power v scaled to (100 - resistance) * v / 100, then the amount is p + a/100 - b/100 with
                    # a, b = random(p * 15) each: p +- up to 15 %. The second turn's random() arguments differ (p differs), so its rolls
                    # differ even from the same seed: the ratio is (100-50)/(100-r0) = 0.5/0.95 = 0.53 only on average; the band is wider.
                    # (a resistance from the weather option, restored friendships or a support of type 11 is not read here: 0 in this state)
                    def band(v, r):
                        p = (100 - max(-100, min(100, r))) * v // 100
                        d = (p * 15 - 1) // 100
                        return p - d, p + d
                    fits = [v for v in range(1, 600) if band(v, r0[t])[0] <= x[t] <= band(v, r0[t])[1] and band(v, 50)[0] <= y[t] <= band(v, 50)[1]]
                    ok = bool(fits)
                    lo, hi = (min(band(v, 50)[0] for v in fits), max(band(v, 50)[1] for v in fits)) if fits else (0, 0)
                    R.say(f'    X013: amount = (100 - resistance) * v / 100 +- 15 %: as it is (resistance {r0[t]}) {x[t]} and with 50 {y[t]} '
                          f'{"fit one base power v in " + str((min(fits), max(fits))) + f"; at 50 that power deals {lo}..{hi}" if ok else "fit no base power v"}; '
                          f'mean ratio {(100 - 50) / (100 - r0[t]):.2f}, widest band {0.5 * 0.85 / (0.95 * 1.15):.2f}..{0.5 * 1.15 / (0.95 * 0.85):.2f}')
                    R.check(ok, f'SYNTHETIC branch: Poison resistance 50 deals {y[t]} (as it is {x[t]} at {r0[t]}): inside the 15 % rolls of X013 formula for one base power')


def turn_hits(h, unit, spell, frames, R):
    """from a decision state: the turn played until the unit changes; X013's hits [(target, amount)] as it resolves them"""
    import lockstep
    hits, last = [], None
    for f in range(frames):
        h.buttons = lockstep.auto_buttons(h, f); h.run(1)
        if h.r16(ACT_SPELL) == spell and h.r32(ACT_ATTACKER) == unit:
            cur = (h.r32(ACT_TARGET), struct.unpack('>i', h.read(ACT_AMOUNT, 4))[0])
            if cur != last and cur[0] < 0x100:
                last = cur
                hits = [x for x in hits if x[0] != cur[0]] + [cur]
        if h.r32(CUR_UNIT) != unit and f > 30: break
    return hits


def play(R, h, a, frames, T, lockstep, handlers, casts):
    row = a.row
    cur, t0, entered, left, still, lastpic = h.r32(CUR_UNIT), None, None, None, 0, None
    cur0, stop = cur, f'--frames {frames} reached'

    def snap(u):
        b = h.read(rec(u), 0xB0)
        return dict(mid=b[0x78], side=b[0x97], hp=struct.unpack_from('>h', b, 0x82)[0], row=b[0x50],
                    res=[s8(x) for x in b[0x8D:0x95]], cell=(b[0x7C], b[0x7E]))

    def close(t):
        if t.get('closed'): return
        if not t.get('cast'):
            if t['unit'] >= 0x80 and t['before']['mid'] in WATCH:        # a Poison caster's other turns: what it did instead
                act = t.get('act')
                k_, sp_, lv_, n_ = struct.unpack('>hhhh', act[:8]) if act else (None, None, None, None)
                R.say(f'  turn f{t["frame"]}: monster {t["unit"]:#x} (id {t["before"]["mid"]:#x}) at {t["before"]["cell"]} -> {snap(t["unit"])["cell"]}: '
                      f'action kind {k_} spell {sp_} level {lv_}, {n_} target(s)')
            t['closed'] = True
            return
        t['closed'] = True
        c = t['cast']
        u, sid = t['unit'], c['spell']
        after = {x: snap(x) for x in c['targets']}
        line = (f'CAST f{t["frame"]}: unit {u:#x} ({"monster id %#x" % t["before"]["mid"] if u >= 0x80 else "character"}) {POISON[sid]} {sid:#x} '
                f'level {c["level"] + 1}; the spell\'s element byte in RAM {c["elem"]} ({ELEM[c["elem"]] if c["elem"] < 8 else "?"}); the caster\'s '
                f'element row {t["before"]["row"]}: bonus for its element {c["bonus"][0]}, Dark {c["bonus"][1]}, Poison {c["bonus"][2]}')
        R.say(line)
        for x in c['targets']:
            b0, b1 = c['tsnap'][x], after[x]
            amt = dict(c['hits']).get(x)
            R.say(f'    target {x:#x}: HP {b0["hp"]} -> {b1["hp"]}, X013\'s amount {amt}; resistances Earth..Poison {b0["res"]}')
        R.shot(f'cast{len(casts)}')

    for f in range(frames):
        h.buttons = lockstep.auto_buttons(h, f)
        if f % 30 == 0:
            for cid in range(60):
                r = CHARS + 0xB0 * cid
                if h.read(r + 0x99, 1)[0] and h.read(r + 0x97, 1)[0] == 0 and h.r16(r + 0x82): h.write(r + 0x96, b'\x01')
        h.run(1)
        w = T.where(h)
        if entered is None and w and w[1] == row and 0x80 <= h.r32(CUR_UNIT) < 0xC0 and h.r32(CUR_UNIT) != cur0:
            entered = f
            on = sorted({h.read(rec(m) + 0x78, 1)[0] for m in range(0x80, 0xBC) if h.read(rec(m) + 0x99, 1)[0] and h.r16(rec(m) + 0x82)})
            R.say(f'frame {f}: in the battle (row {row}); monster ids on the field {[hex(x) for x in on]}')
            R.shot('battle_start')
        if entered is not None:
            if w and w[1] != row:
                left = f if left is None else left
                if f >= left + 600: stop = f'the battle ended (scene {w[1]}) at frame {f}'; break
            else: left = None
        u = h.r32(CUR_UNIT)
        if u != cur and (u < 60 or 0x80 <= u < 0xC0):
            if t0: close(t0)
            if len(casts) >= a.casts: stop = f'{len(casts)} Poison casts logged'; break
            cur = u
            t0 = dict(unit=u, frame=f, before=snap(u))
        if t0:
            ra = h.read(ACTION, 24)
            k = struct.unpack('>h', ra[:2])[0]
            if k in (99, -32768): t0['reset'] = True
            elif t0.get('reset'): t0['act'] = ra
            if t0.get('reset') and k not in (99, -32768) and 'cast' not in t0:
                kind, sp, lv, n = struct.unpack('>hhhh', ra[:8])
                if kind == 1 and sp in POISON:
                    tg = [x for x in struct.unpack('>8h', ra[8:24]) if x >= 0][:max(n, 0)]
                    rowe = t0['before']['row']
                    e = h.read(SPELLS + 20 * sp + 2, 1)[0]
                    c = dict(spell=sp, level=lv, targets=tg, elem=e, hits=[], tsnap={x: snap(x) for x in tg}, frame=f,
                             bonus=[s8(h.read(BONUS + rowe * 8 + k_, 1)[0]) for k_ in (e & 7, 6, 7)], unit=u,
                             state=h.state_bytes())
                    t0['cast'] = c
                    casts.append(c)
            c = t0.get('cast')
            if c and h.r16(ACT_SPELL) == c['spell'] and h.r32(ACT_ATTACKER) == t0['unit']:
                hit = (h.r32(ACT_TARGET), struct.unpack('>i', h.read(ACT_AMOUNT, 4))[0])
                if hit[0] in c['targets']:
                    c['hits'] = [x for x in c['hits'] if x[0] != hit[0]] + [hit]
        pic = hashlib.sha1(bytes(h.frame[0])).digest() if getattr(h, 'frame', None) else None
        still = still + 1 if pic == lastpic else 0
        lastpic = pic
        if f % 600 == 599:
            pc = T.master_pc(h)
            if any(lo <= pc <= hi for lo, hi in handlers): stop = f'FAULT: 1ST error loop, PC {pc:08X} at frame {f}'; break
        if still >= 3600: stop = f'STOPPED: the same picture for 3,600 frames at frame {f}'; break
        if f % 5000 == 4999: R.shot(f'f{f + 1}')
    if t0: close(t0)
    R.shot('battle_end')
    R.check('FAULT' not in stop and 'STOPPED' not in stop, f'battle row {row}: {stop}; Poison casts {len(casts)}')
    return f'battle row {row}: {len(casts)} Poison casts: ' + ', '.join(f'{POISON[c["spell"]]} f{c["frame"]}' for c in casts)


if __name__ == '__main__':
    sys.exit(main())
