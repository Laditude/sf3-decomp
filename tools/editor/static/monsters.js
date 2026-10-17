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
  M.cat = await api('/api/monsters');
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
    <label>leader (character id) <input id="bLead" type="number" min="0" max="126" value="${d.leader !== undefined ? parseInt(d.leader, 0) || 0 : 7}"></label>
    <label>battle flags <select id="bFlags"><option value="own" ${d.battle_flags !== 'shared' ? 'selected' : ''}>its own (Gaiden: any battle ids)</option>
      <option value="shared" ${d.battle_flags === 'shared' ? 'selected' : ''}>shared with the scenarios (joint battles)</option></select></label>
    <label><input type="checkbox" id="bTest" ${d.test ? 'checked' : ''} style="width:auto"> test builds only</label>`;
  const upd = () => {
    d.name = $('bName').value; d.scenario = +$('bScen').value; d.leader = +$('bLead').value; d.battle_flags = $('bFlags').value;
    if ($('bTest').checked) d.test = true; else delete d.test;
  };
  for (const id of ['bName', 'bScen', 'bLead', 'bFlags', 'bTest']) $(id).onchange = upd;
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
    c.innerHTML = `<div class="img">${m.map ? `<img data-src="/monster/${M.tag}/${m.id}_map.png" title="map sprite" onerror="this.remove()">` : '<span>no map sprite</span>'}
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
