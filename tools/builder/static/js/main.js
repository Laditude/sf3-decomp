// The builder's page: loads the state, mounts each tab, the theme switch and the job chip in the app bar.

import { h, icon, clear, toast } from './dom.js';
import { store } from './store.js';
import { api } from './api.js';
import { show, whenShown, go } from './router.js';
import { mountBuild } from './build/view.js';
import { mountDiscs } from './pages/discs.js';
import { mountRandomizer } from './pages/randomizer.js';
import { mountCharacters } from './pages/characters.js';
import { mountConfigTab } from './pages/config.js';
import { mountPatch } from './pages/patch.js';
import { mountSettings } from './pages/settings.js';
import { t, applyStatic } from './wording.js';
import { onPlatform } from './platform.js';
import { loadPcModules, staticPoint } from './pcpoints.js';

const $ = id => document.getElementById(id);

// theme: auto (the system's), light, dark
const THEMES = ['auto', 'light', 'dark'];
const THEME_ICON = { auto: 'auto', light: 'sun', dark: 'moon' };
function getTheme() { try { return localStorage.getItem('sf3b.theme') || 'auto'; } catch (e) { return 'auto'; } }
function setTheme(theme) {
  try { localStorage.setItem('sf3b.theme', theme); } catch (e) { /* private window */ }
  if (theme === 'auto') document.documentElement.removeAttribute('data-theme'); else document.documentElement.setAttribute('data-theme', theme);
  const b = $('theme-btn');
  clear(b, icon(THEME_ICON[theme]));
  b.title = t('ui.app.theme_theme_click_to_change', { theme: theme === 'auto' ? t('ui.app.as_your_system') : theme });
}

function jobChip() {
  const c = $('job-chip');
  const j = store.job;
  if (!j || j.status === 'none') { c.hidden = true; return; }
  c.hidden = false;
  c.className = 'job-chip ' + j.status;
  const m = Math.floor(j.elapsed / 60), s = String(j.elapsed % 60).padStart(2, '0');
  // (14 Dec 2026, R5 acceptance check) a job may name its own chip words in its result, as wording keys (SF3PC's pcapp: the game,
  // an install, an update); the builder's words otherwise. Before, every PC job read as the game ("Game running" while installing).
  const k = (j.result && j.result.chip) || {};
  clear(c, j.status === 'running' ? [h('span', { class: 'spinner' }), t(k.running || 'ui.app.building_minutes_seconds', { minutes: m, seconds: s })] :
    j.status === 'done' ? [icon('check'), t(k.done || 'ui.app.build_finished')] : [icon('alert'), j.status === 'cancelled' ? t(k.stopped || 'ui.app.build_stopped') : t(k.failed || 'ui.app.build_failed')]);
}

// (10 Dec 2026, the owner) the application icon: <data folder>/art/app-icon-32.png as the page's icon and app-icon-52.png (26 px at 2x) in the app bar in place of the
// generic target icon. Art is never in the repo: without the files (a fresh checkout) the page keeps static/img/icon.svg
// (made by Work/builder/art/make_icon.py from the owner's app-icon_src.png, with app-icon.png and app-icon.ico beside them)
function appIcon(art) {
  if (!art.includes('app-icon-52.png') && !art.includes('app-icon.png')) return;
  const small = art.includes('app-icon-32.png') ? 'app-icon-32.png' : 'app-icon.png', header = art.includes('app-icon-52.png') ? 'app-icon-52.png' : 'app-icon.png';
  const link = document.querySelector('link[rel="icon"]');
  if (link) { link.type = 'image/png'; link.href = '/art/' + small; }
  const img = document.querySelector('.brand img');
  if (img) img.src = '/art/' + header;
}

async function boot() {
  applyStatic();
  setTheme(new URLSearchParams(location.search).get('theme') || getTheme());
  $('theme-btn').addEventListener('click', () => setTheme(THEMES[(THEMES.indexOf(getTheme()) + 1) % THEMES.length]));
  $('job-chip').addEventListener('click', () => { go('build/build'); store.emit('logopen'); });
  store.on('job', jobChip);
  store.on('discs', d => { $('discs-dot').hidden = Object.values(d.discs).some(x => x.state === 'ok'); });

  let state;
  try { state = await api.state(); }
  catch (e) {
    clear($('views'), h('div', { class: 'page' }, h('div', { class: 'callout bad' }, icon('alert'),
      h('div', null, t('ui.app.the_builder_s_server_isn_t')))));
    return;
  }
  store.load(state);
  appIcon(state.art || []);
  await loadPcModules();                       // /pc/js/main.js, once, when the server has pcapp attached
  staticPoint($('pt-header-profile'), 'header.profile')();
  const tabRoots = [['install', 'pt-tab-install', 'tab.install'], ['profiles', 'pt-tab-profiles', 'tab.profiles']];
  for (const [tab, id, name] of tabRoots) whenShown(tab, staticPoint($(id), name));
  let booted = false;
  onPlatform(() => { if (booted) { applyStatic(); show(); } });      // the words and the tabs follow the platform
  applyStatic();                                                      // again: a saved PC choice has its `over` words from the start
  mountBuild($('view-build'));
  mountDiscs($('view-discs'));
  mountRandomizer($('view-randomizer'));
  whenShown('config', mountConfigTab($('view-config')));
  whenShown('characters', mountCharacters($('view-characters')));
  const refreshSettings = mountSettings($('view-settings'));
  whenShown('settings', refreshSettings);
  const refreshPatch = mountPatch($('view-patch'));
  whenShown('patch', refreshPatch);
  jobChip();
  booted = true;
  show();
  store.refreshDiscs().catch(e => toast(e.message));
  if (state.catalog.problems.length) console.warn('Catalog problems:\n' + state.catalog.problems.join('\n'));
}

// (11 Dec 2026, PC Native F3) a light heartbeat: the server's --idle-exit ends it when no page has been in touch for the time given
setInterval(() => { fetch('/api/ping', { cache: 'no-store' }).catch(() => { /* the server is gone: nothing to do */ }); }, 30000);

boot();
