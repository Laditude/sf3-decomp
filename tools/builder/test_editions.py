"""The editions (10 Dec 2026, the owner): Base | Definitive | Enhanced cards, the generated single-scenario discs of Base and Enhanced, Enhanced as a
preset of the Definitive (`preset_of`), the Base edition's Core list, the Colours group of the Config page, the app icon and the font per scale.
python -I tools/builder/test_editions.py   (prints OK)"""
import os, re, sys, json

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import catalog

cat = catalog.load()
it = cat.items
assert not cat.problems, cat.problems

# ---- Enhanced: a preset of the Definitive
e, d = it['enhanced'], it['definitive']
assert e['kind'] == 'template' and e['preset_of'] == 'definitive'
for k in ('discs', 'scenarios', 'accepts', 'includes', 'excludes', 'targets', 'target', 'recipe', 'limits', 'status', 'save_target'):
    assert e[k] == d[k], k
assert set(d['defaults']) <= set(e['defaults']) and e['recipe'] == 'definitive' and e['name'] == 'Enhanced Edition'
assert catalog.base_template(e) == 'definitive' and catalog.base_template(d) == 'definitive' and catalog.base_template(it['base-edition']) == 'base-edition'
assert not e.get('default'), 'Definitive stays the default template'
assert catalog.template_switches(cat, 'enhanced') == catalog.template_switches(cat, 'definitive'), 'a preset with no choices of its own builds the Definitive'

# ---- the standalones of Base and Enhanced are generated from the Definitive's
for ed, label in (('base-edition', 'Base'), ('enhanced', 'Enhanced')):
    for sc, name in (('s1', 'Scenario One'), ('s2', 'Scenario Two'), ('s3', 'Scenario Three'), ('pd', 'Premium Disc')):
        g, src = it[f'{ed}-{sc}'], it[f'definitive-{sc}']
        assert g['standalone_of'] == ed and g['name'] == f'{label} Standalone: {name}', g['name']
        assert g['recipe'] == src['recipe'] and g['scenarios'] == src['scenarios'] and g['discs'] == src['discs']
        assert set(src['excludes']) <= set(g['excludes']) and set(it[ed]['excludes']) <= set(g['excludes'])
        assert g['_file'].startswith('generated:')
assert it['enhanced-s1']['preset_of'] == 'definitive-s1'
assert not any(m['standalone_of'] == 'definitive' and m['id'].startswith(('base-', 'enhanced')) for m in it.values() if m['kind'] == 'template' and m.get('standalone_of'))
assert not catalog.standalone_problems(cat), catalog.standalone_problems(cat)

# ---- Base edition: stability fixes, the Menu rows and the Framework in; the rest of Core out
b = it['base-edition']
assert b['kind'] == 'template' and b['recipe'] == 'definitive' and b['discs'] == ['S1', 'S2', 'S3', 'PD'] and b['targets'] == d['targets'] and not b.get('preset_of') and not b.get('default')
on = set(catalog.default_on(cat, b))
for need in ('fix-cd-stall', 'x014-poly-limit-fix', 'save-dir-room-fix', 'model-parts-pool-fix', 'pd-turn-list-overflow', 'unified-save', 'new-opening-menu', 'config-page',
             'menu-message-speed', 'menu-difficulty', 'translation', 'campaign-s1', 'pd-content'):
    assert need in on, need
for out in ('weapon-xp', 'first-person-view', 'fix-exp-tiers', 'remove-slowdown', 'level-label-fix', 'tp-silver-beak-in-sc1', 'tp-bookcase-ordered'):
    assert out not in on and out in b['starts_off'] and out not in b['excludes'], out      # (11 Dec, BE4 2A) left out = starts off, never unavailable
