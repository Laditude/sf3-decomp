// The weapon models page: a character's weapon grid, a rig per new weapon, previews, the pack and a Beetle test.
const $ = (s) => document.querySelector(s);
const STAGES = ['U', 'P1', 'P2'];
let CHARS = [], GRID = null;
const picks = {};             // weapon type -> {use: true, rig: key | null (own)}

async function api(path, body) {
  const r = await fetch(path, body ? {method: 'POST', headers: {'Content-Type': 'application/json'}, body: JSON.stringify(body)} : {});
  const j = await r.json();
  if (!r.ok) throw new Error(j.error || r.status);
  return j;
}
const esc = (s) => String(s).replace(/[&<>"]/g, (c) => ({'&': '&amp;', '<': '&lt;', '>': '&gt;', '"': '&quot;'}[c]));
const specials = (list) => list && list.length ? list.map((s) => esc(s.name)).join(', ') : '<span class="specials">none</span>';

async function loadChars() {
  CHARS = await api('/api/weapons/characters');
  CHARS.sort((a, b) => a.name.localeCompare(b.name));
  $('#who').innerHTML = CHARS.map((c, i) => `<option value="${i}">${esc(c.name)}</option>`).join('');
  const m = /name=([^&]+)/.exec(location.hash);
  if (m) { const i = CHARS.findIndex((c) => c.name === decodeURIComponent(m[1])); if (i >= 0) $('#who').value = i; }
  pickChar();
}

function pickChar() {
  const c = CHARS[$('#who').value];
  $('#tier').innerHTML = c.tiers.map((t) => `<option value="${t.tier}">${STAGES[t.tier]} (${esc(t.class_name)}, ${t.family}${t.complete ? '' : ', not fully measured'})</option>`).join('');
  loadGrid();
}

async function loadGrid() {
  const c = CHARS[$('#who').value], tier = +$('#tier').value;
  location.hash = `name=${encodeURIComponent(c.name)}`;
  $('#rows').innerHTML = '<tr><td colspan="6">loading...</td></tr>';
  GRID = await api(`/api/weapons/grid?name=${encodeURIComponent(c.name)}&tier=${tier}`);
  for (const k in picks) delete picks[k];
  $('#fam').textContent = `${GRID.family}; height ${GRID.measures.height ?? '?'}${GRID.complete ? '' : ' (not every joint measured: fitting may need a hand)'}`;
  $('#rows').innerHTML = GRID.rows.map(row).join('');
  for (const r of GRID.rows) if (r.own) picks[r.type] = {use: true, rig: null};
  for (const el of document.querySelectorAll('select.rig')) el.addEventListener('change', () => rigChanged(+el.dataset.type));
  for (const el of document.querySelectorAll('input.use')) el.addEventListener('change', () => useChanged(+el.dataset.type, el.checked));
  for (const el of document.querySelectorAll('button.preview')) el.addEventListener('click', () => preview(+el.dataset.type));
  for (const el of document.querySelectorAll('button.rigsheet')) el.addEventListener('click', () => rigSheet(+el.dataset.type));
  for (const r of GRID.rows) if (!r.own && r.candidates.length) rigChanged(r.type);
  count();
}

function row(r) {
  if (r.own) {
    return `<tr class="own" id="row${r.type}"><td>${esc(r.name)}</td><td><input type="checkbox" class="use" data-type="${r.type}" checked> own</td>
      <td>its own model (slot ${r.own.slot})</td><td>${specials(r.own.specials)}</td><td class="specials">${esc(r.own.animations.join(', '))}</td><td></td></tr>`;
  }
  if (!r.candidates.length) {
    return `<tr id="row${r.type}"><td>${esc(r.name)}</td><td></td><td class="specials" colspan="4">no rig of this family holds it</td></tr>`;
  }
  const opts = r.candidates.map((c) => `<option value="${esc(c.rig)}">${esc(c.name)} (${esc(c.class_name || 'monster')}${c.tier != null ? ', ' + STAGES[c.tier] : ''})
    fit ${c.score}${c.verified ? ' ✓' : ''}${c.complete ? '' : ' (partly measured)'}</option>`).join('');
  return `<tr id="row${r.type}"><td>${esc(r.name)}</td>
    <td><input type="checkbox" class="use" data-type="${r.type}"> new</td>
    <td><select class="rig" data-type="${r.type}">${opts}</select> <button class="rigsheet" data-type="${r.type}" title="the rig's review picture">rig</button>
      <div class="out" id="out${r.type}"></div></td>
    <td id="sp${r.type}"></td><td class="specials" id="an${r.type}"></td>
    <td><button class="preview" data-type="${r.type}">Preview</button></td></tr>`;
}

function cand(type) {
  const r = GRID.rows.find((x) => x.type === type);
  const key = document.querySelector(`select.rig[data-type="${type}"]`).value;
  return r.candidates.find((c) => c.rig === key);
}

function rigChanged(type) {
  const c = cand(type);
  $(`#sp${type}`).innerHTML = specials(c.specials) + (c.verified ? '' : ' <span class="tag warn">rig not checked</span>');
  $(`#an${type}`).textContent = c.animations.join(', ');
  $(`#out${type}`).innerHTML = '';
  if (picks[type]) picks[type].rig = c.rig;
}

function useChanged(type, on) {
  const r = GRID.rows.find((x) => x.type === type);
  if (on) picks[type] = {use: true, rig: r.own ? null : cand(type).rig}; else delete picks[type];
  count();
}

function count() {
  const n = Object.keys(picks).length;
  $('#count').innerHTML = `<b>${n}</b> of 4 weapon slots` + (n > 4 ? ' <span class="bad">(more than the character can hold)</span>' : '');
  $('#build').disabled = n === 0 || n > 4;
}

async function preview(type) {
  const c = cand(type), out = $(`#out${type}`);
  out.innerHTML = '<span class="report">building...</span>';
  try {
    const j = await api(`/api/weapons/preview?name=${encodeURIComponent(GRID.character)}&tier=${GRID.tier}&rig=${encodeURIComponent(c.rig)}`);
    const r = j.report;
    const lim = (v, max, fmt) => `<span class="${v > max ? 'bad' : 'good'}">${fmt(v)}</span>`;
    out.innerHTML = `<img src="${j.png}" alt="the new model, the rig and the character">
      <div class="report">polygons ${lim(r.polygons, 512, (v) => v)} / 512 · textures ${lim(r.textures, 0x1C000, (v) => '0x' + v.toString(16))} / 0x1c000 ·
      mesh ${lim(r.mesh, 0x8000, (v) => '0x' + v.toString(16))} / 0x8000
      ${(r.notes || []).concat(r.plan_notes || []).map((n) => '<br>' + esc(n)).join('')}
      ${(r.problems || []).map((n) => '<br><span class="bad">' + esc(n) + '</span>').join('')}</div>`;
  } catch (e) { out.innerHTML = `<span class="bad">${esc(e.message)}</span>`; }
}

async function rigSheet(type) {
  const c = cand(type), pane = $('#rigpane');
  pane.style.display = 'block'; pane.innerHTML = 'loading...';
  const j = await api(`/api/weapons/rig?rig=${encodeURIComponent(c.rig)}`);
  pane.innerHTML = `<b>${esc(c.rig)}</b>: ${esc(j.rig.family)}, ${j.rig.polygons} polygons ·
    <label><input type="checkbox" id="ver" ${j.verified ? 'checked' : ''}> checked: the roles and joints look right</label>
    <button id="close">Close</button><br><img src="${j.png}" alt="the rig, parts coloured by role, joints marked">
    <p class="specials">Notes: ${esc((j.rig.notes || []).join('; ') || 'none')}</p>`;
  $('#close').onclick = () => { pane.style.display = 'none'; };
  $('#ver').onchange = async (e) => { await api('/api/weapons/verify', {rig: c.rig, ok: e.target.checked}); c.verified = e.target.checked; rigChanged(type); };
}

async function build() {
  const order = GRID.rows.filter((r) => picks[r.type]);
  const body = {name: GRID.character, tier: GRID.tier,
    picks: order.map((r) => r.own ? {type: r.type, own: r.own.slot} : {type: r.type, rig: picks[r.type].rig})};
  $('#built').textContent = 'building...';
  try {
    const j = await api('/api/weapons/build', body);
    $('#built').innerHTML = `written to ${esc(j.pack)} · ` + j.reports.map((r, i) =>
      `${esc(r.type)}${r.own ? '' : ` (${r.polygons} polygons)`} <button class="test" data-model="${i + 1}">Test in Beetle</button> <span id="t${i + 1}"></span>`).join(' · ');
    for (const b of document.querySelectorAll('button.test')) b.onclick = () => test(+b.dataset.model);
  } catch (e) { $('#built').innerHTML = `<span class="bad">${esc(e.message)}</span>`; }
}

async function test(model) {
  const el = $(`#t${model}`);
  const {job} = await api('/api/weapons/test', {name: GRID.character, model});
  el.textContent = 'filming (a few minutes)...';
  const poll = async () => {
    const s = await api(`/api/weapons/test?job=${encodeURIComponent(job)}`);
    if (s.state === 'running') { el.textContent = (s.log || []).slice(-1)[0] || 'running...'; return setTimeout(poll, 3000); }
    el.innerHTML = s.gif ? `<a href="${s.gif}" target="_blank">the attack (GIF)</a>` : `<span class="bad">${esc(s.state)}</span>`;
  };
  poll();
}

$('#who').addEventListener('change', pickChar);
$('#tier').addEventListener('change', loadGrid);
$('#build').addEventListener('click', build);
loadChars();
