@echo off
rem SF3Sync builder: starts the local server and opens http://localhost:8730 (docs/BUILDER_GUIDE.md).
rem Keep the window open while you use the builder; closing it stops the builder.
title SF3Sync builder
python "%~dp0tools\builder\server.py" %*
if errorlevel 1 pause
