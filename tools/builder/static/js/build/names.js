// The Rename characters window (Core > Framework, 1 Dec 2026; since 10 Dec 2026 also the Characters tab, pages/characters.js): a list of the playable characters of the scenarios the build holds, each with
// its current name and a field for a new one. What fits is shown first (the limits come from the player's linked Scenario 3 image: its
// font and its own names), the count and the width live while typing, and a name that breaks a limit is refused with the reason beside the
// field (it is not kept). The names go into the item's setting "names" ({character id: name}), so they are saved with the choice, shown
// in the build record, and give the same disc on a rebuild. A name left as it is, or emptied, is not stored.

import { h, clear, icon } from '../dom.js';
import { store } from '../store.js';
import { api } from '../api.js';
import { t } from '../wording.js';

const ITEM = 'rename-characters';

// the characters of a typed name with their widths, or the reason it can't be used (the server checks the same again)
export function check(text, lim, current) {
  const s = text.replace(/^ +| +$/g, '');
  if (!s) return { empty: true };
  const w = lim.widths, out = [];                  // out: [{c: the character or {XX}, w: its width}]
  let i = 0;
  while (i < s.length) {
    const m = /^\{([0-9A-Fa-f]{2})\}/.exec(s.slice(i));
    if (m) {
      const code = m[1].toUpperCase(), cw = lim.codes[code];
      if (cw === undefined) return { error: t('msg.rename.no_glyph', { char: m[0] }) };
      out.push({ c: m[0], w: cw, mark: code === 'DE' || code === 'DF' }); i += m[0].length; continue;
    }
    const ch = s[i];
    if (!(ch in w)) return { error: t('msg.rename.cannot_type', { char: ch }) };
    out.push({ c: ch, w: w[ch], mark: ch === 'ﾞ' || ch === 'ﾟ' }); i++;
  }
  const px = out.reduce((a, x) => a + (x.mark ? 0 : x.w), 0);          // a mark (dakuten) sits over the letter before: no advance
  const letters = out.filter(x => !x.mark).length;
  const r = { chars: out.length, px, same: s === current };
  if (out[0].mark) r.error = t('msg.rename.mark_first');
  else if (out.length > lim.record_max) r.error = t('msg.rename.too_long', { chars: out.length, max: lim.record_max });
  else if (px > lim.max_px) r.error = t('msg.rename.too_wide', { px, max: lim.max_px, chars: letters });
  return r;
}

export function namesSummary(m) {
  const names = ((store.modSettings[m.id] || {}).names) || {};
  const n = Object.keys(names).length;
  return n ? t('ui.rename.summary_count', { count: n }) : t('ui.rename.summary_none');
}

// the control in the item's Options: what is set and the button that opens the window
export function namesControl(m, s) {
  const line = h('span', { class: 'muted small' }, namesSummary(m));
  const btn = h('button', { class: 'btn', type: 'button', onclick: async () => { await openNames(m, s); line.textContent = namesSummary(m); } },
    icon('edit'), t('ui.rename.open'));
  return h('div', { class: 'row' }, btn, line);
}

export async function openNames(m, s) {
  const d = h('dialog', { class: 'modal names' });
  const body = h('div', { class: 'mbody names-body' }, h('h3', null, t('ui.rename.title')), h('p', null, t('ui.rename.loading')));
  const foot = h('div', { class: 'mfoot' },
    h('button', { class: 'btn btn-primary', type: 'button', onclick: () => d.close() }, t('ui.rename.done')));
  d.append(body, foot);
  d.addEventListener('close', () => d.remove());
  d.addEventListener('cancel', () => d.close());
  document.body.append(d);
  d.showModal();
  await renderNames(body, m, s);
}

