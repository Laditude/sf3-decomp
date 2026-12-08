"""The Premium Disc text choice in the build plan (3 Dec 2026): python tools/builder/test_pd_text.py (prints OK).
pd-text (translation | japanese): the original Japanese text needs the original Japanese PD (not a translated image), counts as
Japanese text (4 MB cartridge warning with the target fix on the no-cartridge target, none on the cartridge target), and the
plan lists the text banks' sizes; the translation pick with the original Japanese disc and no patch folder is refused. Disc
records are made up (no disc read) except the bank-size line, which needs PD_DISC (a path to the PD's track 1; skipped when absent)."""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import catalog

cat = catalog.load()
assert not cat.problems, cat.problems
m = cat.items['pd-text']
assert m['text_choice'] == 'text' and m['applies_to'] == ['PD']
PD_DISC = os.environ.get('PD_DISC')


def disc(translated=False, track1=None):
    return {'state': 'ok', 'slot': 'PD', 'path': 'pd.cue', 'track1': track1, 'translated': translated, 'region': 'Japan',
            'game': 'Premium Disc', 'name': 'Premium Disc'}


def plan(pick, d, patch=False, target=None):
    sel = {'template': 'definitive-pd', 'enabled': ['pd-text'], 'settings': {'pd-text': {'text': pick}}}
    if target: sel['target'] = target
    env = {'discs': {'PD': d}, 'patch': {'state': 'ok', 'items': []} if patch else {}, 'recipes': {}, 'layouts': {}}
    return catalog.plan(cat, sel, env)


def texts(p, tech): return [i for i in p['issues'] if tech in (i.get('tech') or '')]


j = plan('japanese', disc(track1=PD_DISC))
assert not [i for i in j['issues'] if i['level'] == 'bad' and i.get('item') == 'pd-text'], j['issues']
w = texts(j, 'japanese text + changed build + target none')
assert len(w) == 1 and w[0]['level'] == 'warn' and w[0]['fix'] == {'target': 'cart'}, j['issues']
if PD_DISC:
    b = texts(j, 'japanese text banks')
    assert len(b) == 1 and 'X5SAMPLE.BIN 59864' in b[0]['tech'] and '46,900' in b[0]['text'] and '59,864' in b[0]['text'], b
assert not texts(plan('japanese', disc(), target='cart'), 'japanese text + changed build')
# the translated image cannot give the Japanese text; the Japanese original with no patch folder cannot give the translation
assert [i for i in plan('japanese', disc(translated=True))['issues'] if i['level'] == 'bad' and i.get('item') == 'pd-text']
assert [i for i in plan('translation', disc())['issues'] if i['level'] == 'bad' and i.get('item') == 'pd-text']
assert not [i for i in plan('translation', disc(), patch=True)['issues'] if i['level'] == 'bad' and i.get('item') == 'pd-text']
assert not [i for i in plan('translation', disc(translated=True))['issues'] if i['level'] == 'bad' and i.get('item') == 'pd-text']
print('OK')
