// The page's state: the catalog, the player's choice (a preset, the mods on for each preset, each mod's settings),
// the plan the server works out for that choice, what's selected in the tree, and the build job.
// Views listen for events: 'catalog', 'selection', 'plan', 'selected', 'discs', 'job'.

import { api } from './api.js';
import { debounce } from './dom.js';

const listeners = {};

export const store = {
  catalog: null,          // {items, tree, problems, slots}
  settings: null,         // the saved settings (discs, folders, selection)
  defaults: null,         // {discs, patch_folder}
  info: {},               // version, from_repo, data_dir, user_mods
  preset: null,           // the chosen preset's id
  enabledBy: {},          // preset id -> [mod ids on]
  targetBy: {},           // preset id -> the target chosen (none, cart, emulator)
  saveTargetBy: {},       // preset id -> where it saves (internal, external)
  modSettings: {},        // mod id -> {setting: value}
  plan: null,
  selected: null,         // {type: 'item', id} or {type: 'folder', path: [...]}
  discs: null,            // {discs: {slot: identity}, patch}
  job: null,

  on(evt, fn) { (listeners[evt] = listeners[evt] || []).push(fn); },
  emit(evt, data) { (listeners[evt] || []).forEach(fn => fn(data)); },

  item(id) { return this.catalog && this.catalog.items[id]; },
  presets() {
    return Object.values(this.catalog.items).filter(m => m.kind === 'preset')
      .sort((a, b) => (a.order ?? 50) - (b.order ?? 50) || a.name.localeCompare(b.name));
  },
  showDeveloper() { return !!(this.settings && this.settings.show_developer); },
  setShowDeveloper(on) { return this.saveSettings({ show_developer: !!on }).then(() => this.emit('developer')); },
  presetItem() { return this.item(this.preset); },

  load(state) {
    this.catalog = state.catalog;
    this.settings = state.settings;
    this.defaults = state.defaults;
    this.info = { version: state.version, from_repo: state.from_repo, data_dir: state.data_dir, user_mods: state.user_mods };
    const sel = state.settings.selection || {};
    const presets = this.presets();
    const first = presets.find(p => p.id === 'reference' && !p.developer) || presets.find(p => !p.developer) || presets.find(p => p.status === 'available') || presets[0];
    this.preset = this.item(sel.preset) && this.item(sel.preset).kind === 'preset' ? sel.preset : first && first.id;
    this.enabledBy = sel.enabled_by_preset || {};
    this.targetBy = sel.target_by_preset || {};
    this.saveTargetBy = sel.save_target_by_preset || {};
    this.modSettings = sel.settings || {};
    if (!this.selected) this.selected = this.preset ? { type: 'item', id: this.preset } : null;
    this.job = state.job;
    this.emit('catalog');
    this.refreshPlan(true);
  },

  // the mods on for the chosen preset (its defaults the first time)
  enabled() {
    const p = this.presetItem();
    if (!p) return [];
    if (!this.enabledBy[p.id]) this.enabledBy[p.id] = [...(p.defaults || [])];
    return this.enabledBy[p.id];
  },
  isBuiltIn(id) { const m = this.item(id); return !!(m && m.built_in); },
  isOn(id) {
    const p = this.presetItem();
    return this.isBuiltIn(id) || (!!p && ((p.includes || []).includes(id) || (p.accepts !== 'none' && this.enabled().includes(id) && !this.why(id))));
  },
  isLocked(id) { const p = this.presetItem(); return this.isBuiltIn(id) || (!!p && (p.includes || []).includes(id)); },
  // why the chosen preset can't take this mod (from the plan), or ''
  why(id) { return (this.plan && this.plan.preset === this.preset && this.plan.unavailable && this.plan.unavailable[id]) || ''; },
  // the target chosen for the preset: one of its targets
  target() {
    const p = this.presetItem();
    if (!p) return 'none';
    const t = this.targetBy[p.id];
    return p.targets.includes(t) ? t : p.target;
  },
  // where saves go: one of the target's save targets (internal memory or an external backup cartridge)
  saveTarget() {
    const p = this.presetItem();
    const allowed = ((this.catalog && this.catalog.targets[this.target()]) || {}).saves || ['internal'];
    const t = p && this.saveTargetBy[p.id];
    return allowed.includes(t) ? t : (p && allowed.includes(p.save_target) ? p.save_target : allowed[0]);
  },
  accepts() { const p = this.presetItem(); return !p || p.accepts !== 'none'; },

  selection() {
    return { preset: this.preset, enabled: [...this.enabled()], settings: this.modSettings, target: this.target(), save_target: this.saveTarget() };
  },

  setPreset(id) {
    if (!this.item(id) || this.preset === id) return;
    this.preset = id;
    this.changed();
  },
  toggle(id, on) {
    if (this.isLocked(id)) return;
    const list = this.enabled();
    const i = list.indexOf(id);
    if (on && i < 0) list.push(id);
    if (!on && i >= 0) list.splice(i, 1);
    this.changed();
  },
  setMany(ids, on) {
    const list = this.enabled();
    for (const id of ids) {
      if (this.isLocked(id) || this.why(id)) continue;
      const i = list.indexOf(id);
      if (on && i < 0) list.push(id);
      if (!on && i >= 0) list.splice(i, 1);
    }
    this.changed();
  },
  setTarget(t) {
    const p = this.presetItem();
    if (!p || !p.targets.includes(t) || this.target() === t) return;
    this.targetBy[p.id] = t;
    this.changed();
  },
  setSaveTarget(t) {
    const p = this.presetItem();
    const allowed = ((this.catalog && this.catalog.targets[this.target()]) || {}).saves || [];
    if (!p || !allowed.includes(t) || this.saveTarget() === t) return;
    this.saveTargetBy[p.id] = t;
    this.changed();
  },
  setSetting(id, key, value) {
    (this.modSettings[id] = this.modSettings[id] || {})[key] = value;
    this.changed();
  },
  resetPreset() {
    const p = this.presetItem();
    if (!p) return;
    this.enabledBy[p.id] = [...(p.defaults || [])];
    this.changed();
  },
  select(node) {
    this.selected = node;
    this.emit('selected', node);
  },

  changed() {
    this.emit('selection');
    this.refreshPlan();
    this.persist();
  },

  persist: debounce(function () {
    store.settings.selection = { preset: store.preset, enabled_by_preset: store.enabledBy, settings: store.modSettings,
                                 target_by_preset: store.targetBy, save_target_by_preset: store.saveTargetBy };
    api.saveSettings({ selection: store.settings.selection }).catch(() => {});
  }, 400),

  _planSeq: 0,
  refreshPlan(now) {
    const go = async () => {
      const seq = ++this._planSeq;
      try {
        const plan = await api.plan(this.selection());
        if (seq !== this._planSeq) return;
        this.plan = plan;
        this.emit('plan', plan);
      } catch (e) { console.error(e); }
    };
    if (now) go(); else this._planLater(go);
  },
  _planLater: debounce(fn => fn(), 120),

  async saveSettings(changes) {
    this.settings = await api.saveSettings(changes);
    this.refreshPlan(true);
    return this.settings;
  },

  async refreshDiscs() {
    this.discs = await api.discs();
    this.emit('discs', this.discs);
    return this.discs;
  },
};
