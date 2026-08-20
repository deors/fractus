@echo off
cd /d "%~dp0"
start "Fractus - DOSBox-X" "%~dp0DOSBox-X\mingw-build\mingw\dosbox-x.exe" -conf "%~dp0FRACTUS.CONF"
