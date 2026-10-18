// SF3Sync monsters: every monster of the four discs (tools/monsters/monsters.py) and the mixed monster banks
// (scenes/banks/*.json, tools/monsters/mixbank.py) that pick from them.
'use strict';

const $ = (id) => document.getElementById(id);
const M = { cat: {}, all: [], tags: new Set(['S3', 'S1', 'S2', 'PD']), traits: new Set(), sort: 'name', dir: 1,
            banks: {}, bank: null, defn: null, report: null };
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
  const same = M.cat[tag].filter((x) => x && x.name.toLowerCase() === m.name.toLowerCase()).length;
  return same === 1 && m.name && !/^\?/.test(m.name) ? `${tag}:${m.name}` : `${tag}:${hex(m.id)}`;
}
function findSpec(spec) {
  const [tag, key] = [spec.split(':')[0], spec.split(':').slice(1).join(':')];
  const ms = M.cat[tag] || [];
  const m = /^(0x[0-9a-f]+|\d+)$/i.test(key.trim()) ? ms[parseInt(key, /^0x/i.test(key) ? 16 : 10)] : ms.find((x) => x && x.name.toLowerCase() === key.trim().toLowerCase());
  return m ? { tag, m } : null;
}
const specs = () => (M.defn ? M.defn.monsters || [] : []).map((x) => (typeof x === 'string' ? x : x.monster));
function inBank1(tag, m) { return specs().some((s) => { const f = findSpec(s); return f && f.tag === tag && f.m.id === m.id; }); }
// a card stands for its monster and any folded copies (other scenarios' identical ones): in the bank if one of them is
function inBank(tag, m) { return inBank1(tag, m) || (m.copies || []).some((c) => inBank1(c.tag, c)); }

