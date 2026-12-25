@echo off
rem Pelna, czysta kompilacja od zera: silnik + launcher (clang-cl, --clean-first) i modul gry (llvm-mingw).
rem Uzycie (z folderu port\Wipeout64Recomp):  build_clean.bat [--recomp]
rem   --recomp  przed budowa uruchamia w WSL recomp.sh (N64Recomp -> RecompiledFuncs); bez tego uzywa istniejacego RecompiledFuncs.
rem Zamknij gre i launcher przed uruchomieniem. Log: build_clean_log.txt (ostrzezenia: build_clean_warnings.txt).
setlocal EnableDelayedExpansion
cd /d "%~dp0"
set "LOG=%CD%\build_clean_log.txt"
set "WARN=%CD%\build_clean_warnings.txt"
if exist "%LOG%" del "%LOG%"
if exist "%WARN%" del "%WARN%"

tasklist /fi "imagename eq Wipeout64Recompiled.exe" 2>nul | find /i "Wipeout64Recompiled.exe" >nul && (echo Zamknij gre Wipeout64Recompiled.exe i uruchom ponownie. & exit /b 1)
tasklist /fi "imagename eq Wipeout64Launcher.exe" 2>nul | find /i "Wipeout64Launcher.exe" >nul && (echo Zamknij launcher Wipeout64Launcher.exe i uruchom ponownie. & exit /b 1)

set "T0=%TIME%"
if /i "%1"=="--recomp" (
  echo [0/4] Rekompilacja N64Recomp w WSL...
  wsl --cd "%CD%\..\.." bash recomp.sh || (echo BLAD: recomp.sh & exit /b 1)
)
if not exist "..\..\RecompiledFuncs\funcs_0.c" (
  echo BRAK RecompiledFuncs - uruchom z opcja --recomp albo najpierw bash recomp.sh w WSL.
  exit /b 1
)

set "VSW=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%VSW%" (echo Nie znaleziono vswhere - zainstaluj Visual Studio Build Tools. & exit /b 1)
for /f "usebackq delims=" %%i in (`"%VSW%" -latest -products * -property installationPath`) do set "VSDIR=%%i"
if "%VSDIR%"=="" (echo Nie znaleziono Visual Studio / Build Tools. & exit /b 1)
call "%VSDIR%\VC\Auxiliary\Build\vcvars64.bat" >nul || exit /b 1
set "PATH=%PATH%;%ProgramFiles%\LLVM\bin;%VSDIR%\VC\Tools\Llvm\x64\bin"
where clang-cl >nul 2>nul || (echo Nie znaleziono clang-cl: winget install LLVM.LLVM & exit /b 1)
where ninja >nul 2>nul || (echo Nie znaleziono ninja: winget install Ninja-build.Ninja & exit /b 1)

echo [1/4] Konfiguracja CMake...
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_C_COMPILER=clang-cl -DCMAKE_CXX_COMPILER=clang-cl >> "%LOG%" 2>&1 || goto fail

echo [2/4] Czysta budowa silnika i launchera (to potrwa kilka minut)...
if exist build\Wipeout64Recompiled.exe del build\Wipeout64Recompiled.exe
if exist build\Wipeout64Launcher.exe del build\Wipeout64Launcher.exe
cmake --build build --clean-first --target Wipeout64Recompiled Wipeout64Launcher >> "%LOG%" 2>&1
if not exist build\Wipeout64Recompiled.exe goto fail
if not exist build\Wipeout64Launcher.exe goto fail

echo [3/4] Czysta budowa modulu gry (llvm-mingw)...
if exist build_module rmdir /s /q build_module
if exist build\wipeout64_game.dll del build\wipeout64_game.dll
call build_module_mingw.bat --keep-tools >> "%LOG%" 2>&1
if not exist build\wipeout64_game.dll goto fail

echo [4/4] Podsumowanie ostrzezen...
powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0build_warnings.ps1" -Log "%LOG%" -Out "%WARN%"
set /a NW=0
for /f %%a in ('findstr /c:"warning:" "%LOG%" ^| find /c /v ""') do set NW=%%a
set /a NE=0
for /f %%a in ('findstr /c:"error:" "%LOG%" ^| find /c /v ""') do set NE=%%a
echo.
echo GOTOWE. Start: %T0%  Koniec: %TIME%
echo Ostrzezen: %NW%   Bledow: %NE%
echo Log: %LOG%
echo Ostrzezenia: %WARN%
echo Silnik:   %CD%\build\Wipeout64Recompiled.exe
echo Launcher: %CD%\build\Wipeout64Launcher.exe
echo Modul:    %CD%\build\wipeout64_game.dll
endlocal
exit /b 0

:fail
echo.
echo BUDOWA NIE POWIODLA SIE. Szczegoly: %LOG%
findstr /c:"error" "%LOG%" | more
endlocal
exit /b 1
