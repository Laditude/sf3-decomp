"""The C sound driver in Beetle, against the original: the same game state run on both, sound RAM compared every frame
(10 Nov 2026; decomp/drv68k/README.md "The whole driver").

    python -I tools/drv68k/beetle_check.py C_SOUND.ENV C_IMAGE.cue STATE [STATE ...] [--frames 600]
                                           [--cue ORIGINAL.cue] [--out DIR] [--no-race] [--wav]
    python -I tools/drv68k/beetle_check.py C_SOUND.ENV C_IMAGE.cue boot --frames 3000

C_SOUND.ENV is a build of tools/drv68k/build_driver.py (its .syms.json next to it); C_IMAGE.cue an S3 image with it as
SOUND.ENV (emu/make_image.py BASE.cue OUT FOLDER-WITH-SOUND.ENV); ORIGINAL.cue the image the states were saved on
(default the S3 disc). A state holds the driver in sound RAM, so each state is run twice:
  A  as saved, on ORIGINAL.cue, with the 68000 put back at the original's main loop top (0x10BA; SP 0xA000, SR 0x2000,
     A5 0x100000 and A6 0x7000 as its main loop keeps them);
  B  with the C driver installed in its sound RAM as the tick bench does (tools/drv68k/tickbench.py install: vectors,
     code range, the C's cells from the original's), on C_IMAGE.cue, the 68000 at the C's main_loop (SP 0xA000, SR
     0x2000).
Both restart their main loop, so whatever the 68000 was doing when the state was saved (often the timer interrupt) is
dropped the same way. No input. After every frame the host interface (0x400-0xFFF) and the work area (0x7000-0x9DFF;
the stack page 0x9E00-0x9FFF left out) are read from a serialized state and compared, without the two main-loop pass
counters (+0x185C, +0x1844: the C's passes take longer, so they count fewer). Reported per state: the first differing
frame and the bytes, the frames that differ, the 68000's PC range in B (it must stay in the C) and the host's fault bits
(0x420), and how many timer A ticks each counted (+0x1827). The state 'boot' runs both images from power-on instead (no
state, no input: the game loads SOUND.ENV and starts the driver itself, then the logos and the attract).
The timer B interrupt resets the chip's pending bits of both timers (0x422 = 0xC0; the original's 0x16F4 and the C's
alike), so a timer A tick that comes shortly before it is lost unless the main loop has polled it first: the longer a
main-loop pass, the more are lost, and the C's passes are slower. --no-race is a diagnostic: both interrupts (in the
run's sound RAM only) reset timer B's bit alone (0x80), so no tick is lost and the two runs can be compared beyond the
first lost one. The frame dumps go to DIR (default P:/Projects/Modding - SF3 Project/Work/runs/drvtop/beetle).
--wav: both runs' sound too, from the first frame on (emu/libretro_host.py audio=True), as DIR/NAME_A.wav (the
original) and DIR/NAME_B.wav (the C driver), 16-bit stereo at the core's 44.1 kHz.
"""
import os, sys, json, struct, argparse, subprocess
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path[:0] = [HERE, os.path.join(ROOT, 'emu'), os.path.join(ROOT, 'tools'), os.path.join(ROOT, 'tools', 'text')]
import state_patch, tickbench

HOST = (0x400, 0x1000)
WORK = (0x7000, 0x9E00)
TIMING = [0x885C, 0x885D, 0x8844, 0x8845]          # the main loop's pass counters (top.c LOOP_COUNT_2, LOOP_COUNT_1)
OUT = 'P:/Projects/Modding - SF3 Project/Work/runs/drvtop/beetle'
ORIGINAL_CUE = 'P:/Projects/Modding - SF3 Project/SF3Sync/GS-9203_V1.001.cue'


