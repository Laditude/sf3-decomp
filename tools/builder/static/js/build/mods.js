// Step 2, "Mods and components": the sections as categories with counts (left), a search box, the RAM / storage bars and
// the tree table "Mod / Component | Selection | Status" (centre), and "Mod details" (right). Core rows show locked and
// Extensions show "auto". The footer holds Deselect All (never Core), Import and Export Selection and Add Custom Mod.

import { h, clear, icon, highlight, pref, toast, confirmBox } from '../dom.js';
import { store } from '../store.js';
import { api } from '../api.js';
import { mountBars } from './bars.js';
import { mountModInfo, sourcePill } from './modinfo.js';
import { statusOf, withTip, hideTip } from './common.js';

const key = path => path.join('/');
const CAT_ICON = { All: 'layers', Core: 'lock', Gaiden: 'map', Sync: 'route', Characters: 'user', Packages: 'box', Mods: 'patch', Tweaks: 'sliders' };

export function mountMods(page) {
  const cats = h('ul', { class: 'cats', role: 'listbox', 'aria-label': 'Category' });
  const search = h('input', { class: 'input', type: 'search', placeholder: 'Search mods and components', 'aria-label': 'Search mods and components' });
  const showPlanned = h('input', { type: 'checkbox', checked: pref.get('showPlanned', true) });
  const count = h('span', { class: 'count small muted', 'aria-live': 'polite' });
  const bars = h('div', { class: 'tbars', role: 'group', 'aria-label': 'Memory and storage' });
  const strip = h('div', { class: 'tstrip' });
  const body = h('div', { class: 'wt-body', role: 'treegrid', 'aria-label': 'Mods and components' });
  const details = h('section', { class: 'panel wiz-details', 'aria-labelledby': 'md-h' });
  page.append(h('div', { class: 'wiz-cols mods-cols' },
    h('section', { class: 'panel wiz-cats', 'aria-labelledby': 'cats-h' }, h('h3', { class: 'gold', id: 'cats-h' }, 'Select a category'), cats),
    h('section', { class: 'wiz-centre', 'aria-label': 'Mods' },
      h('div', { class: 'wt-search' }, h('div', { class: 'search' }, icon('search'), search),
        h('label', { class: 'check small' }, showPlanned, 'Show planned'), count),
      bars, strip,
      h('div', { class: 'wt-table' },
        h('div', { class: 'wt-head', role: 'row' }, h('span', { role: 'columnheader' }, 'Mod / Component'), h('span', { role: 'columnheader' }, 'Selection'), h('span', { role: 'columnheader' }, 'Status')),
        body)),
    details));
  mountBars(bars);
  mountModInfo(details);

  let category = pref.get('category', 'All');
  let open = null;                       // keys of the open rows
  const saveOpen = () => pref.set('wopen', [...open]);
  const showAway = () => pref.get('showUnavailable', false);

  const hiddenDev = m => m.developer && !store.showDeveloper();
  const hiddenAway = m => m.kind === 'mod' && !!store.why(m.id) && !showAway();
  const hiddenUnlinked = m => m.kind === 'mod' && store.notLinked(m.id);
  const usable = m => m.kind === 'mod' && !store.isExtension(m.id) && !hiddenDev(m) && !hiddenAway(m) && !hiddenUnlinked(m);

  function sectionNode(name) { return store.catalog.tree.find(n => n.type === 'folder' && n.name === name); }
  function modsIn(children) {
    const out = [];
    (function walk(ch) { for (const c of ch) c.type === 'folder' ? (!(c.developer && !store.showDeveloper()) && walk(c.children)) : out.push(store.catalog.items[c.id]); })(children);
    return out.filter(usable);
  }

  // ---- categories
  function renderCats() {
    const names = ['All', ...store.catalog.sections];
    const total = n => n === 'All' ? store.catalog.sections.reduce((a, s) => a + (sectionNode(s) ? modsIn(sectionNode(s).children).length : 0), 0)
      : (sectionNode(n) ? modsIn(sectionNode(n).children).length : 0);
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
      }, icon(CAT_ICON[n] || 'box', 'cat-icon'), h('span', { class: 'cat-name' }, n), h('span', { class: 'cat-count' }, String(total(n)))));
    }));
  }

  // ---- the table: rows are built from the catalog's tree, then drawn
  function visibleMod(m, q) {
    if (!usable(m)) return false;
    if (!showPlanned.checked && m.status === 'planned' && !store.isOn(m.id)) return false;
    if (!q) return true;
    const s = (m.name + ' ' + (m.summary || '') + ' ' + (m.badge || '') + ' ' + (m.source && m.source.item || '') + ' ' + (m.switches || []).join(' ') + ' ' + (m.files || []).map(f => f.path).join(' ')).toLowerCase();
    return s.includes(q.toLowerCase());
  }
  const components = m => [
    ...(m.switches || []).map(s => ({ name: s, kind: 'Engine switch', what: 'A compile-time switch the rebuilt engine turns on for this mod.' })),
    ...(m.files || []).map(f => ({ name: f.path, kind: (store.catalog.file_categories || {})[f.category] || f.category, what: `${f.action === 'adds' ? 'Adds' : 'Replaces'}: ${f.what}` })),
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
    const secs = category === 'All' ? store.catalog.tree.filter(n => n.type === 'folder' && store.catalog.sections.includes(n.name))
      : [sectionNode(category)].filter(Boolean);
    if (category === 'All') rows.push(...walk(secs, 0));
    else rows.push(...walk(secs[0] ? secs[0].children : [], 0));
    return { rows, shown };
  }

  const selText = r => {
    const m = r.m;
    if (m.built_in) return ['Built in', 'locked'];
    if (store.isExtension(m.id)) return [store.isOn(m.id) ? 'auto: on' : 'auto: off', 'auto'];
    if (store.isCore(m.id)) return ['locked', 'locked'];
    if (store.why(m.id)) return ['n/a', 'off'];
    if (store.isLocked(m.id)) return ['locked', 'locked'];
    return store.isOn(m.id) ? ['On', 'on'] : ['Off', 'off'];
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
          c.locked ? h('span', { title: 'Locked: nothing in it can be switched off' }, icon('lock', 'lock')) : null,
          c.load_order ? h('span', { class: 'lo', title: `Load order ${c.load_order} of ${store.catalog.sections.length}` }, String(c.load_order)) : null),
        h('div', { class: 'wt-c wt-sel ' + tone, role: 'gridcell' }, `${on}/${n}`),
        h('div', { class: 'wt-c wt-st', role: 'gridcell' }, bad ? icon('x', 'st st-bad') : null, bad ? h('span', { class: 'sr' }, 'Problem') : null));
    }
    if (r.kind === 'comp') {
      const on = store.isOn(r.m.id);
      return withTip(h('div', Object.assign(base, { class: 'wt-row comp', 'aria-selected': 'false', onclick: () => store.select({ type: 'item', id: r.m.id }) }),
        h('div', { class: 'wt-c wt-name', role: 'gridcell' }, h('code', { class: 'tname' }, highlight(r.comp.name, q)), h('span', { class: 'ckind' }, r.comp.kind)),
        h('div', { class: 'wt-c wt-sel off', role: 'gridcell' }, on ? 'part of it' : ''),
        h('div', { class: 'wt-c wt-st', role: 'gridcell' }, on ? icon('check', 'st st-ok') : null)), r.comp.what, r.comp.name);
    }
    const m = r.m, isOn = store.isOn(m.id), locked = store.isLocked(m.id) || m.built_in;
    const dim = !store.accepts() || !!store.why(m.id) || m.built_in;
    const [txt, tone] = selText(r), st = statusOf(m.id);
    const auto = store.isExtension(m.id) ? store.autoReason(m.id) : '';
    const input = h('input', { type: 'checkbox', checked: isOn, disabled: locked || dim, tabindex: '-1',
      'aria-label': 'Turn on ' + m.name, onclick: e => e.stopPropagation(), onchange: e => store.toggle(m.id, e.target.checked) });
    const lockTip = m.built_in ? `Built in. ${m.notes || ''}` : store.isCore(m.id) ? (store.isExtension(m.id) ? (auto ? `Automatic: ${auto}` : 'Automatic: it turns on when a mod needs it') : "Core: always on, it can't be switched off") : `Part of ${store.templateItem().name}`;
    const row = h('div', Object.assign(base, {
      class: `wt-row mod${sel ? ' selected' : ''}${dim ? ' dim' : ''}${m.status === 'planned' ? ' planned' : ''}`, 'aria-selected': String(!!sel),
      'aria-expanded': r.comps ? String(r.open) : undefined, title: m.summary || undefined,
      onclick: () => store.select({ type: 'item', id: m.id }),
    }),
      h('div', { class: 'wt-c wt-name', role: 'gridcell' },
        r.comps ? h('button', { class: 'caret-btn' + (r.open ? ' open' : ''), type: 'button', tabindex: '-1', 'aria-label': (r.open ? 'Hide' : 'Show') + ' the components of ' + m.name,
          onclick: e => { e.stopPropagation(); r.open ? open.delete(r.key) : open.add(r.key); saveOpen(); render(); } }, icon('caret', 'caret')) : h('span', { class: 'caret-gap' }),
        input, h('span', { class: 'tname' }, highlight(m.name, q)),
        locked && !m.built_in ? withTip(h('span', { class: 'lockwrap', tabindex: '-1' }, icon('lock', 'lock')), lockTip) : null,
        m._user ? h('span', { class: 'badge accent' }, 'Yours') : null,
        m.status === 'planned' && !m.built_in ? h('span', { class: 'pdot', title: 'Planned: it can be ticked to plan with, but not built yet' }) : null,
        m.built_in ? h('span', { class: 'src built' }, icon('lock', 'lock'), 'Built in') : sourcePill(m)),
      h('div', { class: 'wt-c wt-sel ' + tone, role: 'gridcell', title: auto || undefined }, tone === 'locked' ? icon('lock', 'lock') : null, txt),
      h('div', { class: 'wt-c wt-st', role: 'gridcell' }, st === 'bad' ? icon('x', 'st st-bad') : st === 'warn' ? icon('alert', 'st st-warn') : st === 'ok' ? icon('check', 'st st-ok') : null,
        st ? h('span', { class: 'sr' }, { bad: 'Problem', warn: 'Warning', ok: 'Fine' }[st]) : null));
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
    }
    renderCats();
    const q = search.value.trim();
    const top = body.scrollTop;
    const focusKey = document.activeElement && document.activeElement.dataset && document.activeElement.closest('.wt-body') ? document.activeElement.dataset.key : null;
    const { rows, shown } = buildRows(q);
    clear(body);
    if (!rows.length) body.append(h('div', { class: 'tree-empty' }, q ? 'Nothing matches.' : 'Nothing here.'));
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
      showAway() ? `Showing ${away} items ${p.name} can't take. ` : `${away} items that don't suit ${p.name} are hidden. `,
      h('a', { href: '#build/mods', onclick: e => { e.preventDefault(); pref.set('showUnavailable', !showAway()); render(); } }, showAway() ? 'Hide them' : 'Show them')));
    if (p && !store.accepts()) body.prepend(h('div', { class: 'tree-section-note' }, icon('info'), ' ', `${p.name} keeps the original game: mods can't be added to it.`));
    count.textContent = q ? `${shown} found` : `${shown} mods`;
    renderStrip();
  }

  // ---- "Built for" and "Saves to": what the bars are measured against
  function renderStrip() {
    const plan = store.currentPlan(), cat = store.catalog, p = store.templateItem();
    if (!plan || !p) return clear(strip);
    const tsel = h('select', { class: 'input sel-sm', 'aria-label': 'What the build is for', onchange: e => store.setTarget(e.target.value) },
      Object.keys(cat.targets).map(t => h('option', { value: t, selected: plan.target === t, disabled: !p.targets.includes(t) || undefined }, cat.targets[t].name)));
    const allowed = plan.save_targets || ['internal'];
    const ssel = h('select', { class: 'input sel-sm', 'aria-label': 'Where the game saves', onchange: e => store.setSaveTarget(e.target.value) },
      Object.keys(cat.save_targets).map(t => h('option', { value: t, selected: plan.save_target === t, disabled: !allowed.includes(t) || undefined }, cat.save_targets[t].name)));
    clear(strip, h('label', null, 'Built for ', tsel), h('label', null, 'Saves to ', ssel),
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
  ['catalog', 'selection', 'selected', 'plan', 'developer', 'discs'].forEach(ev => store.on(ev, render));
  // an item chosen elsewhere (a link in the details): its section and folders open so the row is there to see
  store.on('selected', node => {
    if (!node || node.type !== 'item' || !store.item(node.id) || !open) return;
    const m = store.item(node.id);
    let changed = false;
    if (category !== 'All' && category !== m.category[0] && m.category[0]) { category = 'All'; pref.set('category', 'All'); changed = true; }
    for (let i = 1; i <= m.category.length; i++) { const k = 'f:' + m.category.slice(0, i).join('/'); if (!open.has(k)) { open.add(k); changed = true; } }
    if (changed) { saveOpen(); render(); }
    const r = body.querySelector(`[data-key="${CSS.escape('m:' + node.id)}"]`);
    if (r) r.scrollIntoView({ block: 'nearest' });
  });
  render();

  // ---- the footer's buttons
  const fileInput = h('input', { type: 'file', accept: '.json,application/json', hidden: true, onchange: async e => {
    const f = e.target.files[0]; e.target.value = '';
    if (!f) return;
    try {
      const r = store.importSelection(JSON.parse(await f.text()));
      toast(`Loaded ${r.kept} mods for ${store.templateItem().name}` + (r.dropped ? `; ${r.dropped} this builder doesn't know were left out.` : '.'));
    } catch (err) { toast(err.message || 'That file could not be read.'); }
  } });
  const left = h('div', { class: 'foot-group' },
    h('button', { class: 'btn', type: 'button', onclick: async () => {
      const n = store.enabled().filter(id => !store.isLocked(id) && !store.isOptionalCore(id)).length
        + Object.keys(store.catalog.items).filter(id => store.isOptionalCore(id) && store.isOn(id)).length;
      if (!n) return toast('Nothing to turn off: only the locked part of Core is on.');
      if (await confirmBox('Deselect all?', `Turns off ${n} mod${n === 1 ? '' : 's'}. Core's locked parts stay on: they can't be switched off.`, 'Deselect all')) { store.deselectAll(); toast(`${n} mods turned off. Core's locked parts stay on.`); }
    } }, 'Deselect All'),
    h('button', { class: 'btn', type: 'button', onclick: () => fileInput.click() }, 'Import Selection'),
    h('button', { class: 'btn', type: 'button', onclick: () => {
      const blob = new Blob([JSON.stringify(store.exportSelection(), null, 1)], { type: 'application/json' });
      const a = h('a', { href: URL.createObjectURL(blob), download: `sf3sync-selection-${store.template}.json` });
      document.body.append(a); a.click(); a.remove(); setTimeout(() => URL.revokeObjectURL(a.href), 2000);
      toast('Selection saved as a file: Import Selection loads it again.');
    } }, 'Export Selection'),
    h('button', { class: 'btn', type: 'button', onclick: async () => {
      const dir = store.info.user_mods;
      if (await confirmBox('Add a custom mod', `Put your mod's folder (a mod.json and its data files) in:\n${dir}\nIt shows in the table with a "Yours" badge. The format is in docs/BUILDER_MODS.md. A guided form for making a mod here is coming.`, 'Open that folder', 'Close')) {
        try { const r = await api.reveal(dir); if (r && r.ok === false) toast(r.message || 'That folder is not there yet: make it, then put the mod in it.'); } catch (e) { toast(e.message); }
      }
    } }, 'Add Custom Mod'),
    fileInput);
  return { left, onShow: render };
}
