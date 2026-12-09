"""Rogan joins Medion's force (OPT_ROGAN_JOINS, docs/DECISIONS.md "Rogan joins") in play on the all-in-one Definitive (Beetle), from the
user's real Scenario 2 chapter-5 save (Work/saves/ExternalBackupRAM-Sc2-Ch5.bin, slot SFORCE32_26, scene 161), put in the internal backup RAM
as it is and continued through the room's Load (emu/usave_real.py's road).

    python -I emu/rogan_joins_play.py IMAGE.cue OUT --mode departure|notsaved|hide:ROW|original [--clear-joined] [--clear-saved] [--state S]

How the departure is reached (rgn3, 9 Dec 2026). The save sits in scene 161. The game's own exits take it on, each by the region word the
leader's walk onto the exit's cell sets (X008 "regions", word 1 = the exit id; sync_run.py --event exit:N does the same): the walk onto the
cell is the one SYNTHETIC step, the exit's table row, its guard flags, the arrival (scene, entry) and every scene's own start-up are the
game's. The route is the one the scene tables give (Work/data/S2 warps.csv): 161 exit 15 -> 141/140 -> exit 1 -> 142 -> exit 10 -> 156 (the
bridge) -> exit 2 (guard: flag 0x900 clear) -> 160 entry 5, X1BTL63's departure from Saraband. An earlier driver (rgn2) wrote a scene REQUEST
(banks_s1test.request) straight after the load: the field loop did not take it, the scene never ran.

departure  flag 0x518 set (the save's), the switch on: the scene plays by itself with confirm taps; logged: the message counter 0x06023B04
           at every change (the id of the line shown: it is the line's own id while it is up and the next after it closes), the text window's state
           (X003's streams: typing / waiting for a button), the codes of each page waiting (decoded), a picture of every page, flag 0xFBD, the force
           nibble and record 41 at the join, Rogan's facing against the bearing to Medion; then the battle after (scene 29, battle 223): record 41
           and the guest's slot 0x94.
notsaved   as departure with flag 0x518 cleared before the last exit (SYNTHETIC: the state of a game that never took the ship key).
original   the same walk on an image without the switch (reference for the lines the disc's own scene shows).
hide:ROW   SYNTHETIC: from the loaded save, 0xFBD set (and 0x518 set), the room ROW (Airo pub 164, Swampland throne room 172, Storich office
           178) requested; Rogan's unit object's position is read (x022_actor_set_pos(actor, 0x10000000, 0x10000000) leaves 0x10000000 in
           +12 and +20); --clear-joined: 0xFBD clear (he is there); --clear-saved: 0x518 clear too (the original's hiding: shows the code path ran).
Writes OUT/report.txt and OUT/*.png; PASS/FAIL line per check, exit 0 when all pass."""
import os, sys, struct, argparse
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'tools'))
for _d in ('data', 'disc', 'text'): sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'tools', _d))
from paths import WORK
import save_unified as U
import options_play as O
import save_stages_play as P
import usave_real as UR
import banks_s1test as T
import npc_visit as N
import x5lib

GSP, FLAGS, CHARS, COUNTER, FIELD = 0x0602A054, 0x06030FA0, 0x06033BE0, 0x06023B04, 0x0602A06C
MONS = 0x0602BAA0
ACTORS = {164: 75, 172: 63, 178: 79}              # Rogan's actor (unit) in the three rooms: 0x4B, 0x3F, 0x4F
MEDION, ROGAN_U = 0x14, 0x40                      # the units of X1BTL63's cutscene (x022_actor_turn_toward(0x40, 0x14))
HIDDEN = 0x10000000
bad = []


def check(ok, what):
    O.say(('PASS ' if ok else 'FAIL ') + what)
    if not ok: bad.append(what)


def tap(k): return ('B',) if k % 30 in range(0, 3) else ()


