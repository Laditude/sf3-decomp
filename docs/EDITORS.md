# The editors program

Since 10 Dec 2026 the editors are not a tab of the builder. They are their own program: the scene editor's local
server (`tools/editor/server.py`), which also serves the other editor pages. Since 16 Dec 2026 (the owner's Q2 A) they
are tabs of one window, with the game's tables (the data editor, `docs/DATA_EDITOR.md`).

## Start it
    python tools/editor/server.py --index

A console window stays open while the editors run (Ctrl+C or closing it stops them). The browser opens
`http://127.0.0.1:8723/editors`, the window: the tables (Items, Shops; the others are listed and come in the owner's
order) and the editors, each a tab:

| Editor | Address |
|---|---|
| Scenes (towns, battles, cutscenes) | `/` |
| Maps | `/maps` |
| Monsters (sets) | `/monsters` |
| Audio | `/audio` |
| Spell looks | `/looks` |
| Weapons (models) | `/weapons` |
| Campaign map | `/campaign` |

Each editor page also works on its own at its address and links to the others in its own header. If the editors are
already running (another window) the same command just opens the page. Options: `--port N` (default 8723),
`--work FOLDER`, `--no-browser`. Without `--index` the browser opens the scene editor, as before.

See also `docs/DATA_EDITOR.md`, `docs/SCENE_EDITOR.md` and `docs/AUDIO_EDITOR.md`.
