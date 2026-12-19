// The Build tab as a wizard: a header ("Step N of M", the page's title, the steps as a row of numbered buttons, the text language),
// the page, and a footer (the page's own buttons on the left, Previous and Next on the right). The steps (R7, the owner, 15 Dec 2026:
// "we need the progression to go from Link>Config (with a button to go to Mods)>Review>Build"): 1 Link (the template and the discs,
// translation and folders), 2 Config, 3 Review, 4 Build, the same on a Saturn and a PC card; a Saturn card then has 5 Test-play, after
// the build, and a PC card with pcapp attached has 5 Install (19 Dec 2026, the owner: "the 'Install' tab can be a 5th stage of the Build tab
// stages"). Test-play is hidden for now (platform.js UNFINISHED). Mods is a page of the wizard but not a step: the Config step's Mods button (in its row of buttons under the steps) opens it
// and its Back to Config button goes back; while it shows, the row marks Config and Previous / Next act as on Config.
// The address names the page: #build/link, #build/config, #build/mods, #build/review, #build/build, #build/install, #build/play; #build/mods/<id> shows
// that mod; #build/<id> is the old address of a template or a mod and opens the Mods page on it.

import { staticPoint, pcModule } from '../pcpoints.js';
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
import { isPC, pcShown, sectionShown } from '../platform.js';
import { clearToBuild } from './pause.js';
import { confirmBuild } from './confirm.js';

// the PC's Install step: pcapp draws the page (its point tab.install), again each time the step is shown
function mountInstall(page) {
  const el = h('div', { id: 'pt-tab-install' });
  page.append(h('div', { class: 'page' }, el));
  return { onShow: staticPoint(el, 'tab.install') };
}

// every page of the wizard, in the order they are mounted; `of` names the step a page that is not a step belongs to
const PAGES = [
  { id: 'link', label: t('ui.steps.link'), title: t('ui.steps.templates_and_discs'), icon: 'disc', mount: mountLink },
  { id: 'mods', label: t('ui.common.mods'), title: t('ui.steps.mod_and_component_selection'), icon: 'box', mount: mountMods, of: 'config' },
  { id: 'config', label: t('ui.steps.config'), title: t('ui.steps.config_title'), icon: 'sliders', mount: mountConfig },
  { id: 'review', label: t('ui.steps.review'), title: t('ui.steps.review_your_build'), icon: 'checkCircle', mount: mountReview },
  { id: 'build', label: t('ui.common.build'), get title() { return t(isPC() ? 'ui.steps.launch_the_game' : 'ui.steps.build_the_image'); }, icon: 'play', mount: mountBuildStep },
  { id: 'install', label: t('ui.nav.install'), title: t('ui.nav.install'), icon: 'box', mount: mountInstall },
  { id: 'play', label: t('ui.common.test_play'), title: t('ui.common.test_play'), icon: 'route', mount: mountPlay },
];
// the numbered steps, in order: Link > Config > Review > Build, then the PC's Install or the Saturn's Test-play
const STEP_ORDER = ['link', 'config', 'review', 'build', 'install', 'play'];
const STEPS = STEP_ORDER.map(id => PAGES.find(p => p.id === id)).filter(Boolean);        // (SF3PC's retired launcher serves this file without Test-play)

