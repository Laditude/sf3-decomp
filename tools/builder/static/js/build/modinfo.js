// The Mods page's right panel, "Mod details": what the selected mod is (name, a status mark, description, authors,
// section and package, the scenarios it applies to), its Options (editable), and "Conflicts and dependencies": a table
// of type and description built from what the mod needs, what can't go with it, who needs it, the discs it reads and the
// plan's problems, each row a plain line with the technical one on hover or focus. A folder selected in the table shows
// its own summary instead.

import { h, clear, icon, badgeFor, pref } from '../dom.js';
import { store } from '../store.js';
import { settingsForm } from './options.js';
import { withTip, issuesFor, statusOf, techOf, itemText } from './common.js';
import { t } from '../wording.js';

const SRC_CLASS = { 'SF3Sync': 'sf', 'Premium Disc': 'pd', 'Translation patcher': 'tp' };

export function sourcePill(m) {
  if (m.kind === 'template' || !m.badge) return null;
  return h('span', { class: 'src ' + (SRC_CLASS[m.badge] || 'sf'), title: t('ui.modinfo.where_it_comes_from_badge', { badge: m.badge }) }, m.badge);
}

export const statusIcon = s => s === 'bad' ? icon('x', 'st st-bad') : s === 'warn' ? icon('alert', 'st st-warn') : s === 'ok' ? icon('check', 'st st-ok') : null;
const statusWord = s => ({ bad: t('ui.common.problem'), warn: t('ui.common.warning'), ok: t('ui.common.fine'), '': t('ui.common.off') })[s];

function paragraphs(text) { return (text || '').split(/\n\s*\n/).filter(Boolean).map(t => h('p', { class: 'desc' }, t)); }

function link(id) {
  const m = store.item(id);
  if (!m) return h('code', null, id);
  return h('button', { class: 'linkish', type: 'button', onclick: () => store.select({ type: 'item', id }) }, m.name);
}

