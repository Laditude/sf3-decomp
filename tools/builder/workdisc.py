"""The work folder of a Definitive Standalone S1 / S2 build, made from the player's discs (22 Nov 2026).

The scenario builds (tools/decomp/banks_build.py) read what the project's tools made from the discs: the engine files and
scene files of each disc, the port of the scenario to Scenario 3's layout (converted maps, models, scene files, tables),
the analysis of the original scene files, the game-data tables. Until 22 Nov those came from the developer's own Work
folder. Now the builder makes them from the discs the player linked, into a folder of its own in the builder's data folder
(<data folder>/from_disc/<key>), and runs the build with SF3_WORK set to it, so no tool finds the developer's Work.

    key = the discs' identities (SHA-1 of each image's first track: S3, S1, S2, and the PD when it is linked), the
          scenario, and what the steps are made from (tools/port, tools/data, tools/text, tools/disc, tools/sh2, the
          data tables the merge reads: data/overrides, data/registry, data/pd_standalone)

The steps (each a tool of the project, run with SF3_DISCS naming the player's images and SF3_WORK this folder):
    tools/port/port_for_banks.py   extract (S3, S1, S2), xlate, s1layout (S1), retarget, port_scenes, the scene
                                   files' originals: WORK/S1, S2, S3, port/<S>, port/<S>bank, decomp_build/<S>/originals
    tools/data/extract.py          the tables of every linked disc and the merged tables (with data/overrides): WORK/data
What stays the project's own (shipped, no game data): the C of the engine and the scenes (decomp/), the tools, the hand-made
tables of the port inside the tools (xlate.py MANUAL, port_scenes.py SOURCES, retarget.py), the registries
(data/registry), the project's overrides (data/overrides) and the Premium Disc's recipes (data/pd_standalone).
A folder is kept by its key; the newest KEEP are kept, and none used in the last BUSY_HOURS (a build may still read it).

Developer's switch: SF3_WORK_COPIES=1 runs the scenario builds on the project's own Work folder as before (no folder is
made; the Work folder must hold the port).
"""
import os, sys, json, hashlib, shutil, time
import app_paths
from jobs import Failed
import wording

KEEP = 3                # (23 Nov 2026) one each for S1, S2 and the all-in-one (ALL): with 2 a Standalone's build removed
                        # the all-in-one's folder under its running build (campselui_all: X1S_RM52.BIN not found; OPEN_ISSUES O20)
BUSY_HOURS = 6          # a folder whose .done was touched this recently (each build touches it at its start) is not removed
FOLDER = 'from_disc'
DATA_TOOLS = ('tools/port', 'tools/data', 'tools/text', 'tools/disc', 'tools/sh2', 'tools/build_unified.py',
              'data/overrides', 'data/registry', 'data/pd_standalone')
# the discs a folder is made from: S3's engine, the scenario, the other scenario (its items), the PD (merged tables, optional)
SLOTS = ('S3', 'S1', 'S2', 'PD')


def use_work_copies():
    """the developer's switch: build on the project's Work folder (the port made there)"""
    return os.environ.get('SF3_WORK_COPIES') == '1'


def _sig_file():
    return os.path.join(app_paths.DATA_DIR, FOLDER, 'disc_sha1.json')


def _stat(t):
    """(size, modified time) an image's hash is kept by; an installed disc folder: the sum of its files' sizes and a
    number made of every file's name, size and time (the folder has no one file to stat)"""
    if not os.path.isdir(t):
        st = os.stat(t)
        return st.st_size, int(st.st_mtime)
    size, h = 0, hashlib.sha1()
    for root, dirs, files in os.walk(t):
        dirs.sort()
        for n in sorted(files):
            st = os.stat(os.path.join(root, n))
            size += st.st_size
            h.update(f'{os.path.relpath(os.path.join(root, n), t)}|{st.st_size}|{st.st_mtime_ns}|'.encode())
    return size, int(h.hexdigest()[:12], 16)