assert len(on) < len(catalog.default_on(cat, d)) // 2, (len(on), len(catalog.default_on(cat, d)))
env = {'discs': {}, 'patch': {}, 'recipes': {}, 'layouts': {}, 'include_planned': True}
p = catalog.plan(cat, {'template': 'base-edition', 'enabled': []}, env)
assert p['template'] == 'base-edition' and 'weapon-xp' not in p['on'] and 'fix-cd-stall' in p['on'], 'the plan follows the template'
# BE3 (the owner, 11 Dec): the Synchronology is in; Unification's features are out (the four read: none is needed to run)
assert 'chronological-cut' in on
# BE1 (the owner, 13 Dec 2026, "Off in base"; on 11 Dec they were in): start off in Base, on in the Definitive
for out in ('elbesems-light', 'faster-auto-cursor', 'colour-blind-colours', 'barrel-specials', 'b-enters-doors'):
    assert out not in on and out in b['starts_off'] and out in catalog.default_on(cat, d), out
for out in ('leaders-speak', 'pd-friendship-rates', 'soft-reset-reload', 'janes-integration'):
    assert out not in on and out in b['starts_off'], out
for need in ('unified-save', 'jane-pd-data', 'pd-specials', 'new-opening-menu'): assert need in on, need
assert b['excludes'] == ['pd-text', 'film-ending-s1'], 'only what the combined disc cannot build stays unavailable'
# BE4 1A: a left-out item can be ticked in Base (it is not locked off), and the Definitive's Core lock is unchanged
assert not (set(b['starts_off']) & set(b['excludes'])) and all(i in it and it[i]['kind'] == 'mod' for i in b['starts_off'])
p = catalog.plan(cat, {'template': 'base-edition', 'enabled': ['weapon-xp']}, env)
assert 'weapon-xp' in p['on'] and 'weapon-xp' not in p['locked'] and not p.get('unavailable', {}).get('weapon-xp'), 'ticked in Base: on'
p = catalog.plan(cat, {'template': 'base-edition', 'enabled': ['pd-text']}, env)
assert 'pd-text' not in p['on'], 'what cannot be built stays out'
p = catalog.plan(cat, {'template': 'definitive', 'enabled': []}, env)
assert 'fix-exp-tiers' in p['locked'] and 'weapon-xp' in p['on'] and 'leaders-speak' in p['on'], 'the Definitive keeps Core on'
for sc in ('s1', 's2', 's3', 'pd'):
    assert it['base-edition-' + sc]['starts_off'] == it['base-edition']['starts_off'] and 'weapon-xp' not in catalog.default_on(cat, it['base-edition-' + sc]), sc
# the page side of BE4 and PC Native R4 (11 Dec): no browser here, so the source and the wording are checked (the page itself was driven in the browser, pictures in WorkingFiles/decomp/pgm4)
_st = open(os.path.join(HERE, 'static', 'js', 'store.js'), encoding='utf-8').read()
_mods = open(os.path.join(HERE, 'static', 'js', 'build', 'mods.js'), encoding='utf-8').read()
assert "startsOff(id)" in _st and "m.core && !this.startsOff(id)" in _st and "store.startsOff(m.id)" in _mods and "ui.mods.not_in_base" in _mods, 'Base items start off, marked, tickable'
assert "setPcSelection(sel, entering)" in _st and "this._adopt(sel, 'pc', want || this.template)" in _st and "ui.profile.template_not_offered" in _st, 'R4: a loaded profile switches the card, or is refused'
import wording
_W = wording.load()
assert 'ui.mods.not_in_base' in _W and 'ui.profile.template_not_offered' in _W and 'Not in Base' == _W['ui.mods.not_in_base']
# the old Base (Reference S3) is a different, developer-only template, renamed
r = it['base']
assert r['name'] == 'Reference (Scenario 3)' and r['developer'] and r['recipe'] == 's3-base' and r['accepts'] == 'none'

