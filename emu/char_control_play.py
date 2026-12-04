"""The control Tweaks of characters that are guests (OPT_CONTROL_DONHORT in S2's battles 14-20, OPT_CONTROL_KAHN in S1's battle 11;
decomp/include/options.h, x007_battle's control test x007_guest_control; the user, 3 Dec 2026, round 84, DK1) in an image's
battle, in Beetle. The user's real mid-battle saves (flag 0x109) are put as they are in the internal backup RAM of a
Standalone image and continued from the title (the harness of emu/guest_control_play.py, one character):

    python -I emu/char_control_play.py IMAGE.cue OUT --save BRAM:NAME --char 32 --expect player|ai [--frames N] [--cart 4mb]

BRAM: a file of Work/saves (an ExternalBackupRAM-*.bin of the user's originals); NAME the save in it (SFORCE32_19 ...).
--char: the character that is the guest (32 Donhort, 10 Kahn). --expect player: the build has the Tweak on, the character's
turns must be the player's (x007_player_turn ran for it: MENU_UNIT 0x0605DB10 set to the unit during the turn); ai: the Tweak
is off (or the image is one without it), every turn of the character must be the AI's. In both: every other unit's turns are
the AI's (the force's characters AI-led as emu/guest_control_play.py does: record +0x96 poked for the deployed side-0
characters except --char, so the only player turns can be the guest's), and the guest was seen on the field with the AI flag
the guest slot gives it (record +0x96 at its first turn, logged). Each turn is logged: unit, the AI flag, the player or AI,
the action kind (ACTION 0x0605DC00), cell, EXP, level, HP before and after.
PASS: the guest had at least one turn, all its turns were as --expect says, no other unit's turn was the player's. The auto
input confirms through the menu, so the guest mostly waits: a controlled attack is not asked for here (its EXP stays 'not
measured'; the code reading is X013 x013_is_character, ids 0-59, which takes no note of the AI flag). Writes OUT/report.txt."""
import os, sys, struct, argparse, tempfile, hashlib
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'tools'))
from paths import WORK

GS_PTR, CUR_UNIT, MENU_UNIT, ACTION = 0x0602A054, 0x0605DC88, 0x0605DB10, 0x0605DC00
CHARS, MONS = 0x06033BE0, 0x0602BAA0


def rec(u):
    return CHARS + 0xB0 * u if u < 0x80 else MONS + 0xB0 * u


