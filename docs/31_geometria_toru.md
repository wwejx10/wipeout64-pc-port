# 31. Funkcje geometrii toru: `func_8001812C` i `func_800231E8`

Legenda: [V] = sprawdzone w asemblerze (0x8001812C–0x80018184, 0x800231E8–0x80023414), [I] = wniosek, [?] = nieustalone.

## `func_8001812C(sektor a0, lista a1, indeks a2, wynik a3)` [V]
- Czyta `i = s16 lista[a2]` (lista s16 – ta sama, którą buduje `func_80018B20`, doc 30).
- Bierze tablicę wierzchołków `V = *(*(0x8008A98C) + 0x10)` (wskaźnik pod 0x8008A98C = lui 0x8009 − 0x5674) i kopiuje do `wynik[0..2]` trzy słowa z `V[i*16 + 0/4/8]`.
- Wniosek [I]: zwraca pozycję (x, y, z) wierzchołka toru o numerze `i`; wpisy mają 16 B (4. słowo nieużywane tutaj).
  - **Weryfikacja [V]** (odczyt `0x8001812C`): funkcja bierze wskaźnik sektora (`a1`) i numer wpisu (`a2`), odczytuje z tablicy halfwordów sektora (`a1 + 2·a2`) numer wierzchołka, a z tablicy wierzchołków (wpisy po 16 B, wskaźnik z `0x8008A98C`, pole +0x10) trzy słowa x, y, z i zapisuje je pod `a3`. Potwierdza 16-bajtowe wpisy wierzchołków.
- Uwaga: bezpośrednio za nią w pliku (od 0x80018188) zaczyna się **inna** funkcja: konwersja trzech bajtów (`+0/+1/+2`, RGB) na wartość float typu odcień/nasycenie (sprawdza min/max, dzieli przez max, stałe z 0x80000EA4–0xECC). Nie badałem jej dalej [?].

## `func_800231E8(statki a0, ship_idx a1, out_A a2 (s16*), out_B a3 (s16*))` [V]
Kroki:
1. `ship = a0 + idx*0x108`; `sektor = *(ship+0x8)`; `k = s16 sektor+0x8E` → wpis `E` w tablicy `*(track+0x1C)` (wpisy 0x14 B) o indeksie k; jeśli `E+0xF` nie ma bitu 1, idzie do następnych wpisów, aż do znalezienia z bitem 1.
2. Dwukrotnie woła `func_8001812C(sektor, E, 0 / 1, …)` → dwa punkty P0, P1 (para wierzchołków definiująca poprzeczną linię/krawędź toru).
3. `d = P0 − P1` (wektor krawędzi, sp+0x10..0x18).
4. `u = *(sektor+0xC/0x10/0x14) − ship+0x44/0x48/0x4C` (punkt sektora minus pozycja statku, sp+0x20..0x28); `w = *(sektor+0xC/0x10/0x14) − P1` (sp+0x30..0x38).
5. Wyniki: `*a2 = (−(u·d)) >> 16` (s16), `*a3 = (w·d) >> 16` (s16).
6. Jeśli `*a2 > 0`: ustawia `ship+0x10 |= 0x20`, w przeciwnym razie czyści ten bit. Zapisuje `ship+0xAC = *a2`.
- Wniosek [I]: `ship+0xAC` to znaczony rzut przesunięcia statku względem punktu sektora wzdłuż krawędzi toru (położenie poprzeczne), a bit `ship+0x10 & 0x20` informuje, po której stronie się znajduje. [?] Znaczenie gameplayowe bitu 0x20 i konsumenci `ship+0xAC` nie sprawdzeni.

## Konsumenci bitu `ship+0x10 & 0x20` [V – skan wszystkich funkcji: `lw/lh/lhu …0x10(reg)` + `andi …,0x20` w ≤6 instrukcjach]
- Trafienia: `func_800110A0` (DrawShips, 0x800116CC), `func_8001DB1C` (krok fizyki, 0x8001DDC8 / 0x8001DE40 / 0x8001DEA8), a poza statkami `func_8003DD00`, `func_8003DE8C`, `func_800402CC` (inne struktury – nie badane).
- W `func_8001DB1C` i `func_800110A0` wynik testu decyduje, czy wskaźnik wpisu toru (krok 0x14 B, `s2`/`a2`) zostaje cofnięty/przesunięty o ±0x14 oraz które pole wpisu (`+0xC/+0x10/+0x14` sektora) jest użyte [V: kod 0x8001DDC8–DEB8: gałęzie `beq/bne` na bicie zmieniają `addiu s2,±0x14`].
- Wniosek [I]: bit 0x20 w `ship+0x10` = „statek po dodatniej stronie linii poprzecznej" (ustawiany w `func_800231E8` gdy `A>0`) i wybiera, z którym z sąsiednich wpisów toru liczyć kolizję/rysowanie. Dokładny skutek na kolizję [?].
- Ten bit ustawia/kasuje tylko `func_800231E8` (0x800233D4/0x800233E0) wśród znalezionych miejsc [V dla wzorca `0x10(`+`ori 0x20`; inne formy zapisu nie wykluczone].

