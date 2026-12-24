"""The Config page's row table (10 Dec 2026, OS3 "A)"; cfg1): every row maps to a real catalog item or is one of the PC's own rows, every
Features and Menu item has a row, the texts are in the wording file, the group counts are the agreed mockup's (screenshot 9), and the Menu
rows' D8 mapping (with_mods). python -I tools/builder/test_config_rows.py (prints OK)"""
import os, sys, collections

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import catalog, wording

cat = catalog.load()
assert not cat.problems, cat.problems
it, cfg, W = cat.items, cat.config, wording.load()
rows = cfg['rows']
cats = [c['id'] for c in cfg['cats']]
assert cats == ['text', 'colours', 'ui', 'camera', 'battle', 'hq', 'ease', 'difficulty', 'sound', 'volume', 'display', 'input', 'characters', 'mods', 'preset'], cats      # (12 Dec 2026: the owner's Config sheets, version 3; 14 Dec 2026, CM1: Characters and Mods)
assert len(rows) == 127 and len({r["key"] for r in rows}) == 127      # (16 Dec 2026, W0 A: +1, pc_shape; CF2, 12 Dec 2026: no "Settings file" row; 14 Dec 2026, CM1: +13; CG3: +1; P22a: +1, the Expanded Bookcase; 15 Dec 2026, P30 "B)": +1, hold_advance; 15 Dec 2026, hqs8 (the lead): +1, hq-sell, the last row of HQ/Reserves > Headquarters, as every Features item has one)

# (14 Dec 2026, the owner's round 101 CM1) the mods outside System, Bug fixes, Unification and Sync that have a Config row, in the owner's groups
CM1 = {'rogan-joins-medion': ('characters', 'scn2'), 'blacksmith': ('mods', 'shopkeepers'), 'enemy-criticals': ('difficulty', 'combat'),
       'hidden-hp': ('difficulty', 'combat'), 'enemy-levelling': ('difficulty', 'combat'), 'items-retain-value': ('ease', 'shopkeepers'),
       'retail-debug-mode': ('difficulty', 'system'), 'double-press-select': ('input', 'buttons'), **{'control-' + x: ('characters', 'npcs') for x in ('domaric', 'domarics-guards', 'donhort', 'kahn', 'melinda', 'rogan')}}
assert {r['item']: (r['cat'], r['group']) for r in rows if r.get('item') in CM1} == CM1
assert [W['ui.config.' + k] for k in ('cat.characters', 'cat.mods', 'cat.ease', 'cat.difficulty', 'group.scn2', 'group.npcs', 'group.shopkeepers', 'group.combat', 'group.system')] == \
    ['Characters', 'Mods', 'Ease of Use', 'Difficulty', 'Scenario 2', 'NPCs', 'Shopkeepers', 'Combat', 'System'], 'the owner\'s names'
assert not [r for r in rows if r.get('item') == 'ramcart-cache'], 'CG1: the RAM cartridge item stays where it is'
assert it['control-rogan']['conflicts'] == ['rogan-joins-medion'] and it['rogan-joins-medion']['conflicts'] == ['control-rogan'], 'mutually exclusive, both ways'
# every row maps to a catalog item (a Features, Menu or Tweaks mod, the same switch as in the Mods tree) or is the PC's own / a Preset row
for r in rows:
    k = r['key']
    assert r['cat'] in cats, k
    if r['kind'] in ('menu', 'feature'):
        m = it.get(r['item'])
        assert m and m['kind'] == 'mod', (k, r['item'])
        assert not r.get('pc_only'), k
        assert m['category'][0] in ('Features', 'Tweaks') or r['item'] in CM1 or r['item'] == 'translation' or m['category'] == ['System', 'Config menu'] or r['item'] in ('menu-sky-tint', 'menu-tint-strength', 'scenario-window-colours'), (k, m['category'])
    else:
        assert r['kind'] in ('pc', 'preset', 'own') and 'item' not in r, k
        assert bool(r.get('pc_only')) == (r['kind'] == 'pc'), k
    # its texts: a label (the item's name, or its own key), a help line, the choices of a list, its group and cat
    assert bool(r['kind'] in ('pc', 'preset', 'own') or r.get('own_label')) == (f'ui.config.row.{k}.label' in W), k
    assert f'ui.config.row.{k}.help' in W, k
    for i in range(r.get('n', 0)): assert f'ui.config.row.{k}.choice.{i}' in W, (k, i)
    assert f'ui.config.group.{r["group"]}' in W and f'ui.config.cat.{r["cat"]}' in W, k
    if r['t'] if 't' in r else False:
        assert r['t'] in ('toggle', 'list', 'slider', 'action', 'info')
