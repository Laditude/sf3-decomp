// Step 1, "Link": the template (left: tiles, the chosen one lit) and "Link your discs" (right): one path field per disc,
// the translation's patch folder, the folder the finished image goes to and the builder's work folder, each with a green
// check when it is right and a Browse button; then the language the build's text will have.

import { h, clear, icon, toast } from '../dom.js';
import { store } from '../store.js';
import { api, pick } from '../api.js';
import { textLanguage } from './common.js';

const TILE_ICON = { definitive: 'layers', enhanced: 'sliders', base: 'box', 'complete-s1': 'disc', 'complete-s2': 'disc', 'complete-s3': 'disc', 'complete-pd': 'disc' };

// the template art, read from <data folder>/art when it is there (the server lists what exists in info.art); none = plain cards
// template -> its art file (14 Nov 2026, the user: Definitive and Enhanced swapped: Definitive shows the World Book cover,
// Enhanced the Bulzome Palace painting); the big cards' vertical position per painting
const ART = { definitive: 'enhanced', enhanced: 'definitive', 'complete-pd': 'complete-pd', 'complete-s3': 'complete-s3', 'complete-s2': 'complete-s2', 'complete-s1': 'complete-s1' };
const BIG_POS = { definitive: 'center 57%', enhanced: 'center 45%' };   // keyed by art file: Bulzome Palace, World Book
const hasArt = f => !!(store.info && (store.info.art || []).includes(f));
const artUrl = f => `url("/art/${f}")`;

const EXPECT = {
  S1: 'the US release, MK-81383 version 1.001',
  S2: 'the Japanese disc, GS-9188 version 2.000',
  S3: 'the Japanese disc, GS-9203 version 1.001',
  PD: 'the Japanese disc, 6106979 version 1.000',
};

