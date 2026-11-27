"""The split battles' second place (decomp/include/split.h SPLIT_TMP_ADDR 0x06001000, 1,600 bytes: the slave SH-2's stack's
depth below its idle point 0x06001DE8, the stack starting at 0x06002000) under a write watch (sync4b, 27 Nov 2026;
OPEN_ISSUES O154: the second place rested only on the zero-block evidence, SCENARIO_BANKS.md 13.11).

    python -I emu/split_tmp_watch.py OUT [--battles 4,5,6,9,15] [--fields 2,12,22] [--frames 12000] [--field-frames 6000]
                                         [--lo 0x06001000] [--hi 0x06001DC0]

The S3 disc's own engine (x5lib TEST_DISC) from the user's real-play states, on the tracing core's write-log build
(emu/x018_ext_watch.py's Run): every write into [lo, hi) logged (CPU, DMA, DSP: address, writer, pc) and the bytes the
master SH-2, the slave or DMA read there marked, from the state's first frame to its last.
- --battles: battle states. SYNTHETIC driving, as emu/sync_run.py's battles: every 30 frames each force member on the
  field gets the AI flag (record +0x96), so both sides act by themselves (moves, attacks, spells, their combat scenes:
  the slave renders those); confirm (Saturn A: the RetroPad's B) tapped every 20 frames for dialogue.
- --fields: field states: confirm every 20 frames and a walk (Up, Right, Down, Left, 90 frames each in turn), so talk,
  the town's actors and its scenes run.
Each state's cached GFS directory is pointed at the disc first (state_patch.gfs_dir_writes). Reports per state the
writes (the lowest address written: the stack's deepest point inside the window; the window ends below the depth the
slave's stack reaches every frame, 0x06001DDC, so the log stays small) and the reads in the record's place [lo, lo + 1600). Writes OUT/split_tmp_watch.txt; exit 0 when nothing wrote or read the record's place."""
import os, sys, argparse
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import x018_ext_watch as W
from x018_ext_watch import Run, say, lines
import x5lib

REC = 1600                                  # split.h SPLIT_REC_MAX: the second place's bytes
CHARS = 0x06033BE0


def ai_force(r):
    for i in range(60):
        rec = CHARS + 0xB0 * i
        if r.h.read(rec, 1)[0] and r.h.read(rec + 0x99, 1)[0] and r.h.read(rec + 0x97, 1)[0] == 0:
            r.h.write(rec + 0x96, b'\x01')


def one(cue, state, tag, frames, battle, lo, hi, out):
    r = Run(cue, state)
    r.run(2)
    r.start(lo, hi)
    walk = ('UP', 'RIGHT', 'DOWN', 'LEFT')
    for f in range(frames):
        if battle and f % 30 == 0: ai_force(r)
        b = ()
        if f % 20 in range(10, 13): b = ('B',)
        elif not battle: b = (walk[(f // 90) % 4],)
        r.run(1, b)
    m = r.marks(lo, hi)
    r.h.screenshot(os.path.join(out, f'{tag.replace(" ", "_")}.png'))
    r.close()
    ws = m.pop('writes')
    rec_w = [w for w in ws if (w[2] | 0x06000000) < lo + REC]
    rec_r = {k: [a for a in v if a < lo + REC] for k, v in m.items()}
    low = min(((w[2] | 0x06000000) for w in ws), default=None)
    pcs = sorted({w[1] for w in ws})
    say(f'{tag}: {frames} frames; {len(ws)} writes in {lo:08X}-{hi:08X}'
        + (f' (the lowest {low:08X}, {low - (lo + REC)} bytes above the record\'s end {lo + REC:08X}; writers pc '
           + ', '.join(f'{p:08X}' for p in pcs[:8]) + ')' if ws else '')
        + f'; in the record\'s place {lo:08X}-{lo + REC:08X}: {len(rec_w)} writes'
        + ''.join(f', {k} {len(v)}' for k, v in rec_r.items())
        + (' (first: ' + ', '.join(f'{w[2] | 0x06000000:08X} by {w[0] & 0xFF} pc {w[1]:08X}' for w in rec_w[:6]) + ')' if rec_w else ''))
    return not rec_w and not any(rec_r.values())


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('out')
    ap.add_argument('--battles', default='4,5,6,9,15')
    ap.add_argument('--fields', default='2,12,22')
    ap.add_argument('--frames', type=int, default=12000)
    ap.add_argument('--field-frames', type=int, default=6000)
    ap.add_argument('--lo', type=lambda x: int(x, 0), default=0x06001000)
    ap.add_argument('--hi', type=lambda x: int(x, 0), default=0x06001DC0)
    ap.add_argument('--state-dir', default=W.STATE_DIR)
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    cue = x5lib.cue(x5lib.TEST_DISC)
    say(f'disc {cue}; the window {a.lo:08X}-{a.hi:08X}, the record\'s place {a.lo:08X}-{a.lo + REC:08X}')
    ok = True
    runs = [(int(n), True) for n in a.battles.split(',') if n.strip()] + [(int(n), False) for n in a.fields.split(',') if n.strip()]
    for n, battle in runs:
        state = os.path.join(a.state_dir, f'GS-9203_V1.001.state{n}')
        tag = f'state {n} ' + ('battle (AI-led force, SYNTHETIC driving)' if battle else 'field')
        if not os.path.isfile(state): say(f'{tag}: no state {state}'); ok = False; continue
        ok &= one(cue, state, tag, a.frames if battle else a.field_frames, battle, a.lo, a.hi, a.out)
    say('PASS: nothing wrote or read the record\'s place' if ok else 'FAIL')
    open(os.path.join(a.out, 'split_tmp_watch.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')
    sys.exit(0 if ok else 1)


if __name__ == '__main__':
    main()
