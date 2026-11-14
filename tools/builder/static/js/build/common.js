// Small pieces the Build wizard's steps share: the text language the build will have, the plan's problems for an item,
// and a tooltip that shows a plain line and its technical line (on hover or keyboard focus).

import { h } from '../dom.js';
import { store } from '../store.js';

// what language the build's text will be: English when the translation's patch folder is linked or every disc linked is
// English; Japanese when an original Japanese disc is linked without the patch folder; unknown with no disc yet
export function textLanguage() {
  const d = store.discs;
  if (!d) return { code: '..', label: 'Checking', note: 'Looking at your discs.' };
  const ok = Object.values(d.discs).filter(x => x.state === 'ok');
  const patch = !!(d.patch && d.patch.state === 'ok');
  if (!ok.length) return { code: patch ? 'EN' : '--', label: patch ? 'English' : 'Not known yet',
    note: patch ? 'The translation patch folder is linked.' : 'Link a disc to see what language the text will be.' };
  const japanese = ok.filter(x => !x.translated && x.region !== 'USA');
  if (patch || !japanese.length) return { code: 'EN', label: 'English',
    note: patch ? 'The English text comes from the translation patch folder.' : 'Every disc you linked already has English text.' };
  return { code: 'JA', label: 'Japanese',
    note: 'An original Japanese disc builds in Japanese. Link the translation patch folder to build in English.' };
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
