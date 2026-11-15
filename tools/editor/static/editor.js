// SF3Sync scene editor (tools/editor): map, screenplay, timeline, game preview.
// Coordinates: "script cells" everywhere (what the script writes: cell X is centred at map unit (X + 0.5) * 32).
'use strict';

const $ = (id) => document.getElementById(id);
const S = {
  scenes: [], name: null, config: null, script: '', base: null, map: null, imgs: {}, parse: null,
  ev: null, sel: -1, view: { zoom: 1, px: 0, py: 0 }, t: 0, playing: false, sched: null, dirty: false,
  lastCell: null, entry: null, flags: {}, game: { seq: -1, timer: null },
  cast: [], castById: {}, tierSel: {}, leader: 7, faces: {},
  who: null, followEnd: false,
};
const UNIT = 32;
const BANKS = ['Scenario 3', 'Scenario 1', 'Scenario 2', 'Premium Disc'];
const TAGS = ['S3', 'S1', 'S2', 'PD'];
// banks 4, 5: mixed monster banks (scenes/banks); their scenes take rooms and battles of any scenario ("from")
const bankLabel = (b) => BANKS[b] || (S.bankNames && S.bankNames[b]) || 'bank ' + b;
const bankTag = (b) => TAGS[b] || 'B' + b;
const SCEN_ORDER = [1, 2, 0, 3];                    // lists show Scenario 1, 2, 3, the Premium Disc (bank numbers stay)
const scenRank = (b) => (SCEN_ORDER.includes(b) ? SCEN_ORDER.indexOf(b) : b);
// a dialogue face's picture in the open scene's bank: the S1 and S2 banks number their faces their own way
const faceBank = () => (S.roomBank === 1 || S.roomBank === 2 ? S.roomBank : 0);   // the room's own numbering
const faceUrl = (f) => (faceBank() ? `/face/${faceBank()}/${f}.png` : `/face/${f}.png`);
function roomBankOf(cfg) {
  const b = parseNum(cfg.bank || 0);
  if (b < 4) return b;
  const f = cfg.from === undefined ? 0 : cfg.from;
  return TAGS.includes(f) ? TAGS.indexOf(f) : parseNum(f);
}
const FRAMES = { walk: 16, run: 8 };
const KW = new Set(['if', 'else', 'ask', 'yes', 'no', 'together', 'call', 'stop']);

// ------------------------------------------------------------------------------------------------
// server

async function api(path, body) {
  const r = await fetch(path, body === undefined ? {} : { method: 'POST', headers: { 'Content-Type': 'application/json' }, body: JSON.stringify(body) });
  if (r.status === 204) return null;
  const j = await r.json();
  if (!r.ok) throw new Error(j.error || r.statusText);
  return j;
}

function status(msg, cls = '') { const s = $('status'); s.textContent = msg; s.className = 'status ' + cls; }

// ------------------------------------------------------------------------------------------------
// loading a scene

// ---- original discs (/?orig=S3; tools/editor/original.py, 9 Nov 2026): the player's own disc as it is: its battles
// opened as game scenes but editable (the disc's own monsters), saved to the disc's project, built into a patched copy
// of the image (Check build) and played on it (Run in game)
const ORIG = new URLSearchParams(location.search).get('orig');
// the editor's bank that shows each disc's battles (their maps; the tables and battle ids are read from the disc)
const ORIG_BANK = { S3: 0, PD: 3, S2: 2, S1: 1 };
// new battles: the Premium Disc's only (S1, S2 and S3 have their own battles edited, nothing added)
const ORIG_ADDS = ORIG === 'PD';
const ro = () => !!S.template && !S.orig;            // a game scene, read only (an original disc's battle is not)
async function loadOrig(pick) {
  document.body.classList.add('orig');
  document.querySelector('#top .brand span').textContent = `Battle Editor: original ${ORIG} disc`;
  $('btnCheck').textContent = 'Build disc'; $('btnCheck').title = `Apply the project's battles to a copy of your ${ORIG} disc image (Work/original/${ORIG})`;
  $('btnSave').title = `Save this battle's edits to the ${ORIG} project (original/${ORIG}/battles.json)`;
  $('btnRun').title = `Build the disc and play this battle on it (from a town state of the ${ORIG} disc)`;
  document.querySelector('[data-rtab="battle"]').click();
  const list = S.origList = await api(`/api/orig/${ORIG}/battles`), sel = $('scenePick');
  sel.innerHTML = '';
  const g = document.createElement('optgroup'); g.label = `Original ${ORIG} disc: its battles`;
  const gn = document.createElement('optgroup'); gn.label = 'New battles (the project\'s, in rows the game never reaches)';
  for (const b of list) {
    const o = document.createElement('option'); o.value = 'orig:' + b.key;
    o.textContent = b.new ? `row ${b.key}  new${b.entry > 1 ? ` (battle ${b.entry} of row ${b.row})` : ''}: like row ${b.new.base} ${b.x1.replace('.BIN', '')}  (battle ${b.battle_id.toString(16)}), in from ${b.place || 'scene ' + b.new.from.scene}`
      : `row ${b.row}  ${b.x1.replace('.BIN', '')}  ${b.place ? b.place + '  ' : ''}(battle ${b.battle_id.toString(16)})${b.edited ? '  [edited]' : ''}`;
    (b.new ? gn : g).appendChild(o);
  }
  sel.appendChild(g); if (gn.children.length) sel.appendChild(gn);
  const want = String(pick || new URLSearchParams(location.search).get('row') || localGet('orig.' + ORIG) || (list[0] || {}).key);
  if (list.some((b) => b.key === want)) { sel.value = 'orig:' + want; await openOrig(want); }
  else if (list.length) { sel.value = 'orig:' + list[0].key; await openOrig(list[0].key); }
}
// a battle of the disc by its key: a game battle's row ("4"), a new battle's row ("165") or row and entry ("165.2": the
// row's second battle, on the row's map and sprite sheet)
async function openOrig(key) {
  key = String(key);
  if (S.dirty && !confirm('Discard unsaved changes?')) { if (S.orig) $('scenePick').value = 'orig:' + S.orig.key; return; }
  S.dirty = false;
  const entry = (S.origList || []).find((b) => b.key === key) || {}, nb = entry.new, row = entry.row;
  await openTemplate(ORIG_BANK[ORIG], nb ? nb.base : row);    // a new battle: its base's map and tables
  S.orig = { disc: ORIG, row, key, entry: entry.entry || 1, nb, battle_id: entry.battle_id };
  // the tables from the disc's own file (the bank shows the SF3Sync port's: S2 changed some of them)
  S.battle = await api(`/api/orig/${ORIG}/battleinfo/${nb ? nb.base : row}`);
  // a game scene's controls stay off except what an original battle uses: save, build, run, + Enemy
  for (const id of ['btnSave', 'btnCheck', 'btnRun', 'btnAddActor', 'paintTool']) $(id).disabled = false;
  const tmp = $('scenePick').querySelector('option[data-template]'); if (tmp) tmp.remove();
  $('scenePick').value = 'orig:' + key;
  S.config.battle = await api(`/api/orig/${ORIG}/battle/${key}`);
  const medits = await api(`/api/orig/${ORIG}/map/${key}`);   // the row's map edits (the painter: the row's own copy)
  if (Object.keys(medits).length) S.config.map = medits; else delete S.config.map;
  S.origEvents = false; S.origOutline = $('code').value;   // (the game's own story, outlined: read only)
  S.fit = null;
  const sc = await api(`/api/orig/${ORIG}/script/${key}`);
  S.origCanEvents = sc.events;
  // a new battle's own story, or events beside a game battle's own once it has some: the script, editable
  if (sc.events && (nb || sc.script)) await origEventsOn(sc.script || ORIG_SCRIPT_START);
  // the disc's own monsters as the choices (a bank's list shape: spec, id, tag, src, name)
  S.bankMons = { monsters: Object.values((S.monNames || {})[ORIG] || {}).filter((m) => m.name && m.name !== '???' && (m.level || m.hp))
    .map((m) => ({ spec: `${ORIG}:0x${m.id.toString(16).toUpperCase()}`, id: m.id, tag: ORIG, src: m.id, name: m.name }))
    .sort((a, b) => a.name.localeCompare(b.name)) };
  S.dirty = false; localSet('orig.' + ORIG, key); $('cfgOut').textContent = JSON.stringify(S.config, null, 2);
  inspector(); drawMap(); renderBattle();
  status(`original ${ORIG} disc: ${nb ? `new battle ${key} (a copy of row ${nb.base}, ${S.battle.x1}), battle ${nb.battle_id.toString(16)}`
    : `row ${row} (${S.battle.x1}), battle ${(S.orig.battle_id || 0).toString(16)}`}. Click a unit to change it; `
    + 'Save keeps the edits in the disc\'s project, Build disc makes the patched image, Run in game plays it', 'ok');
  origFitSoon(0);
}

// ---- what fits (original discs): the battle as it is being edited against the engine's counts, its sprite sheet and
// its row's memory (original.fit), shown in the Battle tab and used by the unit palette (monsters off the sheet)
let origFitTimer = null, origFitSeq = 0;
function origFitSoon(ms = 900) {
  if (!S.orig) return;
  clearTimeout(origFitTimer);
  origFitTimer = setTimeout(async () => {
    const seq = ++origFitSeq, key = S.orig.key;
    S.fitSig = key + JSON.stringify(S.config.battle || {});
    try {
      const f = await api(`/api/orig/${ORIG}/fit/${key}`, { battle: S.config.battle || {}, script: S.origEvents ? $('code').value : null, map: S.config.map || {} });
      if (seq !== origFitSeq || !S.orig || S.orig.key !== key) return;
      S.fit = f;
    } catch (x) { if (seq === origFitSeq) S.fit = { error: x.message }; }
    renderFit(); syncPalette(true); if (PAINT.tool) renderPaintBar();
  }, ms);
}
// a monster in this battle: 0 its sprite is on the sheet, n the bytes its sprite set takes when loaded, -1 it can't be
// fielded here, undefined not known yet
// a monster's choice in the inspector (original discs): off when it can't be fielded here, marked when its sprites load
function monOpt(x) { return S.orig && monFit(x.id) === -1 ? 'disabled' : ''; }
function monOptWord(x) { if (!S.orig) return ''; const f = monFit(x.id); return f === -1 ? ' (not on this sheet)' : f > 0 ? ` (+${Math.round(f / 1024)} KB sprites)` : ''; }
function monFit(id) { const m = S.fit && S.fit.sprites && S.fit.sprites.monsters; return m ? m[id] : undefined; }
const kbx = (n) => n < 10240 ? `${(n / 1024).toFixed(1)} KB` : `${Math.round(n / 1024)} KB`;
function fitWords(f) {
  if (!f) return '<span class="dim">checking what fits...</span>';
  if (f.error) return `<span class="err">${esc(f.error)}</span>`;
  const sp = f.sprites, u = f.units, m = f.memory, out = [];
  const bar = (used, max, warn) => `<span class="fbar ${used > max ? 'over' : used > warn * max ? 'near' : ''}"><i style="width:${Math.min(100, max ? 100 * used / max : 0)}%"></i></span>`;
  out.push(`<div class="frow" title="The map and sprite sheet come with the row: every battle in it uses them"><b>Map</b> ${esc(f.map || '?')} <b>sheet</b> ${esc(sp.sheet || '?')} (${kbx(sp.sheet_size)})</div>`);
  if (sp.loads) out.push(`<div class="frow" title="Monsters not on the sheet: their sprite sets are loaded beside it (as S3's bonus battles do), ${sp.max_kinds} kinds at most, as much as the game's largest battle sheet leaves">`
    + `<b>Off-sheet monsters</b> ${bar(sp.used, sp.room, 0.8)} ${sp.kinds}/${sp.max_kinds} kinds, ${kbx(sp.used)} of ${kbx(sp.room)}</div>`);
  else out.push(`<div class="frow dim">${sp.mode >= 1 && sp.mode <= 3 ? 'This battle switches fronts: only' : `${ORIG === 'S2' ? 'Scenario 2' : ORIG === 'S1' ? 'Scenario 1' : 'This disc'}'s engine draws`} the monsters on its sheet${sp.mode >= 1 && sp.mode <= 3 ? ' can be fielded' : ''} (the palette greys the others)</div>`);
  out.push(`<div class="frow" title="Each monster on the field has one of the engine's 60 unit records (0x80-0xBB); a table holds 52 slots; the force fields 12 at most"><b>Monster units</b> ${bar(u.monsters, u.max, 0.9)} ${u.monsters}/${u.max}`
    + ` ${u.tables.map((t) => `<span class="dim">table ${t.table}: ${t.slots}/${t.max} slots</span>`).join(' ')} <span class="dim">force places ${u.force}${u.force > 12 ? ' (12 fight)' : ''}</span></div>`);
  if (m.free !== null && m.free !== undefined) {
    const used = m.room - m.free;
    out.push(`<div class="frow" title="The scene's memory (${kbx(m.window)}) above the battle file's own data (${kbx(m.data)}): what the battle adds (a longer warp table, its code: a script, stats, light, weather, the sprite list) and, in a shared row, the other battles' bytes"><b>${f.new ? `Row ${f.key.split('.')[0]} memory` : 'Memory for code'}</b> ${bar(used, m.room, 0.85)} ${kbx(m.free)} free of ${kbx(m.room)}`
      + (f.new ? ` <span class="dim">· ${f.row_battles.length} battle${f.row_battles.length > 1 ? 's' : ''} here; one more with every unit changed takes about ${kbx(m.battle)} (room for ${Math.max(0, Math.floor((m.free - 0x60) / m.battle))})</span>` : '') + '</div>');
  }
  const pt = f.paint;
  if (pt) out.push(pt.edits ? `<div class="frow" title="${esc(paintTitle(pt))}"><b>Map paint</b> ${pt.edits} edits: the row's own map ${esc(pt.file)} (${kbx(pt.edited || pt.size)}) <span class="dim">· ${pt.dir_left} files and ${Math.round(pt.cd_left / 1048576)} MB of CD left</span></div>`
    : `<div class="frow dim" title="${esc(paintTitle(pt))}">Map unpainted: painting it gives this row its own copy (${kbx(pt.size)} on the disc; ${pt.dir_left} files left)</div>`);
  if (f.adds) out.push(`<div class="frow dim">Battle ids left ${f.ids_free} · free rows left ${f.rows_free}${f.new ? ` · <a href="#" id="bShare" title="Another battle on this row's map and sprite sheet: its own units, id, way in, exits and script">another battle in this row...</a>` : ''}</div>`);
  for (const p of f.problems || []) out.push(`<div class="frow err">${esc(p)}</div>`);
  return out.join('');
}
function paintTitle(pt) {                     // who keeps the original map when this row gets its own
  const others = (pt.shared || []).map((r) => `row ${r.row} (${r.file})`);
  return `Painting gives the row its own copy of ${pt.map} (an added file, ${pt.file}); ${others.length ? 'these keep the original: ' + others.join(', ') : 'no other row uses this map'}`;
}
function renderFit() {
  const el = $('origFit'); if (!el) return;
  el.innerHTML = fitWords(S.fit);
  const b = $('bShare'); if (b) b.onclick = (e) => { e.preventDefault(); newBattleDialog(false, true); };
}

// the Script tab made the battle's own events (a new battle's story, or events added beside a game battle's)
async function origEventsOn(text) {
  S.origEvents = true;
  $('code').readOnly = false; document.body.classList.remove('template');
  $('code').value = S.script = text;
  await reparse();
}
// a game battle's events to start from: the game's story still runs (its hooks first), these after it
const ORIG_EVENTS_START = `# Events added to this battle. The game's own story still runs as it always did (its hooks
# come first); these run after it. "The game's story" on the Battle tab shows what it does.
# Name a unit with "Name it in the script" on its slot, then:
#
# on battle start:
#   Leader: ...
# when NAME falls:
#   NAME: ...
# after each action:
#   if round is at least 3:
#     [NAME attacks]
`;
// a new battle's script to start from (its own story: SCENE_EDITOR.md "Battle events")
const ORIG_SCRIPT_START = `# This new battle's own story. Name a unit with "Name it in the script" on its slot, then:
#
# on battle start:
#   Leader: ...
# when NAME falls:
#   NAME: ...
#   [the battle is won]
# on victory:
#   Leader: ...
# on defeat:
#   Leader: ...
`;
// the Battle tab's line on an original disc's battle: edited in place, or a new battle and how the story reaches it
function origWords() {
  const o = S.orig, nb = o.nb;
  const shared = ((S.origList || []).find((q) => q.row === o.row) || {}).shared || [];
  if (!nb) return `The original ${o.disc} disc's row ${o.row} (${esc(S.battle.x1 || '')}), battle ${(o.battle_id || 0).toString(16)}: edited in place`
    + (shared.length ? `. <b>Its file also plays row${shared.length > 1 ? 's' : ''} ${shared.join(', ')}</b> (the disc's own code may swap monsters per row): an edit here changes ${shared.length > 1 ? 'them' : 'it'} too` : '');
  const b = (S.origList || []).find((q) => q.key === o.key) || {};
  const first = o.entry > 1 ? ((S.origList || []).find((q) => q.key === String(o.row)) || {}).new || nb : nb;
  return (o.entry > 1 ? `Battle ${o.entry} of row ${o.row} (the story's warp gives entry ${o.entry}): on the row's map and sprite sheet, a copy of row ${nb.base} (${esc(S.battle.x1 || '')}), battle ${nb.battle_id.toString(16)}`
    : `New battle in row ${o.row}: a copy of row ${nb.base} (${esc(S.battle.x1 || '')}), battle ${nb.battle_id.toString(16)}`)
    + `${first.name ? `, "${esc(first.name)}"` : ''} (its won flag ${(0x380 + nb.battle_id).toString(16)}). The story leads in from scene ${nb.from.scene} ${esc(b.place || '')} exit ${nb.from.exit}`
    + `${nb.after ? ` once flag ${nb.after.toString(16)} is set` : ''} until it is won; won, the force goes on where that exit goes; lost or left: scene ${nb.lost.scene} entry ${nb.lost.entry}.`
    + ` The base battle's story hooks${o.entry > 1 ? ' (the row\'s, set on its first battle)' : ''}: ${first.keep.length ? first.keep.join(', ') + ' kept, the rest off' : 'off'}`
    + `${(S.battle.tables || []).filter((t) => t.table >= 1 && t.table <= 4).length > 1 && !first.keep.includes(6) && !first.keep.includes(8) ? ' (so it plays the force\'s own front only)' : ''}`;
}

// a new battle (original discs): a copy of a battle in a row the game never reaches, led into from a scene's exit until
// it is won (its won flag guards the way in), its exits back to where that exit went (won) or to a scene (lost, left)
// share: one more battle in the open new battle's row (its map and sprite sheet); from a game battle the dialog offers
// the free rows and the rows that hold copies of it already, with what each can still hold
async function newBattleDialog(edit, share) {
  const nb = edit ? S.orig.nb : null, base = nb ? nb.base : share ? S.orig.nb.base : S.orig.row;
  const info = await api(`/api/orig/${ORIG}/newinfo/${base}`);
  const later = nb && S.orig.entry > 1;                     // a row's later battle: the row's hooks and name are its first's
  const shares = share ? info.share.filter((s) => s.row === S.orig.row) : info.share || [];
  const roomy = (s) => s.free !== null && s.free >= (s.battle || 0) + 0x60;
  if (!nb && !info.ids.length) return modal(`<p>No battle id is left for a new battle: each battle needs its own (its won flag is 380 + its id), and the ${ORIG} has ${info.ids_all} no scenario's battle uses. Delete a new battle to free one.</p>`);
  if (!nb && !share && !info.free.length && !shares.some(roomy)) return modal(`<p>Every free row has a new battle already, and the rows that hold copies of this battle are full. Delete one, or make a battle like another of the disc's (its own map).</p>`);
  const place = (s) => `${s.row} ${esc(s.place || '')} (${esc((s.file || '').replace('.BIN', ''))})`;
  const from = nb ? nb.from : info.into || { scene: info.scenes[0].row, exit: 0 }, lost = nb && !nb.lost_auto ? nb.lost : null;
  const hooks = info.story_hooks.filter((k) => info.hooks[k]);
  const per = info.battle || 0x400, fitN = (free) => Math.max(0, Math.floor((free - 0x60) / per));
  const sp = info.sprites || {};
  // what a battle like this can be, before any work on it: the map and sheet it keeps, the monsters it can field, the
  // memory a row of them has, the ids and rows left
  const can = `<div class="nbfit"><b>What a battle like this can be</b>
      <div>Its map is the base's (${esc(info.map || '?')}) and so is its sprite sheet (${esc(sp.sheet || '?')}, ${kbx(sp.sheet_size || 0)}): units can be moved, swapped, added and given orders, the map itself stays.
        ${sp.loads ? `Monsters not on the sheet can be fielded too: up to ${sp.max_kinds} kinds, ${kbx(sp.room)} of sprites beside the sheet.` : `Only the monsters on the sheet can be fielded (${ORIG === 'S2' ? 'Scenario 2\'s' : ORIG === 'S1' ? 'Scenario 1\'s' : 'this disc\'s'} engine loads no more${sp.mode >= 1 && sp.mode <= 3 ? '; this battle switches fronts' : ''}).`}</div>
      <div>The scene's memory above this battle's data: ${kbx(info.room)}. One row holds its battles side by side: about ${fitN(info.room)} like this one with every unit changed (${kbx(per)} each), fewer with scripts, stats, light or weather (their code).</div>
      <div>Battle ids left: ${info.ids.length} (each battle needs one) · free rows left: ${info.free.length} (a row: one map).</div></div>`;
  const whereBox = nb ? '' : `<div class="bhead">where</div>${share ? '' : info.free.map((r, k) => `<label title="A row of its own: this map and sprite sheet, ${kbx(info.room)} for its battles"><input type="radio" name="nbWhere" value="row:${r.row}" ${k === 0 && !share ? 'checked' : ''}> row ${place(r)}: a row of its own <span class="dim">(room for about ${fitN(info.room)})</span></label>`).join('')}
      ${shares.map((s, k) => `<label title="${s.problems.length ? esc(s.problems[0]) : `Beside the row's ${s.battles} battle${s.battles > 1 ? 's' : ''}: the same map and sprite sheet, its own units, id, way in, exits and script`}"><input type="radio" name="nbWhere" value="share:${s.row}" ${roomy(s) ? '' : 'disabled'} ${(share || !info.free.length) && k === 0 && roomy(s) ? 'checked' : ''}> beside the ${s.battles} battle${s.battles > 1 ? 's' : ''} in row ${s.row} <span class="dim">(${s.free === null ? 'doesn\'t build: ' + esc(s.problems[0] || '') : `${kbx(s.free)} free: room for about ${fitN(s.free)}`})</span></label>`).join('')}
      <span class="dim">battle id ${info.ids[0].toString(16)} · it starts from ${share ? 'this battle\'s units and edits' : 'this battle\'s units and your edits to them'}</span>`;
  modal(`<div class="newbattle"><b>${nb ? (later ? `Battle ${S.orig.entry} of row ${S.orig.row}` : `New battle in row ${S.orig.row}`) : share ? `Another battle in row ${S.orig.row}` : `A new battle like row ${base} (${esc(S.battle.x1 || '')})`}</b>
    <p class="dim">A copy of the battle in a row the game never reaches, with its own battle id. The story leads into it from a
      scene's exit until it is won; won, the force goes on where that exit went.${share || later ? ' Battles sharing a row are told apart by the entry number the story\'s warp gives.' : ''}</p>
    ${nb ? '' : can}${whereBox}
    <div class="bhead">the way in</div>
    <label>from scene <select id="nbScene">${info.scenes.map((s) => `<option value="${s.row}" ${s.row === from.scene ? 'selected' : ''} ${s.way_in[0] ? '' : 'disabled'} title="${esc(s.way_in[1])}">${place(s)}${s.way_in[0] ? (s.way_in[1] === 'checked in the game' ? '' : '  (not checked)') : '  (can\'t: ' + esc(s.way_in[1]) + ')'}</option>`).join('')}</select></label>
    <label>its exit <select id="nbExit"></select></label>
    <label title="A story flag (hex): until it is set the exit leads where it always did, then into the battle. A battle's won flag (380 + its id) makes it 'after that battle'. Empty: from the start of the game">not before story flag <input id="nbAfter" value="${nb && nb.after ? nb.after.toString(16) : ''}" placeholder="from the start" style="width:8em"></label>
    <span class="dim">The exit's own story turns (a pending event or battle on it) still come first.${(share || later) ? ' Another battle of the row on the same exit: give its won flag here so this one comes after it.' : ''}</span>
    ${share || later ? '' : `<label title="The place a save made during this battle shows in the file list (the row's battles share it). Empty: the base battle's">place name <input id="nbName" value="${esc(nb && nb.name || '')}" placeholder="as the base battle's" maxlength="24" style="width:16em"></label>`}
    <div class="bhead">lost or left (Egress)</div>
    <label title="Led in from a battle's exit: where that battle's own defeat goes, so it isn't fought again"><input type="radio" name="nbLost" value="back" ${lost ? '' : 'checked'}> back to the scene it came from</label>
    <label><input type="radio" name="nbLost" value="set" ${lost ? 'checked' : ''}> scene <input id="nbLostScene" type="number" value="${lost ? lost.scene : ''}" style="width:5em">
      entry <input id="nbLostEntry" type="number" value="${lost ? lost.entry : ''}" style="width:4em"></label>
    ${share || later ? '<div class="dim">The base battle\'s story hooks and the place name are the row\'s (set on its first battle).</div>' : `<div class="bhead">the base battle's story <span class="dim">(ticked: kept; the rest are off: no talk, cutscenes or story flags from them${info.share.length ? '; the row\'s other battles keep the same' : ''})</span></div>
    ${info.fronts > 1 ? `<span class="dim">This battle has ${info.fronts} fronts, and hooks 6 and 8 move the force between them: with both off the copy plays the force's own front only (the other fronts' monsters stay off the field). Keeping them brings their talk and recruits too.</span>` : ''}
    ${hooks.map((k) => `<label class="nbhook"><input type="checkbox" data-hook="${k}" ${nb && nb.keep.includes(k) ? 'checked' : ''}> <b>${k}</b> ${esc(info.hooks[k])}</label>`).join('')
      || '<span class="dim">none: the base battle has no story hooks</span>'}`}
    </div>`, async () => {
    const after = $('nbAfter').value.trim().replace(/^0x/i, '');
    if (after && !/^[0-9a-f]{1,3}$/i.test(after)) { status('"not before story flag" takes a flag number in hex (e.g. 3d7)', 'err'); return false; }
    const body = { from: { scene: +$('nbScene').value, exit: +$('nbExit').value }, after: after ? parseInt(after, 16) : 0, lost: null };
    if ($('nbName')) body.name = $('nbName').value.trim();
    if (!(share || later)) body.keep = [...document.querySelectorAll('[data-hook]')].filter((c) => c.checked).map((c) => +c.dataset.hook);
    if (document.querySelector('[name=nbLost]:checked').value === 'set') body.lost = { scene: +$('nbLostScene').value, entry: +$('nbLostEntry').value };
    try {
      if (nb) { await api(`/api/orig/${ORIG}/new/${S.orig.key}`, body); await loadOrig(S.orig.key); }
      else {
        const w = (document.querySelector('[name=nbWhere]:checked') || {}).value;
        if (!w) { status('pick where the battle goes', 'err'); return false; }
        const [kind, row] = w.split(':');
        const made = await api(`/api/orig/${ORIG}/new`, Object.assign(body, { row: +row, base, share: kind === 'share', copy: S.orig.key }));
        S.dirty = false; await loadOrig(made.key);
      }
      status(nb ? 'saved the new battle\'s way in' : 'new battle made: edit its units, then Run in game', 'ok');
    } catch (x) { status(x.message, 'err'); return false; }
  }, nb ? 'Save' : 'Make it');
  const fillExits = async () => {
    const ex = await api(`/api/orig/${ORIG}/exits/${$('nbScene').value}`), by = new Map();
    for (const w of ex) { if (!by.has(w.exit)) by.set(w.exit, []); by.get(w.exit).push(w); }
    const to = (w) => `${w.scene} ${esc(w.place || '')} (${esc((w.file || '?').replace('.BIN', ''))}) entry ${w.entry}${w.guard !== 0xFFF ? ` while flag ${w.guard.toString(16)} is clear` : ''}`;
    $('nbExit').innerHTML = [...by].map(([e, ws]) => `<option value="${e}" ${e === from.exit && +$('nbScene').value === from.scene ? 'selected' : ''}>exit ${e}: to ${ws.map(to).join('; then ')}</option>`).join('')
      || '<option value="">no exits</option>';
  };
  $('nbScene').onchange = fillExits; await fillExits();
}
async function deleteNewBattle() {
  const others = ((S.fit && S.fit.row_battles) || []).filter((b) => b.key !== S.orig.key);
  const what = S.orig.entry > 1 ? `battle ${S.orig.key} (the row's other battles stay)`
    : `the new battle in row ${S.orig.row}${others.length ? ` and the row's ${others.length} other battle${others.length > 1 ? 's' : ''} (${others.map((b) => b.key).join(', ')})` : ''}`;
  if (!confirm(`Delete ${what} and the edits? (The disc's own scenes and battles are not touched.)`)) return;
  await api(`/api/orig/${ORIG}/new/${S.orig.key}`, { delete: true });
  const next = S.orig.entry > 1 ? String(S.orig.row) : String(S.orig.nb.base);
  S.dirty = false; localSet('orig.' + ORIG, next); await loadOrig(next);
  status('deleted', 'ok');
}

async function loadScenes(pick) {
  if (ORIG) return loadOrig(pick);
  S.scenes = await api('/api/scenes');
  if (!S.bankNames) { S.bankNames = {}; for (const b of await api('/api/banks')) S.bankNames[b.bank] = b.name; }
  const sel = $('scenePick');
  sel.innerHTML = '';
  const banks = [...new Set(S.scenes.map((s) => s.bank || 0))].sort((a, b) => scenRank(a) - scenRank(b));
  for (const b of banks) {                            // grouped by bank: Scenario 1, 2, 3, the Premium Disc, mixed banks
    const g = document.createElement('optgroup'); g.label = bankLabel(b);
    for (const s of S.scenes.filter((x) => (x.bank || 0) === b)) {
      const o = document.createElement('option');
      o.value = s.name;
      o.textContent = `${s.name}  (${bankTag(s.bank || 0)} scene ${s.scene}, ${s.battle ? 'battle' : 'room'} ${s.bank >= 4 ? bankTag(s.room_bank) + ' ' : ''}${s.base})${s.script || s.battle ? '' : '  [C only]'}`;
      g.appendChild(o);
    }
    sel.appendChild(g);
  }
  const gg = document.createElement('optgroup'); gg.label = "The game's own scenes";
  const go = document.createElement('option'); go.value = '__game'; go.textContent = 'Open a scene of Scenario 1, 2, 3 or the Premium Disc (read only)...';
  gg.appendChild(go); sel.appendChild(gg);
  const param = new URLSearchParams(location.search).get('scene');
  const game = !pick && new URLSearchParams(location.search).get('game');   // ?game=bank.row: a game scene, read only
  if (game) { const [gb, gr] = game.split('.').map(Number); await openTemplate(gb, gr).catch((e) => status(e.message, 'err')); return; }
  const want = pick || (param && S.scenes.some((s) => s.name === param) ? param : null) || localGet('scene') || (S.scenes.find((s) => s.script) || S.scenes[0] || {}).name;
  if (want) { sel.value = want; await openScene(want); }
}

async function openScene(name) {
  if (S.dirty && !confirm(`Discard unsaved changes to ${S.name}?`)) { $('scenePick').value = S.name; return false; }
  status('loading ' + name + ' ...');
  const sc = await api('/api/scene/' + name);
  setTemplateUI(null);
  S.name = name; S.config = sc.config; S.sel = -1; S.t = 0; S.playing = false; S.orig = null;
  localSet('scene', name);
  S.script = sc.script !== null ? sc.script
    : `# ${name} has no script.sfs: its events are C (${Object.keys(sc.sources).join(', ')}).\n# Anything written here is added to it.\n`;
  $('code').value = S.script;
  S.bank = parseNum(S.config.bank || 0); S.roomBank = roomBankOf(S.config);
  S.base = await api(`/api/base/${S.roomBank}/${S.config.base}`);
  S.battle = null; S.selSlot = null; S.bankMons = null; S.selChest = null;
  $('btnAddActor').textContent = S.config.battle ? '+ Enemy' : '+ Actor';
  $('btnAddBarrel').style.display = S.config.battle ? '' : 'none';
  if (!S.items) S.items = await api('/api/items').catch(() => []);
  S.flags = await api('/api/flags/' + S.bank).catch(() => ({ used: {}, next: 0xE00 }));
  S.assume = {};                                // this scene's assume box and run force as last left (this browser)
  try {
    const kept = JSON.parse(localGet('assume.' + name) || 'null');
    if (kept) { S.assume = kept.a || {}; for (const [f, v] of Object.entries(kept.f || {})) S.flags[f] = v; }
  } catch (e) { /* none kept */ }
  if ($('gParty')) $('gParty').value = localGet('party.' + name) || '';
  if (S.config.battle) {                        // a mixed bank's battle: the base battle's slots, the bank's monsters
    S.battle = await api(`/api/battle/${S.roomBank}/${S.config.base}`);
    S.bankMons = await api(`/api/mixbank/${S.bank}/report`);
    await loadMonNames();
    if (S.bankMons.error) status('bank monsters: ' + S.bankMons.error, 'err');
    if (sc.script === null) {
      S.script = '# a battle scene: its enemies are set on the map. Its events (Help):\n#   on battle start:  /  after each action:  /  when NAME falls:  /  on victory:  /  on defeat:\n'
        + '# A unit gets a name with  cast NAME = unit 0x80  (click a monster slot: "Name it in the script").\n';
      $('code').value = S.script;
    }
  }
  S.leader = S.base.leader; if ($('leaderPick').options.length) $('leaderPick').value = S.leader;
  S.npcFaces = {}; for (const a of S.base.actors) if (a.code > 59 && a.face != null) S.npcFaces[a.code] = a.face;
  fillEntries();
  S.map = await loadSceneMap();
  await loadMapImages();
  S.dirty = false;
  renderHighlight();
  await reparse();
  fitMap();
  inspector(); renderPaintBar(); histReset();
  status(`${name}: ${bankLabel(S.bank)} scene ${S.config.scene} on ${S.bank >= 4 ? BANKS[S.roomBank] + ' ' : ''}row ${S.config.base} (${S.base.x1})`
         + (S.battle ? ` - battle ${S.battle.battle_id.toString(16)}; click a monster slot to replace its monster` : ''));
  return true;
}

// the scene's map: its row "mpd" override (a file id, or 'bankN:row'), else its room's
function loadSceneMap() {
  const ov = S.config.row && S.config.row.mpd;
  return ov !== undefined && ov !== null && ov !== '' ? api('/api/mapref?ref=' + encodeURIComponent(ov)) : api(`/api/map/${S.roomBank}/${S.config.base}`);
}

// arrival points: the scene's own (scene.json "entries", world units) when it has them, else its room's
const ownEntries = () => Array.isArray(S.config.entries);
function syncEntries() {
  if (!ownEntries()) return;
  S.base.entries = S.config.entries.map((e) => ({ id: parseNum(e.id), x: parseNum(e.x) / UNIT - 0.5, y: parseNum(e.y || 0),
    z: parseNum(e.z) / UNIT - 0.5, angle: parseNum(e.angle || 0), cam: parseNum(e.cam || 0), own: true }));
}

function fillEntries() {
  syncEntries();
  const sel = $('entryPick');
  sel.innerHTML = '';
  for (const e of S.base.entries) {
    const o = document.createElement('option'); o.value = e.id; o.textContent = e.id; sel.appendChild(o);
  }
  const has1 = S.base.entries.find((e) => e.id === 1);
  S.entry = has1 ? 1 : (S.base.entries[0] || {}).id;
  if (S.entry !== undefined) sel.value = S.entry;
}

function loadMapImages() {
  S.imgs = {};
  $('mapNote').textContent = '';
  if (!S.map || !S.map.available) {
    $('mapNote').textContent = 'No map render yet' + (S.map && S.map.reason ? ': ' + S.map.reason : '') + ' (cell grid shown).';
    return Promise.resolve();
  }
  const jobs = Object.entries(S.map.images).map(([k, url]) => new Promise((res) => {
    const im = new Image(); im.onload = () => { S.imgs[k] = im; res(); }; im.onerror = res; im.src = url;
  }));
  return Promise.all(jobs);
}

// ------------------------------------------------------------------------------------------------
// parse (server side: tools/scenes/screenplay.py) -> problems, generated C, messages, timeline

let parseTimer = null;
function scheduleParse() { clearTimeout(parseTimer); parseTimer = setTimeout(reparse, 250); }

async function reparse() {
  try {
    S.parse = await api('/api/parse', { name: S.name, config: S.config, script: $('code').value });
  } catch (e) { status('parse failed: ' + e.message, 'err'); return; }
  const p = S.parse;
  $('parseInfo').textContent = `${p.events.length} events, ${p.messages.length} messages` +
    (p.errors.length ? `, ${p.errors.length} errors` : '') + (p.warnings.length ? `, ${p.warnings.length} warnings` : '');
  problems();
  renderHighlight();
  gutter();
  $('cOut').textContent = p.c;
  $('msgOut').innerHTML = p.messages.map((m) => {
    const pages = []; let cur = [];
    for (const l of m.lines.concat([''])) { if (l) cur.push(l); else if (cur.length) { pages.push(cur); cur = []; } }
    return `<div class="msg"><b>MSG_${esc(m.label)}</b>${pages.map((pg) => `<div class="page">${esc(pg.join('\n'))}</div>`).join('')}</div>`;
  }).join('') || '<span class="dim">No messages.</span>';
  $('cfgOut').textContent = JSON.stringify(S.config, null, 2);
  renderSettings();
  renderRead(); renderTown();
  // events
  const ep = $('evPick'); const keep = S.ev;
  ep.innerHTML = '';
  for (const e of p.events) {
    const o = document.createElement('option'); o.value = e.name;
    o.textContent = e.kind === 'on_enter' ? 'on enter' : e.kind === 'talk' ? `talk to ${e.actor ? e.actor.name : '?'}` : `event ${e.name}`;
    ep.appendChild(o);
  }
  S.ev = p.events.find((e) => e.name === keep) ? keep : (p.events[0] || {}).name;
  if (S.ev) ep.value = S.ev;
  assumeBoxes();
  const ins = inScene().join(',');                     // the palette's "in this scene" group changed
  if (ins !== S.castShown) { S.castShown = ins; renderCast(); }
  rebuildSchedule();
}

function problems() {
  const p = S.parse; const box = $('problems');
  const rows = p.errors.map((e) => ['e', e]).concat(p.warnings.map((w) => ['w', w]))
    .sort((a, b) => a[1].line - b[1].line);
  box.innerHTML = rows.length ? rows.map(([k, e]) => `<div class="${k}" data-line="${e.line}">line ${e.line}: ${esc(e.message)}</div>`).join('')
    : '<div class="ok">No problems.</div>';
  for (const d of box.querySelectorAll('[data-line]')) d.onclick = () => goLine(+d.dataset.line);
}

// ------------------------------------------------------------------------------------------------
// the Read tab: the script as a screenplay, each line with the speaker's portrait on the left and the directions
// in italics between the lines (stage, camera, story: each can be hidden). A game scene (read only) has only its
// outline, written as comments (server template_info): its lines and engine calls are read from those.

// a line as written, its values shown by name (the message window shows the same)
function shownText(l) {
  const lead = (S.castById[S.leader] || { name: 'Leader' }).name;
  return l.replace(/\{pause\}/gi, '').replace(/\{leader\}/gi, lead).replace(/\{[0-9A-Fa-f]{4}\}/g, '')
    .replace(/\{(?:item|class|spell|number|place)\s+([^}]*)\}/gi, '$1').replace(/\{([^}]*)\}/g, '$1');
}
// a line's pages ('' between them), each page's window lines run on
function readPages(lines) {
  const pages = []; let cur = [];
  for (const l of lines.concat([''])) { if (l) cur.push(shownText(l).trim()); else if (cur.length) { pages.push(cur.join(' ')); cur = []; } }
  return pages;
}
const READ_STORY = new Set(['flag', 'counter', 'gold', 'give', 'give_to', 'take', 'depot', 'join', 'leave', 'goto', 'heal',
  'complete_save', 'battle_end', 'hp', 'stat', 'status', 'ai_mode', 'arrive', 'shop', 'forge', 'room_event', 'room_music', 'sound']);
const readKind = (s) => (/^(camera_|rig_)/.test(s.op) || s.op === 'screen_tint' ? 'cam' : READ_STORY.has(s.op) ? 'story' : 'stage');
const sentence = (t) => { t = t.trim(); t = t.charAt(0).toUpperCase() + t.slice(1); return /[.!?)]$/.test(t) ? t : t + '.'; };
const readOn = (k) => $('read_' + k).checked;

function readFace(url, name) {
  return url ? `<div class="rface" style="background-image:url('${esc(url)}')"></div>`
    : `<div class="rface none">${esc(/^actor \d+$/i.test(name || '') ? '?' : (name || '?').slice(0, 1).toUpperCase())}</div>`;
}
function readSay(line, url, name, note, pages, narrator, npc) {
  const p = npc == null ? {} : npcOf(npc);                 // a proposed name (scenes/npc_names_proposed.json), not the
  const prop = p.proposed && p.name && name.startsWith(p.name) ? p.proposed : null;   // scene's own speaker tag
  const who = npc == null ? esc(name)
    : `<span class="rname${prop ? ' prop' : ''}" data-npc="${npc}" title="${prop ? `Proposed name (from the ${esc(prop)}). ` : ''}Click to name this person (sprite 0x${npc.toString(16).toUpperCase()}): every scene showing this sprite uses the name">${esc(name)}</span>`;
  return `<div class="rsay${narrator ? ' narr' : ''}" data-line="${line}">${narrator ? '<div class="rface empty"></div>' : readFace(url, name)}`
    + `<div class="rbody"><div class="rwho">${who}${note ? ` <span class="dim">(${esc(note)})</span>` : ''}</div>`
    + pages.map((p) => `<p>${esc(p)}</p>`).join('') + '</div></div>';
}
const readDir = (line, text, cls) => `<div class="rdir ${cls}" data-line="${line}">${esc(text)}</div>`;
const readBlock = (line, head, inner) => (inner ? `<div class="rcond" data-line="${line}">${esc(head)}</div><div class="rblk">${inner}</div>` : '');

// a block header as written ("if not flag F_DEMO:"), read aloud
function readHead(n) {
  let t = (($('code').value.split('\n')[n - 1]) || '').trim().replace(/:\s*$/, '');
  const m = /^if\s+(not\s+)?flag\s+(\S+)$/i.exec(t);
  if (m) t = `if ${m[2]} is ${m[1] ? 'not ' : ''}set`;
  return t.charAt(0).toUpperCase() + t.slice(1) + ':';
}

function readSteps(steps) {
  let h = '';
  for (const s of steps) {
    if (s.op === 'say') {
      const who = s.who;
      if (who && who.kind === 'caption') {
        h += `<div class="rcap" data-line="${s.line}"><div class="rwho">Caption, ${esc(s.caption.pos === 'at' ? 'at ' + s.caption.xy.join(',') : s.caption.pos)}</div>`
          + readPages(s.shown || s.text).map((p) => `<p>${esc(p)}</p>`).join('') + '</div>';
        continue;
      }
      const narr = !who || who.kind === 'none';
      const name = narr ? 'Narrator' : who.kind === 'leader' ? (S.castById[S.leader] || { name: 'Leader' }).name : who.name;
      h += readSay(s.line, narr ? null : speakerFace(s), name, s.offstage ? 'offstage' : '', readPages(s.shown || s.text), narr);
    } else if (s.op === 'if') {
      h += readBlock(s.line, readHead(s.line), readSteps(s.then));
      if (s.else && s.else.length) h += readBlock(s.line, 'Otherwise:', readSteps(s.else));
    } else if (s.op === 'ask') {
      h += readDir(s.line, '(Yes or No: the player answers)', 'ask');
      h += readBlock(s.line, 'If Yes:', readSteps(s.yes)) + readBlock(s.line, 'If No:', readSteps(s.no));
    } else if (s.op === 'together') {
      const inner = readSteps(s.steps);
      if (inner) h += `<div class="rtog" data-line="${s.line}"><div class="rtag">at the same time</div>${inner}</div>`;
    } else if (s.op === 'c') {
      if (readOn('code')) h += `<div class="rcode" data-line="${s.line}">${esc(s.code)}</div>`;
    } else if (s.op === 'call') {
      if (readOn('story')) h += readDir(s.line, `(runs event ${s.event})`, 'story');
    } else if (s.op === 'stop') {
      h += readDir(s.line, '(the event ends here)', 'story');
    } else if (s.text != null) {
      const k = readKind(s); if (!readOn(k)) continue;
      const w = /^wait\s+(\d+)$/i.exec(s.text.trim());
      h += readDir(s.line, w ? `(a pause, ${(+w[1] / 60).toFixed(1).replace(/\.0$/, '')} s)` : sentence(s.text), k);
    }
  }
  return h;
}

// a game line's codes read aloud (tools/text/x5lib.py): 0x10 the leader's name, 0x11 P character P - 1's name, 0x12-0x1C
// a value the event fills in; 0x01, 0x02, 0x1E end a page; format codes and their parameter words are dropped
const CODE_PARAMS = { 0x08: 1, 0x09: 1, 0x0A: 1, 0x0B: 1, 0x0C: 1, 0x0E: 2, 0x0F: 1, 0x11: 1, 0x1C: 2 };
const CODE_VALUES = { 0x12: 'a unit', 0x13: 'a class', 0x14: 'an item', 0x15: 'a spell', 0x16: 'a number', 0x17: 'a place',
  0x18: 'a special', 0x19: 'a friendship level', 0x1A: 'a value', 0x1C: 'a number' };
function gameText(t) {
  const lead = (S.castById[S.leader] || { name: 'Leader' }).name;
  const pages = ['']; let skip = 0, name = false;
  for (const p of t.split(/(\{[0-9A-Fa-f]{4}\})/)) {
    const m = /^\{([0-9A-Fa-f]{4})\}$/.exec(p);
    if (!m) { pages[pages.length - 1] += p; continue; }
    const c = parseInt(m[1], 16);
    if (name) { name = false; const e = S.castById[c - 1]; pages[pages.length - 1] += e ? e.name : `character ${c - 1}`; continue; }
    if (skip) { skip--; continue; }
    if (c === 0x11) name = true;
    else if (c === 0x10) pages[pages.length - 1] += lead;
    else if (c === 1 || c === 2 || c === 0x1E) pages.push('');
    else {
      if (CODE_VALUES[c]) pages[pages.length - 1] += `(${CODE_VALUES[c]})`;
      skip = CODE_PARAMS[c] || 0;
    }
  }
  // the outline writes the window's line breaks as " / "
  return pages.map((x) => x.replace(/\s+\/(?=\s)/g, ' ').replace(/\s+/g, ' ').trim()).filter(Boolean);
}

// a game scene's engine call as a direction in the screenplay's words (docs/SCENE_API.md): [kind, text], or null (code
// only). Actors by name (0-59 the characters, 61 and up the room's people), positions as cells (16.16 map units, 32 a cell)
// a game scene's actors by id as the outline reaches them: the room's people (ids 61 up, from its header) until an
// event places its own (server template_info actor_tables: cutscene_start clears and places codes above 59 as 61, 62
// ...; actors_add places them from the next free id); names from npc (scenes/npc_names.json, the roster's faces)
const RD = { amap: {} };
// the people an event starts with: the room's (its header table), or, when the scene's on-enter event places its own
// cast (cutscene_start), that cast: the game clears the room's people then, and its other events see the new ids
// (S1 X1MARO2: actor 61 is Tristus from on enter's table, not the room table's first person)
function actorReset(title) {
  if (RD.enter && !/^on enter/.test(title || '')) { RD.amap = Object.assign({}, RD.enter); return; }
  RD.amap = {}; for (const a of (S.base && S.base.actors) || []) if (a.id > 59) RD.amap[a.id] = a.code;
}
function actorTable(l) {
  const m = /^(cutscene_start|actors_add)\((0x[0-9A-Fa-f]+)\)/.exec(l); if (!m) return;
  const codes = ((S.template && S.template.actor_tables) || {})[m[2]] || [];
  if (m[1] === 'cutscene_start') RD.amap = {};
  let next = 61;
  for (const c of codes) if (c > 59) { while (RD.amap[next] !== undefined) next++; RD.amap[next++] = c; }
}
const npcOf = (code) => ((S.template && S.template.npc) || {})[code] || {};
function actorName(id) {
  if (id <= 59 && S.castById[id]) return S.castById[id].name;
  if (id === 60) return (S.castById[S.leader] || { name: 'Leader' }).name;   // the scenario's leader
  const code = RD.amap[id];
  const tag = code !== undefined && RD.tagged && RD.tagged[`${id}:${code}`];
  if (tag) return tag;                                  // the scene's own text names this person
  if (code !== undefined && id < 0x80) {                // people sharing a sprite are numbered: "Soldier 1", "Soldier 2"
    const same = Object.keys(RD.amap).map(Number).filter((k) => RD.amap[k] === code).sort((a, b) => a - b);
    const base = npcOf(code).name || `NPC 0x${code.toString(16).toUpperCase()}`;
    return same.length > 1 ? `${base} ${same.indexOf(id) + 1}` : base;
  }
  if (id >= 0x80 && S.battle) {                        // a battle unit: its monster
    const u = battleUnits().find((x) => x.unit === id);
    const mon = u && ((S.monNames || {})[S.battle.tag] || {})[u.sl.id];
    if (mon) return mon.name;
  }
  return `actor ${id}`;
}

function outlineDir(l) {
  const m = /^([A-Za-z_]\w*)\((.*)\)$/.exec(l); if (!m) return null;
  const a = m[2] ? m[2].split(/\s*,\s*/) : [], f = m[1];
  const who = (v) => { const n = parseNum(v); return isNaN(n) ? v : actorName(n); };
  // a 16.16 value as the outline writes it: "848.0" (already divided), 0x4500000 (raw, when it has a fraction or is
  // large), or a small raw integer
  const fix = (v) => (/^-?0x/i.test(v) ? (parseInt(v, 16) | 0) / 65536 : /\./.test(v) ? parseFloat(v) : (parseInt(v, 10) || 0) / 65536);
  const cell = (v) => { const x = fix(v); return isNaN(x) || x < 0 ? '?' : String(Math.round((x / 32 - 0.5) * 2) / 2); };
  const dir = (v) => ['north', 'northeast', 'east', 'southeast', 'south', 'southwest', 'west', 'northwest'][Math.round((parseNum(v) & 0xFFFF) / 0x2000) & 7];
  const deg = (v) => `${Math.round(fix(v))}`;
  switch (f) {
    case 'actor_walk_to': return ['stage', `${who(a[0])} walks to ${cell(a[1])},${cell(a[2])}`];
    case 'actor_set_pos': return parseNum(a[1]) === 0x10000000 || a[1] === '4096.0' ? ['stage', `${who(a[0])} leaves the scene`]
      : ['stage', `${who(a[0])} appears at ${cell(a[1])},${cell(a[2])}`];
    case 'actor_turn_toward': return ['stage', `${who(a[0])} turns to ${who(a[1])}`];
    case 'actors_face_each_other': return ['stage', `${who(a[0])} and ${who(a[1])} face each other`];
    case 'actor_turn_to': return ['stage', `${who(a[0])} faces ${dir(a[1])}`];
    case 'actor_boing': return ['stage', `${who(a[0])} jolts`];
    case 'actor_hop': return ['stage', `${who(a[0])} hops`];
    case 'actor_emote': return ['stage', `${who(a[0])} emotes ${EMOTE_NAMES[parseNum(a[1]) & 15] || 'surprise'}`];
    case 'camera_follow': return ['cam', `camera ${parseNum(a[1]) ? 'follows' : 'snaps to'} ${who(a[0])}`];
    case 'camera_move': return ['cam', `camera pans to ${a[0] === '-1' ? '(same)' : cell(a[0])},${a[2] === '-1' ? '(same)' : cell(a[2])}`];   // -1 keeps one
    case 'camera_yaw_to': return ['cam', `camera turns to ${deg(a[0])}`];
    case 'camera_rotate': return fix(a[1]) ? ['cam', `camera turns ${deg(a[1])}`] : fix(a[0]) ? ['cam', `camera tilts ${deg(a[0])}`] : null;
    case 'camera_shake': return ['cam', parseNum(a[1]) ? 'camera shakes' : 'camera stops shaking'];
    case 'fade_in': return ['cam', 'fade in'];
    case 'fade_to_black': return ['cam', 'fade to black'];
    case 'fade_color': return ['cam', `screen tints ${a.join(',')}`];
    case 'flag_set': return ['story', `set flag ${a[0]}`];
    case 'flag_clear': return ['story', `clear flag ${a[0]}`];
    case 'join_force': return ['story', `${who(a[0])} joins the force`];
    case 'give_item': return ['story', `give item ${a[1]} to ${who(a[0])}`];
    case 'depot_add': return ['story', `send item ${a[0]} to storage`];
    case 'force_heal': return ['story', 'heal the force'];
    case 'set_class': return ['story', `${who(a[0])} becomes class ${a[1]}`];
    case 'ask_yes_no': return ['ask', '(Yes or No: the player answers)'];
    default: return null;
  }
}

// a game scene's outline: "# == title  (address)" heads an event, "#    Name: "text"" is a line, the rest engine calls
const SPEAKER_TAG = /^([A-Z][\w'.-]*(?: [A-Z][\w'.-]*){0,2}):\s*(.*)$/;   // "Margaret: ..." at a line's start
const OUTLINE_HEAD = /^#\s==\s(.*?)(?:\s+\(([0-9A-F]{8})\))?\s*$/;

// the scene-wide part of reading an outline's people: RD.enter, the cast on-enter leaves (its first cutscene_start
// table, RD.enterTable; branches aren't followed, and the first is right in S1 X1MARO2 and S2 X1GURABI), and RD.tagged,
// the people the game's own text names ("Margaret: I'm relieved..."): that actor, while showing that sprite, goes by
// the name for the whole scene
function outlinePrepass(lines) {
  RD.enter = null; RD.enterTable = null; RD.tagged = {};
  let ev = null, cast = null;
  for (const raw of lines) {
    const m = OUTLINE_HEAD.exec(raw);
    if (m) { if (ev) break; if (/^on enter/.test(m[1])) { ev = m[1]; actorReset(ev); } continue; }
    const b = ev && /^#\s{4}(.*)$/.exec(raw); if (!b) continue;
    const l = b[1].trim();
    const c = /^cutscene_start\((0x[0-9A-Fa-f]+)\)/.exec(l);
    if (c) { if (cast) break; cast = c[1]; }
    actorTable(l);
  }
  if (cast && S.base && S.base.field) { RD.enter = Object.assign({}, RD.amap); RD.enterTable = cast; }   // a room's (battles have no people)
  actorReset('on enter');
  for (const raw of lines) {
    const m = OUTLINE_HEAD.exec(raw);
    if (m) { if (!/^(sub_|code at)/.test(m[1])) actorReset(m[1]); continue; }
    const b = /^#\s{4}(.*)$/.exec(raw); if (!b) continue;
    const l = b[1].trim(); actorTable(l);
    const d = /^actor (\d+):\s+"(.*)"$/.exec(l); if (!d || RD.amap[+d[1]] === undefined) continue;
    const lab = SPEAKER_TAG.exec(gameText(d[2])[0] || '');
    if (lab) RD.tagged[`${d[1]}:${RD.amap[+d[1]]}`] = lab[1];
  }
}

// an outline as events: [{title, addr, line, body: [{n, l}]}] (n: the script line, 1-based)
function outlineEvents(text) {
  const evs = []; let cur = null;
  text.split('\n').forEach((raw, i) => {
    const m = OUTLINE_HEAD.exec(raw);
    if (m) { cur = { title: m[1], addr: m[2] || null, line: i + 1, body: [] }; evs.push(cur); return; }
    const b = cur && /^#\s{4}(.*)$/.exec(raw); if (b) cur.body.push({ n: i + 1, l: b[1].trim() });
  });
  return evs;
}
// the town's events: what the player starts and can repeat (talking to someone, examining a spot), and the talk
// handlers the room's talk tables point at (server template_info talk_tables; often "code at" events)
const TOWN_EV = /^(talk to actor \d+|examine spot \d+)(\s+\(.*\))?$/;   // (the outline may add the row's condition)
const talkHandlers = () => new Set(((S.template && S.template.talk_tables) || []).flatMap((t) => t.rows.filter((r) => r.handler).map((r) => r.handler)));
const isTownEv = (e, hs) => TOWN_EV.test(e.title) || (!!e.addr && !/^sub_/.test(e.title) && hs.has(e.addr));
// the town's events and the subs only they call (by address, and the town events' titles): the Read tab leaves them out
function townOnlySubs(evs) {
  const hs = talkHandlers();
  const subs = {}; for (const e of evs) if (/^sub_/.test(e.title) && e.addr) subs[e.addr] = e;
  const reach = (roots) => {
    const seen = new Set(), todo = [...roots];
    while (todo.length) for (const { l } of todo.pop().body) {
      const c = /^call sub_([0-9A-F]{8})$/.exec(l);
      if (c && subs[c[1]] && !seen.has(c[1])) { seen.add(c[1]); todo.push(subs[c[1]]); }
    }
    return seen;
  };
  const town = reach(evs.filter((e) => isTownEv(e, hs)));
  const story = reach(evs.filter((e) => !isTownEv(e, hs) && !/^sub_/.test(e.title)));
  const out = new Set([...town].filter((a) => !story.has(a)));
  for (const e of evs) if (isTownEv(e, hs) && e.addr) out.add(e.addr);
  return out;
}
function readOutline(text) {
  let h = '', face = null, open = false, head = '', body = '';
  const flush = () => { if (head && (body || readOn('code'))) h += head + (body || '<div class="dim rdir">(no lines)</div>'); head = body = ''; };
  const lines = text.split('\n');
  const talkFace = (name) => {
    const low = name.toLowerCase();
    const e = S.cast.find((x) => x.id <= 59 && x.name.toLowerCase() === low);
    if (e) return e.talk ? e.talkimg[Math.min(S.tierSel[e.id] || 0, e.talkimg.length - 1)] || null : null;
    const b = S.base && S.base.actors.find((a) => (a.label || '').toLowerCase() === low);
    if (b && b.face != null) return faceUrl(b.face);
    return face != null ? faceUrl(face) : null;          // the portrait the event opened last
  };
  outlinePrepass(lines);
  // the talks and examine spots (and the subs only they call) are the Town tab's; the "town" box shows them here too
  const hide = readOn('town') ? null : townOnlySubs(outlineEvents(text));
  let hidden = false;
  actorReset('on enter');
  lines.forEach((raw, i) => {
    const n = i + 1;
    const m = /^#\s==\s(.*?)(?:\s+\(([0-9A-F]{8})\))?\s*$/.exec(raw);
    if (m) {
      flush(); face = null; open = true;
      hidden = !!hide && (TOWN_EV.test(m[1]) || (!!m[2] && hide.has(m[2]) && !/^on enter/.test(m[1])));
      head = hidden ? '' : `<div class="rhead" data-line="${n}">${esc(m[1])}</div>`;
      if (!/^(sub_|code at)/.test(m[1])) actorReset(m[1]);     // an event of its own starts with the room's people
      return;
    }
    const b = open && /^#\s{4}(.*)$/.exec(raw); if (!b) return;
    const l = b[1].trim();
    if (/^->\s+in a script:|^MSG = /.test(l)) return;
    actorTable(l);
    if (hidden) return;
    const f = /^portrait_open_face\((0x[0-9A-Fa-f]+|\d+)/.exec(l); if (f) face = parseNum(f[1]);
    const d = /^([^:"()]+?):\s+(?:"(.*)"|\((message[^)]*)\))$/.exec(l);
    if (d) {
      let who = d[1], npc = null, url;
      const narr = who === 'Narrator';
      const pages = d[2] != null ? gameText(d[2]) : [`(${d[3]})`];
      const am = /^actor (\d+)$/.exec(who);
      if (am) {                                          // an actor by id: named through the scene's tables
        const id = +am[1], code = RD.amap[id];
        who = actorName(id);
        if (code !== undefined && id < 0x80) { npc = code; const fc = npcOf(code).face; if (fc != null) url = faceUrl(fc); }
      }
      const lab = SPEAKER_TAG.exec(pages[0] || '');
      if (lab && (npc != null || /^(actor \d+|NPC 0x[0-9A-F]+(?: \d+)?)$/.test(who))) { who = lab[1]; pages[0] = lab[2]; }   // named in the text itself
      if (url === undefined) url = narr ? null : talkFace(who);
      body += readSay(n, url, who, '', pages.filter(Boolean), narr, npc); return;
    }
    const dr = outlineDir(l);
    if (dr && (dr[0] === 'ask' || readOn(dr[0]))) body += readDir(n, sentence(dr[1]), dr[0]);
    else if (!dr && readOn('code')) body += readDir(n, l, 'call');
  });
  flush();
  return h;
}

function renderRead() {
  if (!$('rtab-read').classList.contains('on') || !S.parse) return;
  let h = '';
  if (S.template) h = readOutline($('code').value) || '<span class="dim">The outline has no events.</span>';
  else {
    const src = $('code').value.split('\n');
    for (const e of S.parse.events) {
      const head = (src[e.line - 1] || '').trim().replace(/:\s*$/, '');
      h += `<div class="rhead" data-line="${e.line}">${esc(head.charAt(0).toUpperCase() + head.slice(1))}</div>` + (readSteps(e.body) || '<div class="dim rdir">(nothing shown)</div>');
    }
    if (!h) h = '<span class="dim">No events yet: a script starts with on enter:, talk to NAME:, or an event.</span>';
  }
  const box = $('readOut'); const keep = box.scrollTop;
  box.innerHTML = h; box.scrollTop = keep;
  for (const d of box.querySelectorAll('[data-line]')) d.onclick = () => { document.querySelector('[data-rtab="script"]').click(); goLine(+d.dataset.line); };
  for (const d of box.querySelectorAll('[data-npc]')) d.onclick = (e) => {   // name a person (scenes/npc_names.json)
    e.stopPropagation();
    const code = +d.dataset.npc, cur = npcOf(code).name || '';
    modal(`<h3>Name this person</h3><p class="dim">Sprite 0x${code.toString(16).toUpperCase()} in ${esc(bankLabel(S.template.bank))}: `
      + `every room and cutscene showing it gets the name (empty: back to the sprite number).</p><input id="npcName" style="width:100%" value="${esc(cur)}">`,
      async () => {
        S.template.npc = await api('/api/npcname', { bank: S.template.bank, code, name: $('npcName').value });
        renderRead(); status('saved in scenes/npc_names.json');
      }, 'Save');
    setTimeout(() => $('npcName').focus(), 0);
  };
}

// ---- the Town tab: a game room's townspeople and its standard, repeatable interactions (shops, church, HQ, forge,
// save, signs and bookcases), the talks and examine spots the player starts and can repeat; the Read tab keeps the
// story. Townspeople have no names (they're the town's "mobile bookcases"): a sprite, a cell and what they say
// the modules a scene loads for a service (SCENE_API.md "Overlays"), by the file ids of the bank's own disc (a ported
// bank's scenes load by their source disc's ids: tools/scenes/outline.py PORT_OVL_FILES)
const TOWN_FILES_BY_BANK = {
  0: { 0x1D8: 'shop', 0x1D9: 'church', 0x1DA: 'HQ advisor or bookcase', 0x1DB: 'party screen', 0x1DC: 'blacksmith', 0x1DE: 'save', 0x300: 'HQ advisor or bookcase' },
  1: { 0x15D: 'shop', 0x15E: 'church', 0x15F: 'party screen', 0x161: 'save' },
  2: { 0x174: 'shop', 0x175: 'church', 0x176: 'HQ advisor or bookcase', 0x177: 'party screen', 0x179: 'save' },
  3: { 0x19B: 'shop', 0x19C: 'church', 0x19D: 'HQ advisor or bookcase', 0x19E: 'party screen', 0x19F: 'blacksmith', 0x1A1: 'save' } };
const townFiles = () => TOWN_FILES_BY_BANK[S.template ? S.template.bank : 0] || TOWN_FILES_BY_BANK[0];
// one town event as items, its subs followed (each once): flag tests and sets, the message choices (MSG = id: the outline
// doesn't follow branches, so each of a run of them is one story state's line), lines, services
function townItems(ev, subs, amap) {
  const items = [], seen = new Set();
  RD.amap = Object.assign({}, amap);
  const walk = (e, depth) => {
    for (const { n, l } of e.body) {
      if (/^->\s+in a script:/.test(l)) continue;
      actorTable(l);
      let m = /^call sub_([0-9A-F]{8})$/.exec(l);
      if (m) { if (subs[m[1]] && !seen.has(m[1]) && depth < 6) { seen.add(m[1]); walk(subs[m[1]], depth + 1); } continue; }
      if ((m = /^MSG = 0x([0-9A-F]+)$/.exec(l))) { items.push({ k: 'msg', n, id: parseInt(m[1], 16) }); continue; }
      if ((m = /^flag_(test|set|clear)\((0x[0-9A-F]+|\d+)\)/.exec(l))) { items.push({ k: 'flag', n, how: m[1], f: parseNum(m[2]) }); continue; }
      if ((m = /^(weapon_shop|item_shop)\((.*)\)$/.exec(l))) {
        const a = m[2].split(/\s*,\s*/);
        items.push({ k: 'svc', n, what: m[1] === 'weapon_shop' ? 'Weapon shop' : 'Item shop', shop: a[1], keeper: parseNum(a[0]), greet: parseNum(a[2]), code: RD.amap[parseNum(a[0])] });
        continue;
      }
      if ((m = /^blacksmith\((.*)\)$/.exec(l))) { items.push({ k: 'svc', n, what: 'Blacksmith', greet: parseNum(m[1]) }); continue; }
      if (/^hq_advisor_menu\(/.test(l)) { items.push({ k: 'svc', n, what: 'HQ advisor or bookcase menu' }); continue; }
      if (/^party_screen/.test(l)) { items.push({ k: 'svc', n, what: 'Party screen (reserves)' }); continue; }
      if (/^church_/.test(l)) { items.push({ k: 'svc', n, what: 'Church', call: l.replace(/\(.*$/, '') }); continue; }
      if ((m = /^file_load(?:_wait)?\((0x[0-9A-F]+)/.exec(l)) && townFiles()[parseNum(m[1])]) { items.push({ k: 'svc', n, what: 'loads ' + townFiles()[parseNum(m[1])], quiet: true }); continue; }
      const d = /^([^:"()]+?):\s+(?:"(.*)"|\((message[^)]*)\))$/.exec(l);
      if (d) {
        const am = /^actor (\d+)$/.exec(d[1]);
        items.push({ k: 'say', n, who: am ? +am[1] : d[1], code: am ? RD.amap[+am[1]] : undefined, text: d[2], raw: d[3] });
      }
    }
  };
  walk(ev, 0);
  // one church, party screen or HQ menu an event: its calls together (a church counter makes a dozen)
  const out = [], one = {}, saves = items.some((it) => it.k === 'svc' && it.what === 'loads save');
  for (const it of items) {
    if (it.k === 'svc' && /^(Church|Party|HQ)/.test(it.what)) {
      if (one[it.what]) { if (it.call && !one[it.what].calls.includes(it.call)) one[it.what].calls.push(it.call); continue; }
      one[it.what] = it; it.calls = it.call ? [it.call] : []; it.saves = saves;
    }
    out.push(it);
  }
  return out;
}
// the items as HTML: flag tests as chips, each say with every message a run of MSG = gives it (msg, msg + 1 ... for
// the says after the run), the speaker shown when it isn't the person themself
function townLines(items, self) {
  const msgs = (S.template && S.template.messages) || {};
  let h = '', run = [], said = 0, prevMsg = false;
  const fl = (f) => '0x' + f.toString(16).toUpperCase();
  for (const it of items) {
    if (it.k === 'msg') { if (!prevMsg) { run = []; said = 0; } run.push(it.id); prevMsg = true; continue; }
    prevMsg = false;
    if (it.k === 'flag') {
      h += `<span class="tflag ${it.how}" data-line="${it.n}" title="${it.how === 'test' ? 'The game tests this flag here: the lines below can depend on it' : it.how === 'set' ? 'Sets the flag' : 'Clears the flag'}">${it.how === 'test' ? 'if flag' : it.how === 'set' ? 'set flag' : 'clear flag'} ${fl(it.f)}</span>`;
      continue;
    }
    if (it.k === 'svc') { if (!it.quiet) h += `<div class="tsvc" data-line="${it.n}">${esc(townSvcText(it))}</div>`; continue; }
    if (it.k !== 'say') continue;
    let who = typeof it.who === 'number' ? (it.who === self ? '' : actorName(it.who)) : it.who;
    const alts = run.length ? run.map((id) => ({ id: id + said, t: msgs[id + said] })) : [{ id: null, t: it.text }];
    said++;
    const texts = alts.map((a) => {
      let pages = a.t != null ? gameText(a.t) : [a.id != null ? `(message 0x${a.id.toString(16).toUpperCase()})` : `(${it.raw || 'message ?'})`];
      const lab = SPEAKER_TAG.exec(pages[0] || '');
      if (lab) { pages = [lab[2]].concat(pages.slice(1)); if (!who) who = lab[1]; }   // the game's own speaker tag
      return `<li data-line="${it.n}"${a.id != null ? ` title="message 0x${a.id.toString(16).toUpperCase()}"` : ''}>${pages.filter(Boolean).map(esc).join('<br>')}</li>`;
    });
    h += `<div class="tsay">${who ? `<b>${esc(who)}:</b> ` : ''}${alts.length > 1 ? `<span class="dim">one of, by story state:</span>` : ''}<ul>${texts.join('')}</ul></div>`;
  }
  return h;
}
function townSvcText(it) {
  const msgs = (S.template && S.template.messages) || {};
  let t = it.what;
  if (it.shop != null) t += ` ${parseNum(it.shop)}`;
  if (it.keeper != null) t += `, keeper ${it.code !== undefined ? townLabel(it.code) : 'actor ' + it.keeper}`;
  if (it.what === 'Church') {                      // what the counter offers, as far as its calls tell (X024)
    const f = [];
    if ((it.calls || []).some((c) => /promote/.test(c))) f.push('promotion');
    if (it.saves) f.push('save');
    if (f.length) t += ` (${f.join(', ')})`;
  }
  if (it.greet != null && msgs[it.greet]) t += `: "${gameText(msgs[it.greet]).join(' ')}"`;
  return t;
}
// a townsperson's label: the sprite, and a name only when one was set or proposed
const townLabel = (code) => { const nm = npcOf(code).name; return `0x${code.toString(16).toUpperCase()}${nm ? ' ' + nm : ''}`; };

function renderTown() {
  if (!$('rtab-town').classList.contains('on')) return;
  const box = $('townOut');
  if (!S.template || S.template.battle || !S.base || !S.base.field) {
    box.innerHTML = '<span class="dim">Open a game room (Game scenes) to see its townspeople and its shops, church, HQ, '
      + 'forge, save point, signs and bookcases: the talks and examine spots the player starts and can repeat.</span>';
    return;
  }
  const text = $('code').value, lines = text.split('\n'), evs = outlineEvents(text);
  outlinePrepass(lines);
  const subs = {}, byAddr = {};
  for (const e of evs) { if (e.addr) byAddr[e.addr] = e; if (/^sub_/.test(e.title) && e.addr) subs[e.addr] = e; }
  // who stands in the room: the room's people (its header table), and, when on enter places a cast of its own, that
  // cast (its table's cells). The header's talk table goes with the room's people; tables an event switches to
  // (set_talk) with the cast on enter leaves, if any (S1 X1MARO2: the room table's 61 is a maid, the cast's Tristus)
  const people = {}, room = {}, cast = {};
  const add = (p, to) => { const k = `${p.id}:${p.code}`; to[p.id] = people[k] || (people[k] = Object.assign(p, { talks: [] })); };
  for (const a of S.base.actors) if (a.id > 59) add({ id: a.id, code: a.code, x: a.x, z: a.z }, room);
  if (RD.enter) {
    let id = 61;
    for (const p of ((S.template.actor_places || {})[RD.enterTable] || [])) if (p.code > 59) add({ id: id++, code: p.code, x: p.x, z: p.z, cast: true }, cast);
  }
  const person = (id, header) => (header ? room[id] : cast[id] || room[id])
    || people[`${id}:x`] || (people[`${id}:x`] = { id, code: id <= 59 ? id : undefined, talks: [], notInRoom: true });
  actorReset('talk');
  const start = Object.assign({}, RD.amap);
  // where each talk table comes in: the header's at the start; set_talk ones by the events that switch to them, with
  // the flags those events test before (inns, bars and HQs keep one table per story stage)
  const setters = {};
  for (const e of evs) {
    let tests = [];
    for (const { n, l } of e.body) {
      const f = /^flag_test\((0x[0-9A-F]+|\d+)\)/.exec(l); if (f) tests.push(parseNum(f[1]));
      const m = /^set_talk\((0x[0-9A-F]+)\)/.exec(l);
      if (m) (setters[parseNum(m[1])] = setters[parseNum(m[1])] || []).push({ title: e.title, line: n, tests: tests.slice() });
    }
  }
  const fl = (f) => '0x' + (f & 0xFFF).toString(16).toUpperCase();
  const cond = (c) => (c === 0xFFFF ? '' : `<span class="tflag" title="The game takes the table's first row whose condition holds (X008 0x060563E4)">${c & 0x1000 ? 'while flag ' + fl(c) + ' is set' : 'while flag ' + fl(c) + ' is clear'}</span>`);
  const tableHead = (t) => {
    if (t.source === 'header') return 'the room\'s talk table';
    const by = setters[parseNum(t.addr)] || [];
    return `talk table ${t.addr}` + (by.length ? ', switched to by ' + by.map((s) => `${s.title}${s.tests.length ? ' after testing ' + [...new Set(s.tests)].map(fl).join(', ') : ''}`).join('; ') : '');
  };
  const msgs = S.template.messages || {};
  const handled = new Set();
  for (const t of S.template.talk_tables || []) for (const r of t.rows) {
    const p = person(r.actor, t.source === 'header');
    if (r.handler) handled.add(r.handler);
    p.talks.push({ t, r });
  }
  const spots = [], svcs = [], hs = talkHandlers();
  const itemsOf = {};
  const items = (e) => itemsOf[e.addr || e.line] || (itemsOf[e.addr || e.line] = townItems(e, subs, start));
  for (const e of evs) {
    if (!isTownEv(e, hs)) continue;
    for (const it of items(e)) if (it.k === 'svc' && !it.quiet) svcs.push({ it, from: e.title, line: e.line });
    const t = /^talk to actor (\d+)(?:\s+\(.*\))?$/.exec(e.title);
    if (t && !handled.has(e.addr)) person(+t[1], true).talks.push({ e });    // a talk the tables didn't show
    else if (!t && TOWN_EV.test(e.title)) spots.push(e);
  }
  // services the room reaches only through pointers (churches run theirs from tasks): where the outline finds them
  for (const e of evs) {
    if (isTownEv(e, hs) || /^sub_/.test(e.title)) continue;
    for (const it of items(e)) if (it.k === 'svc' && !it.quiet && !svcs.some((s) => s.it.what === it.what && s.it.shop === it.shop)) svcs.push({ it, from: e.title, line: e.line });
  }
  const keeps = {};                                    // keeper code -> the shops they keep
  for (const s of svcs) if (s.it.code !== undefined) (keeps[s.it.code] = keeps[s.it.code] || []).push(`${s.it.what} ${parseNum(s.it.shop)} (${s.from})`);
  const bank = S.template.bank, row = S.template.row;
  const cell = (p) => (p.x == null ? '' : `${Math.round(p.x * 2) / 2},${Math.round(p.z * 2) / 2}`);
  const talkHtml = (p, k, done) => {
    if (k.e) return `<div class="tev" data-line="${k.e.line}">${townLines(items(k.e), p.id) || '<span class="dim">(no lines the outline can read)</span>'}</div>`;
    const { r } = k;
    let body;
    if (r.msg != null) body = `<div class="tsay"><ul><li title="message 0x${r.msg.toString(16).toUpperCase()}">${gameText(msgs[r.msg] || `(message 0x${r.msg.toString(16).toUpperCase()})`).filter(Boolean).map(esc).join('<br>')}</li></ul></div>`;
    else if (done.has(r.handler)) body = '<span class="dim">the same talk as above</span>';
    else {
      done.add(r.handler);
      const e = byAddr[r.handler];
      body = e ? `<div data-line="${e.line}">${townLines(items(e), p.id) || '<span class="dim">(no lines the outline can read)</span>'}</div>` : `<span class="dim">handler 0x${r.handler} (not in the outline)</span>`;
    }
    return `<div class="tev">${cond(r.cond)}${body}</div>`;
  };
  const list = Object.values(people).sort((a, b) => (a.id > 59) - (b.id > 59) || a.id - b.id);
  const force = list.filter((p) => p.id <= 59).length;
  let h = '';
  for (const p of list) {
    if (p === list[0] && force) h += `<div class="castgroup">Force members here (${force})</div>`;
    if (p.id > 59 && (p === list[0] || list[list.indexOf(p) - 1].id <= 59)) h += `<div class="castgroup">Townspeople (${list.length - force})</div>`;
    const face = p.code !== undefined ? (p.code <= 59 ? null : npcOf(p.code).face) : null;
    const byTable = new Map();
    for (const k of p.talks) { const key = k.t ? k.t.addr : 'event'; if (!byTable.has(key)) byTable.set(key, []); byTable.get(key).push(k); }
    let talks = '';
    const done = new Set();
    for (const [key, ks] of byTable) {
      talks += (byTable.size > 1 || key !== 'event' && ks[0].t.source !== 'header' ? `<div class="ttable">${esc(key === 'event' ? 'its talk event' : tableHead(ks[0].t))}</div>` : '')
        + ks.map((k) => talkHtml(p, k, done)).join('');
    }
    h += `<div class="tperson"><div class="tpics">`
      + (p.code !== undefined && p.code > 59 ? `<img class="tsprite" src="/npcsprite/${bank}/${row}/${p.code.toString(16).toUpperCase()}.png" alt="" onerror="this.style.visibility='hidden'">` : '')
      + (p.code !== undefined && p.code <= 59 && S.castById[p.code] ? `<img class="tface" src="${esc(S.castById[p.code].img[0])}" alt="">` : '')
      + (face != null ? `<img class="tface" src="${esc(faceUrl(face))}" alt="">` : '') + `</div><div class="tbody">`
      + `<div class="twho">${p.code === undefined ? `actor ${p.id}` : p.code <= 59 ? esc(actorName(p.code)) : esc(townLabel(p.code))}`
      + ` <span class="dim">actor ${p.id}${cell(p) ? ', at ' + cell(p) : ''}${p.cast ? ', placed by on enter' : ''}${p.notInRoom && p.id > 59 ? ', not in the room\'s table' : ''}</span></div>`
      + (keeps[p.code] ? `<div class="tsvc">keeps the ${esc(keeps[p.code].join(', '))}</div>` : '')
      + (talks || '<div class="dim">no talk: says nothing, or is talked to through the story\'s events</div>')
      + `</div></div>`;
  }
  h += `<div class="castgroup">Services (${svcs.length})</div>`;
  h += svcs.length ? svcs.map((s) => `<div class="tsvcrow" data-line="${s.it.n}"><b>${esc(townSvcText(s.it))}</b> <span class="dim">from ${esc(s.from)}</span></div>`).join('')
    : '<div class="dim">no shop, church, HQ menu, forge or save the outline can find</div>';
  h += `<div class="castgroup">Examine spots (${spots.length})</div>`;
  h += spots.length ? spots.map((e) => `<div class="tspot"><div class="twho" data-line="${e.line}">${esc(e.title)}</div>${townLines(items(e), -1) || '<span class="dim">(nothing the outline can read)</span>'}</div>`).join('')
    : '<div class="dim">none</div>';
  const keep = box.scrollTop;
  box.innerHTML = h; box.scrollTop = keep;
  for (const d of box.querySelectorAll('[data-line]')) d.onclick = (ev) => { ev.stopPropagation(); document.querySelector('[data-rtab="script"]').click(); goLine(+d.dataset.line); };
}

// what the preview assumes for the script's conditions (the timeline bar's "assume" box): flags (S.flags), and
// S.assume[key] for the rest. A condition's key and its default when nothing is assumed:
// in the force yes, in the reserve no, has an item no, a unit alive yes, a $ condition yes, a counter 0
function testKey(t) {
  return { flag: `flag:${t.flag}`, force: `force:${t.who}`, reserve: `reserve:${t.who}`, has: `has:${t.who}:${t.item}`,
    alive: `alive:${t.who}`, counter: `counter:${t.flag}`, c: `c:${t.text}`, round: 'round', hp: `hp:${t.text}`, at: `at:${t.text}` }[t.kind];
}
const TEST_DEFAULT = { force: true, reserve: false, has: false, alive: true, c: true, counter: 0, round: 1, hp: true, at: false };
function testLabel(t) {
  return { flag: `${t.name} set`, force: `${t.name} in the force`, reserve: `${t.name} in the reserve`,
    has: `${t.name} has ${t.item_name}`, alive: `${t.name} alive`, counter: `${t.name} =`, c: `$ ${t.text}`, round: 'round', hp: t.text, at: t.text }[t.kind];
}
// the facts at the start of the event, changed by the event's own steps as the preview plays them
function assumedEnv() {
  const env = {};
  for (const [k, v] of Object.entries(S.flags || {})) if (/^\d+$/.test(k)) env['flag:' + k] = !!v;
  Object.assign(env, S.assume || {});
  return env;
}
function testHolds(t, env) {
  if (!t) return true;
  const k = testKey(t); const v = k in env ? env[k] : (t.kind === 'flag' ? false : TEST_DEFAULT[t.kind]);
  if (t.kind === 'counter' || t.kind === 'round') {
    const n = +v || 0;
    return { '==': n === t.value, '!=': n !== t.value, '>=': n >= t.value, '<=': n <= t.value, '>': n > t.value, '<': n < t.value }[t.cmp];
  }
  return !!v !== !!t.neg;
}
function stepChanges(s, env) {              // a step that changes a fact a later condition may ask about
  const who = (a) => (a ? (a.kind === 'leader' ? 'LEADER' : a.kind === 'scene' && a.sprite != null ? String(a.sprite) : String(a.value)) : 'LEADER');
  if (s.op === 'flag') env['flag:' + s.flag] = !!s.set;
  else if (s.op === 'counter') {
    const k = 'counter:' + s.flag, cur = +(env[k] || 0);
    env[k] = 'value' in s ? s.value : Math.max(0, Math.min(255, cur + s.add));
  } else if (s.op === 'join') env['force:' + (s.chr || who(s.a))] = true;
  else if (s.op === 'leave') env['force:' + s.chr] = false;
  else if (s.op === 'give_to') env[`has:${s.chr}:${s.item}`] = true;
  else if (s.op === 'take') env[`has:${s.chr}:${s.item}`] = false;
}
function scriptTests() {                   // the conditions the script asks, by key
  const tests = new Map();
  const walk = (steps) => { for (const s of steps) {
    if (s.op === 'if' && s.test && testKey(s.test)) tests.set(testKey(s.test), s.test);
    for (const k of ['then', 'else', 'yes', 'no', 'steps']) if (s[k]) walk(s[k]);
  } };
  for (const e of (S.parse && S.parse.events) || []) walk(e.body);
  return tests;
}
// Run in game as assumed: the flags, counters, force and reserve membership and items the script asks about,
// as the assume box has them (server Preview.apply_setup writes them before the warp)
function runSetup() {
  const env = assumedEnv(), out = { flags: {}, counters: {}, force: {}, reserve: {}, items: {} };
  for (const [k, t] of scriptTests()) {
    const v = k in env ? env[k] : (t.kind === 'flag' ? false : TEST_DEFAULT[t.kind]);
    if (t.kind === 'flag') out.flags[t.flag] = !!v;
    else if (t.kind === 'counter') out.counters[t.flag] = +v || 0;
    else if (t.kind === 'force' || t.kind === 'reserve') out[t.kind][t.who] = !!v;
    else if (t.kind === 'has') out.items[`${t.who}:${t.item}`] = !!v;
  }
  return out;
}
// the flags and counters the script tests or sets, by id: their names for the Game tab's live line
function runWatch() {
  const out = { flags: {}, counters: {} }, defs = (S.parse && S.parse.defines) || {}, ctr = (S.parse && S.parse.counters) || {};
  const flagName = (f) => Object.keys(defs).find((k) => defs[k] === f) || '0x' + f.toString(16).toUpperCase();
  const ctrName = (f) => Object.keys(ctr).find((k) => ctr[k] === f) || '0x' + f.toString(16).toUpperCase();
  for (const [, t] of scriptTests()) {
    if (t.kind === 'flag' && t.flag != null) out.flags[t.flag] = flagName(t.flag);
    if (t.kind === 'counter') out.counters[t.flag] = ctrName(t.flag);
  }
  const walk = (steps) => { for (const s of steps) {
    if (s.op === 'flag' && s.flag != null) out.flags[s.flag] = flagName(s.flag);
    if (s.op === 'counter') out.counters[s.flag] = ctrName(s.flag);
    for (const k of ['then', 'else', 'yes', 'no', 'steps']) if (s[k]) walk(s[k]);
  } };
  for (const e of (S.parse && S.parse.events) || []) walk(e.body);
  return out;
}
function keepAssume() {                     // the assume box, per scene, in this browser
  const f = {};
  for (const [k, v] of Object.entries(S.flags || {})) if (/^\d+$/.test(k)) f[k] = !!v;
  localSet('assume.' + S.name, JSON.stringify({ a: S.assume || {}, f }));
}
function assumeBoxes() {
  const tests = scriptTests();
  const box = $('flagBox'); box.innerHTML = '';
  if (!tests.size) return;
  S.assume = S.assume || {};
  const lab = document.createElement('span'); lab.textContent = 'assume: ';
  lab.title = 'What the preview takes as true when the event starts (steps in the event, such as [set flag] or [add 1 to C], change it as it plays)';
  box.appendChild(lab);
  for (const [k, t] of tests) {
    const l = document.createElement('label');
    if (t.kind === 'counter' || t.kind === 'round') {
      l.innerHTML = `${esc(testLabel(t))} <input type="number" min="0" max="255" style="width:46px" value="${+(k in S.assume ? S.assume[k] : TEST_DEFAULT[t.kind])}">`;
      l.querySelector('input').onchange = (ev) => { S.assume[k] = +ev.target.value || 0; keepAssume(); rebuildSchedule(); };
    } else {
      const on = t.kind === 'flag' ? !!S.flags[t.flag] : (k in S.assume ? !!S.assume[k] : TEST_DEFAULT[t.kind]);
      l.innerHTML = `<input type="checkbox" ${on ? 'checked' : ''}> ${esc(testLabel(t))}`;
      l.querySelector('input').onchange = (ev) => {
        if (t.kind === 'flag') S.flags[t.flag] = ev.target.checked; else S.assume[k] = ev.target.checked;
        keepAssume(); rebuildSchedule();
      };
    }
    box.appendChild(l);
  }
}

// ------------------------------------------------------------------------------------------------
// the script editor: highlighting under a transparent textarea

function esc(s) { return String(s).replace(/[&<>"]/g, (c) => ({ '&': '&amp;', '<': '&lt;', '>': '&gt;', '"': '&quot;' })[c]); }

function hlText(t) { return esc(t).replace(/\{[^}]*\}/g, (m) => `<span class="t-code">${m}</span>`); }

function hlLine(line) {
  const m0 = line.match(/^(\s*)(.*)$/); const ind = m0[1]; const st = m0[2];
  if (!st) return '';
  if (st.startsWith('#')) return `${ind}<span class="t-com">${esc(st)}</span>`;
  if (!ind && /^(on enter|talk to .+|event \w+)\s*:\s*$/.test(st)) return `<span class="t-head">${esc(st)}</span>`;
  if (!ind && /^(define|cast)\b/.test(st)) return `<span class="t-def">${esc(st)}</span>`;
  if (st.startsWith('[')) return `${ind}<span class="t-dir">${esc(st)}</span>`;
  if (st.startsWith('$')) return `${ind}<span class="t-c">${esc(st)}</span>`;
  const w = st.split(/[\s:]/)[0].toLowerCase();
  if (KW.has(w)) return `${ind}<span class="t-kw">${esc(st)}</span>`;
  const m = st.match(/^([A-Za-z#][\w' #.-]*?)(\s*\([^)]*\))?\s*:(.*)$/);
  if (m) return `${ind}<span class="t-who">${esc(m[1])}${esc(m[2] || '')}:</span>${hlText(m[3])}`;
  return ind + hlText(st);
}

function renderHighlight() {
  const text = $('code').value;
  const errs = new Set(((S.parse && S.parse.errors) || []).map((e) => e.line));
  const cur = caretLine();
  $('hl').innerHTML = text.split('\n').map((l, i) => {
    const h = hlLine(l) || ' ';
    const cls = errs.has(i + 1) ? 'l-err' : (i + 1 === cur ? 'l-cur' : '');
    return cls ? `<span class="${cls}" style="display:inline-block;min-width:100%">${h}</span>` : h;
  }).join('\n') + '\n';
  syncScroll();
}

function gutter() {
  const n = $('code').value.split('\n').length;
  const errs = new Set(((S.parse && S.parse.errors) || []).map((e) => e.line));
  const warns = new Set(((S.parse && S.parse.warnings) || []).map((e) => e.line));
  const cur = caretLine();
  let h = '';
  for (let i = 1; i <= n; i++) {
    const c = errs.has(i) ? 'e' : warns.has(i) ? 'w' : i === cur ? 'cur' : '';
    h += (c ? `<span class="${c}">${i}</span>` : i) + '\n';
  }
  $('gutter').innerHTML = h;
  lineLinks();
  syncScroll();
}

function syncScroll() {
  const c = $('code');
  $('hl').scrollTop = c.scrollTop; $('hl').scrollLeft = c.scrollLeft; $('gutter').scrollTop = c.scrollTop;
  if ($('lineLinks')) $('lineLinks').scrollTop = c.scrollTop;
}

// the shortcut column right of the script: per line, a link to what it names (a go-to's scene in a new tab, a
// cell on the map, the flag list, a battle unit's slot, the room's events)
function lineLinkFor(t) {
  let m = /go to scene\s+(0x[0-9a-f]+|\d+)/i.exec(t);
  if (m) {
    let sc = parseNum(m[1]), b = S.bank || 0, via = '';
    if (sc >= 0x1C0) {                                 // a portal (campaign.json): where it leads, in its bank
      const pt = (S.portals || [])[sc - 0x1C0];
      if (!pt) return `<a href="/campaign" target="_blank" title="portal 0x${sc.toString(16).toUpperCase()}: the campaign map">portal</a>`;
      via = `portal 0x${sc.toString(16).toUpperCase()}: bank ${pt.bank} scene ${pt.scene} entry ${pt.entry}${pt.note ? ' (' + pt.note + ')' : ''}. `;
      b = +pt.bank; sc = +pt.scene;
    }
    const own = S.scenes.find((s) => (s.bank || 0) === b && +s.scene === sc);
    if (via) {
      const href = own ? `/?scene=${encodeURIComponent(own.name)}` : b < 4 ? `/?game=${b}.${sc}` : '/campaign';
      return `<a href="${href}" target="_blank" title="${esc(via)}Opens in a new tab">&rarr; ${own ? esc(own.name) : `bank ${b} ${sc}`}</a>`;
    }
    if (own) return `<a href="/?scene=${encodeURIComponent(own.name)}" target="_blank" title="scenes/${esc(own.name)} in a new tab">&rarr; ${esc(own.name)}</a>`;
    if (b < 4) return `<a href="/?game=${b}.${sc}" target="_blank" title="this bank's scene ${sc} of the game, read only, in a new tab">&rarr; game ${sc}</a>`;
    return `<span class="dim" title="no scene of this bank has number ${sc}">? ${sc}</span>`;
  }
  if (/\[room event /i.test(t)) return '<a data-room="1" title="the base room\'s own events (Room...)">room events</a>';
  m = /^\s*cast\s+\w+\s*=\s*unit\s+(0x[0-9a-f]+|\d+)/i.exec(t);
  if (m && S.battle) return `<a data-unit="${parseNum(m[1])}" title="select its slot on the map">unit 0x${parseNum(m[1]).toString(16).toUpperCase()}</a>`;
  m = /\bflag\s+([A-Za-z_]\w*|0x[0-9a-f]+)/i.exec(t);
  if (m) return `<a data-flag="${esc(m[1])}" title="the Flags list: what uses ${esc(m[1])}">flag ${esc(m[1].slice(0, 9))}</a>`;
  if (!/^\s*Caption/i.test(t)) {
    m = /\[[^\]]*?(-?\d+(?:\.5)?)\s*,\s*(-?\d+(?:\.5)?)/.exec(t);
    if (m) return `<a data-cell="${m[1]},${m[2]}" title="mark the cell on the map">cell ${m[1]},${m[2]}</a>`;
  }
  return '';
}
api('/api/portals').then((p) => { S.portals = p; if (S.name) lineLinks(); }).catch(() => { /* no campaign.json */ });
function lineLinks() {
  const box = $('lineLinks'); if (!box) return;
  box.innerHTML = $('code').value.split('\n').map((l) => lineLinkFor(l) || ' ').join('\n') + '\n';
  box.scrollTop = $('code').scrollTop;
}
$('lineLinks').onclick = (e) => {
  const a = e.target.closest('a'); if (!a || a.target === '_blank') return;
  e.preventDefault();
  if (a.dataset.room) $('btnRoom').click();
  else if (a.dataset.flag) openFlags().catch((x) => status(x.message, 'err'));
  else if (a.dataset.cell) { const [x, z] = a.dataset.cell.split(',').map(Number); S.lastCell = [x, z]; drawMap(); status(`cell ${x},${z} marked on the map`); }
  else if (a.dataset.unit) {
    const u = battleUnits().find((q) => q.unit === +a.dataset.unit);
    if (u) { S.selSlot = { t: u.t, sl: u.sl }; inspector(); drawMap(); } else status('no unit 0x' + (+a.dataset.unit).toString(16), 'err');
  }
};

function caretLine() { const c = $('code'); return c.value.slice(0, c.selectionStart).split('\n').length; }

function goLine(n) {
  const c = $('code'); const lines = c.value.split('\n');
  let pos = 0; for (let i = 0; i < n - 1 && i < lines.length; i++) pos += lines[i].length + 1;
  c.focus(); c.setSelectionRange(pos, pos + (lines[n - 1] || '').length);
  c.scrollTop = Math.max(0, (n - 6) * 19);
  onCaret();
}

// edits go through the browser's own insert command, so Ctrl+Z undoes them like typing
function replaceRange(a, b, text) {
  const c = $('code'); c.focus(); c.setSelectionRange(a, b);
  if (!document.execCommand('insertText', false, text)) c.setRangeText(text, a, b, 'end');
}
// the whole text changed to `text`: only the part that differs is replaced (one undo step)
function setCode(text) {
  const old = $('code').value; if (old === text) return;
  let p = 0; while (p < old.length && p < text.length && old[p] === text[p]) p++;
  let e = 0; while (e < old.length - p && e < text.length - p && old[old.length - 1 - e] === text[text.length - 1 - e]) e++;
  replaceRange(p, old.length - e, text.slice(p, text.length - e));
}

function insertAtCaret(s) {
  if (S.template) return;
  const c = $('code'); const a = c.selectionStart, b = c.selectionEnd;
  replaceRange(a, b, s);
  c.setSelectionRange(a + s.length, a + s.length);
  c.focus(); edited();
}

function edited() { S.dirty = true; renderHighlight(); gutter(); scheduleParse(); }

function onCaret() {
  renderHighlight(); gutter(); caretFlag();
  if (S.camTool && !S.playing && S.sched) { S.t = caretTime(); drawTimeline(); drawMap(); camBar(); }
  // follow the caret into its event
  if (!S.parse) return;
  const ln = caretLine(); let ev = null;
  for (const e of S.parse.events) if (e.line <= ln) ev = e.name;
  if (ev && ev !== S.ev) { S.ev = ev; $('evPick').value = ev; rebuildSchedule(); }
}

// ------------------------------------------------------------------------------------------------
// actors and positions

function fixedToCell(v) { return parseNum(v) / 65536 / UNIT - 0.5; }
function parseNum(v) { if (typeof v === 'number') return v; v = String(v).trim(); return /^-?0x/i.test(v) ? parseInt(v, 16) : parseInt(v, 10); }
function cellToFixed(c) { const v = Math.round((c + 0.5) * UNIT * 65536) >>> 0; return '0x' + v.toString(16).toUpperCase().padStart(8, '0'); }

// the scene's actor ids, as build_scenes.py gives them
function sceneActorIds() {
  let next = S.base.next_actor || 61; const ids = [];
  for (const a of S.config.actors || []) { const code = parseNum(a.sprite); ids.push(code <= 59 ? code : next++); }
  return ids;
}

function initState() {
  const st = { pos: {}, vis: {}, ang: {}, label: {}, kind: {}, chr: {}, face: {}, cam: null, fade: 0, fx: {}, tint: [0, 0, 0], tints: {} };
  for (const a of S.base.actors) {
    const k = 'A:' + a.id;
    st.pos[k] = { x: a.x, z: a.z }; st.ang[k] = a.angle; st.vis[k] = a.x < 1000; st.label[k] = a.label; st.kind[k] = 'base';
    if (a.code <= 59) st.chr[k] = a.code; else if (a.face != null) st.face[k] = a.face;
  }
  const ids = sceneActorIds();
  (S.config.actors || []).forEach((a, i) => {
    const k = 'S:' + a.name;
    st.pos[k] = { x: fixedToCell(a.x), z: fixedToCell(a.z) };
    st.ang[k] = parseNum(a.angle || 0); st.vis[k] = true; st.label[k] = a.name; st.kind[k] = 'scene'; st.id = st.id || {};
    if (parseNum(a.sprite) <= 59) st.chr[k] = parseNum(a.sprite);
    st.id[ids[i]] = k;
  });
  const e = S.base.entries.find((x) => x.id === +S.entry) || S.base.entries[0];
  st.pos.L = e ? { x: e.x, z: e.z } : { x: 31.5, z: 31.5 }; st.ang.L = e ? e.angle : 0; st.vis.L = !S.battle; st.label.L = 'Leader'; st.kind.L = 'leader';
  if (S.battle && S.config.battle && !S.template) {   // battle events (build 80): units as actors, the leader on the first place
    for (const bu of battleUnits()) {
      const k = 'A:' + bu.unit, [x, z] = slotPos(bu.t, bu.sl);
      if (bu.sl.added === undefined && slotCfg(`${bu.t}:${bu.sl.slot}`).remove) continue;
      const reserve = bu.sl.added === undefined ? slotCfg(`${bu.t}:${bu.sl.slot}`).reserve : (S.config.battle.add[bu.sl.added] || {}).reserve;
      st.pos[k] = { x, z }; st.ang[k] = 0x8000; st.vis[k] = !reserve; st.label[k] = slotMonster(bu.t, bu.sl).name; st.kind[k] = 'unit';
    }
    const fp = slotTables().flatMap((t) => t.slots.filter((sl) => isPlace(sl) && sl.id === -1 && slotOn(t.table, sl)
      && !unitCfg(t.table, sl).remove).map((sl) => slotPos(t.table, sl)))[0];
    if (fp) { st.pos.L = { x: fp[0], z: fp[1] }; st.vis.L = true; }
  }
  st.chr.L = S.leader;
  st.cam = Object.assign({ follow: 'L' }, camStart(e));
  return st;
}

// ---- the camera (build 80): where it looks (a target), which way (yaw: 0 looks north, up the map, 90 east), how
// steep (pitch, -28.125 deg) and how far (16 cells). A room starts with yaw = the arrival point's angle + its camera
// value + 0x800 (X008 0x06055A74, game state +0x116). Field of view measured on scene 50 (docs/ENGINE_NOTES.md)
const CAM = { pitch: -28.125, dist: 16, hfov: 36.9, vfov: 25.5 };
function camStart(e) {
  const a = e ? ((e.angle || 0) + (e.cam || 0) + 0x800) & 0xFFFF : 0x800;
  return { yaw: a * 360 / 65536, pitch: CAM.pitch, dist: CAM.dist };
}
const yawName = (y) => ['north', 'north-east', 'east', 'south-east', 'south', 'south-west', 'west', 'north-west'][Math.round((((y % 360) + 360) % 360) / 45) % 8];
// the camera at a state: its target and eye (cells) and the screen's four corners on the ground
function camGeom(st) {
  const tp = st.cam.follow ? st.pos[st.cam.follow] : st.cam;
  if (!tp || tp.x === undefined) return null;
  const y = st.cam.yaw * Math.PI / 180, el = -st.cam.pitch * Math.PI / 180, D = st.cam.dist;
  const f = [Math.sin(y) * Math.cos(el), Math.cos(y) * Math.cos(el), -Math.sin(el)];      // x, z, up
  const r = [Math.cos(y), -Math.sin(y), 0], u = [Math.sin(y) * Math.sin(el), Math.cos(y) * Math.sin(el), Math.cos(el)];
  const E = [tp.x - f[0] * D, tp.z - f[1] * D, D * Math.sin(el)];
  const tx = Math.tan(CAM.hfov * Math.PI / 360), ty = Math.tan(CAM.vfov * Math.PI / 360);
  const corner = (sx, sy) => {
    const d = [0, 1, 2].map((i) => f[i] + tx * sx * r[i] + ty * sy * u[i]);
    const t = Math.min(d[2] < -1e-3 ? -E[2] / d[2] : Infinity, 4 * D);                    // above the horizon: cut off
    return { x: E[0] + t * d[0], z: E[1] + t * d[1] };
  };
  return { target: tp, eye: { x: E[0], z: E[1] }, quad: [corner(-1, -1), corner(1, -1), corner(1, 1), corner(-1, 1)] };
}
function drawCamera(c, st) {
  const g = camGeom(st); if (!g) return;
  const strong = !!S.camTool, P = (p) => cellScreen(p.x, p.z);
  c.save();
  c.beginPath(); g.quad.forEach((p, i) => { const [x, y] = P(p); if (i) c.lineTo(x, y); else c.moveTo(x, y); }); c.closePath();
  c.fillStyle = strong ? 'rgba(90,176,224,.16)' : 'rgba(90,176,224,.07)'; c.fill();
  c.strokeStyle = strong ? 'rgba(140,210,255,.95)' : 'rgba(120,200,255,.55)'; c.lineWidth = 2; c.setLineDash([10, 6]); c.stroke(); c.setLineDash([]);
  const [tx, ty] = P(g.target), [ex, ey] = P(g.eye);
  c.strokeStyle = 'rgba(140,210,255,.8)'; c.lineWidth = 1.5; c.beginPath(); c.moveTo(ex, ey); c.lineTo(tx, ty); c.stroke();
  const ang = Math.atan2(ty - ey, tx - ex), L = Math.min(34, Math.max(12, pxPerCell() * 0.9));   // the way the screen faces
  c.fillStyle = 'rgba(140,210,255,.95)'; c.beginPath();
  c.moveTo(tx + Math.cos(ang) * L, ty + Math.sin(ang) * L);
  c.lineTo(tx + Math.cos(ang + 2.6) * L * 0.45, ty + Math.sin(ang + 2.6) * L * 0.45);
  c.lineTo(tx + Math.cos(ang - 2.6) * L * 0.45, ty + Math.sin(ang - 2.6) * L * 0.45); c.closePath(); c.fill();
  c.translate(ex, ey); c.rotate(ang);                                                    // the camera itself
  c.fillStyle = '#5ab0e0'; c.strokeStyle = '#0b1020'; c.lineWidth = 1.5;
  c.fillRect(-9, -6, 13, 12); c.strokeRect(-9, -6, 13, 12);
  c.beginPath(); c.moveTo(4, -3); c.lineTo(10, -6); c.lineTo(10, 6); c.lineTo(4, 3); c.closePath(); c.fill(); c.stroke();
  c.restore();
  c.font = '11px sans-serif'; c.textAlign = 'center'; c.textBaseline = 'top'; c.lineWidth = 3; c.strokeStyle = 'rgba(0,0,0,.8)';
  const lab = `camera ${Math.round(((st.cam.yaw % 360) + 360) % 360)}\u00b0 ${yawName(st.cam.yaw)}`;
  c.strokeText(lab, ex, ey + 10); c.fillStyle = '#bfe6ff'; c.fillText(lab, ex, ey + 10);
}
// the camera in words (the camera bar)
function camWords(st) {
  const cm = st.cam;
  return `looks ${Math.round(((cm.yaw % 360) + 360) % 360)}\u00b0 (${yawName(cm.yaw)}), ${Math.round(-cm.pitch)}\u00b0 down, ${+cm.dist.toFixed(1)} cells away, `
    + (cm.follow ? `following ${st.label[cm.follow] || cm.follow}` : `at ${+cm.x.toFixed(1)},${+cm.z.toFixed(1)}`);
}

// a screenplay reference -> the state key of the actor it names (null: offstage)
function keyOf(ref, st) {
  if (!ref) return null;
  if (ref.kind === 'scene') return 'S:' + ref.value;
  if (ref.kind === 'leader') return 'L';
  if (ref.kind === 'actor') return (st.id && st.id[ref.value]) || ('A:' + ref.value);
  if (ref.kind === 'char') {
    if (st.id && st.id[ref.value]) return st.id[ref.value];
    if (st.pos['A:' + ref.value]) return 'A:' + ref.value;
  }
  return null;
}

function angleTo(from, to) {
  const dx = to.x - from.x, dz = to.z - from.z;
  return ((Math.atan2(dx, dz) / (2 * Math.PI)) * 65536 + 65536) % 65536;   // 0 faces +z, 0x4000 +x
}

// ------------------------------------------------------------------------------------------------
// schedule: when each step of the selected event starts and ends (frames, 60 a second)

function rebuildSchedule() {
  S.sched = schedule(S.ev);
  if (S.followEnd) { S.t = caretTime(); S.followEnd = false; }   // after a map direction: show where it ends
  if (S.t > S.sched.total) S.t = S.sched.total;
  drawTimeline(); drawMap();
  if (S.camTool) camBar();
}

// the time where the script line at the caret ends (its steps), in the selected event; the event's end otherwise
function caretTime() {
  if (!S.sched || !S.sched.items.length) return 0;
  const L = caretLine(); let at = null, before = 0;
  for (const it of S.sched.items) {
    if (it.s.line === L) at = Math.max(at || 0, it.t1);
    else if (it.s.line < L) before = Math.max(before, it.t1);
  }
  const ev = S.parse && S.parse.events.find((e) => e.name === S.ev);
  const inside = ev && L >= ev.line && (!S.parse.events.some((e) => e.line > ev.line && e.line <= L));
  return at !== null ? at : inside ? before : S.sched.total;
}

function schedule(evName) {
  const items = []; const st = initState(); const env = assumedEnv();
  const ev = S.parse && S.parse.events.find((e) => e.name === evName);
  if (!ev) return { items, total: 0 };
  let stop = false;
  const camPos = () => (st.cam.follow ? { ...(st.pos[st.cam.follow] || { x: 0, z: 0 }) } : { x: st.cam.x, z: st.cam.z });
  const push = (s, t0, d, lane, extra = {}) => { items.push({ s, t0, t1: t0 + Math.max(0, d), lane, ...extra }); return t0 + Math.max(0, d); };

  function step(s, t, depth) {
    if (stop) return t;
    stepChanges(s, env);
    const a = keyOf(s.a, st); const lane = a || 'Other';
    switch (s.op) {
      case 'say': return push(s, t, s.frames, 'Talk', { who: s.who });
      case 'walk': case 'walk_by': case 'walk_up': {
        if (!a) return push(s, t, 0, 'Other');
        const from = { ...st.pos[a] }; let to;
        if (s.op === 'walk') to = { x: s.x, z: s.z };
        else if (s.op === 'walk_by') to = { x: from.x + s.dx, z: from.z + s.dz };
        else {
          const b = keyOf(s.b, st); const bp = (b && st.pos[b]) || from;
          const dx = from.x - bp.x, dz = from.z - bp.z;
          to = Math.abs(dx) >= Math.abs(dz) ? { x: bp.x + Math.sign(dx || 1), z: bp.z } : { x: bp.x, z: bp.z + Math.sign(dz || 1) };
        }
        const d = Math.hypot(to.x - from.x, to.z - from.z) * (s.run ? FRAMES.run : FRAMES.walk);
        st.ang[a] = angleTo(from, to); st.pos[a] = to;
        return push(s, t, Math.round(d), lane, { key: a, from, to, ang: st.ang[a] });
      }
      case 'turn': case 'face_each': {
        const b = keyOf(s.b, st);
        if (a && b) {
          st.ang[a] = angleTo(st.pos[a], st.pos[b]);
          if (s.op === 'face_each') st.ang[b] = angleTo(st.pos[b], st.pos[a]);
        }
        return push(s, t, s.frames, lane, { key: a, key2: s.op === 'face_each' ? b : null, ang: st.ang[a], ang2: b ? st.ang[b] : 0 });
      }
      case 'path': {                                  // one item a leg (the map draws each as a walk)
        if (!a) return push(s, t, 0, 'Other');
        for (const [x, z] of s.points) {
          const from = { ...st.pos[a] }, to = { x, z };
          const d = Math.hypot(to.x - from.x, to.z - from.z) * (s.run ? FRAMES.run : FRAMES.walk);
          st.ang[a] = angleTo(from, to); st.pos[a] = to;
          t = push(s, t, Math.round(d), lane, { key: a, from, to, ang: st.ang[a] });
        }
        return t;
      }
      case 'gesture': {
        if (a && s.kind === 'leap') {                   // an arc from where it stands to the cell
          const from = { ...st.pos[a] }, to = { x: s.x, z: s.z };
          st.ang[a] = angleTo(from, to); st.pos[a] = to;
          return push(s, t, s.frames, lane, { key: a, from, to, ang: st.ang[a], alt: [0, 0] });
        }
        if (a && s.x != null) { st.pos[a] = { x: s.x, z: s.z }; st.vis[a] = true; }
        if (a && s.kind === 'shrink') st.vis[a] = false;
        if (a && s.kind === 'grow') st.vis[a] = true;
        st.alt = st.alt || {};                          // height in cells: rises / sinks keep it, lands / drops in end it
        const alt0 = s.kind === 'drop' ? 7.5 : (st.alt[a] || 0);
        const alt1 = s.kind === 'rise' ? alt0 + s.frames / 32 : s.kind === 'sink' ? alt0 - s.frames / 32 : ['land', 'drop'].includes(s.kind) ? 0 : alt0;
        if (a) st.alt[a] = alt1;
        return push(s, t, s.frames, lane, { key: a, ang: st.ang[a], alt: [alt0, alt1] });
      }
      case 'face': if (a) st.ang[a] = s.angle; return push(s, t, s.frames, lane, { key: a, ang: s.angle });
      case 'appear':
        if (a) { st.pos[a] = { x: s.x, z: s.z }; st.vis[a] = true; if (s.angle != null) st.ang[a] = s.angle; }
        return push(s, t, 0, lane, { key: a, to: { x: s.x, z: s.z }, ang: s.angle });
      case 'hide': case 'vanish': if (a) st.vis[a] = false; return push(s, t, s.frames, lane, { key: a });
      case 'arrive': if (a) st.vis[a] = true; return push(s, t, 6, lane, { key: a });
      case 'emote': push(s, t, 0, lane, { key: a, show: 40 }); return t;
      case 'together': {
        let end = t;
        for (const c of s.steps) end = Math.max(end, step(c, t, depth));
        return end;
      }
      case 'if': {
        const cond = testHolds(s.test, env);          // the assume box, and what the event changed so far
        push(s, t, 0, 'Other', { note: cond ? 'then' : 'else' });
        for (const c of (cond ? s.then : s.else)) t = step(c, t, depth);
        return t;
      }
      case 'ask': {
        t = push(s, t, s.frames, 'Talk', { ask: true });
        for (const c of (S.answer === 'no' ? s.no : s.yes)) t = step(c, t, depth);
        return t;
      }
      case 'call': {
        const e = S.parse.events.find((x) => x.name === s.event);
        if (e && depth < 6) for (const c of e.body) t = step(c, t, depth + 1);
        return t;
      }
      case 'stop': stop = true; return t;
      case 'camera_follow': st.cam = Object.assign({}, st.cam, { follow: a, x: undefined, z: undefined }); return push(s, t, 0, 'Camera', { cam: { follow: a } });
      case 'camera_pan': {
        const from = camPos(); st.cam = Object.assign({}, st.cam, { follow: null, x: s.x, z: s.z });
        return push(s, t, s.frames, 'Camera', { from, to: { x: s.x, z: s.z } });
      }
      case 'camera_turn': case 'camera_face': {
        const y0 = st.cam.yaw, y1 = s.op === 'camera_turn' ? y0 + s.deg : y0 + ((((s.deg - y0) % 360) + 540) % 360 - 180);
        st.cam = Object.assign({}, st.cam, { yaw: y1 });
        return push(s, t, s.frames, 'Camera', { yaw: [y0, y1] });
      }
      case 'camera_tilt': {
        const p0 = st.cam.pitch, p1 = Math.max(-89, Math.min(0, p0 + s.deg)); st.cam = Object.assign({}, st.cam, { pitch: p1 });
        return push(s, t, s.frames, 'Camera', { pitch: [p0, p1] });
      }
      case 'camera_zoom': {
        const d0 = st.cam.dist; st.cam = Object.assign({}, st.cam, { dist: s.cells });
        return push(s, t, s.frames, 'Camera', { dist: [d0, s.cells] });
      }
      case 'camera_shake': return push(s, t, 0, 'Camera');
      case 'rig_eye': case 'rig_look': case 'rig_follow': case 'rig_off': {   // the camera rig as the camera model
        // rig moves started together share the view they start from (the last one's end has them all)
        const from = st.rigFromAt === t ? st.rigFrom : { ...st.cam };
        st.rigFromAt = t; st.rigFrom = from;
        if (s.op === 'rig_off') { if (st.rig) { st.cam = { ...st.rigSaved }; st.rig = null; } }
        else {
          if (!st.rig) {                                // starts where the camera is: its eye and look-at point
            const c0 = camPos(), y = st.cam.yaw * Math.PI / 180, el = -st.cam.pitch * Math.PI / 180, D = st.cam.dist;
            st.rigSaved = { ...st.cam };
            st.rig = { eye: { x: c0.x - Math.sin(y) * Math.cos(el) * D, z: c0.z - Math.cos(y) * Math.cos(el) * D, h: D * Math.sin(el) },
              look: { x: c0.x, z: c0.z, h: 0 }, follow: null };
          }
          if (s.op === 'rig_eye') st.rig.eye = { x: s.x, z: s.z, h: s.h };
          if (s.op === 'rig_look') { st.rig.look = { x: s.x, z: s.z, h: s.h }; st.rig.follow = null; }
          if (s.op === 'rig_follow') st.rig.follow = a;
          const r = st.rig, lk = r.follow ? { ...(st.pos[r.follow] || { x: 0, z: 0 }), h: 0.6 } : r.look;
          const dx = lk.x - r.eye.x, dz = lk.z - r.eye.z, dh = r.eye.h - lk.h, hz = Math.hypot(dx, dz);
          st.cam = Object.assign({}, st.cam, { follow: r.follow || null, x: lk.x, z: lk.z,
            yaw: (Math.atan2(dx, dz) * 180 / Math.PI + 360) % 360, pitch: -Math.atan2(dh, hz) * 180 / Math.PI, dist: Math.max(1, Math.hypot(hz, dh)) });
        }
        const camAnim = [from, { ...st.cam }];
        return push(s, t, s.frames || 0, 'Camera', { camAnim });
      }
      case 'fade_in': st.fade = 0; return push(s, t, s.frames, 'Other', { fade: [1, 0] });
      case 'fade_out': st.fade = 1; return push(s, t, s.frames, 'Other', { fade: [0, 1] });
      case 'screen_tint': { const from = st.tint; st.tint = s.rgb; return push(s, t, s.frames, 'Other', { rgb: [from, s.rgb] }); }
      case 'tint': return push(s, t, 0, lane, { key: a });
      case 'give_to': return push(s, t, s.frames, 'Talk', { key: a });
      case 'shop': return push(s, t, s.frames, 'Talk', { key: a });
      case 'room_event': return push(s, t, s.frames, 'Talk', {});
      case 'forge': return push(s, t, s.frames, 'Talk', { key: a });
      default: return push(s, t, s.frames || 0, a ? lane : 'Other', { key: a });
    }
  }
  let t = 0;
  for (const s of ev.body) t = step(s, t, 0);
  return { items, total: t };
}

// the scene at time T: replay the schedule up to T
function stateAt(T) {
  const st = initState(); let dlg = null; const bubbles = [];
  if (!S.sched) return { st, dlg, bubbles };
  for (const it of S.sched.items) {
    if (it.t0 > T) break;
    const p = it.t1 > it.t0 ? Math.min(1, (T - it.t0) / (it.t1 - it.t0)) : 1;
    const s = it.s, k = it.key;
    switch (s.op) {
      case 'say': if (T < it.t1) dlg = { s, p }; break;
      case 'ask': if (T < it.t1) dlg = { ask: true, p }; break;
      case 'walk': case 'walk_by': case 'walk_up': case 'path':
        if (k) { st.pos[k] = { x: it.from.x + (it.to.x - it.from.x) * p, z: it.from.z + (it.to.z - it.from.z) * p }; st.ang[k] = it.ang; st.fx[k] = p < 1 ? 'walk' : null; }
        break;
      case 'gesture':                                  // a rough picture: turning, size, height
        if (!k) break;
        if (s.kind === 'leap') {
          st.pos[k] = { x: it.from.x + (it.to.x - it.from.x) * p, z: it.from.z + (it.to.z - it.from.z) * p }; st.ang[k] = it.ang;
          st.lift = st.lift || {}; st.lift[k] = 4 * (1 + Math.hypot(it.to.x - it.from.x, it.to.z - it.from.z) / 4) * p * (1 - p);
          break;
        }
        if (s.x != null) { st.pos[k] = { x: s.x, z: s.z }; st.vis[k] = true; }
        if (s.kind === 'look') st.ang[k] = (it.ang || 0) + Math.round(Math.sin(p * Math.PI * 2) * 0x2000);
        else if (s.kind === 'spin') st.ang[k] = ((it.ang || 0) + Math.round(p * 0x20000)) & 0xFFFF;
        else if (s.kind === 'shrink') { st.vis[k] = p < 1; st.fx[k] = p < 1 ? 'scale' : null; st.scale = st.scale || {}; st.scale[k] = 1 - p; }
        else if (s.kind === 'grow') { st.vis[k] = true; st.fx[k] = p < 1 ? 'scale' : null; st.scale = st.scale || {}; st.scale[k] = p; }
        else { st.lift = st.lift || {}; st.lift[k] = it.alt[0] + (it.alt[1] - it.alt[0]) * p; }   // cells above its ground
        break;
      case 'turn': case 'face': case 'face_each':
        if (k) st.ang[k] = it.ang;
        if (it.key2) st.ang[it.key2] = it.ang2;
        break;
      case 'appear': if (k) { st.pos[k] = it.to; st.vis[k] = true; if (it.ang != null) st.ang[k] = it.ang; } break;
      case 'hide': if (k) st.vis[k] = false; break;
      case 'arrive': if (k) { st.vis[k] = true; st.fx[k] = p < 1 ? 'scale' : null; st.scale = st.scale || {}; st.scale[k] = p; } break;
      case 'vanish': if (k) { st.vis[k] = p < 1; st.fx[k] = p < 1 ? 'vanish' : null; } break;
      case 'emote': if (k && T < it.t0 + it.show) { bubbles.push(k); (bubbles.icon = bubbles.icon || {})[k] = s.icon; } break;
      case 'nod': case 'shake': case 'hop': case 'jolt': if (k && p < 1) st.fx[k] = s.op; break;
      case 'camera_follow': st.cam = Object.assign({}, st.cam, { follow: it.cam.follow, x: undefined, z: undefined }); break;
      case 'camera_pan': st.cam = Object.assign({}, st.cam, { follow: null, x: it.from.x + (it.to.x - it.from.x) * p, z: it.from.z + (it.to.z - it.from.z) * p }); break;
      case 'camera_turn': case 'camera_face': st.cam = Object.assign({}, st.cam, { yaw: it.yaw[0] + (it.yaw[1] - it.yaw[0]) * p }); break;
      case 'camera_tilt': st.cam = Object.assign({}, st.cam, { pitch: it.pitch[0] + (it.pitch[1] - it.pitch[0]) * p }); break;
      case 'camera_zoom': st.cam = Object.assign({}, st.cam, { dist: it.dist[0] + (it.dist[1] - it.dist[0]) * p }); break;
      case 'rig_eye': case 'rig_look': case 'rig_follow': case 'rig_off': {
        const [a0, a1] = it.camAnim, l = (u, v) => (u === undefined || v === undefined ? v : u + (v - u) * p);
        const p0 = a0.follow ? st.pos[a0.follow] || a0 : a0, p1 = a1.follow ? st.pos[a1.follow] || a1 : a1;
        const dy = ((((a1.yaw - a0.yaw) % 360) + 540) % 360) - 180;
        st.cam = Object.assign({}, a1, p < 1 ? { follow: null, x: l(p0.x, p1.x), z: l(p0.z, p1.z), yaw: a0.yaw + dy * p, pitch: l(a0.pitch, a1.pitch), dist: l(a0.dist, a1.dist) } : {});
        break;
      }
      case 'fade_in': case 'fade_out': st.fade = it.fade[0] + (it.fade[1] - it.fade[0]) * p; break;
      case 'screen_tint': st.tint = it.rgb[0].map((v, i) => v + (it.rgb[1][i] - v) * p); break;
      case 'tint': if (k) st.tints[k] = s.color; break;
      case 'give_to':                      // the game's window: "{name} receives the {item}."
        if (T < it.t1) dlg = { s: { who: null, shown: [`{${s.a && s.a.kind === 'leader' ? 'leader' : (s.a ? s.a.name : 'leader')}} receives the ${s.item_name}.`] }, p };
        break;
      case 'forge':                        // the game's blacksmith
        if (T < it.t1) dlg = { s: { who: s.a || null, shown: [s.greet || "(the blacksmith's own greeting)", 'Material: a rare item from the bag, then who the equipment is for', 'until the player leaves'] }, p };
        break;
      case 'room_event':                   // the base room's own handler: whatever it shows
        if (T < it.t1) dlg = { s: { who: null, shown: [`(the room's own ${s.kind} ${s.kind === 'talk' ? '0x' + s.id.toString(16).toUpperCase() : s.id}: its church, menu or line runs here)`] }, p };
        break;
      case 'shop':                         // the game's shop: its windows over the room until the player leaves
        if (T < it.t1) {
          const kind = s.kind === 'item' ? 'item' : 'weapon';
          dlg = { s: { who: s.a || null, shown: [s.greet || `(${kind} shop ${s.shop}: the shop's own greeting)`,
            s.items ? `Buy: ${s.items.length} item${s.items.length > 1 ? 's' : ''} of the scene's list` : `Buy: ${kind} shop ${s.shop}'s list`,
            'Buy / Sell / Repair / Deals until the player leaves'] }, p };
        }
        break;
      default: break;
    }
  }
  return { st, dlg, bubbles };
}

// ------------------------------------------------------------------------------------------------
// the map

const map = $('map'); const mctx = map.getContext('2d');

// script cell -> map image pixel (tools/mpd/mpd_render.py grids.json "world_to_pixel"), default 16 px a cell
function cellToImg(x, z) {
  const ux = (x + 0.5) * UNIT, uz = (z + 0.5) * UNIT;
  const w = S.map && S.map.available && S.map.grids.world_to_pixel;
  if (w && w.matrix) { const m = w.matrix; return [m[0] * ux + m[1] * uz + m[2], m[3] * ux + m[4] * uz + m[5]]; }
  const ppc = (S.map && S.map.available && S.map.grids.px_per_cell) || 16;
  return [ux / UNIT * ppc, uz / UNIT * ppc];
}
function imgToCell(px, py) {
  const w = S.map && S.map.available && S.map.grids.world_to_pixel;
  if (w && w.matrix) {
    const m = w.matrix; const det = m[0] * m[4] - m[1] * m[3];
    const a = px - m[2], b = py - m[5];
    const ux = (m[4] * a - m[1] * b) / det, uz = (-m[3] * a + m[0] * b) / det;
    return [ux / UNIT - 0.5, uz / UNIT - 0.5];
  }
  const ppc = (S.map && S.map.available && S.map.grids.px_per_cell) || 16;
  return [px / ppc - 0.5, py / ppc - 0.5];
}
function imgSize() {
  const im = S.imgs.composite || S.imgs.ground;
  if (im) return [im.width, im.height];
  const ppc = (S.map && S.map.available && S.map.grids.px_per_cell) || 16;
  return [64 * ppc, 64 * ppc];
}
const toScreen = (ix, iy) => [(ix - S.view.px) * S.view.zoom, (iy - S.view.py) * S.view.zoom];
const toImg = (sx, sy) => [sx / S.view.zoom + S.view.px, sy / S.view.zoom + S.view.py];
const cellScreen = (x, z) => toScreen(...cellToImg(x, z));
const pxPerCell = () => { const a = cellToImg(0, 0), b = cellToImg(1, 0); return Math.hypot(b[0] - a[0], b[1] - a[1]) * S.view.zoom; };

function fitMap() {
  resizeCanvas(map);
  const [w, h] = imgSize();
  // fit to what's placed (actors, arrivals) when the map is big, else the whole map
  const pts = [];
  for (const a of S.base.actors) if (a.x < 1000) pts.push(cellToImg(a.x, a.z));
  for (const e of S.base.entries) pts.push(cellToImg(e.x, e.z));
  for (const a of S.config.actors || []) pts.push(cellToImg(fixedToCell(parseNum(a.x)), fixedToCell(parseNum(a.z))));
  let x0 = 0, y0 = 0, x1 = w, y1 = h;
  if (pts.length) {
    x0 = Math.min(...pts.map((p) => p[0])); x1 = Math.max(...pts.map((p) => p[0]));
    y0 = Math.min(...pts.map((p) => p[1])); y1 = Math.max(...pts.map((p) => p[1]));
    const pad = Math.max(160, (x1 - x0) * 0.3, (y1 - y0) * 0.3);
    x0 -= pad; x1 += pad; y0 -= pad; y1 += pad;
  }
  const cw = map.clientWidth, ch = map.clientHeight;
  S.view.zoom = Math.min(cw / (x1 - x0), ch / (y1 - y0));
  S.view.px = (x0 + x1) / 2 - cw / 2 / S.view.zoom; S.view.py = (y0 + y1) / 2 - ch / 2 / S.view.zoom;
  drawMap();
}

function resizeCanvas(c) {
  const r = window.devicePixelRatio || 1;
  const w = Math.max(1, c.clientWidth), h = Math.max(1, c.clientHeight);
  if (c.width !== Math.round(w * r) || c.height !== Math.round(h * r)) { c.width = Math.round(w * r); c.height = Math.round(h * r); }
  c.getContext('2d').setTransform(r, 0, 0, r, 0, 0);
}

const EVCOL = { 1: 'rgba(255,90,90,.45)', 2: 'rgba(250,200,60,.40)', 3: 'rgba(90,200,255,.40)', 5: 'rgba(255,140,60,.40)' };
const EVNAME = { 1: 'exit ', 2: 'step ', 3: 'look ', 8: 'look ', 9: 'look ', 10: 'look ', 11: 'look ' };

function drawMap() {
  if (!S.base) return;
  syncPalette();
  resizeCanvas(map);
  const c = mctx, W = map.clientWidth, H = map.clientHeight;
  c.fillStyle = '#070a12'; c.fillRect(0, 0, W, H);
  c.save();
  c.translate(-S.view.px * S.view.zoom, -S.view.py * S.view.zoom); c.scale(S.view.zoom, S.view.zoom);
  c.imageSmoothingEnabled = S.view.zoom < 1;
  const showModels = $('layModels').checked;
  if (S.imgs.ground && (!showModels || S.imgs.models)) { c.drawImage(S.imgs.ground, 0, 0); if (showModels && S.imgs.models) c.drawImage(S.imgs.models, 0, 0); }
  else if (S.imgs.composite) c.drawImage(S.imgs.composite, 0, 0);
  c.restore();
  const ppc = pxPerCell();
  // the cell grid (always without a render)
  if ($('layGrid').checked || !(S.imgs.ground || S.imgs.composite)) {
    c.strokeStyle = 'rgba(140,160,210,.18)'; c.lineWidth = 1;
    for (let i = 0; i <= 64; i++) {
      let [x0, y0] = cellScreen(i - 0.5, -0.5), [x1, y1] = cellScreen(i - 0.5, 63.5);
      c.beginPath(); c.moveTo(x0, y0); c.lineTo(x1, y1); c.stroke();
      [x0, y0] = cellScreen(-0.5, i - 0.5); [x1, y1] = cellScreen(63.5, i - 0.5);
      c.beginPath(); c.moveTo(x0, y0); c.lineTo(x1, y1); c.stroke();
    }
  }
  // exits and event cells (MPD event grid: type << 4 | id)
  const g = S.map && S.map.available && (S.map.grids.field_event || S.map.grids.event);
  if ($('layEvents').checked && g && g.length) {
    c.font = `${Math.max(9, Math.min(14, ppc * 0.45))}px sans-serif`; c.textAlign = 'center'; c.textBaseline = 'middle';
    const evEd = (S.config.map || {}).events;
    for (let z = 0; z < g.length; z++) for (let x = 0; x < g[z].length; x++) {
      const v = evEd ? eventAt(x, z) : g[z][x]; if (!v) continue;
      const ty = v >> 4;
      const [sx, sy] = cellScreen(x, z);
      if (sx < -ppc || sy < -ppc || sx > W + ppc || sy > H + ppc) continue;
      if (ty === 5) { c.fillStyle = 'rgba(255,140,60,.12)'; c.fillRect(sx - ppc / 2, sy - ppc / 2, ppc, ppc); continue; }   // prefetch: faint
      c.fillStyle = EVCOL[ty] || 'rgba(200,120,255,.35)';
      c.fillRect(sx - ppc / 2, sy - ppc / 2, ppc, ppc);
      if (ppc > 14) { c.fillStyle = '#fff'; c.fillText((EVNAME[ty] || 'ev ') + (v & 15), sx, sy); }
    }
  }
  // the script's cell events (build 80): on step (green) and examine (violet) cells, the selected event's bright
  if ($('layEvents').checked && S.parse) {
    c.font = `${Math.max(9, Math.min(13, ppc * 0.4))}px sans-serif`; c.textAlign = 'center'; c.textBaseline = 'middle';
    for (const ev of S.parse.events) {
      if (!ev.cells) continue;
      const on = ev.name === S.ev, step = ev.kind === 'step';
      for (const [x, z] of ev.cells) {
        const [sx, sy] = cellScreen(x, z);
        c.fillStyle = step ? (on ? 'rgba(90,220,120,.55)' : 'rgba(90,220,120,.28)') : (on ? 'rgba(190,120,255,.6)' : 'rgba(190,120,255,.3)');
        c.fillRect(sx - ppc / 2, sy - ppc / 2, ppc, ppc);
        c.strokeStyle = on ? '#fff' : (step ? '#5adc78' : '#be78ff'); c.lineWidth = on ? 2 : 1.5;
        c.strokeRect(sx - ppc / 2 + 1, sy - ppc / 2 + 1, ppc - 2, ppc - 2);
        if (ppc > 14) { c.fillStyle = '#fff'; c.fillText(step ? 'on step' : 'examine', sx, sy); }
      }
    }
  }
  const { st, dlg, bubbles } = stateAt(S.t);
  // walk paths of the selected event
  if (S.sched) {
    let n = 0;
    for (const it of S.sched.items) {
      if (!it.from || !it.to) continue; n++;
      const [x0, y0] = cellScreen(it.from.x, it.from.z), [x1, y1] = cellScreen(it.to.x, it.to.z);
      c.strokeStyle = it.lane === 'Camera' ? 'rgba(120,200,255,.7)' : 'rgba(232,196,106,.85)';
      c.setLineDash([6, 4]); c.lineWidth = 2; c.beginPath(); c.moveTo(x0, y0); c.lineTo(x1, y1); c.stroke(); c.setLineDash([]);
      arrowHead(c, x0, y0, x1, y1);
      c.fillStyle = '#0d1220'; c.beginPath(); c.arc(x1, y1, 8, 0, 7); c.fill();
      c.fillStyle = '#e8c46a'; c.font = 'bold 10px sans-serif'; c.textAlign = 'center'; c.textBaseline = 'middle'; c.fillText(n, x1, y1 + 0.5);
    }
  }
  if (PAINT.tool && S.map && S.map.available) drawPaint(c, ppc, W, H);
  if (S.battle) { drawSlots(c, ppc); drawAi(c, ppc); }
  if ($('layChests').checked) drawChests(c, ppc);
  // arrival points
  if ($('layEntries').checked) for (const e of S.base.entries) {
    const [sx, sy] = cellScreen(e.x, e.z);
    if (S.selEntry === e.id && e.own) { c.strokeStyle = '#fff'; c.lineWidth = 2; c.beginPath(); c.arc(sx, sy, 13, 0, 7); c.stroke(); }
    c.fillStyle = +e.id === +S.entry ? 'rgba(111,208,140,.95)' : 'rgba(111,208,140,.5)';
    c.beginPath(); c.moveTo(sx, sy - 9); c.lineTo(sx + 8, sy + 6); c.lineTo(sx - 8, sy + 6); c.closePath(); c.fill();
    c.fillStyle = '#d8ffe4'; c.font = '10px sans-serif'; c.textAlign = 'left'; c.fillText('E' + e.id, sx + 9, sy + 4);
  }
  // actors
  const r = Math.max(7, Math.min(16, ppc * 0.42));
  for (const k of Object.keys(st.pos)) {
    const kind = st.kind[k];
    if (kind === 'base' && !$('layBase').checked) continue;
    if (!st.vis[k]) continue;
    let [sx, sy] = cellScreen(st.pos[k].x, st.pos[k].z);
    const fx = st.fx[k];
    if (fx === 'hop') sy -= r * 0.8;
    sy -= ((st.lift || {})[k] || 0) * ppc * 0.6;              // off the ground (rises, sinks, drops in): cells up
    const col = kind === 'scene' ? '#e8c46a' : kind === 'leader' ? '#5ea0ff' : '#9aa6c2';
    const sel = k === S.who;
    c.globalAlpha = fx === 'vanish' ? 0.4 : 1;
    c.fillStyle = 'rgba(0,0,0,.45)'; c.beginPath(); c.ellipse(sx, sy + r * 0.7, r, r * 0.4, 0, 0, 7); c.fill();
    c.fillStyle = col; c.strokeStyle = sel ? '#fff' : '#0b1020'; c.lineWidth = sel ? 3 : 2;
    const rr = fx === 'jolt' ? r * 1.2 : fx === 'scale' ? Math.max(1, r * ((st.scale || {})[k] || 0)) : r;
    c.beginPath(); c.arc(sx, sy, rr, 0, 7); c.fill(); c.stroke();
    const pim = st.face[k] != null ? npcImage(st.face[k]) : faceImage(st.chr[k]);
    if (pim) {
      c.save(); c.beginPath(); c.arc(sx, sy, rr - 1.5, 0, 7); c.clip();
      c.drawImage(pim, 8, 2, 48, 48, sx - rr, sy - rr, rr * 2, rr * 2); c.restore();
      c.strokeStyle = col; c.lineWidth = sel ? 3 : 2; c.beginPath(); c.arc(sx, sy, rr, 0, 7); c.stroke();
    }
    const tc = st.tints[k];                   // [A tints X]: the sprite's colour as a wash (RGB555, 16 a channel = as it is)
    if (tc != null && tc !== 0x4210) {
      const ch = (v) => Math.min(255, Math.round(((v & 31) / 31) * 255));
      c.fillStyle = `rgba(${ch(tc)},${ch(tc >> 5)},${ch(tc >> 10)},.6)`; c.beginPath(); c.arc(sx, sy, rr - 1, 0, 7); c.fill();
    }
    // facing
    const a = ((st.ang[k] || 0) / 65536) * 2 * Math.PI;
    const tip = cellScreen(st.pos[k].x + Math.sin(a) * 0.6, st.pos[k].z + Math.cos(a) * 0.6);
    const dx = tip[0] - cellScreen(st.pos[k].x, st.pos[k].z)[0], dy = tip[1] - cellScreen(st.pos[k].x, st.pos[k].z)[1];
    const L = Math.hypot(dx, dy) || 1;
    c.strokeStyle = '#0b1020'; c.lineWidth = 3; c.beginPath(); c.moveTo(sx, sy); c.lineTo(sx + dx / L * rr * 1.25, sy + dy / L * rr * 1.25); c.stroke();
    c.globalAlpha = 1;
    c.font = (kind === 'base' ? '' : 'bold ') + '11px sans-serif'; c.textAlign = 'center'; c.textBaseline = 'top';
    const lab = st.label[k] || k;
    c.lineWidth = 3; c.strokeStyle = 'rgba(0,0,0,.8)'; c.strokeText(lab, sx, sy + rr + 3);
    c.fillStyle = kind === 'base' ? '#c3cbe0' : '#fff'; c.fillText(lab, sx, sy + rr + 3);
    if (bubbles.includes(k)) bubble(c, sx, sy - rr - 4, (bubbles.icon || {})[k]);
    if (dlg && dlg.s && keyOf(dlg.s.who, st) === k) { c.strokeStyle = '#fff'; c.lineWidth = 2; c.beginPath(); c.arc(sx, sy, rr + 5, 0, 7); c.stroke(); }
  }
  // the camera: the screen's ground area, the way it faces, the camera itself (the "camera" layer)
  if ($('layCamera').checked && st.cam) drawCamera(c, st);
  if (drag && drag.cam && drag.cur) {                  // the camera tool's drag: pan here, face this way
    const [ax, ay] = cellScreen(drag.cam[0], drag.cam[1]), [bx, by] = cellScreen(drag.cur[0], drag.cur[1]);
    c.strokeStyle = '#8fd8ff'; c.lineWidth = 3; c.beginPath(); c.moveTo(ax, ay); c.lineTo(bx, by); c.stroke();
    c.fillStyle = '#8fd8ff'; c.beginPath(); c.arc(ax, ay, 5, 0, 7); c.fill();
  }
  if (st.tint.some((v) => Math.abs(v) > 0.5)) {      // [screen tint X]: the offset, darkening by multiply, brightening added
    const [r, g, b] = st.tint.map(Math.round);
    c.save();
    c.globalCompositeOperation = 'multiply'; c.fillStyle = `rgb(${255 + Math.min(0, r)},${255 + Math.min(0, g)},${255 + Math.min(0, b)})`; c.fillRect(0, 0, W, H);
    c.globalCompositeOperation = 'lighter'; c.fillStyle = `rgb(${Math.max(0, r)},${Math.max(0, g)},${Math.max(0, b)})`; c.fillRect(0, 0, W, H);
    c.restore();
  }
  if (st.fade > 0) { c.fillStyle = `rgba(0,0,0,${st.fade * 0.85})`; c.fillRect(0, 0, W, H); }
  drawMinimap(c, W, H);
  dialogBox(S.playing || S.t > 0 ? dlg : null);
  scheduleBattle();
}

// the minimap (build 79): the whole map in a corner with the view's frame; click or drag it to move the view
const MINI = 130;
function miniRect(W, H) {
  const [w, h] = imgSize(), s = MINI / Math.max(w, h);
  return { x: W - w * s - 8, y: H - h * s - 8, w: w * s, h: h * s, s };
}
function drawMinimap(c, W, H) {
  if (!$('layMini').checked || !S.base) return;
  const r = miniRect(W, H), im = S.imgs.composite || S.imgs.ground;
  c.save(); c.globalAlpha = 0.92; c.fillStyle = '#05080f'; c.fillRect(r.x - 2, r.y - 2, r.w + 4, r.h + 4);
  if (im) c.drawImage(im, r.x, r.y, r.w, r.h);
  c.globalAlpha = 1; c.strokeStyle = '#2a3350'; c.strokeRect(r.x - 2, r.y - 2, r.w + 4, r.h + 4);
  c.strokeStyle = '#ffd34d'; c.lineWidth = 1.5;
  c.strokeRect(r.x + S.view.px * r.s, r.y + S.view.py * r.s, W / S.view.zoom * r.s, H / S.view.zoom * r.s);
  c.restore();
}
function miniAt(sx, sy, test) {     // test: only whether (sx, sy) is on the minimap
  if (!$('layMini').checked || !S.base) return false;
  const r = miniRect(map.clientWidth, map.clientHeight);
  if (sx < r.x || sy < r.y || sx > r.x + r.w || sy > r.y + r.h) return false;
  if (test) return true;
  S.view.px = (sx - r.x) / r.s - map.clientWidth / S.view.zoom / 2; S.view.py = (sy - r.y) / r.s - map.clientHeight / S.view.zoom / 2;
  drawMap(); return true;
}

// ---- a battle's placement slots (docs/BATTLE_TABLES.md): the force's (-1) blue, monsters with their sprites
const monImgs = {};
function monImage(tag, id) {
  const k = tag + ':' + id;
  if (!(k in monImgs)) { const im = new Image(); im.onload = () => drawMap(); im.src = `/monster/${tag}/${id}_map.png`; monImgs[k] = im; }
  return monImgs[k].complete && monImgs[k].naturalWidth ? monImgs[k] : null;
}
// a slot's settings in scene.json: "slots" {"t:i": monster or {monster, x, y, remove}}; "add" [{table, monster, x, y}]
function slotCfg(key) { const v = ((S.config.battle || {}).slots || {})[key]; return v === undefined ? {} : typeof v === 'string' ? { monster: v } : v; }
function setSlotCfg(key, o) {
  const b = S.config.battle; b.slots = b.slots || {};
  const keys = Object.keys(o).filter((k) => o[k] !== undefined && o[k] !== '' && o[k] !== false);
  if (!keys.length) delete b.slots[key];
  else if (keys.length === 1 && keys[0] === 'monster') b.slots[key] = o.monster;
  else { const c = {}; for (const k of keys) c[k] = o[k]; b.slots[key] = c; }
  S.dirty = true; $('cfgOut').textContent = JSON.stringify(S.config, null, 2);
}
// the cell a slot stands on (its override, or the base battle's)
function slotPos(t, sl) {
  if (sl.added !== undefined) { const a = S.config.battle.add[sl.added]; return [parseNum(a.x), parseNum(a.y)]; }
  const c = slotCfg(`${t}:${sl.slot}`);
  return [c.x !== undefined ? parseNum(c.x) : sl.x, c.y !== undefined ? parseNum(c.y) : sl.y];
}
// the bank monster a slot holds: the scene's slot or enemies entry, else the base monster as the bank has it
function slotMonster(t, sl) {
  const b = S.config.battle || {}, bm = (S.bankMons && S.bankMons.monsters) || [];
  const spec = sl.added !== undefined ? b.add[sl.added].monster
    : slotCfg(`${t}:${sl.slot}`).monster || Object.entries(b.enemies || {}).find(([k]) => parseNum(k) === sl.id)?.[1];
  if (spec) return bm.find((m) => m.spec === spec) || { spec, name: spec, missing: true };
  if (S.template) {                                   // a game scene: the scenario's own monster
    const cm = ((S.monNames || {})[S.battle.tag] || [])[sl.id];
    return { tag: S.battle.tag, src: sl.id, name: cm ? cm.name : `${S.battle.tag} ${sl.id.toString(16)}`, base: true };
  }
  return bm.find((m) => m.tag === S.battle.tag && m.src === sl.id) || { tag: S.battle.tag, src: sl.id, name: `${S.battle.tag} ${sl.id.toString(16)}`, missing: true, base: true };
}
// a battle's units (build 80): its monster slots in table order, each table's added monsters after its slots,
// numbered from 0x80 (a slot kept off the field keeps its number; guests and the force's places are not units)
const TOKENS = new Set([0x5B, 0xB7, 0xBC]);
function battleUnits() {
  if (!S.battle) return [];
  const out = [], add = (S.config.battle && S.config.battle.add) || [];
  let u = 0x80;
  for (const t of S.battle.tables) {
    // a monster slot without a cell (x = -1) is no unit (X012 0x06074EC0 skips it: S2 X1BTL209 table 4, S1 X1BTL128);
    // a guest (0x5B) places a character; X019's tokens (0xB7, 0xBC) are monsters there and take the next number (the
    // records hold them: S2 X1BTL222's 0x8D is its 0xB7), so the units after them count them
    for (const sl of t.slots) {
      if (sl.id < 0 || sl.x === -1 || sl.id === 0x5B) continue;
      if (TOKENS.has(sl.id)) { u++; continue; }
      out.push({ unit: u++, t: t.table, sl });
    }
    // added force places (a.force) are no units
    add.forEach((a, k) => { if (parseNum(a.table) === t.table && !a.force) out.push({ unit: u++, t: t.table, sl: { slot: 'add' + k, added: k, id: 0, x: parseNum(a.x), y: parseNum(a.y) } }); });
  }
  return out;
}
const unitOf = (t, slot) => (battleUnits().find((x) => x.t === t && x.sl.slot === slot) || {}).unit;

// ---- battle AI (build 80; docs/BATTLE_TABLES.md "AI orders"): a slot's AI in words, the presets, its picture
const AI_LEASH = { 0: 'within 4 cells of it', 1: 'within 2 cells of it (4 once hurt)', 2: 'within 4 cells of it',
  3: 'within one move of it', 4: 'within two moves of it' };   // 3 and 4: S1's slots (docs/BATTLE_TABLES.md "AI orders")
function aiPresetWords(v) {
  const s = String(v).trim().toLowerCase(); let m;
  if (s === 'attack') return 'attacks freely (the default)';
  if (s === 'hold') return 'holds its place: fights within 2 cells of it (4 once hurt)';
  if (s === 'guard') return 'guards its place: fights within 4 cells of it';
  if ((m = s.match(/^wait\s+(\d+)$/))) return `holds its place until a hero comes within ${m[1]} cells, then attacks freely`;
  if ((m = s.match(/^guard\s+(\S+)$/))) return `keeps within 4 cells of monster ${m[1].toUpperCase().replace('0X', '0x')}; attacks freely once it falls`;
  if ((m = s.match(/^go\s+(-?\d+)\s*,\s*(-?\d+)$/))) return `marches to ${m[1]},${m[2]} (a cell within its move: the game doesn't send it farther), then attacks freely`;
  if ((m = s.match(/^patrol\s+(.+)$/))) return `patrols from its place to ${m[1].trim().split(/\s+/).join(' then ')} and back (each point within a move of the last), until a hero comes within 3 cells of the route: then attacks freely`;
  return 'custom (scene.json)';
}
function regionBox(r) {
  const xs = [r[0][0], r[0][2], r[0][4], r[0][6]], ys = [r[0][1], r[0][3], r[0][5], r[0][7]];
  return [Math.min(...xs), Math.min(...ys), Math.max(...xs), Math.max(...ys)];
}
function aiTarget(tg, tab, x, y) {               // [words, cell or null]
  if (tg === 0xFF) return [null, null];
  if (tg >= 50 && tg < 83) { const p = (tab.points || [])[tg - 50]; return !p ? [`point ${tg - 50}`, null] : [p[0] === x && p[1] === y ? 'its own place' : `${p[0]},${p[1]}`, p]; }
  if (tg >= 0x80 && tg <= 0xA0) { const b = battleUnits().find((q) => q.unit === tg); return [`monster 0x${tg.toString(16).toUpperCase()}`, b ? slotPos(b.t, b.sl) : null]; }
  if (tg >= 192 && tg <= 224) { const p = (tab.paths || [])[tg - 192]; return [`path ${tg - 192}`, p && p.length ? p[p.length - 1] : null]; }
  // points 0 and 1, set at the start of each AI unit's turn: the force leader's cell, the unit's focus (the opponent it
  // picks then); S1's X012 reads every target 1..49 as point 1 (docs/BATTLE_TABLES.md, S1 0x060705D4)
  const focus = 'its focus (the hero it picks each turn)';
  if (tg === 0) return ['the force leader', null];
  if (tg === 1 || (ORIG === 'S1' && tg < 50)) return [focus, null];
  if (tg === 2) return ['the unit its slot names', null];
  if (tg >= 3 && tg < 50) return [`character ${tg}`, null];
  return [`target ${tg}`, null];
}
function aiWords(ai, tab, x, y) {
  const order = (m) => {
    const o = ai.orders[m], w = o ? aiTarget(o[0], tab, x, y)[0] : null;
    if (!w) return 'attacks freely';
    const [, p1, p2] = o, nxt = (p1 >> 4) === 15 ? 'attacks freely' : `orders ${p1 >> 4}`;
    return (p1 & 2 ? `marches to ${w}` : `keeps to ${w}, ${(AI_LEASH[p2] || 'leash ' + p2).replace(' of it', '')}`) +
      ((p1 & 0xC) === 8 ? `; there, ${nxt}` : (p1 & 0xC) === 4 ? `; once it falls, ${nxt}` : '');
  };
  let s = ai.mode === 15 ? 'attacks freely (the default)' : `orders ${ai.mode}: ${order(ai.mode)}`;
  for (const tr of ai.triggers) {
    if (tr[0] === 0xFF || !(tr[1] & 0x10)) continue;
    const r = (tab.regions || [])[tr[0] & 0x7F], b = r ? regionBox(r) : null;
    s += `; a hero in ${b ? `${b[0]},${b[1]}-${b[2]},${b[3]}` : 'region ' + (tr[0] & 0x7F)}${tr[0] & 0x80 ? ' (each time)' : ''}: ` +
      (tr[3] <= 3 ? `orders ${tr[3]} (${order(tr[3])})` : 'attacks freely');
  }
  return s;
}
// a slot's +48 bits that steer the AI, in words (docs/BATTLE_TABLES.md "Slot flags"; +50: a flag or a unit)
function aiFlagWords(fl, p) {
  const who = (u) => (u >= 0x80 ? `monster 0x${u.toString(16).toUpperCase()}` : ((S.castById && S.castById[u] && S.castById[u].name) || `character ${u}`));
  const w = [];
  if (fl & 0x02) w.push('never moves');
  if (fl & 0x08) w.push(`doesn't move until flag 0x${(p & 0xFFF).toString(16).toUpperCase()} is set`);
  // 0x02, 0x04, 0x08, 0x10 and 0x400 are confirmed in the game; the rest are read from the code (docs/BATTLE_TABLES.md)
  if (fl & 0x2000) w.push(`planned moves cut while flag 0x${(p & 0xFFF).toString(16).toUpperCase()} is clear (from the code)`);
  if (fl & 0x10) w.push(`attacks ${who(p)} first when it can reach them`);
  if (fl & 0x400) w.push(`attacks whoever hit it last first${p >= 0 ? `, else ${who(p)}` : ''}, when it can reach them`);
  else if (fl & 0x04) w.push('attacks whoever hit it last first, when it can reach them');
  if (fl & 0x80) w.push('keeps to 2 cells even when hurt (from the code)');
  if (fl & 0x200) w.push('its own strategies before its orders (from the code)');
  if (fl & 0x4000) w.push('short moves while flag 0x13B is clear (from the code)');
  if (fl & 0x40) w.push('inert (not needed for victory; from the code)');
  return w.join('; ');
}
// the inspector's AI choice for a slot: get() / set(v) read and write its "ai" (a preset word or a dict)
function aiControls(t, sl, get, set, baseWords) {
  const cur = get(), kind = !cur ? '' : typeof cur !== 'string' ? 'custom' : /^wait/i.test(cur) ? 'wait'
    : /^guard\s+0x/i.test(cur) ? 'guardm' : /^go\s/i.test(cur) ? 'go' : /^patrol\s/i.test(cur) ? 'patrol' : cur.toLowerCase();
  const sel = $('slAi'); sel.value = kind;
  function value() {
    const k = sel.value;
    if (k === 'wait') return `wait ${+$('slAiN').value || 3}`;
    if (k === 'guardm') return $('slAiU') && $('slAiU').value ? `guard ${$('slAiU').value}` : undefined;
    if (k === 'go') return `go ${+$('slAiX').value},${+$('slAiY').value}`;
    if (k === 'patrol') { const pts = ($('slAiP').value.match(/-?\d+\s*,\s*-?\d+/g) || []).slice(0, 3).map((q) => q.replace(/\s/g, '')); return pts.length ? `patrol ${pts.join(' ')}` : undefined; }
    if (k === 'custom') return get();
    return k || undefined;
  }
  function words() { const v = value(); $('slAiWords').textContent = v ? (typeof v === 'string' ? aiPresetWords(v) : 'custom (scene.json)') : baseWords; }
  function commit() { set(value()); words(); drawMap(); }
  function args() {
    const k = sel.value, c = get(), box = $('slAiArgs');
    if (k === 'wait') box.innerHTML = `within <input id="slAiN" type="number" min="1" max="20" value="${(/^wait\s+(\d+)/i.exec(c || '') || [0, 3])[1]}" style="width:46px"> cells`;
    else if (k === 'guardm') {
      const g = (/^guard\s+(0x[0-9a-f]+)/i.exec(c || '') || [0, ''])[1].toLowerCase();
      const us = battleUnits().filter((u) => !(u.t === t && u.sl.slot === sl.slot));
      box.innerHTML = `<select id="slAiU">${us.map((u) => `<option value="0x${u.unit.toString(16).toUpperCase()}" ${'0x' + u.unit.toString(16) === g ? 'selected' : ''}>0x${u.unit.toString(16).toUpperCase()} ${esc(slotMonster(u.t, u.sl).name)}</option>`).join('')}</select>`;
    } else if (k === 'go') {
      const m = /^go\s+(-?\d+)\s*,\s*(-?\d+)/i.exec(c || ''), [px, py] = slotPos(t, sl);
      box.innerHTML = `X <input id="slAiX" type="number" value="${m ? m[1] : px}" style="width:50px"> Y <input id="slAiY" type="number" value="${m ? m[2] : py - 4}" style="width:50px">`;
    } else if (k === 'patrol') {
      const m = /^patrol\s+(.+)$/i.exec(c || ''), [px, py] = slotPos(t, sl);
      box.innerHTML = `to <input id="slAiP" value="${m ? esc(m[1]) : `${px + 3},${py} ${px + 3},${py + 3}`}" style="width:130px" title="1-3 cells, X,Y each, separated by spaces; each within a move of the one before">`;
    } else box.innerHTML = '';
    for (const el of box.querySelectorAll('input, select')) el.onchange = commit;
  }
  sel.onchange = () => { args(); commit(); };
  args(); words();
}
const AI_SELECT = (forAdd) => `<label title="How the monster fights (the battle table's AI orders; docs/BATTLE_TABLES.md). Hold / guard: it fights near its place; wait: it holds until a hero comes near; guard a monster: it keeps by that one; go: it marches to a cell first. Battle scripts can switch it: [Name attacks], [Name takes orders 1]">AI <select id="slAi">
  <option value="">${forAdd ? 'as the slot it copies' : 'the base battle\'s'}</option><option value="attack">attacks freely</option>
  <option value="hold">holds its place</option><option value="guard">guards its place</option><option value="wait">waits until a hero comes near</option>
  <option value="guardm">guards a monster</option><option value="go">goes to a cell, then attacks</option><option value="patrol">patrols a route</option><option value="custom">custom (scene.json)</option></select></label>
  <span id="slAiArgs"></span><div class="dim" id="slAiWords" style="max-width:420px"></div>
  <label title="It never leaves its cell: it attacks or casts from where it stands (slot flag 0x02; S3 321's statues)"><input type="checkbox" id="slStill"> never moves</label>
  <label title="It stays on its cell until a battle event sets this flag ([set flag F]), then fights as its AI says (slot flag 0x08; S3 311 holds five monsters on flag 0xC41)">doesn't move until flag <input id="slUntil" style="width:64px" placeholder="0x..."></label>
  <label title="Of the units it can attack this turn, it picks this one (a character id, or a monster unit 0x80 and up); it doesn't go out of its way for them (slot flag 0x10; S3 319 favours Gracia, 307 character 0x30)">attacks first <input id="slFav" style="width:64px" placeholder="char id"></label>
  <label title="Of the units it can attack this turn, it picks whoever hit it last (slot flag 0x04; S3 301's harbour monsters, with Gracia otherwise)"><input type="checkbox" id="slRev"> whoever hit it last</label>`;
// "still" and "until_flag" of a slot or an added monster (scene.json; tools/scenes/build_scenes.py apply_ai_extras)
function aiExtras(get, set) {
  const c = get();
  $('slStill').checked = !!c.still; $('slUntil').value = c.until_flag !== undefined ? String(c.until_flag) : '';
  $('slFav').value = c.favours !== undefined ? String(c.favours) : ''; $('slRev').checked = !!c.revenge;
  $('slRev').onchange = () => { set({ revenge: $('slRev').checked || undefined }); drawMap(); };
  $('slFav').onchange = () => {
    const v = $('slFav').value.trim(), n = parseNum(v);
    if (v && !(n >= 0 && n < 60 || n >= 0x80 && n < 0xBC)) { status('a character id (0-59) or a monster unit (0x80-0xBB)', 'err'); return; }
    if (v && $('slUntil').value.trim()) { status('"attacks first" and "doesn\'t move until flag" share the slot\'s +50: one of them', 'err'); return; }
    set({ favours: v || undefined });
  };
  $('slStill').onchange = () => { set({ still: $('slStill').checked || undefined }); drawMap(); };
  $('slUntil').onchange = () => {
    const v = $('slUntil').value.trim(), n = parseNum(v);
    if (v && !(n > 0 && n < 0x1000)) { status('a flag id: 0x1-0xFFF', 'err'); return; }
    set({ until_flag: v || undefined }); drawMap();
  };
}
// the selected monster's AI on the map: its leash, the region that wakes it, where it goes or whom it keeps by
function drawAi(c, ppc) {
  const s = S.selSlot;
  if (!s || !S.battle || (s.sl.added === undefined && (s.sl.id < 0 || s.sl.id === 0x5B))) return;
  const t = s.t, sl = s.sl, tab = S.battle.tables.find((q) => q.table === t) || {};
  const v = sl.added !== undefined ? (S.config.battle.add[sl.added] || {}).ai : slotCfg(`${t}:${sl.slot}`).ai;
  const [x, y] = slotPos(t, sl);
  c.save(); c.strokeStyle = '#ffb27a'; c.fillStyle = 'rgba(255,178,122,.13)'; c.lineWidth = 2; c.setLineDash([5, 4]);
  const poly = (pts) => { c.beginPath(); pts.forEach(([px, py], i) => { const [qx, qy] = cellScreen(px, py); if (i) c.lineTo(qx, qy); else c.moveTo(qx, qy); }); c.closePath(); c.fill(); c.stroke(); };
  const leash = (cx, cy, n) => poly([[cx - n - 0.5, cy], [cx, cy - n - 0.5], [cx + n + 0.5, cy], [cx, cy + n + 0.5]]);   // cells by steps
  const rect = (x0, y0, x1, y1) => poly([[x0 - 0.5, y0 - 0.5], [x1 + 0.5, y0 - 0.5], [x1 + 0.5, y1 + 0.5], [x0 - 0.5, y1 + 0.5]]);
  const line = (p) => { const [ax, ay] = cellScreen(x, y), [bx, by] = cellScreen(p[0], p[1]); c.setLineDash([]); c.beginPath(); c.moveTo(ax, ay); c.lineTo(bx, by); c.stroke(); arrowHead(c, ax, ay, bx, by); c.setLineDash([5, 4]); };
  let m;
  if (typeof v === 'string') {
    const w = v.trim().toLowerCase();
    if (w === 'hold') leash(x, y, 2);
    else if (w === 'guard') leash(x, y, 4);
    else if ((m = w.match(/^wait\s+(\d+)$/))) { leash(x, y, 2); c.strokeStyle = '#ff6b6b'; rect(x - +m[1], y - +m[1], x + +m[1], y + +m[1]); }
    else if ((m = w.match(/^guard\s+(0x[0-9a-f]+)$/))) { const b = battleUnits().find((q) => q.unit === parseInt(m[1], 16)); if (b) { const p = slotPos(b.t, b.sl); leash(p[0], p[1], 4); line(p); } }
    else if ((m = w.match(/^go\s+(-?\d+)\s*,\s*(-?\d+)$/))) line([+m[1], +m[2]]);
    else if ((m = w.match(/^patrol\s+(.+)$/))) {             // the route, and the box that stops it (3 cells around)
      const pts = [[x, y]].concat((m[1].match(/-?\d+\s*,\s*-?\d+/g) || []).map((q) => q.split(',').map(Number)));
      c.setLineDash([]); c.beginPath(); pts.forEach(([px, py], i) => { const [qx, qy] = cellScreen(px, py); if (i) c.lineTo(qx, qy); else c.moveTo(qx, qy); }); c.stroke(); c.setLineDash([5, 4]);
      const xs = pts.map((q) => q[0]), ys = pts.map((q) => q[1]);
      c.strokeStyle = '#ff6b6b'; rect(Math.min(...xs) - 3, Math.min(...ys) - 3, Math.max(...xs) + 3, Math.max(...ys) + 3);
    }
  } else if (!v && sl.ai && sl.ai.mode !== 15) {         // the base battle's orders: the current one, and the triggers' regions
    const o = sl.ai.orders[sl.ai.mode];
    if (o && o[0] !== 0xFF) {
      const p = aiTarget(o[0], tab, x, y)[1];
      if (p) { if (!(o[1] & 2)) leash(p[0], p[1], o[2] === 1 ? 2 : 4); if (p[0] !== x || p[1] !== y) line(p); }
    }
  }
  if (!v && sl.ai) for (const tr of sl.ai.triggers) {
    const r = tr[0] !== 0xFF && (tr[1] & 0x10) ? (tab.regions || [])[tr[0] & 0x7F] : null;
    if (r) { const b = regionBox(r); c.strokeStyle = '#ff6b6b'; c.fillStyle = 'rgba(255,107,107,.08)'; rect(b[0], b[1], b[2], b[3]); }
  }
  c.restore();
}
// "cast Name = unit 0x8A" at the top of the script: a name for a battle unit
function nameUnit(unit, suggestion) {
  const cd = $('code'); const have = cd.value.match(new RegExp(`^cast\\s+(\\S[^=]*?)\\s*=\\s*(?:unit|actor)\\s+0x${unit.toString(16)}\\b`, 'mi'));
  if (have) { status(`unit 0x${unit.toString(16).toUpperCase()} is ${have[1]} in the script`); return have[1]; }
  let nm = prompt(`A name for unit 0x${unit.toString(16).toUpperCase()} in the script:`, suggestion.replace(/[^\w' -]/g, '').trim() || 'Enemy');
  if (!nm) return null;
  nm = nm.trim().replace(/[^\w' -]/g, '');
  const lines = cd.value.split('\n'); let i = 0;
  while (i < lines.length && (/^\s*#/.test(lines[i]) || /^(define|cast)\b/.test(lines[i]) || !lines[i].trim())) i++;
  lines.splice(i, 0, `cast ${nm} = unit 0x${unit.toString(16).toUpperCase()}`);
  setCode(lines.join('\n')); edited();
  status(`${nm} = unit 0x${unit.toString(16).toUpperCase()}: use the name in battle events (when ${nm} falls:, ${nm}: lines, [${nm} walks to X,Z])`, 'ok');
  return nm;
}

// the tables with units, each with its slots and the scene's added monsters (sl.added = index in "add")
function slotTables() {
  const add = (S.config.battle && S.config.battle.add) || [];
  return S.battle.tables.filter((t) => t.slots.some((sl) => sl.x !== -1) || add.some((a) => parseNum(a.table) === t.table)).map((t) => ({
    table: t.table,
    slots: t.slots.concat(add.map((a, k) => ({ a, k })).filter(({ a }) => parseNum(a.table) === t.table)
      .map(({ a, k }) => ({ slot: 'add' + k, added: k, id: a.force ? -1 : 0, force: !!a.force, x: parseNum(a.x), y: parseNum(a.y) }))) }));
}
const isPlace = (sl) => (sl.added === undefined || sl.force) && (sl.id < 0 || sl.id === 0x5B);   // a force place or a guest
// on the map: its cell (the scene's, else the base battle's) isn't x = -1, the table's mark for an unused slot
const slotOn = (t, sl) => slotPos(t, sl)[0] !== -1;
function drawSlots(c, ppc) {
  const r = Math.max(8, Math.min(18, ppc * 0.45));
  for (const t of slotTables()) for (const sl of t.slots) {
    if (!slotOn(t.table, sl)) continue;
    const removed = sl.added === undefined && slotCfg(`${t.table}:${sl.slot}`).remove;
    const [sx, sy] = cellScreen(...slotPos(t.table, sl));
    const sel = S.selSlot && S.selSlot.t === t.table && S.selSlot.slot === sl.slot;
    c.globalAlpha = removed ? 0.35 : 1;
    if (isPlace(sl)) {                                 // the force's places (and guests); added ones gold-edged
      c.fillStyle = 'rgba(94,160,255,.55)'; c.strokeStyle = sel ? '#fff' : sl.force ? '#e8c46a' : '#0b1020'; c.lineWidth = sel || sl.force ? 3 : 1.5;
      c.fillRect(sx - r * 0.7, sy - r * 0.7, r * 1.4, r * 1.4); c.strokeRect(sx - r * 0.7, sy - r * 0.7, r * 1.4, r * 1.4);
      if (removed) { c.strokeStyle = '#ff6b6b'; c.lineWidth = 3; c.beginPath(); c.moveTo(sx - r * 0.7, sy - r * 0.7); c.lineTo(sx + r * 0.7, sy + r * 0.7); c.moveTo(sx + r * 0.7, sy - r * 0.7); c.lineTo(sx - r * 0.7, sy + r * 0.7); c.stroke(); }
      c.globalAlpha = 1;
      continue;
    }
    const m = slotMonster(t.table, sl);
    c.fillStyle = m.missing ? 'rgba(255,80,80,.75)' : 'rgba(230,120,90,.55)'; c.strokeStyle = sel ? '#fff' : '#0b1020'; c.lineWidth = sel ? 3 : 1.5;
    c.beginPath(); c.arc(sx, sy, r, 0, 7); c.fill(); c.stroke();
    const im = m.tag !== undefined ? monImage(m.tag, m.src) : null;
    if (im) { const sc = (r * 2.2) / Math.max(im.width, im.height); c.drawImage(im, sx - im.width * sc / 2, sy - im.height * sc / 2 - r * 0.2, im.width * sc, im.height * sc); }
    if (sl.added !== undefined) { c.strokeStyle = '#e8c46a'; c.lineWidth = 2; c.beginPath(); c.arc(sx, sy, r + 3, 0, 7); c.stroke(); }
    const scfg = sl.added === undefined ? slotCfg(`${t.table}:${sl.slot}`) : (S.config.battle.add[sl.added] || {});
    if (scfg.ally) { c.strokeStyle = '#5ea0ff'; c.lineWidth = 3; c.beginPath(); c.arc(sx, sy, r + 1.5, 0, 7); c.stroke(); }   // fights for the force
    if (scfg.reserve) { c.strokeStyle = '#cfd6e6'; c.lineWidth = 2; c.setLineDash([3, 3]); c.beginPath(); c.arc(sx, sy, r + 5, 0, 7); c.stroke(); c.setLineDash([]); }   // waits off the field
    if (scfg.still || scfg.until_flag) {                 // never moves (a square), or not until its flag (dashed square)
      c.strokeStyle = '#ffd479'; c.lineWidth = 2; if (!scfg.still) c.setLineDash([3, 2]);
      c.strokeRect(sx - r - 3, sy - r - 3, 2 * r + 6, 2 * r + 6); c.setLineDash([]);
    }
    if (removed) { c.strokeStyle = '#ff6b6b'; c.lineWidth = 3; c.beginPath(); c.moveTo(sx - r, sy - r); c.lineTo(sx + r, sy + r); c.moveTo(sx + r, sy - r); c.lineTo(sx - r, sy + r); c.stroke(); }
    if (ppc > 10 && !(S.playing || S.t > 0)) {          // while the timeline plays, the units carry their names
      c.font = '10px sans-serif'; c.textAlign = 'center'; c.textBaseline = 'top';
      const u = ro() ? null : unitOf(t.table, sl.slot), lab = m.name + (u !== undefined && u !== null ? ` \u00b7 ${u.toString(16).toUpperCase()}` : '');
      c.lineWidth = 3; c.strokeStyle = 'rgba(0,0,0,.8)'; c.strokeText(lab, sx, sy + r + 2); c.fillStyle = '#ffd9cf'; c.fillText(lab, sx, sy + r + 2);
    }
    c.globalAlpha = 1;
  }
}
function slotAt(sx, sy) {
  if (!S.battle) return null;
  const r = Math.max(9, Math.min(18, pxPerCell() * 0.5));
  for (const t of slotTables()) for (const sl of t.slots) {
    if (!slotOn(t.table, sl)) continue;
    const [x, y] = cellScreen(...slotPos(t.table, sl));
    if (Math.hypot(x - sx, y - sy) <= r) return { t: t.table, slot: sl.slot, sl };
  }
  return null;
}
function moveSlot(sel, cx, cz) {
  const x = Math.round(cx), y = Math.round(cz);
  if (sel.sl.added !== undefined) { const a = S.config.battle.add[sel.sl.added]; a.x = x; a.y = y; }
  else { const key = `${sel.t}:${sel.slot}`, c = slotCfg(key); setSlotCfg(key, Object.assign({}, c, x === sel.sl.x && y === sel.sl.y ? { x: undefined, y: undefined } : { x, y })); }
  S.dirty = true; $('cfgOut').textContent = JSON.stringify(S.config, null, 2);
}
// ---- the Battle tab (9 Nov 2026): a battle as a whole: its units (monster, level and stats, cell, facing, whether it
// is on the field, its AI in words, what it holds, its name in the script), the force's places and guests, the exits
// and the battle's events. A unit's row selects it on the map (its settings stay the inspector's)
const FACE8 = ['north', 'north-east', 'east', 'south-east', 'south', 'south-west', 'west', 'north-west'];
const FACE_ARROW = ['&uarr;', '&nearr;', '&rarr;', '&searr;', '&darr;', '&swarr;', '&larr;', '&nwarr;'];
// a scene.json "facing" (a compass word or 0-7) as its word, '' for none
const faceWord = (v) => (v === undefined || v === null || v === '' ? '' : /^(\d+|0x[0-9a-f]+)$/i.test(String(v)) ? FACE8[parseNum(v)] || ''
  : String(v).trim().toLowerCase().replace(/\s+/g, '-'));
// one more force place, beside the last one, 12 at most: the table's next unused place (x = -1) gets a cell (scene.json
// "slots" x, y), else a new one after its slots ("add" {table, force, x, y})
function addPlace() {
  const t = slotTables().find((q) => q.slots.some(isPlace)) || slotTables()[0];
  if (!t) return;
  const live = t.slots.filter((sl) => isPlace(sl) && sl.id === -1 && slotOn(t.table, sl) && !unitCfg(t.table, sl).remove);
  if (live.length >= 12) { status('the force fields 12 at most: this battle has 12 places', 'err'); return; }
  const [x, y] = live.length ? slotPos(t.table, live[live.length - 1]) : [32, 32];
  const spare = t.slots.find((sl) => sl.added === undefined && sl.id === -1 && !slotOn(t.table, sl));
  if (spare) {
    const key = `${t.table}:${spare.slot}`;
    setSlotCfg(key, Object.assign({}, slotCfg(key), { x: x + 1, y, remove: undefined }));
    S.selSlot = { t: t.table, slot: spare.slot, sl: spare };
  } else {
    const b = S.config.battle; b.add = b.add || [];
    b.add.push({ table: t.table, force: true, x: x + 1, y });
    const k = b.add.length - 1;
    S.selSlot = { t: t.table, slot: 'add' + k, sl: { slot: 'add' + k, added: k, id: -1, force: true } };
  }
  S.selChest = null; S.sel = -1; S.dirty = true; $('cfgOut').textContent = JSON.stringify(S.config, null, 2);
  inspector(); drawMap(); renderBattle();
  status('a new force place: drag it where it goes', 'ok');
}
let battleTimer = null, battleKey = '';
// after map redraws, at most every 250 ms, and only when what the tab shows changed (a rebuild under the mouse loses
// clicks and the scroll position)
function scheduleBattle() {
  if (battleTimer || !S.battle || !$('rtab-battle').classList.contains('on')) return;
  battleTimer = setTimeout(() => {
    battleTimer = null;
    const c = S.config || {};
    const key = JSON.stringify([S.name, c.battle, c.links, S.selSlot && [S.selSlot.t, S.selSlot.slot], $('code').value]);
    if (key !== battleKey) renderBattle();
  }, 250);
}
function scriptCasts() {                          // {unit: name} from "cast NAME = unit 0xNN"
  const out = {};
  for (const m of $('code').value.matchAll(/^cast\s+(\S[^=]*?)\s*=\s*(?:unit|actor)\s+(0x[0-9a-f]+|\d+)\s*$/gim)) out[parseNum(m[2])] = m[1];
  return out;
}
// the monster record of a slot's monster (level, HP, MP, attack, defense, agility, move, luck: tools/monsters)
const monStats = (m) => (m && m.tag !== undefined ? ((S.monNames || {})[m.tag] || {})[m.src] : null) || null;
// a battle's extras on an original disc (tools/editor/original.py battle_extras, scenes/sdk/battle_extras.c): a unit's
// own stats ("stats" on its slot or "add" entry: the numbers it shows on Normal), the light and the weather
const EXTRAS_DISCS = ['S3', 'PD', 'S2', 'S1'];
const extrasOn = () => !!S.orig && EXTRAS_DISCS.includes(ORIG);
const STAT_FIELDS = [['level', 'Lv', 1, 99], ['hp', 'HP', 1, 999], ['mp', 'MP', 0, 250], ['attack', 'Atk', 0, 250],
  ['defence', 'Def', 0, 250], ['agility', 'Agi', 0, 250], ['move', 'Mv', 0, 15], ['luck', 'Luck', 0, 250]];
const ownStat = (st, k) => (st ? st[k === 'defence' ? 'defense' : k] : undefined);
function statsBox(cur, st) {
  cur = cur || {};
  return `<div class="ustats" title="This unit's own numbers (empty: the monster's, shown greyed). Other units of the same monster keep theirs. They are what it shows on Normal: held items and the harder difficulties work on them as on any monster. Built into the battle as code (after deployment; reinforcements when they arrive)">
    <span>own stats</span>${STAT_FIELDS.map(([k, l, lo, hi]) => `<label>${l} <input type="number" data-stat="${k}" min="${lo}" max="${hi}" value="${cur[k] ?? ''}" placeholder="${ownStat(st, k) ?? ''}"></label>`).join('')}
    <button id="slStatsOff" title="Back to the monster's own numbers">as the monster</button></div>`;
}
function bindStats(get, set) {
  const put = (o) => { set(Object.keys(o).length ? o : undefined); drawMap(); renderBattle(); };
  for (const i of document.querySelectorAll('[data-stat]')) i.onchange = () => {
    const o = Object.assign({}, get() || {}), k = i.dataset.stat, [, , lo, hi] = STAT_FIELDS.find((f) => f[0] === k);
    if (i.value === '') delete o[k];
    else { o[k] = Math.max(lo, Math.min(hi, Math.round(+i.value))); i.value = o[k]; }
    put(o);
  };
  if ($('slStatsOff')) $('slStatsOff').onclick = () => { for (const i of document.querySelectorAll('[data-stat]')) i.value = ''; put({}); };
}
// the light's presets: the colour the screen fades in to (R, G, B, -255..255), the map light's brightness (percent)
// and tint (R, G, B, -31..31); "night" is the one checked in Beetle on S3 (orig_extras_test.py)
const LIGHT_PRESETS = {
  dusk: { screen: [48, 16, -24], level: 90, tint: [2, 0, -2] },
  night: { screen: [-40, -40, 24], level: 85, tint: [0, 0, 2] },
  dawn: { screen: [24, 8, 24], level: 95, tint: [1, 0, 1] },
  overcast: { screen: [-24, -24, -16], level: 85, tint: [0, 0, 0] },
};
function lightBox() {
  const b = S.config.battle || {}, li = b.light || {}, p = li.preset || (b.light ? 'custom' : '');
  const trio = (id, v, lo, hi) => [0, 1, 2].map((k) => `<input type="number" id="${id}${k}" min="${lo}" max="${hi}" value="${(v || [0, 0, 0])[k]}" style="width:52px">`).join('');
  const ang = li.angles || ['', ''];
  return `<div class="bhead">light and weather <span class="dim">(built into the battle as code: it comes back after each combat scene; the screen's tint comes off when the battle ends)</span></div>
    <div class="blight">
      <label title="Dusk, night, dawn, overcast: the screen's colour and the map light together. Custom: your own numbers">light <select id="lgPreset">
        <option value="">as the map</option>${Object.keys(LIGHT_PRESETS).map((k) => `<option value="${k}" ${p === k ? 'selected' : ''}>${k}</option>`).join('')}<option value="custom" ${p === 'custom' ? 'selected' : ''}>custom</option></select></label>
      <label title="Falling across the screen in front of the map and its units, behind the windows. A storm: heavier rain and now and then a lightning flash">weather <select id="lgWeather">
        ${[['', 'none'], ['rain', 'rain'], ['storm', 'storm'], ['snow', 'snow']].map(([v, w]) => `<option value="${v}" ${(b.weather || '') === v ? 'selected' : ''}>${w}</option>`).join('')}</select></label>
      ${b.light ? `<div class="lgnums">
        <label title="The colour the screen fades in to, added to everything on the field (the map, the units, the window frames; not the text): red, green, blue, -255..255">screen ${trio('lgS', li.screen, -255, 255)}</label>
        <label title="The map light's brightness: its colours scaled (100 as the map)">map light <input type="number" id="lgLevel" min="0" max="200" value="${li.level ?? 100}" style="width:56px">%</label>
        <label title="Added to the map light's colours (red, green, blue, -31..31): the map only, not the units">tint ${trio('lgT', li.tint, -31, 31)}</label>
        <label title="Where the light comes from: its tilt (about the x axis) and turn (about the y axis) in degrees. Empty: the map's own">from <input type="number" id="lgA0" value="${ang[0]}" placeholder="map's" style="width:60px"> <input type="number" id="lgA1" value="${ang[1]}" placeholder="map's" style="width:60px"> degrees</label>
      </div>` : ''}
    </div>`;
}
function bindLight() {
  if (!$('lgPreset')) return;
  const b = S.config.battle, done = () => { S.dirty = true; $('cfgOut').textContent = JSON.stringify(S.config, null, 2); renderBattle(); };
  $('lgPreset').onchange = () => {
    const v = $('lgPreset').value;
    if (!v) delete b.light;
    else if (v === 'custom') b.light = Object.assign({ screen: [0, 0, 0], level: 100, tint: [0, 0, 0] }, b.light || {}, { preset: 'custom' });
    else b.light = Object.assign({ preset: v }, JSON.parse(JSON.stringify(LIGHT_PRESETS[v])), b.light && b.light.angles ? { angles: b.light.angles } : {});
    done();
  };
  $('lgWeather').onchange = () => { if ($('lgWeather').value) b.weather = $('lgWeather').value; else delete b.weather; done(); };
  if (!$('lgLevel')) return;
  const clamp = (v, lo, hi) => Math.max(lo, Math.min(hi, Math.round(+v || 0)));
  const read = () => {
    const li = b.light;
    li.screen = [0, 1, 2].map((k) => clamp($('lgS' + k).value, -255, 255));
    li.tint = [0, 1, 2].map((k) => clamp($('lgT' + k).value, -31, 31));
    li.level = clamp($('lgLevel').value, 0, 200);
    if ($('lgA0').value === '' && $('lgA1').value === '') delete li.angles;
    else li.angles = [clamp($('lgA0').value, -360, 360), clamp($('lgA1').value, -360, 360)];
    li.preset = 'custom';
    done();
  };
  for (const id of ['lgS0', 'lgS1', 'lgS2', 'lgT0', 'lgT1', 'lgT2', 'lgLevel', 'lgA0', 'lgA1']) $(id).onchange = read;
}
function unitCfg(t, sl) { return sl.added !== undefined ? ((S.config.battle || {}).add || [])[sl.added] || {} : slotCfg(`${t}:${sl.slot}`); }
function unitState(t, sl) {                       // [kind, words]: on the field, a reinforcement, an ally, not on it
  const c = unitCfg(t, sl), base = sl.added === undefined;
  if (c.remove) return ['off', 'not on the field'];
  // a barrel (0x5F) or another inert unit (slot flag 0x40): on the field but not needed for victory
  if ((base && (sl.flags & 0x40)) || slotMonster(t, sl).id === 0x5F) return ['inert', 'not needed for victory'];
  if (c.reserve || (base && sl.group >= 2)) return ['res', 'a reinforcement'];          // group 2+: waits off the field
  if (c.ally || (base && sl.side === 0)) return ['ally', 'an ally'];                     // side 0: fights for the force
  return ['on', 'on the field'];
}
function unitAiWords(t, sl) {
  const c = unitCfg(t, sl), tab = S.battle.tables.find((q) => q.table === t) || {}, [x, y] = slotPos(t, sl);
  const w = [c.ai ? (typeof c.ai === 'string' ? aiPresetWords(c.ai) : 'custom (scene.json)')
    : sl.added !== undefined ? 'as the slot it copies' : sl.ai ? aiWords(sl.ai, tab, x, y) : ''];
  if (c.still) w.push('never moves');
  if (c.until_flag) w.push(`doesn't move until flag ${c.until_flag}`);
  if (c.favours !== undefined) w.push(`attacks ${c.favours} first`);
  if (c.revenge) w.push('whoever hit it last first');
  if (!c.ai && sl.added === undefined && sl.flags && w.length === 1) w.push(aiFlagWords(sl.flags, sl.ai ? sl.ai.unit50 : 0));
  return w.filter(Boolean).join('; ');
}
// the AI in a few words for the Battle tab's list (the whole of it in the cell's tooltip: unitAiWords)
const STATE_SHORT = { on: '', res: 'reinf.', ally: 'ally', off: 'off', inert: 'inert' };
function unitAiShort(t, sl) {
  const c = unitCfg(t, sl), tab = S.battle.tables.find((q) => q.table === t) || {}, [x, y] = slotPos(t, sl);
  const chips = [];
  const hex = (u) => u.toString(16).toUpperCase();
  let main;
  if (c.ai && typeof c.ai === 'string') {
    const v = c.ai.trim().toLowerCase(); let m;
    main = v === 'attack' ? 'attacks' : v === 'hold' ? 'holds' : (m = v.match(/^wait\s+(\d+)/)) ? `waits (${m[1]})`
      : (m = v.match(/^guard\s+0x([0-9a-f]+)/)) ? `guards ${m[1].toUpperCase()}` : (m = v.match(/^go\s+(-?\d+)\s*,\s*(-?\d+)/)) ? `&rarr; ${m[1]},${m[2]}`
      : v.startsWith('patrol') ? 'patrols' : v;
  } else if (c.ai) main = 'custom';
  else if (sl.added !== undefined) main = '<span class="dim">as copied</span>';
  else if (!sl.ai) main = '';
  else {
    const o = sl.ai.mode === 15 ? null : sl.ai.orders[sl.ai.mode], tg = o ? o[0] : 0xFF;
    if (tg === 0xFF) main = 'attacks';
    else if (tg >= 50 && tg < 83) { const p = (tab.points || [])[tg - 50]; main = p && p[0] === x && p[1] === y ? 'holds' : p ? `${o[1] & 2 ? '&rarr;' : 'near'} ${p[0]},${p[1]}` : 'to a point'; }
    else if (tg >= 0x80 && tg <= 0xA0) main = `guards ${hex(tg)}`;
    else if (tg >= 192 && tg <= 224) main = 'patrols';
    else if (tg === 0) main = '&rarr; leader';
    else if (tg === 1 || (ORIG === 'S1' && tg < 50)) main = 'chases';
    else if (tg === 2) main = '&rarr; its unit';
    else main = `&rarr; char ${tg}`;
    if ((sl.ai.triggers || []).some((tr) => tr[0] !== 0xFF && tr[1] & 0x10)) chips.push('<span class="chip" title="a hero entering a region changes its orders">&#9873;</span>');
    const fl = sl.flags || 0;
    if (fl & 0x02) chips.push('<span class="chip">still</span>');
    if (fl & 0x08) chips.push('<span class="chip">waits flag</span>');
    if (fl & 0x10) chips.push('<span class="chip">picks</span>');
    if (fl & 0x404) chips.push('<span class="chip">revenge</span>');
  }
  if (c.still) chips.push('<span class="chip">still</span>');
  if (c.until_flag) chips.push('<span class="chip">waits flag</span>');
  if (c.favours !== undefined) chips.push('<span class="chip">picks</span>');
  if (c.revenge) chips.push('<span class="chip">revenge</span>');
  return main + (chips.length ? ' ' + [...new Set(chips)].join('') : '');
}
function unitItem(t, sl) {
  if (sl.added !== undefined) { const a = unitCfg(t, sl); return a.item ? itemName(a.item) : ''; }
  return sl.item > 0 ? itemName(sl.item) : '';
}
function battleEvents() {                        // the script's battle events: [{line, title}]
  const out = [];
  $('code').value.split('\n').forEach((l, i) => {
    const m = /^(on battle start|after each action|when .+? falls|on victory|on defeat|event \S+?)\s*:\s*(#.*)?$/.exec(l);
    if (m) out.push({ line: i + 1, title: m[1] });
  });
  return out;
}
function selectUnit(t, slot) {
  const st = slotTables().find((q) => q.table === t), sl = st && st.slots.find((q) => String(q.slot) === String(slot));
  if (!sl) return;
  S.selSlot = { t, slot: sl.slot, sl }; S.selChest = null; S.selEntry = null; S.sel = -1;
  const [ix, iy] = cellToImg(...slotPos(t, sl));
  S.view.px = ix - map.clientWidth / 2 / S.view.zoom; S.view.py = iy - map.clientHeight / 2 / S.view.zoom;
  inspector(); drawMap(); renderBattle();
}
function renderBattle() {
  if (!$('rtab-battle').classList.contains('on')) return;
  const box = $('battleOut');
  if (!S.battle || !S.config) {
    box.innerHTML = '<span class="dim">Open a battle: a battle scene of a Gaiden bank (New scene, bank 4 or 5, a battle row), '
      + 'or a game battle (Game scenes) to read.</span>';
    return;
  }
  battleKey = JSON.stringify([S.name, S.config.battle, S.config.links, S.selSlot && [S.selSlot.t, S.selSlot.slot], $('code').value]);
  const casts = scriptCasts(), units = battleUnits(), byKey = {}, named = Object.keys(casts).length > 0;
  for (const u of units) byKey[`${u.t}:${u.sl.slot}`] = u.unit;
  const n = (v) => (v === undefined || v === null ? '' : v);
  const rows = [], places = [], sum = { on: [], res: 0, ally: 0, off: 0, inert: 0 };
  for (const t of slotTables()) for (const sl of t.slots) {
    if (!slotOn(t.table, sl)) continue;
    const [x, y] = slotPos(t.table, sl), sel = S.selSlot && S.selSlot.t === t.table && String(S.selSlot.slot) === String(sl.slot);
    if (isPlace(sl) || (sl.added === undefined && TOKENS.has(sl.id))) {       // the force's places, guests, X019's tokens
      const c = unitCfg(t.table, sl), guest = sl.id === 0x5B || sl.id === -3;
      places.push({ t: t.table, sl, x, y, sel, removed: !!c.remove, added: sl.added !== undefined,
        face: faceWord(c.facing) || (sl.added === undefined ? FACE8[sl.facing] : ''),
        who: guest ? ((S.castById[sl.char] || {}).name || `character ${sl.char}`) : sl.id > 0 ? `X019 token 0x${sl.id.toString(16).toUpperCase()}` : null });
      continue;
    }
    const m = slotMonster(t.table, sl), st0 = monStats(m), [kind, words] = unitState(t.table, sl), unit = byKey[`${t.table}:${sl.slot}`];
    // with stats of its own (an original disc's extras): those, marked, in place of the monster's
    const ov = (extrasOn() && unitCfg(t.table, sl).stats) || null;
    const st = ov && st0 ? Object.assign({}, st0, ...STAT_FIELDS.filter(([k]) => ov[k] !== undefined).map(([k]) => ({ [k === 'defence' ? 'defense' : k]: ov[k] }))) : st0;
    const n = (v, k) => (v === undefined || v === null ? '' : ov && k && ov[k] !== undefined ? `<b class="own" title="its own (the monster's: ${ownStat(st0, k)})">${v}</b>` : v);
    if (kind === 'on') sum.on.push(st); else sum[kind]++;
    const img = m.tag !== undefined ? `<img src="/monster/${m.tag}/${m.src}_map.png" alt="" onerror="this.style.visibility='hidden'">` : '';
    const face = faceWord(unitCfg(t.table, sl).facing) || (sl.added === undefined ? FACE8[sl.facing] || '' : '');
    rows.push(`<tr data-t="${t.table}" data-slot="${sl.slot}" class="${kind}${sel ? ' sel' : ''}" title="table ${t.table} slot ${sl.slot}${sl.added !== undefined ? ' (added)' : ''}">
      <td class="u">${unit !== undefined ? unit.toString(16).toUpperCase() : ''}</td>${named ? `<td>${esc(casts[unit] || '')}</td>` : ''}
      <td class="mon">${img}<span class="${m.missing ? 'bad' : ''}">${esc(m.missing && st ? st.name : m.name)}</span>${m.missing && !S.template ? ' <span class="bad" title="The build refuses a monster the bank lacks: add it to the bank (Monsters...) or give the slot one of the bank\'s">not in the bank</span>' : ''}${sl.added === undefined && sl.ai && sl.ai.boss ? ' <span class="badge" title="slot +16 bit 4: the default-target search skips it (SF3Tools: boss)">boss</span>' : ''}</td>
      <td class="num">${st ? n(st.level, 'level') : ''}</td><td class="num">${st ? n(st.hp, 'hp') : ''}</td><td class="num">${st ? n(st.mp, 'mp') : ''}</td>
      <td class="num">${st ? n(st.attack, 'attack') : ''}</td><td class="num">${st ? n(st.defense, 'defence') : ''}</td><td class="num">${st ? n(st.agility, 'agility') : ''}</td><td class="num">${st ? n(st.move, 'move') : ''}</td>
      <td class="cell" title="cell ${x},${y}${face ? ', facing ' + face : ''}">${x},${y} ${FACE_ARROW[FACE8.indexOf(face)] || ''}</td><td class="ai" title="${esc(unitAiWords(t.table, sl))}">${unitAiShort(t.table, sl)}</td>
      <td class="state" title="${esc(words)}">${STATE_SHORT[kind]}${unitItem(t.table, sl) ? ` <span class="holds" title="holds ${esc(unitItem(t.table, sl))}: dropped when it falls">&#9670;</span>` : ''}</td></tr>`);
  }
  const lv = sum.on.filter(Boolean).map((s) => s.level), hp = sum.on.filter(Boolean).reduce((a, s) => a + (s.hp || 0), 0);
  const exits = [[1, 'victory'], [2, 'defeat'], [62, 'retreat']].map(([d, w]) => {
    const l = (S.config.links || []).find((q) => parseNum(q.door) === d);
    return `${w}: ${l ? `scene ${l.to[0]} entry ${parseNum(l.to[1])}` : 'as the base battle'}`;
  });
  const evs = battleEvents();
  const lacking = ro() ? 0 : units.filter((u) => slotMonster(u.t, u.sl).missing).length;
  box.innerHTML = `<div class="bsum">${lacking ? `<div class="bad">${lacking} unit${lacking > 1 ? 's hold monsters' : ' holds a monster'} bank ${S.bank} lacks: the build refuses the battle until each is replaced or added to the bank.</div>` : ''}
      <b>${sum.on.length}</b> enemies on the field${lv.length ? `, level ${Math.min(...lv)}-${Math.max(...lv)} (mean ${(lv.reduce((a, v) => a + v, 0) / lv.length).toFixed(1)}), ${hp} HP in all` : ''}${sum.res ? `; ${sum.res} reinforcement${sum.res > 1 ? 's' : ''}` : ''}${sum.ally ? `; ${sum.ally} all${sum.ally > 1 ? 'ies' : 'y'}` : ''}${sum.inert ? `; ${sum.inert} not needed for victory (barrels)` : ''}${sum.off ? `; ${sum.off} not on the field` : ''}.
      The force: ${places.filter((p) => !p.who && !p.removed).length} places${places.some((p) => p.who) ? ', guests ' + places.filter((p) => p.who).map((p) => esc(p.who)).join(', ') : ''}.
      <div class="dim">${ro() ? 'A game battle (read only)' : S.orig ? origWords() : `On ${esc(S.battle.x1 || '')}, ${S.battle.tag} battle ${S.battle.battle_id.toString(16)}`}${S.template ? '' : '; ' + exits.join('; ')}.</div>
      ${S.orig ? `<div class="bnew">${S.orig.nb ? `<button id="bNewEdit" title="Where the story leads into it, where a loss sends the force${S.orig.entry > 1 ? '' : ', which of the base battle\'s story hooks it keeps'}">Way in and story...</button> <button id="bNewDel">${S.orig.entry > 1 ? 'Delete this battle' : 'Delete this new battle' + ((S.fit && S.fit.row_battles || []).length > 1 ? ' and its row\'s others' : '')}</button>`
        : ORIG_ADDS ? '<button id="bNew" title="A copy of this battle in a row the game never reaches (or in a row that holds copies of it already), with its own id, led into from a scene\'s exit until it is won">New battle like this one...</button>' : ''}
        ${!S.orig.nb && S.origCanEvents && !S.origEvents ? '<button id="bEvents" title="Lines, win and lose rules, reinforcements, AI changes: battle events of your own beside the game\'s story (which still runs first)">Add battle events</button>' : ''}
        ${!S.orig.nb ? '<button id="bStory" title="What the game\'s own code does in this battle (its hooks), outlined">The game\'s story</button>' : ''}</div>` : ''}</div>
    ${S.orig ? `<div class="bhead">what fits <span class="dim">(checked as you edit: the engine's counts, this battle's sprite sheet, the scene's memory)</span></div><div id="origFit" class="ofit">${fitWords(S.fit)}</div>` : ''}
    ${extrasOn() ? lightBox() : ''}
    <table class="bunits"><thead><tr><th title="the unit's number in battle events (0x80 on)">unit</th>${named ? '<th title="its name in the script (cast NAME = unit 0x..)">name</th>' : ''}<th>monster</th>
      <th title="level">Lv</th><th>HP</th><th>MP</th><th title="attack">Atk</th><th title="defense">Def</th><th title="agility">Agi</th><th title="move">Mv</th>
      <th title="its cell and the way it faces at the start">cell</th><th title="How it fights (hover a unit's for the whole of it)">AI</th><th></th></tr></thead><tbody>${rows.join('')}</tbody></table>
    <div class="bhead">the force's places <span class="dim">(filled in this order; members past the last place wait in reserve)</span></div>
    <div class="bplaces">${(() => { let k = 0; return places.map((p) => `<span data-t="${p.t}" data-slot="${p.sl.slot}" class="bplace${p.sel ? ' sel' : ''}${p.removed ? ' gone' : ''}${p.added ? ' added' : ''}" title="table ${p.t} slot ${p.sl.slot}${p.removed ? ': taken away' : ''}${p.added ? ' (added)' : ''}">${p.who ? esc(p.who) : p.removed ? 'taken away' : 'place ' + (++k)}: ${p.x},${p.y} ${p.face}</span>`).join(''); })() || '<span class="dim">none</span>'}
      ${ro() ? '' : '<button id="bAddPlace" title="One more place for a force member, beside the last one (12 at most): drag it where it goes">+ place</button>'}</div>
    <div class="bhead">the battle's events</div>
    <div class="bevents">${evs.map((e) => `<span data-line="${e.line}">${esc(e.title)}</span>`).join('') || '<span class="dim">none in the script (Help: on battle start, after each action, when NAME falls, on victory, on defeat)</span>'}</div>`;
  for (const r of box.querySelectorAll('[data-slot]')) r.onclick = () => selectUnit(+r.dataset.t, r.dataset.slot);
  if ($('bAddPlace')) $('bAddPlace').onclick = addPlace;
  bindLight();
  renderFit();
  const fail = (x) => status(x.message, 'err');
  if ($('bNew')) $('bNew').onclick = () => (S.dirty ? save() : Promise.resolve()).then(() => newBattleDialog(false)).catch(fail);
  if ($('bNewEdit')) $('bNewEdit').onclick = () => newBattleDialog(true).catch(fail);
  if ($('bNewDel')) $('bNewDel').onclick = () => deleteNewBattle().catch(fail);
  if ($('bEvents')) $('bEvents').onclick = () => origEventsOn(ORIG_EVENTS_START).then(() => {
    S.dirty = true; document.querySelector('[data-rtab="script"]').click(); renderBattle();
    status('the Script tab now holds this battle\'s own events (empty them to drop them); Save keeps them', 'ok');
  }).catch(fail);
  if ($('bStory')) $('bStory').onclick = () => modal(`<div style="max-width:820px"><b>The game's own story in this battle</b> <span class="dim">(its code, outlined; it runs as it always did)</span>
    <pre class="mono" style="max-height:60vh;overflow:auto;white-space:pre-wrap">${esc(S.origOutline || '')}</pre></div>`);
  for (const e of box.querySelectorAll('[data-line]')) e.onclick = () => { document.querySelector('[data-rtab="script"]').click(); goLine(+e.dataset.line); };
}

function slotInspector(box) {
  const { t, sl } = S.selSlot, b = S.config.battle;
  if (ro()) {                                         // a game scene: read only
    const m = slotMonster(t, sl);
    box.innerHTML = `<span class="title">${sl.id < 0 || sl.id === 0x5B ? 'Force place' : 'Monster: ' + esc(m.name)}</span>
      <span class="dim">table ${t} slot ${sl.slot}, cell ${sl.x},${sl.y}${sl.id >= 0 && sl.id !== 0x5B ? `; ${S.battle.tag} monster 0x${sl.id.toString(16)}, group ${sl.group}, side ${sl.side}` : ''}</span>
      ${sl.ai && sl.id >= 0 && sl.id !== 0x5B ? `<div class="dim" style="max-width:460px">AI: ${esc([aiWords(sl.ai, S.battle.tables.find((q) => q.table === t) || {}, sl.x, sl.y), aiFlagWords(sl.flags || 0, sl.ai.unit50)].filter(Boolean).join('; '))}</div>` : ''}`;
    return;
  }
  const [px, py] = slotPos(t, sl);
  const cellInputs = `<label>X <input id="slX" type="number" value="${px}"></label><label>Y <input id="slY" type="number" value="${py}"></label>`;
  const bindCell = () => { $('slX').onchange = $('slY').onchange = () => { moveSlot(S.selSlot, +$('slX').value, +$('slY').value); drawMap(); }; };
  // which way it faces at the start (scene.json "facing"; slot +16 bits 5-7): get / set the scene's value or none
  const faceSel = (cur, baseWord) => `<label title="Which way it faces when the battle starts (slot +16; north is up the map). Force members get their place's facing too">faces <select id="slFace"><option value="">${esc(baseWord)}</option>${FACE8.map((f) => `<option value="${f}" ${faceWord(cur) === f ? 'selected' : ''}>${f}</option>`).join('')}</select></label>`;
  const bindFace = (set) => { $('slFace').onchange = () => { set($('slFace').value || undefined); drawMap(); }; };
  if (sl.added !== undefined && sl.force) {           // a force place the scene adds
    const a = b.add[sl.added];
    box.innerHTML = `<span class="title">Added force place</span><span class="dim">table ${t}, after the base battle's slots: one more force member fights here (the force fills its places in table order)</span>
      ${cellInputs}${faceSel(a.facing, 'as the place it copies')}<button id="slDel">Remove</button>`;
    bindCell(); bindFace((v) => { if (v) a.facing = v; else delete a.facing; S.dirty = true; $('cfgOut').textContent = JSON.stringify(S.config, null, 2); });
    $('slDel').onclick = () => { b.add.splice(sl.added, 1); if (!b.add.length) delete b.add; S.selSlot = null; S.dirty = true; inspector(); drawMap(); };
    return;
  }
  if (sl.added !== undefined) {                       // a monster the scene adds
    const a = b.add[sl.added], bm = (S.bankMons && S.bankMons.monsters) || [];
    const barrel = (bm.find((x) => x.spec === a.monster) || {}).id === 0x5F;
    box.innerHTML = `<span class="title">${barrel ? 'Barrel' : 'Added monster'}</span><span class="dim">table ${t}, after the base battle's slots${barrel ? ': breaks when hit; its flag keeps it broken' : ' (AI settings of its first monster slot)'}</span>
      <label>monster <select id="slMon">${bm.map((x) => `<option value="${esc(x.spec)}" ${x.spec === a.monster ? 'selected' : ''} ${monOpt(x)}>${esc(x.name)} (${x.tag} ${x.src.toString(16)})${monOptWord(x)}</option>`).join('')}</select></label>
      <label>holds ${itemSelect('slItem', a.item)}</label>
      ${barrel ? `<label>flag <input id="slFlag" value="${esc(a.flag !== undefined ? String(a.flag) : '')}" style="width:70px"> <span class="dim">(set once broken)</span></label>` : AI_SELECT(true)}
      ${cellInputs}${faceSel(a.facing, 'as the slot it copies')}<button id="slDel">Remove</button>
      ${extrasOn() && !barrel ? statsBox(a.stats, monStats(slotMonster(t, sl))) : ''}
      <span class="dim">unit 0x${(unitOf(t, sl.slot) || 0).toString(16).toUpperCase()}</span> ${S.orig && !S.origEvents ? '' : '<button id="slName">Name it in the script</button>'}`;
    bindStats(() => a.stats, (v) => { if (v) a.stats = v; else delete a.stats; S.dirty = true; $('cfgOut').textContent = JSON.stringify(S.config, null, 2); });
    if ($('slName')) $('slName').onclick = () => nameUnit(unitOf(t, sl.slot), barrel ? 'Barrel' : 'Enemy');
    $('slMon').onchange = () => {
      a.monster = $('slMon').value;
      if ((bm.find((x) => x.spec === a.monster) || {}).id === 0x5F) { if (a.flag === undefined) a.flag = nextFlag(); } else delete a.flag;
      S.dirty = true; $('cfgOut').textContent = JSON.stringify(S.config, null, 2); inspector(); drawMap();
    };
    $('slItem').onchange = () => { if ($('slItem').value) a.item = $('slItem').value; else delete a.item; S.dirty = true; $('cfgOut').textContent = JSON.stringify(S.config, null, 2); };
    if ($('slFlag')) $('slFlag').onchange = () => { a.flag = $('slFlag').value.trim(); S.dirty = true; $('cfgOut').textContent = JSON.stringify(S.config, null, 2); };
    if ($('slAi')) aiControls(t, sl, () => a.ai, (v) => { if (v) a.ai = v; else delete a.ai; S.dirty = true; $('cfgOut').textContent = JSON.stringify(S.config, null, 2); },
      'the AI of the slot it copies (its "like", else the table\'s first monster)');
    if ($('slStill')) aiExtras(() => a, (o) => { for (const [k, v] of Object.entries(o)) { if (v === undefined) delete a[k]; else a[k] = v; } S.dirty = true; $('cfgOut').textContent = JSON.stringify(S.config, null, 2); });
    bindCell();
    bindFace((v) => { if (v) a.facing = v; else delete a.facing; S.dirty = true; $('cfgOut').textContent = JSON.stringify(S.config, null, 2); });
    $('slDel').onclick = () => { b.add.splice(sl.added, 1); if (!b.add.length) delete b.add; S.selSlot = null; S.dirty = true; inspector(); drawMap(); };
    return;
  }
  if (sl.id < 0 || sl.id === 0x5B) {
    const key = `${t}:${sl.slot}`, place = sl.id === -1;
    box.innerHTML = `<span class="title">${place ? 'Force place' : 'Guest place'}</span><span class="dim">table ${t} slot ${sl.slot}: ${place
      ? 'a force member stands here (the force fills its places in table order; members past the last place wait in reserve)'
      : `${esc((S.castById[sl.char] || {}).name || 'character ' + sl.char)} stands here`}; drag to move</span>${cellInputs}
      ${faceSel(slotCfg(key).facing, `as the base battle (${FACE8[sl.facing]})`)}
      ${place && sl.x === -1 ? '<button id="slUnuse" title="The base battle leaves this place unused (x = -1): back to that">Remove</button>'
      : place ? `<label title="X012 skips a place whose X is -1 without using up a member (0x06074CD0): one fewer member fights"><input type="checkbox" id="slRem" ${slotCfg(key).remove ? 'checked' : ''}> take this place away <span class="dim">(one fewer member fights)</span></label>` : ''}`;
    bindCell();
    bindFace((v) => setSlotCfg(key, Object.assign({}, slotCfg(key), { facing: v })));
    if ($('slRem')) $('slRem').onchange = () => { setSlotCfg(key, Object.assign({}, slotCfg(key), { remove: $('slRem').checked || undefined })); drawMap(); };
    if ($('slUnuse')) $('slUnuse').onclick = () => { setSlotCfg(key, {}); S.selSlot = null; inspector(); drawMap(); };
    return;
  }
  const m = slotMonster(t, sl), bm = (S.bankMons && S.bankMons.monsters) || [];
  const key = `${t}:${sl.slot}`, allKey = Object.keys(b.enemies || {}).find((k) => parseNum(k) === sl.id);
  const opts = bm.map((x) => `<option value="${esc(x.spec)}" ${x.spec === m.spec ? 'selected' : ''} ${x.spec === m.spec ? '' : monOpt(x)}>${esc(x.name)} (${x.tag} ${x.src.toString(16)} -> id ${x.id.toString(16)})${monOptWord(x)}</option>`).join('');
  box.innerHTML = `<span class="title">Monster slot</span>
    <span class="dim">table ${t} slot ${sl.slot}, cell ${sl.x},${sl.y}; the base battle has ${S.battle.tag} monster ${sl.id.toString(16)}${m.missing ? ' - <b style="color:var(--red)">not in the bank</b>' : ''}</span>
    <label>monster <select id="slMon"><option value="">(the base monster)</option>${opts}</select></label>
    <label><input type="checkbox" id="slAll" ${allKey !== undefined && !slotCfg(key).monster ? 'checked' : ''}> every slot of this base monster</label>
    ${cellInputs}
    <label><input type="checkbox" id="slRem" ${slotCfg(key).remove ? 'checked' : ''}> not on the field <span class="dim">(kept as a hidden reserve: the other units keep their numbers)</span></label>
    ${S.orig && !S.origEvents ? '' : `<label title="It waits off the field until a battle event brings it in: [Name arrives] (name it in the script first). Until then it doesn't count for victory."><input type="checkbox" id="slRes" ${slotCfg(key).reserve ? 'checked' : ''}> a reinforcement <span class="dim">(arrives on [Name arrives])</span></label>`}
    <label title="It fights for the force, on the AI (side 0, as S3's guests): an escort, a monster that helps. It isn't needed for victory."><input type="checkbox" id="slAlly" ${slotCfg(key).ally ? 'checked' : ''}> an ally <span class="dim">(fights the enemies on its own)</span></label>
    ${faceSel(slotCfg(key).facing, `as the base battle (${FACE8[sl.facing]})`)}
    ${AI_SELECT(false)}
    ${extrasOn() ? statsBox(slotCfg(key).stats, monStats(m)) : ''}
    <span class="dim">unit 0x${(unitOf(t, sl.slot) || 0).toString(16).toUpperCase()} in the battle's events</span> ${S.orig && !S.origEvents ? '' : `<button id="slName" title="cast Name = unit 0x.. at the top of the script: then the name works in battle events (when Name falls:, Name: lines, directions)">Name it in the script</button>
    <a href="#" onclick="openMonsters(${S.bank}); return false">Monsters of the bank...</a>`}`;
  if ($('slName')) $('slName').onclick = () => nameUnit(unitOf(t, sl.slot), m.name);
  const upd = () => {
    const v = $('slMon').value, all = $('slAll').checked, c = slotCfg(key);
    b.enemies = b.enemies || {};
    for (const k of Object.keys(b.enemies)) if (parseNum(k) === sl.id) delete b.enemies[k];
    if (v && all) b.enemies['0x' + sl.id.toString(16).toUpperCase()] = v;
    setSlotCfg(key, Object.assign({}, c, { monster: v && !all ? v : undefined, remove: $('slRem').checked || undefined,
      reserve: $('slRes') && $('slRes').checked && !$('slRem').checked || undefined, ally: $('slAlly').checked || undefined }));
    drawMap();
  };
  $('slMon').onchange = upd; $('slAll').onchange = upd; $('slRem').onchange = upd; if ($('slRes')) $('slRes').onchange = upd; $('slAlly').onchange = upd;
  const tab = S.battle.tables.find((q) => q.table === t) || {};
  aiControls(t, sl, () => slotCfg(key).ai, (v) => setSlotCfg(key, Object.assign({}, slotCfg(key), { ai: v })),
    sl.ai ? 'the base battle\'s: ' + [aiWords(sl.ai, tab, sl.x, sl.y), aiFlagWords(sl.flags || 0, sl.ai.unit50)].filter(Boolean).join('; ') : '');
  aiExtras(() => slotCfg(key), (o) => setSlotCfg(key, Object.assign({}, slotCfg(key), o)));
  bindStats(() => slotCfg(key).stats, (v) => setSlotCfg(key, Object.assign({}, slotCfg(key), { stats: v })));
  bindCell();
  bindFace((v) => setSlotCfg(key, Object.assign({}, slotCfg(key), { facing: v })));
}

// ---- the map painters (build 79): terrain, slope, vertex heights and event cells, kept as scene.json "map"
// edits (tools/mpd/mpd_edit.py); the build gives the scene its own copy of the map
const TERRAIN_COL = ['#1a1a1a', '#9ad0ff', '#6fbf4f', '#a88058', '#3f7f3a', '#1f5f2a', '#8a5a3a', '#e0c070',
  '#7d8590', '#3a6fd0', '#c060c0', '#f0e0a0', '#e05050', '#5080e0', '#f0f0f0', '#888888'];
const PAINT = { tool: '', brush: 'pen', terrain: 2, slope: 1, hmode: 'raise', hval: 4, evType: 3, evId: 0, move: 0, stroke: new Set(),
  tex: null, flipH: false, flipV: false, rot: 0 };
// the texture painter's palette: the map's textures a tile may use (server Maps.textures: an atlas, 32 x 32 each)
async function loadTextures() {
  if (!S.map || !S.map.key) return null;
  if (S.tex && S.tex.key === S.map.key) return S.tex;
  const t = await api('/api/maptex/' + S.map.key).catch(() => ({ available: false })); t.key = S.map.key;
  if (PAINT.tex !== null && !(t.available && (t.ids || []).includes(PAINT.tex))) PAINT.tex = null;
  if (t.available && t.ids && t.ids.length) { t.img = new Image(); t.img.onload = () => { renderPaintBar(); drawMap(); }; t.img.src = t.atlas; }
  S.tex = t; return t;
}
function tileAt(x, z) {
  const v = editOf('tiles', x, z); if (v !== undefined) return v;
  const g = baseGrid(); return g && g.tiles && g.tiles[z] ? g.tiles[z][x] : 0xFF;
}
function drawTile(c, x, z, w, ppc) {           // as tools/mpd/mpd_render.py draws tiles: rotation, then the flips
  const id = w & 0xFF, k = S.tex && S.tex.ids ? S.tex.ids.indexOf(id) : -1, [sx, sy] = cellScreen(x, z);
  if (id === 0xFF || k < 0 || !S.tex.img || !S.tex.img.complete) { c.fillStyle = 'rgba(0,0,0,.8)'; c.fillRect(sx - ppc / 2, sy - ppc / 2, ppc, ppc); return; }
  c.save(); c.translate(sx, sy);
  c.scale(w & 0x1000 ? -1 : 1, w & 0x2000 ? -1 : 1);
  if (S.tex.rotation) c.rotate(-((w >> 8) & 3) * Math.PI / 2);   // the engine turns tiles only with header flag 0x0002
  c.drawImage(S.tex.img, 32 * (k % 16), 32 * Math.floor(k / 16), 32, 32, -ppc / 2, -ppc / 2, ppc, ppc);
  c.restore();
}
const ek = (x, z) => x + ',' + z;
function mapEdits() { S.config.map = S.config.map || {}; return S.config.map; }
function editsChanged() {
  const m = S.config.map;
  if (m) { for (const k of Object.keys(m)) if (!Object.keys(m[k]).length) delete m[k]; if (!Object.keys(m).length) delete S.config.map; }
  S.dirty = true; $('cfgOut').textContent = JSON.stringify(S.config, null, 2); renderPaintBar(true);
  if (S.orig) origFitSoon(1200);                     // the row's own map: its size and what is left (what fits)
}
const editOf = (kind, x, z) => { const m = (S.config.map || {})[kind]; return m && ek(x, z) in m ? parseNum(m[ek(x, z)]) : undefined; };
const baseGrid = () => S.map.grids;
function terrainAt(x, z) { const v = editOf('terrain', x, z); return v !== undefined ? v : baseGrid().terrain[z][x]; }
function slopeAt(x, z) { const v = editOf('slope', x, z); return v !== undefined ? !!v : !!(baseGrid().terrain_flags[z][x] & 0x40); }
function eventAt(x, z) { const v = editOf('events', x, z); const g = baseGrid().field_event || baseGrid().event; return v !== undefined ? v : (g[z][x] || 0); }
// vertex (x, z) is the corner shared by cells (x-1, z-1)..(x, z); grids corners are [TL, TR, BR, BL] in world units
// (2 per 1/16 cell). The mesh's vertex where the map has a surface mesh, else a cell's walk corner. A height edit
// sets the mesh vertex and the four cells' walk corners there (tools/mpd/mpd_edit.py); cells keep their own
// corners elsewhere (walk corners of neighbouring cells can differ: decks, cliffs)
function baseVertex(x, z) { return gridVertex(baseGrid(), x, z); }
function gridVertex(g, x, z) {                   // any map's grids (the copy tool reads other maps')
  if (g._vc === undefined) g._vc = g.mesh_corners && g.tiles && g.tiles.some((r) => r.some((t) => (t & 0xFF) !== 0xFF)) ? 'mesh_corners' : 'height_corners';
  const c = g[g._vc];
  if (x < 64 && z < 64) return c[z][x][3] / 2; if (x > 0 && z < 64) return c[z][x - 1][2] / 2;
  if (x < 64 && z > 0) return c[z - 1][x][0] / 2; return c[z - 1][x - 1][1] / 2;
}
function vertexAt(x, z) { const v = editOf('heights', x, z); return v !== undefined ? v : baseVertex(x, z); }
function cellHeight(x, z) {                     // floor of the mean of its walk corners, as on every original map
  const c = baseGrid().height_corners[z][x];
  const own = [[x, z + 1, c[0]], [x + 1, z + 1, c[1]], [x + 1, z, c[2]], [x, z, c[3]]];
  return Math.floor(own.reduce((s, [vx, vz, v]) => { const e = editOf('heights', vx, vz); return s + (e !== undefined ? e : v / 2); }, 0) / 4);
}
function moveCost(t, b) {                       // a terrain byte of the battle's table: move points and land effect
  if (b === 0xFF) return { txt: 'x', le: 0 };
  return { txt: String((b & 15) / 2), le: ({ 1: 15, 2: 30 })[b >> 4] || 0 };
}
// one cell (terrain, slope, tiles, events) or one vertex (heights) of the painters; paintAt applies the brush
function paintCell(x, z, erase) {
  const t = PAINT.tool, m = mapEdits(), g = baseGrid();
  if (t === 'terrain' || t === 'slope') {
    if (x < 1 || z < 1 || x > 62 || z > 62) return;          // the engine makes the edge no-entry at load
    if (t === 'terrain') {
      m.terrain = m.terrain || {}; const base = g.terrain[z][x], v = erase ? base : PAINT.terrain;
      if (v === base) delete m.terrain[ek(x, z)]; else m.terrain[ek(x, z)] = v;
    } else {
      m.slope = m.slope || {}; const base = !!(g.terrain_flags[z][x] & 0x40), v = erase ? base : !!PAINT.slope;
      if (v === base) delete m.slope[ek(x, z)]; else m.slope[ek(x, z)] = v ? 1 : 0;
    }
  } else if (t === 'tiles') {
    if (x < 0 || z < 0 || x > 63 || z > 63 || !S.tex || !S.tex.surface) return;
    if (PAINT.tex === null && !erase) return;
    const base = g.tiles[z][x];
    const v = erase ? base : PAINT.tex | (S.tex.rotation ? PAINT.rot << 8 : 0) | (PAINT.flipH ? 0x1000 : 0) | (PAINT.flipV ? 0x2000 : 0) | (base & 0x8000);
    m.tiles = m.tiles || {};
    if (v === base) delete m.tiles[ek(x, z)]; else m.tiles[ek(x, z)] = '0x' + v.toString(16).toUpperCase().padStart(4, '0');
  } else if (t === 'events') {
    if (x < 0 || z < 0 || x > 63 || z > 63) return;
    const ge = g.field_event || g.event, base = ge[z][x] || 0, v = erase ? base : PAINT.evType ? (PAINT.evType << 4) | PAINT.evId : 0;
    m.events = m.events || {};
    if (v === base) delete m.events[ek(x, z)]; else m.events[ek(x, z)] = '0x' + v.toString(16).toUpperCase().padStart(2, '0');
  }
}
function paintVertex(x, z, erase) {
  const m = mapEdits();
  if (x < 0 || z < 0 || x > 64 || z > 64 || PAINT.stroke.has(ek(x, z))) return;
  PAINT.stroke.add(ek(x, z));                                 // each vertex once per stroke
  m.heights = m.heights || {}; const base = baseVertex(x, z), cur = vertexAt(x, z);
  let v = erase ? base : PAINT.hmode === 'raise' ? cur + PAINT.hval : PAINT.hmode === 'lower' ? cur - PAINT.hval : PAINT.hval;
  v = Math.max(0, Math.min(255, Math.round(v)));
  if (v === base) delete m.heights[ek(x, z)]; else m.heights[ek(x, z)] = v;
}
// what a cell shows for the current tool (the bucket fills the connected cells that show the same)
function paintValue(x, z) {
  const t = PAINT.tool;
  return t === 'terrain' ? terrainAt(x, z) : t === 'slope' ? slopeAt(x, z) : t === 'tiles' ? tileAt(x, z) : t === 'events' ? eventAt(x, z) : null;
}
function paintAt(cx, cz, erase) {                  // the pen (1 or 3 x 3) at a point of the map
  const t = PAINT.tool, r = PAINT.brush === 'pen3' ? 1 : 0;
  if (t === 'tiles' && PAINT.tex === null && !erase) { status('pick a texture in the bar first', 'err'); return; }
  if (t === 'heights') {
    const x = Math.round(cx + 0.5), z = Math.round(cz + 0.5);   // the nearest vertex (cell centres are whole numbers)
    for (let dz = -r; dz <= r; dz++) for (let dx = -r; dx <= r; dx++) paintVertex(x + dx, z + dz, erase);
  } else {
    const x = Math.round(cx), z = Math.round(cz);
    for (let dz = -r; dz <= r; dz++) for (let dx = -r; dx <= r; dx++) paintCell(x + dx, z + dz, erase);
  }
  editsChanged(); drawMap();
}
function paintRect(a, b, erase) {                  // every cell (or vertex) of the box between two points
  const t = PAINT.tool, h = t === 'heights' ? 0.5 : 0;
  const x0 = Math.round(Math.min(a[0], b[0]) + h), x1 = Math.round(Math.max(a[0], b[0]) + h);
  const z0 = Math.round(Math.min(a[1], b[1]) + h), z1 = Math.round(Math.max(a[1], b[1]) + h);
  if (t === 'tiles' && PAINT.tex === null && !erase) { status('pick a texture in the bar first', 'err'); return; }
  PAINT.stroke = new Set();
  for (let z = z0; z <= z1; z++) for (let x = x0; x <= x1; x++) { if (t === 'heights') paintVertex(x, z, erase); else paintCell(x, z, erase); }
  editsChanged(); drawMap();
  status(`painted ${(x1 - x0 + 1) * (z1 - z0 + 1)} ${t === 'heights' ? 'corners' : 'cells'}`);
}
function paintFill(cx, cz, erase) {                // the bucket: the connected cells showing the same value
  const t = PAINT.tool;
  if (t === 'heights') { status('the bucket fills cells: use the rectangle for heights', 'err'); return; }
  if (t === 'tiles' && PAINT.tex === null && !erase) { status('pick a texture in the bar first', 'err'); return; }
  const x0 = Math.round(cx), z0 = Math.round(cz);
  if (x0 < 0 || z0 < 0 || x0 > 63 || z0 > 63) return;
  const want = paintValue(x0, z0), seen = new Set([ek(x0, z0)]), queue = [[x0, z0]], cells = [];
  while (queue.length && cells.length < 4096) {
    const [x, z] = queue.pop(); cells.push([x, z]);
    for (const [nx, nz] of [[x + 1, z], [x - 1, z], [x, z + 1], [x, z - 1]]) {
      if (nx < 0 || nz < 0 || nx > 63 || nz > 63 || seen.has(ek(nx, nz))) continue;
      seen.add(ek(nx, nz)); if (paintValue(nx, nz) === want) queue.push([nx, nz]);
    }
  }
  for (const [x, z] of cells) paintCell(x, z, erase);
  editsChanged(); drawMap(); status(`filled ${cells.length} cells`);
}
function drawPaint(c, ppc, W, H) {
  const t = PAINT.tool, costs = S.battle && S.battle.terrain_costs, edited = (k) => ((S.config.map || {})[k] || {});
  if (drag && drag.rect && drag.cur) {             // the rectangle brush being dragged
    const h = t === 'heights' ? 0.5 : 0, a = drag.rect, b = drag.cur;
    const [ax, ay] = cellScreen(Math.round(Math.min(a[0], b[0]) + h) - 0.5 - h, Math.round(Math.max(a[1], b[1]) + h) + 0.5 - h);
    const [bx, by] = cellScreen(Math.round(Math.max(a[0], b[0]) + h) + 0.5 - h, Math.round(Math.min(a[1], b[1]) + h) - 0.5 - h);
    c.save(); c.strokeStyle = '#ffd34d'; c.lineWidth = 2; c.setLineDash([6, 4]);
    c.strokeRect(Math.min(ax, bx), Math.min(ay, by), Math.abs(bx - ax), Math.abs(by - ay)); c.restore();
  }
  const vis = (x, z) => { const [sx, sy] = cellScreen(x, z); return sx > -ppc && sy > -ppc && sx < W + ppc && sy < H + ppc ? [sx, sy] : null; };
  c.font = `${Math.max(8, Math.min(12, ppc * 0.38))}px sans-serif`; c.textAlign = 'center'; c.textBaseline = 'middle';
  if (t === 'terrain' || t === 'slope') {
    for (let z = 0; z < 64; z++) for (let x = 0; x < 64; x++) {
      const p = vis(x, z); if (!p) continue; const [sx, sy] = p, tt = terrainAt(x, z);
      c.globalAlpha = x === 0 || z === 0 || x === 63 || z === 63 ? 0.15 : 0.42;
      c.fillStyle = TERRAIN_COL[tt]; c.fillRect(sx - ppc / 2, sy - ppc / 2, ppc, ppc); c.globalAlpha = 1;
      if (slopeAt(x, z)) { c.strokeStyle = 'rgba(255,255,255,.7)'; c.lineWidth = 1; c.beginPath(); c.moveTo(sx - ppc / 2, sy + ppc / 2); c.lineTo(sx + ppc / 2, sy - ppc / 2); c.stroke(); }
      if (ek(x, z) in edited('terrain') || ek(x, z) in edited('slope')) { c.strokeStyle = '#fff'; c.lineWidth = 1.5; c.strokeRect(sx - ppc / 2 + 1, sy - ppc / 2 + 1, ppc - 2, ppc - 2); }
      if (costs && ppc > 16) {
        const mc = moveCost(tt, costs[PAINT.move][tt]);
        c.fillStyle = '#fff'; c.lineWidth = 3; c.strokeStyle = 'rgba(0,0,0,.75)';
        const lab = mc.txt + (mc.le ? ' ' + mc.le + '%' : ''); c.strokeText(lab, sx, sy); c.fillText(lab, sx, sy);
      }
    }
  } else if (t === 'heights') {
    for (let z = 0; z < 64; z++) for (let x = 0; x < 64; x++) {
      const p = vis(x, z); if (!p) continue; const [sx, sy] = p, h = cellHeight(x, z);
      c.globalAlpha = 0.45; c.fillStyle = `hsl(${220 - Math.min(220, h * 1.6)}, 70%, ${30 + Math.min(40, h / 4)}%)`;
      c.fillRect(sx - ppc / 2, sy - ppc / 2, ppc, ppc); c.globalAlpha = 1;
    }
    const near = S.cursorCell || [32, 32], R = ppc > 26 ? 64 : 5;
    for (let z = 0; z <= 64; z++) for (let x = 0; x <= 64; x++) {
      const ed = ek(x, z) in edited('heights');
      if (!ed && (Math.abs(x - 0.5 - near[0]) > R || Math.abs(z - 0.5 - near[1]) > R)) continue;
      const [sx, sy] = cellScreen(x - 0.5, z - 0.5); if (sx < -20 || sy < -20 || sx > W + 20 || sy > H + 20) continue;
      c.fillStyle = ed ? '#ffd34d' : 'rgba(255,255,255,.7)'; c.beginPath(); c.arc(sx, sy, ed ? 3 : 2, 0, 7); c.fill();
      if (ppc > 18) { c.lineWidth = 3; c.strokeStyle = 'rgba(0,0,0,.8)'; c.strokeText(vertexAt(x, z), sx, sy - 8); c.fillStyle = ed ? '#ffd34d' : '#fff'; c.fillText(vertexAt(x, z), sx, sy - 8); }
    }
  } else if (t === 'tiles') {
    for (const k of Object.keys(edited('tiles'))) {
      const [x, z] = k.split(',').map(Number), p = vis(x, z); if (!p) continue;
      drawTile(c, x, z, tileAt(x, z), ppc);
      c.strokeStyle = '#fff'; c.lineWidth = 1.5; c.strokeRect(p[0] - ppc / 2 + 1, p[1] - ppc / 2 + 1, ppc - 2, ppc - 2);
    }
    if ($('layGrid').checked || ppc > 24) {
      c.strokeStyle = 'rgba(255,255,255,.12)'; c.lineWidth = 1;
      for (let i = 0; i <= 64; i++) {
        let [x0, y0] = cellScreen(i - 0.5, -0.5), [x1, y1] = cellScreen(i - 0.5, 63.5); c.beginPath(); c.moveTo(x0, y0); c.lineTo(x1, y1); c.stroke();
        [x0, y0] = cellScreen(-0.5, i - 0.5); [x1, y1] = cellScreen(63.5, i - 0.5); c.beginPath(); c.moveTo(x0, y0); c.lineTo(x1, y1); c.stroke();
      }
    }
  } else if (t === 'copy') {
    drawGhost(c, ppc, vis);
  } else if (t === 'events') {
    for (const k of Object.keys(edited('events'))) {
      const [x, z] = k.split(',').map(Number), p = vis(x, z); if (!p) continue;
      c.strokeStyle = '#fff'; c.lineWidth = 2; c.strokeRect(p[0] - ppc / 2 + 1, p[1] - ppc / 2 + 1, ppc - 2, ppc - 2);
    }
  }
}
const MOVE_NOTE = { 5: 'flying', 6: 'flying', 7: 'water' };
function renderPaintBar(countOnly) {
  const bar = $('paintBar'), t = PAINT.tool;
  bar.style.display = t ? '' : 'none'; if (!t) { showCopyPanel(false); return; }
  const m = S.config.map || {}, n = Object.values(m).reduce((a, o) => a + Object.keys(o).length, 0);
  if (countOnly && $('pCount')) { $('pCount').textContent = n ? `${n} map edits` : 'no map edits'; return; }
  const names = (S.map && S.map.grids && S.map.grids.terrain_names) || {};
  const costs = S.battle && S.battle.terrain_costs;
  let h = '';
  if (t === 'terrain') {
    h = TERRAIN_COL.map((col, k) => `<button class="sw ${k === PAINT.terrain ? 'on' : ''}" data-t="${k}" title="${k}: ${esc(names[k] || '')}" style="background:${col}">${k}</button>`).join('')
      + ` <span class="dim">${esc(names[PAINT.terrain] || '')}</span>`
      + (costs ? ` <label>costs for movement type <select id="pMove">${costs.map((_, k) => `<option value="${k}" ${k === PAINT.move ? 'selected' : ''}>${k}${MOVE_NOTE[k] ? ' (' + MOVE_NOTE[k] + ')' : ''}</option>`).join('')}</select></label>
        <span class="dim">(move points, land effect; x = can't enter)</span>` : S.battle ? '' : ' <span class="dim">rooms walk by their walls; terrain matters in battles</span>');
  } else if (t === 'slope') {
    h = `<label><input type="radio" name="pSl" value="1" ${PAINT.slope ? 'checked' : ''}> steep steps allowed</label><label><input type="radio" name="pSl" value="0" ${PAINT.slope ? '' : 'checked'}> not</label>
      <span class="dim">a walking unit can climb more than 9 or drop more than 17 (1/16 cell) only between two cells with it</span>`;
  } else if (t === 'heights') {
    h = `<select id="pHm"><option value="raise" ${PAINT.hmode === 'raise' ? 'selected' : ''}>raise by</option><option value="lower" ${PAINT.hmode === 'lower' ? 'selected' : ''}>lower by</option><option value="set" ${PAINT.hmode === 'set' ? 'selected' : ''}>set to</option></select>
      <input id="pHv" type="number" min="0" max="255" value="${PAINT.hval}" style="width:60px"> <span class="dim">(1/16 cell; click or drag over corners; trees and houses keep their own height)</span>`;
  } else if (t === 'tiles') {
    const tx = S.tex;
    if (!S.map || !S.map.key) h = '<span class="dim">the scene\'s map has no render</span>';
    else if (!tx || tx.key !== S.map.key) { h = '<span class="dim">loading the map\'s textures...</span>'; loadTextures().then((r) => { if (r) renderPaintBar(); }); }
    else if (!tx.available || !tx.surface) h = '<span class="dim">this map has no surface tiles (a room or town: its floor is a picture); its event cells and heights can still change</span>';
    else {
      const sel = PAINT.tex;
      h = `<div class="texpal">${tx.ids.map((id, k) => `<span class="tx ${id === sel ? 'on' : ''}" data-id="${id}" title="texture ${id}"
        style="background-image:url(${tx.atlas});background-position:-${32 * (k % 16)}px -${32 * Math.floor(k / 16)}px"></span>`).join('')}</div>
        <label><input type="checkbox" id="pFh" ${PAINT.flipH ? 'checked' : ''}> flip H</label><label><input type="checkbox" id="pFv" ${PAINT.flipV ? 'checked' : ''}> flip V</label>
        ${tx.rotation ? `<label>turn <select id="pRot">${['0', '90 left', '180', '90 right'].map((n, k) => `<option value="${k}" ${k === PAINT.rot ? 'selected' : ''}>${n}</option>`).join('')}</select></label>` : '<span class="dim">(this map has no tile rotation)</span>'}
        <span class="dim">texture ${sel === null ? '-' : sel}; Ctrl+click a cell picks its tile; ${tx.textures} textures loaded, ${tx.ids.length} usable on tiles</span>`;
    }
  } else if (t === 'copy') {
    h = copyBar();
  } else if (t === 'events') {
    h = `<select id="pEt">${[[0, 'clear'], [1, 'exit (door k)'], [2, 'step-on'], [3, 'examine / chest'], [5, 'prefetch']].map(([v, l]) => `<option value="${v}" ${v === PAINT.evType ? 'selected' : ''}>${l}</option>`).join('')}</select>
      id <input id="pEi" type="number" min="0" max="15" value="${PAINT.evId}" style="width:50px"> <span class="dim">(an exit needs a link for its door in the scene's links; chests have their own tool)</span>`;
  }
  const brushes = [['pen', 'pen', 'one cell (or corner) at a time; drag to paint a line'], ['pen3', '3x3', 'a 3 x 3 brush'],
    ['rect', 'box', 'drag a rectangle; it fills on release'], ['fill', 'fill', 'the connected cells showing the same value (not for heights)']];
  const bb = `<span class="brushes">${brushes.map(([k, nm, tip]) => `<button class="br ${PAINT.brush === k ? 'on' : ''}" data-b="${k}" title="${tip}">${nm}</button>`).join('')}</span>`;
  const cost = S.orig && S.fit && S.fit.paint ? `<div class="paintcost ${S.fit.paint.problems.length ? 'err' : 'dim'}" title="${esc(paintTitle(S.fit.paint))}">`
    + `${S.fit.paint.edits ? `This battle's row has its own map, ${esc(S.fit.paint.file)} (${kbx(S.fit.paint.edited || S.fit.paint.size)})` : `Painting gives this battle's row its own copy of ${esc(S.fit.paint.map || 'its map')} (${kbx(S.fit.paint.size)} on the disc)`}`
    + `; ${(S.fit.paint.shared || []).length ? `${S.fit.paint.shared.length} other row${S.fit.paint.shared.length > 1 ? 's keep' : ' keeps'} the original` : 'no other row uses it'}`
    + ` · ${S.fit.paint.dir_left} files and ${Math.round(S.fit.paint.cd_left / 1048576)} MB of CD left${S.fit.paint.problems.length ? ' · ' + esc(S.fit.paint.problems.join('; ')) : ''}</div>` : '';
  bar.innerHTML = cost + (t === 'copy' ? '' : bb) + h + ` <span class="spacer"></span><span id="pCount" class="dim">${n ? n + ' map edits' : 'no map edits'}</span>
    <span class="dim">Alt: restore the map's own; Ctrl+click: pick; Shift+drag: pan; Ctrl+Z: undo</span> <button id="pClear" title="Remove this tool's edits">Clear</button>`;
  for (const b of bar.querySelectorAll('.br')) b.onclick = () => { PAINT.brush = b.dataset.b; renderPaintBar(); };
  for (const b of bar.querySelectorAll('.sw')) b.onclick = () => { PAINT.terrain = +b.dataset.t; renderPaintBar(); };
  if ($('pMove')) $('pMove').onchange = () => { PAINT.move = +$('pMove').value; drawMap(); };
  for (const r of bar.querySelectorAll('input[name=pSl]')) r.onchange = () => { PAINT.slope = +r.value; };
  if ($('pHm')) $('pHm').onchange = () => { PAINT.hmode = $('pHm').value; };
  if ($('pHv')) $('pHv').onchange = () => { PAINT.hval = +$('pHv').value; };
  if ($('pEt')) $('pEt').onchange = () => { PAINT.evType = +$('pEt').value; };
  for (const b of bar.querySelectorAll('.tx')) b.onclick = () => { PAINT.tex = +b.dataset.id; renderPaintBar(); };
  if ($('pFh')) $('pFh').onchange = () => { PAINT.flipH = $('pFh').checked; };
  if ($('pFv')) $('pFv').onchange = () => { PAINT.flipV = $('pFv').checked; };
  if ($('pRot')) $('pRot').onchange = () => { PAINT.rot = +$('pRot').value; };
  if ($('pEi')) $('pEi').onchange = () => { PAINT.evId = Math.max(0, Math.min(15, +$('pEi').value)); };
  $('pClear').onclick = () => { if (S.config.map) { if (t === 'copy') delete S.config.map; else delete S.config.map[t]; } editsChanged(); drawMap(); histCheck(); };
  if (t === 'copy') { $('pClear').title = 'Remove every map edit (all the painters\' and the pastes\')'; wireCopyBar(); }
  showCopyPanel(t === 'copy' && COPY.open);
}

// ---- copy from a map (15 Nov 2026): the painters' copy tool. A map's overhead view in a panel over the map (this map,
// or any map of the four discs: the maps page's list); drag a box there to copy its cells, then click the map to paste
// them (the box's middle at the cell clicked). From another map only its shape comes (corner heights, terrain, slopes:
// each map has its own textures); from this map its textures too. Event cells only with their box ticked. Map models
// (trees, houses) never come: they are not cells. The copy turns and flips before it is pasted; its heights are moved
// to this map's ground where the box lands (the mean of the box's edge) unless that box is unticked, plus the offset
const COPY = { open: false, srcKey: '', name: '', g: null, img: null, view: null, sel: null, drag: null, clip: null, maps: null, forMap: null,
  layers: { heights: true, terrain: true, slope: true, tiles: true, events: false }, level: true, off: 0 };
function gridCellToImg(g, x, z) {
  const ux = (x + 0.5) * UNIT, uz = (z + 0.5) * UNIT, w = g.world_to_pixel;
  if (w && w.matrix) { const m = w.matrix; return [m[0] * ux + m[1] * uz + m[2], m[3] * ux + m[4] * uz + m[5]]; }
  const ppc = g.px_per_cell || 16; return [x * ppc + ppc / 2, z * ppc + ppc / 2];
}
function gridImgToCell(g, px, py) {
  const w = g.world_to_pixel;
  if (w && w.matrix) {
    const m = w.matrix, det = m[0] * m[4] - m[1] * m[3], a = px - m[2], b = py - m[5];
    return [(m[4] * a - m[1] * b) / det / UNIT - 0.5, (-m[3] * a + m[0] * b) / det / UNIT - 0.5];
  }
  const ppc = g.px_per_cell || 16; return [px / ppc - 0.5, py / ppc - 0.5];
}
function ensureCopyPanel() {
  if ($('copyPanel')) return;
  const d = document.createElement('div'); d.id = 'copyPanel'; d.className = 'copypanel'; d.style.display = 'none';
  d.innerHTML = `<div class="cphead"><b>Copy from</b> <select id="cpSrc"><option value="">this map (its textures too)</option></select>
    <button id="cpClose" title="Hide the panel (the copy is kept)">&times;</button></div><canvas id="cpCv" width="320" height="320"></canvas>
    <div id="cpNote" class="cpnote dim">drag a box to copy it · wheel zooms · Shift+drag or right-drag pans</div>`;
  $('mapWrap').appendChild(d);
  $('cpClose').onclick = () => { COPY.open = false; showCopyPanel(false); renderPaintBar(); };
  d.querySelector('.cphead').onmousedown = (e) => {      // drag the panel by its title, off the part of the map you paste on
    if (e.target.closest('select,button')) return;
    const wrap = $('mapWrap').getBoundingClientRect(), r = d.getBoundingClientRect(), dx = e.clientX - r.left, dy = e.clientY - r.top;
    const move = (ev) => { d.style.left = Math.max(0, Math.min(wrap.width - 40, ev.clientX - wrap.left - dx)) + 'px'; d.style.top = Math.max(0, Math.min(wrap.height - 30, ev.clientY - wrap.top - dy)) + 'px'; d.style.right = 'auto'; };
    const up = () => { window.removeEventListener('mousemove', move); window.removeEventListener('mouseup', up); };
    window.addEventListener('mousemove', move); window.addEventListener('mouseup', up); e.preventDefault();
  };
  $('cpSrc').onchange = () => copySource($('cpSrc').value);
  const cv = $('cpCv'), cell = (e) => { const r = cv.getBoundingClientRect(); const [ix, iy] = cpToImg(e.clientX - r.left, e.clientY - r.top);
    return gridImgToCell(COPY.g, ix, iy).map((v) => Math.max(0, Math.min(63, Math.round(v)))); };
  cv.oncontextmenu = (e) => e.preventDefault();
  cv.onmousedown = (e) => {
    if (!COPY.g || !COPY.view) return;
    if (e.shiftKey || e.button === 2) { COPY.pan = { x: e.clientX, y: e.clientY, px: COPY.view.px, py: COPY.view.py }; return; }
    if (e.button !== 0) return;
    const c = cell(e); COPY.drag = { a: c, b: c }; drawCopyPanel();
  };
  window.addEventListener('mousemove', (e) => {
    if (COPY.pan) { COPY.view.px = COPY.pan.px - (e.clientX - COPY.pan.x) / COPY.view.zoom; COPY.view.py = COPY.pan.py - (e.clientY - COPY.pan.y) / COPY.view.zoom; drawCopyPanel(); }
    else if (COPY.drag) { COPY.drag.b = cell(e); drawCopyPanel(); }
  });
  window.addEventListener('mouseup', () => {
    if (COPY.pan) { COPY.pan = null; return; }
    if (!COPY.drag) return;
    const { a, b } = COPY.drag; COPY.drag = null;
    makeClip(Math.min(a[0], b[0]), Math.min(a[1], b[1]), Math.max(a[0], b[0]), Math.max(a[1], b[1]));
  });
  cv.onwheel = (e) => {
    if (!COPY.view) return; e.preventDefault();
    const r = cv.getBoundingClientRect(), sx = e.clientX - r.left, sy = e.clientY - r.top, [ix, iy] = cpToImg(sx, sy);
    COPY.view.zoom = Math.max(0.1, Math.min(8, COPY.view.zoom * (e.deltaY < 0 ? 1.25 : 0.8)));
    COPY.view.px = ix - sx / COPY.view.zoom; COPY.view.py = iy - sy / COPY.view.zoom; drawCopyPanel();
  };
}
async function showCopyPanel(on) {
  if (!on) { if ($('copyPanel')) $('copyPanel').style.display = 'none'; return; }
  ensureCopyPanel(); const panel = $('copyPanel');
  if (panel.style.display !== 'none') return;
  panel.style.display = '';
  const here = S.map && S.map.key;
  if (COPY.forMap !== here) {                      // another scene or battle: "this map" is another map now
    COPY.forMap = here; if (!COPY.srcKey) { COPY.g = null; COPY.sel = null; if (COPY.clip && COPY.clip.same) COPY.clip = null; }
  }
  if (!COPY.maps) {
    COPY.maps = await api('/api/maps').catch(() => []);
    const sel = $('cpSrc'), groups = {};
    for (const m of COPY.maps) (groups[m.tag] = groups[m.tag] || []).push(m);
    for (const tag of ['S1', 'S2', 'S3', 'PD']) {
      if (!groups[tag]) continue;
      const og = document.createElement('optgroup'); og.label = { S1: 'Scenario 1', S2: 'Scenario 2', S3: 'Scenario 3', PD: 'Premium Disc' }[tag];
      for (const m of groups[tag].sort((a, b) => a.name.localeCompare(b.name))) {
        const places = [...new Set(m.rows.filter((r) => r.place).sort((a, b) => b.battle - a.battle).map((r) => r.place))].slice(0, 2);
        const o = document.createElement('option'); o.value = m.key;
        o.textContent = `${m.name.replace(/\.MPD$/, '')}${places.length ? ' - ' + places.join(', ') : ''}${m.battles ? ` (${m.battles} battle${m.battles > 1 ? 's' : ''})` : ''}`;
        og.appendChild(o);
      }
      sel.appendChild(og);
    }
    sel.value = COPY.srcKey;
  }
  if (!COPY.g) copySource(COPY.srcKey); else drawCopyPanel();
}
async function copySource(key) {
  COPY.srcKey = key; COPY.g = null; COPY.img = null; COPY.view = null; COPY.sel = null; drawCopyPanel();
  $('cpNote').textContent = 'loading the map...';
  const r = key ? await api('/api/mapkey/' + key).catch((x) => ({ available: false, reason: x.message })) : S.map;
  if (COPY.srcKey !== key) return;
  if (!r || !r.available) { $('cpNote').textContent = (r && r.reason) || 'this map has no render'; return; }
  COPY.g = r.grids; COPY.name = key ? (COPY.maps || []).filter((m) => m.key === key).map((m) => `${m.tag} ${m.name.replace(/\.MPD$/, '')}`)[0] || key : 'this map';
  const im = new Image();
  im.onload = () => { if (COPY.srcKey !== key) return; COPY.img = im; fitCopyView(); drawCopyPanel();
    $('cpNote').textContent = (key ? 'its shape comes: corner heights, terrain, slopes (its textures are its own) · ' : '') + 'drag a box to copy it · wheel zooms · Shift+drag or right-drag pans'; };
  im.src = (r.images && (r.images.composite || r.images.ground)) || '';
}
function fitCopyView() {
  const cv = $('cpCv'), im = COPY.img, z = Math.min(cv.width / im.width, cv.height / im.height);
  COPY.view = { zoom: z, px: -(cv.width / z - im.width) / 2, py: -(cv.height / z - im.height) / 2 };
}
const cpToImg = (sx, sy) => [sx / COPY.view.zoom + COPY.view.px, sy / COPY.view.zoom + COPY.view.py];
const cpToScreen = (ix, iy) => [(ix - COPY.view.px) * COPY.view.zoom, (iy - COPY.view.py) * COPY.view.zoom];
function drawCopyPanel() {
  const cv = $('cpCv'); if (!cv) return; const c = cv.getContext('2d');
  c.fillStyle = '#070a12'; c.fillRect(0, 0, cv.width, cv.height);
  if (!COPY.img || !COPY.view) return;
  const [ox, oy] = cpToScreen(0, 0); c.imageSmoothingEnabled = false;
  c.drawImage(COPY.img, ox, oy, COPY.img.width * COPY.view.zoom, COPY.img.height * COPY.view.zoom);
  const box = COPY.drag ? [Math.min(COPY.drag.a[0], COPY.drag.b[0]), Math.min(COPY.drag.a[1], COPY.drag.b[1]), Math.max(COPY.drag.a[0], COPY.drag.b[0]), Math.max(COPY.drag.a[1], COPY.drag.b[1])] : COPY.sel;
  if (!box) return;
  const [ax, ay] = cpToScreen(...gridCellToImg(COPY.g, box[0] - 0.5, box[3] + 0.5)), [bx, by] = cpToScreen(...gridCellToImg(COPY.g, box[2] + 0.5, box[1] - 0.5));
  c.save(); c.fillStyle = 'rgba(255,211,77,.18)'; c.fillRect(Math.min(ax, bx), Math.min(ay, by), Math.abs(bx - ax), Math.abs(by - ay));
  c.strokeStyle = '#ffd34d'; c.lineWidth = 2; c.setLineDash([6, 4]); c.strokeRect(Math.min(ax, bx), Math.min(ay, by), Math.abs(bx - ax), Math.abs(by - ay)); c.restore();
  c.fillStyle = '#ffd34d'; c.font = '12px sans-serif'; c.fillText(`${box[2] - box[0] + 1} x ${box[3] - box[1] + 1}`, Math.min(ax, bx) + 3, Math.min(ay, by) - 4);
}
// the copied box: its cells row by row (terrain, slope, event, tile word: this map's only) and its corners' heights
function makeClip(x0, z0, x1, z1) {
  const same = !COPY.srcKey, g = COPY.g, w = x1 - x0 + 1, h = z1 - z0 + 1, cells = [], verts = [];
  for (let j = 0; j < h; j++) for (let i = 0; i < w; i++) {
    const x = x0 + i, z = z0 + j;
    cells.push(same ? { t: terrainAt(x, z), s: slopeAt(x, z) ? 1 : 0, e: eventAt(x, z), tile: g.tiles ? tileAt(x, z) : null }
      : { t: g.terrain[z][x], s: g.terrain_flags[z][x] & 0x40 ? 1 : 0, e: (g.field_event || g.event)[z][x] || 0, tile: null });
  }
  for (let j = 0; j <= h; j++) for (let i = 0; i <= w; i++) verts.push(same ? vertexAt(x0 + i, z0 + j) : gridVertex(g, x0 + i, z0 + j));
  COPY.sel = [x0, z0, x1, z1];
  COPY.clip = { w, h, cells, verts, same, odd: false, from: `${COPY.name}, cells ${x0},${z0} to ${x1},${z1}` };
  drawCopyPanel(); renderPaintBar(); status(`copied ${w} x ${h} cells from ${COPY.name}: click the map to paste`);
}
// a quarter turn of the copy (dir 1 clockwise on screen, -1 anticlockwise) or a flip; a tile's word follows (its
// rotation counts anticlockwise quarter turns, drawn before its flips: drawTile)
function clipTurn(dir) {
  const c = COPY.clip; if (!c) return;
  const turn = (arr, w, h, f) => {
    const out = new Array(arr.length);
    for (let j = 0; j < h; j++) for (let i = 0; i < w; i++) {
      const [ni, nj] = dir > 0 ? [j, w - 1 - i] : [h - 1 - j, i], q = arr[j * w + i];
      out[nj * h + ni] = f ? f(q) : q;
    }
    return out;
  };
  const tile = (t) => { if (t === null || (t & 0xFF) === 0xFF) return t; const odd = ((t >> 12) ^ (t >> 13)) & 1, r = ((t >> 8) + (odd ? dir : -dir)) & 3; return (t & ~0x0300) | r << 8; };
  c.cells = turn(c.cells, c.w, c.h, (q) => Object.assign({}, q, { tile: tile(q.tile) }));
  c.verts = turn(c.verts, c.w + 1, c.h + 1); [c.w, c.h] = [c.h, c.w]; c.odd = !c.odd;
  renderPaintBar(); drawMap();
}
function clipFlip(lr) {
  const c = COPY.clip; if (!c) return;
  const flip = (arr, w, h, f) => {
    const out = [];
    for (let j = 0; j < h; j++) for (let i = 0; i < w; i++) { const q = arr[(lr ? j : h - 1 - j) * w + (lr ? w - 1 - i : i)]; out.push(f ? f(q) : q); }
    return out;
  };
  c.cells = flip(c.cells, c.w, c.h, (q) => Object.assign({}, q, { tile: q.tile === null || (q.tile & 0xFF) === 0xFF ? q.tile : q.tile ^ (lr ? 0x1000 : 0x2000) }));
  c.verts = flip(c.verts, c.w + 1, c.h + 1); drawMap();
}
// where the box lands with its middle on cell (x, z): its first cell
const clipOrigin = (c, x, z) => [Math.round(x) - Math.floor((c.w - 1) / 2), Math.round(z) - Math.floor((c.h - 1) / 2)];
function clipOffset(c, x0, z0) {                 // the copy's heights moved to the ground where it lands, plus the offset
  let off = Number(COPY.off) || 0;
  if (!COPY.level) return off;
  let here = 0, there = 0, n = 0;
  for (let j = 0; j <= c.h; j++) for (let i = 0; i <= c.w; i++) {
    if (i > 0 && i < c.w && j > 0 && j < c.h) continue;          // the box's edge
    const x = x0 + i, z = z0 + j; if (x < 0 || z < 0 || x > 64 || z > 64) continue;
    here += vertexAt(x, z); there += c.verts[j * (c.w + 1) + i]; n++;
  }
  return n ? off + Math.round((here - there) / n) : off;
}
function tilesWhy(c) {                           // why the copy's textures can't be pasted ('' they can)
  if (!c) return '';
  if (!c.same) return 'textures come only from this map: each map has its own';
  if (!S.tex || S.tex.key !== (S.map && S.map.key)) { loadTextures().then((r) => { if (r) renderPaintBar(); }); return 'loading this map\'s textures'; }
  if (!S.tex.surface) return 'this map has no surface tiles';
  if (c.odd && !S.tex.rotation) return 'this map can\'t turn tiles: turn the copy a half turn or back';
  return '';
}
function pasteClip(cx, cz) {
  const c = COPY.clip, L = COPY.layers;
  if (!c) { status('drag a box on a map in the copy panel first', 'err'); COPY.open = true; showCopyPanel(true); return; }
  const [x0, z0] = clipOrigin(c, cx, cz), m = mapEdits(), g = baseGrid(), tilesOk = L.tiles && !tilesWhy(c) && g.tiles;
  const put = (kind, x, z, v, base, fmt) => { m[kind] = m[kind] || {}; if (v === base) delete m[kind][ek(x, z)]; else m[kind][ek(x, z)] = fmt ? fmt(v) : v; };
  const hex = (n) => (v) => '0x' + v.toString(16).toUpperCase().padStart(n, '0');
  let cells = 0;
  for (let j = 0; j < c.h; j++) for (let i = 0; i < c.w; i++) {
    const x = x0 + i, z = z0 + j, q = c.cells[j * c.w + i];
    if (x < 0 || z < 0 || x > 63 || z > 63) continue;
    cells++;
    const inner = x > 0 && z > 0 && x < 63 && z < 63;     // the engine makes the edge no-entry at load
    if (L.terrain && inner) put('terrain', x, z, q.t, g.terrain[z][x]);
    if (L.slope && inner) put('slope', x, z, q.s, g.terrain_flags[z][x] & 0x40 ? 1 : 0);
    if (L.events) put('events', x, z, q.e, (g.field_event || g.event)[z][x] || 0, hex(2));
    if (tilesOk && q.tile !== null) { const base = g.tiles[z][x]; put('tiles', x, z, (q.tile & ~0x8000) | (base & 0x8000), base, hex(4)); }
  }
  let off = 0;
  if (L.heights) {
    off = clipOffset(c, x0, z0);
    for (let j = 0; j <= c.h; j++) for (let i = 0; i <= c.w; i++) {
      const x = x0 + i, z = z0 + j; if (x < 0 || z < 0 || x > 64 || z > 64) continue;
      put('heights', x, z, Math.max(0, Math.min(255, Math.round(c.verts[j * (c.w + 1) + i] + off))), baseVertex(x, z));
    }
  }
  editsChanged(); drawMap(); histCheck();
  const what = ['heights', 'terrain', 'slope', 'tiles', 'events'].filter((k) => L[k] && (k !== 'tiles' || tilesOk)).map((k) => ({ slope: 'slopes', tiles: 'textures', events: 'event cells' })[k] || k);
  status(`pasted ${cells} cells at ${x0},${z0} (${what.join(', ')}${L.heights && off ? `; heights ${off > 0 ? '+' : ''}${off}` : ''})`);
}
function drawGhost(c, ppc, vis) {                // the copy where a click would paste it
  const k = COPY.clip, at = S.ghostCell || S.mouseCell;
  if (!k || !at) return;
  const [x0, z0] = clipOrigin(k, at[0], at[1]);
  for (let j = 0; j < k.h; j++) for (let i = 0; i < k.w; i++) {
    const p = vis(x0 + i, z0 + j); if (!p) continue; const q = k.cells[j * k.w + i];
    c.globalAlpha = 0.45; c.fillStyle = COPY.layers.terrain ? TERRAIN_COL[q.t] : '#ffd34d'; c.fillRect(p[0] - ppc / 2, p[1] - ppc / 2, ppc, ppc);
  }
  c.globalAlpha = 1;
  const [ax, ay] = cellScreen(x0 - 0.5, z0 + k.h - 0.5), [bx, by] = cellScreen(x0 + k.w - 0.5, z0 - 0.5);
  c.save(); c.strokeStyle = '#ffd34d'; c.lineWidth = 2; c.setLineDash([6, 4]);
  c.strokeRect(Math.min(ax, bx), Math.min(ay, by), Math.abs(bx - ax), Math.abs(by - ay)); c.restore();
}
function copyBar() {
  const c = COPY.clip, L = COPY.layers, why = tilesWhy(c);
  const box = (k, label, tip) => `<label title="${esc(tip)}"><input type="checkbox" data-l="${k}" ${L[k] ? 'checked' : ''}> ${label}</label>`;
  return `<button id="cpOpen">${COPY.open ? 'Hide' : 'Show'} the copy panel</button>
    <span class="cpclip">${c ? `copied <b>${c.w} x ${c.h}</b> <span class="dim">(${esc(c.from)})</span>` : '<span class="dim">no copy yet: drag a box on a map in the copy panel</span>'}</span>
    <span class="brushes"><button id="cpTL" title="Turn the copy a quarter left">&#10226;</button><button id="cpTR" title="Turn the copy a quarter right">&#10227;</button>
    <button id="cpFH" title="Flip the copy left-right">&#8646;</button><button id="cpFV" title="Flip the copy top-bottom">&#8645;</button></span>
    ${box('heights', 'heights', 'the corners\' heights (trees, houses and decks keep their own)')}${box('terrain', 'terrain', 'terrain types: what moving costs and the land effect')}${box('slope', 'slopes', 'the steep-step flag')}
    <label title="${esc(why || 'this map\'s own textures, turned and flipped with the copy')}" class="${why ? 'dim' : ''}"><input type="checkbox" data-l="tiles" ${L.tiles ? 'checked' : ''} ${why ? 'disabled' : ''}> textures</label>
    <label class="cpev" title="Exits, step-on and examine cells (chests): off unless ticked"><input type="checkbox" data-l="events" ${L.events ? 'checked' : ''}> event cells</label>
    <label title="Move the pasted heights to this map's ground where the box lands (the mean of its edge)"><input type="checkbox" id="cpLevel" ${COPY.level ? 'checked' : ''}> match the ground</label>
    <label title="Then raise (or with a minus, lower) the pasted heights by this much">+ <input id="cpOff" type="number" min="-255" max="255" value="${COPY.off}" style="width:56px"></label><span class="dim">(1/16 cell)</span>
    <span class="dim">click the map to paste: the box's middle on the cell</span>`;
}
function wireCopyBar() {
  $('cpOpen').onclick = () => { COPY.open = !COPY.open; renderPaintBar(); };
  $('cpTL').onclick = () => clipTurn(-1); $('cpTR').onclick = () => clipTurn(1);
  $('cpFH').onclick = () => clipFlip(true); $('cpFV').onclick = () => clipFlip(false);
  for (const b of $('paintBar').querySelectorAll('input[data-l]')) b.onchange = () => { COPY.layers[b.dataset.l] = b.checked; drawMap(); };
  $('cpLevel').onchange = () => { COPY.level = $('cpLevel').checked; };
  $('cpOff').onchange = () => { COPY.off = Math.max(-255, Math.min(255, Math.round(Number($('cpOff').value) || 0))); };
}

// ---- chests (scene.json "chests"; tools/scenes/build_scenes.py plan_chests): the base map's (an examine cell of
// type 3 whose talk entry is a chest) and the scene's own; drag to move, the inspector edits them
const FACINGS = [['+z', 'north'], ['+x', 'east'], ['-z', 'south'], ['-x', 'west']];
const itemName = (v) => { const i = parseNum(v); const it = (S.items || []).find((x) => x.id === i); return it ? it.name : 'item 0x' + i.toString(16); };
function chestList() {
  const out = [], cfg = S.config.chests || [];
  const g = S.map && S.map.available && (S.map.grids.field_event || S.map.grids.event);
  for (const bc of (S.base && S.base.chests) || []) {
    const cells = [];
    if (g) for (let z = 0; z < g.length; z++) for (let x = 0; x < g[z].length; x++) if (g[z][x] === (0x30 | bc.id)) cells.push([x, z]);
    const k = cfg.findIndex((c) => c.base !== undefined && parseNum(c.base) === bc.id);
    const o = k >= 0 ? cfg[k] : {};
    if (!cells.length && o.x === undefined) continue;          // a talk entry without a cell (S3 has dummies)
    const [x, z] = o.x !== undefined ? [parseNum(o.x), parseNum(o.z)] : cells[0];
    const gold = o.gold !== undefined ? o.gold : o.item !== undefined ? undefined : bc.gold;
    out.push({ base: bc.id, k, x, z, removed: !!o.remove, gold, item: gold !== undefined ? undefined : o.item !== undefined ? o.item : bc.item,
               flag: o.flag !== undefined ? o.flag : '0x' + bc.flag.toString(16).toUpperCase(),
               facing: o.facing !== undefined ? o.facing : FACINGS[bc.facing][0], locked: o.locked !== undefined ? o.locked : bc.locked });
  }
  cfg.forEach((c, k) => { if (c.base === undefined) out.push({ k, x: parseNum(c.x), z: parseNum(c.z), item: c.item, gold: c.gold, flag: c.flag, facing: c.facing || '+z', locked: !!c.locked }); });
  return out;
}
function drawChests(c, ppc) {
  const r = Math.max(6, Math.min(14, ppc * 0.38));
  for (const ch of chestList()) {
    const [sx, sy] = cellScreen(ch.x, ch.z);
    const sel = S.selChest && (ch.base !== undefined ? S.selChest.base === ch.base : S.selChest.k === ch.k && S.selChest.base === undefined);
    c.globalAlpha = ch.removed ? 0.35 : 1;
    c.fillStyle = ch.base !== undefined ? '#a0703c' : '#d39a4c'; c.strokeStyle = sel ? '#fff' : '#20140a'; c.lineWidth = sel ? 3 : 1.5;
    c.fillRect(sx - r, sy - r * 0.7, r * 2, r * 1.4); c.strokeRect(sx - r, sy - r * 0.7, r * 2, r * 1.4);
    c.beginPath(); c.moveTo(sx - r, sy - r * 0.2); c.lineTo(sx + r, sy - r * 0.2); c.stroke();
    const f = FACINGS.findIndex(([v]) => v === ch.facing), a = (Math.max(0, f) * Math.PI) / 2;   // the front, as the actors' facing
    const tip = cellScreen(ch.x + Math.sin(a) * 0.55, ch.z + Math.cos(a) * 0.55);
    c.strokeStyle = '#ffe2a8'; c.lineWidth = 2; c.beginPath(); c.moveTo(sx, sy); c.lineTo(tip[0], tip[1]); c.stroke();
    if (ch.locked) { c.fillStyle = '#ffd34d'; c.beginPath(); c.arc(sx, sy + r * 0.25, r * 0.28, 0, 7); c.fill(); }
    if (ch.removed) { c.strokeStyle = '#ff6b6b'; c.lineWidth = 3; c.beginPath(); c.moveTo(sx - r, sy - r); c.lineTo(sx + r, sy + r); c.moveTo(sx + r, sy - r); c.lineTo(sx - r, sy + r); c.stroke(); }
    if (ppc > 12) {
      const lab = ch.gold !== undefined ? parseNum(ch.gold) + ' gold' : ch.item !== undefined ? itemName(ch.item) : '?';
      c.font = '10px sans-serif'; c.textAlign = 'center'; c.textBaseline = 'top';
      c.lineWidth = 3; c.strokeStyle = 'rgba(0,0,0,.8)'; c.strokeText(lab, sx, sy + r + 2); c.fillStyle = '#ffe2a8'; c.fillText(lab, sx, sy + r + 2);
    }
    c.globalAlpha = 1;
  }
}
function chestAt(sx, sy) {
  if (!$('layChests').checked) return null;
  const r = Math.max(8, Math.min(16, pxPerCell() * 0.45));
  for (const ch of chestList()) { const [x, y] = cellScreen(ch.x, ch.z); if (Math.abs(x - sx) <= r && Math.abs(y - sy) <= r) return ch; }
  return null;
}
// the scene's entry for a chest (a base chest gets {"base": id} the first time it changes)
function chestCfg(ch) {
  S.config.chests = S.config.chests || [];
  if (ch.k >= 0 && ch.k !== undefined) return S.config.chests[ch.k];
  const e = { base: ch.base }; S.config.chests.push(e); ch.k = S.config.chests.length - 1; return e;
}
function chestsChanged() {
  if (S.config.chests) S.config.chests = S.config.chests.filter((c) => c.base === undefined || Object.keys(c).length > 1);
  if (S.config.chests && !S.config.chests.length) delete S.config.chests;
  S.dirty = true; $('cfgOut').textContent = JSON.stringify(S.config, null, 2);
}
function moveChest(ch, cx, cz) {
  const e = chestCfg(ch); e.x = Math.round(cx); e.z = Math.round(cz); ch.x = e.x; ch.z = e.z; chestsChanged();
}
function nextFlag() {
  const used = new Set(Object.keys((S.flags && S.flags.used) || {}).map(parseNum));
  for (const c of S.config.chests || []) if (c.flag !== undefined) used.add(parseNum(c.flag));
  for (const a of ((S.config.battle || {}).add || [])) if (a.flag !== undefined) used.add(parseNum(a.flag));
  for (let f = 0xE00; f < 0xF00; f++) if (!used.has(f)) return '0x' + f.toString(16).toUpperCase();
  return '0xE00';
}
function itemSelect(id, v) {
  const cur = v === undefined ? -1 : parseNum(v);
  return `<select id="${id}"><option value="">(none)</option>${(S.items || []).map((it) => `<option value="0x${it.id.toString(16).toUpperCase()}" ${it.id === cur ? 'selected' : ''}>${esc(it.name)} (${it.id.toString(16)})</option>`).join('')}</select>`;
}
function chestInspector(box) {
  const ch = chestList().find((c) => (S.selChest.base !== undefined ? c.base === S.selChest.base : c.base === undefined && c.k === S.selChest.k));
  if (!ch) { S.selChest = null; box.innerHTML = ''; return; }
  if (S.template) {
    box.innerHTML = `<span class="title">Chest (id ${ch.base})</span><span class="dim">cell ${ch.x},${ch.z}: ${ch.gold !== undefined ? parseNum(ch.gold) + ' gold' : esc(itemName(ch.item))};
      flag ${esc(String(ch.flag))}, front ${esc(ch.facing)}${ch.locked ? ', locked' : ''}</span>`;
    return;
  }
  const gold = ch.gold !== undefined;
  box.innerHTML = `<span class="title">${ch.base !== undefined ? 'Chest of the map (id ' + ch.base + ')' : 'New chest'}</span>
    <span class="dim">cell ${ch.x},${ch.z}; examined (rooms) or searched (battles) from the next cell; its flag keeps it open</span>
    <label>holds <select id="chKind"><option value="item" ${gold ? '' : 'selected'}>an item</option><option value="gold" ${gold ? 'selected' : ''}>gold</option></select></label>
    <label id="chItemL" style="${gold ? 'display:none' : ''}">item ${itemSelect('chItem', ch.item)}</label>
    <label id="chGoldL" style="${gold ? '' : 'display:none'}">gold <input id="chGold" type="number" min="1" max="65535" value="${gold ? parseNum(ch.gold) : 100}"></label>
    <label>flag <input id="chFlag" value="${esc(ch.flag !== undefined ? String(ch.flag) : '')}" style="width:70px"> <span class="dim">(set when opened; 0xE00-0xEFF are free)</span></label>
    <label>front faces <select id="chFace">${FACINGS.map(([v, n]) => `<option value="${v}" ${v === ch.facing ? 'selected' : ''}>${n}</option>`).join('')}</select></label>
    <label><input type="checkbox" id="chLock" ${ch.locked ? 'checked' : ''}> locked <span class="dim">(only monsters open it, as S3's thieves)</span></label>
    <label>X <input id="chX" type="number" min="1" max="62" value="${ch.x}"></label><label>Z <input id="chZ" type="number" min="1" max="62" value="${ch.z}"></label>
    ${ch.base !== undefined ? `<label><input type="checkbox" id="chRem" ${ch.removed ? 'checked' : ''}> take it away</label>` : '<button id="chDel">Remove</button>'}`;
  const upd = () => {
    const e = chestCfg(ch), isGold = $('chKind').value === 'gold';
    $('chItemL').style.display = isGold ? 'none' : ''; $('chGoldL').style.display = isGold ? '' : 'none';
    if (isGold) { e.gold = +$('chGold').value; delete e.item; } else { if ($('chItem').value) e.item = $('chItem').value; else delete e.item; delete e.gold; }
    e.flag = $('chFlag').value.trim() || undefined; if (e.flag === undefined) delete e.flag;
    e.facing = $('chFace').value; if ($('chLock').checked) e.locked = true; else if (ch.base !== undefined && ch.locked) e.locked = false; else delete e.locked;
    if (+$('chX').value !== ch.x || +$('chZ').value !== ch.z) { e.x = +$('chX').value; e.z = +$('chZ').value; }
    if ($('chRem')) { if ($('chRem').checked) e.remove = true; else delete e.remove; }
    chestsChanged(); drawMap();
  };
  for (const id of ['chKind', 'chItem', 'chGold', 'chFlag', 'chFace', 'chLock', 'chX', 'chZ', 'chRem']) if ($(id)) $(id).onchange = upd;
  if ($('chDel')) $('chDel').onclick = () => { S.config.chests.splice(ch.k, 1); S.selChest = null; chestsChanged(); inspector(); drawMap(); };
}

function arrowHead(c, x0, y0, x1, y1) {
  const a = Math.atan2(y1 - y0, x1 - x0);
  c.fillStyle = c.strokeStyle; c.beginPath(); c.moveTo(x1, y1);
  c.lineTo(x1 - 10 * Math.cos(a - 0.4), y1 - 10 * Math.sin(a - 0.4)); c.lineTo(x1 - 10 * Math.cos(a + 0.4), y1 - 10 * Math.sin(a + 0.4)); c.fill();
}

const EMOTE_IMG = {};
function bubble(c, x, y, icon) {
  if (icon != null && EMOTE_PICS && EMOTE_PICS[icon & 15] || (icon != null && icon >= 12 && EMOTE_PICS && EMOTE_PICS[0])) {
    const k = (icon & 15) >= 12 ? 0 : icon & 15;     // 12-15 show the same as 0
    let im = EMOTE_IMG[k];
    if (!im) { im = EMOTE_IMG[k] = new Image(); im.onload = () => drawMap(); im.src = `/cache/emotes/${k}.png`; }
    if (im.complete && im.naturalWidth) { c.imageSmoothingEnabled = false; c.drawImage(im, x - im.width, y - im.height * 2 + 4, im.width * 2, im.height * 2); return; }
  }
  c.fillStyle = '#fff'; c.strokeStyle = '#0b1020'; c.lineWidth = 2;
  c.beginPath(); c.ellipse(x, y - 10, 12, 9, 0, 0, 7); c.fill(); c.stroke();
  c.fillStyle = '#0b1020'; c.font = 'bold 12px sans-serif'; c.textAlign = 'center'; c.textBaseline = 'middle'; c.fillText('!', x, y - 10);
}

function dialogBox(dlg) {
  const box = $('dialog');
  if (!dlg) { box.classList.add('hidden'); return; }
  box.classList.remove('hidden');
  if (dlg.ask) {
    $('dlgFace').className = 'face none'; $('dlgWho').textContent = 'Yes / No';
    $('dlgText').textContent = `(the player answers: ${S.answer === 'no' ? 'No' : 'Yes'})`; return;
  }
  const s = dlg.s; const cap = s.who && s.who.kind === 'caption';
  const who = cap ? `Caption (${s.caption.pos === 'at' ? 'at ' + s.caption.xy.join(',') : s.caption.pos}${s.caption.stay ? ', stays' : ''})` : s.who ? s.who.name : 'Narrator';
  $('dlgWho').textContent = who;
  const face = $('dlgFace');
  if (!s.who || s.who.kind === 'none' || cap) face.className = 'face none';
  else {
    face.className = 'face';
    const pf = speakerFace(s);
    if (pf) { face.style.backgroundImage = `url(${pf})`; face.textContent = ''; }
    else { face.style.backgroundImage = ''; face.textContent = who.slice(0, 1).toUpperCase(); }
  }
  // the page the time is on, typed out
  const pages = []; let cur = [];
  for (const l of (s.shown || s.text).concat([''])) { if (l) cur.push(shownText(l)); else if (cur.length) { pages.push(cur.join('\n')); cur = []; } }
  const total = pages.reduce((n, p) => n + p.length, 0) || 1;
  let chars = Math.floor(dlg.p * total * 1.15), pi = 0;
  while (pi < pages.length - 1 && chars > pages[pi].length) { chars -= pages[pi].length; pi++; }
  $('dlgText').textContent = (pages[pi] || '').slice(0, chars);
}

// ------------------------------------------------------------------------------------------------
// map interaction: pan, zoom, drag scene actors, double-click inserts X,Z

let drag = null;
map.addEventListener('wheel', (e) => {
  e.preventDefault();
  const r = map.getBoundingClientRect(); const [ix, iy] = toImg(e.clientX - r.left, e.clientY - r.top);
  S.view.zoom = Math.min(12, Math.max(0.1, S.view.zoom * (e.deltaY < 0 ? 1.15 : 1 / 1.15)));
  S.view.px = ix - (e.clientX - r.left) / S.view.zoom; S.view.py = iy - (e.clientY - r.top) / S.view.zoom;
  drawMap();
}, { passive: false });

function entryAt(sx, sy) {
  for (const e of S.base.entries) {
    const [x, y] = cellScreen(e.x, e.z);
    if (Math.hypot(x - sx, y - sy + 2) <= 11) return e.id;
  }
  return null;
}

function actorAt(sx, sy) {
  const k = keyAt(sx, sy);
  return k && k.startsWith('S:') ? (S.config.actors || []).findIndex((a) => 'S:' + a.name === k) : -1;
}

// the actor under a screen point (scene actors first, then the leader, then the room's people)
function keyAt(sx, sy) {
  const ppc = pxPerCell(); const r = Math.max(9, Math.min(18, ppc * 0.5));
  const { st } = stateAt(S.t);
  const keys = Object.keys(st.pos).filter((k) => st.vis[k] && (st.kind[k] !== 'base' || $('layBase').checked) && (st.kind[k] !== 'unit' || S.playing || S.t > 0))
    .sort((a, b) => ({ scene: 0, leader: 1, base: 2 })[st.kind[a]] - ({ scene: 0, leader: 1, base: 2 })[st.kind[b]]);
  for (const k of keys) {
    const [x, y] = cellScreen(st.pos[k].x, st.pos[k].z);
    if (Math.hypot(x - sx, y - sy) <= r) return k;
  }
  return null;
}

map.addEventListener('mousedown', (e) => {
  const r = map.getBoundingClientRect(); const sx = e.clientX - r.left, sy = e.clientY - r.top;
  if (e.button !== 0) return;
  hideMenu();
  if (miniAt(sx, sy)) { drag = { mini: true }; return; }
  if (S.camTool && !e.shiftKey && !S.template) {        // the camera tool: pan to the cell; a drag also faces that way
    const [cx, cz] = imgToCell(...toImg(sx, sy)); drag = { cam: [Math.round(cx * 2) / 2, Math.round(cz * 2) / 2] }; return;
  }
  if (PAINT.tool && !e.shiftKey && S.map && S.map.available) {      // the map painters: left paints, Alt restores
    const [cx, cz] = imgToCell(...toImg(sx, sy)); PAINT.stroke = new Set();
    if (PAINT.tool === 'copy') { pasteClip(cx, cz); return; }      // the copy tool: the copied box pasted here
    if (e.ctrlKey || e.metaKey) {                                  // the eyedropper: take what the cell has
      const x = Math.round(cx), z = Math.round(cz);
      if (PAINT.tool === 'tiles') {
        const w = tileAt(x, z);
        if ((w & 0xFF) !== 0xFF) { PAINT.tex = w & 0xFF; PAINT.flipH = !!(w & 0x1000); PAINT.flipV = !!(w & 0x2000); PAINT.rot = (w >> 8) & 3; }
      } else if (PAINT.tool === 'terrain') PAINT.terrain = terrainAt(x, z);
      else if (PAINT.tool === 'events') { const v = eventAt(x, z); PAINT.evType = v >> 4; PAINT.evId = v & 15; }
      else if (PAINT.tool === 'heights') { PAINT.hmode = 'set'; PAINT.hval = vertexAt(Math.round(cx + 0.5), Math.round(cz + 0.5)); }
      renderPaintBar(); return;
    }
    if (PAINT.brush === 'fill') { paintFill(cx, cz, e.altKey); return; }
    if (PAINT.brush === 'rect') { drag = { rect: [cx, cz], cur: [cx, cz], erase: e.altKey }; drawMap(); return; }
    drag = { paint: true, erase: e.altKey }; paintAt(cx, cz, e.altKey); return;
  }
  const slt = slotAt(sx, sy);
  if (slt) { S.selSlot = slt; S.selChest = null; S.selEntry = null; S.sel = -1; inspector(); drawMap(); drag = ro() ? null : { slot: slt }; return; }
  S.selSlot = null;
  const cht = chestAt(sx, sy);
  if (cht) { S.selChest = { base: cht.base, k: cht.k }; S.selEntry = null; S.sel = -1; inspector(); drawMap(); drag = S.template ? null : { chest: cht }; return; }
  S.selChest = null;
  const k = keyAt(sx, sy);
  const i = actorAt(sx, sy);
  const en = !k && ownEntries() && $('layEntries').checked ? entryAt(sx, sy) : null;
  if (en !== null) { S.selEntry = en; S.sel = -1; inspector(); drag = { entry: en }; drawMap(); return; }
  S.selEntry = null;
  if (k) { S.who = k; S.sel = i; inspector(); }
  if (i >= 0 && !S.template) drag = { actor: i };
  else drag = { pan: true, x: e.clientX, y: e.clientY, px: S.view.px, py: S.view.py, empty: !k && i < 0 };
  drawMap();
});
window.addEventListener('mousemove', (e) => {
  const r = map.getBoundingClientRect(); const sx = e.clientX - r.left, sy = e.clientY - r.top;
  if (sx >= 0 && sy >= 0 && sx < r.width && sy < r.height) {
    const [cx, cz] = imgToCell(...toImg(sx, sy));
    S.mouseCell = [Math.round(cx), Math.round(cz)];
    const evv = S.map && S.map.available && Math.round(cx) >= 0 && Math.round(cz) >= 0 && Math.round(cx) < 64 && Math.round(cz) < 64 ? eventAt(Math.round(cx), Math.round(cz)) : 0;
    $('cellInfo').textContent = `cell ${Math.round(cx)},${Math.round(cz)}` + (evv ? ` ${(EVNAME[evv >> 4] || 'event ').trim()} ${evv & 15}` : '') + (S.map && S.map.available && Math.round(cx) >= 0 && Math.round(cz) >= 0 && Math.round(cx) < 64 && Math.round(cz) < 64
      ? `: ${(S.map.grids.terrain_names || {})[terrainAt(Math.round(cx), Math.round(cz))] || ''}, height ${cellHeight(Math.round(cx), Math.round(cz))}` : '');
    if (PAINT.tool === 'copy' && COPY.clip && (!S.ghostCell || S.ghostCell[0] !== Math.round(cx) || S.ghostCell[1] !== Math.round(cz))) { S.ghostCell = [Math.round(cx), Math.round(cz)]; if (!drag) drawMap(); }
    if (PAINT.tool === 'heights') { const old = S.cursorCell; S.cursorCell = [cx, cz]; if (!drag && (!old || Math.abs(old[0] - cx) > 0.5 || Math.abs(old[1] - cz) > 0.5)) drawMap(); }
  }
  if (!drag) return;
  if (drag.mini) { miniAt(sx, sy); return; }
  if (drag.cam) { drag.cur = imgToCell(...toImg(sx, sy)); drawMap(); return; }
  if (drag.paint) { const [cx, cz] = imgToCell(...toImg(sx, sy)); paintAt(cx, cz, drag.erase); return; }
  if (drag.rect) { drag.cur = imgToCell(...toImg(sx, sy)); drawMap(); return; }
  if (drag.pan) {
    if (Math.abs(e.clientX - drag.x) + Math.abs(e.clientY - drag.y) > 3) drag.panned = true;
    S.view.px = drag.px - (e.clientX - drag.x) / S.view.zoom; S.view.py = drag.py - (e.clientY - drag.y) / S.view.zoom; drawMap();
  } else if (drag.slot) {
    const [cx, cz] = imgToCell(...toImg(sx, sy));
    moveSlot(drag.slot, cx, cz); drag.moved = true; drawMap();
  } else if (drag.chest) {
    const [cx, cz] = imgToCell(...toImg(sx, sy));
    if (Math.round(cx) !== drag.chest.x || Math.round(cz) !== drag.chest.z) { moveChest(drag.chest, cx, cz); S.selChest.k = drag.chest.k; drag.moved = true; drawMap(); }
  } else if (drag.entry !== undefined) {
    let [cx, cz] = imgToCell(...toImg(sx, sy));
    if (!e.altKey) { cx = Math.round(cx * 2) / 2; cz = Math.round(cz * 2) / 2; }
    const en = S.config.entries.find((x) => parseNum(x.id) === drag.entry);
    en.x = Math.round((cx + 0.5) * UNIT); en.z = Math.round((cz + 0.5) * UNIT); S.dirty = true; drag.moved = true;
    syncEntries(); rebuildSchedule(); inspector();
  } else if (drag.actor !== undefined) {
    let [cx, cz] = imgToCell(...toImg(sx, sy));
    if (!e.altKey) { cx = Math.round(cx * 2) / 2; cz = Math.round(cz * 2) / 2; }
    const a = S.config.actors[drag.actor];
    a.x = cellToFixed(cx); a.z = cellToFixed(cz); S.dirty = true; drag.moved = true;
    rebuildSchedule(); inspector();
  }
});
window.addEventListener('mouseup', () => {
  if (drag && drag.cam) {                              // the camera tool: the directions at the caret
    const d = drag; drag = null; const [x, z] = d.cam, ov = camOver();
    const dx = d.cur ? d.cur[0] - x : 0, dz = d.cur ? d.cur[1] - z : 0;
    if (Math.hypot(dx, dz) > 0.7) {
      const deg = Math.round(((Math.atan2(dx, dz) * 180 / Math.PI) + 360) % 360 / 5) * 5 % 360;
      insertStatement(['together:', `  [camera pans to ${x},${z}${ov}]`, `  [camera faces ${deg}${ov}]`]);
      status(`camera: pans to ${x},${z} and faces ${deg}\u00b0 (${yawName(deg)})`);
    } else { insertStatement(`[camera pans to ${x},${z}${ov}]`); status(`camera: pans to ${x},${z}`); }
    return;
  }
  if (drag && drag.rect) { const d = drag; drag = null; paintRect(d.rect, d.cur, d.erase); histCheck(); return; }
  if (drag && drag.moved) $('cfgOut').textContent = JSON.stringify(S.config, null, 2);
  if (drag && (drag.slot || drag.chest) && drag.moved) inspector();
  if (drag && drag.pan && !drag.panned && drag.empty && S.sel >= 0) { S.sel = -1; inspector(); drawMap(); }
  drag = null;
});
map.addEventListener('dblclick', (e) => {
  const r = map.getBoundingClientRect();
  if (PAINT.tool || S.camTool || S.template || miniAt(e.clientX - r.left, e.clientY - r.top, true)) return;   // painting, the camera tool, a game scene, the minimap
  let [cx, cz] = imgToCell(...toImg(e.clientX - r.left, e.clientY - r.top));
  cx = e.shiftKey ? Math.round(cx * 2) / 2 : Math.round(cx); cz = e.shiftKey ? Math.round(cz * 2) / 2 : Math.round(cz);
  S.lastCell = [cx, cz];
  const before = $('code').value.slice(0, $('code').selectionStart).split('\n').pop();
  const along = /\balong(\s+-?[\d.]+\s*,\s*-?[\d.]+)*\s*$/i.test(before);   // inside a path: the next point
  insertAtCaret((along && !/\s$/.test(before) ? ' ' : '') + `${cx},${cz}`);
  status(`inserted ${cx},${cz}`);
});

// ------------------------------------------------------------------------------------------------
// inspector: the selected scene actor

const ANGLES = [['north', 0x0000], ['east', 0x4000], ['south', 0x8000], ['west', 0xC000]];   // 0 faces +z (up the map)

function inspector() {
  const box = $('inspector');
  if (S.selSlot && S.battle) { slotInspector(box); return; }
  if (S.selChest) { chestInspector(box); return; }
  if (S.selEntry != null && ownEntries()) {
    const en = S.config.entries.find((x) => parseNum(x.id) === S.selEntry);
    if (en) {
      const ang = parseNum(en.angle || 0);
      box.innerHTML = `<span class="title">Arrival point</span>
        <label>id <input id="eId" type="number" min="0" max="31" value="${parseNum(en.id)}" title="the entry number a door or 'go to scene ... entry N' uses"></label>
        <label>X <input id="eX" type="number" step="0.5" value="${parseNum(en.x) / UNIT - 0.5}"></label>
        <label>Z <input id="eZ" type="number" step="0.5" value="${parseNum(en.z) / UNIT - 0.5}"></label>
        <label>facing <select id="eAng">${ANGLES.map(([n, v]) => `<option value="${v}" ${v === ang ? 'selected' : ''}>${n}</option>`).join('')}</select></label>
        <button id="eDel">Remove</button>`;
      const upd = () => {
        en.id = +$('eId').value; en.x = Math.round((+$('eX').value + 0.5) * UNIT); en.z = Math.round((+$('eZ').value + 0.5) * UNIT);
        en.angle = '0x' + (+$('eAng').value).toString(16).toUpperCase(); S.selEntry = en.id; S.dirty = true;
        fillEntries(); rebuildSchedule(); renderSettings();
      };
      for (const id of ['eId', 'eX', 'eZ', 'eAng']) $(id).onchange = upd;
      $('eDel').onclick = () => {
        if (S.config.entries.length <= 1) { status('a scene needs one arrival point', 'err'); return; }
        S.config.entries = S.config.entries.filter((x) => x !== en); S.selEntry = null; S.dirty = true; fillEntries(); inspector(); rebuildSchedule();
      };
      return;
    }
  }
  const a = (S.config.actors || [])[S.sel];
  if (!a && S.who === 'L') {
    const e = S.castById[S.leader];
    box.innerHTML = `<span class="title">Leader</span><span class="dim">${e ? esc(e.name) + ' in the preview (the scenario decides in the game).' : ''}
      Right-click the map for directions; the snippet buttons write <b>Leader</b> lines.</span>`;
    return;
  }
  if (!a && S.who && S.who.startsWith('A:')) {
    const id = +S.who.slice(2); const b = S.base.actors.find((x) => x.id === id);
    const nm = castNameOf(id);
    box.innerHTML = `<span class="title">Room person</span><span>${esc(b ? b.label : S.who)}</span>` +
      (nm ? `<span class="dim">in the script as <b>${esc(nm)}</b></span>` :
        `<button id="iNameIt" title="Adds a cast line so the script can name them">Name in script...</button>`) +
      `<span class="dim">Right-click the map for directions.</span>`;
    if (!nm) $('iNameIt').onclick = () => { const n = whoName(S.who, true); if (n) { status(`${n} = actor ${id}`); inspector(); } };
    return;
  }
  if (!a) {
    box.innerHTML = `<span class="dim">Click someone on the map to direct them (right-click for walks, turns, camera), drag a gold actor to move it, double-click to put a cell's X,Z in the script (Shift: half cells).</span>`;
    return;
  }
  const ang = parseNum(a.angle || 0);
  const sp = parseNum(a.sprite);
  const pe = sp <= 59 && S.castById[sp];
  box.innerHTML = (pe ? `<img src="${pe.img[0]}" alt="" style="width:32px;height:32px;border-radius:4px;border:1px solid #3a4870">` : '') +
    `<span class="title">${pe ? esc(pe.name) : 'Actor'}</span>
    <label>name <input class="name" id="iName" value="${esc(a.name)}"></label>
    <label>sprite <input id="iSprite" value="${esc(a.sprite)}" title="0-59: that character; else an NPC sprite of the room's sheet"></label>
    <label>X <input id="iX" type="number" step="0.5" value="${fixedToCell(parseNum(a.x))}"></label>
    <label>Z <input id="iZ" type="number" step="0.5" value="${fixedToCell(parseNum(a.z))}"></label>
    <label>facing <select id="iAng">${ANGLES.map(([n, v]) => `<option value="${v}" ${v === ang ? 'selected' : ''}>${n}</option>`).join('')}
      ${ANGLES.some(([, v]) => v === ang) ? '' : `<option value="${ang}" selected>0x${ang.toString(16)}</option>`}</select></label>
    <label title="What they do while nobody talks to them: the room people's own idle, stand still, wander about their place (S3's town wanderers), look around now and then, or walk to a cell and back">idle <select id="iIdle">
      <option value="base">as the room's people</option><option value="still">stands still</option><option value="wander">wanders about</option>
      <option value="look">looks around</option><option value="pace">paces to a cell and back</option></select></label>
    <span id="iPace"></span>
    <button id="iDel">Remove</button>` + (() => {
      const b = charBudget();
      return b.n ? `<span class="dim" title="Characters standing in the room load their sprite sets after the room's own; the build uses the full sets if they all fit">characters: ${b.n}, ${kb(b.sets === 'full' ? b.full : b.small)} of ${kb(b.space)} (${b.over ? 'too many' : b.sets + ' sprite sets'})</span>` : '';
    })();
  const upd = () => {
    const old = a.name;
    a.name = $('iName').value.replace(/\W/g, '_') || old; a.sprite = $('iSprite').value;
    a.x = cellToFixed(+$('iX').value); a.z = cellToFixed(+$('iZ').value); a.angle = '0x' + (+$('iAng').value).toString(16).toUpperCase();
    S.dirty = true; $('cfgOut').textContent = JSON.stringify(S.config, null, 2);
    if (a.name !== old) scheduleParse(); else rebuildSchedule();
  };
  for (const id of ['iName', 'iSprite', 'iX', 'iZ', 'iAng']) $(id).onchange = upd;
  // idle: scene.json "script" (base, still, wander, look, pace X,Z)
  const scr = String(a.script || 'base').trim().toLowerCase(), pm = /^pace\s+(-?[\d.]+)\s*,\s*(-?[\d.]+)/.exec(scr);
  $('iIdle').value = pm ? 'pace' : ['base', 'still', 'wander', 'look'].includes(scr) ? scr : 'base';
  const idleUpd = () => {
    const k = $('iIdle').value;
    if (k === 'pace') {
      if (!$('iPx')) {
        const [x0, z0] = [fixedToCell(parseNum(a.x)), fixedToCell(parseNum(a.z))];
        $('iPace').innerHTML = `to X <input id="iPx" type="number" value="${pm ? pm[1] : x0 + 3}" style="width:50px"> Z <input id="iPz" type="number" value="${pm ? pm[2] : z0}" style="width:50px">`;
        $('iPx').onchange = $('iPz').onchange = idleUpd;
      }
      a.script = `pace ${+$('iPx').value},${+$('iPz').value}`;
    } else { $('iPace').innerHTML = ''; if (k === 'base') delete a.script; else a.script = k; }
    S.dirty = true; $('cfgOut').textContent = JSON.stringify(S.config, null, 2);
  };
  $('iIdle').onchange = idleUpd;
  if (pm) { $('iPace').innerHTML = `to X <input id="iPx" type="number" value="${pm[1]}" style="width:50px"> Z <input id="iPz" type="number" value="${pm[2]}" style="width:50px">`; $('iPx').onchange = $('iPz').onchange = idleUpd; }
  $('iDel').onclick = () => { S.config.actors.splice(S.sel, 1); S.sel = -1; S.dirty = true; inspector(); scheduleParse(); };
}

// ---- the monsters page as a popup (build 79); a battle's bank monsters are read again when it closes
function openMonsters(bank) {
  $('popup').classList.remove('hidden');
  $('popFrame').src = '/monsters?embed=1' + (bank !== undefined && bank !== null ? '&bank=' + bank : '');
}
async function closeMonsters() {
  $('popup').classList.add('hidden'); $('popFrame').src = 'about:blank';
  if (S.config && S.config.battle && S.bank >= 4 && !S.template) {
    S.bankMons = await api(`/api/mixbank/${S.bank}/report`).catch(() => S.bankMons); inspector(); drawMap();
  }
}
$('btnMonsters').onclick = () => openMonsters(S.bank >= 4 ? S.bank : undefined);
$('popClose').onclick = closeMonsters;
window.addEventListener('keydown', (e) => { if (e.key === 'Escape' && !$('popup').classList.contains('hidden')) closeMonsters(); });

// ---- game scenes (build 79): a scene of the game, read only, as a template (server template_info: its map,
// people, exits, chests and battle placements as for a base room; the script panel holds an outline of its
// events, written as comments)
function setTemplateUI(t) {
  S.template = t || null;
  document.body.classList.toggle('template', !!t);
  $('code').readOnly = !!t;
  for (const id of ['btnSave', 'btnCheck', 'btnRun', 'btnAddActor', 'btnAddEntry', 'btnAddChest', 'btnAddBarrel', 'paintTool']) $(id).disabled = !!t;
  $('btnFromTemplate').style.display = t ? '' : 'none';
  if (t) { PAINT.tool = ''; $('paintTool').value = ''; renderPaintBar(); }
  const sel = $('scenePick'); let o = sel.querySelector('option[data-template]');
  if (t) {
    if (!o) { o = document.createElement('option'); o.dataset.template = '1'; sel.insertBefore(o, sel.firstChild); }
    o.value = ''; o.textContent = `game scene: ${BANKS[t.bank] || 'bank ' + t.bank} ${t.row} (${t.x1})`; sel.value = '';
  } else if (o) o.remove();
}
// every monster of the four discs, {tag: {id: monster}} (name, level, stats, items, spells: tools/monsters), once
async function loadMonNames() {
  if (S.monNames) return;
  const all = await api('/api/monsters').catch(() => []); S.monNames = {};
  for (const m of all) (S.monNames[m.tag] = S.monNames[m.tag] || {})[m.id] = m;
}
async function openTemplate(bank, row) {
  if (S.dirty && !confirm(`Discard unsaved changes to ${S.name}?`)) return false;
  status('loading the game scene ...');
  const t = await api(`/api/template/${bank}/${row}`);
  const base = await api(`/api/base/${bank}/${row}`);
  const battle = t.battle ? await api(`/api/battle/${bank}/${row}`) : null;
  await loadMonNames();
  S.name = null; S.sel = -1; S.t = 0; S.playing = false; S.orig = null;
  S.config = { scene: row, base: row, bank, test: true };
  if (t.battle) S.config.battle = {};
  S.script = t.script; $('code').value = t.script;
  S.bank = bank; S.roomBank = bank;
  S.base = base;
  S.battle = battle; S.selSlot = null; S.bankMons = null; S.selChest = null;
  $('btnAddActor').textContent = t.battle ? '+ Enemy' : '+ Actor';
  S.leader = S.base.leader; if ($('leaderPick').options.length) $('leaderPick').value = S.leader;
  S.npcFaces = {}; for (const a of S.base.actors) if (a.code > 59 && a.face != null) S.npcFaces[a.code] = a.face;
  setTemplateUI(t);
  fillEntries();
  S.map = await loadSceneMap();
  await loadMapImages();
  S.dirty = false;
  renderHighlight();
  await reparse();
  fitMap(); inspector(); histReset();
  status(`${BANKS[bank]} scene ${row} (${t.x1}): read only, ${t.events} events outlined` + (t.battle ? '; click a slot to see its monster' : ''));
}
$('btnGame').onclick = async () => {
  modal(`<h3>Game scenes</h3>
    <div class="row"><label>scenario</label><select id="gBank">${SCEN_ORDER.map((i) => `<option value="${i}" ${i === (S.template ? S.template.bank : SCEN_ORDER[0]) ? 'selected' : ''}>${BANKS[i]}</option>`).join('')}</select></div>
    <div class="row"><label>find</label><input id="gFind" placeholder="row, scene file, map or note"></div>
    <select id="gRow" size="16" style="width:100%"></select>
    <p class="dim">Opens a scene of the game read only: its map, people, exits, chests and battle placements, and an
    outline of its events with its lines in the script panel. "New scene from this" starts a scene of your own on it.</p>`,
  async () => { const r = $('gRow').value; if (r === '') return false; await openTemplate(+$('gBank').value, +r).catch((e) => status(e.message, 'err')); }, 'Open');
  let rows = [];
  const fill = () => {
    const f = $('gFind').value.toLowerCase();
    $('gRow').innerHTML = rows.filter((r) => r.x1 && /^X1/i.test(r.x1) && (!f || `${r.row} ${r.x1} ${r.mpd || ''} ${r.note || ''}`.toLowerCase().includes(f)))
      .map((r) => `<option value="${r.row}">${r.row} · ${esc(r.x1)}${/BTL/i.test(r.x1) ? ' (battle)' : ''}${r.mpd ? ' · ' + esc(r.mpd) : ''}${r.note ? ' · ' + esc(r.note) : ''}</option>`).join('');
  };
  const load = async () => { rows = await api('/api/rows?bank=' + $('gBank').value); fill(); };
  $('gBank').onchange = load; $('gFind').oninput = fill;
  $('gRow').ondblclick = () => $('modalOk').click();
  await load();
};
$('btnFromTemplate').onclick = async () => {
  const t = S.template; if (!t) return;
  await $('btnNew').onclick();
  const banks = [...$('nBank').options].map((o) => +o.value);
  if (t.battle) {                                     // battles become scenes of a mixed bank
    const mixed = banks.find((b) => b >= 4);
    if (mixed === undefined) { status('a battle scene needs a mixed monster bank (Monsters: make one)', 'err'); return; }
    $('nBank').value = mixed; $('nFrom').value = t.bank; $('nBattle').checked = true;
  } else $('nBank').value = banks.includes(t.bank) ? t.bank : 0;
  await $('nBank').onchange();
  $('nBase').value = String(t.row);
};

// ---- story flags (build 79; tools/scenes/flagindex.py): names per bank (scenes/flags.json), every use, clashes
const FG = { rep: null, edits: {} };
const fgKey = (b, f) => `${b}:${f}`;
const FG_BANKS = () => [[-1, 'shared'], [1, 'S1'], [2, 'S2'], [0, 'S3'], [3, 'PD'], [4, 'bank 4'], [5, 'bank 5']];
async function openFlags() {
  $('flagPop').classList.remove('hidden');
  FG.rep = await api('/api/flagindex'); FG.edits = {};
  $('fgBank').innerHTML = '<option value="all">all banks</option>' + FG_BANKS().filter(([b]) => b >= 0).map(([b, n]) => `<option value="${b}" ${S.bank === b ? 'selected' : ''}>${n}</option>`).join('');
  $('fgNewBank').innerHTML = FG_BANKS().filter(([b]) => b >= 0).map(([b, n]) => `<option value="${b}" ${S.bank === b ? 'selected' : ''}>${n}</option>`).join('');
  $('fgRanges').innerHTML = FG.rep.ranges.map(([a, z, k, t]) => `0x${a.toString(16).toUpperCase()}-0x${z.toString(16).toUpperCase()}: ${esc(t)}`).join('<br>')
    + `<br>shared by every bank (campaign.json): ${FG.rep.shared.map(([a, z]) => a === z ? '0x' + a.toString(16).toUpperCase() : `0x${a.toString(16).toUpperCase()}-0x${z.toString(16).toUpperCase()}`).join(', ')}`
    + '<br>Each bank has its own flag array, so the same number means something else in another bank. A named flag can be written by name in that bank\'s scripts (set flag NAME, if flag NAME:).';
  renderFlags();
}
function fgFree(b, lo, hi) {
  const used = new Set(FG.rep.flags.filter((e) => e.bank === b).map((e) => e.flag));
  for (let f = lo; f <= hi; f++) if (!used.has(f)) return '0x' + f.toString(16).toUpperCase();
  return 'none';
}
function renderFlags() {
  const bank = $('fgBank').value, q = $('fgFind').value.trim().toLowerCase(), warnOnly = $('fgWarn').checked;
  const bname = Object.fromEntries(FG_BANKS());
  const rows = FG.rep.flags.filter((e) => (bank === 'all' || e.bank === +bank) && (!warnOnly || e.warnings.length)
    && (!q || `0x${e.flag.toString(16)} ${e.name} ${e.note} ${e.uses.map((u) => u.scene + ' ' + u.where).join(' ')}`.toLowerCase().includes(q)));
  $('fgRows').innerHTML = rows.map((e) => {
    const k = fgKey(e.bank, e.flag), ed = FG.edits[k] || {};
    return `<tr class="${e.shared ? 'shared' : ''}" data-k="${k}"><td>${bname[e.bank] || e.bank}</td><td class="mono">0x${e.flag.toString(16).toUpperCase().padStart(3, '0')}</td>
      <td><input class="fgN" value="${esc(ed.name !== undefined ? ed.name : e.name)}" placeholder="NAME_IN_CAPS"></td>
      <td><input class="fgT" value="${esc(ed.note !== undefined ? ed.note : e.note)}"></td>
      <td class="uses">${e.uses.map((u) => `<a data-scene="${esc(u.scene)}" title="${esc(u.where)}">${esc(u.scene)}</a><span class="dim">${esc(u.where)}</span><br>`).join('') || '<span class="dim">not used yet</span>'}</td>
      <td class="${e.warnings.length ? 'warn' : 'dim'}">${esc(e.warnings.join('; ') || e.range)}</td></tr>`;
  }).join('') || '<tr><td colspan="6" class="dim">No flags.</td></tr>';
  for (const tr of $('fgRows').querySelectorAll('tr[data-k]')) {
    const k = tr.dataset.k;
    tr.querySelector('.fgN').oninput = (ev) => { (FG.edits[k] = FG.edits[k] || {}).name = ev.target.value.trim(); };
    tr.querySelector('.fgT').oninput = (ev) => { (FG.edits[k] = FG.edits[k] || {}).note = ev.target.value; };
  }
  for (const a of $('fgRows').querySelectorAll('a[data-scene]')) a.onclick = () => {
    const s = a.dataset.scene;
    if (/\.json$/.test(s)) { status(`${s}: edit it in the repository (or the Monsters popup for banks)`); return; }
    $('flagPop').classList.add('hidden'); openScene(s);
  };
  const b = bank === 'all' ? S.bank || 0 : +bank;
  $('fgNext').textContent = `next free in ${bname[b]}: chest/barrel ${fgFree(b, 0xE00, 0xEFF)}, event ${fgFree(b, 0xF88, 0xFBF)}`;
}
$('btnFlags').onclick = () => openFlags().catch((e) => status(e.message, 'err'));
$('fgClose').onclick = () => $('flagPop').classList.add('hidden');
$('fgBank').onchange = renderFlags; $('fgFind').oninput = renderFlags; $('fgWarn').onchange = renderFlags;
$('fgAdd').onclick = () => {
  const b = +$('fgNewBank').value, f = parseNum($('fgNewFlag').value);
  if (!(f >= 0 && f <= 0xFFF)) { status('a flag is 0..0xFFF', 'err'); return; }
  if (!FG.rep.flags.some((e) => e.bank === b && e.flag === f)) FG.rep.flags.push({ bank: b, flag: f, name: '', note: '', range: '', shared: false, uses: [], warnings: [] });
  FG.rep.flags.sort((x, y) => x.bank - y.bank || x.flag - y.flag);
  $('fgBank').value = String(b); renderFlags();
};
$('fgSave').onclick = async () => {
  const all = FG.rep.flags.map((e) => {
    const ed = FG.edits[fgKey(e.bank, e.flag)] || {};
    return { bank: e.bank, flag: '0x' + e.flag.toString(16), name: ed.name !== undefined ? ed.name : e.name, note: ed.note !== undefined ? ed.note : e.note };
  }).filter((e) => e.bank >= 0 && (e.name || e.note));
  try { FG.rep = await api('/api/flagnames', { flags: all }); FG.edits = {}; renderFlags(); status(`saved ${all.length} flag names (scenes/flags.json)`, 'ok'); scheduleParse(); }
  catch (e) { status(e.message, 'err'); }
};
window.addEventListener('keydown', (e) => { if (e.key === 'Escape' && !$('flagPop').classList.contains('hidden')) $('flagPop').classList.add('hidden'); });

// ---- the flag under the caret (build 79): its number, name and uses in the status line
let caretFlagLast = '';
async function caretFlag() {
  const line = ($('code').value.split('\n')[caretLine() - 1] || '');
  const m = line.match(/flag\s+([A-Za-z_][\w]*|0x[0-9a-f]+|\d+)/i);
  if (!m || m[1] === caretFlagLast) { if (!m) caretFlagLast = ''; return; }
  caretFlagLast = m[1];
  if (!FG.rep) FG.rep = await api('/api/flagindex').catch(() => null);
  if (!FG.rep) return;
  const defs = (S.parse && S.parse.defines) || {};
  const v = /^(0x[0-9a-f]+|\d+)$/i.test(m[1]) ? parseNum(m[1]) : defs[m[1]];
  if (v === undefined) return;
  const e = FG.rep.flags.find((x) => x.flag === v && (x.bank === S.bank || x.bank === -1));
  const sh = FG.rep.shared.some(([a, z]) => a <= v && v <= z);
  status(`flag 0x${v.toString(16).toUpperCase()}${e && e.name ? ' ' + e.name : ''}${sh ? ' (shared by every bank)' : ''}: `
    + (e ? e.uses.map((u) => `${u.scene} ${u.where}`).join('; ') || 'no other uses' : 'no other uses') + (e && e.warnings.length ? ' !! ' + e.warnings.join('; ') : ''));
}

// ---- copy, paste, duplicate map objects (build 79): actors, chests, enemies; Ctrl+C / Ctrl+V (at the mouse) / Ctrl+D
function selectedObject() {
  if (S.selChest) { const ch = chestList().find((c) => (S.selChest.base !== undefined ? c.base === S.selChest.base : c.base === undefined && c.k === S.selChest.k)); if (ch) return { kind: 'chest', data: ch, x: ch.x, z: ch.z }; }
  if (S.selSlot && S.battle) {
    const { t, sl } = S.selSlot, m = slotMonster(t, sl), [x, y] = slotPos(t, sl);
    if (sl.id < 0 || sl.id === 0x5B) return null;
    const a = sl.added !== undefined ? JSON.parse(JSON.stringify(S.config.battle.add[sl.added])) : { table: t, monster: m.spec };
    if (!a.monster) return null;
    return { kind: 'enemy', data: a, x, z: y };
  }
  if (S.sel >= 0 && S.config.actors && S.config.actors[S.sel]) {
    const a = S.config.actors[S.sel];
    return { kind: 'actor', data: JSON.parse(JSON.stringify(a)), x: Math.round(fixedToCell(a.x)), z: Math.round(fixedToCell(a.z)) };
  }
  return null;
}
function pasteObject(clip, x, z) {
  if (!clip || S.template) return;
  if (clip.kind === 'chest') {
    const c = { x, z, flag: nextFlag(), facing: clip.data.facing || '-z' };
    if (clip.data.gold !== undefined) c.gold = parseNum(clip.data.gold); else if (clip.data.item !== undefined) c.item = '0x' + parseNum(clip.data.item).toString(16).toUpperCase();
    if (clip.data.locked) c.locked = true;
    S.config.chests = S.config.chests || []; S.config.chests.push(c);
    S.selChest = { k: S.config.chests.length - 1 }; S.selSlot = null; S.sel = -1; chestsChanged();
  } else if (clip.kind === 'enemy') {
    if (!S.config.battle) { status('enemies paste into battle scenes', 'err'); return; }
    const a = Object.assign({}, clip.data, { x, y: z });
    const b = S.config.battle; b.add = b.add || [];
    if (!slotTables().some((t) => t.table === parseNum(a.table))) a.table = slotTables()[0].table;
    const bm = ((S.bankMons && S.bankMons.monsters) || []).find((m) => m.spec === a.monster);
    if ((bm && bm.id === 0x5F) || a.flag !== undefined) a.flag = nextFlag();             // a barrel: its own broken flag
    b.add.push(a); const k = b.add.length - 1;
    S.selSlot = { t: parseNum(a.table), slot: 'add' + k, sl: { added: k, slot: 'add' + k } }; S.selChest = null; S.sel = -1;
  } else if (clip.kind === 'actor') {
    if (parseNum(clip.data.sprite) <= 59) { status(`${clip.data.name} is a character: a character stands in a scene once (drag them from the cast to move them)`, 'err'); return; }
    const a = Object.assign({}, clip.data); let n = 2; const base = a.name.replace(/\d+$/, '');
    while ((S.config.actors || []).some((x) => x.name === base + n)) n++;
    a.name = base + n; a.x = cellToFixed(x); a.z = cellToFixed(z);
    S.config.actors = S.config.actors || []; S.config.actors.push(a); S.sel = S.config.actors.length - 1; S.selChest = null; S.selSlot = null;
    scheduleParse();
  }
  S.dirty = true; $('cfgOut').textContent = JSON.stringify(S.config, null, 2); inspector(); rebuildSchedule(); drawMap(); histCheck();
  status(`pasted the ${clip.kind} at ${x},${z}`);
}
const popupOpen = () => !!document.querySelector('.modal:not(.hidden), .popup:not(.hidden)');
window.addEventListener('keydown', (e) => {
  const typing = document.activeElement && /^(TEXTAREA|INPUT|SELECT)$/.test(document.activeElement.tagName);
  if (typing || !(e.ctrlKey || e.metaKey) || S.template || popupOpen()) return;
  if (String(window.getSelection() || '')) return;     // text selected on the page: the browser copies it
  const k = e.key.toLowerCase();
  if (k === 'c') { const o = selectedObject(); if (o) { S.clip = o; status(`copied the ${o.kind}: Ctrl+V pastes it where the mouse is`); e.preventDefault(); } }
  else if (k === 'v' && S.clip) { e.preventDefault(); const [x, z] = S.mouseCell || [S.clip.x + 1, S.clip.z]; pasteObject(S.clip, x, z); }
  else if (k === 'd') { const o = selectedObject(); if (o) { e.preventDefault(); pasteObject(o, Math.min(62, o.x + 1), o.z); } }
});

// ---- check all (build 79): problems across every scene (server project_check); a problem opens its scene
$('btnCheckAll').onclick = async () => {
  status('checking every scene ...');
  const ps = await api('/api/check_all').catch((e) => { status(e.message, 'err'); return null; });
  if (!ps) return;
  const n = (lv) => ps.filter((p) => p.level === lv).length;
  status(`check all: ${n('error')} errors, ${n('warning')} warnings`, n('error') ? 'err' : 'ok');
  modal(`<h3>Check all: ${n('error')} errors, ${n('warning')} warnings</h3><div class="hits">${ps.map((p, k) =>
    `<div class="hit" data-k="${k}"><b class="${p.level === 'error' ? 'err' : ''}">${p.level}</b> <b>${esc(p.scene)}</b>${p.line ? ` <span class="dim">line ${p.line}</span>` : ''}<br>${esc(p.message)}${p.fix ? ` <button class="fixb" data-k="${k}">${esc(p.fix.label)}</button>` : ''}</div>`).join('')
    || '<span class="dim">No problems found.</span>'}</div>`);
  for (const b of document.querySelectorAll('.fixb')) b.onclick = async (ev) => {    // a quick fix
    ev.stopPropagation(); const f = ps[+b.dataset.k].fix;
    try {
      if (f.kind === 'bank_add') {
        const banks = await api('/api/mixbanks'), defn = banks[f.bank].defn;
        defn.monsters = defn.monsters || [];
        if (!defn.monsters.some((x) => (typeof x === 'string' ? x : x.monster) === f.spec)) defn.monsters.push(f.spec);
        await api('/api/mixbank', { bank: f.bank, defn });
        b.textContent = 'added'; b.disabled = true; status(`${f.spec} added to bank ${f.bank}`, 'ok');
        if (S.bank === f.bank && S.config.battle) { S.bankMons = await api(`/api/mixbank/${S.bank}/report`); drawMap(); }
      } else if (f.kind === 'enemies_map') {
        if (S.name === f.scene) {                     // the open scene: a change to save, undoable
          const bt = S.config.battle; bt.enemies = bt.enemies || {}; bt.enemies[f.from] = f.to;
          S.dirty = true; $('cfgOut').textContent = JSON.stringify(S.config, null, 2); histCheck(); drawMap(); inspector();
          status(`${f.scene}: ${f.from} becomes ${f.to} (save the scene)`, 'ok');
        } else {
          const sc = await api('/api/scene/' + f.scene), bt = sc.config.battle;
          bt.enemies = bt.enemies || {}; bt.enemies[f.from] = f.to;
          await api('/api/scene/' + f.scene, { config: sc.config, script: null });
          status(`${f.scene}: ${f.from} becomes ${f.to} (saved)`, 'ok');
        }
        b.textContent = 'done'; b.disabled = true;
      }
    } catch (e) { status(e.message, 'err'); }
  };
  for (const el of document.querySelectorAll('.hit')) el.onclick = async () => {
    const p = ps[+el.dataset.k]; if (!/^[a-z0-9_]+$/.test(p.scene)) return;
    $('modal').classList.add('hidden');
    if (S.name !== p.scene && !(await openScene(p.scene).catch((e) => { status(e.message, 'err'); return false; }))) return;
    if (p.line) { document.querySelector('[data-rtab="script"]').click(); goLine(p.line); }
  };
};

// ---- find in all scenes (build 79): scripts, texts, C sources and settings; a result opens the scene at the line
$('findAll').addEventListener('keydown', async (e) => {
  if (e.key !== 'Enter') return;
  const q = $('findAll').value.trim(); if (!q) return;
  const hits = await api('/api/search?q=' + encodeURIComponent(q)).catch(() => []);
  modal(`<h3>"${esc(q)}" in the scenes: ${hits.length}${hits.length >= 300 ? '+' : ''}</h3><div class="hits">${hits.map((h, k) =>
    `<div class="hit" data-k="${k}"><b>${esc(h.scene)}</b> <span class="dim">${esc(h.file)}:${h.line}</span><br><span class="mono">${esc(h.text)}</span></div>`).join('')
    || '<span class="dim">Nothing found.</span>'}</div>`);
  for (const el of document.querySelectorAll('.hit')) el.onclick = async () => {
    const h = hits[+el.dataset.k]; $('modal').classList.add('hidden');
    if (S.name !== h.scene && !(await openScene(h.scene).catch((e) => { status(e.message, 'err'); return false; }))) return;
    if (/\.sfs$/.test(h.file)) { document.querySelector('[data-rtab="script"]').click(); goLine(h.line); }
    else if (h.file === 'scene.json') document.querySelector('[data-rtab="cfg"]').click();
    status(`${h.scene}: ${h.file} line ${h.line}`);
  };
});

// ---- the camera tool (build 80): directions written from the map and the bar, the camera shown at the caret
function camOver() { const n = parseInt(($('camOver') || {}).value, 10); return n > 0 ? ` over ${n}` : ''; }
function camAtCaret() { return stateAt(S.t).st; }
function camBar() {
  const bar = $('camBar');
  if (!S.camTool) { bar.style.display = 'none'; return; }
  bar.style.display = '';
  if (!bar.dataset.built) {
    bar.dataset.built = '1';
    const B = (id, label, title) => `<button data-cam="${id}" title="${title}">${label}</button>`;
    bar.innerHTML = `<b>Camera</b> <span class="dim">click the map: pan there; drag: pan and face that way</span>
      ${B('turnL', '\u27f2 45\u00b0', 'camera turns -45 (to the left)')}${B('turnR', '45\u00b0 \u27f3', 'camera turns 45 (to the right)')}
      ${B('N', 'N', 'camera faces north (up the map)')}${B('E', 'E', 'camera faces east')}${B('S', 'S', 'camera faces south')}${B('W', 'W', 'camera faces west')}
      ${B('tiltD', 'tilt \u25bc', 'camera tilts down 10 (looks more from above)')}${B('tiltU', 'tilt \u25b2', 'camera tilts up 10')}
      ${B('zoomIn', 'zoom +', 'camera zooms in 4 cells')}${B('zoomOut', 'zoom \u2212', 'camera zooms out 4 cells')}${B('zoomN', 'normal', 'camera zooms to 16 and tilts back to the normal view')}
      ${B('follow', 'follow', 'camera follows the selected person (else the leader)')}${B('shake', 'shake', 'camera shakes')}${B('still', 'stop shake', 'camera stops shaking')}
      <label class="dim">over <input id="camOver" type="number" min="0" max="600" value="40" style="width:52px"> frames</label>
      <span class="camread" id="camRead"></span>`;
    for (const b of bar.querySelectorAll('[data-cam]')) b.onclick = () => camButton(b.dataset.cam);
  }
  const st = camAtCaret();
  $('camRead').textContent = st.cam ? 'here the camera ' + camWords(st) : '';
}
function camButton(k) {
  const st = camAtCaret(), cm = st.cam, ov = camOver();
  const lines = {
    turnL: `[camera turns -45${ov}]`, turnR: `[camera turns 45${ov}]`,
    N: `[camera faces north${ov}]`, E: `[camera faces east${ov}]`, S: `[camera faces south${ov}]`, W: `[camera faces west${ov}]`,
    tiltD: `[camera tilts down 10${ov}]`, tiltU: `[camera tilts up 10${ov}]`,
    zoomIn: `[camera zooms to ${Math.max(4, Math.round(cm.dist) - 4)}${ov}]`, zoomOut: `[camera zooms to ${Math.min(40, Math.round(cm.dist) + 4)}${ov}]`,
    shake: '[camera shakes]', still: '[camera stops shaking]',
  };
  if (k === 'zoomN') {
    const out = [`[camera zooms to 16${ov}]`];
    const back = Math.round(-28.125 - cm.pitch);
    if (back) out.push(`[camera tilts ${back > 0 ? 'up' : 'down'} ${Math.abs(back)}${ov}]`);
    insertStatement(out.length > 1 ? ['together:'].concat(out.map((l) => '  ' + l)) : out[0]);
  } else if (k === 'follow') {
    const n = whoName(S.who, true) || 'Leader'; insertStatement(`[camera follows ${n}]`);
  } else insertStatement(lines[k]);
}
$('btnCamTool').onclick = () => {
  S.camTool = !S.camTool; $('btnCamTool').classList.toggle('on', S.camTool);
  if (S.camTool) { PAINT.tool = ''; $('paintTool').value = ''; renderPaintBar(); $('layCamera').checked = true; if (!S.playing && S.sched) S.t = caretTime(); }
  camBar(); drawTimeline(); drawMap();
  status(S.camTool ? 'camera tool: click the map to pan, drag to pan and face; the map shows the camera at the script line you are on' : 'camera tool off');
};
$('layCamera').onchange = () => drawMap();

$('btnAddChest').onclick = () => {
  const [x, z] = S.lastCell || (S.base.entries[0] ? [Math.round(S.base.entries[0].x), Math.round(S.base.entries[0].z) - 2] : [32, 32]);
  S.config.chests = S.config.chests || [];
  const it = (S.items || []).find((i) => /herb|seed/i.test(i.name)) || (S.items || [])[1];
  S.config.chests.push({ x: Math.round(x), z: Math.round(z), item: it ? '0x' + it.id.toString(16).toUpperCase() : '0x5A', flag: nextFlag(), facing: '-z' });
  S.selChest = { k: S.config.chests.length - 1 }; S.selSlot = null; $('layChests').checked = true;
  chestsChanged(); inspector(); drawMap();
  status('added a chest where you last double-clicked: drag it, pick its item in the inspector');
};
$('btnAddBarrel').onclick = () => {
  const bm = (S.bankMons && S.bankMons.monsters) || [], br = bm.find((m) => m.id === 0x5F);
  if (!br) { status('the bank has no barrel: add "S3:0x5F" (or S1\'s Barrel) to its monsters on the Monsters page', 'err'); return; }
  const t = slotTables().find((x) => x.slots.some((sl) => sl.id >= 0 && sl.id !== 0x5B)) || slotTables()[0];
  const [x, z] = S.lastCell || [32, 32];
  const b = S.config.battle; b.add = b.add || [];
  b.add.push({ table: t.table, monster: br.spec, x: Math.round(x), y: Math.round(z), flag: nextFlag() });
  S.selSlot = { t: t.table, slot: 'add' + (b.add.length - 1), sl: { added: b.add.length - 1, slot: 'add' + (b.add.length - 1) } }; S.selChest = null;
  S.dirty = true; $('cfgOut').textContent = JSON.stringify(S.config, null, 2); inspector(); drawMap();
  status('added a barrel where you last double-clicked: give it an item in the inspector');
};
$('btnAddEntry').onclick = () => {
  if (!ownEntries()) { status('this scene uses its room\'s arrival points (a scene made on a map has its own)', 'err'); return; }
  const [x, z] = S.lastCell || [S.base.entries[0].x + 1, S.base.entries[0].z];
  let id = 1; while (S.config.entries.some((e) => parseNum(e.id) === id)) id++;
  S.config.entries.push({ id, x: Math.round((x + 0.5) * UNIT), y: 0, z: Math.round((z + 0.5) * UNIT), angle: '0x8000' });
  S.selEntry = id; S.dirty = true; fillEntries(); inspector(); rebuildSchedule(); renderSettings();
};
$('btnAddActor').onclick = () => {
  if (S.battle) {                                     // a battle: one more monster of the bank
    if (ro()) { status('a game scene is read only'); return; }
    const bm = (S.bankMons && S.bankMons.monsters) || [];
    if (!bm.length) { status('the bank has no monsters yet (Monsters page)', 'err'); return; }
    const t = slotTables().find((x) => x.slots.some((sl) => sl.id >= 0 && sl.id !== 0x5B)) || slotTables()[0];
    const [x, z] = S.lastCell || [32, 32];
    const b = S.config.battle; b.add = b.add || [];
    b.add.push({ table: t.table, monster: bm[0].spec, x: Math.round(x), y: Math.round(z) });
    S.selSlot = { t: t.table, slot: 'add' + (b.add.length - 1), sl: { added: b.add.length - 1, slot: 'add' + (b.add.length - 1) } };
    S.dirty = true; $('cfgOut').textContent = JSON.stringify(S.config, null, 2); inspector(); drawMap();
    status('added a monster where you last double-clicked: pick it in the inspector, drag to move');
    return;
  }
  const [x, z] = S.lastCell || (S.base.entries[0] ? [S.base.entries[0].x, S.base.entries[0].z + 2] : [31, 31]);
  const npc = S.base.actors.find((a) => a.code > 59);
  let n = 1; while ((S.config.actors || []).some((a) => a.name === 'Npc' + n)) n++;
  S.config.actors = S.config.actors || [];
  S.config.actors.push({ name: 'Npc' + n, sprite: npc ? '0x' + npc.code.toString(16).toUpperCase() : '0x4E', x: cellToFixed(x), y: '0', z: cellToFixed(z), angle: '0x0', script: 'base' });
  S.sel = S.config.actors.length - 1; S.dirty = true; inspector(); scheduleParse();
};

// ------------------------------------------------------------------------------------------------
// the timeline

const tl = $('tl'); const tctx = tl.getContext('2d');
const LANE_H = 20, HEAD = 18, LEFT = 90;
const OPCOL = { say: '#3f6fb5', ask: '#7c4fc0', walk: '#c79a3a', walk_by: '#c79a3a', walk_up: '#c79a3a', turn: '#5c8a6a', face: '#5c8a6a', face_each: '#5c8a6a',
  camera_pan: '#3a8fb0', camera_follow: '#3a8fb0', camera_turn: '#3a8fb0', camera_face: '#3a8fb0', camera_tilt: '#3a8fb0',
  camera_zoom: '#3a8fb0', camera_shake: '#3a8fb0', fade_in: '#555', fade_out: '#555', wait: '#444b60', join: '#b05a8a', give: '#b05a8a' };

function lanes() {
  const ls = ['Talk', 'Camera']; const seen = new Set(ls);
  for (const it of (S.sched ? S.sched.items : [])) if (!seen.has(it.lane)) { seen.add(it.lane); ls.push(it.lane); }
  if (!seen.has('Other')) ls.push('Other');
  return ls;
}
function laneName(k) {
  if (k.startsWith('S:')) return k.slice(2);
  if (k === 'L') return 'Leader';
  if (k.startsWith('A:')) {
    const a = S.base.actors.find((x) => 'A:' + x.id === k); if (a) return a.label.slice(0, 14);
    const bu = battleUnits().find((x) => x.unit === +k.slice(2));         // a battle's unit
    return bu ? `${slotMonster(bu.t, bu.sl).name.slice(0, 10)} ${bu.unit.toString(16).toUpperCase()}` : k;
  }
  return k;
}

function tlScale() { const w = tl.clientWidth - LEFT - 10; return w / Math.max(120, (S.sched ? S.sched.total : 0) + 30); }

function drawTimeline() {
  resizeCanvas(tl);
  const c = tctx, W = tl.clientWidth, H = tl.clientHeight;
  c.fillStyle = '#10172b'; c.fillRect(0, 0, W, H);
  const ls = lanes(); const sc = tlScale();
  // seconds ruler
  c.fillStyle = '#7f8bad'; c.font = '10px sans-serif'; c.textBaseline = 'top'; c.textAlign = 'center';
  const total = S.sched ? S.sched.total : 0;
  const stepS = sc * 60 > 60 ? 1 : sc * 60 > 20 ? 5 : 10;
  for (let s = 0; s * 60 <= total + 60; s += stepS) {
    const x = LEFT + s * 60 * sc;
    c.fillRect(x, HEAD - 4, 1, 4); c.fillText(s + 's', x, 2);
  }
  ls.forEach((l, i) => {
    const y = HEAD + i * LANE_H;
    c.fillStyle = i % 2 ? '#131b31' : '#162039'; c.fillRect(0, y, W, LANE_H);
    c.fillStyle = '#9aa6c2'; c.textAlign = 'left'; c.textBaseline = 'middle'; c.font = '11px sans-serif';
    c.fillText(laneName(l), 6, y + LANE_H / 2);
  });
  if (S.sched) for (const it of S.sched.items) {
    const li = ls.indexOf(it.lane); if (li < 0) continue;
    const y = HEAD + li * LANE_H + 2, x = LEFT + it.t0 * sc;
    const w = Math.max(3, (it.t1 - it.t0) * sc);
    if (it.s.op === 'if') { c.fillStyle = '#d58cf0'; c.fillRect(x - 1, y, 2, LANE_H - 4); continue; }
    c.fillStyle = OPCOL[it.s.op] || '#5a6688';
    roundRect(c, x, y, w, LANE_H - 4, 4); c.fill();
    if (it.s.line === caretLine()) { c.strokeStyle = '#fff'; c.lineWidth = 1.5; roundRect(c, x, y, w, LANE_H - 4, 4); c.stroke(); }
    if (w > 30) {
      c.save(); c.beginPath(); c.rect(x + 2, y, w - 4, LANE_H - 4); c.clip();
      c.fillStyle = '#fff'; c.font = '10px sans-serif'; c.textAlign = 'left'; c.textBaseline = 'middle';
      c.fillText(label(it), x + 4, y + (LANE_H - 4) / 2);
      c.restore();
    }
  }
  const px = LEFT + S.t * sc;
  c.fillStyle = '#e8c46a'; c.fillRect(px - 1, 0, 2, H);
  $('tTime').textContent = `${(S.t / 60).toFixed(1)}s / ${(total / 60).toFixed(1)}s (estimated)`;
}

function label(it) {
  const s = it.s;
  if (s.op === 'say') return (s.who ? s.who.name + ': ' : '') + s.text.join(' ');
  if (s.op === 'ask') return 'Yes / No → ' + (S.answer === 'no' ? 'No' : 'Yes');
  return s.text || s.op;
}

function roundRect(c, x, y, w, h, r) {
  c.beginPath(); c.moveTo(x + r, y); c.arcTo(x + w, y, x + w, y + h, r); c.arcTo(x + w, y + h, x, y + h, r);
  c.arcTo(x, y + h, x, y, r); c.arcTo(x, y, x + w, y, r); c.closePath();
}

tl.addEventListener('mousedown', (e) => {
  const r = tl.getBoundingClientRect(); const x = e.clientX - r.left, y = e.clientY - r.top;
  const sc = tlScale(); const t = Math.max(0, (x - LEFT) / sc);
  const li = Math.floor((y - HEAD) / LANE_H); const ls = lanes();
  if (li >= 0 && li < ls.length && S.sched) {
    const hit = S.sched.items.find((it) => it.lane === ls[li] && t >= it.t0 - 2 / sc && t <= Math.max(it.t1, it.t0 + 4 / sc));
    if (hit) goLine(hit.s.line);
  }
  S.t = Math.min(S.sched ? S.sched.total : 0, t); S.playing = false; $('tPlay').innerHTML = '&#9654;';
  drawTimeline(); drawMap();
});

let lastTick = 0;
function tick(now) {
  if (S.playing) {
    const dt = lastTick ? (now - lastTick) / 1000 : 0;
    S.t += dt * 60 * +$('tSpeed').value;
    if (S.t >= S.sched.total) { S.t = S.sched.total; S.playing = false; $('tPlay').innerHTML = '&#9654;'; }
    drawTimeline(); drawMap();
  }
  lastTick = now;
  requestAnimationFrame(tick);
}
requestAnimationFrame(tick);

$('tPlay').onclick = () => {
  if (!S.sched || !S.sched.total) return;
  if (S.t >= S.sched.total) S.t = 0;
  S.playing = !S.playing; $('tPlay').innerHTML = S.playing ? '&#10074;&#10074;' : '&#9654;';
};
$('tRewind').onclick = () => { S.t = 0; S.playing = false; $('tPlay').innerHTML = '&#9654;'; drawTimeline(); drawMap(); };
$('evPick').onchange = (e) => { S.ev = e.target.value; S.t = 0; rebuildSchedule(); const ev = S.parse.events.find((x) => x.name === S.ev); if (ev) goLine(ev.line); };
$('tAnswer').onchange = (e) => { S.answer = e.target.value; rebuildSchedule(); };
$('entryPick').onchange = (e) => { S.entry = +e.target.value; rebuildSchedule(); };

// ------------------------------------------------------------------------------------------------
// save, check, new scene, run in game

async function save() {
  if (S.orig) {                                       // an original disc's battle: its edits to the disc's project
    S.config.battle = await api(`/api/orig/${S.orig.disc}/battle/${S.orig.key}`,
      Object.assign({ battle: S.config.battle, map: S.config.map || {} }, S.origEvents ? { script: $('code').value } : {}));
    S.dirty = false; status(`saved ${S.orig.nb ? 'battle ' + S.orig.key : 'row ' + S.orig.row} to the ${S.orig.disc} project`, 'ok');
    const o = [...$('scenePick').options].find((q) => q.value === 'orig:' + S.orig.key);
    if (o && !S.orig.nb) o.textContent = o.textContent.replace(/\s+\[edited\]$/, '') + (Object.keys(S.config.battle).length || S.config.map ? '  [edited]' : '');
    origFitSoon(0);
    return;
  }
  if (!S.name) return;
  await api('/api/scene/' + S.name, { config: S.config, script: $('code').value });
  S.dirty = false; status('saved ' + S.name, 'ok');
}

function modal(html, onOk, okText = 'OK') {
  $('modalBody').innerHTML = html; $('modal').classList.remove('hidden');
  $('modalOk').textContent = okText;
  $('modalCancel').classList.toggle('hidden', !onOk);
  $('modalOk').onclick = async () => { if (onOk && (await onOk()) === false) return; $('modal').classList.add('hidden'); };
  $('modalCancel').onclick = () => $('modal').classList.add('hidden');
}

$('btnSave').onclick = () => save().catch((e) => status(e.message, 'err'));
$('btnCheck').onclick = async () => {
  try {
    await save(); status('compiling ...');
    const r = S.orig ? await api(`/api/orig/${S.orig.disc}/build`, {}) : await api('/api/check/' + S.name, {});
    status(r.ok ? 'build check passed' : 'build check failed', r.ok ? 'ok' : 'err');
    modal(`<h3>${r.ok ? 'Compiled' : 'Build failed'}</h3><pre>${esc(r.output)}</pre>`);
  } catch (e) { status(e.message, 'err'); }
};
// the rooms (or battles) of a bank for a <select> (scenes' X1 files)
async function roomOptions(bank, selected, battles) {
  const rows = await api('/api/rows?bank=' + bank);
  return rows.filter((r) => r.x1 && /^X1/.test(r.x1) && /BTL/.test(r.x1) === !!battles).map((r) =>
    `<option value="${r.row}" ${r.row === selected ? 'selected' : ''}>${r.row} · ${esc(r.x1)}${r.mpd ? ' · ' + esc(r.mpd) : ''}</option>`).join('');
}
$('btnNew').onclick = async () => {
  const banks = await api('/api/banks');
  modal(`<h3>New scene</h3>
    <div class="row"><label>folder name</label><input id="nName" placeholder="e.g. gaiden_spiriel_01"></div>
    <div class="row"><label>bank</label><select id="nBank">${banks.map((b) => `<option value="${b.bank}">${esc(b.mixed ? 'Bank ' + b.bank + ': ' + b.name + ' (mixed monsters)' : b.name)}</option>`).join('')}</select></div>
    <div class="row hidden" id="nFromRow"><label>from</label><select id="nFrom">${SCEN_ORDER.map((i) => `<option value="${i}">${BANKS[i]}</option>`).join('')}</select>
      <label style="width:auto;margin-left:10px"><input type="checkbox" id="nBattle"> a battle</label></div>
    <div class="row"><label id="nBaseLab">room</label><select id="nBase">${await roomOptions(0)}</select></div>
    <p class="dim">The scene starts from the room's map, people and scripts; you add actors and events. A Scenario 1 / 2 /
    Premium Disc room makes a new scene in that scenario's bank (its doors, text and portraits are that scenario's).
    A mixed monster bank (Gaiden chapters, scenes/banks) takes rooms and battles of any scenario; a battle there gets
    the bank's monsters in its slots (click a slot on the map).</p>`,
  async () => {
    const name = $('nName').value.trim().toLowerCase(), bank = +$('nBank').value, room = +$('nFrom').value;
    try {
      if (bank >= 4 && $('nBattle').checked) await api('/api/newbattle', { name, base: +$('nBase').value, bank, room });
      else await api('/api/new', { name, base: +$('nBase').value, bank, room: bank >= 4 ? room : null });
    } catch (e) { alert(e.message); return false; }
    S.dirty = false; await loadScenes(name);
  }, 'Create');
  const refresh = async () => {
    const bank = +$('nBank').value, mixed = bank >= 4;
    $('nFromRow').classList.toggle('hidden', !mixed);
    const battles = mixed && $('nBattle').checked;
    $('nBaseLab').textContent = battles ? 'battle' : 'room';
    $('nBase').innerHTML = await roomOptions(mixed ? +$('nFrom').value : bank, undefined, battles);
  };
  $('nBank').onchange = refresh; $('nFrom').onchange = refresh; $('nBattle').onchange = refresh;
};
$('scenePick').onchange = (e) => {
  const v = e.target.value;
  if (v === '__game') {                               // the game's own scenes: the Game scenes dialog
    e.target.value = S.template ? '' : S.name; $('btnGame').click(); return;
  }
  if (v && v.startsWith('orig:')) { openOrig(v.slice(5)).catch((x) => status(x.message, 'err')); return; }
  if (v) openScene(v);
};

// tabs
for (const b of document.querySelectorAll('[data-tab]')) b.onclick = () => {
  for (const x of document.querySelectorAll('[data-tab]')) x.classList.toggle('on', x === b);
  for (const t of ['map', 'game']) $('tab-' + t).classList.toggle('on', t === b.dataset.tab);
  if (b.dataset.tab === 'map') drawMap();
};
for (const b of document.querySelectorAll('[data-rtab]')) b.onclick = () => {
  for (const x of document.querySelectorAll('[data-rtab]')) x.classList.toggle('on', x === b);
  for (const t of ['script', 'read', 'town', 'battle', 'c', 'msgs', 'cfg', 'help']) $('rtab-' + t).classList.toggle('on', t === b.dataset.rtab);
  if (b.dataset.rtab === 'read') renderRead();
  if (b.dataset.rtab === 'town') renderTown();
  if (b.dataset.rtab === 'battle') renderBattle();
};
for (const k of ['stage', 'cam', 'story', 'code', 'town']) {         // the Read tab's filters, kept per browser
  const box = $('read_' + k); const v = localGet('read_' + k);
  if (v !== null) box.checked = v === '1';
  box.onchange = () => { localSet('read_' + k, box.checked ? '1' : '0'); renderRead(); };
}
for (const id of ['layBase', 'layEntries', 'layEvents', 'layGrid', 'layModels', 'layChests', 'layMini']) $(id).onchange = drawMap;
$('paintTool').onchange = () => { PAINT.tool = $('paintTool').value; if (PAINT.tool === 'copy') COPY.open = true; renderPaintBar(); drawMap(); };
$('btnFit').onclick = fitMap;

// game preview
function showGameTab() { document.querySelector('[data-tab="game"]').click(); }
$('btnRun').onclick = async () => {
  try {
    await save(); showGameTab();
    $('gameMsg').textContent = $('gRebuild').checked ? 'Compiling (seconds; the first time, or after a new scene or room, the whole test image: about 2.5 minutes) ...' : 'Starting ...';
    const setup = $('gAssume').checked ? runSetup() : {};
    const party = $('gParty').value.split(',').map((x) => x.trim()).filter(Boolean);
    if (party.length) {                  // names (the cast) or character ids
      const byName = {};
      for (const [id, c] of Object.entries(S.castById || {})) if (c && c.name) byName[c.name.toLowerCase()] = +id;
      setup.party = party.map((x) => (/^(0x[0-9a-f]+|\d+)$/i.test(x) ? parseNum(x) : byName[x.toLowerCase()]));
      const bad = party.filter((x, i) => !(setup.party[i] >= 0 && setup.party[i] < 60));
      if (bad.length) { status(`not a character: ${bad.join(', ')}`, 'err'); return; }
    }
    S.game.watch = runWatch();
    if (S.orig) {                                     // the disc's patched copy, from a town state of that disc
      const r = await api(`/api/orig/${S.orig.disc}/run/${S.orig.key}`, { entry: 0, setup,
        watch: { flags: Object.keys(S.game.watch.flags).map(Number), counters: Object.keys(S.game.watch.counters).map(Number) } });
      if (!r.ok) { modal(`<h3>Build failed</h3><pre>${esc(r.output)}</pre>`); return; }
      S.game.seq = -1; pollGame(); return;
    }
    await api('/api/run/' + S.name, { entry: +S.entry || 1, rebuild: $('gRebuild').checked, setup,
      watch: { flags: Object.keys(S.game.watch.flags).map(Number), counters: Object.keys(S.game.watch.counters).map(Number) } });
    S.game.seq = -1; pollGame();
  } catch (e) { status(e.message, 'err'); }
};
async function pollGame() {
  clearTimeout(S.game.timer);
  let st;
  try { st = await api('/api/run/state'); } catch (e) { return; }
  $('gameLog').textContent = st.log.join('\n'); $('gameLog').scrollTop = 1e9;
  if (st.status !== 'running') $('gameMsg').textContent = st.status + (st.status === 'building' ? ' the test image ...' : '');
  else $('gameMsg').textContent = '';
  if (st.seq !== S.game.seq && st.seq > 0) { S.game.seq = st.seq; $('gameImg').src = '/api/run/frame?s=' + st.seq; }
  const w = S.game.watch, live = st.watched || {};
  $('gameWatch').innerHTML = w && Object.keys(live).length ? 'live: ' + [
    ...Object.entries(w.flags).map(([f, n]) => `<span class="${live['flag:' + f] ? 'on' : 'off'}" title="flag 0x${(+f).toString(16).toUpperCase()}">${esc(n)} ${live['flag:' + f] ? 'set' : 'clear'}</span>`),
    ...Object.entries(w.counters).map(([f, n]) => `<span title="counter at flags 0x${(+f).toString(16).toUpperCase()}">${esc(n)} = ${live['counter:' + f]}</span>`)].join(' ') : '';
  if (['starting', 'building', 'booting', 'running'].includes(st.status)) S.game.timer = setTimeout(pollGame, st.status === 'running' ? 60 : 700);
}
$('gStop').onclick = () => api('/api/run/stop', {});
$('gParty').onchange = () => localSet('party.' + S.name, $('gParty').value.trim());
$('gAuto').onchange = (e) => api('/api/run/control', { auto: e.target.checked });
$('gSpeed').onchange = (e) => api('/api/run/control', { speed: +e.target.value });
for (const b of document.querySelectorAll('[data-btn]')) b.onclick = () => api('/api/run/control', { button: b.dataset.btn });

// editor keys
const code = $('code');
code.addEventListener('input', edited);
code.addEventListener('scroll', syncScroll);
code.addEventListener('click', onCaret);
code.addEventListener('keyup', (e) => { if (e.key.startsWith('Arrow') || e.key === 'Home' || e.key === 'End' || e.key.startsWith('Page')) onCaret(); });
code.addEventListener('keydown', (e) => {
  if (e.key === 'Tab') { e.preventDefault(); insertAtCaret('  '); }
  else if (e.key === 'Enter') {
    e.preventDefault();
    const c = code; const before = c.value.slice(0, c.selectionStart); const line = before.split('\n').pop();
    let ind = line.match(/^\s*/)[0]; if (/:\s*$/.test(line) && !/^\s*[A-Za-z#][\w' #.-]*?(\s*\([^)]*\))?\s*:\s*\S/.test(line)) ind += '  ';
    insertAtCaret('\n' + ind);
  }
});
// ---- undo / redo (build 79): every change to the scene's settings (scene.json: actors, arrival points, chests,
// battle slots, map paint, settings) is a step; a drag or a paint stroke is one. The script has the text box's own.
const HIST = { undo: [], redo: [], last: null, timer: null };
function histButtons() { $('btnUndo').disabled = !HIST.undo.length; $('btnRedo').disabled = !HIST.redo.length; }
function histReset() { HIST.undo = []; HIST.redo = []; HIST.last = S.config ? JSON.stringify(S.config) : null; histButtons(); }
function histCheck(e) {                            // after a user action: a step if the settings changed
  if (e && e.target === code) return;
  clearTimeout(HIST.timer);
  HIST.timer = setTimeout(() => {
    if (!S.config || ro()) return;
    const now = JSON.stringify(S.config);
    if (HIST.last !== null && now !== HIST.last) { HIST.undo.push(HIST.last); if (HIST.undo.length > 300) HIST.undo.shift(); HIST.redo = []; }
    HIST.last = now; histButtons();
  }, 0);
}
async function histApply(json) {
  const old = S.config, where = (c) => JSON.stringify([c && c.base, c && c.row && c.row.mpd]);
  S.config = JSON.parse(json); HIST.last = json; S.dirty = true;
  S.selSlot = null; S.selChest = null; S.selEntry = null; S.sel = -1;
  $('cfgOut').textContent = JSON.stringify(S.config, null, 2);
  if (where(old) !== where(S.config)) {               // another room or map: its people, slots and pictures
    S.base = await api(`/api/base/${S.roomBank}/${S.config.base}`);
    if (S.battle) S.battle = await api(`/api/battle/${S.roomBank}/${S.config.base}`);
    S.map = await loadSceneMap(); await loadMapImages(); fitMap();
  }
  fillEntries(); renderPaintBar(); inspector(); scheduleParse(); renderSettings(); drawMap(); histButtons();
}
function undo() { if (!HIST.undo.length) return; HIST.redo.push(HIST.last); histApply(HIST.undo.pop()).catch((e) => status(e.message, 'err')); status(`undone (${HIST.undo.length} more)`); }
function redo() { if (!HIST.redo.length) return; HIST.undo.push(HIST.last); histApply(HIST.redo.pop()).catch((e) => status(e.message, 'err')); status('redone'); }
for (const ev of ['mouseup', 'change', 'click', 'drop']) window.addEventListener(ev, histCheck, true);
$('btnUndo').onclick = undo; $('btnRedo').onclick = redo;

window.addEventListener('keydown', (e) => {
  const typing = document.activeElement && /^(TEXTAREA|INPUT|SELECT)$/.test(document.activeElement.tagName);
  if ((e.ctrlKey || e.metaKey) && (e.key === 'z' || e.key === 'Z' || e.key === 'y' || e.key === 'Y') && popupOpen()) return;
  if ((e.ctrlKey || e.metaKey) && !typing && (e.key === 'z' || e.key === 'Z')) { e.preventDefault(); if (e.shiftKey) redo(); else undo(); return; }
  if ((e.ctrlKey || e.metaKey) && !typing && (e.key === 'y' || e.key === 'Y')) { e.preventDefault(); redo(); return; }
  if ((e.ctrlKey || e.metaKey) && e.key === 's') { e.preventDefault(); save().catch((x) => status(x.message, 'err')); }
});
window.addEventListener('beforeunload', (e) => { if (S.dirty) { e.preventDefault(); e.returnValue = ''; } });
window.addEventListener('resize', () => { drawMap(); drawTimeline(); });

function localGet(k) { try { return localStorage.getItem('sf3ed.' + k); } catch (e) { return null; } }
function localSet(k, v) { try { localStorage.setItem('sf3ed.' + k, v); } catch (e) { /* private mode */ } }

$('helpOut').innerHTML = `
<details open class="newin"><summary><b>New in build 80</b> (docs/SCENE_EDITOR.md has each in full)</summary>
<ul>
<li><b>Conditions from lists:</b> the <b>If...</b> button above the script (flags with notes, people, items, counters, rounds, places); the timeline bar's <b>assume</b> box chooses what the preview takes as true.</li>
<li><b>Screen and sprite colour:</b> <code>[screen tint dusk]</code>, <code>[Kate tints dark]</code>. <b>Story state:</b> counters, <code>if Kate is in the force:</code>, <code>[give Medical Herb to Kate]</code>, gold, healing, room music.</li>
<li><b>Movement:</b> <code>[A walks along 10,4 12,4]</code> (double-click the map for points), <code>[A leaps to 12,8]</code>, looks around, spins, shrinks, grows, rises, sinks, drops in; <code>[A stands at 10,4 facing north]</code>. Room people can <b>wander, pace, look around</b> (the actor's "idle").</li>
<li><b>Camera:</b> the rig (<code>[camera flies to 13,48 height 3 over 90]</code>, <code>[camera looks at Kate]</code>), camera speed; timed moves now take the frames they're given.</li>
<li><b>Captions</b> anywhere (<code>Caption (at 90,40, stay):</code>), values in lines (<code>{item X}</code>, <code>{Kate}</code>), portraits without a message.</li>
<li><b>Shops:</b> <code>[Merchant opens the weapon shop 6]</code>, or a list of your own: <code>[Merchant opens an item shop: Medical Herb, Antidote Herb]</code> (the cart button in the people strip).</li>
<li><b>The room's own events:</b> <code>[room event examine 1]</code> runs the base room's church counter, HQ menu or a person's line (the <b>Room...</b> button lists them); a scene on a church room keeps its church.</li>
<li><b>Running:</b> Run in game sets what the <b>assume</b> box says (flags, counters, the force, items) and can take a <b>force</b> of your choosing (a battle deploys it); the flags and counters show <b>live</b> under the picture. <b>Ctrl+K</b> finds any direction. The campaign map lists a scene's story flags.</li>
<li><b>Battles:</b> click a monster for its <b>AI</b> (in words, and presets: hold, guard, wait, guard a monster, go, patrol; <b>never moves</b>, <b>doesn't move until a flag</b>), <b>reinforcements</b> (<code>[Spare arrives]</code>), <b>allies</b>; events <code>if round is at least 3:</code>, <code>if Boss's HP is below half:</code>, <code>if Kate is within 2 of 30,10:</code>, <code>[Boss heals]</code>, <code>[Boss gains 10 attack]</code>, <code>[Boss falls asleep]</code>, <code>[Boss attacks]</code>, <code>[the battle is won]</code>.</li>
</ul></details>
<h3>Events</h3>
<table>
<tr><td><code>on enter:</code></td><td>when the scene starts (the cutscene and fade-in start at the first thing shown)</td></tr>
<tr><td><code>talk to Veteran:</code></td><td>when the player talks to an actor of the scene</td></tr>
<tr><td><code>on step 12,8:</code> <code>on step 12,8 13,8 if not flag F_SEEN:</code></td><td>when the player steps on a cell (every time, unless the head's flag stops it; right-click the map: "on step")</td></tr>
<tr><td><code>examine 14,9:</code></td><td>when the player examines a cell (the field menu's INSPECT facing it; right-click the map: "examine")</td></tr>
<tr><td><code>on battle start:</code></td><td>battles: before the first turn, once</td></tr>
<tr><td><code>after each action:</code></td><td>battles: after every action (a cutscene opens only when it shows something)</td></tr>
<tr><td><code>when Boss falls:</code></td><td>battles: after the action that brings the unit to 0 HP, once. <code>cast Boss = unit 0x8A</code> names a unit (click a monster slot: "Name it in the script")</td></tr>
<tr><td><code>on victory:</code> <code>on defeat:</code></td><td>battles: when it is won or lost, before the game moves on</td></tr>
<tr><td><code>if Boss is dead:</code> <code>if Boss is alive:</code> <code>[the battle is won]</code> <code>[the battle is lost]</code></td><td>battles: a unit's state; ending the battle from an event</td></tr>
<tr><td><code>if round is at least 3:</code> <code>if Boss's HP is below half:</code> <code>if Boss's HP is below 20:</code></td><td>battles: the round (1 the first); a unit's HP (half of its max, or a number)</td></tr>
<tr><td><code>if Kate is at 30,10:</code> <code>if Kate is within 2 of 30,10:</code></td><td>where someone stands (battles: the unit's cell; steps as the game counts them): reaching a spot, an escort's goal, e.g. with <code>[the battle is won]</code></td></tr>
<tr><td><code>[Boss heals]</code> <code>[set Boss's HP to 10]</code> <code>[Boss loses 20 HP]</code> <code>[Boss gains 20 HP]</code></td><td>a unit's HP (heals: HP and MP full); kept between 1 and its max, so a script doesn't bring a unit down</td></tr>
<tr><td><code>[Boss falls asleep]</code> <code>[Boss is poisoned]</code> <code>[Boss is confused]</code> <code>[Boss is silenced]</code> <code>[Boss is paralysed]</code> <code>[Boss is cured]</code></td><td>statuses as the game's spells set them (sleep, confusion, silence: 3 turns; poison and paralysis until cured); cured clears them all</td></tr>
<tr><td><code>[Boss gains 10 attack]</code> <code>[Boss loses 5 defence]</code> <code>[set Boss's agility to 40]</code> <code>[Boss loses 2 move]</code></td><td>a unit's attack, defence, agility, move or luck (base and current together, 0-250; move 0-15): a boss that grows stronger, a curse</td></tr>
<tr><td><code>[Spare arrives]</code></td><td>battles: a reinforcement (a monster ticked "a reinforcement" in its slot) comes onto the field on its cell; until then it waits off the field and doesn't count for victory</td></tr>
<tr><td><code>[Boss attacks]</code> <code>[Boss takes orders 1]</code></td><td>battles: switch a monster's AI: attack freely from now on, or follow its slot's orders 0-3 (click the monster on the map: the AI choice in the inspector)</td></tr>
<tr><td><code>event warn_guards:</code></td><td>a named event; other events <code>call warn_guards</code></td></tr>
<tr><td><code>define F_MET = 0xFB1</code></td><td>a name for a number (SF3Sync's flags start at 0xF80)</td></tr>
<tr><td><code>cast Piper = 77</code></td><td>a name for a character id (or <code>actor 63</code> for one of the room's people)</td></tr>
</table>
<h3>Messages</h3>
<p><code>Veteran: First line.</code> &mdash; indented lines below continue the window; a blank line before an indented line starts a new page; <code>{pause}</code> pauses. Messages in a row by one speaker keep the portrait up. A character who isn't on the map talks from the centre with their portrait. Options: <code>Piper (offstage):</code>, <code>(face 221)</code>, <code>(left)</code> / <code>(right)</code>. <code>Narrator:</code> has no portrait. The window shows 3 lines a page.</p>
<h3>Directions</h3>
<table>
<tr><td><code>[A walks to 12,8]</code> <code>[A runs to 12,8]</code></td><td>walk to a cell (double-click the map to insert X,Z)</td></tr>
<tr><td><code>[A walks by 0,-3]</code> <code>[A walks up to B]</code></td><td>a relative walk; stop one cell short of B</td></tr>
<tr><td><code>[A turns to B]</code> <code>[A and B face each other]</code> <code>[A faces north]</code></td><td>turning</td></tr>
<tr><td><code>Caption (top): text</code> <code>Caption (bottom, 180): ...</code> <code>Caption (centre, stay): ...</code> <code>Caption (at 90,40, stay): ...</code> <code>[close captions]</code></td><td>a caption: a window of its own, no portrait, at the top, bottom, centre or a point of the screen (320 x 224, its centre), for 120 frames (or N, or until [close captions]; it stays under people's lines)</td></tr>
<tr><td><code>{leader}</code> <code>{Kate}</code> <code>{item Medical Herb}</code> <code>{number 50}</code> <code>{number gold}</code> <code>{class 0x12}</code> <code>{spell 3}</code> <code>{place 4}</code></td><td>in a line: the leader's or a character's name, an item, a number (the force's gold), a class, spell or place by number; one of each kind a message</td></tr>
<tr><td><code>[show portrait Kate]</code> <code>[show portrait Kate right]</code> <code>[hide portrait Kate]</code> <code>[hide portraits]</code></td><td>a portrait without a message (left, right or centre)</td></tr>
<tr><td><code>[A nods]</code> <code>[A shakes head]</code> <code>[A hops]</code> <code>[A jumps]</code> <code>[A jolts]</code> <code>[A emotes heart]</code></td><td>gestures; emotes by name or number: surprise (!) 0, sword 1, shield 2, flag 3, heart 4, silence (...) 5, idea 6, question (?) 7, sweat 8, anger 9, angry 10, blush 11 (the icons above the script show them)</td></tr>
<tr><td><code>[A appears at 3,4]</code> <code>[A disappears]</code> <code>[A vanishes]</code></td><td>teleport / off the map / with a poof</td></tr>
<tr><td><code>[A walks along 10,4 12,4 12,8]</code> <code>[A runs along ...]</code></td><td>a path of several legs in one move (it can run with others in <code>together:</code>); with the cursor in the list, double-click the map to add points</td></tr>
<tr><td><code>[A stands at 10,4 facing north]</code></td><td>placed and turned at once (no turning on screen): several in a row set up a new shot</td></tr>
<tr><td><code>[A looks around]</code> <code>[A spins]</code> <code>[A shrinks away]</code> <code>[A grows]</code></td><td>S3's own little scripts: a look left and right, two turns, shrinking out of sight (then off the map), growing from nothing</td></tr>
<tr><td><code>[A leaps to 12,8]</code> <code>[A is thrown to 12,8]</code></td><td>a jump in an arc to the cell (over a gap, onto a crate, in a fight scene); thrown: the same arc, spinning</td></tr>
<tr><td><code>[A rises 2]</code> <code>[A sinks 1]</code> <code>[A drops in]</code> <code>[A drops in at 12,8]</code></td><td>up or down N cells (flying, floating, sinking); falling from above onto its spot (or a cell)</td></tr>
<tr><td><code>[camera follows A]</code> <code>[camera snaps to A]</code> <code>[camera pans to 12,8]</code> <code>[camera pans to 12,8 over 60]</code></td><td>camera: follow, cut, glide, a timed pan</td></tr>
<tr><td><code>[camera turns 90]</code> <code>[camera faces north]</code> <code>[camera faces 135 over 60]</code></td><td>turn the view (relative, or to a direction: 0 looks north, up the map; 90 east)</td></tr>
<tr><td><code>[camera is at 25,48 height 6]</code> <code>[camera flies to 13,48 height 3 over 90]</code> <code>[camera looks at Veteran]</code> <code>[camera looks at 19,38 over 60]</code> <code>[camera rig off]</code></td><td>the camera rig (S3's sweeping shots): the eye (a cell and its height in cells) and the look-at point (a person it follows, or a cell) move separately, also together in <code>together:</code>; rig off (or the event's end) gives back the normal camera and view</td></tr>
<tr><td><code>[camera tilts down 10]</code> <code>[camera zooms to 10 over 40]</code> <code>[camera shakes]</code> <code>[camera stops shaking]</code></td><td>steeper or flatter; nearer or farther (cells; 16 is normal); shake. The <b>Camera</b> button (map bar) writes these from the map; the "camera" layer shows the view</td></tr>
<tr><td><code>[wait 30]</code> <code>[fade in]</code> <code>[fade out]</code> <code>[flash]</code> <code>[music 12]</code> <code>[sound 0x20C]</code></td><td>frames at 60 a second</td></tr>
<tr><td><code>[screen tint dusk]</code> <code>[screen tint red over 20]</code> <code>[screen tint -64,-64,32]</code> <code>[screen tint normal]</code></td><td>the screen's colour: red, white, black, dark, dim, night, dusk, fire, blue, normal or R,G,B (-255..255 each). It stays, through fades, until changed or a new scene; first in a start event, the room fades in to it</td></tr>
<tr><td><code>[A tints dark]</code> <code>[A tints red]</code> <code>[A tints 8,8,31]</code> <code>[A tints normal]</code></td><td>a sprite's colour: dark, black, red, blue, green, purple, bright, white, normal or R,G,B (0-31 each, 16 = as it is), until the event ends</td></tr>
<tr><td><code>[camera speed slow]</code> <code>[camera speed fast]</code> <code>[camera speed 8]</code> <code>[camera speed normal]</code></td><td>how fast the camera follows and glides (the game's value, 2-32: slow 2 is about a cell in 32 frames, fast 16 a cell in 4 or 5)</td></tr>
<tr><td><code>[Leon joins]</code> <code>[Piper joins at level 5]</code> <code>[Kate leaves the force]</code></td><td>join message and jingle; leaving (no message)</td></tr>
<tr><td><code>[give Medical Herb]</code> <code>[give Medical Herb to Kate]</code> <code>[take Medical Herb from Kate]</code> <code>[send Medical Herb to storage]</code></td><td>an item (a name or a number): to the force, to one person ("Kate receives the ...", to storage if the bag is full), taken from the bag, into storage</td></tr>
<tr><td><code>[give 100 gold]</code> <code>[take 50 gold]</code> <code>[heal the force]</code> <code>[room music]</code></td><td>gold; HP and MP back to full (the fallen stay down); the room's own music again</td></tr>
<tr><td><code>[room event examine 1]</code> <code>[room event talk 0x3D]</code> <code>[room event step 2]</code></td><td>runs one of the base room's own events from here, as if the player had examined that spot, talked to that person or stepped there: on a church room its church (raise, cure, promote, save), on an HQ its menus, a person's own line. The <b>Room...</b> button lists the room's. Field scenes only</td></tr>
<tr><td><code>[Smith opens the forge]</code> <code>[Smith opens the forge, face 0x118]</code></td><td>the game's blacksmith (rare materials such as mithril made into equipment, tempering), with the smith's portrait if a face is given; its lines are the game's (Beerin's), 48 messages. Field scenes only</td></tr>
<tr><td><code>[Merchant opens the weapon shop 6]</code> <code>[Merchant opens the item shop 106]</code> <code>[Merchant opens an item shop: Medical Herb, Antidote Herb, greeting "Fresh today!"]</code></td><td>the game's shop (buy, sell, repair, deals) kept by a person of the scene: one of S3's lists (weapons 4-13, items 101-113) or your own list (up to 30 items); the shop's lines are the game's (Beerin's), the greeting yours if given. Field scenes only; each kind of shop adds 54 messages</td></tr>
<tr><td><code>counter Visits = 0xF98</code> <code>[add 1 to Visits]</code> <code>[subtract 1 from Visits]</code> <code>[set Visits to 0]</code></td><td>a counter 0-255 (saved with the game): the 8 flags from a flag id that is a multiple of 8. <code>{number $flagbyte_get(Visits)}</code> shows it in a line</td></tr>
<tr><td><code>[set flag F]</code> <code>[clear flag F]</code> <code>[go to scene 49 entry 5]</code></td><td>flags; leave for another scene</td></tr>
</table>
<h3>Blocks</h3>
<p><code>together:</code> runs the directions under it at once. <code>if flag F:</code>, <code>if not flag F:</code>, <code>if Visits is 3:</code> (<code>is not</code>, <code>is at least</code>, <code>is less than</code>, <code>&gt;=</code> ...), <code>if Kate is in the force:</code> (<code>is not in the force</code>, <code>is in the reserve</code>), <code>if Kate has Medical Herb:</code> (<code>does not have</code>: the bag or equipped), <code>if $ expression:</code> then <code>else:</code>. The <b>If...</b> button above the script writes these from lists (flags with their notes, people, items, counters); the timeline bar's <b>assume</b> box sets what the preview takes as true (the event's own [set flag], [add 1 to C], joins, gifts change it as it plays). <code>ask:</code> / <code>ask Veteran:</code> with <code>yes:</code> and <code>no:</code>. <code>stop</code> ends the event; <code>$ code</code> is a line of C (scenes/sdk/sf3.h).</p>
<h3>Preview</h3>
<p>The timeline and map playback are estimates (walking 16 frames a cell, messages by length); <b>Run in game</b> plays the real thing in the emulator. North is up the map (+z). The camera's view box and the emote icons are still to be checked against the game.</p>`;

// ------------------------------------------------------------------------------------------------
// the cast palette: portraits to drag into the script (a line for that character) or onto the map

// a portrait as an Image (cached; redraws the map when it arrives)
function faceImage(c, tier) {
  if (c === undefined || c === null) return null;
  const e = S.castById[c]; if (!e) return null;
  const t = Math.min(tier !== undefined ? tier : (S.tierSel[c] || 0), e.img.length - 1);
  const key = c + '_' + t;
  if (!(key in S.faces)) {
    const im = new Image(); S.faces[key] = null;
    im.onload = () => { S.faces[key] = im; drawMap(); }; im.src = e.img[t];
  }
  return S.faces[key];
}

// a room person's dialogue face as an Image (cached; redraws the map when it arrives)
function npcImage(f) {
  const key = 'f' + faceBank() + ':' + f;
  if (!(key in S.faces)) {
    const im = new Image(); S.faces[key] = null;
    im.onload = () => { S.faces[key] = im; drawMap(); }; im.onerror = () => {}; im.src = faceUrl(f);
  }
  return S.faces[key];
}

// the portrait the message window shows for a say step: the game's dialogue face (KAO) as X002 slot 67
// picks it (a character at the tier chosen in the palette, a room person by sprite)
function speakerFace(s) {
  if (s.face != null) {
    const f = s.face;
    if (f >= 300) { const t = Math.floor((f - 300) / 66), c = (f - 300) % 66 + 61; const e = S.castById[c]; return e && e.talkimg[t] || null; }
    return faceUrl(f);
  }
  let c;
  if (s.who.kind === 'char') c = s.who.value;
  else if (s.who.kind === 'leader') c = S.leader;
  else if (s.who.kind === 'scene') {
    if (s.who.sprite != null && s.who.sprite <= 59) c = s.who.sprite;
    else { const f = S.npcFaces && S.npcFaces[s.who.sprite]; return f != null ? faceUrl(f) : null; }
  } else if (s.who.kind === 'actor') {
    const b = S.base.actors.find((x) => x.id === s.who.value);
    return b && b.face != null ? faceUrl(b.face) : null;
  }
  const e = c !== undefined && S.castById[c];
  if (!e || !e.talk) return null;                      // no dialogue face: none in the game either
  const t = Math.min(S.tierSel[c] || 0, e.talkimg.length - 1);
  return e.talkimg[t] || null;
}

async function loadCast() {
  S.cast = await api('/api/cast');
  S.castById = {}; for (const e of S.cast) S.castById[e.id] = e;
  const lp = $('leaderPick'); lp.innerHTML = '';
  for (const e of S.cast.filter((x) => x.id <= 59)) {
    const o = document.createElement('option'); o.value = e.id; o.textContent = e.name; lp.appendChild(o);
  }
  lp.value = S.leader;
  S.picks = S.picks.filter((p) => S.castById[p]);
  renderCast(); renderPicks(); drawMap();
}

// characters the scene uses: speakers, joins, scene actors showing a character
function inScene() {
  const ids = new Set();
  for (const a of (S.config && S.config.actors) || []) { const v = parseNum(a.sprite); if (v <= 59) ids.add(v); }
  const walk = (steps) => { for (const s of steps) {
    for (const r of [s.who, s.a, s.b]) {
      if (r && r.kind === 'char') ids.add(r.value);
      if (r && r.kind === 'scene' && r.sprite != null && r.sprite <= 59) ids.add(r.sprite);
    }
    for (const k of ['then', 'else', 'yes', 'no', 'steps']) if (s[k]) walk(s[k]);
  } };
  if (S.parse) for (const e of S.parse.events) walk(e.body);
  return [...ids].filter((c) => S.castById[c]);
}

// the cast's filters (build 80): S1 / S2 / S3 / Mon in one row, Rep / Imp / Blz / Ind in the other
// (scenes/cast_groups.json); in a row any chosen group passes, with both rows a character must pass both
const CAST_ROWS = [['S1', 'S2', 'S3', 'Mon'], ['Rep', 'Imp', 'Blz', 'Ind']];
const castOn = new Set((localGet('castGroups') || '').split(',').filter(Boolean));
function castPasses(e) {
  return CAST_ROWS.every((row) => { const on = row.filter((g) => castOn.has(g)); return !on.length || on.some((g) => (e.groups || []).includes(g)); });
}
// ---- in a battle the left panel is the unit palette: the monsters the battle may use (the bank's, an original
// disc's own) as a table, sprite first, no names (the sprite's tooltip has them), their level, HP, MP, attack,
// defence and agility, or their resistances (Earth .. Dark); a row dragged onto the map adds that monster there.
// The force's members aren't needed here: a battle knows only the places they fill ("cast" shows them again)
const MON_DRAG = 'application/x-sf3-mon';
const RES_NAMES = ['Earth', 'Fire', 'Ice', 'Spark', 'Wind', 'Light', 'Dark'];
S.palRes = localGet('palRes') === '1';
S.palCast = false;
S.palSort = localGet('palSort') || 'level';
const unitPalette = () => !!S.battle && !S.palCast;
function syncPalette(force) {
  const on = unitPalette(), key = on ? `${S.name}|${((S.bankMons || {}).monsters || []).length}|${S.palRes}|${S.palSort}|${S.fit ? S.fit.key : ''}` : '';
  document.body.classList.toggle('unitpal', on);
  if (key !== S.palKey || (force && on)) { S.palKey = key; renderCast(); }
  if (S.orig && S.fit !== null) {                      // an edit since the last check: what fits, again (shortly)
    const sig = S.orig.key + JSON.stringify(S.config.battle || {});
    if (sig !== S.fitSig) { S.fitSig = sig; origFitSoon(); }
  }
}
function paletteMonsters() {
  let ms = (S.bankMons && S.bankMons.monsters) || [];
  if (!ms.length && S.battle && S.battle.tag) {     // a game battle (read only): its scenario's monsters
    const tag = S.battle.tag;
    ms = Object.values((S.monNames || {})[tag] || {}).filter((m) => m.name && m.name !== '???' && (m.level || m.hp))
      .map((m) => ({ spec: `${tag}:0x${m.id.toString(16).toUpperCase()}`, id: m.id, tag, src: m.id, name: m.name }));
  }
  return ms.map((m) => ({ m, st: monStats(m) || {} }));
}
function renderUnitPalette() {
  const box = $('castList'), q = $('castFind').value.trim().toLowerCase(), keep = box.scrollTop;
  const cols = S.palRes ? RES_NAMES.map((r, k) => [r.slice(0, 2), r + ' resistance (percent: above 0 it takes less, below 0 more)', (st) => (st.res || [])[k]])
    : [['Lv', 'level', (st) => st.level], ['HP', 'HP', (st) => st.hp], ['MP', 'MP', (st) => st.mp], ['Atk', 'attack', (st) => st.attack],
      ['Def', 'defence', (st) => st.defense], ['Agi', 'agility', (st) => st.agility]];
  let rows = paletteMonsters().filter(({ m, st }) => !q || (st.name || m.name || '').toLowerCase().includes(q) || m.id.toString(16) === q.replace(/^0x/, ''));
  const sk = cols.find((c) => c[0] === S.palSort);
  // an original disc's battle: the monsters it can't field (not on its sprite sheet, and none can be loaded) last, greyed
  const fits = (m) => (S.orig ? monFit(m.id) : 0), nofit = (m) => fits(m) === -1;
  rows.sort((a, b) => (nofit(a.m) - nofit(b.m)) || (sk ? (sk[2](a.st) ?? -999) - (sk[2](b.st) ?? -999) : 0) || (a.st.level || 0) - (b.st.level || 0) || a.m.name.localeCompare(b.m.name));
  const can = !ro();
  const sp = S.orig && S.fit && S.fit.sprites;
  const fitCell = (m) => { const f = fits(m); return !S.orig || f === undefined ? '' : f === 0 ? '<td class="fit" title="Its sprite is on this battle\'s sheet">●</td>'
    : f > 0 ? `<td class="fit load" title="Not on this battle's sheet: its sprite set (${kbx(f)}) is loaded beside it">+${Math.round(f / 1024)}K</td>`
    : '<td class="fit no" title="Not on this battle\'s sprite sheet, and this battle can\'t load more">✕</td>'; };
  box.innerHTML = `<div class="palbar"><button id="palCast" title="The characters (for a battle script's lines)">cast</button>
      <span class="palmode"><button data-pm="0" class="${S.palRes ? '' : 'on'}" title="Level, HP, MP, attack, defence, agility">stats</button><button data-pm="1" class="${S.palRes ? 'on' : ''}" title="Resistances to Earth, Fire, Ice, Spark, Wind, Light and Dark">resist</button></span></div>
    <div class="dim casthint">${can ? 'Drag a monster onto the map to add it there.' : 'A game battle: read only.'} Click a column to sort.${sp ? (sp.loads
      ? ` ● on this map's sprite sheet; +K loaded beside it (${sp.kinds}/${sp.max_kinds} kinds, ${kbx(sp.used)} of ${kbx(sp.room)} used)`
      : ' ● on this map\'s sprite sheet; ✕ the others can\'t be fielded here') : ''}</div>
    <table class="palunits"><thead><tr><th></th>${S.orig ? '<th title="Its sprite: on this battle\'s sheet (●), loaded beside it (+K), or not possible here (✕)"></th>' : ''}${cols.map((c) => `<th data-sort="${c[0]}" title="${esc(c[1])}" class="${S.palSort === c[0] ? 'on' : ''}">${c[0]}</th>`).join('')}</tr></thead>
    <tbody>${rows.map(({ m, st }, i) => `<tr draggable="${can && !nofit(m)}" data-i="${i}" class="${nofit(m) ? 'nofit' : ''}" title="${esc(palTip(m, st))}${nofit(m) ? '\n\nNot on this battle\'s sprite sheet: it can\'t be fielded here' : ''}"><td class="spr">${st.map === false ? '' : `<img src="/monster/${m.tag}/${m.src}_map.png" alt="" draggable="false" onerror="this.style.visibility='hidden'">`}</td>`
      + fitCell(m) + cols.map((c) => { const v = c[2](st); return `<td class="num${S.palRes && v ? (v > 0 ? ' good' : ' bad') : ''}">${v ?? ''}</td>`; }).join('') + '</tr>').join('')}</tbody></table>
    ${rows.length ? '' : '<div class="dim" style="padding:6px">No monsters for this battle yet.</div>'}`;
  $('palCast').onclick = () => { S.palCast = true; syncPalette(); };
  for (const b of box.querySelectorAll('[data-pm]')) b.onclick = () => { S.palRes = b.dataset.pm === '1'; localSet('palRes', S.palRes ? '1' : ''); syncPalette(); };
  for (const th of box.querySelectorAll('[data-sort]')) th.onclick = () => { S.palSort = th.dataset.sort; localSet('palSort', S.palSort); syncPalette(); };
  for (const tr of box.querySelectorAll('tbody tr')) {
    const { m } = rows[+tr.dataset.i];
    tr.addEventListener('dragstart', (ev) => {
      ev.dataTransfer.setData(MON_DRAG, JSON.stringify({ spec: m.spec }));
      ev.dataTransfer.effectAllowed = 'copy';
      const img = tr.querySelector('img'); if (img && img.naturalWidth) ev.dataTransfer.setDragImage(img, img.naturalWidth / 2, img.naturalHeight / 2);
    });
  }
  box.scrollTop = keep;
}
function palTip(m, st) {
  const w = [`${st.name || m.name} (${m.tag} monster 0x${m.id.toString(16).toUpperCase()})`];
  if (st.level !== undefined) w.push(`level ${st.level}, HP ${st.hp}, MP ${st.mp}, attack ${st.attack}, defence ${st.defense}, agility ${st.agility}, move ${st.move}, luck ${st.luck}`);
  if (st.res) w.push('resists ' + RES_NAMES.map((r, k) => `${r} ${st.res[k]}`).join(', '));
  if (st.movement) w.push('moves as ' + st.movement);
  if ((st.spells || []).length) w.push('spells: ' + st.spells.map((s) => `${s[2]} ${s[1]}`).join(', '));
  if ((st.items || []).length) w.push('holds ' + st.items.map((s) => s[1]).join(', '));
  if ((st.weak || []).length) w.push('weak to ' + st.weak.join(', '));
  return w.join('\n');
}
function addMonsterAt(spec, x, z) {
  if (ro()) { status('a game battle is read only'); return; }
  const id = parseInt(String(spec).split(':')[1], 16);
  if (S.orig && monFit(id) === -1) { status(`monster ${spec} is not on this battle's sprite sheet, and this battle can't load more: pick one marked ● or +K`, 'err'); return; }
  const t = slotTables().find((q) => q.slots.some((sl) => sl.id >= 0 && sl.id !== 0x5B && !(sl.added !== undefined && sl.force))) || slotTables()[0];
  if (!t) return;
  const b = S.config.battle; b.add = b.add || [];
  b.add.push({ table: t.table, monster: spec, x: Math.round(x), y: Math.round(z) });
  S.selSlot = { t: t.table, slot: 'add' + (b.add.length - 1), sl: { added: b.add.length - 1, slot: 'add' + (b.add.length - 1) } };
  S.dirty = true; $('cfgOut').textContent = JSON.stringify(S.config, null, 2); inspector(); drawMap(); renderBattle();
}
function renderCast() {
  if (unitPalette()) { renderUnitPalette(); return; }
  if (!S.cast.length) return;
  const q = $('castFind').value.trim().toLowerCase();
  const box = $('castList'); const keep = box.scrollTop; box.innerHTML = '';
  if (S.battle) {                                   // a battle's cast: back to its units
    box.insertAdjacentHTML('beforeend', '<div class="palbar"><button id="palUnits" title="The monsters this battle may use, to drag onto the map">units</button></div>');
    $('palUnits').onclick = () => { S.palCast = false; syncPalette(); };
  }
  box.classList.toggle('small', !!S.castSmall); $('castSmall').classList.toggle('on', !!S.castSmall);
  for (const b of document.querySelectorAll('.castfilters [data-g]')) b.classList.toggle('on', castOn.has(b.dataset.g));
  const groups = [['In this scene', inScene().map((c) => S.castById[c])]]
    .concat(['Scenario 1', 'Scenario 2', 'Scenario 3', 'Roster'].map((g) => [g, S.cast.filter((e) => e.group === g)]));
  for (const [title, list] of groups) {
    const items = list.filter((e) => (!q || e.name.toLowerCase().includes(q) || String(e.id) === q) && castPasses(e));
    if (!items.length) continue;
    const h = document.createElement('div'); h.className = 'castgroup'; h.textContent = title; box.appendChild(h);
    for (const e of items) box.appendChild(castCard(e));
  }
  box.scrollTop = keep;
}

function castCard(e) {
  const d = document.createElement('div'); d.className = 'card'; d.draggable = true;
  const t = S.tierSel[e.id] || 0;
  d.title = `${e.name} (character ${e.id}). Drag into the script for a line` + (e.id <= 59 ? ', onto the map to place them' : '') +
    (e.img.length > 1 ? '. The numbers pick a promoted portrait.' : '.');
  const img = document.createElement('img'); img.src = e.img[t]; img.alt = '';
  img.onerror = () => { const n = document.createElement('div'); n.className = 'noface'; n.textContent = e.name[0]; img.replaceWith(n); };
  d.appendChild(img);
  if (!e.talk) { d.classList.add('noface-talk'); d.title += ' No dialogue portrait in the game yet (characters_ext.json dialogue_faces): they talk without one.'; }
  d.insertAdjacentHTML('beforeend', `<div class="id">${e.id}</div><div class="nm">${esc(e.name)}</div>` +
    (e.img.length > 1 ? `<div class="tiers">${e.img.map((_, i) => `<span class="${i === t ? 'on' : ''}" data-t="${i}">${i + 1}</span>`).join('')}</div>` : ''));
  for (const sp of d.querySelectorAll('[data-t]')) sp.onclick = (ev) => { ev.stopPropagation(); S.tierSel[e.id] = +sp.dataset.t; renderCast(); drawMap(); };
  d.title += ` Groups: ${(e.groups || []).join(', ') || 'none'} (right-click to change). Double-click: pick for the action bar.`;
  if ((S.picks || []).includes(e.id)) d.classList.add('picked');
  d.addEventListener('dblclick', (ev) => { ev.preventDefault(); togglePick(e.id, true); });
  d.addEventListener('contextmenu', (ev) => castGroupMenu(e, ev));
  d.addEventListener('dragstart', (ev) => {
    ev.dataTransfer.setData('application/x-sf3-char', JSON.stringify({ id: e.id, tier: S.tierSel[e.id] || 0 }));
    ev.dataTransfer.setData('text/plain', e.name + ': ');
    ev.dataTransfer.effectAllowed = 'copy';
  });
  return d;
}
$('castFind').addEventListener('input', renderCast);
S.castSmall = localGet('castSmall') === '1';
$('castSmall').onclick = () => { S.castSmall = !S.castSmall; localSet('castSmall', S.castSmall ? '1' : ''); renderCast(); };
for (const b of document.querySelectorAll('.castfilters [data-g]')) b.onclick = () => {
  if (castOn.has(b.dataset.g)) castOn.delete(b.dataset.g); else castOn.add(b.dataset.g);
  localSet('castGroups', [...castOn].join(',')); renderCast();
};
// right-click a portrait: its groups (scenes/cast_groups.json)
function castGroupMenu(e, ev) {
  ev.preventDefault();
  const NAMES = { S1: "Scenario 1's force", S2: "Scenario 2's force", S3: "Scenario 3's force", Mon: 'monsters', Rep: 'Republican', Imp: 'Imperial', Blz: 'Bulzome', Ind: 'Independent' };
  const items = [{ label: `<b>${esc(e.name)}</b> (${e.id}): groups`, dim: true }];
  for (const row of CAST_ROWS) {
    items.push(null);
    for (const g of row) {
      const on = (e.groups || []).includes(g);
      items.push({ label: `${on ? '&#9745;' : '&#9744;'} ${g} <span class="dim">${NAMES[g]}</span>`, run: async () => {
        try { const r = await api('/api/castgroups', { id: e.id, group: g, on: !on }); e.groups = r.groups; renderCast(); status(`${e.name}: ${r.groups.join(', ') || 'no groups'}`, 'ok'); }
        catch (x) { status(x.message, 'err'); }
      } });
    }
  }
  items.push(null, { label: (S.picks || []).includes(e.id) ? 'drop from the action bar' : 'pick for the action bar', run: () => togglePick(e.id) });
  showMenu(ev.clientX, ev.clientY, items);
}
$('leaderPick').onchange = (e) => { S.leader = +e.target.value; rebuildSchedule(); };

// ---- the action bar (build 80): picked characters (double-click a portrait) and what they do, written below the
// cursor. The Leader is always there; the one chosen acts, the one chosen before is the other party
// (turns to, walks up to, face each other)
S.picks = (localGet('picks') || '').split(',').filter((x) => x !== '').map(Number);
S.pickOn = 'L'; S.pickPrev = null;
const EMOTE_NAMES = ['surprise', 'sword', 'shield', 'flag', 'heart', 'silence', 'idea', 'question', 'sweat', 'anger', 'angry', 'blush'];
const EMOTE_TIPS = ['! surprise', 'a sword (a fight)', 'a shield', 'a flag', 'a heart (love)', '... silence', 'a light bulb (an idea)', '? a question', 'a sweat drop', 'an anger mark', 'an angry face', 'a blushing face'];
var EMOTE_PICS = null;
function togglePick(id, choose) {
  const i = S.picks.indexOf(id);
  if (i >= 0 && !choose) { S.picks.splice(i, 1); if (S.pickOn === id) S.pickOn = 'L'; }
  else { if (i < 0) S.picks.push(id); choosePick(id); }
  localSet('picks', S.picks.join(',')); renderPicks(); renderCast();
}
function choosePick(p) { if (p !== S.pickOn) { S.pickPrev = S.pickOn; S.pickOn = p; } renderPicks(); }
const pickName = (p) => (p === 'L' ? 'Leader' : scriptName(p));
const pickLabel = (p) => (p === 'L' ? 'Leader' : (S.castById[p] || { name: '#' + p }).name);
function renderPicks() {
  const box = $('picks'); box.innerHTML = '';
  for (const p of ['L'].concat(S.picks)) {
    const d = document.createElement('div'); d.className = 'pk' + (p === S.pickOn ? ' on' : '');
    const e = p === 'L' ? S.castById[S.leader] : S.castById[p];
    d.title = `${pickLabel(p)}: click to direct, double-click for a line` + (p === 'L' ? ' (the leader: who it is depends on the scenario)' : '');
    if (e && e.img) { const im = document.createElement('img'); im.src = e.img[0]; im.onerror = () => im.replaceWith(Object.assign(document.createElement('div'), { className: 'ini', textContent: pickLabel(p)[0] })); d.appendChild(im); }
    else d.appendChild(Object.assign(document.createElement('div'), { className: 'ini', textContent: pickLabel(p)[0] }));
    d.appendChild(document.createTextNode(pickLabel(p)));
    if (p !== 'L') {
      const x = document.createElement('span'); x.className = 'x'; x.textContent = '\u00d7'; x.title = 'drop from the bar';
      x.onclick = (ev) => { ev.stopPropagation(); togglePick(p); }; d.appendChild(x);
    }
    d.onclick = () => choosePick(p);
    d.ondblclick = () => act('say');
    box.appendChild(d);
  }
  if (!S.picks.length) box.insertAdjacentHTML('beforeend', '<span class="hint">double-click portraits on the left to add them here</span>');
  renderActs();
}
const ACTS = [
  ['say', '\u{1F4AC}', 'says: a message line'], ['walk', '\u{1F6B6}', 'walks to a cell (the cell you last double-clicked, else X,Z to type)'],
  ['run', '\u{1F3C3}', 'runs to a cell'], ['path', '\u3030', 'walks along a path: double-click the map for each point (the cursor stays in the list)'],
  ['walkup', '\u21E5', 'walks up to the other one (the one chosen before)'],
  ['turn', '\u21BB', 'turns to the other one'], ['faceeach', '\u21C6', 'and the other one face each other'], null,
  ['N', '\u2191', 'faces north (up the map)'], ['E', '\u2192', 'faces east'], ['S', '\u2193', 'faces south'], ['W', '\u2190', 'faces west'], null,
  ['nod', '\u2713', 'nods'], ['shake', '\u2717', 'shakes head'], ['hop', '\u2934', 'hops'], ['jump', '\u21C8', 'jumps'], ['jolt', '\u26A1', 'jolts (a start)'],
  ['look', '\u{1F440}', 'looks around'], ['spin', '\u{1F300}', 'spins (two turns)'], ['shrink', '\u2198', 'shrinks away (gone)'], ['grow', '\u2197', 'grows from nothing'],
  ['appear', '\u2728', 'appears at a cell'], ['vanish', '\u{1F4A8}', 'vanishes (a puff)'], ['join', '\u2605', 'joins the force'], ['camera', '\u{1F3A5}', 'the camera follows them'],
  ['portrait', '\u{1F5BC}', 'shows their portrait, no message (on the right; [hide portrait] closes it)'], ['unportrait', '\u2716', 'hides their portrait'], ['tint', '\u25d0', 'tints their sprite dark (or red, purple, normal...; until the event ends)'],
  ['give', '\u{1F381}', 'is given an item ([give Medical Herb to ...])'], ['shop', '\u{1F6D2}', "opens a shop (S3's weapon shop 6; or [... opens an item shop: Medical Herb, Antidote Herb] with your own list)"],
  ['if', 'if', 'a condition about them: in the force, in the reserve, carrying an item, alive (the If... panel)'], null,
];
async function renderActs() {
  const box = $('acts'); box.innerHTML = '';
  if (EMOTE_PICS === null) { EMOTE_PICS = {}; try { EMOTE_PICS = await api('/api/emotes'); } catch (x) { /* none captured */ } box.innerHTML = ''; }
  box.insertAdjacentHTML('beforeend', `<span class="who" title="who the buttons direct">${esc(pickLabel(S.pickOn))}:</span>`);
  for (const a of ACTS) {
    if (!a) { box.insertAdjacentHTML('beforeend', '<span class="sep"></span>'); continue; }
    const b = document.createElement('button'); b.textContent = a[1];
    b.title = `${pickLabel(S.pickOn)} ${a[2]}`; b.onclick = () => act(a[0]); box.appendChild(b);
  }
  EMOTE_NAMES.forEach((nm, k) => {
    const b = document.createElement('button'); b.className = 'em';
    b.title = `${pickLabel(S.pickOn)} emotes ${nm}: ${EMOTE_TIPS[k]} (balloon ${k})`;
    if (EMOTE_PICS && EMOTE_PICS[k]) { const im = document.createElement('img'); im.src = `/cache/emotes/${k}.png`; im.alt = nm; b.appendChild(im); }
    else b.textContent = ['!', '\u2694', '\u{1F6E1}', '\u2691', '\u2665', '\u2026', '\u{1F4A1}', '?', '\u{1F4A7}', '\u{1F4A2}', '\u{1F620}', '\u{1F633}'][k];
    b.onclick = () => act('emote', nm); box.appendChild(b);
  });
}
function act(k, arg) {
  if (S.template) { status('a game scene is read only'); return; }
  const n = pickName(S.pickOn); if (!n) return;
  if (k === 'if') {                                    // the If... panel, with them as the "who"
    const open = () => { $('ifWho').value = n; $('ifWhoHow').value = 'in the force'; showIfItem(); };
    if ($('ifPop').classList.contains('hidden')) openIf().then(open).catch((e) => status(e.message, 'err')); else open();
    return;
  }
  const other =S.pickPrev !== null && S.pickPrev !== S.pickOn ? pickName(S.pickPrev) : (S.pickOn === 'L' ? null : 'Leader');
  const cell = S.lastCell ? `${S.lastCell[0]},${S.lastCell[1]}` : null;
  const at = (verb) => (cell ? [`[${n} ${verb} ${cell}]`, null] : [`[${n} ${verb} X,Z]`, [n.length + verb.length + 3, n.length + verb.length + 6]]);
  const two = (txt, tail) => (other ? [`[${n} ${txt} ${other}${tail || ''}]`, null] : [`[${n} ${txt} Leader${tail || ''}]`, [n.length + txt.length + 3, n.length + txt.length + 9]]);
  const T = {
    say: [`${n}: `, null], walk: at('walks to'), run: at('runs to'), appear: at('appears at'),
    path: cell ? [`[${n} walks along ${cell}]`, [n.length + 14 + cell.length, n.length + 14 + cell.length]] : [`[${n} walks along ]`, [n.length + 14, n.length + 14]],
    look: [`[${n} looks around]`, null], spin: [`[${n} spins]`, null], shrink: [`[${n} shrinks away]`, null], grow: [`[${n} grows]`, null],
    walkup: two('walks up to'), turn: two('turns to'),
    faceeach: other ? [`[${n} and ${other} face each other]`, null] : [`[${n} and Leader face each other]`, [n.length + 6, n.length + 12]],
    N: [`[${n} faces north]`, null], E: [`[${n} faces east]`, null], S: [`[${n} faces south]`, null], W: [`[${n} faces west]`, null],
    nod: [`[${n} nods]`, null], shake: [`[${n} shakes head]`, null], hop: [`[${n} hops]`, null], jump: [`[${n} jumps]`, null],
    jolt: [`[${n} jolts]`, null], vanish: [`[${n} vanishes]`, null], join: [`[${n} joins]`, null], camera: [`[camera follows ${n}]`, null],
    emote: [`[${n} emotes ${arg}]`, null],
    portrait: [`[show portrait ${n} right]`, null], unportrait: [`[hide portrait ${n}]`, null],
    tint: [`[${n} tints dark]`, [n.length + 8, n.length + 12]], give: [`[give Medical Herb to ${n}]`, [6, 18]],
    shop: [`[${n} opens the weapon shop 6]`, [n.length + 11, n.length + 24]],
  }[k];
  if (!T) return;
  if (k === 'say') {                                   // a line to type: the caret after "Name: "
    insertStatement(T[0], [T[0].length, T[0].length]);
  } else insertStatement(T[0], T[1]);
}

// ------------------------------------------------------------------------------------------------
// the If... panel: a condition picked from lists (story flags, people, items, counters)

let FLAGIDX = null;
const hexs = (v) => '0x' + v.toString(16).toUpperCase();
const counterNames = () => {
  const defs = (S.parse && S.parse.defines) || {};
  return Object.keys((S.parse && S.parse.counters) || {}).map((k) => Object.keys(defs).find((n) => n.toLowerCase() === k) || k);
};
async function openIf() {
  const pop = $('ifPop');
  if (!pop.classList.contains('hidden')) { pop.classList.add('hidden'); return; }
  if (S.template) { status('a game scene is read only'); return; }
  pop.classList.remove('hidden');
  if (!FLAGIDX) FLAGIDX = await api('/api/flagindex').catch(() => ({ flags: [] }));
  // flags: this script's defines (the bank's named flags are among them), then every flag the project uses
  const opts = new Map(), defs = (S.parse && S.parse.defines) || {}, counters = (S.parse && S.parse.counters) || {};
  for (const [nm, v] of Object.entries(defs)) if (v >= 0 && v < 0x1000 && !(nm.toLowerCase() in counters)) opts.set(nm, hexs(v));
  for (const f of FLAGIDX.flags || []) {
    if (f.bank !== S.bank && !f.shared) continue;
    const used = [...new Set((f.uses || []).map((u) => u.scene))].slice(0, 3).join(', ');
    opts.set(f.name || hexs(f.flag), [hexs(f.flag), f.note, used && 'used by ' + used].filter(Boolean).join(' - '));
  }
  $('ifFlagList').innerHTML = [...opts].map(([v, l]) => `<option value="${esc(v)}" label="${esc(l)}">`).join('');
  // people: the leader, the scene's actors who are characters, the script's cast names, the whole cast
  const who = new Set(['Leader']);
  for (const a of S.config.actors || []) if (parseNum(a.sprite) <= 59) who.add(a.name);
  for (const c of Object.values((S.parse && S.parse.cast) || {})) who.add(c.name);
  for (const e of S.cast || []) if (e.id <= 126 && e.name) who.add(e.name);
  $('ifWhoList').innerHTML = [...who].map((n) => `<option value="${esc(n)}">`).join('');
  $('ifItemList').innerHTML = (S.items || []).map((it) => `<option value="${esc(it.name)}">`).join('');
  const cs = counterNames();
  $('ifCounter').innerHTML = cs.length ? cs.map((n) => `<option>${esc(n)}</option>`).join('') : '<option value="">(no counters yet)</option>';
  showIfItem();
}
function showIfItem() {
  const v = $('ifWhoHow').value;
  $('ifItem').style.display = /have|has|^at$|^near$/.test(v) ? '' : 'none';
  $('ifItem').placeholder = /^at$|^near$/.test(v) ? 'X,Z (a cell)' : 'Medical Herb';
  $('ifItem').setAttribute('list', /^at$|^near$/.test(v) ? '' : 'ifItemList');
}
$('ifWhoHow').onchange = showIfItem;
$('ifFlag').oninput = () => {                       // what the chosen flag is: its number, note, scenes
  const o = [...$('ifFlagList').options].find((x) => x.value === $('ifFlag').value.trim());
  $('ifFlagNote').textContent = o ? o.label : '';
};
function insertIf(kind) {
  let head;
  if (kind === 'flag') {
    const f = $('ifFlag').value.trim();
    if (!f) { status('choose a flag (a name from the list or a number)'); return; }
    head = `if ${$('ifFlagHow').value}flag ${f}:`;
  } else if (kind === 'who') {
    let w = $('ifWho').value.trim() || 'Leader';
    const low = w.toLowerCase();
    const known = low === 'leader' || (S.config.actors || []).some((a) => a.name.toLowerCase() === low) || low in ((S.parse && S.parse.cast) || {});
    const e = (S.cast || []).find((x) => x.id <= 126 && x.name && x.name.toLowerCase() === low);
    if (e && !known) w = scriptName(e.id);                  // a cast line at the top when the name needs one
    const how = $('ifWhoHow').value;
    if (/have|has/.test(how)) {
      const it = $('ifItem').value.trim();
      if (!it) { status('choose the item'); return; }
      head = `if ${w} ${how} ${it}:`;
    } else if (how === 'hp_half') head = `if ${w}'s HP is below half:`;
    else if (how === 'at' || how === 'near') {
      const c = ($('ifItem').value.match(/-?\d+\s*,\s*-?\d+/) || [S.lastCell ? S.lastCell.join(',') : 'X,Z'])[0].replace(/\s/g, '');
      head = how === 'at' ? `if ${w} is at ${c}:` : `if ${w} is within 2 of ${c}:`;
    }
    else head = `if ${w} is ${how}:`;
  } else if (kind === 'round') {
    head = `if round ${$('ifRoundCmp').value} ${+$('ifRound').value || 1}:`;
  } else {
    const c = $('ifCounter').value;
    if (!c) { status('declare a counter first (New counter)'); return; }
    head = `if ${c} ${$('ifCmp').value} ${+$('ifVal').value || 0}:`;
  }
  insertStatement($('ifElse').checked ? [head, '  ', 'else:', '  '] : [head, '  '], [head.length + 3, head.length + 3]);
}
for (const b of document.querySelectorAll('[data-if]')) b.onclick = () => insertIf(b.dataset.if);
$('btnIf').onclick = () => openIf().catch((e) => status(e.message, 'err'));
$('ifClose').onclick = () => $('ifPop').classList.add('hidden');
// a new counter: the next 8 flags (a multiple of 8) in SF3Sync's range 0xF88-0xFBF that nothing uses
$('ifNewCounter').onclick = () => {
  const used = new Set((FLAGIDX && FLAGIDX.flags || []).filter((f) => f.bank === S.bank || f.shared).map((f) => f.flag));
  for (const v of Object.values((S.parse && S.parse.defines) || {})) used.add(v);
  let at = null;
  for (let f = 0xF88; f < 0xFC0 && at === null; f += 8) if (![...Array(8).keys()].some((i) => used.has(f + i))) at = f;
  modal(`<h3>New counter</h3><p>A number 0-255 kept in 8 story flags (saved with the game).</p>
    <p><label>name <input id="ncName" value="Visits"></label> <label>flags from <input id="ncFlag" value="${at === null ? '' : hexs(at)}" style="width:70px"></label></p>
    <p class="dim">${at === null ? 'SF3Sync\'s range 0xF88-0xFBF is full: give a multiple of 8 that nothing else uses.' : 'The next free 8 in SF3Sync\'s range 0xF88-0xFBF.'}</p>`, () => {
    const nm = $('ncName').value.trim(), f = parseNum($('ncFlag').value);
    if (!/^[A-Za-z_]\w*$/.test(nm)) { status('a counter name is a word (letters, digits, _)'); return false; }
    if (!(f >= 0 && f < 0x1000 && f % 8 === 0)) { status('the flags start at a multiple of 8 (e.g. 0xF98)'); return false; }
    const cd = $('code'); const lines = cd.value.split('\n'); let i = 0;
    while (i < lines.length && (/^\s*#/.test(lines[i]) || /^(define|cast|counter)\b/.test(lines[i]) || !lines[i].trim())) i++;
    lines.splice(i, 0, `counter ${nm} = ${hexs(f)}`);
    setCode(lines.join('\n')); edited();
    setTimeout(() => { $('ifPop').classList.add('hidden'); openIf(); }, 400);   // the list again, with it
    return true;
  }, 'Add');
};

function draggedChar(ev) {
  try { return JSON.parse(ev.dataTransfer.getData('application/x-sf3-char')); } catch (x) { return null; }
}
const isCharDrag = (ev) => [...ev.dataTransfer.types].includes('application/x-sf3-char');

// the name the script uses for a character: its scene actor's if it stands on the map, else its own,
// unless that name means someone else (then a cast line at the top)
function scriptName(c) {
  const a = (S.config.actors || []).find((x) => parseNum(x.sprite) === c);
  if (a) return a.name;
  const nm = S.castById[c].name;
  const chars = (S.parse && S.parse.characters) || {};
  if (chars[nm.toLowerCase()] === c) return nm;
  const alias = nm.replace(/\W+/g, '_') + '_' + c;
  const cd = $('code');
  if (!new RegExp('^cast\\s+' + alias + '\\s*=', 'm').test(cd.value)) {
    const lines = cd.value.split('\n'); let i = 0;
    while (i < lines.length && (/^\s*#/.test(lines[i]) || /^(define|cast)\b/.test(lines[i]) || !lines[i].trim())) i++;
    lines.splice(i, 0, `cast ${alias} = ${c}`);
    setCode(lines.join('\n'));
  }
  return alias;
}

// script drop: a new line for the character at the drop point, or a new speaker for a message line
const SPEECH = /^(\s*)([A-Za-z#][\w' #.-]*?)(\s*\([^)]*\))?\s*:(.*)$/;
function lineAt(ev) {
  const cd = $('code'); const r = cd.getBoundingClientRect();
  return Math.max(0, Math.floor((ev.clientY - r.top + cd.scrollTop - 8) / 19));
}
let dropLine = null;
function showDropLine(ln) {
  const cd = $('code');
  if (!dropLine) { dropLine = document.createElement('div'); dropLine.className = 'dropline'; $('codeWrap').appendChild(dropLine); }
  dropLine.style.top = (8 + ln * 19 - cd.scrollTop) + 'px'; dropLine.style.display = 'block';
}
const hideDropLine = () => { if (dropLine) dropLine.style.display = 'none'; };
const isSpeech = (t) => { const m = t.match(SPEECH); return m && t.trim() && !t.trim().startsWith('#') && !t.trim().startsWith('[') && !t.trim().startsWith('$') && !KW.has(m[2].split(/\s/)[0].toLowerCase()) && !/^(on enter|talk to|event)\b/.test(t.trim()) ? m : null; };

function dropIntoScript(d, L) {
  const nm = scriptName(d.id);
  const e = S.castById[d.id];
  const opt = d.tier ? ` (face ${e.face[d.tier]})` : '';
  const cd = $('code'); const lines = cd.value.split('\n');
  L = Math.min(L, lines.length);
  const m = L < lines.length ? isSpeech(lines[L]) : null;
  let col;
  if (m && m[1]) {                                     // an indented message line: a new speaker for it
    lines[L] = `${m[1]}${nm}${opt}:${m[4]}`;
    col = lines[L].length;
    status(`${e.name} now says line ${L + 1}`);
  } else {
    let ind = '  ';                                    // as the statement above, deeper under a block
    for (let k = L - 1; k >= 0; k--) {
      const t = lines[k]; const st = t.trim();
      if (!st || st.startsWith('#')) continue;
      const i0 = t.match(/^\s*/)[0];
      if (!i0) { ind = /:\s*$/.test(st) ? '  ' : ''; break; }         // an event header (or top level)
      if (isSpeech(t) || /^(\[|\$)/.test(st)) { ind = i0; break; }
      if (/:\s*$/.test(st)) { ind = i0 + '  '; break; }                 // if / else / ask / yes / together
      if (KW.has(st.split(/[\s:]/)[0].toLowerCase())) { ind = i0; break; }
    }
    if (!ind) ind = '  ';
    const text = `${ind}${nm}${opt}: `;
    if (L < lines.length && !lines[L].trim()) lines[L] = text; else lines.splice(L, 0, text);
    col = text.length;
    status(`a line for ${e.name}: type the message`);
  }
  setCode(lines.join('\n'));
  let pos = 0; for (let i = 0; i < L; i++) pos += lines[i].length + 1;
  cd.focus(); cd.setSelectionRange(pos + col, pos + col);
  edited();
}
code.addEventListener('dragover', (ev) => { if (!isCharDrag(ev)) return; ev.preventDefault(); ev.dataTransfer.dropEffect = 'copy'; showDropLine(lineAt(ev)); });
code.addEventListener('dragleave', hideDropLine);
code.addEventListener('drop', (ev) => {
  if (!isCharDrag(ev)) return;
  ev.preventDefault(); hideDropLine();
  if (S.template) { status('a game scene is read only: "New scene from this" makes one you can change'); return; }
  const d = draggedChar(ev); if (d) dropIntoScript(d, lineAt(ev));
});

// map drop: the character stands there (S3 characters; dropping again moves them)
function dropOnMap(d, cx, cz) {
  const e = S.castById[d.id];
  if (d.id > 59) { status(`${e.name} is a roster character: they can talk (drop them in the script) but can't stand on the map yet`, 'err'); return; }
  if (d.id === S.leader) { status(`${e.name} is the leader here: the game puts them in the room already (use Leader in the script)`, 'err'); return; }
  S.config.actors = S.config.actors || [];
  let i = S.config.actors.findIndex((a) => parseNum(a.sprite) === d.id);
  if (i < 0) {
    let nm = e.name.replace(/\W+/g, '_');
    while (S.config.actors.some((a) => a.name === nm)) nm += '_';
    S.config.actors.push({ name: nm, sprite: String(d.id), x: cellToFixed(cx), y: '0', z: cellToFixed(cz), angle: '0x8000', script: 'base' });
    i = S.config.actors.length - 1;
    status(`${e.name} placed at ${cx},${cz} as actor ${nm}`);
  } else {
    Object.assign(S.config.actors[i], { x: cellToFixed(cx), z: cellToFixed(cz) });
    status(`${e.name} moved to ${cx},${cz}`);
  }
  S.sel = i; S.dirty = true; S.lastCell = [cx, cz];
  $('cfgOut').textContent = JSON.stringify(S.config, null, 2);
  inspector(); scheduleParse();
  const b = charBudget();
  if (b.over) status(`too many characters on the map: their sprites need ${kb(b.small)} and the room has ${kb(b.space)}`, 'err');
}

// the characters on the map against the room's space for their sprite sets (build_scenes.char_sprites:
// full sets if they all fit, else the small ones)
const kb = (n) => Math.round(n / 1024) + ' KB';
function charBudget() {
  const ids = (S.config.actors || []).map((a) => parseNum(a.sprite)).filter((c) => c <= 59);
  const sz = ids.map((c) => (S.castById[c] && S.castById[c].sprites) || [0, 0]);
  const small = sz.reduce((n, s) => n + s[0], 0), full = sz.reduce((n, s) => n + s[1], 0);
  const space = (S.base && S.base.char_space) || 0;
  return { n: ids.length, small, full, space, over: small > space, sets: full <= space ? 'full' : 'small' };
}
const mapWrap = $('mapWrap');
const isMonDrag = (ev) => [...ev.dataTransfer.types].includes(MON_DRAG);
mapWrap.addEventListener('dragover', (ev) => { if (!isCharDrag(ev) && !isMonDrag(ev)) return; ev.preventDefault(); mapWrap.classList.add('dropping'); });
mapWrap.addEventListener('dragleave', () => mapWrap.classList.remove('dropping'));
mapWrap.addEventListener('drop', (ev) => {
  if (isMonDrag(ev)) {                              // a monster from the unit palette: added on that cell
    ev.preventDefault(); mapWrap.classList.remove('dropping');
    let d = null; try { d = JSON.parse(ev.dataTransfer.getData(MON_DRAG)); } catch (x) { return; }
    const r = map.getBoundingClientRect();
    const [cx, cz] = imgToCell(...toImg(ev.clientX - r.left, ev.clientY - r.top));
    addMonsterAt(d.spec, Math.round(cx), Math.round(cz));
    status('monster added: its stats, AI and the rest in the inspector; drag it on the map to move it', 'ok');
    return;
  }
  if (!isCharDrag(ev)) return;
  ev.preventDefault(); mapWrap.classList.remove('dropping');
  if (S.template) { status('a game scene is read only: "New scene from this" makes one you can change'); return; }
  const d = draggedChar(ev); if (!d) return;
  const r = map.getBoundingClientRect();
  const [cx, cz] = imgToCell(...toImg(ev.clientX - r.left, ev.clientY - r.top));
  dropOnMap(d, Math.round(cx), Math.round(cz));
});

// ------------------------------------------------------------------------------------------------
// directing on the map: right-click a cell or an actor for directions for the selected actor (S.who),
// written into the script below the cursor; the snippet bar writes templates for them

// a room person's cast name (cast X = actor N), if the script has one
function castNameOf(id) {
  const c = (S.parse && S.parse.cast) || {};
  for (const [k, v] of Object.entries(c)) if (v.kind === 'actor' && v.value === id) return v.name;
  return null;
}

// the name the script uses for a state key; a room person gets a cast line (asks for a name)
function whoName(k, create) {
  if (!k) return null;
  if (k === 'L') return 'Leader';
  if (k.startsWith('S:')) return k.slice(2);
  if (k.startsWith('A:')) {
    const id = +k.slice(2);
    const have = castNameOf(id); if (have) return have;
    if (!create) return null;
    const b = S.base.actors.find((x) => x.id === id);
    let nm = prompt(`A name for ${b ? b.label : 'actor ' + id} in the script:`, b && b.code <= 59 && S.castById[b.code] ? S.castById[b.code].name : 'Npc' + id);
    if (!nm) return null;
    nm = nm.trim().replace(/[^\w' -]/g, '');
    const cd = $('code'); const lines = cd.value.split('\n'); let i = 0;
    while (i < lines.length && (/^\s*#/.test(lines[i]) || /^(define|cast)\b/.test(lines[i]) || !lines[i].trim())) i++;
    lines.splice(i, 0, `cast ${nm} = actor ${id}`);
    setCode(lines.join('\n')); edited();
    S.parse.cast = S.parse.cast || {}; S.parse.cast[nm.toLowerCase()] = { kind: 'actor', value: id, name: nm };
    return nm;
  }
  return null;
}

// the indent a statement takes on line L (0-based), as the statement above it
function indentAt(lines, L) {
  for (let k = L - 1; k >= 0; k--) {
    const t = lines[k]; const st = t.trim();
    if (!st || st.startsWith('#')) continue;
    const i0 = t.match(/^\s*/)[0];
    if (!i0) return /:\s*$/.test(st) ? '  ' : '  ';
    if (isSpeech(t) || /^(\[|\$)/.test(st)) return i0;
    if (/:\s*$/.test(st)) return i0 + '  ';
    if (KW.has(st.split(/[\s:]/)[0].toLowerCase())) return i0;
    // a message's continuation line: the message's own indent
    for (let j = k - 1; j >= 0; j--) {
      const u = lines[j]; if (!u.trim()) continue;
      const ui = u.match(/^\s*/)[0];
      if (ui.length < i0.length) return isSpeech(u) ? ui : i0;
    }
    return i0;
  }
  return '  ';
}

// insert statement lines after the cursor's line (after the message it belongs to), cursor at the end
// of the last; `select` = [start, end] inside the first line to select (a placeholder to type over)
function insertStatement(texts, select) {
  const cd = $('code'); const lines = cd.value.split('\n');
  let L = caretLine();                                  // 1-based line of the cursor = 0-based index after it
  if (L > 0 && isSpeech(lines[L - 1])) {                 // after the whole message (its continuation lines)
    const ind = lines[L - 1].match(/^\s*/)[0].length;
    while (L < lines.length && (lines[L].trim() === '' ? (L + 1 < lines.length && lines[L + 1].match(/^\s*/)[0].length > ind && lines[L + 1].trim()) : lines[L].match(/^\s*/)[0].length > ind)) L++;
  }
  if (L > 0 && !lines[L - 1].trim() && L - 1 < lines.length) L--;   // fill an empty line
  const ind = indentAt(lines, L);
  const add = (Array.isArray(texts) ? texts : [texts]).map((t) => t.replace(/^/gm, ind));
  const block = add.join('\n').split('\n');
  if (L < lines.length && !lines[L].trim()) lines.splice(L, 1, ...block); else lines.splice(L, 0, ...block);
  setCode(lines.join('\n'));
  let pos = 0; for (let i = 0; i < L; i++) pos += lines[i].length + 1;
  if (select) cd.setSelectionRange(pos + ind.length + select[0], pos + ind.length + select[1]);
  else { const end = pos + block.join('\n').length; cd.setSelectionRange(end, end); }
  cd.focus();
  S.followEnd = true;
  edited();
}

const DIRNAMES = [['north', 0], ['east', 0x4000], ['south', 0x8000], ['west', 0xC000]];
function compass(from, to) {
  const a = angleTo(from, to); let best = DIRNAMES[0];
  for (const d of DIRNAMES) { const diff = Math.min(Math.abs(a - d[1]), 65536 - Math.abs(a - d[1])); if (diff < Math.min(Math.abs(a - best[1]), 65536 - Math.abs(a - best[1]))) best = d; }
  return best[0];
}

let menuEl = null;
function hideMenu() { if (menuEl) { menuEl.remove(); menuEl = null; } }
function showMenu(x, y, items) {
  hideMenu();
  menuEl = document.createElement('div'); menuEl.className = 'ctxmenu';
  for (const it of items) {
    if (!it) { menuEl.appendChild(Object.assign(document.createElement('hr'), {})); continue; }
    const b = document.createElement('div'); b.className = 'item' + (it.dim ? ' dim' : ''); b.innerHTML = it.label;
    if (!it.dim) b.onclick = () => { hideMenu(); it.run(); };
    menuEl.appendChild(b);
  }
  document.body.appendChild(menuEl);
  const r = menuEl.getBoundingClientRect();
  menuEl.style.left = Math.min(x, innerWidth - r.width - 4) + 'px'; menuEl.style.top = Math.min(y, innerHeight - r.height - 4) + 'px';
}
window.addEventListener('mousedown', (e) => { if (menuEl && !menuEl.contains(e.target)) hideMenu(); });
window.addEventListener('keydown', (e) => { if (e.key === 'Escape') hideMenu(); });

map.addEventListener('contextmenu', (e) => {
  e.preventDefault();
  const r = map.getBoundingClientRect(); const sx = e.clientX - r.left, sy = e.clientY - r.top;
  const [fx, fz] = imgToCell(...toImg(sx, sy));
  const cx = e.shiftKey ? Math.round(fx * 2) / 2 : Math.round(fx), cz = e.shiftKey ? Math.round(fz * 2) / 2 : Math.round(fz);
  const { st } = stateAt(S.t);
  const target = keyAt(sx, sy);
  const who = S.who && st.pos[S.who] ? S.who : null;
  const W = who ? esc(st.label[who] || who) : null;
  const items = [];
  const say = (t) => () => { const n = whoName(who, true); if (n) insertStatement(t(n)); };
  if (!who) items.push({ label: 'Click someone on the map first (left click), then right-click where they go.', dim: true });
  if (target && target !== who) {
    const T = esc(st.label[target] || target);
    const tn = () => whoName(target, true);
    if (who) {
      items.push({ label: `<b>${W}</b> walks up to <b>${T}</b>`, run: () => { const n = whoName(who, true), m = tn(); if (n && m) insertStatement(`[${n} walks up to ${m}]`); } });
      items.push({ label: `<b>${W}</b> turns to <b>${T}</b>`, run: () => { const n = whoName(who, true), m = tn(); if (n && m) insertStatement(`[${n} turns to ${m}]`); } });
      items.push({ label: `<b>${W}</b> and <b>${T}</b> face each other`, run: () => { const n = whoName(who, true), m = tn(); if (n && m) insertStatement(`[${n} and ${m} face each other]`); } });
    }
    items.push({ label: `camera follows <b>${T}</b>`, run: () => { const m = tn(); if (m) insertStatement(`[camera follows ${m}]`); } });
    items.push({ label: `<b>${T}</b> says...`, run: () => { const m = tn(); if (m) insertStatement(`${m}: `); } });
    items.push(null);
  }
  if (who) {
    const from = st.pos[who];
    items.push({ label: `<b>${W}</b> walks to ${cx},${cz}`, run: say((n) => `[${n} walks to ${cx},${cz}]`) });
    items.push({ label: `<b>${W}</b> runs to ${cx},${cz}`, run: say((n) => `[${n} runs to ${cx},${cz}]`) });
    items.push({ label: `<b>${W}</b> faces ${compass(from, { x: cx, z: cz })} (toward here)`, run: say((n) => `[${n} faces ${compass(from, { x: cx, z: cz })}]`) });
    items.push({ label: `<b>${W}</b> appears at ${cx},${cz}`, run: say((n) => `[${n} appears at ${cx},${cz}]`) });
    items.push(null);
  }
  {                                                    // cell events (build 80): the one here, or a new one
    const here = S.parse && S.parse.events.find((ev) => ev.cells && ev.cells.some(([x, z]) => x === Math.round(cx) && z === Math.round(cz)));
    if (here) items.push({ label: `go to the event <b>${here.kind === 'step' ? 'on step' : 'examine'} ${here.cells.map((q) => q.join(',')).join(' ')}</b>`, run: () => { document.querySelector('[data-rtab="script"]').click(); goLine(here.line); } });
    else {
      items.push({ label: `on step ${Math.round(cx)},${Math.round(cz)}: a new event when the player steps here`, run: () => newCellEvent('on step', Math.round(cx), Math.round(cz)) });
      items.push({ label: `examine ${Math.round(cx)},${Math.round(cz)}: a new event when the player examines this cell`, run: () => newCellEvent('examine', Math.round(cx), Math.round(cz)) });
    }
    items.push(null);
  }
  items.push({ label: `camera pans to ${cx},${cz}`, run: () => insertStatement(`[camera pans to ${cx},${cz}]`) });
  {
    const g = camGeom(st);
    if (g) {
      const deg = Math.round(((Math.atan2(cx - g.target.x, cz - g.target.z) * 180 / Math.PI) + 360) % 360 / 5) * 5 % 360;
      items.push({ label: `camera faces ${deg}\u00b0 (${yawName(deg)}, toward here)`, run: () => insertStatement(`[camera faces ${deg}]`) });
    }
  }
  items.push({ label: `put ${cx},${cz} at the cursor`, run: () => insertAtCaret(`${cx},${cz}`) });
  showMenu(e.clientX, e.clientY, items);
});

// a new cell event at the end of the script, the caret in its body (build 80)
function newCellEvent(head, x, z) {
  if (S.template) { status('a game scene is read only'); return; }
  const cd = $('code'); let t = cd.value.replace(/\s*$/, '');
  const body = head === 'on step' ? `Narrator: (what happens when the player steps on ${x},${z})` : `Narrator: (what the player finds at ${x},${z})`;
  t += `\n\n${head} ${x},${z}:\n  ${body}\n`;
  setCode(t);
  const at = t.length - 1;
  cd.focus(); cd.setSelectionRange(at - body.length, at);
  edited();
  status(`${head} ${x},${z}: a new event at the end of the script` + (head === 'on step' ? ' (it runs every time; add "if not flag F" to the head to run it once)' : ''));
}

// the snippet bar: templates for the selected actor (a placeholder selected to type over)
function snippet(kind) {
  const { st } = stateAt(S.t);
  const n = whoName(S.who, true) || 'Name';
  const T = {
    say: [`${n}: `, null],
    caption: ['Caption (top): ', null],
    walk: [`[${n} walks to X,Z]`, [n.length + 11, n.length + 14]],
    turn: [`[${n} turns to Leader]`, [n.length + 11, n.length + 17]],
    face: [`[${n} faces north]`, [n.length + 8, n.length + 13]],
    nod: [`[${n} nods]`, null],
    emote: [`[${n} emotes 0]`, [n.length + 9, n.length + 10]],
    wait: ['[wait 30]', [6, 8]],
    camera: [`[camera follows ${n}]`, null],
    together: [['together:', `  [${n} walks to X,Z]`, '  [camera pans to X,Z]'], null],
    ifflag: [['if flag F:', '  ', 'else:', '  '], [8, 9]],
    ask: [['ask:', '  yes:', `    ${n}: `, '  no:', `    ${n}: `], null],
    join: [`[${n} joins]`, null],
    give: ['[give Medical Herb]', [6, 18]],
    flag: ['[set flag F]', [10, 11]],
    goto: ['[go to scene S entry E]', [13, 14]],
  }[kind];
  insertStatement(T[0], T[1]);
}
for (const b of document.querySelectorAll('[data-snip]')) b.onclick = () => snippet(b.dataset.snip);
// the command palette (Ctrl+K): every example in the Help tab's tables, searched by its text and its row's words;
// Enter inserts it below the cursor, as the snippet buttons do
const PALETTE = { items: null, hits: [], sel: 0 };
function paletteItems() {
  if (PALETTE.items) return PALETTE.items;
  PALETTE.items = [];
  for (const tr of document.querySelectorAll('#helpOut tr')) {
    const td = tr.querySelectorAll('td'); if (td.length < 2) continue;
    const what = td[1].textContent.replace(/\s+/g, ' ').trim();
    for (const c of td[0].querySelectorAll('code')) PALETTE.items.push({ text: c.textContent.trim(), what });
  }
  return PALETTE.items;
}
function renderPalette() {
  const q = $('palIn').value.toLowerCase().split(/\s+/).filter(Boolean);
  PALETTE.hits = paletteItems().filter((it) => q.every((w) => (it.text + ' ' + it.what).toLowerCase().includes(w))).slice(0, 60);
  PALETTE.sel = Math.min(PALETTE.sel, Math.max(0, PALETTE.hits.length - 1));
  $('palList').innerHTML = PALETTE.hits.map((it, i) => `<div class="palrow${i === PALETTE.sel ? ' on' : ''}" data-i="${i}" title="${esc(it.what)}"><code>${esc(it.text)}</code> <span class="dim">${esc(it.what)}</span></div>`).join('')
    || '<div class="dim">nothing matches</div>';
  for (const d of $('palList').querySelectorAll('[data-i]')) d.onclick = () => pickPalette(+d.dataset.i);
  const on = $('palList').querySelector('.on'); if (on) on.scrollIntoView({ block: 'nearest' });
}
function openPalette() { $('palette').classList.remove('hidden'); $('palIn').value = ''; PALETTE.sel = 0; renderPalette(); $('palIn').focus(); }
function pickPalette(i) {
  const it = PALETTE.hits[i]; $('palette').classList.add('hidden');
  if (!it) return;
  if (S.template) { status('a game scene is read only'); return; }
  insertStatement(it.text, null); $('code').focus();
}
$('palIn').addEventListener('input', () => { PALETTE.sel = 0; renderPalette(); });
$('palIn').addEventListener('keydown', (e) => {
  if (e.key === 'ArrowDown' || e.key === 'ArrowUp') {
    e.preventDefault(); PALETTE.sel = Math.max(0, Math.min(PALETTE.hits.length - 1, PALETTE.sel + (e.key === 'ArrowDown' ? 1 : -1))); renderPalette();
  } else if (e.key === 'Enter') { e.preventDefault(); pickPalette(PALETTE.sel); }
  else if (e.key === 'Escape') { $('palette').classList.add('hidden'); $('code').focus(); }
});
$('btnPal').onclick = openPalette;
window.addEventListener('keydown', (e) => { if ((e.ctrlKey || e.metaKey) && (e.key === 'k' || e.key === 'K')) { e.preventDefault(); openPalette(); } });
// the Faces... popup: the open scene's bank's dialogue faces (faceUrl: S1 and S2 number theirs their own way);
// a face that doesn't load (no file) drops out; a click puts "face N" at the cursor
$('btnFaces').onclick = () => {
  const pop = $('facePop');
  if (!pop.classList.contains('hidden')) { pop.classList.add('hidden'); return; }
  const bank = ['Scenario 3', 'Scenario 1', 'Scenario 2'][faceBank()];
  pop.innerHTML = `<div class="dim">${bank}'s dialogue faces (this scene's bank): click one to put <code>face N</code> at the cursor, e.g. <code>Elder (face 221): ...</code> or <code>[Smith opens the forge, face 0x118]</code></div><div class="faces"></div>`;
  const box = pop.querySelector('.faces');
  for (let f = 0; f < 300; f++) {
    const d = document.createElement('div'); d.className = 'face'; d.title = `face ${f} (0x${f.toString(16).toUpperCase()})`;
    d.innerHTML = `<img loading="lazy" alt="" src="${faceUrl(f)}"><span>${f}</span>`;
    d.querySelector('img').onerror = () => d.remove();
    d.onclick = () => { insertAtCaret(`face ${f}`); pop.classList.add('hidden'); };
    box.appendChild(d);
  }
  pop.classList.remove('hidden');
};
// the base room's own events (server parse "room_events"): [room event examine 1] runs the room's handler from here
$('btnRoom').onclick = () => {
  const pop = $('roomPop'), ev = (S.parse && S.parse.room_events) || [];
  if (!pop.classList.contains('hidden')) { pop.classList.add('hidden'); return; }
  pop.innerHTML = `<div class="dim">${ev.length ? "The base room's own events: click one to run it from the event at the cursor (a church counter, an HQ menu, a person's line). Field scenes only." : 'The base room has no events of its own.'}</div>`;
  for (const e of ev) {
    const id = e.kind === 'talk' ? '0x' + e.id.toString(16).toUpperCase() : String(e.id), b = document.createElement('button');
    b.textContent = `${e.kind} ${id}${e.says ? ` (a line, ${e.says})` : ''}`;
    b.onclick = () => { insertStatement(`[room event ${e.kind} ${id}]`, null); pop.classList.add('hidden'); };
    pop.appendChild(b);
  }
  pop.classList.remove('hidden');
};

// ------------------------------------------------------------------------------------------------
// settings: the scene's number, room, music and place (scene.json)

let ROWS = null, MUSIC = null, ROWS_BANK = null;
async function renderSettings() {
  if (!S.config) return;
  if (!ROWS || ROWS_BANK !== S.roomBank) { ROWS = await api('/api/rows?bank=' + S.roomBank); ROWS_BANK = S.roomBank; }
  if (!MUSIC) MUSIC = await api('/api/music');
  const c = S.config, row = c.row || {};
  const used = new Set(S.scenes.filter((s) => s.name !== S.name && (s.bank || 0) === S.bank).map((s) => s.scene));
  const baseRow = ROWS.find((r) => r.row === +c.base) || {};
  const locName = (loc) => { const rs = ROWS.filter((r) => r.location === loc).map((r) => (r.x1 || '').replace(/^X1|\.BIN$/g, '')); return rs.slice(0, 4).join(', ') + (rs.length > 4 ? ' ...' : ''); };
  const locs = [...new Set(ROWS.filter((r) => r.x1).map((r) => r.location))].sort((a, b) => a - b);
  const music = row.music !== undefined ? parseNum(row.music) : null;
  const loc = row.location !== undefined ? parseNum(row.location) : null;
  $('settings').innerHTML = `
    <label>note</label><input type="text" id="sNote" value="${esc(c.note || '')}">
    <label>scene number</label><input type="number" id="sScene" min="170" max="447" value="${c.scene}">
    <div class="hint">${used.has(+c.scene) ? '<span style="color:var(--red)">another scene uses this number</span>' : bankLabel(S.bank) + '\'s bank' + (S.bank >= 4 ? ' (its rows are its compiled scenes, from 0)' : S.bank ? ' (new scenes after its ' + ROWS.length + ' rows)' : ': 190 and up for new scenes') + '; the game warps here with go to scene ' + c.scene}</div>
    <label>${S.battle ? 'battle' : 'room'}</label><select id="sBase">${ROWS.filter((r) => r.x1 && /^X1/.test(r.x1) && /BTL/.test(r.x1) === !!S.battle).map((r) => `<option value="${r.row}" ${r.row === +c.base ? 'selected' : ''}>${r.row} · ${esc(r.x1)}${r.mpd ? ' · ' + esc(r.mpd) : ''}</option>`).join('')}</select>
    <div class="hint">the ${BANKS[S.roomBank]} ${S.battle ? 'battle' : 'room'} the scene starts from: its map, ${S.battle ? 'placement, scripts and combat scenery' : 'people and scripts'}</div>
    <label>music</label><select id="sMusic"><option value="">the room's (${baseRow.music !== undefined ? '0x' + baseRow.music.toString(16).toUpperCase() : '?'})</option>
      ${MUSIC.filter((m) => m.kind === 'music').map((m) => `<option value="${m.id}" ${m.id === music ? 'selected' : ''}>${esc(m.label)}</option>`).join('')}</select>
    <label>place</label><select id="sLoc"><option value="">the room's (location ${baseRow.location}: ${esc(locName(baseRow.location))})</option>
      ${locs.map((l) => `<option value="${l}" ${l === loc ? 'selected' : ''}>location ${l}: ${esc(locName(l))}</option>`).join('')}</select>
    <div class="hint">arriving from another place shows the place-name banner; the same place as the rooms around it shows none</div>
    ${Array.isArray(c.links) ? (S.battle ? battleExits(c) : doorRows(c)) : ''}
    ${S.battle ? '' : `<label>room's start</label><label><input type="checkbox" id="sBaseStart" ${c.base_start === false ? '' : 'checked'}> the room's own start event first</label>
    <div class="hint">a story room often plays its arrival cutscene there (each time, until its flags are set); untick to leave it out (with whatever else it sets up, such as the camera); your start event still runs</div>`}
    <label>test only</label><label><input type="checkbox" id="sTest" ${c.test ? 'checked' : ''}> only in test builds</label>
    <div class="hint">a detour into this scene (a bridging scene's) is test-only with it</div>
    <label></label><div><button id="sDelete" title="Moves the folder to WORK/editor_cache/trash and removes the detours into it">Delete this scene...</button></div>`;
  if (S.template) {                                   // a game scene: its settings to read
    for (const el of $('settings').querySelectorAll('input, select, button')) el.disabled = true;
    return;
  }
  const set = () => {
    c.note = $('sNote').value; c.scene = +$('sScene').value; c.test = $('sTest').checked;
    if ($('sBaseStart')) { if ($('sBaseStart').checked) delete c.base_start; else c.base_start = false; }
    c.row = c.row || {};
    if ($('sMusic').value === '') delete c.row.music; else c.row.music = '0x' + (+$('sMusic').value).toString(16).toUpperCase();
    if ($('sLoc').value === '') delete c.row.location; else c.row.location = +$('sLoc').value;
    if (!Object.keys(c.row).length) delete c.row;
    S.dirty = true; $('cfgOut').textContent = JSON.stringify(c, null, 2);
  };
  for (const id of ['sNote', 'sScene', 'sMusic', 'sLoc', 'sTest', 'sBaseStart']) if ($(id)) $(id).onchange = () => { set(); if (id === 'sScene') renderSettings(); };
  for (const inp of document.querySelectorAll('[data-door]')) inp.onchange = () => {
    const d = +inp.dataset.door;
    const sc = $('dS' + d).value.trim(), en = $('dE' + d).value.trim();
    const uf = $('dF' + d) ? $('dF' + d).value.trim() : '', us = $('dUS' + d) ? $('dUS' + d).value.trim() : '', ue = $('dUE' + d) ? $('dUE' + d).value.trim() : '';
    if (uf && !(parseNum(uf) > 0 && parseNum(uf) < 0xFFF)) { status('until: a flag id, 0x1-0xFFE', 'err'); return; }
    c.links = c.links.filter((l) => parseNum(l.door) !== d);
    if (uf && us !== '') c.links.push({ door: d, to: [parseNum(us), parseNum(ue || '0')], until: uf });   // the guarded word goes first
    if (sc !== '') c.links.push({ door: d, to: [parseNum(sc), parseNum(en || '0')] });
    c.links.sort((a, b) => parseNum(a.door) - parseNum(b.door));
    c.doors = [...new Set(c.links.map((l) => parseNum(l.door)))];
    S.dirty = true; $('cfgOut').textContent = JSON.stringify(c, null, 2);
  };
  $('sDelete').onclick = async () => {
    if (!confirm(`Delete scenes/${S.name}? The folder goes to the editor's trash (Work/editor_cache/trash) and detours into it are removed from campaign.json.`)) return;
    try {
      const r = await api('/api/delete/' + S.name, {});
      S.dirty = false; status(`deleted ${S.name} (in ${r.trash}; ${r.detours} detour(s) removed)`, 'ok');
      await loadScenes();
    } catch (e) { status(e.message, 'err'); }
  };
  $('sBase').onchange = async () => {
    if (!confirm('Move the scene to another room? Its actors keep their cells, which may not fit the new map.')) { $('sBase').value = c.base; return; }
    c.base = +$('sBase').value; set();
    S.base = await api(`/api/base/${S.roomBank}/${c.base}`); fillEntries();
    if (S.battle) { S.battle = await api(`/api/battle/${S.roomBank}/${c.base}`); S.selSlot = null; }
    S.map = await loadSceneMap(); await loadMapImages();
    await reparse(); fitMap(); renderSettings();
    status(`${S.battle ? 'battle' : 'room'}: ${BANKS[S.roomBank]} row ${c.base} (${S.base.x1})`);
  };
}

// a battle's exits: victory (1), defeat (2), retreat / egress (62)
function battleExits(c) {
  return `<label>exits</label><div class="dim">where the battle leads: scene and entry of this bank (a portal 0x1C0+ for another bank)</div>` +
    [[1, 'victory'], [2, 'defeat'], [62, 'retreat']].map(([d, n]) => {
      const l = (c.links || []).find((x) => parseNum(x.door) === d);
      return `<label>${n}</label><div><input id="dS${d}" data-door="${d}" type="text" style="width:90px" placeholder="scene" value="${l ? l.to[0] : ''}">
        entry <input id="dE${d}" data-door="${d}" type="number" style="width:70px" value="${l ? parseNum(l.to[1]) : ''}"></div>`;
    }).join('');
}

// a scene on a map: each exit of the map's event grid (type 1) and where it leads
function doorRows(c) {
  const g = S.map && S.map.available && S.map.grids;
  const cells = {};
  const ev = g && (g.field_event || g.event);
  if (ev) for (let z = 0; z < ev.length; z++) for (let x = 0; x < ev[z].length; x++) {
    const v = ev[z][x]; if (v >> 4 === 1) (cells[v & 15] = cells[v & 15] || []).push(`${x},${z}`);
  }
  const ids = Object.keys(cells).map(Number).sort((a, b) => a - b);
  if (!ids.length) return `<label>doors</label><div class="dim">this map has no exit cells</div>`;
  return `<label>doors</label><div class="dim">where each exit of the map leads: scene and entry (empty: nowhere); "until flag": first
    somewhere else while that flag is clear (a first visit, a cutscene on the way out)</div>` + ids.map((d) => {
    const l = (c.links || []).find((x) => parseNum(x.door) === d && !x.until), u = (c.links || []).find((x) => parseNum(x.door) === d && x.until);
    return `<label>exit ${d}</label><div><input id="dS${d}" data-door="${d}" type="number" style="width:90px" placeholder="scene" value="${l ? parseNum(l.to[0]) : ''}">
      entry <input id="dE${d}" data-door="${d}" type="number" style="width:70px" value="${l ? parseNum(l.to[1]) : ''}">
      <span class="dim">cells ${cells[d].slice(0, 3).join(' ')}${cells[d].length > 3 ? ' ...' : ''}</span><br>
      <span class="dim">until flag</span> <input id="dF${d}" data-door="${d}" type="text" style="width:64px" placeholder="0x..." value="${u ? esc(String(u.until)) : ''}">
      <span class="dim">to</span> <input id="dUS${d}" data-door="${d}" type="number" style="width:70px" placeholder="scene" value="${u ? parseNum(u.to[0]) : ''}">
      entry <input id="dUE${d}" data-door="${d}" type="number" style="width:56px" value="${u ? parseNum(u.to[1]) : ''}"></div>`;
  }).join('');
}

loadCast().catch((e) => status('cast: ' + e.message, 'err'));
loadScenes().catch((e) => status(e.message, 'err'));
