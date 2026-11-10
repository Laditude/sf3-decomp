"""tools/drv68k/rtest.py tests for lv1_a.c (see rtest.py for the spec's fields).

Several routines read structures a game state holds in a few places only (area map, song players, note table); the
tests use the default state's own structures and scramble just the fields that choose the paths. What the random
bytes cannot reach is listed per routine:
  - player_fade_tick: the counter reaches 0 in about 1 case of 32, but "the new level equals the target" needs three
    random bytes to agree (about 1 case in 100,000): that branch (and the 0x8000 "no fade" step) is not reached;
  - hw_check_midi: the sound chip is plain memory in the harness, 0x405 never answers what was sent to 0x407, so the
    "both bytes came back" result (0x8000) is not reached.
"""
import os

HERE = os.path.dirname(os.path.abspath(__file__))
WORK = 0x7000
PLAYERS = (0x9900, 0x9900 + 8 * 96)
CHANS = (WORK, WORK + 0x1000)                          # 128 channel records of 0x20
SLOTS = (WORK + 0x1000, WORK + 0x1800)
FLAGS = (0x780, 0x790)                                 # the player flag pairs
PUT = (WORK + 0x1840, WORK + 0x1841)
RING = (WORK + 0x1A00, WORK + 0x1E00)
REC = 0x6300                                           # a scratch record: the state's sound RAM is zero there (0x6280-0x6C00)
R32 = lambda r: r.getrandbits(32)


def pl(n): return 0x9900 + 96 * n


def pparts(*parts):
    """scramble ranges inside each of the 8 player records: parts are (from, to) offsets in the record"""
    return [(pl(n) + a, pl(n) + b) for n in range(8) for a, b in parts]


def chan_words():
    return [(WORK + 0x20 * i + 0x1B, WORK + 0x20 * i + 0x1C) for i in range(128)]


def _state_candidates():
    """addresses in the default state's sound RAM where a command-05 parameter block could sit: (rate zero, target
    nonzero) and (any): the player byte 0-7, then target, then rate"""
    zero, other = [], []
    try:
        import tickbench
        root = os.path.dirname(os.path.dirname(HERE))
        state = os.path.join(os.path.dirname(root), '..', 'Work', 'runs', 'scenes', 'sc4_end.state')
        ram, _ = tickbench.sound_state(state)
        for a in range(0x1000, 0x70000):
            if ram[a] <= 7:
                if ram[a + 2] == 0 and ram[a + 1] != 0:
                    if len(zero) < 400: zero.append(a)
                elif ram[a + 2] != 0:
                    if len(other) < 400 and a % 7 == 0: other.append(a)
    except Exception:
        pass
    return zero or [0x7F010], other or [0x7F000]


ZERO_RATE, WITH_RATE = _state_candidates()


def pick_block(r):
    return r.choice(ZERO_RATE) if r.randrange(2) else r.choice(WITH_RATE)


def bank(r): return r.choice([0, 0, 0, 0, 0, 1, 2, r.randrange(256)])


def area_no(r): return r.choice([0, 0, 1, 2, 3, 4, 5, 8, r.randrange(256)])


MAP_FLAGS = [(0x421, 0x423), (WORK + 0x1830, WORK + 0x1860)]


def mixer_values(ram):
    """the mixer fade record's three current values (0x4A8, 0x4AA, 0x4AC: +0x28 of the host's mixer block 0x480) as
    the driver keeps them, 0-0x7F (each fade step masks them; the image starts them at 0). Past 0x87 the original's
    level tables (0x5EFE...) read its own code, which the C works out as triangles instead (lv0_b.c fade_triangle)"""
    for a in (0x4A8, 0x4AA, 0x4AC): ram[a] &= 0x7F

