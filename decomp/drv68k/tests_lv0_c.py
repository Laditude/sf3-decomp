"""tools/drv68k/rtest.py tests for lv0_c.c (see rtest.py for the spec's fields).

The chip's registers can't be scrambled (rtest only fills RAM): they start at zero, so a routine that reads them
(24DE, 2C88, 4DEE) sees zeros, and one that clears them (3A8C, 3AC6, 3B08) writes zeros over zeros. Some
routines have several entries: the same routine over inputs that reach its other paths (random bytes would hide
them: a delay word is almost never 0)."""
SLOTS = (0x8000, 0x8800)
CHANS = (0x7000, 0x8000)
PLAYERS = (0x9900, 0x9C00)


def slot(k): return 0x8000 + 0x40 * k


def pitch_slot(r): return slot(r.randrange(32))


def slot_parts(*parts):
    """scramble ranges inside each of the 32 slots: parts are (from, to) offsets in the slot"""
    return [(slot(k) + a, slot(k) + b) for k in range(32) for a, b in parts]


def draw_a4(r): return slot(r.randrange(32))


def draw_rec(r): return 0x9900 + 96 * r.randrange(8)


TESTS = {
    # 0x1540: the delay word (+0x18) stays at the state's 0 and the low bytes of the counters are random, so the
    # counter passes below zero in 1 case of 64 and the 4 step splits and the flip count all come up
    'slot_pitch_mod': dict(addr=0x1540, func='slot_pitch_mod',
                           inputs=[('a4', draw_a4), ('d5', lambda r: r.getrandbits(32))], results='d5', cases=4000,
                           scramble=slot_parts((0x0C, 0x18), (0x1A, 0x1C), (0x1D, 0x1E), (0x1F, 0x20))),
    # the same with the counters over their whole range (the negative test by the top bit; the flip count mostly > 0)
    'slot_pitch_mod_wide': dict(addr=0x1540, func='slot_pitch_mod',
                                inputs=[('a4', draw_a4), ('d5', lambda r: r.getrandbits(32))], results='d5',
                                scramble=slot_parts((0x0C, 0x18), (0x1A, 0x20))),
    # and with everything random but the delay word's top byte (0): the delay path (word +0x18 != 0) nearly every time,
    # and now and then a delay below 4
    'slot_pitch_mod_delay': dict(addr=0x1540, func='slot_pitch_mod',
                                 inputs=[('a4', draw_a4), ('d5', lambda r: r.getrandbits(32))], results='d5',
                                 scramble=slot_parts((0, 0x18), (0x19, 0x40))),

    # 0x1774, over the state's area map: ids 0, 1, 2 are free entries; the later ones carry flag bits or end the
    # list. The addresses and loaded flags are random: found, found but not loaded, not found
    'area_find': dict(addr=0x1774, func='area_find', inputs=[('d0', lambda r: r.randrange(0x40))], results=None,
                      scramble=[(0x501 + 8 * k, 0x505 + 8 * k) for k in range(10)]),
    # D2 compared (the loaded flag stays): bank 0..2 with garbage in the upper nibble
    'area_find_addr': dict(addr=0x1774, func='area_find',
                           inputs=[('d0', lambda r: r.choice([0, 1, 2]) | (r.randrange(16) << 4))], results='d2',
                           scramble=[(0x501 + 8 * k, 0x504 + 8 * k) for k in range(10)]),

    # 0x1D76: the state's slots belong to player 0, so the player is mostly 0; the channel words' low bytes and
    # the detune are random so the levels land in range, below it and above it
    'player_levels_to_chip': dict(addr=0x1D76, func='player_levels_to_chip',
                                  inputs=[('d0', lambda r: 0x200 * r.choice([0, 0, 0, 1, 7])), ('a1', draw_rec)],
                                  results=None, scramble=[(0x7000 + 0x20 * i + 0x1B, 0x7000 + 0x20 * i + 0x1C)
                                                          for i in range(128)] + [PLAYERS]),
    'player_levels_to_chip_wide': dict(addr=0x1D76, func='player_levels_to_chip',
                                       inputs=[('d0', lambda r: 0x200 * r.choice([0, 0, 0, 1, 7])), ('a1', draw_rec)],
                                       results=None, scramble=[CHANS, PLAYERS]),

    'cmd_cd_level': dict(addr=0x203A, func='cmd_cd_level', inputs=[('a0', 'buf')], results=None,
                         scramble=[(0x8831, 0x8832), (0x888E, 0x8890)]),
    'cmd_84': dict(addr=0x20DA, func='cmd_84', inputs=[], results=None, scramble=[], cases=5),
    'chip_slot_ctl_10': dict(addr=0x23D2, func='chip_slot_ctl_10', inputs=[('d4', lambda r: r.randrange(0x10000))],
                             results=None, scramble=[]),
    # the chip's registers random (chip=True, 10 Nov): the answering path runs too
    'chip_handshake': dict(addr=0x24DE, func='chip_handshake', inputs=[('d0', lambda r: r.randrange(256))],
                           results=None, scramble=[], cases=60, chip=True),
    'cmd_8c': dict(addr=0x25FA, func='cmd_8c', inputs=[('a0', 'buf')], results=None,
                   scramble=[SLOTS, (0x8890, 0x88A0)]),
    'slots_stop_all': dict(addr=0x2C88, func='slots_stop_all', inputs=[], results=None, scramble=[SLOTS, CHANS],
                           cases=60, chip=True),
    # the table at 0x8900: channel numbers 0, 3 and 4 exist; the +4 words are random
    'chan_pos_bits': dict(addr=0x3266, func='chan_pos_bits',
                          inputs=[('d1', lambda r: r.choice([0, 3, 4]) | (r.randrange(2) << 7)),
                                  ('d4', lambda r: r.getrandbits(32))], results='d3',
                          scramble=[(0x8904 + 8 * k, 0x8906 + 8 * k) for k in range(5)]),
    'areas_reset': dict(addr=0x391A, func='areas_reset', inputs=[], results=None, cases=100,
                        scramble=[CHANS, (0x8800, 0x8810), PLAYERS, (0x500, 0x600)]),
    'chip_common_clear': dict(addr=0x3A8C, func='chip_common_clear', inputs=[], results=None, scramble=[], cases=20,
                              chip=True),
    'chip_slot_reg15_clear': dict(addr=0x3AC6, func='chip_slot_reg15_clear', inputs=[], results=None, scramble=[],
                                  cases=20, chip=True),
    'chip_regs_780_clear': dict(addr=0x3B08, func='chip_regs_780_clear', inputs=[], results=None, scramble=[],
                                cases=20, chip=True),
    # the whole of 0x3B4A, with the calls' stack moved out of the page it clears (sp, 10 Nov)
    'work_area_init': dict(addr=0x3B4A, func='work_area_init', inputs=[], results=None, cases=20, sp=0x7EF00,
                           scramble=[(0x7000, 0xA000)]),
    # 0x3B4A itself can't run here (it clears the stack the harness calls from): its second half, from 0x3B5A with D0 = 0
    'work_tables_init': dict(addr=0x3B5A, func='work_tables_init', inputs=[('d0', 0)], results=None,
                             scramble=[(0x882A, 0x882C), (0x8890, 0x88A0), (0x88C0, 0x8900), (0x9000, 0x9400)]),
    'curve_lookup': dict(addr=0x44AA, func='curve_lookup', inputs=[('d0', lambda r: r.randrange(0x10000))],
                         results='d0', scramble=[], cases=1500),
    # the master volume word's high byte stays 0 (it would not stop otherwise): random low byte
    'chip_fade_out': dict(addr=0x4DEE, func='chip_fade_out', inputs=[], results=None, cases=300,
                          scramble=[(0x7F7, 0x7F8)], chip=True),
    'player_bases': dict(addr=0x4F5A, func='player_bases', inputs=[], results=['a4', 'a5', 'a6'], scramble=[],
                         cases=5),
    'error_report': dict(addr=0x4FFC, func='error_report', inputs=[('d0', lambda r: r.getrandbits(32))],
                         results=None, scramble=[(0x8800, 0x8801), (0x780, 0x890)]),
    'level_average': dict(addr=0x512E, func='level_average', inputs=[('a0', 0x7F000), ('a1', 0x7F008)],
                          results='d0', scramble=[]),
    'drv_55f2': dict(addr=0x55F2, func='drv_55f2', inputs=[], results=None, scramble=[(0x480, 0x4E0)], cases=50),
}

