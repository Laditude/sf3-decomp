"""A job queue that keeps the machine busy without overloading it: long test and pipeline runs queued with the
processes they use and what they wait for; the runner starts the next ready job whenever there is room, i.e. the
running jobs' slots plus the new one's fit the budget and the whole machine's CPU plus the new job's weight is under the
target (other work, such as fixer agents' emulators, counts too). Jobs run from the repository root (or --tools DIR) with
TMP/TEMP on P: (Work/tmp/main); each writes its output to Work/jobq/<name>.log, whose first line says which commit of the
tools it ran (and how far main is ahead).

    python -I tools/jobq.py add NAME [--slots N] [--weight CORES] [--after NAME[,NAME]] [--after-pid PID[,PID]] [--if-ok]
            [--idle-timeout MIN] [--max-time MIN] [--tools DIR] [--boot-check IMAGE.cue [--boot-frames N] [--boot-args "..."]]
            [--priority N] [--io heavy|light] -- COMMAND ARG...
    python -I tools/jobq.py run [--budget 13] [--target 80] [--min-free-gb 4] [--io-max 2]     until nothing is queued or running
    python -I tools/jobq.py status
    python -I tools/jobq.py prio N NAME...                      set queued jobs' priority

--priority N (default 0; 27 Nov 2026): of the jobs that are ready, higher priorities are tried first (in the order queued
within a priority), so merge gates and proofs (0) start before a regression run's jobs (nightly.py queues them at -1); the
slots and the load target are as before, and a job already running is never stopped for a higher one.

--io heavy|light (30 Nov 2026): the disk, not the CPU, is the bottleneck (P: is one HDD: image builds and fitchecks read and write
gigabytes). At most --io-max jobs (default 2) that are disk-heavy run at once; CPU-only jobs fill the rest. A job is heavy when
--io says so, else when its command is an image build (build.py with a definitive recipe, not --check; banks_build.py image;
alltest_build.py) or a fitcheck (build.py fitcheck, fitcheck.py, a fit*.sh wrapper), so jobs queued before this are covered too;
--io light turns that off for one job.

--after: start only once those jobs have ended (with --if-ok: ended with exit status 0, else the job is dropped, with the
reason in its note; a dropped job drops its own --if-ok dependants in turn).
--weight: the CPU the job is expected to use, in cores (default: its slots; 6 for a 7-slot image build, which runs
SF3_BUILD_JOBS=6 workers). The gate starts a job only if measured machine CPU + 100 * weight / cores stays under --target.
--idle-timeout MIN (default 20, 0 = off): a job whose whole process tree used no CPU and did no I/O for that long is killed
and marked failed "hung". --max-time MIN: the same for a job that ran longer than that. Only trees this runner started.
--tools DIR: run the job from DIR (a frozen copy of the tools) instead of the runner's repository; either way the commit of
the copy is stamped in the log and the queue entry (tool_commit, tool_behind = commits main is ahead).
--boot-check IMAGE.cue: first queue NAME.boot (tools/builder/boot_check.py on the image, a few thousand frames) and run NAME
only if it passes (--if-ok): a failed boot drops the long run, with the boot check's last line as the reason.

A runner reaps every loop: a running job whose process has died (the runner itself was restarted, or the job was started by
an earlier runner) is marked failed ("process died"), its slots are freed, and its --if-ok dependants dropped.
The queue lives in Work/jobq/queue.json; every read-modify-write is under the lock (a directory, os.mkdir is atomic) and the
file is replaced atomically (jobq.edit() for other scripts; readers may just call load()).
"""
import os, sys, json, time, argparse, subprocess, ctypes
from ctypes import wintypes
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path.insert(0, os.path.join(ROOT, 'emu'))
from paths import WORK as _PATHS_WORK


def _git_out(*args):
    try:
        r = subprocess.run(['git', '-C', ROOT] + list(args), capture_output=True, text=True, timeout=30)
        return r.stdout.strip() if r.returncode == 0 else ''
    except (OSError, subprocess.SubprocessError):
        return ''


def resolve_work():
    """(the Work folder holding the queue, the main checkout's path when this repository is a git worktree else None).
    O79 (25 Nov 2026): emu/paths.py's WORK is REPO/../../Work, which in a worktree (Work/tmp/<x>/wt) is Work/tmp/Work: a queue
    no runner reads, so a job added there waited for ever. SF3_WORK names the folder when set (it must exist); a worktree finds
    the real one from the main checkout (the parent of git's common directory)."""
    env = os.environ.get('SF3_WORK')
    if env:
        if not os.path.isdir(env): sys.exit(f'jobq: SF3_WORK={env} is not a folder')
        return env, None
    if os.path.isdir(os.path.join(ROOT, '.git')) or not os.path.exists(os.path.join(ROOT, '.git')):
        return _PATHS_WORK, None                         # the main checkout (or a plain copy of the tools)
    common = _git_out('rev-parse', '--path-format=absolute', '--git-common-dir')
    main = os.path.dirname(os.path.normpath(common)) if common else ''
    work = os.path.normpath(os.path.join(main, '..', '..', 'Work')) if main else ''
    if not work or not os.path.isdir(os.path.join(work, 'jobq')):
        sys.exit(f'jobq: {ROOT} is a git worktree and the real Work folder was not found from its main checkout ({main or "?"}); '
                 f'set SF3_WORK to the Work folder, or run jobq.py from the main checkout')
    return work, main


WORK, MAIN_CHECKOUT = resolve_work()
Q = os.path.join(WORK, 'jobq')
QF = os.path.join(Q, 'queue.json')
TMPDIR = os.environ.get('SF3_JOBQ_TMP') or os.path.join(WORK, 'tmp', 'main')   # (3 Dec 2026) the runner sets it to the SSD
DEFAULT_IDLE = 20.0                      # minutes
RESERVE_AFTER = float(os.environ.get('JOBQ_RESERVE_AFTER', 15 * 60))   # seconds a blocked job waits before its slots are kept for it
# (4 Dec 2026: the PC hung: commit 44 GB on 32 GB of RAM paged to P:\pagefile.sys on the HDD, three sessions' batches at once;
# PC Native's measure and its gate's numbers) every job, the first included, starts only with physical memory >= PHYS_FLOOR and
# commit headroom >= --min-free-gb (at least COMMIT_FLOOR) after it and the jobs this pass started, each job counted at least JOB_MEM_MIN
PHYS_FLOOR = float(os.environ.get('JOBQ_PHYS_FLOOR', 4))
# (8 Dec 2026, the owner: "We can also reduce the commit headroom limiter from 8GB to 4GB": every start waited for commit with
# ~10 GB of physical memory free; the pagefile is on D: (SSD), system-managed, barely used; PHYS_FLOOR stays the guard)
COMMIT_FLOOR = float(os.environ.get('JOBQ_COMMIT_FLOOR', 4))
JOB_MEM_MIN = 1.5
# a disk-heavy job starts only while every physical disk was idle at least DISK_IDLE_MIN % over the last sample (the queue's own
# io-max counts only its own jobs; the other sessions' runs and paging load the same disks)
DISK_IDLE_MIN = float(os.environ.get('JOBQ_DISK_IDLE_MIN', 30))
# (4 Dec 2026, PC Native: the pagefile moved to D: and grows into its free space) a disk-heavy job starts only while the drive of
# the queue's temp folder (D: here) has at least DISK_FREE_MIN_GB free
DISK_FREE_MIN_GB = float(os.environ.get('JOBQ_DISK_FREE_MIN_GB', 16))


