"""First-person view in the field (OPT_FIRST_PERSON_VIEW, decomp/include/first_person_view.h; phase 1, 4 Dec 2026) in real play, in
Beetle, on an all-in-one Definitive image built with the switch: one of the owner's saves (Work/saves) is the only file in the internal
backup RAM and is loaded through Gabriel's room (emu/blacksmith_play.py's boot), the field settles, then the pad as a player would:

  toggle on   Saturn B held (RetroPad A) and Saturn Y pressed (RetroPad X): FPV_STATE 0x5A, FPV_ACTIVE 1, the eye at the leader's
              place FPV_EYE up, the yaw not turned back by Y
  forward     D-pad up: the leader's way = the view's yaw
  sideways    D-pad right: the leader's way = the yaw + 90 degrees, its facing (+8) = the yaw
  turn        Saturn R / L (RetroPad R2 / L2): the yaw turns
  draw        SGL's polygon count (0x060FFC74) over 60 frames, a state and its VDP1 command list (not the picture alone)
  talk        SYNTHETIC place: the leader put beside the room's first talk target (emu/npc_visit.py place(): a spot the walk
              reaches), then the view turned to it with R / L and the talk button pressed: a text opens
  door        SYNTHETIC place: the leader put 48-112 units from an exit cell (event map type 1) with a clear way, the view turned
              to it with R / L, up held until the scene changes; then FPV_STATE kept and FPV_ACTIVE back once the field is idle
  toggle off  B held + Y: the normal camera back (512 units from its point)
  B alone     B tapped in the field: nothing opens (region words, text)
Phase 2 (the owner's FP1-FP3, round 89): a save loaded indoors (data/first_person_view_scenes.csv) checks that B held + Y does
nothing there, then goes out through exits (SYNTHETIC places) to a town or outdoor map first; a door into an indoor scene checks
first person suspended with the wish kept, B + Y doing nothing, then back out and resumed; the sky (SGL's VDP2 0xAC copy per line)
on while first person is in force; a talk keeps first person (FPV_ACTIVE 2) and the yaw the whole time the text is up.
Each frame FPV_ACTIVE and the flags 0x103 / 0x116 / 0x10C-0x10D are logged; the suspensions seen (a cutscene, a scripted camera)
are listed with whether first person came back after them.

    python -I emu/fpv_play.py IMAGE.cue OUT --bram SAVES --file NAME [--frames N] [--skip talk,door]

Writes OUT/report.txt, OUT/*.png (labelled), OUT/*.state; exit 1 when a check fails."""
import os, sys, struct, argparse, math, csv
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import one_room_play as OR                                 # noqa: E402
import config_page_play as C                               # noqa: E402
import save_stages_play as P                               # noqa: E402
import save_unified as U                                   # noqa: E402
from sf3save import decode                                 # noqa: E402
import npc_visit as NV                                     # noqa: E402
from pd_combat_test import vdp1_commands                   # noqa: E402

GSP, FLAGS = 0x0602A054, 0x06030FA0
CAM_POS, CAM_AT, CAM_YAW, CAM_TARGET = 0x06023AE0, 0x06023AD0, 0x060418C2, 0x06041880
FPV_STATE, FPV_ACTIVE, FPV_ON, FPV_EYE, FPV_BACK = 0x060FC442, 0x060FC443, 0x5A, 32, 8   # FPV_BACK: 256 >> FPV_BACK_SHIFT
SGL_COUNT, SGL_LIMIT = 0x060FFC74, 0x060FFC88       # polygons in the high half, vertices in the low
CAM_BLOCK = 0x0603CA80
FPV_TALK, FPV_YAW = 2, 0x060FC4FE                   # (FP3) FPV_ACTIVE during a message talk; the yaw held through it
SKY_REG, SKY_ON = 0x060FFD6C, 0x92F2CF00            # (FP2) SGL's copy of VDP2 0xAC: the per-line back screen of x003_fp_sky
BANKS = {0xF331: 0, 0xF310: 1, 0xF321: 2, 0xF332: 3}    # a save's word -> the bank its scenes are numbered in (banks.h)


def outdoor_table():
    """(FP1) data/first_person_view_scenes.csv: (bank, scene) -> 'outdoor' / 'indoor', and how it was classed"""
    p = os.path.join(HERE, '..', 'data', 'first_person_view_scenes.csv')
    return {(int(r['bank']), int(r['scene'])): (r['kind'], r['map'], r['reason']) for r in csv.DictReader(open(p, encoding='utf-8'))}


def s16(v): return ((v + 0x8000) & 0xFFFF) - 0x8000
def s32(v): return v - (1 << 32) if v & 0x80000000 else v


