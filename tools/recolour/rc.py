"""Integer recolour exactly as src/cart/recolour.c (for previews and tests)."""
import sys, struct
import os
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'patches', 'sf3x'))
def to_hsv(c):
    r, g, b = c & 31, (c >> 5) & 31, (c >> 10) & 31
    r, g, b = r << 3 | r >> 2, g << 3 | g >> 2, b << 3 | b >> 2
    mx, mn = max(r, g, b), min(r, g, b); d = mx - mn
    v = mx; s = d * 255 // mx if mx else 0
    def sdiv(a, b): q = abs(a) // abs(b); return q if (a >= 0) == (b >= 0) else -q
    if not d: h = 0
    elif mx == r: h = (360 + sdiv(60 * (g - b), d)) % 360
    elif mx == g: h = 120 + sdiv(60 * (b - r), d)
    else: h = 240 + sdiv(60 * (r - g), d)
    return h, s, v
def from_hsv(h, s, v):
    if not s: r = g = b = v
    else:
        reg = h // 60; rem = (h % 60) * 255 // 60
        p = v * (255 - s) // 255; q = v * (255 - s * rem // 255) // 255; t = v * (255 - s * (255 - rem) // 255) // 255
        r, g, b = [(v, t, p), (q, v, p), (p, v, t), (p, q, v), (t, p, v), (v, p, q)][min(reg, 5)]
    r, g, b = (r * 31 + 127) // 255, (g * 31 + 127) // 255, (b * 31 + 127) // 255
    return 0x8000 | b << 10 | g << 5 | r
def rules_bytes(rules):
    from build_sf3x import recolour_rule
    return [recolour_rule(r) for r in rules]
def mapper(rules):
    rb = rules_bytes(rules)
    cache = {}
    def f(c):
        if not c & 0x8000 or c == 0x8000: return c
        if c in cache: return cache[c]
        h, s, v = to_hsv(c); out = c
        for r in rb:
            lo, hi = struct.unpack('>HH', r[0:4])
            if lo != 0xFFFF and ((h < lo or h > hi) if lo <= hi else (h < lo and h > hi)): continue
            if s < r[4] or s > r[5] or v < r[6] or v > r[7]: continue
            nh = struct.unpack('>H', r[8:10])[0]; nh = h if nh == 0xFFFF else nh
            ns = r[10] if r[10] != 0xFF else s * r[11] // 64
            nv = v * r[12] // 64 + r[13]
            out = from_hsv(nh % 360, min(255, ns), min(255, nv)); break
        cache[c] = out; return out
    return f
