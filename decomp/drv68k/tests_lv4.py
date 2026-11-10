"""tools/drv68k/rtest.py tests for lv4.c (see rtest.py for the spec's fields).

The four song commands take a pointer to the command block's parameter bytes. The blocks come from the state's own sound
RAM: places where the bytes read as a block (slot 0-7, a bank the area map holds with the song number under its count,
...), plus some with a slot above 7 or a bank the map doesn't hold. Byte 0 of the stop's block that hits a
running player (0-7) only changes player 0 (the default state runs only that one); the '_b' tests start from a state
that runs players 0, 4, 5 and 6.

Notes:
  - cmd_song_stop: the original's song lookup there uses D2 as the bank, a leftover; the harness gives 0 (the C looks
    for bank 0), so the flags it sets are compared for that case only.
  - no state with a PAUSED player (state byte 3 or 7) is used: the pause/resume paths into 0x4C9C/0x4CE4 etc. are
    tested through player_command (tests_lv3.py); here resume only meets running players (nothing to do) and pause
    meets running ones.
"""
import os

HERE = os.path.dirname(os.path.abspath(__file__))
WORK = 0x7000
PLAYERS = (0x9900, 0x9900 + 8 * 96)
STATE_B = 'P:/Projects/Modding - SF3 Project/Work/runs/bg56/s02400.state'


def _scan(state):
    c = {'ok': [], 'slot': [], 'over': [], 'p0': []}
    try:
        import tickbench
        if state is None:
            root = os.path.dirname(os.path.dirname(HERE))
            state = os.path.join(os.path.dirname(root), '..', 'Work', 'runs', 'scenes', 'sc4_end.state')
        ram, _ = tickbench.sound_state(state)
        counts = {}
        for i in range(32):
            e = 0x500 + 8 * i
            if ram[e] & 0x80: break
            if (ram[e] & 0x70) == 0x10 and ram[e + 4] & 0x80:
                base = int.from_bytes(ram[e:e + 4], 'big') & 0xFFFFF
                counts[ram[e] & 15] = int.from_bytes(ram[base:base + 2], 'big')
        for a in range(0x1000, 0x70000):
            if ram[a] <= 7 and ram[a + 1] in counts and ram[a + 2] < counts[ram[a + 1]]:
                if len(c['ok']) < 400 and a % 2 == 0: c['ok'].append(a)
            if ram[a] <= 7 and len(c['slot']) < 400 and a % 11 == 0: c['slot'].append(a)
            if ram[a] <= 7 and ram[a] == 0 and len(c['p0']) < 400 and a % 13 == 0: c['p0'].append(a)
            if ram[a] > 7 and len(c['over']) < 100 and a % 211 == 0: c['over'].append(a)
    except Exception:
        pass
    for k in c:
        if not c[k]: c[k] = [0x7F000]
    return c


CA = _scan(None)
CB = _scan(STATE_B)


def mk(c):
    def ptr(r):
        x = r.randrange(10)
        if x < 5: return r.choice(c['ok'])
        if x < 8: return r.choice(c['slot'])
        if x < 9: return r.choice(c['p0'])
        return r.choice(c['over'])
    return ptr


PTR_A, PTR_B = mk(CA), mk(CB)

# the memory the four commands read or write: the player records' own bytes (the flags +0x4C, +0x40.. words; the
# running state +2 is left as the state has it, a random one makes the original read past the dispatch table), the
# channel records, the host's per-player words, the flags 0x421-0x423 the song lookup sets and the slots' fields the level
# ramps look at
COMMON = ([(0x9900 + 96 * n + o, 0x9900 + 96 * n + o + 1) for n in range(8) for o in (0x4C, 0x40, 0x41, 0x42, 0x44, 0x46, 0x4A)]
          + [(WORK, WORK + 0x1000), (0x780, 0x790), (0x7F4, 0x7F6), (0x421, 0x424), (WORK + 0x1800, WORK + 0x180C)]
          + [(WORK + 0x1000 + 0x40 * k + o, WORK + 0x1000 + 0x40 * k + o + 1) for k in range(32) for o in (0, 5, 0x34)]
          + [(WORK + 0x1000 + 0x40 * k + 0x20, WORK + 0x1000 + 0x40 * k + 0x30) for k in range(32)])
# the area map's loaded flags (bit 7 of byte +4 of the entries): the "bank not loaded" path
MAPFLAGS = [(0x500 + 8 * i + 4, 0x500 + 8 * i + 5) for i in range(12)]


def spec(addr, func, ptr, cases=300, extra=(), state=None):
    d = dict(addr=addr, func=func, inputs=[('a0', ptr)], results=None, cases=cases, chip=True,
             scramble=COMMON + list(extra))
    if state: d['state'] = state
    return d


TESTS = {
    'cmd_song_start': spec(0x1B86, 'cmd_song_start', PTR_A, 500),
    'cmd_song_start_map': spec(0x1B86, 'cmd_song_start', PTR_A, 300, MAPFLAGS),
    'cmd_song_start_b': spec(0x1B86, 'cmd_song_start', PTR_B, 300, state=STATE_B),
    'cmd_song_stop': spec(0x1C42, 'cmd_song_stop', PTR_A, 300),
    'cmd_song_stop_b': spec(0x1C42, 'cmd_song_stop', PTR_B, 300, state=STATE_B),
    'cmd_song_pause': spec(0x1C90, 'cmd_song_pause', PTR_A, 300),
    'cmd_song_pause_b': spec(0x1C90, 'cmd_song_pause', PTR_B, 300, state=STATE_B),
    'cmd_song_resume': spec(0x1CC0, 'cmd_song_resume', PTR_A, 300),
    'cmd_song_resume_b': spec(0x1CC0, 'cmd_song_resume', PTR_B, 300, state=STATE_B),
}
