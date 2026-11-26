"""Leaders Speak (25 Nov 2026; the user's P9 answer, docs/DECISIONS.md round 35: "this should be a QoL patch: Leaders
Speak, which uses the known text (seen when playing from other perspective) and fills in the ..... when you're
controlling their leader. Prioritise Scn3>2>1 in case of conflicts."): a build-time text step, no engine code.

In a conversation two heroes share, the scenario you play shows its own hero's lines as ". . . . . . ." while another
scenario's version of the same exchange gives him real lines (the Imperial district meeting: S1's X5SARA3 and S2's
X5SAR_W are the same script line for line, five silences each way). With the switch LEADERS_SPEAK each such silent
line of the controlled leader takes that hero's line from the other version: S3's first, then S2's, then S1's.

    python tools/text/leaders_speak.py analyse [--out CSV] [--report MD]     (plain python: openpyxl)
        the four discs' screenplay workbooks (Work/script/screenplay/<S>_screenplay.xlsx) aligned -> data/text/
        leaders_speak.csv (message ids only) and the review list Work/reports/leaders_speak_<date>.md (the lines)
    python -I tools/text/leaders_speak.py check [--scenario S1|S2] [--report MD] [--limit N]
        the step on the developer's ports (Work/port/<S>bank/mod): what each bank becomes, its size, each line
    python -I tools/text/leaders_speak.py list

**The alignment** (analyse). Each disc's lines (the workbooks' Line rows: bank, message id, speaker, text) in message
order per bank; a pair of banks of two discs that share at least 3 lines (a normalised text of 20 characters or more)
is matched (difflib on the lines' texts) and the matched stretches with gaps of at most 10 lines make a region; each
region with a silent line of its disc's leader (". . ." alone, with ? or !; the speaker the leader or not known) is
aligned line by line (dynamic programming: the same line, maybe reworded (word overlap 0.5), scores 3; a silent line
against the other version's line, both silent, 1; a line left out -0.4). A silent line is filled only when its pair
is certain:
  - the pair sits in a run of paired lines with the same line on both sides of it, or on one side when both versions
    name the hero as the speaker and the other version has no line of his (or of nobody known) left out next to it;
  - the other version shows that line whatever happened before (its scene code does not choose it by a flag: an
    indented assignment of the message counter 0x06023B04 in decomp/<s>/scenes/<x1>.c); and the player made no
    choice just before the silent line (a Choice row of the workbook).
The speaker of a line the workbook leaves unnamed is taken from the same text elsewhere when that one is named (the
ending's lines, the same words in S1's, S2's and S3's versions). MANUAL below: pairs checked by hand. Everything else
in a region (no certain pair) is listed as doubtful, with why.

**The table** (data/text/leaders_speak.csv; no text of the discs): scenario, bank (the disc's X5 file, as its scene
table names it), id (the disc's message id), source, source_bank, source_id (the line to show; several joined by "+"
show one after the other, a page between), others (lower-priority versions that give the same line), status (fill:
applied; no: the line for a No answer, below; doubtful: listed only), scene (the scene rows the bank serves), why,
port_id (a "no" row's id in the port's bank).

**A line after the player's Yes/No** (CHOICE; the user, 26 Nov 2026, round 39 "a)": "Synbios says Scenario 2's line
that matches your answer"): S1 asks a Yes/No just before three of Synbios's silences and S2 shows one of two Synbios
lines by the flag that answer sets. The silent line itself takes the Yes line (a fill row); the No line (a "no" row) is
appended to the port's bank at port_id, the bank's next id, which the scene C shows for a No with OPT(LEADERS_SPEAK)
(decomp/s1/scenes/x1btl115.c, x1twn108.c, x1twn08b.c: LS_NO_MSG*). The step always appends it with the switch (the
silent line as it is when no disc gives the words), so the C's id always holds a line; a bank whose next id is not
port_id stops the build.

**The step** (banks(), from tools/decomp/banks_build.py `image` and the all-in-one's all_dirs, after the item text
step): for each fill row of the scenario, the port's bank (<prefix>T<disc id>.BIN, added_lines.port_name) is decoded,
the message found (the port moves the bank's dialogue: the id's shift is measured against the scenario's disc bank,
the lines around it compared with names masked), checked silent in the build's text, and replaced by the source line
read from the player's disc of that scenario (x5lib.DISCS: SF3_DISCS in the builder; the first of source, others that
reads as a spoken line in the same script as the bank: a Japanese source never fills an English bank) with its
character names for the unified roster as the port gives them (charmap.name_codes, port_scenes.SOURCES' names bank
and map). The target keeps its own closing code (0x02 / 0x1E: the scene's say call expects it); the source's name
heading ("{fmt}{Name}:{lay}") is kept, the target's when it has one. The bank is encoded again with its fonts and icon
block, laid out tight (x5lib.compact) and checked; a bank that would end past LIMIT (the directory table's place:
item_text.place_limit, the all-in-one 0xB400) drops its last fills until it fits, each one reported. Nothing is read
or written without the switch: the banks stay byte for byte.
"""
import os, re, sys, csv, json, struct, difflib, argparse, collections, datetime
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
for d_ in (HERE, os.path.join(ROOT, 'tools', 'port'), os.path.join(ROOT, 'tools', 'disc')):
    if d_ not in sys.path: sys.path.insert(0, d_)
import x5lib                                    # noqa: E402

