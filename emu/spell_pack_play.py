"""The spell pack's changes to the game's own spells (OPT_SPELL_PACK: data/spells/spell_pack_changes.csv, decomp/s3/x002_spell_pack.h,
decomp/include/spell_pack.h; 6 Dec 2026, branch spell-pack-values) in Beetle, from the owner's real S3 saves.

    python -I emu/spell_pack_play.py ON.cue OUT --bram SAVES.bin --file NAME [NAME ...] [--off OFF.cue] [--frames N] [--cart 4mb|none]

Each NAME is booted as emu/blacksmith_play.py boots a save (one_room_play's: Gabriel's room, the menu's Load, the file, the only one in the
internal backup RAM), with the cartridge of --cart (the spell pack is a 4 MB item).
  values   X002's spell table (0x0602F16C, 74 rows of 20 bytes) read from RAM, against the disc's X002 (Work/S3/X002.BIN) with the CSV applied
           (ON) and as it is (--off: an image built without the switch, the first NAME only). Every other byte that differs is listed, so a
           decomp fix that writes the table (FIX_ACID_BREATH_ELEMENT: Acid Breath's element) shows by name.
  battle   ON only: the file's battle played on, the party AI-led (record +0x96, as banks_s1test.battle_play; an aid standing in for the
           player's turns) with lockstep's auto input. Two kinds of forced casts, each once, on a party unit's turn: the unit's action
           record (0x0605DC00: kind, spell, level 1-based, count, targets) rewritten after the AI has written it (after the turn's 99 reset),
           targets kept (an enemy spell) or the caster itself (an ally spell, range 0 allowed):
             knower  a changed spell (element or values) at level 1 or 2 by a unit that knows it at that level and has the MP: the choice
                     the player makes in the magic menu (real play: the unit's own spell, level and MP)
             planted SYNTHETIC: every new level (Confuse 3; Soul Steal, Chaos Gate, Inferno, Thunder Breath, Acid Breath 3-4; Fire Breath and
                     Blizzard Breath 4) and each changed level no knower cast (Soul Steal 1-2, Aura 4), on any party unit, MP and max MP
                     (+0x84, +0x12) set to 99 first
           For each: X013's resolve seen (0x06087E84 the caster, 0x06087E8A the spell, 0x06087E94 the level - 1), the effect code
           (0x06087E7E; the new levels against x013_fx_code's expected codes), the MP taken against the row's MP, the targets' HP, and the
           combat scene (X014 loaded at 0x06088000 and its state 0x0609A524 off 0): screenshots at +60 and +300, a state at +120 with its
           VDP1 command list checked (pd_combat_test.check_vdp1: commands drawn, textures inside VRAM, no zero size). A run ends when the
           queue is empty, at a fault (the image's own handlers, crash_handlers.fault_ranges), when the picture stays the same for 3,600
           frames, or after --frames; the next NAME then goes on with what is left of the queue.
OUT/report.txt; OUT/<file>/*.png. Exit 1 when a value check or a cast check fails or a fault is seen."""
import os, sys, struct, argparse, hashlib, types
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(HERE)
for p in (HERE, os.path.join(REPO, 'tools'), os.path.join(REPO, 'tools', 'data'), os.path.join(REPO, 'tools', 'builder')):
    sys.path.insert(0, p)