class G:
    """the loaded game's views"""
    def __init__(self, r):
        self.r, self.h = r, r.h

    def flag(self, n): return (self.h.read(FLAGS + (n >> 3), 1)[0] >> (n & 7)) & 1

    def set_flag(self, n, v):
        b = self.h.read(FLAGS + (n >> 3), 1)[0]
        self.h.write(FLAGS + (n >> 3), bytes([(b | (1 << (n & 7))) if v else (b & ~(1 << (n & 7)))]))

    def nib(self, c): return (self.h.read(FLAGS + (c * 4 >> 3), 1)[0] >> ((c * 4) & 4)) & 15

    def rec(self, c): return self.h.read(CHARS + 0xB0 * c, 0xB0)

    def unit(self, u):
        """(x, y, z, facing) of unit u's object (16.16; +8 the SGL angle), or None"""
        o = self.h.r32(N.UNIT_OBJ + 4 * u)
        if not N.POOL <= o < N.POOL + N.POOL_N * N.OBJ: return None
        b = self.h.read(o, N.OBJ)
        return N._s32(N._w(b, 12)), N._s32(N._w(b, 16)), N._s32(N._w(b, 20)), N._h(b, 8)

    def bearing_ok(self, a, b, tol=0x1000):
        """unit a faces unit b: (facing, bearing, ok)"""
        pa, pb = self.unit(a), self.unit(b)
        if not pa or not pb: return None
        want = N.angle_to((pb[0] - pa[0]) / 65536, (pb[2] - pa[2]) / 65536)
        d = (pa[3] - want + 0x8000) % 0x10000 - 0x8000
        return pa[3], want, abs(d) <= tol


def desc(b):
    return (f'class {b[0x78]:#x} level {b[0x13]} HP {struct.unpack_from(">H", b, 0x10)[0]} MP {b[0x12]} atk {b[0x14]} def {b[0x15]} agi {b[0x16]} '
            f'move {b[0x17]} luck {b[0x18]} weapon {struct.unpack_from(">H", b, 44)[0]:#x} skills ' + ' '.join(
                f'({b[98 + 4 * k]:#x} L{b[99 + 4 * k]} {struct.unpack_from(">H", b, 100 + 4 * k)[0]}pt)' for k in range(4)) + f' specials {b[56:68].hex()}')


def text_of(h):
    """the page the X003 stream is showing, from its code buffer (codes up to the end code 2 or a page code 1)"""
    codes = []
    for i in range(0, 200):
        c = h.r16(N.TEXT_BUF + 2 * i)
        codes.append(c)
        if c in (1, 2): break
    try: return x5lib.codes_to_text(codes).replace('\n', ' | ')
    except Exception: return ' '.join(f'{c:04x}' for c in codes)


def load(a):
    """the real save loaded to its scene, or restored from a state of an earlier run of this script"""
    f = [x for x in U.bram_files(open(os.path.join(WORK, 'saves', 'ExternalBackupRAM-Sc2-Ch5.bin'), 'rb').read()) if x['name'] == a.slot][0]
    want = struct.unpack_from('>h', f['data'], 12 + 0x10)[0]
    O.say(f'the user\'s real {a.slot} (scene {want}), mode {a.mode}')
    r = O.Run(a.image, [], a.out, 'r', P.bram_image([(f['name'].encode(), f['comment'], f['date'], f['data'])]))
    if a.state:
        r.h.load_state(open(a.state, 'rb').read()); r.h.run(2)
        O.say(f'restored the state {a.state}: scene {r.where()}')
        return r, want
    fr, rows = UR.boot_continue(r, a, 'load', 2)
    check(fr is not None, 'Continue\'s list reached')
    if fr is None: return None, want
    sc = UR.after_load(r, 'load', want, a)
    check(sc == want, f'the save loaded (scene {sc})')
    open(os.path.join(a.out, 'loaded.state'), 'wb').write(r.h.state_bytes())
    return r, want


def exit_through(r, exit_id):
    """the leader steps onto exit cell exit_id (SYNTHETIC: region word 1 written; everything after it is the game's): confirm taps for the
    room's start-up, the word written every 60 frames until the scene changes (the game takes it when the field loop runs)"""
    h = r.h
    w0 = r.where()
    for k in range(9000):
        r.run(1, tap(k))
        if k >= 60 and k % 60 == 0: h.write(h.r32(FIELD) + 4, struct.pack('>I', exit_id))
        w = r.where()
        if w and w0 and w[1:3] != w0[1:3] and k >= 5:
            O.say(f'  exit {exit_id} written in scene {w0[1:3]} (SYNTHETIC step onto its cell): now scene {w[1:3]} after {k} frames')
            return w
    O.say(f'  exit {exit_id}: no scene change from {w0}')
    return None


POLICY = {161: 15, 140: 1, 141: 1, 142: 10, 156: 2}       # the exit taken in each scene (140 and 141 hand over to each other by the game's
                                                          # own start-up: 140 entry 17 -> 141, 141 exit 1 -> 140 entry 13)


