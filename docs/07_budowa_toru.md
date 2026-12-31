# 07 – Budowa toru i różnice 1P vs wielu graczy

Legenda pewności: **V** = zweryfikowane w kodzie/obserwacji, **I** = wniosek, **O** = obserwacja z uruchomienia.

## 1. Kolejność w `RaceInit` (`func_80029A70`) [V]
1. `func_8000F7E0` **TrackLoadChunks** – wczytuje listy obiektów/materiałów toru ze strumienia WAD (`D_800AB550`).
2. `func_80015CA0` InitVertices → `func_80016144` InitFaces → `func_80016340` InitSections → `func_80016590` InitViewList (Track.c; bufory z `g_heapMain`, struktura toru `D_8008A98C`).
3. `func_800164C0` bufory DL (zależne od liczby graczy; nie nadpisywać).
4. Radscn `func_8001A560`, checkpointy `func_800183B0`, obiekty `func_80012760`.
5. `func_8004E008` (animowane tekstury, indeks `g_animTexTable`).

Struktura toru `D_8008A98C`: +0 liczba wierzchołków, +4 liczba ścian, +8 liczba sekcji, +0x10 wierzchołki, +0x14/+0x18 bufory 2×(N+0x600)*16 B, +0x1C ściany (stride 0x14), +0x20 sekcje (stride 0x…, flaga 0x40 @+0x96), +0x28 tablica wskaźników sekcji, +0x354 widok, +0x358 kolory ścian (3 B/ścianę).

## 2. Mechanizm 1P/MP: dwa warianty każdego kawałka w WAD [V]
Uchwyt WAD ma pole **+6 = bieżący indeks wpisu** i tablicę rozmiarów od +8 (`func_80010714`: rozmiar = `tab[+6]`). W `TrackLoadChunks` i `func_8004E008`:

- `g_multiFlag == 0` (1 gracz): `StreamRead(wpis N)`, potem `[+6]++` (wariant MP jest **pomijany**).
- `g_multiFlag != 0` (≥2 graczy): najpierw `[+6]++`, potem `StreamRead(wpis N+1)` – czyli **wariant MP**.

To samo dla każdej z trzech list (`D_800C4520`, `D_800C45B0`, `D_800C4598`) i dla `ReadValue`. Wniosek [I]: w pliku toru każdy blok występuje jako para **[wersja 1P, wersja MP]**, a gra wybiera jedną z nich.

## 3. Dowód w ROM (Kues Bridge) [O+V]
| | 1P | MP |
|---|---|---|
| obiekty/scenografia | ROM 0x4362E8, 0xC28C B | ROM 0x442568, 0x4840 B |
| lista materiałów/geometria | 0x418280, 0x978C B | 0x421A00, 0x7E5E B |
| nazwy obiektów | `stand1new`, `cube3`, `newlamp`, `x4a_1`, `b_board*`, `cave_roof*` | `stand2new`, `grid13x`, `rock*`, `endbit1`, `bill13` |
| zadanie GFX toru | 368 VTX, 196 TRI2 | 376 TRI2, 316 SETTIMG, 0 VTX |
| CULLDL/POPMTX | 37 | 84 |

Bloki leżą w ROM bezpośrednio jeden za drugim (0x418280+0x978C≈0x421A00), co potwierdza układ „para 1P+MP". Wariant MP ma mniej obiektów scenerii (brak budynków/murów/gór z wersji 1P), inne bufory wierzchołków (tekstury w trybie ze stałymi kolorami zamiast VTX z kolorem) i inne tekstury. Użytkownik potwierdził w emulatorze, że **4P Kues Bridge jest też tam uboższy** → to zachowanie oryginału, nie błąd portu.

## 4. Inne zależności od `g_multiFlag` (`D_80096994`) [V]
Ustawiane w RaceInit @0x80029CA0 (`numPlayers ≥ 2`). Czytane w: `8000F7E0` (wybór wariantu), `8004E008` (animowane tekstury, +1 wpis), `8002D350`/`800339C0` (logika wyścigu: flagi statków 0x40, `D_800C5B7B`), `800459EC` (wartość stanu = 5 zamiast poprzedniej).

## 5. Wnioski dla portu
- Brakująca scenografia w MP nie wymaga naprawy renderera; przywrócenie jej = wymuszenie `g_multiFlag=0` przy `TrackLoadChunks` (wariant 1P) przy zachowaniu `numPlayers`. Ryzyko: bufory DL (`func_800164C0`) i pamięć w 4P – wymaga testu; **próbowano jako opcję launchera „Pełne tory w grze wieloosobowej” – nie dała efektu u użytkownika, wycofana (doc 100 §5)**.
- Już zaimplementowane: wydłużony dystans rysowania sekcji (hook `0x80017914`).
