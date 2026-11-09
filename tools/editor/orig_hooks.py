"""The header hooks of each S3 battle, described from the scene decomp, for the original-disc battle editor's new
battles (tools/editor/original.py): which of a base battle's hooks are its story (talk, scenes, flags) and which keep
it working. Writes tools/editor/orig_hooks_S3.json: {battle file: {slot: description}}.

    python -I tools/editor/orig_hooks.py

A hook's description is the comment above its function: the scene's own C (decomp/s3/scenes/x1<name>.c, ORIG) or the
library's (lib*.c, LIB: found through the copy's signature, tools/decomp/scenes.py). Run again after the scene decomp's
comments change; the editor reads the file as it is.
"""
import os, re, sys, json, struct
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
sys.path.insert(0, os.path.join(ROOT, 'tools', 'decomp')); sys.path.insert(0, HERE)
SC = os.path.join(ROOT, 'decomp', 's3', 'scenes')
OUT = os.path.join(HERE, 'orig_hooks_S3.json')
B = 0x0605E000
SLOTS = (4, 5, 6, 7, 8, 9, 10, 11, 17, 18, 19, 20, 26, 27, 31, 33, 34)
FUNC = re.compile(r'(/\*(?:[^*]|\*(?!/))*\*/)\s*\n(?:ORIG|LIB)\(\s*(?:(X1\w+)\s*,\s*)?(0x[0-9A-Fa-f]+)\s*\)')


def comments(path):
    """{(file or None, address): the comment above it} of one C file"""
    out = {}
    for m in FUNC.finditer(open(path, encoding='utf-8').read()):
        text = re.sub(r'\s*\n\s*\*\s?', ' ', m.group(1)[2:-2]).strip()
        out[(m.group(2) + '.BIN' if m.group(2) else None, int(m.group(3), 16))] = text
    return out


def main():
    import scenes, original
    sc = scenes.Scenes()
    lib = {}
    for fn in os.listdir(SC):
        if fn.startswith('lib') and fn.endswith('.c'): lib.update(comments(os.path.join(SC, fn)))
    lib_sig = {}
    for (f, a), text in lib.items():
        fn = sc.funcs.get(f, {}).get(a)
        if fn: lib_sig[fn['sig']] = text
    src = original.Source('S3')
    out = {}
    for b in src.battles():
        name, x1 = src.x1(b['row'])
        own_c = os.path.join(SC, name.lower().replace('.bin', '.c'))
        own = comments(own_c) if os.path.exists(own_c) else {}
        hooks = {}
        for s in SLOTS:
            a = struct.unpack_from('>I', x1, 12 * s + 8)[0]
            if not B <= a < B + len(x1): continue
            if x1[a - B:a - B + 4] == b'\x00\x0b\xe0\x00': continue          # rts / mov #0, r0: nothing
            text = own.get((None, a))
            if text is None:
                fn = sc.funcs.get(name, {}).get(a)
                text = lib_sig.get(fn['sig']) if fn else None
            text = re.sub(r'^(header )?(slots?|stub) \d+(?:(?:, | and )\d+)*\s*(\([^)]*\))?\s*[:,]?\s*', '', text or '').strip()
            hooks[str(s)] = re.sub(r'[;.]\s*(returns )?-?\d+( \([^)]*\))?\.?$', '', text).strip() or '(no description yet)'
        out[name] = hooks
    with open(OUT, 'w', encoding='utf-8', newline='\n') as f:
        json.dump(out, f, indent=1, ensure_ascii=False); f.write('\n')
    print(f'{OUT}: {len(out)} battles, {sum(len(h) for h in out.values())} hooks, '
          f'{sum(1 for h in out.values() for t in h.values() if t.startswith("(no"))} without a description')


if __name__ == '__main__':
    main()
