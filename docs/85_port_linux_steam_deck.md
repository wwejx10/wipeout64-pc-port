# 85. Port na Linuksa i Steam Decka

Legenda: [V] = sprawdzone (kod lub uruchomienie, opis niżej), [I] = wniosek, [?] = nieustalone, [N] = nietestowane, [Z] = wiedza zewnętrzna.
Dotyczy tylko warstwy portu (silnik, launcher, budowa). Kod gry (rekompilacja) jest ten sam co w Windows.

## Stan
- [V] Budowa silnika, launchera i modułu gry (`libwipeout64_game.so`) na Ubuntu 24.04 x86_64 (clang) – sprawdzone w kontenerze, 416 kroków Ninja bez błędów.
- [V] Rekompilacja na Linuksie: `N64Recomp` i `RSPRecomp` z gałęzi master N64Recomp zbudowane natywnie; wygenerowany kod (982 funkcje z `wipeout64.toml`) jest identyczny z kodem z Windows poza zakończeniami linii i liniami poprawianymi przez `fix_generated`.
- [V] Test na prawdziwym Steam Decku (użytkownik): kreator przeszedł, gra działa.
- [V] Moduł zbudowany `gcc` z conda-forge (ścieżka bez systemowego kompilatora) ładuje się w silniku (test w kontenerze).
- [N] Pełny ekran (`SDL_WINDOW_FULLSCREEN_DESKTOP`), mapowanie ogólne padów, „pierwszy ruch zajmuje gracza 1" – dostarczone, brak potwierdzenia użytkownika poza znalezieniem fantomowego kontrolera (niżej).
- [V] Windows buduje i uruchamia użytkownik (v1.2.1, v1.2.2); autor analizy nie buduje na Windows, więc kod wspólny z Linuksem jest tam sprawdzany dopiero przez użytkownika.
- [V] v1.2.2 (Linux): pakiet zbudowany z czystego drzewa z patchami, potok rekompilacji i budowy modułu przeszedł, wyścigi działają w teście bez grafiki (doc 89 §6). [N] Steam Deck w v1.2.2 nie był sprawdzany; test na Steam Decku w tym punkcie dotyczy v1.2.1.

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
- [?] Na Steam Decku zgłoszono: białą kreskę po lewej stronie znaków (cyfry autopilota, litery przy wpisywaniu inicjałów), brak błysku Thunder Bomb i sporadycznie brak efektów dźwiękowych. W Windows (Vulkan) tego nie było. Po pewnym czasie objawy ustąpiły bez zmian w kodzie – przyczyna nieznana. Jeśli wrócą, sprawdzić różnice Linux/Windows w sterowniku Vulkan (Mesa/RADV), nie w kodzie gry.
- [V] Czarna warstwa za menu pauzy znikała na Linuksie przy niektórych rozmiarach okna (np. 480p); przyczyna i naprawa w sekcji „Warstwa pauzy" niżej (v1.2.1).

