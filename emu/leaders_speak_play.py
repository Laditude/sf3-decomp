"""Leaders Speak in play (25 Nov 2026, tools/text/leaders_speak.py): a shared conversation played in Beetle and every
message the game shows read from X003's message state, not from pictures.

    python -I emu/leaders_speak_play.py sync IMAGE OUT --layer-map MAP [--frames 120000] [--target 1:43:X5SARA3 ...]
    python -I emu/leaders_speak_play.py standalone IMAGE OUT --scenario S1|S2 [--target 1:43:X5SARA3:1:2]

What is read: X003's code buffer (TEXT_BUF 0x0603C660, decomp/s3/x003.c: the message's codes as x003_expand wrote them,
which the window's task types into its text streams; names expanded) each frame it changes, with the message counter
(0x06023B04: the id x022_say opened; it moves on when the line ends), the bank (the Synchronology's campaign block, else
the image's own) and the scene. For each TARGET (bank:scene:the scenario disc's X5 bank) the lines data/text/
leaders_speak.csv fills there are looked up at their port ids (the port's shift, leaders_speak.find_shift) and checked:
the text shown at that id is the hero's line (the words of the source line, names aside: 80% of them), not silent.

sync: emu/sync_run.py's run of the Synchronology (an all-in-one built with chronological-cut) with the meetings played by
the game's own events (--event 1:43:cell:2, 2:48:cell:10: the region word the leader's walk onto the cell sets,
SYNTHETIC as sync_run says); it stops once every target's last filled line has been shown.
standalone: a Definitive Standalone image: the new game (as emu/story_run.py --standalone boots it), confirm taps until
the player has control, then a forced move to the target scene (SYNTHETIC: one of the scene's warp words rewritten, as
story_run's) and the cell's event (SYNTHETIC: the region word), the conversation by the game.
save (round 39, 26 Nov 2026): a Standalone image and one of the user's real saves (--save BRAM:NAME from Work/saves, put
as it is in the internal backup RAM; Gabriel's room continues it), then the game (run_save): confirm tapped, a battle's
force AI-led, the Yes/No before a target line answered --answer yes|no; the line Synbios says after it is checked as
that answer gives it (Yes: S2's Yes line at the silent line's own id; No: S2's No line at the row's port_id, and the
silent line's own id not shown), and the flag the answer sets (ANSWER_FLAG) read at the end. SYNTHETIC only if asked:
--win-after N (the save's battle won by the enemies' HP to 0), --goto SCENE.ENTRY (a forced move at control).
    python -I emu/leaders_speak_play.py save IMAGE OUT --save "ExternalBackupRAM - 2 - Battle 13 to Battle 22.bin:SFORCE31_08"
                                         --target 1:20:X5BTL115 --answer no [--also 0x867] [--frames N]
Writes OUT/leaders_speak_play.md (each target line: frame, counter, the text shown, PASS / FAIL) and OUT/messages.tsv
(every message shown)."""
import os, sys, re, csv, json, struct, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
os.environ.setdefault('SF3_WORK', os.path.normpath(os.path.join(ROOT, '..', '..', 'Work')))
for d_ in (HERE, os.path.join(ROOT, 'tools', 'text'), os.path.join(ROOT, 'tools', 'disc')):
    if d_ not in sys.path: sys.path.insert(0, d_)
import leaders_speak as LS                                  # noqa: E402
import x5lib                                                # noqa: E402

TEXT_BUF, MSG, GSP, FIELD, FIELD_MENU = 0x0603C660, 0x06023B04, 0x0602A054, 0x0602A06C, 0x060304BB
TEXT_IDX = 0x0603C64C                                       # X003's next place in TEXT_BUF (u8: a ring of 256 codes)
MENU_WORDS = {'yes', 'no'}                                  # the Yes/No's own labels (X003 prints them at the line's counter)
EVENTS, UNIT_OBJS, WALK_BLOCKED = 0x06023AB0, 0x0605C5B0, 0x0605B0D8
TAG = {1: 'S1', 2: 'S2', 0: 'S3'}