def disk_free_gb():
    import shutil
    d = os.environ.get('SF3_JOBQ_TMP') or 'D:/'
    try: return shutil.disk_usage(os.path.splitdrive(os.path.abspath(d))[0] + os.sep).free / 2**30
    except OSError: return 1e9
# (4 Dec 2026, the owner: batches starting at the same moment, "the outcome could have damaged components") jobs start one at a
# time, START_GAP seconds apart, so the memory, CPU and disk rules see the last job's real load before the next one; a heavy
# start also waits START_GAP after ANY session's heavy start recorded in SHARED_STAMP (a file the other sessions' gates can
# read and write: the time of their last heavy start, seconds since the epoch)
START_GAP = float(os.environ.get('JOBQ_START_GAP', 60))
SHARED_STAMP = os.environ.get('JOBQ_SHARED_STAMP', r'D:/SharedGate/last_heavy_start')


def shared_last_start():
    try:
        with open(SHARED_STAMP, encoding='ascii') as f: return float(f.read().split()[0])
    except (OSError, ValueError, IndexError):
        return 0.0


def gate(a):
    """(4 Dec 2026) block until a heavy start of N jobs is allowed machine-wide: physical memory >= PHYS_FLOOR + 1.5 GB a job and
    commit headroom >= COMMIT_FLOOR + 1.5 GB a job, every disk >= DISK_IDLE_MIN % idle, START_GAP after the last heavy start
    of any session (SHARED_STAMP); then stamp it. For agents and other sessions' scripts: run it right before the heavy
    command. Exit 0 when allowed, 1 after --max seconds without it."""
    t0 = time.time(); said = None
    while True:
        phys, commit_free = mem_free_gb(); need = JOB_MEM_MIN * a.jobs
        idle, dname = disk_idle_min(); gap = time.time() - shared_last_start()
        why = (f'memory: {phys:.1f} GB physical / {commit_free:.1f} GB commit free' if phys - need < PHYS_FLOOR or commit_free - need < COMMIT_FLOOR
               else f'disk {dname} {idle:.0f} % idle' if idle < DISK_IDLE_MIN
               else f'another heavy start {gap:.0f} s ago' if gap < START_GAP else None)
        if why is None:
            shared_mark_start(a.label); print('gate: go'); return 0
        if why != said: print('gate: waiting for', why, flush=True); said = why
        if time.time() - t0 > a.max: print('gate: still waiting after', int(a.max), 's'); return 1
        time.sleep(10)


def shared_mark_start(name):
    try:
        os.makedirs(os.path.dirname(SHARED_STAMP), exist_ok=True)
        with open(SHARED_STAMP + '.tmp', 'w', encoding='ascii') as f: f.write(f'{time.time():.0f} sf3sync-jobq {name}\n')
        os.replace(SHARED_STAMP + '.tmp', SHARED_STAMP)
    except OSError:
        pass
BOOT_FRAMES = 3600


# ---------------------------------------------------------------- the file: lock, load, atomic save

_held = 0


def _pid_dead(pid):
    return not alive(pid)


class locked:
    """the queue file's lock (a directory: os.mkdir is atomic): every read-modify-write takes it (5 Nov 2026: jobs added
    while the runner was between its load and its save were lost). The owner's pid is written inside, so a lock left by a
    dead process (or an old runner's, empty and old) is broken instead of blocking everything."""
    def __enter__(self):
        global _held
        os.makedirs(Q, exist_ok=True)
        lk = QF + '.lock'
        for _ in range(900):
            try:
                os.mkdir(lk)
                try: open(os.path.join(lk, 'owner'), 'w').write(str(os.getpid()))
                except OSError: pass
                _held += 1
                return self
            except FileExistsError:
                self._break_if_stale(lk)
                time.sleep(0.1)
        raise SystemExit('the queue stays locked (remove Work/jobq/queue.json.lock if no runner or add is running)')

    @staticmethod
    def _break_if_stale(lk):
        try:
            age = time.time() - os.path.getmtime(lk)
            try: owner = int(open(os.path.join(lk, 'owner')).read().strip())
            except (OSError, ValueError): owner = None
            if (owner is not None and age > 5 and _pid_dead(owner)) or (owner is None and age > 120):
                # (30 Nov 2026) one breaker only: an atomic rename to a name of our own, then remove that (two processes
                # breaking the same stale lock at once removed the new owner's lock: the runner died on its release)
                gone = f'{lk}.stale.{os.getpid()}.{time.time_ns()}'
                os.rename(lk, gone)
                for f in os.listdir(gone):
                    try: os.remove(os.path.join(gone, f))
                    except OSError: pass
                os.rmdir(gone)
        except OSError:
            pass

    def __exit__(self, *exc):
        global _held
        _held -= 1
        lk = QF + '.lock'
        try:                                        # only our own owner file and lock (30 Nov 2026: a lock taken over meanwhile is
            if open(os.path.join(lk, 'owner')).read().strip() != str(os.getpid()): return    # someone else's now)
            os.remove(os.path.join(lk, 'owner'))
        except (OSError, ValueError):
            pass
        try: os.rmdir(lk)
        except OSError: pass


def load():
    """the queue; safe without the lock (the file is replaced atomically), but a change must go through edit()"""
    for k in range(20):
        try:
            jobs = json.load(open(QF, encoding='utf-8')) if os.path.exists(QF) else []
            for j in jobs:                  # (8 Dec 2026) a job written by hand without these fields stopped the runner
                if j.get('after') is None:  # (KeyError 'if_ok'): the defaults jobq.py add gives
                    j['after'] = []
                j.setdefault('if_ok', False)
            return jobs
        except (ValueError, PermissionError, FileNotFoundError):
            if k == 19: raise
            time.sleep(0.1)


def save(jobs):
    """atomic: a temp file of this process, then os.replace. Only under the lock (24 Nov 2026, O72: a writer's older copy
    replaced another's change; the old merge-on-save is gone because nothing writes unlocked now)"""
    if not _held: raise RuntimeError('jobq.save outside the lock: use jobq.edit()')
    os.makedirs(Q, exist_ok=True)
    tmp = f'{QF}.{os.getpid()}.tmp'
    with open(tmp, 'w', encoding='utf-8') as f:
        json.dump(jobs, f, indent=1); f.flush(); os.fsync(f.fileno())
    # a reader holding the file open (Windows): retry (12 Nov 2026: the runner died twice on it and left the lock). (8 Dec 2026:
    # the runner died again at 21:52 after 10 s of "Access is denied" on P: (the busy HDD), the queue stopped for 10 minutes: a
    # minute now)
    for k in range(600):
        try:
            os.replace(tmp, QF); return
        except PermissionError:
            if k == 599: raise
            time.sleep(0.1)


class edit:
    """with jobq.edit() as jobs: change the list in place; it is loaded under the lock and saved atomically on exit"""
    def __enter__(self):
        self.lk = locked(); self.lk.__enter__()
        try:
            self.jobs = load()
            self.before = json.dumps(self.jobs, sort_keys=True)
        except BaseException:
            self.lk.__exit__(); raise
        return self.jobs

    def __exit__(self, et, *rest):
        try:
            # (3 Dec 2026, the owner: the P: disk is audible) saved only when something changed: the runner's loop used to
            # rewrite the whole file, fsync'd, every 10 s
            if et is None and json.dumps(self.jobs, sort_keys=True) != self.before: save(self.jobs)
        finally:
            self.lk.__exit__()


