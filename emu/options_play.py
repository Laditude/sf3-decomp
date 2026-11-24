"""The Campaign select's Options entry (O25) and the retail debug menu with the unified save (O30) in real play on the
all-in-one Definitive built with SAVE_UNIFIED and the retail debug mode (tools/builder/build.py definitive --enable
unified-save --enable retail-debug-mode).

    python -I emu/options_play.py IMAGE.cue OUT [--phase 1|2|3|all]

1. Options: an empty internal memory (a fresh power-on's), power-on, the title, Start, the list in Gabriel's room; the cursor
   down to Options, confirm. X018's options menu: Message Speed and Sound changed (left / right), cancel. The list is back
   (its three windows), and SF3GLOBAL is in the memory with those values (+28 block: set 3, speed, ..., sound); the
   resident copy (0x060FC444) the same. Cancel on the list to the title; the memory is taken out of the core and a new
   core booted with it (a power cycle).
2. New games: after that power cycle, each scenario chosen on the list (Scenario 3, 1, 2), its new game made (B every 20
   frames, Start every 120): the game state's +0xFC and +0xFD equal SF3GLOBAL's; SF3GLOBAL not changed by it.
3. A campaign's own options, and the debug menu (SYNTHETIC: the debug byte 0x06023A1E poked on, which the room's pad 2 code
   B + X + Z sets in the game): with the user's real Chapter 1 S3 save (SFORCE33_02, game_lockstep 'early': the flagship church's priest, scene 44) and SF3GLOBAL in the memory,
   Continue in the Scenario 3 room; in the field Start opens the options menu: Message Speed changed, left: SF3GLOBAL's bytes
   the same, the game state's changed. Then the debug byte poked on, Start opens the debug menu (X003 0x0603ACC8): the seventh
   entry (X032 export 2 in the retail game: now SF3GLOBAL's op) confirmed: the menu stays, nothing written; the second entry
   (Flg) still opens X018's flags and B leaves it; SF3GLOBAL's bytes the same at the end.
Writes OUT/report.txt and screenshots. Exit status 0 when every check passes."""
import os, sys, struct, argparse, tempfile, ctypes as C
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')   # (a queued job has no SF3_WORK)
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'tools'))
for _d in ('data', 'disc', 'text'): sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'tools', _d))
from paths import WORK
import save_unified as U
import save_stages_play as P
from campsel_nav import list_open, CHOICE

GSP, TABLE, S3_TABLE, SG_RAM, DEBUG = 0x0602A054, 0x06030260, 0x0602F7D0, 0x060FC444, 0x06023A1E
OPT = [0xFC, 0xF8, 0xF5, 0xF6, 0xF9, 0xFD, 0xFA, 0x11B, 0x11D, 0xFB]
NEW_GAME = {'S3': 0x2B, 'S1': 38, 'S2': 46}
DOWNS = {'S1': 0, 'S2': 1, 'S3': 2}
OPTIONS_DOWNS = 5                                   # Scenario 1 -> Gaiden, Challenge, ... Options (the 7th entry)
checks = []
lines = []


def say(t):
    lines.append(t); print(t, flush=True)


def check(ok, what):
    say(('ok    ' if ok else 'FAIL  ') + what)
    checks.append(ok)


