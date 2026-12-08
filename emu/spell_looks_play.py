"""Spell looks (OPT_SPELL_LOOKS: decomp/s3/effect/fx_look.h, the rows in fx_looks.h; 6 Dec 2026, branch effect-variants) in Beetle,
on an image built with the switch, from one of the owner's real S3 saves.

    python -I emu/spell_looks_play.py IMAGE.cue OUT --bram SAVES.bin --file NAME [--cart 4mb|none] [--frames N]
                                      [--pairs 0005:2005,000B:100B,001E:101E] [--every 15] [--span 900]

1. The cast. The file is booted as emu/blacksmith_play.py boots a save (one_room_play's: Gabriel's room, the menu's Load, the file),
   its battle played on with lockstep's auto input and the party AI-led (record +0x96, as banks_s1test.battle_play: an aid standing
   in for the player's turns). On the first party turn whose unit knows a spell it has the MP for, the action record (0x0605DC00:
   kind, spell, level, count, targets) is rewritten after the AI wrote it to that spell at level 1 (the unit's own spell, level and
   MP: the choice the player makes in the magic menu; targets the AI's enemy for an enemy spell, else the caster; --enemy: only
   an enemy spell on a turn the AI aims at an enemy, so the effect plays on a monster). The frame X013
   resolves it (0x06087E84 the caster, 0x06087E8A the spell, 0x06087E94 the level - 1; x013_cast computes its effect code into
   0x06087E7E the same frame and copies it to X014's word, 0x0609D36C through X014's pointer 0x06088588, after ACT_WAIT(1): the same
   frame with COMBAT_FAST_LOAD, which leaves that wait out) the state is kept: OUT/cast.state.
2. The looks. For each pair BASE:LOOK, from cast.state: X013's effect code (0x06087E7E) and its copy in X014's word written BASE,
   then LOOK (SYNTHETIC: the code pointed at the block and the look; no spell makes a look's code today, Extended Spells phase 4
   will), the same frames played.
   Checked: X014's word at the combat scene (the code the block runs with), the block in RAM (0x06048D00, its code against the
   image's own EFFECT.BIN block), and every --every frames over --span frames from the combat scene's start a state: its VDP1
   command list (pd_combat_test.vdp1_commands) and CRAM (2048 words), a screenshot. Per pair: the VDP1 lists of BASE and LOOK
   compared (commands, their kinds, sizes, colour banks and places), the CRAM words that differ by range, and the LOOK's colours
   at the block's sites against the BASE's through the look's row (fxl_col, the C's transform written again here).
OUT/report.txt, OUT/<pair>/<code>_<frame>.png and .cram (the checkpoints), OUT/<pair>/vdp1_<code>_<frame>.txt (the chosen one)."""
import os, sys, struct, argparse, hashlib, types, json
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(HERE)
for p in (HERE, os.path.join(REPO, 'tools'), os.path.join(REPO, 'tools', 'data'), os.path.join(REPO, 'tools', 'builder')):
    sys.path.insert(0, p)

TABLE, ROW = 0x0602F16C, 20                          # X002's spell table: target kind, ..., levels {range, area, MP, power}
CUR_UNIT, ACTION = 0x0605DC88, 0x0605DC00
CHARS, MONS = 0x06033BE0, 0x0602BAA0
ACT_ATTACKER, ACT_SPELL, ACT_LEVEL, FX_CODE = 0x06087E84, 0x06087E8A, 0x06087E94, 0x06087E7E
X014_BASE, X014_STATE, EF_CODE, X014_FXPTR = 0x06088000, 0x0609A524, 0x0609D36C, 0x06088588
BLOCK_AT, BLOCK_CODE = 0x06048D00, 0x3000           # the block's first 12 KB: code in every block of the three
BLOCK_READ = 90                                      # frames from the combat's start when the block's code is read: it has landed by +40 in both flows
SLOT = {0x05: 46, 0x0B: 1, 0x1E: 27}                 # the base spells' blocks (x014_effect_slot)
# the rows (fx_looks.h) of the looks the default pairs use: (block, look) -> (sites, mode, stops); sites: (CRAM word, count) each
SITES = {46: {1: (0x200, 128), 2: (0x180, 128)}, 1: {1: (0x200, 128), 2: (0x180, 128)}, 27: {1: (0x180, 128)}}