export function mountLink(page) {
  const left = h('section', { class: 'panel wiz-left', 'aria-labelledby': 'link-h-tpl' });
  const right = h('section', { class: 'panel wiz-right', 'aria-labelledby': 'link-h-disc' });
  page.append(h('div', { class: 'wiz-cols link-cols' }, left, right));

  // one painting (link-bg) spans both panels as if it covered their combined rectangle (cover, centred), sepia, faded by the
  // CSS overlay; the gap between the panels shows the page. Each panel gets its own size and offset, kept right on resize.
  let art = null; // { url, w, h } once loaded; null = no art
  let artFor = null;
  function loadArt() {
    const f = 'link-bg.webp';
    if (!hasArt(f) || artFor === f) return;
    artFor = f;
    const img = new Image();
    img.onload = () => {
      let url = '/art/' + f;
      try { // the sepia is baked into a copy so the panels' own backgrounds stay plain layers (they scroll nothing)
        const c = document.createElement('canvas'); c.width = img.naturalWidth; c.height = img.naturalHeight;
        const g = c.getContext('2d'); g.filter = 'sepia(1)'; g.drawImage(img, 0, 0);
        if (g.filter === 'sepia(1)') url = c.toDataURL('image/jpeg', 0.9);
      } catch (e) { /* plain picture */ }
      art = { url, w: img.naturalWidth, h: img.naturalHeight };
      sharedArt();
    };
    img.onerror = () => { art = null; sharedArt(); };
    img.src = '/art/' + f;
  }
  function sharedArt() {
    loadArt();
    for (const p of [left, right]) p.classList.toggle('has-bg', !!art);
    if (!art) { for (const p of [left, right]) for (const v of ['--panel-art', '--art-size', '--art-pos']) p.style.removeProperty(v); return; }
    const l = left.getBoundingClientRect(), r = right.getBoundingClientRect();
    const x0 = Math.min(l.left, r.left), y0 = Math.min(l.top, r.top), x1 = Math.max(l.right, r.right), y1 = Math.max(l.bottom, r.bottom);
    const W = x1 - x0, H = y1 - y0;
    if (W < 2 || H < 2) return;
    const k = Math.max(W / art.w, H / art.h), w = art.w * k, hh = art.h * k;
    const ox = x0 + (W - w) / 2, oy = y0 + (H - hh) / 2;
    for (const [p, b] of [[left, l], [right, r]]) {
      p.style.setProperty('--panel-art', `url("${art.url}")`);
      p.style.setProperty('--art-size', `${w.toFixed(1)}px ${hh.toFixed(1)}px`);
      p.style.setProperty('--art-pos', `${(ox - b.left - p.clientLeft).toFixed(1)}px ${(oy - b.top - p.clientTop).toFixed(1)}px`);
    }
  }
  if (window.ResizeObserver) { const ro = new ResizeObserver(() => sharedArt()); ro.observe(page); ro.observe(left); ro.observe(right); }
  window.addEventListener('resize', () => sharedArt());

  function render() {
    if (!store.catalog) return;
    const focus = document.activeElement && document.activeElement.dataset && document.activeElement.dataset.k;
    clear(left, templatePanel());
    clear(right, folderPanel());
    sharedArt();
    if (focus) { const f = page.querySelector(`[data-k="${CSS.escape(focus)}"]`); if (f) f.focus(); }
    requestAnimationFrame(() => page.querySelectorAll('.lf-input input').forEach(i => { if (document.activeElement !== i) i.scrollLeft = i.scrollWidth; }));
  }

  // ---- left: the templates
  function templatePanel() {
    // Definitive and Enhanced: the top row, two columns wide each; the Complete ones below, one column each (14 Nov 2026)
    const BIG = new Set(['definitive', 'enhanced']);
    const all = store.templates().filter(m => !m.developer || store.showDeveloper());
    const tiles = all.filter(m => BIG.has(m.id)).concat(all.filter(m => !BIG.has(m.id)));
    const cur = store.templateItem();
    const choose = (m) => { store.setTemplate(m.id); render(); };
    const grid = h('div', { class: 'tiles', role: 'radiogroup', 'aria-label': 'Template' }, tiles.map(m => {
      const big = BIG.has(m.id);
      const file = ART[m.id] ? ART[m.id] + (big ? '.webp' : '_card.webp') : null;
      const art = file && hasArt(file) ? file : (ART[m.id] && hasArt(ART[m.id] + '_card.webp') ? ART[m.id] + '_card.webp' : null);
      return h('button', {
      class: 'tile' + (big ? ' big' : '') + (m.id === store.template ? ' on' : '') + (art ? ' has-art' : ''), style: art ? Object.assign({ backgroundImage: artUrl(art) }, big && BIG_POS[ART[m.id]] ? { backgroundPosition: BIG_POS[ART[m.id]] } : {}) : null, type: 'button', role: 'radio', 'aria-checked': String(m.id === store.template),
      tabindex: m.id === store.template ? '0' : '-1', dataset: { k: 't:' + m.id }, title: m.summary || '',
      onclick: () => choose(m),
      onkeydown: e => {
        const i = tiles.indexOf(m);
        const step = { ArrowRight: 1, ArrowDown: 2, ArrowLeft: -1, ArrowUp: -2 }[e.key];
        if (!step) return;
        const n = tiles[i + step];
        if (n) { e.preventDefault(); choose(n); requestAnimationFrame(() => { const t = page.querySelector(`[data-k="t:${CSS.escape(n.id)}"]`); if (t) t.focus(); }); }
      },
    }, art ? null : icon(TILE_ICON[m.id] || 'layers', 'tile-icon'), h('span', { class: 'tile-name' }, m.name),
      m.status === 'planned' ? h('span', { class: 'tile-tag' }, 'Planned') : null,
      m.developer ? h('span', { class: 'tile-tag dev' }, 'Developer') : null);
    }));
    const need = cur ? (cur.discs || []).map(s => store.catalog.slots[s]) : [];
    return [
      h('h3', { class: 'gold', id: 'link-h-tpl' }, 'Select a template'),
      grid,
      cur ? h('div', { class: 'tpl-note' },
        h('p', null, cur.summary),
        need.length ? h('p', { class: 'small muted' }, 'Needs: ', need.join(', '), '.') : null,
        cur.status === 'planned' ? h('p', { class: 'small planned-note' }, icon('info'), ' Planned: you can plan with it, but it can\'t be built yet.') : null) : null,
    ];
  }

  // ---- right: the folders
  function field({ key, label, tag, value, placeholder, mark, detail, onSet, browse, readonly, button }) {
    const inp = h('input', { class: 'input mono', value: value || '', placeholder, readonly: readonly || undefined, dataset: { k: key },
      'aria-label': label, onchange: e => onSet && onSet(e.target.value.trim()) });
    const m = { ok: ['checkCircle', 'Right'], bad: ['xCircle', 'Problem'], warn: ['alert', 'Check this'], none: ['dots', 'Not set'] }[mark || 'none'];
    return h('div', { class: 'lf' },
      h('div', { class: 'lf-label' }, h('span', null, label), tag),
      h('div', { class: 'lf-row' },
        h('div', { class: 'lf-input ' + (mark || 'none') }, h('span', { class: 'lf-mark', title: m[1] }, icon(m[0]), h('span', { class: 'sr' }, m[1])), inp),
        button || h('button', { class: 'btn', type: 'button', dataset: { k: key + ':b' }, 'aria-label': `Browse for ${label}`, onclick: async () => {
          try { const p = await pick(browse.kind, inp.value, browse.title); if (p) onSet(p); } catch (e) { toast(e.message); }
        } }, 'Browse')),
      detail ? h('div', { class: 'lf-detail ' + (mark === 'bad' ? 'bad' : mark === 'warn' ? 'warn' : '') }, detail) : null);
  }

  function discField(slot) {
    const d = store.discs && store.discs.discs[slot];
    const t = store.templateItem();
    const needed = t && (t.discs || []).includes(slot);
    let mark = 'none', detail = '';
    if (d) {
      const set = d.path && d.path !== '.';
      const wrong = d.state === 'ok' && d.slot !== slot;
      if (wrong) { mark = 'bad'; detail = `This is ${store.catalog.slots[d.slot]}, not ${store.catalog.slots[slot]}.`; }
      else if (d.state === 'ok') { mark = 'ok'; detail = d.summary; }
      else if (d.state === 'other-version') { mark = 'warn'; detail = d.message || d.summary; }
      else if (!set) { mark = 'none'; detail = `Either the original disc (${EXPECT[slot]}) or the translation's English image of it.`; }
      else { mark = 'bad'; detail = d.message || d.summary || 'Not found.'; }
    }
    return field({
      key: 'disc:' + slot, label: store.catalog.slots[slot], placeholder: 'Path to the .cue, .bin or .iso',
      tag: needed ? h('span', { class: 'badge accent' }, `Needed by ${t.name}`) : h('span', { class: 'badge' }, `Not used by ${t ? t.name : 'this template'}`),
      value: d && d.path && d.path !== '.' ? d.path : '', mark, detail,
      onSet: async p => { try { const r = await store.setDisc(slot, p); if (r.state !== 'ok') toast(`${store.catalog.slots[slot]}: ${r.message || r.summary}`); } catch (e) { toast(e.message); } },
      browse: { kind: 'disc', title: `Choose your ${store.catalog.slots[slot]} disc image` },
    });
  }

  function patchField() {
    const p = store.discs && store.discs.patch;
    const set = p && p.path && p.path !== '.';
    const f = field({
      key: 'patch', label: 'Translation patch folder', placeholder: "The patcher's Patches folder",
      tag: h('span', { class: 'badge' }, p && p.state === 'ok' ? 'Linked' : 'Not linked'),
      value: set ? p.path : '', mark: !p ? 'none' : p.state === 'ok' ? 'ok' : set ? 'bad' : 'none',
      detail: !p ? '' : p.state === 'ok' ? `English text and the engine changes it needs (${p.items.length} patch items found). Nothing else from the patcher is used.` :
        set ? (p.message || 'Not found.') : 'English text and the engine changes it needs. Your own download from the SF3 Translation Project: the builder never supplies it.',
      onSet: async x => { try { await store.setPatch(x); } catch (e) { toast(e.message); } },
      browse: { kind: 'folder', title: "Choose the translation's Patches folder" },
    });
    // the translation's Option "Voice language priority", saved like any mod Option; only when the folder is linked (the entry is in the plan then)
    const tr = store.item('translation');
    const vs = tr && (tr.settings || []).find(x => x.id === 'voice_language');
    if (vs && p && p.state === 'ok') {
      const cur = ((store.modSettings.translation || {}).voice_language) || vs.default;
      f.append(h('div', { class: 'lf-voice', role: 'radiogroup', 'aria-label': vs.label, style: { display: 'flex', gap: '14px', flexWrap: 'wrap', alignItems: 'center', marginTop: '6px' } },
        h('span', { class: 'small' }, vs.label + ':'),
        vs.choices.map(c => h('label', { class: 'check' },
          h('input', { type: 'radio', name: 'voice-language', checked: cur === c.value, dataset: { k: 'voice:' + c.value }, onchange: () => store.setSetting('translation', 'voice_language', c.value) }), c.label))),
        h('div', { class: 'lf-detail' }, 'The chosen language is used; a clip missing in it falls back to the other. Used when voice handling is built.'));
    }
    return f;
  }

  function outputField() {
    const s = store.settings || {};
    const plan = store.currentPlan();
    return field({
      key: 'output', label: 'Output folder', placeholder: 'Where the finished disc image goes',
      value: s.output_dir || '', mark: s.output_dir ? 'ok' : 'bad',
      detail: plan && plan.output_name ? `The image is named "${plan.output_name}" (a .cue and its .bin tracks).` : 'The finished .cue and .bin tracks go here.',
      onSet: x => store.saveSettings({ output_dir: x }),
      browse: { kind: 'folder', title: 'Where should the builder save the disc image?' },
    });
  }

  function workField() {
    return field({
      key: 'work', label: 'Work folder', value: store.info.data_dir || '', mark: store.info.data_dir ? 'ok' : 'none', readonly: true,
      detail: "The builder's own files: your settings, your mods and the cache of what it has already rebuilt. Where it lives depends on how the builder was started, so it is shown, not changed here.",
      button: h('button', { class: 'btn', type: 'button', 'aria-label': 'Show the work folder', onclick: () => api.reveal(store.info.data_dir) }, 'Show'),
    });
  }

  function folderPanel() {
    const lang = textLanguage();
    return [
      h('h3', { class: 'gold', id: 'link-h-disc' }, 'Link your discs'),
      h('p', { class: 'small muted lead-s' }, 'The builder reads the game from your own discs; nothing from Sega comes with it. Each slot takes the original disc or the translation\'s English image of it. ',
        h('a', { href: '#discs' }, 'Look for discs in a folder')),
      ['S1', 'S2', 'S3', 'PD'].map(discField),
      patchField(),
      h('hr', { class: 'wiz-rule' }),
      h('h3', { class: 'gold' }, 'Folders'),
      outputField(),
      workField(),
      h('hr', { class: 'wiz-rule' }),
      h('h3', { class: 'gold' }, 'Text language'),
      h('div', { class: 'lang-row' },
        h('span', { class: 'lang-flag ' + lang.code.toLowerCase(), 'aria-hidden': 'true' }, lang.code),
        h('div', null, h('b', null, lang.label), h('div', { class: 'small muted' }, lang.note))),
    ];
  }

  ['catalog', 'discs', 'plan', 'selection'].forEach(ev => store.on(ev, render));
  // turning developer items off while a developer template is chosen moves to the first ordinary template
  store.on('developer', () => {
    const p = store.templateItem();
    if (p && p.developer && !store.showDeveloper()) { const next = store.templates().find(x => !x.developer); if (next) store.setTemplate(next.id); }
    render();
  });
  render();
  return { onShow: render };
}
