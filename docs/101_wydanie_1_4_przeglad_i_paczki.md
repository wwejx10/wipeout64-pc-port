# 101. Wydanie v1.4: przegląd kodu, paczki, ustalenia z porządkowania

Status: 2026-12-31. Legenda: [V] sprawdzone (kod, test, polecenie), [C] tylko test w chmurze (Linux, bez prawdziwego GPU i padów), [N] nie testowane, [?] nieustalone.

## 1. Przegląd kodu przed wydaniem [V]
- Kompilacja z ostrzeżeniami (`clang++ -Wall -Wextra`, flagi z `ninja -t commands`, tylko składnia) dla `main.cpp`, `render_context.cpp`, `game_loader.cpp`, `libultra_stubs.cpp`, `launcher.cpp`: jedyne ostrzeżenia to nieużywane funkcje – `w64_mid` (martwa po refaktorze `w64_lerp32`) i atrapa `GetTickCount64` w `main.cpp` (blok Linux, brak wywołań). Obie usunięte.
- `w64_vi_cur` (częstotliwość wątku VI): zapisywana przez wątek gry, czytana przez wątek audio (`w64_audio_gate`) jako zwykły `unsigned` – wyścig danych (niegroźny w praktyce, ale formalnie niezdefiniowany). Zmieniona na `std::atomic<unsigned>`.
- Rozciąganie przyciemnienia pauzy (patch RT64, gałąź dla sprite 64x52 ≥ 560x400 ćwiartek) dostało **warunek**: działa tylko, gdy w ostatnich 300 ms hak HUD-u gry wołał `w64_cheat(104)` (znacznik `w64_hud_mp_ms`). Bez tego identyczny sprite poza wyścigiem wieloosobowym (menu) mógłby zostać rozciągnięty. Test w chmurze: 4P w pauzie – przyciemnienie nadal obejmuje wszystkie okna [C].
- Z launchera usunięto komentarz TODO o minimalnym rozmiarze okna (rozmiary okien launchera i gry bez zmian – decyzja użytkownika).
- Opisy opcji w launcherze: usunięty osierocony wpis tłumaczenia opcji „Okna graczy na cały ekran” (opcja usunięta w v1.4, funkcja jest stała).

- Setup launchera zapisuje **pełny log** do `setup_log.txt` w folderze projektu (nadpisywany przy każdym setupie; okno pokazuje tylko końcówkę, a bufor w pamięci jest przycinany do 300 tys. znaków). Test [C]: `Wipeout64Launcher --wizard-cli <rom> --no-build` tworzy plik z nagłówkiem, krokami RSP/N64Recomp i wpisem końcowym.
- Błąd `ninja: manifest build.ninja still dirty after 100 tries` przy setupie na Windows wywołały daty plików w zipie ustawione w przyszłość (czas rozpakowania był wcześniejszy niż znacznik zipa). Paczki mają teraz datę 2026-12-30 22:00; przy składaniu paczek nie wolno ustawiać daty późniejszej niż chwila rozpakowania.

## 2. Ustalenia z porządkowania repozytorium [V]
- `wipeout64.toml` w repozytorium (`_export`) był **nieaktualny** (32 511 B, bez haków `w64_sched_wait` i kilku innych); aktualny, wygenerowany z `gen_toml.py`, ma 36 102 B. Zaktualizowany. Plik jest GENEROWANY – po każdej zmianie `gen_toml.py` trzeba go odświeżyć (`python3 gen_toml.py` w katalogu głównym) i zatwierdzić razem ze zmianą.
- Dokumenty 85–88 i 90–92 istniały tylko w drzewie `_export` (w katalogu roboczym ich brakowało); skopiowane. Rozjazd treści: `docs/04_funkcje.md` (nowszy w katalogu roboczym, wiersz `800721A0`) i `docs/14_cheaty_launcher_kamera.md` (nowszy w `_export`: challenge, autoload) – scalone. Numer 98 nie jest używany.
- Paczka v1.3 miała w `README.txt` linię „Wersja / version 1.2.3” (pomyłka przy składaniu); w v1.4 poprawiona. Nagłówek `ultramodern.hpp` w paczce v1.3 nie miał `set_vi_rate` (moduł gry go nie używa, więc bez skutku); w v1.4 jest aktualny.
- Konwencja końców linii: dokumenty w katalogu roboczym CRLF, w `_export` LF (zgodnie z `.gitattributes` i HEAD); źródła, `.patch`, `README`, `*.toml` LF; `apply_patches.bat` CRLF.

## 3. Patche RT64 i N64ModernRuntime [V]
- `patches/rt64_hud_okna.patch` jest **jednym** scalonym patchem (stan: `rt64.patch` użytkownika + wszystkie zmiany okien graczy); nakłada się na plik po `rt64.patch`. `apply_patches.*` wykrywa już nałożony patch przez `git apply --reverse --check --ignore-whitespace`; ponieważ `rt64_hud_okna.patch` zmienia ten sam plik co `rt64.patch`, `rt64.patch` jest pomijany, gdy patch okien jest już nałożony.
- Łańcuch N64ModernRuntime (`N64ModernRuntime.patch` → `_komunikaty` → `_fps`): przy ponownym uruchomieniu wszystkie trzy są pomijane, gdy nałożony jest ostatni (`_fps`). Wcześniej wypisywało to nieszkodliwe błędy.
- Patch okien w wersji końcowej sprawdzony: nałożenie na plik użytkownika sprzed zmian daje plik zgodny z kopią chmurową, `--reverse --check` na pliku po zmianie przechodzi.

## 4. Składanie paczek wydania
**Linux (w chmurze) [V]:** wzorzec = paczka poprzedniej wersji (układ katalogów), z podmianą: `Wipeout64Launcher` i `Wipeout64Recompiled` (czysta budowa, bez haków testowych – `strings` nie znajduje `bot_script`/`W64_HEADLESS`), `wipeout64.toml` (świeżo z `gen_toml.py`, bez zestawu testowego 4P), źródła modułu gry (`port/Wipeout64Recomp/module/*`, `src/w64_config.h`, `src/w64_game_api.h`, …), `ultramodern.hpp`, `README.txt` (blok „NOWOSCI v1.4” przed starszymi). `tools/N64Recomp`, `tools/RSPRecomp`, `wipeout64.syms.toml` bez zmian. Paczka nie zawiera ROM-u, `RecompiledFuncs`, `asp_text.bin`, `aspMain.cpp`, `.so`.
Test paczki [C]: rozpakowanie do czystego katalogu + ROM → `RSPRecomp` → `N64Recomp wipeout64.toml` (982 funkcje) → `fix_generated` → `build_module_linux.sh` (bez błędów) → `./Wipeout64Recompiled baserom.z64`: gra startuje i pokazuje tryb demo, brak `crash_log.txt`.
**Windows (po stronie użytkownika + składanie w chmurze):** `apply_patches.bat`, `build_clean.bat --recomp` w `port\Wipeout64Recomp`; potem pliki z `port\Wipeout64Recomp\build\` (`Wipeout64Launcher.exe`, `Wipeout64Recompiled.exe`) są podmieniane w układzie paczki v1.3 (te same DLL: `SDL2.dll`, `dxil.dll`, `dxcompiler.dll`), z `wipeout64.toml` jak wyżej i `README.txt`.

## 5. Nie testowane [N]
Steam Deck; układ 2 graczy „obok siebie”; ikona broni w oknach 2–4P (wyśrodkowana wg zrzutów użytkownika, w chmurze niewidoczna); działanie paczki na Windows (składana z plików zbudowanych przez użytkownika).
