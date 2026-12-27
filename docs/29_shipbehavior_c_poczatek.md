# 29 – `ShipBehavior_C` (0x80020F30): początek funkcji – fakty odczytane z pseudokodu

**[V]** = z pseudokodu `Dynam.c.c` (0x80020F30–0x80021D00, ok. 250 pierwszych linii z 2046 instrukcji), **[I]** = wniosek. Funkcja ma 4 parametry (`a0` = tablica statków, zapisana w `sp+0xF8`; `a3` zapisany w `sp+0x104`). Pozostałych ~1800 instrukcji NIE czytałem.

## Wybór wartości `sp+0xC6` (indeks statku człowieka-odniesienia; patrz uzupełnienie niżej) [V]
- Domyślnie `sp+0xC6 = D_800A5E2E` (u16), ale gdy `D_800AA020 == 2` (kategoria trybu jednoosobowego, doc 17) zawsze `D_800A5E2E` (0x80021038).
- Dla `g_numPlayers == 2`: gdy `D_800AA0D6 < D_800AA0C0` → `sp+0xC6 = D_800A9F8E`; dla 3 graczy: `D_800AA0D8 < D_800AA0C0` → `D_800A9F92`; dla `D_800C5B30 == 4`: `D_800AA0E0 < D_800AA0C0` → `D_800A9F96` (0x80020F94–0x80021030).
  Znaczenie liczników `D_800AA0Cx` – nieustalone.

