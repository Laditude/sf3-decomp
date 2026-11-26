"""An S3 image's own start state for the all-switches battle sweep (emu/alldrive.py --request; 18 Nov 2026, tools/nightly.py
all_build_on / all_build_off): a field of the image's own new game where the game takes a scene request, so the sweep's
battles run on the image's resident code (1ST, X001-X006 ...) instead of the original disc's debug-menu state
(Work/runs/x018/dbg_0.state), where switches living only in that code (FIX_CD_STALL, X006's part of
MAGIC_RANGE_DISPLAY, the X002 / X003 / X005 fixes) were never exercised. Writing the image's resident code into that
state broke its debug scene select (alldrive.patch_start); booting the image itself needs no such patch.

    python -I emu/own_start.py IMAGE.cue OUT_DIR [--frames 34000] [--cart 4mb|none]

1. emu/story_run.py IMAGE s3 OUT_DIR/run --vanilla --states: power-on, the title, Gabriel's room, Begin, the name entry,
   S3's opening (X1HNSNOP 43.4), battle 301 AI-led (a forced win after 6,000 frames), the field after it (43.5); a
   state at every scene change.
2. emu/banks_s1test.py base from the last state saved in a field after the first battle: the first frame (tried every
   40, confirm tapped, the field menu cancelled) where a probe request is taken within 3 frames.
-> OUT_DIR/start.state (and start.json: the state it came from, the frame). The force is the new game's after battle 301
(not dbg_0's), and the entry is a request from the field (SYNTHETIC, as standalone_battle.py's S1 entry), not the debug
scene select. Exit status 0 when start.state was written.

The all-in-one (26 Nov 2026): story_run.py chooses the scenario in its Campaign select (--campsel auto, the image's build
record); before that its confirm tap took Scenario 1, so this never reached battle 301 there (space-1). --scenario s1|s2
(26 Nov 2026): the same for S1 or S2 (story_run --standalone: a Standalone image, or the all-in-one's bank after the list),
the field after that scenario's first battle in its bank (a request then names a row of the bank's table); when the run
reaches no battle within --frames (S1's new game walks Saraband's rooms for over 45,000 frames), its last field."""
import os, re, sys, json, glob, argparse, subprocess
HERE = os.path.dirname(os.path.abspath(__file__))


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('cue'); ap.add_argument('out')
    ap.add_argument('--frames', type=int, default=34000); ap.add_argument('--cart', default='4mb', choices=('4mb', 'none'))
    ap.add_argument('--scenario', default='s3', choices=('s1', 's2', 's3'))
    a = ap.parse_args()
    out = os.path.abspath(a.out); os.makedirs(out, exist_ok=True)
    run = os.path.join(out, 'run')
    r = subprocess.run([sys.executable, '-I', os.path.join(HERE, 'story_run.py'), os.path.splitext(os.path.abspath(a.cue))[0], a.scenario, run,
                        '--frames', str(a.frames), '--vanilla' if a.scenario == 's3' else '--standalone', '--states', '--cart', a.cart,
                        '--msg-shots', '0'],
                       capture_output=True, text=True, errors='replace')
    open(os.path.join(out, 'story.out'), 'w', encoding='utf-8').write(r.stdout + r.stderr)
    # the states after the first battle's scene, not in a battle: <step>_<scene>_<entry>.state, the steps' battle ids
    # in story_<scenario>.md
    md = os.path.join(run, f'story_{a.scenario}.md')
    if r.returncode or not os.path.isfile(md): sys.exit('story run failed: ' + ((r.stdout + r.stderr).strip().splitlines() or [''])[-1][:200])
    steps = re.findall(r'^\| (\d+) \| (\d+) \| (\d+) \| (\d+) \| [^|]* \| ([^|]*) \|', open(md, encoding='utf-8').read(), re.M)
    first_b = next((int(n) for n, fr, sc, en, b in steps if b.strip()), None)
    if first_b is None and a.scenario != 's3':      # (26 Nov 2026) S1's new game starts in Saraband's field, whose rooms
        first_b = 0                                 # the run walks through for over 45,000 frames: its last field then
        print('no battle within the frames: the new game\'s last field state')
    if first_b is None: sys.exit('no battle in the story run\'s first frames: ' + ', '.join(f'{sc}.{en}' for n, fr, sc, en, b in steps))
    fields = [(int(n), int(sc), int(en)) for n, fr, sc, en, b in steps if int(n) > first_b and not b.strip()]
    if not fields: sys.exit(f'no field after the first battle (step {first_b}) within {a.frames} frames')
    n, sc, en = fields[-1]
    st = os.path.join(run, 'states', f'{n:03d}_{sc}_{en}.state')
    if not os.path.isfile(st): sys.exit('no state ' + st)
    tag = 'base'
    os.makedirs(os.path.join(out, tag), exist_ok=True)
    json.dump(dict(image=os.path.abspath(a.cue), cart=a.cart), open(os.path.join(out, tag, 'meta.json'), 'w'))
    b = subprocess.run([sys.executable, '-I', os.path.join(HERE, 'banks_s1test.py'), 'base', '--tag', tag, '--start', st],
                       env=dict(os.environ, BANKS_TEST_OUT=out), capture_output=True, text=True, errors='replace')
    open(os.path.join(out, 'base.out'), 'w', encoding='utf-8').write(b.stdout + b.stderr)
    base = os.path.join(out, tag, 'base.state')
    last = ((b.stdout + b.stderr).strip().splitlines() or [''])[-1]
    if b.returncode or not os.path.isfile(base): sys.exit(f'no frame taking a scene request after {os.path.basename(st)}: {last[:200]}')
    dst = os.path.join(out, 'start.state')
    open(dst, 'wb').write(open(base, 'rb').read())
    json.dump(dict(image=os.path.abspath(a.cue), from_state=st, scene=sc, entry=en, base=last), open(os.path.join(out, 'start.json'), 'w'), indent=1)
    print(f'start state {dst}: scene {sc} entry {en} ({os.path.basename(st)}), {last}')


if __name__ == '__main__':
    main()
