"""Tests of tools/decomp/range_readers.py and tools/decomp/narrow_lint.py (2 Dec 2026).
python -I tools/decomp/wide_tools_test.py -> 'ok' (the last line)

range_readers: (1) the acceptance case: the places and models of X006's block window, on main as of 82d0bea6 (before branch
x006-window-ptrs), must list the 13 scene functions that branch changed; (2) the C side's spellings (7 and 8 digit hex, either case, the
0x2... mirror, a #define, base + offset, a macro body and its uses, ORIG headers not counted); (3) the binary side on a made-up
disc folder (a module's words by .setup function and ORIG, a scene's by the build report, own-span words not listed).
narrow_lint: each rule on a made-up decomp tree, the allowlist (n, stale, reason required), the converted forms not flagged."""
import os, sys, io, json, tempfile, contextlib, argparse, subprocess
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import range_readers as RR
import narrow_lint as NL

# the 13 functions of x006-window-ptrs (fa0abbd2), as (file, function): where the places/models were read at the Saturn's addresses
THIRTEEN = {
    ('decomp/s1/scenes/lib_scnpipe_s1.c', 's1_btl109_0605FF08'),
    ('decomp/s2/scenes/lib_scnpipe_s2.c', 's2_btl215_06062248'), ('decomp/s2/scenes/lib_scnpipe_s2.c', 's2_btl227_0605F388'),
    ('decomp/s2/scenes/lib_scnpipe_s2.c', 's2_btl219_060620A8'),
    ('decomp/s2/scenes/x1hnsn01.c', 'f_060606AC'), ('decomp/s2/scenes/x1tank00.c', 'f_0605F528'),
    ('decomp/s3/scenes/lib_scn02.c', 'sc_quads_draw'),
    ('decomp/s3/scenes/lib_scn06.c', 'sc_quads_draw_319'), ('decomp/s3/scenes/lib_scn06.c', 'sc_quads_draw_325'),
    ('decomp/s3/scenes/lib_scnpipe.c', 'sc_btl303_060603B0'), ('decomp/s3/scenes/lib_scnpipe.c', 'sc_boro_0606037C'),
    ('decomp/s3/scenes/lib_xdisc.c', 'sc_d_san_0605F0B4'), ('decomp/s3/scenes/lib_xdisc.c', 'sc_hnend2_06060348'),
}
PRE_BRANCH = '82d0bea6'


def rev_exists(rev):
    return subprocess.run(['git', '-C', RR.ROOT, 'cat-file', '-e', rev + '^{commit}'], capture_output=True).returncode == 0


def run_rr(argv):
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        RR.main(argv)
    return buf.getvalue()


def args(**kw):
    d = dict(stride=None, count=None, counts=None, no_tools=True, discs='S3')
    d.update(kw)
    return argparse.Namespace(**d)


def c_hits(files, rng, **kw):
    srcs = [RR.Src(p, t) for p, t in files]
    return RR.scan_c(srcs, [(RR.norm(rng[0]), RR.norm(rng[1]))], args(**kw))


def test_acceptance():
    if not rev_exists(PRE_BRANCH):
        print(f'(acceptance case skipped: {PRE_BRANCH} is not in this repository)'); return
    out = json.loads(run_rr(['0x0604AD00-0x0604B480', '--ref', PRE_BRANCH, '--no-bin', '--no-tools', '--json']))
    got = {(h['file'], h['func']) for h in out['c'] if h['kind'] in ('literal', 'symbol', 'chain', 'via macro')}
    missing = THIRTEEN - got
    assert not missing, f'the 13 functions of x006-window-ptrs not found: {sorted(missing)}'
    spellings = {h['spelling'] for h in out['c'] if h['file'] == 'decomp/s2/scenes/x1tank00.c'}
    assert {'0x604af80', '0x604ad00'} <= spellings, spellings                  # the 7-digit lower-case spelling that the module-only search missed
    assert any(h['file'] == 'decomp/s3/x006.c' for h in out['c'])             # and the window's own module


SRC = r'''
#define QUADS       0x0604AD00      /* the places */
#define MODELS      (QUADS + 0x280)
#define BODY(keep)  do { \
        s16 *rec = (s16 *)QUADS; \
    } while (0)
ORIG(0x0604AD04) void own_header(void)
{
    u32 a = 0x604ad00, b = 0x2604AD10, c = 0x0604AF00;
    u32 d = 0x06048960 + 0x24C0;
    u32 e = MODELS;
    u32 f = 0x0604AD00 - 4;                 /* 0x0604AD08 in a comment */
    for (i = 0; i < 64; i++) rec += 5;
    BODY(1);
    x = 0x06050000;
}
void other(void) { y = 0x0604AD00 | 0; }
'''