# ---- (11 Dec, the owner) presets never hide a step: no template skips one; BE2: the Config bar has Enhanced
assert not any(x.get('skip_steps') for x in it.values())
assert 'skipsStep' not in open(os.path.join(HERE, 'static', 'js', 'store.js'), encoding='utf-8').read() and 'skipsStep' not in open(os.path.join(HERE, 'static', 'js', 'build', 'view.js'), encoding='utf-8').read()
assert "['enhanced', 'ui.config.b_enhanced'" in open(os.path.join(HERE, 'static', 'js', 'build', 'config.js'), encoding='utf-8').read()
# (R7, the owner, 15 Dec 2026) the steps are Link > Config > Review > Build on every card (the Saturn's Test-play after); Mods is a page the Config step opens
_vw = open(os.path.join(HERE, 'static', 'js', 'build', 'view.js'), encoding='utf-8').read()
assert "const STEP_ORDER = ['link', 'config', 'review', 'build', 'install', 'play'];" in _vw and "!isPC() && sectionShown('play')" in _vw and "mount: mountMods, of: 'config' }" in _vw
assert "onclick: () => goStep('mods') }, icon('box'), t('ui.steps.core_mods'))" in _vw and "goStep('config') }, icon('sliders'), t('ui.steps.back_to_config'))" in _vw
# (R7) a PC card's Config step takes pcapp's own Next (config.next, ctx.next = on to Review) from a module of version 2 or later
assert "staticPoint(cfgNext, 'config.next', { next: () => move(1) })" in _vw and "((pcModule() || {}).version || 0) >= 2" in _vw and "next.hidden = i === list.length - 1 || pcNextHere;" in _vw
# (AC1 A, R7) the Link step's disc sentence by install state on a PC card, redrawn when pcapp's installed flag changes
_lk = open(os.path.join(HERE, 'static', 'js', 'build', 'link.js'), encoding='utf-8').read()
assert "t(isPC() && !store.pcInstalled() ? 'ui.link.discs_not_installed' : 'ui.link.the_builder_reads_the_game_from')" in _lk and "'platform', 'platforms'].forEach(ev => store.on(ev, render))" in _lk
# (R7, the owner's R6 launch, 15 Dec 2026) a warning marked pause: false (pcapp's New game note) does not pause Launch or Build
assert "plan.issues.filter(x => x.level === 'warn' && x.pause !== false)" in open(os.path.join(HERE, 'static', 'js', 'build', 'pause.js'), encoding='utf-8').read()

# ---- ED1: Base on PC; OS1R: the step.launch point; CFG game flag is the Saturn flag only
st=open(os.path.join(HERE, 'static', 'js', 'store.js'), encoding='utf-8').read()
assert "pcOffered(id) { return ['definitive', 'base-edition']" in st and "this.pcOffered(this.template) ? 'pc'" in st
assert "store.pcOffered(m.id)" in open(os.path.join(HERE, 'static', 'js', 'build', 'link.js'), encoding='utf-8').read()
assert "staticPoint(launchBox, 'step.launch', { clearToBuild, confirmBuild })" in open(os.path.join(HERE, 'static', 'js', 'build', 'view.js'), encoding='utf-8').read()   # PC Native R2
assert "'step.launch'" in open(os.path.join(HERE, 'static', 'js', 'pcpoints.js'), encoding='utf-8').read().split('export const POINTS')[1].split('\n')[0]   # PC Native R3
assert 'step.launch' in open(os.path.join(HERE, '..', '..', 'docs', 'BUILDER_GUIDE.md'), encoding='utf-8').read()
assert all(isinstance(r['game'], int) for r in cat.config['rows'])

# ---- the Colours group of the Config page
cfg = cat.config
assert [c['id'] for c in cfg['cats']].index('colours') == 1
rows = [x for x in cfg['rows'] if x['cat'] == 'colours']
assert rows[0]['item'] == 'scenario-window-colours' and [x['key'] for x in rows[1:]] == [f'{k}_s{n}' for n in (1, 2, 3) for k in ('colour', 'bright', 'trans')]      # (12 Dec 2026: the switch, then each scenario's three)
assert all(x['kind'] == 'own' and 'status' not in x and x['t'] == 'slider' and not x.get('item') and x['gate'] == 'scenario-window-colours' and x['group'] == 'scn' + x['key'][-1] for x in rows[1:])   # (PWC1, 10 Dec: built, behind the item)
assert [x['start_switch'] for x in rows[1:]] == [f'CFG_START_WIN_{k}_S{n}' for n in (1, 2, 3) for k in ('COLOUR', 'BRIGHT', 'TRANS')] and [x['d'] for x in rows[1:]] == [18, 8, 8, 14, 8, 8, 8, 8, 8]
assert [x for x in cfg['rows'] if x['cat'] != 'colours' and x['kind'] == 'own'] == []