def render(codes):
    out = []
    for c in codes:
        if c == 3: out.append('\n')
        elif 0x20 <= c < 0x7F: out.append(chr(c))
        else: out.append('{%04X}' % c)
    return ''.join(out)


def words(t):
    return re.findall(r"[a-z']+", re.sub(r'\{[0-9A-F]{4}\}', ' ', t).lower())


class Targets:
    """the lines to check: {(bank, scene): {port id: (disc id, the source line's words)}}. A line after a Yes/No (a fill
    row with a "no" row beside it, round 39) is looked for as ANSWER gives it: yes, the Yes line at its own port id; no,
    the No line at the row's port_id (the scene C shows it there), and then its own id must not show (avoid). SCENE may
    name several scenes joined by "+" (S1's X5TWN108 serves 70 and 71)"""
    def __init__(self, specs, answer='yes'):
        rows = LS.table()
        discs = LS.Discs()
        import added_lines
        self.want, self.slots, self.avoid = {}, {}, {}
        for spec in specs:
            b, scs, x5 = spec.split(':')[:3]
            b, tag = int(b), TAG[int(b)]
            fills = [r for r in rows if r['scenario'] == tag and r['bank'] == x5 and r['status'] == 'fill']
            nos = {r['id']: r for r in rows if r['scenario'] == tag and r['bank'] == x5 and r['status'] == 'no'}
            port = os.path.join(os.environ['SF3_WORK'], 'port', tag + 'bank', 'mod', added_lines.port_name(tag, x5 + '.BIN'))
            ps = x5lib.X5(open(port, 'rb').read(), port).strings
            shift = LS.find_shift(ps, discs.bank(tag, x5 + '.BIN'), [r['id'] for r in fills])
            if shift is None: sys.exit(f'{spec}: no shift for the port\'s ids')
            d, slots, avoid = {}, {}, {}
            for r in fills:
                use, pid, how = r, r['id'] + shift, ''
                if r['id'] in nos:
                    slots[pid] = r['id']                   # the counter while the Yes/No is up (the question is pid - 1)
                    how = ' (Yes)'
                    if answer == 'no':
                        avoid[pid] = r['id']
                        use, pid, how = nos[r['id']], nos[r['id']]['port_id'], f' (No, at 0x{nos[r["id"]]["port_id"]:X})'
                t, sb, ids = use['sources'][0]
                src = [discs.bank(t, sb + '.BIN')[i] for i in ids]
                d[pid] = (r['id'], set(w for s in src for w in words(x5lib.codes_to_text(LS.parts(s)[1] + [0]))),
                          f'{t} {sb} ' + '+'.join(f'0x{i:X}' for i in ids) + how)
            for sc in map(int, scs.split('+')):
                self.want[(b, sc)], self.slots[(b, sc)], self.avoid[(b, sc)] = d, slots, avoid
        self.seen = {}                                     # (bank, scene, port id) -> [(frame, text)]

    def done(self):
        return all(any((b, sc, k) in self.seen for k in d) and (b, sc, max(d)) in self.seen for (b, sc), d in self.want.items())


def ring_page(ring, start):
    """the codes of TEXT_BUF's ring (256 codes) from START to the page's closing code (the buffer is not cleared after it;
    0x01 a page's end, 0x02 / 0x1E the message's, unless it is the previous code's parameter)"""
    codes = []
    for n in range(256):
        c = struct.unpack_from('>H', ring, 2 * ((start + n) & 0xFF))[0]
        if c == 0: break
        codes.append(c)
        if c in (0x01, 0x02, 0x1E) and (n == 0 or codes[-2] not in x5lib.CTRL_PARAMS): break
    return codes