# ---------------------------------------------------------------- processes (Windows)

class FILETIME(ctypes.Structure):
    _fields_ = [('lo', ctypes.c_uint32), ('hi', ctypes.c_uint32)]


class PROCESSENTRY32W(ctypes.Structure):
    _fields_ = [('dwSize', wintypes.DWORD), ('cntUsage', wintypes.DWORD), ('pid', wintypes.DWORD),
                ('heap', ctypes.c_size_t), ('module', wintypes.DWORD), ('threads', wintypes.DWORD),
                ('ppid', wintypes.DWORD), ('pri', ctypes.c_long), ('flags', wintypes.DWORD), ('exe', ctypes.c_wchar * 260)]


class IO_COUNTERS(ctypes.Structure):
    _fields_ = [(n, ctypes.c_uint64) for n in ('ro', 'wo', 'oo', 'rb', 'wb', 'ob')]


_k = ctypes.windll.kernel32
_k.OpenProcess.restype = wintypes.HANDLE
_k.OpenProcess.argtypes = [wintypes.DWORD, wintypes.BOOL, wintypes.DWORD]
_k.CloseHandle.argtypes = [wintypes.HANDLE]
_k.GetExitCodeProcess.argtypes = [wintypes.HANDLE, ctypes.POINTER(wintypes.DWORD)]
_k.GetProcessTimes.argtypes = [wintypes.HANDLE] + [ctypes.POINTER(FILETIME)] * 4
_k.GetProcessIoCounters.argtypes = [wintypes.HANDLE, ctypes.POINTER(IO_COUNTERS)]
_k.CreateToolhelp32Snapshot.restype = wintypes.HANDLE
_k.CreateToolhelp32Snapshot.argtypes = [wintypes.DWORD, wintypes.DWORD]
_k.Process32FirstW.argtypes = _k.Process32NextW.argtypes = [wintypes.HANDLE, ctypes.POINTER(PROCESSENTRY32W)]


def cpu_times():
    i, k, u = FILETIME(), FILETIME(), FILETIME()
    _k.GetSystemTimes(ctypes.byref(i), ctypes.byref(k), ctypes.byref(u))
    v = lambda t: t.hi << 32 | t.lo
    return v(i), v(k) + v(u)                       # idle, total (kernel includes idle)


def cpu_percent(interval=3.0):
    i0, t0 = cpu_times(); time.sleep(interval); i1, t1 = cpu_times()
    return 100.0 * (1 - (i1 - i0) / max(1, t1 - t0))


class MEMORYSTATUSEX(ctypes.Structure):
    _fields_ = [('dwLength', wintypes.DWORD), ('dwMemoryLoad', wintypes.DWORD), ('ullTotalPhys', ctypes.c_ulonglong),
                ('ullAvailPhys', ctypes.c_ulonglong), ('ullTotalPageFile', ctypes.c_ulonglong),
                ('ullAvailPageFile', ctypes.c_ulonglong), ('ullTotalVirtual', ctypes.c_ulonglong),
                ('ullAvailVirtual', ctypes.c_ulonglong), ('ullAvailExtendedVirtual', ctypes.c_ulonglong)]


def mem_free_gb():
    """(physical memory available, commit available) in GB, the whole machine's"""
    m = MEMORYSTATUSEX(); m.dwLength = ctypes.sizeof(MEMORYSTATUSEX)
    _k.GlobalMemoryStatusEx(ctypes.byref(m))
    return m.ullAvailPhys / 2**30, m.ullAvailPageFile / 2**30


def mem_of(j):
    """GB a job is expected to commit: --mem, else 1 GB + 0.4 GB a slot (a 9-slot image build about 4.6 GB; the
    29 Nov 2026 freeze saw one build's python at 3.5 GB)"""
    if j.get('mem') is not None: return max(JOB_MEM_MIN, float(j['mem']))
    if is_pc_peak(j) and not is_heavy(j): return max(JOB_MEM_MIN, PC_MEM)          # (5 Dec 2026) a pc_check job
    return max(JOB_MEM_MIN, 1.0 + 0.4 * j['slots'])


_disk = {'t': 0.0, 'v': None}
def disk_idle_min():
    """(the lowest % idle time of the physical disks over 2 seconds, its name): typeperf, measured at most every 20 s"""
    now = time.time()
    if _disk['v'] is not None and now - _disk['t'] < 20: return _disk['v']
    v = (100.0, '')
    try:
        r = subprocess.run(['typeperf', r'\PhysicalDisk(*)\% Idle Time', '-si', '1', '-sc', '2'], capture_output=True,
                           text=True, timeout=20)
        rows = [ln.strip().strip('"').split('","') for ln in r.stdout.splitlines() if ln.startswith('"')]
        head, vals = rows[0], rows[1:]
        for k in range(1, len(head)):
            if '_Total' in head[k]: continue
            xs = [float(x[k]) for x in vals if len(x) > k and x[k].strip()]
            if xs and sum(xs) / len(xs) < v[0]: v = (sum(xs) / len(xs), head[k].split('(')[-1].split(')')[0])
    except (OSError, subprocess.SubprocessError, ValueError, IndexError):
        pass
    _disk.update(t=now, v=v)
    return v


def alive(pid, ctime=None):
    """a process still running (and, when ctime is given, still the one that was started then: pids are reused)"""
    h = _k.OpenProcess(0x1000, False, pid)           # PROCESS_QUERY_LIMITED_INFORMATION
    if not h: return False
    try:
        code = wintypes.DWORD()
        _k.GetExitCodeProcess(h, ctypes.byref(code))
        if code.value != 259: return False           # STILL_ACTIVE
        return ctime is None or proc_ctime(pid) in (None, ctime)
    finally:
        _k.CloseHandle(h)


def _times(h):
    c, e, k, u = FILETIME(), FILETIME(), FILETIME(), FILETIME()
    if not _k.GetProcessTimes(h, ctypes.byref(c), ctypes.byref(e), ctypes.byref(k), ctypes.byref(u)): return None
    v = lambda t: t.hi << 32 | t.lo
    return v(c), (v(k) + v(u)) / 1e7


def proc_ctime(pid):
    h = _k.OpenProcess(0x1000, False, pid)
    if not h: return None
    try:
        t = _times(h)
        return t[0] if t else None
    finally:
        _k.CloseHandle(h)


def tree(root):
    """pids of root and its descendants (parent pid chain; a child older than its parent is a reused pid)"""
    snap = _k.CreateToolhelp32Snapshot(2, 0)         # TH32CS_SNAPPROCESS
    kids = {}
    e = PROCESSENTRY32W(); e.dwSize = ctypes.sizeof(e)
    ok = _k.Process32FirstW(snap, ctypes.byref(e))
    while ok:
        kids.setdefault(e.ppid, []).append(e.pid)
        ok = _k.Process32NextW(snap, ctypes.byref(e))
    _k.CloseHandle(snap)
    out, todo = [], [root]
    while todo:
        p = todo.pop()
        if p in out: continue
        out.append(p)
        pc = proc_ctime(p)
        todo += [c for c in kids.get(p, []) if (proc_ctime(c) or 0) >= (pc or 0)]
    return out