class Run:
    def __init__(self, cue, files, out, tag, raw=None):
        from libretro_host import Host, POKE_CORE
        self.cue, self.out, self.tag = cue, out, tag
        self.saves = tempfile.mkdtemp(prefix='bram_', dir=os.environ.get('TMP'))
        self.bkr = os.path.join(self.saves, os.path.splitext(os.path.basename(cue))[0] + '.bkr')
        open(self.bkr, 'wb').write(raw if raw else P.bram_image(files))
        self.h = Host(core=POKE_CORE, options={'beetle_saturn_cart': 'None'}, saves=self.saves)
        self.h.load_game(cue)
        self.frame = 0
        self.k = 0

    def run(self, n, b=()):
        from libretro_host import PAD
        for _ in range(n):
            self.h.buttons = {PAD[x] for x in b}
            self.h.run(1)
            self.frame += 1

    def tap(self, b, wait=12):
        self.run(4, (b,)); self.run(wait)

    def shot(self, name):
        try: self.h.screenshot(os.path.join(self.out, f'{self.tag}_{self.k:02d}_{name}.png'))
        except Exception: pass
        self.k += 1

    def where(self):
        gs = self.h.r32(GSP)
        if not 0x06000000 <= gs < 0x06100000: return None
        return self.h.r32(TABLE), self.h.r16(gs + 0x10), self.h.r16(gs + 0x12)

    def gs(self, off, n=1):
        return self.h.read(self.h.r32(GSP) + off, n)

    def opts(self):
        return [self.gs(o)[0] for o in OPT]

    def bram_files(self):
        L = self.h.lib
        L.retro_get_memory_data.restype = C.c_void_p; L.retro_get_memory_size.restype = C.c_size_t
        raw = C.string_at(L.retro_get_memory_data(0), L.retro_get_memory_size(0))
        return raw, {f['name']: f for f in U.bram_files(raw)}

    def sg(self):
        _, fs = self.bram_files()
        return fs['SF3GLOBAL']['data'] if 'SF3GLOBAL' in fs else None

    def to_list(self, limit=15000):
        """power-on, Start taps on the title, until the list is up in Gabriel's room"""
        from libretro_host import PAD
        for f in range(limit):
            w = self.where()
            self.run(1, ('START',) if f > 900 and f % 120 in range(60, 64) and not (w and w[1:3] == (1, 1)) else ())
            if list_open(self.h):
                self.run(40)
                return f
        return None

    def wait_list(self, limit=1500):
        for f in range(limit):
            self.run(1)
            if list_open(self.h): return f
        return None


def module_up(r, name, at):
    """the module's first bytes at its address (X018 over X032 at 0x06088000: its code at 0x060895C8)"""
    return r.h.read(at, 16) == name


def phase1(a, x018, x032):
    say('--- phase 1: the Campaign select\'s Options entry')
    r = Run(a.cue, [], a.out, 'p1')
    f = r.to_list()
    check(f is not None, f'the list is up (frame {f})')
    if f is None: return None
    r.shot('list')
    before = r.opts()
    x032m = r.h.read(0x06088000, 0x2000)          # X032 as loaded in the room (the image's X018 file is compared by what changes)
    say(f'game state options before: {before} (speed +0xFC, shadow, colour, brightness, transparence, sound +0xFD, voice, camera, guide, message)')
    check(r.h.read(SG_RAM, 4) != b'SG01', 'SF3GLOBAL: no file at boot (resident copy not marked)')
    for _ in range(OPTIONS_DOWNS): r.tap('DOWN')
    r.run(10); r.shot('cursor_on_options')
    r.tap('B', 4)
    up = None
    for i in range(1500):
        r.run(1)
        if r.h.read(0x060895C8, 64) != x032m[0x5C8:0x5C8 + 64]:
            up = i; break
    check(up is not None, f'X018 is up at 0x06088000 (its options code at 0x060895C8) after {up} frames; choice byte {r.h.read(CHOICE, 1)[0]:#x}')
    if up is None: return None
    r.run(120); r.shot('options')
    # Message Speed (item 0): one step; Sound (item 5): the other value
    speed0 = r.gs(0xFC)[0]
    r.tap('LEFT' if speed0 >= 3 else 'RIGHT', 20)
    speed1 = r.gs(0xFC)[0]
    for _ in range(5): r.tap('DOWN', 14)
    snd0 = r.gs(0xFD)[0]
    r.tap('LEFT' if snd0 else 'RIGHT', 20)
    snd1 = r.gs(0xFD)[0]
    r.shot('options_changed')
    check(speed1 != speed0 and snd1 != snd0, f'changed: Message Speed {speed0} -> {speed1}, Sound {snd0} -> {snd1}')
    r.tap('A', 4)
    back = r.wait_list(3000)
    check(back is not None, f'cancel leaves the menu and the list is back (after {back} frames)')
    r.run(30); r.shot('list_again')
    check(r.h.read(0x06088000, 0x2000) == x032m, 'X032 resident at 0x06088000 again')
    sg = r.sg()
    check(sg is not None and len(sg) == 40 and sg[12:21] == b'SF3GLOBAL', f'SF3GLOBAL is in the internal memory ({len(sg) if sg else None} bytes)')
    if sg is None: return None
    say('SF3GLOBAL: ' + sg.hex())
    ob = sg[28:40]
    check(ob[1] == speed1 and ob[6] == snd1, f'its options block holds Message Speed {ob[1]} and Sound {ob[6]} (set byte {ob[0]})')
    check(ob[0] == 3, 'its set byte is 3 (written by the main menu, Sound set there)')
    check(struct.unpack('>I', sg[4:8])[0] == sum(sg[8:]) & 0xFFFFFFFF and struct.unpack('>I', sg[8:12])[0] == 0xF3A0,
          'its sum and word are right')
    check(r.h.read(SG_RAM, 4) == b'SG01' and r.h.read(SG_RAM + 4, 12) == ob, 'the resident copy is marked and equals the block')
    check(r.opts()[0] == speed1 and r.opts()[5] == snd1, 'the game state holds them')
    # back out of the list (cancel: the title), then the power cycle: the memory out of the core, a new core
    r.tap('A', 4); r.run(300)
    check(r.where() is not None and r.where()[1:3] == (0, 1), f'cancel on the list goes to the title ({r.where()})')
    raw, fs = r.bram_files()
    r.h.close()
    return raw, speed1, snd1, sg, x032m


