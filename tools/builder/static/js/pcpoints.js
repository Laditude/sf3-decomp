// The PC page modules' mount points (10 Dec 2026, one app for Saturn and PC; docs/BUILDER_GUIDE.md, "The PC page modules").
// When /api/state says platforms.pc.available, the page imports /pc/js/main.js (served from SF3PC's pcapp) once. The module exports
//     version                       the module contract's number
//     mount(point, element, ctx)    draws the named point into ELEMENT
// and ctx = { store, api, t, h, toast, icon } plus what the point itself adds (`point`, and `slot` for link.disc-detail;
// build.launch and step.launch also get `clearToBuild` and `confirmBuild`). The points:
//     tab.install                  the page of the Build tab's Install step (a tab of its own until 19 Dec 2026)
//     tab.profiles                 the Profiles tab's page
//     header.profile               a chip in the app bar
//     link.disc-detail             a line under each disc field of the Link step (ctx.slot: S1, S2, S3 or PD)
//     build.launch                 replaces the Build button on the Build step
//     confirm.rows                 replaces the Saturn rows of the confirm pop-up
//     step.launch                  a small Launch button beside Previous / Next on every wizard step (shown only while PC is chosen and installed; empty with no pcapp)
//     config.pc                    the Config page's PC-only rows, one mount per group that has some (ctx.group {id, name}, ctx.rows [{key, label, help, t, d, range, n}],
//                                  ctx.values (store.configValues), ctx.setValue(key, value)); what the module draws replaces the page's own rows of that group
//     config.next                  Next at the bottom right of the Config tab (CF2): back to Build, once the profile is named or not and its dated copy is saved;
//                                  also the PC Config step's Next (R7) when the module's version is 2 or later: ctx.next goes on to Review
// A point shows only while PC is chosen and the module is loaded; an empty point shows nothing (.mp:empty is hidden).

import { h, icon, toast } from './dom.js';
import { store } from './store.js';
import { api } from './api.js';
import { t } from './wording.js';
import { pcShown, onPlatform } from './platform.js';

export const POINTS = ['tab.install', 'tab.profiles', 'header.profile', 'link.disc-detail', 'build.launch', 'step.launch', 'confirm.rows', 'config.pc', 'config.next'];

let mod = null;          // the module, once loaded
let loading = null;

// imports /pc/js/main.js once, when the server has pcapp attached; a failure leaves the points empty
export function loadPcModules() {
  if (!store.pcAvailable()) return Promise.resolve(null);
  if (!loading) {
    loading = import('/pc/js/main.js').then(m => { mod = m; return m; }).catch(e => { console.warn('PC page modules: ' + e.message); return null; });
  }
  return loading;
}
export const pcModule = () => mod;

const baseCtx = () => ({ store, api, t, h, toast, icon });

// draws POINT into EL (a no-op unless PC is chosen and the module is loaded)
export function fillPoint(el, name, extra = {}) {
  if (!pcShown() || !mod || typeof mod.mount !== 'function') return el;
  try { mod.mount(name, el, Object.assign(baseCtx(), { point: name }, extra)); }
  catch (e) { console.error('PC page module, point ' + name + ': ', e); }
  return el;
}

// a new element for a point the page redraws itself (a step's panel): filled now
export function point(name, extra = {}) {
  const el = h('div', { class: 'mp', dataset: { mp: name } });
  if (extra.slot) el.dataset.slot = extra.slot;
  return fillPoint(el, name, extra);
}

// a point whose element lives as long as the page (a tab, the app bar): filled when PC is chosen and each time the host calls refresh()
const statics = [];
export function staticPoint(el, name, extra = {}) {
  el.classList.add('mp'); el.dataset.mp = name;
  statics.push({ el, name, extra });
  return () => { if (pcShown()) fillPoint(el, name, extra); else el.replaceChildren(); };
}
export function refreshStatics() {
  for (const s of statics) { if (pcShown()) fillPoint(s.el, s.name, s.extra); else s.el.replaceChildren(); }
}
onPlatform(refreshStatics);