TABLE, ROW, N_SPELLS, X002_BASE = 0x0602F16C, 20, 74, 0x0602A000
CUR_UNIT, ACTION = 0x0605DC88, 0x0605DC00
CHARS, MONS = 0x06033BE0, 0x0602BAA0
ACT_ATTACKER, ACT_SPELL, ACT_LEVEL, FX_CODE = 0x06087E84, 0x06087E8A, 0x06087E94, 0x06087E7E
X014_BASE, X014_STATE = 0x06088000, 0x0609A524
# x013_fx_code's codes for the new levels with the switch on (the sh2emu run of the built X013 over all 74 x 4 pairs, 6 Dec 2026)
EXPECT_FX = {(0x0D, 3): 0x020E, (0x05, 3): 0x0105, (0x05, 4): 0x0105, (0x47, 3): 0x0147, (0x47, 4): 0x0147, (0x06, 3): 0x0106,
             (0x06, 4): 0x0106, (0x20, 3): 0x0120, (0x20, 4): 0x0120, (0x24, 3): 0x021E, (0x24, 4): 0x021E, (0x1E, 4): 0x001E,
             (0x1F, 4): 0x031E,
             (0x10, 3): 0x0810, (0x10, 4): 0x0910}          # Drain (SPL8 A): L3 the HP drain's look (L1), L4 the MP drain's (L2)
EXTRA = [(0x05, 1), (0x05, 2), (0x12, 4)]          # changed values on levels the game has: planted when no knower casts them
FIX_NAMES = {TABLE + ROW * 0x24 + 2: 'FIX_ACID_BREATH_ELEMENT (Acid Breath +2, element)'}
# POISON_ELEMENT (the spv1 image has it on): element byte +2 of rows 0x0F 0x14 0x24 0x3F = 7 (Poison). Not the pack's; accepted
# when the RAM and image say 7 (8 Dec 2026, spvstall: they were counted as value failures, 2 of the verdict's FAIL (3))
POISON_ELEM = {TABLE + ROW * sp + 2: 'POISON_ELEMENT (element 7)' for sp in (0x0F, 0x14, 0x24, 0x3F)}


def rec(u): return CHARS + 0xB0 * u if u < 0x80 else MONS + 0xB0 * u


def game_table():
    d = open(os.path.join(os.environ['SF3_WORK'], 'S3', 'X002.BIN'), 'rb').read()
    return d[TABLE - X002_BASE:TABLE - X002_BASE + ROW * N_SPELLS]


def table_diffs(ram, want):
    return [(TABLE + k, ram[k], want[k]) for k in range(len(want)) if ram[k] != want[k]]


def explain(d):
    a, got, want = d
    sp, o = divmod(a - TABLE, ROW)
    what = 'target kind element formula'.split()[o] if o < 4 else f'L{(o - 4) // 4 + 1} ' + ('range', 'area', 'MP', 'power')[(o - 4) % 4]
    return (f'{a:#010x} spell {sp:#04x} +{o} ({what}): RAM {got} expected {want}' + (f' = {FIX_NAMES[a]}' if a in FIX_NAMES else '')
            + (f' ; accepted as {POISON_ELEM[a]}' if a in POISON_ELEM and got == 7 else ''))


def boot(a, image, name, out):
    """a BS run (blacksmith_play's boot) with the cartridge of --cart: config_page_play.Run makes its Host with no cartridge"""
    import libretro_host, banks_s1test as T
    import blacksmith_play as B
    if not getattr(libretro_host, '_spv1', None):
        H = libretro_host.Host
        def host(*k, **kw):
            o = dict(kw.get('options') or {}); o['beetle_saturn_cart'] = T.CARTS[a.cart]; kw['options'] = o
            return H(*k, **kw)
        libretro_host.Host, libretro_host._spv1 = host, True
    ns = types.SimpleNamespace(image=image, out=out, bram=a.bram, file=name, cart=a.cart, frames=30000, hq=None, stand_ins=None,
                               join='', level='')
    r = B.BS(ns)
    return r if r.boot() else None


class Job:
    def __init__(self, sp, lv, kind, unit=None):
        self.sp, self.lv, self.kind, self.unit = sp, lv, kind, unit
        self.done, self.res = False, {}

    def __repr__(self): return f'{self.kind} spell {self.sp:#04x} L{self.lv}' + (f' unit {self.unit}' if self.unit is not None else '')