SWITCH = 'LEADERS_SPEAK'
TABLE = os.path.join(ROOT, 'data', 'text', 'leaders_speak.csv')
COLUMNS = ('scenario', 'bank', 'id', 'source', 'source_bank', 'source_id', 'others', 'status', 'scene', 'why', 'port_id')
TAGS = ('S1', 'S2', 'S3', 'PD')
LEADER = {'S1': 'Synbios', 'S2': 'Medion', 'S3': 'Julian'}       # the PD has no leader of its own (its "{Leader}")
PRIORITY = ('S3', 'S2', 'S1', 'PD')             # the user: "Prioritise Scn3>2>1 in case of conflicts" (the PD unranked)
DMIN = {'S1': 0x831, 'S2': 0x8CC, 'S3': 0x966, 'PD': 0x78E}       # the dialogue's first ids (TEXT_BANKS.md, DSTART)
CURMSG = '0x06023B04'                           # the message counter in the S3-engine scene C (x022_say advances it)
ENDS = (0x01, 0x02, 0x1E)                       # a message's closing codes (TEXT_BANKS.md: end variants)
PAGE = 0x01                                     # wait for a button, then a new page (S2 0x901's mid-message 0x01)
HEAD_RX = re.compile(r"^(?:\{0009\}\{[0-9A-F]{4}\})?(?:\{0008\}\{[0-9A-F]{4}\})?"
                     r"(?:\{0011\}\{[0-9A-F]{4}\}|[A-Za-z][A-Za-z .'-]*):(?:\{0007\})?\{0003\}\n?")
SILENT_CHARS = set(map(ord, '. ?!'))
# pairs checked by hand: (target, its bank, id, source, its bank, id(s), why)
MANUAL = [
    ('S1', 'X5SARA3', 0x85C, 'S2', 'X5SAR_W', '0x945',
     "Medion's farewell then Synbios's reply, right after the matched line 0x85A / 0x943; the speakers from the scenes' "
     "code (X1SARA3 f_0605F14C: Synbios; X1SAR_W f_0605E180: 0x944 Medion, 0x945 Synbios; Work/runs/agents/"
     "2026-11-25_syncopen.md section 4, rows 45-46); the next lines differ (S1 Dantares, S2 Campbell)"),
    ('S2', 'X5SAR_W', 0x944, 'S1', 'X5SARA3', '0x85B', 'the same pair the other way (rows 45-46)'),
]
# the silent lines after a Yes/No (round 39): (target, its bank, id, source, its bank, the Yes line, the No line, the No
# line's id in the port's bank (the scene C's LS_NO_MSG*), where the answer is taken)
CHOICE = [
    ('S1', 'X5BTL115', 0x86F, 'S2', 'X5B210EV', 0x8F6, 0x8F8, 0x9EE,
     "Garzel's \"hand over Benetram!\": X1BTL115 f_0605E7D4's x022_ask_yes_no, 0 Yes sets flag 0x42A, 1 No clears it; S2's "
     "X1EV210 shows 0x8F6 with the flag, 0x8F8 without"),
    ('S1', 'X5TWN108', 0x84F, 'S2', 'X5BTL205', 0x8FE, 0x8FF, 0x9C1,
     "Varlant's \"Are you here to assist me?\": X1TWN108 f_0605E390 / X1TWN08B's x022_ask_yes_no, 1 No sets flag 0x420; "
     "S2's X1FED45 shows 0x8FE without the flag, 0x8FF with it"),
    ('S1', 'X5TWN108', 0x85C, 'S2', 'X5BTL205', 0x90D, 0x90E, 0x9C2,
     "Medion's offer: X1TWN108 f_0605E390's X021 export 14 / X1TWN08B's x022_ask_yes_no, 1 No sets flag 0x421; S2's "
     "X1FED45 shows 0x90D without the flag, 0x90E with it"),
]


def work():
    return os.environ.get('SF3_WORK') or os.path.normpath(os.path.join(ROOT, '..', '..', 'Work'))


# ---- codes ----------------------------------------------------------------------------------------------------------
def visible(codes):
    """the printable codes of a message (control codes and their parameters left out)"""
    out, k = [], 0
    while k < len(codes):
        c = codes[k]
        if c == 0: break
        if c < 0x20: k += 1 + x5lib.CTRL_PARAMS.get(c, 0); continue
        out.append(c); k += 1
    return out


def parts(codes):
    """a message's codes -> (head, body, end): its name heading ({fmt}{Name}:{lay} and the new line), the rest, its
    closing code (as lists, no 0)"""
    s = list(codes[:codes.index(0)] if 0 in codes else codes)
    end = [s.pop()] if s and s[-1] in ENDS and (len(s) < 2 or s[-2] not in x5lib.CTRL_PARAMS) else []
    t = x5lib.codes_to_text(s + [0])
    m = HEAD_RX.match(t)
    if not m: return [], s, end
    return x5lib.text_to_codes(m.group(0))[:-1], x5lib.text_to_codes(t[m.end():])[:-1], end


def is_silent(codes):
    """only dots, spaces, ? and ! after the heading (". . . . . . .", ". . .!!"), at least one dot"""
    v = visible(parts(codes)[1])
    return bool(v) and set(v) <= SILENT_CHARS and ord('.') in v


def is_latin(codes):
    """every printable code a single byte (no kanji: a translated bank's script, not the original Japanese)"""
    return all(c < 0x100 for c in visible(codes))


def compose(target, sources):
    """the target's silent message with the source lines' words: the heading the target's (else the first source's),
    the sources' bodies (a page between), the target's closing code"""
    th, _, te = parts(target)
    ps = [parts(s) for s in sources]
    body = []
    for k, (_, b, _) in enumerate(ps):
        if k: body.append(PAGE)
        body += b
    return (th or ps[0][0]) + body + (te or ps[-1][2] or [0x02]) + [0]


