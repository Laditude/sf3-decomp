"""Visit mode for the scene tests: the player is put beside each talk target of a field room in turn (people,
shopkeepers, priests, examined cells such as counters, bookcases, drawers and chests) and talks to it, so the room's
talk and examine handlers run (5 Nov 2026). lockstep.py --auto's taps never talk to anyone: they press Saturn A, which
in the field is the menu button (X005 0x0603FB04 tests GS +0x108, A, before +0x104, A or C), so the field menu opens
and its first icon searches the cell ahead. scene_cover.py measured X1FUTTIN (Foothill indoors, a smithy and two
shops) at 27 of its 89 C functions that way and 46 with visits; X1AHIRU (the Ark Hill mountain road: exits only,
nobody to talk to) stays at 9 of 55.

    import npc_visit
    st = npc_visit.Visit()                # one per run
    for f in range(frames):
        npc_visit.step(h, f, st)          # sets h.buttons, and puts the player beside a target, for the coming frame
        h.run(1)

lockstep.py --visit, scene_lockstep.py --visit and scene_cover.py --visit drive the game with it.

What the game reads (X008, docs/ENGINE_NOTES.md "The field loop"; decomp/s3/x008.c):
  - The current talk table is the pointer at 0x06023AB0 (the scene's fifth list, switched by story stage through X022
    slot 10): 12-byte rows {s16 key (low nibble the kind: 0 talk, 1 exit, 2 step-on, 3 and 8-11 an examined cell,
    4 an item used, 5 a spell, 7 search), s16 who (low byte the actor or the cell's id; bit 11: only while the leader
    faces within 0x17FF of bits 12-15), s16 condition (-1 always, 0x1000 | f while flag f is set, f while it is clear),
    s16 0, u32 action (a message id up to 0xFFFF, else a scene function; a chest's item or gold)}, ended by key -1.
    targets() takes the talk rows (kind 0) whose actor has an object (0x0605C5B0 + 4 id) on the map (cutscene casts
    parked at 4096 are left out), and the examine rows (kinds 3, 8-11) whose cells are in the event map (0x060B8000,
    64 x 64 cells of 32 units, type << 4 | id), each the first row whose condition holds, as 0x060564A8 finds them.
    The shops, the smithy and the church services sit behind examined cells (the counter, the altar), not people.
  - The talk button (GS +0x104 without +0x108's bits: Saturn C, RetroPad R; buttons() reads the masks) sets region
    word 3; the field loop then asks 0x06056F20 who the leader faces (objects 0-91 within 48 units of height, the
    nearest under 48 across, beyond 23 only within 0x2FFF of the leader's facing) and talks to it when it has a talk
    row (0x060566AC), else examines the cell 32 units ahead by the leader's facing (0x060558E4), else opens the menu.
  - The leader is the object of unit GS +0x100: +12/+16/+20 its place (16.16), +8 its facing (SGL angle: 0x4000 faces
    +x, 0 faces +z), +80 the ground under it (y follows the height map 0x060B2000 by the change of +80 a frame).

place() writes those as the game's own set-position does (X005 0x0603EBAC: the place, the move target +60..+68 none,
the motion +40..+48 zero), the facing, the ground (+80; y moved by the ground's change, as X005's frame would) and,
as an arrival (X008 0x06055A74) or a save (X002 0x0602B304) leaves them, game state +28/+32/+36 (the place) and +40
(the facing); the camera's follower (the object whose +108 is the leader) goes there too. The spot is one where the
game itself picks the target: an actor 26 to 44 units away, facing it (in front of it first, across a counter), no
other talkable actor nearer, no blocking object within 20; a cell 32 units ahead (8 to either side, 24 to 40 away),
facing it as its row asks, nobody talkable in reach. And it is a spot the player could walk to: a breadth-first walk
over an 8-unit grid from the leader and from each of the scene's entry points whose flag holds (*0x0605E030: where
an arrival puts the player; the debug select's load states leave the leader at 400,400, outside every room), never
within 9 units of a wall (X006's walls at 0x06048710, those switched off by their flag left out) or 18 of an object
that blocks (+97), never onto a cell of type 1 (exit) or 2 (step-on event). Type 5 (the exit's scene prefetched) is
allowed: whole rooms have it, and standing there sets region word 7 every frame and nothing else. So the player is
never taken through a wall, past an exit or onto a trigger. A target with no such spot is skipped (logged, with
spot()'s reasons).

step() is a small machine; its input depends only on the game's state, so an original and a hybrid with the same
logic get the same input (each run has its own Visit):
  - wait: until the field loop idles (the leader's object runs the walk script 0x0605B0DC, flag 0x104 clear, region
    words 0-6 clear) for 8 frames with no button down, --auto's taps (confirm, frames 10-12 of every 20): the room's
    start-up cutscene. A battle never idles, so there --visit is --auto's input.
  - then each target in turn: placed, 2 frames to settle, the talk button tapped (3 frames held, 5 released). Until
    the loop idles again (8 frames): cancel while X021's icon menu waits (its blink timer 0x0606A5D4 moves: the shop's
    buy/sell/repair/deals, the priest's raise/cure/promote/save, the field menu), the talk button held while X003's
    text streams (0x0603C160) type (held, they type every frame instead of every other) and released then tapped when
    one waits for a button (code 1 or 2 under its index), else after 60 frames a blind tap: confirm the first time
    in a target (a yes/no question: yes), cancel after (out of pickers such as the smithy's member list). After 1,200
    frames in one target only cancel; after 3,000 it is given up and --auto's taps take over. A press that starts
    nothing in 40 frames is tried twice more, then the target is skipped.
  - when the list is done the targets are read again (conditions change as flags get set) and visited again; a room
    without targets, or where a whole pass placed nobody, gets --auto's taps. Another room (scene number or talk
    table changed) starts afresh.
Visit.log keeps what happened ((frame, target, what[, frames])); summary() counts it: 'talked' (region word 5 was
set), 'examined' (word 6), 'menu' or 'busy' (the press reached neither).
"""
import math
from collections import deque
from libretro_host import PAD

