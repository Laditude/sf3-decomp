"""A content-keyed cache for compile/link outputs (25 Nov 2026, the build-cache work; docs/BUILDING.md).

The image builds repeat most of their work: a scene file's hybrid (hybrid.build) and relink (relink.py) are pure functions of
their inputs, and two builds that differ in one module or one tool give the same answer for the other 500 files. Each
result is kept under a SHA-1 of exactly what it was made from:

  - the C as the compiler sees it (`gcc -E -P` with the build's own flags: the file, every header it really includes, the
    -D switches), and the raw source with the "..." includes (hybrid.py reads its ENTRY/KEEP/... marks from that text);
  - the original file's bytes, the base address, the symbols the link script provides, --pack / --pack-keep, the options;
  - the tools: the contents of hybrid.py, relink.py (for a relink), option_index.py, disasm.py and this file, and the
    toolchain executables (size, mtime) -- so a build with another compiler or another version of a tool never reads an
    older result (the stamp convention of tools/cachestamp.py: contents, not history).
Nothing else is read, so the same answer is found from any worktree or build copy. A header's unrelated edit that does
change the preprocessed text (a new prototype) is a miss, never a wrong hit.

Where: SF3_BUILD_CACHE=<folder>, else <Work>/cache/build (Work: SF3_WORK, else the project's Work folder found from the
repository; the builder's own run gets the builder's folder). One file a result, `<kind>/<ab>/<key>.sfc` under
`v<VERSION>/`, written to a temporary name and renamed (two builds at once can't corrupt it; a file is also checked by its
own SHA-1 when read, a bad one is a miss). Size: at most SF3_BUILD_CACHE_MAX_MB (default 1536) -- the oldest-used files go
(a read refreshes a file's time); pruned at most every 6 hours by whichever process writes, or `prune`.
Off: SF3_BUILD_CACHE=off (or 0/no/none), and SF3_BUILD_FRESH=1 (the timing / identity runs). SF3_BUILD_CACHE_LOG=<file>
appends a line per hit / miss / store.

    python -I tools/decomp/buildcache.py stats | prune | clear | where
"""
import os, sys, io, re, json, time, struct, hashlib, tempfile, subprocess, contextlib, random
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
VERSION = 1
MAGIC = b'SFC1'
OFF_WORDS = ('off', '0', 'no', 'none', 'false')
PRUNE_EVERY = 6 * 3600
OUT_MARK = '\x01OUT\x01'                    # an output path in a stored text (the report's first line, the overflow note)

_state = {}
_hy = None


def bind(hybrid_module):
    """the hybrid module in use (hybrid.py run as a script is `__main__`, so it can't be imported by name)"""
    global _hy
    _hy = hybrid_module
    return sys.modules[__name__]


def _hybrid():
    if _hy is not None: return _hy
    sys.path.insert(0, HERE)
    import hybrid
    return hybrid


# ---- where, on or off -------------------------------------------------------------------------------------------------
def _work():
    """the Work folder: SF3_WORK; else the Work folder this checkout sits in (a worktree under Work/tmp/<name>/wt: the nearest
    parent named Work that has decomp_build), else two levels above the repository (the main checkout)"""
    w = os.environ.get('SF3_WORK')
    if w and os.path.isdir(w): return w
    d = ROOT
    for _ in range(8):
        d = os.path.dirname(d)
        if os.path.basename(d).lower() == 'work' and os.path.isdir(os.path.join(d, 'decomp_build')): return d
    p = os.path.normpath(os.path.join(ROOT, '..', '..', 'Work'))
    return p if os.path.isdir(p) else None


def folder():
    """the cache folder (made on first use), or None when the cache is off or has no place to live"""
    if 'folder' in _state: return _state['folder']
    f = None
    v = os.environ.get('SF3_BUILD_CACHE', '').strip()
    if v.lower() in OFF_WORDS or os.environ.get('SF3_BUILD_FRESH') == '1': f = None
    else:
        base = v or ((_work() and os.path.join(_work(), 'cache', 'build')) or None)
        if base:
            f = os.path.join(base, f'v{VERSION}')
            try:
                os.makedirs(f, exist_ok=True)
                _stamp(base)
            except OSError: f = None
    _state['folder'] = f
    return f