def masked(codes):
    """a message with its name parameters left out (the port rewrites them for the unified roster)"""
    out, k = [], 0
    s = list(codes[:codes.index(0)] if 0 in codes else codes)
    while k < len(s):
        if s[k] == 0x11: out.append(0x11); k += 2; continue
        out.append(s[k]); k += 1
    return tuple(out)


def find_shift(port, disc, ids, span=6):
    """the port's id of a disc message is id + shift (the bank's dialogue moved to the S3 family start, port_scenes.py):
    the one shift that makes most of the lines around IDS equal (names masked: a name the port writes out as text, for
    a character S3 numbers otherwise, differs), each of IDS itself among them; else None"""
    want = sorted({k for i in ids for k in range(i - span, i + span + 1) if 0 <= k < len(disc)})
    md = {k: masked(disc[k]) for k in want}
    mp = [masked(s) for s in port]
    score = []
    for s in range(-0x400, 0x401):
        if any(not (0 <= k + s < len(port)) for k in want): continue
        if any(mp[i + s] != md[i] for i in ids): continue
        score.append((sum(mp[k + s] == md[k] for k in want), s))
    score.sort(reverse=True)
    if not score or score[0][0] < 0.75 * len(want) or (len(score) > 1 and score[1][0] == score[0][0]): return None
    return score[0][1]


# ---- the table ------------------------------------------------------------------------------------------------------
def table(path=TABLE):
    if not os.path.exists(path): return []
    with open(path, encoding='utf-8', newline='') as f:
        rows = list(csv.DictReader(f))
    for r in rows:
        r['id'] = int(r['id'], 16)
        r['port_id'] = int(r['port_id'], 16) if r.get('port_id') else None
        r['sources'] = [(r['source'], r['source_bank'], [int(x, 16) for x in r['source_id'].split('+')])] if r['source_id'] else []
        for o in filter(None, (r.get('others') or '').split(';')):
            t, b, i = o.split()
            r['sources'].append((t, b, [int(x, 16) for x in i.split('+')]))
    return rows


# ---- the discs ------------------------------------------------------------------------------------------------------
class Discs:
    """the player's discs' banks (x5lib.DISCS), read once"""
    def __init__(self):
        self.iso, self.banks, self.names, self.missing = {}, {}, {}, {}

    def bank(self, tag, name):
        key = (tag, name)
        if key not in self.banks:
            try:
                if tag not in self.iso: self.iso[tag] = x5lib.disc_files(x5lib.track1(x5lib.DISCS[tag]))
                iso, ents = self.iso[tag]
                e = next(e for e in ents if e['name'].split(';')[0].upper() == name)
                self.banks[key] = x5lib.X5(iso.read(e['lba'], e['size']), name).strings
            except Exception as ex:                  # (no disc of that scenario linked: SF3_DISCS names none)
                self.missing[tag] = f'{type(ex).__name__}: {ex}'
                self.banks[key] = None
        return self.banks[key]

    def unified(self, tag, codes):
        """a line of TAG's disc with its character names as the port gives them (charmap.name_codes; S3's are the
        unified roster's own)"""
        if tag == 'S3': return list(codes)
        if tag not in self.names:
            import port_scenes, charmap
            src = port_scenes.SOURCES.get(tag) or {}
            self.names[tag] = None
            if 'charmap' in src:
                nb, base = src.get('names_bank', ('X5JINMEI.BIN', charmap.NAME_BASE))
                s, d = self.bank(tag, nb), self.bank('S3', 'X5JINMEI.BIN')
                if s is not None and d is not None:
                    w = lambda st, b: [tuple(c for c in st[b + i] if c) for i in range(60)]
                    self.names[tag] = (w(s, base), w(d, charmap.NAME_BASE), src['charmap'])
        if not self.names[tag]: return list(codes)
        import charmap
        return charmap.name_codes(list(codes), *self.names[tag])[0]