GS_PTR = 0x0602A054            # the game state (*: 0x06030C50): +0x10 scene, +0x100 the leader's unit
REGIONS_PTR = 0x0602A06C       # X002's 36 bytes of region words (the field loop's)
FLAGS = 0x06030FA0             # event flags: f at byte (f & 0xFFF) >> 3, bit f & 7
UNIT_OBJ = 0x0605C5B0          # X008: each unit's object (192 words)
EVENTS_PTR = 0x06023AB0        # the current talk table
POOL, POOL_N, OBJ = 0x060FA000, 80, 0x74   # X005's objects (+0 the script, 0 free)
EVENT_MAP = 0x060B8000         # 64 x 64 cells of 32 units: type << 4 | id
HEIGHTS = 0x060B2000           # 64 x 64 cells of 4 corner bytes (X005's ground)
WALLS = 0x06048710             # X006: points, walls, the cells' wall lists (0: no walls)
WALK_SCRIPT = 0x0605B0DC       # X008: the leader's walk script (set while the player has control)
FOLLOW_SCRIPT = 0x0605B260     # X008: the camera's follower of the leader
TEXT_STREAMS = 0x0603C160      # X003: 3 x 32 bytes {window, x, y, code index, ...}
TEXT_BUF = 0x0603C660          # X003: the codes (u16) the streams type
SPIN_T = 0x0606A5D4            # X021: the icon menu's blink timer (0-9, moves every frame the menu waits)

MAP = 2048                     # 64 cells of 32 units
GRID = 8                       # the reachability grid's step (units)
N = MAP // GRID
WALL_GAP = 9                   # the walk stops 8 units short of a wall (x008_walk: 0x80000 across)
OBJ_GAP = 18                   # two objects' spheres (+24 / 2 each, 10 for people) meet at 20
TRIGGERS = (1, 2)              # event map types the walk notes (0x060552F0) that do something: exit, step-on
                               # (5, an exit's scene prefetched, does nothing a player sees: whole rooms have it)
EXAMINED = (3, 8, 9, 10, 11)   # cell types the cell ahead is examined for (0x060558E4)

PAD_BIT = {'B': 0x0400, 'A': 0x0100, 'R': 0x0200, 'Y': 0x0040, 'X': 0x0020, 'L': 0x0010, 'L2': 0x0008,
           'R2': 0x0080, 'START': 0x0800}   # the game's pad word (0x060214AC) for each RetroPad button in Beetle:
                                            # B is Saturn A, A Saturn B, R Saturn C
TAP_HOLD, TAP_REST = 3, 5      # a tap: frames held, then frames released before the next
IDLE_FRAMES = 8                # frames the field loop must idle, no button held, before the next target (a
                               # press edge left from the last tap reaches the walk a few frames late)
SETTLE = 2                     # frames after a placement before confirm
RETRY_AFTER = 40               # frames without the loop going busy before the press is tried again
BLIND_AFTER = 60               # frames with no text and no icon menu before a button is tapped anyway: confirm the
                               # first time in a target (a question: yes), cancel after (out of pickers such as the
                               # blacksmith's member list and item slots, which confirm and cancel in turn would cycle)
CANCEL_AFTER = 1200            # frames in one target after which only cancel is tapped
GIVE_UP = 3000                 # frames in one target after which it is given up


