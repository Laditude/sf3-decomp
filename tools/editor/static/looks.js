// The spell look viewer's page (tools/editor/looks_api.py): every picture is a frame the real game drew in the emulator.
const $ = id => document.getElementById(id);
let cat = null, clips = {}, which = 'look', paused = false, timer = null, idx = 0;

const rgb = w => `rgb(${(w & 31) * 8},${((w >> 5) & 31) * 8},${((w >> 10) & 31) * 8})`;
const hex4 = w => w.toString(16).toUpperCase().padStart(4, '0');

async function api(path, body) {
  const r = await fetch(path, body ? { method: 'POST', headers: { 'Content-Type': 'application/json' }, body: JSON.stringify(body) } : {});
  const j = await r.json();
  if (!r.ok) throw new Error(j.error || r.status);
  return j;
}

function look() { return cat.looks[$('spell').value]; }
function label() { return $('label').value === '' ? null : cat.labels[+$('label').value]; }

function spellChanged() {
  const l = look();
  const base = cat.bases.find(b => b.code === l.base);
  $('spellInfo').textContent = `${l.element}; effect ${base ? base.name : hex4(l.base)}, code 0x${hex4(l.code)} (look ${(l.code >> 12) & 7}); the look as built is "${l.label}".`;
  const sel = $('label');
  sel.innerHTML = '';
  sel.add(new Option(l.swap ? `as built: ${l.label}` : `as built (${l.label})`, ''));
  if (l.swap) {
    sel.disabled = true;
    $('note').textContent = 'This look swaps colour channels (it has no four stops): no other label can be put on it yet.';
  } else {
    sel.disabled = false; $('note').textContent = '';
    cat.labels.forEach((x, i) => sel.add(new Option(`${x.label} (${x.family}: ${x.reads})`, i)));
  }
  labelChanged();
}

function labelChanged() {
  const x = label(), s = $('stops');
  s.innerHTML = '';
  if (!x) { s.textContent = ''; return; }
  x.stops.forEach(w => { const e = document.createElement('span'); e.style.background = rgb(w); e.title = hex4(w); s.appendChild(e); });
  s.append(' dark to bright');
}

function request(code) {
  const x = label();
  return { code, target: $('target').value, frames: +$('len').value, every: 2, stops: x && code === look().code ? x.stops : null,
           backdrop: $('backdrop').checked && code === look().code };
}

async function go() {
  $('go').disabled = true; $('msg').textContent = 'The game is drawing it (the first time takes a minute: the emulator starts and plays the cast; the clip is kept afterwards)...';
  try {
    const l = look();
    const a = await api('/api/looks/clip', request(l.code));
    const b = await api('/api/looks/clip', request(l.base));
    clips = { look: await load(a), base: await load(b) };
    $('clipInfo').textContent = `The look: ${a.frames} frames of the game's own drawing (every ${a.every}nd one, looped at 30 a second), ${a.seconds}s to make` +
      `${a.cached ? ' (kept from before)' : ''}; X014 ran the effect with code 0x${hex4(a.ran)}.` +
      (a.poked != null ? ` The label's colours were written into the effect block's code at combat frame +${a.poked}.` : '') +
      (a.backdrop != null ? ` SYNTHETIC: ${a.backdrop} backdrop colours recoloured in the running game.` : '');
    $('msg').textContent = '';
    which = 'look'; idx = 0; play();
  } catch (e) { $('msg').textContent = 'Could not show it: ' + e.message; }
  $('go').disabled = false;
}

function load(c) {
  return new Promise(res => {
    const imgs = []; let n = 0;
    c.files.forEach((f, i) => {
      const im = new Image();
      im.onload = im.onerror = () => { if (++n === c.files.length) res({ imgs, meta: c }); };
      im.src = `/api/looks/frame/${c.key}/${f}`; imgs[i] = im;
    });
  });
}

function play() {
  clearInterval(timer);
  timer = setInterval(() => {
    const c = clips[which]; if (!c || paused) return;
    const im = c.imgs[idx % c.imgs.length], cv = $('screen');
    if (im.naturalWidth) { cv.width = im.naturalWidth; cv.height = im.naturalHeight; cv.getContext('2d').drawImage(im, 0, 0); }
    $('frameNo').textContent = `${which === 'look' ? 'the look' : 'the original'}: frame ${idx % c.imgs.length + 1} of ${c.imgs.length}`;
    idx = (idx + 1) % c.imgs.length;
  }, 33);
}

async function init() {
  cat = await api('/api/looks/catalog');
  if (!cat.ready) {
    const s = $('setup'); s.style.display = 'block';
    s.innerHTML = 'The viewer needs an image built with Spell Looks and a saved cast on it. Once: <code></code>';
    s.querySelector('code').textContent = cat.setup;
    $('go').disabled = true;
  }
  cat.looks.forEach((l, i) => $('spell').add(new Option(l.name, i)));
  $('spell').onchange = spellChanged; $('label').onchange = labelChanged; $('go').onclick = go;
  $('showLook').onclick = () => { which = 'look'; };
  $('showBase').onclick = () => { which = 'base'; };
  $('pause').onclick = () => { paused = !paused; $('pause').textContent = paused ? 'Play' : 'Pause'; };
  document.addEventListener('keydown', e => { if (e.key === ' ' && e.target.tagName !== 'SELECT') { e.preventDefault(); $('pause').click(); } });
  spellChanged();
}
init().catch(e => { $('msg').textContent = e.message; });
