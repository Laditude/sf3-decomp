// Config (10 Dec 2026, OS3 "A)"): one page for every setting the image or the game can take, grouped by topic: "Select a group" (left), a search
// box, the rows as a table "Option | Value in the image | In game" (centre) and the selected row's details (right). It is a step after Mods
// in the Saturn flow and a tab of its own while PC is chosen (pages/config.js); both mount this same component.
//
// The rows are data (catalog.config, from data/config_rows.json): a row is a Features or Menu item (a tick puts it in the image: the same
// switch as in the Mods tree; its Options are the item's `settings`, the same store.setSetting), one of the PC's own settings (kind pc,
// shown on PC only) or a Preset row. A menu row's value on the Saturn is the game's own ("Set in the game's Options"); on PC, and for the
// PC's own rows, the value is kept in store.configValues. An item still In development shows so and can't be ticked (U1) unless the
// Developer Template box is on; "Show in development" only shows or hides those rows. The rows of a PC-only group are mounted from
// the config.pc point (pcpoints.js); a module that draws into it owns those rows.

import { h, clear, icon, pref, toast, confirmBox } from '../dom.js';
import { store } from '../store.js';
import { settingsForm } from './options.js';
import { withTip } from './common.js';
import { t } from '../wording.js';
import { isPC } from '../platform.js';
import { point } from '../pcpoints.js';

const cfg = () => (store.catalog && store.catalog.config) || { cats: [], rows: [] };
const rowT = (r, f) => t('ui.config.row.' + r.key + '.' + f);
const itemOf = r => (r.item && store.item(r.item)) || null;
const label = r => (itemOf(r) && !r.own_label ? itemOf(r).name : rowT(r, 'label'));
const help = r => rowT(r, 'help');
const catName = id => t('ui.config.cat.' + id);
const groupName = id => t('ui.config.group.' + id);
const settingsOf = r => (itemOf(r) && itemOf(r).settings) || [];
const gameFlag = r => !!(r.game || [])[isPC() ? 1 : 0];
// the rows of this platform: the PC's own rows only on PC
const rowsHere = () => cfg().rows.filter(r => isPC() || !r.pc_only);
// "In development": a planned item (built-in ones are not), a PC row that is planned, or a row the PC doesn't have yet
const isDev = r => (r.item ? (itemOf(r) || {}).status === 'planned' && !(itemOf(r) || {}).built_in : r.status === 'planned' || (isPC() && !!r.pc_later));
const rowOn = r => (r.item ? store.isOn(r.item) : true);
const valueOf = r => (r.key in store.configValues ? store.configValues[r.key] : r.d);

let selKey = null;
let mounts = 0;        // the page is mounted twice (the Saturn's step and the PC's tab): ids stay unique

