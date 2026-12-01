"""Headless story run of one scenario (docs/ROADMAP.md phase 1): where does the story go, and where
does it break?

    python -I story_run.py IMAGE SCENARIO OUT_DIR [--frames 400000] [--work WORK] [--from N] [--vanilla]
                           [--standalone] [--cart none|4mb] [--ai 6000] [--stuck 9000] [--states]

--standalone [--cart none|4mb] (18 Nov 2026): a Definitive Standalone image (S1, S2; tools/nightly.py's story_s1 and
story_s2): no scenario question; the new game goes from the name entry straight into the scenario's own first scene
(emu/standalone_battle.py's boot), which is when X002's scene table pointer (0x06030260) moves onto the bank's rows. The
rows' battle numbers and text banks are then read from that table in RAM (the image numbers its files its own way), the
file names stay the port's (Work/port/<S>bank/scenes.json). --cart: the emulated cartridge (the nightly: the image's
build record, none when it doesn't need it).

--campsel auto|on|off (26 Nov 2026): the all-in-one Definitive (template `definitive`, with or without the Synchronology)
opens its Campaign select in Gabriel's room with the cursor on Scenario 1. auto (the default): when the image's build
record (IMAGE.sf3sync.json, image_has.campaign_select) lists it, the run holds its own buttons in Gabriel's room until
emu/campsel_nav.py has moved the cursor to the scenario and chosen it (the choice byte 0x060FC440 checked: 0x10 + the bank);
S3 then goes on as --vanilla, S1 and S2 as --standalone (their own X1DREAM, title input and name entry in their bank).
Before this, a confirm tap took Scenario 1 for any scenario: own_start.py's S3 run went into S1's opening (space-1).

IMAGE: an image prefix (IMAGE.cue), build 54 or later. SCENARIO: s1, s2 or s3. The image is
cold-booted, Begin taken in Gabriel's file menu (an empty backup RAM lists it first), the heroes'
names kept, and the scenario chosen when Gabriel asks (cart/banks.c dream_fade). Then the run follows
the game:

- cutscenes and dialogue: confirm tapped every 40 frames;
- battles (a scene whose row has a battle id): the force's units fight AI vs AI (record +0x96, as
  combat_test.py); after --ai frames without the battle ending, every enemy on the field drops to
  0 HP (a forced win), so the battle's aftermath is still followed;
- field scenes where the player has control (the field menu opened on a confirm tap, and no new
  message for 600 frames) or nothing new happens for --stuck frames: the run takes the scene's
  exits as a player walking onto them would (an exit id written to the field state +4, so X002's
  own warp rules and story guards apply), destinations not visited yet first, never past a story
  battle still to play (an exit into a later story battle waits); when no exit moves the game on,
  it goes to the next story battle not yet played (the scenario's battle rows in order), like the
  debug scene select, through one of the scene's own warps rewritten in RAM. --from N starts by moving to story battle N (0-based).
  Exits taken this way skip door handlers (talk entries examined with A that set a flag, then take
  the exit): S1's multi-room maps pick the room to draw from such flags (X1SARA2's shop door sets
  0x303), so a room entered by the runner can come out black with its sprites drawn.

Logged per step: frame, scene and entry, the scene's file, battle id, leader, force size, what
happened (moved on by itself, forced move, battle won by AI / forced, fault with PC). Writes
OUT_DIR/story_<scenario>.md (the checklist with results), a screenshot per step and a log;
--states also saves a state at every scene change (OUT_DIR/states), to replay a fault from there.

Transcript (build 65): every message the game opens (the reader's message id, 0x06023B04), decoded
from the scene's own text bank (the scene row's X5 file on the image), to OUT_DIR/text_<scenario>.md,
flagged when the id is past the bank's end (the game shows "?"), the text is empty, or a ported
scene shows a shared-range id (below 0x900: system text, or a renumbering slip); plus a screenshot
of each new message once its window is drawn (OUT_DIR/msg, --msg-shots at most): 70 frames after X003's
window table (0x0603BEC0, 12 x 56 bytes) goes from empty to in use, once per scene and message (the id
is set long before the window opens, and moves on when the line ends)."""
import os, sys, re, json, struct, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
# (1 Dec 2026) long runs read the image from memory (libretro_host SF3_CDCACHE: the core's CD read thread froze long runs
# during CD loading; the drive's timing is unchanged); SF3_CDCACHE=0 opts out
os.environ.setdefault('SF3_CDCACHE', '1')
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(HERE, '..', 'tools', 'disc'))
sys.path.insert(0, os.path.join(HERE, '..', 'tools', 'text'))
import x5lib
from libretro_host import Host
from state_patch import offsets
from iso import Iso
import crash_handlers

