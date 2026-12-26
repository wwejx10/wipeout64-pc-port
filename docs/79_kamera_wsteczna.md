# 79. Kamera wsteczna (C-prawo) i widok z kokpitu

Status: **działa i przetestowane w grze (1–4 graczy)** [V test 2026-12-26]. Dodatek portu – oryginalna gra nie ma kamery wstecznej.

## Sterowanie
Przytrzymany **C-prawo**: klawiatura `L` (gracz 1), pad **R1** (`pad:rightshoulder`, jak „look backwards" w WipEout Omega Collection – gamepressure.com) dla każdego gracza; bind `CRIGHT` w `w64_config.ini` / zakładka sterowania w launcherze. Przycisk N64 C-prawo (0x0001) nie jest czytany w wyścigu przez `ReadPads` ([V] doc 12: tabela `D_8008A9F4`, preset wymuszony przez `w64_force_preset`), więc nie koliduje z grą. Kontroler k = gracz k.

## Jak gra wybiera kierunek rysowania toru [V z kodu]
- `func_80028A10(kamera, &kąt)` liczy kąt kamery (`cam+8`, 12 bitów) względem kierunku toru w sekcji kamery (`cam+4`) i zwraca kod: **1** przód (±0x200), **4** prawo (0x200..0x600), **8** lewo (−0x600..−0x200), **2** tył (|kąt| ≥ 0x600).
- `DrawTrackForPlayer` (`func_80017760`): kod 1 → `func_80016E34(…, a3 = 1)` idzie po wskaźnikach „następna" (`+8`); kod 2 → ścieżka 0x80017D28 z `a3 = 2` → po wskaźnikach „poprzednia" (`+4`), liczba sekcji `ds − 2`; kody 4/8 → podział liczby sekcji między przód i tył wg kąta (0x80017E1C).
- Przy kącie kamery przesuniętym o 0x800 (180°) gra sama rysuje tor do tyłu.

## Implementacja
`libultra_stubs.cpp`: `w64_rv_begin/end` (tablica `w64_rv[4]`), `main.cpp`: `w64_rear_held(gracz)` (stan przycisku z `get_input`).
Na końcu `w64_rr_begin` (po interpolacji 60 FPS i wolnej kamerze), dla każdego gracza z wciśniętym C-prawo (kamera `0x800CBAF0 + 0x1C*k`, statek: `D_800A5E2C` dla gracza 1, `0x800A9F8C + 4*(k-1)` dla 2–4):
1. pozycja kamery = pozycja statku + 15% drogi do kamery pościgowej,
2. macierz kamery: wiersze „prawo" i „przód" ze znakiem minus (obrót 180° wokół „góry"),
3. `cam+8 += 0x800` (kod 2 w `func_80028A10`),
4. sekcja startowa `cam+4` = sekcja gry przesunięta o 5 w przód (`+8`) [heurystyka I].
Na początku `w64_rr_end` stan jest przywracany. Maska graczy w kamerze wstecznej: `0x807FF204` (bit k = gracz k; zerowana w `w64_rv_end`).

## Ukrywanie własnego statku i poświaty silnika (haki w `gen_toml.py`)
Obie poprawki działają per widok (widok = `(a3 − 0x800CBAF0)/0x1C` w `DrawShips`, parametr `r21` w `func_80071E9C`), więc statki i poświaty innych graczy zostają widoczne.
- **Model własnego statku:** hak w `DrawShips` (`func_800110A0`) przed `0x80011610` pomija blok rysowania statku (jak gra w widoku z kokpitu: `0x1C0(sp) = 0` → skok 0x800115F4) [V test].
- **Poświata/smuga silnika (gwiazda z promieniami):** rysuje ją `func_80071E9C(a0, a1, widok)` wołana przez `func_80044B58` – dla każdego statku `r18` woła `func_800719D8` (smuga z historii pozycji `*(0x800F4860)+ship*0xBA0+0xA0C`). Hak przed `0x80072150` pomija to wywołanie dla własnego statku gracza z maski [V test: F3 na `func_80044B58` chował poświatę; hak potwierdzony w 1p i 4p]. Uwaga: `func_8006FC50` (dźwięk silnika, `0x80073BE4/73CB4`) to osobna rzecz – nie ruszana.

## Widok z pierwszej osoby (kokpit) w grze [V z kodu]
- `func_8001B084` (kamera pościgowa) czyta `D_800C5B79`: `1` → `ship+0x10 |= 4` i handler `0x8001AF88` (kokpit: pozycja statku + przesunięcie, orientacja z kątów statku `ship+0x74/76/78`), `0` → bit czyszczony i handler `0x8001ACAC`. Ten sam wzorzec w `func_800270F4`, `func_800283EC`. Zmiana widoku (C-up) przełącza bit `ship+0x10 & 4` i handler `D_800A1044` / `D_800A5E18/1C/20`.
- Czytelnicy bitu 4: `DrawShips` (statek gracza nie jest rysowany), `func_8003ED14` (efekt Shield przechodzi na zmienne ekranowe `0x800AD6xx`), `func_8006FC50` (głośność dźwięku silnika), `func_800721A0` (historia pozycji statku `func_800716D0`, tylko przy 1 graczu), `func_80048188` (flaga rysowania obiektu 3D względem statku). **Sama flaga nie chowa poświaty silnika** w układzie kamery wstecznej w 2–4 graczy – dlatego port używa własnych haków (wyżej), a nie ustawia tej flagi.

## Czego NIE robić (wnioski z prób)
- Ustawianie `ship+0x10` bit 4 dla wszystkich graczy w 2–4P chowa modele statków w widokach pozostałych graczy.
- Ukrycie `func_80048188` (F1), encji `func_800368E0`, efektów `8004DCAC…8004DFB0`, funkcji cząsteczek `80066C84…` nie zmienia poświaty; pominięcie `func_80043CC0`, `func_800443F4`, `DrawBackground` powoduje crash (psuje listę rysowania).
- Mapowanie tego samego klawisza na Z (lewy hamulec) i C-prawo powoduje, że statek skręca sam.

## Nie zbadane [?]
- Zmienna `D_80089AD8` (`0x80017B78`): gdy ≠ 0 i graczy < 3, inna ścieżka rysowania sekcji (`func_80016764`).
- Zachowanie w pauzie/intro wyścigu (kamera wsteczna działa tylko w oknie `w64_rr_begin/end`).