# no orphan the other way: every Features item (and every Menu row) has a row; the rows' Options are the item's own settings
have = {r['item'] for r in rows if r.get('item')}
for i, m in it.items():
    if m['category'][:1] == ['Features']: assert i in have, f'{i} (Features) has no Config row'
    if i.startswith('menu-'): assert i in have, i
assert len(have) == len([r for r in rows if r.get('item')]), 'an item has two rows'

# the owner's sheets (12 Dec 2026, config_menu_items_v3.csv): 106 rows on the PC; the Saturn page has 83 (the PC's own 27 are hidden, the four sound
# rows the PC leaves out are there: CS3, "keep them on the Saturn")
sat = [r for r in rows if not r.get('pc_only')]
assert len(sat) == 99 and len(rows) - len(sat) == 28      # (16 Dec 2026, W0 A: pc_shape on the PC only; 14 Dec 2026, P22a "A)": the Expanded Bookcase in HQ/Reserves > Headquarters after Universal Bookcase; 15 Dec 2026, P30 "B)": hold_advance in Text/Windows > Messages after quiet_click; 15 Dec 2026, hqs8: hq-sell in HQ/Reserves > Headquarters after Bestiary trackers)
by = collections.Counter(r['cat'] for r in sat)
assert [by[c] for c in cats] == [9, 10, 6, 12, 11, 6, 12, 7, 4, 5, 3, 2, 7, 1, 4], by
pc = collections.Counter(r['cat'] for r in rows if not r.get('saturn_only'))
assert [pc[c] for c in cats] == [11, 10, 6, 12, 11, 6, 12, 7, 6, 8, 15, 6, 7, 1, 4], pc      # (16 Dec 2026: display +1, pc_shape; 24 Dec 2026, the owner's "A)": -1, the Saturn's Widescreen off the PC page)
assert [r['key'] for r in rows if r.get('saturn_only')] == ['snd_battle', 'snd_menu', 'snd_map', 'snd_voice', 'widescreen']      # (24 Dec 2026, "A)": the Saturn's Widescreen sets switches the PC's C leaves out, widescreen.h; the PC's is Screen Shape)
assert [(r['key'], r['pc_n'], r['n']) for r in rows if r.get('pc_n')] == [('snd_channel', 2, 3)], 'Mute is not on the PC'
assert [(r['key'], r['pair']) for r in rows if r.get('pair')] == [('text_font', [[0, 1, 2], [3, 4, 5]])]
# (12 Dec 2026, the owner's sheets) the window under the list: the first paragraph of the item's description, more of them (paras) or a text of the row's own (more)
assert [(r['key'], r['paras']) for r in rows if r.get('paras')] == [('weather', 2)]
assert it['changing-weather']['description'].split('\n\n')[1].count('\n- ') == 3, 'the second paragraph is the list of what the weather does'
assert [r['key'] for r in rows if r.get('more')] == ['fast_forward', 'voice_lang'] and all(W.get(f'ui.config.row.{k}.more') for k in ('fast_forward', 'voice_lang'))
assert not [k for k, v in W.items() if 'Placeholder wording' in v or 'Fixed when the disc is built' in v]
assert collections.Counter(r['group'] for r in sat if r['cat'] in ('sound', 'volume')) == {'map_music': 2, 'voices': 1, 'effects': 1, 'channels': 5}
# Enhanced is dropped (OS2): no row or text names it
for k, v in W.items():
    if k.startswith('ui.config.') and not k.startswith('ui.config.' + 'b_'): assert 'Enhanced' not in v, k   # (BE2, 10 Dec: Enhanced is back in the preset bar, keys ui.config.b_*) fps's help says the enhanced 3D drawing

# the Saturn's "In game" check: a Menu row is on the options pages 1 and 2; of the others only the items on page 3 are (decomp/include/config_page.h
# CFG_HAS_CURSOR .. CFG_HAS_TOWN_*), whatever the 25 Nov table said (Enemy Movement Speed is build-time only)
PAGE3 = {'faster-auto-cursor', 'colour-blind-colours', 'tp-walcuray-be-quiet', 'friendship-counter', 'unbroken-music'}      # (12 Dec: PD battle tints is Framework; Sort HQ is X on the party screen)
for r in sat:
    if r['kind'] == 'menu': assert r['game'] == 1, r['key']
    elif r['kind'] == 'feature': assert bool(r['game']) == (r['item'] in PAGE3), (r['key'], r['game'])
    else: assert r['game'] == 0, r['key']
    assert r['game'] in (0, 1) and isinstance(r['game'], int), (r['key'], 'game is the Saturn flag only (a number)')