def boot_with(a, raw, tag):
    return Run(a.cue, [], a.out, tag, raw)


def phase2(a, raw, speed, snd, sg):
    say('--- phase 2: a new game in each scenario takes the file\'s options')
    for sc in ('S3', 'S1', 'S2'):
        r = boot_with(a, raw, 'p2' + sc)
        f = r.to_list()
        check(f is not None, f'{sc}: after the power cycle the list is up (frame {f})')
        if f is None: continue
        check(r.h.read(SG_RAM, 4) == b'SG01', f'{sc}: SF3GLOBAL read at boot (resident copy marked)')
        check(r.opts()[0] == speed and r.opts()[5] == snd, f'{sc}: the game state at the list holds speed {r.opts()[0]}, sound {r.opts()[5]}')
        # SYNTHETIC: the two values overwritten in the game state at the list (speed 0, sound the other), so that the new game
        # is seen to take the file's, not to keep what the boot put there
        gsb = r.h.r32(GSP)
        r.h.write(gsb + 0xFC, bytes([0 if speed else 1])); r.h.write(gsb + 0xFD, bytes([1 - snd]))
        check(r.opts()[0] != speed and r.opts()[5] != snd, f'{sc}: SYNTHETIC: the game state speed and sound overwritten with other values')
        for _ in range(DOWNS[sc]): r.tap('DOWN')
        r.tap('B', 4)
        got = None
        for i in range(30000):
            w = r.where()
            b = ('B',) if i % 20 in range(10, 13) else ()
            if w and w[1] in (1, 4) and i % 120 in range(80, 84): b = ('START',)
            r.run(1, b)
            w = r.where()
            if w and w[1] == NEW_GAME[sc] and (sc == 'S3') == (w[0] == S3_TABLE) and i > 300:
                r.run(60)
                got = i; break
        check(got is not None, f'{sc}: the new game reached scene {NEW_GAME[sc]:#x} (frame {got}; table {r.where()[0]:08X})' if got else f'{sc}: new game not reached')
        if got is None: continue
        r.shot('new_game')
        o = r.opts()
        word = struct.unpack('>I', r.gs(0, 4))[0]
        check(o[0] == speed and o[5] == snd, f'{sc}: the new game\'s state holds Message Speed {o[0]} and Sound {o[5]} (file: {speed}, {snd}); word {word:#x}')
        check(r.sg() == sg, f'{sc}: SF3GLOBAL unchanged by the new game')
        r.h.close()


