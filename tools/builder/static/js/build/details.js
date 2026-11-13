// The middle pane: the selected template, mod or folder. A mod shows what it changes, what it needs, its Options
// (a mod's `settings` in the manifest, shown to users as Options), what it works with, and a section for mod makers.

import { h, clear, icon, badgeFor, pref } from '../dom.js';
import { store } from '../store.js';
import { pick } from '../api.js';
import { go } from '../router.js';
import { sourcePill } from './tree.js';

export function mountDetails(pane) {
  const root = h('div', { class: 'details' });
  pane.append(root);

  function render() {
    const s = store.selected;
    if (!store.catalog || !s) return clear(root, empty());
    if (s.type === 'folder') return clear(root, folderView(s.path));
    const m = store.item(s.id);
    if (!m) return clear(root, empty());
    clear(root, m.kind === 'template' ? templateView(m) : modView(m));
    pane.scrollTop = 0;
  }
  ['catalog', 'selected', 'plan', 'discs'].forEach(ev => store.on(ev, () => {
    const top = pane.scrollTop; render(); if (ev !== 'selected') pane.scrollTop = top;
  }));
  render();
}

function empty() {
  return h('div', { class: 'empty-details' }, h('div', null, icon('layers'), h('p', null, 'Choose a template or a mod on the left.')));
}

function crumbs(path, extra) {
  const parts = [];
  path.forEach((p, i) => {
    if (i) parts.push(h('span', { class: 'sep' }, '/'));
    parts.push(h('a', { href: '#build', onclick: e => { e.preventDefault(); store.select({ type: 'folder', path: path.slice(0, i + 1) }); } }, p));
  });
  return h('div', { class: 'crumbs' }, parts, extra);
}

// "Loads 1st of 7: Core": where an item's section is in the load order
function loadLine(order) {
  const n = (store.catalog.sections || []).length;
  return order ? h('p', { class: 'muted small loadline' }, `Load order: ${order} of ${n} (${store.catalog.sections[order - 1]}).`) : null;
}

function section(title, ...body) { return h('div', { class: 'dsection' }, h('h4', null, title), body); }

function paragraphs(text) {
  return (text || '').split(/\n\s*\n/).filter(Boolean).map(t => h('p', { class: 'desc' }, t));
}

function itemLink(id, extra) {
  const m = store.item(id);
  if (!m) return null;
  const on = m.kind === 'mod' && store.isOn(id);
  return h('button', { class: 'item-link', type: 'button', onclick: () => store.select({ type: 'item', id }) },
    icon(on ? 'checkCircle' : m.kind === 'template' ? 'layers' : 'box'),
    h('span', { class: 'tname' }, m.name), extra, m.built_in ? h('span', { class: 'badge' }, 'Built in') : m.status === 'planned' ? h('span', { class: 'badge planned' }, 'Planned') : null);
}

// the discs (and patch data) an item needs, each with whether the player's is ready
function needs(m) {
  const chips = [];
  const discs = (store.discs && store.discs.discs) || {};
  for (const s of m.discs || []) {
    const d = discs[s];
    const ok = d && d.state === 'ok' && d.slot === s &&
      (!(m.disc_forms || {})[s] || m.disc_forms[s] === 'either' || (m.disc_forms[s] === 'translated') === !!d.translated);
    const form = (m.disc_forms || {})[s];
    chips.push(h('button', {
      class: 'chip ' + (d ? (ok ? 'ok' : 'bad') : ''), type: 'button', title: d ? d.summary : '',
      onclick: () => go('discs'),
    }, icon(d ? (ok ? 'checkCircle' : 'xCircle') : 'disc'), store.catalog.slots[s],
      form === 'translated' ? ' (English translation image)' : form === 'original' ? ' (original disc)' : ''));
  }
  if (m.patch_data) {
    const p = store.discs && store.discs.patch;
    const item = m.source && m.source.item;
    const has = p && p.state === 'ok' && (!item || (p.items || []).includes(item));
    chips.push(h('button', { class: 'chip ' + (p ? (has ? 'ok' : 'bad') : ''), type: 'button', onclick: () => go('discs') },
      icon(p ? (has ? 'checkCircle' : 'xCircle') : 'folder'), 'The translation\'s patch folders (your own download)'));
  }
  return chips.length ? h('div', { class: 'chips' }, chips) : h('p', { class: 'muted small' }, 'No disc of its own: it works with whatever the build includes.');
}

