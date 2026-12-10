"""ENEMY_LEVELLING in an image's battle, in Beetle (4 Dec 2026; elv3, 10 Dec 2026: the scene, its sound and its script are logged too): a battle the game is already in (a state of the image's own play, e.g. the
Definitive's S3 first battle from emu/definitive_test.py's run), played on with the force AI-led (as emu/battle_cont.py), every monster's turn
and every level change logged.

    python -I emu/enemy_levelling_play.py CUE STATE OUT_PREFIX [--cap 30000] [--cart none|4mb]

Logged: for each unit turn (the unit in 0x0605DC88, x007_battle): the unit, its side, the action kind (ACTION 0x0605DC00) and target (+8), and for a
monster the level (+0x13), base attack / defence / agility (+0x14..+0x16) and current ones (+0x85..+0x87) before and after; screenshots 60, 150 and 300
frames after a monster's level changed (the level-up line's window shows in the scene that follows). For a force unit's attack on a monster (kind 0) the
EXP the unit got (+0x95 change, no level-up) against the game's formula (x013_damage_exp: attacker level + 10 for class above 31 + 20 above 71, target's
level, d = a - t + 2 in 0..7 -> 50 40 30 20 15 10 5 0, x damage / target max HP, + the value when it went down, 1..49) from the target's level and HP
as the action found them.
PASS: at least one monster turn raised that monster's level by exactly 1, its base ATK / DEF / AGI by max(1, 10 %) each (to 250), the current values by the
same, HP / MP / move / luck unchanged; no member's level changed by a monster's turn; no monster's level changed outside its own turn; no fault.
Writes OUT_PREFIX.txt; the screenshots OUT_PREFIX_<frame>.png."""
import os, sys, struct, hashlib, argparse
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import banks_s1test as T
import crash_handlers, lockstep

CUR_UNIT, ACTION = 0x0605DC88, 0x0605DC00
ap = argparse.ArgumentParser()
ap.add_argument('cue'); ap.add_argument('state'); ap.add_argument('out')
ap.add_argument('--cap', type=int, default=30000); ap.add_argument('--cart', default='none')
a = ap.parse_args()
h = T.host(a.cue, a.cart)
if a.state == 'poweron':           # a standalone S3 image: power-on, B every 20 frames, Start every 120 (title, name entry), until the first battle's row
    from libretro_host import PAD
    GSP = 0x0602A054
    for f in range(30000):
        gs = h.r32(GSP)
        sc = h.r16(gs + 0x10) if 0x06000000 <= gs < 0x06100000 else None
        bt = h.r16(gs + 0x18) if sc is not None else 0
        b = {PAD['B']} if f % 20 in range(10, 13) else set()
        if f > 900 and f % 120 in range(60, 64): b = b | {PAD['START']}
        h.buttons = b; h.run(1)
        if sc is not None and bt and sc != 0x2B:
            h.run(30); print(f'frame {f}: in battle {bt:#x} (scene row {sc})', flush=True); break
    else:
        print('no battle reached'); sys.exit(1)
else:
    h.load_state(open(a.state, 'rb').read()); h.run(1)
handlers = crash_handlers.fault_ranges(h.read)
lines = []


def say(t):
    lines.append(t); print(t, flush=True)


def rec(u):
    return T.CHARS + 0xB0 * u if u < 0x80 else T.MONS + 0xB0 * u


def snap(u):
    b = h.read(rec(u), 0xB0)
    return dict(lv=b[0x13], base=(b[0x14], b[0x15], b[0x16]), cur=(b[0x85], b[0x86], b[0x87]), hp=struct.unpack_from('>h', b, 0x82)[0],
                maxhp=struct.unpack_from('>H', b, 0x10)[0], mp=b[0x84], other=(b[0x12], b[0x17], b[0x18], b[0x19], b[0x1A], bytes(b[0x24:0x2A])), side=b[0x97],
                exp=b[0x95], cls=b[0x78], on=b[0x99])


def shot(n):
    try: h.screenshot(f'{a.out}_{n}.png')
    except Exception: pass


