"""The songs made in the audio editor (recipes, music/*.json: a source song on the player's discs and its edits) as new
music ids for the build (docs/AUDIO_EDITOR.md): each a one-song SEQ bank and its own TON, added to the music the
music step makes (tools/music/stha.py's music.json, else a new one).

    python -I custom.py OUT_DIR [--fresh]

OUT_DIR: the music step's folder (WORK/build/music). Its GS-9203/ mod folder gets PREFIX + nn .SEQ / .TON (named to
sort after the Holy Ark songs' _ZZH files); music.json gets one entry per recipe at its id (the recipe's "id", 0x80
on: the editor gives each saved song the next free one), the ids between filled with entries that play the first
recipe's files (build_sf3x.py's music block holds consecutive ids). --fresh: no Holy Ark music this build (its
music.json and files are dropped). Writes report_custom.txt."""
import os, sys, json, struct, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import soundlib as SL

PREFIX = '_ZZJ'
FIRST_GAME_FREE = 0x48
VOLUME = 100


def empty_ton(lib):
    """a tone bank with no voices (a song that plays only SOUND.TON's): SOUND.TON's tables"""
    t = SL.S.parse_ton(lib.bank('S3', 'SOUND.TON'))
    head = 2 * 4
    offs = [head + o for o in t['toff']]
    return b''.join(struct.pack('>H', x) for x in offs) + t['tables']


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('out'); ap.add_argument('--fresh', action='store_true')
    a = ap.parse_args()
    mod = os.path.join(a.out, 'GS-9203'); os.makedirs(mod, exist_ok=True)
    mj = os.path.join(a.out, 'music.json')
    for f in os.listdir(mod):
        if f.startswith(PREFIX) or (a.fresh and f.startswith('_ZZH')): os.remove(os.path.join(mod, f))
    if a.fresh or not os.path.exists(mj): js = dict(first_id=FIRST_GAME_FREE, prefix='_ZZH', songs=[])
    else: js = json.load(open(mj, encoding='utf-8'))
    js['songs'] = [s for s in js['songs'] if not s.get('recipe') and not s.get('filler')]
    lib = SL.Library()
    recipes = sorted(SL.recipes().items(), key=lambda kv: int(str(kv[1].get('id', '0x80')), 0))
    report, built = [], []
    for k, (name, r) in enumerate(recipes):
        mid = int(str(r.get('id', hex(0x80 + k))), 0)
        try:
            seqb, tonb, rep = SL.build_song(lib, r)
        except Exception as e:
            raise SystemExit(f'music/{name}.json: {e}')
        if tonb is None: tonb = empty_ton(lib)
        fn = f'{PREFIX}{k + 1:02d}'
        open(os.path.join(mod, fn + '.SEQ'), 'wb').write(seqb)
        open(os.path.join(mod, fn + '.TON'), 'wb').write(tonb)
        built.append(dict(id=mid, seq=fn + '.SEQ', ton=fn + '.TON', volume=int(r.get('volume', VOLUME)), recipe=name,
                          where=[f'{r["source"]["disc"]}:{r["source"]["file"]}#{r["source"].get("song", 0)}'],
                          seq_bytes=len(seqb), ton_bytes=len(tonb)))
        report.append(f'  {mid:#04x} {fn} music/{name}.json from {built[-1]["where"][0]}: SEQ {len(seqb)}, TON {len(tonb)}'
                      + ''.join(f'; {n}' for n in rep['notes']))
    if built:
        last = js['first_id'] + len(js['songs']) - 1
        for b in sorted(built, key=lambda b: b['id']):
            if b['id'] <= last: raise SystemExit(f'music/{b["recipe"]}.json: id {b["id"]:#x} is taken (the music ends at {last:#x})')
            while last + 1 < b['id']:                  # unused ids between: the first recipe's song, silent
                last += 1
                js['songs'].append(dict(id=last, seq=built[0]['seq'], ton=built[0]['ton'], volume=0, filler=True))
            js['songs'].append(b); last = b['id']
        if last > 0xEC: raise SystemExit(f'music ids past 0xEC ({last:#x}): 0xED-0xEF are Unbroken Music's requests (options.h UM_OVER .. UM_END), 0xF0 up commands')
    json.dump(js, open(mj, 'w', encoding='utf-8'), indent=1)
    report.insert(0, f'{len(built)} songs from music/*.json' + (f', ids {min(b["id"] for b in built):#04x}-{max(b["id"] for b in built):#04x}' if built else ''))
    open(os.path.join(a.out, 'report_custom.txt'), 'w', encoding='utf-8').write('\n'.join(report) + '\n')
    print('\n'.join(report))


if __name__ == '__main__':
    main()
