// Step 1, "Link": the template (left: tiles, the chosen one lit) and "Link your discs" (right): one path field per disc,
// the translation's patch folder, the folder the finished image goes to and the builder's work folder, each with a green
// check when it is right and a Browse button; then the language the build's text will have.

import { h, clear, icon, toast } from '../dom.js';
import { store } from '../store.js';
import { api, pick } from '../api.js';
import { textLanguage } from './common.js';
import { t } from '../wording.js';
import { isPC } from '../platform.js';
import { point } from '../pcpoints.js';

const TILE_ICON = { 'base-edition': 'box', definitive: 'layers', enhanced: 'sliders', base: 'box' };

// the template art, read from <data folder>/art when it is there (the server lists what exists in info.art); none = plain cards
// (10 Dec 2026, the owner) Base: a crop of its own painting (base_card.webp, weighted to the right: the flying ship and the waterfall),
// Definitive: Synbios, Medion and Julian (definitive_card.webp), Enhanced: the cast collage that is also the Synchronology banner
// (enhanced_card.webp). A standalone shows its scenario's art (definitive-s1_card.webp ...) whichever edition it belongs to. The cards are
// the portrait crops (make_crops.py, in the art folder: art is never in git).
// (15 Nov 2026: the Complete templates became Definitive Edition: Scenario One ... Premium Disc, and their art files were
// renamed with them: definitive-s1.webp ... definitive-pd.webp; the old complete-*.webp names still work when they are what's there)
// the text under the cards for a PC card: its own wording, by template (the Saturn text is the catalog's summary)
const pcText = id => ({ definitive: 'definitive', enhanced: 'enhanced', 'base-edition': 'base' })[id] ? t('template.' + ({ definitive: 'definitive', enhanced: 'enhanced', 'base-edition': 'base' })[id] + '.pc_description') : '';
const EDITION_ART = { 'base-edition': 'base', definitive: 'definitive', enhanced: 'enhanced' };
const artKey = id => EDITION_ART[id] || id.replace(/^(base-edition|enhanced)-/, 'definitive-');
const OLD_ART = f => f.replace(/^definitive-(s1|s2|s3|pd)/, 'complete-$1');
const hasArt = f => !!(store.info && (store.info.art || []).includes(f));
const findArt = f => hasArt(f) ? f : (hasArt(OLD_ART(f)) ? OLD_ART(f) : null);   // the file named, else its old complete-* name
const artUrl = f => `url("/art/${f}")`;

