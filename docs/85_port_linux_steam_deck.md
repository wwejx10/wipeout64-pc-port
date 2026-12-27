# 85. Port na Linuksa i Steam Decka

Legenda: [V] = sprawdzone (kod lub uruchomienie, opis niżej), [I] = wniosek, [?] = nieustalone, [N] = nietestowane, [Z] = wiedza zewnętrzna.
Dotyczy tylko warstwy portu (silnik, launcher, budowa). Kod gry (rekompilacja) jest ten sam co w Windows.

## Stan
- [V] Budowa silnika, launchera i modułu gry (`libwipeout64_game.so`) na Ubuntu 24.04 x86_64 (clang) – sprawdzone w kontenerze, 416 kroków Ninja bez błędów.
- [V] Rekompilacja na Linuksie: `N64Recomp` i `RSPRecomp` z gałęzi master N64Recomp zbudowane natywnie; wygenerowany kod (982 funkcje z `wipeout64.toml`) jest identyczny z kodem z Windows poza zakończeniami linii i liniami poprawianymi przez `fix_generated`.
- [V] Test na prawdziwym Steam Decku (użytkownik): kreator przeszedł, gra działa.
- [V] Moduł zbudowany `gcc` z conda-forge (ścieżka bez systemowego kompilatora) ładuje się w silniku (test w kontenerze).
- [N] Pełny ekran (`SDL_WINDOW_FULLSCREEN_DESKTOP`), mapowanie ogólne padów, „pierwszy ruch zajmuje gracza 1" – dostarczone, brak potwierdzenia użytkownika poza znalezieniem fantomowego kontrolera (niżej).
- [N] Windows po zmianach tej sesji (pady, launcher) – nie budowano przez autora analizy.

## Różnice względem Windows
- [V] Renderer: tylko Vulkan (okno SDL2, `RT64_SDL_WINDOW_VULKAN`); w launcherze lista rendererów to auto/Vulkan (Direct3D 12 usunięty).
- [V] Nagłówki X11 (przez `SDL_syswm.h`) definiują makra `None`, `Bool`, `Status`, `True`, `False`, `Always`, które psują nagłówki RT64 – `main.cpp` robi `#undef`. `GetTickCount64` zastąpione przez `clock_gettime(CLOCK_MONOTONIC)`.
- [V] CMake: flaga `-Wno-uninitialized-const-pointer` dodawana tylko gdy kompilator ją zna (`check_cxx_compiler_flag`); przy `-Werror` nieznana flaga zatrzymywała budowę.
- [V] Pełny ekran: RT64 nie miał implementacji na Linuksie; łatka w `patches/rt64.patch` dodaje gałąź `RT64_SDL_WINDOW_VULKAN` w `ApplicationWindow::setFullScreen`.
- [V] Moduł gry: `build_module_linux.sh` używa systemowego kompilatora (cmake + ninja + g++/clang++ z działającymi nagłówkami); gdy brak, pobiera micromamba z GitHuba i tworzy środowisko conda-forge (`gcc_linux-64 gxx_linux-64 cmake ninja`) w katalogu tymczasowym, który po budowie usuwa. Flagi: `--keep-tools`, `--system-only`.
- [V] Wymagania binariów: glibc ≥ 2.38 i libstdc++ z `GLIBCXX_3.4.32` (SteamOS 3.5+, Ubuntu 24.04+).

## Błąd w launcherze znaleziony przy porcie (dotyczył też Windows v1.1)
[V] `fix_generated` w launcherze (C++) nie miał dwóch poprawek ze skryptu `fix_generated.py`: strony OPTIONS (`ADD32(ctx->rN, 0X27E4)` → `0X2824` w `func_80052334`/`func_80054878`; strona przesunięta przez wpis EXIT w menu GAME SELECT) oraz rzutowań `(int64_t*)` w `DDIV`. Wykryte porównaniem świeżo wygenerowanego kodu z `RecompiledFuncs` użytkownika (14 różniących się linii). Naprawione w źródle launchera; wydanie Windows v1.1 ma starego launchera.

## Pady (Steam Deck, Gaming Mode)
- [V] Dane wejściowe: SDL_GameController, nie tylko XInput; urządzenia nieznane SDL dostają mapowanie ogólne (`w64cfg::add_generic_mappings`). Zapis w `w64_config.ini`: `pad=auto|none|guid:<GUID>#n`.
- [V] Objaw: gra widziała pada w złym slocie. Przyczyna ustalona przez użytkownika: Steam Input pokazywał drugi, fantomowy kontroler „Xbox 360", niepodłączony do Decka; gra przydzielała pierwszy z listy graczowi 1. Po wyłączeniu tego wpisu gra działa poprawnie.
- [I] W odpowiedzi dodano: (1) GUID zapisany w configu, którego nie ma wśród podłączonych padów, traktowany jest jak „auto" (GUID w Gaming Mode może różnić się od GUID w Desktop Mode – hipoteza, nie potwierdzona), (2) pierwszy ruch gałką (|wartość| > 16000) lub przycisk w sesji zamienia pada z slotem 1, jeśli oba sloty są „auto" (`claim_player1`, log „Pad … użył pierwszy"). Ograniczenie: gdy w grze dwuosobowej pierwszy ruszy się gracz 2, dostanie slot 1 – wtedy przypisz pady na stałe w launcherze.

## Zgłoszone objawy graficzne i dźwiękowe
[?] Na Steam Decku zgłoszono: białą kreskę po lewej stronie znaków (cyfry autopilota, litery przy wpisywaniu inicjałów), czarny efekt za menu pauzy, brak błysku Thunder Bomb i sporadycznie brak efektów dźwiękowych. W Windows (Vulkan) tego nie było. Po pewnym czasie objawy ustąpiły bez zmian w kodzie – przyczyna nieznana. Jeśli wrócą, sprawdzić różnice Linux/Windows w sterowniku Vulkan (Mesa/RADV), nie w kodzie gry.

## Budowa i pakiet
Instrukcja kroków w `README.md` (sekcja „Building on Linux"). Skrypty: `apply_patches.sh`, `build_tools.sh`, `port/Wipeout64Recomp/build_linux.sh`, `port/Wipeout64Recomp/build_module_linux.sh`. Paczka `Wipeout64-PC-Port-v1.2-linux-x64.zip` nie zawiera ROM-u ani kodu gry (`libwipeout64_game.so` powstaje w kreatorze z ROM-u użytkownika), tylko silnik, launcher, konfigurację rekompilatora, narzędzia `tools/N64Recomp` i `tools/RSPRecomp` oraz nagłówki potrzebne do budowy modułu.
