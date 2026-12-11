// The SF3 look of the Config page (10 Dec 2026, cfg2): the game's own window frame, window body, slider, cursor and text font, cut from the
// player's own disc by the theme generator (tools/builder/theme.py) and served as GET /theme/manifest.json + /theme/<file>. Nothing of it is
// in the repo. With no S3 disc linked (or a failed cut) the manifest says {"ready": false} and the page keeps the builder's plain look: the
// same markup, the class `sf3` off.
//
// The manifest (version 1): font {family, url}; frame {url, slice [l, t, r, b]} (a 9-slice for CSS border-image); body {url}; track {url,
// cap [l, r]}; knob {url}; cursor {fill, line, gap}; text {fill, outline, shadow, heading, tag, dim}; window {hues, brightness_step,
// default {colour, brightness, transparency}} and, when it carries the game's table, window.table (96 numbers, X003's hue table).
// `dir` (the folder, for the PC) is ignored here.
//
// Window Colour, Brightness and Transparency turn the frame and the body as X003 does (x003_window_colours 0x06036B40): the hue picks three
// table entries, each channel is a mix of the three, and the brightness adds (Brightness - 8) to every channel (5-bit values, clamped).
// The frame and body pictures are the default look (colour 12, brightness 8: no turn), so the turn is applied to their colours.

const state = { fonts: null, frameData: null, scaledKey: '', scaledVal: null, ready: false, m: null, tried: false, loading: null, base: null, listeners: new Set(), look: null, key: '' };
const LOOK0 = { colour: 12, brightness: 8, transparency: 8 };

export const sf3 = {
  get ready() { return state.ready; },
  get settled() { return state.tried; },     // the manifest has been asked for: the page draws (themed or plain) without a flash of the other
  get manifest() { return state.m; },
  onChange(fn) { state.listeners.add(fn); return () => state.listeners.delete(fn); },
  // (re)reads the manifest; resolves to ready. Called when the page is first shown and when the linked discs change.
  load(force) {
    if (state.loading && !force) return state.loading;
    state.loading = (async () => {
      let m = null;
      try {
        const r = await fetch('/theme/manifest.json', { cache: 'no-store' });
        if (r.ok) m = await r.json();
      } catch (e) { m = null; }
      if (!m || m.version !== 1 || !m.ready || !m.frame || !m.body || !m.track || !m.knob) { setReady(false, null); return false; }
      try {
        const [frame, body, track, knob] = await Promise.all([m.frame.url, m.body.url, m.track.url, m.knob.url].map(loadImg));
        if (m.font && m.font.url) {
          try { const ff = new FontFace(m.font.family || 'SF3 Text', `url(${m.font.url})`); await ff.load(); document.fonts.add(ff); } catch (e) { /* the system font stands in */ }
          // (10 Dec 2026) one font per device scale: the page draws a game pixel as k whole device pixels and the outlines are grid-snapped to those lines
          state.fonts = {};
          await Promise.all(Object.entries(m.font.scales || {}).map(async ([k, u]) => {
            try { const fk = new FontFace(`${m.font.family || 'SF3 Text'} k${k}`, `url(${u})`); await fk.load(); document.fonts.add(fk); state.fonts[k] = `${m.font.family || 'SF3 Text'} k${k}`; } catch (e) { /* the default scale's font stands in */ }
          }));
        }
        let idx = null;
        if (m.frame.index_url && m.body.index_url && m.window && m.window.hue_table && m.window.frame_words && m.window.body_words) {
          try { const [fi, bi] = await Promise.all([m.frame.index_url, m.body.index_url].map(loadImg)); idx = { frame: indexOf(fi), body: indexOf(bi), w: fi.width, h: fi.height, bw: bi.width, bh: bi.height }; } catch (e) { idx = null; }
        }
        state.base = { frame: pixels(frame), body: pixels(body), track, knob, idx };
        state.key = '';
        setReady(true, m);
        return true;
      } catch (e) { setReady(false, null); return false; }
    })();
    return state.loading;
  },
  // (10 Dec 2026) the pictures and the font for K device pixels a game pixel: the frame and the slider's track scaled by whole pixels with no
  // smoothing (a border-image on the page is drawn smoothed whatever image-rendering says: its 8 pixel slices were stretched 2x and blended
  // with the transparent centre, which is the grey rim inside the windows), so the browser maps image pixels to device pixels one to one.
  // -> {font, frame, slice, track, trackSlice}: values for the CSS variables of one .cfgb
  scaled(k) {
    k = Math.max(1, Math.round(k) || 1);
    const key = state.key + '|' + k;
    if (state.scaledKey === key && state.scaledVal) return state.scaledVal;
    const m = state.m, sl = (m.frame.slice || [8, 8, 8, 8]), cap = (m.track.cap && m.track.cap[0]) || 4;
    const fc = canvas(state.frameData.width, state.frameData.height); fc.getContext('2d').putImageData(state.frameData, 0, 0);
    const font = (state.fonts && (state.fonts[String(k)] || state.fonts['2'])) ? `"${state.fonts[String(k)] || state.fonts['2']}"` : `"${(m.font && m.font.family) || 'SF3 Text'}"`;
    state.scaledVal = { font, frame: url(nearest(fc, k).toDataURL()), slice: sl.map(n => n * k).join(' '), track: url(nearest(state.base.track, k).toDataURL()), trackSlice: String(cap * k) };
    state.scaledKey = key;
    return state.scaledVal;
  },
  // window look: {colour 0-23, brightness 0-15, transparency 0-15}; sets the CSS variables of the page
  setLook(look) {
    state.look = Object.assign({}, LOOK0, (state.m && state.m.window && state.m.window.default) || {}, look || {});
    if (state.ready) applyLook();
  },
};

