"""S3 scene functions that are one file's own C (an ORIG in decomp/s3/scenes/x1<name>.c) and have copies in the other
discs' scene files, made library blocks (decomp/s3/scenes/lib_xdisc.c), so that S1's, S2's and the PD's copies
link the same C (tools/decomp/scenes.py --disc S1/S2/PD).

    python -I tools/decomp/scene_promote.py list [--discs S1,S2,PD]
    python -I tools/decomp/scene_promote.py promote [--top N] [--only FILE:ADDR,...] [--discs S1,S2,PD] [--test] [--dry]
    python -I tools/decomp/scene_promote.py unown [--apply]

list: the candidates, S3 functions in C only as a scene's own ORIG (scenes.s3_own) whose signature the discs' files
have, most copies first (copies per disc, size, the S3 file and address, its C's first line).

promote: each candidate (--top N of them, or --only) made a LIB block from its ORIG's text, without an agent:
1. A group: the candidate and the file's own functions it calls by name, closed over (they become blocks too: GCC
   compiles a call to a function the file's C defines with that function's register use in mind, a call through a
   pointer otherwise). Groups that share a function are one.
2. The text: the x1 file's preprocessor lines before the function (its macros) applied by sh-elf's cpp (comments
   kept; scene.h's own macros stay, they aren't defined there), so the block needs nothing of the x1 file. Ghidra's
   types take lib_scnpipe.c's gh_ names where the file includes ghidra.h before the function. Its name:
   sc_<stem>_<ADDR> for Ghidra's f_ names, else its own name if no other source uses it.
3. Every address of the file the C reaches goes through a LIBSYM, as scenes.resolve() reads the function's literals:
   for each literal, the LIBSYM some lib file declares at it or below it that resolve() takes (a named one only up to
   0x10 below, a scs_ one up to 0x100, as scene_pipe.lib_section()), else a new LIBSYM scs_<stem>_<ADDR> at the
   literal, if it moves no literal of a block modelled in that file off the LIBSYM it has. A number of the scene
   area becomes that LIBSYM's address plus the offset (a field), typed as the number was; a LIBSYM variable the C
   names, the address its literal lines up with, cast to its type. The group's functions keep their block names; a
   library function called by name keeps its name through a LIBSYM naming it at the literal (as the lib files
   declare the scenes' calls of library functions written from other files), so resolve() checks that each file's
   copy calls the library's copy there. An address no literal reaches (a bsr, a field below its literal) fails.
4. Check, in Work/decomp_build/S3/scenes_promote: a copy of decomp/s3/scenes with the group's blocks in lib_xdisc.c
   and its functions taken out of the x1 copy (their old names #defined as the blocks') builds the S3 file; it must
   equal, byte for byte, the build of the unchanged copy: S3 stays as it was once the ORIGs are taken out (unown).
   With --test, a file whose bytes differ (GCC compiles a number, the own C's, and a symbol plus an offset, the
   block's, differently) passes when emu/scene_test.py (funcdiff in the file's end state, --quick) finds the group's
   functions the same as the original (logs in tests/). A group that would link into another S3 file where the
   function isn't C yet, doesn't compile, or fails the check is reported and left out; each group is tried alone,
   then the passed ones together.
4. Unless --dry: lib_xdisc.c written in decomp/s3/scenes (the passed blocks added after those there). Meanwhile the
   x1 files keep their ORIGs, and an own function takes the place of a library copy at its address
   (scenes.resolve()), so S3's builds keep their own C; the library copies link into the other discs' files and
   into S3 files with a copy not in C yet.

unown: the x1 files' ORIGs of the functions lib_xdisc.c holds taken out (each old name #defined as the block's after
the file's #include "scene.h"): what the check built. Prints the changes; --apply writes them (only when no
other session is appending to the x1 files: scene_pipe.py).

Everything goes to Work/decomp_build/S3/scenes_promote: src_snap/ (the snapshot read), src_before/ and src_after/
(the staging copies), before/ and after/ (their builds), tests/ (scene_test logs), promote.log.

4 Nov 2026, the first run: 94 candidates (250 copies on S1, S2 and the PD), 86 promoted with 2 functions they call by
name (88 blocks from 30 S3 files: 44 byte-identical, 44 tested); S1 4,745 -> 4,813 functions in C, S2 8,706 -> 8,808,
PD 1,412 -> 1,473.
"""
import os, re, io, sys, json, shutil, tempfile, argparse, subprocess, contextlib, collections, filecmp
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import scenes, hybrid

