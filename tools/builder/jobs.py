"""One build at a time, with a log the page reads as it grows (GET /api/job?since=N).

A job runs a function in a thread; the function writes plain-English steps with job.say() and runs tools with
job.run(), whose output lines go to the log as they come. Cancel stops the running tool (its whole process tree).
"""
import os, sys, time, threading, subprocess, traceback
import wording


class Cancelled(Exception):
    pass


class Failed(Exception):
    """a build step failed; the message is for the player"""


def patch_env(base):
    """the translation's patch folder for the tools a job runs (9 Dec 2026): SF3_PATCH_FOLDER = the linked folder (the variable, else
    the settings', else the default one: app_paths.effective_patch_folder) and SF3_VIEW_DIR = where tools/disc/patch_view.py keeps
    the English files it makes of an original disc (tools/text/x5lib.py reads both). Not linked: the variable is removed, so no
    tool makes English of an original Japanese disc (the build stays Japanese)"""
    import app_paths, discs
    r = discs.patch_folder(app_paths.effective_patch_folder())
    if r['state'] != 'ok':
        return {'SF3_PATCH_FOLDER': ''}
    return {'SF3_PATCH_FOLDER': r['path'], 'SF3_VIEW_DIR': base.get('SF3_VIEW_DIR') or os.path.join(app_paths.DATA_DIR, 'from_disc', 'views')}


class Job:
    def __init__(self, title):
        self.id = int(time.time() * 1000)
        self.title = title
        self.lines = []                  # [time, kind, text]; kind: step, out, ok, bad
        self.status = 'running'          # running, done, failed, cancelled
        self.started, self.ended = time.time(), None
        self.result = {}
        self.proc = None
        self.cancel_req = False
        self.env = {}                    # added to the environment of every tool this job runs (the recipes' per-build settings)
        self.lock = threading.Lock()

    def _add(self, kind, text):
        with self.lock:
            self.lines.append([round(time.time() - self.started, 1), kind, text])

    def say(self, text, kind='step'):
        self._add(kind, text)

    def run(self, cmd, cwd=None, env=None, on_line=None):
        """runs CMD, its output into the log line by line (ON_LINE(line) sees each one too, to report progress in
        plain words); returns its exit code"""
        if self.cancel_req: raise Cancelled()
        e = dict(os.environ, PYTHONUNBUFFERED='1', PYTHONIOENCODING='utf-8')
        e.update(patch_env(e))
        e.update(self.env)
        if env: e.update(env)
        flags = subprocess.CREATE_NO_WINDOW if os.name == 'nt' else 0
        self.proc = subprocess.Popen(cmd, cwd=cwd, env=e, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                                     stdin=subprocess.DEVNULL, text=True, encoding='utf-8', errors='replace',
                                     bufsize=1, creationflags=flags)
        for ln in self.proc.stdout:
            ln = ln.rstrip('\r\n')
            self._add('out', ln)
            if on_line:
                try: on_line(ln)
                except Exception: pass
        rc = self.proc.wait()
        self.proc = None
        if self.cancel_req: raise Cancelled()
        return rc

    def cancel(self):
        self.cancel_req = True
        p = self.proc
        if p and p.poll() is None:
            if os.name == 'nt':
                subprocess.run(['taskkill', '/T', '/F', '/PID', str(p.pid)], capture_output=True,
                               creationflags=subprocess.CREATE_NO_WINDOW)
            else:
                p.terminate()

    def snapshot(self, since=0):
        with self.lock:
            return {'id': self.id, 'title': self.title, 'status': self.status, 'n': len(self.lines),
                    'lines': self.lines[since:], 'started': self.started, 'ended': self.ended,
                    'elapsed': round((self.ended or time.time()) - self.started), 'result': self.result}


class Runner:
    def __init__(self):
        self.job = None
        self.lock = threading.Lock()

    def busy(self):
        return self.job is not None and self.job.status == 'running'

    def start(self, title, fn):
        """runs fn(job) in a thread; None when a job is already running"""
        with self.lock:
            if self.busy(): return None
            job = self.job = Job(title)

        def go():
            try:
                fn(job)
                job.status = 'done'
            except Cancelled:
                job.say(wording.t('msg.job.stopped'), 'bad'); job.status = 'cancelled'
            except Failed as ex:
                job.say(str(ex), 'bad'); job.status = 'failed'
            except (Exception, SystemExit) as ex:          # (a tool that stops with SystemExit too: else the job would stay "running")
                job.say(wording.t('msg.job.something_went_wrong_in_the_builder', ex=ex), 'bad')
                for ln in traceback.format_exc().splitlines(): job._add('out', ln)
                job.status = 'failed'
            finally:
                job.ended = time.time()
        threading.Thread(target=go, daemon=True).start()
        return job

    def snapshot(self, since=0):
        return self.job.snapshot(since) if self.job else None
