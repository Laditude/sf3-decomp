"""Battle Mode's member selection on the PD Standalone with Reserves always accessible (OPT_RESERVES_ALWAYS; the user,
27 Nov 2026, round 42 RA2: "there should really be no rule for the PD, any team should be viable and the highest ID member
would be the leader for those battles"), in Beetle from power-on: a team without the hero chosen, the leader it gets, the
battle it starts, and (--defeat) the battle lost by that leader and the hub after it.

    python -I emu/pd_picker_play.py IMAGE.cue|FOLDER OUT --save SAVE.bkr [--keep N] [--defeat] [--frames N]

--install NEW OLD: SYNTHETIC: the switch-on PD X026 (pd_base.py own with RESERVES_ALWAYS) written over the image's own
(OLD, its switch-off build) once the hub has loaded it, on a PD Standalone image built without the switch (the builder has no
PD Standalone recipe yet): the picker's C is then the switch's; X002, X007 and X012 stay the image's (for the PD: the same
fit to 12, and no RA2 leader substitution in the intros).
SAVE: the internal backup RAM (a .bkr; Work/pdstand/proof_2026-11-17/SYNTHETIC_s3_complete_save.bkr is the user's own
S3 COMPLETE save standing in for a Definitive S3 save, labelled SYNTHETIC there: docs/PD_STANDALONE.md 9.4). The boot is
that proof's (Mode Select, Special Battle, the hub's lines and its file pick: confirm tapped until the screen is up).
On the screen (decomp/pd/x026.c's variables): the chosen ones after X002's fit (export 26, 12), the hero (0) on the
roster's pages and in no locked cell (HERO_CELL -1, -1); then the first chosen cell taken out until one member is left,
once more (refused: the last stays), then --keep N roster members not the hero chosen again (the first page's cells after
the hero's); cancel: game state +0x100 is the highest id chosen. The hub's question answered yes: Special Battle 1's
deployment (the characters' +0x99) is the team, the leader deployed, the hero not; screenshots through the battle's intro.
--defeat: SYNTHETIC: the leader's HP set to 0 once the battle has started (standing in for his fall): X007 loses the
battle by game state +0x100; confirm tapped through the defeat; the hub set up again with that leader (its first function,
the scene's 0x0605E45C, frees the leader's map object) and its menu up.
Writes OUT/report.txt and screenshots; exit 1 when a check fails."""
import os, sys, glob, shutil, argparse, tempfile
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from libretro_host import Host, PAD, POKE_CORE          # noqa: E402

GSP, FLAGS, CHARS = 0x0602A054, 0x06030FA0, 0x06033BE0
# the PD's X026 (decomp/pd/x026.c)
FACES, PAGES, PAGE = 0x0607B310, 0x0607B2A4, 0x0607B2F4
WIN_ROSTER, WIN_CHOSEN, HERO_CELL, CUR, CURSOR, GRID, CHOSEN_N = (0x0607C4E0, 0x0607C530, 0x0607C52C, 0x0607C598,
                                                                 0x0607C960, 0x0607C970, 0x0607C985)


def s8(v): return v - 256 if v & 0x80 else v


