"""The Synchronology's scripted chronological run (docs/SYNC_BATTLES.md "Phase 1"): an AI-led run of the all-in-one
Definitive built with the Synchronology (banks_build.py BANKS_SYNC=1) through the switch table, checking every switch.

    python -I emu/sync_run.py IMAGE OUT_DIR --layer-map BANKS_MAP_H [--table JSON] [--frames 2000000] [--ai 5000]
                              [--control 300] [--stuck 6000] [--states] [--from STATE --done N]

IMAGE: the image prefix (IMAGE.cue); --layer-map: the image's layer map (its build's banks/layer/ALL/banks_map.h: the
campaign block's address, BANKSYM_bank_campaign). Power-on, Start at the title, the Campaign select's Synchronology (the
top entry), Gabriel's room (B taps, Start for the name entry's Done, No to the debug-mode questions), the cut's new game.
Then, as emu/story_run.py plays a scenario:
- cutscenes and dialogue: confirm tapped every 40 frames;
- battles (the scene row's battle id, game state +0x18): the player's units on AI (record +0x96); after --ai frames
  without the battle ending, every enemy on the field drops to 0 HP (a forced win);
- when the player has control (the field menu opened on a confirm tap, no new message for --control frames) or nothing
  moves for --stuck frames, the next switch of the table guides the run (debug aids, as story_run's forced moves, each
  logged): its stretch's battles not played yet first (a forced move to the battle's row), then its scene (`from`),
  then its move (`to`, through one of the scene's own warps rewritten, else X002's mode 999), so the layer sees the move.
At every switch (a done bit of the campaign block set) it checks, against the table and the campaign block as the
frame before the switch left it: which switch fired (the order), the bank entered, its scene and entry (its resume
point, or its new game's start), the leaving bank's resume point (the move's target), the controlled force, leader and
scenario bytes, the gold (the entering force's own store, or its new game's), the leaving force's gold saved, the story
flags (the entering bank's own slot, the shared flags carried), the leaving bank's flags saved, the entering force's
members (as it left them; a first entry: its new game's members joined). Writes OUT_DIR/sync_run.md (each switch: frame,
how it was reached, the checks) and a log; --states: a state after every switch (OUT_DIR/states), --from STATE --done N
goes on from one (N switches done). The run stops at a fault, at a failed check, or when no switch comes for --give-up
frames; the report says how far it got and the first failure.

Phase 2 (26 Nov 2026, docs/SYNC_BATTLES.md "Phase 2"): at a switch whose table entry has a line cut (`cut`), the leaving
scene's message counter (its next line, not shown) and the campaign's cut mark are checked; when a cutscene runs unseen to
a message (X022's skip flag 0x06023AF8 above 0) and is shown again, the message it is shown from must be the last cut's
`first` (a report table, a screenshot 90 frames on). A cut with one half (27 Nov 2026, the switching point: `next` alone,
the leaving scene's own end after its cut line; `first` alone, the entering scene's skip) has no mark: an out half alone
checks the mark untouched. A line cut runs only from its scene's own event: with no --event the run takes DEFAULT_EVENTS
(15 Dec 2026; the steps for the 53-switch table), so a plain run from power-on plays the cuts. After every switch the
first line shown (the message counter's first change with no skip running) is logged and tabled. A switch with target "scene" goes to that set place. --kill-first
BANK:ROW:ID,ID (SYNTHETIC, as every forced win): that battle's first forced win drops those units alone once they all
stand (a battle's bosses: the rest is the game's own), logging when every other enemy has fallen by the game's rules.

--cards (25 Nov 2026, playtest P8): every chapter title card the run passes (lib_town3.c sc_title_card: flag 0x113 set
while it shows) is identified from VDP1 memory: its stile (a 288 x 96 picture, 0xD800 bytes) searched for among the
stiles of each disc's STTL1.SPR (S1, S2, S3, PD; stile n at n * 0xD800). The report lists each card with its bank and
scene and whose card it is.

Phase 3 (27 Nov 2026, docs/SYNC_BATTLES.md "Phase 3", the waterfall's split battles): a switch with `hold` (the leaving
bank comes back there, banks.h BANK_TR_HOLD) checks that resume point; the guide never forces its move (its cut is the
game's: a battle's or a scene's own code). The split watch: every continuation record written (split.h: the home
0x060C6D4C, the second place 0x06001000; byte 0 version 2, +4 the battle id) is logged with the battle's unit tables, round
and turn order of that frame; when the battle comes back and its record is applied (the record gone, flag 0x109 set in that
battle's row), every present unit's 41 kept record bytes, the round and the turn order are compared with those of the cut
(a table in the report). A skip to message 0x7FFF is an unseen run to a code point (a cut's out half, or a cut-in that its
scene ends itself): logged, not checked against `first`. --split-aids (SYNTHETIC, like the forced wins) moves the
waterfall's battles to their scenes when the AI-led force has not got there (22 Dec 2026, wfp1: by the battle's own flags,
not by the due cut, so the whole battles of an old save's path get them too): S1 battle B15 (bank 1 row 20) before its
ambush (flag 0x280 clear), unit 0 (Synbios) set on cell (18, 19) in region 3 (its arrival test, X1BTL115 hook 22); before
its bridge scene (0x281 clear) flag 0x282 (a force member on the middle of the bridge, which slot 8 sets); S2 battle B10
(bank 2 row 16) before part C (0x856 clear) flags 0x213 (region 3: part B) and, after part B, 0x217 (region 7: part C, a
round later); each --aid-after frames into the battle (default 1,500), again every 3,000; no forced win in these battles
before their scenes have played.

(22 Dec 2026, wfp1) The waterfall's ends (the table's `ends`, out of the chain like the retry: E1 B10 won first, E1' B15
won first, one done bit; E2' B10 won after B15): a new done bit that is an end armed for the bank that played is checked as
that end's switch and leaves the next one of the chain as it was; the guide's due switch is the armed end of the playing
bank when there is one (after W4 the bank that is not the chain's next one plays its battle to its end).

(22 Dec 2026, wfp2) The waterfall's alternation (the table's `alternation`, out of the chain: A1 out of S1's B15, A2 out of
S2's B10, at each round's end from W4 until one battle is won; X007 x007_split_alt, X039's x039_split_alt until 22 Dec 2026): a new done bit that is an alternation
switch is checked as a switch (every check above: the bank, its resume point, the held one, the forces, gold and flags) and
leaves the chain's next as it was; X039 clears both alternation bits before its move (not a retry). Each one's record (the
round's end) starts a measure: the switch's frame, the frames whose picture is black (picture_level under 3) and the frame
the other battle is lit again for 30 frames (a table in the report), with pictures of the first --alt-shots each way. No
forced win in the two battles while they alternate, but --first-win BANK:ROW:N's (SYNTHETIC: which battle is won first).
The triggers inside them (TRIG: the ambush, the bridge, part B's and part C's flags) are logged at their first rise with
the scene, the round and the record waiting in the home.

(22 Dec 2026, wfp3: phase 3 of the owner's new order, WO3 B, WO6 A, WO9 A) The restart: a leader falls while both battles
are on (X007's defeat hook, sync_fall.h sync_fall_retry): no done bit changes (the retry switch's own bit 53 cleared and its
arming bit set by B10's hook are taken as its arming), the restart's mark (the retry's + 1) set, the home given the restart
copy (split.h SPLIT_RST 0x06001640, taken at B15's resume after W4: watched here, its tables kept), S2 at 16.0; a RESTART row
checks the home against the copy, the second place and the arming byte cleared, S2's resume point, the bits; at B15's next
set-up (the mark taken by its slot 16) both forces' living members at their maximum HP and MP. The split watch then compares
B15's application with the copy's tables, B10 starts fresh, and the triggers are logged again. --force-loss's 4th field: the
alternation switches done first (-1: no record needed, FRAMES into the battle: a fall before the ambush). --egress
BANK:ROW:N (SYNTHETIC): once N alternation switches are done, at a combat scene's end in that battle the action's kind
written 97 (X007's own Egress path, result 62); the guide goes back into the battle. --old-save FRAMES: done bits that come
with no switch in the first FRAMES frames (WO9 A: an old save's bits read in this order by B15's or B10's slot 16) are a
conversion, not a switch; the restart's pictures (the "has fallen" window, the restart's and the return's first lit frames).

(27 Nov 2026, sync5) The waterfall's fallback and retry (docs/SYNC_BATTLES.md "Phase 3"): a switch armed early (the table's
`armed_with`: S1 97 -> 128 after battle B15 won before its ambush) is taken as the switch that fired when it comes before
the due one, and the chain goes on after it; done bits cleared (a resumed waterfall battle lost: its defeat hook,
decomp/include/sync_fall.h) make the group's first switch the next again (a "retry" row; the split watch's held records
forgotten); the table's `retry` switch (S2's B10 lost: its defeat exit into S1) is checked as a switch and leaves the next
one as it was. --force-win BANK:ROW (SYNTHETIC) lets that battle's forced wins end it before its cut; --force-loss
BANK:ROW (SYNTHETIC) sets its leader to 0 HP 600 frames after its record was applied (once)."""
import os, sys, re, json, struct, hashlib, argparse, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
# (1 Dec 2026) long runs read the image from memory (libretro_host SF3_CDCACHE: the core's CD read thread froze long runs
# during CD loading; b3g proofs and the nightly load check ran clean with it, the drive's timing unchanged); SF3_CDCACHE=0 opts out
os.environ.setdefault('SF3_CDCACHE', '1')
ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
from campsel_nav import CampselNav, CHOICE                 # noqa: E402
import crash_handlers                                       # noqa: E402
import npc_visit as NV                                      # noqa: E402  (wfd1) --msg-log: X003's typing (text_state)

GSP, TABLE, FLAGS, MSG = 0x0602A054, 0x06030260, 0x06030FA0, 0x06023B04
CHARS, MONS, FIELD_MENU, FIELD = 0x06033BE0, 0x0602BAA0, 0x060304BB, 0x0602A06C
WINDOWS, WIN_POOL = 0x0603BEC0, 0x0603AF7C                   # X003's window table (12 slots of 56 bytes) and its pool
EVENTS, UNIT_OBJS, WALK_BLOCKED = 0x06023AB0, 0x0605C5B0, 0x0605B0D8   # X008: the scene's event table (12 bytes each), the
# units' objects (+8 the facing), the frames the leader's walk has been blocked
CAMPSEL_ACT_SYNC = 0x30                                      # campsel.h: the list's Synchronology (main's value)
SYNC_DOWNS = 7                                               # the cursor starts on Scenario 1: seven DOWNs wrap to the top
FORCE = {0: 3, 1: 1, 2: 2}                                   # each bank's force (its file's first entry)
FIRST = {0: (7, 3, 3), 1: (0, 1, 1), 2: (20, 2, 2)}          # its first leader, scenario, force
NEW_GAME_JOINS = {0: (7, 31, 32, 40, 42), 1: (0,), 2: (20,)}
NG_GOLD = 500
DREAM_Q = (0x96F, 0x99F)                                     # Gabriel's debug-mode questions: answer No (story_run)
# the campaign block (banks.h BankCampaign without OPT_BANK_BATTLES, 2,636 bytes)
C_BANK, C_MODE, C_GAME, C_RESUME, C_DONE, C_BIND, C_STORY, C_STORE = 1, 2, 4, 20, 36, 52, 60, 1596
C_CUT = 58                                                   # (26 Nov 2026) the line cut's mark (banks.h `cut`)
SKIP = 0x06023AF8                                            # X022's skip flag: a cut's other half runs to its message
SKIP_CODE = 0x7FFF                                           # (phase 3) a skip to a message never reached: an unseen run to
                                                             # a code point (bank_ff_end) or to the cutscene's end
SPLIT_HOME, SPLIT_TMP2, SPLIT_ARM = 0x060C6D4C, 0x06001000, 0x060C738C   # split.h: the record's two places, the arming byte
SPLIT_RST = 0x06001640                                       # (22 Dec 2026, wfp3) split.h SPLIT_RST: the restart copy
ACTION = 0x0605DC00                                          # (wfp3) X007's action (+0 its kind: 97 Egress)
SPLIT_D = [0x01, 0x45, 0x47, 0x74, 0x75, 0x76, 0x77, 0x7C, 0x7D, 0x7E, 0x80, 0x81, 0x82, 0x83, 0x84, 0x96, 0x97, 0x98, 0x99,
           0x9A] + list(range(0x9B, 0xB0))                   # splitbtl.c SPLIT_D: the 41 record bytes a record keeps
# --split-aids (SYNTHETIC): (bank, battle row, the cut its switch makes) -> what moves the battle to the cut
# (22 Dec 2026, wfp1) by the battle's own flags: (bank, battle row) -> [(the flag that says it is done, the aid)]
SPLIT_AIDS = {(1, 20): [(0x280, 'cell'), (0x281, 0x282)], (2, 16): [(0x856, 'parts')]}
# (15 Dec 2026, r6sync) the --event steps a run takes when it is given none (--no-default-events: none). A line cut switch is
# made by the leaving scene's own code at its cut line, inside the scene's own event: the guide's forced move out of that
# scene skips the event, and the cut's checks fail by construction (S1_MEETING, switch 2: next line 0x9b0, mark 0, flag 0x432
# clear; the nightly 26 Nov, sy8_proof 30 Nov, r12_sync 13 Dec, r6runs' sync7 14 Dec, r6chk2's runs 15 Dec). These are the
# steps of the run that took the 53-switch table (data/sync/phase1_switches.json, 13 Dec 2026) through switches 2-16
# (flow2_sr12e, D:\SF3PC\scratch\r4\r12\sr12c.sh) and, last, the nightly's Lookover Tower exit (tools/nightly.py, 27 Nov).
# Each is taken once, in this order, at the first player control in that bank's scene (--event); each with the switch it
# leads to: a run --from a state with --done N takes only those of the switches after N (switch 10's chain would otherwise
# send a run from switch 10 or later, at Balsamo for switch 12's well, back through the inn)
DEFAULT_EVENTS = [
    (1, '2:47:exit:2'),                                      # S2 47's own exit to 48 (the guide's move otherwise)
    (2, '1:43:cell:2'),                                      # West Saraband's cell 2, the meeting (X1SARA3 f_0605E17C):
                                                             # its S1_MEETING cut leaves at the start
    (3, '2:49:cell:12'),                                     # the Imperial HQ's door, Campbell's 0x8FD
    (4, '1:51:exit:1'),                                      # central Saraband to East Saraband (52.3)
    (6, '1:52:exit:2'), (6, '1:53:exit:1'),                  # into the Republic's command building (53.1, the council on
                                                             # entering) and out through exit 1 (52.1)
    (8, '1:54:exit:2'),                                      # the Docking Pier's exit to battle B3
    (9, '2:56:exit:1'),                                      # the Imperial HQ's exit after the generals
    (10, '1:61:cell:2'), (10, '1:61:exit:1'), (10, '1:58:exit:4'),   # Balsamo's chain: the inn's cell 2 (the high priests),
    (10, '1:61:cell:2'), (10, '1:61:exit:1'), (10, '1:58:exit:2'),   # out, back in, cell 2 again (0x402), out, the building
    (10, '1:59:exit:2'), (10, '1:58:cell:15'),                       # under the roof, the roof's cell 15 (S1_OBRIGHT)
    (12, '1:58:exit:6'),                                     # Balsamo's well (9.1)
    (39, '1:134:exit:3'),                                    # Lookover Tower's exit 3 (the Great Wall)
]


def campaign_addr(path):
    m = re.search(r'BANKSYM_bank_campaign\s+0x([0-9A-Fa-f]+)', open(path, encoding='utf-8').read())
    if not m: sys.exit(f'{path}: no BANKSYM_bank_campaign')
    return int(m.group(1), 16)


def bits(bs):
    return [8 * i + k for i, b in enumerate(bs) for k in range(8) if b >> k & 1]


# (16 Dec 2026, sycl) the done bits from sync_cuts.h SYNC_CHAPTER_PEND up are the chapters' waiting start cards
# (sync_chapters.h), not switches: the switch checks count the bits below it only
_pend = re.search(r'#define SYNC_CHAPTER_PEND\s+(\d+)',
                  open(os.path.join(ROOT, 'decomp', 'include', 'sync_cuts.h'), encoding='utf-8').read())
DONE_TOP = int(_pend.group(1)) if _pend else 128


def done_bits(bs):
    """the switches done: the done bits below DONE_TOP"""
    return [k for k in bits(bs) if k < DONE_TOP]


