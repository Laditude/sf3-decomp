// The log pane under the Build tab: the running build's steps and its tools' output, as they come.

import { h, clear, icon, toast, pref } from '../dom.js';
import { store } from '../store.js';
import { api } from '../api.js';
import { playButtons } from '../pages/testplay.js';
import { t } from '../wording.js';
import { isPC, sectionShown } from '../platform.js';

let lines = [], jobId = null, timer = null;

export function mountLog(pane) {
  const status = h('span', { class: 'log-status' });
  const stop = h('button', { class: 'btn btn-sm btn-danger', type: 'button', hidden: true, onclick: async () => { await api.cancel(); } }, icon('stop'), t('ui.log.stop'));
  const open = h('button', { class: 'btn btn-sm', type: 'button', hidden: true, onclick: () => {
    const r = store.job && store.job.result; api.reveal(r && (r.image || r.folder));
  } }, icon('folderOpen'), t('ui.log.show_the_image'));
  const copy = h('button', { class: 'btn btn-sm btn-ghost', type: 'button', title: t('ui.log.copy_the_log'), onclick: async () => {
    try { await navigator.clipboard.writeText(lines.map(l => `${l[0]}\t${l[2]}`).join('\n')); toast(t('ui.log.log_copied')); }
    catch (e) { toast(t('ui.log.copying_isn_t_allowed_here_select')); }
  } }, icon('copy'), t('ui.log.copy'));
  const fold = h('button', { class: 'icon-btn', type: 'button', title: t('ui.log.show_or_hide_the_log') }, icon('caret'));
  const body = h('div', { class: 'log-body', role: 'log', 'aria-live': 'polite' });
  // the tools' own lines (their words, for reporting problems) are hidden unless asked for
  const raw = h('input', { type: 'checkbox', checked: pref.get('logRaw', false), onchange: e => {
    body.classList.toggle('hide-out', !e.target.checked); pref.set('logRaw', e.target.checked);
  } });
  body.classList.toggle('hide-out', !raw.checked);
  const playBox = h('div', { class: 'log-play', hidden: true });
  pane.append(h('div', { class: 'log-head' }, h('h4', { 'data-t': 'ui.common.build_log' }, t('ui.common.build_log')), status, h('span', { class: 'spacer' }),
    h('label', { class: 'check small', title: t('ui.log.the_build_tools_own_messages_for') }, raw, t('ui.log.tool_output')),
    stop, open, copy, fold), playBox, body);

  const setOpen = o => {
    pane.classList.toggle('collapsed', !o);
    fold.firstChild.style.transform = o ? 'rotate(90deg)' : 'rotate(-90deg)';
    pref.set('logOpen', o);
  };
  fold.addEventListener('click', () => setOpen(pane.classList.contains('collapsed')));
  setOpen(pref.get('logOpen', true));
  store.on('logopen', () => setOpen(true));

  function render(job) {
    const j = job || store.job;
    stop.hidden = !(j && j.status === 'running');
    open.hidden = !(j && j.status === 'done' && j.result && (j.result.image || j.result.folder));
    const img = j && j.status === 'done' && j.result && j.result.image;
    const playable = img && !isPC() && sectionShown('play');       // PC: no emulator play buttons
    if (playable && playBox.dataset.image !== img) { playBox.dataset.image = img; clear(playBox, playButtons(img)); }
    playBox.hidden = !playable;
    if (!img) delete playBox.dataset.image;
    if (!j) {
      status.textContent = '';
      body.classList.remove('failed');
      clear(body, h('div', { class: 'log-empty' }, t('ui.log.nothing_built_yet_in_this_session')));
      return;
    }
    body.classList.toggle('failed', j.status === 'failed');            // (the tools' last lines show: builder.css .failed)
    const mins = Math.floor(j.elapsed / 60), secs = String(j.elapsed % 60).padStart(2, '0');
    status.replaceChildren(...(j.status === 'running' ? [h('span', { class: 'spinner' }), ` ${j.title}: ${mins}:${secs}`] :
      [t('ui.log.title_status_after_minutes_seconds', { title: j.title, status: { done: t('ui.log.finished'), failed: t('ui.log.failed'), cancelled: t('ui.log.stopped') }[j.status] || j.status, minutes: mins, seconds: secs })]));
  }

  function append(newLines) {
    const near = body.scrollHeight - body.scrollTop - body.clientHeight < 40;
    if (body.querySelector('.log-empty')) clear(body);
    for (const [t, kind, text] of newLines) {
      body.append(h('div', { class: 'log-line k-' + kind }, h('span', { class: 't' }, fmtT(t)), text));
    }
    if (near) body.scrollTop = body.scrollHeight;
  }

  store.on('job', job => render(job));
  store.on('platform', () => render());
  store.on('joblines', append);
  store.on('jobreset', () => clear(body));
  render();
  if (store.job) { lines = []; jobId = null; watchJob(false); }
}

const fmtT = t => { const m = Math.floor(t / 60), s = Math.floor(t % 60); return `${m}:${String(s).padStart(2, '0')}`; };

// follows the current job until it ends; OPEN shows the log pane
export function watchJob(open) {
  if (open) store.emit('logopen');
  clearTimeout(timer);
  const tick = async () => {
    try {
      const j = await api.job(jobId === (store.job && store.job.id) ? lines.length : 0);
      if (!j || j.status === 'none') return;
      if (j.id !== jobId) { jobId = j.id; lines = []; store.emit('jobreset'); }
      if (j.lines.length) { lines.push(...j.lines); store.emit('joblines', j.lines); }
      store.job = j;
      store.emit('job', j);
      if (j.status === 'running') timer = setTimeout(tick, 700);
      else if (j.status === 'done') { store.refreshPlan(true); }
    } catch (e) { timer = setTimeout(tick, 2000); }
  };
  tick();
}
