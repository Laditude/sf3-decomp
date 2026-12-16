"""X018 relinked with its extension (tools/decomp/relink_modules.py EXT; x018room, 25 Nov 2026, OPEN_ISSUES O83) in real play on
the all-in-one Definitive built with the Tweak Retail debug mode (tools/builder/build.py definitive --enable retail-debug-mode):
the debug menu's tools and the options menu's two pages.

    python -I emu/x018_room_test.py IMAGE.cue OUT [--save ExternalBackupRAM-Sc3-Ch1.bin:SFORCE33_02]

The internal memory holds the user's real Scenario 3 save (default Ch1 SFORCE33_02: the flagship church's priest, scene 44).
Power-on, the title, Start: the Campaign select's list in Gabriel's room. There the retail pad code B + X + Z is held on pad 1
(RetroPad A + Y + L; DEBUG_PAD1: the room's task reads pad 1 too): the debug byte 0x06023A1E must become 1. Scenario 3, Continue
(B taps): the save's scene runs. In the field Start (the options button) opens X003's debug menu with X018 loaded over X017 (its
head the image's X018). Each tool chosen from the menu: Flg (export 1), Prm (3, X033 loaded), Itm (4), Snd (2), Scn (5), Cfg (0):
its export stub's target ran (the core's coverage, reset before the choice) and a window of its own is open; then left (Saturn
B). Cfg is the options menu: Message Speed changed (+0xFC), R (Saturn R) the second page: the cursor row Left and the enemy row
Right x3 (+0x112 low nibble 1, +0x113 low nibble 4, as config_page_play's page2), L back to the first page (its value kept), B.
The menu left: X017 loaded back, the field runs (scene unchanged). The report lists which tools' code is in the extension.
Writes OUT/report.txt and screenshots; exit 0 when every check passes."""
import os, sys, struct, argparse, tempfile, ctypes as C
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'tools'))
for _d in ('data', 'disc', 'text'): sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'tools', _d))
import options_play as O
import save_unified as U
from campsel_nav import list_open
from libretro_host import Host, PAD

CORE = 'P:/sf3-toolchain/beetle-saturn-writes/mednafen_saturn_writes_libretro.dll'   # (coverage: flags bit 1)
DEBUG, BASE, WINDOWS = 0x06023A1E, 0x06088000, 0x0603BEC0
EXT = (0x0608AEC0, 0x0608C000)
CFG = [0x112, 0x113, 0x11A, 0x118, 0xF7]
TOOLS = [(1, 'Flg', 1), (2, 'Prm', 3), (3, 'Itm', 4), (6, 'Snd', 2), (0, 'Scn', 5), (8, 'Cfg', 0)]   # (menu row, name, export)
say, check = O.say, O.check


