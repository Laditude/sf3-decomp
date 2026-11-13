// The right pane, "Your build": the template, what's on, problems, the discs, the limits (shown up front, updated as
// you choose), where the image goes, and the Build button with the reasons it can't run yet.

import { h, clear, icon, badgeFor, fmtNum, toast, confirmBox } from '../dom.js';
import { store } from '../store.js';
import { api, pick } from '../api.js';
import { go } from '../router.js';
import { watchJob } from './log.js';

export function mountSummary(pane) {
  const root = h('div', { class: 'summary' });
  pane.append(root);

  function render() {
    const plan = store.plan, cat = store.catalog;
    if (!plan || !cat) return clear(root, h('p', { class: 'muted' }, 'Working out your build...'));
    const p = cat.items[plan.template];
    const running = store.job && store.job.status === 'running';
    clear(root,
      h('h3', null, 'Your build'),
      // template
      h('div', { class: 'template-card' },
        h('div', { class: 'pname' }, icon('layers'), p.name, h('span', { style: { marginLeft: 'auto' } }, badgeFor(p.status))),
        h('div', { class: 'muted small' }, p.summary)),
      // the target: what the build is for. The limits and warnings follow it
      targetBlock(plan, p, cat),
      saveBlock(plan, cat),
      // limits, up front: they change as you choose
      plan.limits.length ? h('div', { class: 'sum-block' }, h('h4', null, `Limits: ${cat.targets[plan.target].name}`), plan.limits.map(meter)) : null,
      // can it run on a real Saturn? (from the limits above, so it follows each choice)
      hardware(plan),
      // what's on
      changes(plan, cat),
      // problems
      plan.issues.length ? h('div', { class: 'sum-block' }, h('h4', null, 'Check'), plan.issues.map(issue)) : null,
      // the known issues of this build, folded
      knownIssues(plan),
      // discs
      h('div', { class: 'sum-block' },
        h('h4', null, 'Discs', h('a', { class: 'link', href: '#discs' }, 'Discs tab')),
        plan.discs.map(d => h('div', { class: 'disc-row ' + (d.ok ? 'ok' : 'bad') }, icon(d.ok ? 'checkCircle' : 'xCircle'),
          h('div', null, h('div', null, d.name, d.form === 'translated' ? ' (English translation)' : ''),
            h('div', { class: 'what' }, d.ok ? d.game : d.why)))),
        plan.patch ? h('div', { class: 'disc-row ' + (plan.patch.ok ? 'ok' : 'bad') }, icon(plan.patch.ok ? 'checkCircle' : 'xCircle'),
          h('div', null, h('div', null, 'Translation patch folder'),
            h('div', { class: 'what' }, plan.patch.ok ? plan.patch.message : (plan.patch.missing.length ? 'Lacks ' + plan.patch.missing.join(', ') : plan.patch.message)))) : null),
      // what the build uses besides the discs
      (plan.info || []).length ? h('div', { class: 'sum-block' }, h('h4', null, 'The rebuilt game'),
        plan.info.map(x => h('div', { class: 'disc-row ' + (x.ok ? 'ok' : 'bad') }, icon(x.ok ? 'checkCircle' : 'xCircle'),
          h('div', null, x.label, h('div', { class: 'what' }, x.text))))) : null,
      // output
      output(plan),
      // build
      h('div', { class: 'build-box' },
        h('button', { class: 'btn btn-primary btn-big', type: 'button', disabled: !plan.can_build || running, onclick: () => build(plan) },
          running ? [h('span', { class: 'spinner' }), 'Building...'] : [icon('play'), p.status === 'planned' ? `${p.name} is planned` : 'Build']),
        plan.reasons.length ? h('ul', { class: 'reasons' }, plan.reasons.slice(0, 3).map(r => h('li', null, r)),
          plan.reasons.length > 3 ? h('li', { class: 'muted' }, `and ${plan.reasons.length - 3} more`) : null) :
          h('p', { class: 'muted small', style: { margin: 0 } }, 'Writes a .cue and its .bin tracks you can open in an emulator.')),
    );
  }

  ['plan', 'job'].forEach(ev => store.on(ev, render));
  render();
}

// the fold state survives the page redrawing on every choice
const folds = {};
function fold(key, summary, ...kids) {
  return h('details', { class: 'fold', open: !!folds[key], ontoggle: e => { folds[key] = e.target.open; } },
    h('summary', null, summary), kids);
}