# ---- the step -------------------------------------------------------------------------------------------------------
def banks(scen, switches, files, out, limit=None, rows=None, discs=None):
    """for banks_build.py image: FILES {image file name: path} (the port's banks among them), SWITCHES the switches on
    -> ({the port's bank name: the bank written in OUT}, [report lines]). Nothing without the switch. LIMIT: the most a
    bank may take (the directory table's place)"""
    if SWITCH not in switches: return {}, []
    import added_lines
    rows = [r for r in (table() if rows is None else rows) if r['scenario'] == scen and r['status'] in ('fill', 'no')]
    if not rows: return {}, [f'Leaders Speak: no line of {scen} to fill']
    discs = discs or Discs()
    by = collections.defaultdict(list)
    for r in rows: by[r['bank']].append(r)
    res, rep, done, skipped = {}, [], 0, []
    for bank in sorted(by):
        n = added_lines.port_name(scen, bank + '.BIN')
        alts = sorted((r for r in by[bank] if r['status'] == 'no'), key=lambda r: r['port_id'])
        def keep(why):                  # (a No line's id is shown by the scene C: its bank can't be left as it is)
            if alts: sys.exit(f'Leaders Speak: {n} ({bank}): {why}, but the scene C shows its No lines at '
                              + ', '.join(f'0x{r["port_id"]:X}' for r in alts))
            rep.append(f'Leaders Speak: {n} ({bank}): {why}; kept')
        if n not in files: keep('not among the image\'s files'); continue
        data = open(files[n], 'rb').read()
        x = x5lib.X5(data, n)
        own = discs.bank(scen, bank + '.BIN')
        if own is None: keep(f'no {scen} disc to read it from: {discs.missing.get(scen)}'); continue
        shift = find_shift(x.strings, own, [r['id'] for r in by[bank]])
        if shift is None: keep('the port\'s ids do not follow the disc\'s here'); continue
        strings = [list(s) for s in x.strings]
        for r in alts:                  # the No lines' places: the bank's next ids, the silent line until a source fills it
            if r['port_id'] != len(strings):
                sys.exit(f'Leaders Speak: {n} ({bank}) 0x{r["id"]:X}: the No line\'s id 0x{r["port_id"]:X} (the scene C\'s), '
                         f'but the bank\'s next id is 0x{len(strings):X}')
            strings.append(list(strings[r['id'] + shift]))
        applied = []
        for r in sorted(by[bank], key=lambda r: (r['id'], r['status'] == 'no')):
            pid = r['port_id'] if r['status'] == 'no' else r['id'] + shift
            tgt = strings[pid]
            tag_ = f'{bank} 0x{r["id"]:X}' + (f' (No, 0x{pid:X})' if r['status'] == 'no' else '')
            if not is_silent(tgt):
                skipped.append(f'{tag_}: not silent in this text'); continue
            got = None
            for tag, sbank, sids in r['sources']:
                src = discs.bank(tag, sbank + '.BIN')
                if src is None or any(i >= len(src) for i in sids): continue
                lines = [discs.unified(tag, src[i]) for i in sids]
                if any(is_silent(l) or not visible(l) for l in lines): continue
                if is_latin(tgt) != all(is_latin(l) for l in lines): continue
                got = (tag, sbank, sids, compose(tgt, lines)); break
            if not got:
                skipped.append(f'{tag_}: no source disc with the line ({", ".join(s[0] for s in r["sources"])})'); continue
            applied.append((r, pid, list(tgt), got))
            strings[pid] = got[3]

        def encode(strs):
            b = x5lib.encode(strs, x.font_base, x.font_kanji)
            b, _ = x5lib.compact(b, n)
            y = x5lib.X5(b, n)
            strip = lambda s: list(s[:s.index(0)] if 0 in s else s)
            if [strip(s) for s in y.strings] != [strip(s) for s in strs]:
                raise ValueError(f'Leaders Speak: {n} does not decode as written')
            return b
        new = encode(strings)
        while applied and limit and len(new) > limit:      # the room: the last fills go, one at a time
            r, pid, old, got = applied.pop()
            strings[pid] = old
            skipped.append(f'{bank} 0x{r["id"]:X}' + (' (No)' if r['status'] == 'no' else '') + f': no room ({n} would end past 0x{limit:X})')
            new = encode(strings)
        if alts and limit and len(new) > limit:
            sys.exit(f'Leaders Speak: {n} ({bank}) with the places of its No lines ends past 0x{limit:X}')
        if not applied and not alts: continue
        if len(new) > x5lib.X5_RAM_LIMIT: sys.exit(f'Leaders Speak: {n} is {len(new)} bytes, past the text bank\'s {x5lib.X5_RAM_LIMIT}')
        os.makedirs(out, exist_ok=True)
        p = os.path.join(out, n)
        open(p, 'wb').write(new)
        res[n] = p
        done += len(applied)
        rep.append(f'Leaders Speak: {n} ({bank}): {len(applied)} lines (' + ', '.join(
            f'0x{r["id"]:X}' + (f' No at 0x{r["port_id"]:X}' if r['status'] == 'no' else '') + f' <- {g[0]} {g[1]} '
            + '+'.join(f'0x{i:X}' for i in g[2]) for r, _, _, g in applied)
            + f'), {len(data)} -> {len(new)} bytes' + (f' (limit {limit})' if limit else '')
            + (f'; the places of its No lines 0x{alts[0]["port_id"]:X}-0x{alts[-1]["port_id"]:X} appended' if alts else ''))
    rep.append(f'Leaders Speak ({scen}): {done} of {len(rows)} silent lines filled'
               + (f'; not filled: {"; ".join(skipped)}' if skipped else ''))
    return res, rep


# ---- the alignment (analyse) ----------------------------------------------------------------------------------------
NAME_RX = re.compile(r"\{([A-Z][A-Za-z .'-]*)\}")
THEAD_RX = re.compile(r"^(?:\{fmt [^}]*\})*\{?([A-Z][A-Za-z .'-]*)\}?:(?:\{lay [^}]*\})?\s*")


def norm(t):
    t = NAME_RX.sub(r'\1', t)
    t = re.sub(r'\{[^}]*\}', ' ', t)
    return re.sub(r'[^a-z0-9]+', ' ', t.lower()).strip()


def read_workbooks(folder):
    """{disc: [row]} the Line and Choice rows of each disc's screenplay workbook, in its order"""
    import openpyxl
    out = {}
    for tag in TAGS:
        p = os.path.join(folder, f'{tag}_screenplay.xlsx')
        wb = openpyxl.load_workbook(p, read_only=True)
        ws = wb.worksheets[1]
        hdr, rows = None, []
        for r in ws.iter_rows(values_only=True):
            if hdr is None: hdr = list(r); continue
            d = dict(zip(hdr, r))
            if d.get('Type') in ('Line', 'Choice'): rows.append(d)
        out[tag] = rows
        wb.close()
    return out


