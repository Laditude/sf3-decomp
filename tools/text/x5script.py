"""Export a disc's game text (its X5 message banks) as a spreadsheet-friendly CSV.

    python -I x5script.py TAG OUT.csv        # TAG: S1, S2, S3 or PD (x5lib.DISCS)

Each bank holds the engine-shared messages (menus, battle and system text: ids below the bank
family's start) and then its scene's own dialogue. The shared part is written once per family
(from the first bank of the family); each bank's own dialogue follows, bank by bank. Columns:
section (shared-field, shared-battle or the bank), bank file, message id (hex), text. Line breaks
are real line breaks in the cell; other control codes stay as {XXXX} (x5lib.codes_to_text), for
example {0011}{00nn} = the name of character nn - 1.

The output is the player's own game text: write it outside the repository.
"""
import csv, os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import x5lib, x5port


def text(codes):
    return x5lib.codes_to_text(codes).replace('{0003}\n', '\n')


def main():
    tag, out = sys.argv[1], sys.argv[2]
    banks = x5port.disc_banks(tag)
    common_end, fam = x5port.families(banks)
    rows, shared_done = [], set()
    for name in sorted(banks):
        kind, fstart, own = fam[name]
        if kind != 'outlier' and kind not in shared_done:
            shared_done.add(kind)
            for i, s in enumerate(banks[name].strings[:fstart]):
                t = text(s)
                if t.strip(): rows.append((f'shared-{kind}', name, f'0x{i:03X}', t))
    for name in sorted(banks):
        kind, fstart, own = fam[name]
        start = 0 if kind == 'outlier' else fstart
        for i, s in enumerate(banks[name].strings[start:], start):
            t = text(s)
            if t.strip(): rows.append((name[:-4], name, f'0x{i:03X}', t))
    os.makedirs(os.path.dirname(os.path.abspath(out)), exist_ok=True)
    with open(out, 'w', encoding='utf-8-sig', newline='') as f:
        w = csv.writer(f)
        w.writerow(('section', 'bank', 'message id', 'text'))
        w.writerows(rows)
    print(f'{tag}: {len(banks)} banks, {len(rows)} messages -> {out}')


if __name__ == '__main__':
    main()