class Run:
    def __init__(self, a):
        self.a, self.lines, self.fails, self.k = a, [], 0, 0
        os.makedirs(a.out, exist_ok=True)
        saves = tempfile.mkdtemp(prefix='bram_', dir=os.environ.get('TMP'))
        shutil.copy(a.save, os.path.join(saves, os.path.splitext(os.path.basename(a.image))[0] + '.bkr'))
        self.h = Host(core=POKE_CORE, options={'beetle_saturn_cart': 'None'}, saves=saves)
        self.h.load_game(a.image)
        self.say(f'the internal backup RAM: {a.save} (the user\'s S3 COMPLETE save standing in for a Definitive S3 save: '
                 f'SYNTHETIC as that proof labels it)')

    def say(self, t):
        self.lines.append(t); print(t, flush=True)

    def check(self, ok, t):
        self.say(('PASS ' if ok else 'FAIL ') + t)
        if not ok: self.fails += 1

    def shot(self, n):
        try: self.h.screenshot(os.path.join(self.a.out, f'{self.k:02d}_{n}.png'))
        except Exception: pass
        self.k += 1

    def run(self, n, b=()):
        self.h.buttons = {PAD[x] for x in b}
        self.h.run(n)
        self.h.buttons = set()

    def tap(self, b, rest=14):
        self.run(4, (b,)); self.run(rest)

    def gs(self): return self.h.r32(GSP)

    def scene(self):
        g = self.gs()
        return (self.h.r16(g + 0x10), self.h.r16(g + 0x12)) if 0x06000000 <= g < 0x06100000 else None

    def nib(self, i):
        b = self.h.read(FLAGS + (i >> 1), 1)[0]
        return (b >> (4 * (i & 1))) & 15

    def name(self, i):
        return f'{i} ' + ''.join(chr(c) if 32 <= c < 127 else '?' for c in self.h.read(CHARS + 0xB0 * i, 12).split(bytes(1))[0])

    # ---- the screen ----------------------------------------------------------------------------------------------------
    sig = None                                       # the picker's module head (--install: the installed one)

    def up(self):
        """the member selection open: its module at 0x06078000 (self.sig), its cursor made (CUR_W 36, CUR_Z 23:
        x026_cursor_init) and its windows (the variables after the module hold other modules' leftovers before)"""
        h = self.h
        if self.sig and h.read(0x06078000, len(self.sig)) != self.sig: return False
        return h.r16(CUR + 4) == 36 and h.r16(CUR + 6) == 23 and h.r32(WIN_CHOSEN) and h.r32(WIN_ROSTER) and h.r32(CURSOR)

    def screen(self):
        h = self.h
        g = [s8(x) for x in h.read(GRID, 21)]
        cur = h.read(CUR, 4)
        flags = {i: s8(h.read(FACES + 76 * i, 1)[0]) for i in range(60)}
        return dict(chosen=[g[r * 7 + c] for r in range(3) for c in range(4)],
                    roster=[g[r * 7 + 4 + c] for r in range(3) for c in range(3)], n=h.read(CHOSEN_N, 1)[0],
                    flags=flags, list=cur[0], col=s8(cur[2]), row=s8(cur[3]), hero_cell=tuple(s8(x) for x in h.read(HERO_CELL, 2)),
                    pages=s8(h.read(PAGES, 1)[0]), page=s8(h.read(PAGE, 1)[0]))

    def move_to(self, col, row):
        for _ in range(24):
            s = self.screen()
            if (s['col'], s['row']) == (col, row): return True
            d = 'RIGHT' if s['col'] < col else 'LEFT' if s['col'] > col else 'DOWN' if s['row'] < row else 'UP'
            self.tap(d)
        return False


