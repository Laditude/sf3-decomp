"""a battle the game is already in (a state of its own play, e.g. banks_s1test boot's boot_end.state) played on to its
end: the force AI-led (record +0x96, as banks_s1test.battle_play), lockstep's auto input, no request, no logic bytes
written. Ends when the scene has left the battle row for 600 frames, at a fault (the image's own exception handlers),
when the picture stays the same for 3,000 frames, or at --cap (no forced win: reported as not ended).
    python -I emu/battle_cont.py CUE STATE OUT_PREFIX [--cap 60000] [--cart none|bram|4mb] [--request ROW]

--request ROW (17 Nov 2026): STATE is a field where the game takes a scene request (banks_s1test base's base.state); the
battle row is requested there first (banks_s1test.request, as its battle_play does): a SYNTHETIC entry, labelled so in
the line (S1's new game starts in a field; its first battle needs walking).

OUT_PREFIX.txt (one line), _end.state, _end.png and a screenshot every 6,000 frames. Exit status 0 when the battle ended
(the scene left the battle row), 1 at a fault, a still picture or the cap. (Work/tmp/s2follow/battle_cont.py of the 16-17 Nov
2026 Definitive S1/S2 runs; in emu/ 17 Nov 2026 for emu/standalone_battle.py.)"""
import os, sys, hashlib, argparse
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import banks_s1test as T
import crash_handlers, lockstep

ap = argparse.ArgumentParser()
ap.add_argument('cue'); ap.add_argument('state'); ap.add_argument('out'); ap.add_argument('--cap', type=int, default=60000); ap.add_argument('--cart', default='none')
ap.add_argument('--request', type=int, help='the battle row requested from the field first (synthetic)')
ap.add_argument('--force-after', type=int, help='(23 Nov 2026) from this frame, every 600 frames, every enemy on the field at '
                '0 HP: a forced win (SYNTHETIC, labelled so), as banks_s1test.battle_play after its cap')
a = ap.parse_args()
h = T.host(a.cue, a.cart)
h.load_state(open(a.state, 'rb').read())
if a.request is not None:                              # base.state: the frame where a request is taken within 3 frames
    T.request(h, a.request); h.buttons = set(); h.run(3)
else:
    h.run(1)
handlers = list(T.CRASH) + crash_handlers.handler_ranges(h.read)
w0 = T.where(h)
row = w0[1]
if a.request is not None and (row != a.request or not T.taken(h)):
    line = f'{os.path.basename(a.state)}: the request for row {a.request} was not taken (scene {row})'
    print(line); open(a.out + '.txt', 'w', encoding='utf-8', newline='\n').write(line + '\n'); sys.exit(1)
gs = h.r32(T.GS)
LV = 19
def force():
    return {c: h.read(T.CHARS + 0xB0 * c + LV, 1)[0] for c in range(60)}
before = force()
left, still, last, stop, scenes, forced = None, 0, None, None, [row], None
for f in range(a.cap):
    h.buttons = lockstep.auto_buttons(h, f)
    if f % 30 == 0:
        for cid in range(60):
            r = T.CHARS + 0xB0 * cid
            if h.read(r + 0x99, 1)[0] and h.read(r + 0x97, 1)[0] == 0 and h.r16(r + 0x82):
                h.write(r + 0x96, b'\x01')
    if a.force_after is not None and f >= a.force_after and left is None and (f - a.force_after) % 600 == 0:
        forced = forced or f
        for mid in range(0x80, 0xBC):
            r = T.MONS + 0xB0 * mid
            if h.read(r + 0x99, 1)[0] and h.read(r + 0x97, 1)[0] and h.r16(r + 0x82): h.write(r + 0x82, bytes(2))
    h.run(1)
    w = T.where(h)
    if w and w[1] != scenes[-1]: scenes.append(w[1])
    if left is None and w and w[1] != row: left = f
    if left is not None and f >= left + 600: break
    pic = hashlib.sha1(bytes(h.frame[0])).digest() if getattr(h, 'frame', None) else None
    still = still + 1 if pic == last else 0
    last = pic
    if f % 600 == 599:
        pc = T.master_pc(h)
        if any(lo <= pc <= hi for lo, hi in handlers): stop = f'FAULT (PC {pc:08X})'; break
        if f % 6000 == 5999:
            try: h.screenshot(f'{a.out}_{f + 1}.png')
            except Exception: pass
    if still >= T.STILL: stop = f'STOPPED (same picture {T.STILL} frames)'; break
after = force()
bid = h.r16(gs + 0x10)
won = None
try:
    # the battle's number from the rows the scene table names is not at hand here: the flag 0x380 + battle id is read
    # by the caller from the battle id it knows (printed: the flags 0x380-0x3FF set)
    won = [k for k in range(0x80) if T.flag(h, 0x380 + k)]
except Exception:
    pass
ups = {c: (before[c], after[c]) for c in after if after[c] != before[c]}
line = (f'{os.path.basename(a.state)} in scene {row}: {stop or ("left the battle at frame %d" % left if left is not None else "NOT ended by frame %d" % f)}; '
        f'scenes {scenes[:8]}; battle-won flags 0x380+ set: {won}; levels gained {ups or "none"}'
        + (f'; SYNTHETIC entry: row {a.request} requested from the field' if a.request is not None else '')
        + (f'; SYNTHETIC forced win: the enemies on the field at 0 HP from frame {forced}' if forced is not None else ''))
print(line)
open(a.out + '.txt', 'w', encoding='utf-8', newline='\n').write(line + '\n')
h.save_state(a.out + '_end.state')
ended = left is not None and not stop
try: h.screenshot(a.out + '_end.png')
except Exception: pass
sys.exit(0 if ended else 1)
