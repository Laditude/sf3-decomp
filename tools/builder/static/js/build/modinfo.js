// The Mods step's right panel, "Mod details": what the selected mod is (name, a status mark, description, authors,
// section and package, the scenarios it applies to), its Options (editable), and "Conflicts and dependencies": a table
// of type and description built from what the mod needs, what can't go with it, who needs it, the discs it reads and the
// plan's problems, each row a plain line with the technical one on hover or focus. A folder selected in the table shows
// its own summary instead.

import { h, clear, icon, badgeFor, pref } from '../dom.js';
import { store } from '../store.js';
import { settingsForm } from './options.js';
import { withTip, issuesFor, statusOf, techOf } from './common.js';

const SRC_CLASS = { 'SF3Sync': 'sf', 'Premium Disc': 'pd', 'Translation patcher': 'tp' };

export function sourcePill(m) {
  if (m.kind === 'template' || !m.badge) return null;
  return h('span', { class: 'src ' + (SRC_CLASS[m.badge] || 'sf'), title: 'Where it comes from: ' + m.badge }, m.badge);
}

export const statusIcon = s => s === 'bad' ? icon('x', 'st st-bad') : s === 'warn' ? icon('alert', 'st st-warn') : s === 'ok' ? icon('check', 'st st-ok') : null;
const statusWord = s => ({ bad: 'Problem', warn: 'Warning', ok: 'Fine', '': 'Off' })[s];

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
    rows.push({ type: 'Needs', ok: on, what: [link(r), on ? ' (on)' : ' (off: turn it on)'],
      plain: `${m.name} doesn't work without ${(store.item(r) || {}).name || r}.`, tech: `requires: ${m.id} -> ${r}; ${r} is ${on ? 'on' : 'off'}` });
  }
  // the Extensions are hidden from the tree: the mod that needs one says so here
  const uses = new Set(m.needs_extensions || []);
  for (const x of Object.values(cat.items)) if (x.extension && x.auto && x.auto.adds && x.id !== m.id && ((m.adds || []).includes(x.auto.adds) || (x.auto.adds === 'characters' && m.adds_characters))) uses.add(x.id);
  for (const r of uses) {
    const x = store.item(r), nm = ((x && x.name) || r).replace(/^./, c => c.toLowerCase());
    rows.push({ type: 'Extension', ok: store.isOn(r), what: `Uses the ${nm} (switched on for you)`,
      plain: `${m.name} uses the ${nm}. The build switches it on when this mod is on; you don't choose it.`, tech: `needs_extensions: ${m.id} -> ${r}; ${store.autoReason(r) || 'off'}` });
  }
  for (const c of m.conflicts || []) {
    const clash = store.isOn(m.id) && store.isOn(c);
    rows.push({ type: 'Conflict', ok: !clash, what: ['Can\'t be used with ', link(c)],
      plain: `${m.name} and ${(store.item(c) || {}).name || c} change the same thing, so only one can be on.`, tech: `conflicts: ${m.id} <-> ${c}; ${clash ? 'both on' : 'not both on'}` });
  }
  const neededBy = Object.values(cat.items).filter(x => x.kind === 'mod' && !x.extension && ((x.requires || []).includes(m.id) || (x.needs_extensions || []).includes(m.id)));
  for (const x of neededBy) {
    rows.push({ type: 'Needed by', ok: null, what: [link(x.id), store.isOn(x.id) ? ' (on)' : ' (off)'],
      plain: `${x.name} needs ${m.name}.${store.isOn(x.id) && !store.isOn(m.id) ? ' It is on, so this one has to be.' : ''}`, tech: `requires: ${x.id} -> ${m.id}` });
  }
  const auto = store.autoReason(m.id);
  if (m.extension) {
    rows.push({ type: 'Automatic', ok: auto ? true : null, what: auto || 'Off: nothing needs it right now',
      plain: `An Extension: you don't switch it. The build turns it on when ${m.auto && m.auto.when}.`, tech: auto || `auto.when: ${m.auto && m.auto.when}` });
  }
  for (const s of m.discs || []) {
    const d = discs[s], ok = !!d && d.state === 'ok' && d.slot === s;
    rows.push({ type: 'Disc', ok, what: `${slots[s]}: ${ok ? 'linked' : 'not linked'}`,
      plain: ok ? `${slots[s]} is linked.` : `${m.name} reads ${slots[s]}, which isn't linked yet (Step 1).`, tech: `discs: ${s}${d ? '; state ' + d.state : ''}` });
  }
  if (m.patch_data) {
    const p = store.discs && store.discs.patch, ok = !!p && p.state === 'ok';
    rows.push({ type: 'Translation', ok, what: ok ? 'Patch folder: linked' : 'Patch folder: not linked',
      plain: ok ? 'The translation patch folder is linked.' : 'Needs the translation\'s patch folder (Step 1).', tech: 'patch_data: true' });
  }
  const away = store.why(m.id);
  if (away) rows.push({ type: 'Not available', ok: false, what: away, plain: away, tech: `plan.unavailable[${m.id}]` });
  if (m.built_in) rows.push({ type: 'Built in', ok: true, what: 'The rebuilt engine already does this.', plain: m.notes || 'Nothing to apply: it stays on in every build.', tech: 'built_in: true' });
  for (const x of issuesFor(m.id)) {
    if (x.other) continue;          // a requirement or conflict: shown above with its live state
    rows.push({ type: x.level === 'bad' ? 'Problem' : x.level === 'warn' ? 'Warning' : 'Note', ok: x.level === 'bad' ? false : x.level === 'warn' ? 'warn' : null,
      what: x.text, plain: x.text, tech: techOf(x) });
  }
  return rows;
}

