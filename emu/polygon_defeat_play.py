"""Polygon Defeat in play (OPT_POLYGON_DEFEAT, decomp/include/polygon_defeat.h; the owner's GT1, 6 Dec 2026): an image's S3 battles, in
Beetle, every defeat in a combat scene logged and the first ones pictured. The same run on an image without the switch gives the same
defeats vanishing (the play is the same up to each defeat's break: X014's fall is the same code until its step 5).

    python -I emu/polygon_defeat_play.py IMAGE.cue OUT --state START.state --request ROW [ROW ...] [--frames N] [--cart 4mb|none]
                                         [--shots 3] [--label TEXT]

START.state: the field of the owner's real Scenario 3 save on the same image (emu/status_casters_save.py: real play). Each ROW (an S3
scene row; 31 X1BTL328, 36 X1BTL333 ...) is requested from it (a SYNTHETIC entry, labelled so: the owner's force, the battle asked
for) and played with lockstep's auto input, every unit of the player's side AI-led (record +0x96), the random seed left alone.

A defeat: X014's fall in its last step (a status effect record at *0x0609A550 with state +8 = 6 and +0x20 naming the record of its
vanishing or break: the frame after its step 5, layout-free, so the same test on a relinked X014). Each defeat's line: the frame,
the model's unit (+0x44) and monster id, whether it is large (+0x45), the turn's acting unit and action kind (0x0605DC00), so attack,
spell or counter (the acting unit itself fell), whether it broke (polygon_defeat.h's variables at 0x060B3A00: the parts drawn, the
model) or vanished, the frames until the fall's record ended (the scene's wait), SGL's polygon count (0x060FFC74's high half) the
frame before and its greatest over the next 60 frames. The first --shots defeats: pictures at +0, 6, 12, 18, 24, 30, 45 and 60
frames (OUT/row<R>_d<K>_<+N>.png), a state at +12 and its VDP1 command list (polygons, distorted sprites, problems).
A run ends when the battle is over (the scene off the row for 600 frames), at a fault, when the picture stays the same for 3,600
frames, or after --frames. OUT/report.txt."""
import os, sys, struct, argparse, tempfile, hashlib
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'tools'))

CUR_UNIT, ACTION = 0x0605DC88, 0x0605DC00
CHARS, MONS = 0x06033BE0, 0x0602BAA0
FX_LIST, FX_N, FX_SIZE = 0x0609A550, 32, 40
PD_N, PD_MODEL = 0x060B3A00, 0x060B3A04         # polygon_defeat.h: PD_V's n and model
SGL_COUNT, X013 = 0x060FFC74, 0x06080000
OFFS = (0, 6, 12, 18, 24, 30, 45, 60)