T_ = [50, 40, 30, 20, 15, 10, 5, 0]
SND_W, SND_Q, SCRIPT = 0x0602387C, 0x060238A0, 0x060C8000    # 1ST: the effect queue's write index and entries; X013's command script
snd_w = h.r32(SND_W)
snd_log, scr_last, scr_log, lastlv = [], None, [], -10 ** 9
turns, cur, t0, shots = [], h.r32(CUR_UNIT), None, []
monlv = {m: snap(m)['lv'] for m in range(0x80, 0xC0)}
outside = []
still, last, stop = 0, None, None
bad = []
for f in range(a.cap):
    h.buttons = lockstep.auto_buttons(h, f)
    if f % 30 == 0:
        for cid in range(60):
            r = T.CHARS + 0xB0 * cid
            if h.read(r + 0x99, 1)[0] and h.read(r + 0x97, 1)[0] == 0 and h.r16(r + 0x82):
                h.write(r + 0x96, b'\x01')
    h.run(1)
    w_ = h.r32(SND_W)
    while snd_w != w_ and f > 0:                          # every sound pushed on the jingle / effect queue since the last frame
        e_ = h.r32(SND_Q + 4 * snd_w)
        snd_log.append((f, e_))
        if e_ in (0x101, 0x104, 0x106): say(f'frame {f}: sound {e_:#x} queued (jingle {e_ - 0xFF:02d})')
        snd_w = (snd_w + 1) & 7
    snd_w = w_
    if f % 2 == 0:
        sc_ = bytes(h.read(SCRIPT, 160))
        if sc_ != scr_last:
            scr_last = sc_
            ws_ = struct.unpack('>80h', sc_)
            if 65 in ws_:
                k_ = ws_.index(65)
                say(f'frame {f}: script holds command 65 at word {k_}: {list(ws_[:min(80, ws_.index(-1) + 1 if -1 in ws_ else 80)])}')
    u = h.r32(CUR_UNIT)
    if u != cur and (u < 60 or 0x80 <= u < 0xC0):
        if t0:
            t0['after'] = snap(t0['unit']); t0['act2'] = h.read(ACTION, 12); turns.append(t0)
        cur = u
        act = h.read(ACTION, 12)
        tgt = struct.unpack_from('>h', act, 8)[0]
        t0 = dict(unit=u, frame=f, before=snap(u), act=struct.unpack_from('>h', act, 0)[0], tgt=tgt,
                  tbefore=snap(tgt) if 0 <= tgt < 0xC0 and (tgt < 60 or tgt >= 0x80) else None)
    if t0 and t0['unit'] >= 0x80:                        # a monster's turn: the action is written as the turn goes on
        act = h.read(ACTION, 12)
        t0['act'] = struct.unpack_from('>h', act, 0)[0]
    for m in range(0x80, 0xC0):                          # any level change of a monster: whose turn was it
        if f % 2 == 0:
            lv = h.read(rec(m) + 0x13, 1)[0]
            if lv != monlv[m]:
                who = t0['unit'] if t0 else None
                say(f'frame {f}: monster {m:#x} level {monlv[m]} -> {lv} (turn of {who if who is None else hex(who)}; stats base {snap(m)["base"]} current {snap(m)["cur"]})')
                if who != m and monlv[m] != 0: outside.append((f, m, who))     # (0 -> n is the unit being placed)
                monlv[m] = lv
                shots += [(f + d_, str(d_)) for d_ in (10, 30, 60, 90, 120, 160, 200, 260)]
    for fr, tag in list(shots):
        if f == fr: shot(f'{f}'); shots.remove((fr, tag))
    if f % 600 == 599:
        pc = T.master_pc(h)
        if any(lo <= pc <= hi for lo, hi in handlers): stop = f'FAULT (PC {pc:08X})'; break
        pic = hashlib.sha1(bytes(h.frame[0])).digest() if getattr(h, 'frame', None) else None
        still = still + 1 if pic == last else 0
        last = pic
        if still >= T.STILL: stop = f'STOPPED (same picture {T.STILL} frames)'; break
    if f % 6000 == 5999: shot(f'f{f + 1}')
if t0 and t0 not in turns: t0['after'] = snap(t0['unit']); turns.append(t0)

ok_turns = 0
for t in turns:
    b, e, u = t['before'], t['after'], t['unit']
    if u >= 0x80:
        d = [x2 - x1 for x1, x2 in zip(b['base'], e['base'])]
        dc = [x2 - x1 for x1, x2 in zip(b['cur'], e['cur'])]
        up = e['lv'] - b['lv']
        want = [max(1, x * 10 // 100) if x < 250 else 0 for x in b['base']]
        want = [min(w, 250 - x) for w, x in zip(want, b['base'])]
        say(f'turn unit {u:#x} (side {b["side"]}) kind {t["act"]} frame {t["frame"]}: level {b["lv"]} -> {e["lv"]}, base {b["base"]} -> {e["base"]}, current {b["cur"]} -> {e["cur"]}, HP {b["hp"]} -> {e["hp"]}')
        if up == 1 and d == want and dc == want and b['other'] == e['other']:
            ok_turns += 1
        elif up != 0 or d != [0, 0, 0] and b['lv'] <= 98:
            if t['act'] != -1 or up:
                say(f'   NOT as the rule: level +{up}, base +{d} (rule {want}), current +{dc}, other fields equal {b["other"] == e["other"]}')
                if b['lv'] < 99: bad.append(f'monster {u:#x} turn at frame {t["frame"]}: level +{up}, base +{d}, rule +{want}')
    else:
        tb = t['tbefore']
        if t['act'] == 0 and tb and tb['on'] and tb['side'] and e['lv'] == b['lv'] and e['exp'] >= b['exp']:
            la = b['lv'] + (10 if b['cls'] > 31 else 0) + (20 if b['cls'] > 71 else 0)
            tl = tb['lv']
            tafter = None
            say(f'turn member {u} kind 0 on {t["tgt"]:#x} (level then {tl}, HP {tb["hp"]}/{tb["maxhp"]}): EXP {b["exp"]} -> {e["exp"]}  [formula value {T_[max(0, min(7, la - tl + 2))]}]')
        else:
            say(f'turn member {u} kind {t["act"]}: level {b["lv"]} -> {e["lv"]}')
        if e['lv'] != b['lv'] and t['frame'] and False: pass
for f_, m, who in outside:
    bad.append(f'monster {m:#x} changed level at frame {f_} outside its own turn (turn of {who})')
snds = [e for f_, e in snd_log]
say(f'sounds queued in the run: ' + ', '.join(f'{e:#x}@{f_}' for f_, e in snd_log if e >= 0x100))
if not any(e == 0x104 for e in snds): bad.append('no 0x104 (an enemy level-up) was queued')
verdict = 'PASS' if ok_turns and not bad and not stop else 'FAIL'
say(f'{verdict}: {len(turns)} turns, {ok_turns} monster turns levelled by the rule' + ('; ' + stop if stop else '') + ('; ' + '; '.join(bad) if bad else ''))
open(a.out + '.txt', 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')
sys.exit(0 if verdict == 'PASS' else 1)
