"""The spell look viewer's API (static/looks.html, docs/BUILDER_GUIDE.md "Spell look viewer"): the owner picks a spell, a target, a colour
label and the backdrop, and sees the game itself draw the effect. The emulator core runs in its own process (emu/looks_worker.py, started
on first use, one request a line): the editor server only holds the page, the catalogue, the clip cache and the frames' files.
Everything the page shows is a PNG the real game (Beetle Saturn, an image built with Spell Looks) drew; the clip is looped by the page
(a live stream is not worth it, see the guide). Cached under WORK/editor_cache/looks:
    config.json (the image and the two casts: `python -I emu/looks_worker.py cast IMAGE.cue WORK/editor_cache/looks`),
    clips/<key>/NNNN.png + clip.json (a clip's key = its request)."""
import os, sys, json, re, hashlib, subprocess, threading, time, shutil
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..', '..'))
KEEP_CLIPS = 24

# the 14 built looks (fx_looks.h; the sheet "New spell looks"): name, element, effect code (the look in bits 12-14), the base code it
# is a look of, the label the row is as built. SYNTHETIC: no spell makes a look code until Extended Spells phase 4.
LOOKS = [
    ('Berserk', 'Fire', 0x100B, 0x000B, 'Flame'),
    ('Endure!', 'Fire', 0x200B, 0x000B, 'Rose gold'),
    ('Barrier', 'Earth', 0x330B, 0x030B, 'Barrier'),
    ('Meditation', 'Ice', 0x430B, 0x030B, 'Meditation (white, green, gold)'),
    ('Doom', 'Dark', 0x2005, 0x0005, 'Murk green'),
    ('Miasma', 'Poison', 0x1005, 0x0005, 'Blue to green (hue swap)'),
    ('Bubonic Rot', 'Poison', 0x1005, 0x0005, 'Blue to green (hue swap)'),
    ('Raise', 'Dark', 0x3005, 0x0005, 'Dawn'),
    ('Resurrection', 'Dark', 0x3005, 0x0005, 'Dawn'),
    ('Reanimate', 'Dark', 0x4005, 0x0005, 'Ash'),
    ('Sand Blast', 'Earth', 0x101E, 0x001E, 'Sand'),
    ('Storm Breath', 'Wind', 0x201E, 0x001E, 'Gale'),
    ('Evil Breath', 'Dark', 0x301E, 0x001E, 'Shadow violet'),
    ('Bright Breath', 'Light', 0x401E, 0x001E, 'Radiance'),
]
BASES = {0x000B: 'Attack (block 1)', 0x030B: 'Resist (block 1)', 0x0005: 'Soul Steal (block 46)', 0x001E: 'Fire Breath (block 27)'}
SWAP_LOOKS = {0x1005}                       # block 46 look 1: FXL_SWAP, not a gradient


