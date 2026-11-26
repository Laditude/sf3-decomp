"""Tiny checks of two build-tool refusals (15 Nov 2026 code review): decomp_image.py --file (a replacement file of another
size than the disc's) and hybrid.helper_slots (a HELPER whose host is not compiled from C, or is kept original).
python tools/decomp/build_tools_test.py -> 'ok'"""
import os, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE, os.path.join(os.path.dirname(os.path.dirname(HERE)), 'tools', 'sh2')]
import decomp_image, hybrid, build_disc, x5lib


def refused(fn, *args):
    try:
        fn(*args)
    except SystemExit as e:
        return str(e)
    return None


def main():
    # helper_slots: host 0x100 (slot to 0x200), helper at 0x1C0
    sl = {0x100: 0x200, 0x200: 0x300}
    assert refused(hybrid.helper_slots, dict(sl), {0x1C0}) is None
    s2 = dict(sl); hybrid.helper_slots(s2, {0x1C0}, {0x100, 0x1C0}, set())
    assert s2[0x100] == 0x1C0 and s2[0x1C0] == 0x200
    assert 'kept original' in refused(hybrid.helper_slots, dict(sl), {0x1C0}, {0x100, 0x1C0}, {0x100})
    assert 'not compiled from C' in refused(hybrid.helper_slots, dict(sl), {0x1C0}, {0x1C0}, set())
    assert 'not a 4-aligned' in refused(hybrid.helper_slots, dict(sl), {0x201}, {0x100}, set())
    assert 'not a 4-aligned' in refused(hybrid.helper_slots, dict(sl), {0x200 + 0x100}, {0x100}, set())
    # decomp_image.check_file_size: the base image's own SOUND.ENV size passes, a byte more or less is refused
    track1 = build_disc.parse_cue(x5lib.cue(x5lib.original('S3')))[0]['file']
    iso, ents = x5lib.disc_files(track1)
    e = next(e for e in ents if e['name'].upper().split(';')[0] == 'SOUND.ENV')
    d = tempfile.mkdtemp()
    for delta, ok in ((0, True), (1, False), (-1, False)):
        p = os.path.join(d, f'f{delta}')
        open(p, 'wb').write(bytes(e['size'] + delta))
        r = refused(decomp_image.check_file_size, track1, 'sound.env', p)
        assert (r is None) == ok, (delta, r)
    assert 'no such file' in refused(decomp_image.check_file_size, track1, 'NOPE.BIN', p)
    # decomp_image.check_film (26 Nov 2026): a film of the disc passes (any size), another file or a missing film is refused
    assert refused(decomp_image.check_film, track1, 'f33op.cpk') is None
    assert 'not a film' in refused(decomp_image.check_film, track1, 'SOUND.ENV')
    assert 'no such file' in refused(decomp_image.check_film, track1, 'NOPE.CPK')
    # hybrid.options: a name given twice with different values is refused (review 2, 17); the same value twice is one flag
    assert 'twice' in refused(hybrid.options, None, ['FIX_STAT_CAP', 'FIX_STAT_CAP=0'])
    assert 'twice' in refused(hybrid.options, None, ['COLOUR_BLIND_PALETTE=1', 'COLOUR_BLIND_PALETTE=2'])
    assert hybrid.options(None, ['FIX_STAT_CAP', 'FIX_STAT_CAP=1', 'COLOUR_BLIND_PALETTE=2']) == ['-DOPT_FIX_STAT_CAP=1', '-DOPT_COLOUR_BLIND_PALETTE=2']
    # option_index: a switch tested only inside registry_monsters.h's macros counts for the modules that use them (review 2, 12)
    import option_index
    mods = option_index.index()['WIDE_MONSTER_IDS']['modules']
    for m in ('X011', 'X015', 'X044', 'X046'): assert m in mods, (m, mods)
    # the --pack-keep option guard (16 Nov 2026): a prototype first, the kept definition after it carries option code
    proto = 'ORIG(0x06000100) void f_a(void);\nORIG(0x06000200) static void f_b(int x,\n    int y);\n'
    defs = ('/* OPT_NOTE in a comment */\nORIG(0x06000100) __attribute__((used)) void f_a(void)\n{\n'
            '#if OPT_X\n    g(1);\n#endif\n}\nORIG(0x06000200) static void f_b(int x,\n    int y)\n{\n    h(x, y); /* #if OPT_Y */\n}\n')
    src = proto + defs
    names = {'MYMAC': frozenset({'Z'})}
    kept = {0x06000100, 0x06000200}
    assert hybrid.function_text(src, 0x06000100).rstrip().endswith('}') and 'OPT_X' in hybrid.function_text(src, 0x06000100)
    assert hybrid.kept_with_options(src, kept, names) == [0x06000100]                 # f_b: only a comment says OPT_
    assert hybrid.kept_with_options(src.replace('#if OPT_X', '#if 1'), kept, names) == []
    assert hybrid.kept_with_options(proto, kept, names) == []                          # no definition: nothing to carry
    assert hybrid.kept_with_options(src.replace('#if OPT_X', '#ifdef OPT_X'), kept, names) == [0x06000100]
    assert hybrid.kept_with_options(src.replace('#if OPT_X', '#if 0\n#elif OPT_X'), kept, names) == [0x06000100]
    assert hybrid.kept_with_options(src.replace('#if OPT_X', '#if 1').replace('h(x, y);', 'MYMAC(x);'), kept, names) == [0x06000200]   # header macro only
    assert hybrid.option_code('void f(void){ MYMAC(1); }', names) == ['Z']
    names['bank_s1_file_load'] = frozenset({'SCENARIO_BANKS'})                         # S1's kept loader thunks name it: not option code
    assert hybrid.option_code('void f(void){ bank_s1_file_load(1); }', names) == []
    names['BANK_ITEM_S1'] = frozenset({'SCENARIO_BANKS'})
    assert hybrid.option_code('void f(void){ x = BANK_ITEM_S1(1); }', names) == []
    assert hybrid.option_code('void f(void){ bank_s2_file_load(1); }', {'bank_s2_file_load': frozenset({'SCENARIO_BANKS'})}) == []
    assert hybrid.option_code('void f(void){ bank_pd_file_load(1); BANK_ITEM_S2(1); }', {'bank_pd_file_load': frozenset({'SCENARIO_BANKS'}), 'BANK_ITEM_S2': frozenset({'SCENARIO_BANKS'})}) == ['SCENARIO_BANKS']
    assert hybrid.kept_with_options(src, set(), names) == []
    # (23 Nov 2026) X039's allocation table against the C: islands = KEEP marks, pins and helpers = HELPER marks and the
    # address macros, nothing overlapping (tools/decomp/x039_map.py)
    import x039_map
    bad = x039_map.check()
    assert not bad, bad
    print('ok')


main()