def enabled():
    return folder() is not None


def _stamp(base):
    """.stamp.json of the cache folder (tools/cachestamp.py's form: kind, commit, made); the entries are keyed by content, so it
    only says what made the folder"""
    p = os.path.join(base, '.stamp.json')
    if os.path.exists(p): return
    s = dict(kind='buildcache', format=VERSION, made=time.strftime('%Y-%m-%d %H:%M:%S'))
    try:
        import cachestamp
        s['commit'] = cachestamp.git('rev-parse', 'HEAD') or '?'
    except Exception: pass
    try:
        with open(p + f'.{os.getpid()}.tmp', 'w', encoding='utf-8') as fh: json.dump(s, fh, indent=1)
        os.replace(p + f'.{os.getpid()}.tmp', p)
    except OSError: pass


def _log(what, kind, key, extra=''):
    p = os.environ.get('SF3_BUILD_CACHE_LOG')
    if not p: return
    try:
        with open(p, 'a', encoding='utf-8') as fh: fh.write(f'{time.strftime("%H:%M:%S")} {os.getpid()} {what} {kind} {key[:12]} {extra}\n')
    except OSError: pass


# ---- keys -------------------------------------------------------------------------------------------------------------------
def digest(*parts):
    """SHA-1 over the parts (bytes, str, or anything JSON can write), each length-prefixed"""
    h = hashlib.sha1()
    for p in parts:
        if isinstance(p, str): p = p.encode('utf-8')
        elif not isinstance(p, (bytes, bytearray)): p = json.dumps(p, sort_keys=True, default=lambda o: sorted(o)).encode('utf-8')
        h.update(struct.pack('>Q', len(p))); h.update(p)
    return h.hexdigest()


def file_sha(path):
    h = hashlib.sha1()
    with open(path, 'rb') as f: h.update(f.read().replace(b'\r\n', b'\n'))
    return h.hexdigest()


def tools_sha(*extra):
    """contents of hybrid.py and what it imports (disasm.py; option_index.py, loaded by path), this file, and EXTRA (names under
    tools/decomp/); memoised for the process"""
    k = ('tools',) + extra
    if k in _state: return _state[k]
    files = ['tools/decomp/hybrid.py', 'tools/decomp/option_index.py', 'tools/sh2/disasm.py', 'tools/decomp/buildcache.py']
    try:
        import cachestamp
        files = sorted(set(cachestamp.closure(files)) | set(files))
    except Exception: pass
    files += [x if '/' in x else 'tools/decomp/' + x for x in extra]
    h = hashlib.sha1()
    for f in files:
        h.update(f.encode()); h.update(file_sha(os.path.join(ROOT, f)).encode())
    tc = _toolchain()
    h.update(tc.encode())
    _state[k] = h.hexdigest()
    return _state[k]


def _toolchain():
    """the compiler and binutils executables' sizes and times"""
    hybrid = _hybrid()
    out = []
    for n in ('gcc', 'ld', 'objdump', 'objcopy', 'as', 'nm'):
        try:
            p = hybrid.tool(n); st = os.stat(p); out.append(f'{n}:{st.st_size}:{st.st_mtime_ns}')
        except (OSError, AttributeError): out.append(n + ':?')
    return ' '.join(out)


def preprocess(gcc_args):
    """the text the compiler sees: `gcc <args> -E -P`, args as for the compile without -c/-o; None if it fails (then no key,
    the build runs as it did)"""
    hybrid = _hybrid()
    try:
        r = subprocess.run([hybrid.tool('gcc'), *gcc_args, '-E', '-P'], capture_output=True, env=_env(hybrid))
    except OSError: return None
    return r.stdout if r.returncode == 0 else None


