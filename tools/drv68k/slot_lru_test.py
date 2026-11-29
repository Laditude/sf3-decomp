"""FIX_SND_SLOT_LRU on the tick bench (29 Nov 2026; decomp/include/options.h, midi_note_on's free-slot choice).

    python -I tools/drv68k/slot_lru_test.py OFF.ENV ON.ENV [--ticks 8000] [--state STATE] [--effects 2,3,...]

OFF.ENV and ON.ENV are builds of tools/drv68k/build_driver.py without and with FIX_SND_SLOT_LRU. Both are run from the
same sound RAM (a game state, default: battle 301 after 3,000 frames, its music playing) with the same commands: every
--every ticks the next effect song of the effect bank (SEQ bank 0, effect id 0x200 + n -> song n) is started on song
players 2-7, as 1ST's effect slot table does. After each tick the slot records (32 x 0x40 at 0x8000) are compared with
the tick's key-ons (chip register 0, bits 3-4 set), which gives per key-on: the new note's player, whether the slot held
a sounding note (+0x3A bit 3: a steal) or had been released within the last RELEASE_TICKS ticks (a cut tail).
Printed for each image: key-ons by music (players 0-1) and effects (2-7), steals, tails cut, and the slot occupancy
(sounding slots per tick, the peak). The same steals, the same occupancy and the same key-on counts mean the
priority behaviour is as before; the tails cut by the new notes are what the switch changes."""
import os, sys, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(ROOT, 'tools'))
sys.path.insert(0, os.path.join(ROOT, 'emu'))
import tickbench as T

SLOTS = 0x8000
RELEASE_TICKS = 25             # about 50 ms at timer B's 501 Hz: a slot released this recently still sounds its tail


def run(ram, regs, image, ticks, every, effects):
    b = T.Bench(ram, regs, *T.load_image(image))
    rel = [-10**9] * 32           # the tick each slot was last seen released
    prev = [None] * 32
    st = dict(music=0, effect=0, steal=0, steal_effect=0, tail=0, tail_effect=0, tail_music=0, peak=0, occ=0)
    started = []
    ages = []
    nxt = 0
    errs = set()
    for t in range(ticks):
        if t % every == 0 and t:
            p = 2 + (nxt % 6)
            b.command(0x01, bytes([p, 0, effects[nxt % len(effects)], 0, 0]))
            started.append((t, p, effects[nxt % len(effects)]))
            nxt += 1
        snap = [(b.cpu.ram[SLOTS + 0x40 * k + 0x3B] & 8, 0) for k in range(32)]
        w, h, r = b.tick()
        keyon = sorted({(a - 0x100000) >> 5 for a, n, v in w if a < 0x100400 and (a & 0x1F) == 0 and n == 1 and (v & 0x18) == 0x18})
        for k in keyon:
            player = int.from_bytes(b.cpu.ram[SLOTS + 0x40 * k + 6:SLOTS + 0x40 * k + 8], 'big') >> 9     # a player's word is n * 0x200
            eff = player >= 2
            st['effect' if eff else 'music'] += 1
            if snap[k][0]:
                st['steal'] += 1; st['steal_effect'] += eff
            else:
                age = t - rel[k]
                ages.append(age)
                if age <= RELEASE_TICKS:
                    st['tail'] += 1; st['tail_effect' if eff else 'tail_music'] += 1
        for k in range(32):
            if snap[k][0] and not (b.cpu.ram[SLOTS + 0x40 * k + 0x3B] & 8): rel[k] = t
        n = sum(1 for k in range(32) if b.cpu.ram[SLOTS + 0x40 * k + 0x3B] & 8)
        st['peak'] = max(st['peak'], n); st['occ'] += n
        errs.add(int.from_bytes(b.cpu.ram[0x4FFC:0x4FFE], 'big'))
    st['occ'] = st['occ'] / ticks
    st['age'] = sum(min(a, 2000) for a in ages) / max(1, len(ages))
    return st, started, errs


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('off'); ap.add_argument('on')
    ap.add_argument('--ticks', type=int, default=8000)
    ap.add_argument('--every', type=int, default=150)
    ap.add_argument('--state', default=os.path.join(os.path.dirname(ROOT), '..', 'Work', 'runs', 'scenes', 'sc4_end.state'))
    ap.add_argument('--effects', default='0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15')
    a = ap.parse_args()
    ram, regs = T.sound_state(a.state)
    eff = [int(x) for x in a.effects.split(',')]
    res = {}
    for name, img in (('off', a.off), ('on', a.on)):
        st, started, errs = run(ram, regs, img, a.ticks, a.every, eff)
        res[name] = st
        print(f'{name:4s} key-ons music {st["music"]:5d}, effects {st["effect"]:5d}; steals of sounding notes {st["steal"]:4d} '
              f'(by effects {st["steal_effect"]}); release tails cut within {RELEASE_TICKS} ticks {st["tail"]:4d} '
              f'(effects {st["tail_effect"]}, music {st["tail_music"]}); mean ticks since release {st["age"]:.0f}; sounding slots peak {st["peak"]}, mean {st["occ"]:.2f}; '
              f'error words seen {sorted(hex(e) for e in errs)}')
    print(f'{len(started)} effect starts, last tick {started[-1][0] if started else None}')


if __name__ == '__main__':
    main()
