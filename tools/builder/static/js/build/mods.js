// The Mods page, "Mods and components" (a page of the wizard, opened from the Config step's Mods button: not a numbered step since R7, 15 Dec 2026):
// the sections as categories with counts (left), a search box, the RAM / storage bars, the code space bars and the tree table "Mod / Component | Selection | Status" (centre), and "Mod details" (right). Core rows show locked and
// Extensions show "auto". The footer holds Deselect All (never Core), Import and Export Selection and Add Custom Mod.

import { h, clear, icon, highlight, pref, toast, confirmBox } from '../dom.js';
import { store } from '../store.js';
import { api } from '../api.js';
import { mountBars, mountCodeBars } from './bars.js';
import { mountModInfo, sourcePill } from './modinfo.js';
import { statusOf, withTip, hideTip, itemText } from './common.js';
import { t } from '../wording.js';
import { isPC } from '../platform.js';

const key = path => path.join('/');
const CAT_ICON = { System: 'lock', Features: 'wand', Gaiden: 'map', Sync: 'route', Characters: 'user', Packages: 'box', Mods: 'patch', Tweaks: 'sliders' };

let plannedNoticed = false;
export function mountMods(page) {
  const cats = h('ul', { class: 'cats', role: 'listbox', 'aria-label': t('ui.mods.category') });
  const search = h('input', { class: 'input', type: 'search', placeholder: t('ui.mods.search_mods_and_components'), 'aria-label': t('ui.mods.search_mods_and_components') });
  const showPlanned = h('input', { type: 'checkbox', checked: pref.get('showPlanned', true) });
  const count = h('span', { class: 'count small muted', 'aria-live': 'polite' });
  const bars = h('div', { class: 'tbars', role: 'group', 'aria-label': t('ui.mods.memory_and_storage') });
  const code = h('div', { class: 'tcode', role: 'group', 'aria-label': t('ui.codespace.code_space') });
  const strip = h('div', { class: 'tstrip' });
  const body = h('div', { class: 'wt-body', role: 'treegrid', 'aria-label': t('ui.mods.mods_and_components') });
  const details = h('section', { class: 'panel wiz-details', 'aria-labelledby': 'md-h' });
  page.append(h('div', { class: 'wiz-cols mods-cols' },
    h('section', { class: 'panel wiz-cats', 'aria-labelledby': 'cats-h' }, h('h3', { class: 'gold', id: 'cats-h' }, t('ui.mods.select_a_category')), cats),
    h('section', { class: 'wiz-centre', 'aria-label': t('ui.common.mods') },
      h('div', { class: 'wt-search' }, h('div', { class: 'search' }, icon('search'), search),
        h('label', { class: 'check small' }, showPlanned, t('ui.mods.show_planned')), count),
      bars, code, strip,
      h('div', { class: 'wt-table' },
        h('div', { class: 'wt-head', role: 'row' }, h('span', { role: 'columnheader' }, t('ui.mods.mod_component')), h('span', { role: 'columnheader' }, t('ui.mods.selection')), h('span', { role: 'columnheader' }, t('ui.mods.status'))),
        body)),
    details));
  mountBars(bars);
  mountCodeBars(code);
  mountModInfo(details);

  let category = pref.get('category', t('ui.mods.all'));
  let open = null;                       // keys of the open rows
  const saveOpen = () => pref.set('wopen', [...open]);
  const showAway = () => pref.get('showUnavailable', false);

  const hiddenDev = m => m.developer && !store.showDeveloper();
  const hiddenAway = m => m.kind === 'mod' && !!store.why(m.id) && !showAway();
  // (20 Nov 2026) a mod with shown_unlinked (the Films) stays in the tree when its disc isn't linked: greyed, not selectable
  const hiddenUnlinked = m => m.kind === 'mod' && store.notLinked(m.id) && !m.shown_unlinked;
  const hiddenFilm = m => isPC() && m.id.startsWith('film-');        // PC takes the films as they are (no Films folder)
  // (14 Dec 2026, the owner's round 101 CM1: "We can keep that for System/Bugfixes/Unification/Sync mods, but everything else should be in the config")
  // an item with a Config row is on the Config page only, unless it is in System (Bug fixes, Unification) or Sync; one still In development
  // keeps its place here (it shows on both pages until it is built)
  const onConfig = m => !['System', 'Sync'].includes((m.category || [])[0]) && m.status !== 'planned' && store.configRowItems().includes(m.id);
  const usable = m => m.kind === 'mod' && !m.hidden && !onConfig(m) && !hiddenFilm(m) && !store.isExtension(m.id) && !hiddenDev(m) && !hiddenAway(m) && !hiddenUnlinked(m);

  // (14 Dec 2026) what the tree can show at the current Show planned setting (no search): the categories' and folders' counts count these
  const shownNow = m => usable(m) && (showPlanned.checked || m.status !== 'planned' || store.isOn(m.id));
  function sectionNode(name) { return store.catalog.tree.find(n => n.type === 'folder' && n.name === name); }
  function modsIn(children) {
    const out = [];
    (function walk(ch) { for (const c of ch) c.type === 'folder' ? (!(c.developer && !store.showDeveloper()) && walk(c.children)) : out.push(store.catalog.items[c.id]); })(children);
    return out.filter(shownNow);
  }

  // ---- categories
  function renderCats() {
    const total = n => n === t('ui.mods.all') ? store.catalog.sections.reduce((a, s) => a + (sectionNode(s) ? modsIn(sectionNode(s).children).length : 0), 0)
      : (sectionNode(n) ? modsIn(sectionNode(n).children).length : 0);
    // (14 Dec 2026) a section with nothing the tree can show is left out of the list; the category shown falls back to All
    const names = [t('ui.mods.all'), ...store.catalog.sections.filter(s => total(s) > 0)];
    if (!names.includes(category)) { category = t('ui.mods.all'); pref.set('category', category); }
    clear(cats, names.map(n => {
      const sel = n === category;
      return h('li', { role: 'option', 'aria-selected': String(sel) }, h('button', {
        class: 'cat' + (sel ? ' on' : ''), type: 'button', dataset: { cat: n }, tabindex: sel ? '0' : '-1',
        onclick: () => { category = n; pref.set('category', n); render(); },
        onkeydown: e => {
          const i = names.indexOf(n), d = e.key === 'ArrowDown' ? 1 : e.key === 'ArrowUp' ? -1 : 0;
          if (!d || !names[i + d]) return;
          e.preventDefault(); category = names[i + d]; pref.set('category', category); render();
          requestAnimationFrame(() => { const b = cats.querySelector(`[data-cat="${category}"]`); if (b) b.focus(); });
        },
      }, icon(n === t('ui.mods.all') ? 'layers' : CAT_ICON[n] || 'box', 'cat-icon'), h('span', { class: 'cat-name' }, n), h('span', { class: 'cat-count' }, String(total(n)))));
    }));
  }

  // ---- the table: rows are built from the catalog's tree, then drawn
  function visibleMod(m, q) {
    if (!usable(m)) return false;
    if (!showPlanned.checked && m.status === 'planned' && !store.isOn(m.id)) return false;
    if (!q) return true;
    const s = (m.name + ' ' + (itemText(m, 'summary') || '') + ' ' + (m.badge || '') + ' ' + (m.source && m.source.item || '') + ' ' + (m.switches || []).join(' ') + ' ' + (m.files || []).map(f => f.path).join(' ')).toLowerCase();
    return s.includes(q.toLowerCase());
  }
  // (10 Dec 2026, notes row 8) the engine switch names and files under a mod mean nothing to a player: only with "Show developer items"
  const components = m => !store.showDeveloper() ? [] : [
    ...(m.switches || []).map(s => ({ name: s, kind: t('ui.mods.engine_switch'), what: t('ui.mods.a_compile_time_switch_the_rebuilt') })),
    ...(m.off_switches || []).map(s => ({ name: s, kind: t('ui.mods.engine_switch'), what: t('ui.mods.a_switch_the_build_turns_on_while_off') })),
    ...(m.files || []).map(f => ({ name: f.path, kind: (store.catalog.file_categories || {})[f.category] || f.category, what: `${f.action === 'adds' ? t('ui.mods.adds') : t('ui.mods.replaces')}: ${f.what}` })),
  ];

  function buildRows(q) {
    const rows = [];
    let shown = 0;
    function folderStats(node) {
      let on = 0, n = 0, bad = 0;
      for (const m of modsIn(node.children)) { n++; if (store.isOn(m.id)) on++; if (statusOf(m.id) === 'bad') bad++; }
      return { on, n, bad };
    }
    function walk(children, depth) {
      const out = [];
      for (const c of children) {
        if (c.type === 'folder') {
          if (c.developer && !store.showDeveloper()) continue;
          const kids = walk(c.children, depth + 1);
          if (!kids.length) continue;
          const k = 'f:' + key(c.path), isOpen = q ? true : open.has(k);
          out.push({ kind: 'folder', key: k, depth, node: c, open: isOpen, stats: folderStats(c) }, ...(isOpen ? kids : []));
        } else {
          const m = store.catalog.items[c.id];
          if (!visibleMod(m, q)) continue;
          shown++;
          const comps = components(m), k = 'm:' + m.id, isOpen = q ? comps.length > 0 && comps.some(x => x.name.toLowerCase().includes(q.toLowerCase())) : open.has(k);
          out.push({ kind: 'mod', key: k, depth, m, comps: comps.length, open: isOpen });
          if (isOpen) comps.forEach((x, i) => out.push({ kind: 'comp', key: `c:${m.id}:${i}`, depth: depth + 1, m, comp: x }));
        }
      }
      return out;
    }
    const secs = category === t('ui.mods.all') ? store.catalog.tree.filter(n => n.type === 'folder' && store.catalog.sections.includes(n.name))
      : [sectionNode(category)].filter(Boolean);
    if (category === t('ui.mods.all')) rows.push(...walk(secs, 0));
    else rows.push(...walk(secs[0] ? secs[0].children : [], 0));
    return { rows, shown };
  }

  const selText = r => {
    const m = r.m;
    if (m.built_in) return [t('ui.common.built_in'), 'locked'];
    if (store.isExtension(m.id)) return [store.isOn(m.id) ? 'auto: on' : 'auto: off', 'auto'];
    if (store.isAutoFramework(m.id)) return ['auto: on', 'auto'];      // (10 Dec 2026, notes row 6) a Framework item a chosen mod needs: on, as an Extension is
    if (store.isCore(m.id)) return ['locked', 'locked'];
    if (store.autoOff(m.id)) return [t('ui.mods.auto_off'), 'auto'];
    if (store.why(m.id) || store.notLinked(m.id) || store.isPlannedBlocked(m.id)) return ['n/a', 'off'];
    if (store.isLocked(m.id)) return ['locked', 'locked'];
    return store.isOn(m.id) ? [t('ui.mods.on'), 'on'] : [t('ui.common.off'), 'off'];
  };

  function renderRow(r, q) {
    const sel = store.selected && ((r.kind === 'folder' && store.selected.type === 'folder' && key(store.selected.path) === key(r.node.path)) ||
      (r.kind === 'mod' && store.selected.type === 'item' && store.selected.id === r.m.id));
    const base = { style: { '--depth': r.depth }, role: 'row', 'aria-level': r.depth + 1, dataset: { key: r.key }, tabindex: '-1' };
    if (r.kind === 'folder') {
      const { on, n, bad } = r.stats, c = r.node;
      const tone = on === n ? 'on' : on ? 'some' : 'off';
      return h('div', Object.assign(base, {
        class: `wt-row folder${r.open ? ' open' : ''}${sel ? ' selected' : ''}`, 'aria-expanded': String(r.open), 'aria-selected': String(!!sel),
        onclick: () => { if (!q) { r.open ? open.delete(r.key) : open.add(r.key); saveOpen(); } store.select({ type: 'folder', path: c.path }); },
      }),
        h('div', { class: 'wt-c wt-name', role: 'gridcell' }, icon('caret', 'caret'), h('span', { class: 'tname' }, c.name),
          c.locked ? h('span', { title: t('ui.mods.locked_nothing_in_it_can_be') }, icon('lock', 'lock')) : null,
          c.load_order ? h('span', { class: 'lo', title: t('ui.mods.load_order_load_order_of_sections', { load_order: c.load_order, sections: store.catalog.sections.length }) }, String(c.load_order)) : null),
        h('div', { class: 'wt-c wt-sel ' + tone, role: 'gridcell' }, `${on}/${n}`),
        h('div', { class: 'wt-c wt-st', role: 'gridcell' }, bad ? icon('x', 'st st-bad') : null, bad ? h('span', { class: 'sr' }, t('ui.common.problem')) : null));
    }
    if (r.kind === 'comp') {
      const on = store.isOn(r.m.id);
      return withTip(h('div', Object.assign(base, { class: 'wt-row comp', 'aria-selected': 'false', onclick: () => store.select({ type: 'item', id: r.m.id }) }),
        h('div', { class: 'wt-c wt-name', role: 'gridcell' }, h('code', { class: 'tname' }, highlight(r.comp.name, q)), h('span', { class: 'ckind' }, r.comp.kind)),
        h('div', { class: 'wt-c wt-sel off', role: 'gridcell' }, on ? t('ui.mods.part_of_it') : ''),
        h('div', { class: 'wt-c wt-st', role: 'gridcell' }, on ? icon('check', 'st st-ok') : null)), r.comp.what, r.comp.name);
    }
    const m = r.m, isOn = store.isOn(m.id), locked = store.isLocked(m.id) || m.built_in;
    const dim = !store.accepts() || !!store.why(m.id) || m.built_in || store.notLinked(m.id) || store.isPlannedBlocked(m.id);
    const [txt, tone] = selText(r), st = statusOf(m.id);
    const auto = store.isExtension(m.id) || store.isAutoFramework(m.id) ? store.autoReason(m.id) : store.autoOff(m.id);
    const input = h('input', { type: 'checkbox', checked: isOn, disabled: locked || dim || !!store.autoOff(m.id) || store.isPlannedBlocked(m.id), tabindex: '-1',
      'aria-label': t('ui.mods.turn_on_name', { name: m.name }), onclick: e => e.stopPropagation(), onchange: e => store.toggle(m.id, e.target.checked) });
    const lockTip = m.built_in ? t('ui.mods.built_in_notes', { notes: m.notes || '' }) : store.isAutoFramework(m.id) ? t('ui.mods.automatic_auto', { auto }) : store.isCore(m.id) ? (store.isExtension(m.id) ? (auto ? t('ui.mods.automatic_auto', { auto }) : t('ui.mods.automatic_it_turns_on_when_a')) : t('ui.mods.core_always_on_it_can_t')) : t('ui.mods.part_of_name', { name: store.templateItem().name });
    const row = h('div', Object.assign(base, {
      class: `wt-row mod${sel ? ' selected' : ''}${dim ? ' dim' : ''}${m.status === 'planned' ? ' planned' : ''}`, 'aria-selected': String(!!sel),
      'aria-expanded': r.comps ? String(r.open) : undefined, title: itemText(m, 'summary') || undefined,
      onclick: () => store.select({ type: 'item', id: m.id }),
    }),
      h('div', { class: 'wt-c wt-name', role: 'gridcell' },
        r.comps ? h('button', { class: 'caret-btn' + (r.open ? ' open' : ''), type: 'button', tabindex: '-1', 'aria-label': (r.open ? t('ui.mods.hide') : t('ui.common.show')) + (' ' + t('ui.mods.the_components_of_name', { name: m.name })),
          onclick: e => { e.stopPropagation(); r.open ? open.delete(r.key) : open.add(r.key); saveOpen(); render(); } }, icon('caret', 'caret')) : h('span', { class: 'caret-gap' }),
        input, h('span', { class: 'tname' }, highlight(m.name, q)),
        locked && !m.built_in ? withTip(h('span', { class: 'lockwrap', tabindex: '-1' }, icon('lock', 'lock')), lockTip) : null,
        m._user ? h('span', { class: 'badge accent' }, t('ui.mods.yours')) : null,
        store.startsOff(m.id) ? h('span', { class: 'badge', title: t('ui.mods.not_in_base_tip') }, t('ui.mods.not_in_base')) : null,
        m.status === 'planned' && !m.built_in ? h('span', { class: 'badge planned pbadge', title: store.showDeveloper() ? t('ui.mods.in_development_developer_tip') : t('ui.mods.in_development_tip') }, t('ui.mods.in_development')) : null,
        m.built_in ? h('span', { class: 'src built' }, icon('lock', 'lock'), t('ui.common.built_in')) : sourcePill(m)),
      h('div', { class: 'wt-c wt-sel ' + tone, role: 'gridcell', title: auto || undefined }, tone === 'locked' ? icon('lock', 'lock') : null, txt),
      h('div', { class: 'wt-c wt-st', role: 'gridcell' }, st === 'bad' ? icon('x', 'st st-bad') : st === 'warn' ? icon('alert', 'st st-warn') : st === 'ok' ? icon('check', 'st st-ok') : null,
        st ? h('span', { class: 'sr' }, { bad: t('ui.common.problem'), warn: t('ui.common.warning'), ok: t('ui.common.fine') }[st]) : null));
    return row;
  }

  function render() {
    const cat = store.catalog;
    if (!cat) return;
    if (!open) {
      const saved = pref.get('wopen', null);
      const starts = [];
      (function walk(ch) { for (const n of ch) if (n.type === 'folder') { if (!n.collapsed) starts.push('f:' + key(n.path)); walk(n.children); } })(cat.tree);
      open = new Set(saved || starts);
      // (10 Dec 2026, notes row 5) a folder the saved choice has never seen (Features) starts as its folder.json says
      const seen = new Set(pref.get('wseen', null) || starts.filter(k => !saved || !k.startsWith('f:Features')));   // (a choice saved before Features existed: only Features is new)
      for (const k of starts) if (!seen.has(k) && saved) open.add(k);
      pref.set('wseen', [...new Set([...seen, ...starts])]);
      // (11 Dec 2026, the owner, RP3b: "Core QoL should be expanded by default") the Quality of life folder is open the first time this version shows it, whatever
      // an older saved state says (both platforms: one page); after that it is the player's, and a folder they close stays closed
      if (!pref.get('qolOpen1', false)) { open.add('f:Features/Quality of life'); pref.set('qolOpen1', true); saveOpen(); }
    }
    renderCats();
    const q = search.value.trim();
    const top = body.scrollTop;
    const focusKey = document.activeElement && document.activeElement.dataset && document.activeElement.closest('.wt-body') ? document.activeElement.dataset.key : null;
    const { rows, shown } = buildRows(q);
    clear(body);
    if (!rows.length) body.append(h('div', { class: 'tree-empty' }, q ? t('ui.common.nothing_matches') : t('ui.mods.nothing_here')));
    else rows.forEach(r => body.append(renderRow(r, q)));
    // the one row the Tab key reaches: the one that had focus, else the selected one, else the first
    const all = [...body.querySelectorAll('.wt-row')];
    const stop = (focusKey && all.find(x => x.dataset.key === focusKey)) || body.querySelector('.wt-row.selected') || all[0];
    if (stop) stop.tabIndex = 0;
    if (focusKey && stop && stop.dataset.key === focusKey) stop.focus({ preventScroll: true });
    body.scrollTop = top;
    const p = store.templateItem();
    const away = Object.keys((store.plan && store.plan.unavailable) || {}).length;
    if (p && away) body.append(h('div', { class: 'tree-section-note' }, icon('info'), ' ',
      showAway() ? (t('ui.mods.showing_away_items_name_can_t', { away, name: p.name }) + ' ') : (t('ui.mods.away_items_that_don_t_suit', { away, name: p.name }) + ' '),
      h('a', { href: '#build/mods', onclick: e => { e.preventDefault(); pref.set('showUnavailable', !showAway()); render(); } }, showAway() ? t('ui.mods.hide_them') : t('ui.mods.show_them'))));
    if (p && !store.accepts()) body.prepend(h('div', { class: 'tree-section-note' }, icon('info'), ' ', t('ui.mods.name_keeps_the_original_game_mods', { name: p.name })));
    count.textContent = q ? t('ui.mods.shown_found', { shown }) : t('ui.mods.shown_mods', { shown });
    renderStrip();
  }

  // ---- "Built for" and "Saves to": what the bars are measured against
  function renderStrip() {
    const plan = store.currentPlan(), cat = store.catalog, p = store.templateItem();
    if (!plan || !p || isPC()) return clear(strip);          // PC: no Saturn target or save place
    const tsel = h('select', { class: 'input sel-sm', 'aria-label': t('ui.mods.what_the_build_is_for'), onchange: e => store.setTarget(e.target.value) },
      Object.keys(cat.targets).map(t => h('option', { value: t, selected: plan.target === t, disabled: !p.targets.includes(t) || undefined }, cat.targets[t].name)));
    const allowed = plan.save_targets || ['internal'];
    const ssel = h('select', { class: 'input sel-sm', 'aria-label': t('ui.mods.where_the_game_saves'), onchange: e => store.setSaveTarget(e.target.value) },
      Object.keys(cat.save_targets).map(t => h('option', { value: t, selected: plan.save_target === t, disabled: !allowed.includes(t) || undefined }, cat.save_targets[t].name)));
    clear(strip, h('label', null, (t('ui.mods.built_for') + ' '), tsel), h('label', null, (t('ui.mods.saves_to') + ' '), ssel),
      h('span', { class: 'small muted tstrip-note', title: cat.targets[plan.target].text }, icon('info'), ' ', cat.targets[plan.target].name));
  }

  // ---- keyboard: arrows move between rows, left/right fold, Space ticks, Enter selects
  body.addEventListener('keydown', e => {
    const rows = [...body.querySelectorAll('.wt-row')];
    const i = rows.indexOf(document.activeElement);
    if (i < 0) return;
    const row = rows[i];
    const go = n => { if (n) { e.preventDefault(); rows.forEach(x => { x.tabIndex = -1; }); n.tabIndex = 0; n.focus(); } };
    if (e.key === 'ArrowDown') go(rows[i + 1]);
    else if (e.key === 'ArrowUp') go(rows[i - 1]);
    else if (e.key === 'Home') go(rows[0]);
    else if (e.key === 'End') go(rows[rows.length - 1]);
    else if (e.key === 'Enter') { e.preventDefault(); row.click(); }
    else if (e.key === ' ') {
      const cb = row.querySelector('input[type=checkbox]');
      e.preventDefault();
      if (cb && !cb.disabled) cb.click(); else if (row.classList.contains('folder')) row.click();
    } else if (e.key === 'ArrowRight' || e.key === 'ArrowLeft') {
      const k = row.dataset.key, expandable = row.hasAttribute('aria-expanded');
      if (!expandable) return;
      e.preventDefault();
      if (e.key === 'ArrowRight') open.add(k); else open.delete(k);
      saveOpen(); render();
    }
  });
  body.addEventListener('scroll', hideTip);
  search.addEventListener('input', render);
  showPlanned.addEventListener('change', () => { pref.set('showPlanned', showPlanned.checked); render(); });
  ['catalog', 'selection', 'selected', 'plan', 'developer', 'discs', 'platform'].forEach(ev => store.on(ev, render));
  // an item chosen elsewhere (a link in the details): its section and folders open so the row is there to see
  store.on('selected', node => {
    if (!node || node.type !== 'item' || !store.item(node.id) || !open) return;
    const m = store.item(node.id);
    let changed = false;
    if (category !== t('ui.mods.all') && category !== m.category[0] && m.category[0]) { category = t('ui.mods.all'); pref.set('category', t('ui.mods.all')); changed = true; }
    for (let i = 1; i <= m.category.length; i++) { const k = 'f:' + m.category.slice(0, i).join('/'); if (!open.has(k)) { open.add(k); changed = true; } }
    if (changed) { saveOpen(); render(); }
    const r = body.querySelector(`[data-key="${CSS.escape('m:' + node.id)}"]`);
    if (r) r.scrollIntoView({ block: 'nearest' });
  });
  render();
  // (10 Dec 2026) a saved choice that holds an item now In development: left out of the plan, said once per visit
  if (!plannedNoticed) { const d = store.plannedDropped(); if (d.length) { plannedNoticed = true; toast(t('ui.mods.in_development_left_out', { list: d.map(id => store.item(id).name).join(', ') })); } }

  // ---- the footer's buttons
  const fileInput = h('input', { type: 'file', accept: '.json,application/json', hidden: true, onchange: async e => {
    const f = e.target.files[0]; e.target.value = '';
    if (!f) return;
    try {
      const r = store.importSelection(JSON.parse(await f.text()));
      toast(t('ui.mods.loaded_kept_mods_for_name_dropped', { kept: r.kept, name: store.templateItem().name, dropped_note: (r.dropped ? t('ui.mods.dropped_this_builder_doesn_t_know', { dropped: r.dropped }) : '.') }));
    } catch (err) { toast(err.message || t('ui.mods.that_file_could_not_be_read')); }
  } });
  const left = h('div', { class: 'foot-group' },
    h('button', { class: 'btn', type: 'button', onclick: async () => {
      const n = store.enabled().filter(id => !store.isLocked(id) && !store.isOptionalCore(id) && !store.isPlannedBlocked(id)).length
        + Object.keys(store.catalog.items).filter(id => store.isOptionalCore(id) && store.isOn(id)).length;
      if (!n) return toast(t('ui.mods.nothing_to_turn_off_only_the'));
      if (await confirmBox(t('ui.mods.deselect_all'), t(n === 1 ? 'ui.mods.turns_off_n_mods_core_s_one' : 'ui.mods.turns_off_n_mods_core_s', { n }), t('ui.mods.deselect_all_2'))) { store.deselectAll(); toast(t('ui.mods.n_mods_turned_off_core_s', { n })); }
    } }, t('ui.mods.deselect_all_3')),
    h('button', { class: 'btn', type: 'button', onclick: () => fileInput.click() }, t('ui.mods.import_selection')),
    h('button', { class: 'btn', type: 'button', onclick: () => {
      const blob = new Blob([JSON.stringify(store.exportSelection(), null, 1)], { type: 'application/json' });
      const a = h('a', { href: URL.createObjectURL(blob), download: `sf3sync-selection-${store.template}.json` });
      document.body.append(a); a.click(); a.remove(); setTimeout(() => URL.revokeObjectURL(a.href), 2000);
      toast(t('ui.mods.selection_saved_as_a_file_import'));
    } }, t('ui.mods.export_selection')),
    h('button', { class: 'btn', type: 'button', onclick: async () => {
      const dir = store.info.user_mods;
      if (await confirmBox(t('ui.mods.add_a_custom_mod'), t('ui.mods.put_your_mod_s_folder_a', { dir }), t('ui.mods.open_that_folder'), t('ui.common.close'))) {
        try { const r = await api.reveal(dir); if (r && r.ok === false) toast(r.message || t('ui.mods.that_folder_is_not_there_yet')); } catch (e) { toast(e.message); }
      }
    } }, t('ui.mods.add_custom_mod')),
    fileInput);
  return { left, onShow: render };
}
