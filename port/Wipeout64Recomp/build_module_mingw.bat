@echo off
rem Buduje TYLKO modul gry (wipeout64_game.dll) bez Visual Studio.
rem Pobiera tymczasowo llvm-mingw, CMake i Ninja do %TEMP%\w64tools, a po budowie usuwa ten folder.
rem Wymaga wczesniejszej rekompilacji (folder RecompiledFuncs) i internetu przy pierwszym uzyciu.
setlocal
cd /d "%~dp0"
set T=%TEMP%\w64tools
set OUT=%~dp0build_module
if not exist "%T%" mkdir "%T%"
if not exist "%T%\llvm-mingw-20241030-ucrt-x86_64\bin\clang.exe" (
  echo Pobieranie llvm-mingw...
  powershell -NoProfile -Command "$ProgressPreference='SilentlyContinue'; Invoke-WebRequest https://github.com/mstorsjo/llvm-mingw/releases/download/20241030/llvm-mingw-20241030-ucrt-x86_64.zip -OutFile '%T%\llvm.zip'; Expand-Archive '%T%\llvm.zip' '%T%' -Force" || goto fail
)
if not exist "%T%\cmake-3.30.5-windows-x86_64\bin\cmake.exe" (
  echo Pobieranie CMake...
  powershell -NoProfile -Command "$ProgressPreference='SilentlyContinue'; Invoke-WebRequest https://github.com/Kitware/CMake/releases/download/v3.30.5/cmake-3.30.5-windows-x86_64.zip -OutFile '%T%\cmake.zip'; Expand-Archive '%T%\cmake.zip' '%T%' -Force" || goto fail
)
if not exist "%T%\ninja.exe" (
  echo Pobieranie Ninja...
  powershell -NoProfile -Command "$ProgressPreference='SilentlyContinue'; Invoke-WebRequest https://github.com/ninja-build/ninja/releases/download/v1.12.1/ninja-win.zip -OutFile '%T%\ninja.zip'; Expand-Archive '%T%\ninja.zip' '%T%' -Force" || goto fail
)
set PATH=%T%\llvm-mingw-20241030-ucrt-x86_64\bin;%T%\cmake-3.30.5-windows-x86_64\bin;%T%;%PATH%
cmake -S module -B "%OUT%" -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_C_COMPILER=clang -DCMAKE_CXX_COMPILER=clang++ || goto fail
cmake --build "%OUT%" || goto fail
if not exist build mkdir build
copy /y "%OUT%\wipeout64_game.dll" build\wipeout64_game.dll || goto fail
echo Gotowe: build\wipeout64_game.dll
if /i not "%1"=="--keep-tools" rmdir /s /q "%T%"
exit /b 0
:fail
echo BLAD budowy modulu.
exit /b 1
