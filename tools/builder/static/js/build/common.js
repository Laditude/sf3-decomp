// Small pieces the Build wizard's steps share: the text language the build will have, the plan's problems for an item,
// and a tooltip that shows a plain line and its technical line (on hover or keyboard focus).

import { h } from '../dom.js';
import { store } from '../store.js';
import { t, pcOver } from '../wording.js';

// (17 Dec 2026, R7's finding F2) the PC's own description of an edition's template (template.<edition>.pc_description), '' for
// another item: the Link step's PC card and the Review step show it in place of the item's summary, which is the Saturn disc's
export const pcText = id => ({ definitive: 'definitive', enhanced: 'enhanced', 'base-edition': 'base' })[id] ? t('template.' + ({ definitive: 'definitive', enhanced: 'enhanced', 'base-edition': 'base' })[id] + '.pc_description') : '';

// (17 Dec 2026, PC Native) an item's text FIELD as the page shows it: on a PC card the PC's own text when it has one (the installer's
// launcher.over.item.<id>.<field>), else the catalog's. changes and known_issues are lists, one line each (catalog.WORDING_LINES)
export function itemText(m, field) {
  const o = pcOver(`item.${m.id}.${field}`);
  if (o === undefined) return m[field];
  return field === 'changes' || field === 'known_issues' ? o.split('\n').filter(l => l.trim()) : o;
}

// what language the build's text will be: English when the translation's patch folder is linked or every disc linked is
// English; Japanese when an original Japanese disc is linked without the patch folder; unknown with no disc yet
export function textLanguage() {
  const d = store.discs;
  if (!d) return { code: '..', label: t('ui.link.checking'), note: t('ui.link.looking_at_your_discs') };
  const ok = Object.values(d.discs).filter(x => x.state === 'ok');
  const patch = !!(d.patch && d.patch.state === 'ok');
  if (!ok.length) return { code: patch ? t('ui.link.en') : '--', label: patch ? t('ui.common.english') : t('ui.link.not_known_yet'),
    note: patch ? t('ui.common.the_translation_patch_folder_is_linked') : t('ui.link.link_a_disc_to_see_what') };
  const japanese = ok.filter(x => !x.translated && x.region !== 'USA');
  if (patch || !japanese.length) return { code: t('ui.link.en'), label: t('ui.common.english'),
    note: patch ? t('ui.link.the_english_text_comes_from_the') : t('ui.link.every_disc_you_linked_already_has') };
  return { code: t('ui.link.ja'), label: t('ui.common.japanese'),
    note: t('ui.link.an_original_japanese_disc_builds_in') };
}

// the plan's problems that name this item (as the item or as the other side of a requirement or conflict)
export function issuesFor(id) {
  const p = store.currentPlan();
  return p ? p.issues.filter(x => x.item === id || x.other === id) : [];
}

// 'bad' (a problem that stops the build), 'warn', 'ok' (on, nothing wrong) or '' (off)
export function statusOf(id) {
  const m = store.item(id);
  if (!m || m.kind !== 'mod') return '';
  const is = issuesFor(id);
  if (!store.isOn(id)) return '';
  if (is.some(x => x.level === 'bad')) return 'bad';
  if (is.some(x => x.level === 'warn')) return 'warn';
  return 'ok';
}

// the technical line of a plan problem: the plan's own when it has one, else what it can tell
export function techOf(x) {
  return x.tech || `${x.level}${x.item ? ': ' + x.item : ''}`;
}

let tipEl = null;
function tipBox() {
  if (!tipEl) {
    tipEl = h('div', { class: 'tip', role: 'tooltip', id: 'wiz-tip', hidden: true });
    document.body.append(tipEl);
  }
  return tipEl;
}
function showTip(el, plain, tech) {
  const t = tipBox();
  t.replaceChildren(h('div', { class: 'tip-plain' }, plain), tech ? h('div', { class: 'tip-tech' }, tech) : '');
  t.hidden = false;
  const r = el.getBoundingClientRect(), tr = t.getBoundingClientRect();
  const left = Math.max(8, Math.min(window.innerWidth - tr.width - 8, r.left));
  const top = r.top - tr.height - 8 >= 8 ? r.top - tr.height - 8 : r.bottom + 8;
  t.style.left = left + 'px'; t.style.top = top + 'px';
}
function hideTip() { if (tipEl) tipEl.hidden = true; }

// EL shows PLAIN and TECH when hovered or focused
export function withTip(el, plain, tech) {
  if (!plain && !tech) return el;
  el.addEventListener('mouseenter', () => showTip(el, plain, tech));
  el.addEventListener('mouseleave', hideTip);
  el.addEventListener('focus', () => showTip(el, plain, tech));
  el.addEventListener('blur', hideTip);
  el.setAttribute('aria-describedby', 'wiz-tip');
  return el;
}
export { hideTip };