SRC = scenes.SRC
LIBFILE = 'lib_xdisc.c'
STAGE = os.path.join(scenes.WORK, 'decomp_build', 'S3', 'scenes_promote')
GH_TYPES = r'\b(undefined[1248]?|byte|word|dword|uint|ushort|ulonglong|longlong|bool|code)\b'
LIB_HEAD = '''/* lib_xdisc.c: S3 scene functions that the other discs' scene files share (S1's, S2's and the Premium Disc's ports,
 * tools/decomp/scenes.py --disc), moved here from one scene's own C by tools/decomp/scene_promote.py, which
 * appends them. Each block is written from that file's ORIG (its macros applied); every address of the file goes
 * through a LIBSYM (scs_<file>_<address>, or the one a lib file already gives the literal), the file's functions,
 * library functions and variables the C names through the literal they line up with, cast to their type. The
 * x1<name>.c ORIG stays until scene_promote.py unown takes it out (the file's own C takes the place of a library
 * copy). Ghidra's types carry lib_scnpipe.c's gh_ prefix (the same typedefs again below). */
#include "scene.h"

#pragma GCC diagnostic push
#pragma GCC diagnostic warning "-Wint-conversion"
#pragma GCC diagnostic warning "-Wincompatible-pointer-types"
typedef unsigned char gh_undefined, gh_undefined1, gh_byte;
typedef unsigned short gh_undefined2, gh_word, gh_ushort;
typedef unsigned int gh_undefined4, gh_dword, gh_uint;
typedef unsigned long long gh_undefined8, gh_ulonglong;
typedef long long gh_longlong;
typedef int gh_bool;
typedef s32 gh_code();
#ifndef GH_CONCAT44
#define GH_CONCAT44(hi, lo) (((unsigned long long)(u32)(hi) << 32) | (u32)(lo))
#endif
'''
POP = '#pragma GCC diagnostic pop'
LIB_TAIL = POP + '   /* scene_promote.py adds its blocks above this line */\n'


def read(p): return open(p, encoding='utf-8').read()
def write(p, t):
    os.makedirs(os.path.dirname(p), exist_ok=True)
    open(p, 'w', encoding='utf-8', newline='\n').write(t)
def stem(file): return file[2:-4].lower()
def x1name(file): return file[:-4].lower() + '.c'


# ---- C text -----------------------------------------------------------------------------------------------------
def code_spans(t):
    """[(start, end, is code)] of a C text: comments and string or character literals apart from the code"""
    out, i, s, n = [], 0, 0, len(t)
    while i < n:
        if t.startswith('/*', i): j = t.find('*/', i + 2); j = n if j < 0 else j + 2
        elif t.startswith('//', i): j = t.find('\n', i); j = n if j < 0 else j
        elif t[i] in '"\'':
            j = i + 1
            while j < n and t[j] != t[i] and t[j] != '\n': j += 2 if t[j] == '\\' else 1
            j += 1
        else:
            i += 1; continue
        if s < i: out.append((s, i, True))
        out.append((i, j, False)); i = s = j
    if s < n: out.append((s, n, True))
    return out


def blank(t):
    """the text with comments and literals made spaces (lengths and lines kept): for finding braces and markers"""
    return ''.join(t[a:b] if c else re.sub(r'[^\n]', ' ', t[a:b]) for a, b, c in code_spans(t))


def in_code(t, fn):
    """fn applied to the code parts of a text, comments and literals left as they are"""
    return ''.join(fn(t[a:b]) if c else t[a:b] for a, b, c in code_spans(t))


def close_brace(bl, k):
    """the index after the brace that closes the one at k (in a blanked text)"""
    depth = 0
    for j in range(k, len(bl)):
        depth += (bl[j] == '{') - (bl[j] == '}')
        if not depth: return j + 1
    return None


def fn_name(sig):
    m = re.search(r'(\w+)\s*\(', scenes.strip_attributes(sig))
    return m.group(1) if m else None


def own_functions(t):
    """{addr: dict(start, end, sig, name, body)} of an x1 file's ORIG() functions: from the marker to the brace that
    closes the body (one-line functions too); start at the comment block right above, if any (pre)"""
    bl, out = blank(t), {}
    for m in re.finditer(r'^[ \t]*ORIG\(\s*(0x[0-9A-Fa-f]+)\s*\)', bl, re.M):
        k, semi = bl.find('{', m.end()), bl.find(';', m.end())
        if k < 0 or 0 <= semi < k: continue
        e = close_brace(bl, k)
        if e is None: continue
        sig = ' '.join(t[m.end():k].split())
        pre, h = m.start(), t[:m.start()].rstrip('\n').rstrip(' \t')       # a comment ending on the line above
        if h.endswith('*/') and t[len(h):m.start()].count('\n') == 1:
            s0 = h.rfind('/*')
            if s0 >= 0 and (s0 == 0 or t[s0 - 1] == '\n'): pre = s0
        out[int(m.group(1), 16)] = dict(start=m.start(), pre=pre, end=e, sig=sig, name=fn_name(sig))
    return out