def test_c_side():
    h = c_hits([('decomp/s3/t.c', SRC)], (0x0604AD00, 0x0604B480), counts='64,80')
    by = {}
    for x in h: by.setdefault(x['kind'], []).append(x)
    lit = {x['spelling'] for x in by['literal']}
    assert {'0x604ad00', '0x2604AD10', '0x0604AF00'} <= lit, lit                  # 7 digits lower case; the mirror; plain
    assert '0x0604AD04' not in lit                                                 # an ORIG header's address is the function, not a reader
    assert any(x['kind'] == 'chain' and x['value'] == '0x0604AD00' and x['func'] == 'own_header' for x in h) is False
    assert any(x['kind'] == 'chain' and x['spelling'] == '0x06048960 + 0x24C0' and x['value'] == '0x0604AE20' for x in h), by.get('chain')  # base + offset
    assert any(x['kind'] == 'symbol' and x['spelling'] == 'MODELS' and x['func'] == 'own_header' for x in h)            # a define by value (QUADS + 0x280)
    assert any(x['kind'] == 'symbol' and x['spelling'] == 'QUADS' and x['func'] == '#define BODY' for x in h)           # a macro body
    assert any(x['kind'] == 'via macro' and x['spelling'] == 'BODY' and x['func'] == 'own_header' for x in h)           # its use
    assert any(x['kind'] == 'comment' and x['spelling'] == '0x0604AD08' for x in h)                                      # a comment names it
    assert any(x['kind'] == 'count?' and 'i < 64' in x['spelling'] for x in h)                                           # the count near a hit
    assert not any(x['spelling'] == '0x06050000' for x in h)                                                             # outside the range
    assert any(x['func'] == 'other' and x['spelling'] == '0x0604AD00' for x in h)                                         # the second function
    # the table form: LO with a stride and a count is LO .. LO + stride * count
    a = argparse.Namespace(ranges=['0x0604AD00'], stride=5, count=64)
    assert RR.parse_ranges(a) == [(0x0604AD00, 0x0604AD00 + 320)]


def test_binary():
    with tempfile.TemporaryDirectory() as d:
        s3 = os.path.join(d, 'S3'); os.makedirs(os.path.join(s3, 'scenes')); os.makedirs(os.path.join(d, 'decomp_build', 'S3', 'scenes'))
        words = [0] * 0x40                                                          # a module at 0x06050000, 256 bytes, functions at +0 and +0x40
        words[4] = 0x0604AD00                                                       # +0x10, inside function 0 (C)
        words[0x14] = 0x2604AF00                                                    # +0x50, inside function 0x40 (kept original), the mirror
        words[0x18] = 0x06050020                                                    # a word into the module's own span: not listed
        open(os.path.join(s3, 'X900.BIN'), 'wb').write(b''.join(w.to_bytes(4, 'big') for w in words))
        open(os.path.join(s3, 'X900.BIN.setup'), 'w').write('BASE 06050000\nFUNC 06050000\nFUNC 06050040\n')
        sw = [0] * 0x40                                                             # a scene file (base 0x0605E000): word at +0x20 in slot 0x0605E000 (C), +0x80 in a kept slot
        sw[8] = 0x0604AD00; sw[0x20] = 0x0604AF80
        open(os.path.join(s3, 'scenes', 'X1T.BIN'), 'wb').write(b''.join(w.to_bytes(4, 'big') for w in sw))
        open(os.path.join(d, 'decomp_build', 'S3', 'scenes', 'X1T.BIN.txt'), 'w').write(
            '0605E000  slot    64  C    60  .orig.0x0605E000\n0605E040  slot   128  keep 128  .orig.0x0605E040\n')
        old = RR.WORK
        RR.WORK = d
        try:
            by_file = {'decomp/s3/x900.c': {0x06050000}}
            by_addr = {0x06050000: [('decomp/s3/x900.c', 'x900_a')], 0x0605E000: [('decomp/s3/scenes/x1t.c', 'x1t_a')]}
            res = RR.scan_bin([(0x0604AD00, 0x0604B480)], args(), by_addr, by_file)
        finally:
            RR.WORK = old
    mod = sorted([r for r in res if r['file'] == 'X900.BIN'], key=lambda r: r['offset'])
    assert [(r['addr'], r['status']) for r in mod if not r['self']] == [('0x06050010', 'C'), ('0x06050050', 'kept original')], mod
    assert mod[0]['note'] == 'x900_a' and mod[1]['value'] == '0x0604AF00'          # the mirror word reads as 0x0604AF00
    sc = sorted([r for r in res if r['file'] == 'X1T.BIN'], key=lambda r: r['offset'])
    assert [r['status'] for r in sc] == ['C', 'kept original'], sc
    assert sc[0]['note'] == 'x1t_a'