def walk_to_departure(r, g, a):
    for hop in range(16):
        sc = r.where()[1:3]
        if sc == (160, 5): return True
        if sc[0] not in POLICY:
            O.say(f'scene {sc}: not on the route'); return False
        if sc[0] == 156:
            r.run(300, ())
            if a.mode == 'notsaved':
                g.set_flag(0x518, 0)
                O.say(f'SYNTHETIC: flag 0x518 cleared before the last exit -> {g.flag(0x518)} (the game never took the ship key)')
            O.say(f'at the bridge {sc}: flags 0x518 {g.flag(0x518)} 0x900 {g.flag(0x900)} 0xFBD {g.flag(0xFBD)}')
            r.shot('bridge')
        if not exit_through(r, POLICY[sc[0]]): return False
    return False


def play_departure(r, g, a):
    h = r.h
    last_c = last_t = None
    seen, pages, joined_at, curves = [], [], None, {}
    timed_shots = set()
    f518 = g.flag(0x518)
    before = desc(g.rec(41))
    O.say(f'before the scene: flags 0x518 {g.flag(0x518)} 0xFBD {g.flag(0xFBD)}; nibble 41 {g.nib(41)}; record 41: {before}')
    end = None
    pre = (h.read(0x06078000, X033_LEN), 0)                       # the module region as the scene starts (rgn5: what the load will replace)
    for k in range(a.play):
        r.run(1, tap(k) if k > 100 else ())
        if joined_at is None and k % 4 == 0: pre = (h.read(0x06078000, X033_LEN), k)
        c, t = h.r32(COUNTER), N.text_state(h)
        if k in timed_shots: r.shot(f'timed_{k}')
        if t != last_t and last_t == 'typing' and t is None and joined_at is None and k > 100:
            # (9 Dec 2026, rgn5_joinmsg: frames 3684-3699, counter 0x97a) a box that typed and closed with no button wait: a timed
            # message, the join's own (x022_join_force's x003_say, 120 frames); its text, a picture now and two while it stays up
            O.say(f'frame {k}: a timed box (typed, no button wait), counter {c:#x}: {text_of(h)}')
            r.shot(f'timed_{k}'); timed_shots.update((k + 30, k + 60))
        if c != last_c:
            last_c = c
            if 0x960 <= c <= 0x9C0: seen.append(c); O.say(f'frame {k}: message counter {c:#x}')
        if t != last_t:
            if t == 'wait' and 0x960 <= c <= 0x9C0:
                pages.append((c, text_of(h)))
                O.say(f'frame {k}: a page waits, counter {c:#x}: {pages[-1][1]}')
                r.shot(f'page_{c:x}')
            elif 0x960 <= c <= 0x9C0: O.say(f'frame {k}: text {last_t} -> {t}, counter {c:#x}')
            elif joined_at is None and k > 100:          # (9 Dec 2026) a box outside the scene's lines: the join's own message
                O.say(f'frame {k}: text {last_t} -> {t} outside the scene lines (counter {c:#x}): {text_of(h)}')
                r.shot(f'text_{k}')
            last_t = t
        if joined_at is None and g.flag(0xFBD):
            joined_at = k
            O.say(f'frame {k}: flag 0xFBD set; nibble 41 {g.nib(41)}; record 41: {desc(g.rec(41))}')
            O.say(f'   Rogan {g.unit(ROGAN_U)} Medion {g.unit(MEDION)}; Rogan faces Medion: {g.bearing_ok(ROGAN_U, MEDION)}')
            h.save_state(os.path.join(a.out, 'joined.state'))
            now = h.read(0x06078000, X033_LEN)
            dif = [i for i in range(X033_LEN) if now[i] != pre[0][i]]
            O.say(f'   REGION 0x06078000..+{X033_LEN:#x}: the last look before the join (frame {pre[1]}) against now: {len(dif)} bytes differ' + (f', first {[hex(0x06078000 + i) for i in dif[:8]]}' if dif else ' (the module there was X033 already; the load replaced it by itself)'))
            a.region_diff = len(dif)
            r.run(20); r.shot('join_stance')
            curves.update(read_curves(h)); curves['spread'] = spread(h)
            O.say(f'   class rows read from the loaded X033 (0x06079030): {{ {", ".join(f"{k}: {v[:16]}.." for k, v in curves.items() if isinstance(v, str))} }}')
        if joined_at is not None and k in range(joined_at + 60, joined_at + 2000, 150):
            O.say(f'frame {k}: Rogan faces Medion: {g.bearing_ok(ROGAN_U, MEDION)}')
            r.shot(f'after_join_{k - joined_at}')
        w = r.where()
        if w and w[1] != 160:
            end = k; O.say(f'frame {k}: the scene is over, next scene {w[1:3]}'); break
        if k % 1000 == 0: r.shot(f'progress{k}')
    a.f518 = f518
    return seen, pages, joined_at, end, curves