def _folder_sha1(t):
    """an installed disc folder's identity: the content SHA-1 (SF3PC's installer's, tools/disc/iso.py content_sha1: the
    system area and every file of the root directory), the same for any image of the disc"""
    sys.path.insert(0, os.path.join(app_paths.REPO, 'tools', 'disc'))
    import iso
    return iso.content_sha1(iso.Iso(t))


def disc_sha1(path):
    """SHA-1 of an image's first track (the .bin of a .cue's first FILE), kept by size and modified time. An installed
    disc folder (SF3PC): its content SHA-1 (_folder_sha1), kept by its files' sizes and times"""
    sys.path.insert(0, os.path.join(app_paths.REPO, 'tools', 'text'))
    import x5lib
    t = os.path.abspath(x5lib.track1(path))
    size, mtime = _stat(t)
    try: store = json.load(open(_sig_file(), encoding='utf-8'))
    except (OSError, ValueError): store = {}
    k = os.path.normcase(t)
    e = store.get(k)
    if e and e['size'] == size and e['mtime'] == mtime: return e['sha1']
    if os.path.isdir(t): sha = _folder_sha1(t)
    else:
        h = hashlib.sha1()
        with open(t, 'rb') as f:
            for blk in iter(lambda: f.read(1 << 24), b''): h.update(blk)
        sha = h.hexdigest()
    store[k] = dict(size=size, mtime=mtime, sha1=sha)
    try:
        os.makedirs(os.path.dirname(_sig_file()), exist_ok=True)
        json.dump(store, open(_sig_file(), 'w', encoding='utf-8'), indent=0)
    except OSError:
        pass
    return sha


def _cached_sha1(path):
    """an image's SHA-1 when disc_sha1 has it (the image unchanged since), else None: no hashing"""
    sys.path.insert(0, os.path.join(app_paths.REPO, 'tools', 'text'))
    import x5lib
    try:
        t = os.path.abspath(x5lib.track1(path)); size, mtime = _stat(t)
        e = json.load(open(_sig_file(), encoding='utf-8')).get(os.path.normcase(t))
    except (OSError, ValueError):
        return None
    return e['sha1'] if e and e['size'] == size and e['mtime'] == mtime else None


_TOOLS = {}


def _tools_sig():
    """what the steps are made from (DATA_TOOLS' contents), worked out again when a file's size or time changed"""
    import recipes
    quick = recipes._tree_sig(app_paths.REPO, DATA_TOOLS, contents=False)
    if _TOOLS.get('quick') != quick:
        _TOOLS.update(quick=quick, full=recipes._tree_sig(app_paths.REPO, DATA_TOOLS))
    return _TOOLS['full']


def patch_sig(disc):
    """(9 Dec 2026) the fingerprint of the translation's patch files an original disc gets its English files from (the linked
    folder: SF3_PATCH_FOLDER, the settings', the default one), '' when it gets none: the folder holds what they make"""
    if not disc: return ''
    import discs as discs_mod
    r = discs_mod.patch_folder(app_paths.effective_patch_folder())
    if r['state'] != 'ok': return ''
    sys.path.insert(0, os.path.join(app_paths.REPO, 'tools', 'disc'))
    import patch_view
    sys.path.insert(0, os.path.join(app_paths.REPO, 'tools', 'text'))
    import x5lib
    return patch_view.sig_for(x5lib.track1(disc), r['path'])


def key(scen, given, hash_discs=True):
    """the folder's key (see the module's text): {slot: image} of the linked discs. HASH_DISCS false: None when an image
    isn't hashed yet (the plan's look, which never reads a whole image)"""
    h = hashlib.sha1(('from_disc 1 ' + scen).encode())
    for s in SLOTS:
        sha = '-'
        if given.get(s):
            sha = disc_sha1(given[s]) if hash_discs else _cached_sha1(given[s])
            if sha is None: return None
        h.update((s + ':' + sha + '\n').encode())
        ps = patch_sig(given.get(s))
        if ps: h.update((s + ' English from the patch folder:' + ps + '\n').encode())
    h.update(_tools_sig().encode())
    return h.hexdigest()[:24]


