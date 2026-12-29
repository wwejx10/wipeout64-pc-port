# 89. Rozszerzony zrzut F12 / watchdog, zapis karty w tle, porządki (v1.2.2)

Znaczniki: [V] sprawdzone w kodzie lub teście w chmurze, [I] wniosek, [N] nietestowane, [?] nieznane.

## 1. Co zmieniono (v1.2.2)

1. **Watchdog zawieszeń także na Linuksie** (dotąd tylko Windows; na Linuksie był tylko ręczny F12). Wspólny kod w `main.cpp` (`w64_watchdog_thread`, start w `main()` na obu systemach). [V]
2. **Nowy, trzeci wyzwalacz**: scheduler gry trzyma to samo zadanie RSP/RDP (`curRSPTask` 0x800CBE04 / `curRDPTask` 0x800CBE08 ≠ 0, ta sama wartość) dłużej niż 8 s, a licznik VI i wątek główny działają. To dokładnie objaw zawieszenia „nieskończony ekran ładowania” z doc 87 – dwa dotychczasowe wyzwalacze (wątek główny > 4 s, licznik VI > 4 s) go nie łapały. [V]
3. **Stan schedulera w zrzucie** (`hang_log.txt`, Windows i Linux): linia `[scheduler] frameCount=… curRSPTask=… curRDPTask=… interruptQ: validCount=…/msgCount=…; klatki dyspozytora=…` (odczyt z RDRAM bez blokad; adresy z doc 87). [V]
4. **Limit rozmiaru `hang_log.txt`**: powyżej 512 KB stary plik jest przenoszony do `hang_log.old.txt` (zastępuje poprzedni), zapis idzie do nowego. [V]
5. **Zapis karty pamięci w tle**: `w64_pak_save()` tylko oznacza kartę jako zmienioną; wątek w tle zapisuje plik co 250 ms (gdy była zmiana), a `w64_pak_flush_now()` zapisuje od razu przy zamknięciu okna (`SDL_QUIT` w `main.cpp`) i przez `atexit`. Powód: gra zapisuje kartę po 32 B, a każdy zapis przepisywał cały plik 32 KB w wątku gry (118 zapisów przy starcie z zapisem). Przerwy wątku gry w wywołaniach systemowych są przyczyną zawieszenia (doc 87), więc zbędne operacje dyskowe w tym wątku usunięto. [V]
6. **Porządki**: usunięto tymczasowe nagrywanie wejścia (`W64_INPUT_REC`, `input_rec.enable`, `input_rec.txt`); poprawiono nazwy kursora menu wyników w komentarzach (`gen_toml.py`, `libultra_stubs.cpp`; kursor 0 = REPLAY, 1 = GO TO MENU, 2 = NEXT CHALLENGE, doc 87 §2.5). Komentarze w `gen_toml.py` nie zmieniają wygenerowanego `wipeout64.toml`. [V]

Zmienna środowiskowa `W64_WD_STALL_MS` (min 500, domyślnie 8000) zmienia próg wyzwalacza 3 – tylko do testów.

## 2. Dlaczego nie „dyspozytor stanów”

[V] Pierwsza wersja wyzwalacza 3 sprawdzała, czy wątek gry wywołuje dyspozytor stanów (`func_8005B2D4`, hak `w64_state_log`). Test w chmurze (próg 1 s) dał fałszywy alarm: **podczas wyścigu dyspozytor nie jest wywoływany co klatkę** (licznik 213 przy `frameCount` 4298). Sygnał zastąpiono stanem schedulera. `frameCount` też się nie nadaje: w zawieszeniu wątek schedulera dalej obsługuje przerwania VI [I].

## 3. Testy (chmura, Linux, bez grafiki) [V]