class Capture:
    """TEXT_BUF read each frame it or X003's index into it changes. (26 Nov 2026, round 39) TEXT_BUF is a ring of 256
    codes (x003.c PUT: the index TEXT_IDX 0x0603C64C kept as a u8) and X003 expands a message a page at a time, each page
    after the one before: a page that follows a page's end (0x01) where the index stood is read from there, everything
    else from the ring's start (where a new message begins: the text reset). Before, only the ring's start was read, so a
    second page that did not wrap round to it was never seen (r39l: S2 0x8EE and 0x90E, both two pages, read as 50 % /
    42 % of their words)"""
    def __init__(self, out, targets, bank_of, armed=lambda: True):
        self.tsv = open(os.path.join(out, 'messages.tsv'), 'w', encoding='utf-8', newline='\n')
        self.tsv.write('frame\tbank\tscene\tcounter\ttext\n')
        self.last, self.t, self.bank_of, self.f, self.armed, self.prev = None, targets, bank_of, 0, armed, None
        self.w, self.ring = None, None

    def follows(self, ring, w0, w1):
        """the codes from w0 (the index before) to w1 are a page just written after a page's end"""
        old = self.ring
        if old is None or w0 is None or w0 == w1: return False
        end = struct.unpack_from('>H', old, 2 * ((w0 - 1) & 0xFF))[0]
        par = struct.unpack_from('>H', old, 2 * ((w0 - 2) & 0xFF))[0]
        if end != 0x01 or par in x5lib.CTRL_PARAMS: return False
        n = (w1 - w0) & 0xFF
        if len(ring_page(ring, w0)) != n: return False   # (exactly one page, its closing code just before the index)
        new = sum(old[2 * ((w0 + i) & 0xFF):2 * ((w0 + i) & 0xFF) + 2] != ring[2 * ((w0 + i) & 0xFF):2 * ((w0 + i) & 0xFF) + 2]
                  for i in range(n))
        return 2 * new >= n                              # (written this frame, not old codes)

    def frame(self, h):
        self.f += 1
        head = h.read(TEXT_BUF, 256)
        w = h.r32(TEXT_IDX) & 0xFF
        if head == self.last and w == self.w: return
        ring = h.read(TEXT_BUF, 0x200)
        start = self.w if w != self.w and self.follows(ring, self.w, w) else 0
        self.last, self.w, self.ring = head, w, ring
        codes = ring_page(ring, start)
        if not codes or codes == self.prev: return     # (the same line: the counter may have moved on since)
        self.prev = codes
        g = h.r32(GSP)
        sc = h.r16(g + 0x10) if 0x06000000 <= g < 0x06100000 else None
        m, b = h.r32(MSG), self.bank_of(h)
        text = render(codes)
        self.tsv.write(f'{self.f}\t{b}\t{sc}\t0x{m:X}\t' + text.replace('\n', ' / ').replace('\t', ' ') + '\n'); self.tsv.flush()
        if self.armed() and (b, sc) in self.t.want and (m in self.t.want[(b, sc)] or m in self.t.avoid.get((b, sc), ())):
            self.t.seen.setdefault((b, sc, m), []).append((self.f, text))


def report(out, targets, how, required=None):
    """REQUIRED (the save mode): the counters the run must reach; another line not shown is listed, not counted"""
    L = [f'# Leaders Speak in play ({os.path.basename(out)})', '', how, '',
         '| Bank | Scene | Line (disc id / counter) | Source | Frame | The text X003 shows (TEXT_BUF) | Result |', '|---|---|---|---|---|---|---|']
    ok = bad = 0
    for (b, sc), d in targets.want.items():
        for pid, (did, want, src) in sorted(d.items()):
            seen = targets.seen.get((b, sc, pid))
            if not seen and required is not None and pid not in required:
                L.append(f'| {b} | {sc} | 0x{did:X} / 0x{pid:X} | {src} | - | (not shown) | not in this run (another conversation) |')
                continue
            if not seen:
                L.append(f'| {b} | {sc} | 0x{did:X} / 0x{pid:X} | {src} | - | (not shown) | NOT REACHED |'); bad += 1; continue
            f = seen[0][0]
            text = ' // '.join(dict.fromkeys(t for _, t in seen))     # every page shown at that counter
            got = set(words(text))
            hit = len(want & got) / max(1, len(want))
            res = 'PASS' if hit >= 0.8 else 'FAIL (silent)' if not got else f'FAIL ({hit:.0%} of its words)'
            ok += res == 'PASS'; bad += res != 'PASS'
            L.append(f'| {b} | {sc} | 0x{did:X} / 0x{pid:X} | {src} | {f} | ' + text.replace('\n', ' ').replace('|', '/')[:300] + f' | {res} |')
        for pid, did in sorted(targets.avoid.get((b, sc), {}).items()):     # (a No: the Yes line's own id must not show)
            # (the counter stands at the Yes line's id while the Yes/No is up, and X003 prints the question's YES / NO
            # labels there: those captures are the question, not the line; r39l's first No runs counted "YES" as shown)
            menu = [t for _, t in targets.seen.get((b, sc, pid), []) if set(words(t)) <= MENU_WORDS]
            seen = [x for x in targets.seen.get((b, sc, pid), []) if not set(words(x[1])) <= MENU_WORDS]
            text = (' // '.join(dict.fromkeys(t for _, t in seen)) if seen else '(not shown'
                    + (f'; the Yes/No\'s labels {" / ".join(dict.fromkeys(menu))} at this counter' if menu else '') + ')')
            res = 'FAIL (shown after a No)' if seen else 'PASS'
            ok += res == 'PASS'; bad += res != 'PASS'
            L.append(f'| {b} | {sc} | 0x{did:X} / 0x{pid:X} | the Yes line\'s own id, after a No | {seen[0][0] if seen else "-"} | '
                     + text.replace('\n', ' ').replace('|', '/')[:300] + f' | {res} |')
    L += ['', f'**{ok} PASS, {bad} not**', '']
    open(os.path.join(out, 'leaders_speak_play.md'), 'w', encoding='utf-8', newline='\n').write('\n'.join(L))
    print('\n'.join(L))
    return bad == 0