MSG = 0x06023B04
TABLE = 0x06030260             # the scene table X002 reads (16 bytes a row: +2 the X1 file, +4 the battle, +6 the X5 file)
NOT_BANK = {0, 0x0602F7D0, 0x027E0000}   # S3's own table, SF3X's copy in the cartridge (banks_s1test.NOT_S1)
CARTS = {'none': 'None', '4mb': 'Extended RAM (4MB)'}
SELECT_Q = {'s1': 0x1203, 's2': 0x1204, 's3': 0x1205}   # Gabriel's question k (message 0x1202 + k) shows 0x1203 + k at its Yes/No
BANK = {'s1': 1, 's2': 2, 's3': 0}
CHARS, MONS = 0x06033BE0, 0x0602BAA0
FIELD_MENU = 0x060304BB        # field state +0x0B: 1 while the field menu is open (only when the player has control)
CRASH = [(0x0601056C, 0x060105A0), (0x06010610, 0x06010636)]
CAMPSEL_DOWNS = {'s1': 0, 's2': 1, 's3': 2}   # the Campaign select's cursor starts on Scenario 1 (emu/campsel_nav.py, both
#                                              the Definitive's list and the Synchronology's, whose entry is above it)


def campsel_on(a):
    """--campsel on|off, or auto: the image's build record (IMAGE.sf3sync.json, the builder's) says it has the list"""
    if a.campsel != 'auto': return a.campsel == 'on'
    try: return bool(json.load(open(a.image + '.sf3sync.json', encoding='utf-8')).get('image_has', {}).get('campaign_select'))
    except (OSError, ValueError, AttributeError): return False


def scene_rows(image, work, bank):
    """{scene: (file name, battle id, X5 file id)} of the bank's scene table"""
    if bank == 0:
        iso = Iso(image + ' (Track 1).bin'); ents = list(iso.walk()); by = {}
        for e in ents: by.setdefault(e['dirindex'], e['name'])   # (26 Nov 2026) the root's (S3's) file of an id: the all-in-one's
        # subdirectories repeat the ids (S3's rows were named S2/..., so an S3 run on it had no story battles)
        x2 = next(e for e in ents if e['name'] == 'X002.BIN'); d = iso.read(x2['lba'], x2['size'])
        out = {}
        for k in range(169):
            r = struct.unpack_from('>8H', d, 0x57D0 + 16 * k)
            out[k] = (by.get(r[1], '?'), r[2], r[3])
        return out
    tag = {1: 'S1', 2: 'S2', 3: 'PD'}[bank]
    rows = list(json.load(open(os.path.join(work, 'port', f'{tag}bank', 'scenes.json'), encoding='utf-8'))['banks'].values())[0]['rows']
    num = lambda v: int(v, 0) if isinstance(v, str) else int(v)
    out = {}
    for k, r in enumerate(rows):
        n = r['note'].split('(')[-1].rstrip(')') if '(' in r['note'] else r['note']
        out[k] = (n, num(r['chp']), num(r['x5']))
    return out