def lines_of(wbs):
    """{(disc, bank): {id: line}} from the workbooks' rows: the text (readable), its normal form, silent or not, the
    speakers named (the code's, a heading's), the scene rows, after a choice or not, the C message id"""
    banks = collections.defaultdict(dict)
    for tag, rows in wbs.items():
        pending = False
        for r in rows:
            if r.get('Type') == 'Choice': pending = True; continue
            after, pending = pending, False
            if not r.get('Bank') or not r.get('Msg'): continue
            try: m = int(r['Msg'], 16)
            except ValueError: continue
            if m < DMIN[tag]: continue
            t = r.get('Text / direction') or ''
            hm = THEAD_RX.match(t)
            body = t[hm.end():] if hm else t
            rec = banks[(tag, r['Bank'])].get(m)
            if rec is None:
                v = re.sub(r'\{[^}]*\}', '', body)
                rec = banks[(tag, r['Bank'])][m] = dict(
                    disc=tag, bank=r['Bank'], msg=m, text=t, norm=norm(body), whos=set(), scenes=set(), places=set(), after=False,
                    sil=bool(re.fullmatch(r'[\s.…?!]*', v)) and '.' in v, files=set(), cmsg=None)
            if r.get('Who'): rec['whos'].add(r['Who'])
            if hm: rec['whos'].add(hm.group(1))
            if r.get('Scene row') not in (None, ''): rec['scenes'].add(str(r['Scene row']))
            if r.get('Scene'): rec['places'].add(str(r['Scene']))
            rec['after'] |= after
            src = r.get('Source') or ''
            if src: rec['files'].add(src.split(':')[0].lower())
            cm = re.search(r'C message (0x[0-9A-Fa-f]+): checked', r.get('Arguments') or '')
            if cm: rec['cmsg'] = int(cm.group(1), 16)
    tw = collections.defaultdict(set)              # the same words named elsewhere
    for v in banks.values():
        for r in v.values():
            if not r['sil'] and len(r['norm']) >= 12: tw[r['norm']] |= r['whos']
    for v in banks.values():
        for r in v.values():
            r['own'] = set(r['whos'])
            if not r['sil'] and len(r['norm']) >= 12: r['whos'] = set(tw[r['norm']])
    return banks


def conditional_ids(banks):
    """{(disc, bank): {disc id: (flag or None, [the other ids of its choice])}}: the messages a scene's C chooses by a
    condition (an indented assignment of the message counter; decomp/<s>/scenes/<x1>.c), as the disc's ids"""
    out = collections.defaultdict(dict)
    for (tag, bank), v in banks.items():
        files = set().union(*(r['files'] for r in v.values())) if v else set()
        shifts = collections.Counter(r['cmsg'] - r['msg'] for r in v.values() if r['cmsg'] is not None)
        if not files or not shifts: continue
        shift = shifts.most_common(1)[0][0]
        for f in files:
            p = os.path.join(ROOT, 'decomp', tag.lower(), 'scenes', f)
            if not os.path.exists(p): continue
            src = open(p, encoding='utf-8', errors='replace').read().split('\n')
            hits = []
            for k, ln in enumerate(src):
                m = re.match(r'^(\s+)\(\*\(volatile u32 \*\)' + CURMSG + r'\) = (0x[0-9a-fA-F]+);', ln)
                if m and len(m.group(1)) > 2: hits.append((k, int(m.group(2), 16) - shift))
            for k, i in hits:
                group = [j for kk, j in hits if abs(kk - k) <= 8 and j != i]
                flag = None
                for ln in src[max(0, k - 6):k]:
                    fm = re.search(r'flag_test\((0x[0-9a-fA-F]+)\)', ln)
                    if fm: flag = fm.group(1)
                out[(tag, bank)][i] = (flag, group)
    return out


def _sim(a, b):
    x, y = set(a['norm'].split()), set(b['norm'].split())
    return len(x & y) / len(x | y) if x and y else 0


def _kind(a, b, lead):
    if a['sil'] and b['sil']: return 'both'
    if a['sil']:
        if a['whos'] and lead not in a['whos']: return None
        if b['whos'] and lead not in b['whos']: return None
        return 'fill' if a['whos'] or b['whos'] else 'unknown'
    if b['sil']: return 'hero'
    return 'content' if _sim(a, b) >= 0.5 else None


def _dp(sa, sb, lead, score={'content': 3, 'fill': 1, 'hero': 1, 'both': 1, 'unknown': 1}, gap=-0.4):
    n, m = len(sa), len(sb)
    K = [[_kind(sa[i], sb[j], lead) for j in range(m)] for i in range(n)]
    F = [[0.0] * (m + 1) for _ in range(n + 1)]
    for i in range(1, n + 1): F[i][0] = gap * i
    for j in range(1, m + 1): F[0][j] = gap * j
    for i in range(1, n + 1):
        for j in range(1, m + 1):
            k = K[i - 1][j - 1]
            F[i][j] = max(F[i - 1][j] + gap, F[i][j - 1] + gap, F[i - 1][j - 1] + score[k] if k else -1e9)
    path, i, j = [], n, m
    while i > 0 and j > 0:
        k = K[i - 1][j - 1]
        if k and abs(F[i][j] - (F[i - 1][j - 1] + score[k])) < 1e-9: path.append((i - 1, j - 1, k)); i -= 1; j -= 1
        elif abs(F[i][j] - (F[i - 1][j] + gap)) < 1e-9: path.append((i - 1, None, None)); i -= 1
        else: path.append((None, j - 1, None)); j -= 1
    path += [(x, None, None) for x in range(i - 1, -1, -1)] + [(None, y, None) for y in range(j - 1, -1, -1)]
    return path[::-1]


