"""tools/drv68k/rtest.py tests for lv1_c.c (see rtest.py for the spec's fields).

Several routines read pointers kept in the work area (random bytes there would be wild addresses), so those
tests leave the pointers as the default state (battle 301 after 3,000 frames, sc4_end.state) has them and scramble
what the pointers lead to; the values taken from that state are named below."""
W = 0x7000
PLAYERS = (0x9900, 0x9900 + 8 * 96)
R32 = lambda r: r.getrandbits(32)

# the state's effect bank header (EFFECT_HEADER = 0x4E040: byte +0x21 is 0, so the bank's copy loop has nothing to do
# there; the copy loop's own test (effect_bank_copy) starts at 0x1486 with registers it draws itself)
HDR = 0x4E040
BANK_SRC = (HDR + 0x40, HDR + 0x540)
HDR_FIELDS = [(HDR + 0x20, HDR + 0x21), (HDR + 0x23, HDR + 0x26)]      # +0x20, +0x23..+0x25 (not +0x21)
PLACES = [(a, a + 0x40) for a in (0x42000, 0x46000, 0x4E000, 0x5E000)]  # where the 64 bytes are cleared (by +0x20 & 3)
FADE_CTRL = [(W + 0x1827, W + 0x1828), (W + 0x1830, W + 0x1833)]
MIX_LEVELS = (W + 0x187E, W + 0x188E)

# bank tables of the state (channel records' +4 point at them: 0xB000 and 0x4E580): header words 40/58 and
# 264/282 leave exactly one 18-byte record each; the records are scrambled
BANK_RECORDS = [(0xB028, 0xB03A), (0x4E580 + 264, 0x4E580 + 282)]

SLOTS = [(0x8000 + 0x40 * k + 0x20, 0x8000 + 0x40 * k + 0x30) for k in range(32)]   # +0x20..+0x2F of each slot record
SLOT_TABLES = [(0x4E6C0, 0x4E7A4)]                                      # what the slots' +0x30 point at in the state

EVENTS = (0x9C00, 0x9C00 + 27 * 12)                                      # the 27 pending-event records with a player
EVENT_FIELDS = [(0x9C00 + 12 * k, 0x9C00 + 12 * k + 8) for k in range(27)]   # +0..+7 (the +8 pointer stays)
MIDI = [(0x8840, 0x8841), (0x8A00, 0x8E00)]                              # the MIDI queue's put index and ring


def event_rec(r): return 0x9C00 + 12 * r.randrange(27)


def noop(name, addr, func):
    return dict(addr=addr, func=func,
                inputs=[('d0', lambda r: r.choice([0, 0x10000, 0x8000, 1, r.randrange(1 << 32)]))],
                results='z', scramble=[], cases=100)


