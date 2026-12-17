// Config (10 Dec 2026, cfg2): one page for every setting the image or the game can take, drawn as concept B ("Modern settings") of the 25 Nov
// options-menu mockup, the layout the owner agreed: a top window (Settings, a search box, Base | Definitive | Custom), a window of category
// tabs, a window of rows under cyan sub-headings (each row: its name and tags, a dim line, the control beside or under it: a choice box,
// a game slider with its value, or a toggle slider On / Off) and a window of key hints. The windows are the game's own (frame, body,
// slider, cursor box, text font) when the theme generator has cut them from the player's S3 disc (sf3theme.js, GET /theme/manifest.json);
// without it the same markup keeps the builder's plain look (the class `sf3` is off).
// The ONE addition to B: a window under the rows with the selected row's "What it does", "During play" and "Comes from" (as concepts A and
// C have their description window).
//
// Base | Definitive | Custom (the owner, 10 Dec): three whole choices for the Config rows (the PC's own machine rows are left alone). Base is the
// original game's behaviour, Definitive what the chosen template starts with, Custom the player's own selection, kept (ticks and values) while
// Base or Definitive is shown; a change to any row switches to Custom (store.setConfigPreset, store.touchConfigPreset).
//
// The rows are data (catalog.config, from data/config_rows.json): a row is a Features or Menu item (its toggle is the same switch as in the
// Mods tree; its Options, the item's `settings`, are indented sub-rows and are store.setSetting), one of the PC's own settings (kind pc,
// shown on PC only) or a Preset row. A menu row's value on the Saturn is the game's own ("Set in the game's Options"); on PC, and for the
// PC's own rows, the value is kept in store.configValues. An item still In development shows so and can't be ticked (U1) unless the
// Developer Template box is on; "Show in development" only shows or hides those rows. The rows of a PC-only group are mounted from the
// config.pc point (pcpoints.js); a module that draws into it owns those rows. Window Colour, Brightness and Transparency and Message Shadow
// change the page's windows live (on the Saturn they are a preview kept in this browser only: the game keeps its own setting).
//
// A row that differs from what the template starts with shows a D at its end (tooltip Default): back to the default.
// Keys, as the hints say: Up / Down row, Left / Right change, Q / E category, / search, Y the row's default.

import { h, clear, pref, toast, confirmBox } from '../dom.js';
import { store } from '../store.js';
import { t } from '../wording.js';
import { isPC } from '../platform.js';
import { point } from '../pcpoints.js';
import { sf3 } from './sf3theme.js';
import { itemText } from './common.js';

const cfg = () => (store.catalog && store.catalog.config) || { cats: [], rows: [] };
const rowT = (r, f) => t('ui.config.row.' + r.key + '.' + f);
const itemOf = r => (r.item && store.item(r.item)) || null;
const label = r => (itemOf(r) && !r.own_label ? itemOf(r).name : rowT(r, 'label'));
const help = r => rowT(r, 'help');
const catName = id => t('ui.config.cat.' + id);
const groupName = id => t('ui.config.group.' + id);
const oneSetting = r => (r.setting && itemOf(r) && (itemOf(r).settings || []).find(s => s.id === r.setting)) || null;
const settingsOf = r => ((itemOf(r) && itemOf(r).settings) || []).filter(s => s.id !== r.setting);
// (10 Dec 2026, the owner's PC rule of 25 Nov: the PC's in-game menu holds every option the program can change safely during play) `game` is the Saturn flag only
// (1: the row has an in-game options row on the Saturn when its item is in the build). The PC's flag is derived, never stored, from pcapp's plan (CONTRACT "plan", IA2):
// plan.classes = { switches: {SWITCH: 'Live' | 'On load' | 'New game'}, items: {item: class of its strictest switch}, free: ['On load', 'Live'] | null }.
// In the PC's in-game menu: the original game's option rows (`orig`, the original options menu's rows: X018's OP_BYTE rows), the PC's own rows (kind 'pc'), and a mod row
// only when its item's strictest class is in `free` (every switch it sets must change during play). start_switch never decides it (CFG_START_* are New game by nature).
// With classes null (the program can't list its switches) or absent, a mod row has no chip
const pcGameFlag = r => {
  if (r.kind === 'pc' || r.orig) return true;
  const c = store.plan && store.plan.classes;
  return !!(r.item && c && Array.isArray(c.free) && c.items && c.free.includes(c.items[r.item]));
};
const gameFlag = r => (isPC() ? pcGameFlag(r) : !!r.game);
// the rows of this platform: the PC's own rows only on PC, the Saturn's (`saturn_only`: the four sound rows the PC's volume sliders cover) only there
// (14 Dec 2026) a developer item's row only with "Show developer items" on, as in the Mods tree
// (14 Dec 2026) "Show in Mods" only for an item the Mods tree shows: an item with a Config row is there only in System or Sync, or while In development
// (build/mods.js onConfig); the Menu items are hidden there
const inModsTree = m => !m.hidden && (['System', 'Sync'].includes((m.category || [])[0]) || m.status === 'planned');
const rowsHere = () => cfg().rows.filter(r => (isPC() ? !r.saturn_only : !r.pc_only) && !(itemOf(r) && itemOf(r).developer && !store.showDeveloper()));
// a list's choices here: `pc_n` the PC's (Sound Channel without Mute, which Master Volume covers)
const nOf = r => (isPC() && r.pc_n) || r.n;
// (12 Dec 2026) an own row of an item that is off (a scenario's colour with Scenario Colours off): shown greyed, its value kept
const gateOff = r => !!r.gate && !store.isOn(r.gate);
// "In development": a planned item (built-in ones are not), a PC row that is planned, or a row the PC doesn't have yet
const isDev = r => (r.item ? (itemOf(r) || {}).status === 'planned' && !(itemOf(r) || {}).built_in : r.status === 'planned' || (isPC() && !!r.pc_later));
const rowOn = r => (r.item ? store.isOn(r.item) : true);
// the rows that change the page's own windows live; on the Saturn they are a preview (the game keeps its own value)
const LOOK_KEYS = ['win_colour', 'win_bright', 'win_trans', 'msg_shadow'];
const LOOK_FIELD = { win_colour: 'colour', win_bright: 'brightness', win_trans: 'transparency' };
const isLook = r => LOOK_KEYS.includes(r.key);
const previewOnly = r => isLook(r) && r.kind === 'menu' && !isPC() && !r.start_switch;      // (a look row with a start value is a real value on the Saturn too since CF1)
// (CF1, 10 Dec 2026) a menu row has a value of its own: on PC always, on the Saturn when it has a start switch (the value a new game starts with)
const ownValue = r => r.kind === 'pc' || r.kind === 'own' || (r.kind === 'menu' && (isPC() || !!r.start_switch || isLook(r)));
const preview = () => pref.get('cfgLook', {});
const valueOf = r => {
  const v = previewOnly(r) ? (r.key in preview() ? preview()[r.key] : r.d) : r.key in store.configValues ? store.configValues[r.key] : r.d;
  return r.t === 'list' && !(Number(v) < nOf(r)) ? r.d : v;      // (a choice this platform doesn't have)
};
const rowByKey = k => cfg().rows.find(r => r.key === k);
const lookNow = () => ({ colour: Number(valueOf(rowByKey('win_colour'))), brightness: Number(valueOf(rowByKey('win_bright'))), transparency: Number(valueOf(rowByKey('win_trans'))) });
const shadowOn = () => valueOf(rowByKey('msg_shadow')) !== false;
const T = (s, cls) => h('span', { class: 't' + (cls ? ' ' + cls : '') }, s);

