# 74. Sześć plików na tor i wczytywanie plików klasy; pliki 0–8

Legenda: [V] zweryfikowane (ROM + asembler), [I] wniosek, [?] nieustalone.

## Układ [V]
`FilesInit` (`8000ED50`, doc 72) zapisuje w `0x80099920` (`lui 0x800A −0x66E0`) tablicę 7 × 6 słów (stride 0x18): dla toru `t` numery plików `idx0+6t … idx0+6t+5` (idx0 = indeks pliku 9). Plik toru `t` ma więc rozmiary (tor 0 = pliki 9–14):
| słowo | plik (tor 0) | rozmiar | zawartość |
|---|---|---|---|
| +0x00 | 9 | 358 944 B | WAD toru (track.trv/trf/trs/vew, library.cmp/ttf, scene*.cmp/prm, sky…) – doc 68 |
| +0x04 | 10 | 3 248 B | tablica bajtów/słów toru (zaczyna się `07 00 06 01 06 05 07 04 0C 00 0A 01 0A 05 0C 04 …`) [?] |
| +0x08 | 11 | 48 B | dane klasy prędkości 0 (patrz niżej) |
| +0x0C | 12 | 48 B | klasy 1 |
| +0x10 | 13 | 48 B | klasy 2 |
| +0x14 | 14 | 48 B | klasy 3 |

## Wczytywanie pliku klasy – `func_800183B0` [V]
- Wybór wg `lb [a1+8]` (klasa prędkości 0–3: 0 → `+0x08`, 1 → `+0x0C`, 2 → `+0x10`, 3 → `+0x14` słowa wpisu toru; tor = `*(0x800C5B2C) − 1`, wpis = tor × 0x18 + 0x80099920); numer pliku → `*(0x8008A854 + 4·nr)` (offset pliku) → `FileSize` (`8000EE90`), alokacja (`8000E990`, `Init.c`/linia 0x79), `FileLoad` (`8000EED8`), błąd „files.c” przy niezgodności rozmiaru [V].
- Następnie dane (48 B + kopiowanie niewyrównanych bloków 16 B, `lwl/lwr`) trafiają do struktury toru, a `func_800186BC` rozdziela je na strefy – wywołuje `8001F33C` (strefy checkpointów, doc 65) i czyta `lhu +0x96` ze strefy [V struktura].
- Zawartość plików klasy (hex, tor 0): `003B 001E 0100 00C4 0019 FF00 FFFF 0000 FF00 FFFF 0000 …` (klasa 0), `003B 0014 0100 00C4 0014 FF00 FFFF 0014 …` (1), `003B 0011 0100 00C4 000F FF00 FFFF 000A …` (2), `003B 0010 FF00 00C4 000A FF00 …` (3) – kolejne rekordy 8–10 B z liczbami malejącymi wraz z klasą (30→20→17→16, 25→20→15→10) – prawdopodobnie parametry stref/ czasów checkpointów zależne od klasy (doc 21) [I]; dokładne pola [?].
- Wołający `func_800183B0`: `80029A70` (0x80029E4C, init wyścigu) [V].

## Pliki 0–8 (tablice obiektów) [V częściowo]
- Offsety (względem 0x3CDF10): 0x0, 0xC0F0, 0xFEE0, 0x165B0, 0x1D740, 0x212D0, 0x25FB0, 0x26CB0, 0x27170 (plik 9 = WAD toru 0 od 0x27F80). W kodzie jest tylko **jedna stała**: `0x26CB0` = **plik 7**, ładowany w `func_80012374` (`RaceStartup`, 0x800126FC) przez `func_8000A47C(offset, 0x800C44C0)` = `LoadScn` (`80009E70`) – wczytanie obiektu/ siatki sceny (Scene.c) do bufora `0x800C44C0` [V].
- Pozostałe pliki 0–6, 8 nie są wskazywane stałą w kodzie – dostęp przez `0x8008A854[idx]` z tabel w ROM (adresy `0x8008A858…74` = ich wpisy w tablicy offsetów) lub z tablic wskaźników w danych; konsumentów nie wskazano [?].
