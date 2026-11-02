// SF3Sync audio editor (tools/editor/audio_api.py, docs/AUDIO_EDITOR.md): the sound files of SF3 Scenario 3 and
// Shining the Holy Ark; a song's notes on a piano roll with its loop, its instruments swapped for any voice of
// either disc, a voice's sample loops; heard in the browser (an approximation) or rendered by the game's own
// driver; saved as a recipe (music/<name>.json) that the build turns into a new music id.
'use strict';

const $ = (id) => document.getElementById(id);
const esc = (s) => String(s).replace(/[&<>"]/g, (c) => ({ '&': '&amp;', '<': '&lt;', '>': '&gt;', '"': '&quot;' })[c]);
const NOTE = ['C', 'C#', 'D', 'D#', 'E', 'F', 'F#', 'G', 'G#', 'A', 'A#', 'B'];
const noteName = (k) => NOTE[k % 12] + (Math.floor(k / 12) - 1);
const COLORS = ['#6cc9f0', '#f0a35e', '#6fd08c', '#d58cf0', '#e8c46a', '#ff6b6b', '#8fa8ff', '#f08cb8', '#a8f0c0', '#c4a46a',
                '#7fe0e0', '#ffb3b3', '#b3c4ff', '#e0e07f', '#ffd27a', '#9fb0d0'];
const LOOP_MODES = ['off', 'forward', 'reverse', 'back and forth'];

const A = { files: null, disc: 'S3', song: null, recipe: null, recipeName: null, tons: {}, buffers: {}, ctx: null,
            play: null, voice: null, layer: 0, snap: 'beat', mute: new Set(), drag: null, pickFor: null };

async function api(path, body) {
  const r = await fetch(path, body === undefined ? {} : { method: 'POST', headers: { 'Content-Type': 'application/json' }, body: JSON.stringify(body) });
  const ct = r.headers.get('Content-Type') || '';
  if (!ct.includes('json')) { if (!r.ok) throw new Error(r.statusText); return r; }
  const j = await r.json();
  if (!r.ok) throw new Error(j.error || r.statusText);
  return j;
}
function status(m, cls = '') { const s = $('status'); s.textContent = m; s.className = 'status ' + cls; }
const q = (o) => Object.entries(o).map(([k, v]) => `${k}=${encodeURIComponent(v)}`).join('&');
const refKey = (r) => `${r.disc}|${r.file}|${r.voice}`;

// ---- files -----------------------------------------------------------------------------------------------------
async function load() {
  A.files = await api('/api/audio/files');
  const tabs = $('discTabs'); tabs.innerHTML = '';
  for (const [tag, d] of Object.entries(A.files.discs)) {
    const t = document.createElement('span'); t.className = 'tab' + (tag === A.disc ? ' on' : ''); t.textContent = d.name;
    t.onclick = () => { A.disc = tag; for (const x of tabs.children) x.classList.toggle('on', x === t); fileList(); };
    tabs.appendChild(t);
  }
  if (A.files.missing.length) status(`not found: ${A.files.missing.join(', ')} (put the disc image next to the others)`, 'err');
  fileList(); recipeList();
  $('filter').oninput = fileList;
}

function fileList() {
  const box = $('fileList'); box.innerHTML = '';
  const f = $('filter').value.toLowerCase();
  const disc = A.files.discs[A.disc];
  if (!disc) return;
  for (const fl of disc.files) {
    if (f && !(fl.name + ' ' + fl.note).toLowerCase().includes(f)) continue;
    const div = document.createElement('div'); div.className = 'file';
    div.innerHTML = `<span class="k ${fl.kind}">${fl.kind.toUpperCase()}</span>${esc(fl.name)} <span class="dim">${fl.kind === 'seq' ? fl.songs + ' songs' : fl.voices + ' voices'}</span>`
      + (fl.note ? `<div class="note">${esc(fl.note)}</div>` : '');
    const sub = document.createElement('div'); sub.className = fl.kind === 'seq' ? 'songs hidden' : 'voices hidden';
    div.onclick = async (e) => {
      if (e.target.closest('.songs, .voices')) return;
      sub.classList.toggle('hidden');
      if (sub.dataset.loaded) return;
      sub.dataset.loaded = 1; sub.textContent = '...';
      if (fl.kind === 'seq') {
        const songs = await api(`/api/audio/songs?${q({ disc: A.disc, file: fl.name })}`);
        sub.innerHTML = '';
        for (const s of songs) {
          const r = document.createElement('div');
          r.textContent = `#${s.song}  ${s.seconds}s${s.loop ? `  loop ${s.loop[0]}-${s.loop[1]}s` : ''}  ${s.instruments} inst`;
          r.onclick = () => openSong({ disc: A.disc, file: fl.name, song: s.song });
          sub.appendChild(r);
        }
      } else {
        const t = await ton(A.disc, fl.name);
        sub.innerHTML = '';
        t.voices.forEach((v, i) => {
          const r = document.createElement('div');
          r.textContent = `voice ${i}  ${v.layers.length} layer${v.layers.length > 1 ? 's' : ''}  ${noteName(v.layers[0].lo)}-${noteName(v.layers[v.layers.length - 1].hi)}`;
          r.onclick = () => showVoice({ disc: A.disc, file: fl.name, voice: i });
          sub.appendChild(r);
        });
      }
    };
    div.appendChild(sub);
    box.appendChild(div);
  }
}

function recipeList() {
  const box = $('recipeList'); const rs = A.files.recipes || {};
  const names = Object.keys(rs);
  $('recipeCount').textContent = names.length ? `(${names.length})` : '';
  if (!names.length) { box.textContent = 'None yet.'; return; }
  box.innerHTML = '';
  for (const n of names) {
    const r = rs[n];
    const d = document.createElement('div'); d.className = 'rc';
    d.innerHTML = `<span class="id">${esc(r.id || '')}</span><a>${esc(n)}</a><span class="dim">${esc(r.source.file)}#${r.source.song}</span><span class="x" title="Delete">x</span>`;
    d.querySelector('a').onclick = () => openSong(r.source, n, r);
    d.querySelector('.x').onclick = async () => {
      if (!confirm(`Delete the song "${n}"? (its recipe file in music/)`)) return;
      await api('/api/audio/delete', { name: n }); A.files = await api('/api/audio/files'); recipeList();
    };
    box.appendChild(d);
  }
}

async function ton(disc, file) {
  const k = `${disc}|${file}`;
  if (!A.tons[k]) A.tons[k] = await api(`/api/audio/ton?${q({ disc, file })}`);
  return A.tons[k];
}

// ---- a song ----------------------------------------------------------------------------------------------------
async function openSong(src, name = null, recipe = null) {
  stop();
  status('loading ' + src.file + '#' + src.song);
  const info = await api(`/api/audio/song?${q(src)}`);
  A.song = { src: { disc: src.disc, file: src.file, song: +src.song }, info };
  A.recipeName = name;
  A.recipe = recipe ? JSON.parse(JSON.stringify(recipe)) : { source: A.song.src, instruments: [], loop: 'keep', sample_loops: [], volume: 100 };
  A.recipe.source = A.song.src;
  A.mute.clear();
  $('saveAs').textContent = name ? `Save "${name}"` : 'Save as new song…';
  loopUi(); head(); instruments(); drawRoll(); check();
  for (const d of document.querySelectorAll('#fileList .songs div')) d.classList.remove('on');
  status(`${src.file} #${src.song}: ${info.notes.length} notes, ${info.instruments.length} instruments`, 'ok');
}

function head() {
  const s = A.song.info;
  const tempo = s.tempo.map((t) => Math.round(60e6 / t[1]));
  const bpm = Math.min(...tempo) === Math.max(...tempo) ? `${tempo[0]} bpm` : `${Math.min(...tempo)}-${Math.max(...tempo)} bpm`;
  $('songHead').innerHTML = `<b>${esc(A.recipeName || (A.song.src.file + ' #' + A.song.src.song))}</b>`
    + `${A.recipeName ? ` <span class="dim">from ${esc(A.song.src.disc)} ${esc(A.song.src.file)} #${A.song.src.song}</span>` : ` <span class="dim">${esc(A.files.discs[A.song.src.disc].name)}</span>`}`
    + ` &middot; ${s.seconds.toFixed(1)} s &middot; ${bpm} &middot; resolution ${s.resolution} &middot; ${s.notes.length} notes`
    + ` <span id="sizes" class="dim"></span>`;
}

// the voice an instrument (bank, program) plays: the recipe's swap, else the song's own tone bank
function voiceOf(bank, program) {
  const sw = (A.recipe.instruments || []).find((x) => +x.bank === bank && +x.program === program);
  if (sw) return { ...sw.voice, swapped: true };
  const tb = A.song.info.tone_banks[String(bank)];
  return tb ? { disc: tb.disc, file: tb.file, voice: program } : null;
}

async function instruments() {
  const s = A.song.info;
  const rows = [];
  for (const [i, ins] of s.instruments.entries()) {
    const v = voiceOf(ins.bank, ins.program);
    const chans = [...new Set(s.notes.filter((n) => n[5] === ins.bank && n[6] === ins.program).map((n) => n[1] + 1))];
    const nn = s.notes.filter((n) => n[5] === ins.bank && n[6] === ins.program).length;
    rows.push(`<tr data-i="${i}" class="${v && v.swapped ? 'swapped' : ''}"><td><span class="sw" style="background:${COLORS[i % COLORS.length]}"></span></td>`
      + `<td>bank ${ins.bank} #${ins.program}</td><td>ch ${chans.join(',')}</td><td>${noteName(ins.keys[0])}-${noteName(ins.keys[ins.keys.length - 1])}</td><td>${nn}</td>`
      + `<td class="voice">${v ? `${esc(v.disc)} ${esc(v.file)} voice ${v.voice}` : '<span class="err">no tone bank</span>'}</td>`
      + `<td><label><input type="checkbox" class="mute" ${A.mute.has(i) ? 'checked' : ''}> mute</label></td>`
      + `<td><button class="swap">Swap&hellip;</button> <button class="look">Voice</button></td></tr>`);
  }
  $('instruments').innerHTML = `<table><tr><th></th><th>instrument</th><th>channels</th><th>keys</th><th>notes</th><th>voice</th><th></th><th></th></tr>${rows.join('')}</table>`
    + `<div class="dim" style="font-size:11px;margin-top:4px">Swap gives an instrument any voice of either disc; S3's shared voices (SOUND.TON) stay resident, every other voice goes into the song's own tone bank (47,104 bytes; samples drop to 8-bit and half rate when they don't fit).</div>`;
  for (const tr of $('instruments').querySelectorAll('tr[data-i]')) {
    const ins = s.instruments[+tr.dataset.i];
    tr.querySelector('.swap').onclick = () => openPicker(ins);
    tr.querySelector('.look').onclick = () => { const v = voiceOf(ins.bank, ins.program); if (v) showVoice(v, ins); };
    tr.querySelector('.mute').onchange = (e) => { if (e.target.checked) A.mute.add(+tr.dataset.i); else A.mute.delete(+tr.dataset.i); };
  }
}

let checkTimer = null;
function check() {
  clearTimeout(checkTimer);
  checkTimer = setTimeout(async () => {
    const r = await api('/api/audio/check', { recipe: A.recipe });
    const el = $('sizes'); if (!el) return;
    if (r.error) { el.innerHTML = `<span class="err">${esc(r.error)}</span>`; return; }
    el.textContent = ` · built: SEQ ${r.seq_bytes} / ${r.seq_max}, TON ${r.ton_bytes} / ${r.ton_max}` + (r.notes.length ? ` (${r.notes.join('; ')})` : '');
  }, 300);
}

// ---- the loop --------------------------------------------------------------------------------------------------
function loopTicks() {
  const lp = A.recipe.loop;
  if (lp === 'keep') return A.song.info.loop;
  return lp;
}
function loopUi() {
  const lt = loopTicks();
  $('loopOn').checked = !!lt;
  $('loopStart').value = lt ? lt[0] : '';
  $('loopEnd').value = lt ? lt[1] : '';
}
function setLoop(lp) {
  const orig = A.song.info.loop;
  A.recipe.loop = lp && orig && lp[0] === orig[0] && lp[1] === orig[1] ? 'keep' : lp;
  if (!lp && !orig) A.recipe.loop = 'keep';
  loopUi(); drawRoll(); check();
}
function snapTick(t) {
  const res = A.song.info.resolution;
  const g = A.snap === 'beat' ? res : A.snap === 'bar' ? res * 4 : 1;
  return Math.max(0, Math.min(A.song.info.end, Math.round(t / g) * g));
}
$('loopOn').onchange = () => {
  if (!A.song) return;
  if ($('loopOn').checked) {
    const o = A.song.info.loop;
    setLoop(o ? [o[0], o[1]] : [0, A.song.info.end]);
  } else setLoop(null);
};
for (const id of ['loopStart', 'loopEnd']) $(id).onchange = () => {
  if (!A.song) return;
  const s = +$('loopStart').value, e = +$('loopEnd').value;
  if (Number.isFinite(s) && Number.isFinite(e) && s <= e) setLoop([s, e]);
};
$('loopReset').onclick = () => { if (A.song) { A.recipe.loop = 'keep'; loopUi(); drawRoll(); check(); } };
$('snap').onchange = () => { A.snap = $('snap').value; };
$('zoom').oninput = () => drawRoll();

// ---- the piano roll --------------------------------------------------------------------------------------------
function rollGeom() {
  const s = A.song.info;
  const ppt = +$('zoom').value / s.resolution;          // pixels a tick (zoom = pixels a beat)
  const keys = s.notes.map((n) => n[2]);
  const lo = Math.max(0, Math.min(...keys, 60) - 2), hi = Math.min(127, Math.max(...keys, 60) + 2);
  const rh = 6;
  return { ppt, lo, hi, rh, w: Math.max(400, Math.ceil(s.end * ppt) + 40), h: (hi - lo + 1) * rh + 16 };
}
function drawRoll() {
  if (!A.song) return;
  const c = $('roll'), s = A.song.info, g = rollGeom();
  c.width = g.w; c.height = g.h;
  const x = c.getContext('2d');
  x.fillStyle = '#070a12'; x.fillRect(0, 0, g.w, g.h);
  for (let k = g.lo; k <= g.hi; k++) {
    if ([1, 3, 6, 8, 10].includes(k % 12)) { x.fillStyle = '#0c1120'; x.fillRect(0, 16 + (g.hi - k) * g.rh, g.w, g.rh); }
    if (k % 12 === 0) { x.fillStyle = '#1a2240'; x.fillRect(0, 16 + (g.hi - k) * g.rh + g.rh - 1, g.w, 1); }
  }
  for (let t = 0; t <= s.end; t += s.resolution) {
    const bar = (t / s.resolution) % 4 === 0;
    x.fillStyle = bar ? '#26304f' : '#141b30'; x.fillRect(Math.round(t * g.ppt), 0, 1, g.h);
    if (bar) { x.fillStyle = '#5a668a'; x.font = '10px Consolas'; x.fillText(String(t / s.resolution / 4 + 1), t * g.ppt + 2, 10); }
  }
  const lt = loopTicks();
  if (lt) {
    x.fillStyle = 'rgba(111,208,140,0.08)'; x.fillRect(lt[0] * g.ppt, 0, (lt[1] - lt[0]) * g.ppt, g.h);
  }
  const idx = new Map(s.instruments.map((ins, i) => [`${ins.bank}|${ins.program}`, i]));
  for (const n of s.notes) {
    const i = idx.get(`${n[5]}|${n[6]}`) || 0;
    x.fillStyle = A.mute.has(i) ? '#333a4d' : COLORS[i % COLORS.length];
    x.fillRect(n[0] * g.ppt, 16 + (g.hi - n[2]) * g.rh, Math.max(2, n[4] * g.ppt - 1), g.rh - 1);
  }
  if (lt) {
    for (const [t, col, lab] of [[lt[0], '#6fd08c', 'loop'], [lt[1], '#ff6b6b', 'back']]) {
      x.fillStyle = col; x.fillRect(Math.round(t * g.ppt) - 1, 0, 2, g.h);
      x.fillRect(Math.round(t * g.ppt) - 5, 0, 10, 12);
      x.fillStyle = '#000'; x.font = 'bold 9px Consolas'; x.fillText(lab === 'loop' ? 'L' : 'E', Math.round(t * g.ppt) - 3, 9);
    }
  }
  if (A.play && A.play.tick != null) { x.fillStyle = '#e8c46a'; x.fillRect(A.play.tick * g.ppt, 0, 1, g.h); }
}
$('roll').onmousedown = (e) => {
  if (!A.song) return;
  const g = rollGeom(), lt = loopTicks();
  const t = e.offsetX / g.ppt;
  if (lt) {
    const near = (v) => Math.abs(v * g.ppt - e.offsetX) < 6;
    if (near(lt[0])) A.drag = 0; else if (near(lt[1])) A.drag = 1;
  }
  if (A.drag == null && e.offsetY < 14) {          // a click on the ruler: a loop there to the song's end (or move the nearer marker)
    const tt = snapTick(t);
    if (!lt) setLoop([tt, A.song.info.end]);
    else setLoop(Math.abs(tt - lt[0]) < Math.abs(tt - lt[1]) ? [Math.min(tt, lt[1]), lt[1]] : [lt[0], Math.max(tt, lt[0])]);
  }
};
window.addEventListener('mousemove', (e) => {
  if (A.drag == null || !A.song) return;
  const c = $('roll'), r = c.getBoundingClientRect(), g = rollGeom();
  const t = snapTick((e.clientX - r.left) / g.ppt);
  const lt = [...loopTicks()];
  lt[A.drag] = t;
  if (lt[0] > lt[1]) lt.reverse(), A.drag = 1 - A.drag;
  A.recipe.loop = lt; loopUi(); drawRoll();
});
window.addEventListener('mouseup', () => { if (A.drag != null) { A.drag = null; setLoop(loopTicks()); } });

// ---- the voice panel -------------------------------------------------------------------------------------------
function loopOverride(ref, layer) {
  return (A.recipe ? A.recipe.sample_loops || [] : []).find((x) => refKey(x.voice) === refKey(ref) && +x.layer === layer);
}
function layerView(ref, L, k) {
  const o = loopOverride(ref, k);
  return o ? { ...L, loop: +o.mode, start: +o.start, end: +o.end, edited: true } : { ...L, edited: false };
}
async function showVoice(ref, ins = null) {
  A.voice = { ref: { disc: ref.disc, file: ref.file, voice: +ref.voice }, ins };
  A.layer = 0;
  const t = await ton(ref.disc, ref.file);
  const v = t.voices[ref.voice];
  $('voiceTitle').textContent = `${ref.file} voice ${ref.voice}`;
  $('voiceInfo').innerHTML = `${esc(A.files.discs[ref.disc].name)} &middot; ${v.layers.length} layer${v.layers.length > 1 ? 's' : ''}`
    + (ins ? ` &middot; plays bank ${ins.bank} #${ins.program} here` : ' &middot; <span class="dim">open a song to edit its sample loops</span>');
  const bar = $('layerBar'); bar.innerHTML = '';
  v.layers.forEach((L, k) => {
    const b = document.createElement('span'); b.className = 'lb' + (k === 0 ? ' on' : '');
    b.textContent = `${k}: ${noteName(L.lo)}-${noteName(L.hi)}`;
    b.onclick = () => { A.layer = k; for (const x of bar.children) x.classList.toggle('on', x === b); layerPanel(); };
    bar.appendChild(b);
  });
  layerPanel();
}
async function layerPanel() {
  const { ref } = A.voice;
  const t = await ton(ref.disc, ref.file);
  const L0 = t.voices[ref.voice].layers[A.layer];
  const L = layerView(ref, L0, A.layer);
  const canEdit = !!A.song;
  $('loopEdit').innerHTML = `<span>sample</span><span class="mono">${L0.length} samples, ${L0.pcm8 ? '8' : '16'}-bit, base ${noteName(L0.base)}${L0.fine ? ` ${L0.fine > 0 ? '+' : ''}${L0.fine}` : ''}</span>`
    + `<span>envelope</span><span class="mono">AR ${L0.ar} D1R ${L0.d1r} DL ${L0.dl} D2R ${L0.d2r} RR ${L0.rr} TL ${L0.tl}</span>`
    + `<span>loop</span><span><select id="lMode" ${canEdit ? '' : 'disabled'}>${LOOP_MODES.map((m, i) => `<option value="${i}" ${i === L.loop ? 'selected' : ''}>${m}</option>`).join('')}</select>`
    + `${L.edited ? ' <span class="edited">edited</span>' : ''}</span>`
    + `<span>start</span><span><input id="lStart" type="number" min="0" value="${L.start}" ${canEdit ? '' : 'disabled'}></span>`
    + `<span>end</span><span><input id="lEnd" type="number" min="0" max="${L0.end}" value="${L.end}" ${canEdit ? '' : 'disabled'}> `
    + `${L.edited ? '<button id="lReset">Original</button>' : ''}</span>`;
  const apply = () => {
    const mode = +$('lMode').value, s = Math.max(0, Math.min(+$('lStart').value, L0.end)), e = Math.max(s, Math.min(+$('lEnd').value, L0.end));
    A.recipe.sample_loops = (A.recipe.sample_loops || []).filter((x) => !(refKey(x.voice) === refKey(ref) && +x.layer === A.layer));
    if (mode !== L0.loop || s !== L0.start || e !== L0.end)
      A.recipe.sample_loops.push({ voice: ref, layer: A.layer, start: s, end: e, mode });
    layerPanel(); check();
  };
  if (canEdit) {
    $('lMode').onchange = apply; $('lStart').onchange = apply; $('lEnd').onchange = apply;
    if ($('lReset')) $('lReset').onclick = () => {
      A.recipe.sample_loops = A.recipe.sample_loops.filter((x) => !(refKey(x.voice) === refKey(ref) && +x.layer === A.layer)); layerPanel(); check();
    };
  }
  const pcm = await samples(ref, A.layer);
  drawWave(pcm, L);
  const keys = $('keys'); keys.innerHTML = '';
  const lo = Math.max(L0.lo, 24), hi = Math.min(L0.hi, 96);
  for (let k = lo; k <= hi; k += (hi - lo > 36 ? 12 : hi - lo > 12 ? 4 : 1)) {
    const b = document.createElement('button'); b.textContent = noteName(k);
    b.onclick = () => audition(ref, k);
    keys.appendChild(b);
  }
  const bb = document.createElement('button'); bb.textContent = noteName(L0.base) + ' (base)'; bb.onclick = () => audition(ref, L0.base); keys.appendChild(bb);
}
function drawWave(pcm, L) {
  const c = $('wave'); c.width = c.clientWidth || 300;
  const x = c.getContext('2d'), w = c.width, h = c.height, n = pcm.length;
  x.fillStyle = '#070a12'; x.fillRect(0, 0, w, h);
  if (L.loop) { x.fillStyle = 'rgba(111,208,140,0.12)'; x.fillRect(L.start / n * w, 0, (L.end - L.start) / n * w, h); }
  x.strokeStyle = '#6cc9f0'; x.beginPath();
  for (let px = 0; px < w; px++) {
    let mn = 1, mx = -1;
    for (let i = Math.floor(px / w * n); i < Math.floor((px + 1) / w * n); i++) { mn = Math.min(mn, pcm[i]); mx = Math.max(mx, pcm[i]); }
    if (mn > mx) continue;
    x.moveTo(px + 0.5, h / 2 - mx * h / 2); x.lineTo(px + 0.5, h / 2 - mn * h / 2);
  }
  x.stroke();
  if (L.loop) for (const [v, col] of [[L.start, '#6fd08c'], [L.end, '#ff6b6b']]) { x.fillStyle = col; x.fillRect(v / n * w, 0, 2, h); }
  c.onmousedown = (e) => {
    if (!A.song || !L.loop) return;
    const v = Math.round(e.offsetX / w * n);
    const which = Math.abs(v - L.start) < Math.abs(v - L.end) ? 'lStart' : 'lEnd';
    $(which).value = v; $(which).onchange();
  };
}

// ---- the swap picker -------------------------------------------------------------------------------------------
async function openPicker(ins) {
  A.pickFor = ins;
  $('pickWhat').textContent = `bank ${ins.bank} #${ins.program}`;
  const discs = Object.keys(A.files.discs);
  $('pickDisc').innerHTML = discs.map((d) => `<option value="${d}">${esc(A.files.discs[d].name)}</option>`).join('');
  const cur = voiceOf(ins.bank, ins.program);
  $('pickDisc').value = cur ? cur.disc : discs[0];
  const fill = () => {
    const tons = A.files.discs[$('pickDisc').value].files.filter((f) => f.kind === 'ton');
    $('pickFile').innerHTML = tons.map((f) => `<option>${esc(f.name)}</option>`).join('');
    if (cur && cur.disc === $('pickDisc').value) $('pickFile').value = cur.file;
    list();
  };
  const list = async () => {
    const disc = $('pickDisc').value, file = $('pickFile').value;
    const t = await ton(disc, file);
    const f = $('pickFind').value.toLowerCase();
    const mid = ins.keys[Math.floor(ins.keys.length / 2)];
    $('pickList').innerHTML = '';
    t.voices.forEach((v, i) => {
      const txt = `voice ${i}  ${v.layers.length}L ${noteName(v.layers[0].lo)}-${noteName(v.layers[v.layers.length - 1].hi)}  ${v.layers.map((L) => L.length).join('/')} samples`;
      if (f && !txt.toLowerCase().includes(f)) return;
      const d = document.createElement('div'); d.className = 'pv';
      d.innerHTML = `<button class="p">&#9654;</button><span>${esc(file)} ${i}</span><span class="info">${esc(txt)}</span><button class="u">Use</button>`;
      const ref = { disc, file, voice: i };
      d.querySelector('.p').onclick = () => audition(ref, mid);
      d.querySelector('.u').onclick = () => {
        A.recipe.instruments = (A.recipe.instruments || []).filter((x) => !(+x.bank === ins.bank && +x.program === ins.program));
        const tb = A.song.info.tone_banks[String(ins.bank)];
        if (!(tb && tb.disc === disc && tb.file === file && ins.program === i))
          A.recipe.instruments.push({ bank: ins.bank, program: ins.program, voice: ref });
        closePicker(); instruments(); check();
      };
      $('pickList').appendChild(d);
    });
  };
  $('pickDisc').onchange = fill; $('pickFile').onchange = list; $('pickFind').oninput = list;
  $('pickRestore').onclick = () => {
    A.recipe.instruments = (A.recipe.instruments || []).filter((x) => !(+x.bank === ins.bank && +x.program === ins.program));
    closePicker(); instruments(); check();
  };
  fill();
  $('picker').classList.remove('hidden');
}
function closePicker() { $('picker').classList.add('hidden'); }
$('pickClose').onclick = closePicker;

// ---- the browser synth -----------------------------------------------------------------------------------------
function ctx() { if (!A.ctx) A.ctx = new AudioContext({ sampleRate: 44100 }); return A.ctx; }
async function samples(ref, layer) {
  const k = `${refKey(ref)}|${layer}`;
  if (!A.buffers[k]) {
    const r = await fetch(`/api/audio/sample?${q({ disc: ref.disc, file: ref.file, voice: ref.voice, layer })}`);
    const i16 = new Int16Array(await r.arrayBuffer());
    const f = new Float32Array(i16.length);
    for (let i = 0; i < i16.length; i++) f[i] = i16[i] / 32768;
    A.buffers[k] = f;
  }
  return A.buffers[k];
}
// an envelope rate (0-31) as seconds over the whole range: SCSP-like, approximate
const attackTime = (r) => (r >= 31 ? 0.001 : 8.1 * Math.pow(2, -r / 2));
const decayTime = (r) => (r <= 0 ? Infinity : 30 * Math.pow(2, -r / 2));
// a voice played at key from time t for dur seconds (null: until stopped), gain g, pan -1..1
async function voiceNote(ref, key, t, dur, g, pan, out) {
  const tv = await ton(ref.disc, ref.file);
  const v = tv.voices[ref.voice]; if (!v) return [];
  const c = ctx(), nodes = [];
  for (const [k, L0] of v.layers.entries()) {
    if (key < L0.lo || key > L0.hi) continue;
    const L = layerView(ref, L0, k);
    const pcm = await samples(ref, k);
    const n = L.loop ? Math.min(pcm.length, L.end + 1) : pcm.length;
    if (n < 2) continue;
    const buf = c.createBuffer(1, n, 44100); buf.copyToChannel(pcm.subarray(0, n), 0);
    const src = c.createBufferSource(); src.buffer = buf;
    src.playbackRate.value = Math.pow(2, (key - L.base) / 12 + L.fine / 1536);
    if (L.loop && L.end > L.start) { src.loop = true; src.loopStart = L.start / 44100; src.loopEnd = (L.end + 1) / 44100; }
    const env = c.createGain(), peak = g * Math.pow(10, -L.tl * 0.375 / 20);
    const ta = attackTime(L.ar);
    env.gain.setValueAtTime(0, t); env.gain.linearRampToValueAtTime(peak, t + ta);
    const dl = Math.pow(10, -(L.dl * 3) / 20);
    if (L.d1r > 0) env.gain.setTargetAtTime(peak * dl, t + ta, decayTime(L.d1r) / 6);
    if (L.d2r > 0) env.gain.setTargetAtTime(0, t + ta + decayTime(L.d1r || 31) / 2, decayTime(L.d2r) / 6);
    const p = c.createStereoPanner(); p.pan.value = pan;
    src.connect(env); env.connect(p); p.connect(out || c.destination);
    src.start(t);
    const rel = decayTime(L.rr) / 6;
    const end = (u) => {
      if (env.gain.cancelAndHoldAtTime) env.gain.cancelAndHoldAtTime(u); else env.gain.cancelScheduledValues(u);
      env.gain.setTargetAtTime(0, u, Math.min(rel, 2));
      src.stop(u + Math.min(rel * 6, 6) + 0.05);
    };
    if (dur != null) end(t + dur);
    else if (!L.loop) { /* one-shot: plays out */ }
    nodes.push({ src, end });
  }
  return nodes;
}
async function audition(ref, key) {
  const c = ctx(); await c.resume();
  const ns = await voiceNote(ref, key, c.currentTime + 0.02, 1.2, 0.5, 0);
  return ns;
}

function tickToSec(tm, res, tick) {
  let out = 0;
  for (let k = 0; k < tm.length; k++) {
    const [a, us] = tm[k], nxt = k + 1 < tm.length ? tm[k + 1][0] : null;
    if (nxt == null || tick < nxt) return out + (tick - a) * us / res / 1e6;
    out += (nxt - a) * us / res / 1e6;
  }
  return out;
}
// the channel's volume and pan at each note (controls 7 and 10 as the song sets them)
function noteMix(s) {
  const ctl = s.controls.slice().sort((a, b) => a[0] - b[0]);
  const vol = {}, pan = {}, exp = {}, out = [];
  let j = 0;
  for (const n of s.notes) {
    while (j < ctl.length && ctl[j][0] <= n[0]) {
      const [t, ch, cc, v] = ctl[j++];
      if (cc === 7) vol[ch] = v; else if (cc === 10) pan[ch] = v; else if (cc === 11) exp[ch] = v;
    }
    const ch = n[1];
    out.push([Math.pow((vol[ch] ?? 100) / 127, 2) * Math.pow((exp[ch] ?? 127) / 127, 2), ((pan[ch] ?? 64) - 64) / 64]);
  }
  return out;
}
async function play() {
  if (!A.song) return;
  stop();
  const c = ctx(); await c.resume();
  const s = A.song.info, lt = loopTicks();
  status('loading the voices...');
  const idx = new Map(s.instruments.map((ins, i) => [`${ins.bank}|${ins.program}`, i]));
  for (const ins of s.instruments) {
    const v = voiceOf(ins.bank, ins.program); if (!v) continue;
    const t = await ton(v.disc, v.file);
    const vv = t.voices[v.voice]; if (!vv) continue;
    for (let k = 0; k < vv.layers.length; k++) await samples(v, k);
  }
  const mix = noteMix(s);
  const master = c.createGain(); master.gain.value = 0.35; master.connect(c.destination);
  const t0 = c.currentTime + 0.1;
  const end = lt ? lt[1] : s.end;
  const sec = (t) => tickToSec(s.tempo, s.resolution, t);
  const loopLen = lt ? sec(lt[1]) - sec(lt[0]) : 0;
  A.play = { t0, master, nodes: [], timer: null, pass: 0, i: 0, tick: 0, base: 0 };
  // the notes in order, played to the loop's end, then the loop again and again
  const order = s.notes.map((n, i) => i).sort((a, b) => s.notes[a][0] - s.notes[b][0]);
  const pump = () => {
    const P = A.play; if (!P) return;
    const horizon = c.currentTime + 0.4;
    for (;;) {
      if (P.i >= order.length || s.notes[order[P.i]][0] >= end) {
        if (!lt || lt[1] <= lt[0]) { if (c.currentTime > P.t0 + P.base + sec(s.end) + 1) stop(); break; }
        P.pass++; P.base = sec(lt[1]) - sec(lt[0]) + P.base;
        P.i = order.findIndex((k) => s.notes[k][0] >= lt[0]); if (P.i < 0) break;
        continue;
      }
      const n = s.notes[order[P.i]];
      const start = P.t0 + P.base + (P.pass ? sec(n[0]) - sec(lt[0]) + sec(lt[0]) - sec(lt[0]) : 0) + (P.pass ? 0 : sec(n[0]));
      const when = P.pass ? P.t0 + sec(lt[0]) + (P.pass - 1) * loopLen + (sec(lt[1]) - sec(lt[0])) * 0 + loopLen * 0 + (sec(n[0]) - sec(lt[0])) + (sec(lt[1]) - sec(lt[0])) : start;
      const at = P.pass ? P.t0 + sec(lt[1]) + (P.pass - 1) * loopLen + (sec(n[0]) - sec(lt[0])) : P.t0 + sec(n[0]);
      void when;
      if (at > horizon) break;
      P.i++;
      const i = idx.get(`${n[5]}|${n[6]}`) || 0;
      if (A.mute.has(i)) continue;
      const v = voiceOf(n[5], n[6]); if (!v) continue;
      const [gv, pan] = mix[order[P.i - 1]];
      const g = gv * Math.pow(n[3] / 127, 2);
      const dur = sec(n[0] + n[4]) - sec(n[0]);
      voiceNote(v, n[2], Math.max(at, c.currentTime), dur, g, pan, P.master).then((ns) => { if (A.play === P) P.nodes.push(...ns); });
    }
    // the play head
    const el = c.currentTime - P.t0;
    let tk;
    if (!lt || el < sec(lt[1])) tk = secToTick(el);
    else tk = secToTick(sec(lt[0]) + ((el - sec(lt[1])) % (loopLen || 1)));
    P.tick = tk; drawRoll();
    P.timer = setTimeout(pump, 50);
  };
  const secToTick = (x) => { let lo = 0, hi = s.end; for (let k = 0; k < 30; k++) { const m = (lo + hi) / 2; if (sec(m) < x) lo = m; else hi = m; } return lo; };
  status('playing (an approximation: the exact render is the game\'s own driver)', 'ok');
  pump();
}
function stop() {
  const P = A.play; A.play = null;
  if (!P) return;
  clearTimeout(P.timer);
  try { P.master.disconnect(); } catch (e) { /* gone */ }
  for (const n of P.nodes) try { n.src.stop(); } catch (e) { /* not started */ }
  drawRoll();
}
$('play').onclick = play;
$('stop').onclick = stop;
window.addEventListener('keydown', (e) => {
  if (e.code === 'Space' && !['INPUT', 'SELECT', 'TEXTAREA'].includes(document.activeElement.tagName)) { e.preventDefault(); if (A.play) stop(); else play(); }
});

// ---- the exact render and saving -------------------------------------------------------------------------------
$('render').onclick = async () => {
  if (!A.song) return;
  stop();
  status('rendering in the emulator (the game\'s own sound driver)...');
  $('render').disabled = true;
  try {
    const r = await api('/api/audio/render', { recipe: A.recipe });
    const a = $('exact'); a.src = `/api/audio/wav/${r.wav}`; a.play();
    status(`exact render: SEQ ${r.seq_bytes} bytes, TON ${r.ton_bytes} bytes` + (r.notes.length ? ` (${r.notes.join('; ')})` : ''), 'ok');
  } catch (e) { status(e.message, 'err'); }
  $('render').disabled = false;
};
$('saveAs').onclick = async () => {
  if (!A.song) return;
  let name = A.recipeName;
  if (!name) {
    name = prompt('A name for the song (small letters, digits and _): it becomes music/<name>.json and a new music id in the build');
    if (!name) return;
  }
  try {
    const r = await api('/api/audio/save', { name, recipe: A.recipe });
    A.recipeName = name; A.recipe = r.recipe;
    A.files = await api('/api/audio/files'); recipeList(); head(); check();
    $('saveAs').textContent = `Save "${name}"`;
    status(`saved music/${name}.json: music id ${r.recipe.id} in the next build`, 'ok');
  } catch (e) { status(e.message, 'err'); }
};

load().catch((e) => status(e.message, 'err'));
