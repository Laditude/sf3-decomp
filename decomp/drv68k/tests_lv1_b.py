"""tools/drv68k/rtest.py tests for lv1_b.c (see rtest.py for the spec's fields).

Notes on what these tests do not reach (harness limits, not routine properties):
  - 0x1758: the "address 0" path (the long at +0x184C is the area map's address, never 0 in a state) is not reached;
  - 0x1994: the "no table" path (the channel record's pointer 0) is not reached: the channel is the state's own (the
    word at +0x180A), and the harness can only scramble bytes, not pick it;
  - 0x243A: see the entry's note."""
WORK = 0x7000
PLAYERS = (0x9900, 0x9900 + 8 * 96)
SLOTS = (WORK + 0x1000, WORK + 0x1800)                 # 32 slot records of 0x40
SLOT_BYTES4 = [(WORK + 0x1000 + 0x40 * k + 4, WORK + 0x1000 + 0x40 * k + 5) for k in range(32)]
MONO = (WORK + 0x1831, WORK + 0x1832)
FADE = (WORK + 0x1832, WORK + 0x1833)
MIX = (WORK + 0x187E, WORK + 0x1890)
STREAMS = (WORK + 0x1890, WORK + 0x18A0)
FLAGS_420 = (0x420, 0x424)
REC = 0x78000                                          # scratch records in sound RAM the state leaves alone
REC_AREA = (REC, REC + 0x40)
TONE = 0x78100
TONE_AREA = (TONE, TONE + 0x100)
R32 = lambda r: r.getrandbits(32)

# the headers of the tone banks 0, 1 and 2 in the default state's area map (0xB000, 0x4E580, 0x70800): the high
# bytes of their two offset words are scrambled, the low bytes stay (even, so the record's reads stay aligned)
BANK_HEADERS = [(a + k, a + k + 1) for a in (0xB000, 0x4E580, 0x70800) for k in (0, 2)]


def pick(*vals):
    return lambda r: r.choice(vals)


TESTS = {
    'slot_levels_load': dict(addr=0x1222, func='slot_levels_load', inputs=[], results=None,
                             scramble=[MONO, MIX, SLOTS], chip=True),
    'slot_levels_load_fading': dict(addr=0x1222, func='slot_levels_load', inputs=[], results=None,
                                    scramble=[MONO, FADE, MIX, SLOTS], chip=True, cases=60),
    'cmd_mixer_select': dict(addr=0x1758, func='cmd_mixer_select', inputs=[('a0', 'buf')], results=None,
                             scramble=[FLAGS_420, MONO, MIX, (WORK + 0x1848, WORK + 0x1850)] + BANK_HEADERS,
                             chip=True, cases=600),
    'channel_program_set': dict(addr=0x1994, func='channel_program_set',
                                inputs=[('d2', lambda r: r.choice([r.randrange(16), r.randrange(256), R32(r)]))],
                                results=None,
                                scramble=[FLAGS_420, (0x780, 0x880), (WORK + 0x1800, WORK + 0x1801),
                                          (WORK + 0x180, WORK + 0x182), (WORK + 0x188, WORK + 0x18A),
                                          (0xB001, 0xB002)], cases=3000),
    'cmd_none_8f': dict(addr=0x1B02, func='cmd_none_8f',
                        inputs=[('d0', lambda r: r.choice([0, 0x10000, 0x8000, 1, R32(r)]))],
                        results='z', scramble=[], cases=60),
    'cmd_none_0f': dict(addr=0x1B42, func='cmd_none_0f',
                        inputs=[('d0', lambda r: r.choice([0, 0x10000, 0x8000, 1, R32(r)]))],
                        results='z', scramble=[], cases=60),
    'cmd_none_18': dict(addr=0x1B66, func='cmd_none_18',
                        inputs=[('d0', lambda r: r.choice([0, 0x10000, 0x8000, 1, R32(r)]))],
                        results='z', scramble=[], cases=60),
    'cmd_none_1b': dict(addr=0x1B72, func='cmd_none_1b',
                        inputs=[('d0', lambda r: r.choice([0, 0x10000, 0x8000, 1, R32(r)]))],
                        results='z', scramble=[], cases=60),
    'cmd_none_1e': dict(addr=0x1B7E, func='cmd_none_1e',
                        inputs=[('d0', lambda r: r.choice([0, 0x10000, 0x8000, 1, R32(r)]))],
                        results='z', scramble=[], cases=60),
    'cmd_level_watch_on': dict(addr=0x1E28, func='cmd_level_watch_on', inputs=[], results=None,
                               scramble=[(0x9802, 0x9803)], cases=20),
    'stream_pair_stop': dict(addr=0x23A4, func='stream_pair_stop',
                             inputs=[('d7', lambda r: r.choice([2 * r.randrange(8), 2 * r.randrange(8), r.randrange(15)]))],
                             results=None, scramble=[STREAMS], chip=True, cases=600),
    # the RAM test: it overwrites sound RAM 0x10000-0x7FFFF longword by longword, the C's own code (0x7C000) among it
    'hw_check_ram_7': dict(addr=0x243A, func='hw_check_ram_7', inputs=[], results=None,
                           scramble=[(0x418, 0x41A)], chip=True, cases=2, code_at=0xE000),   # the C outside the RAM it tests
    # the test tone waits through ~140,000 loop passes: few cases
    'chip_test_tone_ff': dict(addr=0x250E, func='chip_test_tone_ff', inputs=[], results=None,
                              scramble=[(0x254C, 0x2564)], chip=True, cases=3),
    'slot_mod_load': dict(addr=0x370A, func='slot_mod_load',
                          inputs=[('a2', TONE), ('a4', REC), ('d5', R32)], results='d5',
                          scramble=[TONE_AREA, REC_AREA, (0xB004, 0xB006), (0xB000, 0xB400), (0x42AA, 0x43AA)],
                          cases=600),
    'mixer_regs_load': dict(addr=0x46B2, func='mixer_regs_load',
                            inputs=[('d0', lambda r: r.choice([r.randrange(8), R32(r)])),
                                    ('d1', lambda r: r.choice([r.randrange(32), R32(r)]))],
                            results=None, scramble=[(0x484, 0x485), (0x475A, 0x4852)], chip=True, cases=600),
    'player_byte21_set': dict(addr=0x4DBE, func='player_byte21_set',
                              inputs=[('d0', lambda r: r.choice([r.randrange(8), R32(r)])), ('d1', R32)],
                              results='z', scramble=[PLAYERS], cases=300),
    # the counter (byte +3) is 0 in the state's record at 0x9800: the averaging path; the second one scrambles it
    'level_meter_update': dict(addr=0x50C8, func='level_meter_update', inputs=[('a4', 0x9800)], results=None,
                               scramble=[(0x790, 0x7A0)], chip=True, cases=100),
    'level_meter_update_counting': dict(addr=0x50C8, func='level_meter_update', inputs=[('a4', 0x9800)],
                                        results=None, scramble=[(0x790, 0x7A0), (0x9803, 0x9804)], chip=True,
                                        cases=100),
}