def _env(hybrid):
    return dict(os.environ, TMP=tempfile.gettempdir(), TEMP=tempfile.gettempdir(),
                PATH=os.pathsep.join([hybrid.TC, os.path.join(hybrid.TC, '..', '..', 'msys2', 'usr', 'bin'), os.environ.get('PATH', '')]))


# ---- the store --------------------------------------------------------------------------------------------------------------
def _path(kind, key):
    return os.path.join(folder(), kind, key[:2], key + '.sfc')


def get(kind, key):
    """{name: bytes}, 'cost' (seconds the result took) in meta -> (entry, meta), or None"""
    f = folder()
    if not f or not key: return None
    p = _path(kind, key)
    try:
        with open(p, 'rb') as fh: raw = fh.read()
        if raw[:4] != MAGIC: raise ValueError('magic')
        n, = struct.unpack_from('>I', raw, 4)
        head = json.loads(raw[8:8 + n].decode('utf-8'))
        body = raw[8 + n:]
        if hashlib.sha1(body).hexdigest() != head['sha1']: raise ValueError('sha1')
        ent, o = {}, 0
        for name, ln in head['parts']:
            ent[name] = body[o:o + ln]; o += ln
    except FileNotFoundError:
        _log('miss', kind, key); return None
    except (OSError, ValueError, KeyError, struct.error):
        _log('bad', kind, key); return None
    try: os.utime(p)                              # recently used: pruned last
    except OSError: pass
    _log('hit', kind, key, f'saved {head.get("cost", 0):.1f}s')
    return ent, head


def put(kind, key, entry, cost=0.0):
    """store ENTRY ({name: bytes}); atomic (a temporary file in the folder, renamed); best effort: a failure is ignored"""
    f = folder()
    if not f or not key: return
    p = _path(kind, key)
    if os.path.exists(p): return                 # (content-keyed: what is there is the same)
    parts = [(k, v if isinstance(v, bytes) else v.encode('utf-8')) for k, v in sorted(entry.items())]
    body = b''.join(v for _, v in parts)
    head = json.dumps(dict(sha1=hashlib.sha1(body).hexdigest(), cost=round(cost, 2), made=time.strftime('%Y-%m-%d %H:%M:%S'),
                           parts=[(k, len(v)) for k, v in parts])).encode('utf-8')
    tmp = f'{p}.{os.getpid()}.{random.getrandbits(32):08x}.tmp'
    try:
        os.makedirs(os.path.dirname(p), exist_ok=True)
        with open(tmp, 'wb') as fh: fh.write(MAGIC + struct.pack('>I', len(head)) + head + body)
        os.replace(tmp, p)
        _log('store', kind, key, f'{len(body)} bytes cost {cost:.1f}s')
    except OSError:
        try: os.remove(tmp)
        except OSError: pass
        return
    _maybe_prune()


def entries():
    f = folder()
    if not f: return []
    out = []
    for d, _, names in os.walk(f):
        for n in names:
            if n.endswith('.sfc'):
                p = os.path.join(d, n)
                try: st = os.stat(p); out.append((st.st_mtime, st.st_size, p))
                except OSError: pass
    return out


def limit_bytes():
    try: return int(float(os.environ.get('SF3_BUILD_CACHE_MAX_MB', '1536')) * 1024 * 1024)
    except ValueError: return 1536 * 1024 * 1024


def prune(limit=None):
    """delete the oldest-used entries until the folder is within the limit -> (files removed, bytes now)"""
    limit = limit_bytes() if limit is None else limit
    es = sorted(entries())
    total = sum(s for _, s, _ in es)
    n = 0
    for _, s, p in es:
        if total <= limit: break
        try: os.remove(p); total -= s; n += 1
        except OSError: pass
    for d, _, names in os.walk(folder() or '.'):          # leftovers of a killed writer
        for x in names:
            if x.endswith('.tmp'):
                q = os.path.join(d, x)
                try:
                    if time.time() - os.path.getmtime(q) > 3600: os.remove(q)
                except OSError: pass
    return n, total


