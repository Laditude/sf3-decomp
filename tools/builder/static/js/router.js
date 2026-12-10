// Tabs: the address's #hash names the tab (#build, #characters, #randomizer, #editors, #discs, #patch, #settings).

const TABS = ['build', 'characters', 'randomizer', 'editors', 'discs', 'patch', 'settings'];
const shown = new Set();
const onShow = {};

export function current() {
  const t = location.hash.replace('#', '').split('/')[0];
  return TABS.includes(t) ? t : 'build';
}

export function go(tab) {
  if (location.hash !== '#' + tab) location.hash = tab; else show();
}

// FN runs each time TAB is shown (first: true the first time)
export function whenShown(tab, fn) { (onShow[tab] = onShow[tab] || []).push(fn); }

export function show() {
  const t = current();
  document.querySelectorAll('.tabs [data-tab]').forEach(a => a.setAttribute('aria-selected', String(a.dataset.tab === t)));
  document.querySelectorAll('#views > .view').forEach(v => { v.hidden = v.dataset.tab !== t; });
  const first = !shown.has(t);
  shown.add(t);
  (onShow[t] || []).forEach(fn => fn(first));
}

window.addEventListener('hashchange', show);