def align(banks, gapmax=10, ext=4, shared_min=3):
    """-> [candidate]: for each silent leader line in a region of two versions, its pair and whether it is certain"""
    seqs = {k: [v[m] for m in sorted(v)] for k, v in banks.items()}
    idx = collections.defaultdict(set)
    for k, s in seqs.items():
        for r in s:
            if not r['sil'] and len(r['norm']) >= 20: idx[r['norm']].add(k)
    pairs = collections.Counter()
    for ks in idx.values():
        for a in ks:
            for b in ks:
                if a[0] != b[0]: pairs[(a, b)] += 1
    out = []
    for (ka, kb), c in sorted(pairs.items()):
        if c < shared_min or ka[0] not in LEADER: continue
        lead = LEADER[ka[0]]
        sa_all, sb_all = seqs[ka], seqs[kb]
        bkeys = {r['norm'] for r in sb_all if not r['sil'] and len(r['norm']) >= 12}
        ak = [r['norm'] if not r['sil'] and len(r['norm']) >= 12 and r['norm'] in bkeys else ('A', i) for i, r in enumerate(sa_all)]
        bk = [r['norm'] if not r['sil'] and len(r['norm']) >= 12 else ('B', j) for j, r in enumerate(sb_all)]
        eq = [b for b in difflib.SequenceMatcher(None, ak, bk, autojunk=False).get_matching_blocks() if b.size]
        cl = []
        for b in eq:
            if cl and b.a - (cl[-1][-1].a + cl[-1][-1].size) <= gapmax and b.b - (cl[-1][-1].b + cl[-1][-1].size) <= gapmax:
                cl[-1].append(b)
            else: cl.append([b])
        for g in cl:
            if sum(b.size for b in g) < shared_min: continue
            a0, a1 = max(0, g[0].a - ext), min(len(sa_all), g[-1].a + g[-1].size + ext)
            b0, b1 = max(0, g[0].b - ext), min(len(sb_all), g[-1].b + g[-1].size + ext)
            sa, sb = sa_all[a0:a1], sb_all[b0:b1]
            cand = [i for i, r in enumerate(sa) if r['sil'] and (not r['whos'] or lead in r['whos'])]
            if not cand: continue
            path = _dp(sa, sb, lead)
            pb = {st[1]: st for st in path if st[1] is not None}
            runs, cur = [], []
            for st in path:
                if st[0] is not None and st[1] is not None: cur.append(st)
                else:
                    if cur: runs.append(cur)
                    cur = []
            if cur: runs.append(cur)

            def open_ok(j):
                if j < 0 or j >= len(sb): return True
                st = pb.get(j)
                if st and st[0] is not None: return True
                r = sb[j]
                return bool(r['sil'] or (r['whos'] and lead not in r['whos']))
            part = {}
            for run in runs:
                ks = [st[2] for st in run]
                for p, st in enumerate(run):
                    before, after = 'content' in ks[:p], 'content' in ks[p + 1:]
                    ok, why = before and after, ''
                    if not ok and (before or after) and st[2] == 'fill':
                        if lead in sa[st[0]]['whos'] and lead in sb[st[1]]['whos']:
                            ok = open_ok(run[-1][1] + 1) if before else open_ok(run[0][1] - 1)
                            if not ok: why = 'the other version has more lines of his here'
                        else: why = 'matched on one side only, the speaker not named in both versions'
                    elif not ok and st[2] in ('fill', 'unknown'): why = 'not between matched lines'
                    if st[2] == 'unknown': ok, why = False, 'speaker not known in either version'
                    part[st[0]] = (st[1], st[2], ok, why, not (before or after))
            for i in cand:
                j, k, ok, why, loose = part.get(i, (None, None, False, 'no line of the other version pairs with it', False))
                if k in ('both', 'hero'): continue
                if j is None:
                    lo = [x for x in part if x < i and part[x][1] == 'content']
                    hi = [x for x in part if x > i and part[x][1] == 'content']
                    if not lo or not hi: continue                  # outside the shared stretch: no counterpart
                    near = sb[part[max(lo)][0] + 1:part[min(hi)][0]]
                    if not any(not r['sil'] and (not r['whos'] or lead in r['whos']) for r in near): continue
                    why = 'the versions differ around it: ' + ', '.join(f'0x{r["msg"]:X}' for r in near)
                out.append(dict(target=sa[i], source=sb[j] if j is not None else None, ok=ok, why=why, shared=c, loose=loose))
    return out


