// The left pane: templates (radio) and mods (checkboxes) in the catalog's folder tree, grouped by what they do. Each
// mod has a small badge saying where it comes from (SF3Sync, Premium Disc, Translation patcher). Planned items show
// by default; items the chosen template can't take are hidden (with a note and a way to show them); the Developer
// package (Debug) and the Base template show only when "Show developer items" is on. Top to bottom the sections are
// Templates, then Core (collapsed, locked: nothing in it can be switched off), Gaiden, Sync, Characters, Packages, Mods,
// Tweaks; a small number on a section is its load order. Core's Campaigns and Translation show only when linked;
// Extensions turn themselves on, with the reason. Clicking a row shows it on the right; the radio or checkbox
// changes the build.

import { h, clear, icon, highlight, pref } from '../dom.js';
import { store } from '../store.js';

const key = path => path.join('/');
const SRC_CLASS = { 'SF3Sync': 'sf', 'Premium Disc': 'pd', 'Translation patcher': 'tp' };

export function sourcePill(m) {
  if (m.kind === 'template' || !m.badge) return null;
  return h('span', { class: 'src ' + (SRC_CLASS[m.badge] || 'sf'), title: 'Where it comes from: ' + m.badge }, m.badge);
}

export function mountTree(pane) {
  const search = h('input', { class: 'input', type: 'search', placeholder: 'Search mods and templates', 'aria-label': 'Search mods and templates' });
  const showPlanned = h('input', { type: 'checkbox', checked: pref.get('showPlanned', true) });
  const showDev = h('input', { type: 'checkbox', checked: store.showDeveloper() });
  const count = h('span', { class: 'count' });
  const list = h('div', { class: 'tree', role: 'tree', 'aria-label': 'Templates and mods' });
  pane.append(
    h('div', { class: 'tree-tools' },
      h('div', { class: 'search' }, icon('search'), search),
      h('div', { class: 'tree-filters' }, h('label', { class: 'check' }, showPlanned, 'Show planned'), count),
      h('div', { class: 'tree-filters' }, h('label', { class: 'check' }, showDev, 'Show developer items'))),
    list);

  let open = null;           // keys of the open folders
  const saveOpen = () => pref.set('openFolders', [...open]);
  const showAway = () => pref.get('showUnavailable', false);

  const hiddenDev = m => m.developer && !store.showDeveloper();
  const hiddenAway = m => m.kind === 'mod' && !!store.why(m.id) && !showAway();
  const hiddenUnlinked = m => m.kind === 'mod' && store.notLinked(m.id);

  function visible(m, q) {
    if (hiddenDev(m) || hiddenAway(m) || hiddenUnlinked(m)) return false;
    if (!showPlanned.checked && m.status === 'planned' && m.kind !== 'template' && !store.isOn(m.id)) return false;
    if (!q) return true;
    const s = (m.name + ' ' + (m.summary || '') + ' ' + (m.badge || '') + ' ' + (m.source && m.source.item || '')).toLowerCase();
    return s.includes(q.toLowerCase());
  }

  function render() {
    const cat = store.catalog;
    if (!cat) return;
    if (!open) {
      const saved = pref.get('openFolders', null);
      const starts = [];       // every folder not marked "collapsed" (Core, Bug fixes) starts open; a saved open/closed choice stays
      (function walk(ch) { for (const n of ch) if (n.type === 'folder') { if (!n.collapsed) starts.push(key(n.path)); walk(n.children); } })(cat.tree);
      open = new Set(saved || starts);
    }
    const q = search.value.trim();
    const top = list.scrollTop;
    const focusKey = document.activeElement && document.activeElement.dataset && document.activeElement.dataset.key;
    let shown = 0, total = 0, away = 0;

    function folderStats(node) {             // [mods on, mods] under a folder
      let on = 0, n = 0;
      for (const c of node.children) {
        if (c.type === 'folder') { const [a, b] = folderStats(c); on += a; n += b; }
        else {
          const m = cat.items[c.id];
          if (m.kind !== 'mod' || hiddenDev(m) || hiddenAway(m) || hiddenUnlinked(m)) continue;
          n++; if (store.isOn(c.id)) on++;
        }
      }
      return [on, n];
    }

    function nodes(children, depth) {
      const out = [];
      for (const c of children) {
        if (c.type === 'folder') {
          if (c.developer && !store.showDeveloper()) continue;
          let kids = nodes(c.children, depth + 1);
          if (!kids.length) {
            if (c.children.length || q) continue;        // everything in it is filtered out
            kids = [h('li', null, h('div', { class: 'tree-section-note' }, 'Nothing here yet.'))];
          }
          const k = key(c.path), isOpen = q ? true : open.has(k);
          const [on, n] = folderStats(c);
          const sel = store.selected && store.selected.type === 'folder' && key(store.selected.path) === k;
          const row = h('div', {
            class: `trow folder${isOpen ? ' open' : ''}${sel ? ' selected' : ''}`, style: { '--depth': depth },
            role: 'treeitem', 'aria-expanded': String(isOpen), tabindex: '0', dataset: { key: 'f:' + k },
            onclick: () => {
              if (!q) { isOpen ? open.delete(k) : open.add(k); saveOpen(); }
              store.select({ type: 'folder', path: c.path });
            },
          }, icon('caret', 'caret'), h('span', { class: 'tname' }, c.name),
            c.locked ? h('span', { title: 'Locked: nothing in it can be switched off' }, icon('lock', 'lock')) : null,
            c.load_order ? h('span', { class: 'lo', title: `Load order ${c.load_order} of ${cat.sections.length}` }, String(c.load_order)) : null,
            n ? h('span', { class: 'fcount' + (on ? ' some' : '') }, `${on}/${n}`) : null);
          out.push(h('li', null, row, isOpen ? h('ul', { role: 'group' }, kids) : null));
        } else {
          const m = cat.items[c.id];
          if (hiddenDev(m)) continue;
          if (hiddenUnlinked(m)) continue;
          if (hiddenAway(m)) { away++; continue; }
          total++;
          if (!visible(m, q)) continue;
          shown++;
          out.push(h('li', null, itemRow(m, depth, q)));
        }
      }
      return out;
    }

    clear(list);
    const tree = nodes(cat.tree, 0);
    const p = store.templateItem();
    if (p && !store.accepts()) {
      // after the templates' folder: why the mods are greyed
      tree.splice(1, 0, h('li', null, h('div', { class: 'tree-section-note' },
        icon('info'), ' ', `${p.name} keeps the original game: mods can't be added to it.`)));
    }
    if (p && (away || showAway() && Object.keys((store.plan && store.plan.unavailable) || {}).length)) {
      const n = Object.keys((store.plan && store.plan.unavailable) || {}).length;
      tree.push(h('li', null, h('div', { class: 'tree-section-note' }, icon('info'), ' ',
        showAway() ? `Showing ${n} items ${p.name} can't take. ` : `${n} items that don't suit ${p.name} are hidden. `,
        h('a', { href: '#build', onclick: e => { e.preventDefault(); pref.set('showUnavailable', !showAway()); render(); } },
          showAway() ? 'Hide them' : 'Show them'))));
    }
    list.append(tree.length ? h('ul', null, tree) : h('div', { class: 'tree-empty' }, 'Nothing matches.'));
    count.textContent = q || !showPlanned.checked ? `${shown} of ${total}` : `${total} items`;
    list.scrollTop = top;
    if (focusKey) { const f = list.querySelector(`[data-key="${CSS.escape(focusKey)}"]`); if (f) f.focus(); }
  }

  function itemRow(m, depth, q) {
    const isTemplate = m.kind === 'template';
    const on = isTemplate ? store.template === m.id : store.isOn(m.id);
    const builtIn = !isTemplate && m.built_in;
    const locked = !isTemplate && store.isLocked(m.id);
    const away = !isTemplate && !!store.why(m.id);
    const dim = (!isTemplate && !store.accepts()) || builtIn || away;
    const sel = store.selected && store.selected.type === 'item' && store.selected.id === m.id;
    const input = h('input', {
      type: isTemplate ? 'radio' : 'checkbox', name: isTemplate ? 'template' : undefined, checked: on,
      disabled: locked || dim, tabindex: '-1',
      'aria-label': (isTemplate ? 'Use ' : 'Turn on ') + m.name,
      onclick: e => e.stopPropagation(),
      onchange: e => {
        if (isTemplate) { store.setTemplate(m.id); store.select({ type: 'item', id: m.id }); }
        else store.toggle(m.id, e.target.checked);
      },
    });
    const planned = m.status === 'planned' && !builtIn;
    const core = !isTemplate && store.isCore(m.id), auto = !isTemplate && store.isExtension(m.id) ? store.autoReason(m.id) : '';
    const lockTip = core ? (store.isExtension(m.id) ? (auto ? `Automatic: ${auto}` : 'Automatic: it turns on when a mod needs it') : "Core: always on, it can't be switched off")
      : `Part of ${store.templateItem().name}`;
    const tip = builtIn ? `${m.name}: built in. ${m.notes || ''}` : away ? store.why(m.id) : m.summary || '';
    return h('div', {
      class: `trow item${isTemplate ? ' template' : ''}${planned ? ' planned' : ''}${sel ? ' selected' : ''}${dim ? ' dim' : ''}${builtIn ? ' builtin' : ''}`,
      style: { '--depth': depth }, role: 'treeitem', tabindex: '0', 'aria-selected': String(!!sel),
      dataset: { key: 'i:' + m.id }, title: tip,
      onclick: () => store.select({ type: 'item', id: m.id }),
      onkeydown: e => {
        if (e.key === ' ' && !input.disabled) { e.preventDefault(); input.click(); }
      },
    }, input, h('span', { class: 'tname' }, highlight(m.name, q)),
      locked && !builtIn ? h('span', { title: lockTip }, icon('lock', 'lock')) : null,
      auto ? h('span', { class: 'src auto', title: auto }, 'Automatic') : null,
      m._user ? h('span', { class: 'badge accent' }, 'Yours') : null,
      planned ? h('span', { class: 'pdot', title: 'Planned: it can be ticked to plan with, but not built yet' }) : null,
      builtIn ? h('span', { class: 'src built', title: m.notes || 'Built into the rebuilt engine' }, icon('lock', 'lock'), 'Built in') : sourcePill(m),
      isTemplate && m.status === 'planned' ? h('span', { class: 'badge planned' }, 'Planned') : null);
  }

  // arrow keys move between rows; left/right close and open folders
  list.addEventListener('keydown', e => {
    const rows = [...list.querySelectorAll('.trow')];
    const i = rows.indexOf(document.activeElement);
    if (i < 0) return;
    const row = rows[i];
    if (e.key === 'ArrowDown' && rows[i + 1]) { e.preventDefault(); rows[i + 1].focus(); }
    else if (e.key === 'ArrowUp' && rows[i - 1]) { e.preventDefault(); rows[i - 1].focus(); }
    else if (e.key === 'Enter') { e.preventDefault(); row.click(); }
    else if ((e.key === 'ArrowRight' || e.key === 'ArrowLeft') && row.classList.contains('folder')) {
      const k = row.dataset.key.slice(2);
      if (e.key === 'ArrowRight') open.add(k); else open.delete(k);
      saveOpen(); render();
    }
  });

  search.addEventListener('input', render);
  showPlanned.addEventListener('change', () => { pref.set('showPlanned', showPlanned.checked); render(); });
  showDev.addEventListener('change', () => { store.setShowDeveloper(showDev.checked); });
  // turning developer items off while a developer template is chosen moves to the first ordinary template
  store.on('developer', () => {
    const p = store.templateItem();
    if (p && p.developer && !store.showDeveloper()) {
      const next = store.templates().find(x => !x.developer);
      if (next) { store.setTemplate(next.id); store.select({ type: 'item', id: next.id }); }
    }
    render();
  });
  ['catalog', 'selection', 'selected', 'plan'].forEach(ev => store.on(ev, render));
  // a folder holding the selected item opens (e.g. picked from the details pane)
  store.on('selected', node => {
    if (!node || node.type !== 'item' || !store.item(node.id) || !open) return;
    const p = store.item(node.id).category;
    let changed = false;
    for (let i = 1; i <= p.length; i++) { const k = p.slice(0, i).join('/'); if (!open.has(k)) { open.add(k); changed = true; } }
    if (changed) { saveOpen(); render(); }
    const r = list.querySelector(`[data-key="${CSS.escape('i:' + node.id)}"]`);
    if (r) r.scrollIntoView({ block: 'nearest' });
  });
  render();
}