TESTS = {
    # 0x119C: the players' step (low byte), counter, target, reload and level are random bytes (their high bytes stay
    # the state's 0), the flags too; 0x4C stays 0. The channel words feed 0x1D76
    'player_fade_tick': dict(addr=0x119C, func='player_fade_tick', inputs=[], results=None, cases=4000, chip=True,
                             scramble=pparts((0x41, 0x42), (0x43, 0x44), (0x45, 0x46), (0x47, 0x48), (0x49, 0x4A))
                             + [FLAGS] + chan_words()),
    # the same with the counter in 1 .. 3 more often: a counter byte of 1 is what a tick needs
    'player_fade_tick_wide': dict(addr=0x119C, func='player_fade_tick', inputs=[], results=None, cases=1500,
                                  chip=True, scramble=pparts((0x40, 0x4C)) + [FLAGS] + chan_words()),

    # 0x15E6: the record is the scratch one at REC (zero in the state); its pointer (+0x30) is the state's 0 in the top word and random
    # below, so the data read is code and tables (or, with only the low byte random, the vectors: many zero pairs).
    # The mode byte (+0x2E) is random: all 8 modes. The delay word's low byte (+0x2D) is random: a borrow (below 4)
    # in 1 case of 64
    'slot_pitch_env': dict(addr=0x15E6, func='slot_pitch_env', inputs=[('a4', REC), ('d5', R32)], results='d5',
                           cases=3000, scramble=[(REC + 0x20, REC + 0x30), (REC + 0x2D, REC + 0x2F),
                                                 (REC + 0x32, REC + 0x34)]),
    'slot_pitch_env_low': dict(addr=0x15E6, func='slot_pitch_env', inputs=[('a4', REC), ('d5', R32)], results='d5',
                               cases=3000, scramble=[(REC + 0x20, REC + 0x30), (REC + 0x2D, REC + 0x2F),
                                                     (REC + 0x33, REC + 0x34)]),

    # 0x186A: the state's area lists at 0xA000 (area 0 is the state's own list; a later area runs on through zeros
    # to 0xB000 and fails), then random lists (a list ends at a byte with bit 7: area numbers up to about 8 are found)
    'area_activate': dict(addr=0x186A, func='area_activate', inputs=[('d0', area_no)], results=None, cases=150,
                          scramble=[(0x500, 0x600), CHANS, SLOTS, (0x423, 0x424)]),
    'area_activate_lists': dict(addr=0x186A, func='area_activate', inputs=[('d0', area_no)], results=None, cases=150,
                                scramble=[(0xA000, 0xB000), (0x500, 0x600), CHANS, SLOTS, (0x423, 0x424)]),
    # the chip's registers random: its clearing and the fade (slow: the wait ramps the words at 0xEC0)
    'area_activate_chip': dict(addr=0x186A, func='area_activate', inputs=[('d0', lambda r: r.choice([0, 0, 3]))],
                               results=None, cases=12, chip=True, scramble=[(0x500, 0x600), (0xA000, 0xB000), CHANS,
                                                                            SLOTS]),

    'cmd_8e': dict(addr=0x1AFE, func='cmd_8e', inputs=[('d0', lambda r: r.choice([0, 0x10000, 0x100, 0x8000, 1,
                                                                                 r.randrange(1 << 32)]))],
                   results='z', scramble=[], cases=100),
    'cmd_0d': dict(addr=0x1B3A, func='cmd_0d', inputs=[('d0', lambda r: r.choice([0, 0x10000, 0x100, 0x8000, 1,
                                                                                 r.randrange(1 << 32)]))],
                   results='z', scramble=[], cases=100),
    'cmd_17': dict(addr=0x1B62, func='cmd_17', inputs=[('d0', lambda r: r.choice([0, 0x10000, 0x100, 0x8000, 1,
                                                                                 r.randrange(1 << 32)]))],
                   results='z', scramble=[], cases=100),
    'cmd_1a': dict(addr=0x1B6E, func='cmd_1a', inputs=[('d0', lambda r: r.choice([0, 0x10000, 0x100, 0x8000, 1,
                                                                                 r.randrange(1 << 32)]))],
                   results='z', scramble=[], cases=100),
    'cmd_1d': dict(addr=0x1B7A, func='cmd_1d', inputs=[('d0', lambda r: r.choice([0, 0x10000, 0x100, 0x8000, 1,
                                                                                 r.randrange(1 << 32)]))],
                   results='z', scramble=[], cases=100),
    'hw_check_7': dict(addr=0x2436, func='hw_check_7', inputs=[('d0', lambda r: r.choice([0, 0x10000, 0x100, 0x8000, 1,
                                                                                         r.randrange(1 << 32)]))],
                       results='z', scramble=[], cases=100),

    # 0x1CF8: parameter blocks from where the state's RAM has a byte 0-7 (and a zero third byte for the no-rate
    # path), the players' fields and channel words random
    'cmd_song_volume': dict(addr=0x1CF8, func='cmd_song_volume', inputs=[('a0', pick_block)], results=None,
                            cases=1500, chip=True, scramble=[PLAYERS, FLAGS] + chan_words()),

    'cmd_13': dict(addr=0x201A, func='cmd_13', inputs=[], results=None, scramble=[(0x480, 0x4E0)], cases=50),

    # 0x24A8: the chip's registers random (the wait for bit 3 of 0x421 and the echo compare see them)
    'hw_check_midi': dict(addr=0x24A8, func='hw_check_midi', inputs=[], results=None, scramble=[(0x418, 0x41A)],
                          cases=100, chip=True),

    # 0x2EAC: the state's area map: entry 0x20 (bank 0, loaded: its header is at 0x4E040) and entry 0x30 (the type
    # the second search wants). Banks 1 and 2 aren't in the map; 16 and up are refused at once
    'effect_bank_prepare': dict(addr=0x2EAC, func='effect_bank_prepare', inputs=[('d3', bank)], results=None, cases=300,
                             scramble=[(0x514, 0x515), (0x4E060, 0x4E063)] + MAP_FLAGS),
    # bit 4: the type-0x30 entry's address word has low bits (+3 random)
    'effect_bank_load_align': dict(addr=0x2EAC, func='effect_bank_prepare', inputs=[('d3', lambda r: 0)], results=None,
                                   cases=300, scramble=[(0x50B, 0x50C), (0x514, 0x515), (0x4E060, 0x4E063)] + MAP_FLAGS),
    # the type-0x30 entry's id byte random: found or the list ends
    'effect_bank_load_type': dict(addr=0x2EAC, func='effect_bank_prepare', inputs=[('d3', lambda r: 0)], results=None,
                                  cases=300, scramble=[(0x508, 0x509), (0x4E060, 0x4E063)] + MAP_FLAGS),
    # the bank's own id byte random
    'effect_bank_load_id': dict(addr=0x2EAC, func='effect_bank_prepare', inputs=[('d3', lambda r: r.randrange(16))],
                                results=None, cases=300, scramble=[(0x510, 0x511), (0x514, 0x515)] + MAP_FLAGS),
    # the size's top byte random (the 0x20041 limit)
    'effect_bank_load_size': dict(addr=0x2EAC, func='effect_bank_prepare', inputs=[('d3', lambda r: 0)], results=None,
                                  cases=300, scramble=[(0x50D, 0x50E), (0x514, 0x515), (0x4E060, 0x4E063)] + MAP_FLAGS),

    'chip_init': dict(addr=0x39FA, func='chip_init', inputs=[], results=None, scramble=[(0x7F6, 0x7F8)], cases=20,
                      chip=True),

    # 0x4D72: the base tempo (+0x30) and the result (+0x14) of every player random; a tempo word of both signs
    'player_tempo_apply': dict(addr=0x4D72, func='player_tempo_apply',
                             inputs=[('d0', lambda r: r.randrange(16)),
                                     ('d2', lambda r: r.choice([0, 0x7FFF, 0x8000, 0x8001, 0xFFFF, 0x1000, 0xF000,
                                                                r.randrange(0x10000), r.randrange(0x10000)]))],
                             results=None, cases=600, scramble=pparts((0x14, 0x18), (0x30, 0x34))),

    # 0x4F6E: the state's note table (all owned by player 0): flag, channel, key and velocity bytes random; the
    # record is mostly player 0's, else one that owns nothing
    'player_notes_release': dict(addr=0x4F6E, func='player_notes_release',
                                 inputs=[('a6', lambda r: pl(0) if r.randrange(4) else pl(r.randrange(8))),
                                         ('d7', lambda r: r.choice([0, 1, 0x80, r.randrange(256)])), ('a5', 0x9C00)],
                                 results=None, cases=300,
                                 scramble=[(0x9C00 + 12 * k, 0x9C00 + 12 * k + 4) for k in range(32)]
                                 + [PUT, RING, PLAYERS]),

    # 0x5696: the host block (0x480, A2 = the state's 0x480; its +6 and +7 stay: they pick chip groups and an odd
    # value would fault the original's word stores): the request bytes and the record at +0x28 random
    'mixer_block_update': dict(addr=0x5696, func='mixer_block_update', inputs=[], results=None, cases=400,
                               scramble=[(0x488, 0x48F), (0x4A8, 0x4D8)], fix=mixer_values),
}