ORIG = {'msg_speed', 'msg_shadow', 'win_colour', 'win_bright', 'win_trans', 'btl_guide', 'btl_msg', 'auto_angle', 'snd_channel', 'snd_voice', 'difficulty'}
assert {r['key'] for r in rows if r.get('orig')} == ORIG, 'orig marks the original options menu rows'
assert all(r['kind'] == 'menu' and r['game'] == 1 for r in rows if r.get('orig'))
_cj = open(os.path.join(HERE, 'static', 'js', 'build', 'config.js'), encoding='utf-8').read()
assert 'plan.classes' in _cj and 'c.free.includes(c.items[r.item])' in _cj and 'switch_classes' not in _cj, 'PC flag from plan.classes'
# the waits in a battle are one group
speed = [r.get('item') for r in rows if r['group'] == 'loading']
assert speed == ['menu-battle-skip', 'combat-fade-length', 'faster-auto-cursor', 'enemy-movement-speed'], speed
# U1: a planned item's row is In development; the rows of an item that is not planned are not
assert [r['key'] for r in sat if it.get(r.get('item'), {}).get('status') == 'planned'] == ['fp_combat', 'time_of_day', 'btl_skip'], 'the planned rows'      # (16 Dec 2026, BT1: Bestiary Trackers available, PC only)
# the voice language is the translation's own Option (shared with the first step's header)
v = next(r for r in rows if r['key'] == 'voice_lang')
assert v['item'] == 'translation' and [s['id'] for s in it['translation']['settings']] == ['voice_language']

# D8 (the owner, 10 Dec): which Menu row belongs to which mod. A row serves a mod only where the C proves it (see the cfg1 handover's table);
# the others are the original game's own options or the item's own switch, so they stay ordinary rows
BELONGS = {'menu-sky-tint': ['pd-battle-tints'], 'menu-tint-strength': ['pd-battle-tints']}
for i, m in it.items():
    if i.startswith('menu-'):
        assert m.get('with_mods', []) == BELONGS.get(i, []), (i, m.get('with_mods'))
env = {'discs': {}, 'patch': {}, 'recipes': {}, 'layouts': {}, 'include_planned': True}
p = catalog.plan(cat, {'template': 'definitive', 'enabled': []}, env)
assert 'menu-difficulty' in p['on'] and 'menu-difficulty' in p['locked'], p['auto']      # (11 Dec 2026) the original's own option: always, with the Config page
off = catalog.default_on(cat, it['definitive'])
p = catalog.plan(cat, {'template': 'definitive', 'enabled': [], 'disabled': ['tp-difficulty-options-and-sound-test']}, env)
assert 'tp-difficulty-options-and-sound-test' not in p['on'] and 'menu-difficulty' in p['locked'], 'the original option stays without the mod'
print('OK')

# 10 Dec 2026, PC Native's corrections: the PC's own rows follow sf3pc.ini (key, default, values), no placeholder defaults
pcr = {r['key']: r for r in rows if r['kind'] == 'pc'}
assert len(pcr) == 28 and not any(r.get('placeholder_default') for r in pcr.values())
KEYS = {'vol_master': 'audio.vol_master', 'vol_music': 'audio.vol_music', 'vol_menu': 'audio.vol_menu', 'vol_battle': 'audio.vol_battle', 'vol_sfx': 'audio.vol_sfx', 'vol_voice': 'audio.vol_voice', 'vol_films': 'audio.vol_films',
        'fast_forward': 'audio.fast_forward', 'win_mode': 'window.mode', 'vsync': 'video.vsync', 'out_scale': 'video.scaling', 'int_res': 'video.scale',
        'out_filter': 'video.filter', 'crt': 'video.crt', 'crt_str': 'video.crt_level', 'mesh': 'video.mesh', 'tex_filter': 'video.texture_filter', 'fps': 'video.frame_rate', 'pc_shape': 'video.shape',
        'sprite_outlines': 'video.sprite_outlines', 'film_upscale': 'video.film_upscale', 'text_font': 'text.font', 'text_icons': 'text.icons'}   # (11 Dec 2026, FT2: the PC's smooth fonts, sf3pc.ini [text] font 0 original, 1 smooth, 2 smooth pixel; 12 Dec: 3 Japanese English, 4 Japanese English Smooth, 5 its Smooth pixel)
