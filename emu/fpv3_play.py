"""First-person view in the field, round 92 (FP6 examining, FP8 night sky list, text boxes) in real play, in Beetle, on an
all-in-one Definitive image built with FIRST_PERSON_VIEW. Same boot as emu/fpv_play.py (one of the owner's saves is the only file
in the internal backup RAM, loaded through Gabriel's room); then, by --cases:

  night    first person on (B held + Y); FPV_ACTIVE bit 2 (FPV_NIGHT) must be what data/first_person_view_night.csv says for the
           scene and the live story flag, and the sky behind the map (the top rows of the picture) night navy or day blue to match
  examine  (FP6) SYNTHETIC place beside an examined cell (npc_visit.place), the view turned to it, the talk button: FPV_ACTIVE (low
           two bits) must stay 1 / 2 the whole examining (a text, a chest) and the yaw must hold
  approach SYNTHETIC places 160 ... 34 units from an actor, a picture each (is the speaker drawn at a talk's distance?)
  normal   no first person (B + Y not pressed): the same cases with the normal camera, for the one-at-a-time comparison
  boxes    (text boxes) SYNTHETIC places beside the room's actors, the view turned to each, the talk button; at every page of a
           text: a picture, the X003 windows (12 x 56 bytes at 0x0603BEC0: +8 size, +12 position, +22 layer, +50, +54 kind), the
           X022 portraits (count 0x060776C3, 164-byte entries at 0x060776D0: +0 face, +44 window), the speaker's object (+12 x,
           +16 y, +20 z, +24) and the camera, and a saved state, for the offline overlay (fpv3_boxes.py)

    python -I emu/fpv3_play.py IMAGE.cue OUT --bram SAVES --file NAME --cases night,examine,boxes [--max-targets N]

Writes OUT/report.txt (+ OUT/boxes.json), OUT/*.png; exit 0 even when a check fails (read the report's FAIL lines)."""
import os, sys, json, math, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import fpv_play as F                                       # noqa: E402
from fpv_play import NV, FPV_ACTIVE, FPV_STATE, FPV_ON, s16, s32   # noqa: E402

WIN, PORT_N, PORT, SPEAKER = 0x0603BEC0, 0x060776C3, 0x060776D0, 0x06077534
FLAGS_NIGHT = (0x38C, 0xC11, 0x3E2, 0x871)


def night_rows():
    import csv
    p = os.path.join(HERE, '..', 'data', 'first_person_view_night.csv')
    return {(int(r['bank']), int(r['scene'])): int(r['flag_clear'], 0) for r in csv.DictReader(open(p, encoding='utf-8'))}