def tree_usage(root):
    """(pids, cpu seconds, io bytes) of the tree: what a hung job stops using"""
    pids, cpu, io = [], 0.0, 0
    for p in tree(root):
        h = _k.OpenProcess(0x1000, False, p)
        if not h: continue
        try:
            t = _times(h)
            if not t: continue
            pids.append(p); cpu += t[1]
            c = IO_COUNTERS()
            if _k.GetProcessIoCounters(h, ctypes.byref(c)): io += c.rb + c.wb + c.ro + c.wo
        finally:
            _k.CloseHandle(h)
    return pids, cpu, io


def kill_tree(pid):
    subprocess.run(['taskkill', '/F', '/T', '/PID', str(pid)], capture_output=True)


def tree_report(root):
    """the tree's processes with their command lines, for the log of a job killed as hung (30 Nov 2026: two image builds
    stalled in build_modules.py --pack with no crash logged; this says which child was waiting next time)"""
    pids = tree(root)
    if not pids: return ''
    ps = ('Get-CimInstance Win32_Process | Where-Object { @(' + ','.join(map(str, pids)) + ') -contains $_.ProcessId } | '
          'ForEach-Object { "$($_.ProcessId) <- $($_.ParentProcessId) $($_.Name): $($_.CommandLine)" }')
    try:
        r = subprocess.run(['powershell', '-NoProfile', '-Command', ps], capture_output=True, text=True, timeout=60)
        return r.stdout
    except (OSError, subprocess.SubprocessError) as e:
        return f'(no process list: {e})\n'


# ---------------------------------------------------------------- tool copies

def git(root, *args):
    try:
        r = subprocess.run(['git', '-C', root] + list(args), capture_output=True, text=True, timeout=30)
        return r.stdout.strip() if r.returncode == 0 else ''
    except (OSError, subprocess.SubprocessError):
        return ''


def tool_stamp(root):
    """(commit of the tool copy, main's commit, commits main is ahead) of a folder: a git checkout or worktree, or a plain
    frozen copy with a .tool_commit file (its first line: the commit it was copied at)"""
    commit = git(root, 'rev-parse', '--short=8', 'HEAD')
    if not commit:
        try: commit = open(os.path.join(root, '.tool_commit')).read().split()[0][:8]
        except (OSError, IndexError): return '?', '?', None
        repo = ROOT
    else:
        repo = root
        if git(root, 'status', '--porcelain', '-uno'): commit += '+modified'
    main = git(repo, 'rev-parse', '--short=8', 'main')
    behind = git(repo, 'rev-list', '--count', commit.split('+')[0] + '..main') if main else ''
    return commit, main or '?', int(behind) if behind.isdigit() else None


# ---------------------------------------------------------------- add

def add(a, cmd):
    with edit() as jobs:
        _add(jobs, a, cmd)


def _entry(a, name, cmd, slots, after, if_ok, weight=None):
    j = dict(name=name, cmd=cmd, slots=slots, after=after, after_pid=[int(x) for x in (a.after_pid or '').split(',') if x],
             if_ok=if_ok, state='queued', added=time.strftime('%H:%M:%S'))
    w = weight if weight is not None else a.weight
    if w is not None: j['weight'] = w
    if getattr(a, 'mem', None) is not None: j['mem'] = a.mem
    if a.idle_timeout is not None: j['idle_timeout'] = a.idle_timeout
    if a.max_time is not None: j['max_time'] = a.max_time
    if a.tools:
        j['tools'] = os.path.abspath(a.tools)
        if not os.path.isdir(j['tools']):           # (9 Dec 2026) refused at add, not found by the runner
            sys.exit(f'--tools {a.tools}: no such folder ({j["tools"]}); in Bash quote Windows paths or use D:/... forms')
    if getattr(a, 'priority', 0): j['priority'] = a.priority
    if getattr(a, 'io', None): j['io'] = a.io
    return j


def _add(jobs, a, cmd):
    names = [a.name] + ([a.name + '.boot'] if a.boot_check else [])
    for n in names:
        if any(j['name'] == n and j['state'] in ('queued', 'running') for j in jobs):
            sys.exit(f'{n} is already queued or running')
    after = [x for x in (a.after or '').split(',') if x]
    if a.boot_check:
        # the short run on the same image first (3,600 frames of Beetle, about a minute): the long run waits for it (--if-ok)
        bc = [sys.executable, '-I', os.path.join('tools', 'builder', 'boot_check.py'), a.boot_check,
              '--frames', str(a.boot_frames)] + (a.boot_args or '').split()
        jobs.append(_entry(a, a.name + '.boot', bc, 1, after, a.if_ok, weight=1))
        jobs[-1].pop('idle_timeout', None); jobs[-1].pop('max_time', None)
        after, ok = [a.name + '.boot'], True
        print(f'queued {a.name}.boot (boot check of {os.path.basename(a.boot_check)}, {a.boot_frames} frames)')
    else:
        ok = a.if_ok
    jobs.append(_entry(a, a.name, cmd, a.slots, after, ok))
    print(f'queued {a.name} ({a.slots} slots)' + (f' after {",".join(after)}' if after else ''))


# ---------------------------------------------------------------- disk-heavy jobs

import re
HEAVY_CMD = re.compile(r'''fitcheck|build\.py['" ]+definitive|banks_build\.py['" ]+image|alltest_build\.py|fit\w*\.sh|run_build\.py''',
                       re.I)
HEAVY_NAME = re.compile(r'(?:^|[_-])(?:fit\w*|img\w*|aio\w*)$', re.I)       # (a wrapper script the command doesn't show: sync5_fit, rs_aio)


# (5 Dec 2026, PC Native) SF3PC's pc_check / m3 build peaks at about 3 GB of python (the switch rewrite's model of all
# ~740 files), and a fitcheck runs it as its pc_compile step: three at once left 7.4 GB available (memory pressure like the
# 3 Dec hang). So at most one of these runs at a time, and a pc_check job is counted at PC_MEM GB unless --mem says otherwise
PC_CMD = re.compile(r'pc_check\.py|m3[/\\]build\.py|fitcheck', re.I)
# (13 Dec 2026, review) the nightly's steps, queued as `nightly.py step ... NAME`: the command shows no build or fitcheck, so the step's
# name says it (image and all-in-one builds, the fitchecks and the PC compile: disk-heavy; the PC compile and the fitchecks: PC peaks)
NIGHTLY_HEAVY = re.compile(r'nightly\.py\s+step\b.*\s(?:img_\w+|all_build_\w+|fit_opt|branches|pc_compile)(?:\s|$)')
NIGHTLY_PC = re.compile(r'nightly\.py\s+step\b.*\s(?:fit_opt|branches|pc_compile|pc)(?:\s|$)')
PC_NAME = re.compile(r'(?:^|[_-])pc\d*$', re.I)                            # (a wrapper's pc step: sy34fix_pc, fpv2_pc2)
PC_MEM = 3.5


def is_pc_peak(j):
    """a job that runs SF3PC's pc_check build (alone or as a fitcheck's pc_compile): one at a time"""
    s = ' '.join(str(x) for x in j.get('cmd', []))
    return bool(PC_CMD.search(s) or NIGHTLY_PC.search(s) or PC_NAME.search(j.get('name', '')))


