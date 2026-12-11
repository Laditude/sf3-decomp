@echo off
rem SF3Sync builder: starts the local server and opens http://localhost:8730 (docs/BUILDER_GUIDE.md).
rem Keep the window open while you use the builder; closing it stops the builder.
rem The one app (11 Dec 2026): when SF3PC sits beside this checkout (..\..\SF3PC\tools\installer\pcapp), its PC side is
rem attached (SF3PC_INSTALLER), so the PC card, the Install and Profiles tabs and Launch are in this same window.
title SF3Sync builder
if not defined SF3PC_INSTALLER if exist "%~dp0..\..\SF3PC\tools\installer\pcapp\__init__.py" set "SF3PC_INSTALLER=%~dp0..\..\SF3PC\tools\installer"
python "%~dp0tools\builder\server.py" %*
if errorlevel 1 pause