function modView(m) {
  const on = store.isOn(m.id), locked = store.isLocked(m.id), accepts = store.accepts();
  const p = store.templateItem();
  const plan = store.plan;
  const issues = plan ? plan.issues.filter(x => x.item === m.id) : [];
  const away = store.why(m.id);
  const core = store.isCore(m.id) && !m.built_in, ext = store.isExtension(m.id), auto = store.autoReason(m.id);
  const toggle = h('label', { class: 'switch' },
    h('input', { type: 'checkbox', checked: on, disabled: locked || !accepts || !!away, onchange: e => store.toggle(m.id, e.target.checked) }),
    h('span', { class: 'track' }), m.built_in ? 'Built in' : ext ? (on ? 'On automatically' : 'Off: nothing needs it') : on ? 'On in your build' : 'Off');
  const neededBy = Object.values(store.catalog.items).filter(x => (x.requires || []).includes(m.id) || (x.needs_extensions || []).includes(m.id)).map(x => x.id);
  const loadOrder = ((store.catalog.sections || []).indexOf(m.category[0]) + 1);
  const src = m.source || {};
  return [
    crumbs(m.category),
    h('div', { class: 'dhead' }, h('h2', null, m.name), h('div', { class: 'badges' },
      m.built_in ? h('span', { class: 'badge' }, icon('lock', 'lock'), 'Built in') : badgeFor(m.status),
      sourcePill(m), m._user ? h('span', { class: 'badge accent' }, 'Your mod') : null)),
    m.summary ? h('p', { class: 'lead' }, m.summary) : null,
    loadLine(loadOrder),
    ext ? h('div', { class: 'callout info' }, icon('info'), h('div', null, h('b', null, 'An Extension. '),
      `You don't switch it: the build turns it on when ${m.auto.when}.`, auto ? [' Right now it is ', h('b', null, auto), '.'] : ' Nothing in your build needs it right now.')) : null,
    h('div', { class: 'toggle-bar' }, toggle,
      h('span', { class: 'note' }, m.built_in ? 'Locked on: nothing to turn on or off.' :
        ext ? (auto ? auto.replace(/^on because/, 'Switched on by the build because') + '.' : 'The build switches it on by itself when a mod needs it.') :
        core ? (away ? 'Not part of this template.' : "Part of Core: it can't be turned off. Its Options, if it has any, can be changed.") :
        locked ? `Part of ${p.name}: it can't be turned off.` :
        away ? 'Not part of this template.' :
        !accepts ? `${p.name} keeps the original game: mods can't be added to it.` :
        m.status === 'planned' ? 'Planned: you can plan with it, but it can\'t be built yet.' : '')),
    m.built_in ? h('div', { class: 'callout info' }, icon('lock', 'lock'), h('div', null,
      h('b', null, 'Built in. '), 'The rebuilt engine already does this, so there is nothing to apply. It stays on in every build.')) : null,
    away ? h('div', { class: 'callout' }, icon('info'), h('div', null, h('b', null, `Not in ${p.name}. `), away)) : null,
    issues.map(x => h('div', { class: 'callout ' + (x.level === 'bad' ? 'bad' : x.level === 'warn' ? 'warn' : 'info') },
      icon(x.level === 'info' ? 'info' : 'alert'), h('div', null, x.text))),
    paragraphs(m.description),
    m.notes && !m.built_in ? h('div', { class: 'callout info' }, icon('info'), h('div', null, m.notes)) : null,
    (m.changes || []).length ? section('What it changes', h('ul', { class: 'plain' }, m.changes.map(c => h('li', null, c)))) : null,
    (m.applies_to || []).length ? section('Scenarios it changes', h('div', { class: 'chips' }, m.applies_to.map(s => h('span', { class: 'chip' }, store.catalog.slots[s])))) : null,
    m.built_in ? null : section('What it needs', needs(m)),
    (m.settings || []).length ? section('Options', settingsForm(m)) : null,
    (m.files || []).length ? section('Data files', filesList(m)) : null,
    (m.requires || []).length || (m.needs_extensions || []).length || (m.conflicts || []).length || neededBy.length ? section('Works with',
      (m.requires || []).length || (m.needs_extensions || []).length ? h('div', { class: 'field' }, h('span', { class: 'field-label' }, 'Needs'), h('div', { class: 'item-list' }, [...m.requires, ...(m.needs_extensions || [])].map(id => itemLink(id)))) : null,
      neededBy.length ? h('div', { class: 'field' }, h('span', { class: 'field-label' }, 'Needed by'), h('div', { class: 'item-list' }, neededBy.map(id => itemLink(id)))) : null,
      (m.conflicts || []).length ? h('div', { class: 'field' }, h('span', { class: 'field-label' }, 'Can\'t be used with'), h('div', { class: 'item-list' }, m.conflicts.map(id => itemLink(id)))) : null) : null,
    src.type === 'translation-patcher' ? section('From the translation patcher',
      h('p', { class: 'desc' }, `In the patcher this is "${src.item}", ${src.default_on ? 'on' : 'off'} by default.`)) : null,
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
      m.kind === 'template' ? [h('dt', null, 'Build recipe'), h('dd', null, h('code', null, m.recipe || 'none'))] : null,
      (m.switches || []).length ? [h('dt', null, 'Build switches'), h('dd', null, m.switches.map((o, i) => [i ? ', ' : '', h('code', null, o)]))] : null,
      (m.files || []).length ? [h('dt', null, 'Data files'), h('dd', null, m.files.map((f, i) => [i ? ', ' : '', h('code', null, f.path)]))] : null,
      src.type ? [h('dt', null, 'Source'), h('dd', null, src.type === 'decomp-option' ? 'the rebuilt engine\'s source code' :
        src.type === 'translation-patcher' ? 'the translation patcher' : src.type)] : null,
      h('dt', null, 'Format'), h('dd', null, 'docs/BUILDER_MODS.md')));
}

