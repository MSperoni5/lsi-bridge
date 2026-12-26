@echo off
setlocal
set "VS="
for /f "usebackq delims=" %%i in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VS=%%i"
if not defined VS (
	echo Visual Studio with the C++ tools was not found: see README.md
	exit /b 1
)
call "%VS%\VC\Auxiliary\Build\vcvars64.bat" >nul || exit /b 1
cd /d "%~dp0" || exit /b 1
cl /nologo /W4 /O2 /MT /LD /Brepro /D_CRT_SECURE_NO_WARNINGS lsi-bridge.c /Fe:lsi-bridge.dll /link /Brepro bcrypt.lib user32.lib || exit /b 1
