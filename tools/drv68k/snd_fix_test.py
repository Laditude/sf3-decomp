"""The sound driver's bug-fix switches on the tick bench (14 Nov 2026; decomp/include/options.h, OPT_FIX_SND_*).

    python -I tools/drv68k/snd_fix_test.py ORIGINAL_SOUND.ENV [--ticks 14000] [--work DIR]

Builds the driver (tools/drv68k/build_driver.py) with no switch, with each switch alone and with all of them, then:
  1. switches off: the off build is run against the original driver on the Dragon Graveyard run (that it is byte-identical
     to the build made before the switches existed is a cmp of two builds, done by hand);
  2. Dragon Graveyard (S3 C34.SEQ song 1, channel 6, the one song on the discs with the hold pedal): the song and its
     tone bank written into a state's sound RAM (the method of emu/quick_render.py), started by command 01, run for
     --ticks ticks by the original, the off build and each switch alone; every image's chip writes compared with the
     original's: only FIX_SND_HOLD_PEDAL may differ. For the pedal: the pedal-up ticks (the original's 0x2DFA with bit 6
     of the value clear) and the key-off writes (chip byte +0 of a slot with 0x10 set, bit 3 clear) each image makes in
     them;
  (FIX_SND_SLOT_LRU changes slot choice, so it differs from the original by design: chip writes in some ticks and the slot records'
  +0x3E from the first note-off; tools/drv68k/slot_lru_test.py checks it with effects.)
  3. planted: the hold pedal with several held notes (without and with a release step on the voice: the original's bug needs
     the step's low nibble not 0), command 06 and command 10 sent by hand, off against on. The stack page (0x9E00-0x9FFF)
     is left out of the compare: its leftovers follow the code's frames.
"""
import os, sys, struct, argparse, subprocess, json
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(ROOT, 'tools'))
sys.path.insert(0, os.path.join(ROOT, 'tools', 'music'))
sys.path.insert(0, os.path.join(ROOT, 'emu'))
import tickbench as T

STATE = 'E:/RetroArch-Win64/states/Beetle Saturn/GS-9203_V1.001.state13'
SEQ3, SEQ3_MAX = 0x6A800, 0x6000
STEP = int(os.environ.get("SND_STEP", "0x21"), 0)
TON2, TON2_MAX = 0x70800, 0xB800
SWITCHES = ['FIX_SND_COMMAND_10', 'FIX_SND_EVENT_IRQ', 'FIX_SND_COMMAND_06', 'FIX_SND_33RD_LAYER',
            'FIX_SND_PAN_CONTROLLER', 'FIX_SND_HOLD_PEDAL', 'FIX_SND_SLOT_LRU']


def build(env, work, names):
    tag = '_'.join(n[8:] for n in names) or 'off'
    out = os.path.join(work, tag + '.ENV')
    cmd = [sys.executable, '-I', os.path.join(HERE, 'build_driver.py'), env, out, '--work', os.path.join(work, tag + '.build')]
    if names: cmd += ['--opt', ','.join(names)]
    r = subprocess.run(cmd, capture_output=True, text=True)
    if r.returncode: sys.exit(r.stdout + r.stderr)
    return out


def dragon_ram():
    import soundlib, state_patch
    lib = soundlib.Library()
    seq = lib.bank('S3', 'C34.SEQ')
    tb = lib.tone_banks('S3', 'C34.SEQ').get(2)       # C34 has none: it uses the resident banks 0 and 1
    ton = lib.bank(*tb) if tb else None
    ram, regs = T.sound_state(STATE)
    ram = bytearray(ram)
    ram[SEQ3:SEQ3 + SEQ3_MAX] = seq + bytes(SEQ3_MAX - len(seq))
    if ton: ram[TON2:TON2 + TON2_MAX] = ton + bytes(TON2_MAX - len(ton))
    return bytes(ram), regs


def releases(writes):
    """the slots keyed off in a tick's chip writes: byte writes to a slot's register 0 with bit 4 set and bit 3 clear"""
    return sorted((a - 0x100000) >> 5 for a, n, v in writes
                  if a < 0x100400 and (a & 0x1F) == 0 and n == 1 and (v & 0x18) == 0x10)


def run_song(ram, regs, image, ticks, orig_hook=False):
    b = T.Bench(ram, regs, *(T.load_image(image) if image else (None, None)))
    ups = {}
    t = [0]
    if orig_hook:                                   # the original's 0x2DFA: D3 the value, bit 6 clear = pedal up
        step = b.cpu.step
        def hooked():
            if b.cpu.pc == 0x2DFA and not (b.cpu.d[3] & 0x40): ups[t[0]] = b.cpu.d[1] & 0xFF
            step()
        b.cpu.step = hooked
    b.command(0x01, bytes([0, 3, 1, 0, 0]))
    log = []
    for t[0] in range(ticks):
        w, h, r = b.tick()
        log.append((tuple(w), h, r))
    return log, ups