// the steps the platform has: Install on a PC card with pcapp, Test-play on a Saturn one (the PC launches the game from the Build step)
const steps = () => STEPS.filter(s => (s.id === 'install' ? pcShown() : s.id === 'play' ? !isPC() && sectionShown('play') : true));
// the step a page counts as (the Mods page: Config)
const stepOf = id => (PAGES.find(p => p.id === id) || {}).of || id;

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
  // (R7, 15 Dec 2026) on a PC card's Config step, pcapp's own Next (config.next: it asks for the profile's name and keeps a dated
  // copy, as on the Config tab) stands in for the wizard's, and goes on to Review through ctx.next; only with a module of contract
  // version 2 or later, whose Next calls ctx.next (version 1's went back to Build, which would leave the player on Config)
  const cfgNext = h('div', { class: 'wiz-cfgnext', hidden: true });
  const refreshCfgNext = staticPoint(cfgNext, 'config.next', { next: () => move(1) });
  const foot = h('footer', { class: 'wiz-foot' }, footLeft, h('div', { class: 'wiz-foot-right' }, launchBox, prev, cfgNext, next));
  view.append(head, pages, foot);

  const parts = {};
  for (const s of PAGES) {
    const page = h('div', { class: 'wiz-page', hidden: true, dataset: { step: s.id }, 'aria-labelledby': 'wiz-title' });
    pages.append(page);
    parts[s.id] = Object.assign({ page, left: null, onShow: null }, s.mount(page) || {});
    if (parts[s.id].head) { parts[s.id].head.hidden = true; langHead.append(parts[s.id].head); }
    if (parts[s.id].left) { parts[s.id].left.hidden = true; footLeft.append(parts[s.id].left); }
    if (parts[s.id].tools) { parts[s.id].tools.hidden = true; head.append(parts[s.id].tools); }       // (CF2) the Config step's buttons: the header's second row, under the steps
  }
  // (R7, 15 Dec 2026) Mods from the Config step: the first button of its row, "Core Mods" (the owner, 15 Dec); the Mods page's own row has the way back
  parts.config.tools.prepend(h('button', { class: 'btn btn-gold', type: 'button', dataset: { k: 'cfg-mods' }, onclick: () => goStep('mods') }, icon('box'), t('ui.steps.core_mods')));
  parts.mods.tools = h('div', { class: 'cfg-tools wiz-tools', hidden: true },
    h('button', { class: 'btn btn-gold', type: 'button', dataset: { k: 'mods-back' }, onclick: () => goStep('config') }, icon('sliders'), t('ui.steps.back_to_config')));
  head.append(parts.mods.tools);

  let step = null, started = false;
  function goStep(id) { if (location.hash !== '#build/' + id) location.hash = '#build/' + id; else sync(); }
  // Next with a PC template chosen: with no pcapp attached (store.pcAvailable() false) the page fires the sf3:pc-next event for an outside handler (docs/BUILDER_GUIDE.md, "The PC page modules"), and with no handler shows a note; with pcapp attached Next goes on to Config
  function pcNext() {
    const discs = {};
    for (const [slot, d] of Object.entries((store.discs && store.discs.discs) || {})) discs[slot] = { slot: d.slot || slot, region: d.region || null, path: d.path && d.path !== '.' ? d.path : '', state: d.state };
    const ev = new CustomEvent('sf3:pc-next', { cancelable: true, detail: { template: store.template, platform: 'pc', discs, text_language: textLanguage().code, voice_language: store.voiceLanguage() } });
    if (window.dispatchEvent(ev)) toast(t('ui.steps.the_pc_setup_continues_in_the_sf3pc'));
  }
  // (19 Dec 2026) Install is the last step, so Next on a PC card goes on to Config whether or not the game is installed (IA5 "A)" sent it to
  // the Install tab while nothing was). Previous / Next follow the steps; on the Mods page they act as on the Config step it belongs to
  function move(d) { if (d > 0 && step === 'link' && store.platform === 'pc' && !store.pcAvailable()) return pcNext(); const list = steps(), i = list.findIndex(s => s.id === stepOf(step)); const n = list[i + d]; if (n) { goStep(n.id); document.getElementById('views').scrollTop = 0; } }

  // the page the address names (or the last one used, or the first)
  function fromAddress() {
    const [, a, b] = location.hash.replace('#', '').split('/');
    if (a === 'mods') return { id: 'mods', item: b || null };
    if (a && steps().some(s => s.id === a)) return { id: a, item: null };
    if (a === 'play') return { id: 'build', item: null };        // no Test-play step here (a PC choice, or hidden)
    if (a && store.item(a)) return { id: 'mods', item: a === 'reference' ? 'base' : a };
    const saved = pref.get('step', 'link');
    return { id: saved === 'mods' || steps().some(s => s.id === saved) ? saved : 'link', item: null };
  }

  function sync() {
    if (current() !== 'build' || !store.catalog) return;
    const want = fromAddress();
    if (want.item && store.item(want.item) && store.item(want.item).kind === 'mod') store.select({ type: 'item', id: want.item });
    const list = steps(), pg = PAGES.find(p => p.id === want.id);
    const i = list.findIndex(s => s.id === stepOf(pg.id));          // the step the page counts as
    const changed = step !== pg.id;
    step = pg.id;
    pref.set('step', step);
    if (location.hash === '#build' || location.hash === '') history.replaceState(null, '', '#build/' + step);
    title.textContent = pg.title;
    count.textContent = t('ui.steps.step_step_of_steps', { step: i + 1, steps: list.length });
    mark.replaceChildren(icon(pg.icon));
    stepper.querySelectorAll('li').forEach(li => { li.hidden = !list.some(x => x.id === li.dataset.step); });
    stepper.querySelectorAll('.wiz-step').forEach(b => {
      const j = list.findIndex(x => x.id === b.dataset.step);
      const nn = b.querySelector('.n'); if (nn && j >= 0) nn.textContent = String(j + 1);          // numbered by the steps this platform has (a PC card has no Test-play)
      if (j >= 0) b.setAttribute('aria-label', t('ui.steps.step_step_of_steps_label', { step: j + 1, steps: list.length, label: list[j].label }));
      b.setAttribute('aria-current', j === i ? 'step' : 'false');
      b.classList.toggle('done', j >= 0 && j < i);
    });
    for (const x of PAGES) {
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
    const pcNextHere = step === 'config' && isPC() && ((pcModule() || {}).version || 0) >= 2;
    if (pcNextHere) refreshCfgNext(); else cfgNext.replaceChildren();
    cfgNext.hidden = !pcNextHere;
    next.hidden = i === list.length - 1 || pcNextHere;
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
