"""Duplicate models, animations and sprites across S1, S2, S3 and the PD (22 Nov 2026).

    python -I tools/data/model_dupes.py [--discs S1,S2,S3,PD] [--out FILE.md] [--cache FILE.pkl] [--spiriel]

Reads every combat model (X8PC*.BIN), S1's animation files (X8AN*.BIN) and the sprite files (*.CHR field sprites,
*.CHP battle sprites, *.SPR) straight from the original discs (tools/data/common.py's Disc) and reports three levels:

  1. byte-identical files (any name, any disc). A unified disc keeps one copy; every table that named the other
     copies' file ids names the kept one (X014's file lists, the model pack, the monster -> file rule).
  2. identical chunks. A combat model container (docs/DATA_FORMATS.md 6c) is chunk 0 texture directory, 1 texture
     stream, 2 mesh, 3 animation table + resident keys, 4+ on-demand animations; a chunk that equals one elsewhere
     (the same geometry with another palette, the same animations on another body) would be stored once if the
     loader could take chunks from other places. Counted on the files that are not identical copies already, at the
     chunk's room (its size up to 0x800). Textures are also compared decoded (same pixels, another stream).
     X8AN, CHR, CHP and SPR files have no chunk list in our decoders: their identical 2,048-byte sectors stand in.
  3. near-identical chunks, not counted in the savings. The measure: a chunk's 32-bit words (not 0, not -1) as a
     multiset; similarity = sum over words of min(count in A, count in B) / max(words in A, words in B). 1.0 is the
     same data, 0.9 means nine words in ten are shared (the same model with a few moved points, or an animation with
     another key table). A 64-value bottom-k sketch of the word set finds the candidate pairs (estimate >= 0.25),
     the multiset measure is then computed exactly on them. Sectors of sprite files: the share of A's sectors that
     B holds too.

The report is Markdown (default Work/analysis/model_dupes_<date>.md). --spiriel adds the S1 Spiriel / S3 Spiriel
comparison (mesh points, textures, animations)."""
import os, sys, re, struct, hashlib, argparse, collections, pickle, datetime
import numpy as np

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import common, models, x8model                                   # noqa: E402

SECTOR = 0x800
CHUNK_NAMES = {0: 'texture directory', 1: 'texture stream', 2: 'mesh', 3: 'animation table', 4: 'on-demand animation'}
BOTTOM_K = 64


def rup(n): return (n + SECTOR - 1) // SECTOR * SECTOR


def kind_of(name):
    if name.startswith('X8PC'): return 'model_char' if re.fullmatch(r'X8PC\d\d[A-HX]\.BIN', name) else 'model'
    if name.startswith('X8AN'): return 'model_anim_s1'
    if name.endswith('.CHR'): return 'chr'
    if name.endswith('.CHP'): return 'chp'
    if name.endswith('.SPR'): return 'spr'
    return None