def _s32(v): return v - (1 << 32) if v & 0x80000000 else v
def _s16(v): return ((v + 0x8000) & 0xFFFF) - 0x8000
def _w(b, o): return int.from_bytes(b[o:o + 4], 'big')
def _h(b, o): return int.from_bytes(b[o:o + 2], 'big')


def _cdiv(a, b):
    """C's division (truncated toward zero)"""
    q = abs(a) // abs(b)
    return q if (a >= 0) == (b > 0) else -q


def angle_to(dx, dz):
    """the SGL angle that faces (dx, dz): 0 is +z, 0x4000 +x (X005's slAtan(dz, dx))"""
    return int(round(math.atan2(dx, dz) * 0x8000 / math.pi)) & 0xFFFF


def ahead(a, d):
    """(dx, dz) d units ahead of facing a"""
    r = a * math.pi / 0x8000
    return d * math.sin(r), d * math.cos(r)


def flag(fl, f):
    return fl[(f & 0xFFF) >> 3] >> (f & 7) & 1


def cond(fl, c):
    """a row's condition (X008 0x060563E4): -1 always, 0x1000 | f while flag f is set, f while it is clear"""
    if c == 0xFFFF: return True
    return bool(flag(fl, c)) if c & 0x1000 else not flag(fl, c)


def facing_ok(who, a):
    """the row's facing (EVENT_FACING): bit 11 asks the leader's facing a within 0x17FF of bits 12-15"""
    return not who & 0x800 or abs(_s16((who & 0xF000) - a)) <= 0x17FF


def events(h):
    """the current talk table: [(row address, key, who, condition, action)]"""
    p, out = h.r32(EVENTS_PTR), []
    if not 0x06000000 <= p < 0x06100000: return out
    raw = h.read(p, 12 * 512)
    for k in range(512):
        key = _h(raw, 12 * k)
        if key == 0xFFFF: break
        out.append((p + 12 * k, key, _h(raw, 12 * k + 2), _h(raw, 12 * k + 4), _w(raw, 12 * k + 8)))
    return out


def find_event(evs, fl, kind, ident, a):
    """the first row of kind for id whose facing and condition hold (X008 0x060564A8)"""
    for e in evs:
        if e[1] & 15 == kind and facing_ok(e[2], a) and e[2] & 0xFF == ident and cond(fl, e[3]):
            return e
    return None


def leader(h):
    """(the leader's unit, its object), or (None, 0)"""
    gs = h.r32(GS_PTR)
    if not 0x06000000 <= gs < 0x06100000: return None, 0
    u = h.read(gs + 0x100, 1)[0]
    if u > 0xBF: return None, 0
    return u, h.r32(UNIT_OBJ + 4 * u)


def is_idle(h):
    """the field loop waits for the player: the leader walks (its script 0x0605B0DC), flag 0x104 clear, region words
    0-6 clear (7, a prefetch, and 8 stay set while the leader stands on their cells and change nothing)"""
    u, o = leader(h)
    if u is None or not POOL <= o < POOL + POOL_N * OBJ or h.r32(o) != WALK_SCRIPT or h.read(o + 99, 1)[0]:
        return False
    if h.read(FLAGS + (0x104 >> 3), 1)[0] >> (0x104 & 7) & 1:
        return False
    r = h.r32(REGIONS_PTR)
    return 0x06000000 <= r < 0x06100000 and not any(h.read(r, 28))


def buttons(h):
    """(talk, cancel): the RetroPad buttons for the field's talk/examine (a bit of GS +0x104 that the field menu's
    +0x108, the options' +0x110 and cancel's +0x106 don't have; Saturn C by default, since A, also in +0x104, opens
    the menu first: X005 0x0603FB04 tests +0x108 before +0x104) and for cancel (+0x106: Saturn B)"""
    gs = h.r32(GS_PTR)
    ok, menu, cancel, opt = (h.r16(gs + o) for o in (0x104, 0x108, 0x106, 0x110))
    talk = next((b for b, m in PAD_BIT.items() if m & ok and not m & (menu | cancel | opt)), 'R')
    back = next((b for b, m in PAD_BIT.items() if m & cancel and not m & (ok | menu | opt)), 'A')
    return talk, back


def text_state(h):
    """X003's text streams (0x060379D8's task): 'wait' when one waits for a button (the code at its index 1, a page,
    or 2, the end: any button held turns it, 0x0FF8), 'typing' when one is typing (a held button types every frame
    instead of every other at text speed 0, and cuts pauses short), else None (none open, or left at 0 or 30)"""
    s, out = h.read(TEXT_STREAMS, 96), None
    for k in range(3):
        if not _w(s, 32 * k): continue
        c = h.r16(TEXT_BUF + 2 * (_w(s, 32 * k + 12) & 0xFF))
        if c in (1, 2): return 'wait'
        if c not in (0, 30): out = 'typing'
    return out


