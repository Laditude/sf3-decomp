"""The spell look viewer's emulator side (tools/editor/looks_api.py, the page /looks; 9 Dec 2026, fxv2). The real Beetle Saturn core,
headless, on an image built with the Spell Looks switch (build.py definitive --developer --enable spell-looks,ramcart-cache): it
plays the game's own effect block from a saved cast and returns the frames the game drew. Nothing is drawn by this tool.

    python -I emu/looks_worker.py cast IMAGE.cue OUTDIR [--bram SAVES.bin --file NAME]   make OUTDIR/cast_self.state and cast_enemy.state
                                                          (emu/spell_looks_play.py's find_cast: the owner's save, a party unit's spell
                                                          resolved by X013; the enemy one aims at a monster) and OUTDIR/config.json
    python -I emu/looks_worker.py serve CONFIG.json       the worker the editor server starts: one JSON request a line on stdin,
                                                          one JSON answer a line on stdout (the core is loaded once)
    python -I emu/looks_worker.py clip CONFIG.json OUT --code 0x100B [--target self|enemy] [--stops 0000,0056,029F,23FF] [--backdrop]
                                                          one clip by hand (the same code as a request)

A request: {code, target, frames, every, out, stops?, backdrop?}. From the cast's state X013's effect code (0x06087E7E) and X014's
copy are written `code` (the block, its variant and the look number in bits 12-14: SYNTHETIC until Extended Spells phase 4 makes
spells set them) and the combat plays on with the auto input; from the combat scene's start every `every`-th frame is saved as a PNG.
- stops (a colour label, four RGB555 words dark to bright): the look's row is in the block's own code as two literal words (stops 0,1
  and stops 2,3: fx_look.h's w[1], w[2]); once the block has landed in RAM those words are found (the base look's row from
  fx_looks.h) and written the label's. Only FXL_GRAD rows (a swap's stops are not colours; its mode is not a literal).
- backdrop (SYNTHETIC until the stage site FXL_STAGE exists, fx2): the battle backdrop's 256 colours (CRAM 0x500-0x5FF) put through the
  look's row (fxl_col) in the running state, once, at the start; block 1's own effect never touches them (fx2's finding).
The answer: {ok, frames, files, start (the combat scene's first frame), ran (the code X014 ran with), poked, backdrop, seconds, ...}."""
import os, sys, struct, json, time, argparse
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(HERE)
for p in (HERE, os.path.join(REPO, 'tools'), os.path.join(REPO, 'tools', 'data'), os.path.join(REPO, 'tools', 'builder')):
    sys.path.insert(0, p)
import spell_looks_play as S

POKE_FROM, POKE_TO = 0, 120          # combat frames from the scene's start in which the label's words are written (a stale block in RAM is overwritten at its load)
DEFAULT_SAVE = ('P:/Projects/Modding - SF3 Project/Work/incoming/saves_2026-11-02/ExternalBackupRAM-Sc3-Ch4.bin', 'SFORCE33_05')
BACKDROP = (0x500, 0x5FF)


def row_words(stops):
    """the two literal words a GRAD row keeps in the block's code (fx_look.h FXL_W2): stops 0 | 1 << 16, 2 | 3 << 16"""
    return struct.pack('>II', (stops[0] & 0xFFFF) | (stops[1] & 0xFFFF) << 16, (stops[2] & 0xFFFF) | (stops[3] & 0xFFFF) << 16)