def is_heavy(j):
    """a disk-heavy job (image build, fitcheck): its --io, else by its command (and, for a wrapper script, its name)"""
    if j.get('io'): return j['io'] == 'heavy'
    s = ' '.join(str(x) for x in j.get('cmd', []))
    if re.search(r'''build\.py['" ]+(?:definitive\S*)[^|;&]*--check''', s): return False
    if HEAVY_CMD.search(s) or NIGHTLY_HEAVY.search(s): return True
    return bool(HEAVY_NAME.search(j.get('name', ''))) and any(x in s for x in ('.sh', 'bash', 'build.py', 'fit'))


# ---------------------------------------------------------------- run

def weight_of(j):
    """cores the job is expected to use: its --weight, else its slots (an image build's 7 slots = 6 workers + 1: 6)"""
    if j.get('weight') is not None: return float(j['weight'])
    return float(j['slots'] - 1 if j['slots'] >= 7 else j['slots'])


def last_log_line(name):
    try:
        for ln in reversed(open(os.path.join(Q, name + '.log'), encoding='utf-8', errors='replace').read().strip().splitlines()):
            if ln.strip() and not ln.startswith('# jobq'): return ln.strip()[:160]
    except OSError:
        pass
    return ''


def say(msg):
    print(f'{time.strftime("%H:%M:%S")} {msg}', flush=True)


EXEC = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'jobq_exec.py')   # every job runs through it (26 Nov)


def others_idle(locks):
    """(9 Dec 2026, the owner: "Borrow when idle") the Shining Wisdom / Holy Ark sessions run nothing: no emulator lock
    (emu.N: "pid label time") in their locks folder belongs to a live process. A missing folder counts as busy."""
    try:
        names = [n for n in os.listdir(locks) if n.startswith('emu.')]
    except OSError:
        return False
    for n in names:
        try:
            pid = int(open(os.path.join(locks, n), encoding='utf-8', errors='replace').read().split()[0])
        except (OSError, ValueError, IndexError):
            continue
        if alive(pid): return False
    return True


def read_rc(name):
    """the exit code jobq_exec.py left for a job, or None"""
    try:
        return int(open(os.path.join(Q, name + '.rc')).read().strip())
    except (OSError, ValueError):
        return None


STALL_EXIT = 75          # emu/libretro_host.py: the core froze inside retro_run (no frame for 300 s); the job is run once more


def finish(j, state, note, rc=None):
    if state == 'failed' and rc == STALL_EXIT and j.get('stall_retries', 0) < 1:
        # (30 Nov 2026) the emulator core freezes at times while the game reads the CD (no CPU, no I/O, the main thread in
        # retro_run): a rerun of the same job does not freeze there, so it goes back to the queue once; its log is kept
        j['stall_retries'] = j.get('stall_retries', 0) + 1
        j['state'] = 'queued'; j['note'] = f'the core froze (exit {STALL_EXIT}): queued again ({j["stall_retries"]} of 1)'
        for k in ('pid', 'pid_ctime', 'started', 'ended', 'rc', '_t0'): j.pop(k, None)
        say(f'{j["name"]}: {j["note"]}')
        return
    j['state'] = state; j['ended'] = time.strftime('%H:%M:%S'); j['note'] = note
    if rc is not None: j['rc'] = rc
    started = j.pop('_t0', None)
    if state == 'failed': say(f'{j["name"]} failed: {note}')


def _entry_of(jobs, byname, name, p):
    """the queue entry of a job this runner started; another writer may have removed it (25 Nov: fdp_s1_copies dropped while
    running crashed the runner with a KeyError), so put a stub back and keep watching the process"""
    j = byname.get(name)
    if j is None:
        j = dict(name=name, cmd=[], slots=0, after=[], after_pid=[], if_ok=False, state='running', pid=p.pid,
                 started=time.strftime('%H:%M:%S'), note='entry removed by another writer while running; re-added by the runner')
        jobs.append(j); byname[name] = j
        say(f'{name}: its queue entry was removed while running; re-added as a stub')
    return j


