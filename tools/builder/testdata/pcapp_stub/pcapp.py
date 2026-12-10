"""A STUB of SF3PC's pcapp (tools/installer/pcapp), a test fixture for tools/builder/test_pcapp_attach.py: it follows
pcapp/CONTRACT.md (version 1) with fixed answers, and records what the builder called in CALLS. Not the real thing."""
import os

CONTRACT_VERSION = 1
KNOWN_VERSIONS = (1,)
HERE = os.path.dirname(os.path.abspath(__file__))
CALLS = []                     # (hook name, arguments): read by the test
CTX = {}


class Refused(RuntimeError):
    pass


def attach(ctx):
    v = getattr(ctx, 'version', None)
    if v not in KNOWN_VERSIONS: raise Refused(f'this pcapp takes attach versions {KNOWN_VERSIONS}, not {v}')
    for k in ('catalog', 'get_catalog', 'make_plan', 'RUNNER', 'wording', 'renames', 'app_paths'):
        if not hasattr(ctx, k): raise Refused('ctx has no ' + k)
    CTX['ctx'] = ctx
    token = getattr(ctx, 'token', None)

    def ping(method, body, query, headers):
        CALLS.append(('ping', method, body, query))
        if method == 'POST' and token and headers.get('X-SF3-Token') != token: return 403, {'error': 'no token'}
        return 200, {'pong': True, 'method': method, 'query': query}

    def boom(method, body, query, headers):
        raise ValueError('stub boom')

    def plan(p, cat, selection):
        CALLS.append(('plan', p, selection))
        return {'can_build': False, 'pc_stub_plan': True, 'selection': selection, 'catalog_ok': cat is not None}

    def state(st):
        CALLS.append(('state',))
        return {'installed': False, 'install': None}

    def names(selection):
        CALLS.append(('names', selection))
        return {'ok': True, 'why': '', 'rows': [], 'scenarios': [], 'pc_stub_names': True}

    def save_selection(sel):
        CALLS.append(('save_selection', sel))
        return {'profile': 'stub', 'selection': sel}

    def pick(kind='folder', start='', title=''):
        CALLS.append(('pick', kind, start, title))
        if kind == 'refuse': raise RuntimeError('stub: no dialog either')
        return 'C:/stub/' + kind

    def words():
        return {'file': None, 'over': {'stub.over_key': 'PC text'}, 'own': {'launcher.stub': 'own text'}}

    return {'routes': {'/api/pc/ping': ping, '/api/pc/boom': boom}, 'plan': plan, 'state': state, 'wording': words, 'names': names,
            'save_selection': save_selection, 'pick': pick, 'static': os.path.join(HERE, 'static')}
