@echo off
rem Nakłada nasze poprawki na biblioteki RT64 i N64ModernRuntime (z port\Zelda64Recomp\lib). Bezpieczne do wielokrotnego uruchamiania.
rem Wymaga git w PATH. Uruchom w glownym folderze repozytorium, po sklonowaniu Zelda64Recomp, przed budowaniem.
setlocal
cd /d "%~dp0"
where git >nul 2>nul || (echo Nie znaleziono git. & exit /b 1)
call :apply rt64 rt64.patch || exit /b 1
call :apply N64ModernRuntime N64ModernRuntime.patch || exit /b 1
call :apply N64ModernRuntime N64ModernRuntime_komunikaty.patch || exit /b 1
echo GOTOWE: poprawki RT64 i N64ModernRuntime nalozone.
exit /b 0
:apply
set "DIR=%CD%\port\Zelda64Recomp\lib\%~1"
set "P=%CD%\patches\%~2"
if not exist "%DIR%" (echo Brak %DIR% - sklonuj: cd port ^& git clone --recursive https://github.com/Zelda64Recomp/Zelda64Recomp & exit /b 1)
git -C "%DIR%" apply --reverse --check --ignore-whitespace "%P%" >nul 2>nul && (echo %~1: poprawki juz nalozone & exit /b 0)
git -C "%DIR%" apply --ignore-whitespace "%P%" || (echo %~1: nie udalo sie nalozyc poprawki ^(inna wersja biblioteki?^) & exit /b 1)
echo %~1: nalozono
exit /b 0
