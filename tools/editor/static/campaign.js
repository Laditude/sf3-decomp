// SF3Sync campaign map: every scene of a bank and the moves between them (tools/editor/campaign.py).
'use strict';

const $ = (id) => document.getElementById(id);
const SVGNS = 'http://www.w3.org/2000/svg';
const W = 176, H = 42, GX = 70, GY = 16;
const C = { data: null, bank: 0, sel: null, view: { x: 40, y: 40, k: 0.8 }, pos: {}, layer: {} };

async function api(path, body) {
  const r = await fetch(path, body === undefined ? {} : { method: 'POST', headers: { 'Content-Type': 'application/json' }, body: JSON.stringify(body) });
  const j = await r.json();
  if (!r.ok) throw new Error(j.error || r.statusText);
  return j;
}
const esc = (s) => String(s).replace(/[&<>"]/g, (c) => ({ '&': '&amp;', '<': '&lt;', '>': '&gt;', '"': '&quot;' })[c]);
function status(m, cls = '') { const s = $('status'); s.textContent = m; s.className = 'status ' + cls; }
function localGet(k) { try { return localStorage.getItem('sf3map.' + k); } catch (e) { return null; } }
function localSet(k, v) { try { localStorage.setItem('sf3map.' + k, v); } catch (e) { /* private mode */ } }

const bankData = () => C.data.banks.find((b) => b.bank === C.bank);
const nodeOf = (id) => bankData().nodes.find((n) => n.id === id);
const label = (n) => (n ? (n.place || n.name) : '?');
const shown = (e) => $('showLosses').checked || (e.kind !== 'defeat' && e.kind !== 'retreat');

async function load(refresh) {
  status('reading every scene ...');
  C.data = await api('/api/campaign' + (refresh ? '?refresh=1' : ''));
  const tabs = $('bankTabs'); tabs.innerHTML = '';
  const rank = (b) => ([1, 2, 0, 3].includes(b) ? [1, 2, 0, 3].indexOf(b) : b);   // Scenario 1, 2, 3, the PD, mixed
  C.data.banks.sort((a, b) => rank(a.bank) - rank(b.bank));
  for (const b of C.data.banks) {
    const t = document.createElement('button'); t.textContent = b.name; t.dataset.bank = b.bank;
    t.onclick = () => { C.bank = b.bank; localSet('bank', b.bank); C.sel = null; build(); };
    tabs.appendChild(t);
  }
  const want = +(new URLSearchParams(location.search).get('bank') ?? localGet('bank') ?? C.data.banks[0].bank);
  C.bank = C.data.banks.some((b) => b.bank === want) ? want : C.data.banks[0].bank;
  build();
  status(`${C.data.banks.reduce((n, b) => n + b.nodes.length, 0)} scenes, ${C.data.banks.reduce((n, b) => n + b.edges.length, 0)} moves`);
}

// ------------------------------------------------------------------------------------------------
// layout: layers by distance from the bank's new-game start (then each unreached group from its first
// scene), order in a layer by the mean position of the scenes leading in (a few sweeps)

function layout(bk) {
  const ids = bk.nodes.map((n) => n.id), has = new Set(ids);
  const out = {}, inn = {};
  for (const id of ids) { out[id] = []; inn[id] = []; }
  for (const e of bk.edges) {
    if (!has.has(e.from) || !has.has(e.to) || e.from === e.to || e.kind === 'defeat' || e.kind === 'retreat') continue;
    if (!out[e.from].includes(e.to)) { out[e.from].push(e.to); inn[e.to].push(e.from); }
  }
  const layer = {}, groups = [];
  const bfs = (root) => {
    const q = [root]; layer[root] = 0; const g = [root];
    while (q.length) { const v = q.shift(); for (const w of out[v]) if (layer[w] === undefined) { layer[w] = layer[v] + 1; q.push(w); g.push(w); } }
    groups.push(g);
  };
  if (has.has(bk.start)) bfs(bk.start);
  if ($('showAll').checked) {
    const rest = ids.filter((id) => layer[id] === undefined).sort((a, b) => inn[a].length - inn[b].length || a - b);
    for (const id of rest) if (layer[id] === undefined) bfs(id);
  }
  const pos = {}; let y0 = 0;
  for (const g of groups) {
    const byL = {};
    for (const id of g) (byL[layer[id]] = byL[layer[id]] || []).push(id);
    const L = Object.keys(byL).map(Number).sort((a, b) => a - b);
    for (const l of L) byL[l].sort((a, b) => a - b);
    const idx = {};
    for (let sweep = 0; sweep < 4; sweep++) {
      for (const l of L) {
        byL[l].forEach((id, i) => { idx[id] = i; });
        if (l === L[0]) continue;
        const bary = (id) => { const p = inn[id].filter((v) => idx[v] !== undefined && layer[v] < l); return p.length ? p.reduce((s, v) => s + idx[v], 0) / p.length : idx[id]; };
        byL[l].sort((a, b) => bary(a) - bary(b));
        byL[l].forEach((id, i) => { idx[id] = i; });
      }
    }
    let rows = 0;
    for (const l of L) { byL[l].forEach((id, i) => { pos[id] = { x: l * (W + GX), y: y0 + i * (H + GY) }; }); rows = Math.max(rows, byL[l].length); }
    y0 += rows * (H + GY) + 90;
  }
  return { pos, layer };
}

// ------------------------------------------------------------------------------------------------
// drawing

function el(tag, attrs, parent) {
  const e = document.createElementNS(SVGNS, tag);
  for (const [k, v] of Object.entries(attrs || {})) e.setAttribute(k, v);
  if (parent) parent.appendChild(e);
  return e;
}

function build() {
  for (const t of $('bankTabs').children) t.classList.toggle('on', +t.dataset.bank === C.bank);
  const bk = bankData();
  const { pos, layer } = layout(bk);
  C.pos = pos; C.layer = layer;
  const eg = $('edges'), ng = $('nodes'); eg.innerHTML = ''; ng.innerHTML = '';
  // detours of this bank: the move they replace, and where they go
  const detours = C.data.handovers.filter((h) => h.bank === C.bank && h.go_bank === C.bank);
  const all = bk.edges.filter((e) => shown(e) && pos[e.from] && pos[e.to]);
  for (const d of detours) if (pos[d.from] && pos[d.go_scene]) all.push({ from: d.from, to: d.go_scene, entry: d.go_entry, kind: 'detour', label: 'detour', handover: d });
  C.edges = all;
  // one line per pair of scenes (the panel lists every move): the strongest kind, dashed if all are guarded
  const rank = { detour: 5, victory: 4, goto: 3, exit: 2, retreat: 1, defeat: 0 };
  const pairs = new Map();
  all.forEach((e, i) => {
    if (e.from === e.to) return;
    const fwd = (layer[e.to] ?? 0) > (layer[e.from] ?? 0) && pos[e.to].x > pos[e.from].x;
    if (!fwd && !$('showBack').checked && e.kind !== 'detour' && e.kind !== 'goto') return;
    const k = e.from + '>' + e.to + (e.kind === 'detour' ? 'd' : '');
    const p = pairs.get(k);
    if (!p) pairs.set(k, { e, i, all: [e], guarded: e.guard != null });
    else { p.all.push(e); p.guarded = p.guarded && e.guard != null; if (rank[e.kind] > rank[p.e.kind]) { p.e = e; p.i = i; } }
  });
  for (const { e, i, all: es, guarded } of pairs.values()) {
    const a = pos[e.from], b = pos[e.to];
    let d;
    if ((layer[e.to] ?? 0) > (layer[e.from] ?? 0) && b.x > a.x) {
      const x1 = a.x + W, y1 = a.y + H / 2, x2 = b.x, y2 = b.y + H / 2, mx = (x1 + x2) / 2;
      d = `M${x1},${y1} C${mx},${y1} ${mx},${y2} ${x2},${y2}`;
    } else {                                     // back or sideways: an arc under the boxes
      const x1 = a.x + W / 2, y1 = a.y + H, x2 = b.x + W / 2, y2 = b.y + H, dy = 40 + Math.abs(x2 - x1) * 0.12;
      d = `M${x1},${y1} C${x1},${Math.max(y1, y2) + dy} ${x2},${Math.max(y1, y2) + dy} ${x2},${y2}`;
    }
    const cls = `edge ${e.kind}${guarded ? ' guard' : ''}`;
    const p = el('path', { d, class: cls, 'marker-end': 'url(#arrow)', 'data-i': i }, eg);
    const hit = el('path', { d, class: 'edgehit', 'data-i': i }, eg);
    hit.addEventListener('click', (ev) => { ev.stopPropagation(); selectEdge(i); });
    hit.appendChild(el('title')).textContent = `${label(nodeOf(e.from))} → ${label(nodeOf(e.to))}: ` +
      es.map((x) => x.label + (x.guard != null ? ' (while flag 0x' + x.guard.toString(16).toUpperCase() + ' is clear)' : '')).join(', ');
    for (const x of es) x.path = p;
  }
  for (const n of bk.nodes) {
    const p = pos[n.id]; if (!p) continue;
    const g = el('g', { class: `node ${n.kind}${n.id === bk.start ? ' start' : ''}`, transform: `translate(${p.x},${p.y})`, 'data-id': n.id }, ng);
    el('rect', { width: W, height: H }, g);
    const t1 = el('text', { x: 8, y: 17 }, g); t1.textContent = clip(n.place || n.name, 26);
    const t2 = el('text', { x: 8, y: 33, class: 'sub' }, g); t2.textContent = `${n.id} · ${n.kind === 'compiled' ? 'scenes/' + n.name : n.name}`;
    g.appendChild(el('title')).textContent = `${n.place || ''} (${n.name}, scene ${n.id})`;
    g.addEventListener('click', (ev) => { ev.stopPropagation(); selectNode(n.id); });
    n.g = g;
  }
  ensureArrow();
  applyView();
  if (C.sel && C.sel.node !== undefined && pos[C.sel.node]) selectNode(C.sel.node, false); else { C.sel = null; highlight(null); details(); }
}

function clip(s, n) { return s.length > n ? s.slice(0, n - 1) + '…' : s; }

function ensureArrow() {
  const svg = $('graph');
  if (svg.querySelector('#arrow')) return;
  const defs = el('defs', {}, svg);
  const m = el('marker', { id: 'arrow', viewBox: '0 0 10 10', refX: 9, refY: 5, markerWidth: 7, markerHeight: 7, orient: 'auto-start-reverse' }, defs);
  el('path', { d: 'M0,0 L10,5 L0,10 z', fill: '#9aa6c2' }, m);
}

function applyView() { $('view').setAttribute('transform', `translate(${C.view.x},${C.view.y}) scale(${C.view.k})`); }

// ------------------------------------------------------------------------------------------------
// selection and details

function highlight(ids, edgeIdx) {
  const set = ids ? new Set(ids) : null;
  for (const n of bankData().nodes) if (n.g) n.g.classList.toggle('dim', !!set && !set.has(n.id));
  const paths = new Map();                            // a merged line is lit when any of its moves is
  C.edges.forEach((e, i) => {
    if (!e.path) return;
    const on = edgeIdx !== undefined ? i === edgeIdx || (C.edges[edgeIdx] && C.edges[edgeIdx].path === e.path)
      : set && set.has(e.from) && set.has(e.to) && (C.sel && (e.from === C.sel.node || e.to === C.sel.node));
    paths.set(e.path, paths.get(e.path) || !!on);
  });
  for (const [p, on] of paths) { p.classList.toggle('dim', !!set && !on); p.classList.toggle('hi', on); }
  for (const n of bankData().nodes) if (n.g) n.g.classList.toggle('sel', !!C.sel && C.sel.node === n.id);
}

function moveLine(e, dir) {
  const other = nodeOf(dir === 'out' ? e.to : e.from);
  const g = e.guard != null ? `<span class="g"> while flag 0x${e.guard.toString(16).toUpperCase()} is clear${e.guard_note ? ' (' + esc(e.guard_note) + ')' : ''}</span>` : '';
  if (dir === 'in') return `<b>${esc(label(other))}</b> <span class="dim">(${e.from})</span> by ${esc(e.label)}${g}`;
  return `${esc(e.label)} → <b>${esc(label(other))}</b> <span class="dim">(${e.to}${e.entry != null ? '.' + e.entry : ''})</span>${g}`;
}

function selectNode(id, center = true) {
  const bk = bankData(); const n = nodeOf(id); if (!n) return;
  C.sel = { node: id };
  const outs = C.edges.map((e, i) => [e, i]).filter(([e]) => e.from === id);
  const ins = C.edges.map((e, i) => [e, i]).filter(([e]) => e.to === id);
  highlight([id, ...outs.map(([e]) => e.to), ...ins.map(([e]) => e.from)]);
  const compiled = bk.nodes.filter((x) => x.kind === 'compiled' && x.base === id);
  const hands = C.data.handovers.filter((h) => h.bank === C.bank && h.from === id);
  $('details').innerHTML = `<h3>${esc(n.place || n.name)}</h3>
    <div class="kv"><b>${C.data.banks.find((b) => b.bank === C.bank).name}</b> scene <b>${n.id}</b> · ${esc(n.kind === 'compiled' ? 'scenes/' + n.name : n.name)}${n.battle != null ? ' · battle ' + n.battle : ''}${n.location != null ? ' · location ' + n.location : ''}${n.id === bk.start ? ' · <b>new game starts here</b>' : ''}</div>
    <div class="acts">${n.kind === 'compiled' ? `<button id="aOpen" class="accent">Open in the scene editor</button>` : `<button id="aNew">New scene on this room...</button>`}</div>
    <h4>Leads to</h4>${outs.map(([e, i]) => `<div class="move" data-i="${i}">${moveLine(e, 'out')}</div>`).join('') || '<div class="dim">nothing in its warp table</div>'}
    <h4>Reached from</h4>${ins.map(([e, i]) => `<div class="move" data-i="${i}">${moveLine(e, 'in')}</div>`).join('') || '<div class="dim">no scene of this bank leads here</div>'}
    ${hands.length ? `<h4>Hand-overs and detours</h4>${hands.map((h) => `<div class="kv">${esc(h.note)}</div>`).join('')}` : ''}
    ${n.flags && n.flags.length ? `<h4>Story flags</h4>${n.flags.map((f) => `<div class="kv">${f.tests ? 'tests' : ''}${f.tests && f.sets ? ' and ' : ''}${f.sets ? 'sets' : ''}
      <b>${esc(f.name || '')}</b> <span class="dim">0x${f.flag.toString(16).toUpperCase()}</span>${f.tests && !f.sets ? (f.set_by.length ? ` · set by ${f.set_by.map((s) => `<a href="#" data-open="${esc(s)}">${esc(s)}</a>`).join(', ')}` : ' · <span class="g">no compiled scene sets it</span>') : ''}</div>`).join('')}` : ''}
    ${compiled.length ? `<h4>Compiled scenes on this room</h4>${compiled.map((c) => `<div class="move" data-open="${esc(c.name)}">scenes/${esc(c.name)} (scene ${c.id})</div>`).join('')}` : ''}
    <p class="dim" style="font-size:11px">Click a move to see it, or to put a bridging scene on it.</p>`;
  for (const d of $('details').querySelectorAll('[data-i]')) d.onclick = () => selectEdge(+d.dataset.i);
  for (const d of $('details').querySelectorAll('[data-open]')) d.onclick = () => openEditor(d.dataset.open);
  if ($('aOpen')) $('aOpen').onclick = () => openEditor(n.name);
  if ($('aNew')) $('aNew').onclick = () => newScene(n);
  if (center) centerOn(id);
}

function selectEdge(i) {
  const e = C.edges[i]; if (!e) return;
  C.sel = { edge: i };
  highlight([e.from, e.to], i);
  const a = nodeOf(e.from), b = nodeOf(e.to);
  $('details').innerHTML = `<h3>${esc(label(a))} → ${esc(label(b))}</h3>
    <div class="kv">${esc(e.label)}${e.exit != null ? ' (exit ' + e.exit + ')' : ''} from scene <b>${e.from}</b> to scene <b>${e.to}</b>${e.entry != null ? ' entry <b>' + e.entry + '</b>' : ''}</div>
    ${e.guard != null ? `<div class="kv">only while flag <b>0x${e.guard.toString(16).toUpperCase()}</b> is clear${e.guard_note ? ' (' + esc(e.guard_note) + ')' : ''}; once it is set the scene's next move for that exit applies</div>` : ''}
    ${e.handover ? `<div class="kv">${esc(e.handover.note)}</div>` : ''}
    <div class="acts">${e.kind !== 'detour' ? `<button id="aBridge" class="accent">Insert a bridging scene here...</button>` : ''}
      <button id="aFrom">Show ${esc(clip(label(a), 18))}</button><button id="aTo">Show ${esc(clip(label(b), 18))}</button></div>
    <p class="dim" style="font-size:11px">A bridging scene plays once, the first time the game makes this move, then carries on to where the move went
    (a campaign.json detour; with a flag, only while that flag is set).</p>`;
  $('aFrom').onclick = () => selectNode(e.from); $('aTo').onclick = () => selectNode(e.to);
  if ($('aBridge')) $('aBridge').onclick = () => bridge(e);
}

function details() { $('details').innerHTML = '<div class="dim pad">Click a scene or a move. Scroll to zoom, drag to pan.</div>'; }

function centerOn(id) {
  const p = C.pos[id]; if (!p) return;
  const r = $('graph').getBoundingClientRect();
  C.view.x = r.width / 2 - (p.x + W / 2) * C.view.k; C.view.y = r.height / 2 - (p.y + H / 2) * C.view.k;
  applyView();
}

// ------------------------------------------------------------------------------------------------
// actions

function openEditor(name) { location.href = '/?scene=' + encodeURIComponent(name); }

function modal(html, onOk, okText = 'OK') {
  $('modalBody').innerHTML = html; $('modal').classList.remove('hidden');
  $('modalOk').textContent = okText;
  $('modalCancel').classList.toggle('hidden', !onOk);
  $('modalOk').onclick = async () => { if (onOk && (await onOk()) === false) return; $('modal').classList.add('hidden'); };
  $('modalCancel').onclick = () => $('modal').classList.add('hidden');
}

const slug = (s) => s.toLowerCase().replace(/[^a-z0-9]+/g, '_').replace(/^_+|_+$/g, '').slice(0, 30) || 'scene';

function newScene(n) {
  modal(`<h3>New scene on ${esc(label(n))}</h3>
    <div class="row"><label>folder name</label><input id="mName" value="${esc(slug('new_' + (n.place || n.name)))}"></div>
    <p class="dim">A new ${esc(bankData().name)} scene starting from this room (its map, people and doors). Link it into the story
    with a bridging scene on a move, or a "go to scene" in another scene.</p>`, async () => {
    try { await api('/api/new', { name: $('mName').value.trim().toLowerCase(), base: n.id, bank: C.bank }); }
    catch (x) { alert(x.message); return false; }
    openEditor($('mName').value.trim().toLowerCase());
  }, 'Create and open');
}

function bridge(e) {
  const a = nodeOf(e.from), b = nodeOf(e.to);
  const rooms = [b, a].filter((x) => x && x.kind !== 'battle' && x.kind !== 'compiled');
  modal(`<h3>Bridging scene: ${esc(label(a))} → ${esc(label(b))}</h3>
    <div class="row"><label>folder name</label><input id="mName" value="${esc(slug((label(a)) + '_to_' + label(b)))}"></div>
    <div class="row"><label>room</label><select id="mRoom">${rooms.map((r) => `<option value="${r.id}">${esc(label(r))} (${r.id}${r === b ? ', where the move goes' : ', where it comes from'})</option>`).join('')}</select></div>
    <div class="row"><label>only while flag</label><input id="mFlag" placeholder="(always: leave empty) e.g. 0xFB2"></div>
    <p class="dim">Makes scenes/&lt;name&gt; on that room (it plays when the move first happens, then goes on to ${esc(label(b))}
    entry ${e.entry}) and adds the detour to campaign.json. Run in game rebuilds the whole image after that.</p>`, async () => {
    const name = $('mName').value.trim().toLowerCase();
    const flag = $('mFlag').value.trim() || null;
    if (!rooms.length) { alert('Neither end of this move is a room a scene can start from (battles can\'t be bases yet).'); return false; }
    try { await api('/api/bridge', { name, bank: C.bank, from: e.from, to: e.to, entry: e.entry, room: +$('mRoom').value, flag }); }
    catch (x) { alert(x.message); return false; }
    status(`made scenes/${name} and its detour`, 'ok');
    await load(true);
    const nn = bankData().nodes.find((x) => x.name === name); if (nn) selectNode(nn.id);
  }, 'Create');
}

// ------------------------------------------------------------------------------------------------
// pan, zoom, find

const svg = $('graph'); let pan = null;
svg.addEventListener('mousedown', (e) => { pan = { x: e.clientX, y: e.clientY, vx: C.view.x, vy: C.view.y, moved: false }; svg.classList.add('panning'); });
window.addEventListener('mousemove', (e) => {
  if (!pan) return;
  if (Math.abs(e.clientX - pan.x) + Math.abs(e.clientY - pan.y) > 3) pan.moved = true;
  C.view.x = pan.vx + e.clientX - pan.x; C.view.y = pan.vy + e.clientY - pan.y; applyView();
});
window.addEventListener('mouseup', () => { svg.classList.remove('panning'); if (pan && !pan.moved) { C.sel = null; highlight(null); details(); } pan = null; });
svg.addEventListener('wheel', (e) => {
  e.preventDefault();
  const r = svg.getBoundingClientRect(); const mx = e.clientX - r.left, my = e.clientY - r.top;
  const k = Math.min(3, Math.max(0.08, C.view.k * (e.deltaY < 0 ? 1.15 : 1 / 1.15)));
  C.view.x = mx - (mx - C.view.x) * k / C.view.k; C.view.y = my - (my - C.view.y) * k / C.view.k; C.view.k = k; applyView();
}, { passive: false });
$('find').addEventListener('keydown', (e) => {
  if (e.key !== 'Enter') return;
  const q = e.target.value.trim().toLowerCase(); if (!q) return;
  for (const b of [bankData(), ...C.data.banks.filter((x) => x.bank !== C.bank)]) {
    const n = b.nodes.find((x) => String(x.id) === q || (x.place || '').toLowerCase().includes(q) || x.name.toLowerCase().includes(q));
    if (n) { if (b.bank !== C.bank) { C.bank = b.bank; build(); } selectNode(n.id); return; }
  }
  status(`no scene matches "${q}"`, 'err');
});
$('showLosses').onchange = build; $('showAll').onchange = build; $('showBack').onchange = build;

load().catch((e) => status(e.message, 'err'));
