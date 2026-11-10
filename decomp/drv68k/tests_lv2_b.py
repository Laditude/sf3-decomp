"""tools/drv68k/rtest.py tests for lv2_b.c (see rtest.py for the spec's fields).

Notes per routine:
  - cmd_dispatch: every handler is in C now. The song commands 0x01-0x04 (lv4) are drawn since 10 Nov (their random
    blocks mostly name a slot above 7 or a bank the map doesn't hold; tests_lv4.py has the real ones). 0x06, 0x10 and
    0x11 (lv3) are still not drawn here (0x06 and 0x10 reset every player; their own tests are in tests_lv3.py), 0x08
    neither (below). Command 0x89's RAM-test sub-command (parameter 0) overwrites the C itself: the dispatcher tests
    give it blocks whose parameter byte is 2 or more.
  - cmd_hw_check: sub-command 1 (the 15-block RAM test) can't run (the interpreter's RAM ends at 0x80000); 0 runs
    with the C linked low (code_at 0xE000); 3-5 (the test tones) are slow: few cases.
"""
import os

HERE = os.path.dirname(os.path.abspath(__file__))
WORK = 0x7000
PLAYERS = (0x9900, 0x9900 + 8 * 96)
R32 = lambda r: r.getrandbits(32)
SLOTS_AREA = (WORK + 0x1000, WORK + 0x1800)
LOG = (0x800, 0x1000)
MONO = (0x8831, 0x8832)
MIX = (0x887E, 0x8890)
MAP_FLAGS = [(0x421, 0x423), (WORK + 0x1830, WORK + 0x1860)]


def _candidates():
    """addresses in the default state's sound RAM by the byte there (and the byte two on, for a command block's
    parameter): {'p': [(a) for a in the state where ram[a] is 0..7], ...}"""
    c = {'bank': [], 'big': [], 'hw_other': [], 'blk_hw': [], 'tone': [], 'zero': []}
    try:
        import tickbench
        root = os.path.dirname(os.path.dirname(HERE))
        state = os.path.join(os.path.dirname(root), '..', 'Work', 'runs', 'scenes', 'sc4_end.state')
        ram, _ = tickbench.sound_state(state)
        for a in range(0x1000, 0x70000, 2):
            if ram[a] in (3, 4, 5) and len(c['tone']) < 300 and a % 3 == 0: c['tone'].append(a)
            if ram[a] == 0 and len(c['zero']) < 300 and a % 3 == 0: c['zero'].append(a)
            if ram[a] <= 2 and len(c['bank']) < 300 and a % 3 == 0: c['bank'].append(a)
            if ram[a] >= 16 and len(c['big']) < 300 and a % 5 == 0: c['big'].append(a)
            if (ram[a] in (2, 6, 7) or ram[a] >= 8) and len(c['hw_other']) < 300 and a % 7 == 0: c['hw_other'].append(a)
            if (ram[a + 2] in (2, 6, 7) or ram[a + 2] >= 8) and len(c['blk_hw']) < 300 and a % 7 == 0:
                c['blk_hw'].append(a)
    except Exception:
        pass
    for k, d in (('bank', 0x7F010), ('big', 0x7F000), ('hw_other', 0x7F000), ('blk_hw', 0x7F000), ('tone', 0x7F010), ('zero', 0x7F010)):
        if not c[k]: c[k] = [d]
    return c


CAND = _candidates()


def bank_ptr(r): return r.choice(CAND['bank']) if r.randrange(4) else r.choice(CAND['big'])
def hw_ptr(r): return r.choice(CAND['hw_other'])
def tone_ptr(r): return r.choice(CAND['tone'])
def zero_ptr(r): return r.choice(CAND['zero'])
def blk_hw(r): return r.choice(CAND['blk_hw'])


# the codes whose handler is in C; the second list has the ones that read or write widely
SIMPLE_CODES = [0x00, 0x0C, 0x0D, 0x0F, 0x13, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F, 0x84,
                0x8D, 0x8E, 0x8F]
