# Overrides

The project's own game data: changes to the values the player's discs give, and new entries (characters, classes,
enemy variations, items). One CSV per merged table, the same columns as `Work/data/merged/<table>.csv`'s stored
columns, plus `based_on` and `note`. `tools/data/merge.py` applies them on top of the tables `tools/data/extract.py`
reads from the discs, and checks ids and values.

- A row whose key exists: its filled cells change that entry.
- A row with a new key: a new entry, from its `based_on` entry plus its filled cells.
- `tools/data/roster_import.py` writes the roster sheet's characters here; `tools/data/diff_overrides.py` writes the
  edits made in a copy of the merged tables.

No values copied from the discs belong here: only the project's. Full description: `docs/DATA_TABLES.md` §6-§8.
