// The platform of the choice ('saturn' | 'pc'), as the page's other modules read it (10 Dec 2026, one app for Saturn and PC).
// store.platform is the source; the store calls setPlatform() whenever it changes, which puts the class `platform-pc` on <body>
// (the CSS hides the Saturn-only parts under it) and tells the wording to look for an `over` key first.
// A leaf module: it imports only wording.js, so the router, the store and every page can use it.
//
//   isPC()             true while a PC card is the choice
//   pcAvailable()      true when /api/state said platforms.pc.available (a SF3PC pcapp is attached)
//   pcShown()          PC chosen AND pcapp attached: the PC-only tabs and mount points show
//   onPlatform(fn)     fn(platform) after each change

import { setWordingPlatform } from './wording.js';

let platform = 'saturn';
let available = false;
const listeners = [];

export const isPC = () => platform === 'pc';
export const pcAvailable = () => available;
export const pcShown = () => platform === 'pc' && available;
export const onPlatform = fn => { listeners.push(fn); };

// (19 Dec 2026, the owner: "hide ... for the moment") the sections left out on both platforms until they are finished: the Characters,
// Randomizer, Patch an image and Settings tabs, and 'play', Test-play (the Saturn's step and the test-play buttons of the log and the
// Discs tab; Settings holds nothing but its emulator). Take a name out of this list to show that section again
export const UNFINISHED = ['characters', 'randomizer', 'patch', 'settings', 'play'];
export const sectionShown = id => !UNFINISHED.includes(id);

// the tabs a PC choice hides (PC_PARTS Q6 (a)), and the ones only a PC choice with pcapp shows
export const PC_HIDDEN_TABS = ['settings', 'patch'];
export const PC_ONLY_TABS = ['config', 'profiles'];

export function setAvailable(a) {
  available = !!a;
  document.body.classList.toggle('pc-available', available);
}

export function setPlatform(p) {
  platform = p === 'pc' ? 'pc' : 'saturn';
  document.body.classList.toggle('platform-pc', platform === 'pc');
  document.body.classList.toggle('platform-saturn', platform !== 'pc');
  setWordingPlatform(platform);
  listeners.forEach(fn => fn(platform));
}

// is this tab shown for the platform now?
export function tabShown(tab) {
  if (!sectionShown(tab)) return false;
  if (PC_ONLY_TABS.includes(tab)) return pcShown();
  if (PC_HIDDEN_TABS.includes(tab)) return !isPC();
  return true;
}