async function load() {
  if (new URLSearchParams(location.search).get('embed')) document.body.classList.add('embed');   // in the editor's popup
  M.all = await api('/api/monsters');                 // every scenario's monsters in one list, each with its tag
  M.cat = {};
  for (const m of M.all) (M.cat[m.tag] = M.cat[m.tag] || [])[m.id] = m;
  M.portals = await api('/api/portals');
  M.banks = await api('/api/mixbanks');
  const chips = $('tagChips'); chips.innerHTML = '';
  for (const [t, nm] of TAGS) {
    const b = document.createElement('span'); b.className = 'chip on'; b.textContent = `${t} (${(M.cat[t] || []).filter(Boolean).length})`; b.title = nm;
    b.onclick = () => { if (M.tags.has(t)) M.tags.delete(t); else M.tags.add(t); b.classList.toggle('on', M.tags.has(t)); render(); };
    chips.appendChild(b);
  }
  traitBar();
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

// trait filters: every chip on must hold (weak to X, bonus X, casts magic, ...)
const WEAPONS = ['Sword', 'Lance', 'Axe', 'Bow', 'Magic', 'Holy', 'Demon', 'Vandal'];
const ELEMENTS = ['Earth', 'Fire', 'Ice', 'Spark', 'Wind', 'Light', 'Dark'];
const TRAITS = [
  ['', [['magic', 'casts magic', (m) => m.spells.length > 0], ['flying', 'flies', (m) => m.movement === 'Flying' || m.movement === 'Floating'],
        ['item', 'holds items', (m) => m.items.length > 0], ['portrait', 'own portrait', (m) => m.portrait === 'own'],
        ['boss', 'S3 treats specially', (m) => !!m.s3_special]]],
  ['weak to', WEAPONS.map((w) => ['w' + w, w, (m) => m.weak.includes(w), `effective against it: ${w} weapons`])],
  ['bonus', WEAPONS.map((w) => ['b' + w, w, (m) => m.bonus.includes(w), `its weapon is ${w}-type (effective against ${w === 'Sword' ? 'axe users' : w === 'Lance' ? 'sword users' : w === 'Axe' ? 'lance users' : w === 'Bow' ? 'flyers' : 'the creatures X013 lists for it'})`])],
  ['element weak', ELEMENTS.map((e, k) => ['e-' + e, e, (m) => m.res[k] < 0, `resistance to ${e} below 0`])],
  ['resists', ELEMENTS.map((e, k) => ['r-' + e, e, (m) => m.res[k] > 0, `resistance to ${e} above 0`])],
];
function traitBar() {
  $('traits').innerHTML = TRAITS.map(([lab, list], gi) => `<span class="grp">${lab ? `<span class="lab">${lab}</span>` : ''}${list.map(([k, nm, , tip]) =>
    `<span class="chip ${M.traits.has(k) ? 'on' : ''}" data-k="${k}" title="${esc(tip || nm)}">${esc(nm)}</span>`).join('')}</span>`).join('')
    + '<span class="grp"><span class="chip" id="tClear" title="All trait filters off">clear</span></span>';
  for (const c of $('traits').querySelectorAll('.chip[data-k]')) c.onclick = () => {
    if (M.traits.has(c.dataset.k)) M.traits.delete(c.dataset.k); else M.traits.add(c.dataset.k);
    c.classList.toggle('on'); render();
  };
  $('tClear').onclick = () => { M.traits.clear(); traitBar(); render(); };
}
const TRAIT_FN = Object.fromEntries(TRAITS.flatMap(([, list]) => list.map(([k, , fn]) => [k, fn])));

function shown(m) {
  if (!M.tags.has(m.tag)) return false;
  if ($('fSprite').checked && !m.map) return false;
  if ($('fNamed').checked && (!m.name || /^\?/.test(m.name))) return false;
  for (const k of M.traits) if (!TRAIT_FN[k](m)) return false;
  const q = $('find').value.trim().toLowerCase();
  if (!q) return true;
  return m.name.toLowerCase().includes(q) || hex(m.id).toLowerCase() === q || String(m.id) === q
    || m.spells.some((s) => s[2].toLowerCase().includes(q)) || m.items.some((i) => i[1].toLowerCase().includes(q));
}
// the list as shown: filtered, identical copies folded into the first (S3, PD, S2, S1 order), sorted
function visible() {
  let ms = M.all.filter(shown);
  if ($('fDup').checked) {
    const first = {}, order = { S3: 0, PD: 1, S2: 2, S1: 3 };
    ms.sort((a, b) => order[a.tag] - order[b.tag] || a.id - b.id);
    const out = [];
    for (const m of ms) {
      const k = [m.name, m.key, m.id, m.sprite, m.model].join('|');
      const f = first[k];
      if (f && f.tag !== m.tag && !f.copies.some((c) => c.tag === m.tag)) { f.copies.push(m); continue; }
      if (f) { out.push(Object.assign({}, m, { copies: [] })); continue; }
      first[k] = Object.assign({}, m, { copies: [] }); out.push(first[k]);
    }
    ms = out;
  }
  const s = M.sort, d = M.dir, order = { S3: 0, S1: 1, S2: 2, PD: 3 };
  ms.sort((a, b) => (s === 'name' ? a.name.localeCompare(b.name) || order[a.tag] - order[b.tag]
    : s === 'tag' ? order[a.tag] - order[b.tag] || a.id - b.id
    : (a[s] - b[s]) || a.name.localeCompare(b.name)) * d);
  return ms;
}

function render() {
  const g = $('grid'); g.innerHTML = '';
  const io = new IntersectionObserver((ents) => {
    for (const e of ents) if (e.isIntersecting) {
      for (const im of e.target.querySelectorAll('img[data-src]')) { im.src = im.dataset.src; im.removeAttribute('data-src'); }
      io.unobserve(e.target);
    }
  }, { root: g, rootMargin: '300px' });
  const ms = visible();
  for (const m of ms) {
    const T = m.tag;
    const c = document.createElement('div'); c.className = 'mcard' + (inBank(T, m) ? ' inbank' : '');
    const sprite = m.map ? `<img data-src="/monster/${T}/${m.id}_map.png" title="map sprite" onerror="this.remove()">`
      : m.hud ? `<img data-src="/monster/${T}/${m.id}_hud.png" title="battle figure (it has no map sprite)" onerror="this.remove()">` : '<span>no sprite</span>';
    const ct = (m.copies || []).map((x) => x.tag);
    const tags = [`<span class="tg scen" title="${ct.length ? 'the same monster (name, stats, id, sprite and model) in ' + ct.join(', ') : ''}">${T}${ct.length ? '+' + ct.join('+') : ''}</span>`]
      .concat(m.spells.map((s) => `<span class="tg spell" title="spell ${hex(s[0])} level ${s[1]}">${esc(s[2])} ${s[1]}</span>`))
      .concat(m.weak.map((w) => `<span class="tg weak" title="${w} weapons are effective against it">&#8595;${w}</span>`))
      .concat(m.bonus.map((w) => `<span class="tg bonus" title="its weapon is ${w}-type">&#8593;${w}</span>`))
      .concat(m.movement !== 'Normal' ? [`<span class="tg" title="movement type">${esc(m.movement)}</span>`] : []);
    c.innerHTML = `<div class="img">${m.portrait ? `<img data-src="/monster/${T}/${m.id}_portrait.png" class="portrait ${m.portrait}" title="${m.portrait === 'own'
        ? 'status portrait' : 'no status portrait in its scenario: the game makes this one from its battle figure'}" onerror="this.remove()">` : ''}${sprite}</div>
      <div class="t">${esc(m.name || '?')} <span class="dim">${hex(m.id)}</span>${m.s3_special ? '<span class="badge off" title="' + esc(m.s3_special) + '">S3 id</span>' : ''}${m.carried ? '<span class="badge room" title="its combat model is a file only its scenario has">own model</span>' : ''}</div>
      <div class="p">L${m.level} HP ${m.hp} MP ${m.mp} AT ${m.attack} DF ${m.defense} AG ${m.agility} MV ${m.move} LK ${m.luck}</div>
      <div class="tags">${tags.join('')}</div>`;
    c.onclick = () => toggle(m);
    g.appendChild(c);
    io.observe(c);
  }
  status(`${ms.length} shown of ${M.all.length} monsters (four discs)`);
}

function toggle(m) {
  const T = m.tag, spec = specOf(T, m);
  if (inBank(T, m)) {                                 // out of the bank: the card's monster and its folded copies
    const all = [m].concat(m.copies || []);
    M.defn.monsters = (M.defn.monsters || []).filter((e) => { const f = findSpec(typeof e === 'string' ? e : e.monster); return !(f && all.some((x) => f.tag === x.tag && f.m.id === x.id)); });
  } else {
    (M.defn.monsters = M.defn.monsters || []).push(spec);
  }
  listBank(); render();
  $('monInfo').innerHTML = `<h4>${esc(m.name)} <span class="dim">${T} ${hex(m.id)}</span></h4>
    <div class="dim" style="font-size:11px">L${m.level}, HP ${m.hp}, MP ${m.mp}, attack ${m.attack}, defense ${m.defense}, agility ${m.agility}, move ${m.move},
    luck ${m.luck}; movement ${esc(m.movement)}<br>resistances: ${ELEMENTS.map((e, k) => `${e} ${m.res[k]}`).join(', ')}<br>
    spells: ${m.spells.map((s) => `${esc(s[2])} L${s[1]}`).join(', ') || 'none'}; holds: ${m.items.map((i) => esc(i[1])).join(', ') || 'nothing'}<br>
    weak to: ${m.weak.join(', ') || '-'}; its weapon: ${m.bonus.join(', ') || '-'}<br>
    sprite index ${hex(m.sprite)}, combat model ${hex(m.model)}${m.carried ? ' (its scenario\'s own file)' : ''}, battle music ${hex(m.music)}${m.s3_special ? `; S3's code keys ${esc(m.s3_special)} on this id` : ''}</div>`;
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
$('fDup').onchange = render;
$('fNamed').onchange = render;
$('find').addEventListener('input', render);
$('sortBy').onchange = () => { M.sort = $('sortBy').value; M.dir = ['name', 'tag'].includes(M.sort) ? 1 : -1; $('sortDir').innerHTML = M.dir > 0 ? '&#9650;' : '&#9660;'; render(); };
$('sortDir').onclick = () => { M.dir = -M.dir; $('sortDir').innerHTML = M.dir > 0 ? '&#9650;' : '&#9660;'; render(); };
load().catch((e) => status(e.message, 'err'));