def rec(u):
    return CHARS + 0xB0 * u if u < 0x80 else MONS + 0xB0 * u


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('cue'); ap.add_argument('out')
    ap.add_argument('--state', required=True); ap.add_argument('--request', type=int, nargs='+', required=True)
    ap.add_argument('--frames', type=int, default=60000)
    ap.add_argument('--cart', default='4mb', choices=('none', '4mb'))
    ap.add_argument('--shots', type=int, default=3); ap.add_argument('--label', default='')
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    from libretro_host import Host, POKE_CORE
    import lockstep, crash_handlers
    import banks_s1test as T
    from pd_combat_test import vdp1_commands, check_vdp1
    lines = []
    def say(t):
        lines.append(t); print(t, flush=True)
    h = Host(core=POKE_CORE, options={'beetle_saturn_cart': T.CARTS[a.cart]}, saves=tempfile.mkdtemp(prefix='bram_', dir=os.environ.get('TMP')))
    h.load_game(a.cue)
    blob = open(a.state, 'rb').read()
    say(f'image {a.cue}{" (" + a.label + ")" if a.label else ""}; start {a.state} (the owner\'s Scenario 3 save on this image: real play)')
    total = []
    for row in a.request:
        total += play(h, blob, row, a, say, T, lockstep, crash_handlers, vdp1_commands, check_vdp1)
    say('== summary')
    broke = [d for d in total if d['broke']]
    say(f'{len(total)} defeats: {len(broke)} broke, {len(total) - len(broke)} vanished; '
        + ', '.join(f'{k} {sum(1 for d in total if d["how"] == k)}' for k in ('attack', 'spell', 'counter', 'other')))
    open(os.path.join(a.out, 'report.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')
    return 0


def play(h, blob, row, a, say, T, lockstep, crash_handlers, vdp1_commands, check_vdp1):
    def shot(n):
        try: h.screenshot(os.path.join(a.out, f'row{row}_{n}.png'))
        except Exception: pass
    h.load_state(blob); h.run(1)
    T.request(h, row); h.run(3)
    say(f'== row {row}: SYNTHETIC entry (a scene request from the save\'s field; taken: {T.taken(h)})')
    handlers = crash_handlers.fault_ranges(h.read)
    entered, left, still, lastpic, stop, code = None, None, 0, None, f'--frames {a.frames} reached', None
    cur0, cur, act = h.r32(CUR_UNIT), None, None
    seen, open_, defeats, scenes, inside, scene0 = set(), {}, [], 0, False, 0
    for f in range(a.frames):
        h.buttons = lockstep.auto_buttons(h, f)
        if f % 30 == 0:
            for cid in range(60):
                r = CHARS + 0xB0 * cid
                if h.read(r + 0x99, 1)[0] and h.read(r + 0x97, 1)[0] == 0 and h.r16(r + 0x82): h.write(r + 0x96, b'\x01')
        h.run(1)
        w = T.where(h)
        if entered is None and w and w[1] == row and 0x80 <= h.r32(CUR_UNIT) < 0xC0 and h.r32(CUR_UNIT) != cur0:
            entered, code = f, h.read(X013, 16)                          # the battle map: X013 in place
            say(f'frame {f}: in the battle (row {row}), the first monster turn')
            shot('start')
        if entered is None: continue
        if w and w[1] != row:
            left = f if left is None else left
            if f >= left + 600: stop = f'the battle ended (scene {w[1]}) at frame {f}'; break
        else: left = None
        u = h.r32(CUR_UNIT)
        if u != cur and (u < 60 or 0x80 <= u < 0xC0): cur, act = u, None
        ra = h.read(ACTION, 4)
        if struct.unpack('>h', ra[:2])[0] not in (99, -32768): act = struct.unpack('>hh', ra)
        now = h.read(X013, 16) != code
        if now and not inside: scenes += 1; scene0 = f
        if inside and not now:
            for d in defeats:
                if d['scene'] == scenes and d.get('scene_len') is None: d['scene_len'] = f - scene0
        inside = now
        if inside:
            base = h.r32(FX_LIST)
            if 0x06000000 <= base < 0x06100000:
                raw = h.read(base, FX_N * FX_SIZE)
                for i in range(FX_N):
                    r = raw[i * FX_SIZE:(i + 1) * FX_SIZE]
                    m, step, st, p = struct.unpack_from('>IIh', r, 0) + (struct.unpack_from('>I', r, 32)[0],)
                    if step and st == 6 and base <= p < base + FX_N * FX_SIZE and 0x06000000 <= m < 0x06100000 and (scenes, m) not in seen:
                        seen.add((scenes, m))
                        unit = struct.unpack('>h', h.read(m + 0x44, 2))[0]
                        mid = h.read(rec(unit) + 0x78, 1)[0] if 0 <= unit < 0xC0 else -1
                        big = h.read(rec(unit) + 0x45, 1)[0] & 0x34 if unit >= 0x80 else 0
                        kind = act[0] if act else None
                        how = 'counter' if unit == cur else 'spell' if kind == 1 else 'attack' if kind == 0 else 'other'
                        d = dict(row=row, f=f, scene=scenes, unit=unit, mid=mid, big=big, actor=cur, kind=kind, how=how, rec=base + i * FX_SIZE,
                                 m=m, sgl0=h.r32(SGL_COUNT) >> 16, sgl=[], broke=None, n=0, wait=None, k=len(defeats) + 1)
                        defeats.append(d); open_[d['rec']] = d
        for rr, d in list(open_.items()):
            t = f - d['f']
            if 1 <= t <= 60: d['sgl'].append(h.r32(SGL_COUNT) >> 16)
            if t == 3:
                d['broke'] = h.r32(PD_MODEL) == d['m'] and 0 < h.r32(PD_N) <= 64
                d['n'] = h.r32(PD_N) if d['broke'] else 0
            if d['wait'] is None and t >= 1 and (h.r32(rr) != d['m'] or not h.r32(rr + 4) or h.r16(rr + 8) != 6):
                d['wait'] = t                                           # the fall's record ended (or reused): the scene goes on
            if d['k'] <= a.shots:
                if t in OFFS: shot(f'd{d["k"]}_+{t:02d}')
                if t == 12:
                    st = os.path.join(a.out, f'row{row}_d{d["k"]}_+12.state'); h.save_state(st)
                    cmds = vdp1_commands(st)
                    n, tex, probs = check_vdp1(cmds)
                    poly = sum(1 for c in cmds if not c[0] & 0x8000 and (c[0] & 0xF) == 4)
                    dist = sum(1 for c in cmds if not c[0] & 0x8000 and (c[0] & 0xF) == 2)
                    d['vdp1'] = f'VDP1 list at +12: {n} commands, {poly} polygons, {dist} distorted sprites, ' + (
                        f'{len(probs)} problems ({probs[:3]})' if probs else 'no problem')
            if t > 70 and d['wait'] is not None: del open_[rr]
        pic = hashlib.sha1(bytes(h.frame[0])).digest() if getattr(h, 'frame', None) else None
        still = still + 1 if pic == lastpic else 0
        lastpic = pic
        if f % 600 == 599:
            pc = T.master_pc(h)
            if any(lo <= pc <= hi for lo, hi in handlers): stop = f'FAULT: 1ST error loop, PC {pc:08X} at frame {f}'; break
        if still >= 3600: stop = f'STOPPED: the same picture for 3,600 frames at frame {f}'; break
    shot('end')
    for d in defeats:
        say(f'defeat {d["k"]} f{d["f"]} (combat scene {d["scene"]}): unit {d["unit"]:#x} monster id {d["mid"]:#04x}'
            + (' LARGE' if d['big'] else '') + f'; turn of {d["actor"]:#x}, action kind {d["kind"]} -> {d["how"]}; '
            + (f'BROKE into {d["n"]} parts' if d['broke'] else 'vanished') + f'; the fall ended {d["wait"]} frames after its step 5'
            + f'; the scene {d.get("scene_len", "?")} frames; SGL polygons {d["sgl0"]} before, up to {max(d["sgl"]) if d["sgl"] else "?"} after'
            + (f'; {d["vdp1"]}' if d.get('vdp1') else ''))
    say(f'row {row}: {stop}; {scenes} combat scenes, {len(defeats)} defeats')
    return defeats


if __name__ == '__main__':
    sys.exit(main())
