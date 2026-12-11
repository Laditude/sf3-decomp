"""The build's parallel jobs (24 Nov 2026): a build's independent compiles (a module's hybrid, a module's relink, a scene
file's build and relink) run in a pool of SF3_BUILD_JOBS workers (default 6; 1 = the old one-at-a-time behaviour, in
this process, no pool). The results come back in the order of the items, so every shared output (logs, manifests, the
summary lines, which file lands where) is the one the sequential run makes.

    import parjobs
    results = parjobs.map_ordered(fn, items, initializer=init, initargs=(...))   # [fn(item) for item in items]

FN and INITIALIZER must be module-level functions of an importable module (not of a script run as __main__): the
workers are fresh processes (spawn) that import them by name. A worker keeps what its initializer loaded (a disc's
scene analysis, the module scan) for all its items. Each worker's temporary files are its own (hybrid.build,
relink.relink, relink_modules.relink each make a tempfile.mkdtemp folder).

threads_map_ordered: the same for work that is only a child process's wait (build_modules.py runs hybrid.py per
module), in threads.
"""
import os, sys, time, concurrent.futures as cf
if os.environ.get('SF3_HANG_DUMP'):          # (stacks of a stuck process: hangdump.py; no effect otherwise)
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    import hangdump

DEFAULT_JOBS = 6


def jobs():
    """the worker count: SF3_BUILD_JOBS (a whole number from 1), default 6"""
    v = os.environ.get('SF3_BUILD_JOBS', '').strip()
    try: n = int(v) if v else DEFAULT_JOBS
    except ValueError: n = DEFAULT_JOBS
    return max(1, n)


def _report(what, n_items, n_jobs, t0):
    print(f'[parjobs] {what}: {n_items} items, {n_jobs} worker{"s" if n_jobs != 1 else ""}, {time.time() - t0:.1f} s', flush=True)


def map_ordered(fn, items, initializer=None, initargs=(), what=None, cost=None):
    """[fn(x) for x in items] with the items spread over SF3_BUILD_JOBS worker processes; with 1 worker (or one item) in
    this process after INITIALIZER(*INITARGS), as the workers would. An exception of FN is raised here (the first, in
    item order). WHAT: a name for the timing line. COST: item -> a number; the costly items start first (the
    results stay in item order), so the last worker is not left with the largest file"""
    items = list(items)
    n = min(jobs(), len(items))
    t0 = time.time()
    if n <= 1:
        if initializer: initializer(*initargs)
        out = [fn(x) for x in items]
        if what: _report(what, len(items), 1, t0)
        return out
    import multiprocessing
    with cf.ProcessPoolExecutor(max_workers=n, mp_context=multiprocessing.get_context('spawn'),
                                initializer=initializer, initargs=initargs) as ex:
        # chunks of one: the items differ a lot in cost (a large scene file takes a minute), and the pool hands the
        # next one to whichever worker is free
        order = sorted(range(len(items)), key=lambda i: -cost(items[i])) if cost else range(len(items))
        futs = {i: ex.submit(fn, items[i]) for i in order}
        out = [futs[i].result() for i in range(len(items))]
    if what: _report(what, len(items), n, t0)
    return out


def threads_map_ordered(fn, items, what=None):
    """[fn(x) for x in items] in SF3_BUILD_JOBS threads (for work that waits on child processes)"""
    items = list(items)
    n = min(jobs(), len(items))
    t0 = time.time()
    if n <= 1:
        out = [fn(x) for x in items]
    else:
        with cf.ThreadPoolExecutor(max_workers=n) as ex:
            out = list(ex.map(fn, items))
    if what: _report(what, len(items), max(n, 1), t0)
    return out