def read_curves(h):
    """the 40 growth bytes (+2: promotion bonus and 7 curve values of 5 stats) of the class rows X033 holds in RAM (CLASS_ROWS 0x06079030,
    123-byte rows {character, class, ...}): rows (41, 0x35), (41, 0x5E) and the sources (Spiriel 0x35 = 53, Rock 0x19 = 25: the same class ids)"""
    out, p = {}, 0x06079030
    for _ in range(200):
        b = h.read(p, 123)
        if b[0] == 0xFF: break
        out[(b[0], b[1])] = bytes(b[2:42]).hex()
        p += 123
    return {f'{c}/{k:#x}': out.get((c, k), 'missing') for c, k in ((41, 0x35), (53, 0x35), (41, 0x5E), (53, 0x5E), (25, 0x02))}


TARGET = (42, 0, 46, 26, 14)                      # data/rogan_curves.csv target_l5: HP MP attack defence agility at level 5 (base stats)
X033_LEN = 0x5C00                                 # the part of X033 at 0x06078000 compared before and after the scene's load (code, class rows, start rows)


def spread(h, levels=4):
    """(rgn5) from Rogan's Commander row (41, 0x35) in the loaded X033 (0x06079030): per stat the first value (curve point 1), and the lowest and
    highest sum of the game's `levels` level-ups (x033_growth_promoted over levels 1-4: trunc((((c2 - c1) << 6) + a + b) / 256), a and b
    0 .. 127), and the exact mean -> [(point 1, lowest end value, highest end value, mean end value)] for HP MP attack defence agility"""
    p, row = 0x06079030, None
    for _ in range(200):
        b = h.read(p, 123)
        if b[0] == 0xFF: break
        if (b[0], b[1]) == (41, 0x35): row = bytes(b)
        p += 123
    if row is None: return None
    out = []
    for i in range(5):
        c = row[2 + 8 * i:10 + 8 * i]
        d = (c[2] - c[1]) << 6
        tr = lambda v: -((-v) // 256) if v < 0 else v // 256
        lo, hi = tr(d), tr(d + 254)
        tot = sum(tr(d + x + y) for x in range(128) for y in range(128)) / 16384
        out.append((c[1], c[1] + levels * lo, c[1] + levels * hi, c[1] + levels * tot))
    return out


def battle_223(r, g, a):
    h = r.h
    for k in range(3000):
        r.run(1, tap(k))
        w = r.where()
        if w and w[1] == 29 and k > 600: break
    r.run(300); r.shot('battle223'); h.save_state(os.path.join(a.out, 'battle223_300.state'))
    for q in range(1, 7):
        for k in range(300): r.run(1, tap(k))
        r.shot(f'battle223_{300 + q * 300}')
        if q in (2, 6): h.save_state(os.path.join(a.out, f'battle223_{300 + q * 300}.state'))
    w = r.where()
    O.say(f'battle: scene {w[1:3] if w else None}')
    b = g.rec(41)
    guest = h.read(MONS + 0xB0 * 0x94, 0xB0)
    O.say(f'  record 41 (Rogan, the force): {desc(b)}; +0x82 HP now {struct.unpack_from(">H", b, 0x82)[0]}, +0x98 {b[0x98]}, +0x99 {b[0x99]}')
    O.say(f'  guest slot 0x94 (X1BTL223 Rogan\'s guest copy): HP now {struct.unpack_from(">H", guest, 0x82)[0]}, +0x98 {guest[0x98]}, +0x99 {guest[0x99]}')
    on = [c for c in range(60) if g.rec(c)[0x99] and struct.unpack_from('>H', g.rec(c), 0x82)[0]]
    mons = [m for m in range(0x80, 0xBC) if h.read(MONS + 0xB0 * m + 0x99, 1)[0] and struct.unpack_from('>H', h.read(MONS + 0xB0 * m, 0xB0), 0x82)[0]]
    O.say(f'  the unit table: characters with a place and HP {on}; monsters (guests, foes) {[hex(m) for m in mons]}')
    return b, guest, on, mons


def finish(a):
    O.say(('PASS' if not bad else 'FAIL') + f' rogan_joins_play {a.mode}: {len(bad)} failed')
    open(os.path.join(a.out, 'report.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(O.lines) + '\n')
    return 1 if bad else 0


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('image'); ap.add_argument('out')
    ap.add_argument('--mode', default='departure')
    ap.add_argument('--slot', default='SFORCE32_26')
    ap.add_argument('--name-only', action='store_true', help='SYNTHETIC: record 41 left with only its name before the scene (a fresh S2 game)')
    ap.add_argument('--clear-joined', action='store_true')
    ap.add_argument('--clear-saved', action='store_true')
    ap.add_argument('--state', default='', help='a loaded.state of an earlier run of this script on the same image')
    ap.add_argument('--frames', type=int, default=30000)
    ap.add_argument('--play', type=int, default=12000)
    a = ap.parse_args()
    a.image, a.out = os.path.abspath(a.image), os.path.abspath(a.out)
    os.makedirs(a.out, exist_ok=True)
    r, want = load(a)
    if r is None: return finish(a)
    g = G(r)
    if a.mode.startswith('hide:'):
        return hide(r, g, a)
    ok = walk_to_departure(r, g, a)
    check(ok, 'the real exits reached the departure (scene 160 entry 5)')
    if not ok: return finish(a)
    if a.name_only:
        r.h.write(CHARS + 0xB0 * 41 + 14, bytes(0xB0 - 14))
        O.say(f'SYNTHETIC: record 41 cleared but for its name (a fresh S2 game: rgn2 pitfall 4): {desc(g.rec(41))}')
    a.region_diff = None
    seen, pages, joined_at, end, curves = play_departure(r, g, a)
    check(end is not None, 'the departure scene ran to its end (the next scene started)')
    O.say(f'after: flags 0x518 {g.flag(0x518)} 0xFBD {g.flag(0xFBD)}; nibble 41 {g.nib(41)}; record 41: {desc(g.rec(41))}')
    if a.mode in ('departure', 'fresh'):
        check(0x9B9 in seen and 0x9BA in seen and seen.index(0x9B9) < seen.index(0x9BA), 'the counter showed 0x9B9 then 0x9BA')
        texts = ' '.join(t for _, t in pages)
        check(any(c == 0x9B9 for c, _ in pages) and any(c == 0x9BA for c, _ in pages), f'both lines were on screen (pages waited at counter 0x9B9 and 0x9BA)')
        check(g.flag(0xFBD) == 1, 'joined flag 0xFBD set')
        check(g.nib(41) != 0, f'Rogan in a force (nibble {g.nib(41)})')
        check(g.flag(0x518) == a.f518 == 1, f'flag 0x518 unchanged ({a.f518} before the scene, {g.flag(0x518)} after)')
        check(a.region_diff == 0, f'X033 region 0x06078000..+{X033_LEN:#x}: the scene load changed {a.region_diff} bytes (0 = the same module was there)')
        b = g.rec(41)
        check(b[0x78] == 0x35 and b[0x13] == 5, 'record 41: class 0x35 Commander, level 5')
        check(b[0x95] == 0, f'record 41: EXP 0 ({b[0x95]})')
        sp = curves.get('spread')
        vals = [struct.unpack_from('>H', b, 0x10)[0], b[0x12], b[0x14], b[0x15], b[0x16]]
        O.say(f'LEVEL-5 STATS (base, after four level-ups of the game): HP {vals[0]} MP {vals[1]} attack {vals[2]} defence {vals[3]} agility {vals[4]}; target {list(TARGET)}; mean of the shifted row {[round(x[3], 2) for x in sp] if sp else None}; possible range {[(x[1], x[2]) for x in sp] if sp else None}')
        check(sp is not None and all(sp[i][1] <= vals[i] <= sp[i][2] for i in range(5)), 'record 41: each base stat within the random spread of the shifted row (level 1 point + four level-ups)')
        check(b[0x17] == 6 and b[0x18] == 5 and b[0x0F] == 1, f'record 41: move {b[0x17]} luck {b[0x18]} sex {b[0x0F]} from the class row (6 / 5) and the CSV (1)')
        check(struct.unpack_from('>HHH', b, 44)[0] == 5 and struct.unpack_from('>H', b, 48)[0] == 0x55, 'record 41: gear Broad Sword 0x05, Healing Drop 0x55 (the CSV)')
        pts = {b[98 + 4 * k]: (b[99 + 4 * k], struct.unpack_from('>H', b, 100 + 4 * k)[0]) for k in range(4)}
        check(pts.get(0x0D, (0, 0))[1] == 250 and pts.get(0x0B, (0, 0))[1] == 70 and pts.get(0x20, (0, 0))[1] == 40, f'weapon experience Blade 250 / Sword 70 / Mace 40 ({pts})')
        lv = {b[98 + 4 * k]: b[99 + 4 * k] for k in range(4)}
        check(lv.get(0x0B) == 1 and lv.get(0x0D) == 3 and lv.get(0x20) == 0, f'weapon skill levels Sword 1 / Blade 3 / Mace 0 ({lv})')
        check(b[56:68] == bytes([0x19, 0, 0, 0x27, 0x28, 0x29, 0, 0, 0, 0, 0, 0]), f'specials unlocked: Sword 0x19, Blade 0x27-0x29 ({b[56:68].hex()})')
        O.say('UP tier: Rock (character 25, Warrior 0x02) is the data/rogan_curves.csv source; Rogan has no unpromoted row, nothing reads it')
        h = r.h
        fin = g.bearing_ok(ROGAN_U, MEDION)
        O.say(f'at the end Rogan faces Medion: {fin}')
        h.save_state(os.path.join(a.out, 'after_departure.state'))
        b, guest, on, mons = battle_223(r, g, a)
        check(0x94 not in mons and guest[0x99] == 0 and struct.unpack_from('>H', guest, 0x82)[0] == 0, 'battle 223: no guest copy of Rogan (slot 0x94 empty)')
        check(41 in on or b[0x99] != 0 or g.nib(41) != 0, 'battle 223: Rogan is in the force\'s unit table (deployable)')
    elif a.mode == 'notsaved':
        check(0x9B9 not in seen and 0x9BA not in seen, f'the project\'s lines were not shown (counters {[hex(x) for x in seen]})')
        check(g.flag(0xFBD) == 0 and g.nib(41) == 0, 'nothing joined: flag 0xFBD clear, Rogan in no force')
    else:
        O.say(f'original: counters {[hex(x) for x in seen]}')
    return finish(a)


def hide(r, g, a):
    """SYNTHETIC: room ROW requested from the loaded save (the field loop takes the request after its start-up, as an exit would)"""
    h = r.h
    row = int(a.mode[5:])
    actor = ACTORS[row]
    if not a.clear_joined: g.set_flag(0xFBD, 1)
    if a.clear_saved: g.set_flag(0x518, 0)
    O.say(f'SYNTHETIC: flags 0xFBD {g.flag(0xFBD)} 0x518 {g.flag(0x518)}; room {row} entry 3 requested (a request taken by the field loop)')
    r.run(300, ())
    T.request(h, row, 3)
    w0 = r.where()
    got = False
    for k in range(6000):
        r.run(1, tap(k))
        if k % 100 == 0 and k: T.request(h, row, 3)
        if T.taken(h) and k > 5:
            pass
        u = g.unit(actor)
        w = r.where()
        if k > 400 and w and w[1] == row and h.r32(h.r32(FIELD) + 4) != 999:
            got = True; break
    r.run(300); r.shot('room')
    pos = g.unit(actor)
    O.say(f'room {row}: scene {r.where()[1:3]}; unit {actor} (Rogan) {None if not pos else [hex(v & 0xFFFFFFFF) for v in pos[:3]]}')
    check(r.where()[1] == row, f'room {row} loaded')
    hidden = bool(pos) and (pos[0] & 0xFFFFFFFF) == HIDDEN and (pos[2] & 0xFFFFFFFF) == HIDDEN
    if a.clear_joined and not a.clear_saved:
        check(pos is not None and not hidden, 'control (0xFBD clear, 0x518 set): Rogan is in the room, not at 0x10000000')
    elif a.clear_saved:
        check(hidden, 'control (0x518 clear, as the original): Rogan\'s position is 0x10000000 (the hide code ran)')
    else:
        check(hidden, 'Rogan\'s position is 0x10000000 (hidden) with 0xFBD set')
    return finish(a)


if __name__ == '__main__':
    sys.exit(main())