class Texts:
    """message id -> text in a scene's own bank (the X5 file its row names), read from the image"""
    def __init__(self, image):
        self.iso = Iso(image + ' (Track 1).bin'); self.by = {}; self.cache = {}
        for e in self.iso.walk():                    # (26 Nov 2026) the all-in-one's subdirectories repeat the ids: the
            self.by.setdefault(e['dirindex'], e)     # root's file (walked first) is S3's, not S2's file of that id

    def get(self, x5, mid):
        if x5 not in self.cache:
            e = self.by.get(x5)
            try:
                self.cache[x5] = (e['name'], x5lib.X5(self.iso.read(e['lba'], e['size']), e['name']).strings) if e else (None, None)
            except ValueError:                       # not a text bank (another bank's file of that id): no text logged
                self.cache[x5] = (e['name'], None)
        name, strings = self.cache[x5]
        if strings is None: return name, None, 'NO BANK'
        if mid >= 0xB00: return name, None, 'virtual'
        if mid >= len(strings): return name, None, f'OUT OF RANGE ({len(strings)} strings)'
        t = x5lib.codes_to_text(strings[mid])
        plain = ''.join(ch for ch in re.sub(r'\{[0-9A-F]{4}\}', '', t) if ch.strip())
        return name, t, ('EMPTY' if not plain else '')


