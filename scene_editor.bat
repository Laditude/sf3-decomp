@echo off
rem SF3Sync scene editor: starts the local server and opens http://localhost:8723 (docs/SCENE_EDITOR.md).
rem Keep the window open while you use the editor; closing it stops the editor.
title SF3Sync scene editor
python "%~dp0tools\editor\server.py" %*
if errorlevel 1 pause