def analyse(wb_folder, csv_path, report_path):
    wbs = read_workbooks(wb_folder)
    banks = lines_of(wbs)
    cond = conditional_ids(banks)
    cands = align(banks)
    by = collections.defaultdict(list)
    for c in cands: by[(c['target']['disc'], c['target']['bank'], c['target']['msg'])].append(c)
    for t, tb, ti, s, sb, si, why in MANUAL:
        tr, sr = banks[(t, tb)][ti], banks[(s, sb)][int(si.split('+')[0], 16)]
        by[(t, tb, ti)] = [c for c in by[(t, tb, ti)] if c['ok']] + [dict(target=tr, source=sr, ok=True, why='checked by hand: ' + why, shared=0, manual=True)]
    rows, review = [], []
    rank = lambda c: (PRIORITY.index(c['source']['disc']), -c['shared'])
    for key in sorted(by, key=lambda k: (TAGS.index(k[0]), k[1], k[2])):
        cs = by[key]
        tr = cs[0]['target']
        good, bad = [], []
        for c in cs:
            s = c['source']
            cc = cond.get((s['disc'], s['bank']), {}).get(s['msg']) if s else None
            if cc:                                  # the other version picks the line by a flag: no one text fits
                alts = '/'.join(f'0x{x:X}' for x in sorted(set(cc[1] + [s['msg']])))
                bad.append(dict(c, ok=False, real=True, alts=[banks[(s['disc'], s['bank'])].get(x) for x in sorted(set(cc[1] + [s['msg']]))],
                                why=f'{s["disc"]} shows {alts} by '
                                + (f'flag {cc[0]}' if cc[0] else 'a condition') + ' (set by a choice)'
                                + ('; here the player chooses just before it' if tr['after'] else '')
                                + ': one text cannot follow the choice'))
            elif tr['after'] and c['ok']:
                bad.append(dict(c, ok=False, real=True, why='the player chooses just before it'))
            elif c['ok']: good.append(c)
            elif not c.get('loose'): bad.append(c)
        good.sort(key=rank)
        scene = ' '.join(f'{tr["disc"]}:{x}' for x in sorted(tr['scenes'], key=lambda x: int(x) if x.isdigit() else 0))
        if good:
            p = good[0]
            others = [g for g in good[1:] if (g['source']['disc'], g['source']['bank']) != (p['source']['disc'], p['source']['bank'])]
            conflict = [g for g in others if g['source']['norm'] != p['source']['norm']]
            rows.append(dict(scenario=tr['disc'], bank=tr['bank'], id=f'0x{tr["msg"]:X}', source=p['source']['disc'],
                             source_bank=p['source']['bank'], source_id=f'0x{p["source"]["msg"]:X}',
                             others=';'.join(f'{g["source"]["disc"]} {g["source"]["bank"]} 0x{g["source"]["msg"]:X}' for g in others),
                             status='fill', scene=scene,
                             why=(p['why'] if p.get('manual') else '') + ('; versions differ: ' + ', '.join(g['source']['disc'] for g in conflict) if conflict else '')))
            review.append((tr, p, others, conflict, None))
        elif bad:
            b = sorted(bad, key=lambda c: (not c.get('real'), c['source'] is None, rank(c) if c['source'] else (9, 0)))[0]
            s = b['source']
            rows.append(dict(scenario=tr['disc'], bank=tr['bank'], id=f'0x{tr["msg"]:X}',
                             source=s['disc'] if s else '', source_bank=s['bank'] if s else '',
                             source_id=f'0x{s["msg"]:X}' if s else '', others='', status='doubtful', scene=scene, why=b['why']))
            review.append((tr, b, [], [], b['why']))
    choices = []                                    # the lines after a Yes/No (CHOICE): a fill (Yes) and a no row each
    for t, tb, ti, s, sb, yes, no, pid, why in CHOICE:
        key = (t, tb, f'0x{ti:X}')
        k = next((i for i, r in enumerate(rows) if (r['scenario'], r['bank'], r['id']) == key), None)
        scene = rows[k]['scene'] if k is not None else ''
        base = dict(scenario=t, bank=tb, id=f'0x{ti:X}', source=s, source_bank=sb, others='', scene=scene)
        new = [dict(base, source_id=f'0x{yes:X}', status='fill', why=f'the Yes answer (round 39): {why}'),
               dict(base, source_id=f'0x{no:X}', status='no', port_id=f'0x{pid:X}',
                    why=f'the No answer (round 39), shown at the port bank\'s 0x{pid:X} by the scene C: {why}')]
        if k is None: rows += new
        else: rows[k:k + 1] = new
        review = [x for x in review if (x[0]['disc'], x[0]['bank'], x[0]['msg']) != (t, tb, ti)]
        choices.append((banks[(t, tb)][ti], banks[(s, sb)][yes], banks[(s, sb)][no], pid, why))
    os.makedirs(os.path.dirname(csv_path), exist_ok=True)
    with open(csv_path, 'w', encoding='utf-8', newline='\n') as f:
        w = csv.DictWriter(f, COLUMNS, lineterminator='\n')
        w.writeheader()
        for r in rows: w.writerow(r)
    write_review(review, banks, report_path, choices)
    print(f'{csv_path}: {sum(r["status"] == "fill" for r in rows)} fills ({len(choices)} of them the Yes lines after a choice, '
          f'{sum(r["status"] == "no" for r in rows)} No lines), {sum(r["status"] == "doubtful" for r in rows)} doubtful')
    print(f'{report_path}')


def _clip(t, n=400):
    t = re.sub(r'\{(?:fmt|lay)[^}]*\}', '', t or '').replace('{pause}', ' ').replace('\n', ' ')
    return re.sub(r'\s+', ' ', t).strip()[:n].replace('|', '/')


def place(tr):
    return (', '.join(sorted(tr['places'])) or '-') + f' ({tr["bank"]}; scene ' + (', '.join(sorted(tr['scenes'])) or '-') + ')'


