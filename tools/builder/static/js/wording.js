// The builder's wording: every label, button, message and help text of the page comes from tools/builder/text/wording.xlsx,
// served as one map by /api/wording. The map is loaded once, before any other module runs (top-level await), so t() can
// be used anywhere, including in constants at the top of a module. An edit to the file shows after a page refresh.
//
//   t('ui.mods.deselect_all')                         the text of a key
//   t('ui.build.name_is_planned', { name: 'Base' })   {name} in the text is filled in
// While the platform is pc, t() looks for the key in the `over` map first, then in the plain words.
// A key missing from the file shows as the key itself (and is logged once).

async function load() {
  try {
    const r = await fetch('/api/wording', { cache: 'no-store' });
    if (r.ok) return await r.json();
  } catch (e) { /* the server is not answering: main.js shows that */ }
  return {};
}

// /api/wording may carry `over`: PC words that replace a key's text while the platform is pc (10 Dec 2026). It is kept apart from
// the plain words, so a Saturn choice never sees one.
const RAW = await load();
const OVER = (RAW.over && typeof RAW.over === 'object') ? RAW.over : {};
const MAP = Object.fromEntries(Object.entries(RAW).filter(([k, v]) => k !== 'over' && typeof v === 'string'));
const missing = new Set();
let platform = 'saturn';

// called by platform.js when the choice's platform changes
export function setWordingPlatform(p) { platform = p; }

// (17 Dec 2026, PC Native) the PC's own text of KEY while the platform is pc, else undefined: for the texts the page takes from the
// catalog, which holds the builder's (an item's summary, description, notes and lines, an Option's help; common.js itemText)
export function pcOver(key) { return platform === 'pc' ? OVER[key] : undefined; }

export function t(key, params) {
  const s = platform === 'pc' && OVER[key] !== undefined ? OVER[key] : MAP[key];
  if (s === undefined) {
    if (!missing.has(key)) { missing.add(key); console.warn('wording: missing key ' + key); }
    return key;
  }
  return params ? s.replace(/\{(\w+)\}/g, (m, n) => (n in params ? String(params[n]) : m)) : s;
}

// the fixed text of index.html: data-t="key" is the element's text, data-t-title / data-t-aria-label an attribute's
export function applyStatic(root = document) {
  for (const el of root.querySelectorAll('[data-t]')) el.textContent = t(el.dataset.t);
  for (const el of root.querySelectorAll('*')) {
    for (const a of el.getAttributeNames()) {
      if (a.startsWith('data-t-')) el.setAttribute(a.slice(7), t(el.getAttribute(a)));
    }
  }
}