def words_of(b):
    w = np.frombuffer(b[:len(b) // 4 * 4], dtype='>u4')
    return w[(w != 0) & (w != 0xFFFFFFFF)]


def sketch(b):
    """(number of counted words, bottom-k of the distinct words' hashes)"""
    w = words_of(b)
    if not len(w): return 0, ()
    u = np.unique(w)
    h = np.unique(((u.astype(np.uint64) * 0x9E3779B1) & 0xFFFFFFFF).astype(np.uint32))
    return len(w), tuple(int(x) for x in h[:BOTTOM_K])


def multiset_sim(a, b):
    wa, wb = words_of(a), words_of(b)
    if not len(wa) or not len(wb): return 0.0
    ua, ca = np.unique(wa, return_counts=True); ub, cb = np.unique(wb, return_counts=True)
    _, ia, ib = np.intersect1d(ua, ub, assume_unique=True, return_indices=True)
    return float(np.minimum(ca[ia], cb[ib]).sum()) / max(len(wa), len(wb))


def position_sim(a, b):
    """the share of the words equal at the same place (same length only), else None"""
    if len(a) != len(b) or not len(a): return None
    x = np.frombuffer(a[:len(a) // 4 * 4], dtype='>u4'); y = np.frombuffer(b[:len(b) // 4 * 4], dtype='>u4')
    return float((x == y).mean())


# ------------------------------------------------------------------------------------------------ reading the discs
def scan(tags):
    """per disc and file: size, sha1, for models the containers' chunks (index, size, room, sha1, sketch), for the
    others the sector hashes; plus the unique chunks' bytes (chunk >= 2) for the exact measure"""
    files, blobs = {}, {}
    for tag in tags:
        d = common.disc(tag)
        for name in sorted(d.files):
            kd = kind_of(name)
            if not kd: continue
            b = d.read(name)
            rec = dict(tag=tag, name=name, kind=kd, size=len(b), sha=hashlib.sha1(b).hexdigest())
            if name.startswith('X8PC'):
                rec['containers'] = []
                try: cs = models.containers(b) if len(b) > 64 else []
                except ValueError: cs = []
                rec['dummy'] = not cs
                for o, ents, k, end in cs:
                    chunks = []
                    for ci, (off, size, room, z) in enumerate(ents):
                        c = b[o + off:o + off + size]
                        ch = hashlib.sha1(c).hexdigest()
                        sk = sketch(c) if ci >= 2 else None
                        if ci >= 2: blobs.setdefault(ch, c)
                        chunks.append(dict(i=ci, size=size, room=room, sha=ch, sk=sk))
                    rec['containers'].append(dict(off=o, end=end, chunks=chunks,
                                                  csha=hashlib.sha1(b''.join(b[o + e[0]:o + e[0] + e[1]] for e in ents)).hexdigest()))
            else:
                rec['sectors'] = [hashlib.sha1(b[i:i + SECTOR]).hexdigest() for i in range(0, len(b), SECTOR)]
                rec['blank'] = {hashlib.sha1(bytes(SECTOR)).hexdigest(), hashlib.sha1(b'\xFF' * SECTOR).hexdigest()}
            files[(tag, name)] = rec
        print(tag, 'read', sum(1 for k in files if k[0] == tag), 'files', flush=True)
    return files, blobs


# ------------------------------------------------------------------------------------------------ analysis
def mb(n): return f'{n / 1048576:.1f} MB'


def fmt(n): return f'{n:,}'


def analyse(files, blobs):
    R = {}
    allf = list(files.values())
    # 1. identical files
    by = collections.defaultdict(list)
    for r in allf: by[r['sha']].append(r)
    R['groups'] = [g for g in by.values() if len(g) > 1]
    R['file_total'] = sum(rup(r['size']) for r in allf)
    save_by_kind, save_by_pair = collections.Counter(), collections.Counter()
    for g in R['groups']:
        g.sort(key=lambda r: (r['tag'], r['name']))
        for r in g[1:]:
            save_by_kind[r['kind']] += rup(r['size'])
        tags = tuple(sorted({r['tag'] for r in g}))
        save_by_pair[tags] += rup(g[0]['size']) * (len(g) - 1)
    R['file_save_kind'], R['file_save_pair'] = save_by_kind, save_by_pair
    R['file_save'] = sum(save_by_kind.values())
    unique = {sha: g[0] for sha, g in by.items()}                  # one file for each distinct content
    R['unique'] = unique
    # 2. identical chunks, on the files that are not identical copies
    occ = collections.defaultdict(list)
    for r in unique.values():
        if r['kind'].startswith('model') and 'containers' in r:
            for ci, c in enumerate(r['containers']):
                for ch in c['chunks']:
                    occ[ch['sha']].append((r, ci, ch))
    cs_kind = collections.Counter(); cs_cnt = collections.Counter(); cs_pair = collections.Counter(); top = []
    for sha, lst in occ.items():
        if len(lst) < 2: continue
        k = min(lst[0][2]['i'], 4)
        room = lst[0][2]['room']
        cs_kind[k] += room * (len(lst) - 1); cs_cnt[k] += len(lst) - 1
        cs_pair[tuple(sorted({x[0]['tag'] for x in lst}))] += room * (len(lst) - 1)
        top.append((room * (len(lst) - 1), k, [(x[0]['tag'], x[0]['name'], x[1]) for x in lst]))
    top.sort(key=lambda t: -t[0])
    R['chunk_save_kind'], R['chunk_cnt_kind'], R['chunk_save_pair'], R['chunk_top'] = cs_kind, cs_cnt, cs_pair, top
    R['chunk_save'] = sum(cs_kind.values())
    # whole containers equal as a whole (csha) inside different files: the packs' sub-models
    cont = collections.defaultdict(list)
    for r in unique.values():
        for ci, c in enumerate(r.get('containers', [])): cont[c['csha']].append((r, ci, c))
    R['cont_same'] = sum(1 for l in cont.values() if len(l) > 1)
    # "same body, other palette": mesh + animation chunks equal, texture chunks not
    body = collections.defaultdict(list)
    for r in unique.values():
        for ci, c in enumerate(r.get('containers', [])):
            ch = c['chunks']
            if len(ch) > 3: body[tuple(x['sha'] for x in ch[2:])].append((r, ci, c))
    recol = []
    for k, l in body.items():
        tex = collections.defaultdict(list)
        for r, ci, c in l: tex[(c['chunks'][0]['sha'], c['chunks'][1]['sha'])].append((r, ci, c))
        if len(tex) > 1:
            first = list(tex.values())
            recol.append((sum(x[2]['chunks'][2]['room'] + x[2]['chunks'][3]['room'] for x in l[1:]), l))
    recol.sort(key=lambda t: -t[0]); R['recolour'] = recol
    # sprite-type files: identical sectors (blank ones excluded) in files that are not copies
    sec = collections.defaultdict(list)
    for r in unique.values():
        if 'sectors' in r:
            for i, h in enumerate(r['sectors']):
                if h not in r['blank']: sec[h].append((r['tag'], r['name'], r['kind']))
    ssave = collections.Counter()
    for h, l in sec.items():
        if len(l) > 1: ssave[l[0][2]] += SECTOR * (len(l) - 1)
    R['sector_save'] = ssave
    # 3. near-identical chunks
    R['near'] = near(unique, blobs)
    R['near_files'] = near_sectors(unique)
    return R


def near(unique, blobs):
    chunks = {}                                    # sha -> (kind, sketch, nwords, [owners])
    for r in unique.values():
        for ci, c in enumerate(r.get('containers', [])):
            for ch in c['chunks']:
                if ch['i'] >= 2 and ch['sk'] and ch['sk'][1]:
                    e = chunks.setdefault(ch['sha'], dict(k=min(ch['i'], 4), n=ch['sk'][0], sk=set(ch['sk'][1]), who=[], room=ch['room']))
                    e['who'].append((r['tag'], r['name'], ci))
    post = collections.defaultdict(list)
    for sha, e in chunks.items():
        for v in e['sk']: post[(e['k'], v)].append(sha)
    cand = collections.Counter()
    for (k, v), l in post.items():
        if 1 < len(l) <= 300:
            for i in range(len(l)):
                for j in range(i + 1, len(l)):
                    cand[(l[i], l[j]) if l[i] < l[j] else (l[j], l[i])] += 1
    pairs = []
    for (a, b), n in cand.items():
        ea, eb = chunks[a], chunks[b]
        u = len(ea['sk'] | eb['sk'])
        est = n / max(1, min(u, BOTTOM_K))
        if est < 0.25 or max(ea['n'], eb['n']) > 3 * min(ea['n'], eb['n']): continue
        pairs.append((est, a, b))
    pairs.sort(reverse=True)
    out = []
    for est, a, b in pairs[:60000]:
        s = multiset_sim(blobs[a], blobs[b])
        if s >= 0.5:
            ps = position_sim(blobs[a], blobs[b])
            out.append((s, chunks[a]['k'], a, b, dict(chunks[a], pos=ps), chunks[b]))
    out.sort(key=lambda t: -t[0])
    return out


def near_sectors(unique):
    rs = [r for r in unique.values() if 'sectors' in r]
    post = collections.defaultdict(set)
    sets = {}
    for r in rs:
        s = {h for h in r['sectors'] if h not in r['blank']}
        sets[(r['tag'], r['name'])] = s
        for h in s: post[h].add((r['tag'], r['name']))
    cand = collections.Counter()
    for h, l in post.items():
        if 1 < len(l) <= 40:
            l = sorted(l)
            for i in range(len(l)):
                for j in range(i + 1, len(l)): cand[(l[i], l[j])] += 1
    out = []
    for (a, b), n in cand.items():
        sa, sb = sets[a], sets[b]
        out.append((n / max(1, min(len(sa), len(sb))), n, a, b))
    out.sort(reverse=True)
    return out


def first_container(files, tag, name, ci=0):
    r = files.get((tag, name))
    if not r or not r.get('containers') or ci >= len(r['containers']): return None
    return r['containers'][ci]['chunks']


def chunk_cmp(A, B, blobs):
    """(texture same, mesh sim, animation sim, on-demand chunks equal / total) of two containers' chunk lists"""
    tex = 'same' if A[0]['sha'] == B[0]['sha'] and A[1]['sha'] == B[1]['sha'] else 'differs'
    sim = lambda i: 1.0 if A[i]['sha'] == B[i]['sha'] else multiset_sim(blobs[A[i]['sha']], blobs[B[i]['sha']])
    mesh, anim = sim(2), sim(3) if len(A) > 3 and len(B) > 3 else 0.0
    od = [x['sha'] for x in A[4:]]; ob = {x['sha'] for x in B[4:]}
    return tex, mesh, anim, sum(1 for x in od if x in ob), len(od)


def bucket(x):
    return 'identical' if x >= 0.9999 else '0.9+' if x >= 0.9 else '0.5-0.9' if x >= 0.5 else 'below 0.5'


def against_s3(files, blobs, uses_csv):
    """S1's and S2's monsters (same file number on S3) and characters (combat_models.csv) against S3's"""
    import csv
    L = []
    for tag in ('S1', 'S2'):
        cnt = collections.Counter(); rows = []
        for (t, n), r in sorted(files.items()):
            if t != tag or not re.fullmatch(r'X8PC\d{3}\.BIN', n) or r.get('dummy') or not r.get('containers'): continue
            o = files.get(('S3', n))
            if not o or o.get('dummy') or not o.get('containers'):
                cnt['no S3 file'] += 1; continue
            if o['sha'] == r['sha']: cnt['identical file'] += 1; continue
            tex, m, a, od, tot = chunk_cmp(r['containers'][0]['chunks'], o['containers'][0]['chunks'], blobs)
            cnt['mesh ' + bucket(m)] += 1; cnt['animations ' + bucket(a)] += 1; cnt['textures ' + tex] += 1
            rows.append((n, tex, m, a))
        L.append(f'{tag} monster files (X8PC700 and up) with a non-dummy file on S3 under the same number: '
                 + ', '.join(f'{k} {v}' for k, v in sorted(cnt.items())) + '.\n')
    # characters
    rows = collections.defaultdict(collections.Counter); detail = []
    try:
        for r in csv.DictReader(open(uses_csv, encoding='utf-8')):
            for tag, col in (('S1', 'model@S1'), ('S2', 'model@S2')):
                v = r.get(col, '')
                if not v.startswith(tag + '/') or not r['model'].startswith('S3/'): continue
                fa, ca = v[3:].split(':'); fb, cb = r['model'][3:].split(':')
                A = first_container(files, tag, fa, int(ca)); B = first_container(files, 'S3', fb, int(cb))
                if not A or not B or len(A) < 4 or len(B) < 4: continue
                tex, m, a, od, tot = chunk_cmp(A, B, blobs)
                rows[tag]['sub-models compared'] += 1; rows[tag]['mesh ' + bucket(m)] += 1
                rows[tag]['animations ' + bucket(a)] += 1; rows[tag]['textures ' + tex] += 1
                detail.append((tag, r['character_name'], r['tier'], r['slot'], v, r['model'], tex, m, a))
    except OSError: pass
    for tag in ('S1', 'S2'):
        L.append(f'{tag} character sub-models against S3\'s same character, tier and slot: ' + ', '.join(f'{k} {v}' for k, v in sorted(rows[tag].items())) + '.\n')
    L.append('Per character (first slot of each tier; mesh and animation similarity as in the header):\n')
    seen = set(); out = []
    for tag, nm, t, sl, v, m3, tex, m, a in detail:
        if (tag, nm, t) in seen: continue
        seen.add((tag, nm, t)); out.append((tag, nm, t, v, m3, tex, f'{m:.2f}', f'{a:.2f}'))
    L.append(table(['Disc', 'Character', 'Tier', 'Model', 'S3 model', 'Textures', 'Mesh', 'Animations'], out))
    return '\n'.join(L)


# ------------------------------------------------------------------------------------------------ the report
def table(head, rows):
    return '\n'.join(['| ' + ' | '.join(head) + ' |', '|' + '---|' * len(head)] + ['| ' + ' | '.join(str(x) for x in r) + ' |' for r in rows])


def usage():
    """file -> who uses it (merged tables): Work/data/merged/combat_models.csv and monster_model_files.csv"""
    import csv
    u = collections.defaultdict(list)
    base = os.path.join(common.WORK_DATA, 'merged')
    try:
        for r in csv.DictReader(open(os.path.join(base, 'combat_models.csv'), encoding='utf-8')):
            for col, tag in (('model', 'S3'), ('model@S1', 'S1'), ('model@S2', 'S2'), ('model@PD', 'PD')):
                v = r.get(col, '')
                if ':' in v:
                    t, f = v.split('/') if v.startswith(('S1/', 'S2/', 'S3/', 'PD/')) else (tag, v)
                    u[(t, f.split(':')[0])].append(f"{r['character_name']} t{r['tier']}s{r['slot']}")
        for r in csv.DictReader(open(os.path.join(base, 'monster_model_files.csv'), encoding='utf-8')):
            for tag in ('S1',):
                v = r.get('file', '')
                if '/' in v: t, f = v.split('/'); u[(t, f.split(':')[0])].append('monster ' + r['model'])
    except OSError: pass
    return u


def report(files, R, tags, date):
    L = []
    P = L.append
    uses = usage()
    unique = R['unique']
    P(f'# Duplicate models, animations and sprites across S1, S2, S3 and the PD ({date})\n')
    P('Made by `tools/data/model_dupes.py` from the original discs ' + ', '.join(tags) + '. Sizes are on-disc sizes (files rounded up to 2,048-byte sectors).\n')
    kinds = collections.OrderedDict((k, [0, 0]) for k in ('model_char', 'model', 'model_anim_s1', 'chr', 'chp', 'spr'))
    for r in files.values():
        kinds[r['kind']][0] += 1; kinds[r['kind']][1] += rup(r['size'])
    tot = R['file_total']
    P('## Totals\n')
    P(table(['Kind', 'Files (all discs)', 'Bytes', 'Saved by identical files', 'Saved by sectors in the rest'],
            [(k, v[0], mb(v[1]), mb(R['file_save_kind'][k]), mb(R['sector_save'][k]) if k in R['sector_save'] else '-')
             for k, v in kinds.items()] +
            [('**all**', sum(v[0] for v in kinds.values()), mb(tot), mb(R['file_save']), mb(sum(R['sector_save'].values())))]))
    mdl = sum(rup(r['size']) for r in files.values() if r['kind'].startswith('model'))
    P(f'\nIf the four discs kept every file as it is: {mb(tot)} ({mb(mdl)} models). Keep each distinct file once: '
      f'**{mb(R["file_save"])} saved** ({R["file_save"] / tot:.1%}), {len(R["groups"])} groups of identical files. '
      f'On the remaining files, identical model chunks save a further **{mb(R["chunk_save"])}** (needs a chunk-addressable loader) and identical sectors '
      f'in the sprite and X8AN files **{mb(sum(R["sector_save"].values()))}**. Total with everything exact: '
      f'**{mb(R["file_save"] + R["chunk_save"] + sum(R["sector_save"].values()))}**. Near-identical data is not counted (below).\n')
    ms = sum(v for k, v in R['file_save_kind'].items() if k.startswith('model'))
    P(f'Combat models and S1 animations only: {mb(mdl)} on the four discs; identical files save {mb(ms)}, identical chunks a further '
      f'{mb(R["chunk_save"])}: {mb(ms + R["chunk_save"])} ({(ms + R["chunk_save"]) / mdl:.0%}).\n')
    P('### Identical files by disc pair\n')
    P(table(['Discs holding the copies', 'Bytes saved'], [(' = '.join(k), mb(v)) for k, v in R['file_save_pair'].most_common()]))
    P('\n### Identical chunks (files that are not copies already), by chunk kind\n')
    P(table(['Chunk', 'Duplicate chunks', 'Bytes saved'],
            [(CHUNK_NAMES[k] if k < 4 else 'on-demand animations (4+)', fmt(R['chunk_cnt_kind'][k]), mb(R['chunk_save_kind'][k])) for k in range(5)]))
    P('\n### Identical chunks by disc pair\n')
    P(table(['Discs holding the copies', 'Bytes saved'], [(' = '.join(k), mb(v)) for k, v in R['chunk_save_pair'].most_common(12)]))
    P(f'\nContainers equal as a whole in different files: {R["cont_same"]} contents. Meshes plus animations equal with another texture '
      f'(same body, other palette or textures): {len(R["recolour"])} sets.\n')
    P('## The biggest identical files\n')
    big = sorted(R['groups'], key=lambda g: -(rup(g[0]['size']) * (len(g) - 1)))[:25]
    P(table(['Saved', 'Copies', 'Files', 'Used by'],
            [(mb(rup(g[0]['size']) * (len(g) - 1)), len(g), ', '.join(f'{r["tag"]}/{r["name"]}' for r in g[:6]) + (' ...' if len(g) > 6 else ''),
              '; '.join(dict.fromkeys(x for r in g for x in uses.get((r['tag'], r['name']), [])[:2]))[:90]) for g in big]))
    P('\n## The biggest identical chunks\n')
    P(table(['Saved', 'Chunk', 'Copies', 'In (first)'],
            [(mb(s), CHUNK_NAMES[k] if k < 4 else 'on-demand animation', len(l), ', '.join(f'{t}/{n}:{c}' for t, n, c in l[:4])) for s, k, l in R['chunk_top'][:20]]))
    P('\n## Same body, another texture\n')
    P(table(['Mesh + animation bytes repeated', 'Containers (first 5)'],
            [(mb(s), ', '.join(f'{r["tag"]}/{r["name"]}:{ci}' for r, ci, c in l[:5]) + (' ...' if len(l) > 5 else '')) for s, l in R['recolour'][:12]]) if R['recolour'] else 'None.')
    P('\n## Near-identical chunks (not counted)\n')
    hist = collections.Counter()
    nearb = 0
    for s, k, a, b, ea, eb in R['near']:
        hist[(min(int(s * 20) / 20, 0.95), CHUNK_NAMES[min(k, 4)] if k < 4 else 'on-demand')] += 1
        if s < 0.9999: nearb += min(ea['room'], eb['room'])
    P(f'Measure: see the tool\'s header (word multiset overlap; 1.0 = same words). {len(R["near"])} pairs of different chunks of two or more '
      f'on {len(R["near"])} found at >= 0.5. At >= 0.9: {sum(1 for x in R["near"] if x[0] >= 0.9)}; at >= 0.75: {sum(1 for x in R["near"] if x[0] >= 0.75)}.\n'
      f'Rough size if each chunk with a >= 0.9 twin kept only its difference: up to {mb(sum(min(x[4]["room"], x[5]["room"]) for x in R["near"] if x[0] >= 0.9))} (an upper bound: chunks in several pairs count once per pair).\n')
    P('"Same place" is the share of words equal at the same position (blank: other lengths).\n')
    P(table(['Similarity', 'Same place', 'Chunk', 'Room', 'A', 'B'],
            [(f'{s:.3f}', '' if ea['pos'] is None else f'{ea["pos"]:.3f}', CHUNK_NAMES[k] if k < 4 else 'on-demand animation', fmt(ea['room']), ', '.join(f'{t}/{n}:{c}' for t, n, c in ea['who'][:2]),
              ', '.join(f'{t}/{n}:{c}' for t, n, c in eb['who'][:2])) for s, k, a, b, ea, eb in R['near'][:25] if s < 0.9999]))
    P('\n### Sprite and X8AN files sharing sectors (not whole copies)\n')
    P(table(['Share of the smaller file', 'Shared sectors', 'A', 'B'],
            [(f'{s:.0%}', n, f'{a[0]}/{a[1]}', f'{b[0]}/{b[1]}') for s, n, a, b in R['near_files'][:20]]))
    P('\n## S1 and S2 against S3 (the same character or monster number)\n')
    P(against_s3(files, R['blobs'], os.path.join(common.WORK_DATA, 'merged', 'combat_models.csv')))
    return '\n'.join(L)


# ------------------------------------------------------------------------------------------------ Spiriel
def container_chunks(d, name, ci):
    b = d.read(name)
    o, ents, k, end = models.containers(b)[ci]
    return [b[o + e[0]:o + e[0] + e[1]] for e in ents]


def decode_textures(c0, c1):
    import lzss
    n = struct.unpack_from('>I', c0, 4)[0]
    words, _ = lzss.decode(c1, 0, limit=0x800000)
    out, p = [], 0
    for k in range(n):
        w, h, off, _ = struct.unpack_from('>HHHH', c0, 0x14 + 8 * k)
        out.append((w, h, tuple(words[p:p + w * h]))); p += w * h
    return out


def flat_parts(M):
    return [(li, pi, p) for li, parts in enumerate(M['lists']) for pi, p in enumerate(parts)]


def compare_models(da, na, ca, db, nb, cb, label_a='A', label_b='B'):
    """two containers: chunk sizes, mesh part by part (points, polygons), textures decoded, animation definitions"""
    A, B = container_chunks(da, na, ca), container_chunks(db, nb, cb)
    out = [f'- chunks ({label_a} / {label_b}): {len(A)} / {len(B)}; sizes {[len(x) for x in A]} / {[len(x) for x in B]}; '
           f'equal: {["same" if i < len(B) and A[i] == B[i] else "differs" for i in range(min(len(A), len(B)))]}']
    try:
        MA, MB = x8model.mesh_read(A[2]), x8model.mesh_read(B[2])
        FA, FB = flat_parts(MA), flat_parts(MB)
        out.append(f'- mesh: part lists {[len(l) for l in MA["lists"]]} / {[len(l) for l in MB["lists"]]}; '
                   f'polygons {sum(len(p["polys"]) for _, _, p in FA)} / {sum(len(p["polys"]) for _, _, p in FB)}; '
                   f'points {sum(len(p["points"]) for _, _, p in FA)} / {sum(len(p["points"]) for _, _, p in FB)}')
        pa = collections.defaultdict(list)
        for li, pi, p in FB: pa[tuple(p['points'])].append((li, pi))
        shared = [(li, pi) for li, pi, p in FA if tuple(p['points']) in pa]
        out.append(f'- {len(shared)} of {len(FA)} parts of {label_a} have a part with exactly the same points in {label_b} (of {len(FB)}); '
                   f'parts only in {label_a}: {[(li, pi, len(p["points"])) for li, pi, p in FA if (li, pi) not in shared]}')
        out.append(f'  parts only in {label_b}: {[(li, pi, len(p["points"])) for li, pi, p in FB if not any(tuple(p["points"]) == tuple(q["points"]) for _, _, q in FA)]}')
        cx = lambda M: M
    except Exception as e:                                    # noqa: BLE001
        out.append(f'- mesh not read: {e}')
    try:
        TA, TB = decode_textures(A[0], A[1]), decode_textures(B[0], B[1])
        out.append(f'- textures: {len(TA)} / {len(TB)}; {sum(w * h for w, h, _ in TA)} / {sum(w * h for w, h, _ in TB)} pixels')
        out.append(f'  distinct colours {len({c for t in TA for c in t[2]})} / {len({c for t in TB for c in t[2]})}')
        if len(TA) == len(TB) and [(w, h) for w, h, _ in TA] == [(w, h) for w, h, _ in TB]:
            diffs = [sum(1 for x, y in zip(a[2], b[2]) if x != y) for a, b in zip(TA, TB)]
            out.append(f'  same sizes; pixels that differ per texture: {diffs} of {[w * h for w, h, _ in TA]}')
        else:
            same = [(k, l) for k, a in enumerate(TA) for l, b in enumerate(TB) if a == b]
            out.append(f'  textures with identical pixels in both: {same}')
    except Exception as e:                                    # noqa: BLE001
        out.append(f'- textures not compared: {e}')
    try:
        AA, AB = x8model.anim_read(A[3]), x8model.anim_read(B[3])
        da_ = [(d[0] & 0xFFF, d[1], d[2]) for d in AA['defs']]; db_ = [(d[0] & 0xFFF, d[1], d[2]) for d in AB['defs']]
        nm = lambda i: x8model.ANIM_NAMES.get(i, hex(i))
        out.append(f'- animations: {len(AA["defs"])} / {len(AB["defs"])} definitions, {len(AA["bones"])} / {len(AB["bones"])} bones, '
                   f'on-demand ones {sum(1 for d in AA["defs"] if d[0] & 0x1000)} / {sum(1 for d in AB["defs"] if d[0] & 0x1000)}')
        out.append(f'  {label_a}: ' + ', '.join(f'{nm(i)} {f}f' for st, f, i in da_))
        out.append(f'  {label_b}: ' + ', '.join(f'{nm(i)} {f}f' for st, f, i in db_))
    except Exception as e:                                    # noqa: BLE001
        out.append(f'- animations not read: {e}')
    return out


def spiriel(tags, uses):
    """S1's Spiriel (monster 0x80 in battle X1BTL127; monster 0x54 earlier) against S3's character 0x35"""
    d1, d3 = common.disc('S1'), common.disc('S3')
    L = ['## Spiriel: S1 monster 0x80 against S3 character 0x35\n']
    x014 = d1.read('X014.BIN'); base = 0x06088000
    lit = struct.unpack_from('>H', x014, 0x06091FD2 + 4 + 156 - base)[0]
    mv = struct.unpack_from('>H', x014, 0x06091FD8 - base)[0]
    assert lit == 0x80 and mv == 0xE854, 'S1 X014 model chain changed'
    L.append('Which model file S1 plays for monster 0x80: S1 X014 maps a monster to a model with a chain of compares '
             '(docs/ENGINE_NOTES.md, S1 monster -> model), and the chain holds `0x80 -> mov #84` (0x06091FD2: the literal 0x80 '
             'compared, 0x06091FD8: `mov #84,r8`, checked by this tool): monster 0x80 plays **model 0x54 = X8PC784.BIN**, the '
             'same file as the level 18 Spiriel (monster 0x54). `S1/monster_model_files.csv` is by model (entry 168 + model: 0x80 is '
             'the 6-byte dummy X8PC828.BIN) and the merged `Work/data/merged/monster_model_files.csv` is by monster: since 22 Nov 2026 '
             'its 27 chained monsters take their model\'s file (art.py MonsterModelFiles.merged reads the chain from the disc).\n')
    b1 = d1.read('X8PC784.BIN'); s3 = 'X8PC53X.BIN'; b3 = d3.read(s3); n3 = len(models.containers(b3))
    L.append(f'- S1 X8PC784.BIN: {len(b1)} bytes, 1 container, 4 chunks (no on-demand animations).')
    L.append(f'- S3 {s3}: {len(b3)} bytes, {n3} sub-models: tiers 1 and 2, slots 0-2 (`combat_models.csv`: Spiriel\'s S1 columns are `none`).')
    o3 = d3.files.get('X8PC784.BIN') and d3.read('X8PC784.BIN')
    same784 = o3 == b1
    msg = "byte-identical to S1's"
    if not same784:
        c1, c3 = container_chunks(d1, 'X8PC784.BIN', 0), container_chunks(d3, 'X8PC784.BIN', 0)
        msg = (f"differs from S1's (mesh similarity {multiset_sim(c1[2], c3[2]):.3f}, animation table "
               f"{multiset_sim(c1[3], c3[3]):.3f}, chunks {len(c1)} against {len(c3)})")
    L.append(f"- S3 X8PC784.BIN (S3's Spiriel monster 0x54): {msg}.\n")
    s1 = {n: d1.read(n) for n in d1.files if n.startswith('X8PC') and len(d1.read(n)) > 64}
    L.append('Closest S1 container to each S3 Spiriel sub-model (word-overlap similarity of the mesh and of the animation table, '
             'header of the tool):\n')
    rows = []
    for ci in range(n3):
        C3 = container_chunks(d3, s3, ci)
        best = []
        for n, b in s1.items():
            for cj, (o, ents, k, end) in enumerate(models.containers(b)):
                cs = [b[o + e[0]:o + e[0] + e[1]] for e in ents]
                if len(cs) < 4: continue
                best.append((multiset_sim(cs[2], C3[2]), multiset_sim(cs[3], C3[3]), n, cj))
        best.sort(key=lambda t: -(t[0] + t[1]))
        t = best[0]
        rows.append((f'S3 {s3}:{ci}', f'S1 {t[2]}:{t[3]}', f'{t[0]:.3f}', f'{t[1]:.3f}'))
    L.append(table(['S3 sub-model', 'closest S1 container', 'mesh similarity', 'animation similarity'], rows))
    L.append('\nDetail, S1 X8PC784.BIN:0 (A) against S3 X8PC53X.BIN:0 (B, tier 1 slot 0) and :3 (tier 2 slot 0):\n')
    for ci in (0, 3):
        L.append(f'S3 {s3}:{ci}')
        L.extend(compare_models(d1, 'X8PC784.BIN', 0, d3, s3, ci, 'S1', 'S3'))
        L.append('')
    return '\n'.join(L)


ENGINE = """## What keeping one copy needs from the engine

Every model file is named by its **directory index** (the file id the loader opens), through these tables
(`docs/ENGINE_NOTES.md` "combat models"; `DATA_TABLES.md` 9a):

| Who | Table that names the file | Where |
|---|---|---|
| S3 / PD party sub-models | model pack rows {file, stride, mask}, the sub-model is the container at file + n x stride | X014 0x0609AA00 (S3 59 rows, PD 60) |
| S2 party | 8-byte rows {first X8PCnnA-H file, a nibble per sub-model, 15 = none}; index c x 8 + tier x 4 + slot | X014 0x0609A5C4 (lookup 0x06097E94) |
| S1 party | 8 u32 file ids a character, -1 none | X014 0x060975A8 (read at 0x06092144) |
| S3 / PD monsters | by rule: model m -> file id 0x353 + m (literal 0xFFFFE353 at 0x06098D24); exceptions as byte pairs (S3 0x0609CED0, PD 0x0609CF78) | X014 0x06098CC4 |
| S2 monsters | halfword pairs {monster, model} to 0xFFFF, else the monster's id; then the S3 rule | X014 0x0609A528 |
| S1 monsters | a chain of 27 compares (monster -> model; 0x80 -> 0x54), then u32 file ids at 0x060975A8 + 4 x (168 + model) | X014 0x06091ED4, 0x060975A8 |

**Identical files (level 1).** Where a table is a list of file ids (S1's monsters and characters, the S3 / PD pack rows, S2's
first-file field), two rows may simply name the same file: the builder rewrites the row (S1's `monster_model_files` has a writer
already, `art.py`). Where the file id follows a rule (0x353 + model on S3, PD and S2), two model numbers cannot name one file: the
rule needs a lookup (model -> file id) in X014 (replace the `add r1,r8` at 0x06098CF0 by a table read), or the identical files
stay under their own numbers. Untested alternative with no engine change: two directory records for one extent (ISO 9660 allows
it; the engine finds files by directory index). Whether the Saturn's file system accepts it, and whether the builder's writer can
emit it, is to be tried on a test image before it is counted on. Together the identical files are the first table's total.

**Identical chunks (level 2).** A container's directory is {offset, size, room, 0} per chunk, offsets from the container's start
(`DATA_FORMATS.md` 6c) and the load state machine reads entries 0-3 and the on-demand ones in order (X014 0x06094AD8, 0x06094AC0).
Keeping one copy of a chunk means the entry must say which file and sector holds it: the fourth word (0 on every disc) could
carry that file id, and the loader (0x06094AD8, 0x060953AC, 0x0609547C, the read routine 0x060124DC) would read from there. It is
an engine change in the combat loader, sizable to test (every combat model). The gain beyond level 1 is 59.9 MB of models and
69.2 MB of sprite sectors (sprite banks addressed by {sector, size} pairs in X014/X0xx: the pairs could point at the shared sector
without a loader change, where the bank files are rebuilt by the builder: to be checked per bank).

**Near-identical (level 3).** Not worth an engine change: S1 / S2 versions differing in some points or animations are different
models (an older or newer build of the same character). The Unification may choose the S3 version for S1 / S2 characters
(`UNIFICATION.md`), after which the S1 / S2 files are dropped: that is a content decision (the S1 / S2 player sees S3's model),
asked of the user, not an engine one.
"""


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--discs', default=','.join(common.TAGS))
    ap.add_argument('--out', default='')
    ap.add_argument('--cache', default='')
    ap.add_argument('--spiriel', action='store_true')
    a = ap.parse_args()
    tags = a.discs.split(',')
    date = datetime.date.today().isoformat()
    out = a.out or os.path.join(common.PROJECT, 'Work', 'analysis', f'model_dupes_{date}.md')
    if a.cache and os.path.exists(a.cache):
        files, blobs = pickle.load(open(a.cache, 'rb'))
        for r in files.values(): r['kind'] = kind_of(r['name'])
    else:
        files, blobs = scan(tags)
        if a.cache: pickle.dump((files, blobs), open(a.cache, 'wb'), protocol=4)
    R = analyse(files, blobs); R['blobs'] = blobs
    text = report(files, R, tags, date)
    if a.spiriel: text += '\n\n' + spiriel(tags, usage())
    text += '\n\n' + ENGINE
    os.makedirs(os.path.dirname(out), exist_ok=True)
    with open(out, 'w', encoding='utf-8', newline='\n') as f: f.write(text + '\n')
    print(text[:3000]); print('written', out)


if __name__ == '__main__':
    main()
