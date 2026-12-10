"""The unified save's sh2emu checks (emu/save_unified_test.py) with every build set they need, in one run (2 Dec 2026; the first
queue run of 2 Dec failed on the missing sets: X033 absent from the switch-on set, no banks_map.h for the scenario-banks X039, the
widen step's relinked X002, the Storage Extension's builds, the BANK_ALL X032).

    python -I emu/save_unified_all.py OUT --s1-image "...Standalone (Scenario 1).cue" --layer MAP.h --layer-all ALL/MAP.h [--steps ...]

Builds under OUT (python -I tools/decomp/build_modules.py, unpacked, the overflow files the test reads):
  on      --opt SAVE_UNIFIED                          X002 X032 X039 X033    (the switch-on set; X033 for the `global` step)
  off     (no switch)                                  X002 X032 X039
  banks   --opt SAVE_UNIFIED,SCENARIO_BANKS            X039                   (banks_map.h = --layer: the layer's stubs; `widen`, `bankplace`)
  all     -DBANK_ALL=1 (HYBRID_EXTRA_CFLAGS), SAVE_UNIFIED   X032            (banks_map.h = --layer-all; `continue`)
  storage w_h0 (SAVE_UNIFIED), w_hall (every SAVE_KEEP_<GROUP>), w_hk_<GROUP> (one each)      X002 X032 X039      (`storage`)
  x002_s1 the S1 Standalone image's own X002.BIN (relinked: --widen-x002; read from the image's Track 1)
The `cont` step is not run: X039 with SPLIT_BATTLE builds only through the relink (the split battles' pins, x039_map.json), i.e. in a
Synchronology build, which the Definitive does not have. banks_map.h is copied into decomp/include for the builds that name the layer
and removed again (it is not a repository file). Exit 0 when every build and every step passes."""
import os, sys, shutil, subprocess, argparse
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path.insert(0, os.path.join(ROOT, 'tools')); sys.path.insert(0, os.path.join(ROOT, 'tools', 'text')); sys.path.insert(0, os.path.join(ROOT, 'tools', 'disc'))
GROUPS = ['NAMES', 'SPECIALS', 'TURNS_REGEN', 'RESISTANCES', 'ELEMENT', 'WEAPON_TYPES', 'ACCESSORY_TYPES', 'CLASS_REST']
INC = os.path.join(ROOT, 'decomp', 'include', 'banks_map.h')
STEPS = ['save', 'load', 'list', 'write', 'sum', 'slot', 'names', 'global', 'places', 'widen', 'carry', 'storage', 'continue', 'bankplace']


def build(out, opt, mods, extra_env=None):
    cmd = [sys.executable, '-I', os.path.join(ROOT, 'tools', 'decomp', 'build_modules.py'), '--out', out] + (['--opt', opt] if opt else []) + mods
    r = subprocess.run(cmd, env=dict(os.environ, **(extra_env or {})), capture_output=True, text=True)
    tail = '\n'.join((r.stdout + r.stderr).strip().splitlines()[-4:])
    print(f'build {os.path.basename(out)} ({opt or "no switch"}; {" ".join(mods)}): {"ok" if not r.returncode else "FAILED"}\n{tail}', flush=True)
    return r.returncode == 0


def s1_x002(cue, dst):
    import x5lib
    from iso import Iso
    iso = Iso(x5lib.track1(cue))
    es = [e for e in iso.walk() if e['name'].split('/')[-1] == 'X002.BIN']
    es.sort(key=lambda e: e['name'].count('/'))
    if not es: return False
    open(dst, 'wb').write(iso.read(es[0]['lba'], es[0]['size']))
    print(f'x002_s1: {es[0]["name"]} ({es[0]["size"]} bytes) of {os.path.basename(cue)}', flush=True)
    return True


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('out')
    ap.add_argument('--s1-image', required=True)
    ap.add_argument('--layer', required=True, help='banks_map.h of the all-in-one image\'s layer (build_work/.../banks/layer/banks_map.h)')
    ap.add_argument('--layer-all', required=True, help='the same, the ALL layer\'s (banks/layer/ALL/banks_map.h)')
    ap.add_argument('--steps', nargs='*', default=STEPS)
    a = ap.parse_args()
    out = os.path.abspath(a.out)
    os.makedirs(out, exist_ok=True)
    P = lambda n: os.path.join(out, n)
    ok = build(P('on'), 'SAVE_UNIFIED', ['X002', 'X032', 'X039', 'X033'])
    ok &= build(P('off'), None, ['X002', 'X032', 'X039'])
    try:
        shutil.copy2(a.layer, INC)
        ok &= build(P('banks'), 'SAVE_UNIFIED,SCENARIO_BANKS', ['X039'])
        shutil.copy2(a.layer_all, INC)
        ok &= build(P('all'), 'SAVE_UNIFIED', ['X032'], {'HYBRID_EXTRA_CFLAGS': '-DBANK_ALL=1'})
    finally:
        if os.path.exists(INC): os.remove(INC)
    if 'storage' in a.steps:
        ok &= build(P('storage/w_h0'), 'SAVE_UNIFIED', ['X002', 'X032', 'X039'])
        ok &= build(P('storage/w_hall'), 'SAVE_UNIFIED,' + ','.join('SAVE_KEEP_' + g for g in GROUPS), ['X002', 'X032', 'X039'])
        for g in GROUPS: ok &= build(P('storage/w_hk_' + g), 'SAVE_UNIFIED,SAVE_KEEP_' + g, ['X002', 'X032', 'X039'])
    x2 = P('x002_s1.BIN')
    if 'widen' in a.steps: ok &= s1_x002(a.s1_image, x2)
    if not ok:
        print('a build failed: the steps are not run'); return 1
    cmd = [sys.executable, '-I', os.path.join(HERE, 'save_unified_test.py'), P('on'), P('off'), '--widen-on', P('banks'), '--widen-x002', x2,
           '--storage', P('storage'), '--all', P('all'), '--banks', P('banks'), '--layer', a.layer] + a.steps
    print('run:', ' '.join(cmd), flush=True)
    return subprocess.call(cmd)


if __name__ == '__main__':
    sys.exit(main())