let selKey = null;
let mounts = 0;        // the page is mounted twice (the wizard's Config step and the PC's Config tab): ids stay unique

// ---- the game's pieces: slider (track and knob), cursor box
const slider = (w, f) => h('span', { class: 'sl', style: { width: w + 'px' } }, h('i', { class: 'tr' }), h('i', { class: 'kn', style: { left: Math.floor((w - 17) * Math.max(0, Math.min(1, f))) + 'px' } }));
const cursor = still => [h('span', { class: 'hl' + (still ? ' still' : '') }, h('b')), h('span', { class: 'cur' + (still ? ' still' : '') }, h('b', null, h('i'), h('i')))];
const win = (id, cls, ...kids) => h('div', { class: 'win' + (cls ? ' ' + cls : ''), id }, h('i', { class: 'bd' }), kids);

export function mountConfig(page) {
  const uid = 'cfg' + (++mounts);
  const showDev = h('input', { type: 'checkbox', checked: pref.get('cfgShowDev', true) });
  const search = h('input', { type: 'search', placeholder: t('ui.config.b_search'), 'aria-label': t('ui.config.b_search'), autocomplete: 'off', spellcheck: 'false' });
  const topBox = h('div', { class: 'seg', role: 'group', 'aria-label': t('ui.config.b_choice') });
  const rail = h('div', { class: 'rail-l', role: 'tablist', 'aria-label': t('ui.config.groups'), 'aria-orientation': 'vertical' });
  const rowsEl = h('div', { class: 'rows', role: 'list', 'aria-label': t('ui.nav.config') });
  const details = h('div', { class: 'detail-l', 'aria-live': 'polite' });
  const hints = h('div', { class: 'hints-l' });
  const app = h('div', { class: 'cfgb-app' },
    win(uid + '-top', 'b-top', h('span', { class: 'ttl' }, T(t('ui.config.b_title'), 'c-w')), h('label', { class: 'sf' }, search), topBox),
    h('div', { class: 'cfgb-body' }, win(uid + '-rail', 'b-rail', rail), win(uid + '-main', 'b-main', rowsEl)),
    win(uid + '-detail', 'b-detail', details),
    win(uid + '-hints', 'b-hints', hints));
  const root = h('div', { class: 'cfgb' }, app);
  page.append(root);

  let group = pref.get('cfgGroup', 'text');     // a cat id
  let lastGroup = group === 'preset' ? 'text' : group;      // the group "Reset" in the Preset group acts on: the one you came from

  const visible = (r, q) => (showDev.checked || !isDev(r)) && (!q || (label(r) + ' ' + help(r) + ' ' + groupName(r.group) + ' ' + catName(r.cat)).toLowerCase().includes(q));
  const inGroup = (r, g) => r.cat === g;

  // ---- values and ticks
  const tickState = r => {
    const m = itemOf(r);
    if (!m || r.kind === 'pc') return null;
    if (store.isCore(m.id) || store.isBuiltIn(m.id)) return null;                  // always on, nothing to tick (the row shows its Options)
    const auto = store.isAutoFramework(m.id);
    const away = store.why(m.id) || store.notLinked(m.id) || !store.accepts() || !!store.autoOff(m.id);
    const blocked = store.isPlannedBlocked(m.id);
    return { on: store.isOn(m.id), disabled: store.isLocked(m.id) || !!away || blocked, away: !!away, auto, blocked,
             tip: blocked ? t('ui.mods.in_development_tip') : auto ? t('ui.mods.automatic_auto', { auto: store.autoReason(m.id) }) : away ? (store.why(m.id) || '') : r.kind === 'menu' ? t('ui.config.on_menu_tip') : '' };
  };
  const choiceLabel = (r, i) => t('ui.config.row.' + r.key + '.choice.' + i);
  function setValue(r, v) {
    if (previewOnly(r)) { pref.set('cfgLook', Object.assign({}, preview(), { [r.key]: v })); render(); } else store.setConfigValue(r.key, v);
  }
  // a row is "modified" when it differs from what the template starts with (the Reset button shows then)
  function modified(r) {
    if (r.kind === 'preset') return false;
    if (r.item) {
      const m = itemOf(r), p = store.templateItem();
      if (!m || !p) return false;
      if (store.modSettings[m.id] && Object.keys(store.modSettings[m.id]).some(k => { const s = (m.settings || []).find(x => x.id === k); return s && store.modSettings[m.id][k] !== s.default; })) return true;
      if (!(store.isLocked(m.id) || store.isBuiltIn(m.id) || store.isCore(m.id))) {
        const want = store.isOptionalCore(m.id) ? true : (p.defaults || []).includes(m.id);
        if (store.isOn(m.id) !== want && !store.isPlannedBlocked(m.id)) return true;
      }
    }
    return !!r.t && (previewOnly(r) ? r.key in preview() && preview()[r.key] !== r.d : r.key in store.configValues && store.configValues[r.key] !== r.d);
  }
  function resetRow(r) {
    if (r.kind === 'preset') return;
    store.resetRows(r.item ? [r.item] : [], r.t ? [r.key] : []);
    if (previewOnly(r)) { const p = preview(); delete p[r.key]; pref.set('cfgLook', p); }
    render();
  }

  // ---- controls: the game's slider with On / Off, the game's slider with a value, a choice box
  function toggleEl({ on, disabled, name, tip, onSet, fk }) {
    return h('button', { class: 'tg', type: 'button', role: 'switch', 'aria-checked': String(!!on), 'aria-label': name, title: tip || undefined, disabled: disabled || undefined, dataset: { fk },
      onclick: e => { e.stopPropagation(); onSet(!on); } }, slider(32, on ? 1 : 0), T(on ? t('ui.config.on') : t('ui.common.off'), disabled ? 'c-d' : 'c-w'));
  }
  function choiceEl({ options, cur, disabled, name, onSet, fk }) {
    const now = options.find(o => String(o.value) === String(cur)) || options[0];
    return h('span', { class: 'dd' + (disabled ? ' off' : ''), onclick: e => e.stopPropagation() }, T(now ? now.label : '', disabled ? 'c-d' : 'c-w'), T('↓', 'c-y arrow'),
      h('select', { 'aria-label': name, disabled: disabled || undefined, dataset: { fk }, onchange: e => onSet(options[e.target.selectedIndex].value) },
        options.map(o => h('option', { value: String(o.value), selected: String(o.value) === String(cur) }, o.label))));
  }
  function rangeEl({ lo, hi, step, cur, unit, disabled, name, onLive, onSet, fk }) {
    const W = 96, frac = v => (hi > lo ? (v - lo) / (hi - lo) : 0);
    const val = T(String(cur) + (unit || ''), disabled ? 'c-d' : 'c-w');
    const sl = slider(W, frac(cur));
    const inp = h('input', { type: 'range', min: lo, max: hi, step, value: cur, disabled: disabled || undefined, 'aria-label': name, dataset: { fk },
      onclick: e => e.stopPropagation(),
      oninput: e => { const v = Number(e.target.value); sl.querySelector('.kn').style.left = Math.floor((W - 17) * frac(v)) + 'px'; val.textContent = v + (unit || ''); if (onLive) onLive(v); },
      onchange: e => onSet(Number(e.target.value)) });
    return [h('span', { class: 'rg' }, sl, inp), h('span', { class: 'val' }, val)];
  }
  function numberEl({ cur, lo, hi, disabled, name, onSet, fk }) {
    return h('input', { class: 'num', type: 'number', value: cur ?? '', min: lo, max: hi, disabled: disabled || undefined, 'aria-label': name, dataset: { fk }, onclick: e => e.stopPropagation(),
      onchange: e => onSet(e.target.value === '' ? null : Number(e.target.value)) });
  }
  const textBtn = (text, onclick, fk) => h('button', { class: 'txb', type: 'button', dataset: { fk }, onclick: e => { e.stopPropagation(); onclick(); } }, T(text, 'c-h'));

  // the row's own value (menu rows on PC, the PC's rows, the window-look rows); null for an action
  function valueControl(r, off) {
    const cur = valueOf(r), name = label(r), set = x => setValue(r, x);
    if (r.t === 'toggle') return toggleEl({ on: cur === true, disabled: off, name, onSet: set, fk: r.key + ':v' });
    if (r.t === 'list' && r.pair) return pairControl(r, Number(cur), off, set);
    if (r.t === 'list') return choiceEl({ options: Array.from({ length: nOf(r) }, (_, i) => ({ value: i, label: choiceLabel(r, i) })), cur: Number(cur), disabled: off, name, onSet: v => set(Number(v)), fk: r.key + ':v' });
    if (r.t === 'slider') {
      const [lo, hi, st, unit] = r.range;
      return rangeEl({ lo, hi, step: st, cur: Number(cur), unit, disabled: off, name, fk: r.key + ':v', onSet: set,
        onLive: LOOK_FIELD[r.key] ? v => sf3.setLook(Object.assign(lookNow(), { [LOOK_FIELD[r.key]]: v })) : null });
    }
    if (r.t === 'action') return textBtn(t('ui.config.open'), () => toast(t('ui.config.open_tip')), r.key + ':v');
    return null;
  }
  // a row of two lists (Text Font: the game's font, then its smoothing): `pair` holds the row's values by [first list's choice][second's]; the second's names are the first game font's
  function pairControl(r, cur, off, set) {
    const key = 'ui.config.row.' + r.key, a = Math.max(0, r.pair.findIndex(g => g.includes(cur))), b = Math.max(0, r.pair[a].indexOf(cur));
    return [['font', a, r.pair.map((g, i) => ({ value: i, label: t(key + '.font.' + i) })), v => set(r.pair[v][Math.min(b, r.pair[v].length - 1)])],
      ['look', b, r.pair[a].map((_, i) => ({ value: i, label: choiceLabel(r, r.pair[0][i]) })), v => set(r.pair[a][v])]]
      .map(([id, at, options, onSet]) => h('span', { class: 'vgrp' }, T(t(key + '.' + id), 'c-d'), choiceEl({ options, cur: at, disabled: off, name: t(key + '.' + id), onSet: v => onSet(Number(v)), fk: r.key + ':' + id })));
  }
  // an item's Option: a choice box, a toggle slider (off / on), the game slider for a number with both limits
  function settingControl(m, s, off) {
    const vals = store.modSettings[m.id] || {}, cur = s.id in vals ? vals[s.id] : s.default, set = x => store.setSetting(m.id, s.id, x), fk = m.id + ':' + s.id;
    if (s.type === 'bool') return toggleEl({ on: !!cur, disabled: off, name: s.label, onSet: set, fk });
    if (s.type === 'choice') {
      const vs = s.choices.map(c => String(c.value));
      if (vs.length === 2 && vs.includes('off') && vs.includes('on')) return toggleEl({ on: String(cur) === 'on', disabled: off, name: s.label, onSet: v => set(v ? 'on' : 'off'), fk });
      return choiceEl({ options: s.choices.map(c => ({ value: c.value, label: c.label || String(c.value) })), cur, disabled: off, name: s.label, onSet: set, fk });
    }
    if (s.type === 'int' && s.min != null && s.max != null && s.max - s.min <= 1000) return rangeEl({ lo: s.min, hi: s.max, step: 1, cur: Number(cur ?? s.min), disabled: off, name: s.label, onSet: set, fk });
    if (s.type === 'int' || s.type === 'seed') return numberEl({ cur, lo: s.min, hi: s.max, disabled: off, name: s.label, onSet: set, fk });
    return h('input', { class: 'num txt', value: cur || '', disabled: off || undefined, 'aria-label': s.label, dataset: { fk }, onclick: e => e.stopPropagation(), onchange: e => set(e.target.value) });
  }

  // ---- the banner's actions
  function rowsOfGroup(g) { return rowsHere().filter(r => inGroup(r, g) && r.kind !== 'preset'); }
  async function doReset(rows, all) {
    const name = (store.templateItem() || {}).name || '';
    const ok = all ? await confirmBox(t('ui.config.reset_all_title'), t('ui.config.reset_all_text', { name }), t('ui.config.reset_ok'))
      : await confirmBox(t('ui.config.reset_group_title'), t('ui.config.reset_group_text', { n: rows.length, group: catName(lastGroup), name }), t('ui.config.reset_ok'));
    if (!ok) return;
    const rs = all ? rowsHere().filter(r => r.kind !== 'preset') : rows;
    const ids = [...new Set(rs.filter(r => r.item).map(r => r.item))], keys = rs.filter(r => r.t).map(r => r.key);
    if (all) { pref.set('cfgLook', {}); store.resetTemplateQuiet(ids, keys); }     // the template's own choice, shown as Definitive; the player's Custom is kept
    else store.resetRows(ids, keys);
    if (!all) { const p = preview(); for (const r of rs) delete p[r.key]; pref.set('cfgLook', p); }
    toast(t('ui.config.reset_done'));
    render();
  }
  const groupToReset = () => (group === 'preset' ? lastGroup : group);
  function exportFile() {
    const blob = new Blob([JSON.stringify(store.exportSelection(), null, 1)], { type: 'application/json' });
    const a = h('a', { href: URL.createObjectURL(blob), download: `sf3sync-selection-${store.template}.json` });
    document.body.append(a); a.click(); a.remove(); setTimeout(() => URL.revokeObjectURL(a.href), 2000);
    toast(t('ui.mods.selection_saved_as_a_file_import'));
  }
  const fileInput = h('input', { type: 'file', accept: '.json,application/json', hidden: true, onchange: async e => {
    const f = e.target.files[0]; e.target.value = '';
    if (!f) return;
    try {
      const r = store.importSelection(JSON.parse(await f.text()));
      toast(t('ui.mods.loaded_kept_mods_for_name_dropped', { kept: r.kept, name: store.templateItem().name, dropped_note: (r.dropped ? t('ui.mods.dropped_this_builder_doesn_t_know', { dropped: r.dropped }) : '.') }));
    } catch (err) { toast(err.message || t('ui.mods.that_file_could_not_be_read')); }
  } });
  function presetAction(key) {
    if (key === 'reset_page') doReset(rowsOfGroup(lastGroup), false);
    else doReset(null, true);
  }
  // (CF2, the owner, 12 Dec 2026) the page's actions stand in the banner, spread out in the program's gold; the host puts them there (pages/config.js, build/view.js)
  const tools = h('div', { class: 'cfg-tools' },
    h('button', { class: 'btn btn-gold', type: 'button', dataset: { k: 'cfg-reset-group' }, onclick: () => { const g = groupToReset(); lastGroup = g; doReset(rowsOfGroup(g).filter(r => visible(r, '')), false); } }, t('ui.config.reset_group')),
    h('button', { class: 'btn btn-gold', type: 'button', dataset: { k: 'cfg-reset-all' }, onclick: () => doReset(null, true) }, t('ui.config.reset_all')),
    h('button', { class: 'btn btn-gold', type: 'button', dataset: { k: 'cfg-import' }, onclick: () => fileInput.click() }, t('ui.mods.import_selection')),
    h('button', { class: 'btn btn-gold', type: 'button', dataset: { k: 'cfg-export' }, onclick: exportFile }, t('ui.mods.export_selection')),
    fileInput);
  const left = h('div', { class: 'foot-group' }, h('label', { class: 'check small' }, showDev, t('ui.config.show_in_development')));

  // ---- drawing
  // Base | Definitive | Custom: the highlighted box marks the active choice
  function renderTop() {
    const name = (store.templateItem() || {}).name || '';
    clear(topBox, [['base', 'ui.config.b_base', 'ui.config.b_base_tip'], ['definitive', 'ui.config.b_definitive', 'ui.config.b_definitive_tip'], ['enhanced', 'ui.config.b_enhanced', 'ui.config.b_enhanced_tip'], ['custom', 'ui.config.b_custom', 'ui.config.b_custom_tip']].map(([id, w, tip]) => {
      const on = store.configPreset === id;
      return h('button', { class: 'sb' + (on ? ' on' : ''), type: 'button', 'aria-pressed': String(on), title: t(tip, { name }), dataset: { preset: id, fk: 'preset:' + id },
        onclick: () => { store.setConfigPreset(id); } }, on ? cursor(true) : null, T(t(w), on ? 'c-w' : 'c-d'));
    }));
  }
  function renderRail(q) {
    clear(rail, cfg().cats.map(c => {
      const n = rowsHere().filter(r => inGroup(r, c.id) && visible(r, q)).length;
      const on = group === c.id && !q;
      return h('button', { class: 'rb' + (on ? ' on' : ''), type: 'button', role: 'tab', 'aria-selected': String(on), 'aria-label': catName(c.id) + ', ' + n, dataset: { cat: c.id, fk: 'cat:' + c.id },
        onclick: () => setGroup(c.id) }, on ? cursor() : null, T(catName(c.id), on ? 'c-w' : 'c-l'), h('span', { class: 'rc' }, T(String(n), 'c-d')));
    }));
  }
  function setGroup(id) {
    group = id; if (id !== 'preset') lastGroup = id;
    pref.set('cfgGroup', id); search.value = ''; selKey = null; render();
  }
  function stepGroup(d) {
    const ids = cfg().cats.filter(c => rowsHere().some(r => r.cat === c.id)).map(c => c.id);
    setGroup(ids[(Math.max(0, ids.indexOf(group)) + d + ids.length) % ids.length]);
  }

  // the controls of a row: the item's toggle, then the row's own value; sub-rows hold the item's Options
  function controlsOf(r) {
    const dev = isDev(r), tick = tickState(r), out = [];
    if (r.kind === 'preset') {
      if (r.key === 'preset') out.push(h('span', { class: 'box' }, T((store.templateItem() || {}).name || '', 'c-w')), h('a', { class: 'txb', href: '#build/link' }, T(t('ui.config.change'), 'c-h')));
      else if (r.key === 'bugfix') out.push(T(t('ui.config.always_on'), 'c-d'));
      else out.push(textBtn(t('ui.config.reset'), () => presetAction(r.key), r.key + ':v'));
      return out;
    }
    // a row that is one list (config_rows.json setting): the item's Option, the value setting_off standing for the item switched off (none: an item that is always on)
    const one = oneSetting(r);
    if (one) {
      const fixed = r.setting_off === undefined, on = fixed || store.isOn(r.item), vals = store.modSettings[r.item] || {};
      return choiceEl({ options: one.choices.map(c => ({ value: c.value, label: c.label || String(c.value) })), cur: on ? (one.id in vals ? vals[one.id] : one.default) : r.setting_off,
        disabled: (tick && tick.disabled) || (fixed && !rowOn(r)) || (dev && !store.showDeveloper()), name: label(r), fk: r.item + ':' + one.id,
        onSet: v => setOne(r, one, tick, v) });
    }
    if (tick) out.push(toggleEl({ on: tick.on, disabled: tick.disabled, name: label(r), tip: tick.tip, onSet: v => store.toggle(r.item, v), fk: r.key + ':t' }));
    const vc = ownValue(r) ? valueControl(r, tick ? !tick.on : gateOff(r) || (dev && !store.showDeveloper())) : null;
    // two controls: the item's switch, then the value it starts with (labelled)
    if (vc) out.push(tick ? h('span', { class: 'vgrp' }, T(t(previewOnly(r) ? 'ui.config.b_preview_label' : 'ui.config.b_starts'), 'c-d'), vc) : vc);
    else if (r.kind === 'menu' && !ownValue(r) && !tick) out.push(T(t('ui.config.set_in_game'), 'c-d'));
    else if (r.kind === 'feature' && !tick) out.push(store.why(r.item) && !itemOf(r).core ? T(t('ui.config.not_here'), 'c-d') : T(t('ui.config.always_on'), 'c-d'));
    return out;
  }

  function rowEl(r) {
    const dev = isDev(r), tick = tickState(r), sel = selKey === r.key;
    const dim = r.item ? (tick ? (!tick.on && !r.setting) || tick.away : !rowOn(r)) : dev || gateOff(r);
    const sets = settingsOf(r), off = !rowOn(r) || (dev && !store.showDeveloper());
    const chips = [];
    if (r.pc_only) chips.push(T(t('ui.config.badge_pc'), 'c-pc'));
    if (r.kind !== 'preset' && gameFlag(r)) chips.push(h('span', { class: 'tagw', title: t('ui.config.in_game_tip') }, T(t('ui.config.b_tag_game'), 'c-g')));
    if (dev) chips.push(h('span', { class: 'tagw', title: t('ui.mods.in_development_tip') }, T(t('ui.mods.in_development'), 'c-o')));
    const mod = modified(r);
    const two = (!!tick && ownValue(r) && !!r.t) || !!r.pair;      // the item's switch and the row's own value: the controls go under the text
    const el = h('div', { class: 'br' + (sel ? ' sel' : '') + (dim ? ' dim' : '') + (two ? ' two' : ''), role: 'listitem', dataset: { key: r.key }, 'aria-current': sel ? 'true' : undefined,
      onclick: () => { selKey = r.key; render(); } },
      sel ? cursor() : null,
      h('div', { class: 'bl' }, T(label(r), dim ? 'c-d' : 'c-w'), chips.length ? h('span', { class: 'chips' }, chips) : null),
      h('div', { class: 'bh' }, T(help(r), 'c-d')),
      h('div', { class: 'bc' }, controlsOf(r)),
      // the D (tooltip Default) of a changed row, in a column of its own that every row keeps: changing a setting never moves it (the owner, 12 Dec 2026)
      h('button', { class: 'rs' + (mod ? ' show' : ''), type: 'button', tabindex: mod ? undefined : '-1', 'aria-hidden': mod ? undefined : 'true', title: t('ui.config.b_default_tip'),
        'aria-label': t('ui.config.b_reset_row', { name: label(r) }), onclick: e => { e.stopPropagation(); resetRow(r); } }, T(t('ui.config.b_default_mark'), 'c-h')));
    // (12 Dec 2026, the owner: "Affects: ... These just need to be one line") `inline`: the item's Off / On Options on one line, each with its short name
    if (r.inline) return [el, h('div', { class: 'br sub two' + (off ? ' dim' : ''), role: 'listitem', dataset: { key: r.key }, onclick: () => { selKey = r.key; render(); } },
      h('div', { class: 'bl' }, T(t('ui.config.affects'), off ? 'c-d' : 'c-w')),
      h('div', { class: 'bc' }, sets.map(s => h('span', { class: 'vgrp' }, T(s.label, 'c-d'), settingControl(itemOf(r), s, off)))))];
    const subs = sets.map(s => h('div', { class: 'br sub' + (off ? ' dim' : ''), role: 'listitem', dataset: { key: r.key, setting: s.id }, onclick: () => { selKey = r.key; render(); } },
      h('div', { class: 'bl' }, T(s.label, off ? 'c-d' : 'c-w')), s.help ? h('div', { class: 'bh' }, T(s.help, 'c-d')) : null, h('div', { class: 'bc' }, settingControl(itemOf(r), s, off))));
    return [el, subs];
  }

  let shownRows = [];
  function renderRows(q) {
    const top = rowsEl.scrollTop;
    const out = [];
    shownRows = [];
    const cats = q ? cfg().cats : cfg().cats.filter(c => c.id === group);
    let any = false, pcRuns = 0;
    for (const c of cats) {
      const crows = rowsHere().filter(r => r.cat === c.id && visible(r, q));
      for (const g of [...new Set(crows.map(r => r.group))]) {
        const gr = crows.filter(r => r.group === g);
        out.push(h('div', { class: 'bg', role: 'presentation' }, T(q ? catName(c.id) + ' / ' + groupName(g) : groupName(g), 'c-h')));
        // PC: the PC's own rows of a group come from the config.pc point; a module that draws there owns them. One point for each run of such rows, where
        // they stand among the others (the owner's order, 12 Dec 2026)
        for (let i = 0; i < gr.length; i++) {
          const r = gr[i], pcRows = [];
          if (isPC() && r.pc_only) while (i < gr.length && gr[i].pc_only) pcRows.push(gr[i++]);
          any = true;
          if (!pcRows.length) { shownRows.push(r); out.push(rowEl(r)); continue; }
          i--;
          const mp = point('config.pc', { first: !pcRuns++, group: { id: g, name: groupName(g) }, rows: pcRows.map(r => ({ key: r.key, label: label(r), help: help(r), t: r.t, d: r.d, range: r.range, n: r.n })),
            values: store.configValues, setValue: (k, v) => store.setConfigValue(k, v),
            selected: selKey, select: k => { selKey = k; render(); } });         // (the row the page's cursor is on, and a way to move it: the module marks it in its own markup)
          shownRows.push(...pcRows);             // the rows a module draws are shown rows too (keyboard navigation, the details window), in the order they are drawn
          if (mp.childElementCount) out.push(mp); else out.push(pcRows.map(x => rowEl(x)));
        }
      }
    }
    if (q) out.unshift(h('div', { class: 'bq' }, T(t('ui.config.b_results', { n: shownRows.length, q: search.value.trim() }), 'c-h')));
    if (!any) out.push(h('div', { class: 'bq' }, T(t('ui.common.nothing_matches'), 'c-d')));
    if (shownRows.length && !shownRows.some(r => r.key === selKey)) { selKey = shownRows[0].key; return renderRows(q); }      // the cursor is on a row from the start
    clear(rowsEl, out);
    rowsEl.scrollTop = top;
  }

  const selRow = () => shownRows.find(r => r.key === selKey) || shownRows[0] || null;
  function renderDetails() {
    const r = selRow();
    if (!r) return clear(details);
    const m = itemOf(r), dev = isDev(r), flag = gameFlag(r);
    // (17 Dec 2026, PC Native) the item's description as the page shows it: on a PC card the PC's own text when it has one (common.js itemText)
    const mdesc = m ? itemText(m, 'description') : '';
    const desc0 = r.more ? rowT(r, 'more') : mdesc ? mdesc.split('\n\n').slice(0, r.paras || 1).join('\n\n') : '';
    const desc = desc0 === help(r) ? [] : desc0.split('\n').filter(l => l.trim());      // every line: a list in a description has one per entry
    const during = flag ? (isPC() ? t('ui.config.during_game_pc') : t('ui.config.during_game_saturn'))
      : r.kind === 'preset' ? t('ui.config.during_preset') : r.kind === 'own' ? t('ui.config.during_own') : isPC() ? t('ui.config.during_before_pc') : t('ui.config.during_fixed_saturn');
    const def = r.t && r.d != null && !r.placeholder_default && (isPC() || r.kind === 'pc' || r.kind === 'own' || r.start_switch) && r.kind !== 'preset'
      ? t('ui.config.default_in', { name: (store.templateItem() || {}).name, value: r.t === 'list' ? choiceLabel(r, r.d) : r.t === 'toggle' ? (r.d ? t('ui.config.on') : t('ui.common.off')) : String(r.d) + ((r.range && r.range[3]) || '') }) : '';
    const idx = shownRows.indexOf(r) + 1;
    clear(details,
      h('div', { class: 'dt' }, T(label(r), 'c-w')),
      dev ? h('div', { class: 'dp' }, T(t('ui.modinfo.in_development_text'), 'c-o')) : null,
      h('div', { class: 'dh' }, T(t('ui.config.h_what'), 'c-h')), h('div', { class: 'dp' }, T(help(r), 'c-w'), desc.length ? [' ', T(desc[0], 'c-d')] : null), desc.slice(1).map(l => h('div', { class: 'dp' }, T(l, 'c-d'))),
      r.kind === 'preset' ? null : [h('div', { class: 'dh' }, T(t('ui.config.h_during'), 'c-h')), h('div', { class: 'dp' }, T(during, 'c-w'))],
      r.kind === 'menu' && !isPC() && !previewOnly(r) ? h('div', { class: 'dp' }, T(t(r.start_switch ? 'ui.config.value_help_start' : 'ui.config.value_help_saturn'), 'c-d')) : null,
      previewOnly(r) ? h('div', { class: 'dp' }, T(t('ui.config.b_preview'), 'c-d')) : null,
      def ? h('div', { class: 'dp' }, T(def, 'c-d')) : null,
      h('div', { class: 'dh' }, T(t('ui.config.h_from'), 'c-h')),
      m ? h('div', { class: 'dp' }, T(m.name, 'c-w'), inModsTree(m) ? [' ', h('a', { class: 'txb', href: '#build/mods/' + m.id, onclick: () => store.select({ type: 'item', id: m.id }) }, T(t('ui.config.show_in_mods'), 'c-y'))] : null)
        : h('div', { class: 'dp' }, T(r.kind === 'pc' ? t('ui.config.from_pc') : r.kind === 'own' ? t('ui.config.from_own') : t('ui.config.from_preset'), 'c-w')),
      h('div', { class: 'dp pos' }, T(t('ui.config.b_pos', { group: groupName(r.group), n: idx, total: shownRows.length }), 'c-d')));
  }
  function renderHints() {
    clear(hints, [['Q E', 'b_hint_cat'], ['Up Down', 'b_hint_move'], ['Left Right', 'b_hint_change'], ['Y', 'b_hint_reset'], ['/', 'b_hint_search']]
      .map(([k, w]) => h('span', { class: 'hint' }, T(k, 'c-y'), T(t('ui.config.' + w), 'c-w'))));
  }

  // the layout is drawn in game pixels: the whole app is scaled by whole device pixels (as the mockup does) while the game's windows are on
  const pick = (v, max) => { const d = window.devicePixelRatio || 1, k = Math.floor(Math.min(v, max) * d + 1e-6); return (k < 1 ? 1 : k) / d; };
  function layout() {
    const w = root.clientWidth;
    if (!w) return;
    const themed = root.classList.contains('sf3');
    const bw = Math.min(w, 1180), s = themed ? pick(Math.min(2, bw / 300), 2) : 1, gb = Math.floor(bw / s);
    app.style.zoom = s === 1 ? '' : String(s);
    // (10 Dec 2026) k = device pixels a game pixel: the font's outlines and the frame and slider pictures are made for exactly that scale (sf3.scaled)
    if (themed) {
      const sc = sf3.scaled(Math.round(s * (window.devicePixelRatio || 1)));
      for (const [v, x] of [['--sf3-font', sc.font], ['--sf3-frame', sc.frame], ['--sf3-slice', sc.slice], ['--sf3-track', sc.track], ['--sf3-track-slice', sc.trackSlice]]) root.style.setProperty(v, x);
    }
    app.style.width = themed ? gb + 'px' : '';
    app.style.marginLeft = themed ? Math.max(0, Math.floor((w / s - gb) / 2)) + 'px' : '';
    app.classList.toggle('narrow', bw < (themed ? 760 : 700));
  }
  new ResizeObserver(layout).observe(root);

  function render() {
    if (!store.catalog) return;
    const focus = document.activeElement && root.contains(document.activeElement) ? document.activeElement.dataset.fk : null;
    const q = search.value.trim().toLowerCase();
    if (!cfg().cats.some(c => c.id === group)) group = 'text';
    root.classList.toggle('sf3', sf3.ready);
    root.classList.toggle('pending', !sf3.settled);
    root.classList.toggle('noshadow', !shadowOn());
    if (sf3.ready) sf3.setLook(lookNow());
    renderTop(); renderRail(q); renderRows(q); renderDetails(); renderHints(); layout();
    if (focus) { const el = [...root.querySelectorAll('[data-fk]')].find(e => e.dataset.fk === focus); if (el) el.focus({ preventScroll: true }); }
  }

  // ---- keys (the hints): Up / Down row, Left / Right change, Q / E category, / search, Y reset the row
  // (13 Dec 2026, review) a one-list row's value: its off value (setting_off) switches the item off, any other on with that value
  function setOne(r, one, tick, v) {
    if (tick && r.setting_off !== undefined && String(v) === String(r.setting_off)) { if (store.isOn(r.item)) store.toggle(r.item, false); return; }
    if (tick && !store.isOn(r.item)) store.toggle(r.item, true);
    store.setSetting(r.item, one.id, v);
  }
  function bump(r, d) {
    const tick = tickState(r), dev = isDev(r), one = oneSetting(r);
    if (one) {                      // (13 Dec 2026, review) Left / Right step a one-list row's choices, as its list shows them
      const fixed = r.setting_off === undefined;
      if ((tick && tick.disabled) || (fixed && !rowOn(r)) || (dev && !store.showDeveloper())) return;
      const vals = store.modSettings[r.item] || {}, cur = fixed || store.isOn(r.item) ? (one.id in vals ? vals[one.id] : one.default) : r.setting_off;
      const vs = one.choices.map(c => c.value), i = vs.findIndex(x => String(x) === String(cur));
      const j = Math.max(0, Math.min(vs.length - 1, (i < 0 ? 0 : i) + d));
      if (j !== i) setOne(r, one, tick, vs[j]);
      return;
    }
    if (tick) { if (!tick.disabled) store.toggle(r.item, d > 0); return; }
    if (!r.t || r.kind === 'preset' || (dev && !store.showDeveloper()) || !ownValue(r) || gateOff(r)) return;
    const cur = valueOf(r);
    if (r.t === 'toggle') setValue(r, d > 0);
    else if (r.t === 'list') setValue(r, Math.max(0, Math.min(nOf(r) - 1, Number(cur) + d)));
    else if (r.t === 'slider') setValue(r, Math.max(r.range[0], Math.min(r.range[1], Number(cur) + d * r.range[2])));
  }
  document.addEventListener('keydown', e => {
    if (!root.isConnected || !root.offsetParent || e.ctrlKey || e.metaKey || e.altKey || !store.catalog) return;
    const tg = e.target, tag = tg.tagName;
    if (tg === search) { if (e.key === 'Escape') { search.value = ''; search.blur(); render(); } else if (e.key === 'Enter' || e.key === 'ArrowDown') { e.preventDefault(); search.blur(); } return; }
    if (tag === 'TEXTAREA' || tag === 'SELECT' || (tag === 'INPUT' && tg.type !== 'range' && tg.type !== 'checkbox') || document.querySelector('dialog[open], .modal:not([hidden])')) return;
    const k = e.key, r = selRow(), i = shownRows.indexOf(r);
    if (k === '/') { e.preventDefault(); search.focus(); return; }
    if (tag === 'INPUT' && tg.type === 'range' && (k === 'ArrowLeft' || k === 'ArrowRight')) return;       // the slider's own keys
    if (k === 'q' || k === 'Q' || k === 'PageUp') { e.preventDefault(); stepGroup(-1); }
    else if (k === 'e' || k === 'E' || k === 'PageDown') { e.preventDefault(); stepGroup(1); }
    else if (k === 'ArrowDown' || k === 'ArrowUp') {
      if (!shownRows.length) return;
      e.preventDefault(); selKey = shownRows[Math.max(0, Math.min(shownRows.length - 1, (i < 0 ? 0 : i) + (k === 'ArrowDown' ? 1 : -1)))].key; render();
      const el = rowsEl.querySelector('.br.sel'); if (el) el.scrollIntoView({ block: 'nearest' });
    } else if ((k === 'ArrowLeft' || k === 'ArrowRight') && r) { e.preventDefault(); bump(r, k === 'ArrowRight' ? 1 : -1); }
    else if ((k === 'y' || k === 'Y') && r) { e.preventDefault(); resetRow(r); }
  });

  // the controls inside the rows are redrawn when something they show changes; the search box and the checkbox stay as they are
  ['catalog', 'selection', 'plan', 'developer', 'discs', 'platform', 'config'].forEach(ev => store.on(ev, render));
  store.on('discs', () => sf3.load(true));
  sf3.onChange(render);
  search.addEventListener('input', () => { render(); });
  showDev.addEventListener('change', () => { pref.set('cfgShowDev', showDev.checked); render(); });
  render();
  sf3.load();
  return { tools, left, onShow: () => { sf3.load(); render(); } };
}
