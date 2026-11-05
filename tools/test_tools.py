"""Known answers for the scene test tools: each case is a fault class or an artifact found in real work, with the
answer the tools must keep giving. Run it after changing scene_lint, the converter (scene_pipe/ghidra2c), funcdiff
or scene_test (5 Nov 2026: those changed several times in a day, each checked by hand).

    python -I tools/test_tools.py [-k SUBSTRING] [--fast]

--fast leaves out the emulator cases. Exit status 1 if any case fails.
"""
import os, sys, re, time, argparse, subprocess, traceback
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
for p in (os.path.join(ROOT, 'tools', 'decomp'), os.path.join(ROOT, 'tools', 'sh2'), os.path.join(ROOT, 'emu')):
    if p not in sys.path: sys.path.insert(0, p)
from paths import WORK, FAST_PY
import scenes
SCENES = scenes.Scenes                         # before scene_pipe wraps it (one analysis per process, one disc)
CASES = []


def case(name, slow=False):
    def deco(f):
        CASES.append((name, slow, f)); return f
    return deco


_lint = {}
def lint_for(disc):
    """a scene_lint.Lint over the disc (scene_pipe's Flow), one per disc"""
    if disc not in _lint:
        import scene_pipe as sp, scene_lint
        scenes.set_disc(disc); sp.set_disc(disc)
        _lint[disc] = scene_lint.Lint(SCENES(disc), sp.flow)
    return _lint[disc]


def kinds(found): return {k for k, _ in found}


@case('lint: data read as code (S1 X1BOCHIM 0x0605FDC0, a table of small numbers)')
def _():
    assert 'data' in kinds(lint_for('S1').check('X1BOCHIM.BIN', 0x0605FDC0))


@case('lint: the tail of a table nothing points at (S1 X1BOCHIM 0x0605FDD2)')
def _():
    assert 'data' in kinds(lint_for('S1').check('X1BOCHIM.BIN', 0x0605FDD2))


@case('lint: a real function is not data (S1 X1ASPI_C 0x0605E964, the item-id loop)')
def _():
    assert not kinds(lint_for('S1').check('X1ASPI_C.BIN', 0x0605E964))


@case('lint: code entered past its start (PD X1ILLUST 0x0605E084, called at +8)')
def _():
    assert 'entries' in kinds(lint_for('PD').check('X1ILLUST.BIN', 0x0605E084))


@case('lint: a start inside another function (S3 X1BTL309 0x06060606)')
def _():
    assert 'inner' in kinds(lint_for('S3').check('X1BTL309.BIN', 0x06060606))


@case('lint: a halfword global compared unsigned where the code sign-extends (S3 X1BUBBLE 0x0605F32C)')
def _():
    text = 'ORIG(0x0605F32C) void f(void)\n{\n  if (iVar6 < (*(volatile u16 *)0x06063B0C)) { }\n}\n'
    assert 'sign' in kinds(lint_for('S3').check('X1BUBBLE.BIN', 0x0605F32C, text))
    fixed, n = lint_for('S3').fix('X1BUBBLE.BIN', 0x0605F32C, text)
    assert n == 1 and '(*(volatile s16 *)0x06063B0C)' in fixed


@case('converter: an argument the code cuts with extu.b is cast (S1 X1ASPI_C 0x0605E964, both item_data calls)')
def _():
    import scene_pipe as sp
    sp.set_disc('S1')
    o = sp.Original('X1ASPI_C.BIN')
    g, kind, p = o.draft(0x0605E964)
    t = o.prepare(0x0605E964, g, open(p, encoding='utf-8').read())
    calls = [l for l in t.split('\n') if 'x002_item_data(' in l]
    assert len(calls) == 2 and all('(u8)(' in l for l in calls), calls


@case('scene_test: a directive is parsed the same with and without quotes; other options refused')
def _():
    import scene_test as st
    t1 = 'ORIG(0x0605E9EC) void f(void)\n{\n  /* funcdiff: --load 002A0000=WORK/a/b.bin --args 0x2A0000,0,0,0 */\n}\n'
    t2 = t1.replace('--load 002A0000=WORK/a/b.bin', '--load "002A0000=WORK/a/b.bin"')
    d1, d2 = st.directives(t1), st.directives(t2)
    assert d1 == d2 and d1['0x0605E9EC'][1].endswith('/a/b.bin') and ' ' in d1['0x0605E9EC'][1], d1
    try:
        st.directives(t1.replace('--args', '--only'))
    except ValueError:
        pass
    else:
        raise AssertionError('--only accepted in a directive')


@case('scene_test: a lib_scn copy is known by its block (the #line source line)')
def _():
    import scene_test as st
    t = ('#line 10 "x/lib_scnpipe_s1.c"\nORIG(0x0605E100) void a(void)\n{\n}\n'
         '#line 40 "x/x1foo.c"\nORIG(0x0605E200) void b(void)\n{\n}\n')
    assert st.lib_copies(t) == {'0x0605E100': ('lib_scnpipe_s1.c', 10)}, st.lib_copies(t)


@case('funcdiff: a call through an export slot equals a direct call of its code (S1 X1ASCASL 0x06060094)', slow=True)
def _():
    W = os.path.join(WORK, 'decomp_build', 'S1')
    r = subprocess.run([FAST_PY, '-I', os.path.join(ROOT, 'emu', 'funcdiff.py'), os.path.join(W, 'scenes', 'states', 'sc124_end.state'),
                        os.path.join(W, 'originals', 'X1ASCASL.BIN'), os.path.join(W, 'scenes', 'X1ASCASL.BIN'), '0605E000',
                        '--c', os.path.join(W, 'scenes', 'src', 'X1ASCASL.c'), '--only', '06060094', '--quick', '--steps', '500000'],
                       capture_output=True, text=True)
    last = (r.stdout.strip().splitlines() or ['?'])[-1]
    assert re.match(r'1 functions?, 0 differ', last), r.stdout[-600:] + r.stderr[-300:]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('-k'); ap.add_argument('--fast', action='store_true')
    a = ap.parse_args()
    bad = 0
    for name, slow, f in CASES:
        if a.k and a.k.lower() not in name.lower(): continue
        if slow and a.fast: continue
        t = time.time()
        try:
            f(); res = 'ok'
        except Exception as e:
            bad += 1; res = 'FAILED: ' + (str(e) or traceback.format_exc(limit=1).strip().splitlines()[-1])[:300]
        print(f'{res[:6]:6s} {time.time() - t:5.1f} s  {name}' + ('' if res == 'ok' else '\n         ' + res), flush=True)
    print(f'{len(CASES)} cases, {bad} failed')
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