class Snap:
    """what the checks need of one frame"""
    def __init__(self, h, camp):
        self.cb = h.read(camp, 2636)
        g = h.r32(GSP)
        self.ok = 0x06000000 <= g < 0x06100000
        self.gs = h.read(g, 0x120) if self.ok else bytes(0x120)
        self.flags = h.read(FLAGS, 0x200)
        self.bank = self.cb[C_BANK]
        self.done = done_bits(self.cb[C_DONE:C_DONE + 16])
        self.scene = struct.unpack_from('>HH', self.gs, 0x10)
        self.msg = h.r32(MSG)                                # the message counter (a cut's last line: the next one)
        self.cut = self.cb[C_CUT]
        self.gold = struct.unpack_from('>I', self.gs, 0x0C)[0]

    def story(self):                                         # flags 0x400-0xFFF: bytes 0x80-0x1FF
        return self.flags[0x80:0x200]

    def slot(self, b):
        return self.cb[C_STORY + 384 * b:C_STORY + 384 * (b + 1)]

    def store(self, s):
        return struct.unpack_from('>I', self.cb, C_STORE + 260 * s)[0]

    def resume(self, b):
        s1, e = struct.unpack_from('>HH', self.cb, C_RESUME + 4 * b)
        return (s1 - 1, e) if s1 else None

    def game(self, b):
        return tuple(self.cb[C_GAME + 4 * b:C_GAME + 4 * b + 3])

    def members(self, force):
        return sorted(k for k in range(60) if ((self.flags[k // 2] >> (4 if k & 1 else 0)) & 7) == force)


PREP_TABLE = 0x0607BF00                                      # BPREP_BASE + BPREP_CODE_BYTES - 0x100 (battle_prep.h): 'BPRP'
CARD_FLAG, STILE = 0x113, 0xD800                             # sc_title_card's flag; a stile's size


def stiles():
    """{(disc, n): stile n of that disc's STTL1.SPR} (the player's discs, tools/text/x5lib.DISCS)"""
    for p in ('disc', 'text'):
        q = os.path.join(ROOT, 'tools', p)
        if q not in sys.path: sys.path.insert(0, q)
    import x5lib
    from iso import Iso
    out = {}
    for tag in ('S1', 'S2', 'S3', 'PD'):
        try:
            iso = Iso(x5lib.DISCS[tag])
            e = next(e for e in iso.walk() if e['name'] == 'STTL1.SPR')
            d = iso.read(e['lba'], e['size'])
        except Exception:
            continue
        for n in range(1, len(d) // STILE):
            out[tag, n] = d[n * STILE:(n + 1) * STILE]
    return out


def card_of(vram, known):
    """whose stile is in VDP1 memory: [(disc, n)] (a stile two discs share lists both)"""
    return [k for k, v in known.items() if v.strip(b'\0') and vram.find(v) >= 0]


def shared_mask(flags):
    m = bytearray(384)
    for f in flags:
        f = int(f, 16) - 0x400
        m[f >> 3] |= 1 << (f & 7)
    return bytes(m)


def picture_level(fr0, pixfmt):
    """(22 Dec 2026, wfp1; helper wfs3's) the picture's level: the mean of max(R, G, B) over every 4th pixel of every 4th
    line, and the share of those above 24 (0 to 1)"""
    data, w, hh, pitch = fr0
    tot = n = lit = 0
    if pixfmt == 1:                                          # XRGB8888, little-endian B, G, R, X
        for y in range(0, hh, 4):
            row = data[y * pitch:y * pitch + w * 4]
            mx = list(map(max, row[2::16], row[1::16], row[0::16]))
            tot += sum(mx); n += len(mx); lit += sum(1 for v in mx if v > 24)
    else:
        for y in range(0, hh, 4):
            px = struct.unpack_from('<%dH' % w, data, y * pitch)[::4]
            if pixfmt == 2: mx = [max((p >> 11) << 3, ((p >> 5) & 63) << 2, (p & 31) << 3) for p in px]
            else: mx = [max(((p >> 10) & 31) << 3, ((p >> 5) & 31) << 3, (p & 31) << 3) for p in px]
            tot += sum(mx); n += len(mx); lit += sum(1 for v in mx if v > 24)
    return (tot / n, lit / n) if n else (-1.0, -1.0)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('image'); ap.add_argument('out')
    ap.add_argument('--layer-map', required=True)
    ap.add_argument('--table', default=os.path.join(ROOT, 'data', 'sync', 'phase1_switches.json'))
    ap.add_argument('--frames', type=int, default=2000000)
    ap.add_argument('--ai', type=int, default=5000, help='frames of a battle before a forced win')
    ap.add_argument('--control', type=int, default=300, help='frames of player control before the guide moves on')
    ap.add_argument('--stuck', type=int, default=6000, help='frames with nothing new before the guide moves on')
    ap.add_argument('--film', type=int, default=45000, help='frames a changing picture alone (a film, an ending) holds the '
                    'guide back')
    ap.add_argument('--give-up', type=int, default=150000, help='frames without a switch before the run stops')
    ap.add_argument('--until', type=int, default=0, help='stop once this many switches are done (0: the whole table)')
    ap.add_argument('--until-tail', type=int, default=6000, help='--until: frames played on after the last switch')
    ap.add_argument('--states', action='store_true')
    ap.add_argument('--save-at', type=int, action='append', default=[], help='a state saved at this frame (OUT_DIR/at_FRAME.state), repeatable')
    ap.add_argument('--from', dest='start', help='a state to go on from (--done: the switches done in it)')
    ap.add_argument('--done', type=int, default=0)
    ap.add_argument('--move-now', action='store_true', help='SYNTHETIC, with --from in a field: the due switch\'s move '
                    'made at once (the layer\'s last scene set to its scene, the request to its target), for a switch whose '
                    'scene cannot end on the image (S2\'s epilogue, 194)')
    ap.add_argument('--battles-fought', action='store_true', help='with --from: the due switch\'s battles taken as fought '
                    '(a state past them; the guide goes to its move)')
    ap.add_argument('--ghost-slots', action='store_true', help='SYNTHETIC: after the start and every switch, a load slot '
                    'with no file but sectors left is freed (what the layer does since 0d88ee1, for images built before it)')
    ap.add_argument('--hotfix', action='append', default=[], metavar='ADDR=HEX', help='SYNTHETIC: bytes written over the '
                    'image code after the --from state is loaded (a layer fix tried before the image is rebuilt with it)')
    ap.add_argument('--prep-watch', action='store_true', help='O164: log every load of the battle preparation overlay (its table BPRP at 0x0607BF00) with the battle, flag 0x109; while it is up Start then A are pressed to leave it')
    ap.add_argument('--cards-dense', action='store_true', help='with --cards (O165 b): each card also sampled 10-240 frames after its flag rose')
    ap.add_argument('--cards', action='store_true', help='identify every chapter title card shown (its stile in VDP1 '
                    'memory against each disc\'s STTL1.SPR)')
    ap.add_argument('--event', action='append', default=[], metavar='BANK:SCENE:cell|exit:N', help='with the player in '
                    'control in that bank\'s scene, before the guide\'s moves: the scene\'s own step-on event of cell N '
                    '(the leader\'s region word 0) or its exit N (word 1), once each, in the order given (the game\'s own '
                    'cutscene and exit instead of a forced move); with none given, DEFAULT_EVENTS')
    ap.add_argument('--no-default-events', action='store_true', help='(15 Dec 2026) with no --event, no steps either (every '
                    'switch by the guide\'s forced moves: a line cut switch then fails its checks, its scene\'s event never ran)')
    ap.add_argument('--kill-first', action='append', default=[], metavar='BANK:ROW:ID,ID', help='SYNTHETIC like every forced '
                    'win: in that bank\'s battle row the first forced win drops those units alone (a battle\'s bosses: what '
                    'the game does when they are down is then its own), the later ones every enemy')
    ap.add_argument('--kill-in-action', action='store_true', help='SYNTHETIC: with --kill-first, the units fall while a combat '
                    'scene runs (0x0601621C set by X014), rewritten every frame until it ends, not by a bare memory write: '
                    'the game then runs its own order, the action, slot 8 (after-action hook), the next turn\'s win check '
                    '(x007_battle)')
    ap.add_argument('--battle-exit', action='append', default=[], metavar='BANK:ROW:SCENE.ENTRY', help='SYNTHETIC like every '
                    'forced win: in that bank\'s battle row each forced win also sets the game state\'s scene and entry to '
                    'SCENE.ENTRY, the battle\'s victory exit (27 Nov 2026: S2\'s battle B5, row 11, restarts itself at any end '
                    'with the scene left at 11; OPEN_ISSUES)')
    ap.add_argument('--split-aids', action='store_true', help='SYNTHETIC: the waterfall\'s battles moved to their cut points '
                    '(the docstring\'s Phase 3); no forced win in them before their cut')
    ap.add_argument('--aid-after', type=int, default=1500, help='--split-aids: frames into the battle before the first aid')
    ap.add_argument('--quick-win', action='append', default=[], metavar='BANK:ROW:N', help='SYNTHETIC: in that bank\'s battle '
                    'row, once N switches are done, the forced wins from 600 frames into the battle (the AI-led force loses '
                    'S1 B15\'s third part, resumed at the HP of its bridge cut: 1:20:27)')
    ap.add_argument('--msg-log', action='store_true', help='log every change of the message counter (0x06023B04) with '
                    'X022\'s skip flag: which lines were shown and which run unseen; "X had no text typed" when X003 typed '
                    'nothing while the counter held X (a line the scene stepped over); also during --until-tail (wfd1)')
    ap.add_argument('--msg-shot', action='append', default=[], metavar='[BANK:]HEX', help='--msg-log: a screenshot when the counter '
                    'becomes this message (C id); (22 Dec 2026, wfp1) BANK: only in that bank (S1\'s and S2\'s C ids overlap)')
    ap.add_argument('--via', action='append', default=[], metavar='BANK:SCENE', help='(28 Nov 2026) SYNTHETIC: before the guide '
                    'moves to the due switch\'s scene it moves to this scene first (once, in the order given), so a scene the '
                    'forced moves skip is on screen (--scene-shot there)')
    ap.add_argument('--scene-shot', action='append', default=[], metavar='BANK:SCENE:AFTER:EVERY:COUNT', help='(28 Nov 2026) '
                    'screenshots in a scene: AFTER frames after the scene is up, then every EVERY frames, COUNT of them '
                    '(scene_BANK_SCENE_<frame>.png, the first with a state of its own); the map\'s texture animations\' '
                    'count and states (X006 0x0604873C, 0x06048750) are logged with each')
    ap.add_argument('--msg-shot-delay', type=int, default=0, help='--msg-shot: frames after the counter changes (the text is drawn a few frames after it)')
    ap.add_argument('--force-win', action='append', default=[], metavar='BANK:ROW', help='SYNTHETIC: in that bank\'s battle'
                    'row the forced wins as in any battle, the split aids off (a battle won before its cut: the fallback)')
    ap.add_argument('--egress', action='append', default=[], metavar='BANK:ROW:N', help='(22 Dec 2026, wfp3) SYNTHETIC: in that '
                    'bank\'s battle row, once N alternation switches are done, at a combat scene\'s end the action\'s kind (0x0605DC00) '
                    'written 97: X007 takes its own Egress path (result 62, slot 11); once, then the guide goes back into the battle')
    ap.add_argument('--old-save', type=int, default=0, metavar='FRAMES', help='(22 Dec 2026, wfp3: WO9 A) done bits set with no '
                    'switch in the first FRAMES frames: an old save\'s bits read in this order (B15\'s or B10\'s slot 16), not a switch')
    ap.add_argument('--end-after', type=int, default=0, metavar='N', help='(wfp3) N frames after every --force-loss and --egress '
                    'has been used and its battle is back (the restart\'s set-up, the return), the run stops (as --until)')
    ap.add_argument('--force-loss', action='append', default=[], metavar='BANK:ROW[:FRAMES[:NALT]]', help='SYNTHETIC: in that bank\'s '
                    'battle row, FRAMES (default 600) after its record was applied (a split battle resumed), its leader to 0 HP '
                    'once (the battle lost: the waterfall\'s retry). (28 Nov 2026) A small FRAMES puts it before the first turn '
                    'X007 checks: a turn already under way can reach the battle\'s next cut first (sync5_lossA3). (wfp3) NALT: '
                    'only once that many alternation switches are done; -1: no record needed, FRAMES into the battle')
    ap.add_argument('--luma', metavar='[BANK:]HEX:N', help='(28 Nov 2026) from the message counter becoming HEX (C id), for N '
                    'frames: the picture\'s mean level every 4 frames (a fade shows as steps, a cut to black as one jump); '
                    '(22 Dec 2026, wfp1) BANK: only in that bank')
    ap.add_argument('--fade-csv', help='(22 Dec 2026, wfp1; wfs3\'s sync_run copy\'s) every frame while --fade-scene is on screen, '
                    'to this CSV: bank, scene, message counter, skip flag, text window, 1ST\'s fade state, SGL\'s TV mode image, '
                    'the picture\'s level and the share of lit pixels')
    ap.add_argument('--fade-scene', metavar='BANK:SCENE', help='--fade-csv: the scene whose frames are written (and 300 after it)')
    ap.add_argument('--fade-shots', action='store_true', help='with --fade-csv: a picture when the picture goes dark or comes back '
                    '(at most 400)')
    ap.add_argument('--first-win', metavar='BANK:ROW:N', help='(22 Dec 2026, wfp2) SYNTHETIC like every forced win: while the '
                    'waterfall\'s alternation is on (W4 done, neither battle won: the table\'s `alternation`), the forced wins '
                    'only in that bank\'s battle row, once N alternation switches are done and its --split-aids aids are '
                    'done, from 600 frames into its round; the other battle\'s wait for the end (it then plays alone, its '
                    'forced wins as in any battle). Without it, no forced win in the two battles while they alternate')
    ap.add_argument('--switch-black', action='store_true', help='(22 Dec 2026, wfp5: phase 5, the faster switches) every switch '
                    '(the chain, the ends, the retry, the alternation): from the frame its done bit is seen, the frames whose '
                    'picture is black (level under 3) until the picture is lit for 30 frames (or 6,000 frames), and slot 0\'s music '
                    'id (1ST 0x06023850) at each change until 600 frames after that: the song\'s start against the fade-in; the '
                    'SEQ group (0x0602831C) at each change: a SEQ read (T7); a table in the report, a SWBLACK line in the log')
    ap.add_argument('--alt-shots', type=int, default=2, help='(wfp2) pictures (the round\'s end, the black, the other battle '
                    'lit) of the first N alternation switches each way, and their states with --states')
    ap.add_argument('--song-log', action='store_true', help='(22 Dec 2026, wfw1: WP2 B / WP2r A) every music request 1ST queues '
                    '(its music queue, 0x06023880: ids up to 0xFF, the songs and the commands 0xF0-0xFF and 0), every change of '
                    'slot 0\'s music id (0x06023850) and of the SEQ group loaded (0x0602831C), with the frame, bank and scene: a '
                    'SONG line in the log each, and the run\'s song table in the report')
    ap.add_argument('--vol-log', action='store_true', help='(22 Dec 2026, wfw1: the owner\'s note of 22 Dec, 0x19 not faded at '
                    'the waterfall\'s switches) the music\'s level as the sound CPU has it, from sound RAM in a state taken every 2 '
                    'frames while a switch\'s measure is open (--switch-black\'s window, the alternation\'s round end to the other '
                    'battle lit), else every 8: the 68000 driver\'s song player 0 (sound RAM 0x9900: +0x40 its fade step, +0x42 '
                    'the target, +0x48 the level, +0x4C paused) with its state byte (0x780), player 1\'s level and state byte '
                    '(jingles, Unbroken Music\'s combat songs) with its id (1ST\'s SND_CUR(1), 0x06023854) and the chip\'s master volume (SCSP MVOL): a VOL line at each '
                    'change but the level\'s, and at the level\'s when no fade runs or every 8 levels of a fade')
    ap.add_argument('--combat-log', action='store_true', help='(22 Dec 2026, 19:06, wfw1: the lead\'s question on wfw1_p15_wc2\'s '
                    'fall) each combat scene in a battle (0x0601621C not 0): the attacker (the word 0x06087E84, a unit id below '
                    '0x200) and every unit record whose HP, MP or status bytes changed from the scene\'s start to its end, with its '
                    'level, maximum HP and MP, base and current attack, defence and agility: a COMBAT line each')
    ap.add_argument('--rc-log', action='store_true', help='(22 Dec 2026, 19:06, wfw1: the same question) every read the RAM '
                    'cartridge\'s cache serves (a 1ST read record whose +28 names a cache entry, ramcart_cache.h rc_cb_lookup), '
                    'checked when it is first seen: the entry\'s key against the file\'s entry in GFS\'s directory table now, and the '
                    'entry\'s bytes on the cartridge (from a state) against the image\'s track 1 at the key\'s disc address and offset: '
                    'an RCHIT line each, and a count against the cache\'s own hit counter at the end')
    ap.add_argument('--f0', type=int, default=0, metavar='N', help='(22 Dec 2026, 19:06, wfw1) the run\'s frame count starts at N: '
                    'a --from state an earlier run saved at its frame N, replayed with that run\'s frame-timed steps (each 300th frame ...) '
                    'at the same frames; --frames counts from 0 as before')
    ap.add_argument('--cart', choices=('none', '4mb'), default='none')
    ap.add_argument('--colours', metavar='B:C,..', help='(pwc1, 10 Dec 2026) the build\'s start window colours by bank (0 S3, 1 S1, 2 S2, 3 PD): at every switch the entering bank\'s '
                    'colour (game state +0xF5) must be its start colour on a first entry, else the one it had when left; the cut\'s start too')
    ap.add_argument('--poke-colour', metavar='BANK:N', help='(pwc1/pwc2) SYNTHETIC: once the cut is in that bank, 1,500 frames on, +0xF5 written N (and +0xF6 brightness, +0xF9 transparency written 3 and 5 more / less than they were: PWC2), as the options menu writes them (that bank\'s settings are then those when it is left)')
    ap.add_argument('--old-boot', action='store_true', help='the boot before the one Gabriel room (images built before 28 Nov 2026)')
    ap.add_argument('--bypass-select', action='store_true', help='SYNTHETIC: the Campaign select\'s list skipped (the title\'s '
                    'call of it made to return "chosen", the choice byte written): the 23 Nov all-in-one images\' list takes '
                    'no choice')
    ap.add_argument('--mechanics', type=int, metavar='DOWNS', help='a check of the run itself on an all-in-one image without '
                    'the Synchronology: that many DOWN on the Campaign select (1: Scenario 2), the scenario\'s own game, no '
                    'switch expected (the guide still moves toward the first switch)')
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    from libretro_host import Host, PAD, POKE_CORE
    table = json.load(open(a.table, encoding='utf-8'))
    sws = table['switches']
    retry = (table.get('retry') or [None])[0]                # (27 Nov 2026) the waterfall's retry switch (out of the chain)
    ends = table.get('ends', [])                             # (22 Dec 2026, wfp1) the waterfall's ends (out of the chain)
    alts = table.get('alternation', [])                      # (22 Dec 2026, wfp2) the waterfall's alternation (out of the chain)
    alt_seq = {x['seq']: x for x in alts}
    alt_rows = {(x['bank_out'], x['from']): x for x in alts}  # its two battles: (bank, row)
    alt_both = retry['both'] if retry and alts else None     # W4's bit: the alternation armed
    alt_end = ends[0]['seq'] if ends and alts else None      # E1 / E1''s bit: one battle won, the alternation over
    first_win = tuple(int(x) for x in a.first_win.split(':')) if a.first_win else None
    force_win = {tuple(int(x) for x in v.split(':')) for v in a.force_win}
    force_loss = {tuple(int(x) for x in v.split(':')[:2]): 1 for v in a.force_loss}
    loss_after = {tuple(int(x) for x in v.split(':')[:2]): int(v.split(':')[2]) if v.count(':') > 1 else 600
                  for v in a.force_loss}
    loss_nalt = {tuple(int(x) for x in v.split(':')[:2]): int(v.split(':')[3]) if v.count(':') > 2 else 0
                 for v in a.force_loss}                      # (wfp3) the alternation switches first; -1: no record needed
    egress = {tuple(int(x) for x in v.split(':')[:2]): int(v.split(':')[2]) for v in a.egress}   # (wfp3) row -> N
    old_bit = table.get('old_parta')                         # (wfp3) WO9 A's done bit (no switch's)
    p3 = dict(conv=[], restarts=[], rst=None, rst_tabs=None, setup=None, egr=[], back=None, lit=None, end_at=None,
              in_cmb=False, fall_shots=[])               # (wfp3) phase 3's rows and state
    lost_at, again = [None], [None]                          # (28 Nov 2026) a forced loss: (bank, row, frame); a row to fight again
    lp_ = a.luma.split(':') if a.luma else []
    luma_bank = int(lp_.pop(0)) if len(lp_) == 3 else None   # (22 Dec 2026, wfp1) [BANK:]HEX:N
    luma_msg, luma_n = (int(lp_[0], 16), int(lp_[1])) if lp_ else (None, 0)
    luma_from = [None]
    quick_win = {tuple(int(x) for x in v.split(':')[:2]): int(v.split(':')[2]) for v in a.quick_win}
    shared = shared_mask(table['shared_flags'])
    # (dfc1, 16 Dec 2026) Difficulty Config: the layer leaves the flags' last five bytes, 0x1FB-0x1FF (flags 0xFD8-0xFFF, the Difficulty
    # page's values), out of its per-bank swap (banks.c BANK_KEEP_TAIL): one value for every scenario, so they are checked as shared
    # flags. The build record beside the image (IMAGE.sf3sync.json) says whether the image has the item
    try:
        rec_sw = {str(x).split('=')[0] for x in json.load(open(a.image + '.sf3sync.json', encoding='utf-8')).get('switches') or []}
    except (OSError, ValueError):
        rec_sw = set()
    keep_tail = 5 if 'DIFFICULTY_CONFIG' in rec_sw else 0
    if keep_tail: shared = shared[:384 - keep_tail] + b'\xff' * keep_tail
    camp = campaign_addr(a.layer_map)
    lmap = open(os.path.join(os.path.dirname(a.layer_map), 'layer.map'), encoding='utf-8').read()
    last_sym = int(re.search(r'^([0-9a-f]{8}) b _bank_last$', lmap, re.M).group(1), 16)   # the layer's last scene
    log = open(os.path.join(a.out, 'sync_run.log'), 'a' if a.start else 'w', encoding='utf-8')

    def say(t):
        print(t, flush=True); log.write(t + '\n'); log.flush()
    if keep_tail: say('# the image has Difficulty Config: flag bytes 0x1FB-0x1FF are checked as shared (banks.c BANK_KEEP_TAIL)')
    bram = tempfile.mkdtemp(prefix='bram_', dir=os.environ.get('TMP'))
    h = Host(core=POKE_CORE, saves=bram, options={'beetle_saturn_cart': {'none': 'None', '4mb': 'Extended RAM (4MB)'}[a.cart]})
    h.load_game(a.image + '.cue')
    f = a.f0                                                # (22 Dec 2026, wfw1) --f0: 0 unless asked

    def gs(): return h.r32(GSP)
    col_start = {int(x.split(':')[0]): int(x.split(':')[1]) for x in a.colours.split(',')} if a.colours else {}
    col_left, col_entered, poke = {}, set(), [None]
    if a.poke_colour: poke[0] = [int(x) for x in a.poke_colour.split(':')] + [0]       # bank, colour, frame it was written (0: not yet)

    def scene():
        g = gs()
        return (h.r16(g + 0x10), h.r16(g + 0x12)) if 0x06000000 <= g < 0x06100000 else (None, None)

    def battle_id():
        """the battle id of the scene's row in the active bank's table (X002 reads its rows through 0x06030260: +4)"""
        t, sc = h.r32(TABLE), scene()[0]
        return h.r16(t + 16 * sc + 4) if sc is not None and sc < 0x1C0 and 0x06000000 <= t < 0x06100000 else 0

    def pc():
        from state_patch import offsets
        st = h.state_bytes()
        if st[:7] == b'RASTATE':
            p = 8
            while p + 8 <= len(st):
                t_, ln = st[p:p + 4], struct.unpack('<I', st[p + 4:p + 8])[0]
                if t_ == b'MEM ': st = st[p + 8:p + 8 + ln]; break
                p += 8 + ((ln + 7) & ~7)
        o = offsets(st); ad, n = o[('SH2-M', 'PC')]
        return struct.unpack_from('<I', st, ad)[0]

    ev_given = a.event or ([] if a.no_default_events else [e for n, e in DEFAULT_EVENTS if n > (a.done if a.start else 0)])
    events = [[int(b), int(s), k, int(n), False] for b, s, k, n in (e.split(':') for e in ev_given)]
    if any(e[2] not in ('cell', 'exit') for e in events): sys.exit('--event: BANK:SCENE:cell|exit:N')
    if not a.event:
        say('# --event: ' + ('none (--no-default-events)' if a.no_default_events else
                             f'DEFAULT_EVENTS ({len(events)} steps' + (f', those after switch {a.done}' if a.start else '')
                             + ': ' + ' '.join(ev_given) + ')'))
    known = stiles() if a.cards else {}
    cards, card_up, card_shot, card_more, card_rise = [], [False], [None], [], [0]          # (frame, bank, scene, [(disc, n)]); flag 0x113 last frame
    if a.cards: say(f'# --cards: {len(known)} stiles of {sorted({k[0] for k in known})} STTL1.SPR')

    def card_sample(tag=''):
        import beetle
        p = os.path.join(bram, 'card.state')
        h.save_state(p)
        vram = beetle.be16_words(beetle.sections(p)['VDP1']['VRAM'])
        who = card_of(vram, known)
        g = h.r32(GSP)
        sc = (h.r16(g + 0x10), h.r16(g + 0x12)) if 0x06000000 <= g < 0x06100000 else None
        bk = h.read(camp + C_BANK, 1)[0]
        cards.append((f if not tag else f'{f}{tag}', bk, sc, who))
        say(f'  frame {f}{tag}: title card in bank {bk} scene {sc}: ' +
            (', '.join(f'{d} STTL1 stile {n}' for d, n in who) if who else 'no known stile in VDP1 memory'))

    def card_check():
        up = bool(h.read(FLAGS + (CARD_FLAG >> 3), 1)[0] >> (CARD_FLAG & 7) & 1)
        if up and not card_up[0]:
            card_sample()
            card_shot[0] = f + 45                        # (faded in by then: a picture for the report)
            if a.cards_dense:                            # (O165 b, 4 Dec 2026) the same card again at these frames after the flag rose
                card_rise[0] = f; card_more[:] = [f + d for d in (10, 20, 30, 45, 60, 90, 120, 180, 240)]
        if f in card_more:
            card_sample(f' (+{f - card_rise[0]})')
        if f == card_shot[0]:
            try: h.screenshot(os.path.join(a.out, f'card_{cards[-1][0]}.png'))
            except Exception: pass
        card_up[0] = up

    prep = {'on': False, 'since': None, 'rows': []}          # --prep-watch (O164): the battle preparation overlay's loads

    def prep_check():
        here = h.read(PREP_TABLE, 4) == b'BPRP'
        if here and not prep['on']:
            g = h.r32(GSP)
            sc = (h.r16(g + 0x10), h.r16(g + 0x12), h.r16(g + 0x18)) if 0x06000000 <= g < 0x06100000 else None
            f109 = h.read(FLAGS + (0x109 >> 3), 1)[0] >> (0x109 & 7) & 1
            prep['rows'].append((f, h.read(camp + C_BANK, 1)[0], sc, f109)); prep['since'] = f
            say(f'  frame {f}: the battle preparation overlay is loaded (bank {prep["rows"][-1][1]}, scene/entry/battle {sc}, flag 0x109 {f109})')
        if not here: prep['since'] = None
        prep['on'] = here

    # (22 Dec 2026, wfp1; helper wfs3's sync_run copy's --fade-csv, 21 Dec 2026) every frame of one scene: what the picture
    # shows and why: the message counter and X022's skip flag, the text window (npc_visit.text_state), 1ST's fade (FADE_CUR
    # r g b 0x06021938, FADE_STEP 0x0602193E, FADE_LEN 0x06021940, FADE_MODE 0x06023B18, FADE_DONE 0x06021971), SGL's TV mode
    # image (0x060FFCC0: bit 15 the display on) and the picture itself (picture_level). A picture when it goes dark or comes
    # back (--fade-shots)
    fade_csv, fade_dark, fade_nshots, fade_last = [None], [None], [0], [None]
    fade_sc = tuple(int(x) for x in a.fade_scene.split(':')) if a.fade_scene else None
    if a.fade_csv:
        fade_csv[0] = open(a.fade_csv, 'w', buffering=1 << 16)
        import atexit; atexit.register(fade_csv[0].close)
        fade_csv[0].write('frame,bank,scene,entry,msg,skip,text,fade_r,fade_g,fade_b,fade_step,fade_len,fade_mode,fade_done,'
                          'tvmd,luma,lit,w,h\n')

    def fade_row():
        try:
            import npc_visit as NV
            g_ = h.r32(GSP)
            sc_, en_ = (h.r16(g_ + 0x10), h.r16(g_ + 0x12)) if 0x06000000 <= g_ < 0x06100000 else (-1, -1)
            bk_ = h.read(camp + C_BANK, 1)[0]
            if fade_sc is not None:
                if (bk_, sc_) == fade_sc: fade_last[0] = f
                elif fade_last[0] is None or f - fade_last[0] > 300: return
            sk_ = struct.unpack('>i', h.read(0x06023AF8, 4))[0]
            ts_ = NV.text_state(h) or '-'
            fr_, fg_, fb2_, fst_, fln_ = struct.unpack('>hhhHH', h.read(0x06021938, 10))
            fm_, fd_, tv_ = h.r32(0x06023B18), h.read(0x06021971, 1)[0], h.r16(0x060FFCC0)
            lu_, lit_, w_, hh_ = -1.0, -1.0, 0, 0
            fr0 = h.frame
            if fr0:
                lu_, lit_ = picture_level(fr0, h.pixfmt)
                w_, hh_ = fr0[1], fr0[2]
            fade_csv[0].write(f'{f},{bk_},{sc_},{en_},{h.r32(MSG):#x},{sk_:#x},{ts_},{fr_},{fg_},{fb2_},{fst_},{fln_},{fm_:#x},{fd_},'
                              f'{tv_:#06x},{lu_:.1f},{lit_:.3f},{w_},{hh_}\n')
            dk_ = lu_ >= 0 and lu_ < 3.0
            if a.fade_shots and dk_ != fade_dark[0] and fade_nshots[0] < 400:
                try: h.screenshot(os.path.join(a.out, f'fade_{"dark" if dk_ else "lit"}_{bk_}_{sc_}_{f}.png'))
                except Exception: pass
                fade_nshots[0] += 1
            fade_dark[0] = dk_
        except Exception as e_:
            if not getattr(fade_row, 'warned', False):
                fade_row.warned = True; say(f'# --fade-csv: frame {f}: {e_!r}')

    # (22 Dec 2026, wfp2) the alternation's switches: per switch the frame its record was written (the round's end), the
    # switch's frame, the black (frames with the picture's level under 3, picture_level) and the frame the other battle is
    # lit again (30 frames on); pictures of the first --alt-shots each way (the round's end, the first black frame, the other
    # battle lit). The triggers inside the two battles (TRIG): each flag's first rise, with the round and the record waiting
    altm, alt_tab, n_alt, alt_by = [None], [], [0], {}
    # (22 Dec 2026, wfp5) --switch-black: per switch the black from its done bit to the picture lit for 30 frames, and the
    # music id's changes (the song's request) until 600 frames after it is lit
    swm, sw_tab, swm_cur = [None], [], [None]

    def sw_sample():
        m_ = swm[0]
        cur = h.r32(0x06023850)
        if cur != m_['cur']:
            m_['snd'].append((f, cur if cur < 0x80000000 else cur - 0x100000000)); m_['cur'] = cur
        g_ = h.r32(0x0602831C)                               # (T7) the group whose SEQ is loaded: a change is a SEQ read
        if g_ != m_['grp']:
            m_['grps'].append((f, g_ if g_ < 0x80000000 else g_ - 0x100000000)); m_['grp'] = g_
        fr0 = getattr(h, 'frame', None)
        lu = picture_level(fr0, h.pixfmt)[0] if fr0 else -1.0
        if lu < 0: return
        dk = lu < 3.0
        runs = m_['runs']
        if runs and runs[-1][0] == dk: runs[-1][1] += 1
        else: runs.append([dk, 1])
        if m_['lit_at'] is None:                             # the first 30 lit frames (a switch with the emblem: the emblem)
            if dk:
                m_['dark'] += 1; m_['lit'] = 0
                if m_['d0'] is None: m_['d0'] = f
            else:
                m_['lit'] += 1
                if m_['lit'] >= 30: m_['lit_at'] = f - 29
        # the window ends with a lit run of 600 frames (the scene shown) or 2,400 frames after the done bit
        if (not dk and runs[-1][1] >= 600) or f - m_['sw'] >= 2400:
            sw_close(m_); swm[0] = None

    def sw_close(m_, cut=False):
        runs, at, blk, long_at = m_['runs'], m_['sw'], 0, None
        for dk, n in runs:
            if not dk and n >= 600: long_at = at; break
            if dk: blk += n
            at += n
        m_.update(cut=cut, black_all=blk, long_at=long_at,
                  runs_s=' '.join(f'{"D" if dk else "L"}{n}' for dk, n in runs[:14]) + (' ...' if len(runs) > 14 else ''))
        sw_tab.append(m_)                                    # (the object: a switch named after its window closed is named)
        say(f'  frame {f}: SWBLACK {m_["name"]}{" (cut short by the next switch)" if cut else ""}: the done bit at {m_["sw"]}; '
            f'first lit {m_["lit_at"]} ({m_["dark"]} black before it); runs {m_["runs_s"]}; black before the scene '
            f'{blk}, the scene lit from ' + (f'{long_at} ({long_at - m_["sw"]} frames after the done bit)' if long_at else 'not within the window')
            + '; music ' + (', '.join(f'{v:#x} at {fr_}' for fr_, v in m_['snd']) or 'unchanged')
            + f'; SEQ group {m_["grp0"]}' + (' -> ' + ', '.join(f'{v} at {fr_}' for fr_, v in m_['grps']) if m_['grps'] else ' kept'))

    def alt_on(d):
        return alt_both is not None and alt_both in d and alt_end not in d

    def alt_shot(tag):
        m_ = altm[0]
        if not m_ or not m_['shots']: return
        try: h.screenshot(os.path.join(a.out, f'alt_{m_["name"]}_{m_["k"]}_{tag}_{f}.png'))
        except Exception: pass

    def alt_sample():
        m_ = altm[0]
        fr0 = getattr(h, 'frame', None)
        lu = picture_level(fr0, h.pixfmt)[0] if fr0 else -1.0
        if lu < 0: return
        if lu < 3.0:
            m_['dark'] += 1; m_['lit'] = 0
            if m_['d0'] is None:
                m_['d0'] = f; alt_shot('b_black')
        elif m_['sw'] is not None:
            m_['lit'] += 1
        if (m_['sw'] is not None and m_['lit'] >= 30) or f - m_['r'] > 6000:
            m_['lit_at'] = f - 29 if m_['lit'] >= 30 else None
            alt_shot('c_lit')
            alt_tab.append(dict(m_))
            say(f'  frame {f}: ALT {m_["name"]} #{m_["n"]}: the record at frame {m_["r"]} (round {m_["round"]}), the switch at '
                f'{m_["sw"]}, ' + (f'the other battle lit from frame {m_["lit_at"]}: {m_["lit_at"] - m_["r"]} frames from the '
                                   f'round\'s end, {m_["dark"]} of them black' if m_['lit_at'] else
                                   f'NOT lit again within 6,000 frames ({m_["dark"]} black)'))
            altm[0] = None

    # (22 Dec 2026, wfw1) --song-log: 1ST's music queue (write index 0x06023874, 8 entries at 0x06023880) read every frame, so
    # every request is seen (the pump empties it in the frame it is asked); slot 0's id and the SEQ group at each change
    song_st = dict(w=None, cur=None, grp=None, rows=[])

    def song_sample():
        try: cb_ = h.read(camp + C_BANK, 1)[0]
        except Exception: cb_ = -1
        sc_ = scene()[0]
        w_ = h.r32(0x06023874) & 7
        if song_st['w'] is None: song_st['w'] = w_
        while song_st['w'] != w_:
            v_ = h.r32(0x06023880 + song_st['w'] * 4)
            v_ = v_ if v_ < 0x80000000 else v_ - 0x100000000
            song_st['rows'].append((f, cb_, sc_, 'asked', v_))
            say(f'  frame {f}: SONG asked {v_:#x} (bank {cb_} scene {sc_})')
            song_st['w'] = (song_st['w'] + 1) & 7
        for k_, ad_, nm_ in (('cur', 0x06023850, 'playing'), ('grp', 0x0602831C, 'SEQ group')):
            v_ = h.r32(ad_)
            v_ = v_ if v_ < 0x80000000 else v_ - 0x100000000
            if v_ != song_st[k_]:
                if song_st[k_] is not None:
                    song_st['rows'].append((f, cb_, sc_, nm_, v_))
                    say(f'  frame {f}: SONG {nm_} {song_st[k_]:#x} -> {v_:#x} (bank {cb_} scene {sc_})')
                else:
                    say(f'  frame {f}: SONG {nm_} at the start {v_:#x} (bank {cb_} scene {sc_})')
                song_st[k_] = v_

    # (22 Dec 2026, wfw1) --vol-log: the 68000 driver's players as it keeps them in sound RAM (decomp/drv68k: PLAYER(n) =
    # 0x9900 + 96 n; +0x40 the fade's step, 1 up, 0xFFFF down, 0 none; +0x42 its target; +0x48 the level now, 0-0x7F; +0x4C 0xFF
    # while paused by command 03; the state bytes at 0x780 + 2 n, bit 0 a song on, bit 2 a fade running) and the chip's master
    # volume, read from the core's state (work RAM is all Host.read maps). The state's SCSP section is found once and its
    # place checked at each read (the state's layout does not change within a run)
    vol_st = dict(buf=None, at=None, last=None, lv=None, n=0, err=None)

    def vol_find(mv):
        p_ = 32
        while p_ + 36 <= len(mv):
            nm_ = bytes(mv[p_:p_ + 32]).rstrip(b'\0'); ln_ = struct.unpack_from('<I', mv, p_ + 32)[0]
            if nm_ == b'SCSP':
                q_, e_, at_ = p_ + 36, p_ + 36 + ln_, {}
                while q_ < e_:
                    nl_ = mv[q_]; vn_ = bytes(mv[q_ + 1:q_ + 1 + nl_]); vs_ = struct.unpack_from('<I', mv, q_ + 1 + nl_)[0]
                    if vn_ in (b'RAM', b'MVOL'): at_[vn_.decode()] = (q_ + 5 + nl_, vs_, q_, vn_)
                    q_ += 5 + nl_ + vs_
                return at_ if 'RAM' in at_ and at_['RAM'][1] >= 0x80000 else None
            p_ += 36 + ln_
        return None

    def vol_sample():
        if (swm[0] is not None or altm[0] is not None) and not f % 2: pass
        elif f % 8: return
        import ctypes as C_
        L_ = h.lib; n_ = L_.retro_serialize_size()
        if vol_st['buf'] is None or len(vol_st['buf']) != n_:
            vol_st['buf'] = C_.create_string_buffer(n_); vol_st['at'] = None
        if not L_.retro_serialize(vol_st['buf'], n_):
            vol_st['err'] = 'serialize failed'; return
        mv = memoryview(vol_st['buf']).cast('B')
        at_ = vol_st['at']
        if at_ is None or any(bytes(mv[q_ + 1:q_ + 1 + len(vn_)]) != vn_ for _, _, q_, vn_ in at_.values()):
            if bytes(mv[:8]) != b'MDFNSVST':
                vol_st['err'] = 'the state is not a Mednafen state'; return
            at_ = vol_st['at'] = vol_find(mv)
            if at_ is None:
                vol_st['err'] = 'no SCSP RAM in the state'; return
        r0 = at_['RAM'][0]
        w_ = lambda ad: mv[r0 + ad] | mv[r0 + ad + 1] << 8          # (sound RAM is kept as little-endian 16-bit words)
        b_ = lambda ad: mv[r0 + (ad ^ 1)]
        mvol = mv[at_['MVOL'][0]] if 'MVOL' in at_ else -1
        p0 = 0x9900
        cur = dict(on=b_(0x780), pause=b_(p0 + 0x4C), step=w_(p0 + 0x40), target=w_(p0 + 0x42), on1=b_(0x782),
                   lv1=w_(0x9960 + 0x48), mvol=mvol, id1=h.r32(0x06023854))     # (18:4x: slot 1's id, 1ST's SND_CUR(1))
        lv = w_(p0 + 0x48)
        vol_st['n'] += 1
        last = vol_st['last']
        if last != cur or (vol_st['lv'] is not None and lv != vol_st['lv'] and (cur['step'] == 0 or abs(lv - vol_st['lv']) >= 8
                                                                                 or lv == cur['target'])) or vol_st['lv'] is None:
            try: cb_ = h.read(camp + C_BANK, 1)[0]
            except Exception: cb_ = -1
            say(f'  frame {f}: VOL slot 0 level {lv:#x} step {cur["step"]:#x} target {cur["target"]:#x} paused {cur["pause"]:#x} '
                f'state {cur["on"]:#x}; slot 1 level {cur["lv1"]:#x} state {cur["on1"]:#x} id {h.r32(0x06023854):#x}; '
                f'master {cur["mvol"]} '
                f'(bank {cb_} scene {scene()[0]}; music id {h.r32(0x06023850):#x})')
            vol_st['last'] = cur; vol_st['lv'] = lv

    # (22 Dec 2026, 19:06, wfw1) --rc-log: the cache's served reads, each checked against GFS's directory and the disc
    rc_st = dict(seen={}, hits=0, bad=0, keybad=0, buf=None, tr=None, h0=None, err=None)

    def rc_state():
        import ctypes as C_
        L_ = h.lib; n_ = L_.retro_serialize_size()
        if rc_st['buf'] is None or len(rc_st['buf']) != n_:
            rc_st['buf'] = C_.create_string_buffer(n_)
        if not L_.retro_serialize(rc_st['buf'], n_): return None, None
        mv = memoryview(rc_st['buf']).cast('B')
        if bytes(mv[:8]) != b'MDFNSVST': return None, None
        p_, at_ = 32, {}
        while p_ + 36 <= len(mv):                            # (the sections as state_patch.offsets walks them)
            nm_ = bytes(mv[p_:p_ + 32]).rstrip(b'\0'); ln_ = struct.unpack_from('<I', mv, p_ + 32)[0]
            if nm_ in (b'CART_EXTRAM', b'MAIN'):
                q_, e_ = p_ + 36, p_ + 36 + ln_
                while q_ < e_:
                    nl_ = mv[q_]; vn_ = bytes(mv[q_ + 1:q_ + 1 + nl_]); vs_ = struct.unpack_from('<I', mv, q_ + 1 + nl_)[0]
                    if (nm_, vn_) in ((b'CART_EXTRAM', b'LO'), (b'CART_EXTRAM', b'HI'), (b'MAIN', b'WorkRAML')):
                        at_[vn_.decode()] = (q_ + 5 + nl_, vs_)
                    q_ += 5 + nl_ + vs_
            p_ += 36 + ln_
        return (mv, at_) if len(at_) == 3 else (None, None)

    def rc_rd(mv, at_, a_, n_):
        """bytes at a_ (the cartridge, work RAM-L from the state; work RAM-H through Host.read): kept as little-endian words"""
        if 0x06000000 <= a_ < 0x06100000: return h.read(a_, n_)
        out, x = bytearray(), a_ & 0x1FFFFFFF
        while n_ > 0:
            if 0x02400000 <= x < 0x02600000: sec_, base_ = 'LO', 0x02400000
            elif 0x02600000 <= x < 0x02800000: sec_, base_ = 'HI', 0x02600000
            elif 0x00200000 <= x < 0x00300000: sec_, base_ = 'WorkRAML', 0x00200000
            else: raise ValueError(f'{x:08X} is not on the cartridge or in work RAM')
            o_, sz_ = at_[sec_]
            rel_ = x - base_; k_ = min(n_, sz_ - rel_)
            s_, e_ = rel_ & ~1, (rel_ + k_ + 1) & ~1
            raw_ = bytearray(mv[o_ + s_:o_ + e_]); raw_[0::2], raw_[1::2] = raw_[1::2], raw_[0::2]
            out += raw_[rel_ - s_:rel_ - s_ + k_]; x += k_; n_ -= k_
        return bytes(out)

    def rc_disc(fad, off, n):
        if rc_st['tr'] is None:
            cue_ = open(a.image + '.cue', encoding='latin1').read()
            rc_st['tr'] = open(os.path.join(os.path.dirname(os.path.abspath(a.image + '.cue')),
                                            re.search(r'FILE "([^"]+)"', cue_).group(1)), 'rb')
        out, lba_, o_ = bytearray(), fad - 150 + off // 2048, off % 2048
        while len(out) < n:
            rc_st['tr'].seek(lba_ * 2352 + 16); s_ = rc_st['tr'].read(2048)
            if len(s_) < 2048: break
            out += s_[o_:]; o_ = 0; lba_ += 1
        return bytes(out[:n])

    def rc_hits(mv, at_):
        return struct.unpack('>I', rc_rd(mv, at_, 0x22440020, 4))[0]

    def rc_sample():
        recs_ = h.read(0x06024400, 16 * 32)
        for i_ in range(16):
            w_ = struct.unpack_from('>8I', recs_, 32 * i_)
            # (19:16) only a record under way (+24, its state, not 0): an idle record keeps its last +28 (a read served before,
            # perhaps in another bank's directory: wfw1_fall's first frame), and a slot that goes idle and serves the same read
            # again is a new hit
            if not (0x22440100 <= w_[7] < 0x22440100 + 128 * 32) or not w_[6]:
                rc_st['seen'].pop(i_, None); continue
            k_ = (w_[7], w_[0], w_[1], w_[2])
            if rc_st['seen'].get(i_) == k_: continue
            rc_st['seen'][i_] = k_
            mv, at_ = rc_state()
            if mv is None:
                rc_st['err'] = 'no state with the cartridge'; continue
            if rc_st['h0'] is None: rc_st['h0'] = (f, rc_hits(mv, at_))
            k0, k1, off_, req_, ln_, ad_, val_, mk_ = struct.unpack('>8I', rc_rd(mv, at_, w_[7], 32))
            dp_ = h.r32(0x06024618) + w_[0] * 12
            d0_, d1_ = struct.unpack('>2I', rc_rd(mv, at_, dp_, 8))
            okk_ = (d0_, d1_) == (k0, k1)
            data_ = rc_rd(mv, at_, ad_, ln_) if 0 < ln_ <= 0x80000 else b''
            okb_ = bool(data_) and data_ == rc_disc(k0, off_, ln_)
            rc_st['hits'] += 1; rc_st['keybad'] += not okk_; rc_st['bad'] += not okb_
            say(f'  frame {f}: RCHIT record {i_}: file {w_[0]:#x} to {w_[1]:08X} offset {w_[2]:#x} <- entry {(w_[7] - 0x22440100) // 32} '
                f'(key FAD {k0:#x} size {k1:#x}, offset {off_:#x}, asked {req_:#x}, {ln_} bytes at {ad_:08X}, valid {val_}, kept {mk_}): '
                + ('the key = the file\'s directory entry' if okk_ else f'the key != the file\'s directory entry ({d0_:#x} {d1_:#x})')
                + ('; its bytes = the disc\'s' if okb_ else '; its bytes DIFFER from the disc\'s'))

    def step(buttons):
        nonlocal f
        m = h.r32(MSG)
        if a.prep_watch and prep['since'] is not None and f - prep['since'] < 3000:    # the screen up: Start, then Yes (the model's way out)
            t_ = (f - prep['since']) % 240
            buttons = {PAD['START']} if t_ in range(100, 103) else {PAD['A']} if t_ in range(170, 173) else set()
        if buttons == {PAD['B']} and m in DREAM_Q: buttons = {PAD['A']}      # No (Saturn B) at Gabriel's debug questions
        h.buttons = buttons; h.run(1); f += 1
        if poke[0] and not poke[0][2] and h.read(camp + C_BANK, 1)[0] == poke[0][0] and col_start and f > 1500 and 0x06000000 <= gs() < 0x06100000:
            if poke[0][3:4] == []: poke[0].append(f)
            if f - poke[0][3] >= 1500:
                g0 = gs(); h.write(g0 + 0xF5, bytes([poke[0][1]])); poke[0][2] = f
                b0, t0 = h.read(g0 + 0xF6, 1)[0], h.read(g0 + 0xF9, 1)[0]
                h.write(g0 + 0xF6, bytes([(b0 + 3) & 0xFF])); h.write(g0 + 0xF9, bytes([(t0 + 5) & 0xFF]))
                say(f'# frame {f}: SYNTHETIC: +0xF5 written {poke[0][1]} in bank {poke[0][0]} (what the Window Colour row writes), +0xF6 {b0}->{(b0 + 3) & 0xFF}, +0xF9 {t0}->{(t0 + 5) & 0xFF}')
        if f in a.save_at: h.save_state(os.path.join(a.out, f'at_{f}.state'))
        if a.cards: card_check()
        if a.prep_watch: prep_check()
        if fade_csv[0] is not None: fade_row()
        if altm[0] is not None: alt_sample()
        if swm[0] is not None: sw_sample()
        if a.song_log: song_sample()
        if a.vol_log: vol_sample()
        if a.rc_log: rc_sample()

    def bypass(choice):
        """--bypass-select (SYNTHETIC): the title scene's call of the Campaign select's overlay (X1OPMOV: the pool word
        0x06078000 loaded into rN, the overlay's load, then `jsr @rN`) replaced by `mov #1,r0` (the list's "chosen"), and
        the choice byte written as the list writes it; the title's Start then goes to Gabriel's room with that choice"""
        base = 0x0605E000
        d = h.read(base, 0xA000)
        pools = [base + o for o in range(0, len(d) - 3, 2) if struct.unpack_from('>I', d, o)[0] == 0x06078000]
        for o in range(0, len(d) - 1, 2):
            w = struct.unpack_from('>H', d, o)[0]
            if w >> 12 != 0xD or ((base + o) & ~3) + 4 + (w & 0xFF) * 4 not in pools: continue
            rn = (w >> 8) & 15
            for k in range(o + 2, min(o + 24, len(d) - 1), 2):
                if struct.unpack_from('>H', d, k)[0] == 0x400B | rn << 8:
                    h.write(base + k, b'\xE0\x01')
                    h.write(CHOICE, bytes([choice]))
                    return f'jsr @r{rn} at {base + k:08X} -> mov #1,r0; choice byte {choice:#x}', base + k, rn
        return None

    def ghosts():
        for k in range(8):
            sl = 0x060237E4 + 12 * k
            if not h.r32(sl) and h.r32(sl + 4):
                h.write(sl + 4, bytes(4)); say(f'  frame {f}: load slot {k} with no file but sectors left freed (SYNTHETIC)')

    def one_room_boot():
        """(29 Nov 2026, sync8) the boot since the one Gabriel's room (emu/one_room_play.py, case sync): power-on and Start; S1's
        wake-up lines; the Begin / Load menu; Begin opens the Campaign select; the Synchronology (choice byte 0x30); S2's told
        lines, the three names (confirmed as offered) and the farewell; the fade into S2's first scene 0x2E.1 on the bank's
        own table. -> the frame the cut's new game is up, or None"""
        import one_room_play as O
        from campsel_nav import list_open
        from campsel_shots import block
        sys.path.insert(0, os.path.join(ROOT, 'tools', 'text')); sys.path.insert(0, os.path.join(ROOT, 'tools', 'disc'))
        import x5lib
        from iso import Iso
        cue = a.image + '.cue'
        ids, _n = O.id_map(cue)
        import bisect
        seen = []

        def where():
            g = h.r32(GSP)
            return (h.r32(TABLE), h.r16(g + 0x10), h.r16(g + 0x12)) if 0x06000000 <= g < 0x06100000 else None

        def tick(b=()):
            nonlocal f
            h.buttons = {PAD[x] for x in b}; h.run(1); f += 1
            v = h.r32(O.STREAM)
            if 0x00200000 < v < 0x00210000:
                i = bisect.bisect_right(ids, v) - 1
                if i >= 0 and v - ids[i] < 300 and (not seen or seen[-1] != i): seen.append(i)

        def tap(b, wait=12):
            for _ in range(4): tick((b,))
            for _ in range(wait): tick()
        for t in range(15000):                               # power-on, Start, the room
            w = where()
            tick(('START',) if t > 900 and t % 120 in range(60, 64) and not (w and w[1:3] == (1, 1)) else ())
            if w and w[1:3] == (1, 1) and w[0] == O.S3_TABLE: break
        else:
            say("FAIL: S3 Gabriel room not reached"); return None
        say(f"# frame {f}: Gabriel room; S1 wake-up lines")
        for t in range(6000):                                # the wake-up lines, then the menu
            tick(('B',) if t % 40 in range(20, 24) else ())
            if seen and seen[-1] == O.WAKE[-1]:
                for _ in range(80): tick()
                tap('B', 4)
                for _ in range(120): tick()
                break
        else:
            say('FAIL: the wake-up lines not said'); return None
        for t in range(3000):                                # Begin: the Campaign select
            tick(('B',) if t % 45 in range(0, 4) else ())
            if list_open(h): break
        else:
            say('FAIL: the Campaign select not opened'); return None
        for _ in range(170): tick()
        iso = Iso(x5lib.track1(cue))
        fl = {e['name']: e for e in iso.walk()}
        blk = os.path.join(a.out, '_CAMPSEL.BIN')
        open(blk, 'wb').write(iso.read(fl['_CAMPSEL.BIN']['lba'], fl['_CAMPSEL.BIN']['size']))
        entries = block(blk)[0]
        names = [e[3] for e in entries]
        first = next(i for i, e in enumerate(entries) if e[0] and 0x10 <= e[1] < 0x20)
        d = names.index('Synchronology') - first
        for _ in range(abs(d)): tap('DOWN' if d > 0 else 'UP', 12)
        for _ in range(10): tick()
        tap('B', 4)
        for _ in range(8): tick()
        say(f'# frame {f}: the list: Synchronology chosen, choice byte {h.read(CHOICE, 1)[0]:#x}')
        for t in range(40000 - 0):                           # S2's told lines, the names, the farewell, the fade into 0x2E.1
            tick(('B',) if t % 40 in range(20, 24) else ())
            w = where()
            if w and w[1] == 46 and w[0] != O.S3_TABLE and h.read(camp + C_BANK, 2)[1] == 1: return f
        say('FAIL: the fade into the cut first scene not reached'); return None

    report = []                                              # (switch, frame, how, [(check, ok, got, want)])
    first_fail = [None]
    # ---- boot: the title, the Campaign select's Synchronology, Gabriel's room, the cut's new game ----------------------
    if a.start:
        h.load_state(open(a.start, 'rb').read()); h.run(1)
        say(f'# from {a.start}: {a.done} switches done')
        for hf in a.hotfix:
            ad, hx = hf.split('=')
            h.write(int(ad, 16), bytes.fromhex(hx))
            say(f'# hotfix (SYNTHETIC): {hx} written at {int(ad, 16):08X}')
        if a.ghost_slots: ghosts()
    else:
        nav = CampselNav(a.mechanics if a.mechanics is not None else SYNC_DOWNS)   # (from the first open bank entry)
        want_mode, want_bank = (0, {0: 1, 1: 2, 2: 0}[a.mechanics]) if a.mechanics is not None else (1, table["start"]["bank"])
        choice = 0x10 + want_bank if a.mechanics is not None else CAMPSEL_ACT_SYNC
        started, bypassed = None, None
        if a.mechanics is None and not a.bypass_select and not a.old_boot:
            started = one_room_boot()                        # (29 Nov 2026, sync8) the one Gabriel's room, as on main
        while f < 40000 and not (a.mechanics is None and not a.bypass_select and not a.old_boot):
            sc, en = scene()
            b = set()
            if a.bypass_select and (sc, en) == (0, 1) and (bypassed is None or h.r16(bypassed[1]) == 0x400B | bypassed[2] << 8):
                got = bypass(choice)                         # (again whenever the title's code is loaded afresh)
                if got:
                    if bypassed is None: say(f'# frame {f}: the list bypassed (SYNTHETIC): {got[0]}')
                    bypassed, nav.chosen = got, nav.chosen or f
            if sc not in (None, 1) and f > 900 and f % 120 in range(60, 64) and nav.chosen is None: b = {PAD['START']}
            if nav.chosen is not None and sc is not None:
                b = {PAD['B']} if f % 20 in range(10, 13) else set()
                if sc == 1 and f % 120 in range(80, 84): b = {PAD['START']}      # the name entry's Done
                if bypassed and sc == 0: b = {PAD['START']} if f % 120 in range(60, 64) else set()   # the title's Start
            h.buttons = nav.buttons(h, b)
            if h.buttons == {PAD['B']} and h.r32(MSG) in DREAM_Q: h.buttons = {PAD['A']}
            h.run(1); f += 1
            snap_bank = h.read(camp + C_BANK, 2)
            if nav.chosen is not None and snap_bank[1] == want_mode and snap_bank[0] == want_bank and scene()[0] not in (None, 1):
                started = f; break
        say(f'# Synchronology: the choice byte {h.read(CHOICE, 1)[0]:#x} (want '
            f'{CAMPSEL_ACT_SYNC:#x}); the cut\'s new game at frame {started}: bank {h.read(camp + C_BANK, 1)[0]}, scene {scene()}')
        if started is None:
            say('FAIL: the cut\'s new game not reached'); report.append((None, f, 'boot', [('the cut\'s new game', False, scene(), 'start')]))
            first_fail[0] = 'the cut\'s new game not reached'
        else:
            st = table['start']
            for _ in range(3): step(set())
            ok = (h.read(camp + C_BANK, 1)[0], scene()) == (st['bank'], (st['scene'], st['entry']))
            report.append((None, started, 'the Campaign select', [('bank, scene, entry', ok, (h.read(camp + C_BANK, 1)[0], scene()),
                                                                (st['bank'], (st['scene'], st['entry'])))]))
            if not ok: first_fail[0] = 'the start'
            if col_start:                                    # (pwc1) the cut's first scenario starts with its own colour
                cg = h.read(gs() + 0xF5, 1)[0]
                report.append((None, started, 'the Campaign select', [('the start scenario\'s window colour (+0xF5)', cg == col_start[st['bank']], cg, col_start[st['bank']])]))
                if cg != col_start[st['bank']] and first_fail[0] is None: first_fail[0] = 'the start colour'
    # ---- the run -------------------------------------------------------------------------------------------------------
    played = {0: set(), 1: set(), 2: set()}                  # battle rows played, by bank
    if a.start and a.battles_fought and a.done < len(sws):
        played[sws[a.done]['bank_out']].update(sws[a.done].get('battles', []))
    if a.start:                                              # (28 Nov 2026) the switches done before the state: their
        for s_ in sws[:a.done]:                              # battles were played (a retry's guide goes to the lost
            played[s_['bank_out']].update(s_.get('battles', []))   # battle, not to its stretch's first)
    left = {}                                                # bank -> its force's members when it was left
    last, since, menu_at, msgs, in_battle, b_start, forced_win = None, 0, None, set(), False, 0, False
    prev = Snap(h, camp)
    req, last_pic, still = None, None, 0
    pre = prev                                               # a switch's "before": the last frame the layer was idle (its
    # last scene the running one). X002 writes the next scene's number, then the layer's request reads files for frames
    # before it swaps anything, and a frame can end between the swap and the done bit: the frame before the bit is not it
    last_switch_f, how, how_sw = f, 'by the game', 'by the game'
    done = len(prev.done) if not a.start else a.done
    if a.start and len(prev.done) != a.done: say(f'note: the state has {len(prev.done)} done bits, --done says {a.done}')
    states = os.path.join(a.out, 'states')
    if a.states: os.makedirs(states, exist_ok=True)

    def goto(s, e):
        """move to scene s entry e (story_run's goto: one of the field scene's own warps rewritten, else mode 999)"""
        g = gs(); cur = h.r16(g + 0x10)
        p = h.r32(0x0605E018)
        nd = len(Snap(h, camp).done)
        def taken():                                         # a scene change or a switch within 600 frames
            for _ in range(600):
                if scene()[0] != cur or len(done_bits(h.read(camp + C_DONE, 16))) != nd: return True
                step(set())
            return False
        if 0x0605E000 <= p < 0x06068000 and not battle_id():   # (the row's battle id: +0x18 stays after a battle)
            sec = None
            for k in range(1000):
                w = h.r32(p + 4 * k)
                if w in (0x1FF, 0xFFFFFFFF): break
                if (w >> 9) & 0x3F == 0: sec = w & 0x1FF; continue
                if sec == cur:
                    ex = (w >> 9) & 0x3F
                    h.write(p + 4 * k, struct.pack('>I', e << 27 | 0xFFF << 15 | ex << 9 | s))
                    h.write(h.r32(FIELD) + 4, struct.pack('>I', ex))
                    if taken(): return 'warp'
                    h.write(h.r32(FIELD) + 4, bytes(4))      # not taken: the request withdrawn, mode 999 instead
                    break
        g = gs(); old = h.read(g + 0x10, 4)
        h.write(g + 0x10, struct.pack('>HH', s, e)); h.write(h.r32(FIELD) + 4, struct.pack('>I', 999))
        for _ in range(600):                                 # taken: the layer saw the request (its last scene), or a
            if (h.r32(last_sym) & 0xFFFF) == s or len(done_bits(h.read(camp + C_DONE, 16))) != nd: return '999'   # switch
            step(set())
        if (h.r16(g + 0x10), h.r16(g + 0x12)) == (s, e):    # not taken (a battle's turn, a cutscene): withdrawn, so the
            h.write(g + 0x10, old); h.write(h.r32(FIELD) + 4, bytes(4))   # next try is the same move (S2's B5 on img_b)
        return 'not taken'

    def enemies():
        out = []
        for i in range(0x80, 0xBC):
            r = MONS + 0xB0 * i
            if h.read(r + 0x99, 1)[0] and h.read(r + 0x97, 1)[0] != 0 and h.r16(r + 0x82): out.append(r)
        return out

    def check_switch(sw, before, after):
        out = []
        def c(name, got, want): out.append((name, got == want, got, want))
        into, frm = sw['bank_into'], sw['bank_out']
        new = sw['target'] == 'new game'
        c('the switch that fired (the order)', [d for d in after.done if d not in before.done], [sw['seq']])
        c('the bank entered', after.bank, into)
        fixed = sw['target'] == 'scene'                     # (phase 2) a set place: a line cut's other half
        want_at = tuple(sw['at']) if new or fixed else before.resume(into)
        c('its scene and entry (' + ('its new game\'s start' if new else 'the set place' if fixed else 'its resume point') + ')',
          after.scene, want_at)
        if sw.get('cut', {}).get('next'):                    # (phase 2) the line cut: where the leaving scene stopped, its mark
            c(f'the line cut {sw["cut"]["name"]}: the leaving scene\'s next line (not shown)', hex(before.msg), hex(int(sw['cut']['next'], 16)))
            if sw['cut'].get('first'):                       # (both halves: the mark carries the other's due)
                c('the cut\'s other half due (the campaign\'s mark, set with the move: done + 1)', before.cut, sw['seq'] + 1)
            else:                                            # (27 Nov 2026: an out half alone, bank_cut_next: no mark)
                c('no other half due (the campaign\'s mark untouched: an out half alone)', before.cut, 0)
            fl = lambda f: bool(after.slot(frm)[(f - 0x400) >> 3] >> ((f - 0x400) & 7) & 1)
            for k_, v_ in (('set', True), ('clear', False)):
                for f_ in sw['cut'].get(k_, []):
                    c(f'the leaving bank\'s flag {f_} {k_} (its slot: the skipped tail\'s writes made or left for later)',
                      fl(int(f_, 16)), v_)
        r = after.resume(frm)
        if sw.get('hold'):                                  # (phase 3) the leaving bank comes back where the switch says
            c('the leaving bank\'s resume point (held: the switch\'s own)', tuple(r) if r else None, tuple(sw['hold']))
        else:
            c('the leaving bank\'s resume point (the move\'s target)', r[0] if r else None,
              r[0] if sw['to'] == 'any' and r else sw['to'])
        c('force, leader, scenario', (after.gs[0x102], after.gs[0x100], after.gs[0x101]),
          (FIRST[into][2], FIRST[into][0], FIRST[into][1]) if new else
          (before.game(into)[2], before.game(into)[0], before.game(into)[1]))
        c('the entering force\'s gold', after.gold, NG_GOLD if new else before.store(FORCE[into] - 1))
        c('the leaving force\'s gold saved in its store', after.store(FORCE[frm] - 1), before.gold)
        if col_start:                                       # (pwc1) each scenario keeps its own window colour
            col_left[frm] = (before.gs[0xF5], before.gs[0xF6], before.gs[0xF9])
            col_entered.add(frm)
            c('the entering scenario\'s window colour (+0xF5: ' + ('its start colour' if into not in col_entered else 'the colour it had when left') + ')',
              after.gs[0xF5], col_left[into][0] if into in col_entered else col_start[into])
            if into in col_entered:                          # (PWC2, WC4 B) brightness +0xF6 and transparency +0xF9 come back too
                c('the entering scenario\'s brightness (+0xF6) it had when left', after.gs[0xF6], col_left[into][1])
                c('the entering scenario\'s transparency (+0xF9) it had when left', after.gs[0xF9], col_left[into][2])
            col_entered.add(into)
        sh = lambda bs, m: bytes(x & y for x, y in zip(bs, m))
        nsh = bytes(~x & 0xFF for x in shared)
        want_story = bytes(384) if new else before.slot(into)
        c('the entering bank\'s story flags (its slot; 0 on a first entry)', sh(after.story(), nsh), sh(want_story, nsh))
        c('the shared flags carried', sh(after.story(), shared), sh(before.story(), shared))
        c('the leaving bank\'s story flags saved (its slot)', sh(after.slot(frm), nsh), sh(before.story(), nsh))
        mem = after.members(FORCE[into])
        if new: c('its new game\'s members in its force', [k for k in NEW_GAME_JOINS[into] if k in mem], list(NEW_GAME_JOINS[into]))
        elif into in left: c('the entering force\'s members (as it left them)', mem, left[into])   # (known when left in this run)
        return out

    def fmt(v):
        if isinstance(v, (bytes, bytearray)):
            if len(v) != 384: return v.hex()[:24]
            return f'{len(bits(v))} flags set (' + ' '.join(f'{0x400 + x:#x}' for x in bits(v)[:16]) + ')'
        return str(v)
    stop = None
    ff, ff_shot, cutins = [None, None], [None], []           # (phase 2) the skip's start frame and message; the cut-ins
    codeskips = []                                           # (phase 3) the unseen runs to a code point: (from, to, bank, scene, msg)
    splits, held = [], {}                                    # (phase 3) the split watch's rows; battle id -> the cut's tables
    sw_seen = {SPLIT_HOME: bytes(5), SPLIT_TMP2: bytes(5)}
    applied = [None]                                         # (27 Nov 2026) the last record applied: (battle id, frame)
    msg_last = [None]                                        # (27 Nov 2026) --msg-log: the last counter logged
    msg_typed = [False]                                      # (22 Dec 2026, wfd1) X003 typed text while the counter held it

    def msg_watch(sn_, sk_):
        """(27 Nov 2026) --msg-log: every message counter change, with X022's skip. (22 Dec 2026, wfd1) and, when X003 typed
        no text while the counter held its last value ("typing" never seen, npc_visit.text_state), the note "; X had no
        text typed": a line the scene steps over with its own `+= 1` after a wait (S2 102's Zero 0x8D0 in the
        Synchronology) holds the counter as long as a shown line does, so the counter alone can't tell them apart"""
        m_ = h.r32(MSG)
        if NV.text_state(h) == 'typing': msg_typed[0] = True
        if m_ == msg_last[0]: return
        nt_ = f'; {msg_last[0]:#x} had no text typed' if msg_last[0] is not None and not msg_typed[0] else ''
        say(f'  frame {f}: message {m_:#x}{" (skip " + hex(sk_) + ")" if sk_ else ""} (bank {sn_.bank} scene {sn_.scene}){nt_}')
        if (None, m_) in shot_msgs or (sn_.bank, m_) in shot_msgs: pend_shots.append((f + a.msg_shot_delay, m_))
        msg_last[0] = m_
        msg_typed[0] = False
    vias = [[int(x) for x in v.split(':')] + [False] for v in a.via]                 # (bank, scene, done)
    scene_shots = [[int(x) for x in v.split(':')] + [0] for v in a.scene_shot]      # (bank, scene, after, every, count, taken)
    scene_up = [0]                                           # the frame the scene on screen came up
    shot_msgs = {(int(x.split(':')[0]) if ':' in x else None, int(x.split(':')[-1], 16)) for x in a.msg_shot}   # (bank or None, C id)
    pend_shots = []                                          # (frame due, message): screenshots to take
    retries = []                                             # (27 Nov 2026) the waterfall's retries: (frame, bits cleared, bank)
    pre_held = set()                                         # (27 Nov 2026) --from: records waiting in the state (not compared)
    if a.start:
        for at in (SPLIT_HOME, SPLIT_TMP2):
            b = h.read(at, 5)
            sw_seen[at] = b
            if b[0] == 2:
                pre_held.add(b[4]); say(f'# a record of battle {b[4]:#x} waits at {at:08X} in the state (its application not compared)')

    def tables():
        return h.read(MONS + 0xB0 * 0x80, 60 * 0xB0), h.read(CHARS, 60 * 0xB0), h.read(gs(), 0x120)

    def split_watch(snap):
        """the continuation records written and applied (the docstring's Phase 3)"""
        rb_ = h.read(SPLIT_RST, 5)                           # (wfp3) the restart copy taken (B15's slot 6 at its resume)
        if rb_[0] == 2 and (p3['rst'] is None or p3['rst'][:5] != rb_):
            n_ = rb_[2] << 8 | rb_[3]
            mons, chars, g = tables()
            r_ = h.read(SPLIT_RST, 16 + 128)
            rg = dict(round=r_[5], lead=tuple(r_[6:10]), turn=r_[14], order=list(r_[16:16 + r_[15]]))
            # (22 Dec 2026, 18:4x, wfw1: wfw1_wx3_3) the copy's units are the live tables only when it is taken live, in its own
            # battle: a copy already in the --from state (seen at the run's first frames) was taken before the run, and the
            # live tables are then another moment's (wx3's loaded.state: B10's), so B15's application after a restart is not
            # compared (as a record waiting in the state)
            bl_ = h.read(gs() + 0x19, 1)[0] if 0x06000000 <= gs() < 0x06100000 else None
            live_ = f > a.f0 + 2 and bl_ == rb_[4]
            p3['rst'], p3['rst_tabs'] = h.read(SPLIT_RST, n_), ((mons, chars, rg, f) if live_ else None)
            held.pop(rb_[4], None) if held.get(rb_[4], (0, 0, 0, -1))[3] == f else None
            splits.append((f, 'restart copy', rb_[4], f'{n_} bytes at {SPLIT_RST:08X}', f'round {g[0x11F]}, turn {g[0x2B]}', None))
            say(f'  frame {f}: RESTART COPY of battle {rb_[4]:#x} taken at {SPLIT_RST:08X} ({n_} bytes): round {g[0x11F]}, turn '
                f'{g[0x2B]} (bank {snap.bank} scene {snap.scene}); home {h.read(SPLIT_HOME, 1)[0]}, second place '
                f'{h.read(SPLIT_TMP2, 1)[0]}' + ('' if live_ else f' (taken before the run or in another battle, {bl_}: its units '
                                                         f'not compared at a restart)'))
        elif rb_[0] != 2 and p3['rst'] is not None:
            say(f'  frame {f}: the restart copy cleared (byte 0 {rb_[0]})'); p3['rst'] = None
        bid0 = h.read(gs() + 0x19, 1)[0] if 0x06000000 <= gs() < 0x06100000 else None
        if bid0 in pre_held and all(h.read(at, 5)[0] != 2 or h.read(at, 5)[4] != bid0 for at in (SPLIT_HOME, SPLIT_TMP2)) \
                and h.read(FLAGS + (0x109 >> 3), 1)[0] >> (0x109 & 7) & 1:
            pre_held.discard(bid0); applied[0] = (bid0, f)
            say(f'  frame {f}: SPLIT battle {bid0:#x} back from its record (waiting in the --from state: not compared)')
        for at in (SPLIT_HOME, SPLIT_TMP2):
            b = h.read(at, 5)
            was = sw_seen[at]
            if b[0] == 2 and (was[0] != 2 or was[4] != b[4]):   # a record written (or moved here from the second place)
                bid, size = b[4], b[2] << 8 | b[3]
                if bid not in held and bid not in pre_held:   # (a record moved to the home is the one already held)
                    mons, chars, g = tables()
                    r_ = h.read(at, 16 + 128)            # its head: round, leader and fronts, camera, turn index, turn list
                    rg = dict(round=r_[5], lead=tuple(r_[6:10]), turn=r_[14], order=list(r_[16:16 + r_[15]]))
                    held[bid] = (mons, chars, rg, f)
                    n_m = sum(1 for i in range(60) if mons[0xB0 * i + 0x10] | mons[0xB0 * i + 0x11])
                    n_c = sum(1 for i in range(60) if chars[0xB0 * i + 0x98] | chars[0xB0 * i + 0x99])
                    splits.append((f, 'kept', bid, f'{size} bytes at {at:08X}', f'round {g[0x11F]}, {n_m} monsters, '
                                   f'{n_c} characters, turn {g[0x2B]} of {next((k for k in range(80) if g[0x2C + 2 * k] == 0xFF), 80)}', None))
                    say(f'  frame {f}: SPLIT a record of battle {bid:#x} written at {at:08X} ({size} bytes): round '
                        f'{g[0x11F]}, {n_m} monsters, {n_c} characters (bank {snap.bank} scene {snap.scene})')
                    x_ = alt_rows.get((snap.bank, snap.scene[0]))
                    if x_ and x_['battle'] == bid and alt_on(snap.done) and altm[0] is None:   # (wfp2: a round's end)
                        k_ = alt_by.get(x_['name'], 0) + 1; alt_by[x_['name']] = k_
                        altm[0] = dict(name=x_['name'], k=k_, n=None, r=f, round=g[0x11F], sw=None, d0=None, dark=0, lit=0,
                                       lit_at=None, shots=k_ <= a.alt_shots)
                        alt_shot('a_roundend')
                else:
                    say(f'  frame {f}: SPLIT battle {bid:#x}\'s record now at {at:08X} ({size} bytes)')
            sw_seen[at] = b
        bid = h.read(gs() + 0x19, 1)[0] if 0x06000000 <= gs() < 0x06100000 else None
        if bid in held and all(h.read(at, 5)[0] != 2 or h.read(at, 5)[4] != bid for at in (SPLIT_HOME, SPLIT_TMP2)) \
                and h.read(FLAGS + (0x109 >> 3), 1)[0] >> (0x109 & 7) & 1:
            mons0, chars0, g0, f0 = held.pop(bid)       # applied: compare with the cut's
            mons, chars, g = tables()
            bad = []
            stats, units = [], 0
            for nm, t0, t1, pres in (('monster', mons0, mons, lambda r, i: r[0xB0 * i + 0x10] | r[0xB0 * i + 0x11]),
                                     ('character', chars0, chars, lambda r, i: r[0xB0 * i + 0x98] | r[0xB0 * i + 0x99])):
                for i in range(60):
                    if not pres(t0, i): continue
                    units += 1
                    for o in SPLIT_D:                    # the record's 41 bytes: must be the cut's
                        if t0[0xB0 * i + o] != t1[0xB0 * i + o]: bad.append(f'{nm} {i} +{o:#x}')
                    for o in range(0x85, 0x95):          # the current stats: the set-up's unless a status (info)
                        if t0[0xB0 * i + o] != t1[0xB0 * i + o]: stats.append(f'{nm} {i} +{o:#x}')
            n_ = next((k for k in range(80) if g[0x2C + 2 * k] == 0xFF), 80)
            now = dict(round=g[0x11F], lead=tuple(g[0x100:0x104]), turn=g[0x2B], order=[g[0x2D + 2 * k] for k in range(n_)])
            for k_ in ('round', 'lead', 'turn', 'order'):
                if now[k_] != g0[k_]: bad.append(f'{k_} {now[k_]} (record {g0[k_]})')
            ok = not bad
            say(f'  frame {f}: SPLIT {units} units compared; the current stats differ in {len(stats)} bytes' +
                (f' ({", ".join(stats[:8])})' if stats else ''))
            splits.append((f, 'applied', bid, f'{f - f0} frames after the cut', f'round {g[0x11F]}, {units} units, turn {g[0x2B]} '
                           f'of {n_}', ('ok' if ok else 'FAIL: ' + ', '.join(bad[:8])) + (f'; stats differ: {len(stats)}' if stats else '')))
            say(f'  frame {f}: SPLIT battle {bid:#x} back from its record ({f - f0} frames after the cut): every kept byte of '
                f'its units, the round and turn order as at the cut: ' + ('ok' if ok else 'FAIL ' + ', '.join(bad[:12])))
            if not ok and first_fail[0] is None: first_fail[0] = f'the continuation of battle {bid:#x} at frame {f}'
            applied[0] = (bid, f)

    # (22 Dec 2026, wfp2) the triggers inside the waterfall's two battles: each flag's first rise in its bank (a record laid
    # over a fresh set-up sets the scene-local ones again: not counted), with the scene, the round and the record waiting
    TRIG = {1: [(0x280, 'the ambush (B15, slot 17)'), (0x282, 'a member on the bridge\'s middle (B15 slot 8)'),
                (0x281, 'the bridge scene (B15 slot 8)')],
            2: [(0x213, 'region 3 (B10: part B\'s trigger)'), (0x855, 'part B played (B10 slot 6 -> scene 102)'),
                (0x217, 'region 7 (B10: part C\'s trigger)'), (0x856, 'part C played (B10 -> scene 102)')]}
    trig, trig_seen, trig_prev = [], set(), [None, None]

    def trig_watch(snap):
        if snap.bank not in TRIG: trig_prev[0] = None; return
        cur = {fl: snap.flags[fl >> 3] >> (fl & 7) & 1 for fl, _ in TRIG[snap.bank]}
        if trig_prev[0] == snap.bank:
            for fl, what in TRIG[snap.bank]:
                if cur[fl] and not trig_prev[1][fl] and (snap.bank, fl) not in trig_seen:
                    trig_seen.add((snap.bank, fl))
                    rh = h.read(SPLIT_HOME, 5)
                    waits = rh[4] if rh[0] == 2 else None
                    trig.append((f, snap.bank, snap.scene, snap.gs[0x11F], fl, what, waits, alt_on(snap.done), n_alt[0]))
                    say(f'  frame {f}: TRIGGER {fl:#x} {what}: bank {snap.bank} scene {snap.scene}, round {snap.gs[0x11F]}; '
                        + (f'battle {waits:#x}\'s record waits in the home' if waits is not None else 'no record waits')
                        + (f'; the alternation on ({n_alt[0]} switches)' if alt_on(snap.done) else ''))
        trig_prev[:] = [snap.bank, cur]

    def trig_again():
        """(wfp3) the scenes inside the battles came again: after each restart's set-up the bridge (bank 1, 0x281) and part C
        (bank 2, 0x856); after each Egress's return that battle's (0x281 in B15, 0x856 in B10)"""
        def seen(after, bk, fl): return any(t_[0] > after and t_[1] == bk and t_[4] == fl for t_ in trig)
        return all(seen(r_['setup'][0], 1, 0x281) and seen(r_['setup'][0], 2, 0x856) for r_ in p3['restarts']) and \
            all(seen(x['back'], x['bank'], 0x281 if x['bank'] == 1 else 0x856) for x in p3['egr'])

    def aid_due():
        """--split-aids: the aid for this battle row (its first scene not played yet, by its flag) and what it is for, or None"""
        if not a.split_aids: return None
        fl_ = lambda x: h.read(FLAGS + (x >> 3), 1)[0] >> (x & 7) & 1
        for flag_, aid_ in SPLIT_AIDS.get((prev.bank, scene()[0]), []):
            if not fl_(flag_): return aid_, f'flag {flag_:#x}'
        return None

    def end_armed(bank, d):
        """the waterfall's end armed in that bank with these done bits (its arming bit set, its own not), or None"""
        return next((e for e in ends if e['bank_out'] == bank and (e['after'] - 1) in d and e['seq'] not in d), None)
    aid_at = [None]
    first_line, firsts = [None, None, None], []              # the switch whose first line is awaited, the counter, its frame
    kill_first = {}                                          # --kill-first: battle row -> unit ids its first forced win drops
    kill_invert, kill_done = set(), set()                    # (30 Nov 2026) `~` ids: every enemy but those; the rows already used
    for kf in a.kill_first:
        b_, r_, ids_ = kf.split(':')
        if ids_.startswith('~'): kill_invert.add((int(b_), int(r_))); ids_ = ids_[1:]
        kill_first[int(b_), int(r_)] = [int(x, 0) for x in ids_.split(',')]
    kill_rw = []                                             # --kill-in-action: the records rewritten while the combat scene runs
    kill_watch = [None]                                     # the frame a --kill-first left others standing
    battle_exit = {}                                         # --battle-exit: battle row -> its victory exit (scene, entry)
    for be in a.battle_exit:
        b_, r_, t_ = be.split(':')
        battle_exit[int(b_), int(r_)] = tuple(int(x) for x in t_.split('.'))
    if a.start and a.move_now and done < len(sws):           # SYNTHETIC: the due switch's move made at once
        sw = sws[done]
        h.write(last_sym, struct.pack('>I', sw['bank_out'] << 16 | sw['from']))
        to_ = sw['to'] if sw['to'] != 'any' else sw['from'] + 1
        en_ = sw.get('entry') if sw.get('entry') is not None else 1
        h.write(gs() + 0x10, struct.pack('>HH', to_, en_)); h.write(h.r32(FIELD) + 4, struct.pack('>I', 999))
        how = how_sw = f'its move {sw["from"]} -> {to_}.{en_} made at once (SYNTHETIC: the layer\'s last scene set to {sw["from"]})'
        say('# switch ' + str(done + 1) + ': ' + how)
    while f - a.f0 < a.frames and stop is None:
        sc, en = scene()
        cur = (sc, en)
        if cur != last and sc is not None:
            bid = battle_id()
            say(f'frame {f}: bank {prev.bank} scene {sc} entry {en}' + (f' BATTLE {bid:#x}' if bid else '') + f' ({how})')
            how = 'by the game'
            last, since, menu_at, msgs = cur, 0, None, {h.r32(MSG)}
            scene_up[0] = f
            in_battle, b_start, forced_win = bool(bid), f, False
            if bid: played[prev.bank].add(sc)
            if again[0] and again[0] == (prev.bank, sc):
                again[0] = None
                eg_ = next((x for x in reversed(p3['egr']) if (x['bank'], x['row']) == (prev.bank, sc) and x['back'] is None), None)
                if eg_ is not None:                          # (wfp3) back into the battle after the Egress
                    rh_ = h.read(SPLIT_HOME, 5)
                    eg_['back'] = f
                    p3['lit'] = ('egress', f, 0)
                    for k_ in [k_ for k_ in trig_seen if k_[0] == prev.bank]: trig_seen.discard(k_)   # its triggers again
                    say(f'  frame {f}: back in battle row {sc} after the Egress (frame {eg_["f"]}): the home holds {rh_[0]} '
                        f'{rh_[4]:#x}, flag 0x109 {h.read(FLAGS + (0x109 >> 3), 1)[0] >> (0x109 & 7) & 1} (a fresh start: 0)')
            if lost_at[0] and prev.bank == lost_at[0][0] and sc != lost_at[0][1]:
                eg_ = next((x for x in p3['egr'] if x['f'] == lost_at[0][2]), None)
                if eg_ is not None:                          # (wfp3) the Egress: the battle left by the game's own path
                    eg_['left'] = (f, sc, en)
                    say(f'  frame {f}: the Egress left battle row {lost_at[0][1]} for scene {sc}.{en}; done bits {Snap(h, camp).done[-6:]}, '
                        f'home {h.read(SPLIT_HOME, 5)[0]} {h.read(SPLIT_HOME, 5)[4]:#x}; the row to be fought again')
                    again[0] = (lost_at[0][0], lost_at[0][1]); lost_at[0] = None
                elif not any(r_[0] >= lost_at[0][2] for r_ in retries):   # (28 Nov 2026) no done bit cleared: a retry
                    sn_ = Snap(h, camp)                      # after battle B10 was won (round 48 WF4), or none at all
                    won_ = retry.get('won') if retry else None
                    say(f'  frame {f}: the battle lost (row {lost_at[0][1]}) and left with no done bit cleared'
                        + (f' (switch {won_ + 1}, battle B10 won, done: {won_ in sn_.done})' if won_ is not None else '')
                        + f': records {h.read(SPLIT_HOME, 1)[0]}/{h.read(SPLIT_TMP2, 1)[0]}, arming byte '
                        f'{h.read(SPLIT_ARM, 1)[0]}, mark {sn_.cut}, S2\'s resume {sn_.resume(2)}; row {lost_at[0][1]} '
                        'to be fought again')
                    retries.append((f, [], prev.bank, (sc, en)))
                    again[0] = (lost_at[0][0], lost_at[0][1])
                lost_at[0] = None
        step({PAD['B']} if f % 40 in range(20, 24) else set())
        snap = Snap(h, camp)
        # (phase 2) a line cut's other half: X022's skip flag holding a message (above 0) while the cutscene runs unseen;
        # where it ends must be the table's `first` of the last cut made, and nothing shown before
        sk = h.r32(SKIP)
        split_watch(snap)
        if retry and snap.cut == retry['seq'] + 1 and prev.cut != retry['seq'] + 1:   # (wfp3) the restart: the defeat hook ran
            rh_ = h.read(SPLIT_HOME, 5)
            nh_ = rh_[2] << 8 | rh_[3]
            home_ = h.read(SPLIT_HOME, nh_) if rh_[0] == 2 else b''
            bits_ = [d for d in snap.done if d not in (retry['seq'], retry['after'] - 1)]
            pbits_ = [d for d in prev.done if d not in (retry['seq'], retry['after'] - 1)]
            tmp_, arm_ = h.read(SPLIT_TMP2, 1)[0], h.read(SPLIT_ARM, 1)[0]
            ck_ = [('the done bits kept (but the retry\'s own and its arming bit)', bits_ == pbits_, bits_, pbits_),
                   ('the home: the restart copy (B15 right after the ambush\'s tail)', bool(p3['rst']) and home_ == p3['rst'],
                    f'{rh_[0]} {rh_[4]:#x} {nh_} bytes' if rh_[0] == 2 else 'empty', f'the copy ({len(p3["rst"]) if p3["rst"] else 0} bytes)'),
                   ('the second place cleared', tmp_ != 2, tmp_, 'not 2'),
                   ('the arming byte cleared', arm_ == 0, arm_, 0),
                   ('S2\'s resume point: B10\'s start', snap.resume(2) == tuple(retry['hold']), snap.resume(2), tuple(retry['hold']))]
            bad_ = [x for x in ck_ if not x[1]]
            p3['restarts'].append(dict(f=f, bank=snap.bank, scene=snap.scene, checks=ck_, setup=None, heal=None, lit=None))
            say(f'  frame {f}: RESTART (WO3 B): bank {snap.bank}\'s leader fell while both battles are on (scene {snap.scene}): '
                + ('all checks ok' if not bad_ else 'FAIL: ' + '; '.join(f'{n_}: {fmt(g_)} (want {fmt(w_)})' for n_, _, g_, w_ in bad_)))
            if bad_ and first_fail[0] is None: first_fail[0] = f'the restart at frame {f}: ' + bad_[0][0]
            held.clear(); pre_held.clear(); applied[0] = None    # B10's record dropped (from its start); B15's: the copy's
            if p3['rst_tabs'] and home_ == p3['rst']: held[home_[4]] = p3['rst_tabs']
            elif home_ == p3['rst'] and rh_[0] == 2: pre_held.add(rh_[4])      # (wfw1: the copy from before the run: not compared)
            sw_seen[SPLIT_HOME] = rh_
            trig_seen.clear()                                # the triggers again
            p3['fall_shots'] = [f + 40, f + 90]
        elif retry and prev.cut == retry['seq'] + 1 and snap.cut != retry['seq'] + 1 and p3['restarts']:
            r3_ = p3['restarts'][-1]                         # the restart's set-up: B15's slot 16 took the mark
            heal_, bad_h = [], []
            for fc_ in (1, 2):
                for k_ in snap.members(fc_):
                    r_ = h.read(CHARS + 0xB0 * k_, 0xB0)
                    hp_, mhp_ = struct.unpack_from('>hh', r_, 0x82)[0], struct.unpack_from('>h', r_, 0x10)[0]
                    if hp_ <= 0: continue
                    heal_.append(k_)
                    if hp_ != mhp_ or r_[0x84] != r_[0x12]: bad_h.append(f'{k_} HP {hp_}/{mhp_} MP {r_[0x84]}/{r_[0x12]}')
            r3_['setup'], r3_['heal'] = (f, snap.bank, snap.scene), (len(heal_), bad_h)
            g0_ = p3.get('gold')                             # (22 Dec 2026, wfw1: WX4 A) the fallen leader's force: half its gold
            if g0_:                                          # (X007's `done:`, an s32 halved); the other force's: unchanged
                gl_ = {snap.bank: snap.gold}
                for b_ in (1, 2):
                    if b_ != snap.bank: gl_[b_] = snap.store(FORCE[b_] - 1)
                want_ = {g0_['bank']: int(g0_['live'] / 2), g0_['ob']: g0_['other']}
                okg_ = all(gl_.get(b_) == want_[b_] for b_ in want_)
                r3_['gold'] = (g0_, gl_, want_, okg_)
                say(f'  frame {f}: GOLD after the restart: ' + ', '.join(f'bank {b_}\'s force {gl_.get(b_)} (was {g0_["live"] if b_ == g0_["bank"] else g0_["other"]}, '
                    f'want {want_[b_]})' for b_ in sorted(want_)) + (': ok' if okg_ else ': FAIL'))
                if not okg_ and first_fail[0] is None: first_fail[0] = f'the restart\'s gold at frame {f}'
                p3['gold'] = None
            say(f'  frame {f}: RESTART set-up in bank {snap.bank} scene {snap.scene} (the mark taken): both forces\' living members '
                f'({len(heal_)}) at their maximum HP and MP: ' + ('ok' if not bad_h else 'FAIL ' + ', '.join(bad_h[:8])))
            if bad_h and first_fail[0] is None: first_fail[0] = f'the restart\'s healing at frame {f}'
            p3['lit'] = ('restart', f, 0)
            p3['setup'] = f
        if lost_at[0] and in_battle and f % 60 == 0 and not any(x['f'] == lost_at[0][2] for x in p3['egr']):
            try:                                             # (wfp3) the battle's last frames after the forced fall: the
                h.screenshot(os.path.join(a.out, f'fallwatch_{lost_at[0][2]}_{f}.png'))   # "has fallen" window among them
                old_ = sorted(int(q_.rsplit('_', 1)[1][:-4]) for q_ in os.listdir(a.out) if q_.startswith(f'fallwatch_{lost_at[0][2]}_'))
                for o_ in old_[:-4]: os.remove(os.path.join(a.out, f'fallwatch_{lost_at[0][2]}_{o_}.png'))
            except Exception: pass
        if p3['fall_shots'] and f >= p3['fall_shots'][0]:
            try: h.screenshot(os.path.join(a.out, f'fall_{p3["restarts"][-1]["f"] if p3["restarts"] else 0}_{f}.png'))
            except Exception: pass
            p3['fall_shots'].pop(0)
        if p3['lit'] is not None:                            # (wfp3) the restart's / the return's first lit frame
            fr0 = getattr(h, 'frame', None)
            lu_ = picture_level(fr0, h.pixfmt)[0] if fr0 else -1.0
            kind_, f0_, n_ = p3['lit']
            n_ = n_ + 1 if lu_ >= 3.0 else 0
            if n_ == 1:
                try: h.screenshot(os.path.join(a.out, f'{kind_}_lit_{f}.png'))
                except Exception: pass
            if n_ >= 30 or f - f0_ > 3000:
                say(f'  frame {f}: the {kind_}\'s picture lit from frame {f - n_ + 1 if n_ >= 30 else "-"} ({f - f0_} frames after its set-up)')
                if kind_ == 'restart' and p3['restarts']: p3['restarts'][-1]['lit'] = f - n_ + 1 if n_ >= 30 else None
                if kind_ == 'egress' and p3['egr']: p3['egr'][-1]['lit'] = f - n_ + 1 if n_ >= 30 else None
                p3['lit'] = None
            else:
                p3['lit'] = (kind_, f0_, n_)
        if alts: trig_watch(snap)
        if sk == SKIP_CODE and ff[0] is None:                # (phase 3) an unseen run to a code point
            ff[0], ff[1] = f, sk
            say(f'  frame {f}: bank {snap.bank} scene {snap.scene}: a cutscene runs unseen (X022\'s skip to {sk:#x}: a code point)')
        elif ff[0] is not None and ff[1] == SKIP_CODE and sk != SKIP_CODE:
            say(f'  frame {f}: the unseen run ended after {f - ff[0]} frames: message {snap.msg:#x} (bank {snap.bank} scene {snap.scene})')
            codeskips.append((ff[0], f, snap.bank, snap.scene, snap.msg))
            ff_shot[0] = f + 90
            ff[0] = None
        elif 0 < sk < 0x80000000 and ff[0] is None:
            ff[0], ff[1] = f, sk
            say(f'  frame {f}: bank {snap.bank} scene {snap.scene}: a cutscene runs unseen to message {sk:#x} (X022\'s skip)')
        elif ff[0] is not None and not 0 < sk < 0x80000000:
            last_cut = next((s for s in reversed(sws[:done]) if s.get('cut', {}).get('first')), None)
            want = int(last_cut['cut']['first'], 16) if last_cut else None
            ok = snap.msg == want == ff[1]
            cutins.append((f, snap.bank, snap.scene, last_cut['cut']['name'] if last_cut else None, f - ff[0], snap.msg, want, ok))
            say(f'  frame {f}: the cut\'s other half shown from message {snap.msg:#x} after {f - ff[0]} frames unseen '
                f'(want {want:#x}: {"ok" if ok else "FAIL"})' if want is not None else '  (no cut in the table before it: FAIL)')
            if not ok and first_fail[0] is None: first_fail[0] = f'the cut-in at frame {f}'
            ff_shot[0] = f + 90
            ff[0] = None
        if f == ff_shot[0]:
            try: h.screenshot(os.path.join(a.out, f'cutin_{f - 90}.png'))
            except Exception: pass
        # (27 Nov 2026) the first line shown after a switch: the message counter's first change with no skip running (a
        # scene sets it before its first say; a cut-in's unseen part is not counted): the entered scene's first line
        if first_line[0] is not None and not 0 < sk < 0x80000000 and h.r32(MSG) != first_line[1]:
            firsts.append((first_line[0], first_line[2], f, snap.bank, snap.scene, h.r32(MSG)))
            say(f'  frame {f}: the first line after switch {first_line[0]}: message {h.r32(MSG):#x} (bank {snap.bank} '
                f'scene {snap.scene}, {f - first_line[2]} frames after it)')
            first_line[0] = None
        for ss in scene_shots:
            if (snap.bank, scene()[0]) == (ss[0], ss[1]) and ss[5] < ss[4] and f - scene_up[0] >= ss[2] + ss[5] * ss[3]:
                nm = f'scene_{ss[0]}_{ss[1]}_{f}'
                try: h.screenshot(os.path.join(a.out, nm + '.png'))
                except Exception: pass
                if ss[5] == 0:
                    try: h.save_state(os.path.join(a.out, nm + '.state'))
                    except Exception: pass
                say(f'  frame {f}: scene shot {nm}: texture animations {h.r16(0x0604873C)}, states '
                    f'{[hex(h.r16(0x06048750 + 2 * k)) for k in range(min(h.r16(0x0604873C), 8))]}, map header {h.r32(0x06048700):#x}')
                ss[5] += 1
        m = h.r32(MSG)
        if luma_msg is not None and luma_from[0] is None and m == luma_msg and luma_bank in (None, snap.bank): luma_from[0] = f
        if luma_from[0] is not None and f - luma_from[0] <= luma_n and (f - luma_from[0]) % 4 == 0 and getattr(h, 'frame', None):
            px_ = h.frame[0]
            lv_ = sum(px_[0::61]) / max(1, len(px_[0::61]))
            say(f'  frame {f}: picture level {lv_:.1f} (message {m:#x}{", skip " + hex(sk) if sk else ""}; --luma)')
        if a.msg_log: msg_watch(snap, sk)                  # (27 Nov 2026) every message counter change, with X022's skip
        for ps_ in [x for x in pend_shots if x[0] <= f]:          # (28 Nov 2026) --msg-shot-delay: the window drawn by then
            pend_shots.remove(ps_)
            try: h.screenshot(os.path.join(a.out, f'msg_{snap.bank}_{ps_[1]:x}_{f}.png'))
            except Exception: pass
        moved = m not in msgs or scene() != last
        msgs.add(m)
        if f % 30 == 0 and getattr(h, 'frame', None):         # a picture that changes (a film, the ending) holds the
            pic = hashlib.sha1(bytes(h.frame[0])).digest()   # guide back up to --film frames: S1's ending film outlasted
            still = 0 if pic != last_pic else still + 30     # --stuck, and the guide's moves during it sent S1 to its
            last_pic = pic                                   # title; a field's picture changes too (its water, its
        since = 0 if moved else since + 1                   # walkers), so not for good
        if moved: menu_at = None
        elif not in_battle and menu_at is None and h.read(FIELD_MENU, 1)[0]: menu_at = f
        # (27 Nov 2026) the waterfall's retry (a resumed battle lost: its defeat hook, sync_fall.h): the group's done bits
        # cleared (and the retry switch's arming bit set, which no switch sets): its first switch is the next again
        gone = [d for d in prev.done if d not in snap.done]
        armbit = retry['after'] - 1 if retry else None
        quiet_ = [d for d in gone if d == old_bit or (retry and d == retry['seq'])]   # (wfp3) no retry: WO9's bit taken by
        if quiet_:                                           # X1EV210's part A; the retry switch's own bit cleared by B10's hook
            say(f'  frame {f}: done bit{"s" if len(quiet_) > 1 else ""} {quiet_} cleared (' + ', '.join(
                'WO9\'s old-save bit taken by part A' if d == old_bit else 'the retry switch re-armed by B10\'s defeat hook'
                for d in quiet_) + ')')
            prev.done = [d for d in prev.done if d not in quiet_]
            gone = [d for d in gone if d not in quiet_]
        if gone and all(d in alt_seq for d in gone):        # (22 Dec 2026, wfp2) X039 cleared the alternation's bits before
            prev.done = [d for d in prev.done if d not in gone]   # its move (each fires every round): no retry (a new bit
            gone = []                                        # in the same frame is still the switch)
        if gone:
            retries.append((f, gone, snap.bank, snap.scene))
            say(f'  frame {f}: RETRY the waterfall\'s done bits {gone} cleared (bank {snap.bank} scene {snap.scene}): switch '
                f'{min(gone) + 1} is the next again; records {h.read(SPLIT_HOME, 1)[0]}/{h.read(SPLIT_TMP2, 1)[0]}, mark '
                f'{snap.cut}' + ('; the retry switch armed' if armbit in snap.done and armbit not in prev.done else ''))
            done = min(gone)
            held.clear(); pre_held.clear(); applied[0] = None
            trig_seen.clear()                                # (wfp2) the waterfall again: its triggers again
            prev = snap
            continue
        if armbit is not None and armbit in snap.done and armbit not in prev.done:
            say(f'  frame {f}: the retry switch\'s arming bit {armbit} set'); prev = snap; continue
        # (wfp3: WO9 A) an old save's done bits read in this order (B15's / B10's slot 16 at the battle's set-up after the load):
        # several bits at once, or WO9's own bit, in the first --old-save frames, with the bank and scene unchanged: no switch
        new_ = [d for d in snap.done if d not in prev.done]
        if a.old_save and f <= a.old_save and new_ and (len(new_) > 1 or old_bit in new_) and snap.bank == prev.bank:
            done = next(k_ for k_ in range(len(sws) + 1) if k_ == len(sws) or k_ not in snap.done)
            p3['conv'].append((f, snap.bank, snap.scene, new_, done))
            say(f'  frame {f}: WO9 an old save\'s done bits read in this order: {new_} set (bank {snap.bank} scene {snap.scene}, '
                f'no switch); the next switch is {done + 1}; mark {snap.cut}, S2\'s resume {snap.resume(2)}, home '
                f'{h.read(SPLIT_HOME, 5)[0]} {h.read(SPLIT_HOME, 5)[4]:#x}')
            prev = snap
            continue
        # a switch: a new done bit
        if len(snap.done) != len(prev.done):
            if a.switch_black:                               # (wfp5) a measure still open is closed as it stands
                if swm[0] is not None: sw_close(swm[0], cut=True)
                g0_ = h.r32(0x0602831C)
                swm[0] = swm_cur[0] = dict(name='?', sw=f, dark=0, lit=0, d0=None, lit_at=None, snd=[], cur=h.r32(0x06023850),
                                           grps=[], grp=g0_, grp0=g0_ if g0_ < 0x80000000 else g0_ - 0x100000000, runs=[])
            k = done
            sw = sws[k] if k < len(sws) else None
            new = [d for d in snap.done if d not in prev.done]
            if sw is not None and new and new[0] != sw['seq']:
                alt = sws[new[0]] if new[0] < len(sws) else retry if retry and new[0] == retry['seq'] else None
                if new[0] in alt_seq:                        # (22 Dec 2026, wfp2) the waterfall's alternation
                    n_alt[0] += 1
                    sw = dict(alt_seq[new[0]], key='alt', n=n_alt[0])
                    say(f'  frame {f}: the alternation {sw["name"]} #{n_alt[0]} fired ({sw["out"]} {sw["from"]} -> {sw["to"]}, into '
                        f'{sw["into"]}; round {prev.gs[0x11F]} of battle row {sw["from"]})')
                    if altm[0] is not None and altm[0]['name'] == sw['name']: altm[0]['sw'], altm[0]['n'] = f, n_alt[0]
                elif alt is not None and alt.get('armed_with') and done + 1 >= alt['armed_with']:
                    say(f'  frame {f}: switch {alt["seq"] + 1} fired before switch {k + 1}: armed with switch '
                        f'{alt["armed_with"]} (the fallback: a battle won before its cut)')
                    sw, k = alt, alt['seq']
                elif alt is not None and alt is retry:
                    say(f'  frame {f}: the retry switch fired ({retry["out"]} {retry["from"]} -> {retry["to"]})')
                    sw = dict(retry, key='retry')
                    lost_at[0] = None                        # (wfp3) S2's fall: S1 takes B15 at once
                elif end_armed(prev.bank, prev.done) and new[0] == end_armed(prev.bank, prev.done)['seq']:
                    e_ = end_armed(prev.bank, prev.done)
                    say(f'  frame {f}: the end {e_["name"]} fired ({e_["out"]} {e_["from"]} -> {e_["to"]}, into {e_["into"]})')
                    sw = dict(e_, key='end')
            if sw is None:
                stop = f'a done bit past the table ({snap.done})'; break
            # the scene request goes on after the done bit is set (a first entry loads the bank's X033: 1ST's load-now
            # waits frames for the CD): until the layer's last scene is the entered bank's, then a few frames
            for _ in range(1800):
                step(set())
                v = h.r32(last_sym)
                if v >> 16 == sw['bank_into'] and (v & 0xFFFF) == (scene()[0] or 0): break
            for _ in range(5): step(set())
            if a.ghost_slots: ghosts()
            after = Snap(h, camp)
            before = req or pre                              # the scene's end: its last flags written, nothing swapped
            left[sw['bank_out']] = before.members(FORCE[sw['bank_out']])
            checks = check_switch(sw, before, after)
            report.append((sw, f, how_sw, checks))
            if swm_cur[0] is not None and swm_cur[0]['name'] == '?':
                swm_cur[0]['name'] = ('retry' if sw.get('key') == 'retry' else sw['name'] if sw.get('key') == 'end'
                                  else f'{sw["name"]}#{sw["n"]}' if sw.get('key') == 'alt' else f'switch {k + 1}')
            bad = [x for x in checks if not x[1]]
            nm_ = 'the retry switch' if sw.get('key') == 'retry' else f'the end {sw["name"]}' if sw.get('key') == 'end' \
                else f'the alternation {sw["name"]} #{sw["n"]}' if sw.get('key') == 'alt' else 'switch ' + str(k + 1)
            say(f'== {nm_}/{len(sws)} ({sw["out"]} '
                f'{sw["from"]} -> {sw["to"]}, into {sw["into"]}) at frame {f}, '
                f'{how_sw}: ' + ('all checks ok' if not bad else 'FAIL: ' + '; '.join(f'{n}: {fmt(g)} (want {fmt(w)})' for n, _, g, w in bad)))
            if bad and first_fail[0] is None: first_fail[0] = f'switch {k + 1}: ' + bad[0][0]
            if bad and sw.get('cut', {}).get('next') and not sw.get('hold') and how_sw.startswith('forced move'):
                # (15 Dec 2026) the guide, not the scene, made the move: the cut's code never ran (no --event for its scene)
                note = (f'the guide forced the move out of scene {sw["from"]}: the cut {sw["cut"]["name"]} is made by that '
                        f'scene\'s own event, which never ran (no --event step for bank {sw["bank_out"]} scene {sw["from"]}: '
                        'see DEFAULT_EVENTS)')
                say(f'# note: {note}')
                if first_fail[0].startswith(f'switch {k + 1}: '): first_fail[0] += f' ({note})'
            # (27 Nov 2026) the fallback: the chain goes on after it; the retry switch: the group's first is still the next
            if sw.get('key') not in ('retry', 'end', 'alt'): done = k + 1
            last_switch_f = f
            first_line[:] = [k + 1 if sw.get('key') not in ('end', 'alt') else sw['name'] + (f' #{sw["n"]}' if sw.get('n') else ''),
                             h.r32(MSG), f]
            tag = f'{k + 1:02d}' if sw.get('key') not in ('retry', 'end', 'alt') else f'retry_{f}' if sw.get('key') == 'retry' \
                else f'alt_{sw["n"]:03d}_{sw["name"]}' if sw.get('key') == 'alt' else 'end_' + sw['name'].replace("'", 'p')
            if a.states and (sw.get('key') != 'alt' or alt_by.get(sw['name'], 0) <= a.alt_shots):
                h.save_state(os.path.join(states, f'switch_{tag}.state'))
            try: h.screenshot(os.path.join(a.out, f'switch_{tag}.png'))
            except Exception: pass
            prev, pre, req, how_sw = after, after, None, 'by the game'
            if bad: stop = f'a failed check at {nm_}'; break
            if a.until and done >= a.until:
                for _ in range(a.until_tail):
                    step({PAD['B']} if _ % 40 in range(20, 24) else set())
                    sn_ = Snap(h, camp)
                    split_watch(sn_)
                    if a.msg_log: msg_watch(sn_, h.r32(SKIP))   # (22 Dec 2026, wfd1) the lines after the last switch too
                stop = f'--until {a.until}: done'; break
            continue
        if snap.bank != prev.bank:
            # (25 Nov 2026) a frame can end inside the switch, after bank_enter wrote the bank byte and before
            # bank_transition sets the done bit (the run from a loaded save, switch 4): one more frame before it counts
            if not getattr(prev, 'mid_switch', False):
                prev.mid_switch = True; continue
            stop = f'the bank changed without a switch ({prev.bank} -> {snap.bank})'; break
        prev = snap
        lv = h.r32(last_sym)                                 # the layer idle: its last scene is the running one
        if lv >> 16 == snap.bank and (lv & 0xFFFF) == snap.scene[0]: pre, req = snap, None
        elif req is None: req = snap                         # the first frame of a request: the scene's end is done (its
        # flags and gold final), the layer's file reads are still ahead of any swap
        if in_battle and f % 30 == 0:
            for i in range(60):
                r = CHARS + 0xB0 * i
                if h.read(r, 1)[0] and h.read(r + 0x99, 1)[0] and h.read(r + 0x97, 1)[0] == 0: h.write(r + 0x96, b'\x01')
        # the forced win, again every 3,000 frames while enemies stand (reinforcements, a battle whose end waits for a
        # turn): a battle is left by its own end, the guide's moves don't work inside one
        if a.kill_in_action and in_battle:                   # (30 Nov 2026) --kill-in-action: the --kill-first fall inside a combat scene
            kf_k = (snap.bank, scene()[0])
            in_cmb = h.r32(0x0601621C) != 0
            if kill_rw and not in_cmb:
                kill_rw.clear()                              # the action is over: slot 8 and the next turn's win check follow
            elif kill_rw:
                for r in kill_rw: h.write(r + 0x82, b'\x00\x00')
            elif in_cmb and kf_k in kill_first and kf_k not in kill_done and not forced_win and f - b_start > 600:
                only_, en2 = kill_first[kf_k], enemies()
                if kf_k in kill_invert:
                    hit2 = [r for r in en2 if (r - MONS) // 0xB0 not in only_]
                    ok2 = sum((r - MONS) // 0xB0 in only_ for r in en2) == len(only_) and hit2
                else:
                    hit2 = [r for r in en2 if (r - MONS) // 0xB0 in only_]
                    ok2 = len(hit2) == len(only_)
                if ok2:
                    for r in hit2: h.write(r + 0x82, b'\x00\x00')
                    kill_rw.extend(hit2); kill_done.add(kf_k); forced_win = True; since = 0; kill_watch[0] = f
                    say(f'  frame {f}: units {", ".join(hex((r - MONS) // 0xB0) for r in hit2)} to 0 HP inside a combat scene '
                        f'(--kill-in-action, SYNTHETIC; {len(en2) - len(hit2)} others standing; slot 8 and the win check follow)')
        cm_ = in_battle and h.r32(0x0601621C) != 0
        eg_k = (snap.bank, scene()[0])
        if p3['in_cmb'] and not cm_ and in_battle and egress.get(eg_k) is not None and n_alt[0] >= egress[eg_k] \
                and alt_on(snap.done):                       # (wfp3) --egress (SYNTHETIC): X007's own Egress path
            h.write(ACTION, struct.pack('>h', 97))
            del egress[eg_k]
            p3['egr'].append(dict(f=f, bank=snap.bank, row=scene()[0], alt=n_alt[0], left=None, back=None, lit=None,
                                  rec=(h.read(SPLIT_HOME, 5)[0], h.read(SPLIT_HOME, 5)[4])))
            lost_at[0] = (snap.bank, scene()[0], f)
            say(f'  frame {f}: the action\'s kind written 97 at a combat scene\'s end in bank {snap.bank} battle row {scene()[0]}, '
                f'{n_alt[0]} alternation switches done (--egress, SYNTHETIC: X007\'s Egress path); the home holds '
                f'{h.read(SPLIT_HOME, 5)[0]} {h.read(SPLIT_HOME, 5)[4]:#x}')
        if a.combat_log:                                     # (22 Dec 2026, 19:06, wfw1) --combat-log
            if cm_ and not p3['in_cmb']:
                p3['cmb'] = dict(f=f, att=None, tgt=None, c=h.read(CHARS, 0x40 * 0xB0), m=h.read(MONS + 0xB0 * 0x80, 60 * 0xB0), bank=snap.bank,
                                 row=scene()[0])
            if cm_ and p3.get('cmb') and p3['cmb']['att'] is None:
                w_ = h.r32(0x06087E84)
                if w_ < 0x200: p3['cmb']['att'] = w_; p3['cmb']['tgt'] = h.r32(0x06087E98)    # (the other side: cleave_pierce_test's)
            if p3['in_cmb'] and not cm_ and p3.get('cmb'):
                c0_ = p3.pop('cmb'); c1_, m1_ = h.read(CHARS, 0x40 * 0xB0), h.read(MONS + 0xB0 * 0x80, 60 * 0xB0)

                def u_desc(r_, u_):
                    nm_ = bytes(r_[0:12]).split(b'\0')[0].decode('latin1', 'replace')
                    return (f'unit {u_:#x} {nm_!r} level {r_[0x13]} max HP {struct.unpack_from(">h", r_, 0x10)[0]} MP {r_[0x12]}, '
                            f'attack {r_[0x14]}/{r_[0x85]} defence {r_[0x15]}/{r_[0x86]} agility {r_[0x16]}/{r_[0x87]} (base/now)')
                ch_ = []
                for base_, old_, new_, n_ in ((0, c0_['c'], c1_, 0x40), (0x80, c0_['m'], m1_, 60)):
                    for k_ in range(n_):
                        o_, n2_ = old_[0xB0 * k_:0xB0 * k_ + 0xB0], new_[0xB0 * k_:0xB0 * k_ + 0xB0]
                        if struct.unpack_from('>h', n2_, 0x10)[0] <= 0: continue
                        hp0_, hp1_ = struct.unpack_from('>h', o_, 0x82)[0], struct.unpack_from('>h', n2_, 0x82)[0]
                        if hp0_ != hp1_ or o_[0x84] != n2_[0x84] or o_[0x9B:0xA3] != n2_[0x9B:0xA3]:
                            ch_.append(f'{u_desc(n2_, base_ + k_)}: HP {hp0_} -> {hp1_}, MP {o_[0x84]} -> {n2_[0x84]}'
                                       + (f', status {o_[0x9B:0xA3].hex()} -> {n2_[0x9B:0xA3].hex()}' if o_[0x9B:0xA3] != n2_[0x9B:0xA3] else ''))
                at_ = c0_['att']
                if at_ is None: at_s = 'not seen'
                else:
                    ar_ = (c1_ if at_ < 0x80 else m1_)[0xB0 * (at_ & 0x7F):0xB0 * (at_ & 0x7F) + 0xB0]
                    at_s = u_desc(ar_, at_) + f', HP {struct.unpack_from(">h", ar_, 0x82)[0]}'
                say(f'  frame {f}: COMBAT frames {c0_["f"]}-{f} (bank {c0_["bank"]} battle row {c0_["row"]}): the attacker {at_s}'
                    + (f' (the word 0x06087E98: {c0_["tgt"]:#x})' if c0_['tgt'] is not None else '') + '; '
                    + ('; '.join(ch_) if ch_ else 'no unit\'s HP, MP or status changed'))
        p3['in_cmb'] = cm_
        ad = aid_due() if in_battle and (snap.bank, scene()[0]) not in force_win else None
        alt_fw = alt_hold = False                            # (22 Dec 2026, wfp2) the alternation's battles: --first-win
        if in_battle and (snap.bank, scene()[0]) in alt_rows and alt_on(snap.done):
            alt_fw = first_win is not None and (snap.bank, scene()[0]) == first_win[:2] and n_alt[0] >= first_win[2]
            alt_hold = not alt_fw
        fl_key = (snap.bank, scene()[0])
        nl_ = loss_nalt.get(fl_key, 0)
        if in_battle and force_loss.get(fl_key) and (
                (nl_ >= 0 and n_alt[0] >= nl_ and applied[0] and applied[0][0] == battle_id() & 0xFF
                 and f - applied[0][1] >= loss_after[fl_key]) or
                (nl_ < 0 and f - b_start >= loss_after[fl_key] and h.r32(0x0601621C) == 0)):   # --force-loss (SYNTHETIC)
            ld = h.read(gs() + 0x100, 1)[0]
            h.write(CHARS + 0xB0 * ld + 0x82, b'\x00\x00')
            force_loss[fl_key] -= 1
            lost_at[0] = (snap.bank, scene()[0], f)
            ob_ = 2 if snap.bank == 1 else 1                 # (22 Dec 2026, wfw1: WX4 A) both forces' gold at the fall
            p3['gold'] = dict(f=f, bank=snap.bank, live=snap.gold, other=snap.store(FORCE[ob_] - 1), ob=ob_)
            say(f'  frame {f}: GOLD at the fall: bank {snap.bank}\'s force (the fallen leader\'s) {snap.gold}, bank {ob_}\'s '
                f'force (in its store) {p3["gold"]["other"]}')
            say(f'  frame {f}: unit {ld} (the leader) to 0 HP, ' + (f'{f - applied[0][1]} frames after battle {applied[0][0]:#x} '
                f'came back from its record, {n_alt[0]} alternation switches done' if nl_ >= 0 else
                f'{f - b_start} frames into the battle (no record needed)') + ' (--force-loss, SYNTHETIC)')
        if in_battle and alt_on(snap.done) and p3.get('gold') is None:
            # (22 Dec 2026, 19:06, wfw1: wfw1_p15_wc2's fall in play had no gold lines) the leader brought down in play while both
            # battles are on: both forces' gold taken as --force-loss takes it, in the frame the leader's HP is first 0
            ld_ = h.read(gs() + 0x100, 1)[0]
            r_ = h.read(CHARS + 0xB0 * ld_, 0x84)
            hp_, mhp_ = struct.unpack_from('>h', r_, 0x82)[0], struct.unpack_from('>h', r_, 0x10)[0]
            if mhp_ > 0 and hp_ <= 0 and p3.get('nat_hp', 1) > 0:
                ob_ = 2 if snap.bank == 1 else 1
                p3['gold'] = dict(f=f, bank=snap.bank, live=snap.gold, other=snap.store(FORCE[ob_] - 1), ob=ob_, play=True)
                say(f'  frame {f}: GOLD at the fall: bank {snap.bank}\'s force (the fallen leader\'s) {snap.gold}, bank {ob_}\'s '
                    f'force (in its store) {p3["gold"]["other"]} (the leader, unit {ld_}, brought down in play: HP {hp_} of {mhp_})')
            p3['nat_hp'] = hp_ if mhp_ > 0 else 1
        if ad and ad[0] is not None and f - b_start >= a.aid_after and (f - b_start - a.aid_after) % 3000 == 0:
            fl_ = lambda x: h.read(FLAGS + (x >> 3), 1)[0] >> (x & 7) & 1
            setf = lambda x: h.write(FLAGS + (x >> 3), bytes([h.read(FLAGS + (x >> 3), 1)[0] | 1 << (x & 7)]))
            if ad[0] == 'cell':
                h.write(CHARS + 0x7C, b'\x12'); h.write(CHARS + 0x7E, b'\x13')
                say(f'  frame {f}: unit 0 set on cell (18, 19), region 3 (--split-aids, SYNTHETIC: before {ad[1]})')
            elif ad[0] == 'parts' and fl_(0x854) and not fl_(0x855) and not fl_(0x213):
                setf(0x213); say(f'  frame {f}: flag 0x213 set, region 3: part B (--split-aids, SYNTHETIC)')
            elif ad[0] == 'parts' and fl_(0x855) and not fl_(0x856) and not fl_(0x217):
                setf(0x217); say(f'  frame {f}: flag 0x217 set, region 7: part C a round on (--split-aids, SYNTHETIC)')
            elif isinstance(ad[0], int) and not fl_(ad[0]):
                setf(ad[0]); say(f'  frame {f}: flag {ad[0]:#x} set (--split-aids, SYNTHETIC: before {ad[1]})')
        if (ad and ad[0] is not None) or alt_hold:
            pass                                         # (before its cut: no forced win; wfp2: the alternation's battles)
        elif in_battle and f - b_start > (600 if quick_win.get((snap.bank, scene()[0])) == done or alt_fw else a.ai) \
                and f % (300 if not forced_win else 3000) == 0:
            en_ = enemies()
            ex_ = battle_exit.get((snap.bank, scene()[0]))
            if en_ and ex_:                                  # --battle-exit (SYNTHETIC): the victory's scene and entry
                h.write(gs() + 0x10, struct.pack('>HH', *ex_))
                say(f'  frame {f}: the battle\'s exit set to {ex_[0]}.{ex_[1]} (--battle-exit, SYNTHETIC)')
            kf_key = (snap.bank, scene()[0])
            only = kill_first.get(kf_key) if not forced_win and kf_key not in kill_done and not a.kill_in_action else None
            if only and kf_key in kill_invert:               # `~ID,ID` (30 Nov 2026, S1's battle B3: the first boss alone): every
                hit = [r for r in en_ if (r - MONS) // 0xB0 not in only]    # enemy but those, which must all stand
                if sum((r - MONS) // 0xB0 in only for r in en_) < len(only) and f - b_start < 20000: hit = []
            else:
                hit = [r for r in en_ if (r - MONS) // 0xB0 in (only or ())]
            if a.kill_in_action and kf_key in kill_first and kf_key not in kill_done:
                pass                                         # (--kill-in-action: the fall waits for a combat scene, no bare forced win)
            elif only and kf_key not in kill_invert and len(hit) < len(only) and f - b_start < 20000:
                pass                                         # (until all of them stand: a later group arrives by its round)
            elif only and kf_key in kill_invert and not hit:
                pass                                         # (the ones to spare are not all up yet)
            elif en_ and only and hit:                       # --kill-first: those units alone; the game's own rules end it
                for r in hit: h.write(r + 0x82, b'\x00\x00')
                forced_win = True; since = 0
                kill_done.add(kf_key)                        # (a resumed battle's forced wins then drop every enemy)
                say(f'  frame {f}: forced win, units {", ".join(hex((r - MONS) // 0xB0) for r in hit)} alone to 0 HP '
                    f'(--kill-first; {len(en_) - len(hit)} others standing)')
                kill_watch[0] = f
            elif en_ and (kill_rw or (kill_watch[0] is not None and f - kill_watch[0] < 2400)):
                pass                                         # (30 Nov 2026) a --kill-first fall's combat and its after-action
                # block (slot 8's cut, the win check) come first: b3f_proofB's plain forced win 468 frames later, in the same
                # combat, dropped the second boss too and the game took its both-down rule
            elif en_:
                for r in en_: h.write(r + 0x82, b'\x00\x00')
                forced_win = True; since = 0
                say(f'  frame {f}: forced win ({len(en_)} enemies to 0 HP)')
        if kill_watch[0] is not None and f % 10 == 0 and in_battle and not enemies():
            say(f'  frame {f}: every other enemy fell by the game\'s own rules ({f - kill_watch[0]} frames after --kill-first)')
            kill_watch[0] = None
        if f % 600 == 0:
            bad = lambda p: any(lo <= p <= hi for lo, hi in crash_handlers.fault_ranges(h.read)) or not (
                0x06000000 <= p < 0x06100000 or 0x02000000 <= p < 0x02800000 or 0x00200000 <= p < 0x00300000)
            p = pc()
            if bad(p) and p < 0x00080000:                    # the BIOS ROM: a BIOS call caught in the act (img_c, S1's
                for _ in range(60): step(set())              # 102 at its load: 0x00001FC2) is a fault only if it stays
                p = pc()
            if bad(p):
                stop = f'a fault, PC {p:08X}'; h.screenshot(os.path.join(a.out, 'fault.png')); break
        if a.end_after and p3['end_at'] is None and not egress and not any(force_loss.values()) and (a.egress or a.force_loss) \
                and all(r_['setup'] for r_ in p3['restarts']) and all(x['back'] for x in p3['egr']) \
                and (p3['restarts'] or p3['egr']) and trig_again():
            p3['end_at'] = f + a.end_after
            say(f'  frame {f}: every --force-loss and --egress used and back: the run stops at frame {p3["end_at"]} (--end-after)')
        if p3['end_at'] is not None and f >= p3['end_at']:
            stop = '--until: --end-after'; break
        if f - last_switch_f > a.give_up:
            stop = f'no switch for {a.give_up} frames'; break
        control = menu_at is not None and f - menu_at > a.control
        long_battle = in_battle and f - b_start >= 30000 and (f - b_start) % 9000 < 1   # (one that its forced wins don't end)
        stuck = since > a.stuck and (still > a.stuck or since > a.film)
        if not control and not stuck and not long_battle: continue
        # the guide: the next switch's stretch, scene and move
        due = sws[done] if done < len(sws) else None
        due = end_armed(snap.bank, snap.done) or due         # (22 Dec 2026, wfp1) the playing bank's armed end first
        if due is None: continue                             # past the last switch: S3 plays on
        if due['bank_out'] != snap.bank:
            stop = f'switch {done + 1} is due in bank {due["bank_out"]}, but bank {snap.bank} plays'; break
        if in_battle and not long_battle: continue           # (a battle: its forced wins; a move only after 30,000)
        if a.states and not control:                         # (where the game sat, before the guide's move)
            h.save_state(os.path.join(states, f'stuck_{f}.state'))
        # cancel: the field menu closed (and the sub-menus the confirm taps opened in it). (14 Dec 2026) only while a menu or
        # window is up, never on the bare field: with DOOR_B (x008.c, 12 Dec) a cancel press there walks the leader to the
        # nearest exit or door (region word 0 = 16, x008_door_go); sync_r12b's last presses took S1 out of West Saraband's
        # gate (exit 1, 41.8) before the meeting's cell 2. The field menu byte alone is 0 in a sub-menu (sync_r12c: the
        # menu stayed up and no forced move landed): X003's open windows count too (campsel_shots.windows)
        def menu_up():
            if h.read(FIELD_MENU, 1)[0]: return True
            pool = h.r32(WIN_POOL)
            for k in range(12):
                w = WINDOWS + 56 * k; v = h.r32(w + 4)
                if v == w or pool <= v < pool + 255 * 48: return True
            return False
        for _ in range(90): step({PAD['A']} if _ % 30 in range(10, 14) and menu_up() else set())
        for _ in range(60): step(set())
        ev = next((e for e in events if not e[4] and (e[0], e[1]) == (snap.bank, scene()[0])), None) if control else None
        if ev:                                               # --event: the scene's own step-on event or exit, as the
            ev[4] = True                                     # leader walking onto its cell would set it
            if ev[2] == 'cell':                              # a door's event (key bits 0x100-0x300: the walk blocked
                t = h.r32(EVENTS)                            # for 7 frames, facing the key's angle; X008 region2):
                for k in range(256):                         # the leader turned to it and pushing, as at the door
                    e0, e1 = h.r16(t + 12 * k), h.r16(t + 12 * k + 2)
                    if e0 == 0xFFFF: break
                    if e0 & 15 == 2 and e1 & 0xFF == ev[3]:
                        o = h.r32(UNIT_OBJS + 4 * h.read(gs() + 0x100, 1)[0])
                        if e0 & 0x200 or e1 & 0x800: h.write(o + 8, struct.pack('>H', (e0 if e0 & 0x200 else e1) & 0xF000))
                        if e0 & 0x100: h.write(WALK_BLOCKED, struct.pack('>I', 8))
                        break
            h.write(h.r32(FIELD) + (0 if ev[2] == 'cell' else 4), struct.pack('>I', ev[3]))
            how = f'{ev[2]} {ev[3]} of scene {ev[1]} (SYNTHETIC step: the region word the leader\'s walk onto it sets)'
            if (snap.bank, scene()[0]) == (due['bank_out'], due['from']): how_sw = how
            say(f'  frame {f}: control in scene {scene()}: {how}')
            since, still, menu_at = 0, 0, None
            continue
        todo = [b for b in due.get('battles', []) if b not in played[snap.bank]]
        if again[0] and again[0][0] == snap.bank and scene()[0] != again[0][1]:   # (28 Nov 2026) the lost battle again
            how = f'forced move to battle row {again[0][1]} (lost: fought again)'; goto(again[0][1], 0)
            say(f'  frame {f}: {"control" if control else "stuck"} in scene {scene()}: {how}')
            since, still, menu_at = 0, 0, None
            continue
        if due.get('hold') and scene()[0] == due['from']:   # (phase 3) its cut is the game's own: wait for it
            since, still, menu_at = 0, 0, None
            continue
        if todo and scene()[0] != todo[0]:
            how = f'forced move to battle row {todo[0]} (the stretch\'s)'; goto(todo[0], 0)
        elif scene()[0] == due['from'] and due['to'] != 'any':
            how = f'forced move {due["from"]} -> {due["to"]} (switch {done + 1}\'s move)'; how_sw = how
            goto(due['to'], due.get('entry') if due.get('entry') is not None else 1)
        elif scene()[0] == due['from']:
            how = f'forced move {due["from"]} -> {due["from"] + 1 if due["from"] + 1 != scene()[0] else due["from"] - 1} (switch {done + 1}: any move)'
            how_sw = how
            goto(due['from'] + 1, 1)
        else:
            via_ = next((v for v in vias if not v[2] and v[0] == snap.bank), None)
            if via_ and scene()[0] != via_[1]:                # (28 Nov 2026) --via: a scene the guide would skip
                via_[2] = True
                how = f'forced move to scene {via_[1]} (--via)'; goto(via_[1], 1)
            else:
                how = f'forced move to scene {due["from"]} (switch {done + 1}\'s scene)'; goto(due['from'], 1)
        say(f'  frame {f}: {"control" if control else "stuck"} in scene {scene()}: {how}')
        since, still, menu_at = 0, 0, None
    say(f'# the run ended at frame {f}: {done} of {len(sws)} switches; ' + (stop or 'the frame budget'))
    if a.rc_log:                                         # (22 Dec 2026, 19:06, wfw1) --rc-log's count
        mv_, at_ = rc_state()
        h1_ = rc_hits(mv_, at_) if mv_ is not None else None
        say(f'# RCHIT: {rc_st["hits"]} reads served from the cache seen and checked: {rc_st["bad"]} with bytes other than the '
            f'disc\'s, {rc_st["keybad"]} with a key other than the file\'s directory entry; the cache\'s hit counter '
            + (f'{rc_st["h0"][1]} at frame {rc_st["h0"][0]} (the first hit seen) -> {h1_} at the end ({h1_ - rc_st["h0"][1]} more after '
               f'it)' if rc_st['h0'] and h1_ is not None else f'not read ({rc_st["err"] or "no hit seen"})'))
    if p3['conv'] or p3['restarts'] or p3['egr']:
        say(f'# phase 3: {len(p3["conv"])} old-save conversions, {len(p3["restarts"])} restarts ('
            + ', '.join(f'frame {r_["f"]} ' + ('ok' if all(x[1] for x in r_['checks']) and r_['setup'] and not r_['heal'][1]
                                                   and (r_.get('gold') or (0, 0, 0, True))[3] else 'FAIL')
                        + ('' if r_.get('gold') else ' (no gold measured)')
                        for r_ in p3['restarts']) + f'), {len(p3["egr"])} Egress (' + ', '.join(
                f'bank {x["bank"]} frame {x["f"]}: back {x["back"]}' for x in p3['egr']) + ')')
    with open(os.path.join(a.out, 'sync_run.md'), 'w', encoding='utf-8', newline='\n') as md:
        md.write(f'# The Synchronology\'s scripted run ({os.path.basename(a.image)})\n\n')
        md.write(f'{done} of {len(sws)} switches in {f} frames; ' + (f'stopped: {stop}' if stop else 'the frame budget ran out')
                 + '; first failure: ' + (first_fail[0] or 'none') + '.\n\n')
        md.write('| # | Switch | Frame | How | Checks |\n|---|---|---|---|---|\n')
        for sw, fr, hw, checks in report:
            name = (f'{sw["name"]} #{sw["n"]}: ' if sw and sw.get('key') == 'alt' else f'{sw["name"]}: ' if sw and sw.get('key') == 'end'
                    else '') + (f'{sw["seq"] + 1}: {sw["out"]} {sw["from"]} -> {sw["to"]} into {sw["into"]}' if sw else 'start')
            bad = [x for x in checks if not x[1]]
            md.write(f'| {sw["seq"] + 1 if sw else ""} | {name} | {fr} | {hw} | ' +
                     (f'{len(checks)} ok' if not bad else 'FAIL: ' + '; '.join(f'{n}: {fmt(g)} (want {fmt(w)})' for n, _, g, w in bad))
                     + ' |\n')
        if cutins:
            md.write('\n## Line cuts\' other halves (phase 2)\n\n| Frame | Bank | Scene | Cut | Frames unseen | Shown from | Want | |\n'
                     '|---|---|---|---|---|---|---|---|\n')
            for fr, bk, sc, nm, n, got, want, ok in cutins:
                md.write(f'| {fr} | {bk} | {sc} | {nm} | {n} | {got:#x} | {hex(want) if want is not None else "-"} | '
                         f'{"ok" if ok else "FAIL"} |\n')
        if splits:
            md.write('\n## Split battles (phase 3): records kept and applied\n\n| Frame | What | Battle | Where / when | State | Check |\n'
                     '|---|---|---|---|---|---|\n')
            for fr, what, bid, where, st, chk in splits:
                md.write(f'| {fr} | {what} | {bid:#x} | {where} | {st} | {chk or ""} |\n')
        if retries:
            md.write('\n## The waterfall\'s retries (a resumed battle lost)\n\n| Frame | Done bits cleared | Bank | Scene |\n'
                     '|---|---|---|---|\n')
            for fr, gone_, bk, sc in retries:
                md.write(f'| {fr} | {", ".join(str(x) for x in gone_) or "none (B10 won: kept)"} | {bk} | {sc} |\n')
        if codeskips:
            md.write('\n## Unseen runs to a code point (phase 3)\n\n| From | To | Bank | Scene | Message shown from |\n'
                     '|---|---|---|---|---|\n')
            for f0, f1, bk, sc, m_ in codeskips:
                md.write(f'| {f0} | {f1} | {bk} | {sc} | {m_:#x} |\n')
        if firsts:
            md.write('\n## The first line shown after each switch\n\n| Switch | Frame of the switch | Frame | Bank | Scene | Message |\n'
                     '|---|---|---|---|---|---|\n')
            for k_, fs, fr, bk, sc, m_ in firsts:
                md.write(f'| {k_} | {fs} | {fr} | {bk} | {sc} | {m_:#x} |\n')
        if a.switch_black and (sw_tab or swm[0] is not None):   # (22 Dec 2026, wfp5) every switch's black and song
            if swm[0] is not None: sw_close(swm[0], cut=True)
            md.write('\n## Every switch: black and the song (phase 5, --switch-black)\n\nFrom the frame the done bit is seen. Runs: '
                     'D = frames with the picture black (level under 3), L = lit, in order (a switch with the emblem: its picture '
                     'is the first L). "The scene lit": the first lit run of 600 frames, within 2,400 frames.\n\n'
                     '| Switch | Done bit (frame) | Runs | Black before the scene | The scene lit (frame) | Done bit to the scene | '
                     'Music changes (frame: id) | Last music change - the scene lit | SEQ group (1ST 0x0602831C) |\n'
                     '|---|---|---|---|---|---|---|---|---|\n')
            for x in sw_tab:
                la_ = x['long_at']
                last_ = x['snd'][-1][0] if x['snd'] else None
                md.write(f'| {x["name"]}{" (cut short)" if x.get("cut") else ""} | {x["sw"]} | {x["runs_s"]} | {x["black_all"]} | '
                         f'{la_ or "-"} | {la_ - x["sw"] if la_ else "-"} | '
                         f'{"; ".join(f"{fr_}: {v:#x}" for fr_, v in x["snd"]) or "-"} | '
                         f'{last_ - la_ if la_ and last_ is not None else "-"} | '
                         f'{x["grp0"]}{" -> " + ", ".join(f"{v} ({fr_})" for fr_, v in x["grps"]) if x["grps"] else " kept"} |\n')
        if alt_tab or n_alt[0]:                              # (22 Dec 2026, wfp2) the waterfall's alternation
            byn = {}
            for x in alt_tab: byn.setdefault(x['name'], []).append(x)
            md.write(f'\n## The waterfall\'s alternation (phase 2): {n_alt[0]} switches (' +
                     ', '.join(f'{nm} {sum(1 for r_ in report if r_[0] and r_[0].get("key") == "alt" and r_[0]["name"] == nm)}'
                               for nm in sorted({x["name"] for x in alts})) + ')\n\n'
                     '| # | Switch | Round ended | Record (frame) | Switch (frame) | First black | Black frames | Other battle lit (frame) | '
                     'Round end to lit |\n|---|---|---|---|---|---|---|---|---|\n')
            for x in alt_tab:
                md.write(f'| {x["n"]} | {x["name"]} | {x["round"]} | {x["r"]} | {x["sw"]} | {x["d0"]} | {x["dark"]} | '
                         f'{x["lit_at"] if x["lit_at"] else "not lit"} | {x["lit_at"] - x["r"] if x["lit_at"] else "-"} |\n')
            for nm, xs in sorted(byn.items()):
                ok_ = [x for x in xs if x['lit_at']]
                if ok_:
                    md.write(f'\n{nm}: {len(ok_)} measured; black {min(x["dark"] for x in ok_)}-{max(x["dark"] for x in ok_)} frames '
                             f'(mean {sum(x["dark"] for x in ok_) / len(ok_):.0f}); round end to lit {min(x["lit_at"] - x["r"] for x in ok_)}-'
                             f'{max(x["lit_at"] - x["r"] for x in ok_)} (mean {sum(x["lit_at"] - x["r"] for x in ok_) / len(ok_):.0f})\n')
        if a.song_log:                                       # (22 Dec 2026, wfw1) WP2 B / WP2r A
            rows_ = song_st['rows']
            md.write(f'\n## The music (--song-log, wfw1)\n\nEvery request queued to 1ST\'s music queue ("asked"), every change of '
                     f'slot 0\'s song ("playing") and of the SEQ group loaded ("SEQ group"), {len(rows_)} rows. Slot 0 at the end: '
                     f'{song_st["cur"]:#x}, the group {song_st["grp"]}.\n\n| Frame | Bank | Scene | What | Id |\n|---|---|---|---|---|\n'
                     if song_st['cur'] is not None else '\n## The music (--song-log, wfw1)\n\nNothing sampled.\n')
            for fr_, bk_, sc_, wh_, v_ in rows_[:400]:
                md.write(f'| {fr_} | {bk_} | {sc_} | {wh_} | {v_:#x} |\n')
            if len(rows_) > 400: md.write(f'\n({len(rows_) - 400} more rows in the log: SONG lines)\n')
        if trig:
            md.write('\n## Triggers in the two battles (phase 2)\n\n| Frame | Bank | Scene | Round | Flag | What | Record waiting | '
                     'Alternation on (switches) |\n|---|---|---|---|---|---|---|---|\n')
            for fr, bk, sc, rd, fl, what, w_, on_, na in trig:
                md.write(f'| {fr} | {bk} | {sc} | {rd} | {fl:#x} | {what} | {hex(w_) if w_ is not None else "none"} | '
                         f'{"yes (" + str(na) + ")" if on_ else "no"} |\n')
        if p3['conv'] or p3['restarts'] or p3['egr']:       # (22 Dec 2026, wfp3) phase 3 of the owner's new order
            md.write('\n## Phase 3: old saves (WO9 A), restarts (WO3 B), Egress (WO6 A)\n\n')
            for fr, bk, sc, new_, nx in p3['conv']:
                md.write(f'- frame {fr}: an old save\'s done bits {new_} set in bank {bk} scene {sc} (no switch); next switch {nx + 1}\n')
            for r_ in p3['restarts']:
                bad_ = [x for x in r_['checks'] if not x[1]]
                md.write(f'- frame {r_["f"]}: RESTART from bank {r_["bank"]} scene {r_["scene"]}: '
                         + ('checks ok' if not bad_ else 'FAIL ' + '; '.join(f'{n_}: {fmt(g_)} (want {fmt(w_)})' for n_, _, g_, w_ in bad_))
                         + (f'; set-up at frame {r_["setup"][0]} (bank {r_["setup"][1]} scene {r_["setup"][2]}), {r_["heal"][0]} living '
                            f'members healed: ' + ('ok' if not r_['heal'][1] else 'FAIL ' + ', '.join(r_['heal'][1][:6]))
                            if r_['setup'] else '; NO set-up seen') + f'; lit from frame {r_["lit"]}'
                         + (f'; gold ' + ', '.join(f'bank {b_} {r_["gold"][0]["live"] if b_ == r_["gold"][0]["bank"] else r_["gold"][0]["other"]}'
                                                   f' -> {r_["gold"][1].get(b_)}' for b_ in sorted(r_['gold'][2]))
                            + (' ok' if r_['gold'][3] else ' FAIL') if r_.get('gold') else '') + '\n')
            for x in p3['egr']:
                md.write(f'- frame {x["f"]}: Egress in bank {x["bank"]} battle row {x["row"]} after {x["alt"]} alternation switches '
                         f'(home {x["rec"][0]} {x["rec"][1]:#x}); left: {x["left"]}; back in at frame {x["back"]}; lit from frame {x["lit"]}\n')
        if a.cards:
            md.write('\n## Chapter title cards (--cards)\n\n| Frame | Bank | Scene | Stile in VDP1 memory |\n|---|---|---|---|\n')
            for fr, bk, sc, who in cards:
                md.write(f'| {fr} | {bk} | {sc} | ' + (', '.join(f'{d} STTL1 stile {n}' for d, n in who) or 'none known')
                         + ' |\n')
    h.save_state(os.path.join(a.out, 'end.state'))
    print('wrote', os.path.join(a.out, 'sync_run.md'))
    sys.exit(0 if first_fail[0] is None and (stop is None or stop.startswith('--until')) else 1)


if __name__ == '__main__':
    main()
