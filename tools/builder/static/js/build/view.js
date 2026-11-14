// The Build tab as a wizard: a header ("Step N of 5", the step's title, the steps as a row of buttons, the text language),
// the step's page, and a footer (the step's own buttons on the left, Previous and Next on the right). The steps:
// 1 Link (the template and the discs, translation and folders), 2 Mods and components, 3 Review, 4 Build, 5 Test-play.
// The address names the step: #build/link, #build/mods, #build/review, #build/build, #build/play; #build/mods/<id> shows
// that mod; #build/<id> is the old address of a template or a mod and opens the Mods step on it.

import { h, icon, pref } from '../dom.js';
import { store } from '../store.js';
import { whenShown, current } from '../router.js';
import { mountLink } from './link.js';
import { mountMods } from './mods.js';
import { mountReview } from './review.js';
import { mountBuildStep } from './buildstep.js';
import { mountPlay } from './playstep.js';
import { textLanguage } from './common.js';

const STEPS = [
  { id: 'link', label: 'Link', title: 'Templates and Discs', icon: 'disc', mount: mountLink },
  { id: 'mods', label: 'Mods', title: 'Mod and Component Selection', icon: 'box', mount: mountMods },
  { id: 'review', label: 'Review', title: 'Review Your Build', icon: 'checkCircle', mount: mountReview },
  { id: 'build', label: 'Build', title: 'Build the Image', icon: 'play', mount: mountBuildStep },
  { id: 'play', label: 'Test-play', title: 'Test-play', icon: 'route', mount: mountPlay },
];

export function mountBuild(view) {
  const title = h('h2', { class: 'wiz-title', id: 'wiz-title' });
  const count = h('div', { class: 'wiz-count' });
  const mark = h('div', { class: 'wiz-mark' });
  const lang = h('div', { class: 'wiz-lang', title: 'The language the build\'s text will be' });
  const dev = h('label', { class: 'check wiz-dev', title: 'Show the Base template (and the Debug mods): for development' },
    h('input', { type: 'checkbox', onchange: e => store.setShowDeveloper(e.target.checked) }), 'Developer Template');
  const stepper = h('ol', { class: 'wiz-steps', 'aria-label': 'Steps' }, STEPS.map((s, i) => h('li', null, h('button', {
    class: 'wiz-step', type: 'button', dataset: { step: s.id }, onclick: () => goStep(s.id), 'aria-label': `Step ${i + 1} of ${STEPS.length}: ${s.label}`,
  }, h('span', { class: 'n' }, String(i + 1)), h('span', { class: 'l' }, s.label)))));
  const head = h('header', { class: 'wiz-head' }, mark, h('div', { class: 'wiz-titles' }, title, count), stepper, h('div', { class: 'wiz-headright' }, dev, lang));
  const pages = h('div', { class: 'wiz-pages' });
  const prev = h('button', { class: 'btn', type: 'button', onclick: () => move(-1) }, '← Previous');
  const next = h('button', { class: 'btn btn-primary', type: 'button', onclick: () => move(1) }, 'Next →');
  const footLeft = h('div', { class: 'wiz-foot-left' });
  const foot = h('footer', { class: 'wiz-foot' }, footLeft, h('div', { class: 'wiz-foot-right' }, prev, next));
  view.append(head, pages, foot);

  const parts = {};
  for (const s of STEPS) {
    const page = h('div', { class: 'wiz-page', hidden: true, dataset: { step: s.id }, 'aria-labelledby': 'wiz-title' });
    pages.append(page);
    parts[s.id] = Object.assign({ page, left: null, onShow: null }, s.mount(page) || {});
    if (parts[s.id].left) { parts[s.id].left.hidden = true; footLeft.append(parts[s.id].left); }
  }

  let step = null, started = false;
  function goStep(id) { if (location.hash !== '#build/' + id) location.hash = '#build/' + id; else sync(); }
  function move(d) { const i = STEPS.findIndex(s => s.id === step); const n = STEPS[i + d]; if (n) { goStep(n.id); document.getElementById('views').scrollTop = 0; } }

  // the step the address names (or the last one used, or the first)
  function fromAddress() {
    const [, a, b] = location.hash.replace('#', '').split('/');
    if (a && STEPS.some(s => s.id === a)) return { id: a, item: a === 'mods' ? b : null };
    if (a && store.item(a)) return { id: 'mods', item: a === 'reference' ? 'base' : a };
    const saved = pref.get('step', 'link');
    return { id: STEPS.some(s => s.id === saved) ? saved : 'link', item: null };
  }

  function sync() {
    if (current() !== 'build' || !store.catalog) return;
    const want = fromAddress();
    if (want.item && store.item(want.item) && store.item(want.item).kind === 'mod') store.select({ type: 'item', id: want.item });
    const i = STEPS.findIndex(s => s.id === want.id), s = STEPS[i];
    const changed = step !== s.id;
    step = s.id;
    pref.set('step', step);
    if (location.hash === '#build' || location.hash === '') history.replaceState(null, '', '#build/' + step);
    title.textContent = s.title;
    count.textContent = `Step ${i + 1} of ${STEPS.length}`;
    mark.replaceChildren(icon(s.icon));
    stepper.querySelectorAll('.wiz-step').forEach(b => {
      const j = STEPS.findIndex(x => x.id === b.dataset.step);
      b.setAttribute('aria-current', j === i ? 'step' : 'false');
      b.classList.toggle('done', j < i);
    });
    for (const x of STEPS) {
      const p = parts[x.id];
      p.page.hidden = x.id !== step;
      if (p.left) p.left.hidden = x.id !== step;
    }
    dev.hidden = step !== 'link';
    dev.querySelector('input').checked = store.showDeveloper();
    prev.hidden = i === 0;
    next.hidden = i === STEPS.length - 1;
    if (changed && parts[step].onShow) parts[step].onShow();
    // one tab stop to start with: the page's heading
    if (changed && started) title.focus({ preventScroll: true });
    started = true;
  }

  function language() {
    const l = textLanguage();
    lang.replaceChildren(h('span', { class: 'lang-flag ' + l.code.toLowerCase(), 'aria-hidden': 'true' }, l.code), h('span', { class: 'lang-l' }, 'Text: ' + l.label));
  }
  title.tabIndex = -1;
  store.on('discs', language);
  store.on('developer', () => { dev.querySelector('input').checked = store.showDeveloper(); });
  store.on('catalog', () => { language(); sync(); });
  whenShown('build', sync);
  language();
  sync();
}