def write_review(review, banks, path, choices=()):
    when = datetime.date.today().isoformat()
    scen_name = {'S1': 'Scenario 1', 'S2': 'Scenario 2', 'S3': 'Scenario 3', 'PD': 'Premium Disc'}
    L = [f'# Leaders Speak: the review list ({when})', '',
         'Made by `python tools/text/leaders_speak.py analyse` from the screenplay workbooks (the player\'s translated '
         'text). Each row: a silent line of the controlled leader in one scenario, and the line the other '
         'version gives him there (the user\'s rule: Scenario 3 first, then 2, then 1). Fills are applied by the '
         'LEADERS_SPEAK step at build time (data/text/leaders_speak.csv); doubtful ones are not.', '']
    fills = [x for x in review if x[4] is None]
    doubt = [x for x in review if x[4] is not None]
    L += [f'**{len(fills)} lines filled, {len(choices)} by the player\'s answer, {len(doubt)} doubtful.**', '', '## Filled', '',
          '| Scene | Scenario | Line | Silent line | Filled with | Source | Also in |', '|---|---|---|---|---|---|---|']
    for tr, p, others, conflict, _ in fills:
        s = p['source']
        L.append(f'| {place(tr)} | {scen_name[tr["disc"]]} | 0x{tr["msg"]:X} | '
                 f'{_clip(tr["text"], 40)} | {_clip(s["text"])} | {s["disc"]} {s["bank"]} 0x{s["msg"]:X}'
                 + (' (checked by hand)' if p.get('manual') else '') + ' | '
                 + ', '.join(f'{g["source"]["disc"]} 0x{g["source"]["msg"]:X}' + (' (differs)' if g in conflict else '') for g in others) + ' |')
    if choices:
        L += ['', '## Filled by the player\'s answer (round 39)', '',
              'The silent line takes the Yes line; the No line is appended to the port\'s bank, and the scene C shows it '
              'for a No (OPT(LEADERS_SPEAK); decomp/s1/scenes/x1btl115.c, x1twn108.c, x1twn08b.c).', '',
              '| Scene | Scenario | Line | Silent line | Yes | No (port id) | Where the answer is taken |', '|---|---|---|---|---|---|---|']
        for tr, y, no, pid, why in choices:
            L.append(f'| {place(tr)} | {scen_name[tr["disc"]]} | 0x{tr["msg"]:X} | {_clip(tr["text"], 40)} | '
                     f'{y["disc"]} {y["bank"]} 0x{y["msg"]:X}: {_clip(y["text"], 200)} | '
                     f'{no["disc"]} {no["bank"]} 0x{no["msg"]:X}: {_clip(no["text"], 200)} (0x{pid:X}) | {_clip(why, 300)} |')
    L += ['', '## Doubtful (not filled)', '', "| Scene | Scenario | Line | Silent line | The other version's line(s) | Why |", '|---|---|---|---|---|---|']
    for tr, b, _, _, why in doubt:
        s = b['source']
        L.append(f'| {place(tr)} | {scen_name[tr["disc"]]} | 0x{tr["msg"]:X} | '
                 f'{_clip(tr["text"], 40)} | ' + ('<br>'.join(f'{a["disc"]} {a["bank"]} 0x{a["msg"]:X}: {_clip(a["text"], 200)}' for a in b['alts'] if a)
                                                 if b.get('alts') else f'{s["disc"]} {s["bank"]} 0x{s["msg"]:X}: {_clip(s["text"], 200)}' if s else '-')
                 + f' | {why} |')
    os.makedirs(os.path.dirname(path), exist_ok=True)
    open(path, 'w', encoding='utf-8', newline='\n').write('\n'.join(L) + '\n')


# ---- check (the developer's ports) ----------------------------------------------------------------------------------
def check(scens, limit=None, report=None):
    import item_text
    rows = table()
    discs = Discs()
    lines = []
    for scen in scens:
        port = os.path.join(work(), 'port', scen + 'bank', 'mod')
        files = {n: os.path.join(port, n) for n in os.listdir(port)}
        lim = limit or item_text.place_limit(files, 0xB400, 0xB800)
        out = os.path.join(work(), 'tmp', 'leaders_speak', scen)
        res, rep = banks(scen, {SWITCH}, files, out, limit=lim, rows=rows, discs=discs)
        print('\n'.join(rep))
        lines += [f'### {scen} (limit 0x{lim:X})', ''] + [f'- {x}' for x in rep] + ['']
        for n, p in sorted(res.items()):
            y, x = x5lib.X5(open(p, 'rb').read(), n), x5lib.X5(open(files[n], 'rb').read(), n)
            for k, (a, b) in enumerate(zip(x.strings, y.strings)):
                if a != b:
                    lines.append(f'- {n} 0x{k:X}: `{_clip(x5lib.codes_to_text(a), 60)}` -> `{_clip(x5lib.codes_to_text(b), 300)}`')
            lines.append('')
    if report:
        with open(report, 'a', encoding='utf-8', newline='\n') as f:
            f.write('\n## The build step on the developer\'s ports (`check`)\n\n' + '\n'.join(lines) + '\n')


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('what', choices=('analyse', 'check', 'list'))
    ap.add_argument('--out', default=TABLE)
    ap.add_argument('--report')
    ap.add_argument('--scenario', action='append')
    ap.add_argument('--limit', type=lambda v: int(v, 0))
    a = ap.parse_args()
    if a.what == 'analyse':
        analyse(os.path.join(work(), 'script', 'screenplay'), a.out,
                a.report or os.path.join(work(), 'reports', f'leaders_speak_{datetime.date.today().isoformat()}.md'))
    elif a.what == 'check':
        check(a.scenario or ['S1', 'S2'], a.limit, a.report)
    else:
        for r in table():
            print(f'{r["scenario"]} {r["bank"]} 0x{r["id"]:X} {r["status"]}: ' + ' / '.join(
                f'{t} {b} ' + '+'.join(f'0x{i:X}' for i in ids) for t, b, ids in r['sources']) + (f'  ({r["why"]})' if r['why'] else ''))


if __name__ == '__main__':
    main()
