"""tools/drv68k/rtest.py tests for lv2_a.c (see rtest.py for the spec's fields).

Notes on what these tests do not reach (harness limits, not routine properties):
  - 0x33C4 (slot_voice_start): the current channel (the word at +0x180A, 0x180 in the default state) is the state's
    own: the harness can only scramble bytes, and an odd or out-of-range word would fault the original's reads, so
    the channel's byte/word fields (WORK + 0x18E..0x19B) are scrambled but the channel stays one;
  - 0x48D6 (player_tick): the song players of the state are all stopped but the first, so the tests also use
    scratch records: windows of the state's sound RAM (found at import) whose byte +1 (the stream number) is 0-7 and
    whose pointer +0x38 is 0, with every other field of the record scrambled. A record's divisor word (+6) is
    random: zero would trap the original's divide (1 case in 65,536). The "tempo outside the range" and "error
    result" paths depend on the stream's start-value table (the state's own) and are reached only as far as the
    state's streams go.
"""
import os

HERE = os.path.dirname(os.path.abspath(__file__))
WORK = 0x7000
PLAYERS = (0x9900, 0x9900 + 8 * 96)
CHANS = (WORK, WORK + 0x1000)                          # 128 channel records of 0x20
SLOTS = (WORK + 0x1000, WORK + 0x1800)
MONO = (WORK + 0x1831, WORK + 0x1832)
FADE = (WORK + 0x1832, WORK + 0x1833)
MIX = (WORK + 0x187E, WORK + 0x1890)
STREAMS = (WORK + 0x1890, WORK + 0x18A0)
PUT = (WORK + 0x1840, WORK + 0x1841)
NOTE_FLAGS = [(0x9C00 + 12 * k, 0x9C00 + 12 * k + 1) for k in range(32)]
R32 = lambda r: r.getrandbits(32)


def pl(n): return 0x9900 + 96 * n


def pparts(*parts):
    """scramble ranges inside each of the 8 player records: parts are (from, to) offsets in the record"""
    return [(pl(n) + a, pl(n) + b) for n in range(8) for a, b in parts]


def _stream_of(x):
    try:
        import tickbench
        root = os.path.dirname(os.path.dirname(HERE))
        return tickbench.sound_state(os.path.join(os.path.dirname(root), '..', 'Work', 'runs', 'scenes',
                                                  'sc4_end.state'))[0][x + 1]
    except Exception:
        return 0


def area_no(r): return r.choice([0, 0, 1, 2, 3, 4, 5, 8, r.randrange(256)])


def _windows(zero=(0x14, 0x15, 0x16, 0x18, 0x19, 0x1A, 0x1C, 0x1D, 0x1E)):
    """scratch song-player records inside the default state's sound RAM: {stream: [addr]} where the byte +1 is the
    stream, the pointer +0x38 is 0, and (for 'active') the flag byte has bit 7 set and bit 6 clear; plus the ones
    whose word +0x4A is 0x8000 (the stop request)"""
    by_stream, active, stop = {k: [] for k in range(8)}, [], []
    try:
        import tickbench
        root = os.path.dirname(os.path.dirname(HERE))
        state = os.path.join(os.path.dirname(root), '..', 'Work', 'runs', 'scenes', 'sc4_end.state')
        ram, _ = tickbench.sound_state(state)
        used = []

        def free(x):
            return all(abs(x - u) >= 0x60 for u in used)
        for x in range(0x10000, 0x77000, 2):
            k = ram[x + 1]
            if ram[x + 0x4A:x + 0x4C] == b'\x80\0':
                if ram[x] & 0xC0 == 0x80 and len(stop) < 4 and free(x):
                    stop.append(x); used.append(x)
                continue
            if ram[x + 0x38:x + 0x3C] != b'\0\0\0\0': continue
            if any(ram[x + o] for o in zero): continue
            if k < 8 and len(by_stream[k]) < 3 and free(x):
                by_stream[k].append(x); used.append(x)
                if ram[x] & 0xC0 == 0x80: active.append(x)
    except Exception:
        pass
    allw = [x for k in range(8) for x in by_stream[k]]
    return allw or [0x6300], active or [0x6300], stop or [0x6300]


ALL_WIN, ACTIVE_WIN, STOP_WIN = _windows()
WIDE_WIN = [x for x in _windows((0x14, 0x15, 0x18, 0x19, 0x1C, 0x1D))[0] if x not in ALL_WIN][:]
WIDE_WIN = [x for x in WIDE_WIN if _stream_of(x) != 0] or WIDE_WIN


def win_scramble(wins, flags=True, wide=False):
    """a window's fields but +1 (the stream), +0x38..0x3B (the counter's pointer) and +0x4A.. (the stop word); the
    step and the two counters (+0x14, +0x18, +0x1C) only in their low byte (low 16 bits when wide): their high bytes
    are zero in the window, since a large random step would run the event loop through the song many times"""
    out = []
    n = 2 if wide else 1
    for x in wins:
        if flags: out.append((x, x + 1))
        out += [(x + 2, x + 0x14), (x + 0x18 - n, x + 0x18), (x + 0x1C - n, x + 0x1C), (x + 0x20 - n, x + 0x38),
                (x + 0x3C, x + 0x4A)]
    return out


NOTES_ETC = NOTE_FLAGS + [PUT, (0x780, 0x790)]

# the state's tone records for the slot starts (cells at 0x8900..: pointers to 0xB242, 0xB21E)
TONE_RECS = (0xB21E, 0xB262)
BANK_TABLES = (0xB03A, 0xB200)
CHANNEL_FIELDS = [(WORK + 0x181, WORK + 0x182), (WORK + 0x18E, WORK + 0x18F), (WORK + 0x190, WORK + 0x192),
                  (WORK + 0x19A, WORK + 0x19C)]
