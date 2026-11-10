"""tools/drv68k/rtest.py tests for lv0_a.c (see rtest.py for the spec's fields).
The chip's registers start at zero in the harness and can't be scrambled: what a routine reads from the chip
(and the clearing of chip registers that are already zero) is only weakly tested; noted per routine."""

SCRATCH = 0x7A000          # a scrambled area for record/table pointers (rtest compares RAM only below the C's code at 0x7C000)
SC_SCRATCH = (SCRATCH, SCRATCH + 0x180)
MONO = (0x8831, 0x8832)                     # work +0x1831
FADE = (0x8832, 0x8833)                     # work +0x1832
MIX = (0x887E, 0x8890)                      # work +0x187E.. the 18 level bytes
SLOT_BYTES = [(0x8000 + 0x40 * k + o, 0x8000 + 0x40 * k + o + 1) for k in range(32) for o in (4, 8, 9, 0x34, 0x3B)]
R32 = lambda r: r.getrandbits(32)           # a register with garbage in its upper bits

TESTS = {
    'midi_out_flush': dict(addr=0x116A, func='midi_out_flush', inputs=[], results=None,
                           scramble=[(0x8869, 0x886A), (0x886B, 0x886C), (0x9000, 0x9400)], chip=True),
    # 0x1714 nops its own code at 0x29DC (with 0x4E1 bit 6 clear); the C turns drv_midi_log off instead. The RAM at
    # 0x29DC isn't compared; the variable is: off after the call exactly when the original's 0x29DC holds the nops
    # (it starts as 0x29DC was: the scramble makes it "not nopped", on, almost always)
    'driver_self_patch': dict(addr=0x1714, func='driver_self_patch', inputs=[], results=None,
                              scramble=[(0x4E1, 0x4E2), (0x29DC, 0x29E0)], skip=[(0x29DC, 0x29E0)],
                              check=lambda o, c, syms: [] if (o.rl(0x29DC) == 0x4E714E71) == (c.rb(syms['drv_midi_log']) == 0)
                              else [f"0x29DC {o.rl(0x29DC):08X} / drv_midi_log {c.rb(syms['drv_midi_log'])}"]),
    'mix_levels_load': dict(addr=0x1802, func='mix_levels_load', inputs=[('a0', lambda r: r.randrange(0x700, 0x800))],
                            results='a0', scramble=[MONO, MIX]),
    'mix_levels_load_fading': dict(addr=0x1802, func='mix_levels_load',
                                   inputs=[('a0', lambda r: r.randrange(0x700, 0x800))], results='a0',
                                   scramble=[MONO, FADE, MIX], cases=100),
    'cmd_song_pan': dict(addr=0x1E44, func='cmd_song_pan', inputs=[('a0', 'buf')], results=None,
                         scramble=[(0x7000, 0x7FFF), MONO] + SLOT_BYTES, chip=True),
    'cmd_cd_pan': dict(addr=0x207E, func='cmd_cd_pan', inputs=[('a0', 'buf')], results=None,
                       scramble=[MONO, (0x888E, 0x8890)]),
    'cmd_stream_start': dict(addr=0x20DC, func='cmd_stream_start', inputs=[('a0', 'buf')], results=None,
                             scramble=[MONO, (0x8890, 0x88A0), (0x8000, 0x8800)], chip=True),
    'cmd_mixer_set': dict(addr=0x23E2, func='cmd_mixer_set', inputs=[('a0', 'buf')], results=None,
                          scramble=[MIX], cases=1500),
    # the test tone waits through ~140,000 loop passes: few cases
    'chip_test_tone': dict(addr=0x2518, func='chip_test_tone', inputs=[('d2', lambda r: r.choice([0xE0, 0xFF, 0xEF, R32(r)]))],
                           results=None, scramble=[(0x254C, 0x2564)], cases=4),
    'area_song_find': dict(addr=0x263A, func='area_song_find',
                           inputs=[('d2', lambda r: r.randrange(0, 7)), ('d3', lambda r: r.randrange(0, 300))],
                           results=['a2'],
                           scramble=[(0x420, 0x424)] + [(0x504 + 8 * k, 0x505 + 8 * k) for k in range(32)]),
    'host_flag_422_bit1_set': dict(addr=0x2E74, func='host_flag_422_bit1_set', inputs=[], results=None,
                                   scramble=[(0x420, 0x424)]),
    'slot_pitch_set': dict(addr=0x360C, func='slot_pitch_set',
                           inputs=[('d5', R32), ('a2', SCRATCH), ('a4', SCRATCH + 0x80),
                                   ('a5', lambda r: 0x100000 + 0x20 * r.randrange(32))],
                           results='d2', scramble=[SC_SCRATCH, (0x3BA6, 0x4466)], cases=10000),
    'chip_reg0d_fill': dict(addr=0x3A70, func='chip_reg0d_fill', inputs=[], results=None, scramble=[], cases=2),
    'player_flags_clear': dict(addr=0x3A9C, func='player_flags_clear', inputs=[], results=None,
                               scramble=[(0x780, 0x790)], cases=20),
    'mix_levels_clear': dict(addr=0x3ADA, func='mix_levels_clear', inputs=[], results=None, scramble=[MIX], cases=20, chip=True),
    'chip_block_700_clear': dict(addr=0x3B10, func='chip_block_700_clear', inputs=[], results=None, scramble=[],
                                 cases=2, chip=True),
    'signed_square': dict(addr=0x426C, func='signed_square', inputs=[('d0', lambda r: r.randrange(256))],
                          results='d0', scramble=[], cases=600),
    'flags_from_word': dict(addr=0x4668, func='flags_from_word',
                            inputs=[('d0', lambda r: r.choice([0, r.randrange(1, 65536) << 16, R32(r), r.randrange(65536)]))],
                            results='z', scramble=[]),
    # from a state where the slots it waits for come free (in the default one it waits ~65,000 rounds)
    'chip_fade_wait': dict(addr=0x4E28, func='chip_fade_wait', inputs=[], results=None, scramble=[], cases=3,
                           state=r'P:/Projects/Modding - SF3 Project/Work/runs/scenes/boot_x009_f1830.state'),
    'player_status0_set': dict(addr=0x4FC0, func='player_status0_set', inputs=[('a6', 'buf')], results='z',
                               scramble=[(0x780, 0x980)]),
    'pending_event_add': dict(addr=0x5014, func='pending_event_add',
                              inputs=[('a5', SCRATCH), ('d0', R32), ('d1', R32), ('d2', R32), ('d4', R32), ('a6', R32)],
                              results=None, scramble=[SC_SCRATCH]),
    # every record in use: the table is full (an area of the state's sound RAM with bit 7 set in exactly 32 records
    # of 12 bytes, the 33rd clear: a loop that doesn't stop at 32 would write there)
    'pending_event_add_full': dict(addr=0x5014, func='pending_event_add',
                                   inputs=[('a5', 0x65348), ('d0', R32), ('d1', R32), ('d2', R32), ('d4', R32),
                                           ('a6', R32)], results=None, scramble=[], cases=20),
    'stream_level_poll': dict(addr=0x51BE, func='stream_level_poll',
                              inputs=[('a0', 'buf'), ('a1', SCRATCH), ('d0', lambda r: r.randrange(0, 40)), ('d1', R32)],
                              results='d1', scramble=[(SCRATCH, SCRATCH + 1)], chip=True),
    'sweep_setup': dict(addr=0x5774, func='sweep_setup',
                        inputs=[('a6', SCRATCH), ('d5', R32), ('d6', R32), ('d7', R32)],
                        results=['d1', 'd2', 'd3', 'd4'], scramble=[(SCRATCH, SCRATCH + 0x40)], cases=3000),
}