def rec(u): return CHARS + 0xB0 * u if u < 0x80 else MONS + 0xB0 * u


def rows():
    """{(block, look): (sites, mode, flags, bright, stops)} parsed from decomp/s3/effect/fx_looks.h"""
    import re
    t = open(os.path.join(REPO, 'decomp', 's3', 'effect', 'fx_looks.h'), encoding='utf-8').read()
    t = re.sub(r'/\*.*?\*/', '', t, flags=re.S)
    env = dict(FXL_PAL_A=1, FXL_PAL_B=2, FXL_RAMPS=4, FXL_LIGHT=8, FXL_KEEP=0, FXL_GRAD=1, FXL_SWAP=2, FXL_RAINBOW=3,
               FXL_INVERT=1, FXL_MIRROR_X=2, FXL_MIRROR_Y=4, FXL_MIRROR_Z=8, FXL_R=0, FXL_G=1, FXL_B=2, FXL_MAX=3,
               FXL_RGB=lambda r, g, b: b << 10 | g << 5 | r, FXL_SRC=lambda r, g, b: r | g << 2 | b << 4)
    out = {}
    for m in re.finditer(r'FXL_ROW\((.*?)\)\s*$', t, flags=re.M):
        v = eval('(' + m.group(1).replace('|', '|') + ')', {}, env)
        blk, k, st, md, fl, sc, br, c0, c1, c2, c3 = v[:11]
        out[(blk, k)] = (st, md, fl, br, (c0, c1, c2, c3))
    return out


def fxl_col(row, c, k=0):
    """fx_look.h fxl_col_body for one colour (the C's integer steps)"""
    st, md, fl, br, stops = row
    if not c & 0x7FFF: return c
    ch = [c & 31, (c >> 5) & 31, (c >> 10) & 31]
    ch.append(max(ch))
    l = (ch[0] * 77 + ch[1] * 150 + ch[2] * 29) >> 5
    if md == 1:
        l = l * 3; l += l >> 5
        f = l & 255; l >>= 8
        a, b = stops[l], stops[l + 1]
        o = [(((a >> s) & 31) * (256 - f) + ((b >> s) & 31) * f) >> 8 for s in (0, 5, 10)]
    elif md == 2:
        o = [ch[(stops[0] >> (2 * s)) & 3] for s in range(3)]
    elif md == 3:
        l >>= 3; o = []
        i = 160 + ((k * 3) >> 1)
        for s in range(3):
            f = i if i < 192 else i - 192
            f = 0 if f >= 128 else min(f, 128 - f)
            f = min(f, 32)
            o.append(l - ((l * f) >> 5)); i -= 64
    else:
        o = ch[:3]
    r = 0
    for s in (2, 1, 0):
        x = o[s]
        if fl & 1: x = 31 - x
        if br: x = (x * br) >> 4
        r = r << 5 | min(x, 31)
    return 0x8000 | r


def boot(a, out):
    import libretro_host, banks_s1test as T
    import blacksmith_play as B
    if not getattr(libretro_host, '_fx1', None):
        H = libretro_host.Host
        def host(*k, **kw):
            o = dict(kw.get('options') or {}); o['beetle_saturn_cart'] = T.CARTS[a.cart]; kw['options'] = o
            return H(*k, **kw)
        libretro_host.Host, libretro_host._fx1 = host, True
    ns = types.SimpleNamespace(image=a.image, out=out, bram=a.bram, file=a.file, cart=a.cart, frames=30000, hq=None, stand_ins=None,
                               join='', level='')
    r = B.BS(ns)
    return r if r.boot() else None


