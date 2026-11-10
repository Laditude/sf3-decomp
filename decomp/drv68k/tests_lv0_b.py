"""tools/drv68k/rtest.py tests for lv0_b.c (see rtest.py for the spec's fields).

Notes on what these tests cannot see (harness limits, not routine properties):
  - the sound chip starts all zero in every case, so a routine that only clears or ANDs chip registers (0x1248, 0x3AFE,
    0x3B18) leaves it unchanged: those tests pass anything that writes zeros;
  - only the final chip contents are compared, not the order of writes (0x4EA8's ramp);
  - the C flag a routine returns (0x247A, 0x466C) is not compared (only Z is: 0x1AC2).
"""
WORK = 0x7000
PLAYERS = (0x9900, 0x9900 + 8 * 96)
SLOTS = (WORK + 0x1000, WORK + 0x1800)                 # 32 slot records of 0x40
STREAM_SLOTS = (WORK + 0x1890, WORK + 0x18A0)
FLAG_1831 = (WORK + 0x1831, WORK + 0x1832)
RING = (WORK + 0x1A00, WORK + 0x1E00)                  # MIDI queue
PUT = (WORK + 0x1840, WORK + 0x1841)
REC = 0x78000                                          # a scratch record in sound RAM the state leaves unused (the
                                                       # harness compares RAM only below the C's own code at 0x7C000)
REC_AREA = (REC, REC + 0x40)
TONE = 0x78100
TONE_AREA = (TONE, TONE + 0x100)

# the song players' headers in the default state (battle 301): PLAYER(n)+0x10
HEADERS = [0x6a80a, 0x664c4, 0x64ca6, 0x62130, 0x620ca, 0x64428, 0x62fbc, 0x622ca]
SEQ_DATA = (0x62000, 0x6C000)
# the data between the headers (a header is 0x18 bytes; modes 1-3 read them)
SEQ_GAPS = []
_p = SEQ_DATA[0]
for _h in sorted(HEADERS):
    SEQ_GAPS.append((_p, _h)); _p = _h + 0x18
SEQ_GAPS.append((_p, SEQ_DATA[1]))
# the places the default state's 8 stream records point at (read pointer, call point, restart point): the events a
# step reads first; scrambling just these gives many control bytes (a random 40 KB gives few per case)
SEQ_NEAR = [(p, p + 0x30) for p in (0x6bb94, 0x6671e, 0x64cf9, 0x62158, 0x62103, 0x64455, 0x62fdc, 0x6232c,
                                    0x6aa22, 0x64cf0, 0x6bae5, 0x665e3, 0x6232c, 0x6231d)]
SEQ_COUNTERS = [(0x5260 + 32 * n + 0x18, 0x5260 + 32 * n + 0x1A) for n in range(8)]


def pick(*vals):
    return lambda r: r.choice(vals)


def slot_rec(r): return WORK + 0x1000 + 0x40 * r.randrange(32)
def player_rec(r): return 0x9900 + 96 * r.randrange(8)
def byte(r): return r.randrange(256)
def small_or_byte(r): return r.choice([0, 1, 0x20, 0x3F, 0x40, 0x41, 0x60, 0x7F, r.randrange(128), r.randrange(256)])
def word32(r): return r.randrange(1 << 32)