// the rows of "Conflicts and dependencies": {type, ok (true, false or null), what (nodes), plain, tech}
function dependencyRows(m) {
  const rows = [];
  const cat = store.catalog;
  const slots = cat.slots;
  const discs = (store.discs && store.discs.discs) || {};
  for (const r of m.requires || []) {
    const on = store.isOn(r);
    rows.push({ type: t('ui.modinfo.needs'), ok: on, what: [link(r), on ? (' ' + t('ui.modinfo.on')) : (' ' + t('ui.modinfo.off_turn_it_on'))],
      plain: t('ui.modinfo.name_doesn_t_work_without_needed', { name: m.name, needed_name: (store.item(r) || {}).name || r }), tech: `requires: ${m.id} -> ${r}; ${r} is ${on ? 'on' : 'off'}` });
  }
  // the Extensions are hidden from the tree: the mod that needs one says so here
  const uses = new Set(m.needs_extensions || []);
  for (const x of Object.values(cat.items)) if (x.extension && x.auto && x.auto.adds && x.id !== m.id && ((m.adds || []).includes(x.auto.adds) || (x.auto.adds === 'characters' && m.adds_characters))) uses.add(x.id);
  for (const r of uses) {
    const x = store.item(r), nm = ((x && x.name) || r).replace(/^./, c => c.toLowerCase());
    rows.push({ type: t('ui.modinfo.extension'), ok: store.isOn(r), what: t('ui.modinfo.uses_the_extension_switched_on_for', { extension: nm }),
      plain: t('ui.modinfo.name_uses_the_extension_the_build', { name: m.name, extension: nm }), tech: `needs_extensions: ${m.id} -> ${r}; ${store.autoReason(r) || 'off'}` });
  }
  for (const c of m.conflicts || []) {
    const clash = store.isOn(m.id) && store.isOn(c);
    rows.push({ type: t('ui.modinfo.conflict'), ok: !clash, what: [(t('ui.modinfo.can_t_be_used_with') + ' '), link(c)],
      plain: t('ui.modinfo.name_and_other_name_change_the', { name: m.name, other_name: (store.item(c) || {}).name || c }), tech: `conflicts: ${m.id} <-> ${c}; ${clash ? 'both on' : 'not both on'}` });
  }
  const neededBy = Object.values(cat.items).filter(x => x.kind === 'mod' && !x.extension && ((x.requires || []).includes(m.id) || (x.needs_extensions || []).includes(m.id)));
  for (const x of neededBy) {
    rows.push({ type: t('ui.modinfo.needed_by'), ok: null, what: [link(x.id), store.isOn(x.id) ? (' ' + t('ui.modinfo.on')) : (' ' + t('ui.modinfo.off'))],
      plain: t('ui.modinfo.name_needs_needed_note', { name: x.name, needed: m.name, note: store.isOn(x.id) && !store.isOn(m.id) ? (' ' + t('ui.modinfo.it_is_on_so_this_one')) : '' }), tech: `requires: ${x.id} -> ${m.id}` });
  }
  const auto = store.autoReason(m.id), off = store.autoOff(m.id);
  if (off) rows.push({ type: t('ui.modinfo.automatic'), ok: null, what: off, plain: t('ui.modinfo.off_by_itself', { name: m.name }), tech: `plan.auto_off[${m.id}]` });
  if (m.extension) {
    rows.push({ type: t('ui.modinfo.automatic'), ok: auto ? true : null, what: auto || t('ui.modinfo.off_nothing_needs_it_right_now'),
      plain: t('ui.modinfo.an_extension_you_don_t_switch', { when: m.auto && m.auto.when }), tech: auto || `auto.when: ${m.auto && m.auto.when}` });
  }
  for (const s of m.discs || []) {
    const d = discs[s], ok = !!d && d.state === 'ok' && d.slot === s;
    rows.push({ type: t('ui.common.disc'), ok, what: `${slots[s]}: ${ok ? t('ui.modinfo.linked') : t('ui.modinfo.not_linked')}`,
      plain: ok ? t('ui.modinfo.slot_is_linked', { slot: slots[s] }) : t('ui.modinfo.name_reads_slot_which_isn_t', { name: m.name, slot: slots[s] }), tech: `discs: ${s}${d ? '; state ' + d.state : ''}` });
  }
  if (m.patch_data) {
    const p = store.discs && store.discs.patch, ok = !!p && p.state === 'ok';
    rows.push({ type: t('ui.modinfo.translation'), ok, what: ok ? t('ui.modinfo.patch_folder_linked') : t('ui.modinfo.patch_folder_not_linked'),
      plain: ok ? t('ui.common.the_translation_patch_folder_is_linked') : t('ui.modinfo.needs_the_translation_s_patch_folder'), tech: 'patch_data: true' });
  }
  const away = store.why(m.id);
  if (away) rows.push({ type: t('ui.modinfo.not_available'), ok: false, what: away, plain: away, tech: `plan.unavailable[${m.id}]` });
  if (m.built_in) rows.push({ type: t('ui.common.built_in'), ok: true, what: t('ui.modinfo.the_rebuilt_engine_already_does_this'), plain: itemText(m, 'notes') || t('ui.modinfo.nothing_to_apply_it_stays_on'), tech: 'built_in: true' });
  for (const x of issuesFor(m.id)) {
    if (x.other) continue;          // a requirement or conflict: shown above with its live state
    rows.push({ type: x.level === 'bad' ? t('ui.common.problem') : x.level === 'warn' ? t('ui.common.warning') : t('ui.modinfo.note'), ok: x.level === 'bad' ? false : x.level === 'warn' ? 'warn' : null,
      what: x.text, plain: x.text, tech: techOf(x) });
  }
  return rows;
}

function depTable(m) {
  const rows = dependencyRows(m);
  if (!rows.length) return h('p', { class: 'small muted' }, t('ui.modinfo.nothing_it_needs_nothing_and_nothing'));
  return h('div', { class: 'deps', role: 'table', 'aria-label': t('ui.modinfo.conflicts_and_dependencies') },
    h('div', { class: 'deps-head', role: 'row' }, h('span', { role: 'columnheader' }, t('ui.modinfo.type')), h('span', { role: 'columnheader' }, t('ui.modinfo.description'))),
    rows.map(r => {
      const lvl = r.ok === false ? 'bad' : r.ok === 'warn' ? 'warn' : r.ok === true ? 'ok' : '';
      const el = h('div', { class: 'deps-row ' + lvl, role: 'row', tabindex: '0' },
        h('span', { class: 'deps-type', role: 'cell' }, lvl === 'bad' ? icon('x', 'st st-bad') : lvl === 'ok' ? icon('check', 'st st-ok') : lvl === 'warn' ? icon('alert', 'st st-warn') : null, r.type),
        h('span', { class: 'deps-what', role: 'cell' }, r.what));
      return withTip(el, r.plain, r.tech);
    }));
}

function chips(list, title) {
  return h('div', { class: 'tags' }, list.map(x => h('span', { class: 'tag', title: title ? title(x) : undefined }, x)));
}