def set_68k(blob, pc, sp=0xA000, srhb=0x20):
    """the 68000's PC, A7 and SR high byte in a state; A5 and A6 the bases the original's main loop keeps (the chip,
    the work area: a state saved in the interrupt holds the song players' there)"""
    b = bytearray(blob)
    offs = state_patch.offsets(blob)
    o, n = offs[('M68K', 'PC')]; b[o:o + 4] = struct.pack('<I', pc)
    o, n = offs[('M68K', 'DA')]; b[o + 52:o + 64] = struct.pack('<3I', 0x100000, 0x7000, sp)
    o, n = offs[('M68K', 'SRHB')]; b[o] = srhb
    return bytes(b)


def prepare(state, c_env, syms, no_race=False):
    """(blob A, blob B, the 68000's PC and SR in the saved state)"""
    blob = state_patch.load_blob(state)
    offs = state_patch.offsets(blob)
    o, _ = offs[('M68K', 'PC')]; pc0 = struct.unpack('<I', blob[o:o + 4])[0]
    o, _ = offs[('M68K', 'SRHB')]; sr0 = blob[o]
    ram = bytearray(state_patch.read(blob, 0x25A00000, 0x80000, offs))
    top = tickbench.Bench(bytes(ram), bytes(0x1000)).top
    a = set_68k(blob, top)
    tickbench.install(ram, c_env, syms)
    b = state_patch.patch(blob, [(0x25A00000, bytes(ram[0:0x7000]))])
    b = set_68k(b, syms['main_loop'])
    if no_race:
        if bytes(ram_a := state_patch.read(blob, 0x25A016F4, 6, offs)) != bytes.fromhex('3B7C00C00422'):
            sys.exit(f'0x16F4 is {ram_a.hex()}')
        a = state_patch.patch(a, [(0x25A016F6, bytes([0x00, 0x80]))])
        t = syms['timer_b_interrupt']
        k = c_env.find(bytes.fromhex('33FC00C000100422'), t, t + 0x40)
        if k < 0: sys.exit("the C's timer B interrupt has no move.w #0xC0,0x100422")
        b = state_patch.patch(b, [(0x25A00000 + k + 2, bytes([0x00, 0x80]))])
    return a, b, pc0, sr0


def side(cue, blob_path, frames, out, wav=False):
    """one run: every frame's host and work areas and the 68000's PC, to OUT (.bin) and OUT.json; with wav its sound
    to OUT without .bin, .wav"""
    from libretro_host import Host
    h = Host(audio=wav)
    h.load_game(cue)
    if blob_path != 'boot': h.load_state(open(blob_path, 'rb').read())
    raw = h.state_bytes()
    offs = state_patch.offsets(raw)
    ro, _ = offs[('SCSP', 'RAM')]
    po, _ = offs[('M68K', 'PC')]
    pcs = []
    with open(out, 'wb') as f:
        for k in range(frames):
            h.run(1)
            raw = h.state_bytes()
            for lo, hi in (HOST, WORK):
                seg = bytearray(raw[ro + lo:ro + hi]); seg[0::2], seg[1::2] = seg[1::2], seg[0::2]
                f.write(seg)
            pcs.append(struct.unpack('<I', raw[po:po + 4])[0])
    json.dump(pcs, open(out + '.json', 'w'))
    if wav: h.write_wav(os.path.splitext(out)[0] + '.wav')
    h.close()


