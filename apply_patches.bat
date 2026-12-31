@echo off
rem Nakłada nasze poprawki na biblioteki RT64 i N64ModernRuntime (z port\Zelda64Recomp\lib). Bezpieczne do wielokrotnego uruchamiania.
rem Wymaga git w PATH. Uruchom w glownym folderze repozytorium, po sklonowaniu Zelda64Recomp, przed budowaniem.
setlocal
cd /d "%~dp0"
where git >nul 2>nul || (echo Nie znaleziono git. & exit /b 1)
rem okna graczy na caly ekran: rt64_hud_okna.patch nakladany po rt64.patch (ten sam plik), gdy jest nalozony, rt64.patch pomijamy
git -C "%CD%\port\Zelda64Recomp\lib\rt64" apply --reverse --check --ignore-whitespace "%CD%\patches\rt64_hud_okna.patch" >nul 2>nul && (echo rt64: poprawki juz nalozone) || (call :apply rt64 rt64.patch && call :apply rt64 rt64_hud_okna.patch) || exit /b 1
rem kolejne poprawki dotykaja tych samych plikow, gdy ostatnia (fps) jest nalozona, wczesniejsze pomijamy
git -C "%CD%\port\Zelda64Recomp\lib\N64ModernRuntime" apply --reverse --check --ignore-whitespace "%CD%\patches\N64ModernRuntime_fps.patch" >nul 2>nul && (echo N64ModernRuntime: poprawki juz nalozone) || (call :apply N64ModernRuntime N64ModernRuntime.patch && call :apply N64ModernRuntime N64ModernRuntime_komunikaty.patch && call :apply N64ModernRuntime N64ModernRuntime_fps.patch) || exit /b 1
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