class FP:
    def __init__(self, a):
        f = next((f for f in U.bram_files(open(a.bram, 'rb').read()) if f['name'] == a.file), None)
        if not f: sys.exit(f'{a.file}: not in {a.bram}')
        data, _ = decode(f['data'])
        self.a, self.lines, self.fails, self.k = a, [], 0, 0
        os.makedirs(a.out, exist_ok=True)
        a.cue, a.frames_ = os.path.abspath(a.image), a.frames
        C.OUT = a.out
        raw = P.bram_image([(f['name'].encode(), f['comment'], f['date'], data)])
        self.p = OR.Play(a, 'fpv', raw=raw)
        self.h = self.p.h
        self.scene = struct.unpack_from('>h', data, 12 + 0x10)[0]
        self.word = struct.unpack_from('>I', data, 8)[0]
        self.bank, self.kinds = BANKS.get(self.word & 0xFFFF, 0), outdoor_table()
        self.log, self.last = [], None                       # (frame, active, flags) changes
        self.frame = 0
        self.say(f'real-play save: the owner\'s {a.file} from {os.path.basename(a.bram)} (word {self.word:#x}, scene {self.scene}), '
                 f'the only file in the internal backup RAM')

    # ---- report ----------------------------------------------------------------------------------------------------
    def say(self, t):
        self.lines.append(t); print(t, flush=True)

    def check(self, ok, t):
        self.say(('PASS ' if ok else 'FAIL ') + t)
        if not ok: self.fails += 1
        return ok

    def shot(self, n):
        try: self.h.screenshot(os.path.join(self.a.out, f'{self.a.tag}_{self.k:02d}_{n}.png'))
        except Exception: pass
        self.k += 1

    # ---- memory ----------------------------------------------------------------------------------------------------
    def gs(self): return self.h.r32(GSP)
    def flag(self, n): return self.h.read(FLAGS + (n >> 3), 1)[0] >> (n & 7) & 1
    def state(self): return self.h.read(FPV_STATE, 2)
    def yaw(self): return self.h.r16(CAM_YAW)
    def vec(self, a): return [s32(self.h.r32(a + 4 * k)) / 65536 for k in range(3)]

    def lead(self):
        u, o = NV.leader(self.h)
        if not o or not 0x06000000 <= o < 0x06100000: return None
        return dict(o=o, x=s32(self.h.r32(o + 12)) / 65536, y=s32(self.h.r32(o + 16)) / 65536, z=s32(self.h.r32(o + 20)) / 65536,
                    face=self.h.r16(o + 8))

    def where(self):
        return self.p.where()

    def kind(self):
        """(FP1) the current scene's class: ('outdoor' | 'indoor', map, reason)"""
        w = self.where()
        return self.kinds.get((self.bank, w[1] if w else -1), ('?', '?', 'not in the table'))

    def outside(self): return self.kind()[0] == 'outdoor'

    def sky(self):
        """(FP2) the back screen per line (x003_fp_sky's table in force)"""
        return self.h.r32(SKY_REG) == SKY_ON

    # ---- driving ---------------------------------------------------------------------------------------------------
    def run(self, n, b=()):
        for _ in range(n):
            self.p.r.run(1, b); self.frame += 1
            act = self.h.read(FPV_ACTIVE, 1)[0]
            fl = (self.flag(0x103), self.flag(0x116), self.flag(0x10C) | self.flag(0x10D))
            w = self.where()
            key = (act, fl, w[1] if w else None)
            if key != self.last:
                self.log.append((self.frame, act, fl, w[1] if w else None, self.h.read(FPV_STATE, 1)[0]))
                self.last = key

    def tap(self, b, rest=14):
        self.run(3, b if isinstance(b, tuple) else (b,)); self.run(rest)

    def combo(self):
        """Saturn B held (RetroPad A), Saturn Y pressed during it (RetroPad X), then both let go"""
        self.run(4, ('A',)); self.run(4, ('A', 'X')); self.run(4, ('A',)); self.run(12)

    def boot(self):
        p = self.p
        if p.boot_to_room() is None: self.say('NOT LOADED: no Gabriel room'); return False
        OR.to_menu(p); p.run(60)
        if (self.word >> 4) & 0xFFF != 0x33:                   # the cursor is on Load only when S3's saves exist (one_room_play load2)
            p.run(2, ('LEFT',))
        p.run(40)
        p.r.shot('menu_load')
        p.tap('B', 60)
        for t in range(self.a.frames_):
            p.step(('B',) if t % 40 in range(20, 24) else ())
            w = p.where()
            if w and w[1] == self.scene and not p.in_room() and t > 200:
                self.say(f'frame {t}: the file\'s scene {self.scene} (entry {w[2]})'); p.run(300); return True
        self.say(f'NOT LOADED: scene {self.scene} not reached ({self.where()})'); self.shot('not_loaded')
        return False

    def settle(self, frames=4000, need=30):
        """texts typed / turned with the talk button until the field loop idles `need` frames in a row"""
        talk, _ = NV.buttons(self.h)
        idle = blind = 0
        for f in range(frames):
            u, o = NV.leader(self.h)
            if o and not 0x06000000 <= o < 0x06100000:      # (fpv2) the leader's record mid-change (a scene change): not yet
                idle = 0; self.run(1); continue
            if NV.is_idle(self.h) or (o and self.h.r32(o) == NV.WALK_SCRIPT and NV.text_state(self.h) is None
                                      and not self.flag(0x116) and not self.flag(0x104)):
                idle += 1
                if idle >= need: return f
                self.run(1)
                continue
            idle = 0
            spin = self.h.r32(NV.SPIN_T)
            if spin != getattr(self, '_spin', None) and spin <= 9 and getattr(self, '_spin', None) is not None:
                self._spin = spin                   # (fpv2) X021's icon menu waits (a yes / no question): confirm, the first choice
                self.tap(talk, 8); self._spin = self.h.r32(NV.SPIN_T); continue
            self._spin = spin
            st = NV.text_state(self.h)
            blind = blind + 1 if st is None else 0
            if st == 'typing': self.run(1, (talk,))
            elif st == 'wait': self.tap(talk, 4)
            elif blind >= 60:                       # (fpv2) nothing typing, not idle: a yes / no question waits (S3 scene 70's)
                self.tap(talk, 8); blind = -60          # the talk button (Saturn C) answers it with its first choice
            else: self.run(1)
        return None

    def turn_to(self, a, limit=200):
        for f in range(limit):
            d = s16(a - self.h.r16(self.h.r32(CAM_BLOCK) + 2))     # the camera block's yaw (the one R / L move; the view eases to it)
            if abs(d) <= 0x200: break
            self.run(1, ('R2',) if d > 0 else ('L2',))
        self.run(12)
        return s16(a - self.yaw())

    def polys(self, tag, n=60):
        mx, lim = 0, self.h.r32(SGL_LIMIT) >> 16
        for _ in range(n):
            self.run(1); mx = max(mx, self.h.r32(SGL_COUNT) >> 16)
        st = os.path.join(self.a.out, f'{self.a.tag}_{tag}.state')
        self.h.save_state(st)
        cmds = vdp1_commands(st)
        kinds = {}
        for c in cmds:
            k = c[0] & 0xF
            kinds[k] = kinds.get(k, 0) + 1
        self.say(f'  draw ({tag}): SGL polygon count up to {mx} of its limit {lim} over {n} frames; the state\'s VDP1 list {len(cmds)} '
                 f'commands (by kind: {dict(sorted(kinds.items()))}: 0 normal, 1 scaled, 2 distorted sprites, 4 polygons, 5 polylines, 6 lines)')
        return mx, len(cmds)

    def walls_near(self, x, z):
        """the distance from (x, z) to the nearest wall line of the room's walk walls (X006 export 7, npc_visit.Room.walls)"""
        best = None
        for ax, az, bx, bz in NV.Room(self.h).walls():
            vx, vz = bx - ax, bz - az
            ll = vx * vx + vz * vz
            t = 0 if not ll else max(0.0, min(1.0, ((x - ax) * vx + (z - az) * vz) / ll))
            d = math.hypot(x - ax - t * vx, z - az - t * vz)
            best = d if best is None or d < best else best
        return best

    def eye_ok(self, t):
        """the eye FPV_BACK units behind the leader's feet point against the look (fpv2: FPV_BACK_SHIFT), FPV_EYE up, looking
        along the yaw; the nearest walk wall from the leader and from the eye reported"""
        lo, e, at = self.lead(), self.vec(CAM_POS), self.vec(CAM_AT)
        if lo is None: return self.check(False, f'{t}: no leader in the field (scene {self.where()})')
        look = NV.angle_to(at[0] - e[0], at[2] - e[2])
        bx, bz = NV.ahead(look, -FPV_BACK)
        dx, dy, dz = e[0] - lo['x'], e[1] - lo['y'], e[2] - lo['z']
        wl, we = self.walls_near(lo['x'], lo['z']), self.walls_near(e[0], e[2])
        walls = f'; nearest wall from the leader {wl:.1f}, from the eye {we:.1f} units' if wl is not None else '; no walk walls'
        return self.check(abs(dx - bx) < 1 and abs(dz - bz) < 1 and abs(dy + FPV_EYE) < 1 and abs(s16(look - self.yaw())) < 0x100,
                          f'{t}: the eye ({dx:+.1f}, {dy:+.1f}, {dz:+.1f}) from the leader\'s feet (want {bx:+.1f}, -{FPV_EYE}, {bz:+.1f}: '
                          f'{FPV_BACK} behind), looking {look:#06x} along the yaw {self.yaw():#06x}{walls}')

    # ---- cases -----------------------------------------------------------------------------------------------------
    def walk(self, pad, n, want, t):
        """the leader's step with the pad held n frames: its way checked against want; None when it left the room (an exit
        stepped on: fpv2 fixed the crash there, the settle now waits while the leader's record is mid-change)"""
        a = self.lead()
        if a is None: self.settle(4000, 30); a = self.lead()
        w0 = self.where()
        self.run(n, (pad,))
        b = self.lead()
        if not b or b['o'] != a['o'] or (self.where() or (0, 0, 0))[1:3] != (w0 or (0, 0, 0))[1:3]:
            self.say(f'  {t}: the leader left the room (an exit stepped on): scene {self.where()}'); self.shot('left_room'); self.settle(4000, 30)
            self.say(f'  settled in scene {self.where()}, first person {self.h.read(FPV_ACTIVE, 1)[0]} (wish {self.state()[0]:#04x})')
            return None
        dx, dz = b['x'] - a['x'], b['z'] - a['z']
        dist = math.hypot(dx, dz)
        way = NV.angle_to(dx, dz)
        ok = dist > 8 and abs(s16(way - want)) < 0x800
        self.check(ok, f'{t}: the leader went {dist:.0f} units at {way:#06x} (want {want:#06x}, the yaw {self.yaw():#06x}'
                       f'{" + 0x4000" if want != self.yaw() else ""}); its facing {b["face"]:#06x}')
        return b

    def talk(self):
        h = self.h
        room = NV.Room(h)
        ts = [t for t in NV.targets(h, room) if t['kind'] == 'actor'] + [t for t in NV.targets(h, room) if t['kind'] == 'cell']
        talk, _ = NV.buttons(h)
        for t in ts[:6]:
            s = NV.place(h, t, NV.Room(h))
            if s is None: continue
            self.say(f'  SYNTHETIC place: the leader put at ({s[0]}, {s[1]}) facing {s[2]:#06x} for {NV.name(t)} (a spot the walk reaches)')
            self.run(4)
            left = self.turn_to(s[2])
            lo = self.lead()
            self.say(f'  the view turned with R / L to {self.yaw():#06x} ({left:+d} off); the leader faces {lo["face"]:#06x}')
            self.shot(f'talk_facing_{NV.name(t).replace(" ", "")}')
            ao = NV.Room(h).uo[t['id']] if t['kind'] == 'actor' else 0
            af0 = h.r16(ao + 8) if ao else None
            self.run(3, (talk,))
            got, act = None, []
            for f in range(120):
                self.run(1); act.append(h.read(FPV_ACTIVE, 1)[0])
                if NV.text_state(h) is not None: got = f; break
            if got is None:
                self.say(f'  {NV.name(t)}: no text in 120 frames; next target'); self.settle(600, 15); continue
            y0 = self.yaw()
            for f in range(40):
                self.run(1); act.append(h.read(FPV_ACTIVE, 1)[0])
            self.shot('talk_text')
            win = NV.text_state(h)
            seen, afs = set(), set()
            ys = []
            while NV.text_state(h) is not None and len(ys) < 3000:      # the talk turned as a player would, FPV_ACTIVE each frame
                st = NV.text_state(h)
                if st == 'typing': self.run(1, (talk,))
                elif st == 'wait': self.run(3, (talk,)); self.run(4)
                else: self.run(1)
                seen.add(h.read(FPV_ACTIVE, 1)[0]); ys.append(self.yaw())
                if ao: afs.add(h.r16(ao + 8))
            self.say(f'  talk: FPV_ACTIVE seen while the text was up {sorted(seen | set(act[got:]))} (2 = FPV_TALK), the yaw '
                     f'{y0:#06x} -> {min(ys, default=y0):#06x}..{max(ys, default=y0):#06x}')
            if ao:
                to_me = NV.angle_to(lo['x'] - t['x'], lo['z'] - t['z'])
                self.say(f'  talk: {NV.name(t)} faced {af0:#06x} before the talk, {sorted(hex(a) for a in afs)} during it '
                         f'(the way to the leader {to_me:#06x}); the game turns an actor whose static entry +22 is 0 or 1 (x008_talk)')
            f = self.settle(3000, 20)
            self.run(10)
            during = seen | set(act[got:])
            self.check(win is not None and 0 not in during and FPV_TALK in during and all(abs(s16(y - y0)) < 0x100 for y in ys),
                       f'talk (FP3): {NV.name(t)} answered {got} frames after the talk button, its text window up ({win}); first person '
                       f'kept the whole talk (FPV_ACTIVE {sorted(during)}), the view held at {y0:#06x}')
            self.check(h.read(FPV_ACTIVE, 1)[0] == 1 and abs(s16(self.yaw() - y0)) < 0x100,
                       f'talk over (idle at {f}): first person in force ({h.read(FPV_ACTIVE, 1)[0]}), the yaw {self.yaw():#06x}')
            return True
        return self.check(False, 'talk: no target answered')

    def spots(self, kind):
        """SYNTHETIC places 48-112 units from an event map cell of type kind (1 exit, 2 step-on) with a clear way to it (no
        other trigger cell on the way), nearest cells first: (x, z, distance, the angle to the cell, cell x, cell z)"""
        r = NV.Room(self.h)
        lo = self.lead()
        if lo is None: return                    # no leader in the field (a battle)
        cells = sorted({(c % 64, c // 64) for c in range(64 * 64) if r.emap[c] >> 4 == kind},
                       key=lambda c: math.hypot(c[0] * 32 + 16 - lo['x'], c[1] * 32 + 16 - lo['z']))
        for cx, cz in cells[:40]:
            mx, mz = cx * 32 + 16, cz * 32 + 16
            for d in (64, 48, 80, 96, 112):
                for k in range(16):
                    a = k * 0x1000
                    dx, dz = NV.ahead(a, d)
                    x, z = round(mx - dx), round(mz - dz)
                    if not all(r.can_stand(round(x + dx * q / 8), round(z + dz * q / 8)) or
                               (int((x + dx * q / 8) // 32), int((z + dz * q / 8) // 32)) == (cx, cz) for q in range(0, 7)):
                        continue
                    if any(r.emap[int((z + dz * q / 8) // 32) * 64 + int((x + dx * q / 8) // 32)] >> 4 in (1, 2) for q in range(0, 5)):
                        continue
                    yield x, z, d, a, cx, cz
                    r = NV.Room(self.h)

    def put(self, x, z):
        """SYNTHETIC: the leader (and its followers) put at (x, z) on the ground there, still"""
        h, r = self.h, NV.Room(self.h)
        fx, fz = x << 16, z << 16
        g = r.ground(fx, fz)
        y = r.obj(r.lobj)['y'] + g - r.obj(r.lobj)['g']
        pos = b''.join((v & 0xFFFFFFFF).to_bytes(4, 'big') for v in (fx, y, fz))
        follow = [NV.POOL + q * NV.OBJ for q in range(NV.POOL_N) if r.obj(NV.POOL + q * NV.OBJ)['used']
                  and r.obj(NV.POOL + q * NV.OBJ)['follow'] == r.lobj and h.r32(NV.POOL + q * NV.OBJ) == NV.FOLLOW_SCRIPT]
        for o in [r.lobj] + follow:
            h.write(o + 12, pos); h.write(o + 40, bytes(12)); h.write(o + 60, bytes.fromhex('80000000') * 3)
        h.write(r.lobj + 80, (g & 0xFFFFFFFF).to_bytes(4, 'big'))

    def door(self):
        h = self.h
        w0 = self.where()
        n = 0
        for x, z, d, a, cx, cz in self.spots(1):
            n += 1
            if n > 12: break
            self.put(x, z)
            self.say(f'  SYNTHETIC place: the leader put at ({x}, {z}), {d} units from the exit cell ({cx}, {cz}), the way clear')
            self.run(4)
            left = self.turn_to(a)
            self.shot('door_ahead')
            self.say(f'  the view turned with R / L to {self.yaw():#06x} ({left:+d} off the way to the door)')
            if n == 1:                               # (fpv2) the black door picture: the same view from further back
                self.door_look(a)
            for f in range(240):
                self.run(1, ('UP',))
                w = self.where()
                if w and w0 and w[1:3] != w0[1:3]: break
            w = self.where()
            if not (w and w0 and w[1:3] != w0[1:3]):
                self.say(f'  up held 240 frames: still scene {w[1:3] if w else None}; another spot'); self.run(10)
                continue
            self.say(f'  frame {self.frame}: scene {w0[1]}.{w0[2]} -> {w[1]}.{w[2]} through the door')
            f = self.settle(4000, 30)
            self.run(20)
            self.shot('after_door')
            st, act, k = self.state(), h.read(FPV_ACTIVE, 1)[0], self.kind()
            if self.flag(0x103):                     # the exit started a battle: first person off there, the wish kept
                return self.check(act == 0 and st[0] == FPV_ON, f'door: the exit started a battle (scene {self.where()}): first person '
                                  f'off in battle ({act}), the wish kept ({st[0]:#04x})')
            if k[0] == 'indoor':                     # (FP1) indoors: suspended, the wish kept; then back out
                self.check(st[0] == FPV_ON and act == 0 and f is not None and not self.sky(),
                           f'door into an indoor scene ({k[1]}, {k[2]}; idle at {f}): first person suspended ({act}), the wish kept '
                           f'({st[0]:#04x}), no sky ({h.r32(SKY_REG):#010x})')
                self.combo()
                self.check(self.state()[0] == FPV_ON and h.read(FPV_ACTIVE, 1)[0] == 0,
                           f'indoors B held + Y does nothing: the wish {self.state()[0]:#04x}, active {h.read(FPV_ACTIVE, 1)[0]}')
                self.shot('indoor_suspended')
                if self.through_exit(want='outdoor'):
                    act = h.read(FPV_ACTIVE, 1)[0]
                    self.shot('outdoor_again')
                    self.check(act == 1 and self.state()[0] == FPV_ON and self.sky(),
                               f'back outdoors ({self.kind()[1]}): first person resumed ({act}), the sky on ({h.r32(SKY_REG):#010x})')
                    if act: self.eye_ok('outdoors again')
                return True
            self.check(st[0] == FPV_ON and act == 1 and f is not None,
                       f'door: after the room change to {k[1]} ({k[0]}, {k[2]}; idle at {f}) the wish kept ({st[0]:#04x}) and first person in force ({act})')
            if act: self.eye_ok('door')
            return True
        return self.check(False, 'door: no exit reached' if n else 'door: no exit cell with a clear way in the event map')

    def door_look(self, a):
        """(fpv2) what the view facing a door holds: the polygons drawn, a state, then down held (the leader backs away, the
        view kept) and the same again, so a doorway seen from close by can be told from one seen with its frame around it"""
        self.polys('door_ahead')
        lo = self.lead()
        self.run(24, ('DOWN',)); self.run(8)
        b = self.lead()
        self.say(f'  backed {math.hypot(b["x"] - lo["x"], b["z"] - lo["z"]):.0f} units from the door, the yaw {self.yaw():#06x}')
        self.shot('door_ahead_backed')
        self.polys('door_ahead_backed')
        self.turn_to(a)

    def through_exit(self, want=None, tries=12):
        """(FP1) SYNTHETIC place before an exit cell, the view turned to it, up held into it, the field settled; with want, exits
        until the scene's class is want (up to three rooms). True when the class (or any room change) was reached"""
        for room in range(3):
            w0, n, moved = self.where(), 0, False
            for x, z, d, a, cx, cz in [*self.spots(1)][:tries] + [*self.spots(2)][:6]:   # exits, then step-on cells (S1 scene 44's
                n += 1                                                                      # church has no exit cell)
                self.put(x, z)
                self.run(4)
                self.turn_to(a)
                for f in range(240):
                    self.run(1, ('UP',))
                    w = self.where()
                    if w and w0 and w[1:3] != w0[1:3]: break
                w = self.where()
                if not (w and w0 and w[1:3] != w0[1:3]): self.run(10); continue
                self.settle(4000, 30); self.run(20)
                self.say(f'  SYNTHETIC place ({x}, {z}) {d} units from the exit cell ({cx}, {cz}): scene {w0[1]} -> {self.where()[1]} '
                         f'({self.kind()[0]}: {self.kind()[1]}, {self.kind()[2]})')
                moved = True
                break
            if not moved: return self.check(False, f'exit: no exit reached from scene {w0[1] if w0 else None}')
            if want is None or self.kind()[0] == want: return True
        return self.check(False, f'exit: no {want} scene within three rooms')

    def event(self):
        """a step-on cell (event map type 2): SYNTHETIC place before it, up held onto it; what the game runs there (a story
        event: flag 0x116 with 0x104, a scripted camera 0x10C / 0x10D, texts) is logged with FPV_ACTIVE frame by frame, and
        first person must be back once the field idles"""
        h = self.h
        n = 0
        for x, z, d, a, cx, cz in self.spots(2):
            n += 1
            if n > 12: break
            self.put(x, z)
            self.say(f'  SYNTHETIC place: the leader put at ({x}, {z}), {d} units from the step-on cell ({cx}, {cz}), the way clear')
            self.run(4)
            self.turn_to(a)
            k0 = len(self.log)
            hit = None
            for f in range(240):
                self.run(1, ('UP',))
                if self.flag(0x104) or self.flag(0x116) or self.flag(0x10C) or self.flag(0x10D): hit = f; break
            if hit is None:
                self.say('  up held 240 frames: nothing ran; another cell'); self.run(10); continue
            self.say(f'  frame {self.frame}: the step-on cell ran something (0x104 {self.flag(0x104)}, 0x116 {self.flag(0x116)}, '
                     f'scripted camera {self.flag(0x10C) | self.flag(0x10D)}), FPV_ACTIVE {h.read(FPV_ACTIVE, 1)[0]}')
            sus = None
            for f in range(400):
                self.run(1)
                if sus is None and not h.read(FPV_ACTIVE, 1)[0] and (self.flag(0x116) or self.flag(0x10C) or self.flag(0x10D)):
                    sus = self.frame; self.shot('event_suspended')
                if NV.text_state(h) is not None: break
            f = self.settle(6000, 30)
            self.run(20)
            self.shot('after_event')
            act = h.read(FPV_ACTIVE, 1)[0]
            seen = self.log[k0:]
            inside = self.kind()[0] == 'indoor'
            if inside: self.say(f'  the event took the party indoors: scene {self.where()[1]} ({self.kind()[1]}, {self.kind()[2]})')
            self.say('  during the event (frame, active, flags 0x103/0x116/scripted camera, scene):')
            for fr, ac, fl, sc, st in seen[:30]:
                self.say(f'    {fr}: active {ac}, flags {fl}, scene {sc}')
            self.check(f is not None and act == (0 if inside else 1) and self.state()[0] == FPV_ON,
                       f'event: {"suspended at frame " + str(sus) if sus else "no suspension seen"}; after it (idle at {f}) first person '
                       f'{"suspended indoors" if inside else "back"} ({act}), wish {self.state()[0]:#04x}')
            return True
        return self.check(False, 'event: no step-on cell ran anything' if n else 'event: no step-on cell with a clear way')

    def early(self):
        """(fpv2) a story event that runs when the save is loaded (S3 scene 70's question): B held + Y while it runs (the wish on,
        first person suspended: FPV_ACTIVE 0 while 0x116 / 0x104 or a scripted camera hold), then the event answered as a
        player would (texts turned, the question's first choice); first person must come back once the field idles"""
        h = self.h
        for f in range(600):
            if self.flag(0x116) or self.flag(0x10C) or self.flag(0x10D): break
            self.run(1)
        busy = (self.flag(0x104), self.flag(0x116), self.flag(0x10C) | self.flag(0x10D))
        if not (busy[1] or busy[2]):
            return self.say(f'  early: no story event running after the load (0x104/0x116/scripted camera {busy})')
        self.combo()
        act = h.read(FPV_ACTIVE, 1)[0]
        self.shot('event_wish_on_suspended')
        self.check(self.state()[0] == FPV_ON and act == 0,
                   f'story event at the load (0x104/0x116/scripted camera {busy}): B held + Y turns the wish on ({self.state()[0]:#04x}) '
                   f'and first person stays suspended ({act}): the event keeps the normal camera')
        f = self.settle(6000, 30)
        self.run(20)
        act = h.read(FPV_ACTIVE, 1)[0]
        self.shot('event_over_first_person')
        self.check(f is not None and act == 1, f'story event over (idle at {f}): first person resumed ({act}), scene {self.where()}')
        if act: self.eye_ok('after the story event')
        self.polys('after_event')
        self.combo(); self.run(30)
        self.say(f'  early: toggled off again for the usual round (wish {self.state()[0]:#04x})')

    def wall(self):
        """(fpv2) up held until the walk stops (a wall or an object ahead): the eye's place and the nearest walls, a picture"""
        a = self.lead()
        if a is None: return
        w0, last, still = self.where(), (a['x'], a['z']), 0
        for f in range(150):
            self.run(1, ('UP',))
            b = self.lead()
            if b is None or (self.where() or (0, 0, 0))[1:3] != (w0 or (0, 0, 0))[1:3]:
                self.say(f'  wall: the leader left the room (an exit ahead): scene {self.where()}'); self.settle(4000, 30); return
            still = still + 1 if math.hypot(b['x'] - last[0], b['z'] - last[1]) < 0.5 else 0
            last = (b['x'], b['z'])
            if still >= 10: break
        self.run(8)
        b = self.lead()
        self.say(f'  wall: up held {f + 1} frames, the leader {math.hypot(b["x"] - a["x"], b["z"] - a["z"]):.0f} units on, '
                 f'{"stopped" if still >= 10 else "still moving"}')
        self.eye_ok('against a wall')
        self.shot('fp_against_wall')
        self.polys('fp_against_wall')

    def stick(self, fp):
        """(fpv2) the 3D Control Pad (libretro_host set_pad('3d')): the stick pushed up, then right, with first person on (fp) or
        off (the game's own analogue walk, a control); with fp also the analogue triggers (no digital L / R bit) turning the view"""
        h, t0 = self.h, 'first person' if fp else 'normal camera'
        h.set_pad('3d'); self.run(30)           # plugged in for this case only: its buttons map differently (settle's taps)
        self.say(f'  port 1: the 3D Control Pad (analogue mode) plugged in ({t0})')
        self.check(h.read(0x06023AC3, 1)[0] == 1, f'3D pad ({t0}): the game sees an analogue pad (0x06023AC3 = {h.read(0x06023AC3, 1)[0]})')
        try: self._stick(fp, t0)
        finally: h.set_pad('digital'); self.run(30); self.say('  port 1: the Control Pad again')

    def _stick(self, fp, t0):
        h = self.h
        for x, y, t, off in ((0, -0x7FFF, 'stick up', 0), (0x7FFF, 0, 'stick right', 0x4000), (0, 0x4000, 'stick half down', 0x8000)):
            a = self.lead()
            if a is None: self.settle(4000, 30); a = self.lead()
            w0, want = self.where(), (self.yaw() + off) & 0xFFFF
            h.analog(x, y)
            for k in range(24):
                self.run(1)
                if k == 4: raw = (h.read(0x06023AC1, 1)[0], h.read(0x06023A90, 1)[0], h.r16(0x060214AC))
            h.analog(); self.run(8)
            b = self.lead()
            if b is None or (self.where() or (0, 0, 0))[1:3] != (w0 or (0, 0, 0))[1:3]:
                self.say(f'  {t}: the leader left the room: {self.where()}'); self.settle(4000, 30); continue
            dx, dz = b['x'] - a['x'], b['z'] - a['z']
            dist, way = math.hypot(dx, dz), NV.angle_to(dx, dz)
            self.check(dist > 8 and abs(s16(way - want)) < 0x800,
                       f'3D pad {t} ({t0}): the leader went {dist:.0f} units at {way:#06x} (want {want:#06x}); the stick read '
                       f'x {raw[0]}, y {raw[1]} (0x06023AC1 / 0x06023A90), the pad word {raw[2]:#06x} (no D-pad bit: the stick)')
            if fp: self.check(abs(s16(b['face'] - self.yaw())) < 0x100, f'3D pad {t}: the leader faces the view ({b["face"]:#06x}, yaw {self.yaw():#06x})')
        if not fp: return
        self.eye_ok('3D pad walk')
        for tr, sign, name in ((13, 1, 'R'), (12, -1, 'L')):
            y0 = self.yaw()
            h.analog(**({'r2': 0x7FFF} if tr == 13 else {'l2': 0x7FFF}))
            for k in range(16):
                self.run(1)
                if k == 4: word = h.r16(0x060214AC)
            h.analog(); self.run(8)
            y1 = self.yaw()
            self.check(sign * s16(y1 - y0) > 0x1000, f'3D pad {name} trigger (analogue only, no RetroPad bit): the view {y0:#06x} -> {y1:#06x}; '
                                                       f'the pad word {word:#06x}')
        self.shot('fp_3dpad_turned')

    def reset(self):
        """(fpv2) a soft reset (Saturn A+B+C held, then Start: 1ST s1st_frame_irq, the pad word 0x0700 then 0x0F00) with first
        person wished on: the wish after the reset and after the save is loaded again"""
        h = self.h
        if self.state()[0] != FPV_ON: self.combo()
        self.say(f'  reset: before it the wish {self.state()[0]:#04x}, active {h.read(FPV_ACTIVE, 1)[0]}, scene {self.where()}')
        self.run(6, ('B', 'A', 'R')); self.run(8, ('B', 'A', 'R', 'START')); self.run(2)
        seen = []
        for k in range(240):
            self.run(1)
            w = self.where()
            if not seen or seen[-1][1] != (w[1:3] if w else None): seen.append((k, w[1:3] if w else None))
        self.say(f'  reset: scenes after it {seen[:8]}; the wish {self.state()[0]:#04x} 240 frames on')
        self.shot('after_reset')
        self.p.r.frame = 0
        if not self.boot(): return self.check(False, 'reset: the save did not load again after the soft reset')
        f = self.settle()
        self.shot('reset_reloaded')
        self.check(f is not None and self.state()[0] != FPV_ON and h.read(FPV_ACTIVE, 1)[0] == 0,
                   f'soft reset: first person off after it (the wish {self.state()[0]:#04x}, active {h.read(FPV_ACTIVE, 1)[0]}), '
                   f'the save loaded again, scene {self.where()}')

    def go(self):
        h = self.h
        if not self.boot(): self.fails += 1; return
        if 'early' in self.a.cases: self.early()
        f = self.settle()
        self.check(f is not None, f'the field idles (the leader walks), frame {self.frame}; scene {self.where()}')
        self.say(f'  FPV bytes after the load: {self.state().hex()} (the boot\'s logo copy wrote them; on is {FPV_ON:#04x})')
        self.check(self.state()[0] != FPV_ON, 'after a load first person is off')
        lo, e = self.lead(), self.vec(CAM_POS)
        self.say(f'  normal camera: eye {[round(v) for v in e]}, leader ({lo["x"]:.0f}, {lo["y"]:.0f}, {lo["z"]:.0f}) facing {lo["face"]:#06x}, '
                 f'yaw {self.yaw():#06x}, camera target {h.r32(CAM_TARGET):#x} (+108 {h.r32(h.r32(CAM_TARGET) + 108):#x}, the leader {lo["o"]:#x})')
        self.shot('normal')
        self.polys('normal')
        k = self.kind()
        self.say(f'  scene {self.where()[1]} of bank {self.bank}: {k[0]} ({k[1]}, {k[2]}; data/first_person_view_scenes.csv)')
        if k[0] == 'indoor':                     # (FP1) B + Y does nothing indoors; then out to a town or outdoor map
            self.combo()
            self.shot('indoor_refused')
            self.check(self.state()[0] != FPV_ON and h.read(FPV_ACTIVE, 1)[0] == 0 and not self.sky(),
                       f'indoors ({k[1]}): B held + Y does nothing (the wish {self.state()[0]:#04x}, active {h.read(FPV_ACTIVE, 1)[0]}, '
                       f'sky {h.r32(SKY_REG):#010x})')
            if not self.through_exit(want='outdoor'): return
            self.shot('normal_outdoors')
            self.arrived = True
            if not self.a.wall_path:                 # straight on from the arrival: away from the door just used
                f = self.lead()['face']; self.a.wall_path = f'{f:04x}'
        # B alone
        reg = h.r32(NV.REGIONS_PTR)
        for _ in range(3): self.tap('A', 10)
        busy = any(h.read(reg, 28)) if 0x06000000 <= reg < 0x06100000 else None
        ok = not busy and NV.text_state(h) is None and NV.is_idle(h)
        t = f'B alone in the field: nothing opens (region words {"set" if busy else "clear"}, text {NV.text_state(h)})'
        if getattr(self, 'arrived', False) and busy and NV.text_state(h) is None:
            self.say(f'  {t}: the arrival cell region word still set (the leader stands where the door put it); not a check here')
        else: self.check(ok, t)
        # Y alone (normal camera): the yaw back to GS +0x114
        self.turn_to((self.yaw() + 0x3000) & 0xFFFF)
        self.tap('X', 30)
        want = h.r16(self.gs() + 0x114)
        self.check(abs(s16(self.yaw() - want)) < 0x200, f'Y alone: the yaw back to GS +0x114 {want:#06x} ({self.yaw():#06x}), first person off ({h.read(FPV_ACTIVE, 1)[0]})')
        # toggle on, with the yaw turned first so a reset would show
        self.turn_to((want + 0x3000) & 0xFFFF)
        y0 = self.yaw()
        self.combo()
        self.check(self.state()[0] == FPV_ON and h.read(FPV_ACTIVE, 1)[0] == 1,
                   f'B held + Y: on (FPV {self.state().hex()})')
        self.check(abs(s16(self.yaw() - y0)) < 0x200, f'B held + Y: the yaw kept ({y0:#06x} -> {self.yaw():#06x}), not reset')
        self.eye_ok('on')
        self.check(self.sky(), f'FP2: the sky behind the map (back screen per line, {h.r32(SKY_REG):#010x})')
        self.shot('fp_on')
        self.polys('fp_on')
        if self.a.wall_path:                     # (fpv2) a set way to a wall first (S2's dock: straight on is the battle's exit)
            for leg in self.a.wall_path.split(','):
                yaw, _, n = leg.partition(':')
                self.turn_to(int(yaw, 16))
                if n: self.walk('UP', int(n), self.yaw(), f'forward (to the wall, yaw {self.yaw():#06x})')
            self.wall()
        else:
            lo = self.walk('UP', 40, self.yaw(), 'forward')
            self.shot('fp_forward')
            if 'wall' not in self.a.skip: self.wall()
        lo = self.walk('RIGHT', 30, (self.yaw() + 0x4000) & 0xFFFF, 'sideways (right)')
        if lo:
            self.check(abs(s16(lo['face'] - self.yaw())) < 0x100, f'sideways: the leader still faces the view ({lo["face"]:#06x}, yaw {self.yaw():#06x})')
        if self.walk('LEFT', 30, (self.yaw() - 0x4000) & 0xFFFF, 'sideways (left)'):
            self.walk('DOWN', 20, (self.yaw() + 0x8000) & 0xFFFF, 'back')
        y0 = self.yaw(); self.run(16, ('R2',)); self.run(8); y1 = self.yaw()
        self.check(s16(y1 - y0) > 0x1000, f'R turns the view: {y0:#06x} -> {y1:#06x}')
        self.eye_ok('turned')
        self.shot('fp_turned_R')
        y0 = self.yaw(); self.run(32, ('L2',)); self.run(8); y1 = self.yaw()
        self.check(s16(y1 - y0) < -0x1000, f'L turns the view: {y0:#06x} -> {y1:#06x}')
        self.shot('fp_turned_L')
        self.polys('fp_turned')
        if 'talk' not in self.a.skip: self.talk()
        if 'door' not in self.a.skip:
            self.door()
            self.polys('fp_after_door')
        if 'event' in self.a.cases: self.event()
        if self.a.pad == '3d':
            if self.kind()[0] == 'indoor':       # (FP1) the stick in first person needs a town or outdoor map
                self.say(f'  indoors ({self.kind()[1]}) before the 3D pad: out to a town or outdoor map first')
                self.through_exit(want='outdoor')
            self.stick(True)
        if self.kind()[0] == 'indoor':           # (FP1) B + Y does nothing indoors: out first
            self.say(f'  indoors ({self.kind()[1]}) before the toggle off: out to a town or outdoor map first')
            self.through_exit(want='outdoor')
        self.combo()
        self.run(60)
        lo, e = self.lead(), self.vec(CAM_POS)
        if lo is None: lo = dict(x=0, y=0, z=0); self.say(f'  no leader in the field ({self.where()}): a battle')
        d = math.dist((lo['x'], lo['y'] - 20, lo['z']), e)
        self.check(self.state()[0] != FPV_ON and h.read(FPV_ACTIVE, 1)[0] == 0 and 400 < d < 800 and not self.sky(),
                   f'B held + Y again: off, the camera {d:.0f} units from its point, the sky gone ({h.r32(SKY_REG):#010x})')
        self.shot('fp_off')
        if self.a.pad == '3d': self.stick(False)
        if 'reset' in self.a.cases: self.reset()
        # the log of FPV_ACTIVE and the flags
        self.say('FPV_ACTIVE / flags (0x103 battle, 0x116 cutscene, 0x10C|0x10D scripted camera) / scene / wish, as they changed:')
        for fr, act, fl, sc, st in self.log:
            self.say(f'  frame {fr}: active {act}, flags {fl}, scene {sc}, wish {st:#04x}')


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('image'); ap.add_argument('out')
    ap.add_argument('--bram', required=True); ap.add_argument('--file', required=True)
    ap.add_argument('--frames', type=int, default=6000); ap.add_argument('--tag', default='fpv')
    ap.add_argument('--skip', default='')
    ap.add_argument('--cases', default='', help='extra cases (fpv2): event (a step-on cell), reset (a soft reset)')
    ap.add_argument('--wall-path', default='', help='(fpv2) legs YAW[:FRAMES] (hex yaw; frames of up held; the last leg: up until the walk stops) to a wall, instead of the forward step')
    ap.add_argument('--pad', default='digital', choices=('digital', '3d'), help='3d: the 3D Control Pad, its stick and triggers')
    a = ap.parse_args()
    a.skip = set(x for x in a.skip.split(',') if x)
    a.cases = set(x for x in a.cases.split(',') if x)
    r = FP(a)
    try:
        r.go()
    finally:
        open(os.path.join(a.out, 'report.txt'), 'w', encoding='utf-8').write('\n'.join(r.lines) + f'\n{r.fails} failed\n')
    sys.exit(1 if r.fails else 0)


if __name__ == '__main__':
    main()
