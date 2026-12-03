"""BP21: turn the filled film-frames sheet (bp21_film_frames_template.xlsx) into the CSV the battle preparation build reads.

    python tools/decomp/bprep_film_sheet.py export SHEET.xlsx [OUT.csv]     (needs openpyxl: not under -I)

Reads the "Battles" sheet: Scenario, Battle number, Battle id (hex), ..., Your frame (a frame name such as s1_f0471_redhead_hero..., whose
film frame number follows "_f"). Writes scenario,battle_id,frame for every row with a choice (default OUT: tools/builder/data/bprep_film_picks.csv,
which bprep_build.film_picks reads; the BPREP_FILM_PICKS environment variable names another file). Rows left empty keep the default."""
import os, re, sys, csv
from openpyxl import load_workbook

DEFAULT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'builder', 'data', 'bprep_film_picks.csv')


def export(sheet, out=DEFAULT):
    ws = load_workbook(sheet, read_only=True, data_only=True)['Battles']
    rows, head = [], None
    for r in ws.iter_rows(values_only=True):
        if head is None:
            head = [str(c or '').strip() for c in r]; continue
        d = dict(zip(head, r))
        pick = str(d.get('Your frame') or '').strip()
        if not pick: continue
        m = re.match(r'(s[123])_f(\d+)_', pick, re.I)
        if not m or m.group(1).upper() != str(d['Scenario']).strip().upper():
            sys.exit(f'{sheet}: "{pick}" for {d["Scenario"]} battle {d["Battle number"]} is not one of that scenario\'s frames')
        rows.append((m.group(1).upper(), int(str(d['Battle id (hex)']), 0), int(m.group(2))))
    with open(out, 'w', encoding='utf-8', newline='') as f:
        w = csv.writer(f, lineterminator='\n'); w.writerow(['scenario', 'battle_id', 'frame']); w.writerows(rows)
    return len(rows)


if __name__ == '__main__':
    if len(sys.argv) < 3 or sys.argv[1] != 'export': sys.exit(__doc__)
    print(export(sys.argv[2], *(sys.argv[3:4])), 'choice(s) written')