CHAN_PLAYER_WORD = (0x9948, 0x994A)                    # the player record's word +0x48 the channel points at


def slot_k(r): return r.randrange(32)


VS_SCR = [TONE_RECS, SLOTS, MONO, (0x6250, 0x6252), (0x37A0, 0x37A4)] + CHANNEL_FIELDS + [CHAN_PLAYER_WORD]

TESTS = {
    # 0x1212: the host's byte of both signs; the slots' records (+4 pan/level bytes), the stored levels, the fade count
    # and the chip's registers random
    'output_mode_apply': dict(addr=0x1212, func='output_mode_apply',
                              inputs=[('d0', lambda r: r.choice([r.randrange(256), 0, 0x80, R32(r)]))],
                              results=None, cases=300, chip=True, scramble=[SLOTS, MIX, FADE]),
    'output_mode_apply_fading': dict(addr=0x1212, func='output_mode_apply',
                                     inputs=[('d0', lambda r: r.randrange(256))],
                                     results=None, cases=60, chip=True, scramble=[SLOTS, MIX]),

    # 0x1858: area number = the first parameter byte (random). As lv1_a's area_activate: the state's lists, then
    # random lists; the second run has the chip's registers random (slow: the fade waits)
    'cmd_area_select': dict(addr=0x1858, func='cmd_area_select', inputs=[('a0', 'buf')], results=None, cases=150,
                            scramble=[(0x500, 0x600), CHANS, SLOTS, (0x423, 0x424)]),
    'cmd_area_select_lists': dict(addr=0x1858, func='cmd_area_select', inputs=[('a0', 'buf')], results=None,
                                  cases=150, scramble=[(0xA000, 0xB000), (0x500, 0x600), CHANS, SLOTS,
                                                       (0x423, 0x424)]),
    'cmd_area_select_chip': dict(addr=0x1858, func='cmd_area_select', inputs=[('a0', 'buf')], results=None, cases=12,
                                chip=True, scramble=[(0x500, 0x600), (0xA000, 0xB000), CHANS, SLOTS]),

    # 0x1DF4: the player byte and tempo word are random bytes of the block; base tempo (+0x30) and result (+0x14) too
    'cmd_song_tempo': dict(addr=0x1DF4, func='cmd_song_tempo', inputs=[('a0', 'buf')], results=None, cases=400,
                           scramble=pparts((0x14, 0x18), (0x30, 0x34))),

    # 0x2010
    'cmd_12': dict(addr=0x2010, func='cmd_12', inputs=[('a0', 'buf')], results=None, cases=400, chip=True,
                   scramble=[(0x484, 0x485), (0x475A, 0x4852)]),

    # 0x202C
    'cmd_15': dict(addr=0x202C, func='cmd_15', inputs=[('a0', 'buf')], results=None, cases=400,
                   scramble=pparts((0x14, 0x18), (0x30, 0x34), (0x36, 0x38))),

    # 0x239C
    'cmd_stream_stop': dict(addr=0x239C, func='cmd_stream_stop', inputs=[('a0', 'buf')], results=None, cases=400,
                            chip=True, scramble=[STREAMS]),

    # 0x33C4: the slot k, its chip registers, the tone record (two of the state's), the bank's tables and the channel
    # fields random; the tone-bank tables of the state otherwise
    'slot_voice_start': dict(addr=0x33C4, func='slot_voice_start',
                             inputs=[('a3', lambda r: 0x8900 + 8 * r.randrange(3)),
                                     ('a4', lambda r: WORK + 0x1000 + 0x40 * slot_k(r)),
                                     ('a5', lambda r: 0x100000 + 0x20 * slot_k(r))],
                             results=None, cases=1500, chip=True, scramble=VS_SCR),
    'slot_voice_start_tables': dict(addr=0x33C4, func='slot_voice_start',
                                    inputs=[('a3', lambda r: 0x8900 + 8 * r.randrange(3)),
                                            ('a4', lambda r: WORK + 0x1000 + 0x40 * slot_k(r)),
                                            ('a5', lambda r: 0x100000 + 0x20 * slot_k(r))],
                                    results=None, cases=1500, chip=True, scramble=VS_SCR + [BANK_TABLES]),

    # 0x48D6: the first song player of the state (real stream, step random: the borrow and event paths), then the
    # scratch records
    'player_tick_real': dict(addr=0x48D6, func='player_tick',
                             inputs=[('a6', pl(0)), ('a5', 0x9C00)], results=None, cases=150,
                             scramble=[(pl(0) + 0x16, pl(0) + 0x18), (pl(0) + 0x20, pl(0) + 0x22),
                                       (pl(0) + 0x2A, pl(0) + 0x30), (pl(0) + 0x34, pl(0) + 0x35),
                                       (pl(0) + 0x36, pl(0) + 0x38)]
                             + NOTES_ETC),
    'player_tick': dict(addr=0x48D6, func='player_tick',
                        inputs=[('a6', lambda r: r.choice(ALL_WIN)), ('a5', 0x9C00)], results=None, cases=3000,
                        scramble=win_scramble(ALL_WIN) + NOTES_ETC),
    'player_tick_wide': dict(addr=0x48D6, func='player_tick',
                             inputs=[('a6', lambda r: r.choice(WIDE_WIN)), ('a5', 0x9C00)], results=None, cases=400,
                             scramble=win_scramble(WIDE_WIN, wide=True) + NOTES_ETC),
    'player_tick_stop': dict(addr=0x48D6, func='player_tick',
                             inputs=[('a6', lambda r: r.choice(STOP_WIN)), ('a5', 0x9C00)], results=None, cases=100,
                             scramble=win_scramble(STOP_WIN, flags=False) + NOTES_ETC),
}