def test_lint():
    with tempfile.TemporaryDirectory() as d:
        os.makedirs(os.path.join(d, 'decomp', 's3'))
        os.makedirs(os.path.join(d, 'decomp', 'include'))
        src = '\n'.join([
            'void f(u8 *rec, u32 cls) {',
            '    rec[0x78] = 5;',                                       # CLASS_W
            '    x = rec[0x78];',                                       # CLASS_R
            '    MON_SET_ID(rec, 0xA5);',                               # converted: not flagged
            '    y = WIDE_SEL(CLASSES, rec[0x78], pc_cls_get(rec));',   # converted: not flagged
            '    rec[0x78] += 32;',                                     # CLASS_W + PROMOTE32
            '    if (cls > 31) z();',                                   # CLASS_TIER
            '    if (CLS_GT31(CLS_REC(rec))) z();',                     # converted
            '    n = SHOP_LISTS[k];',                                   # SHOP_LIST
            '    /* rec[0x78] = 1; in a comment */',
            '    x002_record_backup(1);',                               # RECMOVE
            '    *(u8 *)(iVar + 0x78) = 3;',                            # a Ghidra byte write: CLASS_W
            '    *(int *)(iVar + 0x78) = 3;',                           # a wider access: another field
            '    s16 g[120];',                                          # a declaration
            '}', ''])
        open(os.path.join(d, 'decomp', 's3', 'a.c'), 'w').write(src)
        open(os.path.join(d, 'decomp', 'include', 'wide_classes.h'), 'w').write('#define CLS_REC(r) ((r)[0x78])\n')   # an exempt accessor header
        hits = NL.scan(root=d)
    got = sorted((h[0], h[2]) for h in hits)
    assert got == [('CLASS_R', 3), ('CLASS_TIER', 7), ('CLASS_W', 2), ('CLASS_W', 6), ('CLASS_W', 12), ('PROMOTE32', 6),
                   ('RECMOVE', 11), ('SHOP_LIST', 9)], got
    # the allowlist: an entry covers its n lines, one more is new; a missing line is stale; an entry needs a reason
    allow = [{'rule': 'CLASS_W', 'file': 'decomp/s3/a.c', 'text': 'rec[0x78] = 5;', 'n': 1, 'reason': 'test'},
             {'rule': 'CLASS_R', 'file': 'decomp/s3/a.c', 'text': 'gone();', 'n': 1, 'reason': 'test'}]
    bad, stale = NL.compare(hits, allow)
    assert len(bad) == len(hits) - 1 and not any(h[3] == 'rec[0x78] = 5;' for h in bad)
    assert [k[2] for k, cap, n in stale] == ['gone();']
    bad2, _ = NL.compare(hits + [('CLASS_W', 'decomp/s3/a.c', 99, 'rec[0x78] = 5;')], allow)
    assert ('CLASS_W', 'decomp/s3/a.c', 99, 'rec[0x78] = 5;') in bad2                   # a second copy of a covered line is a new site
    try:
        NL.compare(hits, [{'rule': 'CLASS_W', 'file': 'x', 'text': 'y', 'n': 1, 'reason': ''}])
        raise AssertionError('an entry without a reason was accepted')
    except SystemExit as e:
        assert 'reason' in str(e)
    # the repository's own allowlist is well formed: every entry has a rule, file, text, n, reason
    for e in NL.load_allow():
        assert e['rule'] in dict((r[0], 1) for r in NL.RULES) and e['file'].startswith('decomp/') and e['text'] and e['n'] >= 1 and len(e['reason']) > 8, e


def test_py_hit_and_ifelse():
    # (a) a hit in a .py file: Src has no scopes for it, but scope_at must not crash (2 Dec: PC Native's report)
    py = RR.Src('tools/x.py', 'A = 0x0604AD00\n')
    assert py.scope_at(1) is None
    h = c_hits([('tools/x.py', 'A = 0x0604AD00\n')], (0x0604AD00, 0x0604B480), no_tools=False)
    assert any(x['spelling'] == '0x0604AD00' for x in h), h
    # (b) #if / #else with an `if (` header in each branch: only the first branch counts for the braces
    src = ('ORIG(0x06050000) void a(void)\n{\n#if X\n    if (p) {\n#else\n    if (q) {\n#endif\n        f();\n    }\n}\n'
           'ORIG(0x06050100) void b(void)\n{\n    g();\n}\n')
    s = RR.Src('decomp/s3/t.c', src)
    assert [(x[2], x[3]) for x in s.scopes] == [('a', '0x06050000'), ('b', '0x06050100')], s.scopes
    # (c) the two sites PC Native saw labelled "kept original": both are C (X008 0x0605AAB4 sits after such an #if/#else; 1ST 0x0601431C
    # sits after a function the same way); the real C files, the .setup function list made up around the address
    srcs = [RR.Src(p, open(os.path.join(RR.ROOT, p), encoding='utf-8', errors='replace').read())
            for p in ('decomp/s3/x008.c', 'decomp/s3/1st.c')]
    by_addr, by_file = RR.orig_index(srcs)
    for disc_file, fn, funcs in (('X008.BIN', 0x0605AAB4, [0x0605AA80, 0x0605AAB4, 0x0605AB00]),
                                 ('1ST.BIN', 0x0601431C, [0x060142E8, 0x0601431C, 0x06014360])):
        base = funcs[0] - 0x10
        o = (fn - base) + 4                                                         # a word a little into the function
        r = RR.site('S3', disc_file, bytes(o + 4), o, 0x0604AD00, 0, base, funcs, False, by_addr, by_file, args())
        assert r['status'] == 'C' and r['unit'] == 'func 0x%08X' % fn, (disc_file, r)


def main():
    test_c_side()
    test_py_hit_and_ifelse()
    test_binary()
    test_lint()
    test_acceptance()
    print('ok')


if __name__ == '__main__':
    main()
