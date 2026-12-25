# 11 – Timer checkpointu, logika w funkcjach rysujących i 60 FPS

Legenda jak w 08: **V** = odczytane z kodu / zmierzone, **I** = wniosek, brak pewności.

## 1. Timer checkpointu („CHECK") [V]
- Funkcja `func_800339C0` (HUD checkpointów, wołana z `func_8002D350` = rysowanie HUD, czyli z `RaceRender`) **sama odejmuje czas**: przy każdym wywołaniu `*(timer) = timer - 2` (0x80033C64). Jednostka: 1/60 s, więc przy 30 klatkach/s odjęcie 2 daje czas rzeczywisty.
- Zmienne timera dla graczy 1–4: `D_800CDE90`, `D_800CE6B8`, `D_800CE6BC`, `D_800CE6C0` (wybór w 0x80033AB4–0x80033AE0).
- W tej samej funkcji: dodawanie czasu po checkpoincie (`timer += 60 * N`, 0x80033F98, tekst „EXTENDED TIME"), „OUT OF TIME" (0x8000170c), sygnał dźwiękowy co ≥100000 tików `osGetTime` (`D_800AB7C0/C4`), flaga pulsowania `D_80091CC8`.
- Wniosek: **logika gry (timer) leży w kodzie rysującym**. Port renderujący 60 razy na sekundę musi cofać zmiany po dodatkowych klatkach.

## 2. Inne zmiany stanu w `RaceRender` [V – pomiar różnic pamięci przed/po rysowaniu]
| Co | Gdzie | Uwagi |
|---|---|---|
| Liczniki HUD (migotanie, komunikaty) | `D_80091C40`, `D_80091DF0/F4` (+1 na klatkę), `D_80091DF8` (120 → 0) | `func_8002AA38`, `func_8002D350` |
| Pola statków zmieniane przy rysowaniu | ship +0xB4/+0xB8 (postęp na torze, +3/+4 na klatkę dla ~6 statków), +0xB0, +0xC8, +0x10, +0xFC | `func_800368E0` → funkcje encji/AI; błędne cofanie ich dawało „zaliczone okrążenie" na linii startu |
| Tablica encji (pociski, bronie), 0x34 × 0x48 bajtów, wskaźnik w `D_8009BEDC` | `func_800368E0` woła `(*(encja+0x44))(statki, a1, encja, kamery)` | aktualizacja + rysowanie w jednym; dublowanie dawało 2× prędkość pocisków |
| Licznik animacji tekstur `D_800BEFE4` | `func_8004DCAC` | +1 na rysowanie |
| Przewijanie tekstur (współrzędne UV w wierzchołkach) | bufory DL | −2 na klatkę; nie cofane (wizualne) |
| Timer checkpointu | patrz §1 | `D_800CDE90`, `D_800CE6B8–C0` |
Nie cofać: wskaźniki list wyświetlania (`g_dlWrite D_800A0EE0`, `g_skyDlWrite D_800AAE5C`, `D_800A0F34`, `D_800AA010–1C`, `D_800AAE00`) i bufory grafiki.

## 3. Pady (wątek `func_80049950`) [V]
- Scheduler (`func_80065DC0`, ok. 0x80065EBC) co N komunikatów VI, **gdy `D_800969B8 == 0`**, ustawia go na 1 i woła `osContStartReadData`; wątek pada po odbiorze wiadomości, jeśli flaga ≠ 0, woła `ReadPads` i zeruje flagę. Zablokowanie odczytu (pozostawienie flagi = 1) wiesza cały mechanizm: scheduler nie zleca nowego odczytu → gaz „zablokowany", brak sterowania. **Nie blokować.**
- `ReadPads` (`func_8000F274`) przy każdym odczycie: `D_8009BD24` (stan), `D_800AA0F0[gracz]` (poprzedni stan), `D_800AA0F8[gracz]` (zbocze „wciśnięto" = zmiana & stan, **nadpisywane przy każdym odczycie**), struktura gracza `D_800A9FA0 + 0x12*gracz` (+2 przebudowywane co odczyt: bity kierunków, +6/+0x10 poprzednie).
- Sterowanie statkami czyta te dane w kroku logiki (`func_80027648` PadUpdateAndCheats, z `RaceUpdate`), w 30 Hz.

## 4. Ramka gry i kamera [V]
- Scheduler (`func_80065DC0`, 0x80065EE8): czeka, aż `elapsed (D_800CBB64, float s) > D_80003CA8 (double, 0.034)`, potem wysyła komunikat klatki; to ustala 30 Hz. Port w wyścigu zapisuje tam 0.0165.
- Kamera gracza: struktura `D_800CBAF0 + 0x1C*i`, +0 → węzeł (pozycja +0x14/18/1C s32, ustawiana `VecSet3`, flaga zmiany +0x40), **orientacja w węźle nadrzędnym `*(węzeł+0x44)`** (macierz 3×3 s16 pod +0..+0x11, budowana `func_80019820` z kątów; flaga +0x40 węzła nadrzędnego). `func_80019CE0` przelicza łańcuch tylko przy fladze ≠ 0 i ją zeruje → przy modyfikacji stanu kamery trzeba ustawić flagi.
- Wskaźnik procedury kamery gracza 1: `D_800A1044` (`0x8001B084` = `CamHandler_Chase`; w intro wyścigu kamera dojazdowa).
- `g_shipArray D_800AA0A4` to **wskaźnik** do tablicy 16 statków po 0x108 bajtów (nie sama tablica).

## 5. Architektura 60 FPS w porcie (render 60, logika 30)
`libultra_stubs.cpp`, blok „60 FPS": hak na wejściu `RaceUpdate` pomija co drugi krok; na klatkach z krokiem rysujemy stan uśredniony (statki: pozycja + kąty; kamera: pozycja + macierz obrotu, z ustawieniem flag zmiany), a po każdym `RaceRender` (hak na `func_8004A0E0`) cofamy zmiany stanu z §2 na klatkach pomijanych. Wyłączenie: plik `fps30.txt`.

## 6. Broń i sterowanie – model zbocz przycisków [V]
- `ReadPads` (`func_8000F274`) buduje dla każdego gracza strukturę `D_800A9FA0 + 0x12*gracz`: **+2** = bity aktualnie wciśniętych akcji (0x4000 gaz, 0x2000 **strzał/użycie broni**, 0x8000, 0x1000, 0x800, 0x400, 0x200/0x80/0x40/0x20/0x10 kierunki i inne – mapowanie przycisków fizycznych przez tabelę `D_8008A9F4 + preset*0x20`), **+6** = poprzednie +2, **+4** = zbocze „wciśnięto" = `+2 & ~(+2 ^ +6)` (adres 0x8000F53C), **+0xC/+0x10/+0xE** = to samo dla analoga (0x8000F5C4).
- Strzał: `ShipBehavior_A` (`func_8002033C`) → `func_80027228` sprawdza `*(pad+4) & 0x2000` (zbocze), nie stan przytrzymania. Dlatego **trzymanie przycisku nic nie daje** – trzeba puścić i wcisnąć.
- Pola +4/+0xE są **nadpisywane przy każdym odczycie**. Odczyty zlecane przez scheduler zachodzą co ~16 ms (VI), a krok logiki co 33 ms → przy 60 FPS zbocze z pierwszego odczytu ginęło po drugim (strzał działał losowo). Poprawka: hooki w `ReadPads` przed 0x8000F53C i 0x8000F5C4 zatrzaskują zbocza (OR ze starą wartością) w wyścigu; po kroku logiki zużyte bity są kasowane (`w64_edge_consume`).

## 7. Dodawanie czasu za checkpoint a klatki pomijane [V]
- Dodanie czasu (0x80033F98) jest warunkowe: stan checkpointu to tablica bajtów `D_8009BC48` (zapis 0x800340F4: `tab[cp*4+gracz] = okrążenie statku`) oraz `D_800A9FF0[cp]` (tryb okrążeń). Przy 60 FPS render na klatce pomijanej dodawał czas i zapisywał znacznik, po czym przywracanie stanu cofało czas, ale **znacznik zostawał** – następny render nie dodawał już nic („mignęło 30 s i spadło").
- Poprawka: obie tablice dodane do przywracanych zakresów (`w64_state_ranges`). Na klatce aktualizacji dodanie czasu zachodzi jeden raz i zostaje.

## Miganie toru/terenu w 60 FPS (ROZWIAZANE)
- Objaw: teren/tor migal w calym wyscigu 4P i na starcie wyscigu 1P tylko przy 60 FPS (fps30.txt = brak migania). Nie zalezalo od vsync, API (D3D12/Vulkan), rozdzielczosci, tempa klatek ani dystansu rysowania.
- Przyczyna: `D_8008AEA4` (0x8008AEA4) to indeks podwojnego bufora wierzcholkow toru/nieba, przelaczany (^1) na koncu kazdego RaceRender (0x8004D414). `w64_state_store` cofal go po klatce pomijanej, wiec kolejna klatka pisala do bufora wciaz czytanego przez GPU.
- Poprawka: `w64_state_store` (libultra_stubs.cpp) przy przywracaniu zachowuje biezaca wartosc D_8008AEA4.
- Wynik testu: dlugi dystans rysowania w 4P (w64_force_draw_dist) dziala bez migania; flaga draw_distance_original.txt zbedna.
- Metoda: bisect flagami bis_*.txt (wylaczanie elementow mechanizmu 60 FPS), potem bisect zakresow stanu (bis_excl.txt).
