@echo off
setlocal
cd /d "%~dp0"
if defined VCToolsInstallDir goto ready
for /f "usebackq tokens=*" %%i in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "MSVS=%%i"
if not defined MSVS exit /b 1
call "%MSVS%\VC\Auxiliary\Build\vcvars64.bat" >nul
if errorlevel 1 exit /b 1
:ready
set "OUT=..\..\out\hardware"
if not exist "%OUT%" mkdir "%OUT%"
cl /nologo /std:c++20 /O2 /EHsc /fp:fast /openmp /W4 /wd4244 /wd4267 /wd4100 /Fe:"%OUT%\render.exe" /Fo:"%OUT%\render.obj" render.cpp
exit /b %errorlevel%