class Stop(Exception):
    pass


def run_sync(a):
    """sync_run with the capture hooked into the host's frame"""
    import libretro_host, sync_run
    targets = Targets(a.target or ['1:43:X5SARA3', '2:48:X5SAR_W'])
    camp = [None]

    def bank_of(h):
        if camp[0] is None: camp[0] = sync_run.campaign_addr(a.layer_map)
        return h.read(camp[0] + sync_run.C_BANK, 1)[0]
    cap = Capture(a.out, targets, bank_of)
    orig = libretro_host.Host.run
    after = [None]

    def run(self, frames=1):
        r = orig(self, frames)
        cap.frame(self)
        if after[0] is None and targets.done(): after[0] = cap.f + 300
        if after[0] is not None and cap.f >= after[0]: raise Stop()
        return r
    libretro_host.Host.run = run
    events = a.event or ['1:43:cell:2', '2:48:cell:10']
    sys.argv = ['sync_run.py', a.image, a.out, '--layer-map', a.layer_map, '--frames', str(a.frames)] + \
               [x for e in events for x in ('--event', e)]
    try:
        sync_run.main()
    except Stop:
        pass
    return report(a.out, targets, f'The Synchronology (emu/sync_run.py, events {", ".join(events)}: SYNTHETIC steps as sync_run '
                                  f'labels them), {cap.f} frames; image {a.image}.')


