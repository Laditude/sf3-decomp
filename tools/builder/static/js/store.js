// The page's state: the catalog, the player's choice (a template, the mods on for each template, each mod's options (its `settings`)),
// the plan the server works out for that choice, what's selected in the tree, and the build job.
// Views listen for events: 'catalog', 'selection', 'plan', 'selected', 'discs', 'job'.

import { api, post, get, setPcStateHook } from './api.js';
import { setPlatform, setAvailable } from './platform.js';
import { debounce, toast } from './dom.js';
import { t } from './wording.js';

const listeners = {};

export const store = {
  catalog: null,          // {items, tree, problems, slots}
  settings: null,         // the saved settings (discs, folders, selection)
  defaults: null,         // {discs, patch_folder}
  info: {},               // version, from_repo, data_dir, user_mods
  template: null,         // the chosen template's id
  platforms: {},          // /api/state's platforms block: {pc: {available, version, ...}}
  platform: 'saturn',     // 'saturn' or 'pc': which section of the template panel the choice was made in (a saved choice with none is saturn)
  disabledBy: {},         // template id -> [Core's unlocked mod ids switched off]
  enabledBy: {},          // template id -> [mod ids on]
  seenBy: {},             // template id -> [its defaults this choice has taken in] (20 Nov 2026)
  targetBy: {},           // template id -> the target chosen (none, cart, emulator)
  saveTargetBy: {},       // template id -> where it saves (internal, external)
  modSettings: {},        // mod id -> {setting: value}
  configValues: {},       // Config page row key -> value, for the rows that are no catalog Option: a menu row's starting value and the PC's own rows (not part of the plan)
  configPreset: 'definitive',   // (10 Dec 2026, the owner) the Config page's top choice: 'base', 'definitive', 'enhanced' or 'custom'
  configCustom: null,     // the player's own Config selection (a snapshot, see configSnapshot), kept while Base or Definitive is shown
  plan: null,
  selected: null,         // {type: 'item', id} or {type: 'folder', path: [...]}
  discs: null,            // {discs: {slot: identity}, patch}
  job: null,

  on(evt, fn) { (listeners[evt] = listeners[evt] || []).push(fn); },
  emit(evt, data) { (listeners[evt] || []).forEach(fn => fn(data)); },

  item(id) { return this.catalog && this.catalog.items[id]; },
  // pcapp's own state (docs/BUILDER_GUIDE.md "The SF3PC attach contract"): installed is false until the PC install exists
  pcInstalled() { return !!(this.platforms.pc && this.platforms.pc.installed); },
  notePcState(s) {
    if (!s || typeof s.installed !== 'boolean' || !this.platforms.pc) return;
    const was = this.pcInstalled();
    this.platforms.pc = Object.assign({}, this.platforms.pc, s);
    if (was !== s.installed) this.emit('platforms');
  },
  async refreshPc() {                          // re-read GET /api/pc/state; a pcapp without that route leaves the state as it was
    if (!this.pcAvailable()) return;
    try { this.notePcState(await get('/api/pc/state')); } catch (e) { /* keep what /api/state said */ }
  },
  pcAvailable() { return !!(this.platforms.pc && this.platforms.pc.available); },
  templates() {
    return Object.values(this.catalog.items).filter(m => m.kind === 'template')
      .sort((a, b) => (a.order ?? 50) - (b.order ?? 50) || a.name.localeCompare(b.name));
  },
  showDeveloper() { return !!(this.settings && this.settings.show_developer); },
  setShowDeveloper(on) { return this.saveSettings({ show_developer: !!on }).then(() => { this.emit('developer'); this.refreshPlan(true); }); },
  templateItem() { return this.item(this.template); },
  // (10 Dec 2026) the template whose build ID is: its `preset_of` (Enhanced -> definitive), else itself. Every rule about the edition's BUILD (PC, the Definitive's platform rules) tests this
  // (ED1 A, 10 Dec) the templates the PC section offers: the Definitive's build (Definitive, Enhanced) and Base, a template of its own (pcapp refuses it on a Definitive install)
  pcOffered(id) { return ['definitive', 'base-edition'].includes(this.templateBase(id)); },
  templateBase(id) { const m = this.item(id); return (m && m.preset_of) || id; },

  // SEL (a saved selection's form) becomes the page's choice for PLATFORM (a template to keep: FORCETEMPLATE)
  _adopt(sel, platform, forceTemplate) {
    const templates = this.templates();
    // the default template is the one marked "default" (Definitive); a developer template (Base) is the player's choice only with developer items on
    const first = templates.find(p => p.default && !p.developer) || templates.find(p => !p.developer) || templates.find(p => p.status === 'available') || templates[0];
    // a choice saved before 13 Nov 2026 used the keys preset / edition and the template id "reference" (now "base")
    // and (15 Nov 2026) the four Complete templates became Definitive: complete-s1 > definitive-s1 ... complete-pd > definitive-pd
    const OLD_IDS = { reference: 'base', 'complete-s1': 'definitive-s1', 'complete-s2': 'definitive-s2', 'complete-s3': 'definitive-s3', 'complete-pd': 'definitive-pd' };
    const renamed = o => {
      const out = {};
      for (const [k, v] of Object.entries(o || {})) { const n = OLD_IDS[k] || k; if (!(n in out) || n === k) out[n] = v; }
      return out;
    };
    const saved0 = sel.template || sel.edition || sel.preset;
    const saved = OLD_IDS[saved0] || saved0;
    const hidden = id => !!(this.item(id) && this.item(id).developer && !this.showDeveloper());
    this.template = forceTemplate && this.item(forceTemplate) ? forceTemplate : this.item(saved) && this.item(saved).kind === 'template' && !hidden(saved) ? saved : first && first.id;
    this.platform = platform === 'pc' && this.pcOffered(this.template) ? 'pc' : 'saturn';
    setPlatform(this.platform);
    this.enabledBy = renamed(sel.enabled_by_template || sel.enabled_by_edition || sel.enabled_by_preset);
    this.seenBy = renamed(sel.defaults_seen_by_template);
    this.disabledBy = renamed(sel.disabled_by_template);
    this.targetBy = renamed(sel.target_by_template || sel.target_by_edition || sel.target_by_preset);
    this.saveTargetBy = renamed(sel.save_target_by_template || sel.save_target_by_edition || sel.save_target_by_preset);
    this.modSettings = sel.settings || {};
    const st0 = this.modSettings;
    this.modSettings = this._renewed([].concat(...Object.values(this.enabledBy)), st0).settings;
    for (const k of new Set([...Object.keys(this.enabledBy), ...Object.keys(this.disabledBy)])) {
      const o = this._renewed(this.enabledBy[k], st0, this.disabledBy[k]);
      if (this.enabledBy[k]) this.enabledBy[k] = o.enabled;
      if (this.disabledBy[k]) this.disabledBy[k] = o.disabled;
    }
    this.configValues = Object.assign({}, sel.config_values || {});    // (13 Dec 2026, review) a copy: the PC's deletes below mustn't reach the saved Saturn choice
    // (CS3) the rows the PC's page doesn't have (the four sound rows, Sound Channel's Mute): an older choice's values for them are dropped there
    if (this.platform === 'pc') for (const r of (this.catalog.config || {}).rows || []) if (r.saturn_only || (r.pc_n && !(Number(this.configValues[r.key]) < r.pc_n))) delete this.configValues[r.key];
    this.configCustom = this._renewedCustom(sel.config_custom);
    this.configPreset = ['base', 'definitive', 'enhanced', 'custom'].includes(sel.config_preset) ? sel.config_preset : null;
    if (!this.configPreset) this.configPreset = this.sameConfig(this.configSnapshot(), this.configTarget('definitive')) ? 'definitive' : 'custom';
    if (this.configPreset === 'custom' && !this.configCustom) this.configCustom = this.configSnapshot();
  },

  // an older choice in today's items (a saved choice, an exported selection file, a Custom snapshot): {enabled, settings, disabled}, none of
  // the given ones changed. (12 Dec 2026) Weapon Rank's Option "descriptions" became the item Item descriptions (off when Weapon Rank was
  // switched off: DISABLED); (the owner) "Continues through battle" became Unbroken Music's Option Combat
  _renewed(enabled, settings, disabled) {
    let on = [...(enabled || [])], st = Object.assign({}, settings), off = disabled;
    const wr = st['weapon-rank'];
    if (wr && 'descriptions' in wr) {
      const { descriptions, ...rest } = wr;
      st = Object.assign({ 'item-descriptions': { style: descriptions } }, st, { 'weapon-rank': rest });
      if (Array.isArray(off) && off.includes('weapon-rank') && !off.includes('item-descriptions')) off = [...off, 'item-descriptions'];
    }
    if (on.includes('unbroken-music-battle')) {
      on = on.filter(x => x !== 'unbroken-music-battle');
      st['unbroken-music'] = Object.assign({ combat: 'on' }, st['unbroken-music']);
    }
    return { enabled: on, settings: st, disabled: off };
  },
  _renewedCustom(c) {                                       // (configSnapshot's form)
    if (!c || typeof c !== 'object') return null;
    const o = this._renewed(c.on, c.settings, c.off);
    return Object.assign({}, c, { on: o.enabled, off: o.disabled, settings: o.settings });
  },

  load(state) {
    this.catalog = state.catalog;
    this.settings = state.settings;
    this.defaults = state.defaults;
    this.info = { version: state.version, from_repo: state.from_repo, data_dir: state.data_dir, user_mods: state.user_mods, art: state.art || [] };
    this.platforms = state.platforms || {};      // {pc: {available, version, error?, ...}}: what the server attached (SF3PC's pcapp)
    setAvailable(!!(this.platforms.pc && this.platforms.pc.available));
    // (10 Dec 2026) the builder's own settings hold the Saturn's selection and `platform` (kept over a reload); the PC's selection is its profile's
    // (11 Dec 2026, PC Native F1 / F2) the platform that wins is the start's (--platform, state.start_platform) else the saved one, and the Saturn's saved template
    // (a standalone, which the PC doesn't offer) never turns it round: the PC opens on the Definitive until the profile's own template is read (enterPc)
    const sel0 = state.settings.selection || {};
    const wantPc = (state.start_platform || state.settings.platform) === 'pc' && this.pcAvailable();
    const saved0 = this.profileTemplate(sel0);
    const keep = wantPc && !(saved0 && this.item(saved0) && this.pcOffered(saved0)) && this.item('definitive') ? 'definitive' : undefined;
    this._adopt(sel0, wantPc ? 'pc' : 'saturn', keep);
    if (!this.saturnSel) this.saturnSel = wantPc ? JSON.parse(JSON.stringify(Object.assign({}, sel0, { platform: 'saturn' }))) : this.snapshot('saturn');     // (the builder's own settings always hold the Saturn's choice: the saved one, whatever platform opened)
    const first = !this._loaded;
    this._loaded = true;
    if (first && this.platform === 'pc') this.enterPc();               // the page opened on PC: the profile's selection
    if (!this.selected) this.selected = this.template ? { type: 'item', id: this.template } : null;
    this.job = state.job;
    this.emit('catalog');
    if (!(first && this.platform === 'pc')) this.refreshPlan(true);   // (13 Dec 2026: opening on PC, enterPc plans the profile's choice; a second plan at once only slowed the first)
  },

  // the mods on for the chosen template (its defaults the first time)
  enabled() {
    const p = this.templateItem();
    if (!p) return [];
    if (!this.enabledBy[p.id]) this.enabledBy[p.id] = [...(p.defaults || [])];
    // (20 Nov 2026) a default the template gained after this choice was saved (the Films) comes on once; a default the
    // player turned off stays off
    const seen = this.seenBy[p.id] || (this.seenBy[p.id] = []);
    for (const d of p.defaults || []) if (!seen.includes(d)) { seen.push(d); if (!this.enabledBy[p.id].includes(d)) this.enabledBy[p.id].push(d); }
    return this.enabledBy[p.id];
  },
  // Core's unlocked items (Quality of life, and under Features since 10 Dec 2026): on by default, the player can switch each off; the ones switched off are kept per template
  disabled() { const p = this.templateItem(); if (!p) return []; return this.disabledBy[p.id] || (this.disabledBy[p.id] = []); },
  isOptionalCore(id) { const m = this.item(id); return !!(m && m.kind === 'mod' && m.optional_core && !m.built_in && !this.startsOff(id)); },
  setOptional(id, on) {
    const list = this.disabled(), i = list.indexOf(id);
    if (on && i >= 0) list.splice(i, 1);
    if (!on && i < 0) list.push(id);
  },
  isBuiltIn(id) { const m = this.item(id); return !!(m && m.built_in); },
  // Core items (in a locked folder) and Extensions can't be switched by the player: the plan says which are on
  // (11 Dec 2026, the owner, BE4: presets preselect, never force) an item the chosen template leaves OFF to start with ("Not in Base"): Core in the catalog, but here
  // an ordinary choice the player may tick
  startsOff(id) { const p = this.templateItem(); return !!(p && (p.starts_off || []).includes(id)); },
  isCore(id) { const m = this.item(id); return !!(m && m.kind === 'mod' && m.core && !this.startsOff(id)); },
  isExtension(id) { const m = this.item(id); return !!(m && m.extension); },
  currentPlan() { return this.plan && this.plan.template === this.template ? this.plan : null; },
  // why an Extension is on ("on because ..."), or ''
  autoReason(id) { const p = this.currentPlan(); return (p && p.auto && p.auto[id]) || ''; },
  // why a Core quality-of-life item is off by itself (17 Nov 2026: its requirement isn't chosen), or ''
  autoOff(id) { const p = this.currentPlan(); return (p && p.auto_off && p.auto_off[id]) || ''; },
  // a Core entry for a disc or the translation patch folder that isn't linked (the tree leaves it out)
  // (10 Dec 2026, jf1) a choice of an item's setting that needs a disc or an original Japanese disc linked (the Japanese English text font): the link it lacks, else ''
  choiceAway(c) { const p = this.currentPlan(); return p && c && c.needs_linked && !(p.linked || []).includes(c.needs_linked) ? c.needs_linked : ''; },
  notLinked(id) { const p = this.currentPlan(); return !!(p && (p.not_linked || []).includes(id)); },
  // (10 Dec 2026, notes row 6) a Framework item the plan switched on because a chosen item needs it (plan.auto names why): on and
  // fixed while it is needed, as an Extension is; ticked by hand (the asset library case) it is an ordinary choice
  isAutoFramework(id) { const m = this.item(id); return !!(m && (m.framework || (m.with_mods || []).length) && this.autoReason(id) && !this.isBuiltIn(id)); },   // (10 Dec 2026, D8) a Menu row that belongs to a mod on (with_mods) is fixed the same way
  // (10 Dec 2026, the owner's U1) an item still "In development" can't be ticked; only the Developer Template box (settings show_developer,
  // the plan's include_planned) lets one in, to test it. Core, Extension, built-in and template-included items are never held back here (the plan refuses them instead).
  isPlannedBlocked(id) { const m = this.item(id); return !!(m && m.kind === 'mod' && m.status === 'planned' && !m.built_in && !this.isCore(id) && !m.extension && !this.showDeveloper() && !this.isLocked(id)); },
  // ticked ids in the saved choice that are In development now and so left out of the plan (kept in the file: Developer on brings them back)
  plannedDropped() { return this.enabled().filter(id => this.isPlannedBlocked(id)); },
  isOn(id) {
    const p = this.templateItem();
    if (this.isPlannedBlocked(id)) return false;
    if (this.isAutoFramework(id)) return true;
    if (this.isOptionalCore(id)) return !!p && p.accepts !== 'none' && !this.why(id) && !this.notLinked(id) && !this.autoOff(id) && !this.disabled().includes(id);
    if (this.isCore(id) && !this.isBuiltIn(id)) { const pl = this.currentPlan(); return !!(pl && pl.on.includes(id)); }
    return this.isBuiltIn(id) || (!!p && ((p.includes || []).includes(id) || (p.accepts !== 'none' && this.enabled().includes(id) && !this.why(id) && !this.notLinked(id))));
  },
  isOwned(id) { const m = this.item(id); return !!(m && m.hidden && (m.with_mods || []).length); },   // (11 Dec 2026, the Menu retired) a row that comes only with a mod (Sky Tint, Tint Strength): never ticked by hand
  isLocked(id) { const p = this.templateItem(); return this.isBuiltIn(id) || this.isCore(id) || this.isAutoFramework(id) || this.isOwned(id) || (!!p && (p.includes || []).includes(id)); },
  // why the chosen template can't take this mod (from the plan), or ''
  why(id) { return (this.plan && this.plan.template === this.template && this.plan.unavailable && this.plan.unavailable[id]) || ''; },
  // the target chosen for the template: one of its targets
  target() {
    const p = this.templateItem();
    if (!p) return 'none';
    const t = this.targetBy[p.id];
    return p.targets.includes(t) ? t : p.target;
  },
  // where saves go: one of the target's save targets (internal memory or an external backup cartridge)
  saveTarget() {
    const p = this.templateItem();
    const allowed = ((this.catalog && this.catalog.targets[this.target()]) || {}).saves || ['internal'];
    const t = p && this.saveTargetBy[p.id];
    return allowed.includes(t) ? t : (p && allowed.includes(p.save_target) ? p.save_target : allowed[0]);
  },
  accepts() { const p = this.templateItem(); return !p || p.accepts !== 'none'; },

  selection() {
    return { template: this.template, enabled: this.enabled().filter(id => !this.isPlannedBlocked(id)), disabled: [...this.disabled()], settings: this.modSettings, target: this.target(), save_target: this.saveTarget(),
             config_values: this.configValues };      // (CF1) the Saturn menu rows' starting values: the plan turns them into CFG_START_* switches
  },

  // the translation's Option "Voice language priority": the chosen value, else its default ('' when there is no such Option)
  voiceLanguage() {
    const tr = this.item('translation'), vs = tr && (tr.settings || []).find(x => x.id === 'voice_language');
    return ((this.modSettings.translation || {}).voice_language) || (vs && vs.default) || '';
  },
  // the selection in its saved form, for PLATFORM
  snapshot(platform) {
    return JSON.parse(JSON.stringify({ template: this.template, platform, enabled_by_template: this.enabledBy, defaults_seen_by_template: this.seenBy, disabled_by_template: this.disabledBy,
      settings: this.modSettings, target_by_template: this.targetBy, save_target_by_template: this.saveTargetBy, config_values: this.configValues, config_preset: this.configPreset, config_custom: this.configCustom }));
  },
  setTemplate(id, platform = 'saturn') {
    platform = platform === 'pc' ? 'pc' : 'saturn';
    if (!this.item(id) || (this.template === id && this.platform === platform)) return;
    if (platform !== this.platform) return this._switchPlatform(id, platform);
    this.template = id;
    this._quiet = true;            // a template change is not a change to a Config row: Base / Definitive / Custom stay as chosen
    try { this.changed(); } finally { this._quiet = false; }
    if (this.configPreset === 'custom') this.configCustom = this.configSnapshot();
  },
  // (10 Dec 2026, IA3) the page owns the switch between the Saturn and the PC. The Saturn's selection is the builder's own settings; a PC profile's is
  // pcapp's. Entering PC puts the profile's selection in the page; leaving puts the Saturn's back. Neither is ever written into the other.
  _switchPlatform(id, platform) {
    this.flushPersist();                                   // a save waiting is made for the platform it was made on
    if (platform === 'pc') {
      this.saturnSel = this.snapshot('saturn');
      this.template = id;
      this.platform = 'pc';
      this._noteSettings();
      setPlatform('pc');
      this.emit('platform', 'pc');
      post('/api/settings', { platform: 'pc' }).catch(() => {});      // `platform` alone: the profile's selection is not touched
      this.enterPc();
    } else {
      this._adopt(this.saturnSel || this.snapshot('saturn'), 'saturn', id);
      this.saturnSel = null;
      this._pcSeq++;                                       // a profile still being read is dropped
      this._noteSettings();
      this._announce();
      this.persist();                                      // (the builder keeps `platform`; the Saturn's selection is the one it already holds)
    }
  },
  _pcSeq: 0,
  // the PC's selection (the profile in use's; before an install pcapp.json's) is put in the page; none yet: the template's defaults
  async enterPc() {
    const seq = ++this._pcSeq;
    this._pcLoading = true;
    let st = null;
    try { st = await get('/api/pc/state'); } catch (e) { /* no state: the defaults */ }
    if (seq !== this._pcSeq || this.platform !== 'pc') return;
    this._pcLoading = false;
    const sel = st && st.installed && st.profile && st.profile.selection ? st.profile.selection : st && st.selection && typeof st.selection === 'object' ? st.selection : {};
    this.setPcSelection(sel, true);
  },
  // another PC profile's selection (Profiles, Launch) is put in the page: the page's choice for PC, nothing saved.
  // (11 Dec 2026, PC Native R4) a loaded profile switches the card to the profile's own template (a Base profile read while the Definitive card is
  // chosen shows and saves as Base). A template the PC doesn't offer (or the catalog doesn't know) refuses the load with a message and changes nothing
  // (ENTERING: the page is only now opening the PC section, so the card's own defaults stand instead). Returns true when the selection was put in.
  setPcSelection(sel, entering) {
    sel = sel || {};
    const want = this.profileTemplate(sel);
    if (want && want !== this.template && !(this.item(want) && this.item(want).kind === 'template' && this.pcOffered(want))) {
      toast(t('ui.profile.template_not_offered', { template: this.item(want) ? this.item(want).name : want }), 6000);
      if (entering) { this._adopt({}, 'pc', this.template); this._noteSettings(); this._announce(); }
      return false;
    }
    this._adopt(sel, 'pc', want || this.template);
    this._noteSettings();
    this._announce();
    return true;
  },
  // the template id a saved selection names (the old names mapped), or ''
  profileTemplate(sel) {
    const OLD = { reference: 'base', 'complete-s1': 'definitive-s1', 'complete-s2': 'definitive-s2', 'complete-s3': 'definitive-s3', 'complete-pd': 'definitive-pd' };
    const n = (sel && (sel.template || sel.edition || sel.preset)) || '';
    return OLD[n] || n;
  },
  _noteSettings() { if (this.settings) this.settings.platform = this.platform; },
  _announce() {
    setPlatform(this.platform);
    this.emit('platform', this.platform);
    this.emit('catalog');
    this.refreshPlan(true);
  },
  toggle(id, on) {
    if (this.isLocked(id) || (on && this.isPlannedBlocked(id))) return;
    if (this.isOptionalCore(id)) { this.setOptional(id, on); return this.changed(); }
    const list = this.enabled();
    const i = list.indexOf(id);
    if (on && i < 0) list.push(id);
    if (!on && i >= 0) list.splice(i, 1);
    this.changed();
  },
  setMany(ids, on) {
    const list = this.enabled();
    for (const id of ids) {
      if (this.isLocked(id) || this.why(id) || (on && this.isPlannedBlocked(id))) continue;
      if (this.isOptionalCore(id)) { this.setOptional(id, on); continue; }
      const i = list.indexOf(id);
      if (on && i < 0) list.push(id);
      if (!on && i >= 0) list.splice(i, 1);
    }
    this.changed();
  },
  setTarget(t) {
    const p = this.templateItem();
    if (!p || !p.targets.includes(t) || this.target() === t) return;
    this.targetBy[p.id] = t;
    this.changed();
  },
  setSaveTarget(t) {
    const p = this.templateItem();
    const allowed = ((this.catalog && this.catalog.targets[this.target()]) || {}).saves || [];
    if (!p || !allowed.includes(t) || this.saveTarget() === t) return;
    this.saveTargetBy[p.id] = t;
    this.changed();
  },
  setSetting(id, key, value) {
    (this.modSettings[id] = this.modSettings[id] || {})[key] = value;
    this.changed();
  },
  // (10 Dec 2026, OS3) a Config page row's own value (menu rows and the PC's rows have no catalog Option): kept with the choice, not in the plan
  setConfigValue(key, value) {
    this.configValues[key] = value;
    const row = ((this.catalog && this.catalog.config && this.catalog.config.rows) || []).find(r => r.key === key);
    if (!row || !row.pc_only) this.touchConfigPreset();        // the PC's own rows are machine settings: Base, Definitive and Custom leave them alone
    this.emit('config');
    this.persist();
  },
  // the Config page's "Reset this group": the items' ticks and Options go back to the template's own, the row values are dropped
  resetRows(ids, keys) {
    const p = this.templateItem();
    if (!p) return;
    const list = this.enabled();
    for (const id of ids) {
      delete this.modSettings[id];
      if (this.isLocked(id)) continue;
      if (this.isOptionalCore(id)) { this.setOptional(id, true); continue; }
      const want = (p.defaults || []).includes(id), i = list.indexOf(id);
      if (want && i < 0) list.push(id);
      if (!want && i >= 0) list.splice(i, 1);
    }
    for (const k of keys) delete this.configValues[k];
    this.emit('config');
    this.changed();
  },
  // ---- (10 Dec 2026, the owner) Base / Definitive / Custom: the Config page's rows as three whole choices. A change to any row (here or in Mods)
  // while Base or Definitive is on makes it Custom: the shown values plus that change, which replaces the old Custom. The PC's own rows (sf3pc.ini
  // machine settings) are not part of any of them.
  configRowItems() { return [...new Set(((this.catalog && this.catalog.config && this.catalog.config.rows) || []).filter(r => r.item).map(r => r.item))]; },
  configValueKeys() { return ((this.catalog && this.catalog.config && this.catalog.config.rows) || []).filter(r => r.t && !r.pc_only && r.kind !== 'preset').map(r => r.key); },
  // what the Config rows hold now: the ticks (the mods on, and Quality of life items switched off), each item's Options, the menu rows' values
  configSnapshot() {
    const on = this.enabled(), off = this.disabled(), ids = this.configRowItems().filter(id => this.item(id) && !this.isLocked(id));
    const settings = {};
    for (const id of this.configRowItems()) if (this.modSettings[id] && Object.keys(this.modSettings[id]).length) settings[id] = Object.assign({}, this.modSettings[id]);
    const values = {};
    for (const k of this.configValueKeys()) if (k in this.configValues) values[k] = this.configValues[k];
    return { on: ids.filter(id => !this.isOptionalCore(id) && on.includes(id)).sort(), off: ids.filter(id => this.isOptionalCore(id) && off.includes(id)).sort(), settings, values };
  },
  // the snapshot Base or Definitive stands for: Base = the Base template's ticks (all off in the catalog), Quality of life off, the game's own values;
  // Definitive = what the chosen template starts with (the Definitive template's, when the chosen one is Base)
  configTarget(which) {
    const base = this.item('base'), p = this.templateItem(), d = this.item('definitive');
    // Enhanced = the Enhanced template's ticks (the Definitive's and its own; 10 Dec 2026, BE2), whatever template is chosen
    const e = this.item('enhanced');
    const defs = which === 'base' ? (base ? base.defaults || [] : []) : which === 'enhanced' ? ((e || d) || {}).defaults || [] : ((p && p.id !== 'base' && p.id !== 'base-edition' && !p.preset_of ? p : d) || {}).defaults || [];
    const ids = this.configRowItems().filter(id => this.item(id) && !this.isLocked(id));
    // (CF1) Base's values are the original game's (each menu row's `o`); Definitive's are the rows' own defaults (no entry: `d`)
    const values = {};
    if (which === 'base') for (const r of ((this.catalog && this.catalog.config && this.catalog.config.rows) || [])) if (r.start_switch && r.o !== undefined) values[r.key] = r.o;
    return { on: ids.filter(id => !this.isOptionalCore(id) && (defs.includes(id) || (which !== 'base' && this.startsOff(id)))).sort(), off: which === 'base' ? ids.filter(id => this.isOptionalCore(id)).sort() : [], settings: {}, values };
  },
  sameConfig(a, b) { return !!a && !!b && JSON.stringify([a.on, a.off, a.settings, a.values]) === JSON.stringify([b.on, b.off, b.settings, b.values]); },
  // puts a snapshot's ticks, Options and values on the Config rows (locked items stay as their rules say), without turning the choice into Custom
  applyConfigSnapshot(snap) {
    const list = this.enabled();
    for (const id of this.configRowItems()) {
      if (!this.item(id)) continue;
      if (snap.settings[id]) this.modSettings[id] = Object.assign({}, snap.settings[id]); else delete this.modSettings[id];
      if (this.isLocked(id)) continue;
      if (this.isOptionalCore(id)) { this.setOptional(id, !snap.off.includes(id)); continue; }
      const i = list.indexOf(id), want = snap.on.includes(id);
      if (want && i < 0) list.push(id);
      if (!want && i >= 0) list.splice(i, 1);
    }
    for (const k of this.configValueKeys()) delete this.configValues[k];
    Object.assign(this.configValues, snap.values || {});
    this._quiet = true;
    try { this.emit('config'); this.changed(); } finally { this._quiet = false; }
  },
  // the top choice: Base and Definitive keep the player's Custom as it is; Custom brings it back (ticks and values) or, with none yet, keeps what is shown
  setConfigPreset(which) {
    if (this.configPreset === which) return;
    if (this.configPreset === 'custom') this.configCustom = this.configSnapshot();
    if (which === 'custom') { if (this.configCustom) this.applyConfigSnapshot(this.configCustom); else this.configCustom = this.configSnapshot(); }
    else this.applyConfigSnapshot(this.configTarget(which));
    this.configPreset = which;
    this.emit('config');
    this.persist();
  },
  // any change while Base or Definitive is on makes the shown values Custom; while Custom, the snapshot follows
  touchConfigPreset() {
    if (this._quiet || !this.catalog) return;
    if (this.configPreset !== 'custom') { this.configPreset = 'custom'; }
    this.configCustom = this.configSnapshot();
  },
  // the Config page's "Reset all to the preset": the template's own choice, shown as Definitive; Custom is kept
  resetTemplateQuiet(ids = [], keys = []) {
    this._quiet = true;
    try { this.resetTemplate(); this.resetRows(ids, keys); this.applyConfigSnapshot(this.configTarget('definitive')); } finally { this._quiet = false; }
    this.configPreset = 'definitive';
    this.emit('config');
    this.persist();
  },
  resetTemplate() {
    const p = this.templateItem();
    if (!p) return;
    this.enabledBy[p.id] = [...(p.defaults || [])];
    this.seenBy[p.id] = [...(p.defaults || [])];
    this.disabledBy[p.id] = [];
    this.changed();
  },
  // every mod the player can switch off goes off (Core, a template's own items and built-in ones stay)
  deselectAll() {
    const list = this.enabled();
    const keep = list.filter(id => this.isLocked(id));
    list.splice(0, list.length, ...keep);
    const off = this.disabled();                        // Quality of life goes off too (it isn't locked)
    for (const id of Object.keys(this.catalog.items)) if (this.isOptionalCore(id) && !off.includes(id)) off.push(id);
    this.changed();
  },
  // a choice saved by "Export Selection": {format, template, enabled, settings, target, save_target}. Unknown ids are dropped
  // and reported, a Core or locked item stays as it is. Returns {template, kept, dropped}
  importSelection(obj) {
    if (!obj || obj.format !== 'sf3sync-selection' || !Array.isArray(obj.enabled)) throw new Error(t('ui.app.that_file_is_not_a_selection'));
    const tpl = this.item(obj.template);
    // (13 Dec 2026, review) on PC only a template the PC offers
    if (tpl && tpl.kind === 'template' && !(tpl.developer && !this.showDeveloper()) && (this.platform !== 'pc' || this.pcOffered(tpl.id))) this.template = tpl.id;
    const was = this._renewed(obj.enabled, obj.settings, Array.isArray(obj.disabled) ? obj.disabled : []);
    const ids = was.enabled.filter(id => { const m = this.item(id); return m && m.kind === 'mod' && !(m.developer && !this.showDeveloper()) && !(m.status === 'planned' && !m.built_in && !(m.core && !this.startsOff(id)) && !m.extension && !this.showDeveloper()); });
    this.enabledBy[this.template] = ids;
    this.seenBy[this.template] = [...((this.templateItem() || {}).defaults || [])];   // (13 Dec 2026, review) the file's choice as it is: its defaults switched off stay off
    this.disabledBy[this.template] = was.disabled.filter(id => this.isOptionalCore(id));
    for (const [id, vals] of Object.entries(was.settings)) if (this.item(id) && vals && typeof vals === 'object') this.modSettings[id] = Object.assign({}, vals);
    if (obj.config_values && typeof obj.config_values === 'object') this.configValues = Object.assign({}, obj.config_values);
    this.configCustom = this._renewedCustom(obj.config_custom);
    this.configPreset = ['base', 'definitive', 'enhanced', 'custom'].includes(obj.config_preset) ? obj.config_preset : null;
    const p = this.templateItem();
    if (p && p.targets.includes(obj.target)) this.targetBy[p.id] = obj.target;
    if (obj.save_target) this.saveTargetBy[this.template] = obj.save_target;
    this._quiet = true;
    try { this.changed(); } finally { this._quiet = false; }
    if (!this.configPreset) this.configPreset = this.sameConfig(this.configSnapshot(), this.configTarget('definitive')) ? 'definitive' : 'custom';
    if (this.configPreset === 'custom' && !this.configCustom) this.configCustom = this.configSnapshot();
    return { template: this.template, kept: ids.length, dropped: was.enabled.length - ids.length };
  },
  exportSelection() {
    return { format: 'sf3sync-selection', version: 1, template: this.template, enabled: [...this.enabled()], disabled: [...this.disabled()],
             settings: this.modSettings, config_values: this.configValues, config_preset: this.configPreset, config_custom: this.configCustom, target: this.target(), save_target: this.saveTarget() };
  },
  // the discs and the translation's patch folder (saved, then identified again)
  async setDisc(slot, path) {
    const discs = Object.assign({}, this.settings.discs || {}, { [slot]: path });
    await this.saveSettings({ discs });
    await this.refreshDiscs();
    this.refreshPlan(true);
    return this.discs.discs[slot];
  },
  async setPatch(path) {
    await this.saveSettings({ patch_folder: path });
    await this.refreshDiscs();
    this.refreshPlan(true);
  },
  select(node) {
    this.selected = node;
    this.emit('selected', node);
  },

  // a "seed" setting with "draw": true gets a random number the first time its item is on (3 Dec 2026, Single Weapon: drawn per build,
  // not the default 1 for everybody); kept with the choice, shown in the item's options, re-drawn with the New seed button
  drawSeeds() {
    for (const id of this.enabled()) {
      const m = this.item(id);
      for (const s of (m && m.settings) || []) {
        const vals = this.modSettings[id] || {};
        if (s.type === 'seed' && s.draw && !(s.id in vals)) (this.modSettings[id] = vals)[s.id] = 1 + Math.floor(Math.random() * Math.min(s.max || 2147483647, 2147483646));
      }
    }
  },
  changed() {
    this.touchConfigPreset();
    this.drawSeeds();
    this.emit('selection');
    this.refreshPlan();
    this.persist();
  },

  // the debounced save. On the Saturn it is the builder's own selection; on PC the builder passes the selection to pcapp (the profile in use).
  // `platform` is saved in the builder's settings either way. Nothing is saved while a PC profile's selection is still being read.
  persist() { clearTimeout(this._persistTimer); this._persistTimer = setTimeout(() => this.flushPersist(), 400); },
  flushPersist() {
    if (this._persistTimer == null) return;
    clearTimeout(this._persistTimer); this._persistTimer = null;
    if (this._pcLoading && this.platform === 'pc') return;
    const sel = this.snapshot(this.platform);
    if (this.platform !== 'pc') this.settings.selection = sel;
    this._noteSettings();
    post('/api/settings', { selection: sel, platform: this.platform }).catch(() => {});
  },

  _planSeq: 0,
  refreshPlan(now) {
    const go = async () => {
      const seq = ++this._planSeq;
      try {
        const plan = await post('/api/plan', { selection: this.selection(), platform: this.platform });
        if (seq !== this._planSeq) return;
        this.plan = plan;
        this.emit('plan', plan);
      } catch (e) { console.error(e); }
    };
    if (now) go(); else this._planLater(go);
  },
  _planLater: debounce(fn => fn(), 120),
  // the plan for the choice as it stands now (waits for it; the pause dialog needs the answer before it goes on)
  async planNow() {
    const seq = ++this._planSeq;
    const plan = await post('/api/plan', { selection: this.selection(), platform: this.platform });
    if (seq === this._planSeq) { this.plan = plan; this.emit('plan', plan); }
    return this.currentPlan() || plan;
  },

  async saveSettings(changes) {
    this.settings = await post('/api/settings', Object.assign({ platform: this.platform }, changes));
    this.refreshPlan(true);
    return this.settings;
  },

  async refreshDiscs() {
    this.discs = await api.discs();
    this.emit('discs', this.discs);
    return this.discs;
  },
};

setPcStateHook(s => store.notePcState(s));
