// Tabs: the address's #hash names the tab (#build, #install, #config, #profiles, #characters, #randomizer, #discs, #patch, #settings).
// Install, Config and Profiles show only while PC is chosen and pcapp is attached; Patch and Settings (the emulator) not while PC is chosen.

import { tabShown } from './platform.js';

const TABS = ['build', 'install', 'config', 'profiles', 'characters', 'randomizer', 'discs', 'patch', 'settings'];
const shown = new Set();
const onShow = {};

export function current() {
  const t = location.hash.replace('#', '').split('/')[0];
  return TABS.includes(t) && tabShown(t) ? t : 'build';          // a tab the platform hides opens the Build tab
}

export function go(tab) {
  if (location.hash !== '#' + tab) location.hash = tab; else show();
}

// FN runs each time TAB is shown (first: true the first time)
export function whenShown(tab, fn) { (onShow[tab] = onShow[tab] || []).push(fn); }

export function show() {
  const t = current();
  document.querySelectorAll('.tabs [data-tab]').forEach(a => { a.setAttribute('aria-selected', String(a.dataset.tab === t)); a.hidden = !tabShown(a.dataset.tab); });
  document.querySelectorAll('#views > .view').forEach(v => { v.hidden = v.dataset.tab !== t; });
  const first = !shown.has(t);
  shown.add(t);
  (onShow[t] || []).forEach(fn => fn(first));
}

window.addEventListener('hashchange', show);