function modView(m) {
  const st = statusOf(m.id);
  const locked = store.isLocked(m.id), accepts = store.accepts(), away = store.why(m.id), ext = store.isExtension(m.id) || store.isAutoFramework(m.id);   // (10 Dec 2026) a Framework item the plan switched on reads as an Extension does
  const core = store.isCore(m.id) && !m.built_in, auto = store.autoReason(m.id), p = store.templateItem();
  const on = store.isOn(m.id), blocked = store.isPlannedBlocked(m.id);
  const toggle = h('label', { class: 'switch' },
    h('input', { type: 'checkbox', checked: on, disabled: locked || !accepts || !!away || blocked, onchange: e => store.toggle(m.id, e.target.checked) }),
    h('span', { class: 'track' }), m.built_in ? t('ui.common.built_in') : ext ? (on ? t('ui.modinfo.on_automatically') : t('ui.modinfo.off_nothing_needs_it')) : on ? t('ui.modinfo.on_in_your_build') : t('ui.common.off'));
  const note = m.built_in ? t('ui.modinfo.locked_on_nothing_to_turn_on') :
    ext ? (auto ? auto.replace(/^on because/, t('ui.modinfo.switched_on_by_the_build_because')) + '.' : t('ui.modinfo.the_build_switches_it_on_by')) :
    core ? (away ? t('ui.modinfo.not_part_of_this_template') : t('ui.modinfo.part_of_core_it_can_t')) :
    store.isOptionalCore(m.id) && !away && accepts ? t('ui.modinfo.part_of_core_and_on_by') :
    locked ? t('ui.modinfo.part_of_name_it_can_t', { name: p.name }) :
    away ? t('ui.modinfo.not_part_of_this_template') :
    !accepts ? t('ui.modinfo.name_keeps_the_original_game_mods', { name: p.name }) :
    blocked ? t('ui.modinfo.in_development_note') : m.status === 'planned' ? t('ui.modinfo.planned_you_can_plan_with_it') : '';
  const pkg = m.category;
  return [
    h('div', { class: 'md-head' }, h('h2', null, m.name),
      h('span', { class: 'md-status ' + st, title: statusWord(st) }, statusIcon(st), h('span', { class: 'sr' }, statusWord(st)))),
    h('div', { class: 'badges' }, m.built_in ? h('span', { class: 'badge' }, icon('lock', 'lock'), t('ui.common.built_in')) : badgeFor(m.status), sourcePill(m),
      m._user ? h('span', { class: 'badge accent' }, t('ui.modinfo.your_mod')) : null),
    h('div', { class: 'toggle-bar' }, toggle, note ? h('span', { class: 'note' }, note) : null),
    m.status === 'planned' && !m.built_in ? h('div', { class: 'callout planned' }, icon('info'), h('div', null, t(blocked ? 'ui.modinfo.in_development_text' : 'ui.modinfo.in_development_developer_text'))) : null,
    // (10 Dec 2026, notes row 8) the Options come first, at the top of the box
    (m.settings || []).length ? [h('h4', { class: 'gold' }, t('ui.modinfo.options')), settingsForm(m)] : null,
    h('h4', { class: 'gold' }, t('ui.modinfo.description')),
    itemText(m, 'summary') ? h('p', { class: 'lead' }, itemText(m, 'summary')) : null,
    paragraphs(itemText(m, 'description')),
    itemText(m, 'notes') && !m.built_in ? h('div', { class: 'callout info' }, icon('info'), h('div', null, itemText(m, 'notes'))) : null,
    (itemText(m, 'changes') || []).length ? [h('h4', { class: 'gold' }, t('ui.modinfo.what_it_changes')), h('ul', { class: 'plain' }, itemText(m, 'changes').map(c => h('li', null, c)))] : null,
    m.author ? [h('h4', { class: 'gold' }, t('ui.modinfo.authors')), h('p', { class: 'desc' }, [].concat(m.author).join(', '))] : null,
    h('h4', { class: 'gold' }, t('ui.modinfo.section_and_package')), chips(pkg),
    h('h4', { class: 'gold' }, t('ui.modinfo.applies_to')),
    (m.applies_to || []).length ? chips(m.applies_to, s => store.catalog.slots[s]) : h('p', { class: 'small muted' }, t('ui.modinfo.whatever_the_build_includes')),
    h('h4', { class: 'gold dep-h' }, t('ui.modinfo.conflicts_and_dependencies')),
    depTable(m),
    makerInfo(m),
  ];
}

