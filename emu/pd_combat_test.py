"""The PD Standalone's combat scenes in a Special Battle (docs/PD_STANDALONE.md 9.7, 22 Nov 2026): a battle state of the
Standalone image played AI against AI (the party's units get the AI flag, +0x96), counting combat scenes (X014's model-load
state machine 0x0609A524 leaving 0), catching faults (the image's own exception handlers, emu/crash_handlers.py, or the
master CPU outside work RAM) and checking each combat scene's VDP1 command list in a saved state (not the screenshot alone:
commands drawn, their textures' sources inside VRAM, no command with a zero size).

    python -I emu/pd_combat_test.py IMAGE.cue STATE OUT_DIR [--frames 9000] [--shots 3] [--combats 3]
                                    [--cart none|4mb] [--saves DIR] [--spells 74,75,76]

STATE: a Special Battle state of the Standalone (Mode Select -> the hub -> the member selection -> the battle's map), made
from power-on by Work/pdstand/proof_2026-11-22/ (README). Every 30 frames the party's deployed units (side 0, records
0x06033BE0 + 0xB0 * i) get +0x96 = 1, the confirm button is tapped every 20 frames for the dialogue. Per combat scene:
screenshots at +60 and +300 frames, a state at +120 (VDP1 checked), and after the last one --combats stop; the run goes on
until --frames so that the return to the battle (the scene's X014 state back to 0, the master CPU running) is seen.
Per combat scene also the spell and unit X013 resolved and the messages of its script's banner commands (39: a spell's
name, X013's x013_cast_message), and each banner's text as X003 expanded it into its code buffer (22 Nov 2026: the PD's
spells 74-76's names, banks.h bank_spell_msg); --spells: a state spell<N>.state at the first combat scene casting each,
and the run ends once all were seen. Prints one line per combat scene and a verdict; exit status 1 on a fault."""
import os, sys, struct, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from libretro_host import Host, PAD
import crash_handlers

X014_BASE, X014_STATE = 0x06088000, 0x0609A524
BANNER_UP = 0x06099E60                  # X014: a banner (its cmd 39, x014_banner) showing
TEXT_BUF = 0x0603C660                   # X003: the codes of the message last expanded (x003_print_msg)
SCRIPT_START, SCRIPT_PTR = 0x060C8000, 0x06087E74   # X013's command script for X014 and its write pointer
ACT_ATTACKER, ACT_SPELL = 0x06087E84, 0x06087E8A    # X013: the acting unit, the spell being resolved
STAGE_TABLE, STAGE_PTR = 0x06099EDC, 0x0609D144   # X014: the stage records (the default and one per Special Battle), the chosen one


def banner_text(h):
    """the codes in X003's code buffer (to the 0 code) as text (x5lib's names for the control codes)"""
    sys.path.insert(0, os.path.join(HERE, '..', 'tools', 'text'))
    import x5lib
    codes = []
    for k in range(80):
        c = h.r16(TEXT_BUF + 2 * k)
        if not c: break
        codes.append(c)
    return x5lib.codes_to_text(codes)