def run_standalone(a):
    from libretro_host import Host
    specs = a.target or (['1:43:X5SARA3:1:2'] if a.scenario == 'S1' else ['2:48:X5SAR_W:14:10'])
    b, sc_t, x5, en_t, cell = specs[0].split(':')
    b, sc_t, en_t, cell = int(b), int(sc_t), int(en_t), int(cell)
    targets = Targets([f'{b}:{sc_t}:{x5}'])
    armed = [False]                                         # the target lines count once the cell's event is made
    cap = Capture(a.out, targets, lambda h: b, lambda: armed[0])
    bram = os.path.join(a.out, 'bram')
    os.makedirs(bram, exist_ok=True)
    for n in os.listdir(bram): os.remove(os.path.join(bram, n))
    h = Host(saves=bram, options={'beetle_saturn_cart': 'None'}); h.load_game(a.image + '.cue')
    log = open(os.path.join(a.out, 'play.log'), 'w', encoding='utf-8')

    def say(t):
        print(t, flush=True); log.write(t + '\n'); log.flush()

    def scene():
        g = h.r32(GSP)
        return (h.r16(g + 0x10), h.r16(g + 0x12)) if 0x06000000 <= g < 0x06100000 else (None, None)

    def tick(buttons):
        h.buttons = buttons; h.run(1); cap.frame(h)
    # the new game (emu/story_run.py --standalone): Start through the title, confirm through the file menu's Begin, Start
    # for the name entry's Done; the bank's own first scene comes when the scene table is the bank's (past scenes 2-4)
    f = 0
    while f < 30000:
        sc, en = scene()
        if sc is not None and 2 <= sc <= 4: tick({0} if f % 40 in range(20, 24) else {3} if f % 120 in range(80, 84) else set())
        else: tick({3} if f > 900 and f % 120 in range(60, 64) else set())
        f += 1
        t = h.r32(0x06030260)
        if sc is not None and sc > 4 and t not in (0, 0x0602F7D0, 0x027E0000) and 0x06000000 <= t < 0x06100000: break
    say(f'frame {f}: the new game, scene {scene()}')
    goto_done, event_done, menu_at, since, last_head, end = False, False, None, 0, None, None
    while f < a.frames:
        tick({0} if f % 40 in range(20, 24) else set()); f += 1
        head = (h.r32(MSG), h.read(TEXT_BUF, 64), scene())
        since = 0 if head != last_head else since + 1
        if head != last_head: menu_at = None
        last_head = head
        if menu_at is None and h.read(FIELD_MENU, 1)[0] and since > 60: menu_at = f
        if targets.done() and end is None: end = f + 300
        if end is not None and f >= end: break
        if not (menu_at is not None and f - menu_at > 300): continue
        for k in range(90): tick({8} if k % 30 in range(10, 14) else set()); f += 1      # cancel: the field menu closed
        for k in range(60): tick(set()); f += 1
        menu_at, since = None, 0
        sc, en = scene()
        if sc != sc_t and not goto_done:                  # SYNTHETIC: one of the scene's warp words leads to the target
            p, done = h.r32(0x0605E018), False
            if 0x0605E000 <= p < 0x06068000:
                sec = None
                for k in range(1000):
                    w = h.r32(p + 4 * k)
                    if w in (0x1FF, 0xFFFFFFFF): break
                    if (w >> 9) & 0x3F == 0: sec = w & 0x1FF; continue
                    if sec == sc:
                        ex = (w >> 9) & 0x3F
                        h.write(p + 4 * k, struct.pack('>I', en_t << 27 | 0xFFF << 15 | ex << 9 | sc_t))
                        h.write(h.r32(FIELD) + 4, struct.pack('>I', ex)); done = True; break
            if not done:
                g = h.r32(GSP); h.write(g + 0x10, struct.pack('>HH', sc_t, en_t)); h.write(h.r32(FIELD) + 4, struct.pack('>I', 999))
            goto_done = True
            say(f'frame {f}: control in scene {(sc, en)}: forced move to {sc_t}.{en_t} (SYNTHETIC: ' + ('a warp word rewritten)' if done else 'mode 999)'))
        elif sc == sc_t and not event_done:              # SYNTHETIC: the region word of the cell (sync_run --event)
            t = h.r32(EVENTS)
            for k in range(256):
                e0, e1 = h.r16(t + 12 * k), h.r16(t + 12 * k + 2)
                if e0 == 0xFFFF: break
                if e0 & 15 == 2 and e1 & 0xFF == cell:
                    o = h.r32(UNIT_OBJS + 4 * h.read(h.r32(GSP) + 0x100, 1)[0])
                    if e0 & 0x200 or e1 & 0x800: h.write(o + 8, struct.pack('>H', (e0 if e0 & 0x200 else e1) & 0xF000))
                    if e0 & 0x100: h.write(WALK_BLOCKED, struct.pack('>I', 8))
                    break
            h.write(h.r32(FIELD), struct.pack('>I', cell))
            event_done = armed[0] = True
            say(f'frame {f}: control in scene {(sc, en)}: cell {cell}\'s event (SYNTHETIC: the region word)')
        elif event_done:
            say(f'frame {f}: control again after the event'); break
    h.close()
    return report(a.out, targets, f'{a.scenario} Standalone: the new game, then at the first control a forced move to scene '
                                  f'{sc_t}.{en_t} and cell {cell}\'s event (SYNTHETIC steps), the conversation by the game; '
                                  f'{f} frames; image {a.image}.')


