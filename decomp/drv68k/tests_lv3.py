"""tools/drv68k/rtest.py tests for lv3.c (see rtest.py for the spec's fields).

Notes on what these tests do not reach (harness limits, not routine properties):
  - the MIDI message player (0x29C2) copies each message to the MIDI log (0x2A3A) only when the driver's start-up left the
    call in (the host's option byte 0x4E1 bit 6): the default state has it nopped, so the log path isn't run here
    (0x2A3A has its own test in tests_lv0_b.py);
  - the player command dispatcher (0x4644): the state's players are in state 0 (stopped) or 1 (running) only, so the
    handlers of the other states (pause 3 and 7, resume) are reached by passing a command number that lands on them
    (D7 = 0-30: the original adds the player's state byte to it), not by the state byte being 3, 5 or 7;
  - cmd_06 and cmd_10 write over the stack page (0x9E00-0x9FFF) when they run 0x1F54 with A6 = 0x9C00 / reset 128 channel
    records from 0x9C00: the calls use the stack at 0x7EF00;
  - the parameter bytes of cmd_10 are taken from places in the state's sound RAM where the five bytes are all 0 or 1
    (random bytes would almost never be 1); 7 of the 32 patterns of five don't occur in the state.
"""
import os

HERE = os.path.dirname(os.path.abspath(__file__))
WORK = 0x7000
PLAYERS = (0x9900, 0x9900 + 8 * 96)
R32 = lambda r: r.getrandbits(32)
SLOTS_BASE = WORK + 0x1000
QUEUE = 0x8A00
SP_LOW = 0x7EF00

NOTES_FLAGS = [(0x9C00 + 12 * k, 0x9C00 + 12 * k + 4) for k in range(32)]
PLAYER_FLAGS = (0x780, 0x790)
MONO = (WORK + 0x1831, WORK + 0x1832)
FADE = (WORK + 0x1832, WORK + 0x1833)
MIX = (WORK + 0x187E, WORK + 0x188E)
STREAMS = (WORK + 0x1890, WORK + 0x18A0)
CODE_CELLS = [(0x37A0, 0x37A4), (0x6250, 0x6252), (0x3082, 0x3085)]


def _state_ram():
    try:
        import tickbench
        root = os.path.dirname(os.path.dirname(HERE))
        return tickbench.sound_state(os.path.join(os.path.dirname(root), '..', 'Work', 'runs', 'scenes',
                                                  'sc4_end.state'))[0]
    except Exception:
        return None


def _patterns(ram):
    """addresses of the state's sound RAM where five bytes in a row are all 0 or 1, by the pattern"""
    pat = {}
    if ram is None: return [[0x7F000]]
    for a in range(0x100, 0x7E000):
        s = ram[a:a + 5]
        if all(b <= 1 for b in s):
            k = tuple(s)
            if len(pat.setdefault(k, [])) < 60: pat[k].append(a)
    return list(pat.values())


_RAM = _state_ram()
_PAT = _patterns(_RAM)
HDR0 = int.from_bytes(_RAM[0x9910:0x9914], 'big') if _RAM else 0x7F000       # the first player's song header


def _headers():
    """places in the state's sound RAM that look like a song header (tempo word 0x18-0x3C0, a start-value pair whose
    tempo is in range) whose first event byte is an end marker or an unknown control byte (the start's error results
    0x82 and 0xFF), and a few whose first event is an ordinary one"""
    if _RAM is None: return [0x7F000]
    w = lambda a: int.from_bytes(_RAM[a:a + 2], 'big')
    l = lambda a: int.from_bytes(_RAM[a:a + 4], 'big')
    odd, plain = [], []
    for a in range(0x1000, 0x7D000, 2):
        if not (0x18 <= w(a) < 0x3C1): continue
        if not (0x30D40 <= l(a + 12) < 0x16E361): continue
        off = w(a + 4)
        base = a + (off - 0x10000 if off >= 0x8000 else off)
        if not (0 <= base < 0x7F000) or 0x9D00 <= base < 0xA000: continue     # not the stack page (its contents differ by run)
        b = _RAM[base]
        if b in (0x83, 0x84, 0x85, 0x86, 0x87) or 0x90 <= b <= 0x9F or b >= 0xF0: odd.append(a)
        elif b < 0x80 and len(plain) < 60: plain.append(a)
    return odd + plain


HEADERS = _headers()


