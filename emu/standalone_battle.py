"""One AI-led battle of a Definitive Standalone image (S1 or S2), from power-on (no cartridge unless the image needs it).

    python -I emu/standalone_battle.py IMAGE.cue S1|S2 OUT_DIR [--cap 40000] [--frames N] [--cart none|4mb]

1. banks_s1test.py boot: the image's own power-on through the title, Gabriel's room, the file menu's Begin and the name
   entry to the scenario's first scene (S1: 30,000 frames, S2: 17,500; --frames overrides), with a state at every scene
   change (OUT_DIR/boot/boot.txt, boot_end.state);
2. battle_cont.py: from that state, the battle the game is in, the force AI-led and the picture followed, to the battle's
   end (S2: battle 201, X1BTL201, where its new game starts), at most --cap frames. S1's new game starts in a field
   (X1OP103, scene 40) and its first battle needs walking: banks_s1test.py base finds the frame where that field takes a
   scene request (OUT_DIR/boot/base.state) and battle_cont.py --request plays the row of battle 1 (the image's scene table
   in that state: the row whose battle number is 1) requested from there - a SYNTHETIC entry, labelled so (17 Nov 2026).
--cart: the emulated cartridge; default what the image's build record says (needs_cart: none when false, as boot_check.py;
an image of an older record, or one whose GFS table is on the cartridge, gets the 4 MB one).
Writes OUT_DIR/result.txt: PASS or FAIL and one line why (boot line, the battle's line). Exit status 0 on PASS. All the
files stay in OUT_DIR (BANKS_TEST_OUT: banks_s1test's folder). The saves are the emulator's own (a battle of a new game,
so the state is the game's own, not planted). (16-17 Nov 2026: the recent agents' Work/tmp/s2b62/runs.sh and
s2follow/defruns.sh; tools/nightly.py runs it.)"""
import os, sys, re, json, argparse, subprocess

HERE = os.path.dirname(os.path.abspath(__file__))
FRAMES = {'S1': 30000, 'S2': 17500}
FIELD_START = {'S1'}                       # scenarios whose new game starts in a field: the first battle is requested
SCENE_TABLE = 0x06030260                   # the scene table X002 reads (banks_s1test.TABLE; 16 bytes a row, +4 the battle number)


def first_battle_row(state):
    """the row of battle 1 in the scene table the state's game reads"""
    sys.path.insert(0, HERE)
    import state_patch as SP
    blob = SP.load_blob(state)
    t = int.from_bytes(SP.read(blob, SCENE_TABLE, 4), 'big')
    for r in range(256):
        if int.from_bytes(SP.read(blob, t + 16 * r + 4, 2), 'big') == 1: return r
    return None


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('cue'); ap.add_argument('scenario', choices=sorted(FRAMES)); ap.add_argument('out')
    ap.add_argument('--cap', type=int, default=40000); ap.add_argument('--frames', type=int)
    ap.add_argument('--cart', choices=('none', '4mb'))
    ap.add_argument('--force-after', type=int, help='(24 Nov 2026) battle_cont.py --force-after: a forced win (SYNTHETIC, in the line) '
                    'if the battle is still going at this frame')
    a = ap.parse_args()
    try: rec = json.load(open(os.path.splitext(a.cue)[0] + '.sf3sync.json', encoding='utf-8'))
    except (OSError, ValueError): rec = {}
    cart = a.cart or ('none' if rec.get('needs_cart') is False else '4mb')
    out = os.path.abspath(a.out); os.makedirs(out, exist_ok=True)
    env = dict(os.environ, BANKS_TEST_OUT=out)
    boot = subprocess.run([sys.executable, '-I', os.path.join(HERE, 'banks_s1test.py'), 'boot', a.cue, '--tag', 'boot', '--cart', cart,
                           '--frames', str(a.frames or FRAMES[a.scenario])], env=env, capture_output=True, text=True, errors='replace')
    open(os.path.join(out, 'boot.out'), 'w', encoding='utf-8').write(boot.stdout + boot.stderr)
    last = (boot.stdout.strip().splitlines() or [''])[-1]
    state = os.path.join(out, 'boot', 'boot_end.state')
    res = None
    if boot.returncode or not os.path.isfile(state) or 'STOPPED' in boot.stdout:
        why = 'boot ' + ('stopped (the same picture for 3,000 frames)' if 'STOPPED' in boot.stdout else f'failed (exit {boot.returncode})') + f': {last[:200]}'
        res = ('FAIL', why)
    else:
        req = []
        if a.scenario in FIELD_START:      # the field's base, then the battle row requested there (synthetic)
            bs = subprocess.run([sys.executable, '-I', os.path.join(HERE, 'banks_s1test.py'), 'base', '--tag', 'boot'], env=env,
                                capture_output=True, text=True, errors='replace')
            open(os.path.join(out, 'base.out'), 'w', encoding='utf-8').write(bs.stdout + bs.stderr)
            base = os.path.join(out, 'boot', 'base.state')
            row = first_battle_row(base) if bs.returncode == 0 and os.path.isfile(base) else None
            if row is None:
                res = ('FAIL', 'no field state taking a scene request, or no battle 1 row in its scene table: '
                       + ((bs.stdout + bs.stderr).strip().splitlines() or [''])[-1][:160] + f' | boot: {last[:120]}')
            else:
                state, req = base, ['--request', str(row)]
    if res is None:
        b = subprocess.run([sys.executable, '-I', os.path.join(HERE, 'battle_cont.py'), a.cue, state, os.path.join(out, 'battle'),
                            '--cap', str(a.cap), '--cart', cart] + req
                           + (['--force-after', str(a.force_after)] if a.force_after is not None else []), capture_output=True, text=True, errors='replace')
        open(os.path.join(out, 'battle.out'), 'w', encoding='utf-8').write(b.stdout + b.stderr)
        line = (b.stdout.strip().splitlines() or [b.stderr.strip()[-200:]])[-1]
        line = re.sub(r'^\S+ in scene', 'in scene', line)
        if req: line = f'SYNTHETIC entry (battle 1, row {req[1]}, requested from the field): ' + line.split('; SYNTHETIC entry')[0]
        res = ('PASS' if b.returncode == 0 else 'FAIL', line[:300] + f' | boot: {last[:120]}')
    open(os.path.join(out, 'result.txt'), 'w', encoding='utf-8', newline='\n').write(f'{res[0]} {res[1]}\n')
    res = (res[0], res[1] + f' | cart {cart}')
    print(res[0], res[1])
    sys.exit(0 if res[0] == 'PASS' else 1)


if __name__ == '__main__':
    main()
