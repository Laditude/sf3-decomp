// SF3Sync monsters: every monster of the four discs (tools/monsters/monsters.py) and the mixed monster banks
// (scenes/banks/*.json, tools/monsters/mixbank.py) that pick from them.
'use strict';

const $ = (id) => document.getElementById(id);
const M = { cat: {}, tag: 'S3', banks: {}, bank: null, defn: null, report: null };
const TAGS = [['S3', 'Scenario 3'], ['S1', 'Scenario 1'], ['S2', 'Scenario 2'], ['PD', 'Premium Disc']];

async function api(path, body) {
  const r = await fetch(path, body === undefined ? {} : { method: 'POST', headers: { 'Content-Type': 'application/json' }, body: JSON.stringify(body) });
  const j = await r.json();
  if (!r.ok) throw new Error(j.error || r.statusText);
  return j;
}
const esc = (s) => String(s).replace(/[&<>"]/g, (c) => ({ '&': '&amp;', '<': '&lt;', '>': '&gt;', '"': '&quot;' })[c]);
const hex = (n) => '0x' + n.toString(16).toUpperCase().padStart(2, '0');
const num = (v) => { if (typeof v === 'number') return v; v = String(v).trim(); return /^-?0x/i.test(v) ? parseInt(v, 16) : parseInt(v, 10); };
const list = (v) => String(v).split(/[,\s]+/).map((x) => x.trim()).filter(Boolean);
function status(m, cls = '') { const s = $('status'); s.textContent = m; s.className = 'status ' + cls; }

// a monster as the definition names it: "TAG:Name" when the name is the scenario's only one, else "TAG:0xID"
function specOf(tag, m) {
  const same = M.cat[tag].filter((x) => x.name.toLowerCase() === m.name.toLowerCase()).length;
  return same === 1 && m.name && !/^\?/.test(m.name) ? `${tag}:${m.name}` : `${tag}:${hex(m.id)}`;
}
function findSpec(spec) {
  const [tag, key] = [spec.split(':')[0], spec.split(':').slice(1).join(':')];
  const ms = M.cat[tag] || [];
  const m = /^(0x[0-9a-f]+|\d+)$/i.test(key.trim()) ? ms[parseInt(key, /^0x/i.test(key) ? 16 : 10)] : ms.find((x) => x.name.toLowerCase() === key.trim().toLowerCase());
  return m ? { tag, m } : null;
}
const specs = () => (M.defn ? M.defn.monsters || [] : []).map((x) => (typeof x === 'string' ? x : x.monster));
function inBank(tag, m) { return specs().some((s) => { const f = findSpec(s); return f && f.tag === tag && f.m.id === m.id; }); }

async function load() {
  if (new URLSearchParams(location.search).get('embed')) document.body.classList.add('embed');   // in the editor's popup
  M.cat = await api('/api/monsters');
  M.portals = await api('/api/portals');
  M.banks = await api('/api/mixbanks');
  const tabs = $('tagTabs'); tabs.innerHTML = '';
  for (const [t, nm] of TAGS) {
    const b = document.createElement('button'); b.textContent = `${nm} (${(M.cat[t] || []).length})`; b.dataset.tag = t;
    b.onclick = () => { M.tag = t; render(); }; tabs.appendChild(b);
  }
  const want = new URLSearchParams(location.search).get('bank');
  const pick = $('bankPick');
  pick.innerHTML = [4, 5].map((b) => `<option value="${b}">${M.banks[b] ? `Bank ${b}: ${esc(M.banks[b].name)}` : `Bank ${b} (new)`}</option>`).join('');
  pick.value = want && [4, 5].includes(+want) ? want : (M.banks[4] ? '4' : '4');
  pick.onchange = () => openBank(+pick.value);
  await openBank(+pick.value);
  status(`${Object.values(M.cat).reduce((a, x) => a + x.length, 0)} monsters of four discs`);
}

async function openBank(b) {
  M.bank = b;
  M.defn = M.banks[b] ? JSON.parse(JSON.stringify(M.banks[b].defn))
    : { bank: b, name: `Bank ${b}`, scenario: 3, leader: 7, battle_flags: 'own', test: true, monsters: [] };
  bankForm(); await report(); render();
}

function bankForm() {
  const d = M.defn;
  $('bankForm').innerHTML = `<label>name <input id="bName" value="${esc(d.name || '')}"></label>
    <label>runs as scenario <select id="bScen">${[1, 2, 3].map((s) => `<option ${+d.scenario === s ? 'selected' : ''}>${s}</option>`).join('')}</select></label>
    <label>leader (character id) <input id="bLead" type="number" min="0" max="126" value="${d.leader !== undefined ? num(d.leader) || 0 : 7}"></label>
    <label>battle flags <select id="bFlags"><option value="own" ${d.battle_flags !== 'shared' ? 'selected' : ''}>its own (Gaiden: any battle ids)</option>
      <option value="shared" ${d.battle_flags === 'shared' ? 'selected' : ''}>shared with the scenarios (joint battles)</option></select></label>
    <label><input type="checkbox" id="bTest" ${d.test ? 'checked' : ''} style="width:auto"> test builds only</label>
    ${newGameForm(d)}${completeForm(d)}`;
  const upd = () => {
    d.name = $('bName').value; d.scenario = +$('bScen').value; d.leader = +$('bLead').value; d.battle_flags = $('bFlags').value;
    if ($('bTest').checked) d.test = true; else delete d.test;
  };
  for (const id of ['bName', 'bScen', 'bLead', 'bFlags', 'bTest']) $(id).onchange = upd;
  bindNewGame(d); bindComplete(d);
}

// the bank's new game (bank data +0x48, cart/banks.c bank_new_game): where it starts, who joins, whose rows
function newGameForm(d) {
  const ng = d.new_game || {};
  return `<details ${ng.start ? 'open' : ''}><summary>New game</summary>
    <label><input type="checkbox" id="ngOn" ${ng.start ? 'checked' : ''} style="width:auto"> the bank has a new game (a "new_game" portal to it starts it)</label>
    <label>start scene <input id="ngScene" type="number" min="0" max="447" value="${ng.start ? num(ng.start[0]) : 0}" style="width:70px">
      entry <input id="ngEntry" type="number" min="0" max="31" value="${ng.start ? num(ng.start[1]) : 0}" style="width:60px"></label>
    <label>joins (character ids) <input id="ngJoins" value="${esc((ng.joins || []).join(', '))}" placeholder="7, 31, 0"></label>
    <label>starting data from <input id="ngChars" value="${esc((ng.characters || []).join(', '))}" placeholder="S1:0, S2:20 (default: S3's rows)"></label>
    <div class="dim" style="font-size:11px">Each joining character starts with S3's initial info (class, level, equipment, items) unless
    listed as "S1:id", "S2:id" or "PD:id" for that scenario's.</div></details>`;
}
function bindNewGame(d) {
  const upd = () => {
    if (!$('ngOn').checked) { delete d.new_game; return; }
    d.new_game = Object.assign({}, d.new_game || {}, {
      start: [+$('ngScene').value, +$('ngEntry').value], joins: list($('ngJoins').value).map(num),
      characters: list($('ngChars').value) });
    if (!d.new_game.characters.length) delete d.new_game.characters;
  };
  for (const id of ['ngOn', 'ngScene', 'ngEntry', 'ngJoins', 'ngChars']) $(id).onchange = upd;
}

// after the bank's COMPLETE record (cart/banks.c gaiden_next): the next stories and the flags carried
function completeForm(d) {
  const cp = d.complete || {}, ng = M.portals.filter((p) => p.new_game);
  const opt = (sel) => ng.map((p) => `<option value="0x${p.number.toString(16).toUpperCase()}" ${num(sel) === p.number ? 'selected' : ''}>0x${p.number.toString(16).toUpperCase()}: ${esc(p.note || '')}</option>`).join('');
  return `<details ${cp.next && cp.next.length ? 'open' : ''}><summary>After its COMPLETE save</summary>
    <div class="dim" style="font-size:11px">The bank's last scene's [complete save] records it; Continue on that record asks for one of
    these stories (or takes the only one), the Gaiden's force keeping their records.</div>
    <label>Gabriel's question <textarea id="cpQ" rows="2" style="width:95%">${esc(cp.question || '')}</textarea></label>
    <div id="cpNext">${(cp.next || []).map((n, k) => `<div class="nx" data-k="${k}"><select class="cpP">${opt(n.portal)}</select>
      <textarea class="cpT" rows="2" style="width:95%" placeholder="the line Gabriel asks with">${esc(n.text || '')}</textarea>
      <button class="cpDel">Remove</button></div>`).join('')}</div>
    <button id="cpAdd">+ a next story</button>
    <label>flags carried <input id="cpFlags" value="${esc((cp.carry_flags || []).join(', '))}" placeholder="0x400-0x4FF, 0x520"></label></details>`;
}
function bindComplete(d) {
  const read = () => {
    const next = [...document.querySelectorAll('#cpNext .nx')].map((r) => ({ portal: r.querySelector('.cpP').value, text: r.querySelector('.cpT').value }));
    const flags = list($('cpFlags').value);
    if (!next.length && !$('cpQ').value && !flags.length) { delete d.complete; return; }
    d.complete = Object.assign({}, d.complete || {}, { question: $('cpQ').value, next, carry_flags: flags });
  };
  for (const el of document.querySelectorAll('#cpQ, #cpFlags, .cpP, .cpT')) el.onchange = read;
  for (const b of document.querySelectorAll('.cpDel')) b.onclick = () => { b.parentElement.remove(); read(); };
  $('cpAdd').onclick = () => {
    read(); d.complete = d.complete || { next: [] };
    const first = M.portals.find((p) => p.new_game);
    d.complete.next = (d.complete.next || []).concat([{ portal: first ? '0x' + first.number.toString(16).toUpperCase() : '', text: '' }]);
    bankForm();
  };
}

async function report() {
  $('bankList').innerHTML = '';
  if (!M.banks[M.bank]) { M.report = null; listBank(); return; }
  try { M.report = await api(`/api/mixbank/${M.bank}/report`); } catch (e) { M.report = { error: e.message, monsters: [] }; }
  listBank();
}

function listBank() {
  const rep = M.report && !M.report.error ? M.report.monsters : null;
  const rows = specs().map((s) => {
    const f = findSpec(s), r = rep && rep.find((x) => x.spec === s);
    const img = f ? `<img src="/monster/${f.tag}/${f.m.id}_map.png" onerror="this.style.visibility='hidden'">` : '';
    return `<div class="bm ${r && r.moved ? 'moved' : ''}">${img}<span class="id">${r ? hex(r.id) : '--'}</span>
      <span>${esc(f ? f.m.name : s)} <span class="dim">${esc(s)}</span>${r && r.moved ? ' <span class="dim">(moved)</span>' : ''}${r && r.s3_look ? ' <span class="dim">(S3 look)</span>' : ''}</span>
      <span class="x" data-spec="${esc(s)}" title="Take it out of the bank">x</span></div>`;
  });
  $('bankList').innerHTML = (M.report && M.report.error ? `<div class="err">${esc(M.report.error)}</div>` : '') + (rows.join('') || '<div class="dim">none yet: click monsters to add them</div>');
  $('bankCount').textContent = `(${specs().length})`;
  for (const x of document.querySelectorAll('#bankList .x')) x.onclick = () => {
    M.defn.monsters = (M.defn.monsters || []).filter((e) => (typeof e === 'string' ? e : e.monster) !== x.dataset.spec);
    listBank(); render(); status('changed: save the bank to see the ids', '');
  };
}

function shown(m) {
  if ($('fSprite').checked && !m.map) return false;
  const q = $('find').value.trim().toLowerCase();
  if (!q) return true;
  return m.name.toLowerCase().includes(q) || hex(m.id).toLowerCase() === q || String(m.id) === q;
}

function render() {
  for (const b of $('tagTabs').children) b.classList.toggle('on', b.dataset.tag === M.tag);
  const g = $('grid'); g.innerHTML = '';
  const io = new IntersectionObserver((ents) => {
    for (const e of ents) if (e.isIntersecting) {
      for (const im of e.target.querySelectorAll('img[data-src]')) { im.src = im.dataset.src; im.removeAttribute('data-src'); }
      io.unobserve(e.target);
    }
  }, { root: g, rootMargin: '300px' });
  for (const m of (M.cat[M.tag] || []).filter(shown)) {
    const c = document.createElement('div'); c.className = 'mcard' + (inBank(M.tag, m) ? ' inbank' : '');
    c.innerHTML = `<div class="img">${m.portrait ? `<img data-src="/monster/${M.tag}/${m.id}_portrait.png" class="portrait ${m.portrait}" title="${m.portrait === 'own'
        ? 'status portrait' : 'no status portrait in its scenario: the game makes this one from its battle figure'}" onerror="this.remove()">` : ''}
        ${m.map ? `<img data-src="/monster/${M.tag}/${m.id}_map.png" title="map sprite" onerror="this.remove()">` : '<span>no map sprite</span>'}
        ${m.hud ? `<img data-src="/monster/${M.tag}/${m.id}_hud.png" title="HUD figure" onerror="this.remove()">` : ''}</div>
      <div class="t">${esc(m.name || '?')} <span class="dim">${hex(m.id)}</span>${m.s3_special ? '<span class="badge off" title="' + esc(m.s3_special) + '">S3 id</span>' : ''}${m.carried ? '<span class="badge room" title="its combat model is a file only its scenario has">own model</span>' : ''}</div>
      <div class="p">L${m.level} HP ${m.hp} MP ${m.mp} AT ${m.attack} DF ${m.defense} AG ${m.agility} MV ${m.move}</div>`;
    c.onclick = () => toggle(m);
    g.appendChild(c);
    io.observe(c);
  }
}

function toggle(m) {
  const spec = specOf(M.tag, m);
  if (inBank(M.tag, m)) {
    M.defn.monsters = (M.defn.monsters || []).filter((e) => { const f = findSpec(typeof e === 'string' ? e : e.monster); return !(f && f.tag === M.tag && f.m.id === m.id); });
  } else {
    (M.defn.monsters = M.defn.monsters || []).push(spec);
  }
  listBank(); render();
  $('monInfo').innerHTML = `<h4>${esc(m.name)} <span class="dim">${M.tag} ${hex(m.id)}</span></h4>
    <div class="dim" style="font-size:11px">sprite index ${hex(m.sprite)}, combat model ${hex(m.model)}${m.carried ? ' (its scenario\'s own file)' : ''}, battle music ${hex(m.music)}${m.s3_special ? `; S3's code keys ${esc(m.s3_special)} on this id` : ''}</div>`;
  status('changed: save the bank to see the ids', '');
}

$('bankSave').onclick = async () => {
  try {
    M.report = await api('/api/mixbank', { bank: M.bank, defn: M.defn });
    M.banks = await api('/api/mixbanks');
    listBank(); status(`bank ${M.bank} saved (${specs().length} monsters, ids up to ${hex(M.report.count - 1)})`, 'ok');
  } catch (e) { status(e.message, 'err'); }
};
$('fSprite').onchange = render;
$('find').addEventListener('input', render);
load().catch((e) => status(e.message, 'err'));