// "Runs on a Saturn with: ..." or "Emulator only, because: ...", one line, and the reasons in a fold
function hardware(plan) {
  const hw = plan.hardware;
  if (!hw) return null;
  return h('div', { class: 'sum-block hw' },
    h('h4', null, 'On a real Saturn'),
    h('div', { class: 'issue ' + (hw.runs ? 'info' : 'warn'), 'data-hw': hw.runs ? 'runs' : 'emulator' },
      icon(hw.runs ? 'checkCircle' : 'alert'), h('div', null, hw.line)),
    fold('hw', 'Details', h('div', { class: 'fold-body' }, hw.details.map(d =>
      h('div', { class: 'fold-row ' + d.level }, h('b', null, d.label), h('span', null, d.text)))),
      h('div', { class: 'muted small' }, 'Worked out from the limits above; no hardware testing is behind it.')));
}

// the original bugs this build still has and what its mods say they bring
function knownIssues(plan) {
  const k = plan.known_issues;
  if (!k) return null;
  const orig = k.original || [], mods = k.mods || [];
  const label = `Known issues: ${orig.length} original bug${orig.length === 1 ? '' : 's'}` + (mods.length ? `, ${mods.length} from mods` : '');
  const order = ['left', 'parked', 'candidate', 'fixed-by-option'];
  const names = { left: 'Kept as the original', parked: 'Parked', candidate: 'Known, no fix built yet', 'fixed-by-option': 'Fix is turned off' };
  return h('div', { class: 'sum-block known' },
    h('h4', null, 'Known issues'),
    fold('known', label, h('div', { class: 'fold-body' },
      mods.length ? h('div', { class: 'fold-group' }, h('div', { class: 'fold-title' }, 'From the mods you chose'),
        mods.map(x => h('div', { class: 'fold-row' }, h('b', null, x.name), h('span', null, x.text)))) : null,
      order.map(st => {
        const rows = orig.filter(x => x.status === st);
        return rows.length ? h('div', { class: 'fold-group' }, h('div', { class: 'fold-title' }, `${names[st]} (${rows.length})`),
          rows.map(x => h('div', { class: 'fold-row', title: x.notes || '' }, h('span', null, x.title)))) : null;
      }),
      !orig.length && !mods.length ? h('p', { class: 'muted small' }, 'None known.') : null)));
}

function changes(plan, cat) {
  const groups = {};
  for (const id of plan.on) { const g = cat.items[id].category[0] || 'Other'; groups[g] = (groups[g] || 0) + 1; }
  const n = plan.on.length;
  return h('div', { class: 'sum-block' },
    h('h4', null, `Changes on: ${n}`),
    n ? h('div', { class: 'groups' }, Object.entries(groups).map(([g, k]) => h('div', { class: 'g' },
      h('a', { href: '#build', onclick: e => { e.preventDefault(); store.select({ type: 'folder', path: [g] }); } }, g), h('b', null, k)))) :
      h('p', { class: 'muted small', style: { margin: 0 } }, store.accepts() ? 'None yet: tick mods on the left.' : 'None: this template keeps the original game.'),
    plan.planned.length ? h('p', { class: 'muted small', style: { margin: 0 } }, `${plan.planned.length} of them planned.`) : null,
    plan.built_in && plan.built_in.length && store.accepts() ? h('p', { class: 'muted small', style: { margin: 0 } },
      `${plan.built_in.length} patcher items are already built into the engine.`) : null);
}

// the target selector: No cartridge / 4 MB RAM cartridge / Emulator. A template may allow only some of them
function targetBlock(plan, p, cat) {
  const one = p.targets.length === 1;
  return h('div', { class: 'sum-block' },
    h('h4', null, 'Built for'),
    h('div', { class: 'seg', role: 'radiogroup', 'aria-label': 'What the build is for' },
      Object.keys(cat.targets).map(t => {
        const allowed = p.targets.includes(t), on = plan.target === t;
        return h('button', {
          class: 'seg-btn', type: 'button', role: 'radio', 'aria-checked': String(on), disabled: !allowed || undefined,
          title: allowed ? cat.targets[t].text : `${p.name} isn't built for this.`,
          onclick: () => store.setTarget(t),
        }, cat.targets[t].name);
      })),
    h('div', { class: 'muted small' }, cat.targets[plan.target].text),
    one ? h('div', { class: 'muted small' }, `${p.name} is built for this target only.`) : null);
}

