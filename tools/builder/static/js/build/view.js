// The Build tab as a wizard: a header ("Step N of 5", the step's title, the steps as a row of buttons, the text language),
// the step's page, and a footer (the step's own buttons on the left, Previous and Next on the right). The steps:
// 1 Link (the template and the discs, translation and folders), 2 Mods and components, 3 Config (Saturn only: on PC it is a tab), 4 Review, 5 Build, 6 Test-play.
// The address names the step: #build/link, #build/mods, #build/config, #build/review, #build/build, #build/play; #build/mods/<id> shows
// that mod; #build/<id> is the old address of a template or a mod and opens the Mods step on it.

import { staticPoint } from '../pcpoints.js';
import { h, icon, pref, toast } from '../dom.js';
import { store } from '../store.js';
import { whenShown, current } from '../router.js';
import { mountLink } from './link.js';
import { mountMods } from './mods.js';
import { mountConfig } from './config.js';
import { mountReview } from './review.js';
import { mountBuildStep } from './buildstep.js';
import { mountPlay } from './playstep.js';
import { textLanguage } from './common.js';
import { t } from '../wording.js';
import { isPC } from '../platform.js';
import { clearToBuild } from './pause.js';
import { confirmBuild } from './confirm.js';

const STEPS = [
  { id: 'link', label: t('ui.steps.link'), title: t('ui.steps.templates_and_discs'), icon: 'disc', mount: mountLink },
  { id: 'mods', label: t('ui.common.mods'), title: t('ui.steps.mod_and_component_selection'), icon: 'box', mount: mountMods },
  { id: 'config', label: t('ui.steps.config'), title: t('ui.steps.config_title'), icon: 'sliders', mount: mountConfig },
  { id: 'review', label: t('ui.steps.review'), title: t('ui.steps.review_your_build'), icon: 'checkCircle', mount: mountReview },
  { id: 'build', label: t('ui.common.build'), get title() { return t(isPC() ? 'ui.steps.launch_the_game' : 'ui.steps.build_the_image'); }, icon: 'play', mount: mountBuildStep },
  { id: 'play', label: t('ui.common.test_play'), title: t('ui.common.test_play'), icon: 'route', mount: mountPlay },
];

// the steps the platform has: a PC choice has no Test-play step (the game is launched from the Build step) and no Config step (Config is a tab)
const steps = () => (isPC() ? STEPS.filter(s => s.id !== 'play' && s.id !== 'config') : STEPS);