| Test | Wynik |
|---|---|
| Fałszywe alarmy: pętla NEXT CHALLENGE, 300 s, próg 1,5 s (normalnie 8 s), z zapisem użytkownika | 0 zrzutów |
| Prawdziwe zawieszenie: silnik bez poprawki z doc 87 + watchdog, zawieszenie samoczynne przy starcie | zrzut po 8 s: `curRSPTask=0x8022D938` (zadanie audio), `curRDPTask=0`, `interruptQ validCount=0/8`, stosy wszystkich wątków |
| Zapis karty: 70 s z zapisem użytkownika | 118 zapisów pliku → 2 zapisy; plik identyczny z oryginałem (`cmp`) |
| Zapis karty, test jednostkowy: 118 zmian, flush, wyjście z oczekującym zapisem | plik = pamięć; po `atexit` plik zawiera ostatnią zmianę |
| Rotacja `hang_log.txt`: plik 600 KB | → `hang_log.old.txt` (614400 B), nowy plik z nowym wpisem, kolejny wpis dopisany |

## 4. Czego nie sprawdzono [N]

- Kompilacja w MSVC (Windows) – kod napisany wspólnie z Linuksem; `std::atexit` z lambdą, `std::filesystem::rename`, `std::thread` są standardowe.
- Fałszywy alarm przy pierwszym uruchomieniu na prawdziwym GPU, gdy RT64 kompiluje shadery dłużej niż 8 s w trakcie jednego zadania RSP/RDP [?]. Skutek: tylko wpis w `hang_log.txt` (maks. 3 na uruchomienie), bez wpływu na grę.
- Zawieszenie, w którym scheduler nie trzyma zadania (inna przyczyna niż utrata komunikatu): wyzwalacze 1–2 je złapią tylko, gdy stanie wątek główny lub VI. [I]
- Zapis karty w tle przy awarii procesu: można stracić zmiany z ostatnich ≤ 250 ms. Zamknięcie okna i wyjście normalne zapisują od razu. Zapis nieatomowy (tmp + rename) i walidacja pliku – odłożone do 1.2.3.

## 5. Jak użyć

Po zawieszeniu: zajrzyj do `hang_log.txt` (obok exe). Wpis z linią `scheduler gry trzyma to samo zadanie RSP/RDP` i niezerowym `curRSPTask` to objaw z doc 87. Ręcznie: klawisz F12 (Windows i Linux).

## 6. Pakiet Linux v1.2.2 i wydanie

- [V] Pakiet `_release/Wipeout64-PC-Port-v1.2.2-linux-x64.zip` zbudowany w chmurze z czystego drzewa: Zelda64Recomp (HEAD podmodułów) + `apply_patches.sh` (rt64.patch, N64ModernRuntime.patch, N64ModernRuntime_komunikaty.patch) + źródła z `_export`. Silnik i launcher bez kodu testowego (brak `W64_HEADLESS`). Zmienione względem v1.2.1: `Wipeout64Recompiled`, `Wipeout64Launcher`, `wipeout64.toml`, `src/w64_config.h`, `README.txt` (wersja, hang_log). Pakiet nie zawiera ROM-u ani kodu gry (kontrola listy plików: brak `.z64`, `RecompiledFuncs`, `aspMain.cpp`, `.so`).
- [V] Potok z pakietu sprawdzony: `recomp.sh` (narzędzia z pakietu, nowy `wipeout64.toml`) → 22 pliki, 982 funkcje → `build_module_linux.sh --system-only` → `libwipeout64_game.so`; moduł uruchomiony (silnik testowy bez grafiki, zasięg terenu 200 %): wyścigi i menu bez awarii, klatki rosną.
- [Z/N] Nie uruchamiano silnika wydaniowego z prawdziwym rendererem (brak GPU w chmurze) ani na Steam Decku. Windows: pakiet buduje użytkownik (`build_clean.bat --recomp`, MSVC niesprawdzony dla zmian z tego dokumentu).
- [V] Wcześniej opublikowany `_export/.../wipeout64.toml` był nieaktualny (hooki zasięgu terenu `* 2`); zastąpiony wersją z `gen_toml.py` (zgodna bajt w bajt z `wipeout64.toml` użytkownika, md5 7724f9ff…).
- Notatki wydania: `_release/RELEASE_NOTES_v1.2.2.md`.