OTHER_CODES = [0x20, 0x45, 0x7F, 0x91, 0xA0, 0xFF]
HANDLER_CODES = [0x05, 0x09, 0x0A, 0x0B, 0x0E, 0x14, 0x80, 0x81, 0x82, 0x87, 0x88, 0x8A, 0x8B, 0x8C, 0x90]
# lv2_a's handlers (10 Nov): 07 tempo, 12, 15, 86 stream stop. 08 (area select) not drawn here: with a random
# block the original spins in the fade-out (0x4DEE) past the step limit; its own tests (tests_lv2_a.py) use real areas
HANDLER_CODES += [0x07, 0x12, 0x15, 0x86]
# lv4's song commands (10 Nov): start, stop, pause, resume
HANDLER_CODES += [0x01, 0x02, 0x03, 0x04]


def code_simple(r): return r.choice(SIMPLE_CODES + OTHER_CODES) | (R32(r) & 0xFFFFFF00 if r.randrange(2) else 0)
def code_handler(r): return r.choice(HANDLER_CODES) | (R32(r) & 0xFFFFFF00 if r.randrange(2) else 0)


# the log's own fields: the ring (0x800-0xFFF), its position and extra word, the host's copy of the position
DISPATCH_LOG = [LOG, (WORK + 0x1838, WORK + 0x183C), (0x41A, 0x41C)]

# the work-area bytes the handlers of 0x05, 0x09, 0x0E, 0x14, 0x80-0x8C read or write (their own tests have the
# fuller story): the players, the flags pairs, the MIDI queue, the mix levels, the streams, the channel records. The
# player records but their running state +2: 0x01-0x04 index the original's table of 32 jumps (0x4672) with it, and a
# random one jumps past it into the weeds (tests_lv4.py keeps it the state's too)
PLAYERS_BUT_STATE = [r for n in range(8) for r in ((0x9900 + 96 * n, 0x9902 + 96 * n), (0x9903 + 96 * n, 0x9960 + 96 * n))]
HANDLER_SCRAMBLE = PLAYERS_BUT_STATE + [(0x780, 0x790), (0x8840, 0x8841), (0x8A00, 0x8E00), MONO, MIX, (0x888E, 0x8890),
                    (0x8890, 0x88A0), (0x9802, 0x9803), (0x7F6, 0x7F8), (0x484, 0x485), (0x475A, 0x4852)]
# and for 0x01-0x04: the channel records, the result word 0x7F4, the flags the song lookup sets
HANDLER_SCRAMBLE += [(WORK, WORK + 0x1000), (0x7F4, 0x7F6), (0x421, 0x424)]


def _song_blocks():
    """command blocks (even addresses) in the default state whose parameter bytes read as a song command's: the slot
    0-7 and, for 'ok', a bank the area map holds with the song under its count (tests_lv4.py's blocks, two bytes back)"""
    c = {'ok': [], 'slot': []}
    try:
        import tickbench
        root = os.path.dirname(os.path.dirname(HERE))
        ram, _ = tickbench.sound_state(os.path.join(os.path.dirname(root), '..', 'Work', 'runs', 'scenes', 'sc4_end.state'))
        counts = {}
        for i in range(32):
            e = 0x500 + 8 * i
            if ram[e] & 0x80: break
            if (ram[e] & 0x70) == 0x10 and ram[e + 4] & 0x80:
                base = int.from_bytes(ram[e:e + 4], 'big') & 0xFFFFF
                counts[ram[e] & 15] = int.from_bytes(ram[base:base + 2], 'big')
        for a in range(0x1000, 0x70000, 2):
            p = a + 2
            if ram[p] <= 7 and ram[p + 1] in counts and ram[p + 2] < counts[ram[p + 1]] and len(c['ok']) < 300:
                c['ok'].append(a)
            if ram[p] <= 7 and len(c['slot']) < 300 and a % 22 == 0: c['slot'].append(a)
    except Exception:
        pass
    for k in c:
        if not c[k]: c[k] = [0x7F000]
    return c


SONG_BLOCKS = _song_blocks()
def song_blk(r): return r.choice(SONG_BLOCKS['ok'] if r.randrange(2) else SONG_BLOCKS['slot'])
def code_song(r): return r.choice([0x01, 0x02, 0x03, 0x04]) | (R32(r) & 0xFFFFFF00 if r.randrange(2) else 0)


