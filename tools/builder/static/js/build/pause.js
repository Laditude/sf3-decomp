// "A warning pauses the build" (the user, 13 Nov 2026). Before a build starts, every `warn` problem of the plan is shown in a
// dialog: the plain line, the technical line, and the mod it comes from (name, section, package). Each has a button that
// fixes it: "Build without <mod>" switches the mod off (an untick, saved like any other) and plans again; "Back to mods"
// leaves the dialog with the mod selected. There is no "build anyway". A warning no switch can fix is shown another way:
//   - a target or template problem with a fix the plan offers (use the 4 MB cartridge) has that button;
//   - a problem from a Core item (locked, can't be switched off) or with nothing to offer is information, and the build goes
//     on for that one, saying why.
// The recipes (recipes.py) raise only failures, never warnings, so there is no pause during a build: nothing to pause on.
// A warning marked `pause: false` is not paused on (R7, 15 Dec 2026): pcapp's note that New game switches changed since the
// profile's last launch is the Mods page's to show, and Launch is how a player who means the change starts the new game. R6's
// one app served this file without SF3PC's replacement, so Launch paused on it every time (the owner, 15 Dec).

import { h, icon } from '../dom.js';
import { store } from '../store.js';
import { techOf } from './common.js';
import { t } from '../wording.js';

// what the player can do about one warning
export function classify(x) {
  const m = x.item && store.item(x.item);
  if (m && m.kind === 'mod') {
    if (store.isLocked(m.id) || store.isExtension(m.id)) {
      return { kind: 'info', why: store.isCore(m.id) ? t('ui.pause.name_is_part_of_core_which', { name: m.name })
        : t('ui.pause.name_is_part_of_the_chosen', { name: m.name }) };
    }
    if (store.isOn(m.id)) return { kind: 'mod', mod: m };
  }
  if (x.fix && x.fix.target && store.catalog.targets[x.fix.target]) return { kind: 'target', target: x.fix.target };
  if (x.fix && x.fix.save_target && store.catalog.save_targets[x.fix.save_target]) return { kind: 'save', target: x.fix.save_target };
  return { kind: 'info', why: t('ui.pause.it_comes_from_the_build_s') };
}

const warnings = plan => plan.issues.filter(x => x.level === 'warn' && x.pause !== false).map(x => Object.assign({ c: classify(x) }, { x }));

// where a mod sits: its section, then its package or folders
function where(m) {
  const cat = m.category || [];
  return t('ui.pause.section_section_package_note', { section: m.section || cat[0] || '-', package_note: (cat.length > 1 ? t('ui.pause.package_package', { package: cat.slice(1).join(' / ') }) : t('ui.pause.no_package')) });
}