export function mountBuild(view) {
  const title = h('h2', { class: 'wiz-title', id: 'wiz-title' });
  const count = h('div', { class: 'wiz-count' });
  const mark = h('div', { class: 'wiz-mark' });
  const lang = h('div', { class: 'wiz-lang', title: t('ui.steps.the_language_the_build_s_text') });
  const dev = h('label', { class: 'check wiz-dev', title: t('ui.steps.show_the_base_template_and_the') },
    h('input', { type: 'checkbox', onchange: e => store.setShowDeveloper(e.target.checked) }), t('ui.steps.developer_template'));
  const stepper = h('ol', { class: 'wiz-steps', 'aria-label': t('ui.steps.steps') }, STEPS.map((s, i) => h('li', { dataset: { step: s.id } }, h('button', {
    class: 'wiz-step', type: 'button', dataset: { step: s.id }, onclick: () => goStep(s.id), 'aria-label': t('ui.steps.step_step_of_steps_label', { step: i + 1, steps: STEPS.length, label: s.label }),
  }, h('span', { class: 'n' }, String(i + 1)), h('span', { class: 'l' }, s.label)))));
  const langHead = h('div', { class: 'wiz-langslot' });
  const head = h('header', { class: 'wiz-head' }, mark, h('div', { class: 'wiz-titles' }, title, count), langHead, stepper, h('div', { class: 'wiz-headright' }, dev, lang));
  const pages = h('div', { class: 'wiz-pages' });
  const prev = h('button', { class: 'btn', type: 'button', onclick: () => move(-1) }, t('ui.steps.previous'));
  const next = h('button', { class: 'btn btn-primary', type: 'button', onclick: () => move(1) }, t('ui.steps.next'));
  const footLeft = h('div', { class: 'wiz-foot-left' });
  // (OS1R A, 10 Dec) step.launch: a small Launch button beside Previous / Next on every step, for pcapp to fill; shown only while PC is chosen and installed
  const launchBox = h('div', { class: 'wiz-launch' });
  // (PC Native R2, 11 Dec) the same pause and confirm functions the Build step's build.launch gets
  const refreshLaunch = staticPoint(launchBox, 'step.launch', { clearToBuild, confirmBuild });
  const showLaunch = () => { const on = isPC() && store.pcInstalled(); launchBox.hidden = !on; if (on) refreshLaunch(); else launchBox.replaceChildren(); };
  const foot = h('footer', { class: 'wiz-foot' }, footLeft, h('div', { class: 'wiz-foot-right' }, launchBox, prev, next));
  view.append(head, pages, foot);

  const parts = {};
  for (const s of STEPS) {
    const page = h('div', { class: 'wiz-page', hidden: true, dataset: { step: s.id }, 'aria-labelledby': 'wiz-title' });
    pages.append(page);
    parts[s.id] = Object.assign({ page, left: null, onShow: null }, s.mount(page) || {});
    if (parts[s.id].head) { parts[s.id].head.hidden = true; langHead.append(parts[s.id].head); }
    if (parts[s.id].left) { parts[s.id].left.hidden = true; footLeft.append(parts[s.id].left); }
    if (parts[s.id].tools) { parts[s.id].tools.hidden = true; head.append(parts[s.id].tools); }       // (CF2) the Config step's buttons: the header's second row, under the steps
  }

  let step = null, started = false;
  function goStep(id) { if (location.hash !== '#build/' + id) location.hash = '#build/' + id; else sync(); }
  // Next with a PC template chosen: with no pcapp attached (store.pcAvailable() false) the page fires the sf3:pc-next event for an outside handler (docs/BUILDER_GUIDE.md, "The PC page modules"), and with no handler shows a note; with pcapp attached Next goes on to Mods
  function pcNext() {
    const discs = {};
    for (const [slot, d] of Object.entries((store.discs && store.discs.discs) || {})) discs[slot] = { slot: d.slot || slot, region: d.region || null, path: d.path && d.path !== '.' ? d.path : '', state: d.state };
    const ev = new CustomEvent('sf3:pc-next', { cancelable: true, detail: { template: store.template, platform: 'pc', discs, text_language: textLanguage().code, voice_language: store.voiceLanguage() } });
    if (window.dispatchEvent(ev)) toast(t('ui.steps.the_pc_setup_continues_in_the_sf3pc'));
  }
  // IA5 "A)": with pcapp attached, Next on a PC card goes to the Install tab while nothing is installed, to Mods once there is an install
  function move(d) { if (d > 0 && step === 'link' && store.platform === 'pc' && !store.pcAvailable()) return pcNext(); if (d > 0 && step === 'link' && store.platform === 'pc' && !store.pcInstalled()) { location.hash = '#install'; return; } const list = steps(), i = list.findIndex(s => s.id === step); const n = list[i + d]; if (n) { goStep(n.id); document.getElementById('views').scrollTop = 0; } }

  // the step the address names (or the last one used, or the first)
  function fromAddress() {
    const [, a, b] = location.hash.replace('#', '').split('/');
    if (a && steps().some(s => s.id === a)) return { id: a, item: a === 'mods' ? b : null };
    if (a === 'play') return { id: 'build', item: null };        // a PC choice has no Test-play step
    if (a && store.item(a)) return { id: 'mods', item: a === 'reference' ? 'base' : a };
    const saved = pref.get('step', 'link');
    return { id: steps().some(s => s.id === saved) ? saved : 'link', item: null };
  }

  function sync() {
    if (current() !== 'build' || !store.catalog) return;
    const want = fromAddress();
    if (want.item && store.item(want.item) && store.item(want.item).kind === 'mod') store.select({ type: 'item', id: want.item });
    const list = steps();
    const i = list.findIndex(s => s.id === want.id), s = list[i];
    const changed = step !== s.id;
    step = s.id;
    pref.set('step', step);
    if (location.hash === '#build' || location.hash === '') history.replaceState(null, '', '#build/' + step);
    title.textContent = s.title;
    count.textContent = t('ui.steps.step_step_of_steps', { step: i + 1, steps: list.length });
    mark.replaceChildren(icon(s.icon));
    stepper.querySelectorAll('li').forEach(li => { li.hidden = !list.some(x => x.id === li.dataset.step); });
    stepper.querySelectorAll('.wiz-step').forEach(b => {
      const j = list.findIndex(x => x.id === b.dataset.step);
      const nn = b.querySelector('.n'); if (nn && j >= 0) nn.textContent = String(j + 1);          // numbered by the steps this template has (Base has no Mods step)
      if (j >= 0) b.setAttribute('aria-label', t('ui.steps.step_step_of_steps_label', { step: j + 1, steps: list.length, label: list[j].label }));
      b.setAttribute('aria-current', j === i ? 'step' : 'false');
      b.classList.toggle('done', j >= 0 && j < i);
    });
    for (const x of STEPS) {
      const p = parts[x.id];
      p.page.hidden = x.id !== step;
      if (p.left) p.left.hidden = x.id !== step;
      if (p.tools) p.tools.hidden = x.id !== step;
      if (p.head) p.head.hidden = x.id !== step;
    }
    dev.hidden = step !== 'link';
    lang.hidden = step === 'link';
    langHead.hidden = step !== 'link';
    dev.querySelector('input').checked = store.showDeveloper();
    prev.hidden = i === 0;
    next.hidden = i === list.length - 1;
    if (changed && parts[step].onShow) parts[step].onShow();
    if (changed && step === 'link') store.refreshPc();          // Next on a PC card follows pcapp's installed flag: read it again on coming back
    // one tab stop to start with: the page's heading
    if (changed && started) title.focus({ preventScroll: true });
    started = true;
  }

  function language() {
    const l = textLanguage();
    lang.replaceChildren(h('span', { class: 'lang-flag ' + l.code.toLowerCase(), 'aria-hidden': 'true' }, l.code), h('span', { class: 'lang-l' }, t('ui.steps.text_label', { label: l.label })));
  }
  title.tabIndex = -1;
  store.on('discs', language);
  store.on('developer', () => { dev.querySelector('input').checked = store.showDeveloper(); });
  store.on('catalog', () => { language(); sync(); });
  store.on('platform', () => { sync(); showLaunch(); });
  store.on('platforms', showLaunch);
  showLaunch();
  store.on('selection', sync);
  whenShown('build', sync);
  language();
  sync();
}