// (10 Dec 2026, notes row 6) the editor itself, drawn into BODY: the window above uses it, and so does the Characters tab
// (pages/characters.js; TAB: true: the item is switched on by the plan once a name is set, so no "item is off" note)
export async function renderNames(body, m, s, tab) {
  let data;
  try { data = await api.rename(store.selection()); } catch (e) { data = { ok: false, why: e.message }; }
  if (!data.ok) {
    clear(body, h('h3', null, t('ui.rename.title')), h('div', { class: 'callout bad' }, icon('alert'), h('div', null, data.why || t('ui.rename.unavailable'))));
    return;
  }
  const lim = data.limits;
  const names = Object.assign({}, ((store.modSettings[m.id] || {}).names) || {});
  const save = () => store.setSetting(m.id, s.id, Object.assign({}, names));
  const on = () => !!tab || !!(store.plan && (store.plan.on || []).includes(m.id));
  const rows = [], cells = new Map();
  const count = h('span', { class: 'muted small' });
  const offNote = h('div', { class: 'callout warn' }, icon('alert'), h('div', null, t('ui.rename.item_off')));
  const refresh = () => {
    const n = Object.keys(names).length;
    count.textContent = n ? t('ui.rename.count_changed', { count: n }) : t('ui.rename.count_none');
    offNote.hidden = on();
  };

  function row(r) {
    const cur = r.name;
    const msg = h('span', { class: 'rn-msg small' });
    const meter = h('span', { class: 'rn-meter small muted' });
    const input = h('input', { class: 'input rn-input', type: 'text', value: names[r.id] || '', placeholder: cur, spellcheck: 'false', autocomplete: 'off',
      'aria-label': t('ui.rename.new_name_for', { name: cur }), maxlength: 40 });
    const tr = h('tr', { dataset: { id: r.id } },
      h('td', { class: 'rn-id mono' }, String(r.id)),
      h('td', { class: 'rn-cur' }, cur, r.hero ? h('span', { class: 'tag hero' }, t('ui.rename.hero')) : null),
      h('td', { class: 'rn-new' }, input, h('div', { class: 'rn-line' }, meter, msg)),
      h('td', { class: 'rn-sc' }, r.scenarios.map(x => h('span', { class: 'tag' }, x))));
    const show = () => {
      const v = check(input.value, lim, cur);
      tr.classList.remove('bad', 'changed');
      msg.textContent = ''; msg.className = 'rn-msg small';
      if (v.empty) { delete names[r.id]; meter.textContent = t('ui.rename.meter_now', { chars: [...cur].length, px: r.px, pxmax: lim.max_px }); }
      else if (v.error) {
        tr.classList.add('bad'); delete names[r.id];
        meter.textContent = v.chars === undefined ? '' : t('ui.rename.meter', { chars: v.chars, max: lim.record_max, px: v.px, pxmax: lim.max_px });
        msg.textContent = v.error + ' ' + t('ui.rename.not_kept'); msg.classList.add('bad');
      } else {
        meter.textContent = t('ui.rename.meter', { chars: v.chars, max: lim.record_max, px: v.px, pxmax: lim.max_px });
        if (v.same) { delete names[r.id]; msg.textContent = t('ui.rename.same'); }
        else { names[r.id] = input.value.replace(/^ +| +$/g, ''); tr.classList.add('changed'); msg.textContent = t('ui.rename.will_be_named'); msg.classList.add('ok'); }
      }
    };
    input.addEventListener('input', () => { show(); save(); refresh(); });
    show();
    cells.set(r.id, { input, show });
    rows.push({ r, tr });
    return tr;
  }

  const q = h('input', { class: 'input', type: 'search', placeholder: t('ui.rename.filter'), 'aria-label': t('ui.rename.filter') });
  const tbody = h('tbody', null, data.rows.map(row));
  q.addEventListener('input', () => {
    const f = q.value.trim().toLowerCase();
    for (const { r, tr } of rows) tr.hidden = !!f && !(r.name.toLowerCase().includes(f) || String(r.id) === f || (names[r.id] || '').toLowerCase().includes(f));
  });
  const reset = h('button', { class: 'btn', type: 'button', onclick: () => {
    for (const k of Object.keys(names)) delete names[k];
    for (const { input, show } of cells.values()) { input.value = ''; show(); }
    save(); refresh();
  } }, icon('refresh'), t('ui.rename.reset'));

  const limitRows = [
    [t('ui.rename.limit_record_h'), t('ui.rename.limit_record', { max: lim.record_max })],
    [t('ui.rename.limit_windows_h'), t('ui.rename.limit_windows', { px: lim.max_px, widest: lim.widest.join(', ') })],
    [t('ui.rename.limit_entry_h'), t('ui.rename.limit_entry', { typed: lim.entry_typed })],
    [t('ui.rename.limit_font_h'), t('ui.rename.limit_font')],
  ];
  const chars = h('div', { class: 'rn-chars mono' }, Object.keys(lim.widths).filter(c => c !== ' ').join(' '));
  clear(body,
    h('h3', null, t('ui.rename.title')),
    h('p', { class: 'lead' }, t('ui.rename.intro', { scenarios: data.scenarios.join(', ') })),
    offNote,
    h('div', { class: 'rn-limits' }, h('h4', { class: 'gold' }, t('ui.rename.limits')),
      h('dl', { class: 'kv' }, limitRows.map(([k, v]) => [h('dt', null, k), h('dd', null, v)])),
      h('details', { class: 'rn-font' }, h('summary', null, t('ui.rename.show_characters')), chars)),
    h('div', { class: 'rn-tools row' }, h('div', { class: 'search grow' }, q), count, reset),
    h('div', { class: 'rn-wrap' }, h('table', { class: 'list rn-table' },
      h('thead', null, h('tr', null, h('th', null, t('ui.rename.col_id')), h('th', null, t('ui.rename.col_now')), h('th', null, t('ui.rename.col_new')), h('th', null, t('ui.rename.col_in')))),
      tbody)),
    h('p', { class: 'small muted' }, t('ui.rename.footnote')));
  refresh();
}
