@echo off
rem SF3 randomizer character importer: lists the files a new character needs and keeps their paths
rem (docs/RANDOMIZER.md). Optional argument: a character.json to open.
title SF3 randomizer character importer
python "%~dp0tools\randomizer\importer.py" %*
if errorlevel 1 pause