def compare(fa, fb, frames, syms):
    n = (HOST[1] - HOST[0]) + (WORK[1] - WORK[0])
    da, db = open(fa, 'rb').read(), open(fb, 'rb').read()
    pa, pb = json.load(open(fa + '.json')), json.load(open(fb + '.json'))
    addr = lambda i: HOST[0] + i if i < HOST[1] - HOST[0] else WORK[0] + i - (HOST[1] - HOST[0])
    skip = {i for i in range(n) if addr(i) in TIMING}
    first, bad, where = None, 0, {}
    for k in range(frames):
        a, b = da[k * n:(k + 1) * n], db[k * n:(k + 1) * n]
        d = [i for i in range(n) if a[i] != b[i] and i not in skip]
        if d:
            bad += 1
            for i in d: where[addr(i)] = where.get(addr(i), 0) + 1
            if first is None: first = (k, [(addr(i), a[i], b[i]) for i in d[:8]], len(d))
    faults = [da[k * n + 0x20] for k in range(frames)], [db[k * n + 0x20] for k in range(frames)]   # 0x420
    ta = lambda d: sum((d[(k + 1) * n + 0xC00 + 0x1827] - d[k * n + 0xC00 + 0x1827]) & 0xFF for k in range(frames - 1))
    code_end = max(v for k, v in syms.items() if k.startswith('drv_sega_tag')) + 4
    out_of_c = sum(1 for p in pb if not (0x1000 <= p < code_end))
    return first, bad, where, faults, (min(pb), max(pb)), out_of_c, (ta(da), ta(db))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('c_env'); ap.add_argument('c_cue'); ap.add_argument('states', nargs='+')
    ap.add_argument('--frames', type=int, default=600); ap.add_argument('--cue', default=ORIGINAL_CUE)
    ap.add_argument('--out', default=OUT)
    ap.add_argument('--no-race', action='store_true', help='both interrupts reset timer B only (a diagnostic)')
    ap.add_argument('--wav', action='store_true', help="both runs' sound as DIR/NAME_A.wav and DIR/NAME_B.wav")
    ap.add_argument('--side', nargs=4, metavar=('CUE', 'BLOB', 'FRAMES', 'OUT'), help=argparse.SUPPRESS)
    a = ap.parse_args()
    if a.side:
        side(a.side[0], a.side[1], int(a.side[2]), a.side[3], a.wav); return
    os.makedirs(a.out, exist_ok=True)
    c_env = open(a.c_env, 'rb').read()
    syms = json.load(open(a.c_env + '.syms.json'))
    for st in a.states:
        name = os.path.splitext(os.path.basename(st))[0]
        if st == 'boot':
            A = B = None; pc0 = sr0 = 0
        else:
            A, B, pc0, sr0 = prepare(st, c_env, syms, a.no_race)
            name += '_norace' if a.no_race else ''
        runs = []
        for tag, blob, cue in (('A', A, a.cue), ('B', B, a.c_cue)):
            bp = 'boot'
            if blob is not None:
                bp = os.path.join(a.out, f'{name}_{tag}.state')
                open(bp, 'wb').write(blob)
            fo = os.path.join(a.out, f'{name}_{tag}.bin')
            runs.append(subprocess.Popen([sys.executable, '-I', __file__, 'x', 'x', 'x', '--side', cue, bp,
                                          str(a.frames), fo] + (['--wav'] if a.wav else [])))
        for r in runs:
            if r.wait(): sys.exit(f'{name}: a run failed')
        first, bad, where, faults, pcr, out_of_c, ticks = compare(os.path.join(a.out, f'{name}_A.bin'),
                                                          os.path.join(a.out, f'{name}_B.bin'), a.frames, syms)
        print(f'{name}: the 68000 was at {pc0:06X} (SR {sr0:02X}xx) when saved; {a.frames} frames: '
              + ('host and work areas alike every frame' if not bad else
                 f'{bad} frames differ, the first {first[0]} ({first[2]} bytes: '
                 + ', '.join('%04X %02X/%02X' % x for x in first[1]) + ')'))
        if bad:
            top = sorted(where.items(), key=lambda t: -t[1])[:12]
            print('   bytes that differ most (address: frames): ' + ', '.join(f'{x:04X}: {c}' for x, c in top))
        print(f'   B: the 68000 at {pcr[0]:06X}-{pcr[1]:06X} at frame ends ({out_of_c} frames outside the C); '
              f'host fault bits 0x420: A {sorted(set(faults[0]))}, B {sorted(set(faults[1]))}; '
              f'timer A ticks: A {ticks[0]}, B {ticks[1]}')


if __name__ == '__main__':
    main()
