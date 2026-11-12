"""Lockstep of combat with the C effect blocks (tools/decomp/effects.py): the original S3 disc against a copy of it whose
EFFECT.BIN is the rebuilt one (effects.py image: every built block, the others original), the game loading each
effect block from its own disc as it plays (emu/lockstep.py --hybrid-cue: nothing installed).

    python -I emu/effect_lockstep.py STATE... [--frames 6000] [--blocks E06,E28,...] [--out DIR] [--no-scan]
                                     [--keep-image]

Per state: emu/lockstep.py --hybrid-cue IMAGE --auto --freeze-rng, with the sound commands (1ST 0x060128E8, r4) and
each effect start (stub 0, 0x06048D00, r4: the effect code) watched, and the matrix and drawing calls made from the
effect area (0x06048D00-0x06050D00: SGL's rotations, translate, scale, the VDP1 command 0x06005544) compared as
--scene-calls: what the blocks draw where. The logic verdict is lockstep's. Then (unless --no-scan) the original is
played again the same way (lockstep.play: the same input, frames and seed freeze) listing the EFFECT.BIN blocks it
loads (1ST's load of directory 0xBF, slot = offset / 0x8000) and the effects' starts and ends, so the log says which
blocks the run exercised. Logs: Work/decomp_build/S3/effect/lockstep/<state>.txt (lockstep's output, then the effect
list); the image: Work/decomp_build/S3/effect/image/S3EFF.bin/.cue (the player's disc copied once, EFFECT.BIN
patched in place, tools/disc/quick_patch.py).
"""
import os, sys, shutil, struct, argparse, subprocess
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(HERE, '..', 'tools', 'decomp'))
sys.path.insert(0, os.path.join(HERE, '..', 'tools', 'disc'))
from paths import WORK, DISC
import effects

SCENE_CALLS = ('06048D00-06050D00:06009A64=1,06009ADC=1,06009B54=1,060055BC=3,060156F0=3,06009A6E=2,06009AE6=2,'
               '06005544=2')
X014 = os.path.join(WORK, 'S3', 'X014.BIN')


def make_image(blocks):
    """the test image with the rebuilt EFFECT.BIN; its cue path"""
    import quick_patch
    d = os.path.join(effects.OUT, 'image')
    os.makedirs(d, exist_ok=True)
    binp, cue = os.path.join(d, 'S3EFF.bin'), os.path.join(d, 'S3EFF.cue')
    if not os.path.exists(binp): shutil.copyfile(DISC, binp)
    src = open(DISC[:-4] + '.cue').read()
    open(cue, 'w', newline='\n').write(src.replace(os.path.basename(DISC), 'S3EFF.bin'))
    eff = effects.image(os.path.join(effects.OUT, 'EFFECT.BIN'), blocks)
    if not quick_patch.quick_patch(cue, {'EFFECT.BIN': open(eff, 'rb').read()}):
        sys.exit('EFFECT.BIN could not be patched into the image')
    return cue


def slot_of(code):
    x = open(X014, 'rb').read()
    if code & 0x8000:
        return struct.unpack_from('>h', x, 0x0609B164 - 0x06088000 + 2 * ((code & 0xFF) % 37))[0]
    return struct.unpack_from('>h', x, 0x0609B0D0 - 0x06088000 + 2 * ((code & 0xFF) % 74))[0]


def scan(cue, state, frames):
    """the effect blocks the original's run loads and starts: [(frame, what, slot)] (lockstep.play with the same
    options): 1ST's loads of EFFECT.BIN (directory 0xBF; the slot is the byte offset / 0x8000) and stub 0's and stub
    2's calls (the effect code in r4). 12 Nov 2026: the slot X014's tables give for stub 0's code (slot_of) is not
    always the block loaded (code 0xB969 started block 32 in the user's state 4), so the load names the block"""
    import lockstep
    from libretro_host import Host, POKE_CORE
    from sf3trace import blob_of
    h = Host(core=POKE_CORE, options={'beetle_saturn_cart': 'Extended RAM (4MB)'})
    h.load_game(cue)
    orig = open(os.path.join(effects.ORIGINALS, 'E00.BIN'), 'rb').read()
    got = []
    lockstep.play(h, blob_of(state), orig, orig, effects.BASE, frames, True, None, True, None, None, None,
                  {0x060124DC: 4, 0x06048D00: 1, 0x06048D18: 1}, got)
    h.close()
    out, slot = [], None
    for g in got:
        if g[1] == 0x060124DC and g[2] == 0xBF:
            slot = g[4] // 0x8000
            out.append((g[0], 'load', slot))
        elif g[1] == 0x06048D00:
            out.append((g[0], 'start %04X' % (g[2] & 0xFFFF), slot))
        elif g[1] == 0x06048D18:
            out.append((g[0], 'end', slot))
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('states', nargs='+'); ap.add_argument('--frames', type=int, default=6000)
    ap.add_argument('--blocks', help='the built blocks to take (default every one built)')
    ap.add_argument('--out'); ap.add_argument('--no-scan', action='store_true')
    ap.add_argument('--keep-image', action='store_true', help='the image as it is (several runs side by side)')
    a = ap.parse_args()
    blocks = [effects.bname(x) for x in a.blocks.split(',')] if a.blocks else None
    cue = (os.path.join(effects.OUT, 'image', 'S3EFF.cue') if a.keep_image and os.path.exists(
        os.path.join(effects.OUT, 'image', 'S3EFF.cue')) else make_image(blocks))
    out = a.out or os.path.join(effects.OUT, 'lockstep')
    os.makedirs(out, exist_ok=True)
    orig_cue = DISC[:-4] + '.cue'
    e0 = os.path.join(effects.ORIGINALS, 'E00.BIN')
    bad = 0
    for st in a.states:
        name = os.path.basename(st).replace(' ', '_')
        log = os.path.join(out, name + '.txt')
        cmd = [sys.executable, '-I', os.path.join(HERE, 'lockstep.py'), orig_cue, e0, e0, '%08X' % effects.BASE, st,
               '--hybrid-cue', cue, '--auto', '--freeze-rng', '--frames', str(a.frames),
               '--calls', '060128E8=1,06048D00=1', '--scene-calls', SCENE_CALLS]
        r = subprocess.run(cmd, capture_output=True, text=True)
        text = r.stdout + r.stderr
        if not a.no_scan:
            effs = scan(orig_cue, st, a.frames)
            text += ('\neffect blocks the original\'s run loaded: '
                     + ' '.join(sorted({f'E{s:02d}' for _, w, s in effs if w == 'load'})) + '\n'
                     + ''.join(f'  frame {f}: {w}' + (f' (E{s:02d})' if s is not None else '') + '\n'
                               for f, w, s in effs))
        open(log, 'w', encoding='utf-8', newline='\n').write(' '.join(cmd) + '\n' + text)
        verdict = next((ln for ln in text.splitlines() if ln.startswith(os.path.basename(st) + ':')), text.strip()[-300:])
        print(f'{name}: {verdict[len(os.path.basename(st)) + 2:][:400]}', flush=True)
        if not a.no_scan:
            print('    effects: ' + ' '.join(f'{f}:{w.split()[0]}' + (f':E{s:02d}' if s is not None else '')
                                         for f, w, s in effs[:60]), flush=True)
        bad += r.returncode != 0
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