def planted_pedal(ram, regs, images, before_tick, copies=(10, 11, 12), ramp=False):
    """PLANTED (not a state the song makes: its notes there never overlap): run to the tick before a pedal-up, copy the
    held slot's record (the lowest slot of channel 6 held, +0x3B bit 3 clear) into more slots as if a chord had been held,
    then run the pedal-up tick: the slots keyed off"""
    out = {}
    for name, img in images:
        b = T.Bench(ram, regs, *(T.load_image(img) if img else (None, None)))
        b.command(0x01, bytes([0, 3, 1, 0, 0]))
        for _ in range(before_tick): b.tick()
        held = [k for k in range(32) if b.cpu.ram[0x8000 + 0x40 * k + 2] == 6 and not b.cpu.ram[0x8000 + 0x40 * k + 0x3B] & 8]
        for k in copies:
            b.cpu.ram[0x8000 + 0x40 * k:0x8040 + 0x40 * k] = b.cpu.ram[0x8000 + 0x40 * held[0]:0x8040 + 0x40 * held[0]]
        if ramp:       # the held voice's envelope table (+0x30): its release step set (byte 8, level byte 9), slots flagged
            tab = int.from_bytes(b.cpu.ram[0x8000 + 0x40 * held[0] + 0x30:0x8000 + 0x40 * held[0] + 0x34], 'big')
            b.cpu.ram[tab + 8:tab + 10] = bytes([STEP, 0x40])
            for k in (held[0],) + tuple(copies): b.cpu.ram[0x8000 + 0x40 * k] |= 0x40
        w, h, r = b.tick()
        out[name] = (held, releases(w))
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('env'); ap.add_argument('--ticks', type=int, default=14000)
    ap.add_argument('--pedal-only', action='store_true', help='only the original against FIX_SND_HOLD_PEDAL (for a long run)')
    ap.add_argument('--work', default=os.path.join(os.environ.get('TMP', '.'), 'snd_fix_test'))
    a = ap.parse_args()
    os.makedirs(a.work, exist_ok=True)
    off = build(a.env, a.work, [])
    one = {n: build(a.env, a.work, [n]) for n in (['FIX_SND_HOLD_PEDAL'] if a.pedal_only else SWITCHES)}
    ram, regs = dragon_ram()
    ref, ups = run_song(ram, regs, None, a.ticks, orig_hook=True)
    pedal = {t: releases(ref[t][0]) for t in ups}
    print(f'Dragon Graveyard, {a.ticks} ticks: the original driver wrote {sum(len(w) for w, h, r in ref)} chip registers, '
          f'{len(ups)} pedal-ups on channel(s) {sorted(set(ups.values()))}')
    for name, img in ([] if a.pedal_only else [('off', off)]) + list(one.items()):
        log, _ = run_song(ram, regs, img, a.ticks)
        diff = [t for t in range(a.ticks) if log[t][0] != ref[t][0]]
        hd = [t for t in range(a.ticks) if log[t][1] != ref[t][1] or log[t][2] != ref[t][2]]
        print(f'{name:24s} chip writes differ in {len(diff)} ticks (first {diff[:1]}), host/work in {len(hd)} ticks (first {hd[:1]})')
        if name == 'FIX_SND_HOLD_PEDAL' or name == 'off':
            print('   pedal-up tick: slots keyed off, original -> this image')
            for t in sorted(ups):
                print(f'   {t:6d}: {pedal[t]} -> {releases(log[t][0])}')
            more = sum(len(releases(log[t][0])) for t in ups)
            print(f'   key-offs in all {len(ups)} pedal-up ticks: original {sum(len(v) for v in pedal.values())}, {name} {more}')
    pp = planted_pedal(ram, regs, [('original', None), ('off', off), ('FIX_SND_HOLD_PEDAL', one['FIX_SND_HOLD_PEDAL'])],
                       min(ups) if ups else 2408)
    for n, (held, rel) in pp.items(): print(f'planted pedal-up (slots 10-12 copies of held slot {held}): {n:20s} keys off slots {rel}')
    pp = planted_pedal(ram, regs, [('original', None), ('off', off), ('FIX_SND_HOLD_PEDAL', one['FIX_SND_HOLD_PEDAL'])],
                       min(ups) if ups else 2408, ramp=True)
    for n, (held, rel) in pp.items(): print(f'planted pedal-up, release step set on the voice: {n:20s} keys off slots {rel}')
    if a.pedal_only: return
    # planted: command 06 (a full stop) and command 10 (p = 0,0,0,1,0), off against on
    on = build(a.env, a.work, SWITCHES)
    for what, cmd in (('command 06', (0x06, b'')), ('command 10 (0,0,0,1,0)', (0x10, bytes([0, 0, 0, 1, 0])))):
        res = []
        for img in (off, on):
            b = T.Bench(ram, regs, *T.load_image(img))
            for _ in range(200): b.tick()
            b.command(*cmd)
            try:
                w, h, r = b.tick()
                res.append((w, h, r, bytes(b.cpu.ram[0x9C00:0x9E00]) + bytes(b.cpu.ram[0xA000:0xAC00])))
            except Exception as e:
                res.append((str(e), 0, 0, 0)); print(f'  planted {what}, {os.path.basename(img)}: the driver faults ({e})')
        same = [x == y for x, y in zip(res[0], res[1])]
        print(f'planted {what}: chip writes {"same" if same[0] else "DIFFER"}, host {"same" if same[1] else "DIFFER"}, '
              f'work {"same" if same[2] else "DIFFER"}, note records and 0xA000-0xABFF {"same" if same[3] else "DIFFER"}')


if __name__ == '__main__':
    main()
