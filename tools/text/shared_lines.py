"""The project's own lines at fixed ids shared by every bank (2 Dec 2026, Restored Friendships' Guard message): data/text/shared_lines.csv, one row a
line, put in place of a string that nothing shows, in each bank that has it, in a build with the switch that shows the line. A line that cannot
be appended (appended ids differ in every bank: tools/text/added_lines.py is for one scenario's one bank) takes the id of a placeholder the
translation leaves in the shared range (the weapon-type names 0x81B + type: "?" for a type no item has), so the engine's C names one id in every
scenario's battle banks. Nothing of the discs' text is in the file: only the project's words.

    python -I tools/text/shared_lines.py list                       the rows and which switch shows each

Columns: key; id (the message id, same in every bank); was (the placeholder's text: a bank holding another text at that id is left as it is);
switch (the build switch whose code shows it); status (draft: the words wait for the user's approval); text (x5lib.text_to_codes syntax);
note. Applied by tools/text/item_text.py (its text step: spec tokens '+<key>'): the bank's strings changed and the bank encoded again with its
own fonts, in the same pass as the item text of WEAPON_TEXT / RESISTANCE_ICONS when those are on."""
import os, sys, csv
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import x5lib

LINES = os.path.join(HERE, '..', '..', 'data', 'text', 'shared_lines.csv')


def rows(path=LINES):
    with open(path, encoding='utf-8', newline='') as f:
        out = list(csv.DictReader(f))
    for r in out:
        r['id'] = int(r['id'], 0)
        r['codes'] = x5lib.text_to_codes(r['text'])
    return out


def keys_for(switches, path=LINES):
    """the keys of the rows whose switch is among SWITCHES ('NAME' or 'NAME=VALUE' strings), in file order"""
    on = {str(o).partition('=')[0] for o in switches or ()}
    return [r['key'] for r in rows(path) if r['switch'] in on]


def _plain(codes):
    return x5lib.codes_to_text(list(codes[:codes.index(0)] if 0 in codes else codes))


def put(strings, keys, path=LINES):
    """STRINGS (lists of codes) with the rows of KEYS put at their ids -> (new strings, [keys put], [keys left: the bank has no such id or
    another text there])"""
    out = [list(s) for s in strings]
    done, left = [], []
    for r in rows(path):
        if r['key'] not in keys: continue
        if r['id'] < len(out) and _plain(out[r['id']]) == r['was']:
            out[r['id']] = list(r['codes'])
            done.append(r['key'])
        else:
            left.append(r['key'])
    return out, done, left


def main():
    for r in rows():
        print(f'{r["key"]}: 0x{r["id"]:X} (was {r["was"]!r}), switch {r["switch"]}, {r["status"]}: {r["text"]!r}')


if __name__ == '__main__':
    main()