def run(a):
    procs, logs, watch = {}, {}, {}
    blocked, reserved_said = {}, set()             # name -> when it first didn't fit (the reservation below)
    cpu_blocked = {}                               # name -> when it first didn't fit the load target
    mem_said = set()                               # jobs already reported as waiting for memory
    last_start = 0.0                               # when this runner last started a job (START_GAP)
    env = dict(os.environ, TMP=TMPDIR, TEMP=TMPDIR)
    ncpu = os.cpu_count() or 1
    limits_seen = None
    eff_seen = None
    while True:
        # (3 Dec 2026, the owner: less load on the P: drive) Work/jobq/limits.json, if present, overrides --budget,
        # --io-max and --target while the runner runs: {"budget": 4, "io_max": 1, "target": 70}; no restart needed
        try:
            with open(os.path.join(Q, 'limits.json'), encoding='utf-8') as f:
                lim = json.load(f)
        except (OSError, ValueError):
            lim = None
        if lim != limits_seen:
            limits_seen = lim
            for k in ('budget', 'io_max', 'target'):
                if isinstance(lim, dict) and k in lim:
                    setattr(a, k, type(getattr(a, k))(lim[k]))
            say(f'limits: budget {a.budget}, io-max {a.io_max}, target {a.target:.0f}' + (' (limits.json)' if lim else ''))
        # (9 Dec 2026, the owner: "Borrow when idle") limits.json "borrow": N cores more while the Shining Wisdom / Holy Ark
        # sessions run nothing ("borrow_locks": their emulator locks folder); new starts drop back to the budget as soon as
        # one of their jobs holds a lock (running jobs finish)
        borrow = int(lim.get('borrow', 0)) if isinstance(lim, dict) else 0
        # (9 Dec 2026) budget 0 is a drain (jobq_restart.sh): no borrowing then, or the drain never ends
        eff = a.budget + (borrow if a.budget > 0 and borrow and others_idle(lim.get('borrow_locks', 'D:/ShiningWisdom/locks')) else 0)
        # (9 Dec 2026, the owner: "allow two heavy builds while borrowing", once Defender's memory is sorted) limits.json
        # "io_max_borrow": the disk-heavy jobs at a time while borrowing (never below io_max); "io_stagger_min": a heavy job
        # starts beside another only when every running heavy job started that many minutes ago (two builds never read the
        # original discs at once)
        io_eff = a.io_max
        if eff > a.budget and isinstance(lim, dict):
            io_eff = max(a.io_max, int(lim.get('io_max_borrow', a.io_max)))
        stagger = float(lim.get('io_stagger_min', 0)) * 60 if isinstance(lim, dict) else 0.0
        if (eff, io_eff) != eff_seen:
            say(f'budget now {eff}' + (f' (borrowing {eff - a.budget}: Shining Wisdom / Holy Ark idle)' if eff > a.budget else '')
                + (f', {io_eff} disk-heavy jobs at a time' if io_eff != a.io_max else ''))
            eff_seen = (eff, io_eff)
        cpu = cpu_percent()                            # measured outside the lock (3 s)
        with edit() as jobs:
            byname = {}
            for j in jobs: byname[j['name']] = j       # the latest of a name
            now = time.time()

            # 1. reap: the runner's own children, then every other 'running' job whose process is gone
            for name, p in list(procs.items()):
                rc = p.poll()
                if rc is None: continue
                j = _entry_of(jobs, byname, name, p)
                finish(j, 'done' if rc == 0 else 'failed', '' if rc == 0 else f'exit {rc}: ' + last_log_line(name), rc)
                if rc == 0: say(f'{name} done (0)')
                logs.pop(name).close(); watch.pop(name, None); del procs[name]
            for j in jobs:
                if j['state'] != 'running' or j['name'] in procs or byname.get(j['name']) is not j: continue
                if j.get('pid') and alive(j['pid'], j.get('pid_ctime')): continue     # adopted: watched by pid only
                rc = read_rc(j['name'])                     # left by jobq_exec.py when the command ended
                if rc is not None:
                    finish(j, 'done' if rc == 0 else 'failed', '' if rc == 0 else f'exit {rc}: ' + last_log_line(j['name']), rc)
                    say(f'{j["name"]} ended while adopted: exit {rc}')
                    continue
                finish(j, 'failed', 'process died (its runner stopped or the job was killed); exit status unknown')
                say(f'{j["name"]} reaped: its process {j.get("pid")} is gone')

            # 2. watchdog: a runner-started job whose tree is idle too long, or ran too long, is killed
            for name, p in list(procs.items()):
                j = _entry_of(jobs, byname, name, p)
                pids, cpu_s, io = tree_usage(p.pid)
                w = watch.setdefault(name, dict(t=now, cpu=cpu_s, io=io, pids=set(pids), idle=now, acc=0.0, t0=now))
                dt = max(0.001, now - w['t'])
                if cpu_s > w['cpu']: w['acc'] += cpu_s - w['cpu']
                progress = (set(pids) != w['pids'] or cpu_s < w['cpu'] or (cpu_s - w['cpu']) > 0.02 * dt or abs(io - w['io']) > 65536)
                w.update(t=now, cpu=cpu_s, io=io, pids=set(pids))
                if progress: w['idle'] = now
                # (9 Dec 2026: this value changed every loop, so the 1.7 MB queue.json was rewritten and fsynced on P: every
                # ~13 s, the noise the owner heard at night; stored every 5 minutes now, a job's start and end save it anyway)
                if 'cores' not in j or now - w.get('cw', 0) >= 300:
                    j['cores'] = round(w['acc'] / max(1.0, now - w['t0']), 2); w['cw'] = now
                limit = j.get('idle_timeout'); limit = DEFAULT_IDLE if limit is None else limit
                why = None
                if limit and now - w['idle'] > limit * 60:
                    why = f'hung: no CPU or I/O in its process tree for {limit:g} min (--idle-timeout); killed'
                elif j.get('max_time') and now - w['t0'] > j['max_time'] * 60:
                    why = f'ran past --max-time {j["max_time"]:g} min; killed'
                if why:
                    if why.startswith('hung'):
                        logs[name].write(f'\n# jobq: the process tree before the kill:\n{tree_report(p.pid)}'.encode())
                    kill_tree(p.pid)
                    try: p.wait(timeout=20)
                    except subprocess.TimeoutExpired: pass
                    logs[name].write(f'\n# jobq {time.strftime("%H:%M:%S")}: {why}\n'.encode()); logs[name].flush()
                    # (30 Nov 2026) a hung job is queued once more like a core freeze (exit 75): branch worktrees keep
                    # older emu tools without the freeze exit, and the freezes so far did not repeat on a rerun
                    finish(j, 'failed', why, STALL_EXIT if why.startswith('hung') else -9)
                    logs.pop(name).close(); watch.pop(name, None); del procs[name]

            # 3. drop --if-ok jobs whose predecessor failed or was dropped (a chain drops all the way down), with the reason
            changed = True
            while changed:
                changed = False
                for j in jobs:
                    if j['state'] != 'queued' or not j['if_ok']: continue
                    bad = next((x for x in j['after'] if byname.get(x, {}).get('state') in ('failed', 'dropped')), None)
                    if bad:
                        b = byname[bad]
                        j['state'] = 'dropped'; j['ended'] = time.strftime('%H:%M:%S')
                        why = b.get('note', '')
                        j['note'] = (f'dropped: {bad} {b["state"]}' + (f' ({why})' if why else '')) if b['state'] == 'failed' else why
                        say(f'{j["name"]} {j["note"]}'); changed = True

            # 4. start what is ready and fits
            running = [j for j in jobs if j['state'] == 'running' and byname.get(j['name']) is j]
            queued = [j for j in jobs if j['state'] == 'queued']
            if not running and not queued:
                say('queue empty'); return
            used = sum(j['slots'] for j in running)
            ready = [j for j in queued
                     if all(byname.get(x, {}).get('state') in ('done', 'failed', 'dropped') or x not in byname for x in j['after'])
                     and not any(alive(pid) for pid in j.get('after_pid', []))]
            ready.sort(key=lambda j: -j.get('priority', 0))     # stable: the order queued within a priority
            reserve = reserve_frees = 0
            heavy_run = sum(1 for j in running if is_heavy(j))      # (the disk: --io-max of them at a time)
            pc_run = sum(1 for j in running if is_pc_peak(j))       # (5 Dec 2026: SF3PC's ~3 GB build, one at a time)
            pending_mem = 0.0                          # GB of the jobs started in this pass (not yet allocated)
            if now - last_start < START_GAP: ready = []             # one start per START_GAP
            for j in ready:
                # a job that doesn't fit the slots left lets a smaller one behind it start (9 Nov 2026: a 7-slot test
                # waiting for slots held back a 2-slot rebuild for half an hour); the load target still stops the queue.
                # But not for ever (26 Nov 2026: four 7-slot proofs waited 3.5 hours while small jobs kept refilling the
                # slots): once the first blocked job has waited RESERVE_AFTER, its slots are kept free for it, so the
                # jobs behind it start only in what's left beside it
                # (8 Dec 2026: a 4-slot fitcheck kept its 4 slots while it waited for the disk, i.e. for the running 4-slot
                # image build to end, so with 7 slots no 1-slot emulator test could start beside that build. A kept job
                # that also waits for the disk can only start once a running disk-heavy job ends and frees its slots:
                # jobs behind it may use those slots meanwhile (reserve_frees), never more than the budget)
                if used + j['slots'] > eff or used + j['slots'] + reserve - reserve_frees > eff:
                    if not reserve:
                        t = blocked.setdefault(j['name'], now)
                        if now - t >= RESERVE_AFTER:
                            reserve = j['slots']
                            if is_heavy(j) and heavy_run and heavy_run >= io_eff:
                                reserve_frees = min(r['slots'] for r in running if is_heavy(r))
                            if j['name'] not in reserved_said:
                                reserved_said.add(j['name']); say(f'{j["name"]} has waited {int((now - t) / 60)} min: its {j["slots"]} slots are kept for it')
                    continue
                blocked.pop(j['name'], None)
                # io_eff, not a.io_max: while borrowing, io_max_borrow heavy jobs may run at once (10 Dec review rev3T: the
                # start check used a.io_max, so the owner's "two heavy builds" while borrowing never happened). A night hold
                # must set BOTH io_max and io_max_borrow to 0 (io_eff is the larger of the two).
                if is_heavy(j) and heavy_run >= io_eff:        # a CPU-only job behind it may still start
                    continue
                if is_heavy(j) and heavy_run and stagger and                         any(now - r.get('started_ts', 0) < stagger for r in running if is_heavy(r)):
                    continue                                   # another heavy job is still in its first minutes
                if is_pc_peak(j) and pc_run >= 1:              # another job's pc_check build is running
                    continue
                # the load target: the job's own expected share (its weight in cores of this machine's), not a share
                # derived from the running slots (24 Nov 2026, O71: three 1-core emulators at 57% made a 6-core build
                # look like 7 x 19%)
                est = 100.0 * weight_of(j) / ncpu
                if running and cpu + est > a.target:
                    # (26 Nov 2026: a 7-slot build over the load target stopped every 1-3 slot job behind it, 8 of 18 slots
                    # used for an hour) smaller jobs behind it may start; once it has waited RESERVE_AFTER for the load,
                    # nothing else starts until it fits (the queue's own jobs end, so it does: no CPU share is kept)
                    t = cpu_blocked.setdefault(j['name'], now)
                    if now - t >= RESERVE_AFTER:
                        if j['name'] not in reserved_said:
                            reserved_said.add(j['name']); say(f'{j["name"]} has waited {int((now - t) / 60)} min for the load target: nothing else starts until it fits')
                        break
                    continue
                cpu_blocked.pop(j['name'], None)
                # the memory floor (29 Nov 2026: the PC froze and rebooted after Windows' low virtual memory warnings,
                # a game, the browser and the queue's builds together): a job starts only if the machine's available
                # physical memory and commit, less what this pass has already started, stay above --min-free-gb after it
                phys, commit_free = mem_free_gb()
                need = mem_of(j)
                cfloor = max(a.min_free_gb, COMMIT_FLOOR)
                if phys - pending_mem - need < PHYS_FLOOR or commit_free - pending_mem - need < cfloor:
                    if j['name'] not in mem_said:
                        mem_said.add(j['name'])
                        say(f'{j["name"]} waits for memory: {phys:.1f} GB physical and {commit_free:.1f} GB commit free, '
                            f'it needs about {need:.1f} GB; {PHYS_FLOOR:g} GB physical and {cfloor:g} GB commit stay free')
                    continue
                # (10 Dec 2026, PC Native: D: fell to 13.6 GB with two heavy jobs running; the floor was checked only at the
                # start, and each image build grows by 1-3 GB after it) limits.json "disk_free_min_gb" (live; default
                # DISK_FREE_MIN_GB) + "disk_per_heavy_gb" for every heavy job already running, so the second start leaves
                # room for the first one's growth
                dmin = float(lim.get('disk_free_min_gb', DISK_FREE_MIN_GB)) if isinstance(lim, dict) else DISK_FREE_MIN_GB
                dmin += (float(lim.get('disk_per_heavy_gb', 0)) if isinstance(lim, dict) else 0.0) * heavy_run
                if is_heavy(j) and disk_free_gb() < dmin:
                    if j['name'] not in mem_said:
                        mem_said.add(j['name'])
                        say(f'{j["name"]} waits for disk space: {disk_free_gb():.1f} GB free (needs {dmin:g} GB)')
                    continue
                if is_heavy(j) and now - shared_last_start() < START_GAP:
                    continue                                   # another session's heavy start just now
                if is_heavy(j):
                    idle, dname = disk_idle_min()
                    if idle < DISK_IDLE_MIN:
                        if j['name'] not in mem_said:
                            mem_said.add(j['name'])
                            say(f'{j["name"]} waits for the disks: {dname} only {idle:.0f} % idle (needs {DISK_IDLE_MIN:g} %)')
                        continue
                mem_said.discard(j['name']); pending_mem += need
                # (no CPU share is kept for the waiting job: load from outside the queue would then stop every job for
                # good, as on 26 Nov with 64 % of other processes' CPU; only its slots are kept)
                root = j.get('tools') or ROOT
                commit, main, behind = tool_stamp(root)
                lpath = os.path.join(Q, j['name'] + '.log')
                if j.get('stall_retries') and os.path.exists(lpath):          # the frozen run's log stays beside the new one
                    try: os.replace(lpath, os.path.join(Q, f'{j["name"]}.stall{j["stall_retries"]}.log'))
                    except OSError: pass
                lf = open(lpath, 'wb')
                lf.write((f'# jobq {time.strftime("%H:%M:%S")}: tools {root} at {commit} (main {main}'
                          + (f', main is {behind} commits ahead' if behind else '') + ')\n').encode()); lf.flush()
                rcf = os.path.join(Q, j['name'] + '.rc')
                # a job from a worktree or frozen copy (--tools) gets SF3_WORK: the tools' REPO/../../Work is Work/tmp/Work
                # there (films2's fitcheck died on a missing X033.BIN, 26 Nov 2026)
                jenv = env if os.path.normcase(os.path.abspath(root)) == os.path.normcase(ROOT) or env.get('SF3_WORK') \
                    else dict(env, SF3_WORK=WORK)
                # and SF3_DISC: emu/paths.py looks for the S3 disc at REPO/.. (Work/tmp/<x> there); it can't learn better
                # itself, being one of the port and data tools the cache stamps hash (b2026a26 tried, reverted)
                if jenv is not env and not env.get('SF3_DISC'):
                    jenv['SF3_DISC'] = os.path.join(os.path.dirname(os.path.normpath(WORK)), 'SF3Sync', 'GS-9203_V1.001.bin')
                # (10 Dec 2026: C: filled to 0 MB; build.py's space check read C:'s free space and openpyxl saves truncated)
                # every job's TEMP/TMP is a folder of its own beside the queue's temp folder (D: here), never C:'s %TEMP%
                if os.environ.get('SF3_JOBQ_TMP'):
                    jt = os.path.join(os.environ['SF3_JOBQ_TMP'], 'jobtmp', j['name'])
                    try:
                        os.makedirs(jt, exist_ok=True)
                        jenv = dict(jenv, TEMP=jt, TMP=jt)
                    except OSError:
                        pass
                try:
                    p = subprocess.Popen([sys.executable, '-I', EXEC, rcf, '--'] + j['cmd'], cwd=root, env=jenv, stdout=lf,
                                         stderr=subprocess.STDOUT, stdin=subprocess.DEVNULL)
                except OSError as e:
                    # (9 Dec 2026) a job that can't start fails alone: a --tools path mangled by a shell ('D:\SF3Sync\wt\x'
                    # in Bash -> 'SF3Syncwtx' under the current folder) stopped the whole runner with NotADirectoryError
                    lf.write(f'# jobq: could not start: {e}\n'.encode()); lf.close()
                    pending_mem -= need
                    finish(j, 'failed', f'could not start: {e}', -1)
                    break
                procs[j['name']] = p; logs[j['name']] = lf
                j['state'] = 'running'; j['started'] = time.strftime('%H:%M:%S'); j['started_ts'] = time.time(); j['pid'] = p.pid
                j['pid_ctime'] = proc_ctime(p.pid)
                j['tool_commit'], j['main_commit'], j['tool_behind'] = commit, main, behind
                j.pop('note', None); j.pop('ended', None); j.pop('rc', None)
                running.append(j); used += j['slots']; cpu += est
                if is_heavy(j): heavy_run += 1; shared_mark_start(j['name'])
                if is_pc_peak(j): pc_run += 1
                say(f'start {j["name"]} ({j["slots"]} slots, {used}/{eff} used, cpu ~{cpu:.0f}%, tools {commit}'
                    + (f', {behind} behind main' if behind else '') + ')')
                last_start = now
                break                                          # one start per pass (START_GAP)
        time.sleep(10)


