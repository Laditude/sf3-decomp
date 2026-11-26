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
    """the lines to check: {(bank, scene): {port id: (disc id, the source line's words)}}"""
    def __init__(self, specs):
        rows = LS.table()
        discs = LS.Discs()
        import added_lines
        self.want = {}
        for spec in specs:
            b, sc, x5 = spec.split(':')[:3]
            b, sc, tag = int(b), int(sc), TAG[int(b)]
            fills = [r for r in rows if r['scenario'] == tag and r['bank'] == x5 and r['status'] == 'fill']
            port = os.path.join(os.environ['SF3_WORK'], 'port', tag + 'bank', 'mod', added_lines.port_name(tag, x5 + '.BIN'))
            ps = x5lib.X5(open(port, 'rb').read(), port).strings
            shift = LS.find_shift(ps, discs.bank(tag, x5 + '.BIN'), [r['id'] for r in fills])
            if shift is None: sys.exit(f'{spec}: no shift for the port\'s ids')
            d = {}
            for r in fills:
                t, sb, ids = r['sources'][0]
                src = [discs.bank(t, sb + '.BIN')[i] for i in ids]
                d[r['id'] + shift] = (r['id'], set(w for s in src for w in words(x5lib.codes_to_text(LS.parts(s)[1] + [0]))),
                                      f'{t} {sb} ' + '+'.join(f'0x{i:X}' for i in ids))
            self.want[(b, sc)] = d
        self.seen = {}                                     # (bank, scene, port id) -> [(frame, text)]

    def done(self):
        return all(any((b, sc, k) in self.seen for k in d) and (b, sc, max(d)) in self.seen for (b, sc), d in self.want.items())


class Capture:
    """TEXT_BUF read each frame it changes (its first 256 bytes compared)"""
    def __init__(self, out, targets, bank_of, armed=lambda: True):
        self.tsv = open(os.path.join(out, 'messages.tsv'), 'w', encoding='utf-8', newline='\n')
        self.tsv.write('frame\tbank\tscene\tcounter\ttext\n')
        self.last, self.t, self.bank_of, self.f, self.armed, self.prev = None, targets, bank_of, 0, armed, None

    def frame(self, h):
        self.f += 1
        head = h.read(TEXT_BUF, 256)
        if head == self.last: return
        self.last = head
        raw = h.read(TEXT_BUF, 0x800)
        codes = []
        for k in range(0, len(raw), 2):                # (to its closing code: the buffer is not cleared after it)
            c = struct.unpack_from('>H', raw, k)[0]
            if c == 0: break
            codes.append(c)
            if c in (0x01, 0x02, 0x1E) and (k < 2 or struct.unpack_from('>H', raw, k - 2)[0] not in x5lib.CTRL_PARAMS): break
            # (0x01: a page's end; X003 expands a message a page at a time, so a later page comes as another capture)
        if not codes or codes == self.prev: return     # (the same line: the counter may have moved on since)
        self.prev = codes
        g = h.r32(GSP)
        sc = h.r16(g + 0x10) if 0x06000000 <= g < 0x06100000 else None
        m, b = h.r32(MSG), self.bank_of(h)
        text = render(codes)
        self.tsv.write(f'{self.f}\t{b}\t{sc}\t0x{m:X}\t' + text.replace('\n', ' / ').replace('\t', ' ') + '\n'); self.tsv.flush()
        if self.armed() and (b, sc) in self.t.want and m in self.t.want[(b, sc)]:
            self.t.seen.setdefault((b, sc, m), []).append((self.f, text))


def report(out, targets, how):
    L = [f'# Leaders Speak in play ({os.path.basename(out)})', '', how, '',
         '| Bank | Scene | Line (disc id / counter) | Source | Frame | The text X003 shows (TEXT_BUF) | Result |', '|---|---|---|---|---|---|---|']
    ok = bad = 0
    for (b, sc), d in targets.want.items():
        for pid, (did, want, src) in sorted(d.items()):
            seen = targets.seen.get((b, sc, pid))
            if not seen:
                L.append(f'| {b} | {sc} | 0x{did:X} / 0x{pid:X} | {src} | - | (not shown) | NOT REACHED |'); bad += 1; continue
            f = seen[0][0]
            text = ' // '.join(dict.fromkeys(t for _, t in seen))     # every page shown at that counter
            got = set(words(text))
            hit = len(want & got) / max(1, len(want))
            res = 'PASS' if hit >= 0.8 else 'FAIL (silent)' if not got else f'FAIL ({hit:.0%} of its words)'
            ok += res == 'PASS'; bad += res != 'PASS'
            L.append(f'| {b} | {sc} | 0x{did:X} / 0x{pid:X} | {src} | {f} | ' + text.replace('\n', ' ').replace('|', '/')[:300] + f' | {res} |')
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
    ap.add_argument('mode', choices=('sync', 'standalone', 'report')); ap.add_argument('image'); ap.add_argument('out')
    ap.add_argument('--after', type=int, default=0, help='report: captures from this frame on')
    ap.add_argument('--layer-map'); ap.add_argument('--scenario', choices=('S1', 'S2'), default='S1')
    ap.add_argument('--target', action='append'); ap.add_argument('--event', action='append')
    ap.add_argument('--frames', type=int, default=120000)
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    ok = run_sync(a) if a.mode == 'sync' else run_standalone(a) if a.mode == 'standalone' else from_tsv(a)
    sys.exit(0 if ok else 1)


if __name__ == '__main__':
    main()
