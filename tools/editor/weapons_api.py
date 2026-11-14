"""The weapon models page (/weapons): a character's weapon grid (tools/randomizer/weaponmodel.py), a rig chosen for each
weapon it has no animations for, the new models previewed, a pack written and an attack filmed in Beetle
(weapontest.py). The rig survey (rigs.py) is read from WORK/rigs/rigs.json, made on first use. docs/WEAPON_MODELS.md.

GET  /weapons                          the page
GET  /api/weapons/characters           the cast and the family of each tier's model
GET  /api/weapons/grid?name=&tier=     the grid
GET  /api/weapons/preview?name=&tier=&rig=   a new model's front and side views and its report
GET  /api/weapons/rig?rig=             a rig's review picture (roles coloured, joints marked) and its measures
POST /api/weapons/verify {rig, ok}     a rig checked (WORK/rigs/verified.json)
POST /api/weapons/build {name, tier, picks}  the pack (WORK/weaponpacks/<name>)
POST /api/weapons/test {name, model}   film the pack's weapon slot <model> (a job); GET /api/weapons/test?job= its state"""
import os, sys, json, threading, hashlib, traceback
HERE = os.path.dirname(os.path.abspath(__file__))
RAND = os.path.normpath(os.path.join(HERE, '..', 'randomizer'))
CUE = os.path.normpath(os.path.join(HERE, '..', '..', '..', 'GS-9203_V1.001.cue'))
if RAND not in sys.path: sys.path.insert(0, RAND)


class Weapons:
    def __init__(self, work):
        self.work = work
        self.lock = threading.Lock()
        self._disc = None
        self.jobs = {}

    def disc(self):
        with self.lock:
            if self._disc is None:
                import randomize, cast, scenario
                from s3_swap import Disc
                d = Disc(randomize.track1(CUE))
                self._disc = (d, cast.Tables(d), scenario.Game(d))
                p = os.path.join(self.work, 'rigs', 'rigs.json')
                if not os.path.exists(p):
                    import rigs
                    os.makedirs(os.path.dirname(p), exist_ok=True)
                    json.dump(rigs.all_rigs(*self._disc), open(p, 'w', encoding='utf-8'), indent=1)
                self.R = json.load(open(p, encoding='utf-8'))
            return self._disc

    def cache(self, name):
        d = os.path.join(self.work, 'editor_cache', 'weapons'); os.makedirs(d, exist_ok=True)
        return os.path.join(d, name), f'/cache/weapons/{name}'

    def characters(self):
        import weaponmodel
        self.disc()
        out = {}
        for k, e in self.R.items():
            if e['kind'] != 'character' or e['slot'] != 1: continue
            out.setdefault(e['name'], []).append(dict(tier=e['tier'], family=weaponmodel.group(e['rig']),
                                                      complete=e['rig'].get('complete', False), class_name=e.get('class_name', '')))
        return [dict(name=n, tiers=sorted(v, key=lambda x: x['tier'])) for n, v in out.items()]

    def grid(self, name, tier):
        import weaponmodel
        d, t, g = self.disc()
        return weaponmodel.grid(self.R, name, tier, g, self.work)

    def preview(self, name, tier, rig):
        import weaponmodel, x8view
        from PIL import Image, ImageDraw
        d, t, g = self.disc()
        key = hashlib.md5(f'{name}|{tier}|{rig}|{os.path.getmtime(weaponmodel.__file__)}'.encode()).hexdigest()[:16]
        png, url = self.cache(f'{key}.png')
        rep_path = png[:-4] + '.json'
        if os.path.exists(png) and os.path.exists(rep_path):
            return dict(png=url, report=json.load(open(rep_path)))
        data, rep = weaponmodel.generate(d, t, self.R, name, tier, rig)
        host = __import__('rigs').model_of(d, t, self.R[rig])
        own = __import__('rigs').model_of(d, t, self.R[f'{name}:{tier}:1'])
        S = 260
        im = Image.new('RGB', (S * 6, S + 18), (34, 34, 42))
        dr = ImageDraw.Draw(im)
        for j, (lab, b) in enumerate((('new', data), ('the rig', host), (name, own))):
            for k, yaw in enumerate((0.0, 1.4)):
                im.paste(x8view.render(x8view.Model(b), yaw=yaw, pitch=-0.1, size=(S, S)), (S * (2 * j + k), 18))
            dr.text((S * 2 * j + 4, 3), lab, fill=(255, 255, 255))
        im.save(png); json.dump(rep, open(rep_path, 'w'))
        return dict(png=url, report=rep)

    def rig(self, key):
        import rigs
        d, t, g = self.disc()
        e = self.R[key]
        png, url = self.cache('rig_' + key.replace(':', '_') + '.png')
        if not os.path.exists(png):
            rigs.sheet([(key, rigs.model_of(d, t, e), e['rig'])], png)
        import weaponmodel
        return dict(png=url, rig=e['rig'], verified=bool(weaponmodel.verified(self.work).get(key)),
                    name=e['name'], specials=e['specials'], animations=e['animations'])

    def verify(self, key, ok):
        import weaponmodel
        return weaponmodel.set_verified(self.work, key, ok)

    def build(self, name, tier, picks):
        import weaponmodel
        d, t, g = self.disc()
        pack, reps = weaponmodel.make_pack(d, t, g, self.R, name, tier, picks, os.path.join(self.work, 'weaponpacks'))
        return dict(pack=pack, reports=reps)

    def test(self, name, model):
        import weapontest
        job = f'{name}_{model}'
        if self.jobs.get(job, {}).get('state') == 'running': return dict(job=job)
        st = self.jobs[job] = dict(state='running', log=[], gif=None)
        out = os.path.join(self.work, 'weapon_tests', job)

        def go():
            try:
                res = weapontest.run(os.path.join(self.work, 'weaponpacks', name), out, model=model, cue=CUE,
                                     log=lambda s: st['log'].append(s))
                if res.get('gif'):
                    dst, url = self.cache(f'{job}.gif')
                    import shutil; shutil.copyfile(res['gif'], dst); st['gif'] = url
                st['state'] = 'done' if res.get('frames') else 'no attack filmed'
            except Exception as ex:
                traceback.print_exc(); st['state'] = f'failed: {ex}'
        threading.Thread(target=go, daemon=True).start()
        return dict(job=job)


def routes_get(handler, p, q, w):
    g = lambda k, d=None: q.get(k, [d])[0]
    if p == '/weapons': handler.file(os.path.join(HERE, 'static', 'weapons.html')); return True
    if p == '/api/weapons/characters': handler.send(200, w.characters()); return True
    if p == '/api/weapons/grid': handler.send(200, w.grid(g('name'), int(g('tier', '0')))); return True
    if p == '/api/weapons/preview': handler.send(200, w.preview(g('name'), int(g('tier', '0')), g('rig'))); return True
    if p == '/api/weapons/rig': handler.send(200, w.rig(g('rig'))); return True
    if p == '/api/weapons/test': handler.send(200, w.jobs.get(g('job'), {'state': 'none'})); return True
    return False


def routes_post(handler, p, b, w):
    if p == '/api/weapons/verify': handler.send(200, w.verify(b['rig'], bool(b.get('ok')))); return True
    if p == '/api/weapons/build': handler.send(200, w.build(b['name'], int(b['tier']), b['picks'])); return True
    if p == '/api/weapons/test': handler.send(200, w.test(b['name'], int(b['model']))); return True
    return False