def find_cast(r, a, say):
    """play the file's battle until X013 resolves a party unit's spell; the state then (bytes) or None"""
    import lockstep
    h = r.h
    tab = h.read(TABLE, ROW * 74)
    def party():
        return [u for u in range(60) if h.read(rec(u) + 0x99, 1)[0] and h.read(rec(u) + 0x97, 1)[0] == 0 and h.r16(rec(u) + 0x82)]
    cur, t0 = h.r32(CUR_UNIT), None
    for f in range(a.frames):
        h.buttons = lockstep.auto_buttons(h, f)
        if f % 30 == 0:
            for u in party(): h.write(rec(u) + 0x96, b'\x01')
        h.run(1)
        u = h.r32(CUR_UNIT)
        if u != cur:
            cur = u
            t0 = dict(unit=u, reset=False, job=None) if u < 60 else None
        if not t0: continue
        ra = h.read(ACTION, 24)
        kind, sp, lv, n = struct.unpack('>hhhh', ra[:8])
        tg = [x for x in struct.unpack('>8h', ra[8:24]) if x >= 0][:max(n, 0)]
        if kind in (99, -32768): t0['reset'] = True
        elif t0['reset'] and t0['job'] is None and kind in (0, 1, 2) and n >= 1:
            mp = h.read(rec(u) + 0x84, 1)[0]
            for k in range(3):
                s, L = h.read(rec(u) + 0x24 + 2 * k, 2)
                if not L or s >= 74 or s == 0x3B: continue
                enemy = tab[ROW * s] == 1
                if enemy and not (tg and tg[0] >= 0x80): continue
                if not enemy and (a.enemy or (tab[ROW * s + 4] & 15) != 0): continue
                if mp < tab[ROW * s + 6]: continue
                t0['job'] = (s, 1)
                h.write(ACTION, struct.pack('>hhh', 1, s, 1))
                if not enemy: h.write(ACTION + 6, struct.pack('>hh', 1, u))
                say(f'frame {f}: unit {u} casts its own spell {s:#04x} at level 1 (it knows level {L}; MP {mp}): the menu choice '
                    f'forced, {"an enemy target (the AI\'s)" if enemy else "itself"}')
                break
            else:
                t0['job'] = False
        j = t0['job']
        if j and h.r32(ACT_ATTACKER) == u and h.r16(ACT_SPELL) == j[0] and h.r16(ACT_LEVEL) == j[1] - 1:
            say(f'frame {f}: X013 resolved it: effect code {h.r16(FX_CODE):#06x} (X014\'s word {h.r16(EF_CODE) if h.r32(X014_BASE) else 0:#06x})')
            return h.state_bytes()
    return None


def image_blocks(image):
    """{block: its 32 KB} from the image's Track 1 (Mode 1 raw sectors), found by the built blocks' second sector"""
    cue = open(image, encoding='latin1').read()
    import re
    t1 = os.path.join(os.path.dirname(image), re.findall(r'FILE "([^"]+)"', cue)[0])
    data = open(t1, 'rb').read()
    out = {}
    for blk in sorted(set(SLOT.values())):
        p = os.path.join(os.environ.get('FX1_BLOCKS', 'D:/SF3Sync/runs/fx1/eff_on'), f'E{blk:02d}.BIN')
        b = open(p, 'rb').read()
        at = data.find(b[2048:2048 + 512])
        while at >= 0 and (at - 16) % 2352: at = data.find(b[2048:2048 + 512], at + 1)
        if at < 0: continue
        s0 = (at - 16) // 2352 - 1
        out[blk] = b''.join(data[(s0 + k) * 2352 + 16:(s0 + k) * 2352 + 2064] for k in range(16))
    return out


