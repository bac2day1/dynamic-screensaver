@echo off
setlocal
pushd "%~dp0"
if not defined VSCMD_VER (
  for /f "usebackq tokens=*" %%v in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VSROOT=%%v"
)
if not defined VSCMD_VER call "%VSROOT%\VC\Auxiliary\Build\vcvars64.bat" >nul
if not exist "..\..\work" mkdir "..\..\work"
cl /nologo /std:c++17 /O2 /MT /EHsc /W4 /utf-8 /Fo"..\..\work\Kairo.obj" /Fe"..\Kairo Junction.scr" main.cpp /link /SUBSYSTEM:WINDOWS /IMPLIB:"..\..\work\Kairo.lib" user32.lib gdi32.lib opengl32.lib
set "RESULT=%ERRORLEVEL%"
popd
exit /b %RESULT%