class FP3(F.FP):
    def sky_table(self, name):
        """the back screen's one colour a line (x003_sky_set's table in VDP2 VRAM 0x25E59E00): entries 0, 64, 127; a picture too"""
        import beetle
        self.shot(name)
        st = os.path.join(self.a.out, f'{self.a.tag}_{name}.state')
        self.h.save_state(st)
        v = beetle.be16_words(beetle.sections(st)['VDP2']['VRAM'])
        base = 0x59E00 // 2
        return [v[base + i] for i in (0, 64, 127)]

    def windows(self):
        raw = self.h.read(WIN, 12 * 56)
        out = []
        for k in range(12):
            b = raw[56 * k:56 * k + 56]
            first = int.from_bytes(b[0:4], 'big')
            if not first or b[50] == 99: continue
            sw, sh = s16(int.from_bytes(b[8:10], 'big')), s16(int.from_bytes(b[10:12], 'big'))
            px, py = s16(int.from_bytes(b[12:14], 'big')), s16(int.from_bytes(b[14:16], 'big'))
            out.append(dict(k=k, size=[sw, sh], pos=[px, py], raw=b[:24].hex(), layer=int.from_bytes(b[22:24], 'big'), kind=b[54]))
        return out

    def portraits(self):
        n = self.h.read(PORT_N, 1)[0]
        out = []
        for k in range(min(n, 3)):
            b = self.h.read(PORT + 164 * k, 164)
            out.append(dict(face=s32(int.from_bytes(b[0:4], 'big')), flags=int.from_bytes(b[4:6], 'big'), win=int.from_bytes(b[44:48], 'big')))
        return out

    def flags_live(self):
        return {f'{n:#x}': self.flag(n) for n in FLAGS_NIGHT}

    # ---- night (FP8) -----------------------------------------------------------------------------------------------
    def night(self):
        h = self.h
        w = self.where()
        scene = w[1]
        rows = night_rows()
        flag = rows.get((self.bank, scene))
        want = 1 if flag is not None and not self.flag(flag) else 0
        self.say(f'  night list: bank {self.bank} scene {scene}: ' + ('not on the list' if flag is None else f'flag {flag:#x} = {self.flag(flag)}')
                 + f'; flags now {self.flags_live()}; so night expected {want}')
        act = h.read(FPV_ACTIVE, 1)[0]
        self.shot('night_sky')
        self.say(f'  FPV_ACTIVE {act} (bit 2 = night), the VDP2 0xAC copy {h.r32(F.SKY_REG):#010x} (sky on 0x92F2CF00); the picture shows the sky')
        self.check(self.state()[0] == FPV_ON and act & 3 != 0, f'first person in force (FPV_ACTIVE {act})')
        self.check(bool(act & 4) == bool(want), f'FP8: the night bit {act >> 2 & 1} = the list value {want}')

    # ---- examine (FP6) ---------------------------------------------------------------------------------------------
    def examine(self):
        h = self.h
        room = NV.Room(h)
        cells = [t for t in NV.targets(h, room) if t['kind'] == 'cell']
        isfn = lambda t: 0x06000000 <= t['action'] < 0x06100000
        cells = [t for t in cells if not isfn(t)] + [t for t in cells if isfn(t)]      # messages / items / gold first; a scene function is a story (suspends)
        talk, _ = NV.buttons(h)
        reg = h.r32(NV.REGIONS_PTR)
        if not cells: return self.say('  examine: no examined cell in this room')
        for t in cells[:6]:
            s = NV.place(h, t, NV.Room(h))
            if s is None: continue
            self.say(f'  SYNTHETIC place: the leader put at ({s[0]}, {s[1]}) facing {s[2]:#06x} for {NV.name(t)} (an examined cell; event {t["action"]:#x}{", a scene function: a story" if isfn(t) else ""})')
            self.run(4)
            left = self.turn_to(s[2])
            y0 = self.yaw()
            self.shot(f'examine_facing_{NV.name(t).replace(" ", "")}')
            self.run(3, (talk,))
            seen, regs, got = set(), set(), None
            for f in range(400):
                self.run(1)
                a = h.read(FPV_ACTIVE, 1)[0]
                r6 = h.r32(reg + 24) if 0x06000000 <= reg < 0x06100000 else 0
                if r6: regs.add(r6 & 0xFFFF)
                if r6 or NV.text_state(h) is not None:
                    seen.add(a & 3)
                    if got is None: got = f; self.shot('examine_text')
                st = NV.text_state(h)
                if st == 'wait': self.run(3, (talk,)); self.run(4)
                elif st == 'typing': self.run(1, (talk,))
                if got is not None and not r6 and st is None and f > got + 20: break
            if got is None:
                self.say(f'  {NV.name(t)}: nothing opened in 400 frames; next cell'); self.settle(600, 15); continue
            yn = self.yaw()
            self.check(0 not in seen and seen and abs(s16(yn - y0)) < 0x100,
                       f'FP6 examine {NV.name(t)}: region word +24 {sorted(hex(r) for r in regs)} up from frame {got}; FPV_ACTIVE (low bits) {sorted(seen)} '
                       f'the whole time (never 0), the yaw {y0:#06x} -> {yn:#06x}')
            f = self.settle(3000, 20); self.run(10)
            self.check(h.read(FPV_ACTIVE, 1)[0] & 3 == 1, f'examine over (idle at {f}): first person in force ({h.read(FPV_ACTIVE, 1)[0]})')
            return True
        return self.check(False, 'examine: no cell answered')

    # ---- text boxes ------------------------------------------------------------------------------------------------
    def boxes(self):
        h = self.h
        room = NV.Room(h)
        acts = [t for t in NV.targets(h, room) if t['kind'] == 'actor']
        talk, _ = NV.buttons(h)
        recs, done = [], 0
        for t in acts:
            if done >= self.a.max_targets: break
            room = NV.Room(h)
            s = NV.place(h, t, room)
            if s is None: continue
            self.say(f'  SYNTHETIC place: the leader at ({s[0]}, {s[1]}) facing {s[2]:#06x} for {NV.name(t)} (row {t["row"]}, who {t["who"]:#x})')
            self.run(4)
            self.turn_to(s[2])
            ao = NV.Room(h).uo[t['id']]
            self.run(3, (talk,))
            page, got = 0, None
            for f in range(900):
                self.run(1)
                st = NV.text_state(h)
                if st is None:
                    if got is not None and f > got + 30: break
                    continue
                if got is None: got = f
                if st == 'wait' and page < 8:
                    self.run(10)
                    obj = dict(x=s32(h.r32(ao + 12)) / 65536, y=s32(h.r32(ao + 16)) / 65536, z=s32(h.r32(ao + 20)) / 65536, r=s32(h.r32(ao + 24)) / 65536) if ao else None
                    cam = dict(pos=self.vec(F.CAM_POS), at=self.vec(F.CAM_AT), roll=s16(h.r16(0x06023A1C)))
                    tag = f'a{t["id"]}_p{page}'
                    self.shot(f'box_{tag}')
                    st_path = os.path.join(self.a.out, f'box_{tag}.state'); h.save_state(st_path)
                    rec = dict(tag=tag, target=t['id'], page=page, windows=self.windows(), portraits=self.portraits(), speaker=h.r32(SPEAKER),
                               obj=obj, cam=cam, active=h.read(FPV_ACTIVE, 1)[0], pic=f'{self.a.tag}_{self.k - 1:02d}_box_{tag}.png')
                    recs.append(rec)
                    self.say(f'    page {page}: windows {[(w["pos"], w["size"]) for w in rec["windows"]]}, portraits {[p["face"] for p in rec["portraits"]]}, '
                             f'speaker object {obj}, FPV_ACTIVE {rec["active"]}')
                    page += 1
                    self.run(3, (talk,)); self.run(6)
                elif st == 'typing': self.run(1, (talk,))
            if got is None:
                self.say(f'  {NV.name(t)}: no text'); self.settle(600, 15); continue
            self.settle(3000, 20); self.run(10)
            done += 1
        json.dump(recs, open(os.path.join(self.a.out, 'boxes.json'), 'w'), indent=1)
        return self.check(done > 0, f'text boxes: {done} talks recorded, {len(recs)} pages (boxes.json)')

    # ---- how near the speaker can be seen ------------------------------------------------------------------------
    def approach(self):
        """SYNTHETIC places along the line to the first actor: the leader 160 ... 34 units from it, the view turned to it, a picture each
        (is the speaker drawn at a talk's distance?)"""
        h = self.h
        room = NV.Room(h)
        acts = [t for t in NV.targets(h, room) if t['kind'] == 'actor']
        if not acts: return self.say('  approach: no actor in this room')
        t = acts[self.a.approach_n if self.a.approach_n < len(acts) else 0]
        s = NV.place(h, t, NV.Room(h))
        if s is None: return self.say('  approach: no spot')
        self.run(4)
        self.turn_to(s[2])
        room = NV.Room(h)
        lo = room.lobj
        dx, dz = NV.ahead(s[2], 1.0)
        y = h.r32(lo + 16); g = h.r32(lo + 80)
        for d in (160, 112, 80, 56, 40, 34):
            lx, lz = t['x'] - dx * d, t['z'] - dz * d
            pos = b''.join((v & 0xFFFFFFFF).to_bytes(4, 'big') for v in (int(lx * 65536), y, int(lz * 65536)))
            h.write(lo + 12, pos); h.write(lo + 40, bytes(12)); h.write(lo + 80, g.to_bytes(4, 'big'))
            h.write(room.gs + 28, pos)
            self.run(12)
            self.say(f'  approach {NV.name(t)}: the leader {d} units from it ({lx:.0f}, {lz:.0f}); FPV_ACTIVE {h.read(FPV_ACTIVE, 1)[0]}, facing {s[2]:#06x}, yaw {self.yaw():#06x}')
            self.shot(f'approach_d{d}')

    def go3(self):
        h = self.h
        if not self.boot(): self.fails += 1; return
        f = self.settle()
        self.check(f is not None, f'the field idles, frame {self.frame}; scene {self.where()}')
        k = self.kind()
        self.say(f'  scene {self.where()[1]} of bank {self.bank}: {k[0]} ({k[1]}, {k[2]})')
        self.say(f'  flags live: {self.flags_live()}')
        if k[0] == 'indoor':
            self.combo(); self.shot('indoor_refused')
            if not self.through_exit(want='outdoor'): return
        if 'normal' not in self.a.cases: self.combo()
        self.run(30)
        if 'approach' in self.a.cases: self.approach()
        if 'night' in self.a.cases: self.night()
        if 'examine' in self.a.cases: self.examine()
        if 'boxes' in self.a.cases: self.boxes()
        self.run(10)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('image'); ap.add_argument('out')
    ap.add_argument('--bram', required=True); ap.add_argument('--file', required=True)
    ap.add_argument('--frames', type=int, default=6000); ap.add_argument('--tag', default='fpv3')
    ap.add_argument('--cases', default='night')
    ap.add_argument('--max-targets', type=int, default=6); ap.add_argument('--approach-n', type=int, default=0)
    ap.add_argument('--skip', default=''); ap.add_argument('--wall-path', default=''); ap.add_argument('--pad', default='digital')
    a = ap.parse_args()
    a.cases = set(x for x in a.cases.split(',') if x)
    a.skip = set()
    r = FP3(a)
    try:
        r.go3()
    finally:
        open(os.path.join(a.out, 'report.txt'), 'w', encoding='utf-8').write('\n'.join(r.lines) + f'\n{r.fails} failed\n')
    print(f'{r.fails} failed', flush=True)
    sys.exit(0)      # the report says what failed; a failed check must not drop the queued runs after it (jobq --if-ok)


if __name__ == '__main__':
    main()