function setReady(r, m) {
  state.ready = r; state.m = m; state.tried = true;
  const root = document.documentElement;
  if (r) { applyStatic(); applyLook(); }
  else for (const k of [...root.style]) if (k.startsWith('--sf3-')) root.style.removeProperty(k);
  for (const fn of state.listeners) fn(r);
}

// the grey index pictures hold one palette number a pixel in the red channel (0 = transparent in the frame)
function indexOf(img) { const d = pixels(img).data.data, o = new Uint8Array(img.width * img.height); for (let i = 0; i < o.length; i++) o[i] = d[i * 4]; return o; }
function loadImg(src) { return new Promise((res, rej) => { const i = new Image(); i.onload = () => res(i); i.onerror = rej; i.src = src; }); }
// SRC (a canvas or an image) enlarged K times, each pixel a K x K block
function nearest(src, k) {
  const w = src.width, h = src.height, c = canvas(w * k, h * k), g = c.getContext('2d');
  g.imageSmoothingEnabled = false; g.drawImage(src, 0, 0, w * k, h * k);
  return c;
}
function canvas(w, h) { const c = document.createElement('canvas'); c.width = w; c.height = h; return c; }
function pixels(img) { const c = canvas(img.width, img.height), x = c.getContext('2d'); x.drawImage(img, 0, 0); return { w: img.width, h: img.height, data: x.getImageData(0, 0, img.width, img.height) }; }
const css = (k, v) => document.documentElement.style.setProperty(k, v);
const url = u => `url("${u}")`;

// the parts that do not turn with the window colour
function applyStatic() {
  const m = state.m, tx = m.text || {}, cu = m.cursor || {};
  css('--sf3-font', `"${(m.font && m.font.family) || 'SF3 Text'}"`);
  css('--sf3-track', url(m.track.url));
  css('--sf3-knob', url(m.knob.url));
  css('--sf3-track-cap', String((m.track.cap && m.track.cap[0]) || 4));
  css('--sf3-text', tx.fill || '#fff'); css('--sf3-text-outline', tx.outline || 'rgba(0,0,0,.35)'); css('--sf3-text-shadow', tx.shadow || '#000');
  // the manifest's names: heading = the yellow of the keys and the cursor, tag = the cyan of the sub-headings and the PC tag (the 25 Nov
  // mockup's colours 6 and 5); it has no green ("Your pages") or orange (In development): the mockup's own (colours 4 and 9) stand in
  css('--sf3-keys', tx.heading || cu.line || '#f0e807'); css('--sf3-heading', tx.tag || '#00a2e0'); css('--sf3-dim', tx.dim || '#7c7c7c');
  css('--sf3-tag', tx.green || '#1faa17'); css('--sf3-dev', tx.dev || '#f06400'); css('--sf3-pc', tx.tag || '#00a2e0');
  css('--sf3-cur-fill', cu.fill || 'rgba(224,224,224,.5)'); css('--sf3-cur-line', cu.line || '#f0e807');
  css('--sf3-cur-gap', String(cu.gap == null ? 1 : cu.gap));
  const s = (m.frame.slice || [8, 8, 8, 8]);
  css('--sf3-slice', s.join(' ')); css('--sf3-slice-w', s.map(n => n + 'px').join(' '));
}

const clamp5 = v => (v < 0 ? 0 : v > 31 ? 31 : v);
// X003's window palette turn on one 5-bit colour (r, g, b): colour = Window Colour (0-23), ad = Brightness - 8
function turn(table, hue, ad, r, g, b) {
  const k = ((hue + 12) % 24) * 4, t0 = table[k % 96], t1 = table[(k + 32) % 96], t2 = table[(k + 64) % 96];
  return [clamp5(Math.floor((t0 * r + t2 * g + t1 * b) / 31) + ad), clamp5(Math.floor((t1 * r + t0 * g + t2 * b) / 31) + ad), clamp5(Math.floor((t2 * r + t1 * g + t0 * b) / 31) + ad)];
}
// without the game's table: scale the colours by the hue's swatch against the default hue's, and add the brightness
function swatch(hex) { const n = parseInt(hex.slice(1), 16); return [n >> 16 & 255, n >> 8 & 255, n & 255]; }