## `func_80022FD0(a0, statki a1, ship_i a2, ship_j a3)` – wybór manewru AI [V, 0x80022FD0–0x800231E4]
- Jedyny wołający: 0x80021668 w `ShipBehavior_C` [V]. Argumenty: `a0`→`s4` (przekazywane dalej jako `a0`, prawdopodobnie wynik/wektor – nieustalone [?]), `a1`→`s3` (tablica statków), `a2`→indeks statku AI, `a3`→`s5` (indeks sąsiada).
- Znajduje wpis `E` toru statku `a2` (jak w `func_800231E8`), liczy położenie poprzeczne obu statków (A,B każdego) i |różnice|. Flagi `s1`: bit 1 gdy |A1−A2|≥21 (wg wyniku `slti 0x15`), bit 2 gdy drugi test ≥21.
- Rozgałęzienie [V]: jeśli |A1−A2| ≥ 20 (0x14) → `func_80022F38(s4,s3,s0,s2)` (jazda do punktu toru, doc 30). W przeciwnym razie, gdy A1<A2 i flaga 2 → `func_80023430(s4,s3,s0,s2)`; gdy A2<A1 i flaga 1 → `func_800234DC(s4,s3,s0,s2,s5)`; inaczej koniec bez wywołania.
- Wniosek [I]: `func_80023430` / `func_800234DC` to manewry omijania sąsiada z lewej/prawej (nazwy i treść [?] – do przeczytania), a `func_80022F38` – zwykła jazda po torze.
  - **Weryfikacja [V]** (odczyt `0x80023430` i `0x800234DC`): obie funkcje pobierają dwa wierzchołki krawędzi sektora (wpis 0 i 1 przez `8001812C`) i zwracają **połowę ich różnicy** (`(A−B)>>1` po każdej współrzędnej): `80023430` liczy `(v0−v1)/2`, `800234DC` liczy `(v1−v0)/2`, czyli ten sam wektor z przeciwnym znakiem. Wołane z `80023164` i `8002319C` (`func_80022FD0`). Zgodne z wnioskiem: manewry omijania w lewo i w prawo; która strona jest lewa [?].

## `func_80023430` i `func_800234DC` – wektor w bok toru [V, 0x80023430–0x80023584]
- Obie: `(out a0, statki a1, wpis E a2, ship_idx a3)`. Pobierają przez `func_8001812C` dwa punkty P0, P1 wpisu `E` dla sektora statku `a3` i zapisują do `out[0..2]` wektor `(Pa − Pb) >> 1` (połowa wektora poprzecznego toru).
- `func_80023430`: `P0 − P1` (idx 0 minus 1); `func_800234DC`: `P1 − P0` (znak przeciwny) [V].
- Wniosek [I]: to przesunięcie wektora celu AI o pół szerokości toru w lewo albo w prawo – czyli manewr omijania (cel w bok zamiast po osi toru); który kierunek jest „lewo", [?] nie ustalone.
  - **Weryfikacja [V]:** wektor to pół różnicy dwóch wierzchołków krawędzi sektora, czyli ±pół szerokości toru, a nie przesunięcie o stałą wartość.

## Nadal nieustalone
- Wywołania `func_800231E8` [V]:
  - **0x800224D8** (w ShipBehavior_C): po obliczeniu `ship+0x58/0x5C` woła ją i zaraz sprawdza `lbu 0xF($s6) & 0x20` oraz `lh 0xB0($sp)` (wynik A z `sp+0xB0`) – gałąź zależna od znaku wyniku [?: dalsza część nieprzeanalizowana].
  - **0x8002306C / 0x80023088** (wewnątrz `func_80022FD0`): wołana dla dwóch statków (a1 = indeks pierwszego i drugiego, `s5`); wyniki trafiają do `sp+0x10/0x12` (statek 1: A,B) i `sp+0x14/0x16` (statek 2: A,B). Potem następuje zamiana na wartość bezwzględną (`if B<A: A=B`, `if A < −B: A=−B`, tj. wybór mniejszej z |A|,|B| z zachowaniem znaku) i porównanie: jeśli |A1−A2| < 0x14 (20) ustawia bity 0x1/0x2 w `s1` zależnie od tego, czy |B1−B2| (oraz drugiej różnicy) < 0x15 – czyli **test, czy dwa statki są blisko siebie w poprzek toru** (flagi bliskości/omijania dla AI) [I; dokładne użycie `s1` – niżej nieprzeanalizowane].
- `func_800748B4` (0x800748B4, 0x68 B, wołana tylko z 0x800743C8, funcs_13) [V] operuje na **innej strukturze niż statek** (pola `+0x92`, `+0xAA`, `+0xAC`, `+0x38/+0x3C`, `+0x50`, `+0xB7/+0xB8/+0xBB–BD`; ustawia `+0x50 = +0x38 − (+0xAC<<8)` albo `+0x3C + (+0xAA<<8)` albo 0x7FFFFFFF gdy `+0x92==0x7FFF`). Zbieżność offsetu 0xAC jest przypadkowa – to **nie** jest konsument `ship+0xAC` statku [I, wnioskowane z innego układu pól; nie sprawdziłem typu wywołującego].
- Wynik wyszukiwania `lh/lhu 0xAC(` w całym wygenerowanym kodzie dał jedynie ten odczyt, więc dla `ship+0xAC` **nie znalazłem żadnego odczytu** innymi instrukcjami `lh/lhu` [V dla tego wzorca; odczyty innym wzorcem (np. `lw`, przez inny rejestr z offsetem policzonym) nie wykluczone].
- Treść audio/Particle (doc 28 to tylko mapa) [?].
