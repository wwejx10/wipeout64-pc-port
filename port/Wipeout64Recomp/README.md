# Wipeout 64 Recompiled - szkielet portu na PC

Port oparty o statyczna rekompilacje (N64Recomp) + N64ModernRuntime + RT64.
Kod gry (`../../RecompiledFuncs`) jest generowany z Twojego ROM-u skryptem `bash recomp.sh` (WSL).
Nie commituj ROM-u ani `RecompiledFuncs/` (pochodne gry); `.gitignore` w katalogu glownym dopuszcza tylko nasz kod.

## Co jest w srodku
- `src/main.cpp` - okno SDL2, wejscie (klawiatura + pad), dzwiek, rejestracja gry (`GameEntry`) i start runtime'u.
- `src/render_context.*` - kontekst RT64 (uproszczona kopia z Zelda64Recomp, bez paczek tekstur).
- `src/register_overlays.cpp` - rejestracja sekcji kodu z `recomp_overlays.inl`.
- `src/libultra_stubs.cpp` - funkcje libultra, ktorych runtime nie ma (Controller Pak = brak, wewnetrzne funkcje watkow/VI).
- `CMakeLists.txt`, `build.bat` - budowa na Windows (Ninja + clang-cl).

## Przed budowa
W WSL, w folderze projektu, odswiez wygenerowany kod (skrypt kasuje stare pliki `funcs_*.c`):
```
cd /sciezka/do/repozytorium   # w WSL, np. /mnt/c/...
bash recomp.sh
# (po zmianie symbol_addrs.txt: bash recomp.sh --elf - przebuduje ELF i liste funkcji wipeout64.syms.toml)
```

## Budowa (Windows)
Wymagane: Visual Studio Build Tools (C++), CMake, Ninja, LLVM (clang-cl).
```
winget install LLVM.LLVM Ninja-build.Ninja
```
Potem w PowerShellu:
```
cd <repozytorium>\port\Wipeout64Recomp
.\build.bat
```
Wynik: `build\Wipeout64Recompiled.exe`. Pierwsza kompilacja trwa dlugo (RT64 + 13 MB kodu C).

## Uruchomienie
```
build\Wipeout64Recompiled.exe "C:\sciezka\do\baserom.z64"
```
Bez argumentu program szuka `baserom.z64` w biezacym folderze. ROM jest sprawdzany hashem (XXH3) i kopiowany do `w64_data\`.

## Sterowanie (klawiatura)
Strzalki = galka, Z = A, X = B, Spacja = Z, Q/E = L/R, Enter = Start, I/J/K/L = przyciski C, W/A/S/D = krzyzak, F11 = pelny ekran.
Pad: lewa galka, A, X(=B), LT/RT = Z, LB/RB, Start, prawa galka = C, krzyzak.

## Znane ryzyka
- L3DEX 1.21 (mikrokod grafiki) jest w RT64 oznaczony jako "Unknown" - grafika moze wymagac poprawek.
- Tryb obrazu (`osViSetMode`) nie zostal znaleziony w kodzie gry.
- Zapis na Controller Pak nie jest obslugiwany (runtime ma tylko EEPROM/SRAM/Flash).

## Pliki obok exe
`w64_config.ini`, `w64_launcher.ini` (launcher + kody), `wipeout64_pak.bin`; `crash_log.txt` / `hang_log.txt` tylko po awarii. Pelna budowa: `.\build_clean.bat --recomp`.
