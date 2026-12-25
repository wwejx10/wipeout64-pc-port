# 09 – Encje wyścigu: bronie, power-upy, efekty (0x80036A40–0x8004A030)

Legenda jak w 08. Encje to elementy tablicy (wskaźnik w `s0`), z polami: **+0x00 u16 typ/stan (0 = wolne)**, **+0x41 u8 właściciel (indeks statku)**, **+0x42 u8 dane (np. 1 = własny/„słyszalny" dla gracza)**, **+0x44 wskaźnik funkcji aktualizującej** (wywoływany co klatkę – dlatego w grafie wywołań tych funkcji nie ma callerów) [V].

## 1. `func_80036A40` – spawn encji (nazwa robocza `EntitySpawn`) [V]
Wejście: typ (0..29, `jtbl_80001B28`, wartości ≥0x1E ignorowane). Dla typów gdzie właściciel jest jednym z 4 statków graczy – dźwięk `PlaySfx(32,160)` (lub `PlaySfx(36,255)` dla jednego typu), a `ship+0xBE = 0`.

| Typ | Funkcja aktualizująca (+0x44) | Uwagi |
|---|---|---|
| 0 | 8003BC14 (+ dźwięk 32/160) | |
| 1,12,17 | ustawiane z rejestru (t1 – wspólne) | wspólna ścieżka |
| 2 | 8003DB88 / 8003DD00 | |
| 4,13 | 8003D8D8, 8003E2D4 | |
| 6 | 80020F30 | (zachowanie AI – statek przechwycony?) [I] |
| 7 | 8003EB8C | |
| 9 | 8003C7B8 | |
| 10 | 8003CBA0 | |
| 11 | 8003AD60 (dźwięk 36/255) | |
| 14 | 8003A2F4 | |
| 15 | 8003AFC8 | |
| 16 | 8003DD00 | |
| 18 | 8003FDF8 | |
| 19 | 8003A3F8 (+0x42 = 20) | |
| 20,29 | 80038A74 / 8003E2D4 | |
| 25–28 | 8003C168 (+ 8003BC14) | cztery warianty tej samej logiki |
| 3,21–24 | brak (ignorowane) | |

Dokładne przypisanie do nazw broni (rakiety, miny, plazma, tarcza, turbo…) wymaga jeszcze odczytu poszczególnych funkcji; **w kodzie nie ma nazw broni jako tekstu** (są w teksturach HUD) [V].

## 2. Duże funkcje encji (kandydaci) [I]
| Adres | Rozmiar | Rola robocza |
|---|---|---|
| 80038AD8 | 3036 | aktualizacja pocisku (ścigający, `41B90`, `1812C`) |
| 8003B23C | 2520 | pocisk z kolizją i wibracją (`80049738/80049720`) |
| 8003CF94 | 2372 | pocisk naprowadzany |
| 80039A18 | 2056 | pocisk/mina z efektem (`800664EC` = cząsteczki) |
| 8003ED14 | 4324 | rysowanie/efekt wizualny encji (`8004FA30` = dodanie do listy renderowania) |
| 80040A14, 800415BC | ~3000, 1492 | power-upy/odbiór na torze (z `800402CC`) |
| 80041B90 | 2748 | pomocnik ruchu pocisków (z `80038AD8`) |
| 80042764 | 2820 | trafienie/obrażenia statku |
| 80046E48 | 4828 | aktualizacja HUD/liczników w wyścigu (`MemCpy`, z `RaceUpdate`) |
| 80046068 | 2480 | ładowanie zasobów broni/efektów (`StreamRead`, `WadOpen`) |
| 80048188 | 2476 | rysowanie obiektów 3D w wyścigu (z `80043CC0`) |

Funkcje `RaceUpdate` wywołuje po kolei (po fizyce): `8006…` (HUD), `80043268`, `800456B4`, `800402CC` (encje), `8004986C` (wibracja), `80037414` itd.

## 3. Wnioski dla portu
- Aby wszystkie bronie/AI działały identycznie, nie wolno zmieniać kolejności wywołań w `RaceUpdate`.
- Wskaźniki funkcji w encjach (+0x44) i w statkach (+0x104) są adresami z ROM; recompiler obsługuje je przez tablicę funkcji – nowe hooki trzeba dodawać po adresie funkcji, nie po wskaźniku.
