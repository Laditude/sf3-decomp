"""The guests a Tweak gives to the player (OPT_CONTROL_DOMARIC, _GUARDS, _ROGAN, _MELINDA; OPT_GUEST_CHAR_*: decomp/include/
options.h, x007_battle's control test; the user, 26 Nov 2026, round 37) in an image's battle, in Beetle.

    python -I emu/guest_control_play.py IMAGE.cue OUT --s2-save BRAM:NAME [--frames N] [--hook-char ID --ai-char ID]
    python -I emu/guest_control_play.py IMAGE.cue OUT --state START.state --request ROW [--frames N] [--cart 4mb]

--s2-save: one of the user's real Scenario 2 saves (an original SFORCE32 file in a backup RAM image of Work/saves, a battle
saved mid-way: flag 0x109), put as it is in the internal backup RAM (the emulator's own memory file, written before the boot);
the image boots (confirm taps, Start) into Gabriel's room, which continues it (X002 loads S2's layout) into the battle.
--state/--request: a field of the image's own play taking a scene request (e.g. emu/alltest_build.py --own-start's start.state), the battle row requested there (a SYNTHETIC entry, labelled so).
In the battle: lockstep's auto input (confirm tapped, held while a text window is open), the force's characters AI-led
(record +0x96, as banks_s1test.battle_play) except that --hook-char is left to the build's GUEST_CHAR switch (it gets the
AI flag too, as a side-0 guest slot gives it: SYNTHETIC) and --ai-char is the control. Each turn (the unit in 0x0605DC88,
x007_battle) is logged: whether x007_player_turn ran for it (MENU_UNIT 0x0605DB10 set to the unit during the turn), the
action kind (ACTION 0x0605DC00), and the unit's EXP (+0x95), level (+0x13) and cell (+0x7C, +0x7E) before and after.
PASS: every guest unit of the battle that had a turn (S2's side-6 Domaric 0x59/0x73, Rogan 0xB2/0xB9, Royal Guards
0x0B/0x83; S3's side-0 Melinda 0x76) was the player's and its EXP and level stayed; the enemies' turns were the AI's; with
--hook-char, that character was the player's despite its AI flag and --ai-char was not. Writes OUT/report.txt."""
import os, sys, struct, argparse, tempfile, hashlib
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'tools'))
from paths import WORK

GS_PTR, CUR_UNIT, MENU_UNIT, ACTION = 0x0602A054, 0x0605DC88, 0x0605DB10, 0x0605DC00
CHARS, MONS = 0x06033BE0, 0x0602BAA0
S2_GUESTS = {0x59: 'Domaric', 0x73: 'Domaric', 0xB2: 'Rogan', 0xB9: 'Rogan', 0x0B: 'Royal Guard', 0x83: 'Royal Guard'}


def rec(u):
    return CHARS + 0xB0 * u if u < 0x80 else MONS + 0xB0 * u