def cast_of(h):
    """(spell, acting unit, the messages of the script's banner commands): X013's script for the combat scene, read as
    words from its start to the write pointer; a 39 followed by a word is taken as a banner command (a data word 39
    would be read as one too: compare against the spell)"""
    n = h.r32(SCRIPT_PTR) - SCRIPT_START
    w = struct.unpack('>%dh' % (n // 2), h.read(SCRIPT_START, n)) if 0 < n < 0x4000 else ()
    sp = struct.unpack('>h', h.read(ACT_SPELL, 2))[0]
    return sp, h.r32(ACT_ATTACKER), [w[k + 1] & 0xFFFF for k in range(len(w) - 1) if w[k] == 39]


def vdp1_commands(state_path):
    """the VDP1 command list of a saved state: [(control, link, pmod, colr, srca, size, xa, ya)] up to the end command"""
    import beetle
    s = beetle.sections(state_path)
    vram = beetle.be16_words(s['VDP1']['VRAM'])
    out = []
    for k in range(0, len(vram) // 32):
        w = struct.unpack_from('>16H', vram, 32 * k)
        out.append((w[0], w[1], w[2], w[3], w[4], w[5], w[6], w[7]))
        if w[0] & 0x8000: break
    return out


def check_vdp1(cmds, vram_size=0x80000):
    """(commands, textured, problems): sprites (normal 0, scaled 1, distorted 2) with a source outside VRAM or a zero size"""
    tex = bad = 0
    problems = []
    for k, (ctl, link, pmod, colr, srca, size, xa, ya) in enumerate(cmds):
        kind = ctl & 0xF
        if ctl & 0x8000 or kind > 2: continue
        tex += 1
        if srca * 8 >= vram_size: problems.append(f'cmd {k}: source {srca * 8:#x} outside VRAM')
        if (size >> 8) == 0 or (size & 0xFF) == 0: problems.append(f'cmd {k}: size {size:#06x}')
    return len(cmds), tex, problems


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('cue'); ap.add_argument('state'); ap.add_argument('out')
    ap.add_argument('--frames', type=int, default=9000); ap.add_argument('--shots', type=int, default=3)
    ap.add_argument('--combats', type=int, default=3, help='stop forcing the AI after this many combat scenes')
    ap.add_argument('--cart', default='none', choices=('none', '4mb')); ap.add_argument('--saves')
    ap.add_argument('--spells', help='spell ids (e.g. 74,75,76): keep forcing the AI until a combat scene casting each was '
                    'seen (then stop), whatever --combats says')
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    saves = a.saves or os.path.join(a.out, 'saves'); os.makedirs(saves, exist_ok=True)
    h = Host(saves=saves, options={'beetle_saturn_cart': {'none': 'None', '4mb': 'Extended RAM (4MB)'}[a.cart]})
    h.load_game(a.cue); h.load_state(a.state); h.run(2)
    head = h.read(X014_BASE, 16)
    want = {int(x, 0) for x in a.spells.split(',')} if a.spells else set()
    seen, casts, banner_on = set(), [], 0

    def master_pc():
        h.save_state(os.path.join(a.out, '_pc.state'))
        import beetle
        c, _ = beetle.load(os.path.join(a.out, '_pc.state'))
        return c.pc

    combats, in_c, fault, starts, problems, idle = 0, False, None, [], [], 0
    for f in range(a.frames):
        h.buttons = {PAD['A']} if f % 20 in range(10, 14) else set()
        h.run(1)
        if f % 30 == 0 and (combats < a.combats + 1 or want - seen):
            for i in range(60):
                r = 0x06033BE0 + 0xB0 * i
                if h.read(r, 1)[0] and h.read(r + 0x99, 1)[0] and h.read(r + 0x97, 1)[0] == 0:
                    h.write(r + 0x96, b'\x01')
        x014 = h.read(X014_BASE, 16) == head
        st = h.r32(X014_STATE) if x014 else None
        c = st is not None and st != 0 and st < 0x01000000 and not st & 0xFFFF
        idle = 0 if c else idle + 1             # a scene's state passes 0 between its loads: over after 60 frames
        if in_c and not c and idle < 60: c = True
        if c and not in_c:
            combats += 1; starts.append(f)
            print(f'frame {f}: combat scene {combats} starts', flush=True)
            sp, att, msgs = cast_of(h)          # X013's script for it: its banner commands (39) and their messages
            print(f'  the script: unit {att:#x}, spell {sp}, banner messages {[hex(m) for m in msgs]}', flush=True)
            if msgs: casts.append(dict(frame=f, unit=att, spell=sp, msgs=msgs, banner=None))
            if msgs and sp in want and sp not in seen:
                seen.add(sp)
                h.save_state(os.path.join(a.out, f'spell{sp}.state'))
        in_c = c
        if x014:                                # X014's banner up: the text X003 expanded for it (its code buffer)
            b = h.r16(BANNER_UP)
            if b and not banner_on:
                text = banner_text(h)
                print(f'frame {f}: banner "{text}"', flush=True)
                if casts and casts[-1]['banner'] is None: casts[-1]['banner'] = text
            banner_on = b
        if want and not want - seen and not c and f - starts[-1] > 600: break
        if starts and len(starts) <= a.shots:
            d = f - starts[-1]
            if d in (60, 300): h.screenshot(os.path.join(a.out, f'combat{len(starts)}_{d}.png'))
            if d == 120:
                p = os.path.join(a.out, f'combat{len(starts)}_120.state')
                h.save_state(p)
                n, tex, pr = check_vdp1(vdp1_commands(p))
                print(f'  combat {len(starts)} +120: VDP1 {n} commands, {tex} textured, {len(pr)} problems', flush=True)
                rec = h.r32(STAGE_PTR)          # the stage record X014 chose (3 Dec 2026, pd-special-stage): index 0 is the fallback
                idx = (rec - STAGE_TABLE) // 16 if STAGE_TABLE <= rec < STAGE_TABLE + 16 * 11 else None
                gs = h.r32(0x0602A054)
                print(f'  combat {len(starts)} +120: stage record {rec:#010x} = index {idx} (battle {h.r16(gs + 0x18):#x}, map {h.r16(gs + 0x1A):#x}; '
                      f'the 10 Special Battles have records 1-10, 0 is the fallback)', flush=True)
                if idx in (None, 0): problems.append(f'combat {len(starts)}: stage record index {idx} (the fallback)')
                problems += pr[:5]
        if f % 50 == 0:
            import beetle
            pc = master_pc()
            if any(lo <= pc <= hi for lo, hi in crash_handlers.handler_ranges(h.read)) or \
                    not (0x06000000 <= pc < 0x06100000 or 0x02000000 <= pc < 0x02800000):
                fault = (f, pc); break
    h.screenshot(os.path.join(a.out, 'end.png'))
    for c_ in casts:
        print(f'cast at frame {c_["frame"]}: unit {c_["unit"]:#x} spell {c_["spell"]}: banner message(s) '
              f'{" ".join(hex(m) for m in c_["msgs"])}, drawn "{c_["banner"]}"')
    print(f'{combats} combat scenes' + (f', FAULT at frame {fault[0]} pc {fault[1]:08X}' if fault else f', ran {f + 1} frames, no fault')
          + (f', VDP1 problems: {problems}' if problems else '')
          + (f'; spells seen {sorted(seen)}, not seen {sorted(want - seen)}' if want else ''))
    h.close()
    sys.exit(1 if fault else 0)


if __name__ == '__main__':
    main()