// a mod's data files: where each is in the mod's folder, what kind it is, and what it replaces or adds
function filesList(m) {
  const cats = store.catalog.file_categories || {};
  return h('div', { class: 'table-wrap' }, h('table', { class: 'list' },
    h('thead', null, h('tr', null, h('th', null, 'File'), h('th', null, 'Kind'), h('th', null, 'What it does'))),
    h('tbody', null, m.files.map(f => h('tr', null,
      h('td', null, h('code', null, f.path)),
      h('td', null, cats[f.category] || f.category),
      h('td', null, `${f.action === 'adds' ? 'Adds' : 'Replaces'}: ${f.what}`))))));
}

function settingsForm(m) {
  const vals = store.modSettings[m.id] || {};
  const v = s => (s.id in vals ? vals[s.id] : s.default);
  const set = (s, x) => store.setSetting(m.id, s.id, x);
  const fields = m.settings.map(s => {
    const id = `set-${m.id}-${s.id}`;
    let control;
    if (s.type === 'bool') {
      control = h('label', { class: 'switch' }, h('input', { id, type: 'checkbox', checked: !!v(s), onchange: e => set(s, e.target.checked) }),
        h('span', { class: 'track' }), s.label);
      return h('div', { class: 'field' }, control, s.help ? h('span', { class: 'help' }, s.help) : null);
    }
    if (s.type === 'choice') {
      if (s.choices.length <= 4) {
        control = h('div', { role: 'radiogroup', 'aria-label': s.label, style: { display: 'grid', gap: '6px' } },
          s.choices.map(c => h('label', { class: 'check' },
            h('input', { type: 'radio', name: id, checked: v(s) === c.value, onchange: () => set(s, c.value) }), c.label)));
      } else {
        control = h('select', { id, class: 'input', onchange: e => set(s, e.target.value) },
          s.choices.map(c => h('option', { value: c.value, selected: v(s) === c.value }, c.label)));
      }
    } else if (s.type === 'int' || s.type === 'seed') {
      const rg = ((store.plan && store.plan.setting_ranges || {})[m.id] || {})[s.id] || {};   // the template's narrower range
      const lo = rg.min !== undefined ? Math.max(rg.min, s.min ?? rg.min) : s.min, hi = rg.max !== undefined ? Math.min(rg.max, s.max ?? rg.max) : s.max;
      const inp = h('input', { id, class: 'input', type: 'number', value: v(s) ?? '', min: lo, max: hi, style: { maxWidth: '180px' },
        onchange: e => set(s, e.target.value === '' ? null : Number(e.target.value)) });
      control = s.type === 'seed' ? h('div', { class: 'row' }, inp, h('button', { class: 'btn', type: 'button', onclick: () => {
        const x = 1 + Math.floor(Math.random() * Math.min(s.max || 2147483647, 2147483646)); inp.value = x; set(s, x);
      } }, icon('shuffle'), 'New seed')) : inp;
    } else if (s.type === 'folder') {
      const inp = h('input', { id, class: 'input mono', value: v(s) || '', onchange: e => set(s, e.target.value) });
      control = h('div', { class: 'row' }, h('div', { class: 'grow' }, inp), h('button', { class: 'btn', type: 'button', onclick: async () => {
        const p = await pick('folder', inp.value); if (p) { inp.value = p; set(s, p); }
      } }, 'Browse'));
    } else {
      control = h('input', { id, class: 'input', value: v(s) || '', onchange: e => set(s, e.target.value) });
    }
    return h('div', { class: 'field' }, h('label', { for: id }, s.label), control, s.help ? h('span', { class: 'help' }, s.help) : null);
  });
  return h('div', { class: 'settings-box' + (m.status === 'planned' ? ' disabled' : '') },
    m.status === 'planned' ? h('div', { class: 'callout planned' }, icon('info'), h('div', null, 'These options are kept with your choices and take effect once this mod is ready.')) : null,
    fields);
}

