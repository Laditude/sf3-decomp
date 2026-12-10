# The editors program

Since 10 Dec 2026 the editors are not a tab of the builder. They are their own program: the scene editor's local
server (`tools/editor/server.py`), which also serves the other editor pages.

## Start it
    python tools/editor/server.py --index

A console window stays open while the editors run (Ctrl+C or closing it stops them). The browser opens
`http://127.0.0.1:8723/editors`, a page listing every editor:

| Editor | Address |
|---|---|
| Scenes (towns, battles, cutscenes) | `/` |
| Audio | `/audio` |
| Campaign map | `/campaign` |
| Maps | `/maps` |
| Monsters | `/monsters` |
| Spell looks | `/looks` |
| Weapons (models) | `/weapons` |

Each editor page links to the others in its own header. If the editors are already running (another window) the same
command just opens the page. Options: `--port N` (default 8723), `--work FOLDER`, `--no-browser`. Without `--index` the
browser opens the scene editor, as before.

See also `docs/SCENE_EDITOR.md` and `docs/AUDIO_EDITOR.md`.