def _maybe_prune():
    f = folder()
    mark = os.path.join(os.path.dirname(f), '.pruned')
    try:
        if time.time() - os.path.getmtime(mark) < PRUNE_EVERY: return
    except OSError: pass
    lock = os.path.join(os.path.dirname(f), '.prune.lock')
    try:
        if os.path.exists(lock) and time.time() - os.path.getmtime(lock) > 600: os.remove(lock)
        os.close(os.open(lock, os.O_CREAT | os.O_EXCL | os.O_WRONLY))
    except OSError: return
    try:
        prune()
        open(mark, 'w').close()
    finally:
        try: os.remove(lock)
        except OSError: pass


# ---- the stored build outputs -----------------------------------------------------------------------------------------------
_LINE_RE = re.compile(r'(#line \d+ ")[^"]*[/\\]([^"/\\]*")')


def norm_text(text, *paths):
    """TEXT as a key part: `#line N "path"` keeps its file's name only (the folder is the worktree's or a build copy's) and
    each of PATHS (where this build writes) becomes a mark: the same C and report from another folder are the same"""
    text = _LINE_RE.sub(lambda m: m.group(1) + m.group(2), text)
    for p in paths:
        if p: text = text.replace(p, OUT_MARK)
    return text


def mark_out(text, out):
    return text.replace(out, OUT_MARK) if out else text


def unmark_out(text, out):
    return text.replace(OUT_MARK, out)


def cc_obj(gcc_cmd, src, obj, post=None, tools=()):
    """`gcc_cmd` (the executable and its arguments, no -c/-o) compiling SRC to OBJ, the object kept by what the compiler sees:
    the preprocessed text and the non -I, non -include flags, the tools. POST(obj) (a step that rewrites the object, e.g.
    sh_noalign.relax_safe) runs on a miss, before the object is kept; its file goes in TOOLS. Returns whether it was a hit"""
    hybrid = _hybrid()
    exe, args = gcc_cmd[0], list(gcc_cmd[1:])
    key = None
    if enabled():
        text = preprocess(args + [src])
        if text is not None:
            flags = []
            it = iter(args)
            for a in it:
                if a in ('-I', '-include'): next(it, None); continue
                flags.append(a)
            key = digest('cc', tools_sha(*tools), flags, text, bool(post))
    hit = get('cc', key) if key else None
    if hit:
        with open(obj, 'wb') as fh: fh.write(hit[0]['obj'])
        return True
    t = time.time()
    hybrid.run([*gcc_cmd, '-c', src, '-o', obj])
    if post: post(obj)
    if key: put('cc', key, {'obj': open(obj, 'rb').read()}, time.time() - t)
    return False


def main():
    import argparse
    ap = argparse.ArgumentParser()
    ap.add_argument('op', choices=['stats', 'prune', 'clear', 'where'])
    a = ap.parse_args()
    sys.path.insert(0, HERE)
    f = folder()
    if a.op == 'where':
        print(f or 'off (SF3_BUILD_CACHE / SF3_BUILD_FRESH, or no Work folder)'); return
    if not f: sys.exit('the build cache is off')
    es = entries()
    if a.op == 'stats':
        by = {}
        for _, s, p in es:
            k = os.path.relpath(p, f).split(os.sep)[0]
            c, b = by.get(k, (0, 0)); by[k] = (c + 1, b + s)
        print(f'{f}: {len(es)} entries, {sum(s for _, s, _ in es) / 2 ** 20:.1f} MB (limit {limit_bytes() / 2 ** 20:.0f} MB)')
        for k, (c, b) in sorted(by.items()): print(f'  {k}: {c} entries, {b / 2 ** 20:.1f} MB')
    elif a.op == 'prune':
        n, left = prune()
        print(f'{n} removed, {left / 2 ** 20:.1f} MB left')
    else:
        import shutil
        shutil.rmtree(f, ignore_errors=True)
        print(f'cleared {f}')


if __name__ == '__main__':
    main()