def status():
    for j in load():
        print(f'{j["state"]:8s} {j["name"]:24s} {j["slots"]} slots  after {",".join(j["after"]) or "-":20s} '
              f'{j.get("started", "")} {j.get("ended", "")}' + (f'  [{j["note"]}]' if j.get('note') else '')
              + (f'  tools {j["tool_commit"]}' + (f' (-{j["tool_behind"]})' if j.get('tool_behind') else '') if j.get('tool_commit') else '')
              + (f'  prio {j["priority"]}' if j.get('priority') else '') + ('  io heavy' if is_heavy(j) else ''))


def prio(a):
    """set the priority of the named jobs that are still queued (the latest of each name)"""
    with edit() as jobs:
        byname = {}
        for j in jobs:   # (9 Dec 2026) the latest QUEUED job of a name wins over a later ended one of the same name
            if j['state'] == 'queued' or byname.get(j['name'], {}).get('state') != 'queued': byname[j['name']] = j
        for n in a.names:
            j = byname.get(n)
            if not j or j['state'] != 'queued':
                print(f'{n}: ' + ('unknown' if not j else j['state'] + ', not queued')); continue
            if a.n: j['priority'] = a.n
            else: j.pop('priority', None)
            print(f'{n}: priority {a.n}')


def drop(a):
    """(9 Dec 2026) mark the named jobs that are still queued as dropped, with a reason (a job a newer one supersedes); the
    runner never starts a dropped job, and jobs chained to it with --if-ok are dropped by the runner in turn"""
    with edit() as jobs:
        byname = {}
        for j in jobs:   # (9 Dec 2026) the latest QUEUED job of a name wins over a later ended one of the same name
            if j['state'] == 'queued' or byname.get(j['name'], {}).get('state') != 'queued': byname[j['name']] = j
        for n in a.names:
            j = byname.get(n)
            if not j or j['state'] != 'queued':
                print(f'{n}: ' + ('unknown' if not j else j['state'] + ', not queued')); continue
            j['state'] = 'dropped'; j['ended'] = time.strftime('%H:%M:%S'); j['note'] = 'dropped: ' + (a.why or 'by hand')
            print(f'{n}: dropped')