## Budowa i pakiet
Instrukcja kroków w `README.md` (sekcja „Building on Linux"). Skrypty: `apply_patches.sh`, `build_tools.sh`, `port/Wipeout64Recomp/build_linux.sh`, `port/Wipeout64Recomp/build_module_linux.sh`. Paczka `Wipeout64-PC-Port-v1.2.1-linux-x64.zip` nie zawiera ROM-u ani kodu gry (`libwipeout64_game.so` powstaje w kreatorze z ROM-u użytkownika), tylko silnik, launcher, konfigurację rekompilatora, narzędzia `tools/N64Recomp` i `tools/RSPRecomp` oraz nagłówki potrzebne do budowy modułu.

## Awarie na Linuksie (crash_log.txt)
- [V] Do wersji v1.2 (pierwsze wydanie) obsługa awarii z zapisem `crash_log.txt` była tylko w Windows (`SetUnhandledExceptionFilter`); na Linuksie system zapisywał tylko zrzut pamięci (`coredumpctl`). Dodano handler sygnałów (SEGV/BUS/FPE/ILL/ABRT) w `main.cpp`: zapis adresu błędu, rejestrów, dużych obszarów pamięci (do wyliczenia adresu w pamięci gry) i stosu z nazwami `func_XXXXXXXX`. Test: celowy SEGV w próbce z biblioteką współdzieloną (log zapisany); pełnego silnika z oknem nie dało się uruchomić w kontenerze (brak Vulkana).
- [V] Zgłoszona awaria (Steam Deck, time trial, tor 3, po zdobyciu brązu): SEGV w `func_8000E2E4` (Scene.c), stos: `func_8004A1EC` (GameThread) → `RaceRender` (`func_8004C148`) → `func_800449C4` → `func_8004F3A8` → `func_8000E2E4`. Adres błędu w `crash_log.txt` = adres gry 0 (zapis pod NULL).
- [V] Hipoteza „clang vs gcc" (inny kompilator modułu na Decku) obalona: ten sam błąd po zbudowaniu modułu clangiem. Mimo to `build_module_linux.sh` używa teraz domyślnie clanga.
- [V] Przyczyna: sterta gry (`func_8000E990` = HeapAlloc, ok. 1,5 MB od 0x80230400, dalej na sztywno bufory ramki) jest prawie pełna (wolne 7248 B). Po wyścigu gra alokuje 8832 B na listę wyświetlania modelu medalu, `HeapAlloc` zwraca 0, a gra nie sprawdza wyniku.
- [I] Dlaczego Windows nie kończył procesu przy zapisie pod adres 0 – nie badane osobno; przypuszczalnie inna obsługa takiego zapisu w warstwie pamięci.
- [V] Naprawa (v1.2.1): hak `w64_heap_guard` (po `HeapAlloc` w `func_8000E2E4`, adresy 0x8000E360 i 0x8000E37C) przy wyniku 0 daje bufor zapasowy 8 × 16 KB pod 0x80600000 (nieużywana górna część RDRAM); hak `w64_heap_foreign` w `func_8000EC94` (HeapFree) pomija wskaźniki z tego obszaru; hak bezpieczeństwa (NOOP) w `func_8004F3A8` 0x8004F608. Dla żądań większych niż slot hak odtwarza rejestry i pomija rysowanie. Potwierdzone przez użytkownika: medal widoczny, brak awarii na Windows, Linuksie i Decku.
- [V] Wycofana wcześniejsza próba: hak w 0x8004F480 pomijał rysowanie medalu (medal znikał).
- [V] Kolejna awaria sterty (Super Combo 2, tor Sokana; Linux i Windows): assert gry „Out of mem: memBase”, brakuje ok. 2,3 KB. Obejście v1.3: sterta wyścigu przeniesiona do 0x80400000 i powiększona do 2 MB – patrz `90_sterta_super_combo_2.md`.
- [V] Diagnostyka: `w64_heap_diag.txt` (linie ZAPAS i błędy alokacji); `w64_obj_diag.txt` tylko po ustawieniu zmiennej środowiskowej `W64_OBJ_DIAG`.

## Warstwa pauzy (czarne przyciemnienie) na Linuksie
- [V] Przyciemnienie to bitmapa Sprite2D 64×52 CI4 (px=40, py=60, ok. 1248×851 jednostek), rysowana gałęzią „szeroką" `s2dDraw`. Jej parametry są takie same przy każdym rozmiarze okna.
- [V] Korelacja z logiem diagnostycznym: 11 z 11 ocen użytkownika – warstwa jest widoczna dokładnie wtedy, gdy `misalign = 0` (`horizontalMisalignment`), a znika przy `misalign ≠ 0`.
- [V] Przyczyna: w `convertFixedRect` (RT64, `rt64_framebuffer_renderer.cpp`) `correctMisalignment` dawała lewy brzeg scissora równy −1 lub −2 px. Vulkan wymaga przesunięcia scissora ≥ 0; sterowniki Linuksa wycinają wtedy cały rysunek, Windows toleruje.
- [V] Naprawa (v1.2.1, `patches/rt64.patch`): `left = std::max(left, 0)` w `convertFixedRect` (używane dla `clearRect`, `triangles.scissor`, `rtScene.scissor`). Potwierdzone przez użytkownika na Linuksie.
- [I] Może to też naprawiać inne elementy rysowane z rozszerzonym początkiem układu, które znikały przy niektórych rozmiarach okna na Linuksie – niesprawdzone.