def mixer_values(ram):
    """the mixer fade record's three current values (0x4A8, 0x4AA, 0x4AC: +0x28 of the host's mixer block 0x480) as
    the driver keeps them, 0-0x7F (each fade step masks them; the image starts them at 0). Past 0x87 the original's
    level tables (0x5EFE...) read its own code, which the C works out as triangles instead (lv0_b.c fade_triangle)"""
    for a in (0x4A8, 0x4AA, 0x4AC): ram[a] &= 0x7F

TESTS = {
    # 0x14CE: the slot records of the state (the tone pointers +8 of slots 3-31 are the state's; slots 0-2 have none or
    # are off); +0 (bits 5 and 6), +2 (the word's index), +0x34 (bit 7) random, and the modulation and envelope fields
    # +0x0C..+0x2F; +0x30 (the envelope table pointer) stays the state's and its table is random
    'slots_pitch_tick': dict(addr=0x14CE, func='slots_pitch_tick', inputs=[], results=None, cases=300, chip=True,
                             scramble=[(WORK + 0x1000 + 0x40 * k + o, WORK + 0x1000 + 0x40 * k + o + n)
                                       for k in range(32) for o, n in ((0, 1), (2, 1), (0x34, 1), (0x0C, 0x24),
                                                                       (0x38, 2))]
                             + [(0x4E6C0, 0x4E7A4), (WORK + 8, WORK + 0x1000), (0xB000, 0xB400)]),
    # the same without the last-pitch word (+0x38) scrambled: it stays 0 and the "pitch unchanged" path is reached
    'slots_pitch_tick_same': dict(addr=0x14CE, func='slots_pitch_tick', inputs=[], results=None, cases=300, chip=True,
                                  scramble=[(WORK + 0x1000 + 0x40 * k + o, WORK + 0x1000 + 0x40 * k + o + n)
                                            for k in range(32) for o, n in ((0, 1), (2, 1), (0x34, 1), (0x0C, 0x24))]
                                  + [(0x4E6C0, 0x4E7A4), (WORK + 8, WORK + 0x1000)]),

    # 0x1A30: codes with no handler in C (or none at all): the log and the exit
    'cmd_dispatch': dict(addr=0x1A30, func='cmd_dispatch', inputs=[('a0', 'buf'), ('d0', code_simple)], results=None,
                         cases=300, scramble=DISPATCH_LOG, chip=True),
    # codes whose handlers are in C
    'cmd_dispatch_handlers': dict(addr=0x1A30, func='cmd_dispatch', inputs=[('a0', 'buf'), ('d0', code_handler)],
                                  results=None, cases=400, scramble=DISPATCH_LOG + HANDLER_SCRAMBLE, chip=True),
    # the song commands 0x01-0x04 with blocks that name a slot 0-7 (a random block names one 3% of the time; the
    # state runs player 0, so stop, pause and resume have something to do)
    'cmd_dispatch_song': dict(addr=0x1A30, func='cmd_dispatch', inputs=[('a0', song_blk), ('d0', code_song)],
                              results=None, cases=300, scramble=DISPATCH_LOG + HANDLER_SCRAMBLE, chip=True),
    # command 89: a block whose parameter byte (+2) is a sub-command that does nothing or isn't run (2 would run the
    # MIDI loop-back: allowed)
    'cmd_dispatch_hw': dict(addr=0x1A30, func='cmd_dispatch', inputs=[('a0', blk_hw), ('d0', lambda r: 0x89 | (R32(r) & 0xFFFFFF00))],
                            results=None, cases=100, scramble=DISPATCH_LOG + [(0x418, 0x41A)], chip=True),

    # 0x1FD4: the players' bytes +0..+3, the notes (a record belongs to a player when its +8 holds the player's
    # address: the state's notes stay the state's, the flags/channel/key/velocity bytes random), the MIDI queue
    'players_reset_all': dict(addr=0x1FD4, func='players_reset_all', inputs=[], results='a6', cases=300,
                              scramble=[PLAYERS, (0x780, 0x790), (0x8840, 0x8841), (0x8A00, 0x8E00)]
                              + [(0x9C00 + 12 * k + o, 0x9C00 + 12 * k + o + n) for k in range(32)
                                 for o, n in ((0, 4),)]),
    # the same with the note records' owners set to the players: +8 = one of the 8 player addresses is made by the
    # random scramble of the four bytes of +8 never (a state's own notes cover it), so the states' own
    'players_reset_all_state': dict(addr=0x1FD4, func='players_reset_all', inputs=[], results='a6', cases=20,
                                    scramble=[(0x8840, 0x8841), (0x8A00, 0x8E00)]),

    'cmd_14': dict(addr=0x2020, func='cmd_14', inputs=[('a0', 'buf')], results=None, scramble=[PLAYERS], cases=200),

    'cmd_effect_bank': dict(addr=0x20D2, func='cmd_effect_bank', inputs=[('a0', bank_ptr)], results=None, cases=300,
                            scramble=[(0x514, 0x515), (0x4E060, 0x4E063)] + MAP_FLAGS),

    # 0x2400: the sub-commands that finish quickly (2: MIDI loop-back, 6, 7 and 8 and up: nothing); the byte comes
    # from where the state's RAM has one
    'cmd_hw_check': dict(addr=0x2400, func='cmd_hw_check', inputs=[('a0', hw_ptr)], results=None, cases=200,
                         scramble=[(0x418, 0x41A)], chip=True),
    # the tones (3, 4, 5: ~140,000 loop passes each) and the 7-block RAM test (0: the C linked low)
    'cmd_hw_check_tone': dict(addr=0x2400, func='cmd_hw_check', inputs=[('a0', tone_ptr)], results=None, cases=3,
                              scramble=[(0x254C, 0x2564)], chip=True),
    'cmd_hw_check_ram': dict(addr=0x2400, func='cmd_hw_check', inputs=[('a0', zero_ptr)], results=None, cases=2,
                             scramble=[(0x418, 0x41A)], chip=True, code_at=0xE000),

    # 0x46FE: the request block's flag byte (+4: bits 6-7), the request bytes and the record at +0x28 random
    'mixer_request_set': dict(addr=0x46FE, func='mixer_request_set',
                              inputs=[('d0', R32), ('d1', R32), ('d2', R32)], results='z', cases=400,
                              scramble=[(0x484, 0x485), (0x488, 0x48F), (0x4A8, 0x4D8)], fix=mixer_values),

    # 0x4ED2: D0 chooses the word the slots' +6 must equal: 0 matches the state's slots; the slots' +6 high byte
    # random matches an even D0 in 1 case of 256 per slot; bits 0, 1, 3, 6 and 7 of bytes +0, +5, +0x34 random
    'slots_level_ramp_start': dict(addr=0x4ED2, func='slots_level_ramp_start',
                                   inputs=[('d0', lambda r: r.choice([0, 0, 0, r.randrange(128), R32(r)]))],
                                   results=None, cases=500, chip=True,
                                   scramble=[(WORK + 3 + 0x20 * k, WORK + 4 + 0x20 * k) for k in range(16)]
                                   + [(WORK + 0x1000 + 0x40 * k + o, WORK + 0x1000 + 0x40 * k + o + 1)
                                      for k in range(32) for o in (0, 5, 0x34)]
                                   + [(WORK + 0x1000 + 0x40 * k + 0x20, WORK + 0x1000 + 0x40 * k + 0x30)
                                      for k in range(32)] + [(0x4E6C0, 0x4E7A4)]),
    'slots_level_ramp_start_match': dict(addr=0x4ED2, func='slots_level_ramp_start',
                                         inputs=[('d0', lambda r: r.randrange(128))],
                                         results=None, cases=800, chip=True,
                                         scramble=[(WORK + 3 + 0x20 * k, WORK + 4 + 0x20 * k) for k in range(16)]
                                         + [(WORK + 0x1000 + 0x40 * k + o, WORK + 0x1000 + 0x40 * k + o + 1)
                                            for k in range(32) for o in (0, 5, 6)]
                                         + [(WORK + 0x1000 + 0x40 * k + 0x20, WORK + 0x1000 + 0x40 * k + 0x30)
                                            for k in range(32)] + [(0x4E6C0, 0x4E7A4)]),
}