def wait(a):
    """0 when every named job ended done, 1 when one failed or was dropped, 2 when --max ran out (still waiting), 3 unknown name"""
    t0 = time.time()
    while True:
        jobs = {}
        for j in load(): jobs[j['name']] = j                # the latest of a name
        missing = [n for n in a.names if n not in jobs]
        if missing:
            print('unknown job(s): ' + ', '.join(missing)); return 3
        open_ = [n for n in a.names if jobs[n]['state'] in ('queued', 'running')]
        if not open_:
            for n in a.names:
                j = jobs[n]
                print(f'{n}: {j["state"]}' + (f' ({j["note"]})' if j.get('note') else ''))
            return 0 if all(jobs[n]['state'] == 'done' for n in a.names) else 1
        if time.time() - t0 >= a.max:
            print('still waiting: ' + ', '.join(f'{n} {jobs[n]["state"]}' for n in open_)); return 2
        time.sleep(a.every)


def main():
    argv = sys.argv[1:]
    cmd = argv[argv.index('--') + 1:] if '--' in argv else []
    argv = argv[:argv.index('--')] if '--' in argv else argv
    ap = argparse.ArgumentParser()
    sub = ap.add_subparsers(dest='op', required=True)
    p = sub.add_parser('add'); p.add_argument('name'); p.add_argument('--slots', type=int, default=1)
    p.add_argument('--after'); p.add_argument('--if-ok', action='store_true')
    p.add_argument('--after-pid', help='PID[,PID]: processes started outside the queue to wait for')
    p.add_argument('--weight', type=float, help='cores the job uses (default: its slots; slots - 1 from 7)')
    p.add_argument('--mem', type=float, help='GB the job is expected to commit (default: 1 + 0.4 a slot)')
    p.add_argument('--idle-timeout', type=float, help='minutes without CPU or I/O in the process tree before the job is killed as hung (default 20, 0 = off)')
    p.add_argument('--max-time', type=float, help='minutes of run time after which the job is killed')
    p.add_argument('--tools', help='run from this copy of the repository (a frozen copy of the tools), not the runner\'s')
    p.add_argument('--boot-check', metavar='IMAGE.cue', help='queue a boot check of the image first; run only if it passes')
    p.add_argument('--boot-frames', type=int, default=BOOT_FRAMES)
    p.add_argument('--boot-args', help='more boot_check.py options, e.g. "--cart none --scene 2"')
    p.add_argument('--io', choices=('heavy', 'light'), help='disk use: heavy jobs run at most --io-max at a time (default: by the command: image builds, fitchecks)')
    p.add_argument('--priority', type=int, default=0, help='higher starts first among ready jobs (default 0; the nightly run -1)')
    p = sub.add_parser('prio'); p.add_argument('n', type=int); p.add_argument('names', nargs='+')
    p = sub.add_parser('drop'); p.add_argument('names', nargs='+'); p.add_argument('--why', default='')
    p = sub.add_parser('run'); p.add_argument('--budget', type=int, default=13); p.add_argument('--target', type=float, default=80)
    p.add_argument('--min-free-gb', type=float, default=4.0, help='commit kept free (GB; physical: PHYS_FLOOR)')
    p.add_argument('--io-max', type=int, default=2, help='most disk-heavy jobs (image builds, fitchecks) running at once; others are not held back')
    sub.add_parser('status')
    p = sub.add_parser('gate', help='block until a heavy start is allowed machine-wide (memory, disks, 60 s after any heavy '
                       'start), then record it; run it right before a heavy command outside the queue')
    p.add_argument('--jobs', type=int, default=1); p.add_argument('--label', default='agent'); p.add_argument('--max', type=float, default=3600)
    p = sub.add_parser('wait', help='block until the named jobs end (done/failed/dropped), at most --max seconds; for agents: '
                       'call it in the foreground (repeat while it says "still waiting") instead of ending the turn, so no '
                       'wake-ups are spent while builds run')
    p.add_argument('names', nargs='+'); p.add_argument('--max', type=float, default=570); p.add_argument('--every', type=float, default=20)
    a = ap.parse_args(argv)
    if a.op == 'wait':
        sys.exit(wait(a))
    if a.op == 'gate':
        sys.exit(gate(a))
    if MAIN_CHECKOUT and a.op in ('add', 'run') and not (a.op == 'add' and a.tools):
        # from a worktree the queue is the real one (above), but a job's command runs from the RUNNER's checkout unless --tools
        # names another: refuse the two silent mistakes (a runner of a branch's tools; a job that runs main's tools by accident)
        sys.exit(f'jobq: this repository ({ROOT}) is a git worktree, not the main checkout ({MAIN_CHECKOUT}). '
                 + ('A job runs from the checkout of the runner, so queue yours with --tools ' + ROOT + ' (its tools), or run '
                    'jobq.py add from the main checkout. ' if a.op == 'add' else
                    'Start the runner from the main checkout: python -I tools/jobq.py run. ')
                 + 'See docs/OPEN_ISSUES.md O79.')
    if a.op == 'add':
        if not cmd: sys.exit('add: the command after --')
        add(a, [sys.executable if cmd[0] == 'python' else cmd[0]] + cmd[1:])
    elif a.op == 'run': run(a)
    elif a.op == 'prio': prio(a)
    elif a.op == 'drop': drop(a)
    else: status()


if __name__ == '__main__':
    main()