function templateView(m) {
  const chosen = store.template === m.id;
  const cat = store.catalog;
  const defaults = (m.defaults || []).filter(id => cat.items[id]);
  const byGroup = {};
  for (const id of defaults) { const g = cat.items[id].category.join(' / '); (byGroup[g] = byGroup[g] || []).push(id); }
  return [
    crumbs(m.category),
    h('div', { class: 'dhead' }, h('h2', null, m.name), h('div', { class: 'badges' }, badgeFor(m.status),
      chosen ? h('span', { class: 'badge accent' }, icon('check'), 'Chosen') : null)),
    m.summary ? h('p', { class: 'lead' }, m.summary) : null,
    chosen ? null : h('div', { class: 'toggle-bar' }, h('button', { class: 'btn btn-primary', type: 'button', onclick: () => store.setTemplate(m.id) }, 'Use this template'),
      h('span', { class: 'note' }, 'Your mod choices for each template are kept when you switch.')),
    m.status === 'planned' ? h('div', { class: 'callout planned' }, icon('info'), h('div', null,
      'Planned: you can choose it and plan your build with it, but it can\'t be built yet.')) : null,
    m.developer ? h('div', { class: 'callout' }, icon('info'), h('div', null,
      'A developer item: a testing tool, not something to play. It shows because "Show developer items" is on.')) : null,
    paragraphs(m.description),
    (m.changes || []).length ? section('What it changes', h('ul', { class: 'plain' }, m.changes.map(c => h('li', null, c)))) : null,
    m.accepts !== 'none' ? h('p', { class: 'muted small' }, "Core (the campaigns, fixes and quality-of-life changes this template can take) is always on and can't be switched off. The Extensions the chosen mods need turn on by themselves.") : null,
    (m.includes || []).length ? section('Always included', h('div', { class: 'item-list' }, m.includes.map(id => itemLink(id, icon('lock'))))) : null,
    m.accepts === 'none' ? section('Mods', h('p', { class: 'desc' }, 'None: this template keeps the original game, so mods can\'t be added to it.')) :
      section(`Starts with ${defaults.length} change${defaults.length === 1 ? '' : 's'} on`,
        defaults.length ? Object.entries(byGroup).map(([g, ids]) => h('details', { class: 'maker', style: { marginTop: '6px' } },
          h('summary', null, `${g} (${ids.length})`), h('div', { class: 'item-list', style: { marginTop: '6px' } }, ids.map(id => itemLink(id))))) :
          h('p', { class: 'desc' }, 'None; add any you like.'),
        h('p', { class: 'muted small', style: { marginTop: '8px' } }, 'You can turn these off and add others in the tree.'),
        chosen ? h('button', { class: 'btn btn-sm', type: 'button', onclick: () => store.resetTemplate() }, icon('refresh'), 'Back to these') : null),
    section('What it needs', needs(m)),
    m.accepts !== 'none' ? section('Built for', h('div', { class: 'item-list' }, m.targets.map(t => h('div', { class: 'item-link static' },
      icon('disc'), h('span', { class: 'tname' }, h('b', null, cat.targets[t].name), ' ', cat.targets[t].text),
      t === m.target ? h('span', { class: 'badge' }, 'Starts here') : null)))) : null,
    makerInfo(m),
  ];
}