export function mountConfig(page) {
  const uid = 'cfg' + (++mounts);
  const showDev = h('input', { type: 'checkbox', checked: pref.get('cfgShowDev', true) });
  const search = h('input', { class: 'input', type: 'search', placeholder: t('ui.config.search'), 'aria-label': t('ui.config.search') });
  const count = h('span', { class: 'count small muted', 'aria-live': 'polite' });
  const cats = h('ul', { class: 'cats', role: 'listbox', 'aria-label': t('ui.config.groups') });
  const note = h('div', { class: 'callout info cfg-note' });
  const body = h('div', { class: 'wt-body', role: 'grid', 'aria-label': t('ui.nav.config') });
  const head = h('div', { class: 'cfg-head', role: 'row' });
  const details = h('section', { class: 'panel wiz-details cfg-details', 'aria-labelledby': uid + '-h' });
  page.append(h('div', { class: 'wiz-cols mods-cols cfg-cols' },
    h('section', { class: 'panel wiz-cats', 'aria-labelledby': uid + '-cats-h' }, h('h3', { class: 'gold', id: uid + '-cats-h' }, t('ui.config.select_a_group')), cats),
    h('section', { class: 'wiz-centre', 'aria-label': t('ui.nav.config') },
      h('div', { class: 'wt-search' }, h('div', { class: 'search' }, icon('search'), search),
        h('label', { class: 'check small' }, showDev, t('ui.config.show_in_development')), count),
      note,
      h('div', { class: 'wt-table' }, head, body)),
    details));

  let group = pref.get('cfgGroup', 'all');     // 'all' or a cat id
  let lastGroup = group === 'preset' ? 'all' : group;      // the group "Reset" in the Preset group acts on: the one you came from

  const visible = (r, q) => (showDev.checked || !isDev(r)) && (!q || (label(r) + ' ' + help(r) + ' ' + groupName(r.group)).toLowerCase().includes(q));
  const inGroup = (r, g) => g === 'all' || r.cat === g;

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
  // the drop-down / slider of a row's own value (menu rows on PC, the PC's rows); null for an action
  function valueControl(r, off) {
    const set = x => store.setConfigValue(r.key, x);
    const cur = valueOf(r);
    if (r.t === 'toggle') {
      return h('select', { class: 'input', disabled: off || undefined, 'aria-label': label(r), onclick: e => e.stopPropagation(), onchange: e => set(e.target.value === 'on') },
        h('option', { value: 'on', selected: cur === true }, t('ui.config.on')), h('option', { value: 'off', selected: cur === false }, t('ui.common.off')));
    }
    if (r.t === 'list') {
      return h('select', { class: 'input', disabled: off || undefined, 'aria-label': label(r), onclick: e => e.stopPropagation(), onchange: e => set(Number(e.target.value)) },
        Array.from({ length: r.n }, (_, i) => h('option', { value: String(i), selected: Number(cur) === i }, choiceLabel(r, i))));
    }
    if (r.t === 'slider') {
      const [lo, hi, st, unit] = r.range;
      const num = h('span', { class: 'num' }, String(cur) + (unit || ''));
      return [h('input', { type: 'range', min: lo, max: hi, step: st, value: cur, disabled: off || undefined, 'aria-label': label(r), onclick: e => e.stopPropagation(),
        oninput: e => { num.textContent = e.target.value + (unit || ''); }, onchange: e => set(Number(e.target.value)) }), num];
    }
    if (r.t === 'action') return h('button', { class: 'btn btn-sm', type: 'button', disabled: true, title: t('ui.config.open_tip'), onclick: e => e.stopPropagation() }, t('ui.config.open'));
    return h('span', { class: 'muted' });
  }
  // the item's own Option as a drop-down (one Option) or a pointer to the details (several)
  function optionControl(r, full) {
    const m = itemOf(r), sets = settingsOf(r);
    const off = !rowOn(r);                      // (an item still In development counts as off unless the Developer Template box lets it in)
    if (!sets.length) return null;
    if (full) return settingsForm(m);
    if (sets.length > 1 || sets[0].type !== 'choice') return h('span', { class: 'muted' }, t('ui.config.n_options_see', { n: sets.length }));
    const s = sets[0], vals = store.modSettings[m.id] || {}, cur = s.id in vals ? vals[s.id] : s.default;
    return h('select', { class: 'input', disabled: off || undefined, 'aria-label': s.label, onclick: e => e.stopPropagation(),
      onchange: e => store.setSetting(m.id, s.id, e.target.value) },
      s.choices.map(c => h('option', { value: c.value, selected: cur === c.value }, c.label || String(c.value))));
  }
  function valueCell(r) {
    const dev = isDev(r);
    if (r.kind === 'preset') {
      if (r.key === 'preset') return h('span', null, h('b', null, (store.templateItem() || {}).name), ' ', h('a', { href: '#build/link' }, t('ui.config.change')));
      if (r.key === 'bugfix') return h('span', { class: 'muted' }, t('ui.config.always_on'));
      return h('button', { class: 'btn btn-sm', type: 'button', onclick: e => { e.stopPropagation(); presetAction(r.key); } }, r.key === 'backup' ? t('ui.config.export_import') : t('ui.config.reset'));
    }
    if (r.kind === 'feature') {
      if (store.why(r.item) && !itemOf(r).core) return h('span', { class: 'muted' }, t('ui.config.not_here'));
      return optionControl(r, false) || h('span', { class: 'muted' }, dev ? '' : rowOn(r) ? t('ui.config.on') : t('ui.common.off'));
    }
    if (r.kind === 'menu' && !isPC()) return h('span', { class: 'muted' }, t('ui.config.set_in_game'));
    return valueControl(r, r.item ? !rowOn(r) : dev && !store.showDeveloper());
  }

  // ---- the footer's actions
  function rowsOfGroup(g) { return rowsHere().filter(r => inGroup(r, g) && r.kind !== 'preset'); }
  async function doReset(rows, all) {
    const name = (store.templateItem() || {}).name || '';
    const ok = all ? await confirmBox(t('ui.config.reset_all_title'), t('ui.config.reset_all_text', { name }), t('ui.config.reset_ok'))
      : await confirmBox(t('ui.config.reset_group_title'), t('ui.config.reset_group_text', { n: rows.length, group: lastGroup === 'all' ? t('ui.config.all') : catName(lastGroup), name }), t('ui.config.reset_ok'));
    if (!ok) return;
    if (all) store.resetTemplate();
    const rs = all ? rowsHere().filter(r => r.kind !== 'preset') : rows;
    store.resetRows([...new Set(rs.filter(r => r.item).map(r => r.item))], rs.filter(r => r.t).map(r => r.key));
    toast(t('ui.config.reset_done'));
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
    else if (key === 'reset_all') doReset(null, true);
    else fileInput.click();
  }
  const left = h('div', { class: 'foot-group' },
    h('button', { class: 'btn', type: 'button', dataset: { k: 'cfg-reset-group' }, onclick: () => { const g = groupToReset(); lastGroup = g; doReset(rowsOfGroup(g).filter(r => visible(r, '')), false); } }, t('ui.config.reset_group')),
    h('button', { class: 'btn', type: 'button', dataset: { k: 'cfg-reset-all' }, onclick: () => doReset(null, true) }, t('ui.config.reset_all')),
    h('button', { class: 'btn', type: 'button', onclick: () => fileInput.click() }, t('ui.mods.import_selection')),
    h('button', { class: 'btn', type: 'button', onclick: exportFile }, t('ui.mods.export_selection')),
    fileInput);

  // ---- drawing
  function renderCats(q) {
    const list = [{ id: 'all', icon: 'layers' }].concat(cfg().cats);
    clear(cats, list.map(c => {
      const n = rowsHere().filter(r => inGroup(r, c.id) && visible(r, q)).length;
      if (!n && c.id !== 'all') return null;
      const sel = group === c.id;
      return h('li', { role: 'option', 'aria-selected': String(sel) }, h('button', { class: 'cat' + (sel ? ' on' : ''), type: 'button', dataset: { cat: c.id },
        onclick: () => { if (c.id !== 'preset') lastGroup = c.id; group = c.id; pref.set('cfgGroup', c.id); render(); },
      }, icon(c.icon, 'cat-icon'), h('span', { class: 'cat-name' }, c.id === 'all' ? t('ui.config.all') : catName(c.id)), h('span', { class: 'cat-count' }, String(n))));
    }));
  }

  function rowEl(r) {
    const dev = isDev(r), tick = tickState(r);
    const sel = selKey === r.key;
    const dim = r.item ? (tick ? !tick.on || tick.away : !rowOn(r)) : dev;
    const box = tick ? h('input', { type: 'checkbox', checked: tick.on, disabled: tick.disabled || undefined, 'aria-label': t('ui.config.include_name', { name: label(r) }),
      onclick: e => e.stopPropagation(), onchange: e => store.toggle(r.item, e.target.checked) }) : h('span', { class: 'cgap' });
    const row = h('div', { class: 'cfg-row' + (sel ? ' selected' : '') + (dim ? ' dim' : ''), role: 'row', dataset: { key: r.key }, tabindex: '-1',
      'aria-selected': String(sel), onclick: () => { selKey = r.key; renderBody(); renderDetails(); } },
      h('div', { class: 'cfg-name' }, tick && tick.tip ? withTip(h('span', { class: 'cfg-tick' }, box), tick.tip) : box,
        h('div', { class: 'cfg-txt' }, h('div', { class: 'tl' }, label(r),
          dev ? h('span', { class: 'badge planned', title: t('ui.mods.in_development_tip') }, t('ui.mods.in_development')) : null,
          r.pc_only ? h('span', { class: 'badge accent', title: t('ui.config.badge_pc_tip') }, t('ui.config.badge_pc')) : null),
          h('div', { class: 'hl', title: help(r) }, help(r)))),
      h('div', { class: 'cfg-val' }, valueCell(r)),
      h('div', { class: 'cfg-game', title: gameFlag(r) ? t('ui.config.in_game_tip') : t('ui.config.before_play_tip') },
        r.kind === 'preset' ? h('span', { class: 'muted small' }, '-') : gameFlag(r) ? icon('check', 'st st-ok') : h('span', { class: 'muted small' }, '-')));
    return row;
  }

  let shown = 0, shownRows = [];
  function renderBody() {
    const q = search.value.trim().toLowerCase();
    const top = body.scrollTop;
    clear(body);
    shown = 0; shownRows = [];
    for (const c of cfg().cats) {
      if (!(group === 'all' || group === c.id)) continue;
      const crows = rowsHere().filter(r => r.cat === c.id && visible(r, q));
      if (!crows.length) continue;
      if (group === 'all') body.append(h('div', { class: 'cfg-gh top' }, catName(c.id)));
      for (const g of [...new Set(crows.map(r => r.group))]) {
        const gr = crows.filter(r => r.group === g);
        body.append(h('div', { class: 'cfg-gh' }, groupName(g), h('span', { class: 'cat-count' }, String(gr.length))));
        // PC: the PC's own rows of a group come from the config.pc point; a module that draws there owns them
        const pcRows = isPC() ? gr.filter(r => r.pc_only) : [];
        let owned = false;
        if (pcRows.length) {
          const mp = point('config.pc', { group: { id: g, name: groupName(g) }, rows: pcRows.map(r => ({ key: r.key, label: label(r), help: help(r), t: r.t, d: r.d, range: r.range, n: r.n })),
            values: store.configValues, setValue: (k, v) => store.setConfigValue(k, v) });
          if (mp.childElementCount) { body.append(mp); owned = true; }
        }
        for (const r of gr) {
          if (owned && r.pc_only) continue;
          shown++; shownRows.push(r);
          body.append(rowEl(r));
        }
      }
    }
    if (!shown) body.append(h('div', { class: 'tree-empty' }, t('ui.common.nothing_matches')));
    body.scrollTop = top;
    count.textContent = shown === 1 ? t('ui.config.one_option') : t('ui.config.n_options', { n: shown });
  }

  const selRow = () => {
    const rows = rowsHere();
    return rows.find(r => r.key === selKey) || shownRows[0] || rows[0] || null;
  };
  function renderDetails() {
    const r = selRow();
    const top = details.scrollTop;
    if (!r) return clear(details);
    const m = itemOf(r), dev = isDev(r), sets = settingsOf(r);
    const flag = gameFlag(r);
    const desc = m && m.description ? m.description.split('\n')[0] : '';
    const during = flag ? (isPC() ? t('ui.config.during_game_pc') : t('ui.config.during_game_saturn'))
      : r.kind === 'preset' ? t('ui.config.during_preset') : isPC() ? t('ui.config.during_before_pc') : t('ui.config.during_fixed_saturn');
    let valueBox;
    if (sets.length) valueBox = optionControl(r, true);
    else {
      const ctl = r.kind === 'menu' && !isPC() ? null : valueCell(r);
      const def = r.t && r.d != null && !r.placeholder_default && (isPC() || r.kind === 'pc') && r.kind !== 'preset'
        ? t('ui.config.default_in', { name: (store.templateItem() || {}).name, value: r.t === 'list' ? choiceLabel(r, r.d) : r.t === 'toggle' ? (r.d ? t('ui.config.on') : t('ui.common.off')) : String(r.d) + ((r.range && r.range[3]) || '') }) : '';
      valueBox = h('div', { class: 'settings-box cfg-ctl-box' + (dev && !store.showDeveloper() ? ' disabled' : '') }, h('div', { class: 'field' },
        ctl ? h('div', { class: 'cfg-val cfg-val-big' }, ctl) : null,
        r.kind === 'menu' && !isPC() ? h('span', { class: 'help' }, t('ui.config.set_in_game'), '. ', t('ui.config.value_help_saturn')) : null,
        def ? h('span', { class: 'help' }, def) : null));
    }
    clear(details,
      h('div', { class: 'md-head' }, h('h2', { id: uid + '-h' }, label(r))),
      h('div', { class: 'badges' },
        dev ? h('span', { class: 'badge planned' }, t('ui.mods.in_development')) : h('span', { class: 'badge ok' }, t('ui.common.available')),
        r.kind === 'preset' ? null : flag ? h('span', { class: 'badge accent' }, t('ui.config.badge_in_game')) : h('span', { class: 'badge' }, t('ui.config.badge_before_play')),
        r.pc_only ? h('span', { class: 'badge accent' }, t('ui.config.badge_pc')) : null),
      dev ? h('div', { class: 'callout planned' }, icon('info'), h('div', null, t('ui.modinfo.in_development_text'))) : null,
      r.kind === 'preset' ? null : [h('h4', { class: 'gold' }, sets.length ? t('ui.modinfo.options') : t('ui.config.h_value')), valueBox],
      h('h4', { class: 'gold' }, t('ui.config.h_what')),
      h('p', { class: 'lead' }, help(r)),
      desc ? h('p', { class: 'desc' }, desc) : null,
      r.kind === 'preset' ? null : [h('h4', { class: 'gold' }, t('ui.config.h_during')), h('p', { class: 'desc' }, during)],
      h('h4', { class: 'gold' }, t('ui.config.h_from')),
      m ? h('div', { class: 'item-list' }, h('a', { class: 'item-link', href: '#build/mods/' + m.id, onclick: () => store.select({ type: 'item', id: m.id }) }, icon('box'),
        h('span', { class: 'tname' }, m.name), h('span', { class: 'small muted' }, t('ui.config.show_in_mods'))))
        : h('p', { class: 'desc' }, r.kind === 'pc' ? t('ui.config.from_pc') : t('ui.config.from_preset')));
    details.scrollTop = top;
  }

  function render() {
    if (!store.catalog) return;
    const q = search.value.trim().toLowerCase();
    if (!cfg().cats.some(c => c.id === group) && group !== 'all') group = 'all';
    head.replaceChildren(h('span', null, t('ui.config.col_option')), h('span', null, t(isPC() ? 'ui.config.col_value' : 'ui.config.col_value_image')), h('span', null, t('ui.config.col_in_game')));
    note.replaceChildren(icon('info'), h('div', null, t('ui.config.game_note'), ' ', t(isPC() ? 'ui.config.game_note_pc' : 'ui.config.game_note_saturn')));
    renderCats(q);
    renderBody();
    renderDetails();
  }
  // the controls inside the rows are redrawn when something they show changes; the search box and the checkbox stay as they are
  ['catalog', 'selection', 'plan', 'developer', 'discs', 'platform', 'config'].forEach(ev => store.on(ev, render));
  search.addEventListener('input', render);
  showDev.addEventListener('change', () => { pref.set('cfgShowDev', showDev.checked); render(); });
  render();
  return { left, onShow: render };
}
