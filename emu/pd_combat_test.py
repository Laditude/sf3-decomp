"""The PD Standalone's combat scenes in a Special Battle (docs/PD_STANDALONE.md 9.7, 22 Nov 2026): a battle state of the
Standalone image played AI against AI (the party's units get the AI flag, +0x96), counting combat scenes (X014's model-load
state machine 0x0609A524 leaving 0), catching faults (the image's own exception handlers, emu/crash_handlers.py, or the
master CPU outside work RAM) and checking each combat scene's VDP1 command list in a saved state (not the screenshot alone:
commands drawn, their textures' sources inside VRAM, no command with a zero size).

    python -I emu/pd_combat_test.py IMAGE.cue STATE OUT_DIR [--frames 9000] [--shots 3] [--combats 3]
                                    [--cart none|4mb] [--saves DIR]

STATE: a Special Battle state of the Standalone (Mode Select -> the hub -> the member selection -> the battle's map), made
from power-on by Work/pdstand/proof_2026-11-22/ (README). Every 30 frames the party's deployed units (side 0, records
0x06033BE0 + 0xB0 * i) get +0x96 = 1, the confirm button is tapped every 20 frames for the dialogue. Per combat scene:
screenshots at +60 and +300 frames, a state at +120 (VDP1 checked), and after the last one --combats stop; the run goes on
until --frames so that the return to the battle (the scene's X014 state back to 0, the master CPU running) is seen.
Prints one line per combat scene and a verdict; exit status 1 on a fault."""
import os, sys, struct, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from libretro_host import Host, PAD
import crash_handlers

X014_BASE, X014_STATE = 0x06088000, 0x0609A524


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
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    saves = a.saves or os.path.join(a.out, 'saves'); os.makedirs(saves, exist_ok=True)
    h = Host(saves=saves, options={'beetle_saturn_cart': {'none': 'None', '4mb': 'Extended RAM (4MB)'}[a.cart]})
    h.load_game(a.cue); h.load_state(a.state); h.run(2)
    head = h.read(X014_BASE, 16)

    def master_pc():
        h.save_state(os.path.join(a.out, '_pc.state'))
        import beetle
        c, _ = beetle.load(os.path.join(a.out, '_pc.state'))
        return c.pc

    combats, in_c, fault, starts, problems = 0, False, None, [], []
    for f in range(a.frames):
        h.buttons = {PAD['A']} if f % 20 in range(10, 14) else set()
        h.run(1)
        if f % 30 == 0 and combats < a.combats + 1:
            for i in range(60):
                r = 0x06033BE0 + 0xB0 * i
                if h.read(r, 1)[0] and h.read(r + 0x99, 1)[0] and h.read(r + 0x97, 1)[0] == 0:
                    h.write(r + 0x96, b'\x01')
        if f % 10 == 0:
            st = h.r32(X014_STATE) if h.read(X014_BASE, 16) == head else None
            c = st is not None and st != 0 and st < 0x01000000 and not st & 0xFFFF
            if c and not in_c:
                combats += 1; starts.append(f)
                print(f'frame {f}: combat scene {combats} starts', flush=True)
            in_c = c
            if starts and len(starts) <= a.shots:
                d = f - starts[-1]
                if d in (60, 300): h.screenshot(os.path.join(a.out, f'combat{len(starts)}_{d}.png'))
                if d == 120:
                    p = os.path.join(a.out, f'combat{len(starts)}_120.state')
                    h.save_state(p)
                    n, tex, pr = check_vdp1(vdp1_commands(p))
                    print(f'  combat {len(starts)} +120: VDP1 {n} commands, {tex} textured, {len(pr)} problems', flush=True)
                    problems += pr[:5]
        if f % 50 == 0:
            import beetle
            pc = master_pc()
            if any(lo <= pc <= hi for lo, hi in crash_handlers.handler_ranges(h.read)) or \
                    not (0x06000000 <= pc < 0x06100000 or 0x02000000 <= pc < 0x02800000):
                fault = (f, pc); break
    h.screenshot(os.path.join(a.out, 'end.png'))
    print(f'{combats} combat scenes' + (f', FAULT at frame {fault[0]} pc {fault[1]:08X}' if fault else f', ran {f + 1} frames, no fault')
          + (f', VDP1 problems: {problems}' if problems else ''))
    h.close()
    sys.exit(1 if fault else 0)


if __name__ == '__main__':
    main()