function folderView(path) {
  const cat = store.catalog;
  let nodes = cat.tree, node = null;
  for (const p of path) { node = nodes.find(n => n.type === 'folder' && n.name === p); if (!node) break; nodes = node.children; }
  if (!node) return empty();
  const ids = [];
  (function walk(ch) { for (const c of ch) c.type === 'folder' ? walk(c.children) : ids.push(c.id); })(node.children);
  const mods = ids.filter(id => cat.items[id].kind === 'mod');
  const on = mods.filter(id => store.isOn(id)).length;
  const avail = ids.filter(id => cat.items[id].status === 'available').length;
  const locked = node.locked;
  return [
    crumbs(path.slice(0, -1)),
    h('div', { class: 'dhead' }, h('h2', null, node.name),
      h('div', { class: 'badges' }, locked ? h('span', { class: 'badge' }, icon('lock', 'lock'), 'Locked') : null,
        node.package ? h('span', { class: 'badge' }, 'Package') : null,
        mods.length ? h('span', { class: 'badge' + (on ? ' accent' : '') }, `${on} of ${mods.length} on`) : null)),
    node.description ? h('p', { class: 'lead' }, node.description) : null,
    loadLine(node.load_order),
    locked ? h('p', { class: 'muted small' }, 'Locked: nothing in here can be switched off. Open any item to read what it does.') : null,
    h('p', { class: 'muted small' }, ids.length ? `${ids.length} item${ids.length === 1 ? '' : 's'}: ${avail} available, ${ids.length - avail} planned.` : 'Nothing here yet.'),
    mods.length && store.accepts() && !locked ? h('div', { class: 'row', style: { margin: '10px 0 4px' } },
      h('button', { class: 'btn btn-sm', type: 'button', onclick: () => store.setMany(mods, true) }, 'Turn all on'),
      h('button', { class: 'btn btn-sm', type: 'button', onclick: () => store.setMany(mods, false) }, 'Turn all off')) : null,
    h('div', { class: 'dsection' },
      h('div', { class: 'item-list' }, node.children.filter(c => c.type !== 'folder').map(c => itemLink(c.id))),
      node.children.filter(c => c.type === 'folder').map(c => h('div', { class: 'field', style: { marginTop: '16px' } },
        h('h4', null, c.name), h('div', { class: 'item-list' }, (function list(ch) {
          return ch.flatMap(x => x.type === 'folder' ? list(x.children) : [itemLink(x.id)]);
        })(c.children))))),
  ];
}