def directives(t, upto):
    """the preprocessor lines of t before offset upto (continuations joined), without #include and #pragma; and
    whether ghidra.h was included there"""
    bl, out, ghidra = blank(t[:upto]), [], False
    lines, raw = bl.split('\n'), t[:upto].split('\n')
    i = 0
    while i < len(lines):
        if lines[i].lstrip().startswith('#'):
            j = i
            while raw[j].rstrip().endswith('\\') and j + 1 < len(raw): j += 1
            d = '\n'.join(raw[i:j + 1])
            word = re.match(r'\s*#\s*(\w+)', d)
            if word and word.group(1) == 'include': ghidra |= 'ghidra.h' in d
            elif word and word.group(1) != 'pragma': out.append(d)
            i = j + 1
        else:
            i += 1
    return out, ghidra


def cpp(context, text):
    """text with the context's macros applied (sh-elf cpp: -P, comments kept, nothing predefined, no includes)"""
    fd, p = tempfile.mkstemp(suffix='.c')
    with os.fdopen(fd, 'w', encoding='utf-8', newline='\n') as f:
        f.write('\n'.join(context) + '\n/*@@START@@*/\n' + text + '\n')
    try:
        out = hybrid.run([hybrid.tool('gcc'), '-E', '-P', '-C', '-undef', '-nostdinc', '-x', 'c', p])
    finally:
        os.remove(p)
    return out.split('/*@@START@@*/', 1)[1].lstrip('\n')


def pointer_type(sig, name):
    """the function pointer type of a definition's signature: `u8 *f(int a)` -> `u8 *(*)(int a)`"""
    s = re.sub(r'\b(static|inline|extern)\b\s*', '', scenes.strip_attributes(sig)).strip()
    return re.sub(r'\b%s\s*\(' % re.escape(name), '(*)(', s, count=1)


# ---- candidates ---------------------------------------------------------------------------------------------------
_SC = {}
def analysis(disc):
    if disc not in _SC: _SC[disc] = scenes.Scenes(disc)
    return _SC[disc]


def candidates(discs, lib):
    """[dict(sig, file, addr, copies {disc: n}, total)] of S3's own-only functions with copies on the discs"""
    s3 = analysis('S3')
    own3 = scenes.s3_own(s3, lib)
    tot = collections.defaultdict(collections.Counter)
    for d in discs:
        for f, fs in analysis(d).funcs.items():
            for a, g in fs.items():
                if g['sig'] in own3: tot[g['sig']][d] += 1
    rows = [dict(sig=s, file=own3[s][0], addr=own3[s][1], copies=dict(c), total=sum(c.values())) for s, c in tot.items()]
    return sorted(rows, key=lambda r: (-r['total'], r['file'], r['addr']))