class Viewer:
    def __init__(self, config):
        import banks_s1test as T, transl_values
        self.cfg = json.load(open(config, encoding='utf-8'))
        self.h = T.host(self.cfg['image'], '4mb')
        self.head = transl_values.read_modules(self.cfg['image'], ('X014',))['X014'][:16]
        self.casts = {}
        self.rows = S.rows()
        self.base = os.path.dirname(os.path.abspath(config))

    def cast(self, target):
        if target not in self.casts:
            self.casts[target] = open(os.path.join(self.base, self.cfg['casts'][target]), 'rb').read()
        return self.casts[target]

    def clip(self, req):
        import lockstep, beetle
        h, t0 = self.h, time.time()
        code = int(req['code'])
        blk = S.SLOT.get(code & 0xFF)
        look = (code >> 12) & 7
        row = self.rows.get((blk, look)) if look else None
        out = req['out']
        os.makedirs(out, exist_ok=True)
        frames, every = int(req.get('frames', 480)), max(1, int(req.get('every', 2)))
        stops = req.get('stops')
        res = dict(ok=True, code=code, block=blk, look=look, poked=None, backdrop=None)
        want = None
        if stops:
            if not row: return dict(ok=False, error='a colour label needs a look (the base effect has no row)')
            if row[1] != 1: return dict(ok=False, error='this look is a hue swap: its stops are not colours (only gradient looks take a label)')
            want = (row_words(row[4]), row_words(stops))
            res['poke_from'] = [hex(x) for x in row[4]]
        h.load_state(self.cast(req.get('target', 'self')))
        orig = h.r16(S.FX_CODE)
        h.write(S.FX_CODE, struct.pack('>H', code))
        p = h.r32(S.X014_FXPTR) if h.read(S.X014_BASE, 16) == self.head else 0
        if 0x06088000 <= p < 0x060A0000 and h.r16(p) == orig: h.write(p, struct.pack('>H', code))
        start, files, ran = None, [], None
        new_row = None
        for f in range(20000):
            h.buttons = lockstep.auto_buttons(h, f)
            h.run(1)
            x014 = h.read(S.X014_BASE, 16) == self.head
            st = h.r32(S.X014_STATE) if x014 else 0
            if start is None and x014 and st and st < 0x01000000 and not st & 0xFFFF: start = f
            if start is None: continue
            d = f - start
            if ran is None and x014 and h.r16(S.EF_CODE) != 0xFFFF: ran = h.r16(S.EF_CODE)
            if want and POKE_FROM <= d <= POKE_TO:
                blob = h.read(S.BLOCK_AT, S.BLOCK_CODE)
                i = blob.find(want[0])
                if i >= 0 and i % 4 == 0:
                    h.write(S.BLOCK_AT + i, want[1])
                    if res['poked'] is None: res['poked'] = d
                elif blob.find(want[1]) >= 0 and res['poked'] is None: res['poked'] = d
            if req.get('backdrop') and row and d == 1:
                raw = h.state_bytes()
                o, nb = cram_at(raw)
                cram = list(struct.unpack('>2048H', beetle.be16_words(raw[o:o + nb])))
                use = (row[0], row[1], row[2], row[3], tuple(stops) if stops else row[4])
                n = 0
                for k in range(BACKDROP[0], BACKDROP[1] + 1):
                    c = S.fxl_col(use, cram[k], 0)
                    n += c != cram[k]; cram[k] = c
                res['backdrop'] = n
                h.load_state(patch_cram(raw, cram))     # the state with its CRAM words replaced (fx2/make_pics.py)
            if d >= 0 and d % every == 0:
                fn = os.path.join(out, f'{d // every:04d}.png')
                h.screenshot(fn); files.append(os.path.basename(fn))
            if d >= frames: break
        res.update(frames=len(files), files=files, start=start, ran=ran, seconds=round(time.time() - t0, 1), every=every,
                   size=list(h.frame[1:3]) if h.frame else None)
        if start is None: res.update(ok=False, error='the combat scene was not reached')
        elif want and res['poked'] is None: res.update(ok=False, error="the look's row was not found in the block's code in RAM (is the image built with Spell Looks?)")
        elif ran is not None and ran != code: res.update(ok=False, error=f'X014 ran the effect with {ran:#06x}, not {code:#06x}')
        return res


