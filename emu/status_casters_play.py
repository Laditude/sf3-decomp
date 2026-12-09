"""Monsters' status spells (OPT_FIX_STATUS_CASTERS: decomp/include/options.h, x012_ai_action_slots and x012_ai_status in
decomp/s3/x012.c; the owner's round 90 XS6, 5 Dec 2026) in an image's S3 battle, in Beetle: an AI vs AI run.

    python -I emu/status_casters_play.py IMAGE.cue OUT --state START.state --request ROW [ROW ...] [--frames N] [--cart 4mb|none]
                                         [--hold-hp]

START.state: a field of the image's own new game where the game takes a scene request (emu/own_start.py: S3's new game, battle
301 AI-led, the field after it). Each ROW (an S3 scene row: 6 X1BTL303, 19 X1BTL316, 20 X1BTL317, 16 X1BTL313, 22 X1BTL319,
23 X1BTL320, 27 X1BTL324, 36 X1BTL333) is requested from it (a SYNTHETIC entry, labelled so: the force is the new game's after
battle 301, not the force a player brings there) and played with lockstep's auto input (confirm tapped, held while a text
window is open), every unit of the player's side AI-led (record +0x96, as banks_s1test.battle_play), the random seed left
alone. --hold-hp (a SYNTHETIC aid, labelled in the report): the force's HP and max HP held at 999, since that force (level 1-3)
is wiped out by a late battle's first spells before most monsters have had a turn (5 Dec 2026: battle 320 lost at frame
10,504 on the original disc); the monsters' records and AI are untouched. Each turn (the unit in 0x0605DC88) is logged at its end with the action record (0x0605DC00: kind, spell, level, target
count, targets) and, for a monster's spell of kind 1 (status: Slow 8, Dispel 0xC, Confuse 0xD, Sleep 0xE, Charm 0xF), its MP
before and after and each target's status bytes (+0x9D Slow, +0x9E Sleep, +0x9F Confuse, +0xA1 Silence, +0xA4 Charm) before and
after. A run ends when the battle is over (the scene off the row for 600 frames), at a fault (1ST's error loops), when the
picture stays the same for 3,600 frames, or after --frames. OUT/report.txt (one block a row), OUT/row<N>_*.png."""
import os, sys, struct, argparse, tempfile, hashlib
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'tools'))

CUR_UNIT, ACTION = 0x0605DC88, 0x0605DC00
CHARS, MONS = 0x06033BE0, 0x0602BAA0
STATUS = {8: 'Slow', 0xC: 'Dispel', 0xD: 'Confuse', 0xE: 'Sleep', 0xF: 'Charm'}
SBYTES = (('slow', 0x9D), ('sleep', 0x9E), ('confuse', 0x9F), ('illusion', 0xA0), ('silence', 0xA1), ('charm', 0xA4))   # Confuse at level 1 sets +0xA0, Illusion (x013_confuse: status 56), level 2 +0x9F
KIND5 = {0x6D: 'Chimera', 0x79: 'Zai Ninja', 0xAC: 'Rainblood Bishop', 0xBD: 'High Shinobi'}
OTHER = {0x9F: 'Masked Mage', 0xA1: 'Masked Mage', 0x38: 'Master Mage', 0x39: 'Skull Mage', 0xA7: 'Produn'}


# X013's luck rows {chance, amount} by luck level 0-9 (*0x0608725C: Confuse level 0 / Confuse L1's fallback; *0x06087264: Sleep, Charm and
# Confuse level 1; read from the disc's X013 at 0x060871FC and 0x0608722C); a roll of 1-100 above the chance resists
TABLE0 = [100, 5, 95, 5, 91, 4, 87, 4, 83, 3, 79, 3, 76, 3, 73, 2, 70, 1, 60, 1]
TABLE2 = [100, 4, 80, 3, 74, 3, 68, 2, 62, 2, 56, 2, 50, 2, 45, 1, 40, 1, 0, 0]