# ---- one block ----------------------------------------------------------------------------------------------------
class Promotion:
    """the LIB blocks of a set of candidates: groups (a candidate and the file's functions it calls by name, which
    become blocks too: GCC compiles a call of a function the file's C defines with its registers in mind, so a call
    through a pointer would make other code), each block's text and the LIBSYMs it declares"""

    def __init__(self, lib, cands):
        self.lib, self.s3 = lib, analysis('S3')
        self.cands = {(c['file'], c['addr']): c for c in cands}
        self.texts, self.expanded = {}, {}                    # file -> its x1 text; key -> (sig, body, ghidra)
        self.syms = [s for s in lib.syms]                     # the library's LIBSYMs, then the new ones in order
        self.lib_at = {(b['file'], b['addr']): b for b in lib.blocks}
        self.lib_name = {b['name']: b for b in lib.blocks}
        self.sym_name = {}
        for s in lib.syms: self.sym_name.setdefault(s['name'], s)
        everything = '\n'.join(read(os.path.join(SRC, f)) for f in os.listdir(SRC) if f.endswith(('.c', '.h'))
                               and f != LIBFILE)
        self.used = collections.Counter(re.findall(r'\b\w+\b', everything))
        self.names, self.lits = {}, {}                        # member -> block name; file -> {literal: member}

    def text(self, f):
        if f not in self.texts: self.texts[f] = read(os.path.join(SRC, x1name(f)))
        return self.texts[f]

    def own(self, f):
        if ('own', f) not in self.expanded: self.expanded[('own', f)] = own_functions(self.text(f))
        return self.expanded[('own', f)]

    def name(self, key):
        """a member's block name: its own, unless Ghidra's (f_<ADDR>: the same in many files) or used in any other
        source (a prototype, a macro, another file's function), then sc_<stem>_<ADDR>"""
        if key not in self.names:
            f, a = key
            n = self.own(f)[a]['name']
            uses = len(re.findall(r'\b%s\b' % re.escape(n), self.text(f)))
            keep = not re.match(r'(f|FUN)_[0-9A-Fa-f]{8}$', n) and self.used[n] == uses
            self.names[key] = n if keep else f'sc_{stem(f)}_{a:08X}'
        return self.names[key]

    def expand(self, key):
        """(signature, body, ghidra) of a member's ORIG with the x1 file's macros applied"""
        if key not in self.expanded:
            f, a = key
            t, o = self.text(f), self.own(f)[a]
            ctx, ghidra = directives(t, o['start'])
            try:
                x = cpp(ctx, t[o['start']:o['end']])
            except SystemExit as e:
                raise ValueError(f'cpp: {str(e.code).strip().splitlines()[-1]}')
            bl = blank(x)
            m = re.match(r'\s*ORIG\(\s*0x[0-9A-Fa-f]+\s*\)\s*', bl)
            k = bl.find('{', m.end())
            self.expanded[key] = (' '.join(x[m.end():k].split()), x[k:close_brace(bl, k)], ghidra)
        return self.expanded[key]

    def group(self, key):
        """the members a candidate needs: itself and, closed over, the file's own functions it calls by name"""
        f = key[0]
        names = {o['name']: x for x, o in self.own(f).items() if o['name']}
        out, todo = set(), [key]
        while todo:
            k = todo.pop()
            if k in out: continue
            out.add(k)
            sig, body, _ = self.expand(k)
            used = set(re.findall(r'\b[A-Za-z_]\w*\b', ''.join(s for a_, b_, c in code_spans(body) if c
                                                                  for s in [body[a_:b_]])))
            todo += [(f, names[n]) for n in used if n in names and (f, names[n]) != k]
            # another candidate its literals name: in one group, so that the literal is that block's name (a LIBSYM
            # at a block's address would be read as the block, and the LIBSYM's name left undefined)
            todo += [(f, v) for _, v in self.s3.funcs[f][k[1]]['selfs'] if (f, v) in self.cands and (f, v) != k]
        return out

    def resolve_pick(self, f, v, syms):
        """scenes.resolve()'s LIBSYM for a literal v of a block modelled in f: the highest at or up to 0x100 below"""
        best = None
        for s in syms:
            if s['file'] == f and 0 <= v - s['addr'] < 0x100 and (best is None or s['addr'] > best['addr']): best = s
        return best

    def add_sym(self, f, addr, name, line):
        """a new LIBSYM, if it changes how resolve() lines up no literal of a block modelled in f (the library's and
        those made here) above it; else ValueError"""
        new = dict(file=f, addr=addr, name=name, path=LIBFILE, line=0, text=line)
        lits = {v for b in self.lib.blocks if b['file'] == f and b['addr'] in self.s3.funcs[f]
                for _, v in self.s3.funcs[f][b['addr']]['selfs']} | set(self.lits.get(f, ()))
        for v in lits:
            if addr <= v < addr + 0x100 and (f, v) not in self.lib_at and v != addr:
                if self.resolve_pick(f, v, self.syms) is not self.resolve_pick(f, v, self.syms + [new]):
                    raise ValueError(f'a LIBSYM at {addr:08X} would move {v:08X} off its LIBSYM')
        self.syms.append(new)
        return line

    def block(self, key, members):
        """(lines, [LIBSYM lines], signature) of one member's block (members: its group's, named by block), or raises
        ValueError(why)"""
        f, a = key
        t, ofs = self.text(f), self.own(f)
        o = ofs[a]
        name = self.name(key)
        st = stem(f)
        if any(s['file'] == f and s['addr'] == a for s in self.lib.syms):
            raise ValueError('a lib file declares a LIBSYM at its address (rename that first)')
        sig, body, ghidra = self.expand(key)
        # the function's literals in the scene area, each with the LIBSYM (or block) it reaches the file through
        lits = sorted({v for _, v in self.s3.funcs[f][a]['selfs']})
        at, decl = {}, []
        # a library function the C calls by name keeps its name: in each file the copy its literal there holds,
        # through a LIBSYM naming it at the literal (resolve() then checks that copy is the library's)
        used = set(re.findall(r'\b[A-Za-z_]\w*\b', ''.join(sig[x:y] for x, y, c in code_spans(sig) if c)
                              + ''.join(body[x:y] for x, y, c in code_spans(body) if c)))
        called = {}
        for n in sorted(used & set(self.lib_name)):
            b = self.lib_name[n]
            if b['file'] == f and b['addr'] in lits: continue      # its model: lib_at below
            hit = [lv for lv in lits if self.s3.funcs[f].get(lv, {}).get('sig') ==
                   self.s3.funcs[b['file']][b['addr']]['sig']]
            if len(hit) != 1: raise ValueError(f'calls {n}, which no single literal is a copy of')
            called[hit[0]] = n
        for lv in lits:
            if (f, lv) in members: at[lv] = ('&' + self.name((f, lv)), lv); continue
            if (f, lv) in self.lib_at: at[lv] = ('&' + self.lib_at[(f, lv)]['name'], lv); continue
            if lv in called:
                n = called[lv]
                p = self.resolve_pick(f, lv, self.syms)
                if p and p['addr'] == lv and p['name'] != n:
                    raise ValueError(f'{n}\'s copy at {lv:08X} has another LIBSYM, {p["name"]}')
                if not (p and p['addr'] == lv):
                    proto = ' '.join(self.lib_name[n]['body']).split('{')[0].strip()
                    decl.append(self.add_sym(f, lv, n, f'LIBSYM({f[:-4]}, 0x{lv:08X}) extern {proto};'))
                at[lv] = ('&' + n, lv); continue
            p = self.resolve_pick(f, lv, self.syms)
            # another lib file's named LIBSYM only for its own bytes (16 at most), as scene_pipe.lib_section()
            if p and (p['name'].startswith('scs_') or lv - p['addr'] < 0x10):
                at[lv] = ('(u32)&' + p['name'], p['addr']); continue
            n = f'scs_{st}_{lv:08X}'
            decl.append(self.add_sym(f, lv, n, f'LIBSYM({f[:-4]}, 0x{lv:08X}) extern u8 {n}[];'))
            at[lv] = ('(u32)&' + n, lv)
        self.lits.setdefault(f, set()).update(lits)

        def addr(v, what):
            near = [lv for lv in at if lv <= v < lv + 0x100]
            if not near: raise ValueError(f'{what} 0x{v:08X} lines up with none of its literals')
            lv = max(near); e_, base = at[lv]
            if e_.startswith('&'): e_ = f'(u32){e_}'
            return e_ + (f' + 0x{v - base:X}' if v != base else '')

        # names of the file's functions, library functions and LIBSYM variables, and where each is in this file
        others = {ofs[x]['name']: x for x in ofs if x != a and ofs[x]['name']}
        s3syms = scenes.resolve(self.s3, self.lib, f)[1]

        def ident(mo):
            n = mo.group(0)
            if n == o['name']: return name
            if n in others:                                   # one of the group (group() put it there)
                if (f, others[n]) in members: return self.name((f, others[n]))
                raise ValueError(f'calls {n}, not in its group')
            if n in self.lib_name: return n                   # (its literal reserved above)
            if n in self.sym_name and not n.startswith(('gh_',)):
                v = s3syms.get(n)
                if v is None: raise ValueError(f'uses {n}, which resolve() gives no address in {f}')
                e_ = addr(v, n)
                if e_ == f'(u32)&{n}': return n
                return f'(*(__typeof__({n}) *)({e_}))'
            return n

        def number(mo):
            v = int(mo.group(1), 16)
            if not scenes.BASE <= v < scenes.AREA_END: return mo.group(0)
            ty = 'unsigned' if 'u' in mo.group(2).lower() else 'int'
            return f'(({ty})({addr(v, "address")}))'

        def code(s):
            if ghidra:
                s = re.sub(GH_TYPES, r'gh_\1', s)
                s = re.sub(r'\btrue\b', '1', s); s = re.sub(r'\bfalse\b', '0', s)
                s = re.sub(r'\bCONCAT44\b', 'GH_CONCAT44', s)
            if any(scenes.BASE <= int(d) < scenes.AREA_END for d in re.findall(r'\b1[0-9]{8}\b', s)):
                raise ValueError('a decimal number in the scene area')
            s = re.sub(r'\b[A-Za-z_]\w*\b', ident, s)                 # names first: the numbers then add none
            return re.sub(r'\b0[xX]([0-9a-fA-F]{1,8})([uUlL]*)\b', number, s)

        sig2, body2 = in_code(sig, code), in_code(body, code)
        # LIB(...) <signature>, the body from "{", its last line "}" (the block runs to the next line that is "}":
        # inner ones indented)
        inner = body2[1:-1].rstrip()
        bl_ = [ln if ln.rstrip() != '}' else '  ' + ln for ln in ('{' + inner).split('\n')] + ['}']
        pre = t[o['pre']:o['start']].strip()
        c = self.cands.get(key)
        copies_txt = (', '.join(f'{d} {n}' for d, n in sorted(c['copies'].items())) + ' copies' if c else
                      'called by name by one that has copies')
        lines = [f'/* {f[:-4]} 0x{a:08X} ({copies_txt}; {x1name(f)} {o["name"]})' +
                 (': ' + re.sub(r'^/\*\s*|\s*\*/$', '', pre, flags=re.S).replace('*/', '') if pre else '') + ' */']
        # the new LIBSYMs it names (its own and those an earlier block declared), each written once before its first use
        used = {(e_.split('&')[1], base) for e_, base in at.values()}
        needs = [s['text'] for s in self.syms if 'text' in s and s['file'] == f and (s['name'], s['addr']) in used]
        return dict(head=lines, needs=needs, body=[f'LIB({f[:-4]}, 0x{a:08X}) {sig2}'] + bl_, sig=sig2)