def play_code(h, blob, code, frames, every, span, out, tag, head):
    """from the cast's state with X013's code written `code`: [(frame from the combat's start, cram words, vdp1 list)], the code X014
    ran with, the block's bytes in RAM"""
    import lockstep, beetle
    import pd_combat_test as P
    h.load_state(blob)
    orig = h.r16(FX_CODE)
    h.write(FX_CODE, struct.pack('>H', code))
    p = h.r32(X014_FXPTR) if h.read(X014_BASE, 16) == head else 0
    if 0x06088000 <= p < 0x060A0000 and h.r16(p) == orig: h.write(p, struct.pack('>H', code))   # X013's copy (X014_FX_WORD)
    start, got, ran, blk = None, [], None, None
    tmp = os.path.join(out, '_cp.state')
    for f in range(frames):
        h.buttons = lockstep.auto_buttons(h, f)
        h.run(1)
        x014 = h.read(X014_BASE, 16) == head
        st = h.r32(X014_STATE) if x014 else 0
        if start is None and x014 and st and st < 0x01000000 and not st & 0xFFFF: start = f
        if start is None: continue
        d = f - start
        if ran is None and x014 and h.r16(EF_CODE) != 0xFFFF: ran = h.r16(EF_CODE)
        if d == BLOCK_READ: blk = h.read(BLOCK_AT, BLOCK_CODE)   # not at 30: the enemy cast's block lands in RAM between +30 and +35 (fx1e)
        if d % every == 0 and d <= span:
            h.save_state(tmp)
            s = beetle.sections(tmp)
            cram = struct.unpack('>2048H', beetle.be16_words(s['VDP2']['CRAM']))
            got.append((d, cram, P.vdp1_commands(tmp), h.r16(EF_CODE) if x014 else 0xFFFF))
            try: h.screenshot(os.path.join(out, f'{tag}_{d:04d}.png'))
            except Exception: pass
        if d > span: break
    if os.path.exists(tmp): os.remove(tmp)
    return got, ran, blk, start


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('image'); ap.add_argument('out')
    ap.add_argument('--bram', required=True); ap.add_argument('--file', required=True)
    ap.add_argument('--cart', default='4mb', choices=('none', '4mb')); ap.add_argument('--frames', type=int, default=20000)
    ap.add_argument('--pairs', default='0005:2005,000B:100B,001E:101E')
    ap.add_argument('--every', type=int, default=15); ap.add_argument('--span', type=int, default=900)
    ap.add_argument('--run', type=int, default=3000, help='frames played from the cast for each code')
    ap.add_argument('--enemy', action='store_true', help='only an enemy spell on a turn the AI aims at an enemy (the effect shown '
                    'on a monster); without it the first spell the unit can cast, a self-target one on itself')
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    lines = []
    def say(t):
        print(t, flush=True); lines.append(t)
    def done(code):
        open(os.path.join(a.out, 'report.txt'), 'w', encoding='utf-8').write('\n'.join(lines) + '\n'); sys.exit(code)
    say(f'image {a.image}; owner save {a.file} from {os.path.basename(a.bram)}; cartridge {a.cart}')
    r = boot(a, os.path.join(a.out, 'boot'))
    if not r: say('NOT BOOTED'); done(1)
    h = r.h
    cs = os.path.join(a.out, 'cast.state')
    blob = find_cast(r, a, say)
    if blob is None: say(f'no party spell resolved in {a.frames} frames'); done(1)
    open(cs, 'wb').write(blob)
    want = image_blocks(a.image)
    import transl_values
    head = transl_values.read_modules(a.image, ('X014',))['X014'][:16]
    lut = rows()
    bad = 0
    for pair in a.pairs.split(','):
        b, l = (int(x, 16) for x in pair.split(':'))
        blk, look = SLOT[b & 0xFF], (l >> 12) & 7
        row = lut[(blk, look)]
        pd = os.path.join(a.out, f'{b:04X}_{l:04X}')
        os.makedirs(pd, exist_ok=True)
        say(f'== block {blk}: base {b:#06x} against look {look} ({l:#06x}; SYNTHETIC: X013\'s effect code pointed at it)')
        res = {}
        for code in (b, l):
            got, ran, mem, start = play_code(h, blob, code, a.run, a.every, a.span, pd, f'{code:04X}', head)
            same = mem is not None and blk in want and mem == want[blk][:BLOCK_CODE]
            say(f'  {code:#06x}: combat scene from frame {start} after the cast; X014 ran the effect with {ran if ran is None else hex(ran)}; '
                f'block {blk} in RAM: ' + ('its code equals the image\'s E%02d' % blk if same else 'NOT the image\'s block' if mem else 'not seen')
                + f'; {len(got)} checkpoints')
            if ran != code or not same: bad += 1
            res[code] = got
        cb, cl = res[b], res[l]
        n = min(len(cb), len(cl))
        if not n: say('  no checkpoints'); bad += 1; continue
        best, rep = None, []
        for i in range(n):
            d, crb, vb, eb = cb[i]; _, crl, vl, el = cl[i]
            sv = lambda v: [(c[0] & 0x7FFF, c[2], c[3] & 0xF000, c[5], c[6], c[7]) for c in v]
            same_v = sv(vb) == sv(vl)
            diff = [k for k in range(2048) if crb[k] != crl[k]]
            sites = SITES.get(blk, {})
            tot = ok = 0
            for bit, (at, cnt) in sites.items():
                if not row[0] & bit: continue
                for k in range(cnt):
                    tot += 1
                    ok += fxl_col(row, crb[at + k], (k * (128 // cnt)) & 127) == crl[at + k]
            rng = {}
            for k in diff:
                key = '%03X-%03X' % (k & ~0x7F, (k & ~0x7F) + 0x7F)
                rng[key] = rng.get(key, 0) + 1
            rep.append((d, len(vb), len(vl), same_v, len(diff), rng, ok, tot, eb))
            # the chosen checkpoint: the effect running, the most site colours right, then the most CRAM words changed (the
            # look's colours and the light all in use), then the most commands
            if eb != 0xFFFF and (best is None or (ok, len(diff), len(vb)) > (rep[best][6], rep[best][4], rep[best][1])):
                best = len(rep) - 1
        for d, nb, nl, sv_, nd, rng, ok, tot, eb in rep:
            if d % 60 == 0 or rep.index((d, nb, nl, sv_, nd, rng, ok, tot, eb)) == best:
                say(f'  +{d:4d}: VDP1 {nb} / {nl} commands, ' + ('the same list (kinds, sizes, colour banks, places)' if sv_ else 'lists DIFFER')
                    + f'; CRAM {nd} words differ ({", ".join(f"{k}: {v}" for k, v in sorted(rng.items())) or "none"}); the look\'s sites: {ok} of '
                    f'{tot} colours = fxl_col(base)' + (' (no effect running)' if eb == 0xFFFF else ''))
        if best is None: say('  the effect was not seen running'); bad += 1; continue
        d = rep[best][0]
        say(f'  chosen frame +{d}: {pd}\\{b:04X}_{d:04d}.png (original) then {l:04X}_{d:04d}.png (the look)')
        for code, got in ((b, cb), (l, cl)):
            g = got[best]
            open(os.path.join(pd, f'{code:04X}_{d:04d}.cram'), 'wb').write(struct.pack('>2048H', *g[1]))
            open(os.path.join(pd, f'vdp1_{code:04X}_{d:04d}.txt'), 'w').write(
                '\n'.join('%3d ctl %04X link %04X pmod %04X colr %04X srca %04X size %04X xa %5d ya %5d' % ((k,) + c[:6] + (
                    c[6] - 65536 * (c[6] > 32767), c[7] - 65536 * (c[7] > 32767))) for k, c in enumerate(g[2])) + '\n')
        if rep[best][6] != rep[best][7] or not rep[best][3]: bad += 1
    say(f'{"PASS" if not bad else "FAIL (%d)" % bad}')
    done(1 if bad else 0)


if __name__ == '__main__':
    main()
