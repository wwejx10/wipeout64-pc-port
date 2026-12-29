# 14 – Kody (Cheats) z launchera, opcje, język i analiza wolnej kamery

Legenda: **V** = odczytane z kodu/zweryfikowane, **I** = wniosek, **N** = niesprawdzone w grze (do testu). Adresy to VRAM gry.

## 1. Mechanizm kodów z launchera [V]
- Launcher (zakładka Kody/Cheats, odblokowana sekwencją ↑↑↓↓←→←→ albo opcją „Pozostaw kody odkryte”) zapisuje `cheats.txt` obok exe: linie `nazwa=wartość`.
- Silnik: `w64_cheat(id)` w `main.cpp` (odczyt co ~1 s, więc zmiana działa bez restartu gry). Zwraca liczbę z pliku (0 = wyłączone). Do modułu gry trafia przez tablicę `W64Host` (`w64_game_api.h`, `game_loader.cpp`, `module/w64_game_module.cpp`) – każda zmiana API wymaga przebudowy silnika **i** modułu.
- Numery: 0 `night`, 1 `ai_freeze`, 2 `energy`, 3 `time`, 4 `ammo`, 5 `damage`, 6 `ships`, 7 `velocitar`, 8 `ai_noweapons`, 9 `laps` (nieużywany – cheat usunięty), 10 `speed` (% prędkości, 0 = wył.).
- Flagi wbudowanych kodów gry wpisuje `w64_apply_cheats` (`libultra_stubs.cpp`) – z dyspozytora stanów (`w64_state_log`, menu) **i** z `w64_race_update_hook` (wyścig). Samo wpisywanie z dyspozytora stanów nie wystarczało w wyścigu (kody energii/czasu/amunicji/obrażeń zaczęły działać dopiero po dodaniu wpisu z kroku wyścigu). Dziennik: `cheats_log.txt` (pierwsze zastosowanie z menu / z wyścigu).

## 2. Wbudowane kody gry – flagi [V]
Detektor `PadUpdateAndCheats` (`func_80027648`, maski Z+L+R, `0x2030` itd.) przełącza (xor) bajty:
| bajt | kod w grze | co robi |
|---|---|---|
| 0x80091C24 | amunicja | **po użyciu broni statek dostaje kolejną, losową** (nie „nieskończona amunicja”) |
| 0x80091C26 | energia | tarcza się nie wyczerpuje |
| 0x80091C27 | czas | czas dalej się kończy, ale **nie kończy to gry** |
| 0x80091C28 | obrażenia (Cyclone) | podwójne obrażenia broni |
| 0x80091C29 | wszystkie statki | + klasa Piranha: `func_8005E810` ustawia liczbę wyborów 3→4 gdy flaga ≠ 0 |
| 0x80091C2A | tor Velocitar | czytane w `func_8005318C`, `func_8005CC94`, `func_8005D104` |
- **Same flagi nie wystarczają dla statków i toru**: detektor dodatkowo włącza wpis w tablicy menu – dla „wszystkie statki” bajt `0x800933C9` (wpis `0x800932A4`+0x125; przy wyłączaniu ustawia też +0x124=1, +0xE4=0), dla Velocitar bajt `0x80093249` (wpis `0x800930A4`+0x1A5). Silnik wpisuje te bajty razem z flagą [V – odczytane z kodu; działanie w grze N do potwierdzenia].
- Bajty `0x80094E4A` (`4E4A`) i `0x80094D16` (`4D16`) – stan zapisu „wszystko odblokowane”; kody sprawdzają je przed przełączeniem wpisów menu [I].

## 3. Hooki dodane w `gen_toml.py` (wymagają `recomp.sh`) [V – wygenerowane, N – w grze]
| hook | gdzie | efekt |
|---|---|---|
| Tryb nocny | wejście `func_800651EC` i `func_80065890` (rysowanie nieba, wynik v0 = wskaźnik listy wyświetlania = a1) | `if (w64_cheat(0)) { v0 = a1; return; }` |
| SI wyłączona | wejście `func_80020F30` (ShipBehavior_C = zachowanie AI) | `return` → statki AI stoją (cała fizyka jest w zachowaniu) |
| SI bez broni | wejście `func_800372B8` (wystrzał; a2 = indeks statku) | `return`, gdy a2 nie jest żadnym z `0x800A5E2C`, `0x800A9F8C/90/94` (statki graczy). Miny/inne encje tworzone bezpośrednio przez `func_80036A40` (callery w funcs_5) tym nie są objęte |
| Mnożnik prędkości | wejście i wyjście (`0x8001ECB4`, `jr ra`) `func_8001DB1C` (krok fizyki, arg a0 = wskaźnik statku) | `w64_spd_begin/end`: dla statków graczy dodaje `(pct-100)/100` przesunięcia wykonanego w kroku do `+0x44/+0x48/+0x4C`. Przy dużych wartościach możliwe przenikanie przez ściany; prędkościomierz (`+0x98`) się nie zmienia |
| Ukrywanie HUD | wejście `func_8002D350` (rysowanie HUD gracza; **timer checkpointów** liczony jest wewnątrz przez `func_800339C0`, więc funkcji nie wolno pomijać) i `0x80030A14` (`jr ra`) | wejście: `w64_dl0 = *(sp+0x20)` (8. argument = wskaźnik listy wyświetlania); wyjście: `if (w64_hud_off()) v0 = w64_dl0`. Skrót **F7 (wolna kamera; dawny Alt+F1 usunięty)** (`main.cpp`, `g_hud_off`) |
- Liczba okrążeń: `RaceInit` (`func_80029A70`) czyta bajt `+0xF` z `frontendOptions_g` (0x800C5B20) w `0x80029B60` (`lbu v1,0xF(t0)`), zapisuje go do `+5` oraz (−1) do `+4` struktury wyścigu i do `0x800A5E30`. Cheat „Liczba okrążeń” został usunięty na życzenie – docelowo do zrobienia w menu gry (ekran opcji wyścigu) [I]. Ostrożnie z wartościami > 9: nieznane są rozmiary tablic czasów okrążeń i szerokość HUD.

## 4. Opcje zapisu i szybki start (silnik) [V]
- Po sprzątaniu kodu **nic nie czytało** opcji „Automatyczny zapis/wczytywanie” – flagi `autoload_off.txt`/`autosave_off.txt` nie były nigdzie sprawdzane. Teraz: `w64_opt_autoload()` blokuje `w64_autoload`, `w64_opt_autosave()` blokuje `w64_race_exit` (ręczny zapis z menu gry działa bez zmian). Opcje są w `w64_config.ini` `[save]`.
- „Szybki start” (`[game] fast_start=1`, domyślnie włączony) – wcześniej stała `boot_skip=true` w `w64_state_log`; pomija ekrany prawne i loga.

## 5. Wybór broni – przyciski pada [V]
`sel_wep.txt`: `GRACZ:KLAWISZ = NUMER_BRONI`, klucz może być też `pad:<nazwa przycisku SDL>` (np. `1:pad:a = 15`). Silnik (`SDL_CONTROLLERBUTTONDOWN`) daje broń tylko graczowi, do którego należy ten pad (`g_pads[slot]`). Prawy klik w polu launchera nie działał, bo `OpenPopup` było wołane w `PushID` pola, a `BeginPopup` poza nim (różne ID) – naprawione przez otwarcie okna po pętli.

