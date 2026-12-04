# data/skills: the skill tree's data

Made by `tools/data/skill_tree_import.py` from the owner's skill tree workbook (`Work/incoming/skill_tree_<date>/*.xlsx`,
the owner's source: never committed). Do not edit these CSVs by hand: the next import overwrites them (it prints a diff
of what it replaces). Change the workbook and import again. Spec: skill tree spec v2, 9.1 (phase 1).

| File | Rows | What |
|---|---|---|
| `steps.csv` | 15 | slot 0-14 (trees 1-5 x steps 1-3; step n = promotion tier n), the sheet column (C ... Q), the menu icon still, `kind` (levelled / choice / by_options = levelled with one option, choice with more) and `kind_source` (`owner` from a "Kind" row in the workbook, `proposal` = spec v1's proposal until the owner says) |
| `effects.csv` | one an effect | id, column, hook (the engine code it will reach, spec v2 9.4), kind, `values` (levels 1-4 as a/b/c/d; `values2` a second set), unit, `value_source` (rates row, glossary, cell text, `engine` = the game's own friendship values, `spell_levels`), gem (`light_grey` for levelled, `per_option` for choices) |
| `characters.csv` | one a character | keyed by `ref`, the roster sheet's own numbering (its column A "Ref"); `max_tier` from the class line; `reset_skills` (the column holding Reset Skills, if any); per column: `kind`, `effect` (`none` = the sheet's "-", blank = no step), `arg` (element, spell, weapon type, qualifier), `options` (`option:gem colour;...`, SS7's colours) |
| `text.csv` | one an effect | `name` (at most 16 characters) and `description` (at most two lines of the description bar) for the SKILL tab, blank until the owner writes them; `sheet_text` / `sheet_variants` = the workbook's own words |

Import and check:

    python tools/data/skill_tree_import.py [WORKBOOK.xlsx]      # newest Work/incoming/skill_tree_* by default; --dry-run
    python tools/data/skill_tree_check.py                       # the check alone; report in Work/data

Plain `python`, not `python -I` (openpyxl lives in the user's site-packages). The check's report
(`Work/data/skill_tree_check_report.txt`) lists the counts, the errors, what the workbook still has to fill and, per
character, the steps left blank. No engine code reads these files yet (phase 2 generates `skill_tree_gen.h` from them).
