"""Which blocks of VDP1 VRAM, VDP2 VRAM and sound RAM (SCSP RAM) are never touched across many Beetle save states.

    python -I emu/vram_free_scan.py OUT.json STATE_OR_DIR [STATE_OR_DIR ...] [--every N] [--block 256]

Per memory and block it records, over all states: how many states held the block all-zero, and the set of distinct
content hashes. A block that is zero in every state is a candidate only: zero in a snapshot does not prove that the block is
never written (and cleared) or read. The report step (vram_free_report.py) adds the register check for reads. No disc data
is written: only counts and hashes.
"""
import hashlib, json, os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import beetle

MEMS = {'VDP1': ('VDP1', 'VRAM'), 'VDP2': ('VDP2', 'VRAM'), 'SCSP': ('SCSP', 'RAM')}


def states(paths, every):
    out = []
    for p in paths:
        if os.path.isdir(p):
            for r, _, fs in os.walk(p):
                out += [os.path.join(r, f) for f in sorted(fs) if f.endswith('.state') or '.state' in f and not f.endswith('.png')]
        else:
            out.append(p)
    return out[::every] if every > 1 else out


def main():
    a = sys.argv[1:]
    every, block = 1, 256
    if '--every' in a:
        i = a.index('--every'); every = int(a[i + 1]); del a[i:i + 2]
    if '--block' in a:
        i = a.index('--block'); block = int(a[i + 1]); del a[i:i + 2]
    out, paths = a[0], a[1:]
    lst = states(paths, every)
    res = {k: {'zero': [0] * (524288 // block), 'hashes': [set() for _ in range(524288 // block)]} for k in MEMS}
    regs = []
    tex_free = [0] * 0x70D
    tex_stats = []
    n = 0
    for f in lst:
        try:
            s = beetle.sections(f)
        except Exception as e:
            print('skip', f, e)
            continue
        n += 1
        for k, (sec, var) in MEMS.items():
            m = s[sec][var]
            if k == 'SCSP':
                m = beetle.be16_words(m)
            z = bytes(block)
            for i in range(524288 // block):
                b = m[i * block:(i + 1) * block]
                if b == z:
                    res[k]['zero'][i] += 1
                else:
                    res[k]['hashes'][i].add(hashlib.md5(b).hexdigest()[:8])
        wr = beetle.be16_words(s['MAIN']['WorkRAMH'])
        mp = [int.from_bytes(wr[0x28320 + 2 * i:0x28322 + 2 * i], 'big', signed=True) for i in range(0x70D)]
        for i, v in enumerate(mp):
            if v == -1:
                tex_free[i] += 1
        run = best = 0
        for v in mp:
            run = run + 1 if v == -1 else 0
            best = max(best, run)
        tex_stats.append({'state': f, 'free_blocks': sum(1 for v in mp if v == -1), 'longest_free_run': best,
                          'owners': len(set(mp) - {-1})})
        regs.append({'state': f, 'vdp2': {a: s['VDP2'][a].hex() for a in s['VDP2'] if len(s['VDP2'][a]) < 600}})
        if n % 20 == 0:
            print(n, len(lst), flush=True)
    json.dump({'block': block, 'states': n, 'mems': {k: {'zero': v['zero'], 'distinct': [len(h) for h in v['hashes']]}
                                                     for k, v in res.items()}, 'regs': regs, 'tex_free_in_states': tex_free, 'tex_stats': tex_stats}, open(out, 'w'))
    print('done', n)


main()
