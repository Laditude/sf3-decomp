// The builder's page: loads the state, mounts each tab, the theme switch and the job chip in the app bar.

import { h, icon, clear, toast } from './dom.js';
import { store } from './store.js';
import { api } from './api.js';
import { show, whenShown, go } from './router.js';
import { mountBuild } from './build/view.js';
import { mountDiscs } from './pages/discs.js';
import { mountEditors } from './pages/editors.js';
import { mountRandomizer } from './pages/randomizer.js';
import { mountPatch } from './pages/patch.js';
import { mountSettings } from './pages/settings.js';

const $ = id => document.getElementById(id);

// theme: auto (the system's), light, dark
const THEMES = ['auto', 'light', 'dark'];
const THEME_ICON = { auto: 'auto', light: 'sun', dark: 'moon' };
function getTheme() { try { return localStorage.getItem('sf3b.theme') || 'auto'; } catch (e) { return 'auto'; } }
function setTheme(t) {
  try { localStorage.setItem('sf3b.theme', t); } catch (e) { /* private window */ }
  if (t === 'auto') document.documentElement.removeAttribute('data-theme'); else document.documentElement.setAttribute('data-theme', t);
  const b = $('theme-btn');
  clear(b, icon(THEME_ICON[t]));
  b.title = `Theme: ${t === 'auto' ? 'as your system' : t} (click to change)`;
}

function jobChip() {
  const c = $('job-chip');
  const j = store.job;
  if (!j || j.status === 'none') { c.hidden = true; return; }
  c.hidden = false;
  c.className = 'job-chip ' + j.status;
  const m = Math.floor(j.elapsed / 60), s = String(j.elapsed % 60).padStart(2, '0');
  clear(c, j.status === 'running' ? [h('span', { class: 'spinner' }), `Building ${m}:${s}`] :
    j.status === 'done' ? [icon('check'), 'Build finished'] : [icon('alert'), j.status === 'cancelled' ? 'Build stopped' : 'Build failed']);
}

async function boot() {
  setTheme(new URLSearchParams(location.search).get('theme') || getTheme());
  $('theme-btn').addEventListener('click', () => setTheme(THEMES[(THEMES.indexOf(getTheme()) + 1) % THEMES.length]));
  $('job-chip').addEventListener('click', () => { go('build'); store.emit('logopen'); });
  store.on('job', jobChip);
  store.on('discs', d => { $('discs-dot').hidden = Object.values(d.discs).some(x => x.state === 'ok'); });

  let state;
  try { state = await api.state(); }
  catch (e) {
    clear($('views'), h('div', { class: 'page' }, h('div', { class: 'callout bad' }, icon('alert'),
      h('div', null, 'The builder\'s server isn\'t answering. Start it again with builder.bat and reload this page.'))));
    return;
  }
  store.load(state);
  // #build/<id> shows that template or mod; the address follows what's shown, so a reload keeps it
  const deep = location.hash.match(/^#build\/([a-z0-9-]+)/);
  const deepId = deep && (deep[1] === 'reference' ? 'base' : deep[1]);        // "reference" is the old id of "base"
  if (deepId && store.item(deepId)) store.selected = { type: 'item', id: deepId };
  store.on('selected', node => {
    if (node && node.type === 'item' && location.hash.startsWith('#build')) history.replaceState(null, '', '#build/' + node.id);
  });
  mountBuild($('view-build'));
  mountDiscs($('view-discs'));
  mountRandomizer($('view-randomizer'));
  const refreshSettings = mountSettings($('view-settings'));
  whenShown('settings', refreshSettings);
  const refreshEditors = mountEditors($('view-editors'));
  const refreshPatch = mountPatch($('view-patch'));
  whenShown('editors', refreshEditors);
  whenShown('patch', refreshPatch);
  jobChip();
  show();
  store.refreshDiscs().catch(e => toast(e.message));
  if (state.catalog.problems.length) console.warn('Catalog problems:\n' + state.catalog.problems.join('\n'));
}

boot();
