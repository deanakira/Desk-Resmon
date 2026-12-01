@echo off
setlocal
cd /d "%~dp0"
if /i "%~1"=="--show" goto show
if not exist "build\main.exe" (
    echo Run .\build.cmd first.
    exit /b 1
)
powershell.exe -NoProfile -Command "Start-Process -FilePath $env:ComSpec -WorkingDirectory (Get-Location).Path -ArgumentList '/d /c run.cmd --show' -Verb RunAs -ErrorAction Stop"
exit /b %errorlevel%

:show
".\build\main.exe"
set "result=%errorlevel%"
if not "%result%"=="0" echo Desk-Resmon exited with code %result%.
pause
exit /b %result%