def battle(r, a, say, jobs, changed, x014_head, out, plant=True):
    import lockstep, crash_handlers
    import banks_s1test as T
    import pd_combat_test as P
    h = r.h
    rows = h.read(TABLE, ROW * N_SPELLS)
    def lvl(sp, lv):
        b = rows[ROW * sp + 4 + 4 * (lv - 1):ROW * sp + 8 + 4 * (lv - 1)]
        return dict(rmax=b[0] >> 4, rmin=b[0] & 15, area=b[1], mp=b[2], power=b[3])
    def party():
        return [u for u in range(60) if h.read(rec(u) + 0x99, 1)[0] and h.read(rec(u) + 0x97, 1)[0] == 0 and h.r16(rec(u) + 0x82)]
    # the knowers: changed spells the units on the field know, levels 1-2 (one cast of each spell and level)
    have = {(j.sp, j.lv) for j in jobs if j.kind == 'knower'}
    for u in party():
        for k in range(3):
            sp, L = h.read(rec(u) + 0x24 + 2 * k, 2)
            if sp in changed:
                say(f'unit {u}: knows {changed[sp]} ({sp:#04x}) level {L}, MP {h.read(rec(u) + 0x84, 1)[0]}')
                for lv in range(1, min(L, 2) + 1):
                    if (sp, lv) not in have:
                        jobs.append(Job(sp, lv, 'knower', u)); have.add((sp, lv))
    for sp, lv in EXTRA if plant else ():           # a changed level no unit here knows: planted (once over all the files)
        if (sp, lv) not in have and not any((j.sp, j.lv) == (sp, lv) for j in jobs): jobs.append(Job(sp, lv, 'planted'))
    jobs.sort(key=lambda j: (j.kind != 'knower', j.done))
    handlers = crash_handlers.fault_ranges(h.read)
    t0, cur, still, lastpic, stop, fault = None, h.r32(CUR_UNIT), 0, None, f'--frames {a.frames} reached', None
    last_turn = 0
    brow = None                                 # the battle's scene row, read at the first unit turn (T.where)
    in_c, idle, starts, k = False, 0, [], 0
    def shot(n):
        try: h.screenshot(os.path.join(out, n + '.png'))
        except Exception: pass
    def close(t):
        j = t.get('job')
        if not j: return
        u = t['unit']
        mp1 = h.read(rec(u) + 0x84, 1)[0]
        res = j.res
        res.update(unit=u, mp0=t['mp0'], mp1=mp1, frame=t['frame'])
        res['tg1'] = {x: h.r16(rec(x) + 0x82) for x in res.get('tg0', {})}
        cost = lvl(j.sp, j.lv)['mp']
        seen = 'x013' in res
        res['tgmp1'] = {x: h.read(rec(x) + 0x84, 1)[0] for x in res.get('tgmp0', {})}
        drained = sum(res['tgmp0'][x] - res['tgmp1'][x] for x in res.get('tgmp0', {}))
        mx = h.read(rec(u) + 0x12, 1)[0]
        if j.sp == 0x10 and j.lv in (2, 4):          # Drain's MP levels (L2 the game's, L4 the pack's): the caster gets the drained MP back
            ok_mp = seen and mp1 == min(mx, t['mp0'] - cost + drained)
        else:
            ok_mp = seen and t['mp0'] - mp1 == cost
        hp1 = h.r16(rec(u) + 0x82)
        fx = res.get('fx')
        ok_fx = (j.sp, j.lv) not in EXPECT_FX or fx == EXPECT_FX[(j.sp, j.lv)]
        ok_v = res.get('vdp1') is not None and not res['vdp1'][2]
        if not seen:
            say(f'unit {u}: {j!r} not resolved by X013 this turn (tried again on a later turn)'); return
        j.done = True
        j.ok = ok_mp and ok_fx and ok_v
        lab = 'SYNTHETIC planted' if j.kind == 'planted' else 'real play (the unit\'s own spell; the menu choice forced)'
        say(f'{"PASS" if j.ok else "FAIL"} {lab}: unit {u} {changed.get(j.sp, hex(j.sp))} L{j.lv} at frame {t["frame"]}: '
            + f'X013 resolved it (frame {res["x013"]}), effect code ' + (f'{fx:#06x}' if fx is not None else 'none seen')
            + (f' (expected {EXPECT_FX[(j.sp, j.lv)]:#06x})' if (j.sp, j.lv) in EXPECT_FX else '')
            + f'; MP {t["mp0"]} -> {mp1} (the row\'s MP {cost}' + (f', {drained} drained back' if j.sp == 0x10 else '') + ')'
            + (f'; caster HP {res["chp0"]} -> {hp1}' if j.sp == 0x10 else '')
            + (''.join(f'; target {x:#x} MP {res["tgmp0"][x]} -> {res["tgmp1"][x]}' for x in res.get('tgmp0', {})) if j.sp == 0x10 else '')
            + ''.join(f'; target {x:#x} HP {res["tg0"][x]} -> {res["tg1"][x]}' for x in res.get('tg0', {}))
            + (f'; combat scene VDP1 {res["vdp1"][0]} commands, {res["vdp1"][1]} textured, problems {res["vdp1"][2] or "none"}' if res.get('vdp1') else '; no combat scene seen'))
    for f in range(a.frames):
        h.buttons = lockstep.auto_buttons(h, f)
        if f % 30 == 0:
            for u in party(): h.write(rec(u) + 0x96, b'\x01')
        h.run(1)
        u = h.r32(CUR_UNIT)
        if u != cur and (u < 60 or 0x80 <= u < 0xC0):
            if t0: close(t0)
            cur = u; last_turn = f
            if brow is None:
                w0 = T.where(h); brow = w0[1] if w0 else None
            t0 = dict(unit=u, frame=f, mp0=h.read(rec(u) + 0x84, 1)[0], reset=False, job=None) if u < 60 else None
        if t0:
            j = t0['job']
            ra = h.read(ACTION, 24)
            kind, sp, lv, n = struct.unpack('>hhhh', ra[:8])
            tg = [x for x in struct.unpack('>8h', ra[8:24]) if x >= 0][:max(n, 0)]
            if kind in (99, -32768): t0['reset'] = True
            elif t0['reset'] and 'x013' not in (j.res if j else {}) and kind in (0, 1, 2) and n >= 1:
                if j is None:
                    mp = h.read(rec(u) + 0x84, 1)[0]
                    for c in jobs:
                        if c.done: continue
                        enemy = rows[ROW * c.sp] == 1
                        if enemy and not (tg and tg[0] >= 0x80): continue
                        if not enemy and lvl(c.sp, c.lv)['rmin'] != 0: continue
                        if c.kind == 'knower' and (c.unit != u or mp < lvl(c.sp, c.lv)['mp']): continue
                        j = t0['job'] = c; c.res = {}
                        if c.kind == 'planted':           # SYNTHETIC aid: MP and max MP 99 (the cast clamps MP to the max: 99 -> 25 seen)
                            h.write(rec(u) + 0x12, bytes([99])); h.write(rec(u) + 0x84, bytes([99])); t0['mp0'] = 99
                        else: t0['mp0'] = mp
                        break
                if j and (kind, sp, lv) != (1, j.sp, j.lv):
                    h.write(ACTION, struct.pack('>hhh', 1, j.sp, j.lv))
                    if rows[ROW * j.sp] != 1: h.write(ACTION + 6, struct.pack('>hh', 1, u)); tg = [u]
                    j.res['tg0'] = {x: h.r16(rec(x) + 0x82) for x in tg}
                    j.res['tgmp0'] = {x: h.read(rec(x) + 0x84, 1)[0] for x in tg}
                    j.res['chp0'] = h.r16(rec(u) + 0x82)
            if j and h.r32(ACT_ATTACKER) == u and h.r16(ACT_SPELL) == j.sp and h.r16(ACT_LEVEL) == j.lv - 1:
                j.res.setdefault('x013', f)
                c = h.r16(FX_CODE)
                if c and not t0.get('combat'): j.res['fx'] = c      # the code X014 is given: as it stands when the combat scene starts
        x014 = h.read(X014_BASE, 16) == x014_head
        st = h.r32(X014_STATE) if x014 else None
        c = st is not None and st != 0 and st < 0x01000000 and not st & 0xFFFF
        idle = 0 if c else idle + 1
        if in_c and not c and idle < 60: c = True
        if c and not in_c:
            starts.append(f); k += 1
            if t0: t0['combat'] = True
        in_c = c
        if starts and t0 and t0['job'] and starts[-1] >= t0['frame'] and 'vdp1' not in t0['job'].res:
            d = f - starts[-1]
            tag = f'{k:02d}_{t0["job"].sp:02x}_L{t0["job"].lv}'
            if d in (60, 300): shot(f'{tag}_{d}')
            if d == 120:
                p = os.path.join(out, f'{tag}_120.state')
                h.save_state(p)
                t0['job'].res['vdp1'] = P.check_vdp1(P.vdp1_commands(p))
                say(f'  combat scene {k} +120 ({tag}): VDP1 {t0["job"].res["vdp1"][0]} commands, {t0["job"].res["vdp1"][1]} textured, '
                    f'problems {t0["job"].res["vdp1"][2][:5] or "none"}')
                if not a.keep_states: os.remove(p)
        pic = hashlib.sha1(bytes(h.frame[0])).digest() if getattr(h, 'frame', None) else None
        still = still + 1 if pic == lastpic else 0
        lastpic = pic
        if f % 300 == 299:
            pc = T.master_pc(h)
            if any(lo <= pc <= hi for lo, hi in handlers) or not (0x06000000 <= pc < 0x06100000 or 0x02000000 <= pc < 0x02800000):
                fault = stop = f'FAULT: PC {pc:08X} at frame {f}'; break
        if still >= 3600: stop = f'STOPPED: the same picture for 3,600 frames at frame {f}'; break
        if f - last_turn >= 6000:                   # 6 Dec 2026: the first ON run sat on "CD READ ERROR!" (a changing picture)
            shot('stalled')
            # (8 Dec 2026, coordinator: spvstall's rerun said "enemies alive 6/7" in the palace town: the monster records keep their
            # HP after the battle, so the battle's end is read from the scene row instead, as poison_element_play.py does)
            w = T.where(h)
            say(f'  stall check at frame {f}: PC {T.master_pc(h):08X}, scene row {w[1] if w else None} (the battle\'s {brow}), '
                f'picture still for {still} frames, X014 combat {"on" if in_c else "off"}')
            if brow is not None and w and w[1] != brow and not in_c:
                # 8 Dec 2026 (spvstall): the save's battle was won and the game went on to a town (SFORCE33_09: the palace, "Nothing found..."
                # from the auto input's A presses; the picture keeps changing). Not a hang: the save has no more fights to cast in.
                stop = (f'BATTLE OVER: the game left the battle (scene row {brow} -> {w[1]}), no combat scene, no unit\'s turn for 6,000 frames '
                        f'at frame {f} (stalled.png); the casts not reached stay NOT CAST')
                break
            fault = stop = f'STALLED: no unit\'s turn for 6,000 frames at frame {f} (stalled.png)'; break
        if plant and all(x.done for x in jobs) and not (t0 and t0['job']): stop = f'every cast done at frame {f}'; break
        if not plant and len(starts) >= 4 and f - starts[-1] > 900 and all(x.done for x in jobs):
            stop = f'control: 4 combat scenes played, frame {f}'; break
        if f % 5000 == 4999: shot(f'f{f + 1}')
    if t0: close(t0)
    shot('end')
    say(f'{stop}; {len(starts)} combat scenes')
    return fault


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('on'); ap.add_argument('out')
    ap.add_argument('--bram', required=True); ap.add_argument('--file', nargs='+', required=True)
    ap.add_argument('--off'); ap.add_argument('--frames', type=int, default=30000)
    ap.add_argument('--cart', default='4mb', choices=('none', '4mb'))
    ap.add_argument('--keep-states', action='store_true')
    ap.add_argument('--off-battle', action='store_true', help='the OFF image\'s battle played too (knower casts only, no planting): '
                    'a control for a stall or fault seen on ON')
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    import spell_pack, transl_values
    lines, bad = [], 0
    def say(t):
        lines.append(t); print(t, flush=True)
    changes = spell_pack.read_changes()
    changed = {}
    for c in changes: changed[c['id']] = c['name']
    game = game_table()
    want_on = spell_pack.apply(game, changes)
    say(f'the pack: {len(changes)} changes, {sum(1 for k in range(len(game)) if game[k] != want_on[k])} bytes of the table')
    if a.off and not os.path.exists(a.off):
        say(f'OFF {a.off}: not there (skipped)'); a.off = None
    for label, image, want in (('ON', a.on, want_on), ('OFF', a.off, game)):
        if not image: continue
        mods = transl_values.read_modules(image, ('X002', 'X014'))
        f = mods['X002'][TABLE - X002_BASE:TABLE - X002_BASE + ROW * N_SPELLS]
        df = table_diffs(f, want)
        say(f'{label} {image}: the image\'s X002 file: {len(df)} bytes differ from the ' + ('owner\'s sheet (the game + the CSV)' if label == 'ON' else 'game'))
        for d in df: say('   ' + explain(d))
    jobs = [Job(sp, lv, 'planted') for sp, lv in EXPECT_FX]           # every new level, SYNTHETIC
    off_jobs = []
    for label, image, want in (('ON', a.on, want_on), ('OFF', a.off, game)):
        if not image: continue
        head = transl_values.read_modules(image, ('X014',))['X014'][:16]
        for i, name in enumerate(a.file):
            if label == 'OFF' and i: break
            out = os.path.join(a.out, f'{label.lower()}_{name}')
            say(f'== {label}: {name} (the owner\'s real save) on {image}, cartridge {a.cart}')
            r = boot(a, image, name, out)
            if not r: say('FAIL: not loaded'); bad += 1; continue
            ram = r.h.read(TABLE, ROW * N_SPELLS)
            df = table_diffs(ram, want)
            say(f'{label} values: the spell table read from RAM: {len(df)} bytes differ from the '
                + ('owner\'s sheet (the game + the CSV)' if label == 'ON' else 'game (the disc\'s X002)'))
            for d in df: say('   ' + explain(d))
            if [d for d in df if d[0] not in FIX_NAMES and not (d[0] in POISON_ELEM and d[1] == 7 and label == 'ON')]: bad += 1
            if label == 'ON':
                if battle(r, a, say, jobs, changed, head, out): bad += 1
            elif a.off_battle:
                say('OFF battle (control): knower casts only')
                battle(r, a, say, off_jobs, changed, head, out, plant=False)
            r.h.close()
    # a planted level whose knower cast it is not planted again
    say('== summary')
    for j in jobs:
        if j.kind == 'planted' and not j.done and any(x.done and x.kind == 'knower' and (x.sp, x.lv) == (j.sp, j.lv) for x in jobs):
            j.done = j.ok = True; j.res['by'] = 'knower'
        say(f'{"PASS" if getattr(j, "ok", False) else ("FAIL" if j.done else "NOT CAST")} {j!r}' + (' (cast by its knower)' if j.res.get('by') else ''))
        if j.kind == 'planted' and not getattr(j, 'ok', False): bad += 1
        if j.kind == 'knower' and j.done and not j.ok: bad += 1
    for j in off_jobs: say(f'OFF control: {"cast" if j.done else "not cast"} {j!r}')
    say('verdict: ' + ('PASS' if not bad else f'FAIL ({bad})'))
    open(os.path.join(a.out, 'report.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
