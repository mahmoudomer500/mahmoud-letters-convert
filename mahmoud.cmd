@echo off
rem mahmoud - control YoussefKey converter from the shell
powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0mahmoud.ps1" %*
exit /b %ERRORLEVEL%