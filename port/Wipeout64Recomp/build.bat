@echo off
rem Budowa Wipeout64Recompiled (Windows). Uruchom z folderu port\Wipeout64Recomp:  build.bat
setlocal
set "VSW=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%VSW%" (
  echo Nie znaleziono vswhere - zainstaluj Visual Studio Build Tools z pakietem "Programowanie aplikacji klasycznych w C++".
  exit /b 1
)
for /f "usebackq delims=" %%i in (`"%VSW%" -latest -products * -property installationPath`) do set "VSDIR=%%i"
if "%VSDIR%"=="" (
  echo Nie znaleziono instalacji Visual Studio / Build Tools.
  exit /b 1
)
call "%VSDIR%\VC\Auxiliary\Build\vcvars64.bat" || exit /b 1
rem clang-cl: z LLVM (winget install LLVM.LLVM) albo z komponentu VS "Narzedzia C++ Clang dla Windows"
set "PATH=%PATH%;%ProgramFiles%\LLVM\bin;%VSDIR%\VC\Tools\Llvm\x64\bin"
where clang-cl >nul 2>nul || (
  echo Nie znaleziono clang-cl. Zainstaluj:  winget install LLVM.LLVM
  exit /b 1
)
where ninja >nul 2>nul || (
  echo Nie znaleziono ninja. Zainstaluj:  winget install Ninja-build.Ninja
  exit /b 1
)
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_C_COMPILER=clang-cl -DCMAKE_CXX_COMPILER=clang-cl || exit /b 1
if exist build_log.txt del build_log.txt
if exist build\Wipeout64Recompiled.exe del build\Wipeout64Recompiled.exe
rem -k 0 = nie zatrzymuj sie na pierwszym bledzie (zobaczymy wszystkie bledy naraz)
cmake --build build -- -k 0 2>&1 | powershell -NoProfile -Command "$input | ForEach-Object { $_; Add-Content -Encoding UTF8 -Path build_log.txt -Value $_ }"
echo.
if exist build\Wipeout64Recompiled.exe (
  echo GOTOWE. Program: %CD%\build\Wipeout64Recompiled.exe
) else (
  echo BUDOWA NIE POWIODLA SIE - brak build\Wipeout64Recompiled.exe. Log: %CD%\build_log.txt
)
endlocal