def existing(scen, given):
    """the folder an earlier build made for these discs, or None"""
    k = key(scen, given, hash_discs=False)
    d = folder_of(k) if k else None
    return d if d and os.path.isfile(os.path.join(d, '.done')) else None


def folder_of(k):
    return os.path.join(app_paths.DATA_DIR, FOLDER, k)


def prepare(job, scen, given, tmp):
    """the work folder for SCEN ('S1' or 'S2'; 'ALL': both, the all-in-one Definitive) from the linked discs GIVEN ({slot: .cue}); made when it isn't there. TMP:
    the run's temporary folder. Returns (folder, key)"""
    import recipes
    for s in ('S3', 'S1', 'S2'):
        if s not in given: raise Failed(wording.t('msg.build.banks.disc_missing', disc=wording.t('slot.' + s)))
    job.say(wording.t('msg.build.fromdisc.checking'))
    k = key(scen, given)
    d = folder_of(k)
    if os.path.isfile(os.path.join(d, '.done')):
        os.utime(os.path.join(d, '.done'))
        job.say(wording.t('msg.build.fromdisc.cached'))
        return d, k
    root = os.path.dirname(d)
    work = '%s.tmp%d' % (d, os.getpid())
    if os.path.isdir(work): shutil.rmtree(work)
    env = {'SF3_WORK': work, 'SF3_DISCS': json.dumps(given), 'TMP': tmp, 'TEMP': tmp, 'TMPDIR': tmp}
    py = [sys.executable, '-I']
    # (27 Nov 2026, SF3PC request 37) the Premium Disc is in the key but only adds to WORK/data (the merged tables): a folder
    # made from the same S3, S1 and S2 discs without it (the installer's ports step runs before the PD is linked) holds
    # the same conversions, so it is taken as it is and only the tables are read again, with the PD (about 3 of 10 minutes)
    nopd = key(scen, {s: g for s, g in given.items() if s != 'PD'}) if given.get('PD') else None
    base = folder_of(nopd) if nopd else None
    if base and os.path.isfile(os.path.join(base, '.done')) and os.path.isdir(os.path.join(base, 'port')):
        job.say(wording.t('msg.build.fromdisc.cached'))
        shutil.copytree(base, work)
        os.remove(os.path.join(work, '.done'))
        shutil.rmtree(os.path.join(work, 'data'), ignore_errors=True)
    else:
        os.makedirs(work)
        # (23 Nov 2026) 'ALL', the all-in-one Definitive: both scenarios' ports in one folder (each its own port/<S>bank)
        for s in (('S1', 'S2') if scen == 'ALL' else (scen,)):
            job.say(wording.t('msg.build.fromdisc.port', scenario=wording.t('slot.' + s)))
            if job.run(py + [app_paths.repo_path('tools', 'port', 'port_for_banks.py'), work, s], cwd=app_paths.REPO, env=env):
                raise Failed(wording.t('msg.build.fromdisc.port_failed', scenario=wording.t('slot.' + s)))
    job.say(wording.t('msg.build.fromdisc.tables'))
    discs = ','.join(s for s in SLOTS if given.get(s))
    if job.run(py + [app_paths.repo_path('tools', 'data', 'extract.py'), '--discs', discs, '--out', os.path.join(work, 'data')],
               cwd=app_paths.REPO, env=env):
        raise Failed(wording.t('msg.build.fromdisc.tables_failed'))
    open(os.path.join(work, '.done'), 'w').close()
    if os.path.isdir(d): shutil.rmtree(d)
    os.rename(work, d)
    old = sorted((os.path.getmtime(os.path.join(root, n, '.done')), n) for n in os.listdir(root)
                 if os.path.isfile(os.path.join(root, n, '.done')))
    for t, n in old[:-KEEP]:
        if time.time() - t >= BUSY_HOURS * 3600: shutil.rmtree(os.path.join(root, n), ignore_errors=True)
    return d, k