def _tempo_edges():
    """places whose word is just inside or outside the allowed tempo range 0x18-0x3C0"""
    if _RAM is None: return [0x7F000]
    out = {v: [] for v in (0x17, 0x18, 0x3C0, 0x3C1)}
    for a in range(0x1000, 0x7D000, 2):
        v = int.from_bytes(_RAM[a:a + 2], 'big')
        if v in out and len(out[v]) < 6: out[v].append(a)
    return [a for v in out.values() for a in v]


TEMPO_EDGES = _tempo_edges()


def params10(r):
    """a pointer to five bytes of 0 and 1"""
    return r.choice(r.choice(_PAT))


def slot_fields(*parts):
    """scramble ranges inside each of the 32 slot records: parts are (from, to) offsets in the record"""
    return [(SLOTS_BASE + 0x40 * k + a, SLOTS_BASE + 0x40 * k + b) for k in range(32) for a, b in parts]


def chan_fields(*parts):
    """the same inside each of the 128 channel records (0x20 bytes from WORK)"""
    return [(WORK + 0x20 * k + a, WORK + 0x20 * k + b) for k in range(128) for a, b in parts]


def queue_bytes(*offs):
    """the given byte positions of each of the 256 queue entries"""
    return [(QUEUE + 4 * k + o, QUEUE + 4 * k + o + 1) for k in range(256) for o in offs]


# a slot's flag bits and times (the word +0x3A: its low byte +0x3B random makes "free" 1 in 256, "releasing" 1 in 16 ...)
SLOT_STATE = slot_fields((0, 1), (5, 6), (0x34, 0x35), (0x3B, 0x3C), (0x3E, 0x40))
SLOT_STATE2 = slot_fields((0, 1), (5, 6), (0x3B, 0x3C), (0x3E, 0x40))      # not the state byte +0x34 (0: sounding, 0x80: not)
CHAN_STATE = chan_fields((1, 2), (3, 4), (0x12, 0x16), (0x1A, 0x1C))
PLAYER_BIAS = [(0x9900 + 96 * n + 0x48, 0x9900 + 96 * n + 0x4A) for n in range(8)]
MIDI_COMMON = CODE_CELLS + [MONO, MIX] + PLAYER_BIAS
VOICES = [(WORK + 0x1830, WORK + 0x1831)]


