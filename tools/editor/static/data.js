'use strict';
// The editors program (editors.html, tools/editor/data_api.py, docs/DATA_EDITOR.md): the one window of the editors. The table tabs
// show a grid of all rows and a form for the selected row (the owner's Q3 A); the other editors are tabs too (Q2 A). Edits go into
// the edit set in use (a player mod of the builder's, Q5 A); an edit changes every scenario, a scenario's own value is
// <column>@<disc> (Q4 A).
const $ = (s, r = document) => r.querySelector(s);
const esc = s => String(s ?? '').replace(/[&<>"]/g, c => ({ '&': '&amp;', '<': '&lt;', '>': '&gt;', '"': '&quot;' }[c]));
async function api(path, body) {
  const r = await fetch(path, body ? { method: 'POST', headers: { 'Content-Type': 'application/json' }, body: JSON.stringify(body) } : {});
  const j = await r.json();
  if (!r.ok) throw new Error(j.error || r.status);
  return j;
}

const S = { state: null, tab: 'items', T: null, cols: {}, byId: {}, sel: null, filter: 'all', find: '',
            pending: {}, undo: [], redo: [], problems: [], warnings: [], frames: {}, view: 'table' };

// ------------------------------------------------------------------------------------------------ values
const num = v => {
  v = String(v ?? '').trim();
  if (/^-?0x[0-9a-f]+$/i.test(v)) return (v[0] === '-' ? -1 : 1) * parseInt(v.replace('-', ''), 16);
  return /^-?\d+$/.test(v) ? parseInt(v, 10) : NaN;
};
const hex = (v, w = 2) => '0x' + v.toString(16).toUpperCase().padStart(w, '0');
const base = (id, col) => S.byId[id]?.[col] ?? '';
const saved = (id, col) => S.T.edits[id]?.[col];
function val(id, col) {
  const p = S.pending[id];
  if (p && col in p) return p[col] === null ? base(id, col) : p[col];
  const s = saved(id, col);
  return s !== undefined ? s : base(id, col);
}
const mark = (id, col) => (S.pending[id] && col in S.pending[id]) ? 'pend' : (saved(id, col) !== undefined ? 'ed' : '');
function colInfo(col) {
  if (S.cols[col]) return S.cols[col];
  const [b, d] = col.split('@');
  return d && S.cols[b] ? { ...S.cols[b], name: col, disc: d } : null;
}
function same(a, b, col) {
  const c = colInfo(col);
  if (!c || c.kind === 'text' || c.kind === 'list') return String(a ?? '') === String(b ?? '');
  if (c.disc && /^(same|none)$/i.test(String(a)) || c.disc && /^(same|none)$/i.test(String(b))) return String(a).toLowerCase() === String(b).toLowerCase();
  return num(a) === num(b);
}
function check(col, v) {
  const c = colInfo(col);
  if (!c || !c.editable) return `${col} can't be changed here`;
  if (c.kind === 'text') return '';
  if (c.kind === 'list') return checkList(String(v));
  if (c.disc && /^(same|none)$/i.test(String(v).trim())) return '';
  const n = num(v);
  if (Number.isNaN(n)) return `${col}: "${v}" is not a number`;
  if (c.lo != null && (n < c.lo || n > c.hi)) return `${col}: ${n} is outside ${c.lo}..${c.hi}`;
  if (c.ref === 'spells' && n && !S.T.extra.spells[hex(n)]) return `${col}: no spell ${hex(n)}`;
  return '';
}
function fmt(id, col, v) {
  const c = colInfo(col);
  if (!c || c.kind !== 'x' || /^(same|none)$/i.test(String(v))) return String(v);
  const b = String(base(id, col.split('@')[0]) || '');
  return hex(num(v), Math.max(2, b.startsWith('0x') ? b.length - 2 : 2));
}

// a change: pending[id][col] = value, or null for "take the set's cell out" (back to the table's value)
function applyPending(id, col, next) {
  if (next === undefined) {
    if (S.pending[id]) { delete S.pending[id][col]; if (!Object.keys(S.pending[id]).length) delete S.pending[id]; }
  } else (S.pending[id] ||= {})[col] = next;
}
// one change of a cell -> its undo entry {id, col, prev, next}, or null (the value is refused: the status says why)
function change(id, col, value) {
  if (value !== null) {
    const bad = check(col, value);
    if (bad) { status(bad, 'bad'); return null; }
    value = fmt(id, col, value);
  }
  const prev = S.pending[id] && col in S.pending[id] ? { v: S.pending[id][col] } : null;
  const sv = saved(id, col), bv = base(id, col);
  let next;
  if (value === null || same(value, bv, col) || (colInfo(col)?.disc && /^same$/i.test(value))) next = sv !== undefined ? null : undefined;
  else if (sv !== undefined && same(value, sv, col)) next = undefined;
  else next = value;
  applyPending(id, col, next);
  return { id, col, prev, next };
}
// several cells as one step of undo (a shop list and the lists that share its bytes): [[id, col, value], ...]
function setCells(list) {
  const done = [];
  for (const [id, col, v] of list) {
    const e = change(id, col, v);
    if (!e) { for (const x of done.reverse()) applyPending(x.id, x.col, x.prev ? x.prev.v : undefined); changed(list[0][0]); return false; }
    done.push(e);
  }
  S.undo.push(done); S.redo.length = 0;
  changed(list[0][0]);
  return true;
}
const setCell = (id, col, value) => setCells([[id, col, value]]);
function undo() {
  const u = S.undo.pop(); if (!u) return;
  for (const e of [...u].reverse()) applyPending(e.id, e.col, e.prev ? e.prev.v : undefined);
  S.redo.push(u); changed(u[0].id);
}
function redo() {
  const u = S.redo.pop(); if (!u) return;
  for (const e of u) applyPending(e.id, e.col, e.next);
  S.undo.push(u); changed(u[0].id);
}
const plural = (n, w) => `${n} ${w}${n === 1 ? '' : 's'}`;
// the set's saved changes in the tables not open (the set list's counts) and the open table's, saved and not
const otherCount = () => Object.entries(S.state?.sets.find(x => x.id === S.state.current)?.tables || {}).reduce((n, [t, k]) => n + (t === S.tab ? 0 : k), 0);
const pendingCount = () => Object.values(S.pending).reduce((n, r) => n + Object.keys(r).length, 0);
function changed(id) {
  $('#undo').disabled = !S.undo.length; $('#redo').disabled = !S.redo.length;
  $('#save').disabled = !pendingCount();
  $('#changesN').textContent = otherCount() + Object.keys(S.T?.edits || {}).length + Object.keys(S.pending).filter(id => !S.T?.edits[id]).length;
  if (S.view === 'changes') renderChanges();
  else if (S.tab === 'shop_lists') renderShops();
  else { renderGrid(); if (id === S.sel) renderForm(); }
  renderStatus();
}

// ------------------------------------------------------------------------------------------------ the window
// (17 Dec 2026) a picture the tables' folder doesn't hold (the Builder's folders from the player's discs have no icons or
// portraits) shows as an empty box, not a broken image
document.addEventListener('error', e => {
  const el = e.target;
  if (el.tagName === 'IMG' && !el.classList.contains('noimg')) { el.classList.add('noimg'); el.removeAttribute('src'); }
}, true);
async function boot() {
  S.state = await api('/api/data/state');
  renderNav(); renderSets();
  await openTab('items');
}
function renderNav() {
  const groups = [];
  for (const t of S.state.tabs) { let g = groups.find(x => x.name === t.group); if (!g) groups.push(g = { name: t.group, tabs: [] }); g.tabs.push(t); }
  let h = '';
  for (const g of groups) {
    h += `<div class="ng">${esc(g.name)}</div>`;
    for (const t of g.tabs)
      h += `<div class="nt${t.built ? '' : ' later'}" data-tab="${t.table}" title="${t.built ? '' : 'Not built yet'}">${esc(t.label)}<span>${t.rows ?? ''}</span></div>`;
  }
  h += `<div class="ng">Editors</div>` + S.state.editors.map(e => `<div class="nt" data-page="${e.page}">${esc(e.label)}</div>`).join('');
  if (S.state.source === 'builder')
    h += `<div class="nsrc" title="${esc(S.state.merged || '')}">The tables the Builder made from your discs</div>`;
  $('#nav').innerHTML = h;
  markNav();
}
function markNav() {
  document.querySelectorAll('#nav .nt').forEach(n => n.classList.toggle('on',
    (S.view === 'page' && n.dataset.page === S.page) || (S.view !== 'page' && n.dataset.tab === S.tab)));
}
function show(view) {
  S.view = view;
  $('#tablePane').classList.toggle('hidden', view !== 'table');
  $('#laterPane').classList.toggle('hidden', view !== 'later');
  $('#changesPane').classList.toggle('hidden', view !== 'changes');
  for (const [p, f] of Object.entries(S.frames)) f.classList.toggle('hidden', !(view === 'page' && p === S.page));
  $('#find').disabled = view !== 'table';
  markNav();
}
async function openTab(table) {
  const t = S.state.tabs.find(x => x.table === table);
  if (!t) return;
  if (!t.built) {
    S.tab = table;
    $('#laterPane .laterbox').innerHTML = `<b>${esc(t.label)}</b>: this tab is not built yet. ${t.later === 'next' ? 'It is among the next ones.' : esc(t.later || '')}
      <br>The order (your answer to Q6): Items, Shops, then spells and skills, characters and classes, then the rest.
      <br>Until then its values are in the merged table <span class="mono">${esc(t.table)}.csv</span> (${t.rows ?? 0} rows).`;
    show('later'); renderStatus(); return;
  }
  if (pendingCount() && table !== S.tab && !confirm('Leave the changes you have not saved?')) return;
  S.tab = table; S.pending = {}; S.undo = []; S.redo = [];
  status('Loading...');
  S.T = await api(`/api/data/table/${table}`);
  S.cols = Object.fromEntries(S.T.columns.map(c => [c.name, c]));
  S.byId = Object.fromEntries(S.T.rows.map(r => [r.sf3sync_id, r]));
  if (!S.byId[S.sel]) S.sel = table === 'shop_lists' ? firstShop()
    : (S.T.rows.find(r => r.name && !/^\?+$/.test(r.name)) || S.T.rows[0])?.sf3sync_id;
  status('');
  show('table'); renderTable(); changed();
}
function openPage(page) {
  S.page = page;
  if (!S.frames[page]) {
    const f = document.createElement('iframe'); f.src = page; f.title = page;
    $('#frames').appendChild(f); S.frames[page] = f;
  }
  show('page'); renderStatus();
}
$('#nav').addEventListener('click', e => {
  const n = e.target.closest('.nt'); if (!n) return;
  if (n.dataset.page) openPage(n.dataset.page); else openTab(n.dataset.tab);
});

// ------------------------------------------------------------------------------------------------ edit sets
function renderSets() {
  const sets = S.state.sets, cur = S.state.current;
  $('#setPick').innerHTML = (cur ? '' : '<option value="">(no set yet)</option>') +
    sets.map(s => `<option value="${esc(s.id)}"${s.id === cur ? ' selected' : ''}>${esc(s.name)}</option>`).join('');
}
async function setAction(action, extra = {}) {
  const r = await api('/api/data/set', { action, id: S.state.current, ...extra });
  if (r.file) return r;
  S.state.sets = r.sets; S.state.current = r.current; renderSets();
  if (S.T) await reloadEdits();
  return r;
}
async function reloadEdits() {
  const t = await api(`/api/data/table/${S.tab}`);
  S.T.edits = t.edits; S.T.set = t.set; S.T.limits = t.limits; S.pending = {}; S.undo = []; S.redo = []; changed(S.sel);
}
const curName = () => S.state.sets.find(s => s.id === S.state.current)?.name || '';
$('#setPick').addEventListener('change', async e => {
  if (pendingCount() && !confirm('Leave the changes you have not saved?')) { renderSets(); return; }
  await setAction('use', { id: e.target.value || null });
});
$('#setMenuBtn').addEventListener('click', e => { e.stopPropagation(); $('#setMenu').classList.toggle('hidden'); });
document.addEventListener('click', () => $('#setMenu').classList.add('hidden'));
$('#setMenu').addEventListener('click', async e => {
  const a = e.target.dataset.set; if (!a) return;
  const cur = S.state.current;
  try {
    if (a === 'new') { const n = prompt('Name of the new edit set:', 'My edits'); if (n) await setAction('new', { name: n }); }
    else if (a === 'import') $('#importFile').click();
    else if (!cur) status('Make an edit set first (Set > New set).', 'warn');
    else if (a === 'rename') { const n = prompt('New name:', curName()); if (n) await setAction('rename', { name: n }); }
    else if (a === 'copy') { const n = prompt('Name of the copy:', curName() + ' (copy)'); if (n) await setAction('copy', { name: n }); }
    else if (a === 'delete') {
      if (confirm(`Delete the edit set "${curName()}"?\nThe builder stops listing it. Its folder is moved to editor_deleted in the builder's data folder, so it can be put back by hand.`)) {
        const r = await setAction('delete'); status(`Deleted; kept in ${r.kept_in}`);
      }
    } else if (a === 'export') {
      const r = await setAction('export');
      const blob = new Blob([JSON.stringify(r.file, null, 1)], { type: 'application/json' });
      const link = document.createElement('a');
      link.href = URL.createObjectURL(blob); link.download = `${curName().replace(/[\\/:*?"<>|]+/g, '_')}.sf3edits.json`; link.click();
      setTimeout(() => URL.revokeObjectURL(link.href), 5000);
    }
  } catch (ex) { status(ex.message, 'bad'); }
});
$('#importFile').addEventListener('change', async e => {
  const f = e.target.files[0]; e.target.value = ''; if (!f) return;
  try { await setAction('import', { file: JSON.parse(await f.text()) }); status(`Loaded "${curName()}"`); }
  catch (ex) { status(`Not loaded: ${ex.message}`, 'bad'); }
});
async function save() {
  if (!pendingCount()) return;
  const edits = S.pending, undoList = S.undo;
  if (!S.state.current) {
    const n = prompt('Your changes go into an edit set (the builder lists it on its Mods step). Its name:', 'My edits');
    if (!n) return;
    try {
      const r = await api('/api/data/set', { action: 'new', name: n });     // not setAction: that reloads the set and drops these changes
      S.state.sets = r.sets; S.state.current = r.current; renderSets();
    } catch (ex) { status(`Not saved: ${ex.message}`, 'bad'); return; }
  }
  try {
    const r = await api('/api/data/save', { set: S.state.current, table: S.tab, edits });
    S.T.edits = r.edits; S.state.sets = r.sets; renderSets();
    S.problems = r.problems; S.warnings = r.warnings;
    S.pending = {}; S.undo = []; S.redo = []; changed(S.sel);
    status(r.problems.length ? `Saved; not saved: ${r.problems.join('; ')}` : `Saved in "${curName()}"`, r.problems.length ? 'bad' : '');
  } catch (ex) { S.pending = edits; S.undo = undoList; status(`Not saved: ${ex.message}`, 'bad'); }
}
$('#save').addEventListener('click', save);
$('#undo').addEventListener('click', undo);
$('#redo').addEventListener('click', redo);
$('#changesBtn').addEventListener('click', () => { if (S.view === 'changes') show('table'); else { show('changes'); renderChanges(); } });
document.addEventListener('keydown', e => {
  if (!(e.ctrlKey || e.metaKey)) return;
  const k = e.key.toLowerCase();
  if (k === 's') { e.preventDefault(); save(); }
  else if (k === 'z' && !/INPUT|SELECT|TEXTAREA/.test(e.target.tagName)) { e.preventDefault(); undo(); }
  else if (k === 'y' && !/INPUT|SELECT|TEXTAREA/.test(e.target.tagName)) { e.preventDefault(); redo(); }
});
window.addEventListener('beforeunload', e => { if (pendingCount()) { e.preventDefault(); e.returnValue = ''; } });
$('#find').addEventListener('input', e => { S.find = e.target.value.trim().toLowerCase(); if (S.tab === 'shop_lists') renderShops(); else renderGrid(); });

// ------------------------------------------------------------------------------------------------ status
let msg = null;
function status(text, cls = '') { msg = text ? { text, cls } : null; renderStatus(); }
function renderStatus() {
  const parts = [];
  if (S.view === 'page') parts.push(`<span>${esc(S.page)}</span>`);
  else if (S.T && S.view !== 'later' && S.T.table === 'shop_lists') {
    const L = S.T.limits, tag = S.byId[S.sel]?.scenario || 'S3', n = listIds(S.sel).length;
    parts.push(`<span>${esc(tag)} ${esc(S.byId[S.sel]?.name || '')}: ${n} of ${L.max_items} items</span>`);
    parts.push(`<span title="The lists, deals and rare items of a bank share X023's room: ${L.room_a.toLocaleString()} bytes in the disc's place and ${L.room_b.toLocaleString()} after X023's variables. Estimated from the tables; the build counts its X023.">${esc(tag)} room: about ${bankBytes(tag).toLocaleString()} of ${L.room.toLocaleString()} bytes</span>`);
    parts.push(`<span>${S.state.current ? `Set "${esc(curName())}": ${plural(Object.keys(S.T.edits).length, 'list')} changed` : 'No edit set yet: Save makes one'}</span>`);
    if (pendingCount()) parts.push(`<span class="warn">${plural(Object.keys(S.pending).length, 'list')} not saved</span>`);
  }
  else if (S.T && S.view !== 'later') {
    const L = S.T.limits, label = S.state.tabs.find(t => t.table === S.tab)?.label;
    parts.push(`<span>${esc(label)}: ${L.used} of ${L.max != null ? L.max + 1 : '?'} ids${L.built != null ? ` (builds hold ${hex(0, 3)}-${hex(L.built, 3)})` : ''}</span>`);
    parts.push(`<span title="${esc(L.new_entries.why)}">New ${esc((label || '').toLowerCase().replace(/s$/, ''))}: not yet</span>`);
    parts.push(`<span>${S.state.current ? `Set "${esc(curName())}": ${plural(Object.keys(S.T.edits).length, 'row')} changed` : 'No edit set yet: Save makes one'}</span>`);
    if (pendingCount()) parts.push(`<span class="warn">${pendingCount()} not saved</span>`);
  }
  if (msg) parts.push(`<span class="${msg.cls}">${esc(msg.text)}</span>`);
  $('#status').innerHTML = parts.join('');
}

// ------------------------------------------------------------------------------------------------ Items
const X = () => S.T.extra;
const iconOf = id => X().icons[id];
const img = (src, cls = 'ic') => src ? `<img class="${cls}" src="${esc(src)}" alt="">` : `<span class="${cls} noimg"></span>`;
const typeKey = id => {
  const t = X().types[hex(num(val(id, 'type')))];
  if (!t || t.kind === 'none' || !t.kind) return 'item';
  return t.kind === 'weapon' ? hex(num(val(id, 'type'))) : 'acc';
};
const named = r => r.name && !/^\?+$/.test(r.name);
function mods(id) {
  const out = [];
  for (let k = 1; k <= 4; k++) {
    const kind = num(val(id, `mod${k}_kind`)); if (!kind) continue;
    out.push(`${X().stats[kind] || 'kind ' + kind} ${val(id, `mod${k}_value`)}`);
  }
  return out.join(', ');
}
function spellChip(id, lv) {
  const s = X().spells[hex(num(id))];
  return s ? `<span class="chip">${img(s.icon)}${esc(s.name)}${lv ? ' ' + esc(lv) : ''}</span>` : '';
}
function differs(r) {
  return Object.keys(r).some(c => c.includes('@') && S.cols[c] && !/^(same|none|)$/.test(val(r.sf3sync_id, c)));
}
function renderTable() {
  if (S.tab === 'shop_lists') return renderShops(true);
  $('#tablePane').innerHTML = `<div class="center" id="gridCol"><div class="tbar" id="chips"></div><div id="grid"></div>
    <div class="hint">Click a row to open it in the form; double-click a name, price, ATT or DEF cell to change it here. Gold: changed in your
    set (hover: the table's value); italic gold: not saved yet. A dot: the item has a scenario's own value.</div></div><aside class="insp" id="form"></aside>`;
  renderChips(); renderGrid(); renderForm();
}
function renderChips() {
  const groups = new Map([['all', { label: 'All', n: 0, icon: null }]]);
  for (const r of S.T.rows) {
    if (!named(r)) continue;
    const k = typeKey(r.sf3sync_id);
    const label = k === 'item' ? 'Items' : k === 'acc' ? 'Accessories' : (X().types[k]?.name || k);
    if (!groups.has(k)) groups.set(k, { label, n: 0, icon: iconOf(r.sf3sync_id) });
    groups.get(k).n++; groups.get('all').n++;
  }
  const order = [...groups.entries()].sort((a, b) => a[0] === 'all' ? -1 : b[0] === 'all' ? 1 :
    (a[0] === 'item') - (b[0] === 'item') || (a[0] === 'acc') - (b[0] === 'acc') || a[0].localeCompare(b[0]));
  $('#chips').innerHTML = order.map(([k, g]) => `<span class="tchip${k === S.filter ? ' on' : ''}" data-k="${k}">${g.icon ? img(g.icon, 'ic') : ''}${esc(g.label)} <span class="n">${g.n}</span></span>`).join('')
    + `<span class="spacer"></span><button disabled title="${esc(S.T.limits.new_entries.why)}">+ New item</button>`;
  $('#chips').onclick = e => { const c = e.target.closest('.tchip'); if (!c) return; S.filter = c.dataset.k; renderChips(); renderGrid(); };
}
function renderGrid() {
  if (S.view !== 'table' || !$('#grid')) return;
  const rows = S.T.rows.filter(r => named(r) && (S.filter === 'all' || typeKey(r.sf3sync_id) === S.filter) &&
    (!S.find || [r.sf3sync_id, val(r.sf3sync_id, 'name'), r.type_name, val(r.sf3sync_id, 'price')].some(v => String(v).toLowerCase().includes(S.find))));
  const td = (id, col, text, cls = '') => `<td class="${cls} ${mark(id, col)}" data-col="${col}"${mark(id, col) ? ` title="The table's value: ${esc(base(id, col))}"` : ''}>${text}</td>`;
  let h = '<table class="grid"><thead><tr><th></th><th>id</th><th>name</th><th>price</th><th>ATT</th><th>DEF</th><th>range</th><th>effective vs</th><th>modifiers</th><th>casts</th><th>discs</th></tr></thead><tbody>';
  for (const r of rows) {
    const id = r.sf3sync_id;
    const e1 = num(val(id, 'eff1')), p1 = val(id, 'eff1_power');
    const eff = e1 ? `${X().effective[e1] || e1}${num(p1) ? ' +' + p1 : ''}` : '';
    const discs = X().discs.filter(d => r[`${d}_id`]).map(d => `<span class="dtag">${d}</span>`).join('');
    h += `<tr data-id="${id}"${id === S.sel ? ' class="sel"' : ''}><td>${img(iconOf(id))}</td><td class="mono dim">${id}</td>`
      + td(id, 'name', esc(val(id, 'name')) + (differs(r) ? ' <span class="diffdot" title="A scenario has its own value">&#9679;</span>' : ''), 'nm cell')
      + td(id, 'price', esc(val(id, 'price')), 'num cell') + td(id, 'attack', esc(val(id, 'attack')), 'num cell') + td(id, 'defence', esc(val(id, 'defence')), 'num cell')
      + `<td>${esc(val(id, 'range_min'))}-${esc(val(id, 'range_max'))}</td><td>${esc(eff)}</td><td class="dim wrap">${esc(mods(id))}</td>`
      + `<td>${num(val(id, 'use_spell')) ? spellChip(val(id, 'use_spell'), val(id, 'use_level')) : ''}</td><td>${discs}</td></tr>`;
  }
  $('#grid').innerHTML = h + '</tbody></table>';
}
$('#tablePane').addEventListener('click', e => {
  const tr = e.target.closest('#grid tr[data-id]');
  if (tr && !e.target.closest('input')) { S.sel = tr.dataset.id; document.querySelectorAll('#grid tr.sel').forEach(x => x.classList.remove('sel')); tr.classList.add('sel'); renderForm(); }
});
$('#tablePane').addEventListener('dblclick', e => {
  const cell = e.target.closest('#grid td.cell'); if (!cell) return;
  const id = cell.parentElement.dataset.id, col = cell.dataset.col;
  const inp = document.createElement('input'); inp.value = val(id, col);
  if (col === 'name') inp.style.width = '150px';
  cell.innerHTML = ''; cell.appendChild(inp); inp.focus(); inp.select();
  let done = false;
  const finish = ok => { if (done) return; done = true; if (ok && inp.value !== val(id, col)) { if (!setCell(id, col, inp.value)) renderGrid(); } else renderGrid(); };
  inp.addEventListener('keydown', k => { if (k.key === 'Enter') finish(true); if (k.key === 'Escape') finish(false); });
  inp.addEventListener('blur', () => finish(true));
});

function diamond(lo, hi, n = 7) {
  const c = n >> 1; let h = '';
  for (let z = 0; z < n; z++) for (let x = 0; x < n; x++) {
    const d = Math.abs(x - c) + Math.abs(z - c);
    h += `<i class="${d === 0 ? 'me' : (d >= lo && d <= hi ? 'in' : '')}"></i>`;
  }
  return `<div class="dia" style="--n:${n}">${h}</div>`;
}
function inputFor(id, col, cls = 'num', extra = '') {
  return `<input class="${cls} ${mark(id, col)}" data-col="${col}" value="${esc(val(id, col))}"${mark(id, col) ? ` title="The table's value: ${esc(base(id, col))}"` : ''} ${extra}>`;
}
function selectFor(id, col, options) {
  const v = num(val(id, col));
  return `<select class="${mark(id, col)}" data-col="${col}">${options.map(([k, t]) => `<option value="${k}"${num(k) === v ? ' selected' : ''}>${esc(t)}</option>`).join('')}</select>`;
}
function bits(id, col, names) {
  const v = num(val(id, col)) || 0;
  return names.map(([b, t]) => `<label class="cb ${mark(id, col)}"><input type="checkbox" data-bits="${col}" data-bit="${b}"${v & b ? ' checked' : ''}> ${esc(t)}</label>`).join('');
}
function renderForm() {
  const id = S.sel, r = S.byId[id];
  if (!r || !$('#form')) return;
  const x = X();
  const typeOpts = Object.entries(x.types).sort((a, b) => num(a[0]) - num(b[0])).map(([k, t]) => [k, `${t.name || '(no name)'} (${k})`]);
  const effOpts = [[0, 'none'], ...Object.entries(x.effective).map(([k, t]) => [k, t])];
  const statOpts = [[0, 'none'], ...Object.entries(x.stats).map(([k, t]) => [k, t])];
  const spellOpts = [[0, 'none'], ...Object.entries(x.spells).filter(([k, s]) => num(k) && s.name && !/^\?+$/.test(s.name)).map(([k, s]) => [k, `${s.name} (${k})`])];
  const areaOpts = Object.entries(x.areas).map(([k, t]) => [k, t || 'none']);
  const price = num(val(id, 'price')) || 0;
  let modRows = '';
  for (let k = 1; k <= 4; k++) modRows += `<div class="fr">${selectFor(id, `mod${k}_kind`, statOpts)}${inputFor(id, `mod${k}_value`)}</div>`;
  const t = hex(num(val(id, 'type')));
  const seen = new Set(), worn = (x.worn[t] || []).filter(w => { const k = w.who + '/' + w.cls; if (seen.has(k)) return false; seen.add(k); return true; });
  const used = (x.used[id] || []).map(u => {
    if (u.kind === 'start') return `<li>${img(u.face, 'face16')}<b>${esc(u.who)}</b> starts with it <span class="dim">(${esc(u.slot.replace('item', 'item '))})</span></li>`;
    if (u.kind === 'shop') return `<li><span class="tag">${esc(u.scenario)}</span> shop list ${esc(u.list)} <span class="dim">(${esc(u.where.join(', ') || 'no scene opens it')})</span></li>`;
    if (u.kind === 'deal') return `<li><span class="tag">${esc(u.scenario)}</span> deals, list ${esc(u.list)}</li>`;
    if (u.kind === 'rare') return `<li><span class="tag">${esc(u.scenario)}</span> rare items, list ${esc(u.list)}</li>`;
    return `<li>Dropped by ${esc(u.who)}</li>`;
  }).join('') || '<li class="dim">Nothing uses it.</li>';
  const discCols = Object.keys(S.cols).filter(c => c.includes('@'));
  const own = discCols.filter(c => !/^(same|none|)$/.test(val(id, c)));
  const extraOwn = Object.keys(S.pending[id] || {}).concat(Object.keys(S.T.edits[id] || {})).filter(c => c.includes('@') && !own.includes(c));
  const ownRows = [...own, ...new Set(extraOwn)].map(c => { const [b, d] = c.split('@'); return `<div class="fr"><label>${esc(b)}</label><span class="tag">${d}</span>${inputFor(id, c)}<span class="x" data-same="${c}" title="Back to the value every scenario has">same</span></div>`; }).join('')
    || '<div class="dim">Every scenario has the values above.</div>';
  const ownable = Object.values(S.cols).filter(c => c.editable && !c.disc && c.kind !== 'text').map(c => c.name);
  $('#form').innerHTML = `
<div class="ihead">${img(iconOf(id), 'ic big')}<div>${inputFor(id, 'name', 'title')}
<div class="dim">${id} &middot; ${esc(x.types[t]?.name || r.type_name)}</div></div></div>
<label class="fl">Description ${inputFor(id, 'description', 'wide')}</label>
<div class="sec">Shop</div>
<div class="fr"><label>Price</label>${inputFor(id, 'price')}<span class="dim">gold; sells for ${Math.floor(price / 2)}</span></div>
<div class="sec">Type and combat</div>
<div class="fr"><label>Type</label>${selectFor(id, 'type', typeOpts)}</div>
<div class="fr"><label>Attack</label>${inputFor(id, 'attack')}<label>Defence</label>${inputFor(id, 'defence')}</div>
<div class="fr top"><label>Range</label>${inputFor(id, 'range_min')}<span class="dim">to</span>${inputFor(id, 'range_max')}${diamond(num(val(id, 'range_min')), num(val(id, 'range_max')))}
<span class="hint2">${esc(S.cols.range_max?.desc || '')}</span></div>
<div class="fr"><label>Weapon rank</label><span class="dim">attack</span>${inputFor(id, 'attack_rank')}<span class="dim">magic</span>${inputFor(id, 'spell_rank')}</div>
<div class="fr"><label>Area</label>${selectFor(id, 'area', areaOpts)}<span class="hint2">${esc(S.cols.area?.desc || '')}</span></div>
<div class="sec">Effective against</div>
<div class="fr">${selectFor(id, 'eff1', effOpts)}<span class="dim">+</span>${inputFor(id, 'eff1_power')}</div>
<div class="fr">${selectFor(id, 'eff2', effOpts)}<span class="dim">+</span>${inputFor(id, 'eff2_power')}</div>
<div class="sec">Modifiers when worn (4 at most)</div>${modRows}
<div class="sec">Casts when used</div>
<div class="fr">${selectFor(id, 'use_spell', spellOpts)}<span class="dim">level</span>${inputFor(id, 'use_level')}${num(val(id, 'use_spell')) ? spellChip(val(id, 'use_spell')) : ''}</div>
<div class="sec">Who may equip it</div><div class="cbs">${bits(id, 'requires', x.requires)}</div>
<div class="sec">Flags</div><div class="cbs">${bits(id, 'flags', x.flags)}</div>
<div class="sec">Worn by (classes that wear ${esc(x.types[t]?.name || 'this type')})</div>
<div class="chips">${worn.slice(0, 14).map(w => `<span class="chip">${img(w.face, 'face16')}${esc(w.who)} <span class="dim">${esc(w.cls)}</span></span>`).join('') || '<span class="dim">no class row wears this type</span>'}${worn.length > 14 ? `<span class="dim">+${worn.length - 14} more</span>` : ''}</div>
<div class="sec">Used by</div><ul class="used">${used}</ul>
<div class="sec">By scenario</div>
<div>${X().discs.filter(d => r[`${d}_id`]).map(d => `<span class="dtag">${d} ${esc(r[`${d}_id`])}</span>`).join(' ')}</div>
<div class="hint2" style="margin:4px 0">A change above is every scenario's. A scenario's own value stays here:</div>
<div class="warn2">Not applied in builds yet: the Definitive's four scenarios share one item table (S3's), so a build refuses an edit set with a value here. Values the discs have on their own are shown for reference; builds use the values above for every item S3 has.</div>
${ownRows}
<div class="fr"><select id="ownCol">${ownable.map(c => `<option>${esc(c)}</option>`).join('')}</select><select id="ownDisc">${['S1', 'S2', 'PD'].map(d => `<option>${d}</option>`).join('')}</select><button id="ownAdd">Give it its own value</button></div>`;
}
$('#tablePane').addEventListener('change', e => {
  const el = e.target, id = S.sel;
  if (!el.closest('#form')) return;
  if (el.dataset.bits) {
    const col = el.dataset.bits, b = num(el.dataset.bit), v = num(val(id, col)) || 0;
    setCell(id, col, hex(el.checked ? v | b : v & ~b)); return;
  }
  if (el.dataset.col) { if (!setCell(id, el.dataset.col, el.value)) { el.classList.add('bad'); el.title = msg?.text || ''; } }
});
$('#tablePane').addEventListener('click', e => {
  const s = e.target.closest('[data-same]');
  if (s) { setCell(S.sel, s.dataset.same, 'same'); return; }
  if (e.target.id === 'ownAdd') {
    const c = `${$('#ownCol').value}@${$('#ownDisc').value}`;
    setCell(S.sel, c, val(S.sel, $('#ownCol').value) === '' ? '0' : String(num(val(S.sel, $('#ownCol').value))));
  }
});

// ------------------------------------------------------------------------------------------------ Shops
// Each scenario's shop lists in the Definitive's item ids. A change to a list changes the lists that share its bytes on
// the disc too (the note says which). The limits: MAX_ITEMS a list, the bank's room (X023: the lists, deals and rare
// items); both from tools/data/shop_inventory.py, which a build applies the lists with.
const listIds = id => String(val(id, 'items') || '').split(' ').filter(Boolean);
function checkList(v) {
  const ids = v.split(' ').filter(Boolean), L = S.T.limits;
  if (ids.length > L.max_items) return `a list holds at most ${L.max_items} items (9 rows of 7)`;
  const bad = ids.filter(i => !S.T.extra.items[i]);
  if (bad.length) return `${bad.join(', ')}: not an item the Definitive has`;
  return '';
}
function bankBytes(tag) {
  const lists = new Set(S.T.rows.filter(r => r.scenario === tag).map(r => listIds(r.sf3sync_id).join(' ')));
  let n = S.T.limits.fixed[tag] || 0;
  for (const l of lists) n += 4 * (l.split(' ').filter(Boolean).length + 1);
  return n;
}
function listDiff(id) {
  const a = base(id, 'items').split(' ').filter(Boolean), b = listIds(id), I = S.T.extra.items;
  const add = b.filter(x => !a.includes(x)), del = a.filter(x => !b.includes(x));
  const nm = x => I[x]?.name || x;
  const out = [];
  if (add.length) out.push('+ ' + add.map(nm).join(', '));
  if (del.length) out.push('- ' + del.map(nm).join(', '));
  if (!add.length && !del.length && a.join() !== b.join()) out.push('new order');
  return out.join('; ');
}
function firstShop() {
  const tag = S.shopTag || 'S3';
  return (S.T.rows.find(r => r.scenario === tag && r.places.length) || S.T.rows.find(r => r.scenario === tag))?.sf3sync_id;
}
function shopGroup(id) {
  // the list and the lists sharing its bytes on the disc (they stay equal)
  return [id, ...(S.byId[id].shared || []).filter(x => S.byId[x])];
}
function setList(ids) {
  const v = ids.join(' ');
  return setCells(shopGroup(S.sel).map(id => [id, 'items', v]));
}
function itemCell(i) {
  const it = S.T.extra.items[i];
  return it ? `${img(it.icon)}` : '<span class="ic noimg"></span>';
}
function renderShops(first) {
  if (S.view !== 'table' || S.tab !== 'shop_lists') return;
  const sc = $('#shopList')?.scrollTop || 0, gc = $('#shopItems')?.scrollTop || 0;
  const tag = S.byId[S.sel]?.scenario || S.shopTag || 'S3';
  S.shopTag = tag;
  const I = S.T.extra.items, L = S.T.limits;
  const match = r => !S.find || [r.name, ...r.places, ...listIds(r.sf3sync_id).map(i => I[i]?.name || i)].some(v => String(v).toLowerCase().includes(S.find));
  const rows = S.T.rows.filter(r => r.scenario === tag && match(r));
  const li = r => {
    const id = r.sf3sync_id, m = S.pending[id] ? 'pend' : (S.T.edits[id] ? 'ed' : '');
    return `<li data-id="${id}" class="${id === S.sel ? 'on ' : ''}${m}"><span>${esc(r.places.join(', ') || 'no scene opens it')}</span><span class="dim">${esc(r.name)} &middot; ${listIds(id).length}</span></li>`;
  };
  const open = rows.filter(r => r.places.length), idle = rows.filter(r => !r.places.length);
  const r = S.byId[S.sel], ids = listIds(S.sel);
  const group = shopGroup(S.sel).slice(1).map(x => S.byId[x]);
  const opened = group.filter(g => g.places.length);
  const note = group.length
    ? `On the disc ${group.length === 1 ? 'one other list holds' : group.length + ' other lists hold'} the same items (${group.map(g => esc(g.name)).join(', ')})${opened.length ? `, opened in ${esc(opened.flatMap(g => g.places).join(', '))}` : ': no scene opens them'}. A change here changes those lists too.`
    : 'Only this list holds these items.';
  const trs = ids.map((i, k) => {
    const it = I[i] || { name: i };
    return `<tr draggable="true" data-k="${k}"><td class="grip" title="Drag to reorder">&#8942;&#8942;</td><td>${itemCell(i)}</td><td class="nm">${esc(it.name)} <span class="dim mono">${i}</span></td>
      <td>${esc(it.type || '')}</td><td class="num">${esc(it.price ?? '')}</td><td class="num">${esc(it.attack ?? '')}</td><td class="num">${esc(it.defence ?? '')}</td>
      <td>${k % 7 === 0 ? `<span class="dim">row ${k / 7 + 1}</span>` : ''}</td><td class="x" data-del="${k}" title="Take it out of the list">x</td></tr>`;
  }).join('');
  const bar = (u, m) => `<div class="bar"><i style="width:${Math.min(100, 100 * u / m).toFixed(0)}%"${u > m ? ' class="over"' : ''}></i></div>`;
  const chips = list => list.map(i => i.length > 5 ? `<span class="chip">${esc(i)}</span>`
    : `<span class="chip">${itemCell(i)}${esc(I[i]?.name || i)}</span>`).join('');
  const deals = S.T.extra.deals.filter(d => d.scenario === tag && d.items.length);
  const rare = S.T.extra.rare.filter(d => d.scenario === tag && d.items.length);
  $('#tablePane').innerHTML = `<div class="center shops"><div class="split">
<div class="slist" id="shopList"><div class="tbar">${S.T.extra.scenarios.map(t => `<span class="tchip${t === tag ? ' on' : ''}" data-tag="${t}">${t}</span>`).join('')}</div>
<ul>${open.map(li).join('')}</ul>${idle.length ? `<div class="ng">No scene opens these</div><ul>${idle.map(li).join('')}</ul>` : ''}
<div class="hint">The Premium Disc opens no shops of its own.</div></div>
<div class="sdetail">${r ? `<div class="ihead"><div><div class="title2">${esc(r.name)} <span class="dim">(${esc(r.list < 20 ? 'weapon shop' : 'item shop')})</span></div>
<div class="dim">${esc(tag)} &middot; ${r.places.length ? 'opened in ' + esc(r.places.join(', ')) : 'no scene opens it'} &middot; ${ids.length} of ${L.max_items} items</div></div></div>
<div class="note">${note}</div>
<div class="lim"><span>Items</span>${bar(ids.length, L.max_items)}<span class="dim">${ids.length} of ${L.max_items} (9 rows of 7; the shop shows 7 at a time)</span></div>
<div class="lim"><span>${esc(tag)} room</span>${bar(bankBytes(tag), L.room)}<span class="dim">about ${bankBytes(tag).toLocaleString()} of ${L.room.toLocaleString()} bytes for every ${esc(tag)} list, deal and rare item</span></div>
<div id="shopItems"><table class="grid"><thead><tr><th></th><th></th><th>item</th><th>type</th><th>price</th><th>ATT</th><th>DEF</th><th></th><th></th></tr></thead>
<tbody id="shopRows">${trs || '<tr><td colspan="9" class="dim">No items.</td></tr>'}</tbody></table></div>
<div class="fr addrow"><input id="addItem" placeholder="+ Add an item: type a name, a type or an id" autocomplete="off"${ids.length >= L.max_items ? ' disabled' : ''}>
<span class="dim">Drag to reorder: the shop shows them in this order.</span><div id="pick" class="pick hidden"></div></div>
<div class="hint2" title="${esc(L.new_entries.why)}">New items (linked to an existing one, so they appear and leave with it): not yet. Builds hold 318 items.</div>
<div class="cols"><div class="col"><div class="sec">Deals (opened by story flags)</div><ul class="used">${deals.map(d => `<li><span class="mono dim">town ${esc(d.list)}${d.flag && d.flag !== '0x0000' ? ', flag ' + esc(d.flag) : ''}</span> ${chips(d.items)}</li>`).join('') || '<li class="dim">none</li>'}</ul></div>
<div class="col"><div class="sec">Rare items (offered on leaving, each once)</div><ul class="used">${rare.map(d => `<li><span class="mono dim">town ${esc(d.list)}</span> ${chips(d.items)}</li>`).join('') || '<li class="dim">none</li>'}</ul></div></div>
<div class="hint2">Deals and rare items are shown here; changing them is not built yet.</div>` : ''}</div></div></div>`;
  $('#shopList').scrollTop = sc; if ($('#shopItems')) $('#shopItems').scrollTop = gc;
  if (first) $('#shopList li.on')?.scrollIntoView({ block: 'nearest' });
}
function pickMatches(q) {
  q = q.trim().toLowerCase();
  const I = S.T.extra.items, out = [];
  for (const [id, it] of Object.entries(I)) {
    if (q && !(it.name.toLowerCase().includes(q) || (it.type || '').toLowerCase().includes(q) || id.toLowerCase().includes(q))) continue;
    out.push([id, it]); if (out.length >= 60) break;
  }
  return out;
}
$('#tablePane').addEventListener('input', e => {
  if (e.target.id !== 'addItem') return;
  const m = pickMatches(e.target.value), pick = $('#pick');
  pick.innerHTML = m.map(([id, it], k) => `<div class="pi${k ? '' : ' hi'}" data-add="${id}">${img(it.icon)} ${esc(it.name)} <span class="dim">${esc(it.type || '')} &middot; ${esc(it.price)} &middot; ${id}${it.discs.length < 4 ? ' &middot; ' + it.discs.join(' ') : ''}</span></div>`).join('') || '<div class="dim">no item matches</div>';
  pick.classList.remove('hidden');
});
$('#tablePane').addEventListener('keydown', e => {
  if (e.target.id !== 'addItem') return;
  if (e.key === 'Enter') { const f = $('#pick .pi'); if (f) addToList(f.dataset.add); }
  if (e.key === 'Escape') $('#pick').classList.add('hidden');
});
$('#tablePane').addEventListener('focusout', e => { if (e.target.id === 'addItem') setTimeout(() => $('#pick')?.classList.add('hidden'), 150); });
function addToList(id) {
  if (setList([...listIds(S.sel), id])) { const a = $('#addItem'); if (a) { a.focus(); } }
}
$('#tablePane').addEventListener('mousedown', e => { const p = e.target.closest('[data-add]'); if (p) { e.preventDefault(); addToList(p.dataset.add); } });
$('#tablePane').addEventListener('click', e => {
  if (S.tab !== 'shop_lists') return;
  const t = e.target.closest('[data-tag]');
  if (t) { S.shopTag = t.dataset.tag; S.sel = firstShop(); renderShops(true); renderStatus(); return; }
  const l = e.target.closest('#shopList li[data-id]');
  if (l) { S.sel = l.dataset.id; renderShops(); renderStatus(); return; }
  const d = e.target.closest('[data-del]');
  if (d) { const ids = listIds(S.sel); ids.splice(+d.dataset.del, 1); setList(ids); }
});
let dragFrom = null;
$('#tablePane').addEventListener('dragstart', e => { const tr = e.target.closest('#shopRows tr[data-k]'); if (tr) { dragFrom = +tr.dataset.k; e.dataTransfer.effectAllowed = 'move'; } });
$('#tablePane').addEventListener('dragover', e => { if (dragFrom !== null && e.target.closest('#shopRows')) e.preventDefault(); });
$('#tablePane').addEventListener('drop', e => {
  const tr = e.target.closest('#shopRows tr[data-k]'); if (dragFrom === null || !tr) return;
  e.preventDefault();
  const ids = listIds(S.sel), to = +tr.dataset.k, [x] = ids.splice(dragFrom, 1);
  ids.splice(to, 0, x); dragFrom = null;
  if (to !== undefined) setList(ids);
});
$('#tablePane').addEventListener('dragend', () => { dragFrom = null; });

// ------------------------------------------------------------------------------------------------ Changes
function renderChanges() {
  const label = S.state.tabs.find(t => t.table === S.tab)?.label;
  const rows = [];
  const ids = new Set([...Object.keys(S.T.edits), ...Object.keys(S.pending)]);
  const order = id => S.tab === 'shop_lists' ? S.byId[id].scenario + String(S.byId[id].list).padStart(3, '0') : String(num(id)).padStart(6, '0');
  for (const id of [...ids].sort((a, b) => order(a).localeCompare(order(b)))) {
    const cols = new Set([...Object.keys(S.T.edits[id] || {}), ...Object.keys(S.pending[id] || {})]);
    for (const c of cols) {
      if (c === 'based_on') continue;
      const p = S.pending[id] && c in S.pending[id];
      if (S.tab === 'shop_lists') {
        const r = S.byId[id], d = listDiff(id);
        rows.push(`<tr><td>${esc(label)}</td><td></td><td class="nm">${esc(r.scenario)} ${esc(r.name)} <span class="dim">${esc(r.places.join(', ') || 'no scene opens it')}</span></td><td>items</td>
          <td class="dim">${base(id, c).split(' ').filter(Boolean).length} items</td><td class="${p ? 'pend' : 'edv'}">${listIds(id).length} items${d ? ': ' + d : ''}${p ? ' <span class="dim">not saved</span>' : ''}</td>
          <td><button data-revert="${id}|${c}">Revert</button></td></tr>`);
        continue;
      }
      rows.push(`<tr><td>${esc(label)}</td><td>${img(iconOf(id))}</td><td class="nm">${esc(val(id, 'name'))} <span class="dim mono">${id}</span></td><td>${esc(c)}</td>
        <td class="dim">${esc(base(id, c) || '-')}</td><td class="${p ? 'pend' : 'edv'}">${esc(p && S.pending[id][c] === null ? '(the table\'s value)' : val(id, c))}${p ? ' <span class="dim">not saved</span>' : ''}</td>
        <td><button data-revert="${id}|${c}">Revert</button></td></tr>`);
    }
  }
  const L = S.T.limits;
  const bar = (u, m, cls = '') => `<div class="bar"><i class="${cls}" style="width:${Math.min(100, 100 * u / m).toFixed(0)}%"></i></div>`;
  $('#changesPane').innerHTML = `<div class="changes"><h2>Changes</h2>
<div class="dim">Edit set "${esc(curName() || 'none yet')}": every change against the table's values (the discs' tables with the project's own changes).
It is saved in the builder's data folder (<span class="mono">mods\\${esc(S.state.current || '...')}\\tables</span>): table changes as override rows (the format of
<span class="mono">data\\overrides</span>), shop lists in the terms of the shop inventories workbook; the builder lists the set on its Mods step.
${otherTables()}</div>
<table class="grid"><thead><tr><th>table</th><th></th><th>row</th><th>column</th><th>table's value</th><th>yours</th><th></th></tr></thead>
<tbody>${rows.join('') || '<tr><td colspan="7" class="dim">No changes yet.</td></tr>'}</tbody></table>
<div style="display:flex;gap:30px">
<div style="flex:1"><div class="sec">Room</div>
${S.tab === 'shop_lists' ? S.T.extra.scenarios.map(t => `<div class="lim"><span>${t} room</span>${bar(bankBytes(t), L.room)}<span class="dim">about ${bankBytes(t).toLocaleString()} of ${L.room.toLocaleString()} bytes</span></div>`).join('') + `<div class="dim">A list holds at most ${L.max_items} items (9 rows of 7).</div>` :
`<div class="lim"><span>${esc(label)}</span>${bar(L.used, (L.max ?? L.used) + 1)}<span class="dim">${L.used} of ${(L.max ?? L.used) + 1} ids</span></div>`}
${L.built != null ? `<div class="lim"><span>Builds</span>${bar(L.built + 1, (L.max ?? L.built) + 1, 'built')}<span class="dim">builds hold ${L.built + 1} (${hex(0, 3)}-${hex(L.built, 3)})</span></div>` : ''}
${S.tab === 'shop_lists' ? '' : `<div class="dim">${esc(L.new_entries.why)}</div>`}</div>
<div style="flex:1"><div class="sec">Checks</div><ul class="used">
<li class="ok">${S.tab === 'shop_lists' ? `Each list is checked as you change it: at most ${L.max_items} items, each an item the Definitive has; a list a scene opens keeps at least one item. A save that would pass a bank's room is refused.`
  : 'Each value is checked against its field\'s size as you type; a link (a spell) must name a row that exists.'}</li>
${S.problems.map(p => `<li class="bad">${esc(p)}</li>`).join('')}${S.warnings.map(p => `<li class="warn">${esc(p)}</li>`).join('')}
<li class="dim">A build applies the set after the project's own changes and reports there what it could not apply.</li></ul></div></div></div>`;
}
function otherTables() {
  const s = S.state.sets.find(x => x.id === S.state.current);
  const other = Object.entries(s?.tables || {}).filter(([t, n]) => t !== S.tab && n);
  if (!other.length) return '';
  return '<br>Also in this set: ' + other.map(([t, n]) => `<a data-open="${t}">${esc(S.state.tabs.find(x => x.table === t)?.label || t)}: ${plural(n, t === 'shop_lists' ? 'list' : 'row')}</a>`).join(', ');
}
$('#changesPane').addEventListener('click', async e => {
  const o = e.target.closest('[data-open]');
  if (o) { await openTab(o.dataset.open); show('changes'); renderChanges(); return; }
  const b = e.target.closest('[data-revert]'); if (!b) return;
  const [id, c] = b.dataset.revert.split('|');
  setCell(id, c, null);
});

boot().catch(ex => status(ex.message, 'bad'));