# ---- builds -------------------------------------------------------------------------------------------------------
@contextlib.contextmanager
def scene_env(src, out):
    saved = scenes.SRC, scenes.OUT, os.environ.get('SCENES_LIBS'), os.environ.get('SCENES_OWN')
    scenes.SRC, scenes.OUT = src, out
    os.environ.pop('SCENES_LIBS', None); os.environ.pop('SCENES_OWN', None)
    try:
        yield
    finally:
        scenes.SRC, scenes.OUT = saved[0], saved[1]
        for k, v in (('SCENES_LIBS', saved[2]), ('SCENES_OWN', saved[3])):
            if v is None: os.environ.pop(k, None)
            else: os.environ[k] = v


def build(src, out, files):
    """scenes.build of files from src into out: (error or None, output)"""
    buf = io.StringIO()
    with scene_env(src, out), contextlib.redirect_stdout(buf):
        try:
            scenes.build(files); err = None
        except SystemExit as e:
            err = str(e.code)
    return err, buf.getvalue()


def same(out1, out2, file):
    """the two builds of a file equal (the hybrid, its overflow code)"""
    for x in (file, file + '.ovl'):
        p, q = os.path.join(out1, x), os.path.join(out2, x)
        if os.path.exists(p) != os.path.exists(q): return False
        if os.path.exists(p) and not filecmp.cmp(p, q, shallow=False): return False
    return True