def _tone_records():
    """the first byte of each tone record of the two banks the state's channels use (0xB000 and 0x4E580): found from
    the banks' word tables, so that the bend range (its low nibble) and the error bits (4-6) can be scrambled"""
    if _RAM is None: return []
    def w(a): return int.from_bytes(_RAM[a:a + 2], 'big')
    out = []
    for b in (0xB000, 0x4E580):
        for t in range((w(b) - 8) // 2):
            off = w(b + 8 + 2 * t)
            off = off - 0x10000 if off >= 0x8000 else off
            out.append((b + off, b + off + 1))
    return out


TONE_BYTE0 = _tone_records()
MIXER_HOST = [(0x484, 0x485), (0x488, 0x48F), (0x4A8, 0x4D8)]


def _layer_bytes():
    """in each tone record of the two banks, the layers (0x20 bytes from +4, byte +2 + 1 of them): the +0x10 word and the
    +0x19 flag byte. (Not the position bytes +0x1B/+0x1C: 0x3266 looks for the layer number they hold with no end to the
    search, so a random one runs on into the stack page, whose contents differ between the two runs.)"""
    if _RAM is None: return []
    out = []
    for (a, _) in _tone_records():
        for k in range((_RAM[a + 2] & 0x7F) + 1):
            L = a + 4 + 0x20 * k
            out += [(L + 0x10, L + 0x12), (L + 0x19, L + 0x1A)]
    return out


LAYER_BYTES = _layer_bytes()


def d0_index(r): return r.randrange(256)



def mixer_values(ram):
    """the mixer fade record's three current values (0x4A8, 0x4AA, 0x4AC: +0x28 of the host's mixer block 0x480) as
    the driver keeps them, 0-0x7F (each fade step masks them; the image starts them at 0). Past 0x87 the original's
    level tables (0x5EFE...) read its own code, which the C works out as triangles instead (lv0_b.c fade_triangle)"""
    for a in (0x4A8, 0x4AA, 0x4AC): ram[a] &= 0x7F

TESTS = {
    # 0x1DE4: the players' flags, the notes' flags (the state's notes stay: a record belongs to a player by its +8), the
    # MIDI queue; the area it clears from 0x9C00 and the stack page random so that the clearing is seen
    'cmd_06': dict(addr=0x1DE4, func='cmd_06', inputs=[('a0', 'buf')], results=None, cases=100, chip=True, sp=SP_LOW,
                   scramble=[PLAYERS, PLAYER_FLAGS, (0x8840, 0x8841), (QUEUE, QUEUE + 0x400), (0x9D80, 0xB500),
                             (WORK, WORK + 0x1000)]),

    # 0x1ECC: the five parameter bytes 0 or 1 (patterns of the state); the players, the stream table, the levels, the
    # fade count and the chip's registers random (the fade count: random bytes are almost never 0, so a second test
    # runs with it as the state has it)
    'cmd_10': dict(addr=0x1ECC, func='cmd_10', inputs=[('a0', params10)], results=None, cases=500, chip=True,
                   sp=SP_LOW, scramble=[PLAYERS, PLAYER_FLAGS, (0x8840, 0x8841), (QUEUE, QUEUE + 0x400), STREAMS, MIX,
                                        MONO, (0x9D80, 0xB500), (WORK, WORK + 0x1000)]),
    'cmd_10_fade': dict(addr=0x1ECC, func='cmd_10', inputs=[('a0', params10)], results=None, cases=150, chip=True,
                        sp=SP_LOW, scramble=[PLAYERS, STREAMS, MIX, MONO, FADE, (0x9D80, 0xB500), (WORK, WORK + 0x1000)]),

    # 0x2004: the three bytes random; the host's mixer block flag and the block random
    'cmd_11': dict(addr=0x2004, func='cmd_11', inputs=[('a0', 'buf')], results=None, cases=400,
                   scramble=[(0x484, 0x485), (0x488, 0x48F), (0x4A8, 0x4D8)], fix=mixer_values),

    # 0x29C2: D0 an index into the queue. The queue as the state has it (real messages: notes, volumes, bank selects of
    # the players 0, 3 and 4), then with the slots' and channels' flag bytes random, with the status nibble random, with
    # the controller number and value random, and everything but the player/channel random
    'midi_message_play_real': dict(addr=0x29C2, func='midi_message_play', inputs=[('d0', d0_index)], results=None,
                                   cases=1500, chip=True, scramble=CODE_CELLS),
    'midi_message_play_slots': dict(addr=0x29C2, func='midi_message_play', inputs=[('d0', d0_index)], results=None,
                                    cases=2500, chip=True, scramble=MIDI_COMMON + SLOT_STATE + CHAN_STATE + VOICES),
    # the slots' flag word +0x3A in both bytes (the note off clears the high byte too)
    'midi_message_play_slots_hi': dict(addr=0x29C2, func='midi_message_play', inputs=[('d0', d0_index)], results=None,
                                       cases=2500, chip=True,
                                       scramble=MIDI_COMMON + SLOT_STATE + CHAN_STATE + slot_fields((0x3A, 0x3B))),
    # the tone layers' flag byte +0x19 (bit 7: needs a free slot) and word +0x10 random
    'midi_message_play_layers': dict(addr=0x29C2, func='midi_message_play', inputs=[('d0', d0_index)], results=None,
                                     cases=3000, chip=True,
                                     scramble=MIDI_COMMON + SLOT_STATE + CHAN_STATE + LAYER_BYTES),
    'midi_message_play_types': dict(addr=0x29C2, func='midi_message_play', inputs=[('d0', d0_index)], results=None,
                                    cases=3000, chip=True,
                                    scramble=MIDI_COMMON + SLOT_STATE + CHAN_STATE + queue_bytes(0)),
    'midi_message_play_ctl': dict(addr=0x29C2, func='midi_message_play', inputs=[('d0', d0_index)], results=None,
                                  cases=6000, chip=True,
                                  scramble=MIDI_COMMON + MIXER_HOST + SLOT_STATE + CHAN_STATE + queue_bytes(0, 2, 3),
                                  fix=mixer_values),
    # many more cases of the controller test: the hold pedal's release and the modulation need a controller number of
    # 1 in 128 and a slot of the message's channel
    'midi_message_play_ctl_wide': dict(addr=0x29C2, func='midi_message_play', inputs=[('d0', d0_index)], results=None,
                                       cases=16000, chip=True,
                                       scramble=MIDI_COMMON + MIXER_HOST + SLOT_STATE2 + CHAN_STATE + queue_bytes(0, 2, 3),
                                       fix=mixer_values),
    # the tone records' first bytes random: the pitch bend's range (low nibble) and the note's error bits (4-6)
    'midi_message_play_bend': dict(addr=0x29C2, func='midi_message_play', inputs=[('d0', d0_index)], results=None,
                                   cases=3000, chip=True,
                                   scramble=MIDI_COMMON + SLOT_STATE + CHAN_STATE + queue_bytes(0, 2, 3) + TONE_BYTE0),
    'midi_message_play_any': dict(addr=0x29C2, func='midi_message_play', inputs=[('d0', d0_index)], results=None,
                                  cases=3000, chip=True,
                                  scramble=MIDI_COMMON + SLOT_STATE + CHAN_STATE + VOICES + queue_bytes(0, 1, 2, 3)),

    # 0x4644: D0 the player, D1/D2 the start parameters (random), A0 the first song's header or random bytes (a tempo
    # outside the allowed range), D7 the command plus state
    'player_command': dict(addr=0x4644, func='player_command',
                           inputs=[('d0', lambda r: r.choice([0, 0, 1, r.randrange(8)])), ('d1', R32), ('d2', R32),
                                   ('a0', HDR0),
                                   ('d7', lambda r: r.choice([0, 8, 0x10, 0x18, r.randrange(31)]))],
                           results=None, cases=800,
                           scramble=[(0x9900 + 96 * n + o, 0x9900 + 96 * n + o + 1) for n in range(8)
                                     for o in (0, 3, 0x20, 0x36, 0x37)] + [(0x780, 0x790), (0x7B0, 0x7C0), (0x8840, 0x8841),
                                                              (QUEUE, QUEUE + 0x400)]),
    # A0 other song headers of the state: first events that are an end marker or unknown (results 0x82 and 0xFF)
    'player_command_headers': dict(addr=0x4644, func='player_command',
                                   inputs=[('d0', lambda r: r.randrange(8)), ('d1', R32), ('d2', R32),
                                           ('a0', lambda r: r.choice(HEADERS)),
                                           ('d7', lambda r: r.choice([0, 0, 0, 1, 2, 3]))],
                                   results=None, cases=300, scramble=[(0x780, 0x790), (0x7B0, 0x7C0)]),
    'player_command_tempo': dict(addr=0x4644, func='player_command',
                                 inputs=[('d0', lambda r: r.choice([0, 0, 1, r.randrange(8)])), ('d1', R32), ('d2', R32),
                                         ('a0', lambda r: r.choice(TEMPO_EDGES) if r.randrange(2) else 0x7F000),
                                         ('d7', lambda r: r.choice([0, 0, 1, 2, 8, 0x10, 0x18, r.randrange(31)]))],
                                 results=None, cases=400,
                                 scramble=[(0x780, 0x790), (0x7B0, 0x7C0)]
                                 + [(0x9900 + 96 * n + 0x20, 0x9900 + 96 * n + 0x21) for n in range(8)]),

    # 0x4852: the host's mixer block flag, the level record's flag and counters, the state's players (the first runs:
    # its step, delays and counters random in the low bytes as in player_tick_real) and notes
    # the stopped players 1-7 given random flag bytes (running, held): their ticks run on the zeroed records
    'music_tick_players': dict(addr=0x4852, func='music_tick', inputs=[], results=None, cases=300, chip=True,
                               scramble=[(0x9900 + 96 * n, 0x9900 + 96 * n + 1) for n in range(1, 8)]
                               + [(0x9900 + 96 * n + 0x14, 0x9900 + 96 * n + 0x15) for n in range(1, 8)]),
    'music_tick': dict(addr=0x4852, func='music_tick', inputs=[], results=None, cases=600, chip=True,
                       scramble=[(0x484, 0x485), (0x488, 0x48F), (0x4A8, 0x4D8), (0x9802, 0x9805), (0x7A0, 0x7B0),
                                 (0x790, 0x7A0), (WORK + 0x1890, WORK + 0x18A0),
                                 (0x9900 + 0x16, 0x9900 + 0x18), (0x9900 + 0x20, 0x9900 + 0x22),
                                 (0x9900 + 0x2A, 0x9900 + 0x30), (0x9900 + 0x34, 0x9900 + 0x35),
                                 (0x9900 + 0x36, 0x9900 + 0x38)] + NOTES_FLAGS + [(0x8840, 0x8841)], fix=mixer_values),
}
