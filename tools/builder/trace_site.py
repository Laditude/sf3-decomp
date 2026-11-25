import os, sys
_log = os.environ.get('SF3_TRACE')
if _log:
    _pid = os.getpid()
    _mode = os.environ.get('SF3_TRACE_MODE', 'log')        # 'log' or 'deny'
    _norm = lambda p: p.replace(chr(92), '/').lower()
    _deny = [_norm(p) for p in os.environ.get('SF3_TRACE_DENY', '').split('|') if p]
    _allow = [_norm(p) for p in os.environ.get('SF3_TRACE_ALLOW', '').split('|') if p]
    _seen = set()

    def _hook(ev, args):
        if ev != 'open': return
        p = args[0]
        if not isinstance(p, (str, bytes, os.PathLike)): return
        try: p = os.fsdecode(p)
        except Exception: return
        if not p: return
        q = _norm(os.path.abspath(p))
        for d in _deny:
            if q.startswith(d) and not any(q.startswith(a) for a in _allow):
                if q not in _seen:
                    _seen.add(q)
                    with open(_log, 'a') as f: f.write('%d\t%s\n' % (_pid, q))
                if _mode == 'deny': raise PermissionError('trace: denied ' + q)
                return
    sys.addaudithook(_hook)