def unowned(text, blocks):
    """an x1 file's text with these functions' ORIGs taken out ({addr: (old name, block name)}): each old name
    #defined as the block's after the file's #include "scene.h" (its prototypes and calls then name the block)"""
    ofs = own_functions(text)
    for a in sorted(blocks, key=lambda a: -ofs[a]['start']):
        o = ofs[a]
        e = o['end'] + (1 if text[o['end']:o['end'] + 1] == '\n' else 0)
        found = scenes.hand_blocks(text[o['pre']:e])      # (13 Nov 2026) a function carrying a fix isn't taken out
        if found: sys.exit(f'{o["name"]} (0x{a:08X}) holds hand-written blocks ({", ".join(found)}): not taken out of its x1 file; promote it by hand')
        text = text[:o['pre']] + text[e:]
    defs = [f'#define {old} {new}   /* lib_xdisc.c (tools/decomp/scene_promote.py) */'
            for a, (old, new) in sorted(blocks.items()) if old != new]
    if defs:
        m = re.search(r'^#include "scene.h"[^\n]*\n', text, re.M)
        k = m.end() if m else 0
        text = text[:k] + '\n'.join(defs) + '\n' + text[k:]
    return text


def lib_text(base, sections):
    lines = (base if base is not None else LIB_HEAD + '\n' + LIB_TAIL).rstrip('\n').split('\n')
    k = max(i for i, ln in enumerate(lines) if ln.startswith(POP))
    add = []
    for s in sections: add += s + ['']
    return '\n'.join(lines[:k] + add + lines[k:]) + '\n'


def stage_src(blocks_text, unown):
    """STAGE/src_before or src_after: the snapshot of decomp/s3/scenes (SRC while promote runs), lib_xdisc.c =
    blocks_text (None: as it is), the x1 files with unown's functions taken out ({file: {addr: (old, new)}})"""
    d = os.path.join(STAGE, 'src_after' if blocks_text is not None else 'src_before')
    shutil.rmtree(d, ignore_errors=True)
    shutil.copytree(SRC, d)
    if blocks_text is not None: write(os.path.join(d, LIBFILE), blocks_text)
    for f, bs in (unown or {}).items():
        p = os.path.join(d, x1name(f)); write(p, unowned(read(p), bs))
    return d


def promote(a):
    """the candidates made blocks, checked, and the passed ones added to lib_xdisc.c (module docstring). The sources
    are read from one snapshot of decomp/s3/scenes (other sessions append to its x1 files meanwhile)"""
    global SRC
    real = SRC
    snap = os.path.join(STAGE, 'src_snap')
    shutil.rmtree(snap, ignore_errors=True); shutil.copytree(real, snap)
    SRC = scenes.SRC = snap                                   # every read below (scenes.resolve's own C too)
    try:
        _promote(a, real)
    finally:
        SRC = scenes.SRC = real