// where saves go: the internal memory or an external backup cartridge, as far as the target allows. The save size
// (in the limits below) is measured against it
function saveBlock(plan, cat) {
  const allowed = plan.save_targets || ['internal'];
  return h('div', { class: 'sum-block' },
    h('h4', null, 'Saves to'),
    h('div', { class: 'seg', role: 'radiogroup', 'aria-label': 'Where the game saves' },
      Object.keys(cat.save_targets).map(t => {
        const ok = allowed.includes(t), on = plan.save_target === t;
        return h('button', {
          class: 'seg-btn', type: 'button', role: 'radio', 'aria-checked': String(on), disabled: !ok || undefined,
          title: ok ? cat.save_targets[t].text : `${cat.targets[plan.target].name} can't save here.`,
          onclick: () => store.setSaveTarget(t),
        }, cat.save_targets[t].name);
      })),
    h('div', { class: 'muted small' }, cat.save_targets[plan.save_target].text),
    allowed.length === 1 ? h('div', { class: 'muted small' }, `${cat.targets[plan.target].name} saves to the internal memory only.`) : null);
}

function issue(x) {
  const fix = x.fix && (x.fix.enable ? h('button', { class: 'btn btn-sm', type: 'button', onclick: () => store.toggle(x.fix.enable, true) }, 'Turn on')
    : x.fix.save_target ? h('button', { class: 'btn btn-sm', type: 'button', onclick: () => store.setSaveTarget(x.fix.save_target) },
        'Use ' + store.catalog.save_targets[x.fix.save_target].name.toLowerCase())
    : x.fix.target ? h('button', { class: 'btn btn-sm', type: 'button', onclick: () => store.setTarget(x.fix.target) },
        'Use ' + store.catalog.targets[x.fix.target].name)
    : x.fix.disable ? h('button', { class: 'btn btn-sm', type: 'button', title: 'Turn off ' + ((store.item(x.fix.disable) || {}).name || ''),
        onclick: () => store.toggle(x.fix.disable, false) }, 'Turn off') : null);
  return h('div', { class: 'issue ' + (x.level === 'bad' ? 'bad' : x.level === 'warn' ? 'warn' : 'info') },
    icon(x.level === 'bad' || x.level === 'warn' ? 'alert' : 'info'), h('div', null, x.text), fix);
}

function meter(l) {
  const about = l.estimate ? 'about ' : '';
  if (l.text !== undefined && l.value === undefined) {
    return h('div', { class: 'meter text' }, h('div', { class: 'mtop' }, h('span', null, l.label), h('span', { class: 'mval' }, l.text)),
      l.note ? h('div', { class: 'mnote' }, l.note) : null);
  }
  const v = l.value, mx = l.max, unit = l.unit ? ' ' + l.unit : '';
  const pct = typeof v === 'number' && typeof mx === 'number' && mx > 0 ? Math.min(100, (v / mx) * 100) : 0;
  return h('div', { class: 'meter' + (l.over ? ' over' : '') },
    h('div', { class: 'mtop' }, h('span', null, l.label),
      h('span', { class: 'mval' }, v === null || v === undefined ? 'not known yet' :
        [about, h('b', null, fmtNum(v)), typeof mx === 'number' ? ` of ${fmtNum(mx)}` : '', unit])),
    typeof mx === 'number' ? h('div', { class: 'bar', role: 'meter', 'aria-valuenow': v ?? 0, 'aria-valuemax': mx, 'aria-label': l.label }, h('span', { style: { width: pct + '%' } })) : null,
    l.note ? h('div', { class: 'mnote' }, l.note) : null);
}

function output(plan) {
  const inp = h('input', { class: 'input mono', value: plan.output_dir || '', 'aria-label': 'Folder for the finished image',
    onchange: e => store.saveSettings({ output_dir: e.target.value.trim() }) });
  return h('div', { class: 'sum-block' },
    h('h4', null, 'Save the image to'),
    h('div', { class: 'row' }, h('div', { class: 'grow' }, inp),
      h('button', { class: 'btn', type: 'button', onclick: async () => {
        try { const p = await pick('folder', inp.value, 'Where should the builder save the disc image?'); if (p) store.saveSettings({ output_dir: p }); }
        catch (e) { toast(e.message); }
      } }, 'Browse')),
    plan.output_name ? h('div', { class: 'muted small' }, `As "${plan.output_name}.cue"`, plan.output_exists ? ' (one is already there: building replaces it)' : '') : null);
}

async function build(plan) {
  let r = await api.build(store.selection(), false);
  if (r.exists) {
    if (!await confirmBox('Replace the image?', `"${plan.output_name}" is already in that folder. Building again replaces it.`, 'Replace')) return;
    r = await api.build(store.selection(), true);
  }
  if (!r.ok) { toast((r.reasons || ['The build could not start.'])[0]); return; }
  store.job = r.job;
  store.emit('job', r.job);
  watchJob(true);
}