class Looks:
    def __init__(self, work):
        self.work = work
        self.dir = os.path.join(work, 'editor_cache', 'looks')
        self.lock = threading.Lock()
        self.proc = None
        self.labels = json.load(open(os.path.join(HERE, 'looks_labels.json'), encoding='utf-8'))

    def config(self):
        p = os.path.join(self.dir, 'config.json')
        return json.load(open(p, encoding='utf-8')) if os.path.exists(p) else None

    def catalog(self):
        cfg = self.config()
        looks = [dict(name=n, element=e, code=c, base=b, label=l, swap=c in SWAP_LOOKS) for n, e, c, b, l in LOOKS]
        ready = bool(cfg) and os.path.exists(cfg.get('image', '')) and all(
            os.path.exists(os.path.join(self.dir, f)) for f in cfg.get('casts', {}).values()) and len(cfg.get('casts', {})) == 2
        return dict(ready=ready, image=cfg and cfg.get('image'), made=cfg and cfg.get('made'), looks=looks,
                    bases=[dict(code=c, name=n) for c, n in BASES.items()], labels=self.labels,
                    setup=None if ready else
                    'python -I emu/looks_worker.py cast "<IMAGE.cue built with Spell Looks>" "%s"' % self.dir.replace('\\', '/'))

    # ---- the worker ------------------------------------------------------------------------------------------
    def _worker(self):
        if self.proc and self.proc.poll() is None: return self.proc
        cfg = os.path.join(self.dir, 'config.json')
        self.proc = subprocess.Popen([sys.executable, '-I', os.path.join(ROOT, 'emu', 'looks_worker.py'), 'serve', cfg],
                                     stdin=subprocess.PIPE, stdout=subprocess.PIPE, text=True, bufsize=1, cwd=ROOT)
        ready = json.loads(self.proc.stdout.readline() or '{}')
        if not ready.get('ready'): raise RuntimeError('the emulator worker did not start (see the editor server console)')
        return self.proc

    def _ask(self, req):
        p = self._worker()
        p.stdin.write(json.dumps(req) + '\n'); p.stdin.flush()
        line = p.stdout.readline()
        if not line: raise RuntimeError('the emulator worker stopped (see the editor server console)')
        return json.loads(line)

    def close(self):
        if self.proc and self.proc.poll() is None: self.proc.kill()

    # ---- a clip ------------------------------------------------------------------------------------------------
    def clip(self, b):
        """{key, frames, every, ...}: the clip of a request (made by the worker, or found in the cache)"""
        cfg = self.config()
        if not self.catalog()['ready']: raise ValueError('the viewer is not set up: ' + self.catalog()['setup'])
        code = int(b['code'])
        target = b.get('target', 'self')
        if target not in ('self', 'enemy'): raise ValueError('target: self or enemy')
        stops = b.get('stops')
        if stops is not None:
            stops = [int(x) & 0x7FFF for x in stops]
            if len(stops) != 4: raise ValueError('four stops')
        frames = max(60, min(int(b.get('frames', 480)), 900))
        every = max(1, min(int(b.get('every', 2)), 4))
        req = dict(code=code, target=target, frames=frames, every=every, stops=stops, backdrop=bool(b.get('backdrop')))
        key = hashlib.sha1((json.dumps(req, sort_keys=True) + os.path.basename(cfg['image']) + str(cfg.get('made'))).encode()).hexdigest()[:16]
        out = os.path.join(self.dir, 'clips', key)
        meta = os.path.join(out, 'clip.json')
        if os.path.exists(meta):
            r = json.load(open(meta, encoding='utf-8')); r['cached'] = True; os.utime(meta)
            return r
        with self.lock:
            req['out'] = out
            shutil.rmtree(out, ignore_errors=True)
            r = self._ask(req)
            r['key'] = key; r['cached'] = False; r.pop('out', None)
            if not r.get('ok'):
                shutil.rmtree(out, ignore_errors=True)
                raise ValueError(r.get('error', 'the worker failed'))
            json.dump(r, open(meta, 'w', encoding='utf-8'))
            self._trim()
            return r

    def _trim(self):
        d = os.path.join(self.dir, 'clips')
        ks = sorted((os.path.getmtime(os.path.join(d, k, 'clip.json')), k) for k in os.listdir(d) if os.path.exists(os.path.join(d, k, 'clip.json')))
        for _, k in ks[:-KEEP_CLIPS]: shutil.rmtree(os.path.join(d, k), ignore_errors=True)

    def frame_path(self, key, name):
        if not re.fullmatch(r'[0-9a-f]{16}', key) or not re.fullmatch(r'\d{4}\.png', name): return None
        p = os.path.join(self.dir, 'clips', key, name)
        return p if os.path.exists(p) else None


def routes_get(handler, p, q, looks):
    """GET /looks, /api/looks/...: True when answered"""
    if p == '/looks': handler.file(os.path.join(HERE, 'static', 'looks.html')); return True
    if p == '/api/looks/catalog': handler.send(200, looks.catalog()); return True
    m = re.fullmatch(r'/api/looks/frame/([0-9a-f]{16})/(\d{4}\.png)', p)
    if m:
        f = looks.frame_path(m.group(1), m.group(2))
        if f: handler.file(f)
        else: handler.send(404, dict(error='no such frame'))
        return True
    return False


def routes_post(handler, p, b, looks):
    if p == '/api/looks/clip':
        try: handler.send(200, looks.clip(b))
        except (ValueError, RuntimeError) as e: handler.send(400, dict(error=str(e)))
        return True
    return False
