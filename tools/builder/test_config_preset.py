"""The Config page's Base | Definitive | Custom choice (10 Dec 2026, the owner): what the page's logic stands on, checked without a browser (the
behaviour itself was clicked through in the browser: change a row -> Custom, Definitive, Base, Custom restores, reload keeps it).
python -I tools/builder/test_config_preset.py (prints OK)

- the catalog has the two templates the choices stand on (Base: no ticks; Definitive: its defaults) and the Config rows' items exist;
- store.js keeps the choice (`config_preset`) and the Custom snapshot (`config_custom`) in the saved selection, the Export / Import Selection
  file and the load, and a change to a row (store.changed, store.setConfigValue of a non-PC row) switches to Custom;
- the PC's own rows (sf3pc.ini machine settings) are left out of the snapshot (setConfigValue skips pc_only rows, configValueKeys too);
- the page has the three buttons, in this order, and every text they use is in the wording file;
- (CF2, 12 Dec 2026) its four program buttons stand in the banner in gold, on the PC's tab and on the Saturn's step, "Show in development" alone in
  the footer; the PC's tab has the point Next is drawn in, the Saturn's step the wizard's own Next; the Preset group has no "Settings file" row."""
import os, re, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import catalog, wording

cat = catalog.load()
assert not cat.problems, cat.problems
it, W = cat.items, wording.load()
assert it['base']['kind'] == 'template' and it['base'].get('defaults') == [], 'Base: the original game, nothing ticked'
assert it['definitive']['kind'] == 'template' and it['definitive'].get('defaults'), 'Definitive has its own defaults'
rows = cat.config['rows']
row_items = {r['item'] for r in rows if r.get('item')}
assert row_items and all(i in it for i in row_items)

store = open(os.path.join(HERE, 'static/js/store.js'), encoding='utf-8').read()
for name in ('configSnapshot', 'configTarget', 'applyConfigSnapshot', 'setConfigPreset', 'touchConfigPreset', 'resetTemplateQuiet', 'sameConfig'):
    assert re.search(r'\n  ' + name + r'\(', store), name
# kept in the saved selection, the exported file, the import and the load
assert store.count('config_preset') >= 4 and store.count('config_custom') >= 4, 'saved, exported, imported and loaded'
persist = store[store.index('  snapshot(platform) {'):]       # (the saved selection is store.snapshot since 10 Dec 2026: persist saves it)
assert 'config_preset: this.configPreset' in persist and 'config_custom: this.configCustom' in persist and 'this.snapshot(this.platform)' in store[store.index('flushPersist() {'):]
assert 'config_preset: this.configPreset, config_custom: this.configCustom' in store[store.index('exportSelection()'):]
imp = store[store.index('importSelection(obj)'):store.index('exportSelection()')]
assert 'obj.config_preset' in imp and 'obj.config_custom' in imp
# any change while Base or Definitive is on makes it Custom: changed() touches the choice first, a template change and the choice's own apply do not
assert re.search(r'changed\(\) \{\n    this\.touchConfigPreset\(\);', store)
tch = store[store.index('touchConfigPreset() {'):]
tch = tch[:tch.index('\n  },')]
assert "this._quiet" in tch and "this.configPreset = 'custom'" in tch and 'this.configCustom = this.configSnapshot()' in tch
assert '_quiet = true' in store[store.index('\n  applyConfigSnapshot('):store.index('\n  setConfigPreset(')]
assert 'pc_only' in store[store.index('setConfigValue(key, value)'):store.index('resetRows(')], 'the PC rows do not switch it'
assert 'r.t && !r.pc_only' in store[store.index('configValueKeys() {'):store.index('\n  configSnapshot() {')]
# Base and Definitive never discard the Custom: only a change replaces it
spc = store[store.index('setConfigPreset(which) {'):]
spc = spc[:spc.index('\n  },')]
assert "if (this.configPreset === 'custom') this.configCustom = this.configSnapshot();" in spc and 'applyConfigSnapshot(this.configCustom)' in spc

page = open(os.path.join(HERE, 'static/js/build/config.js'), encoding='utf-8').read()
order = [m.start() for m in (re.search(r"\['base', 'ui\.config\.b_base'", page), re.search(r"\['definitive', 'ui\.config\.b_definitive'", page), re.search(r"\['custom', 'ui\.config\.b_custom'", page))]
assert order == sorted(order), 'Base, Definitive, Custom in this order (Custom on the far right)'
assert 'store.setConfigPreset(id)' in page and 'resetTemplateQuiet' in page
for k in ('b_base', 'b_definitive', 'b_custom', 'b_base_tip', 'b_definitive_tip', 'b_custom_tip'):
    assert 'ui.config.' + k in W, k
# the same "Reset all to the preset" the footer had: Definitive's snapshot
# CF2: the banner, the footer, Next, the row that went
tools = page[page.index("const tools = h('div', { class: 'cfg-tools' }"):page.index("const left = h('div', { class: 'foot-group' }")]
left = page[page.index("const left = h('div', { class: 'foot-group' }"):].split('\n')[0]
assert tools.count("h('button', { class: 'btn btn-gold'") == 4 and [tools.index(k) for k in ('ui.config.reset_group', 'ui.config.reset_all', 'ui.mods.import_selection', 'ui.mods.export_selection')] == \
    sorted(tools.index(k) for k in ('ui.config.reset_group', 'ui.config.reset_all', 'ui.mods.import_selection', 'ui.mods.export_selection')), 'the four, in the picture\'s order'
assert 'showDev' in left and 'button' not in left and 'return { tools, left,' in page
tab = open(os.path.join(HERE, 'static/js/pages/config.js'), encoding='utf-8').read()
wiz = open(os.path.join(HERE, 'static/js/build/view.js'), encoding='utf-8').read()
assert 'part.tools)' in tab[tab.index("class: 'wiz-head'"):tab.index("class: 'wiz-pages'")] and "staticPoint(next, 'config.next')" in tab
# (R7, 15 Dec 2026) the wizard's Config step mounts config.next too, but only on a PC card with a pcapp module of version 2+
# (whose Next goes on to Review through ctx.next); otherwise the wizard's own Next stays (test_editions checks the gate)
assert 'head.append(parts[s.id].tools)' in wiz and 'p.tools.hidden = x.id !== step' in wiz and wiz.count("'config.next'") == 1 and "((pcModule() || {}).version || 0) >= 2" in wiz
assert "'config.next'" in open(os.path.join(HERE, 'static/js/pcpoints.js'), encoding='utf-8').read().split('export const POINTS')[1].split('\n')[0]
assert not [r for r in rows if r['key'] == 'backup'] and not [k for k in W if k.startswith('ui.config.row.backup.')]
css = open(os.path.join(HERE, 'static/css/builder.css'), encoding='utf-8').read()
assert re.search(r'\.btn-gold \{ background: var\(--gold-ac\)', css) and '.cfg-tools {' in css
print('OK')
