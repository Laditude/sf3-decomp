"""FX4 A in real play (10 Dec 2026, fxl2): Blizzard* (spell 80, Extended Spells' row: anim_spell 146 = 0x80 | 18) cast in a battle on an image built
with the Extended Spells and the Spell Looks (build.py definitive --developer --enable extended-spells,spell-looks,ramcart-cache --target cart),
from one of the owner's real S3 saves (spell_looks_play.py's boot and AI-led party).

    python -I emu/fxl2_play.py IMAGE.cue OUT --bram SAVES.bin --file NAME [--frames 40000] [--every 4]

SYNTHETIC steps, as spell_looks_play.find_cast: the party is AI-led (record +0x96), and on the first party turn the AI aims at a monster the action
record (0x0605DC00) is rewritten to spell 80 level 1 at that target (no unit knows Blizzard* yet: the menu choice a player would make is forced),
and the caster's MP set to 99 (the row's cost 10 was the point of the cast, not the MP). Everything after that is the game's own code: X013
resolves the cast (x013_fx_code builds the word), X014 loads EFFECT.BIN block 36 and runs it, x014_hit takes the HP.
Checked and written to OUT/report.txt: X013's effect code (expect 0x8112: a special's type 18 with the variant 2), X014's word, the block in RAM
(its first 12 KB against the image's own EFFECT.BIN block 36), the target's HP before and after (damage applied), the frames the effect ran, and
OUT/frames/NNNN.png every --every frames from the combat scene's start to the cast's end (the contact sheet is made from these)."""
import os, sys, struct, argparse, types, json
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import spell_looks_play as S


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('image'); ap.add_argument('out')
    ap.add_argument('--bram', default='P:/Projects/Modding - SF3 Project/Work/incoming/saves_2026-11-02/ExternalBackupRAM-Sc3-Ch4.bin')
    ap.add_argument('--file', default='SFORCE33_05')
    ap.add_argument('--frames', type=int, default=40000)
    ap.add_argument('--every', type=int, default=4)
    ap.add_argument('--spell', type=int, default=80)
    ap.add_argument('--cart', default='4mb')
    a = ap.parse_args()
    import lockstep
    out = a.out
    os.makedirs(os.path.join(out, 'frames'), exist_ok=True)
    rep = open(os.path.join(out, 'report.txt'), 'w', encoding='utf-8')
    def say(t):
        print(t, flush=True); rep.write(t + '\n'); rep.flush()
    r = S.boot(types.SimpleNamespace(image=a.image, bram=a.bram, file=a.file, cart=a.cart), os.path.join(out, 'boot'))
    if not r: say('NOT BOOTED'); return 1
    h = r.h
    import transl_values
    head = transl_values.read_modules(a.image, ('X014',))['X014'][:16]
    scene0 = None
    cur, t0, done, start = h.r32(S.CUR_UNIT), None, None, None
    tgt = hp0 = None
    seen_code, ran, end = None, None, None
    for f in range(a.frames):
        h.buttons = lockstep.auto_buttons(h, f)
        if f % 30 == 0:
            for u in [u for u in range(60) if h.read(S.rec(u) + 0x99, 1)[0] and h.read(S.rec(u) + 0x97, 1)[0] == 0 and h.r16(S.rec(u) + 0x82)]:
                h.write(S.rec(u) + 0x96, b'\x01')
        h.run(1)
        u = h.r32(S.CUR_UNIT)
        if u != cur:
            cur = u
            t0 = dict(unit=u, reset=False, job=None) if u < 60 else None
        if t0 and done is None:
            kind, sp, lv, n = struct.unpack('>hhhh', h.read(S.ACTION, 8))
            tg = [x for x in struct.unpack('>8h', h.read(S.ACTION + 8, 16)) if x >= 0][:max(n, 0)]
            if kind in (99, -32768): t0['reset'] = True
            elif t0['reset'] and t0['job'] is None and kind in (0, 1, 2) and n >= 1 and tg and tg[0] >= 0x80:
                t0['job'] = True
                h.write(S.rec(u) + 0x84, b'\x63')
                h.write(S.ACTION, struct.pack('>hhh', 1, a.spell, 1))
                tgt = tg[0]; hp0 = h.r16(S.rec(tgt) + 0x82)
                say(f'frame {f}: unit {u} (record {S.rec(u):#x}) forced to cast spell {a.spell} level 1 at monster {tgt:#x} (HP {hp0}); MP set to 99 (SYNTHETIC)')
            if t0['job'] and h.r32(S.ACT_ATTACKER) == u and h.r16(S.ACT_SPELL) == a.spell and h.r16(S.ACT_LEVEL) == 0:
                seen_code = h.r16(S.FX_CODE)
                say(f'frame {f}: X013 resolved it: effect code {seen_code:#06x}')
                done = f
        if done is None: continue
        x014 = h.read(S.X014_BASE, 16) == head
        st = h.r32(S.X014_STATE) if x014 else 0
        word = h.r16(S.EF_CODE) if x014 else 0xFFFF
        if x014 and scene0 is None and st and st < 0x01000000 and not st & 0xFFFF: scene0 = f
        if scene0 is None: continue
        if start is None and word != 0xFFFF and f > scene0 + 20:
            start = f; ran = word
            blk = h.read(S.BLOCK_AT, 0x8000)
            say(f'frame {f} (combat scene +{f - scene0}): X014 runs the effect word {word:#06x}; the block in RAM begins {blk[:8].hex()}')
            try:
                data = open(a.image.replace('.cue', ' (Track 1).bin'), 'rb').read()
                key = blk[2048:2048 + 512]
                at = data.find(key)
                while at >= 0 and (at - 16) % 2352: at = data.find(key, at + 1)
                s0 = (at - 16) // 2352 - 1
                same = at >= 0 and b''.join(data[(s0 + k) * 2352 + 16:(s0 + k) * 2352 + 2064] for k in range(6)) == blk[:12288]
                say(f'the block found in the image at sector {s0 + 1 if at >= 0 else None}; first 12 KB equal to the image copy: {same}')
            except Exception as e:
                say(f'image check failed: {e}')
        if start is not None:
            d = f - scene0
            if d % a.every == 0:
                h.screenshot(os.path.join(out, 'frames', '%04d.png' % d))
            if word != ran and end is None and f - start > 5:
                end = f - start; say(f'frame {f}: the effect ended after {f - start} frames (X014 word now {word:#06x})')
            if end is not None and f - start > end + 90:
                hp1 = h.r16(S.rec(tgt) + 0x82)
                say(f'target HP {hp0} -> {hp1} ({"damage applied" if hp1 < hp0 else "NO DAMAGE"})')
                say('PASS' if seen_code == 0x8112 and ran == 0x8112 and hp1 < hp0 else 'CHECK')
                break
    else:
        say('no cast within the frames')
        return 1
    return 0


if __name__ == '__main__':
    sys.exit(main())
