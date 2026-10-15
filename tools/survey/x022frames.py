"""X022 (script library, 0x06070000): for every call site in a function that can reach the unit
lookup / address-of exports, the distance from r15 at the call to the function's saved PR and the
function's frame size. The cartridge walks these frames back to the first caller outside X022."""
import re, sys
sys.path.insert(0, __import__('os').path.dirname(__import__('os').path.abspath(__file__)))
from x022graph import ins, at, funcs, calls, uses, B, end
NEED = {'lookup', 'addr_of'}
def reaches(f): return bool(uses(f) & NEED) or any(t in (0x0605450C, 0x0605453C) for t in calls.get(f, ()))
def frames():
    table, bad = {}, []
    for i, f in enumerate(funcs):
        if not reaches(f): continue
        stop = funcs[i + 1] if i + 1 < len(funcs) else end
        k = at[f]; depth = 0; pr_at = None; regs = {}
        while k < len(ins) and ins[k][0] < stop:
            a, op, r, l = ins[k]
            if op == 'mov.l' and r.endswith(',@-r15'): depth += 4
            elif op == 'sts.l' and r == 'pr,@-r15': depth += 4; pr_at = depth
            elif op == 'add' and r.endswith(',r15'):
                n = int(r[1:].split(',')[0]); depth -= n
            elif op == 'mov.w' and l is not None and re.match(r'0x[0-9a-f]+,(r\d+)$', r):
                regs[r.split(',')[1]] = l if l < 0x8000 else l - 0x10000
            elif op == 'add' and re.match(r'r\d+,r15$', r):
                n = regs.get(r.split(',')[0]); depth -= n if n is not None else 10**6
            elif op == 'mov.l' and l is not None and re.match(r'0x[0-9a-f]+,(r\d+)$', r): regs[r.split(',')[1]] = l
            elif op in ('lds.l',) and r == '@r15+,pr': pass
            elif r.endswith('@r15+,r8') or '@r15+' in r: pass   # epilogue pops (after the last call)
            elif 'r15' in r.split(',')[-1] and op not in ('mov.l', 'mov.w', 'mov.b', 'cmp/eq', 'tst'):
                bad.append((hex(a), op, r))
            if op in ('jsr', 'bsr'):
                if pr_at is None: bad.append((hex(a), 'call before sts.l pr'))
                else: table[a + 4] = (depth - pr_at, depth)
            k += 1
    return table, bad
if __name__ == '__main__':
    t, bad = frames()
    print(len(t), 'call sites;', len(bad), 'anomalies')
    for b in bad[:20]: print('  ', b)
    import collections
    print(collections.Counter(v for v in t.values()).most_common(8))
