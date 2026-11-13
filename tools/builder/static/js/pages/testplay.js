// Test-play buttons for a finished image: Play (the player's emulator on the image), Jump to a battle or scene (a
// temporary test copy with the Debug menu on, and the scene list to pick from) and Check it boots (headless).
// Used by the Build tab's log and the Discs tab. The emulator is set in Settings.

import { h, clear, icon, toast } from '../dom.js';
import { api } from '../api.js';
import { go } from '../router.js';

// the buttons for the image whose .cue is CUE
export function playButtons(cue, { small = true } = {}) {
  const cls = 'btn' + (small ? ' btn-sm' : '');
  const busy = (b, on) => { b.disabled = on; };
  const note = h('span', { class: 'small muted tp-note', role: 'status' });
  const run = async (btn, fn) => {
    busy(btn, true); note.textContent = '';
    try { await fn(); } catch (e) { note.textContent = e.message; } finally { busy(btn, false); }
  };
  const start = async (jump) => {
    note.textContent = jump ? 'Making a test copy...' : '';
    const r = await api.play(cue, jump);
    if (r.needs_settings) { toast(r.message); go('settings'); note.textContent = r.message; return; }
    note.textContent = r.message + (r.ok && r.status === 'untested' ? '' : '');
    if (r.ok && jump) sceneDialog(r);
  };
  const play = h('button', { class: cls + ' btn-primary', type: 'button', title: 'Start your emulator with this image',
    onclick: e => run(e.currentTarget, () => start(false)) }, icon('play'), 'Play');
  const jump = h('button', { class: cls, type: 'button',
    title: 'Makes a temporary copy with the Debug menu on and starts it; your image is not changed',
    onclick: e => run(e.currentTarget, () => start(true)) }, icon('route'), 'Jump to a battle or scene');
  const check = h('button', { class: cls, type: 'button', title: 'Starts the image without a window and checks it reaches the title screen',
    onclick: e => run(e.currentTarget, async () => {
      note.textContent = 'Checking...';
      const r = await api.bootCheck(cue);
      note.textContent = (r.passed ? 'Boots: ' : 'Problem: ') + r.message;
      note.classList.toggle('bad', !r.passed);
    }) }, icon('checkCircle'), 'Check it boots');
  return h('span', { class: 'tp-buttons' }, play, jump, check, note);
}

// the test copy's scene list: search by name, the number to pick in the debug list
async function sceneDialog(r) {
  const data = await api.scenes(r.discs || ['S3']);
  const q = h('input', { class: 'input', type: 'search', placeholder: 'Search: "battle 14", "Barrand", "Saraband"...', 'aria-label': 'Search scenes' });
  const list = h('div', { class: 'table-wrap tp-scenes' });
  const d = h('dialog', { class: 'modal tp-dialog' },
    h('div', { class: 'mbody' },
      h('h3', null, 'Jump to a battle or scene'),
      h('p', null, 'Your emulator is starting a test copy of this image with the Debug menu on. ',
        'It lands on the title screen: there is no way to tell the game which scene to start in, so pick the number below in the game\'s own list.'),
      h('ol', { class: 'tp-steps' }, (r.how_to || data.how_to || []).map(t => h('li', null, t))),
      h('p', { class: 'small muted' }, 'The test copy is temporary: it is deleted when the builder closes or you make another. Your own image is untouched.'),
      q, list),
    h('div', { class: 'mfoot' }, h('button', { class: 'btn btn-primary', type: 'button', onclick: () => d.close() }, 'Close')));
  const draw = () => {
    const t = q.value.trim().toLowerCase();
    const rows = data.scenes.filter(s => !t || (s.label + ' ' + s.file + ' ' + s.scene + ' ' + s.hex).toLowerCase().includes(t));
    clear(list, rows.length ? h('table', { class: 'list' },
      h('thead', null, h('tr', null, h('th', null, 'Where'), h('th', null, 'Pick this number'), h('th', null, 'Scene file'))),
      h('tbody', null, rows.slice(0, 300).map(s => h('tr', null,
        h('td', null, s.label), h('td', null, h('strong', null, String(s.scene)), ' ', h('span', { class: 'muted' }, `(${s.hex})`)),
        h('td', null, h('code', null, s.file)))))) : h('p', { class: 'muted' }, 'Nothing matches.'),
      rows.length > 300 ? h('p', { class: 'small muted' }, `Showing 300 of ${rows.length}: search to narrow it.`) : null);
  };
  q.addEventListener('input', draw);
  d.addEventListener('close', () => d.remove());
  draw();
  document.body.append(d);
  d.showModal();
  q.focus();
}
