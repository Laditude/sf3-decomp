"""One AI-led battle of a Definitive Standalone image (S1 or S2), from power-on (no cartridge unless the image needs it).

    python -I emu/standalone_battle.py IMAGE.cue S1|S2 OUT_DIR [--cap 40000] [--frames N] [--cart none|4mb]

1. banks_s1test.py boot: the image's own power-on through the title, Gabriel's room, the file menu's Begin and the name
   entry to the scenario's first scene (S1: 30,000 frames, S2: 17,500; --frames overrides), with a state at every scene
   change (OUT_DIR/boot/boot.txt, boot_end.state);
2. battle_cont.py: from that state, the battle the game is in, the force AI-led and the picture followed, to the battle's
   end (S1: its first battle; S2: battle 201, X1BTL201), at most --cap frames.
--cart: the emulated cartridge; default what the image's build record says (needs_cart: none when false, as boot_check.py;
an image of an older record, or one whose GFS table is on the cartridge, gets the 4 MB one).
Writes OUT_DIR/result.txt: PASS or FAIL and one line why (boot line, the battle's line). Exit status 0 on PASS. All the
files stay in OUT_DIR (BANKS_TEST_OUT: banks_s1test's folder). The saves are the emulator's own (a battle of a new game,
so the state is the game's own, not planted). (16-17 Nov 2026: the recent agents' Work/tmp/s2b62/runs.sh and
s2follow/defruns.sh; tools/nightly.py runs it.)"""
import os, sys, re, json, argparse, subprocess

HERE = os.path.dirname(os.path.abspath(__file__))
FRAMES = {'S1': 30000, 'S2': 17500}


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('cue'); ap.add_argument('scenario', choices=sorted(FRAMES)); ap.add_argument('out')
    ap.add_argument('--cap', type=int, default=40000); ap.add_argument('--frames', type=int)
    ap.add_argument('--cart', choices=('none', '4mb'))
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
        b = subprocess.run([sys.executable, '-I', os.path.join(HERE, 'battle_cont.py'), a.cue, state, os.path.join(out, 'battle'),
                            '--cap', str(a.cap), '--cart', cart], capture_output=True, text=True, errors='replace')
        open(os.path.join(out, 'battle.out'), 'w', encoding='utf-8').write(b.stdout + b.stderr)
        line = (b.stdout.strip().splitlines() or [b.stderr.strip()[-200:]])[-1]
        res = ('PASS' if b.returncode == 0 else 'FAIL', re.sub(r'^\S+ in scene', 'in scene', line)[:300] + f' | boot: {last[:120]}')
    open(os.path.join(out, 'result.txt'), 'w', encoding='utf-8', newline='\n').write(f'{res[0]} {res[1]}\n')
    res = (res[0], res[1] + f' | cart {cart}')
    print(res[0], res[1])
    sys.exit(0 if res[0] == 'PASS' else 1)


if __name__ == '__main__':
    main()