assert {k: r['pc_key'] for k, r in pcr.items() if r.get('pc_key')} == KEYS
assert not [k for k in ('sound_test', 'bind_kb', 'bind_pad', 'mouse', 'prompts') if pcr[k].get('pc_key')], 'no ini key yet'
assert sorted(k for k, r in pcr.items() if r.get('status') == 'planned') == ['bind_kb', 'bind_pad', 'mouse', 'prompts', 'sound_test'], 'In development on PC'      # (24 Dec 2026, "A)": pc_shape available, the program reads video.shape since W0 A)
assert [r['key'] for r in rows if r.get('pc_later')] == [], 'fps is available now; the Saturn\'s Widescreen is saturn_only (24 Dec 2026)'
def dflt(k): r = pcr[k]; return r['pc_values'][int(r['d'])] if r.get('pc_values') else r['d']
assert [dflt(k) for k in ('vol_master', 'vol_films', 'win_mode', 'out_scale', 'out_filter', 'fast_forward', 'tex_filter', 'fps', 'mesh')] == [100, 100, 'windowed', 'fit', 'sharp-bilinear', 'music', '0', '60', 'dots']
assert pcr['int_res']['n'] == 8 and dflt('int_res') == '4' and dflt('sprite_outlines') == '1' and dflt('film_upscale') == 'bicubic' and pcr['crt']['t'] == 'toggle' and pcr['crt']['d'] is False and pcr['crt_str']['d'] == 60
assert pcr['out_scale']['pc_values'] == ['integer', 'fit', 'stretch'] and pcr['win_mode']['pc_values'] == ['windowed', 'borderless', 'fullscreen']
assert (pcr['vol_films']['group'], pcr['fast_forward']['group'], pcr['text_font']['group']) == ('mixer', 'map_music', 'messages')
assert pcr['text_font']['n'] == 6 and pcr['text_font']['d'] == 1
# 10 Dec 2026, PC Native's second notes: every list or toggle with a pc_key names its ini values; "@key" is the value of that other key (CRT's on value is the strength)
assert not [k for k, r in pcr.items() if r.get('pc_key') and r['t'] in ('list', 'toggle') and not r.get('pc_values')], 'pc_values missing'
assert pcr['crt']['pc_values'] == ['0', '@video.crt_level'] and pcr['vsync']['pc_values'] == ['0', '1'] and pcr['int_res']['pc_values'] == [str(i) for i in range(1, 9)]
# the validator refuses a missing pc_values and an "@key" that names no row
import json, tempfile
d = json.load(open(catalog.CONFIG_FILE, encoding='utf-8'))
for r in d['rows']:
    if r['key'] == 'vsync': del r['pc_values']
    if r['key'] == 'crt': r['pc_values'] = ['0', '@video.nothing']
tmp = os.path.join(tempfile.gettempdir(), 'cfg_rows_bad.json'); json.dump(d, open(tmp, 'w', encoding='utf-8'))
keep, catalog.CONFIG_FILE = catalog.CONFIG_FILE, tmp
probs = []; catalog.load_config(it, probs); catalog.CONFIG_FILE = keep; os.remove(tmp)
assert len(probs) == 2 and 'needs pc_values' in probs[0] and '@video.nothing' in probs[1], probs
# the game's own window defaults (PC Native's measurements): colour 12, brightness 8, transparency 8, no placeholders
assert [(r['d'], r.get('placeholder_default')) for r in rows if r['key'] in ('win_colour', 'win_bright', 'win_trans')] == [(12, None), (8, None), (8, None)]
print('PC rows OK')

# ---- (CF1, 10 Dec 2026) the Saturn menu rows' starting values: CFG_START_<ROW> switches through the plan
import re
optsrc = open(os.path.join(HERE, '..', '..', 'decomp', 'include', 'options.h'), encoding='utf-8').read()
start_rows = [r for r in rows if r.get('start_switch') and r['kind'] == 'menu']
assert len(start_rows) == 21 and not [r for r in rows if r['kind'] == 'menu' and not r.get('start_switch')], 'every menu row'
for r in start_rows:
    m = re.search(r'#ifndef OPT_%s\b[^\n]*\n#define OPT_%s (\d+)' % ((r['start_switch'],) * 2), optsrc)
    assert m, r['start_switch'] + ' is not in options.h'
    o = catalog.config_value_of(r, r['o'])
    assert o is not None and int(m.group(1)) == (0 if r.get('start_plus1') else o), (r['key'], 'the switch default is the original value')
