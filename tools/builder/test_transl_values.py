"""transl_values.py's checks (27 Nov 2026): the generated header is current, every site id is used by the C and every TRV()
in the C is a listed site, each site's default is S3's original value; with the project's discs (x5lib.DISCS), the
original discs give the listed original values at every site and the translated ones the values
docs/TRANSLATION_CHANGES.md lists.
    python -I tools/builder/test_transl_values.py"""
import os, re, sys, glob
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(ROOT, 'tools', 'text'))
import transl_values as T

fails = []
ENGLISH = {'X003_NAME_CAT_U20': 2, 'X003_NAME_CAT_U0': 3, 'X011_LEVEL_DIGITS': 3, 'X017_LIST_H1_X': 84, 'X017_LIST_H2_X': 121,
           'X017_LIST_H3_X': 0x9E, 'X017_LIST_H4_X': 0xE8, 'X017_LIST_H5_X': 0x10D, 'X017_LIST_N2_X': 119,
           'X017_LIST_N3_X': 0x9C, 'X017_LIST_N4_X': 0xC1, 'X017_LIST_N5_X': 0xE6, 'X017_TAB_ADV': 13, 'X017_TAB_Y': -3,
           'X017_TAB_XOFS': -11, 'X017_FRIEND_LEVEL_Y': -1, 'X017_FRIEND_TEXT_Y': -1, 'X017_DESC_Y': -1, 'X032_FM_LV_X': 88}


def check(ok, what):
    print(('ok   ' if ok else 'FAIL ') + what)
    if not ok: fails.append(what)


doc = T.sites()
check(T.main(['check']) == 0, 'decomp/include/transl_values.h is current')
ids = [s['id'] for s in doc['sites']]
check(len(set(ids)) == len(ids), 'site ids are unique')
used = set()
for p in glob.glob(os.path.join(ROOT, 'decomp', '**', '*.c'), recursive=True):
    used |= set(re.findall(r'\bTRV\((\w+)\)', open(p, encoding='utf-8', errors='replace').read()))
check(used == set(ids), 'every site is used by the C and every TRV() names a site'
      + ('' if used == set(ids) else f' (unused {set(ids) - used}, unknown {used - set(ids)})'))
check(all(s['at']['S3']['orig'] == s['default'] for s in doc['sites']), "each default is S3JP's value")
# the patch-folder case (27 Nov 2026, O158): no disc image needed
v, src = T.extract({}, {}, doc, patch=True)
check(v == ENGLISH and set(src.values()) == {T.PATCH_FOLDER}, 'the translation linked as its patch folder gives our English values at every site')
check(T.extract({}, {}, doc)[0] == T.defaults(doc), 'no translated disc and no patch folder: the defaults')
try:
    import x5lib
    have = all(os.path.isfile(x5lib.DISCS[t]) for t in ('S1', 'S2', 'S3', 'PD', 'S1US', 'S2JP', 'S3JP', 'PDJP'))
except Exception:
    have = False
if have:
    dflt = T.defaults(doc)
    for tag in ('S3', 'S2', 'PD', 'S1'):
        v, src = T.extract({tag: x5lib.DISCS[x5lib.ORIGINALS[tag]]}, {tag: True}, doc)
        bad = {k: v[k] for k in src if v[k] != next(s['at'][tag]['orig'] for s in doc['sites'] if s['id'] == k)}
        check(not bad, f'the original {tag} disc gives each site its listed original value {bad or ""}')
    want = {'X003_NAME_CAT_U20': 2, 'X003_NAME_CAT_U0': 3, 'X011_LEVEL_DIGITS': 3, 'X017_LIST_H1_X': 84, 'X017_LIST_H2_X': 121,
            'X017_LIST_H3_X': 0x9E, 'X017_LIST_H4_X': 0xE8, 'X017_LIST_H5_X': 0x10D, 'X017_LIST_N2_X': 119,
            'X017_LIST_N3_X': 0x9C, 'X017_LIST_N4_X': 0xC1, 'X017_LIST_N5_X': 0xE6, 'X017_TAB_ADV': 13, 'X017_TAB_Y': -3,
            'X017_TAB_XOFS': -11, 'X017_FRIEND_LEVEL_Y': -1, 'X017_FRIEND_TEXT_Y': -1, 'X017_DESC_Y': -1,
            'X032_FM_LV_X': 88}
    for tag in ('S3', 'S2', 'PD'):
        v, _ = T.extract({tag: x5lib.DISCS[tag]}, {tag: True}, doc)
        check(v == want, f'the translated {tag} disc gives the values docs/TRANSLATION_CHANGES.md lists')
    check(T.extract({'S3': x5lib.DISCS['S3']}, {'S3': False}, doc)[0] == dflt, 'an untranslated disc gives the defaults')
    v, src = T.extract({'S3': x5lib.DISCS['S3'], 'S1': x5lib.DISCS['S1']}, {'S3': True, 'S1': True}, doc, patch=True)
    check(v == want and T.PATCH_FOLDER not in src.values(), 'a translated image wins over the patch folder (same values, source the disc)')
else:
    print("(the project's discs are not here: the disc checks are skipped)")
sys.exit(1 if fails else 0)
