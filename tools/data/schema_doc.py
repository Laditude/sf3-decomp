"""Write the column reference of docs/DATA_TABLES.md from the tables' own column definitions (the section between
the markers '<!-- columns:begin -->' and '<!-- columns:end -->'), so the document and the code cannot drift.

    python -I schema_doc.py [--check]      --check: exit 1 if the document is out of date"""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from common import REPO
import extract

DOC = os.path.join(REPO, 'docs', 'DATA_TABLES.md')
BEGIN, END = '<!-- columns:begin -->', '<!-- columns:end -->'


def kind(c):
    if not c.stored: return 'info'
    if c.fmt == 'raw': return f'raw {c.size} B'
    if c.fmt == 'text': return 'text'
    if getattr(c, 'fixed', False): return 'fixed 16.16'
    sz = {0.5: 'nibble', 1: '8', 2: '16', 4: '32'}.get(c.size, str(c.size))
    return {'u': f'u{sz}', 's': f's{sz}', 'x': f'id/hex {sz}'}.get(c.fmt, c.fmt) if sz != 'nibble' else 'nibble'


def esc(s): return (s or '').replace('|', '\\|').replace('\n', ' ')


def section():
    out = []
    for t in extract.ALL:
        cols = t.columns('S3')
        out.append(f'### {t.name}\n')
        doc = (t.__doc__ or '').strip().split('\n')[0] if t.__doc__ else ''
        if doc: out.append(esc(doc) + '\n')
        out.append(f'Key: {", ".join(t.key)}.\n')
        # the record most columns sit in, said once: "<record> +offset ..." -> "+offset ..."
        import collections, re
        rx = re.compile(r'^(.*?) \+(0x[0-9A-Fa-f]+|\d+)(?=$|[ ;])')
        heads = collections.Counter(m.group(1) for c in cols for m in [rx.match(c.where or '')] if m)
        base, n = heads.most_common(1)[0] if heads else ('', 0)
        if n >= 3: out.append(f'Record: {esc(base)}. The Engine column gives each field\'s offset in it.\n')
        out.append('| Column | Kind | Meaning | Engine (S3) |')
        out.append('|---|---|---|---|')
        for c in cols:
            w = c.where or ''
            m = rx.match(w)
            if n >= 3 and m and m.group(1) == base: w = w[len(base) + 1:]
            out.append(f'| `{c.name}` | {kind(c)} | {esc(c.desc)}{" (refers to " + c.ref + ")" if c.ref else ""} | {esc(w)} |')
        out.append('')
    return '\n'.join(out)


def main():
    text = open(DOC, encoding='utf-8').read()
    a, b = text.index(BEGIN) + len(BEGIN), text.index(END)
    new = text[:a] + '\n\n' + section() + '\n' + text[b:]
    if '--check' in sys.argv:
        print('up to date' if new == text else 'out of date'); return 0 if new == text else 1
    with open(DOC, 'w', encoding='utf-8', newline='\n') as f:
        f.write(new)
    print('wrote', DOC)


if __name__ == '__main__':
    sys.exit(main() or 0)