function depTable(m) {
  const rows = dependencyRows(m);
  if (!rows.length) return h('p', { class: 'small muted' }, 'Nothing: it needs nothing and nothing clashes with it.');
  return h('div', { class: 'deps', role: 'table', 'aria-label': 'Conflicts and dependencies' },
    h('div', { class: 'deps-head', role: 'row' }, h('span', { role: 'columnheader' }, 'Type'), h('span', { role: 'columnheader' }, 'Description')),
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
  const locked = store.isLocked(m.id), accepts = store.accepts(), away = store.why(m.id), ext = store.isExtension(m.id);
  const core = store.isCore(m.id) && !m.built_in, auto = store.autoReason(m.id), p = store.templateItem();
  const on = store.isOn(m.id);
  const toggle = h('label', { class: 'switch' },
    h('input', { type: 'checkbox', checked: on, disabled: locked || !accepts || !!away, onchange: e => store.toggle(m.id, e.target.checked) }),
    h('span', { class: 'track' }), m.built_in ? 'Built in' : ext ? (on ? 'On automatically' : 'Off: nothing needs it') : on ? 'On in your build' : 'Off');
  const note = m.built_in ? 'Locked on: nothing to turn on or off.' :
    ext ? (auto ? auto.replace(/^on because/, 'Switched on by the build because') + '.' : 'The build switches it on by itself when a mod needs it.') :
    core ? (away ? 'Not part of this template.' : "Part of Core: it can't be turned off. Its Options, if it has any, can be changed.") :
    store.isOptionalCore(m.id) && !away && accepts ? 'Part of Core and on by default, but you can turn it off.' :
    locked ? `Part of ${p.name}: it can't be turned off.` :
    away ? 'Not part of this template.' :
    !accepts ? `${p.name} keeps the original game: mods can't be added to it.` :
    m.status === 'planned' ? 'Planned: you can plan with it, but it can\'t be built yet.' : '';
  const pkg = m.category;
  return [
    h('div', { class: 'md-head' }, h('h2', null, m.name),
      h('span', { class: 'md-status ' + st, title: statusWord(st) }, statusIcon(st), h('span', { class: 'sr' }, statusWord(st)))),
    h('div', { class: 'badges' }, m.built_in ? h('span', { class: 'badge' }, icon('lock', 'lock'), 'Built in') : badgeFor(m.status), sourcePill(m),
      m._user ? h('span', { class: 'badge accent' }, 'Your mod') : null),
    h('div', { class: 'toggle-bar' }, toggle, note ? h('span', { class: 'note' }, note) : null),
    h('h4', { class: 'gold' }, 'Description'),
    m.summary ? h('p', { class: 'lead' }, m.summary) : null,
    paragraphs(m.description),
    m.notes && !m.built_in ? h('div', { class: 'callout info' }, icon('info'), h('div', null, m.notes)) : null,
    (m.changes || []).length ? [h('h4', { class: 'gold' }, 'What it changes'), h('ul', { class: 'plain' }, m.changes.map(c => h('li', null, c)))] : null,
    m.author ? [h('h4', { class: 'gold' }, 'Authors'), h('p', { class: 'desc' }, [].concat(m.author).join(', '))] : null,
    h('h4', { class: 'gold' }, 'Section and package'), chips(pkg),
    h('h4', { class: 'gold' }, 'Applies to'),
    (m.applies_to || []).length ? chips(m.applies_to, s => store.catalog.slots[s]) : h('p', { class: 'small muted' }, 'Whatever the build includes.'),
    (m.settings || []).length ? [h('h4', { class: 'gold' }, 'Options'), settingsForm(m)] : null,
    h('h4', { class: 'gold dep-h' }, 'Conflicts and dependencies'),
    depTable(m),
    makerInfo(m),
  ];
}

function makerInfo(m) {
  const src = m.source || {};
  return h('details', { class: 'maker', open: pref.get('makerOpen', false), ontoggle: e => pref.set('makerOpen', e.target.open) },
    h('summary', null, 'For mod makers'),
    h('dl', { class: 'kv' },
      h('dt', null, 'Id'), h('dd', null, h('code', null, m.id)),
      h('dt', null, 'File'), h('dd', null, h('code', null, m._file)),
      (m.switches || []).length ? [h('dt', null, 'Build switches'), h('dd', null, m.switches.map((o, i) => [i ? ', ' : '', h('code', null, o)]))] : null,
      (m.files || []).length ? [h('dt', null, 'Data files'), h('dd', null, m.files.map((f, i) => [i ? ', ' : '', h('code', null, f.path)]))] : null,
      src.type ? [h('dt', null, 'Source'), h('dd', null, src.type === 'decomp-option' ? "the rebuilt engine's source code" :
        src.type === 'translation-patcher' ? 'the translation patcher' : src.type)] : null,
      h('dt', null, 'Format'), h('dd', null, 'docs/BUILDER_MODS.md')));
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
    h('div', { class: 'badges' }, node.locked ? h('span', { class: 'badge' }, icon('lock', 'lock'), 'Locked') : null,
      node.package ? h('span', { class: 'badge' }, 'Package') : null,
      mods.length ? h('span', { class: 'badge' + (on ? ' accent' : '') }, `${on} of ${mods.length} on`) : null),
    node.description ? [h('h4', { class: 'gold' }, 'Description'), h('p', { class: 'lead' }, node.description)] : null,
    order ? h('p', { class: 'muted small' }, `Load order: ${order} of ${cat.sections.length} (${cat.sections[order - 1]}).`) : null,
    node.locked ? h('p', { class: 'muted small' }, 'Locked: nothing in here can be switched off. Open any item to read what it does.') : null,
    mods.length && store.accepts() && !node.locked ? h('div', { class: 'row', style: { margin: '10px 0 4px' } },
      h('button', { class: 'btn btn-sm', type: 'button', onclick: () => store.setMany(mods, true) }, 'Turn all on'),
      h('button', { class: 'btn btn-sm', type: 'button', onclick: () => store.setMany(mods, false) }, 'Turn all off')) : null,
  ];
}

function empty() {
  return h('div', { class: 'empty-details' }, h('div', null, icon('layers'), h('p', null, 'Pick a mod in the table to read about it.')));
}

export function mountModInfo(pane) {
  const root = h('div', { class: 'modinfo' });
  pane.append(h('h3', { class: 'gold', id: 'md-h' }, 'Mod details'), root);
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
