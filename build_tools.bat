@echo off
rem Buduje N64Recomp.exe i RSPRecomp.exe ze zrodel i kopiuje je do tools\ (nie trzeba ich pobierac osobno).
rem Zrodla: port\Zelda64Recomp\lib\N64ModernRuntime\N64Recomp (podmodul po "git clone --recursive Zelda64Recomp").
rem Uzycie (z glownego folderu repozytorium):  build_tools.bat
setlocal
cd /d "%~dp0"
set "SRC=%CD%\port\Zelda64Recomp\lib\N64ModernRuntime\N64Recomp"
if not exist "%SRC%\CMakeLists.txt" (
  echo Brak %SRC%
  echo Sklonuj biblioteki:  cd port ^& git clone --recursive https://github.com/Zelda64Recomp/Zelda64Recomp
  exit /b 1
)
set "VSW=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%VSW%" (echo Nie znaleziono vswhere - zainstaluj Visual Studio Build Tools z pakietem "Programowanie aplikacji klasycznych w C++". & exit /b 1)
for /f "usebackq delims=" %%i in (`"%VSW%" -latest -products * -property installationPath`) do set "VSDIR=%%i"
if "%VSDIR%"=="" (echo Nie znaleziono Visual Studio / Build Tools. & exit /b 1)
call "%VSDIR%\VC\Auxiliary\Build\vcvars64.bat" >nul || exit /b 1
where cmake >nul 2>nul || (echo Nie znaleziono cmake - zainstaluj skladnik CMake w Visual Studio Installer albo: winget install Kitware.CMake & exit /b 1)
where ninja >nul 2>nul || (echo Nie znaleziono ninja: winget install Ninja-build.Ninja & exit /b 1)
echo [1/3] Konfiguracja CMake...
cmake -S "%SRC%" -B "%CD%\build_tools" -G Ninja -DCMAKE_BUILD_TYPE=Release || (echo Konfiguracja nie powiodla sie. Jesli brakuje lib\rabbitizer, wykonaj: git -C port\Zelda64Recomp submodule update --init --recursive & exit /b 1)
echo [2/3] Budowa N64Recomp i RSPRecomp...
cmake --build "%CD%\build_tools" --target N64RecompCLI RSPRecomp || exit /b 1
echo [3/3] Kopiowanie do tools\...
if not exist tools mkdir tools
copy /y "%CD%\build_tools\N64Recomp.exe" tools\ >nul || exit /b 1
copy /y "%CD%\build_tools\RSPRecomp.exe" tools\ >nul || exit /b 1
echo GOTOWE: tools\N64Recomp.exe, tools\RSPRecomp.exe