def story_battles(rows, scenario):
    """the story battles in order: rows whose file is X1BTL<scenario digit>nn, by battle id"""
    pre = {'s1': 'X1BTL1', 's2': 'X1BTL2', 's3': 'X1BTL3'}[scenario]
    lim = {'s1': 129, 's2': 229, 's3': 329}[scenario]
    bs = [(k, f, b) for k, (f, b, x5) in rows.items() if b and f.startswith(pre) and f[5:8].isdigit() and int(f[5:8]) <= lim]
    seen, out = set(), []
    for k, f, b in sorted(bs, key=lambda x: (int(x[1][5:8]), x[0])):
        if f not in seen: seen.add(f); out.append((k, f, b))
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('image'); ap.add_argument('scenario', choices=['s1', 's2', 's3']); ap.add_argument('out')
    ap.add_argument('--frames', type=int, default=400000); ap.add_argument('--work', default='P:/Projects/Modding - SF3 Project/Work')
    ap.add_argument('--from', dest='start', type=int, default=None); ap.add_argument('--ai', type=int, default=6000)
    ap.add_argument('--stuck', type=int, default=9000)
    ap.add_argument('--states', action='store_true', help='save a state at every scene change (OUT/states)')
    ap.add_argument('--msg-shots', type=int, default=6000, help='screenshots of new messages, at most')
    ap.add_argument('--vanilla', action='store_true', help='an original or translated disc (no SF3X): the new game '
                    'starts when the game leaves Gabriel\'s room, without a scenario question')
    ap.add_argument('--standalone', action='store_true', help='a Definitive Standalone image (S1, S2): the new game goes '
                    'straight into the scenario\'s own first scene, the bank\'s scene table in once it does')
    ap.add_argument('--cart', choices=sorted(CARTS), help='the emulated cartridge (default the host\'s, the 4 MB one)')
    ap.add_argument('--campsel', choices=('auto', 'on', 'off'), default='auto', help='the all-in-one\'s Campaign select in '
                    'Gabriel\'s room: the scenario chosen there (auto: when the image\'s build record lists it); S3 then runs as '
                    '--vanilla, S1 / S2 as --standalone')
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    bank = BANK[a.scenario]
    rows = scene_rows(a.image, a.work, bank)
    rows0 = scene_rows(a.image, a.work, 0) if bank else rows     # Gabriel's room and the select run in S3's bank
    in_bank = [not bank]                                         # True once the scenario's portal (0x1C0+) has run
    battles = story_battles(rows, a.scenario)
    bram = os.path.join(a.out, 'bram')                  # empty backup RAM: Gabriel's menu offers Begin first
    if os.path.isdir(bram):
        for n in os.listdir(bram): os.remove(os.path.join(bram, n))
    os.makedirs(bram, exist_ok=True)
    h = Host(saves=bram, options={'beetle_saturn_cart': CARTS[a.cart]} if a.cart else None); h.load_game(a.image + '.cue')
    log = open(os.path.join(a.out, f'story_{a.scenario}.log'), 'w', encoding='utf-8')
    def say(t):
        print(t, flush=True); log.write(t + '\n'); log.flush()
    def gs(): return h.r32(0x0602A054)
    def scene():
        g = gs()
        return (h.r16(g + 0x10), h.r16(g + 0x12)) if 0x06000000 <= g < 0x06100000 else (None, None)
    def mpc():
        st = h.state_bytes()
        if st[:7] == b'RASTATE':
            p = 8
            while p + 8 <= len(st):
                t_, ln = st[p:p + 4], struct.unpack('<I', st[p + 4:p + 8])[0]
                if t_ == b'MEM ': st = st[p + 8:p + 8 + ln]; break
                p += 8 + ((ln + 7) & ~7)
        o = offsets(st); ad, n = o[('SH2-M', 'PC')]; return struct.unpack_from('<I', st, ad)[0]
    def force_size():
        d = h.read(0x06030FA0, 32)
        return sum(1 for i in range(60) if (d[i // 2] >> (4 if i & 1 else 0)) & 7)
    def goto(s, e):
        """move to scene s, entry e. From a field scene through the game's own exit handling: the
        first warp word of the current scene's section (scene file header slot 2) is rewritten to
        lead to s.e and its exit requested (mode 999 is not taken in ordinary rooms: only Gabriel's
        exit reads a rewritten scene). Elsewhere (a battle) mode 999, as before."""
        g = gs(); cur = h.r16(g + 0x10)
        p = h.r32(0x0605E018)
        if 0x0605E000 <= p < 0x06068000 and not h.r16(g + 0x18):
            sec = None
            for k in range(1000):
                w = h.r32(p + 4 * k)
                if w in (0x1FF, 0xFFFFFFFF): break
                if (w >> 9) & 0x3F == 0: sec = w & 0x1FF; continue
                if sec == cur:
                    ex = (w >> 9) & 0x3F
                    h.write(p + 4 * k, struct.pack('>I', e << 27 | 0xFFF << 15 | ex << 9 | s))
                    h.write(h.r32(0x0602A06C) + 4, struct.pack('>I', ex))
                    return 'warp'
        h.write(g + 0x10, struct.pack('>HH', s, e)); h.write(h.r32(0x0602A06C) + 4, struct.pack('>I', 999))
        return '999'
    # boot: Start through the attract (0x2B.4) and the title (X1OPMOV, 0.1); in Gabriel's room (X1DREAM,
    # 1.1) confirm through his lines and the file menu's first choice (Begin on an empty backup RAM),
    # Start + confirm through the name entry; then Gabriel asks whose story (build 54): No to the others,
    # Yes to ours
    f, chosen, dream = 0, None, False
    # (26 Nov 2026) the all-in-one Definitive: its Campaign select opens in Gabriel's room with the cursor on Scenario 1,
    # so a confirm tap there started S1 whatever the scenario (an S3 run, own_start.py's too, went into S1's opening).
    # Until the list is chosen only campsel_nav's buttons go in; then S3 goes on as --vanilla (its room, then the opening)
    # and S1 / S2 as --standalone (their X1DREAM in their bank, the bank's table in RAM from their first scene)
    nav = None
    if campsel_on(a):
        from campsel_nav import CampselNav, list_open
        nav = CampselNav(CAMPSEL_DOWNS[a.scenario]); nav.said = False
        if a.scenario == 's3': a.vanilla = True
        else: a.standalone = True
        say(f'the image has the Campaign select: Scenario {a.scenario[1]} chosen there ({CAMPSEL_DOWNS[a.scenario]} DOWN from Scenario 1)')
    iso_ = Iso(a.image + ' (Track 1).bin')
    dr = next(e for e in iso_.walk() if e['name'] == 'X1DREAM.BIN')
    dream_hdr = struct.unpack_from('>I', iso_.read(dr['lba'], 0x800), 8)[0]
    def gabriel_no(buttons):
        """No (Saturn B) in Gabriel's room to 0x96E "remind me what happened..." (debug mode only, so a
        released game never asks) and 0x99E "name the rest of your companions?" (confirm taps would
        type six katakana into every name: S3's Donhort and Kate showed as アアアアアア). At a Yes/No the
        reader has already moved on to the next line (0x96F, 0x99F "Good, good. Their names are fine")."""
        if buttons == {0} and h.r32(MSG) in (0x96F, 0x99F) and h.r32(0x0605E008) == dream_hdr: return {8}
        return buttons
    while f < 30000:
        sc, en = scene()
        dream = dream or (sc, en) == (1, 1)
        if sc is not None and sc >= 0x1C0: in_bank[0] = True            # the scenario's portal (during boot too)
        m = h.r32(MSG)
        if 0x1203 <= m <= 0x1206:
            press = 0 if m == SELECT_Q[a.scenario] else 8             # B (Saturn A) = Yes, A (Saturn B) = No
            h.buttons = {press} if f % 40 in range(20, 24) else set()
            if press == 0 and f % 40 == 23: chosen = chosen or f
        elif dream or (a.standalone and sc is not None and 2 <= sc <= 4):   # Start: the name entry's Done (20 Nov 2026: a
            # Standalone's own title, file menu and name entry, scenes 2-4 on its bank's table, take the same input)
            h.buttons = {0} if f % 40 in range(20, 24) else {3} if f % 120 in range(80, 84) else set()
        else:
            h.buttons = {3} if f > 900 and f % 120 in range(60, 64) else set()
        if nav is not None:
            # the list: only the cursor's buttons. (30 Nov 2026) Only while the list is really up: in the one Gabriel's room the
            # wake-up lines and the room's Begin need the harness's own buttons first (as the load work's story_t.py did)
            if nav.chosen is None and (sc, en) == (1, 1) and list_open(h): h.buttons = set()
            h.buttons = nav.buttons(h, h.buttons)
            if nav.choice is not None and not nav.said:
                nav.said = True
                want = 0x10 + BANK[a.scenario]
                say(f'Campaign select: chosen at frame {nav.chosen}, choice byte {nav.choice:#x} (want {want:#x})')
                if nav.choice != want: say('scenario select not reached (the Campaign select took another entry)'); return
        h.buttons = gabriel_no(h.buttons)
        h.run(1); f += 1
        if a.vanilla and not a.standalone and dream and not chosen and sc not in (None, 1): chosen = f   # left Gabriel's room
        if a.standalone and not chosen and h.r32(TABLE) not in NOT_BANK and 0x06000000 <= h.r32(TABLE) < 0x06100000                 and sc is not None and 4 < sc < 0x1C0:
            chosen = f                                                # the scenario's own first scene: its bank's table,
            # past its own title's scenes (20 Nov 2026: the layer boots into the bank, so the table is in from power-on;
            # 26 Nov 2026: on the all-in-one past the portal, 0x1C0+, that leads from S3's Gabriel's room into the bank)
        if chosen and f - chosen > (10 if a.standalone else 600): break   # Gabriel's room has faded out
    if not chosen: say('new game not reached (the bank\'s scene table never came in)' if a.standalone else 'scenario select not reached'); return
    if a.standalone:
        # the image's own scene table, now in RAM: its battle numbers and text banks (a Standalone image numbers its files
        # its own way: the port's X5 ids are the all-in-one's); the names stay the port's (the image's are _SS*/_2S*)
        t = h.r32(TABLE); d = h.read(t, 16 * len(rows)); odd = []
        for k in list(rows):
            r = struct.unpack_from('>8H', d, 16 * k)
            if r[2] != rows[k][1]: odd.append(k)
            rows[k] = (rows[k][0], r[2], r[3])
        rows0, in_bank[0] = rows, True
        battles = story_battles(rows, a.scenario)
        if odd: say(f'note: {len(odd)} rows of the image\'s table have another battle number than the port\'s: {odd[:12]}')
    say(f'# {a.scenario}: new game chosen at frame {f}; {len(battles)} story battles: ' + ', '.join(f'{fn} (row {k})' for k, fn, b in battles))
    steps, last, since, in_battle, b_start, forced_win, next_b = [], None, 0, False, 0, False, 0
    jump = a.start is not None                                        # --from N: to story battle N at once
    if a.start is not None:
        next_b = a.start
    done_battles = set()
    shots = 0
    visited, tried = set(), {}
    later = {k: i for i, (k, fn, b) in enumerate(battles)}           # story battle rows -> their place in order
    def flag(n): return h.read(0x06030FA0 + (n >> 3), 1)[0] >> (n & 7) & 1
    def next_exit(sc):
        """(exit id, destination) of the scene's next untried open exit (warp table, header slot 2:
        sections headed by the scene number, bits 14..9 zero; entries {entry 31..27, guard flag 26..15
        (set = closed; 0x7FF/0xFFF none), exit id 14..9, scene 8..0}), unvisited destinations first"""
        p = h.r32(0x0605E018)
        if not 0x0605E000 <= p < 0x06068000: return None
        cands, cur, ahead = [], None, set()
        for k in range(1000):
            w = h.r32(p + 4 * k)
            if w == 0xFFFFFFFF: break
            if (w >> 9) & 0x3F == 0:
                cur = w & 0x1FF
                if cur == 0x1FF: break
                continue
            g, ex, dst = (w >> 15) & 0xFFF, (w >> 9) & 0x3F, w & 0x1FF
            if cur != sc: continue
            if later.get(dst, -1) > next_b: ahead.add(ex)              # this exit can lead past a story battle
            if ex not in tried.get(sc, set()) and (g in (0x7FF, 0xFFF) or not flag(g)):
                cands.append((ex, dst))
        # not past a story battle still to play, whichever of the exit's guarded entries the game picks
        # (S3 X1DIDO? exit 5: read as scene 128, taken to battle 5's row 8 while battles 3-4 were unplayed)
        cands = [c for c in cands if c[0] not in ahead]
        cands.sort(key=lambda e: (e[1] in visited, e[0]))
        return cands[0] if cands else None
    def enemies(alive=True):
        """records of the enemies on the field (+0x99 set, side +0x97 not 0), with HP if alive"""
        out = []
        for i in range(0x80, 0xBC):
            r = MONS + 0xB0 * i
            if h.read(r + 0x99, 1)[0] and h.read(r + 0x97, 1)[0] != 0 and (h.r16(r + 0x82) or not alive): out.append(r)
        return out
    msgs, menu_at = set(), None
    texts = Texts(a.image)
    os.makedirs(os.path.join(a.out, 'msg'), exist_ok=True)
    tx = open(os.path.join(a.out, f'text_{a.scenario}.md'), 'w', encoding='utf-8')
    tx.write('| Frame | Scene | File | Bank | Message | Flag | Text |\n|---|---|---|---|---|---|---|\n')
    shot_at, mshots, prev_m, win_open, shot_ids = [], 0, None, False, set()
    def note_msg(m, prev):
        """a message the game just opened: decode it from the scene's bank, flag it, queue a screenshot.
        The reader moves the current message on after each line (0x06023B04 += 1), so a conversation's
        last line leaves it one past: at the bank's end that is no "?" box (S1 X1BTL02 0x9A0)."""
        sc_, en_ = scene()
        if sc_ is not None and sc_ >= 0x1C0: in_bank[0] = True; return      # a portal: no text of its own
        if sc_ is None or not 0 < m < 0x10000: return
        fn, bid, x5 = (rows if in_bank[0] else rows0).get(sc_, ('?', 0, None))
        bname, t, flag_ = texts.get(x5, m) if x5 is not None else (None, None, 'NO BANK')
        if not flag_ and bank and m < 0x900: flag_ = 'shared range'
        if (flag_.startswith('OUT OF RANGE') and prev is not None and m == prev + 1 and t is None
                and f'({m} strings)' in flag_): flag_ = 'end of bank (reader +1)'
        tx.write(f'| {f} | {sc_}.{en_} | {fn} | {bname} | {m:#x} | {flag_} | '
                 + (t or '').replace('|', '/').replace('\n', ' ')[:160] + ' |\n'); tx.flush()
        if flag_ and flag_ not in ('shared range', 'virtual', 'end of bank (reader +1)'): say(f'  frame {f}: message {m:#x} in scene {sc_} ({fn}): {flag_}')
    def tick(buttons):
        """one frame; True when the game moved on (a new scene, or a message not seen in this scene)"""
        nonlocal f, prev_m, win_open, mshots
        h.buttons = gabriel_no(buttons); h.run(1); f += 1
        m = h.r32(MSG)
        if m != prev_m: note_msg(m, prev_m); prev_m = m
        tab = h.read(0x0603BEC0, 12 * 56)
        now_open = any(tab[56 * i:56 * i + 4] != bytes(4) for i in range(12))
        if now_open and not win_open and mshots < a.msg_shots:   # a window just opened: its line, drawn
            sc_ = scene()[0]
            if (sc_, m) not in shot_ids:
                shot_ids.add((sc_, m)); shot_at.append((f + 70, f'{len(steps):03d}_{sc_}_')); mshots += 1
        win_open = now_open
        while shot_at and shot_at[0][0] <= f:
            # named by the message current when taken: a short line can be over by then (S2 X1BTL52 0x9EF's
            # shot showed Galm's next window opening)
            h.screenshot(os.path.join(a.out, 'msg', shot_at.pop(0)[1] + f'{h.r32(MSG) & 0xFFFF:04x}.png'))
        if m not in msgs: msgs.add(m); return True
        return scene() != last
    while f < a.frames:
        sc, en = scene()
        cur = (sc, en)
        if cur != last and sc is not None:
            if sc >= 0x1C0: in_bank[0] = True                         # the scenario's portal: its bank from here
            name, bid, _x5 = (rows if in_bank[0] else rows0).get(sc, ('?', 0, None))
            g = gs()
            step = dict(frame=f, scene=sc, entry=en, file=name, battle=bid, leader=h.read(g + 0x100, 1)[0],
                        force=force_size(), how=steps[-1]['next'] if steps and 'next' in steps[-1] else 'start')
            if steps: steps[-1].setdefault('result', 'moved on by itself')
            steps.append(step)
            say(f'frame {f}: scene {sc} entry {en} {name}' + (f' BATTLE {bid:#x}' if bid else '') +
                f', leader {step["leader"]}, force {step["force"]} ({step["how"]})')
            visited.add(sc); msgs = {h.r32(MSG)}; menu_at = None
            if a.states:
                os.makedirs(os.path.join(a.out, 'states'), exist_ok=True)
                h.save_state(os.path.join(a.out, 'states', f'{len(steps):03d}_{sc}_{en}.state'))
            last, since = cur, 0
            in_battle = bool(bid); b_start = f; forced_win = False
            if bid:
                tried.clear()                                         # the story moved on: exits may lead elsewhere now
                for i, (k, fn, b) in enumerate(battles):
                    if k == sc: done_battles.add(i); next_b = max(next_b, i + 1)
        moved = tick({0} if f % 40 in range(20, 24) else set())       # confirm: dialogue and battle menus
        since = 0 if moved else since + 1
        if moved: menu_at = None
        elif not in_battle and menu_at is None and h.read(FIELD_MENU, 1)[0]: menu_at = f   # the field menu opened: the player has control
        if steps and f - steps[-1]['frame'] == 240 and shots < 400:             # once the scene has faded in
            h.screenshot(os.path.join(a.out, f'{a.scenario}_{len(steps):03d}_{sc}.png')); shots += 1
        if in_battle and f % 30 == 0:
            for i in range(60):
                r = CHARS + 0xB0 * i
                if h.read(r, 1)[0] and h.read(r + 0x99, 1)[0] and h.read(r + 0x97, 1)[0] == 0: h.write(r + 0x96, b'\x01')
        if in_battle and not forced_win and f - b_start > a.ai and f % 300 == 0 and (en_ := enemies()):
            for r in en_: h.write(r + 0x82, b'\x00\x00')
            forced_win = True; since = 0
            steps[-1]['forced_win'] = len(en_)
            say(f'  frame {f}: forced win ({len(en_)} enemies to 0 HP)')
        if f % 600 == 0:
            pc = mpc()
            # (1 Dec 2026) a sample inside the BIOS (below 0x80000) is the backup library's BIOS routine of a save (the chapter
            # save of X1RAIL1: a one-frame call at frame +150 of the scene, 171,000 in the 1 Dec run, which looked like a
            # fault): sampled again over the next frames, a fault only when it is still there after 30 frames
            for _ in range(30):
                if pc >= 0x80000: break
                tick(set()); pc = mpc()
            # 16 Nov 2026: this image's own handlers (vector table in RAM), CRASH stays as a floor (see crash_handlers.py)
            if any(lo <= pc <= hi for lo, hi in CRASH + crash_handlers.handler_ranges(h.read)) or not (0x06000000 <= pc < 0x06100000 or 0x02000000 <= pc < 0x02800000 or 0x00200000 <= pc < 0x00300000):
                steps[-1]['result'] = f'FAULT, PC {pc:08X}'
                say(f'  frame {f}: FAULT pc {pc:08X}'); h.screenshot(os.path.join(a.out, f'{a.scenario}_fault.png')); break
        control = menu_at is not None and f - menu_at > 600
        if since <= a.stuck and not control: continue
        # the player has control, or nothing new for --stuck frames
        if not in_battle and not (jump and control):                  # --from: the first control jumps
            took = False
            while not took and (ex := next_exit(sc)) is not None:
                tried.setdefault(sc, set()).add(ex[0])
                for k in range(90): tick({8} if k % 30 in range(10, 14) else set())   # cancel: close the field menu
                for k in range(60): tick(set())
                h.write(h.r32(0x0602A06C) + 4, struct.pack('>I', ex[0]))
                for k in range(600):
                    if tick(set()): took = True; break
                if not took: h.write(h.r32(0x0602A06C) + 4, bytes(4))     # not taken: withdraw the request
                if took or scene() != cur:
                    steps[-1]['result'] = 'player control'
                    steps[-1]['next'] = f'exit {ex[0]} (to scene {ex[1]})'
                    say(f'  frame {f}: player control: took exit {ex[0]} toward scene {ex[1]}')
                    took = True
            menu_at = None
            if took: since = 0; continue
            if control and since <= a.stuck: continue                 # no exit led anywhere new: wait for --stuck
        if next_b >= len(battles):
            steps[-1]['result'] = 'stuck, no story battle left'; say(f'  frame {f}: stuck; all story battles visited'); break
        k, fn, b = battles[next_b]
        steps[-1]['result'] = ('battle did not end' if in_battle else 'stuck, no exit moved the game on')
        steps[-1]['next'] = f'forced move to story battle {next_b + 1} ({fn})'
        say(f'  frame {f}: {steps[-1]["result"]}: forced move to {fn} (row {k})')
        h.screenshot(os.path.join(a.out, f'{a.scenario}_{len(steps):03d}_{sc}_stuck.png'))
        jump = False
        if not in_battle:
            for j in range(90): tick({8} if j % 30 in range(10, 14) else set())   # cancel: close the field menu
            for j in range(60): tick(set())
        next_b += 1
        if goto(k, 0) == 'warp':                                      # the rewritten warp not taken (S2 X1SNIOKI,
            for j in range(600):                                      # unified76): mode 999 instead
                if scene() != cur: break
                tick(set())
            else:
                g = gs(); h.write(g + 0x10, struct.pack('>HH', k, 0)); h.write(h.r32(0x0602A06C) + 4, struct.pack('>I', 999))
        since = 0
    steps[-1].setdefault('result', 'run ended')
    tx.close()
    h.close()
    with open(os.path.join(a.out, f'story_{a.scenario}.md'), 'w', encoding='utf-8') as md:
        md.write(f'# Story run: {a.scenario} ({os.path.basename(a.image)}, {f} frames)\n\n')
        md.write('| # | Frame | Scene | Entry | File | Battle | Leader | Force | Reached by | Result |\n|---|---|---|---|---|---|---|---|---|---|\n')
        for i, s in enumerate(steps):
            res = s['result'] + (f'; forced win ({s["forced_win"]} enemies)' if 'forced_win' in s else '')
            md.write(f'| {i + 1} | {s["frame"]} | {s["scene"]} | {s["entry"]} | {s["file"]} | {hex(s["battle"]) if s["battle"] else ""} '
                     f'| {s["leader"]} | {s["force"]} | {s["how"]} | {res} |\n')
        missing = [fn for i, (k, fn, b) in enumerate(battles) if i not in done_battles]
        md.write(f'\nStory battles reached: {len(done_battles)} of {len(battles)}' + (f'; not reached: {", ".join(missing)}' if missing else '') + '\n')
    print('wrote', os.path.join(a.out, f'story_{a.scenario}.md'))


if __name__ == '__main__':
    main()