TESTS = {
    'chip_slots_keep_high_bits': dict(addr=0x1248, func='chip_slots_keep_high_bits', inputs=[], results=None,
                                      scramble=[], cases=2),
    'host_marker_check': dict(addr=0x1728, func='host_marker_check', inputs=[], results=None, scramble=[], cases=2),
    'host_marker_check_scrambled': dict(addr=0x1728, func='host_marker_check', inputs=[], results=None,
                                        scramble=[(0x1754, 0x1758), (0x421, 0x422)], cases=100),
    'cmd_exit_flags': dict(addr=0x1AC2, func='cmd_exit_flags',
                           inputs=[('d0', lambda r: r.choice([0, 0x10000, 0x8000, 1, r.randrange(1 << 32)]))],
                           results='z', scramble=[], cases=100),
    'slots_and_players_reset': dict(addr=0x1F54, func='slots_and_players_reset', inputs=[], results=None,
                                    scramble=[(WORK, WORK + 0x1000), (WORK + 0x1800, WORK + 0x180C), PLAYERS],
                                    cases=20),
    'cmd_master_volume': dict(addr=0x20C2, func='cmd_master_volume', inputs=[('a0', 'buf')], results=None,
                              scramble=[(0x7F6, 0x7F8)]),
    'cmd_stream_params': dict(addr=0x22E6, func='cmd_stream_params', inputs=[('a0', 'buf')], results=None,
                              scramble=[SLOTS, FLAG_1831, STREAM_SLOTS]),
    'ram_test_64k': dict(addr=0x247A, func='ram_test_64k',
                         inputs=[('a0', lambda r: 0x10000 * r.randrange(1, 7))], results=['a0'],
                         scramble=[(0x10000 * k, 0x10000 * k + 0x400) for k in range(1, 7)], cases=12),
    'cmd_8b_stream_flags': dict(addr=0x2584, func='cmd_8b_stream_flags', inputs=[('a0', 'buf')], results=None,
                                scramble=[SLOTS, STREAM_SLOTS]),
    'midi_msg_log': dict(addr=0x2A3A, func='midi_msg_log', inputs=[('a1', 'buf')], results=None,
                         scramble=[(WORK + 0x1868, WORK + 0x186A), (WORK + 0x2000, WORK + 0x2400)]),
    'drv_2e84': dict(addr=0x2E84, func='drv_2e84', inputs=[], results=None, scramble=[(0x422, 0x423)], cases=10),
    'slot_env_load': dict(addr=0x3684, func='slot_env_load',
                          inputs=[('a2', TONE), ('a4', slot_rec)], results=None,
                          scramble=[TONE_AREA, SLOTS, (0xB006, 0xB008), (0xB000, 0xB400)]),
    'chip_slots_write_0x10': dict(addr=0x3A7A, func='chip_slots_write_0x10', inputs=[], results=None, scramble=[],
                                  cases=2),
    'chip_slots_or_1f_at_0b': dict(addr=0x3AAC, func='chip_slots_or_1f_at_0b', inputs=[], results=None,
                                   scramble=[], cases=2),
    'chip_clear_0800': dict(addr=0x3AFE, func='chip_clear_0800', inputs=[], results=None, scramble=[], cases=2),
    'chip_clear_0c00': dict(addr=0x3B18, func='chip_clear_0c00', inputs=[], results=None, scramble=[], cases=2),
    'step_table_signed': dict(addr=0x428C, func='step_table_signed', inputs=[('d0', byte)], results='d0',
                              scramble=[]),
    'drv_466c': dict(addr=0x466C, func='drv_466c', inputs=[], results=None, scramble=[], cases=2),
    'master_volume_ramp': dict(addr=0x4EA8, func='master_volume_ramp', inputs=[], results=None, scramble=[],
                               cases=2),
    'player_result_post': dict(addr=0x4FDE, func='player_result_post', inputs=[('a6', player_rec)], results=None,
                               scramble=[PLAYERS, (0x780, 0x980)]),
    'midi_enqueue_event': dict(addr=0x505A, func='midi_enqueue_event',
                               inputs=[('d0', lambda r: r.choice([0x90 | r.randrange(16), r.randrange(256),
                                                                   0x90 | r.randrange(16)])),
                                       ('d1', byte), ('d2', byte), ('a6', REC)],
                               results=['d0', 'd2'], scramble=[REC_AREA, PUT, RING]),
    # the sequence interpreter: the stream records and song data of the default state are real; the "rand" variants
    # also scramble the data (random events) and the repeat counters
    'seq_step_play': dict(addr=0x51FE, func='seq_step',
                          inputs=[('d0', 0), ('d1', lambda r: r.randrange(8)), ('d2', 0), ('d4', 0), ('d5', 0),
                                  ('a0', 0)],
                          results=['d0', 'd1', 'd2', 'd3', 'd4'], scramble=[], cases=200),
    'seq_step_rand': dict(addr=0x51FE, func='seq_step',
                          inputs=[('d0', 0), ('d1', lambda r: r.randrange(8)), ('d2', 0), ('d4', 0), ('d5', 0),
                                  ('a0', 0)],
                          results=['d0', 'd1', 'd2', 'd3', 'd4'], scramble=SEQ_NEAR + SEQ_COUNTERS, cases=4000),
    'seq_step_wide': dict(addr=0x51FE, func='seq_step',
                          inputs=[('d0', 0), ('d1', lambda r: r.randrange(8)), ('d2', 0), ('d4', 0), ('d5', 0),
                                  ('a0', 0)],
                          results=['d0', 'd1', 'd2', 'd3', 'd4'], scramble=[SEQ_DATA] + SEQ_COUNTERS, cases=300),
    'seq_step_start': dict(addr=0x51FE, func='seq_step',
                           inputs=[('d0', 1), ('d1', lambda r: r.randrange(8)), ('d2', 0), ('d4', 0), ('d5', 0),
                                   ('a0', lambda r: r.choice(HEADERS))],
                           results=['d0', 'd1', 'd2', 'd3', 'd4'], scramble=SEQ_GAPS + SEQ_COUNTERS, cases=200),
    'seq_step_init': dict(addr=0x51FE, func='seq_step',
                          inputs=[('d0', 2), ('d1', lambda r: r.randrange(8)), ('d2', word32), ('d4', word32),
                                  ('d5', word32), ('a0', lambda r: r.choice(HEADERS))],
                          results=['d0', 'd1', 'd2', 'd3', 'd4'], scramble=[], cases=100),
    'seq_step_next': dict(addr=0x51FE, func='seq_step',
                          inputs=[('d0', 3), ('d1', lambda r: r.randrange(8)), ('d2', word32), ('d4', word32),
                                  ('d5', word32), ('a0', 0)],
                          results=['d0', 'd1', 'd2', 'd3', 'd4'], scramble=[], cases=100),
    # 0x5842: A2 = the long at 0x412 (the state's value 0x480); its +6 and +7 (zero in the state) pick the chip groups;
    # they are not scrambled: an odd value makes the original's word stores fault in the emulator
    'mixer_fade_step': dict(addr=0x5842, func='mixer_fade_step',
                            inputs=[('a6', REC), ('d2', small_or_byte), ('d3', small_or_byte), ('d4', small_or_byte),
                                    ('d5', small_or_byte), ('d6', small_or_byte), ('d7', small_or_byte)],
                            results=None, scramble=[REC_AREA], cases=1000),
}
