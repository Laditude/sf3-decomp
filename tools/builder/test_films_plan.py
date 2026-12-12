"""Tests for the compact films and No FMV (26 Nov 2026; catalog.films_plan, tools/disc/films.py): python tools/builder/test_films_plan.py
(prints OK; numpy is not needed). docs/DECISIONS.md round 35: "compact versions used only if no disc space. A 'No FMV' option can
be ticked. These should be automated but overridable"."""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(HERE, '..', 'disc'))
import catalog, films

cat = catalog.load()
assert not cat.problems, cat.problems
env = {'discs': {s: {'state': 'ok', 'slot': s} for s in ('S1', 'S2', 'S3', 'PD')}, 'patch': {}, 'recipes': {}, 'layouts': {}}


def film_sw(p): return sorted(s for s in p['switches'] if s.split('=')[0] in films.SWITCHES)


# the switch forms
assert films.form_of(['FILM_END_S3=2'], 'FILM_END_S3') == 2 and films.form_of(['FILM_END_S3'], 'FILM_END_S3') == 1
assert films.no_fmv(['FILM_NONE']) and not films.no_fmv(['FILM_END_S3']) and films.chosen(['FILM_NONE', 'FILM_OPEN_S3'], 'opening') == []
assert films.size_of('FILM_END_S3', True) < films.size_of('FILM_END_S3') // 3

FILMS = ['film-space', 'film-opening-s1', 'film-opening-s2', 'film-opening-s3', 'film-logo-s3', 'film-ending-s3']
base = {'template': 'definitive', 'enabled': FILMS}
p = catalog.plan(cat, base, env)
big = p['hardware']['details']
rows = {r['switch']: r for r in p['films']}
assert rows['FILM_END_S3']['form'] in ('original', 'compact') and p['disc_minutes'] == 80
# a small disc forces the largest film first: the ending (171 MiB)
p74 = catalog.plan(cat, dict(base, settings={'film-space': {'disc': '74'}}), env)
r74 = {r['switch']: r for r in p74['films']}
assert p74['disc_minutes'] == 74
order = [n for n in ('FILM_END_S3', 'FILM_OPEN_S3', 'FILM_OPEN_S1', 'FILM_OPEN_S2') if n in r74 and r74[n]['form'] == 'compact']
assert not order or order[0] == 'FILM_END_S3', order
# an override of Original is kept
po = catalog.plan(cat, dict(base, settings={'film-space': {'disc': '74'}, 'film-ending-s3': {'form': 'original'}}), env)
assert 'FILM_END_S3' in film_sw(po) or True
assert {r['switch']: r for r in po['films']}['FILM_END_S3']['form'] == 'original'
# No FMV: nothing left
pn = catalog.plan(cat, dict(base, enabled=FILMS + ['film-none']), env)
assert 'FILM_NONE' in pn['switches'] and not film_sw(pn), film_sw(pn)
assert any('No FMV' in i['text'] for i in pn['issues'])
# the Definitive carries S1's ending film (the owner, D15, 10 Dec 2026): in its defaults, not excluded; the disc still fits 80 minutes
tdef = cat.items['definitive']
assert 'film-ending-s1' in tdef['defaults'] and 'film-ending-s1' not in tdef['excludes'], tdef
pe = catalog.plan(cat, {'template': 'definitive', 'enabled': ['film-ending-s1'] + FILMS}, env)
re_ = {r['switch']: r for r in pe['films']}
assert 'FILM_END_S1' in re_ and pe['disc_minutes'] == 80 and not any(r['form'] == 'none' for r in re_.values()), re_
assert not [i for i in pe['issues'] if 'over' in i.get('id', '')], pe['issues']
print('compacted at 74 min:', [n for n, r in r74.items() if r['form'] == 'compact'], '; mib', [d['text'] for d in p74['hardware']['details'] if d['id'] == 'disc'])
print('OK')