def rec(u):
    return CHARS + 0xB0 * u if u < 0x80 else MONS + 0xB0 * u


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('cue'); ap.add_argument('out')
    ap.add_argument('--state', required=True); ap.add_argument('--request', type=int, nargs='+', required=True)
    ap.add_argument('--frames', type=int, default=40000)
    ap.add_argument('--cart', default='4mb', choices=('none', '4mb'))
    ap.add_argument('--hold-hp', action='store_true', help='SYNTHETIC aid: the force\'s HP and max HP set to 999 every 30 frames, so '
                    'the new game\'s force (level 1-3) outlasts a late battle and its monsters get their turns')
    ap.add_argument('--force-kind5', action='store_true', help='SYNTHETIC aid: every kind-5 monster six action slots (+0x54..+0x59) set to 5, so '
                    'each of its picks takes the status rule (without it the monster picks a weapon or a spell first most turns)')
    ap.add_argument('--aid-set', action='append', default=[], metavar='OFF=VAL[:K]', help="SYNTHETIC aid (round 94, sct1): the byte at record +OFF of the "
                    "K lowest-id live player characters (all when :K is left out) written VAL every 30 frames, e.g. 0x89=9:2 raises two characters' luck to 9 "
                    "(Sleep, Charm and level-2 Confuse cannot land on them), 0xA0=3 puts Illusion on all (each also logged in the report)")
    ap.add_argument('--seed', type=lambda x: int(x, 0), default=None, help="1ST's random seed (0x060FFF3C) written once after the scene request, so a run "
                    "repeats exactly and different values give different battles (SYNTHETIC: the seed a real battle has comes from play)")
    ap.add_argument('--trace', action='store_true', help="for each monster status cast: every change of the caster's MP, the targets' "
                    "status bytes and the scene, by frame from the cast, and the targets' luck with the game's chance for it (X013 rows by luck level)")
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    from libretro_host import Host, POKE_CORE
    import lockstep, crash_handlers
    import banks_s1test as T
    lines = []
    def say(t):
        lines.append(t); print(t, flush=True)
    h = Host(core=POKE_CORE, options={'beetle_saturn_cart': T.CARTS[a.cart]}, saves=tempfile.mkdtemp(prefix='bram_', dir=os.environ.get('TMP')))
    h.load_game(a.cue)
    blob = open(a.state, 'rb').read()
    say(f'image {a.cue}; start {a.state} (the image\'s own new game after battle 301: a real-play field)')
    if a.hold_hp: say('SYNTHETIC aid (--hold-hp): the force\'s HP and max HP held at 999 (every 30 frames); the monsters\' AI is untouched')
    for spec in a.aid_set: say(f'SYNTHETIC aid (--aid-set {spec}): written every 30 frames to the lowest-id live player characters; everything else untouched')
    if a.force_kind5: say('SYNTHETIC aid (--force-kind5): the kind-5 monsters six action slots set to 5; everything else untouched')
    total = {}
    for row in a.request:
        total[row] = play(h, blob, row, a, say, T, lockstep, crash_handlers)
    say('== summary')
    for row, (casts, turns, stop) in total.items():
        say(f'row {row}: {turns} turns; status casts by monsters: {len(casts)}' + (' (' + ', '.join(casts) + ')' if casts else '') + f'; {stop}')
    open(os.path.join(a.out, 'report.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')
    return 0


def play(h, blob, row, a, say, T, lockstep, crash_handlers):
    def shot(n):
        try: h.screenshot(os.path.join(a.out, f'row{row}_{n}.png'))
        except Exception: pass
    h.load_state(blob); h.run(1)
    T.request(h, row); h.run(3)
    if a.seed is not None: h.write(0x060FFF3C, struct.pack('>I', a.seed & 0xFFFFFFFF)); say(f'SYNTHETIC: random seed set to {a.seed:#x} after the request')
    say(f'== row {row}: SYNTHETIC entry (a scene request from the start field; taken: {T.taken(h)})')
    handlers = crash_handlers.fault_ranges(h.read)
    def snap(u):
        b = h.read(rec(u), 0xB0)
        return dict(mid=b[0x78], side=b[0x97], hp=struct.unpack_from('>H', b, 0x82)[0], mp=b[0x84], cell=(b[0x7C], b[0x7E]),
                    st={n: b[o] for n, o in SBYTES})
    def name(u, s):
        if u < 0x80: return f'character {u}'
        return KIND5.get(s['mid']) or OTHER.get(s['mid']) or f'monster id {s["mid"]:#04x}'
    turns, casts, cur, t0 = [], [], h.r32(CUR_UNIT), None
    cur0 = cur                                      # the unit of the field's last battle turn (stale until the battle writes its own)
    entered, left, still, lastpic, stop = None, None, 0, None, f'--frames {a.frames} reached'
    seen = set()
    def close(t):
        u, b = t['unit'], t['before']
        rawact = t.get('act') or struct.pack('>12h', 99, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0)    # this turn's record as last seen with a kind (5 Dec, msc3: not
        # the record left by the last unit, which the first runs took for a cast: a Chimera's second cast of msc2 was the first one's)
        kind, sp, lv, n = struct.unpack('>hhhh', rawact[:8])
        tg = [x for x in struct.unpack('>8h', rawact[8:24]) if x >= 0][:max(n, 0)]
        e = snap(u)
        turns.append(t)
        line = f'turn {len(turns)} f{t["frame"]} unit {u:#x} ({name(u, b)}, side {b["side"]}): action kind {kind}'
        if kind == 1:
            line += f' spell {sp:#x} level {lv}, {n} target(s) {[hex(x) for x in tg]}; MP {b["mp"]} -> {e["mp"]}'
        if u >= 0x80 and kind == 1 and sp in STATUS:
            casts.append(f'{name(u, b)} {u:#x} {STATUS[sp]} L{lv}')
            line += f'  ** STATUS CAST {STATUS[sp]}'
            for x in tg:
                tb, ta = t['targets'].get(x), snap(x)
                line += f'; target {x:#x} {name(x, ta)} status {tb["st"] if tb else "?"} -> {ta["st"]}'
            shot(f'cast{len(casts)}')
        say(line)
        tr = t.get('tr')
        if tr:
            say("   trace (frames from the cast: caster MP, the targets' status bytes slow/sleep/confuse/illusion/silence/charm, scene): " +
                '; '.join(f'+{d}: MP {m}, {st}, scene {sc}' + (f', X013 resisted={x[0]} hits={x[1]} target={x[2]:#x} level={x[3]}' if x else '') for d, m, st, sc, x in tr['ev']))
            for x in tr['tg']:
                lk = min(h.read(rec(x) + 0x89, 1)[0], 9)
                say(f"   target {x:#x} luck {lk} (before any support bonus): the game's chance for Sleep / Charm / Confuse L1 "
                    f'{TABLE2[lk * 2]}%, Confuse L0 {TABLE0[lk * 2]}%')
    for f in range(a.frames):
        h.buttons = lockstep.auto_buttons(h, f)
        if f % 30 == 0:
            for cid in range(60):
                r = CHARS + 0xB0 * cid
                if h.read(r + 0x99, 1)[0] and h.read(r + 0x97, 1)[0] == 0 and h.r16(r + 0x82):
                    h.write(r + 0x96, b'\x01')
                    if a.hold_hp: h.write(r + 0x10, b'\x03\xe7'); h.write(r + 0x82, b'\x03\xe7')   # SYNTHETIC aid: 999 HP
        if a.aid_set and f % 30 == 0:
            for spec in a.aid_set:
                lhs, _, kk = spec.partition(':')
                off, _, val = lhs.partition('=')
                left_n = int(kk) if kk else 99
                for cid in range(60):
                    r = CHARS + 0xB0 * cid
                    if left_n and h.read(r + 0x99, 1)[0] and h.read(r + 0x97, 1)[0] == 0 and h.r16(r + 0x82):
                        h.write(r + int(off, 0), bytes([int(val, 0)])); left_n -= 1
        if a.force_kind5 and f % 30 == 0:
            for m in range(0x80, 0xC0):
                if h.read(rec(m) + 0x78, 1)[0] in KIND5 and h.read(rec(m) + 0x99, 1)[0]: h.write(rec(m) + 0x54, bytes([5] * 6))
        h.run(1)
        w = T.where(h)
        if entered is None and w and w[1] == row and 0x80 <= h.r32(CUR_UNIT) < 0xC0 and h.r32(CUR_UNIT) != cur0:
            entered = f                                                     # the battle's first monster turn: all placed
            say(f'frame {f}: in the battle (row {row}), the first monster turn')
            on = [(m, snap(m)) for m in range(0x80, 0xBC) if h.read(rec(m) + 0x99, 1)[0] and h.r16(rec(m) + 0x82)]
            kinds = sorted({f'{name(m, s)} x{sum(1 for _, z in on if z["mid"] == s["mid"])}' for m, s in on})
            say(f'monsters on the field: {", ".join(kinds)}')
            shot('start')
        if entered is not None:
            if w and w[1] != row:
                left = f if left is None else left
                if f >= left + 600:
                    stop = f'the battle ended (scene {w[1]}) at frame {f}'; break
            else: left = None
        u = h.r32(CUR_UNIT)
        if u != cur and (u < 60 or 0x80 <= u < 0xC0):
            if t0: close(t0)
            cur = u
            t0 = dict(unit=u, frame=f, before=snap(u),
                      targets={x: snap(x) for x in list(range(60)) + list(range(0x80, 0xBC)) if h.read(rec(x) + 0x99, 1)[0]})
        if t0:
            ra = h.read(ACTION, 24)
            if struct.unpack('>h', ra[:2])[0] in (99, -32768): t0['reset'] = True
            elif t0.get('reset'): t0['act'] = ra        # only after this turn's reset: the record at the turn's first frame is still the last unit's
            if a.trace and 'tr' not in t0 and t0['unit'] >= 0x80:
                k_, sp_, lv_, n_ = struct.unpack('>hhhh', t0['act'][:8]) if 'act' in t0 else (0, 0, 0, 0)
                if k_ == 1 and sp_ in STATUS:
                    t0['tr'] = dict(f0=f, last=None, ev=[], tg=[x for x in struct.unpack('>8h', t0['act'][8:24]) if x >= 0][:max(n_, 0)])
            tr = t0.get('tr')
            if tr:
                state = (h.read(rec(t0['unit']) + 0x84, 1)[0], tuple(tuple(h.read(rec(x) + o, 1)[0] for _, o in SBYTES) for x in tr['tg']),
                         w[1] if w else None,
                         (h.read(0x06087EA2, 1)[0], h.r16(0x06087EB8), h.r32(0x06087E98), h.r16(0x06087E94))      # X013 while it resolves this spell:
                         if h.r16(0x06087E8A) == struct.unpack('>h', t0['act'][2:4])[0] and h.r32(0x06087E84) == t0['unit'] else None)   # resisted flag, hits, target, level
                if state != tr['last']:
                    tr['last'] = state
                    tr['ev'].append((f - tr['f0'], state[0], state[1], state[2], state[3]))
        pic = hashlib.sha1(bytes(h.frame[0])).digest() if getattr(h, 'frame', None) else None
        still = still + 1 if pic == lastpic else 0
        lastpic = pic
        if f % 600 == 599:
            pc = T.master_pc(h)
            if any(lo <= pc <= hi for lo, hi in handlers):
                stop = f'FAULT: 1ST error loop, PC {pc:08X} at frame {f}'; break
        if still >= 3600:
            stop = f'STOPPED: the same picture for 3,600 frames at frame {f}'; break
        if f % 5000 == 4999: shot(f'f{f + 1}')
    if t0 and t0 not in turns: close(t0)
    shot('end')
    say(f'row {row}: {stop}; {len(turns)} turns; status casts by monsters: {len(casts)}')
    return casts, len(turns), stop


if __name__ == '__main__':
    sys.exit(main())