## 6. Launcher: język i czcionka [V]
- Języki: PL / EN (domyślny) / UK. Tabela `kI18n {pl, en, uk}`; klucze to teksty polskie **z polskimi znakami** (te same łańcuchy w wywołaniach `T(...)`, `Tip(...)` i w `w64_config.h`). Plik `launcher_lang.txt`: `pl`/`en`/`uk`.
- Domyślna czcionka ImGui ma tylko ASCII → `load_font()` ładuje systemową (Segoe UI, Tahoma, Arial, Verdana lub DejaVu) z zakresami: domyślny + Latin Extended-A + cyrylica. `CMakeLists.txt`: `/utf-8` dla launchera.
- Uwaga przy edycji: nie przepisywać plików launchera z kopii roboczej z chmury bez sprawdzenia – kopia w chmurze bywa starsza niż na dysku (raz nadpisałem nowszą wersję starą; naprawione ponownym pobraniem z dysku).
- Narzędzia setupu: `build_module_mingw.bat --keep-tools` zostawia llvm-mingw/CMake/Ninja w `%TEMP%\w64tools` (do codziennej pracy; launcher wywołuje skrypt bez tego przełącznika). `N64Recomp.exe` i `RSPRecomp.exe` zostają w paczce (`tools\`), nie są pobierane.

## 7. Analiza wolnej kamery (free cam) – plan [I]
**Znane (V):**
- Struktura kamery gracza: `D_800CBAF0 + 0x1C*i`; `+0` → węzeł z pozycją `s32` pod `+0x14/+0x18/+0x1C`; `+4` → sekcja toru, w której jest kamera (odświeżana przez `func_8001CA78`, używana przez rysowanie toru); `+8/+0xA` s16 – odchylenie/pochylenie (kamera pościgowa `func_8001B084`: `+8 = atan2(dx,dz)`, `+0xA = atan2(dy, długość)` przez `func_80014C30`).
- Orientacja: macierz 3×3 `s16` (1.0 = 0x1000) w węźle nadrzędnym `*(węzeł+0x44)`, budowana `func_80019820(q, pochylenie, odchylenie, przechył)`; kąty 12-bitowe (4096 = obrót), tablica sinusów w `0x8008AEB0` (`s16`, skala 0x4000; cosinus = ta sama tablica + 0x800 B = przesunięcie o ćwierć obrotu). Funkcja ustawia `q+0x40 = 1` (flaga zmiany), a po niej kod ustawia też flagę węzła; `func_80019CE0` przelicza łańcuch tylko gdy flaga ≠ 0.
- Wzory macierzy (A = tablica, B = tablica+0x800; x, y, z = argumenty r5, r6, r7; t = (Ax·Ay)>>14, u = (Bx·Ay)>>14, wszystko `>>16`): [0]=By·Bz, [2]=−By·Az, [4]=−Ay>>2, [6]=Bx·Az−t·Bz, [8]=Bx·Bz+t·Az, [A]=−Ax·By, [C]=Ax·Az+u·Bz, [E]=Ax·Bz−u·Az, [10]=Bx·By (indeksy w bajtach).
- Port już podmienia pozycję/macierz kamery przy interpolacji 60 FPS (`w64_rr_begin`, `w64_i_cam`, `w64_cam_dirty`) – ten mechanizm można wykorzystać.
**Plan implementacji (nic jeszcze nie zrobione):**
1. W `w64_rr_begin` (po interpolacji) przy aktywnej wolnej kamerze nadpisać pozycję i macierz; ustawić flagi zmiany.
2. Co klatkę wołać `func_8001CA78` z pozycją wolnej kamery, aby `cam+4` wskazywało właściwą sekcję (inaczej tor znika/miga) – **argumenty jeszcze do ustalenia** (wywołanie z kamery pościgowej: a0 = poprzednia sekcja `cam+4`, a1..a3 = pozycja; patrz wywołanie w `func_8001B084`, `docs/pseudo_c`).
3. Sterowanie z klawiatury (`SDL_GetKeyboardState`), przypisania w pliku `free_cam.txt` generowanym przez launcher jak `sel_wep.txt` (włącz/wyłącz, ruch w 6 osiach, obrót, prędkość). Opcjonalnie blokada wejścia pada statku (`w64_input_block_until_ms`).
4. Po wyłączeniu przywrócić stan kamery (lub zostawić – handler pościgowy wygładzi powrót).
**Ryzyka/niewiadome (N):** jednostki pozycji (prędkość ruchu dobierana empirycznie), kamera przy wielu graczach (zacząć od gracza 1), konflikt z cofaniem stanu w `w64_rr_end`, rysowanie statku gracza w tym trybie.

## 8. Wolna kamera – uzupełnienie analizy (część 2) [V = odczytane z kodu]
**Pozycja kamery w węźle jest zapisana jako −pozycja/2** [V]: `CamHandler_Chase` (`func_8001B084`) wywołuje `func_80019808(węzeł, −x>>1, −y>>1, −z>>1)`; ta funkcja tylko zapisuje `s32` do `węzeł+0x14/+0x18/+0x1C` i ustawia `węzeł+0x40 = 1`. Czyli dla kamery w punkcie świata P zapisujemy `−P/2` (arytmetyczne przesunięcie `>>1` po negacji), tak jak robi to gra. (Uwaga: wcześniejsza notatka „pozycja +0x14/18/1C ustawiana VecSet3” oznacza właśnie ten zapis.)
**Orientacja** [V]: po obliczeniu kierunku kamera woła `func_80019820(węzeł_nadrzędny = *(węzeł+0x44), pochylenie, odchylenie, 0)`: argument a1 = `atan2(dy, długość_pozioma)` (pochylenie), a2 = `cam+8` = `atan2(dx, dz)` (odchylenie), a3 = przechył = 0; d = pozycja statku − pozycja kamery. Kąty 12-bitowe z `func_80014C30` (a1/a2 maskowane `&0xFFF`). Potem `*(węzeł_nadrzędny+0x40) = 1`. Wniosek: wektor „do przodu” kamery to `(sin(odch)·cos(poch), sin(poch), cos(odch)·cos(poch))` we współrzędnych świata (te same osie co pozycja statku `+0x44/48/4C`); znak „góra” osi Y sprawdzić w grze (jeśli pochylenie działa odwrotnie, odwrócić znak).
**`func_80019CE0(węzeł)`** [V] składa transformacje: gdy `węzeł+0x40 ≠ 0` (i jest węzeł nadrzędny `+0x44`) rekurencyjnie przelicza rodzica i liczy `węzeł+0x20..+0x28 = rotacja_rodzica(węzeł+0x14..0x1C)>>12 + translacja_rodzica` (macierz rodzica = 3×3 `s16`, skala 4.12), po czym wywołuje `func_800194F0`. Oznacza to, że po zmianie `+0x14..` lub macierzy trzeba ustawić oba pola `+0x40` (węzła i rodzica) – robi to już `w64_cam_dirty`.
**Sekcja toru kamery – `func_8001CA78(sekcja_poprzednia, x, y, z)`** [V]: zwraca w v0 najbliższą sekcję toru wokół podanego punktu świata. Sekcje to lista dwukierunkowa (`+4` = poprzednia, `+8` = następna; `+0xC/+0x10/+0x14` = pozycja sekcji, `+0x96` = flagi; `+0` = indeks następnika lub −1). Algorytm: cofa się 3 kroki po `+4`, przegląda 6 kolejnych po `+8` i wybiera sekcję o najmniejszym kwadracie odległości do punktu (z obsługą rozwidlenia przy fladze `+0x96 & 0x10` / wartość 0x20). **Wniosek:** to wyszukiwanie lokalne – ruch wolnej kamery o więcej niż kilka sekcji na klatkę zgubi sekcję. Przy włączeniu wolnej kamery zaczynać od sekcji statku (`statek+0x08`) lub bieżącej `cam+4`, a ruch ograniczać (lub wywoływać funkcję kilka razy na klatkę). Wynik trafia do `cam+4`.
**Interakcja z interpolacją 60 FPS** [V]: `w64_rr_begin` (hak `func_8004C148`) na klatkach z krokiem zapisuje stan kamery (`w64_cur.cam_cur`), nadpisuje pozycję i macierz stanem uśrednionym, a `w64_rr_end` (hak `func_8004A0E0`) przywraca zapisany stan. Wolna kamera powinna: (1) na końcu `w64_rr_begin`, po interpolacji, na każdej klatce (także pomijanej) zapisać oryginalny stan węzła, macierzy i `cam+4`, (2) nadpisać pozycję/macierz/sekcję, (3) w `w64_rr_end` przywrócić zapisany stan, żeby logika gry (kamera pościgowa) nie widziała zmian i po wyłączeniu płynnie wracała.
**Implementacja po stronie silnika (decyzja do podjęcia):** (a) odtworzyć w C++ macierz z §7 i wyszukiwanie sekcji (niezależne od modułu, można przetestować na zrzucie pamięci), albo (b) przekazać do silnika wskaźniki `func_80019820`/`func_8001CA78` przez hak (zmiana API → przebudowa modułu i `recomp.sh`). Zalecane (a) – tylko przebudowa silnika i launchera, bez nowych hooków (hooki `w64_rr_begin/end` już istnieją).
**Sterowanie** [I]: stan wolnej kamery = pozycja P (3×`s32`), odchylenie, pochylenie (12-bitowe). Wejście z klawiatury (`SDL_GetKeyboardState`) w `w64_rr_begin`: ruch wzdłuż wektora „do przodu”, wektora w bok `(cos(odch), 0, −sin(odch))` i osi Y; prędkość skalowana czasem klatki; mnożnik prędkości klawiszami. Blokada pada statku: istniejący mechanizm `w64_input_block_until_ms` (używany przy autowczytywaniu) można podtrzymywać co klatkę.
**Do ustalenia w grze (N):** jednostki pozycji (prędkość ruchu), znak osi Y względem „góry”, czy statek gracza jest rysowany przy dużej odległości kamery, zachowanie przy 2–4 graczach (zacząć od gracza 1), zachowanie w intro wyścigu (kamera dojazdowa) – włączanie wolnej kamery tylko po starcie wyścigu.

## 9. Wolna kamera – implementacja (część 3) [kod napisany, N = nietestowane w grze]
- **Poprawka adresu:** tablica sinusów to `0x8008AEB0` (`lui 0x8009` + `−0x5150`), nie `0x80094EB0` (pierwsza wersja notatki miała błąd).
- **Weryfikacja wzorów macierzy [V]:** w chmurze skompilowałem oryginalną `func_80019820` z `RecompiledFuncs` i porównałem z wersją C++ z silnika na 5 zestawach kątów przy sztucznej tablicy sinusów – wyniki identyczne (wszystkie 9 elementów).
- **Kod:** `libultra_stubs.cpp` – `w64_fc_begin` (na końcu `w64_rr_begin`, po interpolacji 60 FPS) i `w64_fc_end` (na początku `w64_rr_end`); `main.cpp` – `w64_fc_keys` (stan klawiszy z `free_cam.txt`) oraz cheat `freecam` (id 11 w `cheats.txt`). Nie wymaga `recomp.sh` ani przebudowy modułu (hooki `w64_rr_begin/end` już istnieją).
- **Zachowanie:** klawisz „przełącznik” (domyślnie F6) włącza kamerę z pozycji kamery gry, zwróconej w stronę statku gracza 1. Ruch wzdłuż kierunku patrzenia/boków/osi Y, obrót 90°/s, prędkość bazowa 6000 jedn./s × mnożnik (klawisze szybciej/wolniej, zakres 0,05–40×). Sekcja toru kamery odświeżana 3× na klatkę uproszczonym `func_8001CA78` (bez rozwidleń). Przy każdej klatce zapisujemy i przywracamy stan kamery gry, więc po wyłączeniu kamera pościgowa wraca sama.
- **Launcher:** zakładka Kody → „Wolna kamera”; przycisk „Klawisze wolnej kamery…” otwiera okno z 13 akcjami (plik `free_cam.txt`). Domyślnie: F6; numeryczne 8/2/4/6 – przód/tył/lewo/prawo, 9/7 – góra/dół; strzałki – obrót i pochylenie; numeryczne +/− – prędkość.
- **Do sprawdzenia w grze (N):** skala prędkości (6000 jedn./s to zgadywanka), czy oś Y „w górę” zgadza się ze znakiem pochylenia, czy tor nie znika przy szybkim locie, zachowanie przy wielu graczach (działa tylko kamera gracza 1), zachowanie w intro wyścigu. Statek gracza nadal jedzie – sterowanie padem nie jest blokowane (można spauzować).

## 10. Schowanie menu pauzy i HUD-u przy wolnej kamerze [kod napisany, N = nietestowane w grze]
- **Cel:** zrzuty ekranu / filmy z wolną kamerą w pauzie – schować menu pauzy, HUD i broń do pierwszego naciśnięcia klawisza lub przycisku pada.
- **Decyzja:** zamiast nowej pozycji w menu gry (wymagałaby zmiany licznika pozycji, tablic napisów i obsługi kursora w `func_8006E1B0`/`func_8006EF48`) użyłem klawisza `hide_ui` (domyślnie F7, ustawiany w oknie klawiszy wolnej kamery; plik `free_cam.txt`). Działa tylko przy włączonym cheacie „Wolna kamera”.
- **Struktura pauzy [V z asemblera]:** `func_8006E1B0(a0=0x800A9F70, …)` – wołana z GameThread (0x8004A898) co klatkę; `*(a0) < 0` = brak pauzy (kursor, −1 przy wyjściu), `a0+0x16` stan menu, `a0+0x17` wybrana pozycja, `a0+0x18` stan potwierdzenia. Stan przycisków składany do `$s4` (0x8006E24C–0x8006E27C), testy przycisków przez `func_800275BC(maska, $s4)`. Rysowanie: `func_8006EF48` (PAUSED/CONTINUE/RESTART…, 3–4 pozycje co 0xC pikseli od y=0x5F, napisy 0x80004208…), `func_8006F268` (okno „ARE YOU SURE”), `func_8006F508` (per gracz, zostawione). Bufor listy pauzy: wskaźnik zapisu `0x80096A44`, początek `0x80096A40`.
- **Hooki (`gen_toml.py`):** `func_8006E1B0` @0x8006E27C `if (w64_ui_hidden(1)) ctx->r20 = 0;` (zerowanie wejścia, gdy schowane lub 300 ms po odkryciu); `func_8006EF48` i `func_8006F268` na wejściu – gdy schowane, zwracają kursor listy (`MEM_W(0x10/0x14, sp)`) bez rysowania. HUD i broń: `w64_hud_off()` zwraca teraz także stan „schowane”.
- **Silnik (`main.cpp`):** `w64_ui_hidden(step)`; klawisz wykrywany przez `w64_fc_keys` (akcja 13 `hide_ui`); odkrycie po `SDL_KEYDOWN` / `SDL_CONTROLLERBUTTONDOWN` późniejszym niż 300 ms od schowania (`g_last_press_ms`); to naciśnięcie jest połykane. Triggery analogowe pada nie odkrywają.
- **Wymaga:** `recomp.sh` + `build.bat` + `build_module_mingw.bat --keep-tools` (nowy hook i nowa funkcja hosta `w64_ui_hidden`).
- **Do sprawdzenia (N):** czy broń jest częścią HUD-u (jeśli nie, została jakaś ikona), czy w pauzie nie zostaje przyciemnienie/ramka z `func_8006F508`, czy `func_8006EF48` bez rysowania nie psuje licznika animacji, czy po odkryciu menu wraca poprawnie.

### 10a. Poprawki po pierwszym teście
- Po schowaniu została półprzezroczysta czarna ramka na cały ekran → to rysuje `func_8006F508(a0, a1=kursor listy, a2=indeks)` (woła `func_8004370C(a2, 0, kursor, 1)` i zwraca kursor). Dodany hook na wejściu: `if (w64_ui_hidden(0)) { ctx->r2 = ctx->r5; return; }` [N].
- F7 jest teraz przełącznikiem (schowaj / odkryj), a nie „do następnego klawisza”. Działa tylko, gdy cheat „Wolna kamera” jest włączony i kamera aktywna (F6); wyłączenie kamery odkrywa menu. Schowane = wejście gry zerowane (pad/klawisze nie ruszają menu), 300 ms po odkryciu też. Silnik: `w64_fc_active()` w `libultra_stubs.cpp`.

### 10b. Przechył kamery (roll) [N]
- Akcje `roll_left` / `roll_right` (indeksy 14/15 w `w64_fc_keys`; domyślnie Keypad 1 / Keypad 3, w launcherze przed „Szybciej”). Kąt `w64_fc.roll` (jednostki 12-bitowe, 90°/s) idzie jako 4. argument do `w64_fc_matrix` (= `func_80019820(q, pitch, yaw, roll)`); przy włączeniu kamery roll = 0. Kierunek (znak) do sprawdzenia w grze.
- Zgłoszone po teście: F7 nie chowa jednego elementu ekranu (symetryczny zielony wzór z kropek na niebieskim gradiencie) – nie zidentyfikowany; potrzebny pełny zrzut ekranu z pauzy.

### 10c. Poprawki po teście 2 [N]
- Roll był odwrócony → znak zamieniony (potwierdzone przez użytkownika, że kierunki były na odwrót).
- F7 działa teraz także poza pauzą: odpytywanie `w64_ui_hidden(1)` przeniesione też do `w64_fc_begin` (co klatkę w wyścigu); edge-detect w `prev` chroni przed podwójnym przełączeniem.
- Zielona siatka z ikonkami broni (symetryczny wzór) nie chowała się: nie jest rysowana w `func_8002D350`. Kandydat: `func_80049094(a0=0x800AAF70, a1=0x800AB650, a2=statek, a3=cam+0x24, stos 0x10 = kursor DL)` – wołana w `func_80034D64` przed HUD-em dla każdego gracza (gdy `statek+0x10 & 0x40`), czyta `statek+0xBE` (broń), `g_numPlayers`, `D_80092034` (timer −1/…), zwraca nowy kursor DL (`s2`). Hook na wejściu: `if (w64_hud_off()) { ctx->r2 = MEM_W(0x10, sp); return; }` [I – dopasowanie funkcji do siatki z ikonkami jest wnioskiem, do potwierdzenia testem].

### 10d. Obroty wolnej kamery względem obecnej orientacji [N]
- Zielona siatka z ikonkami broni zniknęła po hooku na `func_80049094` → potwierdzone: to ona rysuje ten element HUD-u (przy `w64_hud_off()` pomijana).
- Stan orientacji to teraz macierz 3×3 `w64_fc.R` (wiersze: 0 prawo, 1 góra, 2 przód kamery; zgodna z formatem gry: macierz s16, 1.0 = 0x1000, zapis do `*(węzeł+0x44)` bez wołania `func_80019820`). Z Eulera gry: `M = Rx(pitch)·Ry(−yaw)·Rz(roll)`, wiersze to osie lokalne w układzie świata [V – wyprowadzone z formuł i sprawdzone liczbowo].
- Yaw, pitch i roll obracają względem osi lokalnych (yaw wokół „góry” kamery, pitch wokół „prawo”, roll wokół osi patrzenia); co klatkę ortonormalizacja. Ruch: przód/tył/lewo/prawo/góra/dół też względem kamery (góra/dół = oś „góra” kamery, nie oś Y świata). Brak ograniczenia pitch (można przewrócić kamerę). `w64_fc_matrix` (wersja z Eulera) usunięta.

### 10e. Oś Y gry jest odwrócona [wniosek z testów, N]
- Test użytkownika: pochylenie w górę/dół było na odwrót, a przechył (roll) na odwrót przy pierwszej wersji; yaw OK. Spójne z układem, w którym **+Y świata = w dół na ekranie** (odbicie lustrzane zmienia znak obrotów wokół osi X i Z, nie Y).
- Poprawki: pitch zamieniony; klawisze góra/dół poruszają wzdłuż −(osi „góra” kamery). Przód/tył/boki bez zmian (idą wzdłuż wierszy macierzy, więc zgodnie z widokiem). Kierunki w grze do potwierdzenia.

- Skrót Alt+F1 (ukrywanie HUD-u) został usunięty – zastąpił go F7 (`hide_ui`) przy włączonej wolnej kamerze; `w64_hud_off()` zwraca teraz tylko stan z F7.

## 11. Nowe kody (id 12-15) i poprawki
- **Nieskończony czas (id 3)**: hook `func_800339C0 @0x80033C1C`: `if (cheat(3) && (int)r5 < 2398) r5 = 2398` (timer checkpointu nigdy nie schodzi; GameShark używa 0x960=2400).
- **Challenge (id 12, klucz `challenges`; wcześniej „Super-Combo”, zmiana 29.12.2026)**: `w64_unlock_challenges` odblokowuje wszystkie challenge w 4 zestawach i typ Super Combo (bajt `0x8009351D`) bez medali, po wyłączeniu przywraca stan z medali – doc 88.
- **Heaven or Hell (id 13)**: hook `func_80042764 @0x80042C6C`: gdy delta (r4) > 0, nowa wartość obrażeń (r2) = 0x00FFFFFF => każdy statek (gracz i SI) ginie przy dowolnym trafieniu. Cheat energii nadal wygrywa u P1.
- **Autopilot (id 14)**: hook `func_8003ED14 @0x8003EF30`: jeśli właściciel encji (bajt +0x41 w r22) to statek gracza (globale 0x800A5E2C, 0x800A9F8C/90/94), licznik życia (r3) = r2 (bez dekrementacji).
- **Tempo gry (id 15, %)**: `w64_set_frame_wait` dzieli czas ramki wyścigu (0.0165 s) przez mnożnik 25-300%; w menu zawsze normalnie.
- **Dystans rysowania**: silnik teraz czyta `draw_sections` z launchera (`w64_opt_draw_sections`), wcześniej suwak nie działał (na sztywno 25).
- FOV: wywołania guPerspective (func_80076FB4) w func_80035498 (fovy na stosie 0x10, z 0x80001A1C) - jeszcze niezaimplementowane.
- Żart "Ostateczny cheat": wyszarzony checkbox na dole Kody, opis tylko w tooltipie; plik `launcher_ultimate.txt` => przy następnym starcie opcja znika/wyłącza się. Nigdzie indziej nie opisywać.

## 12. Autopilot, tarcza i broń: ustalenia (korekta sekcji 11)
- **Pomyłka z sekcji 11:** encja `func_8003ED14` (typ 8, start 150 klatek, licznik halfword +0 encji, obrót wokół statku, zanikanie przy <0x14) to **Shield (tarcza)**, nie autopilot. Hook na niej robił nieskończoną tarczę i został usunięty.
- **Tworzenie encji broni:** `func_80036A40(a0=statki, a1=tablica encji (0x48 B/slot), a2=indeks statku, a3=typ broni 1..30)`; tablica skoków `0x80001B28`, indeks = typ-1. Encja: +0 licznik życia, +0x41 statek-właściciel, +0x42 typ, +0x44 wskaźnik handlera. Typ 8 (Shield) → handler `func_8003EB8C` (init) → `func_8003ED14`. Typ 0x13 (18 w tablicy) → `0x8003FDF8`.
- **AutoPilot (typ 7)** = blok `L_80036F5C`: zeruje broń (`+0xBE`), ustawia w statku `+0xC6 = 0x78` (licznik autopilota, 120 klatek), `+0x104 = 0x80020F30` (wskaźnik funkcji sterowania SI) i woła `func_80023768`.
- **Odliczanie autopilota:** w `func_80020F30` (zachowanie SI; ta sama funkcja którą wyłącza cheat "SI wyłączona"): `0x80022EB0 addiu v0,v1,-1` (v1 = licznik), `0x80022EB4 sh v0,0xC6(s1)`; po zejściu do 0 statek wraca do sterowania człowieka (`+0x104 = 0x8002033C`). Anulowanie ręczne: `0x80022E74` – bit 0x8000 w `lhu 4(…)` (wejście gracza).
- **Cheat id 14 (nieskończony autopilot):** hook `func_80020F30 @0x80022EB4`: jeśli `r17` (statek) = statek gracza (baza `0x800AA0A4` + indeks z `0x800A5E2C`/`9F8C`/`9F90`/`9F94` × 0x108), to `r2 = r3` (licznik bez zmiany). Dodatkowo `w64_race_update_hook` daje graczom broń AutoPilot (`+0xBE = 7`) na starcie wyścigu; restart wykrywany skokiem pozycji statku (>0x10000 w klatce); reset flagi `w64_ap_given` w menu (`w64_set_frame_wait(false)`).
- Uwaga: kod "SI wyłączona" blokuje całe `func_80020F30`, więc zatrzymuje też autopilota gracza.
- **Tarcza (Shield) – dla przyszłości:** timer = halfword +0 encji (150), hook wejścia `func_8003ED14` lub `0x8003EF30` (po `addiu v1,v0,-1`) mógłby ją utrzymać.
- Narzędzia: `recomp.sh`/`rsp.sh` szukają teraz exe także w `tools/` (folder `N64Recomp/build/Release` zniknął z dysku); ikony exe: `src/res/*.rc` + `*.ico`, `enable_language(RC)` w CMakeLists.

## 13. Floor Hugger (cheat id 16, "statki przylepione do toru") - zaimplementowane, do przetestowania
- Decyzja użytkownika: statki nigdy nie odrywają się od toru (wszystkie statki).
- **Struktura statku** (stride 0x108, baza `*(0x800AA0A4)`): +0x08 wskaźnik sekcji toru (sekcja: +0x0C/0x10/0x14 pozycja środka, +0x8E indeks, +0x90 liczba), +0x10 flagi (0x4, 0x8 nad/pod płaszczyzną sekcji, 0x10, 0x20 przejście sekcji, 0x400), +0x14/18/1C wektor orientacji, +0x44/48/4C pozycja, **+0x54/58/5C prędkość**, **+0x64/68/6C przyspieszenie** (siła/masa, +0x82 = masa), +0xBE broń, +0xC6 licznik autopilota, +0x104 funkcja sterowania.
- **Fizyka w `func_8001DB1C`** (s0 = statek, s2 = wpis sekcji toru, 0x14 B, flaga +0xF&1): wpis ma **normalną toru jako 3 × s16 pod +8/+A/+C**. Siła (stos 0x30/0x34/0x38 = X/Y/Z): `n<<14 / h` (h = wysokość nad torem z `func_8001CEC4`, min 0x4B), minus `n<<6` → sprężyna zawisu `n*(16384/h − 64)`, równowaga przy h = 256; **grawitacja = `+0x7530` (30000) do Y** w `0x8001E0F8` (oś Y w dół); dodatkowo `+ (y_sekcji − y_statku)<<6` do Y; gdy statek >0x2C0 nad środkiem sekcji: `+0x48 += 0x50`, prędkość Y /2. Siła/masa → +0x64/68/6C, potem `+0x54/58/5C += przyspieszenie`.
- **Kolizje ze ścianami:** `func_80024BF4` (kolizja z krawędziami sekcji), `func_800248D8` (odbicie: prędkość `-= v>>3`, + efekty/dźwięk).
- **Hook Floor Hugger:** `func_8001DB1C @0x8001E0F8` (przed dodaniem grawitacji): jeśli `w64_cheat(16)`, wektor grawitacji 30000 jest kierowany wzdłuż `−n/|n|` (X: `[sp+0x30] +=`, Y: `r3 += gy − 30000`, Z: `r5 +=`). Na płaskim torze daje to oryginalne +30000 w Y. Zakładamy, że normalna wskazuje od powierzchni w stronę statku (zgodnie z kierunkiem siły zawisu).
- Jeśli statki się dziwnie zachowują: sprawdzić znak normalnej (zmienić `-nx` na `+nx` itd.) i skalę siły.

## 14. Autoload wyłączony, a rekordy są w grze - dlaczego
- `w64_autoload` (hook w funkcjach stanu ekranu tytułowego 0x8005960C/0x8005BFE8/…) to **skrót**: czyta `wipeout64_pak.bin` bezpośrednio i woła `func_80059F44/59D38/59D64/5A0F8`. Gra ma też **własną, natywną ścieżkę** wczytania z Controller Paka przez emulowane SI: maszyna stanów pak-a `func_8005B2D4` (wołana co klatkę) → `func_8005A45C` (czeka na pak, limity czasu) → `func_8005A314(1,1,1,0)` (rozruch wczytuje 3 z 4 sekcji; czwarty argument 0, `func_8005A0F8` nie jest stosowana), `func_8005AC14` tylko rysuje komunikaty ("…DAMAGED."), nie waliduje danych; ręczne wczytanie z menu: `func_80057528` (adres 0x80057FD8) → `func_8005A314(1,1,1,1)` (wszystkie sekcje). Korekta z 29.12.2026, dowody w doc 87 §2.2: natywna ścieżka stosuje dane bez sumy kontrolnej i bez sprawdzenia zakresów.
- Wyłączenie autoload (`autoload_off.txt`) blokuje tylko skrót; natywne wczytanie nadal czyta pak (stąd rekordy). Skrót powstał, bo transfery SI desynchronizowały odczyt pada (patrz komentarz w `w64_autoload`).
- Zapis: plik `wipeout64_pak.bin` zmienia się też przy wyłączonym autoload (zapis natywny gry przez SI), natomiast nasz skrót `w64_race_exit`/`w64_autosave` wymaga `w64_load_result` 1 lub 2, ustawianego tylko przez `w64_autoload`.
- Wniosek: opcje launchera sterują tylko "szybką" ścieżką; z obiema wyłączonymi działa oryginalna obsługa karty pamięci gry.

## 15. Tempo gry (cheat 15): dlaczego przyspieszenie nie działało i poprawka
- Zwolnienie: `w64_set_frame_wait` zapisuje do `D_80003CA8` (0.0165 s / mnożnik) - scheduler czeka dłużej, więc klatki idą wolniej. Działa dla < 100 %.
- Przyspieszenie przez skrócenie tego czasu **nie działało**: klatki są ograniczone odświeżaniem 60 Hz (vsync/RT64), więc scheduler nie dostaje ich szybciej niż 60/s, a logika i tak szła co drugą klatkę (30 kroków/s).
- Poprawka: w `w64_race_update_hook` dla > 100 % akumulator `ts_acc += gs/200` na klatkę; krok logiki wykonywany, gdy ≥ 1 (normalnie co 2. klatka = 100 %; w każdej klatce = 200 %, 60 kroków/s); pozostałe klatki są pomijane (rysowanie interpolowane). Maksimum 200 % (więcej wymagałoby kilku kroków logiki na klatkę). Suwak w launcherze 25-200 %.

## 16. Ekran tytułowy: kolorowa linia przy dolnej krawędzi

- Tło PRESS START to kafelki Sprite2D 32x30 (10 kolumn x 8 wierszy). Diagnostyka rysowania przy dolnej krawędzi pokazała, że linię (czerwono-zieloną, x ok. 96-130 z 320) wnoszą kafelki x=96..160, y=210..240: ostatni wiersz ich tekstury zawiera kolorowe dane (na konsoli ukryte przez overscan).
- Poprawka: w `rt64_gbi_extended.cpp` (s2dDraw) dla kafelków 32x30 przy lry>=950 próbkujemy 29 z 30 wierszy (dtdy*29/30), czyli rozciągnięcie o ok. 1 px. Kopie: `.bak_pre_bottomfix`.
- Wymaga `.\build.bat`.

## 17. Kreski po lewej stronie znaków (inicjały, cyfry autopilota)

- Czcionka to atlas CI4 (np. img=1CD580, stride 128); każdy glif to osobny sprite S2D z `offsetS`. Dla 4 bpp RT64 ładuje dane jako 8-bitowe (bajty), więc nieparzysty `offsetS` zaczynał ładowanie od parzystego teksela: pierwsza kolumna była pikselem sąsiedniego znaku, a glif przesunięty.
- Poprawka w `rt64_gbi_extended.cpp` (s2dDraw): `w64Ex = offsetS & 1` (tylko 4 bpp); ładowanie od `offsetS - w64Ex`, `setTileSize` i `uls` przesunięte o `w64Ex` (także dla flipX), `rowBytes` liczone z `width + w64Ex`. Kopia: `.bak_pre_oddfix`. Wymaga `.\build.bat`.
- KOREKTA (po teście): kreska = kolumna -1 glifu (np. cyfra "4" autopilota: sprite 13x12, off=203, atlas 1CEBA0, kolumna -1 to prawa krawędź sąsiada). W RT64 próbka to (s - tile.uls), więc przesunięcie uls kafla i uls prostokąta o to samo się znosiło. Poprawnie: tile uls=0, lrs=(width-1+ex)<<2, a przesunięcie ex tylko w uls prostokąta (+10 = ok. 0.3 texela przeciw wyciekowi filtra). Diagnostyki (glyph_diag.txt, texrect_diag.txt) usunięte.

## 18. Podpowiedź kodu (strzałki) na ekranie menedżera pamięci

- Ekran = `func_80063274` (wywoływana z `func_8005B2D4` tylko przy fladze `0x800950F8` != 0; a0 = 0x8009B9D0). Hak na wejściu: `w64_cheat(100)` stempluje `w64_pak_screen_ms` (main.cpp).
- RT64 (`rt64_gbi_extended.cpp`, `w64DrawPakArrows`, wołane z `s2dDraw`) gdy stempel jest świeży (<300 ms) rysuje raz na klatkę prostokątami (kolor prymitywu żółty, combiner tylko prim) 8 strzałek: góra góra dół dół lewo prawo lewo prawo, y=884..916 (jedn. 4x), wyśrodkowane. Kod nadal wpisuje się klawiaturą w launcherze (zakładka Kody).
- Wymaga: `.\build_clean.bat --recomp` (hak) albo `recomp.sh` + `build.bat` + `build_module_mingw.bat --keep-tools`. Kopie: `.bak_pre_pakarrows`, `main.cpp.bak_pre_pakcode`, `gen_toml.py.bak_pre_pakcode`.

## 19. Pominięcie ekranu "INSERT THE RUMBLE PAK ... PRESS A TO CONTINUE" po ręcznym wczytaniu

- Ręczne wczytanie/zapis = `func_80057528` (maszyna stanów, stan w `0x800950C8`, tablica skoków `0x80003098`). Ekran z napisami `0x80002F08..0x80002F48` to blok od `0x80058690`; po wciśnięciu A (bit 0x8000 w `0x800C5904`) gra wykonuje: `func_800518C0(slot)`, `func_80049D08` (ContRescan), `0x800950D0=0`, `osContStartReadData(0x8009B9D0)`, `osContGetReadData(0x800AA108)`, stan `0x800950C8=0`.
- Hak w `gen_toml.py` (before 0x80058690) wykonuje to samo od razu i skacze do `L_80059058`, więc komunikat nie jest rysowany i nie trzeba nic wciskać. Wymaga `recomp.sh` + build modułu (`build_clean.bat --recomp`). Kopia: `gen_toml.py.bak_pre_pakcode` (sprzed haków menedżera i Rumble Pak).

## 20. Przełączanie pełnego ekranu (F11 / Alt+Enter)

- Gdy launcher startuje grę w pełnym ekranie (`cfg.wm_option = Fullscreen` → RT64 `setFullScreen`, natywnie), `SDL_SetWindowFullscreen` w main.cpp nie widział tego trybu (flaga SDL_WINDOW_FULLSCREEN_DESKTOP = 0) i tylko migał pasek zadań. Teraz F11/Alt+Enter przełącza `wm_option` Windowed<->Fullscreen przez `set_graphics_config` (render_context.cpp: `update_config` → `app->setFullScreen`). Wymaga `.\build.bat`. Kopia: `main.cpp.bak_pre_fsfix`.

## 21. Pula losowych broni (launcher, zakładka Kody)

- Losowanie broni po podniesieniu bonusu: `func_80043A08(statki, idx)`: `rand & 7` -> tablica skoków `0x80001F00`: 0 i 7 = Missiles (2), 1 = Rockets (1), 2 = Electro Bolt (5), 3 = Mines (3), 4 = Thunder Bomb (14), 5 = Quake Disruptor (12), 6 = broń drużynowa (`func_80040984`: 15/16/17/18/19). Pętla losuje ponownie, gdy wynik == poprzednia broń (`ship+0xBF`). Zapis: `ship+0xBE` i `ship+0xBF`. Wywoływana z `0x800274D0/0x800275A0/0x80027780` (nieskończone bronie) i `0x8004040C/0x800404DC` (bonusy).
- Port: hak w `gen_toml.py` przed `0x80043A4C` (początek pętli losowania). Gdy `w64_cheat(17)` (maska, bit = numer broni) != 0 i statek jest graczem (indeksy `0x800A5E2C`, `0x800A9F8C/90/94`, ograniczone liczbą graczy `0x800C5B30`), wybiera losowo z maski (własny xorshift, bez warunku „inna niż poprzednia”), zapisuje `+0xBE/+0xBF` i skacze do `L_80043ACC`. SI losuje po staremu.
- `main.cpp`: nowy klucz `weaponpool` (id 17) w `cheats.txt`. Launcher: checkbox „Pula losowych broni” + okno wyboru; stan w `launcher_pool.txt` (`on=`, `mask=`), do gry trafia `weaponpool=<maska>` tylko gdy opcja włączona. Co najmniej jedna broń musi być zaznaczona. Domyślna pula gry: 1, 2, 3, 5, 12, 14.
- Wymaga: `recomp.sh` -> `build.bat` -> `build_module_mingw.bat --keep-tools` (lub `build_clean.bat --recomp`). Niezweryfikowane w grze.

- Aktualizacja: pula dotyczy WSZYSTKICH statków (gracze i SI; flaga `hum` w haku zawsze 1). Bronie drużynowe (15-19) można ustawić w puli dla dowolnego statku; działanie na „obcych” statkach niesprawdzone w grze (jak w `sel_wep`).
- Wagi (aktualizacja): zamiast zaznaczania - suwak wagi 0..10 na broń (0 = nie wypada), szansa = waga / suma wag. Domyślnie jak w grze: Missiles 2, Rockets/Mines/Electro/Quake/Thunder po 1. Format: `launcher_pool.txt` (`on=`, `w<id>=<waga>`), do gry: `weaponpool=<maska>` + klucze `pw<id>=<waga>` w `cheats.txt` (silnik: `w64_cheat(20+id)`). Hak losuje ważenie własnym xorshiftem.

## 22. Zasięg rysowania statków (statki SI pojawiają się za późno)

- `func_800110A0` (DrawShips) liczy dla każdego statku odległość od kamery (`func_8001CEC4`, w `s2`). Progi na stosie: `sp+0x1D8` = zasięg (1P `0x4B0`, 2P `0x3E8`, 3–4P `0x1C2`), `sp+0x1D4` = próg LOD (1P `0x320`: bliżej = model `+2`, dalej = `+4`).
- Statek dostaje flagę „w zasięgu” (`ship+0x10 |= 0x200`, `ship+0xFE+gracz = 1`) dopiero gdy odległość < `sp+0x1D8`; flaga jest zerowana po przekroczeniu `0xB54` (histereza). Bez flagi statek nie jest rysowany – stąd „pojawianie się” z bliska.
- Port: hak `0x8001116C` mnoży `sp+0x1D8` przez `w64_cheat(18)`/100; hak `0x80011C64` ustawia górną granicę na `sp+0x1D8 + 1700` (jak w oryginale 0x4B0→0xB54). Launcher: „Zasięg rysowania statków” 120–600% (klucz `shipdraw` w `cheats.txt`, domyślnie wyłączone). Próg LOD niezmieniony.
- Niezweryfikowane w grze. Wymaga `recomp.sh` -> `build.bat` -> moduł (`build_clean.bat --recomp`).

## 23. Zakładka Kody: grupy i nazwy; pliki tworzone obok exe

Grupy w launcherze: **Odblokowania** (Odblokuj Piranha II / tor Velocitar / wszystkie challenge), **Bronie** (Nieskończone bronie, Podwójne obrażenia, Pula losowych broni, Wybór broni klawiszami), **Statek i wyścig** (Nieskończona energia, czas, autopilot, Heaven or Hell, Floor Hugger, mnożnik prędkości), **Przeciwnicy (SI)** (SI: bez ruchu, SI: bez broni), **Świat i kamera** (Tryb nocny, Wolna kamera, Tempo gry). Zasięg rysowania statków jest w zakładce Obraz.

Pliki tworzone/używane obok exe: `w64_config.ini` (ustawienia launchera), flagi `fps30.txt`, `vulkan.txt`, `d3d12.txt`, `draw_sections.txt`, `autosave_off.txt`, `autoload_off.txt` (tworzone/usuwane przez launcher wg ustawień), `cheats.txt` (kody dla gry, usuwany/zapisywany przez launcher), `launcher_pool.txt` (pula broni), `launcher_weapons.txt` + `sel_wep.txt` (wybór broni klawiszami), `free_cam.txt` (klawisze wolnej kamery), `launcher_codes.txt` (odkrycie zakładki Kody), `launcher_lang.txt` (język), `wipeout64_pak.bin` (zapis gry/Controller Pak), diagnostyka: `crash_log.txt`, `hang_log.txt`, `cheats_log.txt` (`libultra_stubs.cpp`), oraz ręczny `dump_textures.txt` (włącza zrzut tekstur do `texture_dump/`).

## 24. Ostrzeżenia z build_clean (2026-12-25)

Pełna budowa dała 54 unikalne ostrzeżenia (69 linii). Wszystkie pochodzą z cudzego kodu: `Zelda64Recomp/lib` (N64Recomp, N64ModernRuntime/librecomp/ultramodern, RT64 + zstd – m.in. `-Wsign-compare` w `rsp_vu_impl.hpp`, nieużywane zmienne), jedno z `third_party/imgui`. W naszym kodzie (`src/`, `module/`, hooki) ostrzeżeń nie ma. Poprawione: `imgui_widgets.cpp:4703` (`empty_string` bez inicjalizacji – teraz `= 0`; kopia `.bak_pre_warn`). Reszty (kod bibliotek Zelda64Recomp/RT64) nie zmieniamy – nieszkodliwe, a edycje zniknęłyby przy aktualizacji bibliotek.

## 25. Pliki obok exe – po uporządkowaniu (2026-12-25)

Wcześniej launcher i gra tworzyły kilkanaście plików txt. Teraz zostają:

| Plik | Kiedy powstaje | Zawartość |
|---|---|---|
| `w64_config.ini` | po „Zapisz” w launcherze | sterowanie, obraz, dźwięk, zapis (czytane przez silnik) |
| `w64_launcher.ini` | po zapisaniu ustawień/kodów, język | sekcje: `[launcher]` (lang, codes), `[cheats]` (czytana przez grę co ~1 s), `[pool]`, `[weapons]`, `[sel_wep]` (tylko gdy „Wybór broni klawiszami” włączony), `[freecam]` |
| `wipeout64_pak.bin` | zapis gry (Controller Pak) | dane zapisu |
| `crash_log.txt`, `hang_log.txt` (+ `hang_log.old.txt`) | tylko przy awarii / zawieszeniu | diagnostyka (stosy z nazwami funkcji; w `hang_log.txt` także stan schedulera gry; ręcznie F12; po przekroczeniu 512 KB stary plik trafia do `hang_log.old.txt`; doc 89) |
| `dump_textures.txt` | tylko ręcznie (flaga deweloperska) | włącza zrzut tekstur do `texture_dump/` |

Usunięte: `fps30.txt`, `res_2x.txt`, `res_original.txt`, `vulkan.txt`, `d3d12.txt`, `draw_sections.txt`, `autosave_off.txt`, `autoload_off.txt` (nieużywane duplikaty `w64_config.ini`), `launcher_ultimate.txt`, `cheats_log.txt`, `launcher_lang.txt`, `launcher_codes.txt`, `launcher_pool.txt`, `launcher_weapons.txt`, `sel_wep.txt`, `free_cam.txt`, `cheats.txt`. Przy pierwszym uruchomieniu nowego launchera `legacy_migrate()` przenosi treść starych plików do `w64_launcher.ini` i kasuje stare pliki.
Implementacja: pomocnicze funkcje `w64cfg::ini_read/ini_find/ini_write/ini_save_section/ini_kv_set/ini_get` w `src/w64_config.h`; silnik czyta sekcje w `w64_cheat`, `w64_fc_keys`, `w64_sel_wep_lookup` (`main.cpp`). Kopie przed zmianą: `*.bak_pre_ini`.

## 26. Przygotowanie do publikacji na GitHub (2026-12-25)

- Katalog główny ma `.gitignore` typu whitelist (ignoruje wszystko, dopuszcza tylko nasz kod, skrypty, `docs/` oraz `port/Wipeout64Recomp/{src,module,rsp/aspMain.toml,third_party,CMakeLists.txt,*.bat,*.sh,*.ps1}`). Wykluczone m.in.: ROM, `RecompiledFuncs/`, `asm/`, `rsp/asp_text.bin`, `rsp/aspMain.cpp`, `docs/pseudo_c/`, `docs/db.json`, `docs/docs_wipeout64.zip`, ikony `src/res/*.ico`, `*.bak*`, logi, `tools/*.exe`.
- Dodane: `LICENSE` (MIT), `README.md` (EN), `README.pl.md`, `THIRD_PARTY.md`; stary README (mapa ROM-u) → `docs/README_rom_mapa.md`.
- `CMakeLists.txt`: zasoby ikon (`.rc`) tylko gdy istnieją pliki `.ico` (ikon nie ma w repozytorium).
- Test reguł: lista plików projektu przepuszczona przez `git add -A -n` w czystym katalogu (cloud) – dodane tylko pliki z whitelisty. Repozytorium zakłada i wypycha użytkownik (`git init`, `git add .`, `git status` do przejrzenia, `git commit`, `git push`).

## Liczba okrążeń – przywrócona (2026-12-26)
Launcher: Kody → „Liczba okrążeń” (1–5 [było 1–9, patrz korekta na końcu], ini `laps=N`, 0 = wg gry). Hak `gen_toml.py` w `func_80029A70` przed `0x80029B64` nadpisuje `v1` (r3) wartością `w64_cheat(9)` zaraz po `lbu v1,0xF(t0)` [V: reszta kodu używa v1 jako liczby okrążeń: `+5`, `−1`→`+4`, `0x800A5E30`]. Zakres 1–9 (powyżej 9 – nieznane tablice czasów/HUD [?]). W menu gry opcji okrążeń nie ma [I: brak napisu LAPS w ROM]. Wymaga `.\build_clean.bat --recomp`. Kopie: `gen_toml.py.bak_pre_laps`, `launcher.cpp.bak_pre_laps`.

**Poprawka po teście (Phantom, ustawione 2 – bez efektu):** sama zmiana `frontendOptions+0xF` (`+4/+5` struktury wyścigu) nie wystarcza – logika mety porównuje okrążenie statku (`ship+0xCA`) z tabelą `D_80091DE0[klasa]` (2,3,4,5; klasa = `options+4`, doc 24). Hak ustawia też `D_80091DE0[klasa] = laps`.

**Crash przy 9 okrążeniach [V] i rekordy (test użytkownika, 2026-12-26):** `func_80028AE4` i `func_8004F0C8` indeksują tablice `0x80091C44` / `0x80091C64` wartością `D_800A5E30` = laps−1; każda ma tylko **8 wpisów** (wartości 0x800… / 0x9538…; za nią śmieci) → 9 okrążeń = indeks 8 → crash przed startem. Maks. 8 (suwak i hak).
Rekord wyścigu: `func_8006AFF0` (porównanie z rekordami): rekord okrążenia przy `0x8006B0B4`, rekord wyścigu przy `0x8006B278–0x8006B27C` (suma czasów okrążeń `0x20($t0)` < tabela`+4`, ustawia flagi `+0x48/+0x49` bit 2). Hak `before_vram = 0x8006B27C`: przy aktywnym cheacie `v0 = 0` → rekord wyścigu nie jest zapisywany; rekord okrążenia bez zmian [I – nie sprawdzone w grze].

**Korekta (test: crash także przy 8) [V/I]:** teza o tablicach `0x80091C44/64` była błędna – mają 8 wpisów (indeksy 0–7 poprawne), indeks 8 czyta sąsiednią tablicę, nie śmieci. Prawdziwy limit: **czasy okrążeń statku leżą w `ship+0xD0 + 4*i`** (`func_8002D350` 0x8002E2F4–0x8002E328, 0x8002E520), liczba wpisów = `D_80091DE0[klasa]` (max 5 w grze → `+0xD0..+0xE0`). `ship+0xE4` to licznik używany przez zachowania statku (doc 34), więc ≥6 okrążeń nadpisuje go (+ licznik okrążenia `ship+0xCA` sięga laps+1) → crash (crash_log: R9=9, odczyt gościnnego adresu 4 = wskaźnik NULL+4). Maks. cheatu = **5** (jak najdłuższy wyścig w grze). Więcej wymagałoby przeniesienia pól statku [?].

---

## Dodatek: sekwencje przycisków wbudowanych kodów gry (`func_80027648`) [V odczyt kodu; nazwy przycisków [I]; nie testowane w grze [N]]

Mechanizm: `func_80027648` odczytuje aktualny stan pada 1 (`half 0x8009BD24`), poprzedni (`0x800AAED0`), wylicza nowo wciśnięte bity `nowe = cur & (cur ^ prev)` → `0x80091C2C`. Jeżeli `nowe ≠ 0`, historia 16 półsłów pod `0x800AAEF8` przesuwa się o jeden wpis (indeks 0 = najnowszy), a `hist[0] = nowe`; gdy wciśnięte jest jednocześnie `0x2030` (Z+L+R), do `hist[0]` dodawane jest `0x2030`. Wpisy: `0x2034` = Z+L+R + **C-dół** (bit 0x4), `0x2032` = + **C-lewo** (0x2), `0x2031` = + **C-prawo** (0x1), `0x2038` = + **C-góra** (0x8) – przy standardowym układzie bitów N64 (Z=0x2000, L=0x20, R=0x10) [I]. Przy wykryciu kodu `half 0x80091C22 = 0xFF` (licznik/komunikat potwierdzenia [?]).

Sekwencje (od najstarszego do najnowszego wpisu, **przy trzymanych Z+L+R**; CG=C-góra, CD=C-dół, CL=C-lewo, CR=C-prawo):

| flaga | kod | sekwencja | warunek |
|---|---|---|---|
| 0x80091C24 (amunicja, losowa kolejna broń) | 1 | CD CD CL CL CR CR CG | `word 0x80092180 == 1` i `word 0x800AA024 == 0` [V] |
| 0x80091C26 (energia) | 2 | CG CD CL CR CG CD CL CR | jak wyżej |
| 0x80091C27 (czas) | 3 | CG CR CL CD CG CR CL CD | jak wyżej |
| 0x80091C2A (tor Velocitar; + bajt `0x80093249`) | 4 | CL CR CG CR CL | `word 0x80092180 == 4` i `word 0x8009238C == 1` [V] |
| 0x80091C29 (wszystkie statki; + bajt `0x800933C9`) | 5 | CD CD CD CD CR CG CL | jak kod 4 |
| 0x80091C28 (podwójne obrażenia; + bajt `0x80092F14 = 1`) | 6 | CL CR CD CL CR CD CG | jak kod 4 |

Uwagi: kod 1 przy włączeniu od razu wywołuje `func_80043A08` (losowanie broni dla statku gracza `word 0x800A5E2C`). `word 0x80092180` = `g_gameState` (doc 03: 0 start, 1 wyścig, 4 menu) – ustawiany na 1 w `StartRace` (`func_80052E40`, tam przy `g_gameType != 0` zerowane są flagi `0x80091C24/26/27`) i na 4 w `func_8006CC4C` [V]; `word 0x800AA024` = `g_gameType` (0 = zwykły wyścig [I]); kody 1–3 działają więc **w wyścigu (stan 1) w trybie 0**, kody 4–6 **w menu (stan 4)** przy `word 0x8009238C == 1` (znaczenie [?]). Powyższe to **odczyt kodu**, nie test: zgodność z ogólnie znanymi kodami do Wipeout 64 niezweryfikowana [N]. Przy portowaniu pada na PC trzeba zmapować Z, L, R oraz cztery C-przyciski (są już używane w launcherze/engine – patrz doc 80/81).

## Korekta 2026-12-27: `options+0xF` = numer toru, nie okrążenia
Bajt `frontendOptions+0xF` to najmłodszy bajt słowa `g_trackIndex` (`+0xC`, big-endian), czyli numer toru. Dawny hak liczby okrążeń nadpisywał go (r3), co przesuwało start na Velocitar (tablica `0x8008AE48[tor]`) – patrz doc 84 §13dl. Teraz hak ustawia tylko `D_80091DE0[klasa]`. Zdania w tym doc, że `+0xF`/`+4`/`+5`/`0x800A5E30` to liczba okrążeń, są nieaktualne.

## 27. Opcja „Zasięg terenu i obiektów wokół toru" (2026-12-29)
Zakładka **Obraz** launchera, suwak 100–300% (domyślnie 200%): jak daleko od toru gra rysuje scenerię (budynki, skały, drzewa, obiekty tła). Zapis: `far_scenery=<n>` w `[video]` pliku konfiguracji (`w64_config.h`), silnik odczytuje przez `w64_cheat(101)`, haki w `func_8001A560` (`gen_toml.py`) mnożą promień list obiektów sekcji. 100% = oryginał, 200% = dotychczasowe zachowanie (wcześniej na sztywno ×2), tylko 1 gracz. Zmiana działa po uruchomieniu gry z launchera; zmiana haków wymaga `.\build_clean.bat --recomp`. Szczegóły, pomiary i ograniczenia: doc 84 §13dt, §13do–13ds oraz doc 78.
