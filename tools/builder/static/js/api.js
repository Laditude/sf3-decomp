// Everything the page asks of the builder goes through here. In a browser that is the local server (/api/...);
// in a desktop window (pywebview, later) the native file dialogs come from the window's own API when it offers them.

import { t } from './wording.js';
// the server makes one token per run and puts it in index.html; every POST carries it (a POST without it is refused)
const token = () => { const m = document.querySelector('meta[name="sf3-token"]'); return m ? m.content : ''; };
// the store's hook: any /api/pc/ answer that carries pcapp's state ({installed: bool, ...}) updates platforms.pc (Next on a PC card follows it)
let pcStateHook = null;
export const setPcStateHook = fn => { pcStateHook = fn; };
let waiting = 0, lastAnswer = 0;      // the requests not answered yet, and when the last one was
async function call(method, path, body) {
  let r, data = null;
  waiting++;
  try {
    r = await fetch(path, {
      method,
      headers: method === 'POST' ? { 'Content-Type': 'application/json', 'X-SF3-Token': token() } : undefined,
      body: body ? JSON.stringify(body) : undefined,
    });
    try { data = await r.json(); } catch (e) { /* empty */ }
  } finally { waiting--; lastAnswer = Date.now(); }
  if (data && typeof data.installed === 'boolean' && path.startsWith('/api/pc/') && pcStateHook) pcStateHook(data);       // pcapp answered with its state
  if (!r.ok) throw new Error((data && data.error) || t('ui.app.the_builder_answered_status', { status: r.status }));
  return data;
}

// (19 Dec 2026) resolves when every request is answered and nothing more was asked for QUIET ms, or after MOST ms: the page as it stays.
// An answer often asks for more (the PC's state: its profile's choice, then that choice's plan), which no single promise covers
export async function settled(quiet = 250, most = 30000) {
  const start = Date.now();
  while (Date.now() - start < most && (waiting || Date.now() - lastAnswer < quiet)) await new Promise(done => setTimeout(done, 50));
}

export const get = path => call('GET', path);
export const post = (path, body = {}) => call('POST', path, body);

const desktop = () => window.pywebview && window.pywebview.api;

// a native dialog; resolves to the chosen path, or '' when cancelled
export async function pick(kind, start = '', title = '') {
  if (desktop() && desktop().pick) return (await desktop().pick(kind, start, title)) || '';
  const r = await post('/api/pick', { kind, start, title });
  if (r.error) throw new Error(r.error);
  return r.path || '';
}

export const api = {
  state: () => get('/api/state'),
  plan: (selection, platform) => post('/api/plan', platform ? { selection, platform } : { selection }),
  saveSettings: (changes, platform) => post('/api/settings', platform ? { ...changes, platform } : changes),
  discs: () => get('/api/discs'),
  disc: path => post('/api/disc', { path }),
  scan: folder => post('/api/scan', { folder }),
  patchFolder: path => post('/api/patchfolder', { path }),
  build: (selection, replace) => post('/api/build', { selection, replace }),
  job: since => get('/api/job?since=' + (since || 0)),
  cancel: () => post('/api/job/cancel'),
  tools: () => get('/api/tools'),
  launch: tool => post('/api/launch', { tool }),
  reveal: path => post('/api/reveal', { path }),
  builds: () => get('/api/builds'),
  emulator: () => get('/api/emulator'),
  detectEmulator: () => post('/api/emulator/detect'),
  play: (image, jump) => post('/api/play', { image, jump: !!jump }),
  scenes: discs => get('/api/scenes?discs=' + encodeURIComponent((discs || []).join(','))),
  rename: (selection, platform) => post('/api/rename', platform ? { selection, platform } : { selection }),
  bootCheck: image => post('/api/bootcheck', { image }),
};