class Room:
    """what a placement reads, once: the leader, the objects, flags, the talk table, the maps and the walls"""

    def __init__(self, h, cache=None):
        self.h = h
        self.gs = h.r32(GS_PTR)
        self.scene = h.r16(self.gs + 0x10)
        self.lead, self.lobj = leader(h)
        uo = h.read(UNIT_OBJ, 4 * 192)
        self.uo = [_w(uo, 4 * i) for i in range(192)]
        self.pool = h.read(POOL, POOL_N * OBJ)
        self.fl = h.read(FLAGS, 0x200)
        self.evs = events(h)
        self.emap = h.read(EVENT_MAP, 64 * 64)
        self.hmap = h.read(HEIGHTS, 64 * 64 * 4)
        self.table = h.r32(EVENTS_PTR)
        self.cache = {} if cache is None else cache            # the walls' and triggers' raster, by what it reads
        self._reach = None

    def obj(self, a):
        """(x, y, z, +8 facing, +97, +80, in use) of the object at a (16.16)"""
        if POOL <= a < POOL + POOL_N * OBJ and (a - POOL) % OBJ == 0:
            b = self.pool[a - POOL:a - POOL + OBJ]
        else:
            b = self.h.read(a, OBJ)
        return dict(x=_s32(_w(b, 12)), y=_s32(_w(b, 16)), z=_s32(_w(b, 20)), a=_h(b, 8), b97=b[97],
                    g=_s32(_w(b, 80)), used=_w(b, 0) != 0, follow=_w(b, 108))

    def ground(self, x, z):
        """X005's ground under (x, z) (16.16; 0x0603E2C8's height map interpolation)"""
        gx, gz = _s16(_cdiv(x + 0x8000, 0x10000)), _s16(_cdiv(z + 0x8000, 0x10000))
        fx, fz = gx & 31, gz & 31
        o = ((((gz >> 5) & 63) << 6) + ((gx >> 5) & 63)) * 4 + 1
        pm1, p0, p1, p2 = self.hmap[o - 1], self.hmap[o], self.hmap[o + 1], self.hmap[(o + 2) % len(self.hmap)]
        h0 = (p0 << 16) + _cdiv((pm1 - p0) * (fx << 16), 32)
        h1 = (p1 << 16) + _cdiv((p2 - p1) * (fx << 16), 32)
        return -(h0 * 2 + _cdiv((h1 - h0) * fz, 16))

    def cell(self, x, z):
        """the event map's byte under (x, z) (16.16)"""
        return self.emap[((z // 0x200000) & 63) * 64 + ((x // 0x200000) & 63)]

    def talk_target(self, x, y, z, a):
        """who the leader at (x, y, z) facing a talks to (X008 0x06056F20): -1 for none"""
        best, near = -1, 48
        for i in range(92):
            if i == self.lead or not self.uo[i]: continue
            q = self.obj(self.uo[i])
            if abs(q['y'] - y) > 0x2FFFFF: continue
            dx, dz = _s16(_cdiv(q['x'] - x, 0x10000)), _s16(_cdiv(q['z'] - z, 0x10000))
            d = math.isqrt(dx * dx + dz * dz)
            if q['b97'] & 4: d //= 2
            if d >= near: continue
            if d > 23 and abs(_s16(angle_to(q['x'] - x, q['z'] - z) - a)) > 0x2FFF: continue
            best, near = i, d
        return best

    def talkable(self, i, a):
        """actor i has a talk row with an action for the leader facing a"""
        e = find_event(self.evs, self.fl, 0, i, a)
        return e is not None and e[4] != 0

    # ---- where the player can walk -------------------------------------------------------------------------
    def walls(self):
        h = self.h
        pts, wl, cells = h.r32(WALLS), h.r32(WALLS + 4), h.r32(WALLS + 8)
        if not pts: return []
        n = -1
        for c in range(256):
            l = h.r32(cells + 4 * c)
            raw = h.read(l, 512)
            for k in range(256):
                v = _h(raw, 2 * k)
                if v == 0xFFFF: break
                n = max(n, v)
        out = []
        raw = h.read(wl, 8 * (n + 1)) if n >= 0 else b''
        for k in range(n + 1):
            e = raw[8 * k:8 * k + 8]
            f = e[7] - 256 if e[7] & 0x80 else e[7]
            if f and flag(self.fl, 0x200 + f): continue        # a wall that its flag has taken away
            pa, pb = h.read(pts + 4 * _h(e, 0), 4), h.read(pts + 4 * _h(e, 2), 4)
            out.append((_s16(_h(pa, 0)), _s16(_h(pa, 2)), _s16(_h(pb, 0)), _s16(_h(pb, 2))))
        return out

    def blocked(self):
        """an N x N grid of nodes (GRID units apart, at GRID / 2 + GRID k): 1 where the player can't stand"""
        key = (self.h.r32(WALLS), self.h.r32(WALLS + 4), bytes(self.fl[0x40:0x60]), self.emap)
        if self.cache.get('key') != key:
            self.cache.clear()
            self.cache['key'], self.cache['grid'] = key, self._static()
        g = bytearray(self.cache['grid'])
        for k in range(POOL_N):                                  # objects that block the walk (+97)
            a = POOL + k * OBJ
            q = self.obj(a)
            if not q['used'] or not q['b97'] or a == self.lobj: continue
            ox, oz = q['x'] / 65536, q['z'] / 65536
            for j in range(max(0, int((oz - OBJ_GAP) // GRID)), min(N, int((oz + OBJ_GAP) // GRID) + 1)):
                for i in range(max(0, int((ox - OBJ_GAP) // GRID)), min(N, int((ox + OBJ_GAP) // GRID) + 1)):
                    if math.hypot(i * GRID + GRID / 2 - ox, j * GRID + GRID / 2 - oz) < OBJ_GAP:
                        g[j * N + i] = 1
        return g

    def _static(self):
        """the walls (WALL_GAP around each) and the trigger cells, as blocked nodes"""
        g = bytearray(N * N)
        for ax, az, bx, bz in self.walls():
            lo_i, hi_i = max(0, int((min(ax, bx) - WALL_GAP) // GRID)), min(N - 1, int((max(ax, bx) + WALL_GAP) // GRID) + 1)
            lo_j, hi_j = max(0, int((min(az, bz) - WALL_GAP) // GRID)), min(N - 1, int((max(az, bz) + WALL_GAP) // GRID) + 1)
            dx, dz = bx - ax, bz - az
            ll = dx * dx + dz * dz
            for j in range(lo_j, hi_j + 1):
                pz = j * GRID + GRID / 2
                for i in range(lo_i, hi_i + 1):
                    px = i * GRID + GRID / 2
                    t = 0 if not ll else max(0.0, min(1.0, ((px - ax) * dx + (pz - az) * dz) / ll))
                    if math.hypot(px - ax - t * dx, pz - az - t * dz) <= WALL_GAP:
                        g[j * N + i] = 1
        for c in range(64 * 64):                                 # triggers the walk would note
            if self.emap[c] >> 4 in TRIGGERS:
                cx, cz = (c % 64) * 32 // GRID, (c // 64) * 32 // GRID
                for j in range(cz, cz + 32 // GRID):
                    for i in range(cx, cx + 32 // GRID):
                        g[j * N + i] = 1
        return bytes(g)

    def entries(self):
        """the scene's entry points whose flag holds (X008 0x06055A74: *0x0605E030, 16-byte rows {s16 entry (-1
        ended), s16 flag (-1 none, else while set), s16 x, y, z, angle, ...}): [(x, z)] whole units"""
        p, out = self.h.r32(0x0605E030), []
        if not 0x0605E000 <= p < 0x06068000: return out
        raw = self.h.read(p, 16 * 64)
        for k in range(64):
            if _h(raw, 16 * k) == 0xFFFF: break
            fl = _h(raw, 16 * k + 2)
            if fl == 0xFFFF or flag(self.fl, fl):
                out.append((_s16(_h(raw, 16 * k + 4)), _s16(_h(raw, 16 * k + 8))))
        return out

    def reach(self):
        """the nodes the player can walk to: breadth first (4 neighbours) from the leader's node and from each of the
        scene's entry points (where the game itself puts the player on arriving, X008 0x06055A74)"""
        if self._reach is None:
            self._blk = g = self.blocked()
            seen = bytearray(N * N)
            o = self.obj(self.lobj)
            q = deque()
            for x, z in [(o['x'] / 65536, o['z'] / 65536)] + self.entries():
                if not (0 <= x < MAP and 0 <= z < MAP): continue
                si, sj = int(x // GRID), int(z // GRID)
                if not seen[sj * N + si]:
                    seen[sj * N + si] = 1
                    q.append((si, sj))
            while q:
                i, j = q.popleft()
                for a, b in ((i + 1, j), (i - 1, j), (i, j + 1), (i, j - 1)):
                    if 0 <= a < N and 0 <= b < N and not seen[b * N + a] and not g[b * N + a]:
                        seen[b * N + a] = 1
                        q.append((a, b))
            self._reach = seen
        return self._reach

    def can_stand(self, x, z):
        """(whole units) a spot the player can walk to: on the map, reached, on no trigger, clear of walls, objects"""
        if not (GRID <= x < MAP - GRID and GRID <= z < MAP - GRID): return False
        r = self.reach()
        i, j = int(x // GRID), int(z // GRID)
        if not r[j * N + i] or self._blk[j * N + i]: return False      # the node itself (and so the spot's cell)
        if self.cell(int(x * 65536), int(z * 65536)) >> 4 in TRIGGERS: return False
        return True


def targets(h, room=None):
    """the current room's talk targets with their places: [{kind: 'actor' | 'cell', id, row, action, x, z (whole
    units; a cell's centre), cells (a cell target's cells: [(cx, cz)])}], actors by id, then cells by type and id"""
    r = room or Room(h)
    out, seen = [], set()
    if r.lead is None: return out
    for e in r.evs:                                              # talk rows: the first whose condition holds
        if e[1] & 15 or not cond(r.fl, e[3]): continue
        i = e[2] & 0xFF
        if i in seen or i == r.lead or i > 91 or not r.uo[i]: continue
        seen.add(i)
        q = r.obj(r.uo[i])
        x, z = q['x'] / 65536, q['z'] / 65536
        if not (0 <= x < MAP and 0 <= z < MAP): continue          # parked off the map (a cutscene's cast)
        out.append(dict(kind='actor', id=i, row=e[0], who=e[2], action=e[4], x=x, z=z))
    cells = {}
    for e in r.evs:                                              # examined cells
        k = e[1] & 15
        if k not in EXAMINED or (e[2] & 0xFF) > 15 or not cond(r.fl, e[3]): continue
        key = k << 4 | (e[2] & 0xFF)
        if key in cells: continue
        cs = [(c % 64, c // 64) for c in range(64 * 64) if r.emap[c] == key]
        if not cs: continue
        cells[key] = dict(kind='cell', id=key, row=e[0], who=e[2], action=e[4], cells=cs,
                          x=cs[0][0] * 32 + 16, z=cs[0][1] * 32 + 16)
    out += [cells[k] for k in sorted(cells)]
    return out


def name(t):
    return f'actor {t["id"]}' if t['kind'] == 'actor' else f'cell {t["id"]:02X}'


def _angles(first, need):
    """16 facings from first, by growing turn, those the row allows"""
    out = []
    for k in range(16):
        d = (k + 1) // 2 * (1 if k % 2 else -1) * 0x1000
        a = (first + d) & 0xFFFF
        if need is None or abs(_s16(a - need)) <= 0x1000:
            out.append(a)
    return out


def spot(h, t, room=None, why=None):
    """where the player stands for target t: (x, z whole units, facing, y 16.16, ground 16.16), or None; why (a dict)
    counts the reasons the candidate spots failed"""
    r = room or Room(h)
    lo = r.obj(r.lobj)
    need = t['who'] & 0xF000 if t['who'] & 0x800 else None
    why = {} if why is None else why
    def no(k):
        why[k] = why.get(k, 0) + 1
    if t['kind'] == 'actor':
        q = r.obj(r.uo[t['id']])
        tx, tz = q['x'] / 65536, q['z'] / 65536
        others = [(o['x'] / 65536, o['z'] / 65536) for o in (r.obj(POOL + k * OBJ) for k in range(POOL_N))
                  if o['used'] and o['b97'] and (o['x'], o['z']) not in ((q['x'], q['z']), (lo['x'], lo['z']))]
        for a in _angles((q['a'] + 0x8000) & 0xFFFF, need):      # in front of it first (the leader faces back)
            for d in (26, 32, 38, 44):
                dx, dz = ahead(a, d)
                x, z = round(tx - dx), round(tz - dz)
                if not r.can_stand(x, z):
                    no('unreachable'); continue
                fx, fz = x << 16, z << 16
                face = angle_to(q['x'] - fx, q['z'] - fz)
                if need is not None and abs(_s16(face - need)) > 0x17FF:
                    no('facing'); continue
                g = r.ground(fx, fz)
                y = lo['y'] + g - lo['g']
                if abs(q['y'] - y) > 0x2FFFFF:                     # 0x06056F20: heights within 48 units
                    no('height'); continue
                if any(math.hypot(x - ox, z - oz) < 20 for ox, oz in others):
                    no('crowded'); continue
                if r.talk_target(fx, y, fz, face) != t['id'] or not r.talkable(t['id'], face):
                    no('another nearer'); continue
                return x, z, face, y, g
        return None
    for cx, cz in t['cells']:
        mx, mz = cx * 32 + 16, cz * 32 + 16
        faces = [need] if need is not None else [0x0000, 0x4000, 0x8000, 0xC000]
        for a, l, d in [(a, l, d) for a in faces for l in (0, -8, 8) for d in (32, 28, 36, 24, 40)]:
            dx, dz = ahead(a, d)
            sx, sz = ahead((a + 0x4000) & 0xFFFF, l)                # l units to the side
            x, z = round(mx + sx - dx), round(mz + sz - dz)
            ex, ez = ahead(a, 32)                                   # the point 0x060558E4 examines, 2 units in
            if any((int((x + ex + u) // 32), int((z + ez + v) // 32)) != (cx, cz) for u in (-2, 2) for v in (-2, 2)):
                continue
            if not r.can_stand(x, z):
                no('unreachable'); continue
            fx, fz = x << 16, z << 16
            g = r.ground(fx, fz)
            y = lo['y'] + g - lo['g']
            m = r.talk_target(fx, y, fz, a)
            if m != -1 and r.talkable(m, a):                        # confirm would talk to someone instead
                no('someone in reach'); continue
            if find_event(r.evs, r.fl, t['id'] >> 4, t['id'] & 15, a) is None:
                no('facing'); continue
            return x, z, a, y, g
    return None


def place(h, t, room=None, why=None):
    """the player put beside target t facing it, as the game would (see the module's notes); the spot, or None"""
    r = room or Room(h)
    s = spot(h, t, r, why)
    if s is None: return None
    x, z, a, y, g = s
    fx, fz = x << 16, z << 16
    pos = b''.join((v & 0xFFFFFFFF).to_bytes(4, 'big') for v in (fx, y, fz))
    follow = [POOL + k * OBJ for k in range(POOL_N) if r.obj(POOL + k * OBJ)['used']
              and r.obj(POOL + k * OBJ)['follow'] == r.lobj and h.r32(POOL + k * OBJ) == FOLLOW_SCRIPT]
    for o in [r.lobj] + follow:
        h.write(o + 12, pos)                                       # X005 0x0603EBAC: the place,
        h.write(o + 40, bytes(12))                                 # no motion,
        h.write(o + 60, bytes.fromhex('80000000') * 3)             # no target
    h.write(r.lobj + 8, a.to_bytes(2, 'big'))                      # the facing
    h.write(r.lobj + 80, (g & 0xFFFFFFFF).to_bytes(4, 'big'))      # the ground under it (y moved with it)
    h.write(r.gs + 28, pos)                                        # as an arrival (0x06055A74) or a save leaves
    h.write(r.gs + 40, a.to_bytes(2, 'big'))
    return s


class Visit:
    """step()'s state for one run (a fresh one per run: the original's and the hybrid's)"""

    def __init__(self):
        self.phase = 'wait'            # wait, next, settle, talk, auto
        self.queue, self.target, self.room_key = [], None, None
        self.placed = 0                # targets placed in this pass
        self.idle = 0                  # frames the field loop has idled in a row
        self.t0 = 0                    # the frame the current press (or placement) started
        self.held, self.rest, self.button, self.last_tap = 0, 0, None, -999
        self.spin, self.menu = None, -999
        self.busy, self.tries = False, 0
        self.got = set()               # the region words the press led to: 5 talk, 6 examine, 2 the field menu
        self.down = False              # the talk button was down in the last frame
        self.blind = 0                 # taps in this target with nothing recognised (the first confirms)
        self.talk_b, self.back_b = 'R', 'A'   # buttons() when a room's visit starts
        self.passes = 0
        self.cache = {}                # Room's raster of walls and triggers
        self.log = []                  # (frame, target, what[, frames])

    def summary(self):
        done = [x for x in self.log if x[2] in ('talked', 'examined')]
        other = [x for x in self.log if x[2] in ('menu', 'busy')]
        skipped = [x for x in self.log if x[2].startswith('skipped')]
        none = any(x[2] == 'no targets' for x in self.log)
        return (f'{len(done)} talks and examinations ({len({x[1] for x in done})} targets), {len(other)} presses '
                f'that reached neither, {len(skipped)} skipped ({len({x[1] for x in skipped})} targets)'
                + ('; a room without talk targets' if none else '') + ('' if self.log else '; the field never idled'))


def _auto(f):
    """lockstep.py --auto's taps"""
    return {PAD['B']} if f % 20 in range(10, 13) else set()


def _room_key(h):
    gs = h.r32(GS_PTR)
    return (h.r16(gs + 0x10) if 0x06000000 <= gs < 0x06100000 else None), h.r32(EVENTS_PTR)


def _next(h, f, st):
    """the next target placed (phase settle), or phase auto when there is none to place"""
    key = _room_key(h)
    if key != st.room_key:
        st.room_key, st.queue, st.placed, st.passes = key, [], 0, 0
    room = Room(h, st.cache)
    st.talk_b, st.back_b = buttons(h)
    while True:
        if not st.queue:
            if st.passes and not st.placed:                         # a whole pass placed nobody
                st.log.append((f, '-', 'nobody to place'))
                st.phase = 'auto'
                return
            st.queue = targets(h, room)
            st.passes += 1
            st.placed = 0
            if not st.queue:
                st.log.append((f, '-', 'no targets'))
                st.phase = 'auto'
                return
        t = st.queue.pop(0)
        now = {name(x): x for x in targets(h, room)}                # the row may have changed or gone since
        if name(t) not in now:
            st.log.append((f, name(t), 'skipped: gone'))
            continue
        t = now[name(t)]
        s = place(h, t, room)
        if s is None:
            st.log.append((f, name(t), 'skipped: no spot'))
            continue
        st.placed += 1
        st.log.append((f, name(t), f'placed at {s[0]},{s[1]} facing {s[2]:04X}'))
        st.target, st.phase, st.t0, st.busy, st.tries, st.idle, st.got = t, 'settle', f, False, 0, 0, set()
        st.down, st.blind = False, 0
        return


def step(h, f, st):
    """the input for frame f (h.buttons set and returned; a placement written); once a frame before h.run(1)"""
    spin = h.r32(SPIN_T)
    if st.spin is not None and spin != st.spin and spin <= 9:     # X021's icon menu waits for the pad
        st.menu = f
    st.spin = spin
    idle = is_idle(h)
    if st.phase == 'auto' and idle and _room_key(h) != st.room_key:
        st.phase, st.idle = 'wait', 0                               # another room: visit it too
    if st.phase in ('wait', 'auto'):
        st.held = st.rest = 0
        if st.phase == 'wait' and idle:
            st.idle += 1
            btn = set()
            if st.idle >= IDLE_FRAMES:
                _next(h, f, st)
                if st.phase == 'auto': btn = _auto(f)
        else:
            st.idle = 0
            btn = _auto(f)
        h.buttons = btn
        return btn
    hold = False
    if st.phase == 'settle':
        btn = set()
        if f - st.t0 >= SETTLE:
            st.phase, st.t0 = 'talk', f
            st.button, st.held, st.rest, st.last_tap = PAD[st.talk_b], TAP_HOLD, TAP_REST, f
    else:                                                           # talk
        free = not st.held and not st.rest
        if not idle:
            st.busy, st.idle = True, 0
            r = h.r32(REGIONS_PTR)
            if 0x06000000 <= r < 0x06100000:
                w = h.read(r, 28)
                st.got |= {k for k in (2, 5, 6) if _w(w, 4 * k)}
        else:
            st.idle += 1
        if idle and st.busy and st.idle >= IDLE_FRAMES and free:
            what = 'talked' if 5 in st.got else 'examined' if 6 in st.got else 'menu' if 2 in st.got else 'busy'
            st.log.append((f, name(st.target), what, f - st.t0))
            _next(h, f, st)
            if st.phase == 'auto':
                h.buttons = _auto(f)
                return h.buttons
            h.buttons = set()
            return h.buttons
        if idle and not st.busy and free and f - st.t0 > RETRY_AFTER:
            st.tries += 1
            if st.tries > 2:
                st.log.append((f, name(st.target), 'skipped: nothing happened'))
                _next(h, f, st)
                h.buttons = _auto(f) if st.phase == 'auto' else set()
                return h.buttons
            st.t0 = f
            st.button, st.held, st.rest, st.last_tap = PAD[st.talk_b], TAP_HOLD, TAP_REST, f
        elif not idle and free:
            k = f - st.t0
            b = None
            if k > GIVE_UP:
                st.log.append((f, name(st.target), 'skipped: given up'))
                st.phase = 'auto'
                h.buttons = _auto(f)
                return h.buttons
            ts = text_state(h)
            if f - st.menu <= 2 or k > CANCEL_AFTER:
                b = st.back_b                                       # an icon menu: back out
            elif ts == 'wait':
                if not st.down: b = st.talk_b                       # a page done: released a frame, then pressed
            elif ts == 'typing':
                hold = True                                         # held, the text types every frame
            elif f - st.last_tap > BLIND_AFTER:                 # nothing known waits: confirm, then cancel
                st.blind += 1
                b = st.talk_b if st.blind == 1 else st.back_b
            if b:
                st.button, st.held, st.rest, st.last_tap = PAD[b], TAP_HOLD, TAP_REST, f
        btn = set()
    if st.held:
        st.held -= 1
        btn = {st.button}
    elif st.rest:
        st.rest -= 1
    elif hold:
        btn, st.last_tap = {PAD[st.talk_b]}, f
    st.down = PAD[st.talk_b] in btn
    h.buttons = btn
    return btn