def phase3(a, raw, speed, snd, sg, x032m):
    say('--- phase 3: a campaign\'s options leave SF3GLOBAL; the debug menu with the unified save (SYNTHETIC debug byte)')
    import game_lockstep as G
    fname, rec = G.POINTS['early']
    stored, _ = G.raw_records(os.path.join(G.WORK, 'incoming', 'saves_2026-11-02', fname))[rec]
    save = [f for f in U.bram_files(G.bkr(stored)) if f['name'].startswith('SFORCE33')][0]
    files = [(save['name'].encode(), save['comment'], save['date'], save['data']), (b'SF3GLOBAL', b'SF3GLOBAL', 0x0113C60D, sg)]
    r = Run(a.cue, files, a.out, 'p3')
    say(f'SYNTHETIC memory: the user\'s {save["name"]} ({len(save["data"])} bytes) and the SF3GLOBAL of phase 1')
    f = r.to_list()
    check(f is not None, f'the list is up (frame {f})')
    if f is None: return
    for _ in range(DOWNS['S3']): r.tap('DOWN')
    r.tap('B', 4)
    loaded = None
    for i in range(12000):
        w = r.where()
        b = ('B',) if i % 20 in range(10, 13) else ()
        r.run(1, b)
        w = r.where()
        if i > 600 and w and w[0] == S3_TABLE and w[1] == 44:
            loaded = i; break
    check(loaded is not None, f'Continue loaded the save: scene {r.where()[1] if r.where() else None} (frame {loaded})')
    if loaded is None: return
    r.run(300)
    # leave menus: B (RetroPad A is cancel) taps until the field is free
    for _ in range(20): r.tap('A', 30)
    r.shot('field')
    spd0 = r.gs(0xFC)[0]
    sgn = r.sg()
    x032m = r.h.read(0x06088000, 0x2000)          # whatever the field has resident there
    r.tap('START', 4)
    up = None
    for i in range(1500):
        r.run(1)
        if r.h.read(0x060895C8, 64) != x032m[0x5C8:0x5C8 + 64]:
            up = i; break
    check(up is not None, f'Start in the field opens X018\'s options menu (frame +{up})')
    if up is not None:
        r.run(120); r.shot('field_options')
        r.tap('LEFT' if spd0 else 'RIGHT', 20)
        spd1 = r.gs(0xFC)[0]
        r.tap('A', 4); r.run(120)
        check(spd1 != spd0, f'the campaign\'s Message Speed {spd0} -> {spd1} in the game state')
        check(r.sg() == sgn == sg, 'SF3GLOBAL unchanged by the campaign\'s options change')
    # the debug menu (poke: the byte the room's pad 2 code B + X + Z sets)
    r.h.write(DEBUG, b'\x01')
    r.run(30)
    r.tap('START', 4)
    r.run(120); r.shot('debug_menu')
    win = [r.h.read(0x0603BEC0 + 56 * k, 56) for k in range(12)]
    opened = any(r.h.r16(0x0603BEC0 + 56 * k + 8) == 0x9C for k in range(12))
    say(f'debug menu window (inside width 160 - 16 = 0x90... any slot): {opened}')
    for _ in range(6): r.tap('DOWN', 10)
    r.run(20); r.shot('debug_entry7')
    tgt = r.h.r32(0x06088018 + 8)
    check(tgt != 0x0608A144 and 0x06088054 <= tgt < 0x0608A000, f'the seventh entry (Snd) calls the stub 0x06088018 of the resident module: its target is {tgt:08X}, inside X018 code, not the X032 export 2 (0x0608A144): the menu keeps X018 loaded, so X032 export 2 is not reachable from it')
    before = r.opts(); w0 = r.where()
    r.tap('B', 4)
    r.run(240); r.shot('debug_after_entry7')
    check(r.sg() == sg, 'the seventh entry confirmed: SF3GLOBAL unchanged')
    check(r.where() == w0 and r.opts() == before, f'the game state and scene unchanged ({r.where()})')
    # the menu is alive: up to the second entry (Flg), confirm: X018's flags window, B leaves
    for _ in range(5): r.tap('UP', 10)
    r.tap('B', 4); r.run(120); r.shot('debug_flags')
    flags_up = any((r.h.r16(0x0603BEC0 + 56 * k + 8), r.h.r16(0x0603BEC0 + 56 * k + 10)) in ((0xB0, 0x98), (0xA8, 0x88)) for k in range(12))
    check(flags_up, 'the second entry (Flg) opens X018\'s flags: the menu still works')
    r.tap('A', 4); r.run(120); r.shot('debug_back')
    check(r.sg() == sg, 'SF3GLOBAL unchanged at the end')
    r.h.close()


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('cue'); ap.add_argument('out')
    ap.add_argument('--phase', default='all')
    a = ap.parse_args()
    a.cue = os.path.abspath(a.cue); a.out = os.path.abspath(a.out)
    os.makedirs(a.out, exist_ok=True)
    import x5lib
    from iso import Iso
    iso = Iso(x5lib.track1(a.cue))
    files = {e['name']: e for e in iso.walk()}
    rd = lambda n: iso.read(files[n]['lba'], files[n]['size'])
    x018, x032 = rd('X018.BIN'), rd('X032.BIN')
    res = phase1(a, x018, x032) if a.phase in ('1', 'all') else None
    if res:
        raw, speed, snd, sg, x032m = res
        if a.phase in ('2', 'all'): phase2(a, raw, speed, snd, sg)
        if a.phase in ('3', 'all'): phase3(a, raw, speed, snd, sg, x032m)
    say('PASS' if checks and all(checks) else 'FAIL')
    open(os.path.join(a.out, 'report.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')
    sys.exit(0 if checks and all(checks) else 1)


if __name__ == '__main__':
    main()
