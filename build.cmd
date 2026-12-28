@echo off
setlocal
cd /d "%~dp0"
if not defined VH set "VH=%LOCALAPPDATA%\AmericasLauncher\sources\vicehook"
if not exist "%VH%\menu\spawnlist.h" (
 echo Set VH to the ViceHook source root.
 exit /b 1
)
if not defined VSCMD_VER (
 for /f "usebackq tokens=*" %%i in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do call "%%i\Common7\Tools\VsDevCmd.bat" -arch=x64
)
if not defined KEROSENE set "KEROSENE=%VH%\..\kerosene"
if not exist "%KEROSENE%\src\metaped.cpp" (
 echo Set KEROSENE to the Kerosene source root.
 exit /b 1
)
if not exist build mkdir build
lib /nologo /def:src\ViceHook.def /machine:x64 /out:build\ViceHook.lib || exit /b 1
cl /nologo /std:c++17 /O2 /MT /EHsc /LD /I"%VH%\sdk\inc" /I"%VH%\menu" /I"%KEROSENE%\src" /utf-8 /bigobj src\RollClub.cpp /Fobuild\RollClub.obj build\ViceHook.lib user32.lib /link /OUT:build\RollClub.asi || exit /b 1
for %%i in (test paint_test parking_test hud_test flight_test dialogue_test use_test air_test belt_test jet_test mount_test) do (
 cl /nologo /std:c++17 /MT /EHsc /I"%VH%\menu" tests\%%i.cpp /Fobuild\%%i.obj /Febuild\%%i.exe || exit /b 1
 build\%%i.exe || exit /b 1
)
dumpbin /imports build\RollClub.asi > build\imports.txt
echo Release build and tests passed.