def save_file(bram_path, name):
    """the user's file NAME as it is: (data, comment, date)"""
    import save_unified as U
    f = [x for x in U.bram_files(open(bram_path, 'rb').read()) if x['name'] == name][0]
    return f['data'], f['comment'], f['date']


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('cue'); ap.add_argument('out')
    ap.add_argument('--save', required=True); ap.add_argument('--char', type=int, required=True)
    ap.add_argument('--expect', required=True, choices=('player', 'ai'))
    ap.add_argument('--frames', type=int, default=40000)
    ap.add_argument('--cart', default='none', choices=('none', '4mb'))
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    from libretro_host import Host, PAD, POKE_CORE
    import lockstep, crash_handlers
    import banks_s1test as T
    import save_stages_play as P
    lines = []
    def say(t):
        lines.append(t); print(t, flush=True)
    def shot(n):
        try: h.screenshot(os.path.join(a.out, n + '.png'))
        except Exception: pass
    saves = tempfile.mkdtemp(prefix='bram_', dir=os.environ.get('TMP'))
    bram, name = a.save.rsplit(':', 1)
    data, comment, date = save_file(os.path.join(WORK, 'saves', bram), name)
    battle_scene = struct.unpack_from('>H', data, 0x1C)[0]
    say(f'real-play save: the user\'s {name} ({bram}; word {struct.unpack_from(">I", data, 8)[0]:#x}, scene {battle_scene}, battle '
        f'{struct.unpack_from(">H", data, 0x24)[0]:#x}, flag 0x109 {(data[0x1AC + 0x21] >> 1) & 1}: a battle saved mid-way), as it is '
        f'in the internal backup RAM; image {os.path.basename(a.cue)}; character {a.char}; expect {a.expect}')
    open(os.path.join(saves, os.path.splitext(os.path.basename(a.cue))[0] + '.bkr'), 'wb').write(
        P.bram_image([(name.encode(), comment, date, data)]))
    h = Host(core=POKE_CORE, options={'beetle_saturn_cart': T.CARTS[a.cart]}, saves=saves)
    h.load_game(a.cue)
    handlers = []
    last, inb = None, None
    for f in range(30000):                          # 1. into the battle: confirm taps, Start in the title (the file menu's Continue)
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
    say(f'the battle\'s scene {battle_scene} entered at boot frame {inb}')
    handlers += crash_handlers.fault_ranges(h.read)
    shot('battle_start')
    # 2. the turns
    turns, cur, t0, still, lastpic = [], h.r32(CUR_UNIT), None, 0, None     # (a turn starts when x007_battle writes its unit)
    def snap(u):
        b = h.read(rec(u), 0xB0)
        return dict(exp=b[0x95], lv=b[0x13], cell=(b[0x7C], b[0x7E]), hp=struct.unpack_from('>H', b, 0x82)[0], side=b[0x97], ai=b[0x96])
    def close(t):
        t['after'] = snap(t['unit'])
        t['act'] = struct.unpack('>h', h.read(ACTION, 2))[0]
        turns.append(t)
        u, b, e = t['unit'], t['before'], t['after']
        say(f'turn {len(turns)} unit {u:#x} {"(THE GUEST)" if u == a.char else ""} side {b["side"]} AI flag {b["ai"]}: '
            f'{"PLAYER (x007_player_turn)" if t["player"] else "AI"}; action kind {t["act"]}; cell {b["cell"]} -> {e["cell"]}; '
            f'EXP {b["exp"]} -> {e["exp"]}; level {b["lv"]} -> {e["lv"]}; HP {b["hp"]} -> {e["hp"]}')
    done_at, away = None, None
    for f in range(a.frames):
        h.buttons = lockstep.auto_buttons(h, f)
        if f % 30 == 0:                             # the force AI-led (as banks_s1test.battle_play), the guest left as the game has it
            for cid in range(60):
                r = CHARS + 0xB0 * cid
                if cid != a.char and h.read(r + 0x99, 1)[0] and h.read(r + 0x97, 1)[0] == 0 and h.r16(r + 0x82):
                    h.write(r + 0x96, b'\x01')
        h.run(1)
        w = T.where(h)
        if w and w[1] != battle_scene:
            away = f if away is None else away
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
        if done_at is None and any(t['unit'] == a.char for t in turns) and len(turns) >= 4: done_at = f
        if done_at is not None and f > done_at + 900: break
    if t0 and t0 not in turns: close(t0)
    # 3. the verdict
    bad = []
    mine = [t for t in turns if t['unit'] == a.char]
    if not mine: bad.append(f'no turn of character {a.char} seen')
    for t in mine:
        if (a.expect == 'player') != t['player']:
            bad.append(f'character {a.char}\'s turn at frame {t["frame"]} was {"the player\'s" if t["player"] else "the AI\'s"}')
    # (4 Dec 2026) only the force's side 0 is AI-led by the harness: a unit of another side with AI flag 0 that the build itself gives
    # the player (S2 battle 56: side-7 units 0x92-0x96, the same with the Tweak off: pct_off_s2_56) is the build's own, noted, not a fault
    # of the Tweak; a side-0 unit other than the guest taking a player turn still fails
    for t in turns:
        if t['unit'] == a.char or not t['player']: continue
        if t['before']['side'] == 0:
            bad.append(f'unit {t["unit"]:#x} (side 0, AI flag {t["before"]["ai"]}) was the player\'s')
        else:
            say(f'note: unit {t["unit"]:#x} (side {t["before"]["side"]}, AI flag {t["before"]["ai"]}) took a player turn: the build\'s own, not the Tweak\'s')
    say(f'the guest\'s AI flag at its first turn: {mine[0]["before"]["ai"] if mine else "n/a"} (the guest slot gives 1); its turns: {len(mine)}; '
        f'attacks or spells by it: {sum(1 for t in mine if t["act"] in (0, 1))} (EXP and level in the lines above)')
    say(('PASS' if not bad else 'FAIL') + f': {len(turns)} turns, expect {a.expect}' + ('' if not bad else '; ' + '; '.join(bad)))
    shot('end')
    open(os.path.join(a.out, 'report.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')
    return 0 if not bad else 1


if __name__ == '__main__':
    sys.exit(main())