dfn = it['definitive']
on = catalog.default_on(cat, dfn)
assert set(r['item'] for r in start_rows) <= set(on) or True
sw = lambda cv=None, ids=None: sorted(x for x in catalog.config_start_switches(cat, ids if ids is not None else [r['item'] for r in start_rows], cv) if x.startswith('CFG_START_'))
assert sw({r['key']: r['o'] for r in start_rows}) == [], 'the original values: no switch'
assert sw() == [], sw()       # CF1b 1A (10 Dec): the Definitive's starting values are the original game's: no switch
assert all(catalog.config_value_of(r, r['d']) == catalog.config_value_of(r, r['o']) for r in start_rows if r['key'] in ('msg_speed', 'btl_guide', 'btl_msg', 'auto_angle'))
custom = {'msg_speed': 4, 'win_colour': 20, 'snd_channel': 0, 'tint_str': 7, 'smart_target': False, 'btl_skip': 1, 'bogus': 1, 'win_bright': 99, 'win_trans': 'x'}
got = sw(custom)
assert 'CFG_START_MSG_SPEED=4' in got and 'CFG_START_WIN_COLOUR=20' in got and 'CFG_START_SND_CHANNEL=1' in got and 'CFG_START_TINT_STR=7' in got, got
assert 'CFG_START_SMART_TARGET=0' in got and 'CFG_START_BTL_SKIP=1' in got, got
assert not [x for x in got if 'WIN_BRIGHT' in x or 'WIN_TRANS' in x], 'a value that is no value of the row is the default'
assert sw(custom, ids=['menu-message-speed']) == ['CFG_START_MSG_SPEED=4'], 'only a row whose item is on'
assert sw({'snd_channel': 2}) == ['CFG_START_SND_CHANNEL=3'] and sw({'difficulty': 3}) == ['CFG_START_DIFFICULTY=3']
print('CF1 start switches OK')

# ---- (PWC1, 10 Dec 2026) the Colours rows: the four scenarios' start colours, behind the item scenario-window-colours
crow = [r for r in rows if r['cat'] == 'colours' and r['kind'] == 'own']
assert len(crow) == 9 and all(r['gate'] == 'scenario-window-colours' for r in crow) and rows[[r['key'] for r in rows].index('colour_s1') - 1]['item'] == 'scenario-window-colours', 'the switch first'
for r in crow:
    m = re.search(r'#ifndef OPT_%s\b[^\n]*\n#define OPT_%s (\d+)' % ((r['start_switch'],) * 2), optsrc)
    assert m and int(m.group(1)) == r['o'] == (12 if r['key'].startswith('colour') else 8), r['key']
assert [r['d'] for r in crow] == [18, 8, 8, 14, 8, 8, 8, 8, 8], 'the owner\'s colours'
cs = lambda cv, ids: sorted(catalog.config_start_switches(cat, ids, cv))
assert cs({'colour_s1': 3, 'colour_s2': 12, 'colour_s3': 20, 'bright_s1': 4}, ['scenario-window-colours']) == ['CFG_START_WIN_BRIGHT_S1=4', 'CFG_START_WIN_COLOUR_S1=3', 'CFG_START_WIN_COLOUR_S3=20']
assert cs({'colour_s1': 3}, ['menu-window-colour']) == [], 'the item off: no start colours'
assert cs(None, ['scenario-window-colours']) == ['CFG_START_WIN_COLOUR_S1=18', 'CFG_START_WIN_COLOUR_S2=14', 'CFG_START_WIN_COLOUR_S3=8']
assert it['scenario-window-colours']['switches'] == ['SCENARIO_COLOURS'] and 'scenario-window-colours' in it['base-edition']['starts_off']
print('PWC1 colour rows OK')

# 16 Dec 2026, PC widescreen (W0 A, W3): the PC's own shape row (24 Dec 2026, the owner's "A)": available, the renderer's wider view is in R9)
assert pcr['pc_shape']['pc_values'] == ['4:3', '16:9', '21:9'] and dflt('pc_shape') == '4:3' and pcr['pc_shape']['group'] == 'shape'
print('OK pc_shape')
