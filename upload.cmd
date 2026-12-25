@echo off
setlocal
cd /d "%~dp0"
if "%~1"=="" (
  echo Usage: upload.cmd COM5
  exit /b 1
)
sdk\make.exe upload "PORT=%~1"
exit /b %errorlevel%