function makerInfo(m) {
  const src = m.source || {};
  return h('details', { class: 'maker', open: pref.get('makerOpen', false), ontoggle: e => pref.set('makerOpen', e.target.open) },
    h('summary', null, t('ui.modinfo.for_mod_makers')),
    h('dl', { class: 'kv' },
      h('dt', null, t('ui.modinfo.id')), h('dd', null, h('code', null, m.id)),
      h('dt', null, t('ui.common.file')), h('dd', null, h('code', null, m._file)),
      (m.switches || []).length ? [h('dt', null, t('ui.modinfo.build_switches')), h('dd', null, m.switches.map((o, i) => [i ? ', ' : '', h('code', null, o)]))] : null,
      (m.off_switches || []).length ? [h('dt', null, t('ui.modinfo.build_switches_while_off')), h('dd', null, m.off_switches.map((o, i) => [i ? ', ' : '', h('code', null, o)]))] : null,
      (m.files || []).length ? [h('dt', null, t('ui.modinfo.data_files')), h('dd', null, m.files.map((f, i) => [i ? ', ' : '', h('code', null, f.path)]))] : null,
      src.type ? [h('dt', null, t('ui.modinfo.source')), h('dd', null, src.type === 'decomp-option' ? t('ui.modinfo.the_rebuilt_engine_s_source_code') :
        src.type === 'translation-patcher' ? t('ui.modinfo.the_translation_patcher') : src.type)] : null,
      h('dt', null, t('ui.modinfo.format')), h('dd', null, 'docs/BUILDER_MODS.md')));
}

function folderView(path) {
  const cat = store.catalog;
  let nodes = cat.tree, node = null;
  for (const p of path) { node = nodes.find(n => n.type === 'folder' && n.name === p); if (!node) break; nodes = node.children; }
  if (!node) return empty();
  const ids = [];
  (function walk(ch) { for (const c of ch) c.type === 'folder' ? walk(c.children) : ids.push(c.id); })(node.children);
  const mods = ids.filter(id => cat.items[id].kind === 'mod' && !(cat.items[id].developer && !store.showDeveloper()));
  const on = mods.filter(id => store.isOn(id)).length;
  const order = node.load_order;
  return [
    h('div', { class: 'md-head' }, h('h2', null, node.name)),
    h('div', { class: 'badges' }, node.locked ? h('span', { class: 'badge' }, icon('lock', 'lock'), t('ui.modinfo.locked')) : null,
      node.package ? h('span', { class: 'badge' }, t('ui.modinfo.package')) : null,
      mods.length ? h('span', { class: 'badge' + (on ? ' accent' : '') }, t('ui.modinfo.on_of_count_on', { on, count: mods.length })) : null),
    node.description ? [h('h4', { class: 'gold' }, t('ui.modinfo.description')), h('p', { class: 'lead' }, node.description)] : null,
    order ? h('p', { class: 'muted small' }, t('ui.modinfo.load_order_order_of_sections_section', { order, sections: cat.sections.length, section: cat.sections[order - 1] })) : null,
    node.locked ? h('p', { class: 'muted small' }, t('ui.modinfo.locked_nothing_in_here_can_be')) : null,
    mods.length && store.accepts() && !node.locked ? h('div', { class: 'row', style: { margin: '10px 0 4px' } },
      h('button', { class: 'btn btn-sm', type: 'button', onclick: () => store.setMany(mods, true) }, t('ui.modinfo.turn_all_on')),
      h('button', { class: 'btn btn-sm', type: 'button', onclick: () => store.setMany(mods, false) }, t('ui.modinfo.turn_all_off'))) : null,
  ];
}

function empty() {
  return h('div', { class: 'empty-details' }, h('div', null, icon('layers'), h('p', null, t('ui.modinfo.pick_a_mod_in_the_table'))));
}

export function mountModInfo(pane) {
  const root = h('div', { class: 'modinfo' });
  pane.append(h('h3', { class: 'gold', id: 'md-h' }, t('ui.modinfo.mod_details')), root);
  function render() {
    const s = store.selected;
    const top = pane.scrollTop;
    if (!store.catalog || !s) return clear(root, empty());
    if (s.type === 'folder') return clear(root, folderView(s.path));
    const m = store.item(s.id);
    if (!m || m.kind !== 'mod') return clear(root, empty());
    clear(root, modView(m));
    pane.scrollTop = top;
  }
  let lastSel = null;
  ["catalog", "selected", "selection", "plan", "discs"].forEach(ev => store.on(ev, () => {
    const key = JSON.stringify(store.selected);
    const same = key === lastSel; lastSel = key;
    const top = pane.scrollTop; render(); pane.scrollTop = same ? top : 0;
  }));
  render();
}