# ---- the page: cards, flow, icon, font per scale (read as text: there is no browser here)
read = lambda *a: open(os.path.join(HERE, 'static', *a), encoding='utf-8').read()
link, store, main, css = read('js', 'build', 'link.js'), read('js', 'store.js'), read('js', 'main.js'), read('css', 'builder.css')
assert "const EDITIONS = ['base-edition', 'definitive', 'enhanced'];" in link and 'standaloneOf' in link and 'back_to_editions' in link
assert "base-edition': 'base'" in link and 'enhanced' in link and "_card.webp" in link
assert "templateBase(id)" in store and "this.pcOffered(this.template) ? 'pc'" in store and "this.template === 'definitive' ? 'pc'" not in store
assert read('index.html').count('"/static/img/icon.svg"') == 3, 'the generic icon stays as the fallback'
assert '.tiles-ed.open' in css and '.tile.chosen' in css
assert 'width: max-content' not in css[css.index('.cfgb.sf3 .b-rail'):css.index('.cfgb.sf3 .b-rail') + 200], 'the group list does not grow'
sh = css[css.index('.cfgb.sf3 .t {'):css.index('.cfgb.sf3 .c-w {')]
assert 'text-shadow: 1px 1px 0' in sh and '-1px 0' not in sh, 'no faint ring round the letters'
cfgjs, theme_js = read('js', 'build', 'config.js'), read('js', 'build', 'sf3theme.js')
assert 'sf3.scaled(' in cfgjs and 'scaled(k)' in theme_js and 'imageSmoothingEnabled = false' in theme_js and '--sf3-track-slice' in css
# no art in git
tracked = os.popen('git -C "%s" ls-files' % HERE).read().split('\n')
assert not [f for f in tracked if re.search(r'app-icon|base_card|base_src|_card\.webp|\.ico$', f)], 'art is never in git'

# ---- the theme: a font for each device scale
import theme, fontttf
assert theme.FONT_SCALES == (1, 2, 3, 4, 5, 6) and theme.font_file(2) == 'sf3text.ttf' and theme.font_file(3) == 'sf3text_k3.ttf'
import server
_art = server.art_names                             # (19 Dec 2026) the page comes with the owner's icons already in it, where the art folder has them
server.art_names = lambda: ['app-icon.png', 'app-icon-32.png', 'app-icon-52.png']
page = server.index_html().decode()
assert 'icon.svg' not in page and all(x in page for x in ('<link rel="icon" href="/art/app-icon-32.png"', 'class="brand-icon" src="/art/app-icon-52.png"', 'class="boot-icon" src="/art/app-icon.png"'))
server.art_names = lambda: []
assert server.index_html().count(b'/static/img/icon.svg') == 3
server.art_names = _art
assert all(theme.font_file(k) in server.THEME_FILES for k in theme.FONT_SCALES) and '.ico' in server.ART_TYPES
font = bytearray()
import struct
for c in range(32, 256):
    rows_ = [0] * 12
    if c == 0x41:
        for r_ in range(3, 7): rows_[r_] = 0b0011110000000000
    font += struct.pack('>H12H', 8, *rows_)
ttfs = fontttf.make_ttfs(bytes(font), (1, 2, 3))
assert sorted(ttfs) == [1, 2, 3] and all(fontttf.read_tables(v) for v in ttfs.values()), 'a font for each scale'
assert ttfs[2] == fontttf.make_ttf(bytes(font)), 'sf3text.ttf stays the scale-2 font'
print('OK')
