# Moduły (oryginalne pliki źródłowe)

Nazwy plików pochodzą z napisów assert/błędów w ROM (np. `Race.c`, `hud.c`, `frontend.c`). Granice to zakresy adresów (kompilator układał funkcje plik po pliku).

| od | moduł | funkcji | opis |
|---|---|---|---|
| 80008C40 | sys | 0 | Pułapka błędu (j self) |
| 80008C50 | audio.c | 10 | Start audio: sterta audio + konfiguracja syntezatora, DMA audio |
| 800094D0 | gfx.c | 7 | Inicjalizacja grafiki (bufory DL, kolejki) |
| 80009E70 | Scene.c | 21 | Ładowanie scen/obiektów (LoadPrm), listy obiektów |
| 8000E920 | mem.c | 6 | Alokator sterty (HeapInit/HeapAlloc/HeapFree) i drobne pomocnicze |
| 8000ED50 | files.c | 8 | Obsługa plików (nazwy, porównania) |
| 8000F194 | Error.c | 2 | Obsługa błędów |
| 8000F220 | input.c | 3 | Start wątku pada, odczyt kontrolerów |
| 8000F7E0 | trackload | 1 | Loader zasobów toru (chunki z WAD: tekstury, sekcje, listy) |
| 8000FB74 | Init.c | 9 | Strumień danych z WAD, dekompresja (Tim), tekstury, palety |
| 800110A0 | scenedraw | 4 | Rysowanie sceny wyścigu: statki, obiekty, tło, tor |
| 80014054 | objutil | 16 | Narzędzia list obiektów i dźwięku |
| 80015020 | Track.c | 19 | Wczytanie toru: wierzchołki, ściany, sekcje, lista widoczności |
| 800183B0 | Initrace.c | 6 | Inicjalizacja checkpointów i wyścigu |
| 80019010 | Wadfile.c | 8 | Dostęp do plików w WAD (ROM), układ pliku |
| 80019780 | Skeleton.c+mathlib | 9 | Szkielety obiektów + podstawowa biblioteka wektorów/macierzy |
| 8001A028 | Radscn.c | 1 | Promienie/widoczność obiektów w sekcjach |
| 8001A560 | Dynam.c | 52 | Dynamika statków: fizyka, zawieszenie, napęd, kolizje z torem |
| 80023FEC | collide.c | 25 | Kolizje statek-statek, statek-ściana, pociski |
| 80029790 | Race.c | 7 | Start i konfiguracja wyścigu (RaceInit), zegar, pozycje |
| 8002B91C | hud.c | 15 | Interfejs w wyścigu: liczniki, napisy, tabele wyników |
| 80034290 | loader/Tim/gfx2d | 11 | Ładowanie tekstur Tim, rysowanie 2D, klatka DL |
| 80035B30 | gfx2d-text | 9 | Rysowanie tekstu i sprite'ów |
| 80036A40 | entities | 79 | Logika encji wyścigu: statki, bronie, power-upy, AI, efekty |
| 80049720 | pad.c | 14 | Wejście: pady, wibracje (Rumble Pak), wątki odczytu |
| 8004A030 | game.c | 6 | Główna pętla gry (GameThread), stany gry, wyścig: update/render |
| 8004D470 | trackfx | 33 | Efekty toru: animowane tekstury, woda/lawa, per-tor |
| 8004F0C8 | drawlist | 12 | Pomocnicze listy rysowania (DL), alokacja DL |
| 80050A6C | plasma.c | 6 | Efekt plazmy / tła |
| 800518C0 | frontend.c | 123 | Menu (frontend): wybór gry, statków, toru, opcje, zapis |
| 80066130 | n64init.c | 2 | Inicjalizacja N64: wątki, PI, start gry |
| 800664A0 | Particle.c | 41 | Cząsteczki i efekty |
| 8006B2D0 | frontend2 | 13 | Ekrany końca wyścigu, rekordy, wyzwania |
| 8006E8F8 | Racefunc.c | 18 | Pauza i ekran ukończenia wyścigu |
| 8006F578 | inspect.c | 8 | Wczytanie danych AI (obrażenia, statki AI) |
| 80070000 | misc2 | 14 | Różne: dźwięk 3D, pomocnicze efekty |
| 800722E4 | libm | 49 | Arytmetyka 64-bit, biblioteka matematyczna |
| 800733C8 | audiolib | 59 | Biblioteka audio (syntezator, sekwencer, DMA audio) |
| 80076660 | libultra | 119 | libultra: wątki, kolejki, VI, PI, SI, SP/DP, timery |
| 8007DB10 | libc | 13 | memcpy, strlen, sprintf (vfprintf), formatowanie liczb |
| 8007F7E0 | libultra2 | 120 | libultra: dalszy ciąg (sterowniki, DMA, pady) |