def deploy(R, a, team, lead0, done):
    """--final: the hub's question answered yes, the battle's deployment (the leader = the highest id deployed, set by
    x012_battle_deploy), the intro watched, the falls (O139)"""
    h = R.h
    for i in range(60): h.write(CHARS + 0xB0 * i + 0x99, bytes(1))
    on, msgs, lead = [], [], None
    import struct, battle_prep_play as BP
    fb = BP.bprep_file(a.bprep) if a.bprep else None
    shown = False
    for f in range(a.frames):
        sc = R.scene()
        on = [i for i in range(60) if h.read(CHARS + 0xB0 * i + 0x99, 1)[0]]
        if sc and sc[0] != 0x17 and on: break
        # the battle preparation screen (BATTLE_PREP; the PD's picture, BPS3): SGL's register copy has NBG0 alone on and the
        # fade in over: the screen is up (VDP2 checked in a state, a screenshot), then Start (3 frames) leaves it
        regs = h.read(BP.VREGS, 0x120)
        bgon, coar = struct.unpack_from('>H', regs, 0x20)[0], struct.unpack_from('>H', regs, 0x114)[0]
        # BP11 (8 Dec 2026): the PD has the screen with the grid as the scenarios (NBG0 on beside NBG1: BGON 0x0303), the overlay resident
        resident = fb is not None and h.read(BP.H['BPREP_BASE'], 16) == fb[0][:16]
        if resident and bgon & ~0x0202 == 0x0101 and bgon & 0x0101 == 0x0101 and coar == 0 and not shown                 and any(h.r32(BP.WINDOWS + 56 * k + 4) for k in range(12)):
            shown = True
            h.buttons = set(); h.run(2)
            st = h.state_bytes()
            open(os.path.join(a.out, 'bprep_screen.state'), 'wb').write(st)
            R.shot('bprep_screen')
            R.say(f'frame {f}: the battle preparation screen is up (the SGL copy: NBG0 alone on, the fade in over)')
            import beetle
            words, cram, vram = BP.vdp2(beetle.sections(a.out + '/bprep_screen.state'))
            reg = lambda o: words[o // 2]
            R.say('  VDP2: ' + ' '.join(f'{n} {reg(o):04X}' for n, o in (('TVMD', 0), ('RAMCTL', 0x0E), ('CYCB1L', 0x1C), ('BGON', 0x20),
                  ('CHCTLA', 0x28), ('BMPNA', 0x2C), ('MPOFN', 0x3C), ('SCRCTL', 0x9A), ('PRINA', 0xF8), ('COAR', 0x114))))
            # BP11: the grid's window bodies (NBG1) beside the picture (NBG0)
            R.check(reg(0x20) & ~0x0202 == 0x0101 and reg(0x20) & 2 and reg(0x28) & 0x7F == 0x12 and reg(0x3C) & 7 == 3 and reg(0x2C) & 7 == 5 and reg(0xF8) & 7 == 2
                    and not reg(0x0E) & 0xC0 and reg(0x1C) == 0x44FF and not reg(0x9A) & 0x3F and reg(0x114) == 0,
                    'VDP2 registers: NBG0 alone on (BGON 0101), a 512 x 256 bitmap of 256 colours at 0x60000 (bank B1), palette 5, priority 2, '
                    'no line scroll, B1 read by NBG0 and not RBG0, the colour offset 0')
            pic = BP.picture(fb[0], 3) if fb else None
            if pic:
                R.check(cram[BP.CRAM_PAL:BP.CRAM_PAL + 0x200] == pic[0], 'CRAM 0x25F00A00-0x25F00BFF = the 256 colours')
                got_rows = b''.join(vram[BP.VRAM_B1 + y * 512:BP.VRAM_B1 + y * 512 + 320] for y in range(240))
                R.check(got_rows == pic[1], 'VDP2 bank B1: 240 rows of 320 = the rows (HAJUNOMA.SPR, 512 bytes apart)')
            R.say(f'  the grid: game state +0x102 {h.read(R.gs() + 0x102, 1)[0]}, the force nibbles {[R.nib(i) for i in range(60)]}')
            R.run(3, ('START',)); R.run(40)              # (Start: "Are you ready for battle?", opened over the grid; Start again takes Yes)
            R.shot('bprep_prompt')
            R.run(3, ('START',))
            continue
        R.run(1, ('B',) if f % 40 in range(20, 24) and not (bgon == 0x0101 and not shown) else ())
        v = h.r32(0x06023B04)                    # (the message variable from the hub's question on: the intro's line is said before the deployment is seen)
        if not msgs or msgs[-1] != v: msgs.append(v)
    else:
        R.shot('no_battle'); R.check(False, f'no deployment seen (scene {R.scene()})')
        open(os.path.join(a.out, 'fail.state'), 'wb').write(h.state_bytes())
        R.say(f'the overlay table at {BP.TABLE:08X}: {h.read(BP.TABLE, 4)!r} (BPRP: the first part of the file was read); SGL registers BGON '
              f'{struct.unpack_from(">H", h.read(BP.VREGS, 0x120), 0x20)[0]:04X}')
        return done()
    R.say(f'frame {f}: scene {R.scene()}, deployed {", ".join(R.name(i) for i in on)}')
    R.check(sorted(on) == sorted(team), 'the deployed characters are the team')
    if a.bprep:      # (BP11 with round 54's rule: the screen opens only when the force has more members than the table's slots)
        R.say('the battle preparation screen was ' + ('shown before the battle' if shown else 'NOT shown (the force members not above the slots, or a fault)'))
        if a.expect_screen: R.check(shown, 'the battle preparation screen was shown before the battle (--expect-screen)')
    # the intro: the message variable (FADE + 20, 0x06023B04) each frame; a line said moves it on by one
    for k in range(900):
        R.run(1)
        v = h.r32(0x06023B04)
        if not msgs or msgs[-1] != v: msgs.append(v)
        if k % 150 == 149: R.shot(f'intro_{k // 150}')
    lead = h.read(R.gs() + 0x100, 1)[0]
    R.say(f'the message variable through the intro: {[hex(m) for m in msgs]}; leader (game state +0x100) {lead}')
    R.check(lead == max(on), f'the leader is the highest id deployed: {R.name(lead)}')
    open(os.path.join(a.out, 'battle.state'), 'wb').write(h.state_bytes())     # (for emu/pd_advice_diag.py)
    hero_in = 0 in on
    R.check(R.scene() and R.scene()[0] != 0x17, f'in the battle (scene {R.scene()})')
    # the map menu's Advice (X007 x007_map_menu command 1, the scene's hook 14: the hero's line, message 0xA93 + 3 (force - 1) + n,
    # X1BTLP01-P10): the cursor moved to an empty cell, A opens the map menu, LEFT, A. Said: the variable moves on by one. Round 47
    # (RA6 follow-up 1 "B)"): said with the hero not in the team too, as the original does
    got = None
    MAP_OBJ = 0x0605DC8C
    used = set()
    for base in (0x06033BE0, 0x060312A0):
        for i in range(60):
            rec = base + 0xB0 * i
            if h.read(rec + 0x99, 1)[0]: used.add((h.read(rec + 0x7C, 1)[0], h.read(rec + 0x7E, 1)[0]))
    def cell():
        g = h.r32(h.r32(MAP_OBJ) + 108)
        return h.r32(g + 12) >> 21, h.r32(g + 20) >> 21
    # (the harness's A is the Saturn's free cursor, B its confirm: on a unit B would pick it; every wait below has a frame limit)
    R.tap('A', 40)
    c0 = cell(); free = None
    for d in ('LEFT', 'RIGHT', 'UP', 'DOWN'):
        for f in range(90):
            R.run(1, (d,))
            if cell() not in used and cell() != c0: break
        R.run(30)
        if cell() not in used: free = cell(); break
        opp = {'LEFT': 'RIGHT', 'RIGHT': 'LEFT', 'UP': 'DOWN', 'DOWN': 'UP'}[d]
        for f in range(90):
            R.run(1, (opp,))
            if cell() == c0: break
        R.run(20)
    R.say(f'the free cursor walked from cell {c0} to {free} (no unit there)')
    R.shot('cursor_empty_cell')
    if free is not None:
        vs = [h.r32(0x06023B04)]
        R.tap('B', 90); R.shot('menu')           # the map menu (4 icons: up Members, LEFT Advice, right, DOWN the give-up question)
        R.tap('LEFT', 20)
        R.run(4, ('B',))
        for f in range(300):                     # (a said line closes with the confirm button: 3 taps from frame 90 on)
            R.run(1, ('B',) if f in (90, 110, 130) else ())
            v = h.r32(0x06023B04)
            if v != vs[-1]: vs.append(v)
            if f == 60: R.shot('advice')
        if any(0xA93 <= v <= 0xA9C for v in vs): got = vs
        R.shot('after_advice')
        # (A = cancel: the map menu closes, then the free cursor is left. A toggles the free cursor, so a fixed count of taps can end in it:
        # the 8 of pdf10_nohero did, and no turn ever came. 0x06022620 is 1 in the player phase's own state (the unit strip up), 0 in the
        # menu and the free cursor, measured from battle.state)
        for _ in range(10):
            R.tap('A', 40)
            if h.r32(0x06022620) == 1: break
        R.say(f'the player phase is back: 0x06022620 = {h.r32(0x06022620)}')
        R.check(h.r32(0x06022620) == 1, 'the free cursor is left (the battle can go on)')
        R.shot('cursor_left')
    R.say(f'the Advice command: message variable {[hex(v) for v in (got or [])]}')
    if got:
        line = [v for v in got if 0xA93 <= v <= 0xA9B]
        # (the scene hook sets the variable to 0xA93 + 3 (force - 1) + rand % 3 and says it: it left 0x9B1 for a value in 0xA93..0xA9B)
        said = len(line) >= 1
        R.check(said, ('the hero is deployed' if hero_in else 'the hero is not deployed') + f': Advice says his line (the variable set to {[hex(v) for v in line]})')
    else: R.check(False, 'the Advice command was not reached')

    def auto():
        # the party units led by the AI (battle_prep_play.py's way: record +0x96), so the turns pass without input
        for cid in range(60):
            r = CHARS + 0xB0 * cid
            if h.read(r + 0x99, 1)[0] and h.read(r + 0x97, 1)[0] == 0 and h.r16(r + 0x82): h.write(r + 0x96, b'')

    def lost_hub(limit):
        seen = set()
        for f in range(limit):
            if f % 30 == 0: auto()
            sc = R.scene()
            if sc: seen.add(sc[0])
            if sc and sc[0] == 0x17 and f > 300: return True, seen
            R.run(1, ('B',) if f % 30 in range(15, 19) else ())
        return False, seen
    if a.with_hero:
        # a character who is not the leader falls (the hero among them): the old rule lost the battle by him
        g = R.gs()
        t0 = h.r16(g + 42)
        h.write(CHARS + 0xB0 * 0 + 0x82, bytes(2))
        R.say(f'SYNTHETIC: the hero HP set to 0 (he is not the leader); the unit counter {t0}')
        end, prev, steps, wraps = False, t0, 0, 0
        for f in range(3000):
            if f % 30 == 0:
                auto()
                # GS +42 is the index into the turn order: it counts up a unit at a time and starts again at 0 when a new
                # turn begins (a drop is a turn that began, not a fault; the first run of this check counted 19 -> 14 as none)
                c = h.r16(R.gs() + 42)
                if c != prev: steps, wraps, prev = steps + (c > prev), wraps + (c < prev), c
            sc = R.scene()
            if sc and sc[0] == 0x17 and f > 100: end = True; break
            R.run(1, ('B',) if f % 30 in range(15, 19) else ())
        t1 = h.r16(R.gs() + 42)
        R.shot('after_hero_fall')
        R.check(not end and steps + wraps >= 3, f'the hero fell, the battle goes on (3,000 frames; turn-order index {t0} -> {t1}; '
                f'{steps} steps on and {wraps} new turns seen; scene {R.scene()})')
    # (1 Dec 2026) every party unit AI-led first, the leader included: auto() skips units at 0 HP, so a leader zeroed during his
    # own turn (pdf9_nohero: he is the highest id and the first to act) waited for input and the defeat never came
    auto(); R.run(60)
    h.write(CHARS + 0xB0 * lead + 0x82, bytes(2))
    R.say(f'SYNTHETIC: the leader {R.name(lead)} HP set to 0 (standing in for his fall)')
    end, seen = lost_hub(a.frames * 2)
    R.shot('after_defeat')
    R.check(end, f'the leader fell: the battle lost, back at the hub (scene {R.scene()}; seen {sorted(seen)})')
    R.check(h.read(R.gs() + 0x100, 1)[0] == 0, f'the hub leader (game state +0x100) is 0 again: {h.read(R.gs() + 0x100, 1)[0]}')
    for f in range(1200):
        R.run(1, ('B',) if f % 40 in range(20, 24) else ())
    R.shot('hub_again')
    R.say(f'the hub after the defeat: scene {R.scene()} (screenshot hub_again)')
    R.check(R.up(), f'the hub is up after the defeat: its member selection is open again (scene {R.scene()})')
    return done()


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('image'); ap.add_argument('out'); ap.add_argument('--save', required=True)
    ap.add_argument('--keep', type=int, default=3); ap.add_argument('--defeat', action='store_true')
    ap.add_argument('--picker-only', action='store_true', help='the screen only; the leader expected unchanged (the switch '
                    'sets it at the deployment)')
    ap.add_argument('--restore-leader', action='store_true', help='SYNTHETIC: game state +0x100 back to 0 when the battle '
                    'asks for the hub (what X007 does at a PD battle\'s end with the switch)')
    ap.add_argument('--final', action='store_true', help='the built PD Standalone with RESERVES_ALWAYS (27 Nov 2026, O139, round 45 '
                    'RA2 / RA6): the leader is set at the deployment (x012_battle_deploy: the highest id deployed) and put back to 0 at '
                    'the battle end (x007_battle), the intro line (message 0xA93 + ...) watched through the message variable '
                    '0x06023B04 (said: it moves on by one; left out: it stays), and a battle lost by the leader only')
    ap.add_argument('--with-hero', action='store_true', help='--final: the save own team kept (the hero among it); the hero '
                    'HP set to 0 after the intro (SYNTHETIC; he is not the leader): the battle goes on; then then the leader: lost')
    ap.add_argument('--bprep', help='--final: the build battle preparation folder (_BPREP.BIN, bprep.map): the screen VDP2 '
                    'registers, CRAM and bitmap checked against its picture (BATTLE_PREP on)')
    ap.add_argument('--frames', type=int, default=6000)
    ap.add_argument('--expect-screen', action='store_true', help='BP11: the screen must open before the battle (the force has more members than slots)')
    ap.add_argument('--install', nargs=2, metavar=('NEW', 'OLD'), help='SYNTHETIC: once the image has loaded the X026 file '
                    'OLD at 0x06078000 (the hub, before its member selection), NEW written over it in RAM (a switch-on build '
                    'of the PD X026 tried on an image built without the switch)')
    a = ap.parse_args()
    if os.path.isdir(a.image):                       # a build's output folder: its image
        a.image = sorted(glob.glob(os.path.join(a.image, '*.cue')))[0]
    R = Run(a)
    h = R.h

    def done():
        open(os.path.join(a.out, 'report.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(R.lines) + '\n')
        h.close()
        return 1 if R.fails else 0
    # power-on to the hub (Work/pdstand/proof_2026-11-17/proof.sh), then confirm until the member selection is up
    R.run(1000)
    for _ in range(5): R.tap('START', 236)
    R.run(120); R.shot('mode_select')
    R.tap('RIGHT', 16); R.tap('RIGHT', 16); R.tap('B', 596)
    R.say(f'the hub: scene {R.scene()}'); R.shot('hub')
    new = old = None
    if a.install:
        new, old = (open(p_, 'rb').read() for p_ in a.install)
        R.sig = new[:64]                             # (not up until the installed module runs)
    for f in range(2400):
        if R.up(): break
        if new is not None and h.read(0x06078000, 256) == old[:256] and h.read(0x06078000 + len(old) - 256, 256) == old[-256:]:
            h.write(0x06078000, new)
            h.write(CUR, bytes(8))                   # (leftovers there: up() waits for x026_cursor_init's values)
            R.sig = new[:64]
            R.say(f'frame {f} after the hub: SYNTHETIC: the image\'s X026 ({os.path.basename(a.install[1])}, loaded) replaced in '
                  f'RAM by {a.install[0]} ({len(new)} bytes): the switch-on picker on an image built without the switch')
            new = None
        R.run(1, ('B',) if f % 50 in range(0, 4) else ())
    else:
        R.shot('no_screen'); R.check(False, 'the member selection never came up'); return done()
    if new is not None: R.check(False, 'the image\'s X026 was not seen loaded before the member selection: nothing installed')
    R.run(60); R.shot('selection')
    s = R.screen()
    act = [i for i in range(60) if R.nib(i) == 1]
    lead0 = h.read(R.gs() + 0x100, 1)[0]
    R.say(f'the member selection: chosen {s["n"]} {s["chosen"]}; roster page {s["page"]} of {s["pages"]}: {s["roster"]}; '
          f'leader (game state +0x100) {lead0}')
    R.check(s['hero_cell'] == (-1, -1), f'no locked hero cell (HERO_CELL {s["hero_cell"]})')
    R.check([x for x in s['chosen'] if x >= 0] == act and s['n'] == len(act) <= 12,
            f'the chosen cells are the active force in id order ({len(act)}: {", ".join(R.name(i) for i in act)})')
    R.check(s['roster'][0] == 0 and s['flags'][0] in (0, 1), f'the hero (0) is the roster\'s first cell (flag {s["flags"][0]})')
    if a.with_hero:
        R.check(0 in act, f'the hero (0) is in the team: {", ".join(R.name(i) for i in act)}')
        team = list(act)
        R.tap('A', 60)
        for f in range(300):
            if not R.up(): break
            R.run(1)
        R.shot('closed')
        return deploy(R, a, team, h.read(R.gs() + 0x100, 1)[0], done)
    # out: the first chosen cell until one is left, then once more
    R.move_to(0, 0)
    for k in range(14):
        n = R.screen()['n']
        if n <= 1: break
        R.move_to(0, 0)
        R.tap('B', 20)
        s2 = R.screen()
        if s2['n'] != n - 1: R.check(False, f'confirm on the first chosen cell took nobody out ({n} -> {s2["n"]})'); break
    s = R.screen()
    last = next(x for x in s['chosen'] if x >= 0)
    R.shot('one_left')
    R.check(s['n'] == 1 and R.nib(0) == 9, f'taken out one by one down to {R.name(last)}; the hero\'s nibble {R.nib(0):#x} (reserve)')
    R.move_to(0, 0); R.tap('B', 20)
    s = R.screen()
    R.check(s['n'] == 1 and s['chosen'][0] == last and R.nib(last) == 1, f'the last member stays (confirm refused): {s["chosen"][0]}')
    # --keep roster members (not the hero) chosen again: the first page's cells after the hero's
    picked = []
    for k in range(1, 9):
        if len(picked) >= a.keep: break
        s = R.screen()
        id_ = s['roster'][k]
        if id_ < 0 or s['flags'][id_] != 0 or id_ == 0: continue
        R.move_to(4 + k % 3, k // 3)
        R.tap('B', 20)
        s2 = R.screen()
        if s2['flags'][id_] == 1: picked.append(id_)
    team = sorted([last] + picked)
    s = R.screen()
    R.shot('team')
    R.check(sorted(x for x in s['chosen'] if x >= 0) == team and all(R.nib(i) == 1 for i in team) and 0 not in team,
            f'the team without the hero: {", ".join(R.name(i) for i in team)}')
    # cancel: the screen closes, the leader set
    R.tap('A', 60)
    for f in range(300):
        if not R.up(): break
        R.run(1)
    lead = h.read(R.gs() + 0x100, 1)[0]
    if a.picker_only:
        # the switch's picker sets no leader (x012_battle_deploy does, at the battle's deployment: the hub's field would load
        # +0x100's map sprite, which the PD's disc has only for the hero)
        R.check(lead == lead0, f'game state +0x100 unchanged by the screen ({lead}); the battle sets the highest id deployed')
        R.shot('closed')
        return done()
    if not a.final: R.check(lead == max(team), f'game state +0x100 (the leader) is the highest id chosen: {R.name(lead)}')
    R.shot('closed')
    if a.final: return deploy(R, a, team, lead, done)
    # the hub's question: yes; the battle. The characters' +0x99 (on the field) still hold the imported save's values: cleared,
    # as x012_battle_deploy clears them before it deploys
    for i in range(60): h.write(CHARS + 0xB0 * i + 0x99, bytes(1))
    on = []
    for f in range(a.frames):
        sc = R.scene()
        on = [i for i in range(60) if h.read(CHARS + 0xB0 * i + 0x99, 1)[0]]
        if sc and sc[0] != 0x17 and on: break
        R.run(1, ('B',) if f % 40 in range(20, 24) else ())
    else:
        R.shot('no_battle'); R.check(False, f'no deployment seen (scene {R.scene()})'); return done()
    R.say(f'frame {f}: scene {R.scene()}, deployed {", ".join(R.name(i) for i in on)}')
    R.check(sorted(on) == team, 'the deployed characters are the team')
    R.check(lead in on and 0 not in on, f'the leader {lead} deployed, the hero (0) not')
    for k in range(6):
        R.run(150); R.shot(f'intro_{k}')
    g = R.gs()
    R.say(f'after 900 frames: scene {R.scene()}, game state +0x100 {h.read(g + 0x100, 1)[0]}, battle {h.r16(g + 0x18):#x}')
    if a.defeat:
        h.write(CHARS + 0xB0 * lead + 0x82, bytes(2))
        R.say(f'SYNTHETIC: the leader {R.name(lead)}\'s HP set to 0 (standing in for his fall)')
        seen, restored = set(), False
        for f in range(a.frames * 2):
            sc = R.scene()
            if sc: seen.add(sc[0])
            if a.restore_leader and sc and sc[0] == 0x17 and not restored:
                R.say(f'frame {f}: the hub asked for (game state +0x100 {h.read(R.gs() + 0x100, 1)[0]}): SYNTHETIC: +0x100 set to 0 '
                      f'(standing in for X007\'s restore at the battle\'s end)')
                h.write(R.gs() + 0x100, bytes(1)); restored = True
            if sc and sc[0] == 0x17 and f > 300: break
            R.run(1, ('B',) if f % 30 in range(15, 19) else ())
        R.shot('after_defeat')
        R.check(R.scene() and R.scene()[0] == 0x17, f'the battle lost, back at the hub (scene {R.scene()}; seen {sorted(seen)})')
        if not a.restore_leader: R.check(h.read(R.gs() + 0x100, 1)[0] == lead, f'the leader is still {lead}')
        for f in range(1200):
            R.run(1, ('B',) if f % 40 in range(20, 24) else ())
        R.shot('hub_again')
        R.say(f'the hub after the defeat: scene {R.scene()} (screenshot hub_again)')
    return done()


if __name__ == '__main__':
    sys.exit(main())