def _promote(a, real):
    lib = scenes.Library()
    discs = [d.strip().upper() for d in a.discs.split(',')]
    cands = candidates(discs, lib)
    if a.only:
        want = {(x.split(':')[0] if x.split(':')[0].endswith('.BIN') else x.split(':')[0] + '.BIN', int(x.split(':')[1], 16))
                for x in a.only.split(',')}
        cands = [c for c in cands if (c['file'], c['addr']) in want]
    elif a.top: cands = cands[:a.top]
    os.makedirs(os.path.join(STAGE, 'tests'), exist_ok=True)
    log = open(os.path.join(STAGE, 'promote.log'), 'w', encoding='utf-8', newline='\n')
    def say(*x):
        s = ' '.join(str(y) for y in x); print(s); log.write(s + '\n'); log.flush()
    base_lib = read(os.path.join(SRC, LIBFILE)) if os.path.exists(os.path.join(SRC, LIBFILE)) else None
    done = {(b['file'], b['addr']) for b in lib.blocks if os.path.basename(b['path']) == LIBFILE}
    cands = [c for c in cands if (c['file'], c['addr']) not in done]
    say(f'{len(cands)} candidates ({", ".join(discs)})')
    pr = Promotion(lib, cands)
    # groups: a candidate with the file's functions it calls by name (closed over), merged where they share one
    groups, fails = [], {}
    for c in cands:
        key = (c['file'], c['addr'])
        try:
            g = pr.group(key)
        except ValueError as e:
            fails[key] = str(e); continue
        for h in [h for h in groups if h & g]: groups.remove(h); g |= h
        groups.append(g)
    blocks, made = {}, []
    for g in sorted(groups, key=min):
        try:
            got = {k: pr.block(k, g) for k in sorted(g)}
        except ValueError as e:
            for k in g:
                if k in pr.cands: fails[k] = str(e)
            continue
        blocks.update(got); made.append(g)
    for k, why in sorted(fails.items()): say(f'{k[0]}:{k[1]:08X}: not made: {why}')
    files = sorted({f for f, _ in blocks})
    src0 = stage_src(None, None)
    before, after = os.path.join(STAGE, 'before'), os.path.join(STAGE, 'after')
    shutil.rmtree(after, ignore_errors=True)
    err, out = build(src0, before, files)
    if err: say(f'the unchanged copy does not build: {err}\n{out[-2000:]}'); sys.exit(1)

    def text_of(keys):
        """the blocks' section: their prototypes, then each block with the new LIBSYMs it is the first to name"""
        sec, seen = ['/* ---- tools/decomp/scene_promote.py ---- */'] + [f'extern {blocks[k]["sig"]};' for k in sorted(keys)], set()
        out = [sec]
        for k in sorted(keys):
            b = blocks[k]
            new = [x for x in b['needs'] if x not in seen]; seen.update(new)
            out.append(b['head'] + new + b['body'])
        return out

    s3 = analysis('S3')
    def trial(keys):
        """build the files of these blocks with them in and their ORIGs out: (ok, why). A block that would link
        into another S3 file (a copy not in C there) fails: that file's build would change"""
        other = sorted({f for k in keys for f, x in s3.by_sig[s3.funcs[k[0]][k[1]]['sig']]
                        if f != k[0] and x not in scenes.own_addresses(f, 'S3')})
        if other: return False, f'it would link into S3 files where it isn\'t C yet: {", ".join(other)}'
        txt = lib_text(base_lib, text_of(keys))
        un = collections.defaultdict(dict)
        for f, x in keys: un[f][x] = (pr.own(f)[x]['name'], pr.name((f, x)))
        src = stage_src(txt, un)
        fs = sorted({f for f, _ in keys})
        shutil.rmtree(after, ignore_errors=True)
        err, out = build(src, after, fs)
        if err:
            return False, 'build: ' + (' | '.join(l.strip() for l in out.splitlines() if re.search(
                r'error|not built|undefined|has no LIB|left original', l))[:800] or err)
        bad = [f for f in fs if not same(before, after, f)]
        if not bad: return True, 'identical'
        if not a.test: return False, f'S3 build differs: {", ".join(bad)}'
        # --test: the file's own funcdiff pass on the functions (emu/scene_test.py in its end state): GCC compiles a
        # number (the own C) and a symbol plus an offset (the block) differently, so the bytes can't always match
        verdicts = []
        for f in bad:
            only = ','.join(f'{x:08X}' for g_, x in keys if g_ == f)
            r = subprocess.run([sys.executable, '-I', os.path.join(scenes.ROOT, 'emu', 'scene_test.py'), f, '--jobs', '1',
                                '--only', only, '--', '--quick', '--steps', '500000'], capture_output=True, text=True,
                               env=dict(os.environ, SCENES_OUT=after))
            line = next((l for l in r.stdout.splitlines() if l.startswith(f[:-4])), (r.stdout + r.stderr).strip()[-300:])
            log_ = os.path.join(after, 'test', f + '.txt')
            if os.path.exists(log_):
                shutil.copy(log_, os.path.join(STAGE, 'tests', f'{f[:-4]}_{min(x for g_, x in keys if g_ == f):08X}.txt'))
            m = re.search(r'(\d+) functions?, (\d+) differ', line)
            if not m or int(m.group(2)): return False, f'S3 build differs and funcdiff: {line.strip()}'
            verdicts.append(f'{f[:-4]}: {m.group(0)}')
        return True, 'other bytes, funcdiff the same (' + '; '.join(verdicts) + ')'

    passed = []
    for g in made:
        ok, why = trial(g)
        names = ', '.join(f'{f[:-4]}:{x:08X} {pr.name((f, x))}' + ('' if (f, x) in pr.cands else ' (called)')
                          for f, x in sorted(g))
        if ok: passed.append(g); say(f'passed: {names}: {why}')
        else: say(f'failed: {names}: {why}')
    keys = set().union(*passed) if passed else set()
    ok, why = trial(keys) if keys else (True, '')
    if not ok: say('together they fail:', why); sys.exit(1)
    say(f'together: {why}')
    nc = sum(1 for k in keys if k in pr.cands)
    say(f'{nc} of {len(cands)} candidates passed ({len(keys) - nc} functions they call by name with them) in '
        f'{len({f for f, _ in keys})} S3 files; '
        f'{sum(1 for g in made if g not in passed for k in g if k in pr.cands)} failed the check, {len(fails)} not made')
    if keys and not a.dry:
        # the passed blocks added to the lib file (unown's changes stay in the staging copy)
        if (read(os.path.join(real, LIBFILE)) if os.path.exists(os.path.join(real, LIBFILE)) else None) != base_lib:
            sys.exit(f'{LIBFILE} changed while this ran: not written')
        write(os.path.join(real, LIBFILE), lib_text(base_lib, text_of(keys)))
        say(f'-> {os.path.join(real, LIBFILE)}')


