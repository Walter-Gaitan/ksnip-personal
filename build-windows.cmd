@echo off
rem Builds ksnip (Release) together with its kImageAnnotator and kColorPicker submodules
rem and packages a portable app in .\app
rem Needs: Visual Studio 2022 Build Tools (C++), Qt 5.15.2 msvc2019_64 in C:\Qt, cmake + ninja (pip)
rem First time: git submodule update --init
setlocal
set ROOT=%~dp0
set ROOT=%ROOT:~0,-1%
if not defined QTDIR set QTDIR=C:\Qt\5.15.2\msvc2019_64
set PYSCRIPTS=%APPDATA%\Python\Python314\Scripts

for /f "usebackq tokens=*" %%i in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products * -property installationPath`) do set VSDIR=%%i
call "%VSDIR%\VC\Auxiliary\Build\vcvars64.bat" >nul || goto :fail

set PATH=%PYSCRIPTS%;%QTDIR%\bin;%PATH%
set CMAKE_PREFIX_PATH=%QTDIR%

if not exist "%ROOT%\libraries\kImageAnnotator\CMakeLists.txt" git -C "%ROOT%" submodule update --init || goto :fail

cmake -S "%ROOT%" -B "%ROOT%\build" -G Ninja -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTS=OFF -DBUILD_WITH_QT6=OFF ^
  -DUSE_SUBMODULE_KCOLORPICKER=ON -DUSE_SUBMODULE_KIMAGEANNOTATOR=ON || goto :fail
cmake --build "%ROOT%\build" || goto :fail

echo === package to .\app ===
if not exist "%ROOT%\app" mkdir "%ROOT%\app"
copy /y /b "%ROOT%\build\src\ksnip.exe" "%ROOT%\app\ksnip.exe" >nul || goto :fail
windeployqt --no-opengl-sw --no-system-d3d-compiler --no-compiler-runtime --release "%ROOT%\app\ksnip.exe" >nul || goto :fail
rem bundle the C++ runtime so the folder runs on PCs without it installed (portable)
for /d %%r in ("%VSDIR%\VC\Redist\MSVC\*") do if exist "%%r\x64\Microsoft.VC143.CRT" copy /y "%%r\x64\Microsoft.VC143.CRT\*.dll" "%ROOT%\app\" >nul
echo.
echo Done: %ROOT%\app\ksnip.exe
exit /b 0

:fail
echo BUILD FAILED
exit /b 1
