@echo off
setlocal
cd /d "%~dp0"
for /f "usebackq delims=" %%i in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products * -requires Microsoft.VisualStudio.Component.VC.CLI.Support -property installationPath`) do set "VSROOT=%%i"
if not defined VSROOT exit /b 1
call "%VSROOT%\Common7\Tools\VsDevCmd.bat" -arch=x64 -no_logo || exit /b 1
msbuild SensorDependencies.csproj /restore /nologo /verbosity:minimal || exit /b 1
cl /nologo /clr /EHa /MD /AIbuild /Fobuild\main.obj /Febuild\main.exe main.cpp /link /MANIFEST:EMBED /MANIFESTUAC:"level='requireAdministrator' uiAccess='false'"
exit /b %errorlevel%