## Specjalne ustawienia trybu Challenge [V]
Gdy `g_gameType == 6` (doc 17): 
- jeśli `(frontendOptions_g+0x14 & 0xFFFF00) == 0x10600` → `D_80091B28+0xC = 0x1644` (0x800210B4) oraz później `D_80091B34 = t1` (0x800214F0);
- jeśli `(… & maska) == 0x10200` → `D_80091B28+0x8 = 0x1AF4` (0x800210E4) oraz `D_80091B30 = t1` (0x80021514).
(Wartości 0x1644 = 5700, 0x1AF4 = 6900; zapis w tablicę `D_80091B28` indeksowaną dalej przez `D_800A10C0` – tabela „tempa AI" [I].)

## Licznik `ship+0xB2` i regulacja `ship+0x98` [V]
- `ship+0xB2 (s16) > 0` → zmniejsz o 1 (0x800210F8), `ship+0xE4 = 0`; potem rozgałęzienie według numeru statku `fp` względem kolejnych elementów tablicy `D_800AADE0` (+0x1A, +0x18, +0x16, +0x14) – dla każdego z czterech graczy używana jest inna tablica współczynników (`D_80091BC8`, `D_80091BA8`, `D_80091B88`, `D_80091B68`) i stałe zmiennoprzecinkowe `D_80001230/38/3C/40`, a wynik trafia do **`ship+0x98` (u16)** (0x800213DC, 0x800213F4, 0x8002145C). Indeks poziomu: `D_800A10C0`; wybór wiersza: `D_80091B28[indeks×4 + 2]`.
- `ship+0xB2 == 0` → `ship+0x98 = ship+0xBC` (u16) lub podwójna wartość przy `ship+0xC6 != 0` (0x80021460–0x800214B4).
  [I]: `ship+0xB2` to licznik (np. tempa/przyspieszenia po zdarzeniu), `+0x98` w tym kontekście to **wartość prędkości/ciągu** statku (nie ten sam `+0x98` co w `sektor+0x98` z doc 21 – tam odczyt `*(ship+0x8)+0x98`).

## Dalej [V]
- Gdy `ship+0x10 & 0x10` → skok do końca (0x80022A20).
- Dla `fp` (numer statku) pobiera dwa wpisy z tablicy `D_800A9F9C` (wpisy po 16 B, indeks z `ship+0xCC`), porównuje, wywołuje `func_80023588(statki, fp)` (zwraca numer innego statku lub −1) i zależnie od wyniku `func_80022F38` (AI bez rywala) albo `func_80022FD0` (z rywalem, gdy `((a1) & …) < 0x20`) – procedury sterowania [I – nie czytałem].
  - **Weryfikacja [V] (`func_80023588`, odczyt 0x80023588–0x8002366C):** `(a0 = tablica statków, a1 = numer statku)`. Szuka pozycji statku `a1` w tablicy rankingu (wskaźnik pod `0x800AA02C`, wpisy po 4 B, halfword `+2` = numer statku; liczba wpisów (halfword) pod `0x8009BC70`). Następnie bierze wpis o **jedną pozycję wcześniej** (z zawinięciem z 0 na ostatni), pomija statki z bitami `0x81000000` w `ship+0xB0` oraz sam statek `a1` i próbuje tak najwyżej 15 razy; zwraca numer pierwszego pasującego statku albo **−1**. Czyli to „statek bezpośrednio przed nami w rankingu” (`func_80023674` = analogicznie za nami, zob. doc 80). Czy pozycja 0 to lider [I]. Wynik jest zapisywany do `ship+0xC1` w 0x80021E00 (skok z 0x80021DFC) tylko gdy to nie jest statek gracza (porównania z `0x800A5E2C` i, w trybach 2–4 graczy, z `0x800A9F8C/9F90`) [V].
- Dla `ship+0xC6 == 0` (statek AI/poziom 0) wyznaczane są przedziały według `s4` (siedem testów `(s4 + k) & 0xFFFF < n`) i wartości z `D_80091B48[…+2]` – wybór „strefy" zakrętu [I].

## Uzupełnienie: tablice z ROM-u i źródła zmiennych [V]
- **`sp+0xC6` = indeks statku człowieka-odniesienia.** `D_800A5E2E` to młodsza połowa słowa `D_800A5E2C` (= `g_ship_p1`, indeks statku gracza 1; big-endian), `D_800A9F8E`/`9F92`/`9F96` to młodsze połowy `0x800A9F8C`/`9F90`/`9F94` (= statki graczy 2, 3, 4; zgodnie z doc 23). Czyli funkcja domyślnie odnosi się do statku gracza 1, a w grze wieloosobowej do statku gracza, którego licznik `D_800AA0D6/D8/E0` jest mniejszy niż `D_800AA0C0` [odczyt V; znaczenie liczników – nieustalone]. `ship+0xC6` danego statku jest przy tym porównywane z 0 (0 = statek człowieka, ≠0 = statek SI [I]).
- **`D_800A5E2C`** jest zapisywane w `FrontendUpdate` (0x80052E58, 0x80052EE4, 0x80052EF0, 0x80052F08) – wybór statku w menu.
- **`D_800A10C0`** (indeks klasy prędkości/tabel 0..3) zapisywane w `RaceInit` (`func_80029A70`, 0x80029B68) z czwartego parametru (`a3`, bajt, rozszerzony ze znakiem).
- **`D_800A10C2`** zapisywane w `func_80018B20` (0x80018EC4) – wołana z kodu toru (nieprzeanalizowana).
- **Tablice (ROM, wartości `u16` na pozycji +2 w słowach 4-bajtowych):**
  - `D_80091B28[klasa]` = **1200, 1600, 2100, 2600** (4 klasy) – potem 100, 120, 140, 160 (to samo co `D_80091B38`);
  - `D_80091B38[klasa]` = **100, 120, 140, 160**;
  - `D_80091B48[…]` = 1200, 1600, 2100, **2200** (ostatnia różna od `B28`);
  - Challenge nadpisuje elementy 2 i 3 tablicy `D_80091B28` (offset +0x8 i +0xC) wartościami 0x1AF4 = 6900 i 0x1644 = 5700 (patrz wyżej): w wybranych wyzwaniach klasy 2 i 3 mają znacznie wyższą wartość niż 2100/2600 [V odczyt zapisów; skutek w grze – nieprzetestowany];
  - tablice współczynników (osiem `float`): `D_80091B68` = 0.75, 1, 1, 1, 1, 1, 1, 1; `D_80091B88` = 0.5, 0.75, 1, 1, 0.75, 1, 1, 1; `D_80091BA8` = 0.25, 0.5, 0.75, 0.75, 0.5, 0.75, 1, 1; `D_80091BC8` = 0, 0.25, 0.75, 0.75, 0, 0.5, 0.75, 0.75 (wpisy indeksowane `D_80091B28[..+2]`-podobnie; dokładny indeks – nieustalony);
  - stałe `float`: `D_80001230`, `…38`, `…3C`, `…40` = 0.015625 (1/64), `D_80001234`, `…44` = 2147483648.0 (2^31, służy do konwersji u32↔float).

## Nieustalone
- Wszystko poniżej 0x80021D00: sterowanie, użycie broni, odczyt wejścia gracza (`ship+0xC6`: 0 = gracz?).
- Znaczenie `D_800A10C0`, `D_800A10C2`, `D_800AA0Cx`, tablic `D_80091B28/B38/B48/B68/B88/BA8/BC8`.

> **KOREKTA doc 72:** wartości tablic `D_80091B28…B58` i `D_8008AAC8…` podane powyżej pochodzą ze statycznych danych ROM. Przy starcie wyścigu są nadpisywane z pliku 59 (np. `D_80091B28` = 3500,3900,4150,4500) – patrz `72_tablica_plikow_i_pliki_strojenia.md`.