def s2_file(bram_path, name):
    """the user's S2 file NAME as it is: (data, comment, date)"""
    import save_unified as U
    f = [x for x in U.bram_files(open(bram_path, 'rb').read()) if x['name'] == name][0]
    return f['data'], f['comment'], f['date']


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('cue'); ap.add_argument('out')
    ap.add_argument('--s2-save'); ap.add_argument('--state'); ap.add_argument('--request', type=int)
    ap.add_argument('--frames', type=int, default=40000)
    ap.add_argument('--hook-char', type=int); ap.add_argument('--ai-char', type=int)
    ap.add_argument('--cart', default='none', choices=('none', '4mb'))
    ap.add_argument('--until-attack', action='store_true', help='play on until a guest the player controls has attacked or cast (action kind 0 or 1; '
                    'its EXP and level checked after it), or --frames (the guests hold where they stand under the auto input: use a save '
                    'with an enemy next to a guest)')
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    from libretro_host import Host, PAD, POKE_CORE
    import lockstep, crash_handlers
    import banks_s1test as T
    lines = []
    def say(t):
        lines.append(t); print(t, flush=True)
    def shot(n):
        try: h.screenshot(os.path.join(a.out, n + '.png'))
        except Exception: pass
    saves = tempfile.mkdtemp(prefix='bram_', dir=os.environ.get('TMP'))
    battle_scene = None
    if a.s2_save:
        import save_stages_play as P
        bram, name = a.s2_save.rsplit(':', 1)
        data, comment, date = s2_file(os.path.join(WORK, 'saves', bram), name)
        battle_scene = struct.unpack_from('>H', data, 0x1C)[0]
        say(f'real-play save: the user\'s {name} ({bram}; word {struct.unpack_from(">I", data, 8)[0]:#x}, scene {battle_scene}, battle '
            f'{struct.unpack_from(">H", data, 0x24)[0]:#x}, flag 0x109 {(data[0x1AC + 0x21] >> 1) & 1}: a battle saved mid-way), as it is '
            f'in the internal backup RAM')
        open(os.path.join(saves, os.path.splitext(os.path.basename(a.cue))[0] + '.bkr'), 'wb').write(
            P.bram_image([(name.encode(), comment, date, data)]))
    h = Host(core=POKE_CORE, options={'beetle_saturn_cart': T.CARTS[a.cart]}, saves=saves)
    h.load_game(a.cue)
    handlers = []                                  # (1 Dec 2026: the image's own, added below from its vector table)
    # 1. into the battle
    if a.s2_save:
        last, inb = None, None
        for f in range(30000):
            b = {PAD['B']} if f % 20 in range(0, 3) else set()
            if 900 <= f < 1900 and f % 120 in range(60, 63): b = {PAD['START']}
            h.buttons = b; h.run(1)
            w = T.where(h)
            if w and w != last:
                last = w; say(f'boot frame {f}: table {w[0]:08X} scene {w[1]} entry {w[2]}'); shot(f'boot_{f}_scene{w[1]}')
            if w and w[1] == battle_scene:
                inb = f; break
        if inb is None:
            say('FAIL: the battle was not resumed'); open(os.path.join(a.out, 'report.txt'), 'w').write('\n'.join(lines) + '\n'); return 1
        say(f'the battle\'s scene {battle_scene} entered at boot frame {inb} (Gabriel\'s room continued the file)')
    else:
        h.load_state(open(a.state, 'rb').read()); h.run(1)
        T.request(h, a.request); h.run(3)
        say(f'SYNTHETIC entry: row {a.request} requested from {a.state} (taken: {T.taken(h)})')
        battle_scene = a.request
    handlers += crash_handlers.fault_ranges(h.read)
    shot('battle_start')
    # 2. the turns
    turns, cur, t0, still, lastpic = [], h.r32(CUR_UNIT), None, 0, None     # (a turn starts when x007_battle writes its unit)
    def snap(u):
        r = rec(u)
        b = h.read(r, 0xB0)
        return dict(exp=b[0x95], lv=b[0x13], cell=(b[0x7C], b[0x7E]), hp=struct.unpack_from('>H', b, 0x82)[0], side=b[0x97],
                    ai=b[0x96], mid=b[0x78])
    def close(t):
        t['after'] = snap(t['unit'])
        t['act'] = struct.unpack('>h', h.read(ACTION, 2))[0]
        turns.append(t)
        u, b, e = t['unit'], t['before'], t['after']
        kind = guest_kind(u, b)
        say(f'turn {len(turns)} unit {u:#x} ({kind}) side {b["side"]} AI flag {b["ai"]}: {"PLAYER (x007_player_turn)" if t["player"] else "AI"}; '
            f'action kind {t["act"]}; cell {b["cell"]} -> {e["cell"]}; EXP {b["exp"]} -> {e["exp"]}; level {b["lv"]} -> {e["lv"]}; HP {b["hp"]} -> {e["hp"]}')
    def guest_kind(u, b):
        if u < 0x80: return {a.hook_char: 'character, GUEST_CHAR hook', a.ai_char: 'character, control (AI flag)'}.get(u, 'character')
        if b['side'] == 6 and b['mid'] in S2_GUESTS: return 'guest ' + S2_GUESTS[b['mid']]
        if b['side'] == 0 and b['mid'] == 0x76 and not a.s2_save: return 'guest Melinda'
        return 'monster'
    done_at, away, needed = None, None, None
    for f in range(a.frames):
        if needed is None and turns:                # the guests this battle has (alive, on a front), from the first turn on
            needed = sorted({guest_kind(m, snap(m)) for m in range(0x80, 0xBC) if h.r16(rec(m) + 0x82) and (h.read(rec(m) + 0x98, 1)[0] & 0x7F)}
                            - {'monster'})
            needed += [k for k, c in (('character, GUEST_CHAR', a.hook_char), ('character, control', a.ai_char))
                       if c is not None and h.read(rec(c) + 0x99, 1)[0]]
            say(f'the guests (and characters) of the battle to see a turn of: {needed}')
        h.buttons = lockstep.auto_buttons(h, f)
        if f % 30 == 0:                                     # the force AI-led (as banks_s1test.battle_play); the hook's
            for cid in range(60):                           # character and the control get the AI flag the same way
                r = CHARS + 0xB0 * cid
                if h.read(r + 0x99, 1)[0] and h.read(r + 0x97, 1)[0] == 0 and h.r16(r + 0x82):
                    h.write(r + 0x96, b'\x01')
        h.run(1)
        w = T.where(h)
        if w and w[1] != battle_scene:              # (the word changes in a combat scene and stays so on the map after it,
            away = f if away is None else away      # S2's 160: noted only; the run ends on the turns, a fault or the cap)
            if f == away: say(f'frame {f}: the scene word {w[1]}')
        else: away = None
        u = h.r32(CUR_UNIT)
        if u != cur and (u < 60 or 0x80 <= u < 0xC0):
            if t0: close(t0)
            cur = u
            t0 = dict(unit=u, frame=f, before=snap(u), menu0=h.r32(MENU_UNIT), player=False)
        if t0 and not t0['player'] and h.r32(MENU_UNIT) == cur and t0['menu0'] != cur:
            t0['player'] = True
            if not os.path.exists(os.path.join(a.out, f'menu_{cur:02x}.png')): shot(f'menu_{cur:02x}')
        if f % 600 == 599:
            pc = T.master_pc(h)
            if any(lo <= pc <= hi for lo, hi in handlers):
                say(f'FAULT: 1ST error loop, PC {pc:08X} at frame {f}'); break
            pic = hashlib.sha1(bytes(h.frame[0])).digest() if getattr(h, 'frame', None) else None
            still = still + 1 if pic == lastpic else 0
            lastpic = pic
            if still >= 6:
                say(f'STOPPED: the same picture for 3,600 frames at frame {f}'); break
        if f % 3000 == 2999: shot(f'f{f + 1}')
        kinds = [guest_kind(t['unit'], t['before']) for t in turns]
        acted = lambda pre: any(guest_kind(t['unit'], t['before']).startswith(pre) and t['player'] and t['act'] in (0, 1) for t in turns)
        if done_at is None and turns and needed is not None and all(any(k.startswith(g) for k in kinds) for g in needed) and (
                not a.until_attack or acted('guest')):
            done_at = f
        if done_at is not None and f > done_at + 1200: break
    if t0 and t0 not in turns: close(t0)
    # 3. the verdict
    bad = []
    seen = set()
    for t in turns:
        k = guest_kind(t['unit'], t['before'])
        if k.startswith('guest'):
            seen.add(k)
            if not t['player']: bad.append(f'{k} {t["unit"]:#x} was not the player\'s')
            if (t['after']['exp'], t['after']['lv']) != (t['before']['exp'], t['before']['lv']): bad.append(f'{k} {t["unit"]:#x} gained EXP or a level')
        elif k == 'monster' and t['player']: bad.append(f'monster {t["unit"]:#x} (side {t["before"]["side"]}) was the player\'s')
        elif k.startswith('character, GUEST_CHAR') and not t['player']: bad.append(f'the hook\'s character {t["unit"]} was not the player\'s')
        elif k.startswith('character, control') and t['player']: bad.append(f'the control character {t["unit"]} was the player\'s')
        elif k == 'character' and t['player']: bad.append(f'character {t["unit"]} (AI-led) was the player\'s')
    missing = [g for g in (needed or need(a)) if not any(s.startswith(g) for s in seen | {guest_kind(t['unit'], t['before']) for t in turns})]
    if missing: bad.append('no turn seen for: ' + ', '.join(missing))
    att = [t for t in turns if t['player'] and t['act'] in (0, 1)]
    say('controlled attacks or spells: ' + ('; '.join(f'{guest_kind(t["unit"], t["before"])} {t["unit"]:#x} (kind {t["act"]}): EXP '
                                                 f'{t["before"]["exp"]} -> {t["after"]["exp"]}, level {t["before"]["lv"]} -> {t["after"]["lv"]}' for t in att) or 'none'))
    if a.until_attack and not any(guest_kind(t['unit'], t['before']).startswith('guest') for t in att): bad.append('no guest attacked or cast')
    say(('PASS' if not bad else 'FAIL') + f': {len(turns)} turns; guests seen {sorted(seen)}' + ('' if not bad else '; ' + '; '.join(bad)))
    shot('end')
    open(os.path.join(a.out, 'report.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')
    return 0 if not bad else 1


def need(a):
    if not a.s2_save: return ['guest Melinda']
    out = ['guest Domaric', 'guest Rogan', 'guest Royal Guard']
    if a.hook_char is not None: out.append('character, GUEST_CHAR')
    if a.ai_char is not None: out.append('character, control')
    return out


if __name__ == '__main__':
    sys.exit(main())