def unown(apply):
    lib = scenes.Library()
    mine = [b for b in lib.blocks if os.path.basename(b['path']) == LIBFILE]
    by = collections.defaultdict(dict)
    for b in mine:
        p = os.path.join(SRC, x1name(b['file']))
        if not os.path.exists(p): continue
        o = own_functions(read(p)).get(b['addr'])
        if o: by[b['file']][b['addr']] = (o['name'], b['name'])
    for f, bs in sorted(by.items()):
        print(f'{x1name(f)}: {len(bs)} ORIGs out: ' + ', '.join(f'{a:08X} {o}' + (f' -> {n}' if o != n else '')
                                                            for a, (o, n) in sorted(bs.items())))
        if apply:
            p = os.path.join(SRC, x1name(f)); write(p, unowned(read(p), bs))
    if not apply: print('(nothing written: --apply)')


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('cmd', choices=['list', 'promote', 'unown'])
    ap.add_argument('--discs', default='S1,S2,PD')
    ap.add_argument('--top', type=int); ap.add_argument('--only')
    ap.add_argument('--dry', action='store_true', help='check only: lib_xdisc.c not written')
    ap.add_argument('--test', action='store_true', help='a file whose bytes differ passes on scene_test.py')
    ap.add_argument('--apply', action='store_true', help='unown: write the x1 files')
    a = ap.parse_args()
    if a.cmd == 'unown': return unown(a.apply)
    if a.cmd == 'list':
        lib = scenes.Library()
        s3 = analysis('S3')
        rows = candidates([d.strip().upper() for d in a.discs.split(',')], lib)
        print(f'{len(rows)} S3 own functions, {sum(r["total"] for r in rows)} copies on {a.discs}')
        for r in rows:
            o = own_functions(read(os.path.join(SRC, x1name(r['file'])))).get(r['addr'])
            print(f'{r["total"]:4d} {" ".join(f"{d}:{n}" for d, n in sorted(r["copies"].items())):20s} '
                  f'{s3.funcs[r["file"]][r["addr"]]["size"]:5d}  {r["file"]}:{r["addr"]:08X}  {o["sig"][:60] if o else "?"}')
        return
    promote(a)


if __name__ == '__main__':
    main()