class Run(O.Run):
    def __init__(self, cue, files, out, tag):
        self.cue, self.out, self.tag = cue, out, tag
        self.saves = tempfile.mkdtemp(prefix='bram_', dir=os.environ.get('TMP'))
        self.bkr = os.path.join(self.saves, os.path.splitext(os.path.basename(cue))[0] + '.bkr')
        open(self.bkr, 'wb').write(O.P.bram_image(files))
        self.h = Host(core=CORE, options={'beetle_saturn_cart': 'None'}, saves=self.saves)
        self.h.load_game(cue)
        self.frame = self.k = 0
        L = self.h.lib
        L.retro_sf3trace_set.argtypes = [C.c_uint]
        L.retro_sf3trace_coverage.restype = C.c_void_p
        L.retro_sf3trace_set(2)

    def ran(self, a):
        """the instruction at A ran since the last reset (the core's coverage bitmap)"""
        cov = C.string_at(self.h.lib.retro_sf3trace_coverage(), 0x10000)
        return bool(cov[(a - 0x06000000) >> 4] >> (((a - 0x06000000) >> 1) & 7) & 1)

    def reset(self):
        self.h.lib.retro_sf3trace_reset(); self.h.lib.retro_sf3trace_set(2)

    def windows(self):
        """the open X003 windows' inside sizes (campsel_nav.list_open's rule for an open slot)"""
        pool = self.h.r32(0x0603AF7C)
        ok = lambda w, v: v == w or pool <= v < pool + 255 * 48
        return sorted((self.h.r16(WINDOWS + 56 * k + 8), self.h.r16(WINDOWS + 56 * k + 10)) for k in range(12)
                      if ok(WINDOWS + 56 * k, self.h.r32(WINDOWS + 56 * k + 4)))

    def cfg(self):
        return [self.gs(o)[0] for o in CFG]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('cue'); ap.add_argument('out')
    ap.add_argument('--save', default='ExternalBackupRAM-Sc3-Ch1.bin:SFORCE33_02')
    a = ap.parse_args()
    a.cue, a.out = os.path.abspath(a.cue), os.path.abspath(a.out)
    os.makedirs(a.out, exist_ok=True)
    import x5lib, game_lockstep as G
    from iso import Iso
    iso = Iso(x5lib.track1(a.cue))
    fe = {e['name']: e for e in iso.walk()}
    x018 = iso.read(fe['X018.BIN']['lba'], fe['X018.BIN']['size'])
    say(f'image {a.cue}: X018.BIN {len(x018)} bytes (the original 9,576' + (', grown: the extension holds code)' if len(x018) > 9576 else ')'))
    stubs = {k: struct.unpack_from('>I', x018, 12 * k + 8)[0] for k in range(6)}
    for row, name, k in TOOLS:
        t = stubs[k]
        say(f'  export {k} ({name}) -> {t:08X}' + (' (in the extension)' if EXT[0] <= t < EXT[1] else ''))
    fname, rec = a.save.split(':')
    stored, _ = G.raw_records(os.path.join(G.WORK, 'incoming', 'saves_2026-11-02', fname))[rec]
    save = [f for f in U.bram_files(G.bkr(stored)) if f['name'].startswith('SFORCE33')][0]
    scene = struct.unpack_from('>H', save['data'], 0xC + 0x10)[0]
    say(f'the internal memory: the user\'s real {save["name"]} ({len(save["data"])} bytes), scene {scene}')
    r = Run(a.cue, [(save['name'].encode(), save['comment'], save['date'], save['data'])], a.out, 'x')
    f = None                                            # (dbr 4 Dec 2026) campsel_nav.list_open no longer recognises the list: the room (scene 1, 1) up
    for i in range(15000):
        r.run(1, ('START',) if i > 900 and i % 120 in range(60, 64) and not (r.where() and r.where()[1:3] == (1, 1)) else ())
        if i > 3000 and r.where() and r.where()[1:3] == (1, 1): f = i; break
    r.run(600)
    check(f is not None, f'power-on, the title, Start: the list is up in Gabriel\'s room (frame {f})')
    if f is None: return finish(a)
    r.shot('list')
    # the retail pad code on pad 1: Saturn B + X + Z (RetroPad A + Y + L) held
    was = r.h.read(DEBUG, 1)[0]
    r.run(90, ('A', 'Y', 'L'))
    r.run(30)
    on = r.h.read(DEBUG, 1)[0]
    # (dbg7, 15 Dec 2026) with DEBUG_PAD1 1ST sets the byte at start-up, so it is 1 before the code too (the code then does nothing)
    check(was in (0, 1) and on == 1, f'B + X + Z held on pad 1 in Gabriel\'s room: the debug byte {was} -> {on}'
          + (' (on from power-on: DEBUG_PAD1)' if was else ''))
    r.shot('after_code')
    if False:
        g = r.wait_list(600) if r.where() and r.where()[1:3] == (1, 1) else None
        if g is None: g = r.to_list()
        say(f'the list again (frame {g})')
    for _ in range(O.DOWNS['S3']): r.tap('DOWN')
    r.tap('B', 4)
    loaded = None
    for i in range(12000):
        r.run(1, ('B',) if i % 20 in range(10, 13) else ())
        w = r.where()
        if i > 600 and w and w[0] == O.S3_TABLE and w[1] == scene:
            loaded = i; break
    check(loaded is not None, f'Scenario 3, Continue: the save\'s scene {scene} runs (frame {loaded})')
    if loaded is None: return finish(a)
    r.run(300)
    for _ in range(20): r.tap('A', 30)
    r.shot('field')
    w0 = r.where()
    opt0, cfg0 = r.opts(), r.cfg()
    r.tap('START', 4)
    up = None
    for i in range(1500):
        r.run(1)
        if r.h.read(BASE, 16) == x018[:16] and r.h.read(0x060895C8, 64) == x018[0x15C8:0x1608]: up = i; break
    check(up is not None, f'Start in the field (debug mode): X018 loaded over X017 (frame +{up})')
    if up is None: return finish(a)
    r.run(120); r.shot('debug_menu')
    menu = r.windows()
    say(f'the debug menu: windows {menu}')
    sel = 0
    for row, name, k in TOOLS:
        while sel < row: r.tap('DOWN', 10); sel += 1
        while sel > row: r.tap('UP', 10); sel -= 1
        r.run(20)
        r.reset()
        r.tap('B', 4)                                   # Saturn A: chosen
        r.run(120)
        wins = r.windows()
        t = stubs[k]
        ran = r.ran(t)
        check(ran and wins != menu and wins, f'{name}: export {k}\'s code at {t:08X} ran{" (the extension)" if EXT[0] <= t < EXT[1] else ""}; '
              f'windows {wins}')
        r.shot(name.lower())
        if name == 'Cfg':
            o1 = r.opts()
            r.tap('RIGHT' if o1[0] < 3 else 'LEFT', 20)
            o2 = r.opts()
            check(o2[0] != o1[0] and o2[1:] == o1[1:], f'Cfg, page 1: Message Speed {o1[0]} -> {o2[0]} in the game state (+0xFC), the rest kept')
            c1 = r.cfg()
            r.tap('R2', 60); r.shot('cfg_page2')
            check(r.cfg() == c1, f'R: the second page; nothing written on opening ({[hex(x) for x in c1]})')
            r.tap('LEFT', 14); r.run(20)
            r.tap('DOWN', 14)
            for _ in range(3): r.tap('RIGHT', 14)
            r.run(20); r.shot('cfg_page2_changed')
            c2 = r.cfg()
            check(c2[0] & 15 == 1 and c2[1] & 15 == 4, f'the second page: the cursor row Normal (+0x112 = {c2[0]:#04x}, low nibble 1) and the '
                  f'enemies 3x (+0x113 = {c2[1]:#04x}, low nibble 4)')
            check(r.opts() == o2, 'the first page\'s values unchanged by the second page')
            r.tap('L2', 60); r.shot('cfg_page1_again')
            check(r.cfg() == c2 and r.opts() == o2, 'L: the first page again, both pages\' values kept')
        r.tap('A', 4)                                   # Saturn B: left
        r.run(150)
        back = r.windows()
        check(back == menu, f'{name} left: the debug menu again ({back})')
        if back != menu: break
    r.tap('A', 4)                                       # the menu left
    gone = None
    for i in range(1500):
        r.run(1)
        if r.h.read(BASE, 16) != x018[:16]: gone = i; break
    r.run(300); r.shot('field_after')
    w1 = r.where()
    check(gone is not None and w1 == w0, f'the debug menu left: X018 replaced (X017 loaded back, frame +{gone}), the field runs (scene {w1})')
    return finish(a)


def finish(a):
    ok = bool(O.checks) and all(O.checks)
    say('PASS' if ok else 'FAIL')
    open(os.path.join(a.out, 'report.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(O.lines) + '\n')
    sys.exit(0 if ok else 1)


if __name__ == '__main__':
    main()