TESTS = {
    # the whole routine from the state: the early exits, and (about 1 case in 1,000) the fade's last step
    'effect_fade_tick': dict(addr=0x126C, func='effect_fade_tick', inputs=[], results=None, chip=True,
                             scramble=FADE_CTRL, cases=3000),
    # from 0x12A8 (the bank load), registers none: with the header's bytes +0x20, +0x23..0x25 and the sources scrambled
    'effect_bank_load': dict(addr=0x12A8, func='effect_bank_load', inputs=[], results=None, chip=True,
                             scramble=HDR_FIELDS + [BANK_SRC] + PLACES + FADE_CTRL[1:] + [MIX_LEVELS], cases=150),
    # from 0x1486: A0 where to, A2 the source, D4 the header's byte +0x21 (the copy is 5120 bytes per unit)
    'effect_bank_copy': dict(addr=0x1486, func='effect_bank_copy',
                             inputs=[('a0', 0x60000), ('a2', 0x50000), ('d4', lambda r: r.choice([0, 1, 2, 3, 4, 6, r.randrange(0, 7)]))],
                             results=None, chip=True,
                             scramble=[(0x50000, 0x58000), (0x60000, 0x68000)] + FADE_CTRL[1:] + [MIX_LEVELS], cases=60),
    'mixer_bank_select': dict(addr=0x17B8, func='mixer_bank_select',
                              inputs=[('d1', lambda r: r.randrange(0, 128)),
                                      ('d3', lambda r: r.choice([0, 0, 0, 1, 2, r.randrange(0, 0x100), R32(r)]))],
                              results=None, chip=True,
                              scramble=BANK_RECORDS + FADE_CTRL[1:] + [MIX_LEVELS, (0x423, 0x424), (0x781, 0x782)],
                              cases=600),
    'drv_1afa': noop('drv_1afa', 0x1AFA, 'drv_1afa'),
    'drv_1b36': noop('drv_1b36', 0x1B36, 'drv_1b36'),
    'drv_1b5e': noop('drv_1b5e', 0x1B5E, 'drv_1b5e'),
    'drv_1b6a': noop('drv_1b6a', 0x1B6A, 'drv_1b6a'),
    'drv_1b76': noop('drv_1b76', 0x1B76, 'drv_1b76'),
    'drv_1b82': noop('drv_1b82', 0x1B82, 'drv_1b82'),
    'drv_2432': noop('drv_2432', 0x2432, 'drv_2432'),
    'cmd_level_watch_off': dict(addr=0x1E36, func='cmd_level_watch_off', inputs=[], results=None,
                                scramble=[(0x9802, 0x9803)], cases=30),
    # the shared body at 0x2440 with D6 = blocks - 1 (0x243E itself runs to 0x100000: beyond the interpreter's RAM);
    # blocks 1-5 (0x10000-0x5FFFF): the C's own code sits at 0x7C000
    'drv_2440': dict(addr=0x2440, func='drv_2440', inputs=[('d6', lambda r: r.randrange(0, 5))], results=None,
                     chip=True, scramble=[(0x10000 * k, 0x10000 * k + 0x400) for k in range(1, 6)] + [(0x418, 0x41A)],
                     cases=6),
    # the test tone waits through ~140,000 loop passes: few cases
    'drv_2514': dict(addr=0x2514, func='drv_2514', inputs=[], results=None, chip=True, scramble=[(0x254C, 0x2564)],
                     cases=3),
    # A4 = a slot record of the state; D5 and D6 pass through on the early exit
    'slot_level_ramp_setup': dict(addr=0x38C2, func='slot_level_ramp_setup',
                                  inputs=[('a4', lambda r: 0x8000 + 0x40 * r.randrange(32)), ('d5', R32), ('d6', R32)],
                                  results=['d5', 'd6'], scramble=SLOTS + SLOT_TABLES, cases=1500),
    # the same with no scramble: the slots as the state has them (a slot whose target is its level: state byte +7)
    'slot_level_ramp_setup_state': dict(addr=0x38C2, func='slot_level_ramp_setup',
                                        inputs=[('a4', lambda r: 0x8000 + 0x40 * r.randrange(32)), ('d5', R32),
                                                ('d6', R32)],
                                        results=['d5', 'd6'], scramble=[], cases=200),
    # from 0x4D28 (the event plays): A5 a record, A6 a player
    'pending_event_fire': dict(addr=0x4D28, func='pending_event_fire',
                               inputs=[('a5', event_rec), ('a6', lambda r: 0x9900 + 0x60 * r.randrange(8))],
                               results=None, scramble=[EVENTS, PLAYERS, (0x780, 0x790)] + MIDI, cases=3000),
    'pending_event_tick': dict(addr=0x4D04, func='pending_event_tick', inputs=[('a5', event_rec)], results=None,
                               scramble=EVENT_FIELDS + [PLAYERS, (0x780, 0x790)] + MIDI, cases=8000),
    'player_tempo_set': dict(addr=0x4DD6, func='player_tempo_set',
                             inputs=[('d0', lambda r: r.randrange(0, 8)),
                                     ('d2', lambda r: r.choice([0, 0x8000, 0xFFFF, 0x7FFF, 0x1000, 0xF000,
                                                                r.randrange(0, 0x10000)]))],
                             results='d0', scramble=[PLAYERS], cases=600),
    'stream_levels_report': dict(addr=0x514A, func='stream_levels_report',
                                 inputs=[('a4', lambda r: r.choice([0x9800, 0x9800, 0x9800, 0x7F000]))],
                                 results=None, chip=True,
                                 scramble=[(W + 0x1890, W + 0x18A0), (0x7A0, 0x7B0), (0x480, 0x484)], cases=600),
}