// Resolves 'go' (nothing left that pauses), 'back' (to the Mods page) or 'cancel' (closed). Plans again after each fix.
export function pauseForWarnings(plan) {
  return new Promise(resolve => {
    let settled = false;
    const d = h('dialog', { class: 'modal pause', 'aria-labelledby': 'pause-h' });
    // settles at once (the 'close' event, which Escape also raises, can come late); Escape means cancel
    const finish = r => { if (settled) return; settled = true; if (d.open) d.close(); d.remove(); resolve(r); };
    d.addEventListener('close', () => finish('cancel'));
    let cur = plan, busy = false;

    async function fix(fn) {
      if (busy) return;
      busy = true; render();
      try { fn(); cur = await store.planNow(); } catch (e) { console.error(e); }
      busy = false;
      const left = warnings(cur);
      if (!left.some(w => w.c.kind !== 'info')) finish('go'); else render();
    }

    function row(w) {
      const { x, c } = w, m = c.mod || (x.item && store.item(x.item));
      return h('div', { class: 'pause-row' },
        h('div', { class: 'issue warn' }, icon('alert'), h('div', null,
          h('div', null, x.text),
          h('div', { class: 'pause-tech' }, techOf(x)),
          m ? h('div', { class: 'pause-from' }, h('b', null, m.name), ' · ', where(m)) : h('div', { class: 'pause-from' }, t('ui.pause.from_the_build_s_target_or')),
          c.kind === 'info' ? h('div', { class: 'pause-info' }, icon('info'), c.why + (' ' + t('ui.pause.the_build_goes_ahead_for_this'))) : null)),
        h('div', { class: 'pause-acts' },
          c.kind === 'mod' ? h('button', { class: 'btn btn-primary btn-sm', type: 'button', disabled: busy,
            onclick: () => fix(() => store.toggle(c.mod.id, false)) }, t('ui.pause.build_without_name', { name: c.mod.name })) : null,
          c.kind === 'target' ? h('button', { class: 'btn btn-primary btn-sm', type: 'button', disabled: busy,
            onclick: () => fix(() => store.setTarget(c.target)) }, t('ui.pause.change_target_target', { target: store.catalog.targets[c.target].name })) : null,
          c.kind === 'save' ? h('button', { class: 'btn btn-primary btn-sm', type: 'button', disabled: busy,
            onclick: () => fix(() => store.setSaveTarget(c.target)) }, t('ui.pause.use_save_target', { save_target: store.catalog.save_targets[c.target].name.toLowerCase() })) : null,
          c.mod ? h('button', { class: 'btn btn-sm', type: 'button', onclick: () => { store.select({ type: 'item', id: c.mod.id }); finish('back'); location.hash = '#build/mods/' + c.mod.id; } }, t('ui.pause.back_to_mods')) : null));
    }

    function render() {
      const ws = warnings(cur);
      d.replaceChildren(
        h('div', { class: 'mbody' },
          h('h3', { id: 'pause-h' }, t('ui.pause.the_build_is_paused')),
          h('p', null, ws.length === 1 ? t('ui.pause.the_plan_has_a_warning_the') : t('ui.pause.the_plan_has_count_warnings_the', { count: ws.length })),
          h('p', { class: 'muted small' }, t('ui.pause.build_without_a_mod_switches_it')),
          ws.map(row)),
        h('div', { class: 'mfoot' },
          h('button', { class: 'btn', type: 'button', onclick: () => finish('back') }, t('ui.pause.back_to_mods'))));
    }
    render();
    document.body.append(d);
    d.showModal();
  });
}

// true when the build may start. Goes to the Mods page when the player chooses to.
export async function clearToBuild() {
  const plan = store.currentPlan();
  if (!plan) return false;
  const ws = warnings(plan);
  if (!ws.length) return true;
  // only information left (a Core or target warning nothing can change): the dialog says why and the build goes on
  if (!ws.some(w => w.c.kind !== 'info')) return (await infoOnly(ws)) === 'go';
  const r = await pauseForWarnings(plan);
  if (r === 'back') { if (!location.hash.startsWith('#build/mods')) location.hash = '#build/mods'; return false; }
  return r === 'go';
}

// warnings no switch can fix: shown once, with the reason, and a button to carry on
function infoOnly(ws) {
  return new Promise(resolve => {
    let settled = false;
    const finish = r => { if (settled) return; settled = true; if (d.open) d.close(); d.remove(); resolve(r); };
    const d = h('dialog', { class: 'modal pause', 'aria-labelledby': 'pause-h' },
      h('div', { class: 'mbody' }, h('h3', { id: 'pause-h' }, t('ui.pause.a_warning_to_know_about')),
        h('p', { class: 'muted small' }, t('ui.pause.none_of_these_can_be_switched')),
        ws.map(w => h('div', { class: 'pause-row' }, h('div', { class: 'issue warn' }, icon('alert'), h('div', null,
          h('div', null, w.x.text), h('div', { class: 'pause-tech' }, techOf(w.x)),
          h('div', { class: 'pause-info' }, icon('info'), w.c.why)))))),
      h('div', { class: 'mfoot' },
        h('button', { class: 'btn', type: 'button', onclick: () => finish('cancel') }, t('ui.common.cancel')),
        h('button', { class: 'btn btn-primary', type: 'button', onclick: () => finish('go') }, t('ui.common.build'))));
    d.addEventListener('close', () => finish('cancel'));
    document.body.append(d);
    d.showModal();
  });
}