function recolour(base, look, sprite) {
  const w = state.m.window || {}, table = w.table || w.hue_table, out = new ImageData(base.w, base.h), src = base.data.data, dst = out.data, ad = look.brightness - 8;
  const hues = w.hues || [], a = hues[look.colour] && /^#/.test(hues[look.colour]) ? swatch(hues[look.colour]) : null, b = hues[LOOK0.colour] && /^#/.test(hues[LOOK0.colour]) ? swatch(hues[LOOK0.colour]) : null;
  for (let i = 0; i < src.length; i += 4) {
    dst[i + 3] = src[i + 3];
    if (!src[i + 3]) continue;
    if (table && table.length >= 96) {
      // displayed 8-bit colour -> the 5-bit colour RAM value (sprites are shown as (v << 3) x 31 / 32), turned, and back
      const f = sprite ? c => clamp5(Math.round(c * 32 / 248)) : c => clamp5(c >> 3), g = sprite ? v => (v << 3) * 31 >> 5 : v => v << 3;
      const c = turn(table, look.colour, ad, f(src[i]), f(src[i + 1]), f(src[i + 2]));
      dst[i] = g(c[0]); dst[i + 1] = g(c[1]); dst[i + 2] = g(c[2]);
    } else {
      for (let j = 0; j < 3; j++) {
        const r = a && b && b[j] ? a[j] / b[j] : 1;
        dst[i + j] = Math.max(0, Math.min(255, Math.round(src[i + j] * r + ad * 8)));
      }
    }
  }
  return out;
}

// the mockup's own way: the index pictures with the window palette words, turned by X003's table (Window Colour) and lightened (Brightness - 8)
function indexed(look, frame) {
  const w = state.m.window, ix = state.base.idx;
  if (!ix || !w.hue_table || w.hue_table.length < 96) return null;
  const words = frame ? w.frame_words : w.body_words, ad = look.brightness - 8;
  const pal = words.map(x => {
    const c = turn(w.hue_table, look.colour, ad, x & 31, x >> 5 & 31, x >> 10 & 31);
    return frame ? c.map(v => (v << 3) * 31 >> 5) : c.map(v => v << 3);
  });
  const W = frame ? ix.w : ix.bw, H = frame ? ix.h : ix.bh, src = frame ? ix.frame : ix.body, out = new ImageData(W, H);
  for (let i = 0; i < src.length; i++) {
    const p = src[i];
    if (frame && !p) continue;
    const c = pal[p] || [0, 0, 0];
    out.data[i * 4] = c[0]; out.data[i * 4 + 1] = c[1]; out.data[i * 4 + 2] = c[2]; out.data[i * 4 + 3] = 255;
  }
  return out;
}

function applyLook() {
  const look = state.look || (state.look = Object.assign({}, LOOK0, (state.m.window || {}).default || {}));
  const key = [look.colour, look.brightness, look.transparency].join(',');
  if (key === state.key) return;
  state.key = key;
  const def = look.colour === LOOK0.colour && look.brightness === LOOK0.brightness;
  const fr = indexed(look, true) || (def ? state.base.frame.data : recolour(state.base.frame, look, true)), bd = indexed(look, false) || (def ? state.base.body.data : recolour(state.base.body, look, false));
  state.frameData = fr;
  const fc = canvas(state.base.frame.w, state.base.frame.h); fc.getContext('2d').putImageData(fr, 0, 0);
  const bc = canvas(state.base.body.w, state.base.body.h); bc.getContext('2d').putImageData(bd, 0, 0);
  // the body is a 320 x 240 gradient: the game fixes it to the screen; each window here tiles it mirrored, as the 25 Nov mockup does
  const W = bc.width, H = bc.height, tc = canvas(W * 2, H * 2), tx = tc.getContext('2d');
  for (const [sx, sy, ox, oy] of [[1, 1, 0, 0], [-1, 1, W * 2, 0], [1, -1, 0, H * 2], [-1, -1, W * 2, H * 2]]) { tx.setTransform(sx, 0, 0, sy, ox, oy); tx.drawImage(bc, 0, 0); }
  css('--sf3-frame', url(fc.toDataURL()));
  css('--sf3-bodyt', url(tc.toDataURL())); css('--sf3-bodyt-size', `${W * 2}px ${H * 2}px`);
  css('--sf3-bop', ((31 - look.transparency) / 32).toFixed(5));
  // the lines of boxes and rules are the frame's own colours: the light edge and the heading rule
  const px = (x, y) => { const o = (y * fr.width + x) * 4; return `rgb(${fr.data[o]},${fr.data[o + 1]},${fr.data[o + 2]})`; };
  const mx = fr.width >> 1;
  css('--sf3-edge', px(mx, 2)); css('--sf3-rule', px(mx, Math.min(7, fr.height - 1))); css('--sf3-pipbg', px(mx, 6));
}