def cram_at(state):
    """(offset of the VDP2 CRAM variable in the raw state, its length)"""
    d = state
    p = 32
    while p + 36 <= len(d):
        name = d[p:p + 32].rstrip(b'\0').decode('latin1'); ln = struct.unpack('<I', d[p + 32:p + 36])[0]
        body0 = p + 36; q = 0
        if name == 'VDP2':
            while q < ln:
                nl = d[body0 + q]; vn = d[body0 + q + 1:body0 + q + 1 + nl].decode('latin1')
                vs = struct.unpack('<I', d[body0 + q + 1 + nl:body0 + q + 5 + nl])[0]
                if vn == 'CRAM': return body0 + q + 5 + nl, vs
                q += 5 + nl + vs
        p += 36 + ln
    raise RuntimeError('no VDP2 CRAM in the state')


def patch_cram(state, words):
    import beetle
    o, n = cram_at(state)
    return state[:o] + beetle.be16_words(struct.pack('>2048H', *words)) + state[o + n:]


def make_casts(image, out, bram, name, frames=20000):
    import types
    os.makedirs(out, exist_ok=True)
    cfg = dict(image=image.replace('\\', '/'), casts={}, bram=bram, file=name, made=time.strftime('%Y-%m-%d %H:%M'))
    for target in ('self', 'enemy'):
        a = types.SimpleNamespace(image=image, bram=bram, file=name, cart='4mb', frames=frames, enemy=target == 'enemy')
        r = S.boot(a, os.path.join(out, 'boot_' + target))
        if not r: print('NOT BOOTED'); return 1
        blob = S.find_cast(r, a, lambda t: print(f'[{target}] {t}', flush=True))
        if blob is None: print(f'no {target} cast in {frames} frames'); return 1
        fn = f'cast_{target}.state'
        open(os.path.join(out, fn), 'wb').write(blob); cfg['casts'][target] = fn
        r.h.close()
    json.dump(cfg, open(os.path.join(out, 'config.json'), 'w', encoding='utf-8'), indent=1)
    print('config', os.path.join(out, 'config.json'))
    return 0


def serve(config):
    proto = sys.stdout
    sys.stdout = sys.stderr                      # a stray print must not break the line protocol
    v = Viewer(config)
    print(json.dumps(dict(ready=True)), file=proto, flush=True)
    for line in sys.stdin:
        line = line.strip()
        if not line: continue
        try:
            ans = v.clip(json.loads(line))
        except Exception as e:
            import traceback; traceback.print_exc()
            ans = dict(ok=False, error=f'{type(e).__name__}: {e}')
        print(json.dumps(ans), file=proto, flush=True)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    sub = ap.add_subparsers(dest='cmd', required=True)
    c = sub.add_parser('cast'); c.add_argument('image'); c.add_argument('out')
    c.add_argument('--bram', default=DEFAULT_SAVE[0]); c.add_argument('--file', default=DEFAULT_SAVE[1])
    s = sub.add_parser('serve'); s.add_argument('config')
    k = sub.add_parser('clip'); k.add_argument('config'); k.add_argument('out')
    k.add_argument('--code', type=lambda x: int(x, 0), required=True); k.add_argument('--target', default='self')
    k.add_argument('--stops'); k.add_argument('--backdrop', action='store_true')
    k.add_argument('--frames', type=int, default=480); k.add_argument('--every', type=int, default=2)
    a = ap.parse_args()
    if a.cmd == 'cast': sys.exit(make_casts(a.image, a.out, a.bram, a.file))
    if a.cmd == 'serve': serve(a.config); return
    v = Viewer(a.config)
    r = v.clip(dict(code=a.code, target=a.target, out=a.out, frames=a.frames, every=a.every, backdrop=a.backdrop,
                    stops=[int(x, 16) for x in a.stops.split(',')] if a.stops else None))
    print({k_: v_ for k_, v_ in r.items() if k_ != 'files'})
    sys.exit(0 if r['ok'] else 1)


if __name__ == '__main__':
    main()
