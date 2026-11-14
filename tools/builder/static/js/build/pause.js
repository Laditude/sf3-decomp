// "A warning pauses the build" (the user, 13 Nov 2026). Before a build starts, every `warn` problem of the plan is shown in a
// dialog: the plain line, the technical line, and the mod it comes from (name, section, package). Each has a button that
// fixes it: "Build without <mod>" switches the mod off (an untick, saved like any other) and plans again; "Back to mods"
// leaves the dialog with the mod selected. There is no "build anyway". A warning no switch can fix is shown another way:
//   - a target or template problem with a fix the plan offers (use the 4 MB cartridge) has that button;
//   - a problem from a Core item (locked, can't be switched off) or with nothing to offer is information, and the build goes
//     on for that one, saying why.
// The recipes (recipes.py) raise only failures, never warnings, so there is no pause during a build: nothing to pause on.

import { h, icon } from '../dom.js';
import { store } from '../store.js';
import { techOf } from './common.js';

// what the player can do about one warning
export function classify(x) {
  const m = x.item && store.item(x.item);
  if (m && m.kind === 'mod') {
    if (store.isLocked(m.id) || store.isExtension(m.id)) {
      return { kind: 'info', why: store.isCore(m.id) ? `${m.name} is part of Core, which is locked: it can't be switched off.`
        : `${m.name} is part of the chosen template or switched on by the build: it can't be switched off.` };
    }
    if (store.isOn(m.id)) return { kind: 'mod', mod: m };
  }
  if (x.fix && x.fix.target && store.catalog.targets[x.fix.target]) return { kind: 'target', target: x.fix.target };
  if (x.fix && x.fix.save_target && store.catalog.save_targets[x.fix.save_target]) return { kind: 'save', target: x.fix.save_target };
  return { kind: 'info', why: 'It comes from the build\'s target or template, not from a mod, and nothing here switches it off.' };
}

const warnings = plan => plan.issues.filter(x => x.level === 'warn').map(x => Object.assign({ c: classify(x) }, { x }));

// where a mod sits: its section, then its package or folders
function where(m) {
  const cat = m.category || [];
  return `Section ${m.section || cat[0] || '-'}` + (cat.length > 1 ? `, package ${cat.slice(1).join(' / ')}` : ', no package');
}

// Resolves 'go' (nothing left that pauses), 'back' (to the Mods step) or 'cancel' (closed). Plans again after each fix.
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
          m ? h('div', { class: 'pause-from' }, h('b', null, m.name), ' · ', where(m)) : h('div', { class: 'pause-from' }, 'From the build\'s target or template'),
          c.kind === 'info' ? h('div', { class: 'pause-info' }, icon('info'), c.why + ' The build goes ahead for this one.') : null)),
        h('div', { class: 'pause-acts' },
          c.kind === 'mod' ? h('button', { class: 'btn btn-primary btn-sm', type: 'button', disabled: busy,
            onclick: () => fix(() => store.toggle(c.mod.id, false)) }, `Build without ${c.mod.name}`) : null,
          c.kind === 'target' ? h('button', { class: 'btn btn-primary btn-sm', type: 'button', disabled: busy,
            onclick: () => fix(() => store.setTarget(c.target)) }, 'Change target: ' + store.catalog.targets[c.target].name) : null,
          c.kind === 'save' ? h('button', { class: 'btn btn-primary btn-sm', type: 'button', disabled: busy,
            onclick: () => fix(() => store.setSaveTarget(c.target)) }, 'Use ' + store.catalog.save_targets[c.target].name.toLowerCase()) : null,
          c.mod ? h('button', { class: 'btn btn-sm', type: 'button', onclick: () => { store.select({ type: 'item', id: c.mod.id }); finish('back'); location.hash = '#build/mods/' + c.mod.id; } }, 'Back to mods') : null));
    }

    function render() {
      const ws = warnings(cur);
      d.replaceChildren(
        h('div', { class: 'mbody' },
          h('h3', { id: 'pause-h' }, 'The build is paused'),
          h('p', null, ws.length === 1 ? 'The plan has a warning. The build starts when it is dealt with.' : `The plan has ${ws.length} warnings. The build starts when they are dealt with.`),
          h('p', { class: 'muted small' }, 'Build without a mod switches it off in your saved selection, the same as unticking it in the Mods step. Tick it there to bring it back.'),
          ws.map(row)),
        h('div', { class: 'mfoot' },
          h('button', { class: 'btn', type: 'button', onclick: () => finish('back') }, 'Back to mods')));
    }
    render();
    document.body.append(d);
    d.showModal();
  });
}

// true when the build may start. Goes to the Mods step when the player chooses to.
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
      h('div', { class: 'mbody' }, h('h3', { id: 'pause-h' }, 'A warning to know about'),
        h('p', { class: 'muted small' }, 'None of these can be switched off from here, so the build goes ahead.'),
        ws.map(w => h('div', { class: 'pause-row' }, h('div', { class: 'issue warn' }, icon('alert'), h('div', null,
          h('div', null, w.x.text), h('div', { class: 'pause-tech' }, techOf(w.x)),
          h('div', { class: 'pause-info' }, icon('info'), w.c.why)))))),
      h('div', { class: 'mfoot' },
        h('button', { class: 'btn', type: 'button', onclick: () => finish('cancel') }, 'Cancel'),
        h('button', { class: 'btn btn-primary', type: 'button', onclick: () => finish('go') }, 'Build')));
    d.addEventListener('close', () => finish('cancel'));
    document.body.append(d);
    d.showModal();
  });
}
