@echo off
setlocal
cd /d "%~dp0"
sdk\make.exe all
exit /b %errorlevel%