FLAGS, MONS, CHARS = 0x06030FA0, 0x0602BAA0, 0x06033BE0
# the flag each Yes/No sets (round 39): disc id of the silent line -> (flag, the answer that leaves it set)
ANSWER_FLAG = {0x86F: (0x42A, 'yes'), 0x84F: (0x420, 'no'), 0x85C: (0x421, 'no')}


def run_save(a):
    """a Standalone image, the user's real save (--save BRAM:NAME, Work/saves: an original SFORCE31 / SFORCE32 file as it
    is, in the internal backup RAM before the boot) continued in Gabriel's room; then the game: confirm tapped, a battle's
    force AI-led (record +0x96, as guest_control_play / story_run), the Yes/No before a target line answered --answer
    (yes: confirm, no: cancel, Saturn B: X021's question returns 1); a battle that is not the target's won after --win-after
    frames (SYNTHETIC: the enemies' HP to 0, story_run's forced win); with control in the field outside the target scenes, a
    forced move to --goto SCENE.ENTRY (SYNTHETIC: a warp word rewritten, as standalone)"""
    from libretro_host import Host, PAD, POKE_CORE
    if os.path.join(ROOT, 'tools') not in sys.path: sys.path.insert(0, os.path.join(ROOT, 'tools'))
    import save_unified as U, save_stages_play as P
    bram_file, name = a.save.rsplit(':', 1)
    path = os.path.join(os.environ['SF3_WORK'], 'saves', bram_file)
    f_ = [x for x in U.bram_files(open(path, 'rb').read()) if x['name'] == name][0]
    data = f_['data']
    scene0 = struct.unpack_from('>H', data, 0x1C)[0]
    spec = a.target[0]
    b = int(spec.split(':')[0])
    scs = [int(x) for x in spec.split(':')[1].split('+')]
    targets = Targets([spec], a.answer)
    slots = set().union(*[set(targets.slots[(b, sc)]) for sc in scs])
    # the lines the run must show: the choice lines as the answer gives them (the Yes line at its id, the No line at its
    # port_id) and the bank's other fills named by --also (disc ids: the same conversation's)
    required = set()
    for sc in scs:
        for pid, (did, _, _) in targets.want[(b, sc)].items():
            if did in targets.slots[(b, sc)].values() or did in (a.also or []): required.add(pid)
    log = open(os.path.join(a.out, 'play.log'), 'w', encoding='utf-8')
    def say(t):
        print(t, flush=True); log.write(t + '\n'); log.flush()
    say(f'real-play save: the user\'s {name} ({bram_file}; word {struct.unpack_from(">I", data, 8)[0]:#x}, scene {scene0}, '
        f'battle save {(data[0x1AC + (0x103 >> 3)] >> (0x103 & 7)) & 1}), as it is in the internal backup RAM; '
        f'answer {a.answer}; the lines\' counters {sorted(hex(x) for x in set().union(*[set(targets.want[(b, sc)]) for sc in scs]))}')
    bram = os.path.join(a.out, 'bram')
    os.makedirs(bram, exist_ok=True)
    for n in os.listdir(bram): os.remove(os.path.join(bram, n))
    open(os.path.join(bram, os.path.basename(a.image) + '.bkr'), 'wb').write(
        P.bram_image([(name.encode(), f_['comment'], f_['date'], data)]))
    h = Host(core=POKE_CORE, saves=bram, options={'beetle_saturn_cart': 'None'}); h.load_game(a.image + '.cue')
    visited = set()
    cap = Capture(a.out, targets, lambda h: b, lambda: True)

    def scene():
        g = h.r32(GSP)
        return (h.r16(g + 0x10), h.r16(g + 0x12)) if 0x06000000 <= g < 0x06100000 else (None, None)

    def flag(n):
        return h.read(FLAGS + (n >> 3), 1)[0] >> (n & 7) & 1

    def tick(buttons):
        h.buttons = buttons; h.run(1); cap.frame(h)
    # 1. the boot: confirm taps and Start until the save's scene runs (Gabriel's room continues the file)
    f, last = 0, None
    while f < 30000:
        bt = {PAD['B']} if f % 20 in range(0, 3) else set()
        if 900 <= f < 1900 and f % 120 in range(60, 63): bt = {PAD['START']}
        tick(bt); f += 1
        w = scene()
        if w != last: last = w; say(f'boot frame {f}: scene {w}')
        if w[0] == scene0 and h.r32(0x06030260) not in (0, 0x0602F7D0, 0x027E0000): break
    else:
        say('FAIL: the save was not continued'); h.close(); return report(a.out, targets, 'the save was not continued')
    say(f'frame {f}: the save\'s scene {scene0} runs (Gabriel\'s room continued the file)')
    # 2. the game
    start, menu_at, since, last_head, end, goto_done, answered = f, None, 0, None, None, False, []
    sc_since, sc_last = f, None
    while f < a.frames:
        sc, en = scene()
        if sc != sc_last: sc_last, sc_since = sc, f; say(f'frame {f}: scene {(sc, en)}')
        if sc in scs: visited.add(sc)
        m = h.r32(MSG)
        if sc in scs and m in slots:                 # the Yes/No is up (the counter past the question line)
            want_b = PAD['A'] if a.answer == 'no' else PAD['B']
            tick({want_b} if f % 20 in range(10, 13) else set()); f += 1
            if not answered or answered[-1][0] != m:
                answered.append((m, f)); say(f'frame {f}: the Yes/No before counter 0x{m:X}: answering {a.answer}')
            continue
        if f % 30 == 0:                              # the force AI-led in a battle (a field has no units on +0x99)
            for cid in range(60):
                r_ = CHARS + 0xB0 * cid
                if h.read(r_ + 0x99, 1)[0] and h.read(r_ + 0x97, 1)[0] == 0 and h.r16(r_ + 0x82):
                    h.write(r_ + 0x96, b'\x01')
        if a.win_after and sc not in scs and sc == scene0 and f - sc_since > a.win_after and f % 600 == 0:
            n = 0                                    # SYNTHETIC: the forced win (story_run): every enemy on the field to 0 HP
            for mid in range(0x80, 0xBC):
                r_ = MONS + 0xB0 * mid
                if h.read(r_ + 0x99, 1)[0] and h.read(r_ + 0x97, 1)[0] and h.r16(r_ + 0x82):
                    h.write(r_ + 0x82, b'\x00\x00'); n += 1
            if n: say(f'frame {f}: SYNTHETIC forced win: {n} enemies to 0 HP')
        tick({PAD['B']} if f % 40 in range(20, 24) else set()); f += 1
        head = (m, h.read(TEXT_BUF, 64), (sc, en))
        since = 0 if head != last_head else since + 1
        if head != last_head: menu_at = None
        last_head = head
        if menu_at is None and h.read(FIELD_MENU, 1)[0] and since > 60: menu_at = f
        if answered and end is None and all((b, sc_, k) in targets.seen for sc_ in visited for k in required
                                            if k in targets.want[(b, sc_)]):
            end = f + 600
        if end is not None and f >= end: break
        if not (menu_at is not None and f - menu_at > 300): continue
        for k in range(90): tick({PAD['A']} if k % 30 in range(10, 14) else set()); f += 1      # the field menu closed
        for k in range(60): tick(set()); f += 1
        menu_at, since = None, 0
        sc, en = scene()
        if visited and sc not in scs:
            say(f'frame {f}: control in scene {(sc, en)} after the target scene: done'); break
        if a.goto and sc not in scs and not goto_done:  # SYNTHETIC: one of the scene's warp words leads to the target
            sc_t, en_t = map(int, a.goto.split('.'))
            p, done = h.r32(0x0605E018), False
            if 0x0605E000 <= p < 0x06068000:
                sec = None
                for k in range(1000):
                    w = h.r32(p + 4 * k)
                    if w in (0x1FF, 0xFFFFFFFF): break
                    if (w >> 9) & 0x3F == 0: sec = w & 0x1FF; continue
                    if sec == sc:
                        ex = (w >> 9) & 0x3F
                        h.write(p + 4 * k, struct.pack('>I', en_t << 27 | 0xFFF << 15 | ex << 9 | sc_t))
                        h.write(h.r32(FIELD) + 4, struct.pack('>I', ex)); done = True; break
            if not done:
                g = h.r32(GSP); h.write(g + 0x10, struct.pack('>HH', sc_t, en_t)); h.write(h.r32(FIELD) + 4, struct.pack('>I', 999))
            goto_done = True
            say(f'frame {f}: control in scene {(sc, en)}: forced move to {sc_t}.{en_t} (SYNTHETIC: '
                + ('a warp word rewritten)' if done else 'mode 999)'))
    # the answer as the game took it: the flag each Yes/No of the bank sets (ANSWER_FLAG)
    dids = set().union(*[set(targets.slots[(b, sc)].values()) for sc in scs])
    flags = [(fg, flag(fg), int(a.answer == when)) for did, (fg, when) in ANSWER_FLAG.items() if did in dids]
    h.close()
    fl = '; '.join(f'flag 0x{fg:X} = {v} (expected {e} for {a.answer})' for fg, v, e in flags)
    say('the answer\'s flags: ' + fl)
    for sc in scs:                                   # (a scene the game did not take: not reported)
        if sc not in visited and len(scs) > 1:
            targets.want.pop((b, sc), None); targets.avoid.pop((b, sc), None)
    ok = report(a.out, targets, f'{os.path.basename(a.image)}: the user\'s real save {name} ({bram_file}) continued; answer '
                                f'{a.answer} at {", ".join(f"0x{m:X} (frame {fr})" for m, fr in answered) or "no Yes/No"}; '
                                f'the scenes taken {sorted(visited)}; {fl}; {f} frames. SYNTHETIC steps, if any, in play.log.',
                required)
    return ok and bool(answered) and all(v == e for _, v, e in flags)


