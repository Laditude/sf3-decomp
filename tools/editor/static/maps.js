// SF3Sync maps: every map (MPD) of the four discs, the scenes that use it, new scenes on any of them.
'use strict';

const $ = (id) => document.getElementById(id);
const M = { list: [], tag: 'all', sel: null };
const BANKS = ['Scenario 3', 'Scenario 1', 'Scenario 2', 'Premium Disc'];
const TAGS = [['all', 'All'], ['S3', 'Scenario 3'], ['S1', 'Scenario 1'], ['S2', 'Scenario 2'], ['PD', 'Premium Disc']];

async function api(path, body) {
  const r = await fetch(path, body === undefined ? {} : { method: 'POST', headers: { 'Content-Type': 'application/json' }, body: JSON.stringify(body) });
  const j = await r.json();
  if (!r.ok) throw new Error(j.error || r.statusText);
  return j;
}
const esc = (s) => String(s).replace(/[&<>"]/g, (c) => ({ '&': '&amp;', '<': '&lt;', '>': '&gt;', '"': '&quot;' })[c]);
function status(m, cls = '') { const s = $('status'); s.textContent = m; s.className = 'status ' + cls; }
const slug = (s) => s.toLowerCase().replace(/[^a-z0-9]+/g, '_').replace(/^_+|_+$/g, '').slice(0, 30) || 'scene';
const placeOf = (m) => (m.rows.find((r) => r.place) || {}).place || '';

async function load() {
  M.list = await api('/api/maps');
  const tabs = $('tagTabs'); tabs.innerHTML = '';
  for (const [t, nm] of TAGS) {
    const b = document.createElement('button'); b.textContent = nm + (t === 'all' ? '' : ` (${M.list.filter((m) => m.tag === t).length})`);
    b.onclick = () => { M.tag = t; render(); }; b.dataset.tag = t; tabs.appendChild(b);
  }
  render();
  status(`${M.list.length} maps; ${M.list.filter((m) => m.fid != null).length} on the merged disc`);
}

function shown(m) {
  if (M.tag !== 'all' && m.tag !== M.tag) return false;
  const used = m.rooms || m.battles;
  if (!used && !$('fUnused').checked) return false;
  if (used && !(($('fRooms').checked && m.rooms) || ($('fBattles').checked && m.battles))) return false;
  const q = $('find').value.trim().toLowerCase();
  if (!q) return true;
  return m.name.toLowerCase().includes(q) || m.rows.some((r) => (r.place || '').toLowerCase().includes(q) || r.x1.toLowerCase().includes(q) || String(r.row) === q);
}

function render() {
  for (const b of $('tagTabs').children) b.classList.toggle('on', b.dataset.tag === M.tag);
  const g = $('grid'); g.innerHTML = '';
  const io = new IntersectionObserver((ents) => {           // thumbnails as cards come into view
    for (const e of ents) if (e.isIntersecting) { const d = e.target; d.style.backgroundImage = `url(${d.dataset.src})`; d.textContent = ''; io.unobserve(d); }
  }, { root: g, rootMargin: '300px' });
  for (const m of M.list.filter(shown)) {
    const c = document.createElement('div'); c.className = 'mcard' + (M.sel === m.key ? ' sel' : '');
    c.innerHTML = `<div class="img" data-src="${m.thumb}">rendering...</div>
      <div class="t">${esc(m.name)}<span class="badge ${m.tag === 'S3' ? 'room' : 'unused'}">${m.tag}</span>${m.rooms ? '<span class="badge room">room</span>' : ''}${m.battles ? '<span class="badge battle">battle</span>' : ''}${!m.rooms && !m.battles ? '<span class="badge unused">not used</span>' : ''}${m.fid == null ? '<span class="badge off">not on the disc</span>' : ''}</div>
      <div class="p" title="${esc(m.rows.map((r) => (r.place || r.x1) + ' (' + BANKS[r.bank] + ' ' + r.row + ')').join(', '))}">${esc(placeOf(m) || m.rows.map((r) => r.x1).join(', ') || '-')}</div>`;
    c.onclick = () => select(m.key);
    g.appendChild(c);
    io.observe(c.querySelector('.img'));
  }
}

function select(key) {
  const m = M.list.find((x) => x.key === key); if (!m) return;
  M.sel = key;
  for (const c of $('grid').children) c.classList.remove('sel');
  const rooms = m.rows.filter((r) => !r.battle), battles = m.rows.filter((r) => r.battle);
  $('details').innerHTML = `<div class="row1"><h3>${esc(m.name)}</h3><span class="dim">${esc(m.tag)} disc</span></div>
    <img class="big" src="${m.thumb}" alt="">
    <div class="kv">${m.fid != null ? `merged disc file <b>${m.fid}</b>` : '<b>not on the merged disc</b> (no scene used it, so the port left it out): view only'}</div>
    <div class="acts">${m.fid != null ? `<button id="aNew" class="accent">New scene on this map...</button>` : ''}</div>
    <h4>Rooms</h4>${rooms.map((r) => `<div class="move" data-bank="${r.bank}" data-row="${r.row}">${esc(r.place || r.x1)} <span class="dim">(${BANKS[r.bank]} ${r.row}, ${esc(r.x1)})</span></div>`).join('') || '<div class="dim">none</div>'}
    <h4>Battles</h4>${battles.map((r) => `<div class="kv">${esc(r.place || r.x1)} <span class="dim">(${BANKS[r.bank]} ${r.row}, ${esc(r.x1)})</span></div>`).join('') || '<div class="dim">none</div>'}
    <p class="dim" style="font-size:11px">Click a room to start a new scene on it (its people, scripts and doors).
    "New scene on this map" starts from an empty Scenario 3 room on this map instead: you place the arrival points and say where its doors lead.</p>`;
  for (const d of $('details').querySelectorAll('[data-row]')) d.onclick = () => newOnRoom(+d.dataset.bank, +d.dataset.row, d.textContent);
  if ($('aNew')) $('aNew').onclick = () => newOnMap(m);
}

function modal(html, onOk, okText = 'OK') {
  $('modalBody').innerHTML = html; $('modal').classList.remove('hidden');
  $('modalOk').textContent = okText;
  $('modalCancel').classList.toggle('hidden', !onOk);
  $('modalOk').onclick = async () => { if (onOk && (await onOk()) === false) return; $('modal').classList.add('hidden'); };
  $('modalCancel').onclick = () => $('modal').classList.add('hidden');
}

function newOnRoom(bank, row, label) {
  modal(`<h3>New scene on ${esc(label)}</h3>
    <div class="row"><label>folder name</label><input id="mName" value="${esc(slug('new_' + label.split('(')[0]))}"></div>
    <p class="dim">A new ${BANKS[bank]} scene starting from this room: its map, people, scripts and doors.</p>`, async () => {
    const name = $('mName').value.trim().toLowerCase();
    try { await api('/api/new', { name, base: row, bank }); } catch (x) { alert(x.message); return false; }
    location.href = '/?scene=' + encodeURIComponent(name);
  }, 'Create and open');
}

function newOnMap(m) {
  modal(`<h3>New scene on the map ${esc(m.name)}</h3>
    <div class="row"><label>folder name</label><input id="mName" value="${esc(slug('new_' + (placeOf(m) || m.name.replace('.MPD', ''))))}"></div>
    <p class="dim">A Scenario 3 scene on this map, starting from S3's empty room X1A_RM02 (no people, scripts or doors of its own):
    in the editor, place its arrival points (one is put in the middle) and set where each of the map's exits leads (Settings).</p>`, async () => {
    const name = $('mName').value.trim().toLowerCase();
    try { await api('/api/newonmap', { name, key: m.key }); } catch (x) { alert(x.message); return false; }
    location.href = '/?scene=' + encodeURIComponent(name);
  }, 'Create and open');
}

for (const id of ['fRooms', 'fBattles', 'fUnused']) $(id).onchange = render;
$('find').addEventListener('input', render);
load().catch((e) => status(e.message, 'err'));