const EXPECT = {
  S1: t('ui.common.the_us_release_mk_81383_version'),
  S2: t('ui.common.the_japanese_disc_gs_9188_version'),
  S3: t('ui.common.the_japanese_disc_gs_9203_version'),
  PD: t('ui.common.the_japanese_disc_6106979_version_1'),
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
  // (10 Dec 2026, the owner) Saturn: three edition cards, Base | Definitive | Enhanced. (11 Dec 2026, the owner) Clicking one moves it to the left
  // and fills the two columns on its right with that edition's four single-scenario discs (S1 S2 over S3 PD), faded until one is chosen or
  // pointed at (builder.css .tiles-ed.open .tile.sc); clicking the chosen edition again goes back to the three cards. PC: Definitive and Enhanced only. `opened` = the edition whose standalones show (a page choice, not saved: a saved
  // standalone opens its edition when the page loads)
  let opened = null;
  const EDITIONS = ['base-edition', 'definitive', 'enhanced'];
  const standaloneOf = m => m.standalone_of || null;
  function templatePanel() {
    const all = store.templates().filter(m => !m.developer || store.showDeveloper());
    const cur = store.templateItem();
    if (cur && standaloneOf(cur) && store.platform === 'saturn' && opened === null) opened = standaloneOf(cur);
    const editions = EDITIONS.map(id => all.find(m => m.id === id)).filter(Boolean);
    const choose = (m, platform) => { store.setTemplate(m.id, platform); render(); };
    const tileArt = m => { const f = findArt(artKey(m.id) + '_card.webp'); return f; };
    const tile = (m, platform, o) => {
      const on = m.id === store.template && store.platform === platform;
      const art = tileArt(m);
      const style = Object.assign(art ? { backgroundImage: artUrl(art) } : {}, o.style || {});
      return h('button', {
        class: 'tile' + (o.big ? ' big' : ' sc') + (on ? ' on' : '') + (o.chosen && !on ? ' chosen' : '') + (art ? ' has-art' : ''), style, type: 'button', role: 'radio', 'aria-checked': String(on),
        tabindex: on || o.chosen || (o.first && store.platform !== platform) ? '0' : '-1', dataset: { k: 't:' + platform + ':' + m.id }, title: o.title || (platform === 'pc' && pcText(m.id)) || m.summary || '',
        onclick: o.onclick || (() => choose(m, platform)),
        onkeydown: e => {
          const step = { ArrowRight: 1, ArrowDown: 1, ArrowLeft: -1, ArrowUp: -1 }[e.key];
          if (!step) return;
          const row = [...e.currentTarget.parentElement.querySelectorAll('.tile')], i = row.indexOf(e.currentTarget), n = row[i + step];
          if (n) { e.preventDefault(); n.focus(); }
        },
      }, art ? null : icon(TILE_ICON[m.id] || (m.standalone_of ? 'disc' : 'layers'), 'tile-icon'), h('span', { class: 'tile-name' }, m.name),
        m.status === 'planned' && !o.big ? h('span', { class: 'tile-tag' }, t('ui.common.planned')) : null,
        m.developer ? h('span', { class: 'tile-tag dev' }, t('ui.link.developer')) : null);
    };
    const section = (platform, title, body, hint) => {
      const lit = store.platform === platform;
      return h('div', { class: 'tpl-sec' + (lit ? ' lit' : ''), dataset: { platform } }, h('h4', { class: 'tpl-sec-h' }, title), body, hint ? h('p', { class: 'small muted tpl-hint' }, hint) : null);
    };
    // Saturn
    let satBody;
    const open = opened && store.platform === 'saturn' ? editions.find(m => m.id === opened) : null;
    if (!open) {
      satBody = h('div', { class: 'tiles tiles-ed', role: 'radiogroup', 'aria-label': t('ui.link.saturn') },
        editions.map((m, i) => tile(m, 'saturn', { big: true, first: i === 0, onclick: () => { opened = m.id; choose(m, 'saturn'); } })));
    } else {
      const col = 1, others = [2, 3];                                    // the chosen edition on the left; its discs two by two on its right
      const subs = all.filter(m => standaloneOf(m) === open.id);
      satBody = h('div', { class: 'tiles tiles-ed open', role: 'radiogroup', 'aria-label': open.name },
        tile(open, 'saturn', { big: true, chosen: true, title: t('ui.link.back_to_editions'), style: { gridColumn: String(col), gridRow: '1 / span 2' },
          onclick: () => { opened = null; choose(open, 'saturn'); } }),
        subs.map((m, i) => tile(m, 'saturn', { style: { gridColumn: String(others[i % 2]), gridRow: String(Math.floor(i / 2) + 1) } })));
    }
    const devs = all.filter(m => m.developer);
    const satDev = devs.length ? h('div', { class: 'tiles tiles-dev', role: 'radiogroup', 'aria-label': t('ui.link.developer') }, devs.map(m => tile(m, 'saturn', { big: false }))) : null;
    const pcTiles = editions.filter(m => store.pcOffered(m.id));
    const pcPd = !!cur && store.platform === 'pc' && (cur.discs || []).includes('PD');   // on PC the Premium Disc is optional: the install adds its scenario when it is linked (PC Native, 11 Dec)
    const need = cur ? (cur.discs || []).filter(s => !(pcPd && s === 'PD')).map(s => store.catalog.slots[s]) : [];
    return [
      h('h3', { class: 'gold', id: 'link-h-tpl' }, t('ui.link.select_a_template')),
      section('saturn', t('ui.link.saturn'), [satBody, satDev], open ? t('ui.link.back_to_editions_hint') : null),
      section('pc', t('ui.link.pc'), h('div', { class: 'tiles tiles-pc', role: 'radiogroup', 'aria-label': t('ui.link.pc') }, pcTiles.map((m, i) => tile(m, 'pc', { big: true, first: i === 0 })))),
      cur ? h('div', { class: 'tpl-note' },
        h('p', null, store.platform === 'pc' && pcText(cur.id) ? pcText(cur.id) : cur.summary),
        need.length ? h('p', { class: 'small muted' }, (t('ui.link.needs') + ' '), need.join(', '), '.') : null,
        pcPd ? h('p', { class: 'small muted' }, t('ui.link.pd_optional_pc')) : null,
        cur.status === 'planned' ? h('p', { class: 'small planned-note' }, icon('info'), (' ' + t('ui.link.planned_you_can_plan_with_it'))) : null) : null,
    ];
  }

  // ---- right: the folders
  function field({ key, label, tag, value, placeholder, mark, detail, onSet, browse, readonly, button, inlineDetail, pcDetail }) {
    const inp = h('input', { class: 'input mono', value: value || '', placeholder, readonly: readonly || undefined, dataset: { k: key },
      'aria-label': label, onchange: e => onSet && onSet(e.target.value.trim()) });
    const m = { ok: ['checkCircle', t('ui.link.right')], bad: ['xCircle', t('ui.common.problem')], warn: ['alert', t('ui.link.check_this')], none: ['dots', t('ui.link.not_set')] }[mark || 'none'];
    return h('div', { class: 'lf' + (inlineDetail ? ' lf-tight' : '') },
      h('div', { class: 'lf-label' }, h('span', null, label), tag, inlineDetail && detail ? h('span', { class: 'lf-detail lf-inline ' + (mark === 'bad' ? 'bad' : mark === 'warn' ? 'warn' : '') }, detail) : null),
      h('div', { class: 'lf-row' },
        h('div', { class: 'lf-input ' + (mark || 'none') }, h('span', { class: 'lf-mark', title: m[1] }, icon(m[0]), h('span', { class: 'sr' }, m[1])), inp),
        button || h('button', { class: 'btn', type: 'button', dataset: { k: key + ':b' }, 'aria-label': t('ui.link.browse_for_label', { label }), onclick: async () => {
          try { const p = await pick(browse.kind, inp.value, browse.title); if (p) onSet(p); } catch (e) { toast(e.message); }
        } }, t('ui.common.browse'))),
      detail && !inlineDetail ? h('div', { class: 'lf-detail ' + (mark === 'bad' ? 'bad' : mark === 'warn' ? 'warn' : '') }, detail) : null,
      pcDetail ? point('link.disc-detail', { slot: pcDetail }) : null);
  }

  function discField(slot) {
    const d = store.discs && store.discs.discs[slot];
    const tpl = store.templateItem();
    const pcPd = slot === 'PD' && store.platform === 'pc';   // (15 Dec 2026, R5's found-not-fixed) on PC the Premium Disc joins the install later: no "Needed by" mark
    const needed = tpl && (tpl.discs || []).includes(slot) && !pcPd;
    let mark = 'none', detail = '';
    if (d) {
      const set = d.path && d.path !== '.';
      const wrong = d.state === 'ok' && d.slot !== slot;
      if (wrong) { mark = 'bad'; detail = t('ui.link.this_is_found_not_slot', { found: store.catalog.slots[d.slot], slot: store.catalog.slots[slot] }); }
      else if (d.state === 'ok') { mark = 'ok'; detail = d.summary; }
      else if (d.state === 'other-version') { mark = 'warn'; detail = d.message || d.summary; }
      else if (!set) { mark = 'none'; detail = t('ui.link.either_the_original_disc_expected_disc', { expected_disc: EXPECT[slot] }); }
      else { mark = 'bad'; detail = d.message || d.summary || t('ui.link.not_found'); }
    }
    return field({
      pcDetail: slot,
      key: 'disc:' + slot, label: store.catalog.slots[slot], placeholder: t('ui.common.path_to_the_cue_bin_or'),
      inlineDetail: true,
      tag: pcPd ? h('span', { class: 'badge' }, t('ui.link.pd_later_pc')) : needed ? h('span', { class: 'badge accent' }, t('ui.link.needed_by_name', { name: tpl.name })) : h('span', { class: 'badge' }, t('ui.link.not_used_by_name', { name: tpl ? tpl.name : t('ui.link.this_template') })),
      value: d && d.path && d.path !== '.' ? d.path : '', mark, detail,
      onSet: async p => { try { const r = await store.setDisc(slot, p); if (r.state !== 'ok') toast(`${store.catalog.slots[slot]}: ${r.message || r.summary}`); } catch (e) { toast(e.message); } },
      browse: { kind: 'disc', title: t('ui.link.choose_your_slot_disc_image', { slot: store.catalog.slots[slot] }) },
    });
  }

  function patchField() {
    const p = store.discs && store.discs.patch;
    const set = p && p.path && p.path !== '.';
    return field({
      key: 'patch', label: t('ui.common.translation_patch_folder'), placeholder: t('ui.common.the_patcher_s_patches_folder'),
      tag: h('span', { class: 'badge' }, p && p.state === 'ok' ? t('ui.link.linked') : t('ui.link.not_linked')),
      value: set ? p.path : '', mark: !p ? 'none' : p.state === 'ok' ? 'ok' : set ? 'bad' : 'none',
      detail: !p ? '' : p.state === 'ok' ? t('ui.link.english_text_and_the_engine_changes', { count: p.items.length }) :
        set ? (p.message || t('ui.link.not_found')) : t('ui.link.english_text_and_the_engine_changes_2'),
      onSet: async x => { try { await store.setPatch(x); } catch (e) { toast(e.message); } },
      browse: { kind: 'folder', title: t('ui.common.choose_the_translation_s_patches_folder') },
    });
  }

  function outputField() {
    const s = store.settings || {};
    const plan = store.currentPlan();
    return field({
      key: 'output', label: t('ui.link.output_folder'), placeholder: t('ui.link.where_the_finished_disc_image_goes'),
      value: s.output_dir || '', mark: s.output_dir ? 'ok' : 'bad',
      detail: plan && plan.output_name ? t('ui.link.the_image_is_named_output_name', { output_name: plan.output_name }) : t('ui.link.the_finished_cue_and_bin_tracks'),
      onSet: x => store.saveSettings({ output_dir: x }),
      browse: { kind: 'folder', title: t('ui.common.where_should_the_builder_save_the') },
    });
  }

  function workField() {
    return field({
      key: 'work', label: t('ui.link.work_folder'), value: store.info.data_dir || '', mark: store.info.data_dir ? 'ok' : 'none', readonly: true,
      detail: t('ui.link.the_builder_s_own_files_your'),
      button: h('button', { class: 'btn', type: 'button', 'aria-label': t('ui.link.show_the_work_folder'), onclick: () => api.reveal(store.info.data_dir) }, t('ui.common.show')),
    });
  }

  // the text and voice languages, in one compact line in the page header (10 Dec 2026, the owner: spread across the header so the disc fields
  // are not pushed down). view.js places `head` in the wiz-head and shows it on this step only. The voice choice is the translation's Option
  // "Voice language priority", saved like any mod Option; greyed with its reason while the patch folder is not linked
  const head = h('div', { class: 'wiz-langhead', hidden: true });
  function renderHead() {
    if (!store.catalog) return;
    const lang = textLanguage();
    const p = store.discs && store.discs.patch;
    const linked = !!(p && p.state === 'ok');
    const tr = store.item('translation');
    const vs = tr && (tr.settings || []).find(x => x.id === 'voice_language');
    const cur = store.voiceLanguage();
    const needs = t('ui.link.voice_needs_the_translation_folder');
    const focus = document.activeElement && head.contains(document.activeElement) && document.activeElement.dataset && document.activeElement.dataset.k;
    clear(head,
      h('span', { class: 'wiz-lh-text', title: lang.note },
        h('span', { class: 'lang-flag ' + lang.code.toLowerCase(), 'aria-hidden': 'true' }, lang.code), h('b', null, lang.label)),
      vs ? h('div', { class: 'lf-voice wiz-lh-voice' + (linked ? '' : ' off'), role: 'radiogroup', 'aria-label': vs.label, title: linked ? t('ui.link.the_chosen_language_is_used_a') : needs },
        h('span', { class: 'lf-voice-h' }, t('ui.link.voice_priority_head')),
        h('span', { class: 'lf-voice-c' }, vs.choices.map(c => h('label', { class: 'check' },
          h('input', { type: 'radio', name: 'voice-language', checked: cur === c.value, disabled: !linked || undefined, dataset: { k: 'voice:' + c.value }, onchange: () => store.setSetting('translation', 'voice_language', c.value) }), c.label))),
        linked ? null : h('span', { class: 'small muted' }, needs)) : null);
    if (focus) { const f = head.querySelector(`[data-k="${CSS.escape(focus)}"]`); if (f) f.focus(); }
  }

  function folderPanel() {
    return [
      h('div', { class: 'link-head' },
        h('div', { class: 'link-head-l' },
          h('h3', { class: 'gold', id: 'link-h-disc' }, t('ui.link.link_your_discs')),
          // (AC1 A, the owner, 15 Dec 2026) a PC card with nothing installed says so; after an install, the sentence as before
          h('p', { class: 'small muted lead-s' }, (t(isPC() && !store.pcInstalled() ? 'ui.link.discs_not_installed' : 'ui.link.the_builder_reads_the_game_from') + ' '),
            h('a', { href: '#discs' }, t('ui.link.look_for_discs_in_a_folder')))),
        ),
      ['S1', 'S2', 'S3', 'PD'].map(discField),
      patchField(),
      h('hr', { class: 'wiz-rule' }),
      h('h3', { class: 'gold' }, t('ui.link.folders')),
      outputField(),
      isPC() ? null : workField(),            // PC: the data folder is the app's (PC_PARTS D4)
    ];
  }

  ['catalog', 'discs', 'plan', 'selection', 'platform', 'platforms'].forEach(ev => store.on(ev, render));          // 'platforms': pcapp's installed flag (AC1)
  ['catalog', 'discs', 'selection'].forEach(ev => store.on(ev, renderHead));
  // turning developer items off while a developer template is chosen moves to the first ordinary template
  store.on('developer', () => {
    const p = store.templateItem();
    if (p && p.developer && !store.showDeveloper()) { const next = store.templates().find(x => !x.developer); if (next) store.setTemplate(next.id, 'saturn'); }
    render();
  });
  render();
  renderHead();
  return { onShow: render, head };
}