def from_tsv(a):
    """the report again from a run's OUT/messages.tsv (its captures from frame --after on)"""
    targets = Targets(a.target or ['1:43:X5SARA3', '2:48:X5SAR_W'])
    for ln in open(os.path.join(a.out, 'messages.tsv'), encoding='utf-8').read().split('\n')[1:]:
        if not ln: continue
        f, b, sc, m, text = ln.split('\t', 4)
        if int(f) < a.after or sc == 'None': continue
        key = (int(b), int(sc), int(m, 16))
        if key[:2] in targets.want and key[2] in targets.want[key[:2]]:
            page = re.match(r'.*?(?:\{0001\}|\{0002\}|\{001E\}|$)', text).group(0)   # (a capture of the old cut: to its page's end)
            targets.seen.setdefault(key, []).append((int(f), page.replace(' / ', '\n')))
    return report(a.out, targets, f'Rebuilt from {os.path.join(a.out, "messages.tsv")} (captures from frame {a.after}; '
                                  f'image {a.image}).')


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('mode', choices=('sync', 'standalone', 'report', 'save')); ap.add_argument('image'); ap.add_argument('out')
    ap.add_argument('--after', type=int, default=0, help='report: captures from this frame on')
    ap.add_argument('--layer-map'); ap.add_argument('--scenario', choices=('S1', 'S2'), default='S1')
    ap.add_argument('--target', action='append'); ap.add_argument('--event', action='append')
    ap.add_argument('--frames', type=int, default=120000)
    ap.add_argument('--save', help='save: BRAM:NAME, one of the user\'s files in Work/saves')
    ap.add_argument('--answer', choices=('yes', 'no'), default='yes', help='save: the answer at each Yes/No before a target line')
    ap.add_argument('--win-after', type=int, default=0, help='save: frames in the save\'s own battle (not a target) before '
                    'a forced win (SYNTHETIC); 0 never')
    ap.add_argument('--goto', help='save: SCENE.ENTRY, a forced move there at control outside the target scenes (SYNTHETIC)')
    ap.add_argument('--also', type=lambda v: [int(x, 16) for x in v.split(',')], help='save: other fills (disc ids) the run must show')
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    ok = run_sync(a) if a.mode == 'sync' else run_standalone(a) if a.mode == 'standalone' else run_save(a) if a.mode == 'save' \
        else from_tsv(a)
    sys.exit(0 if ok else 1)


if __name__ == '__main__':
    main()
