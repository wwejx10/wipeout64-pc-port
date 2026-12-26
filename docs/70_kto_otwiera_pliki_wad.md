# 70. Kto otwiera które pliki ROM/WAD i tabela torów

Legenda: [V] zweryfikowane w kodzie i ROM, [I] wniosek, [?] nieustalone. Numery plików `k` jak w doc 68.

## Argument identyfikujący plik [V]
`func_8000EF48(a0)` szuka w tablicy uruchomieniowej `*(0x800999C8)` wpisu o kluczu `a0 + 0xB03CDF10 − 0x20F0…` – w praktyce **a0 = `offset[k]`** (offset pliku względem 0x3CDF10, tablica u32 BE w ROM 0x8B454). Zwraca indeks wpisu lub −1. Dlatego stałe w kodzie typu `lui 0x35; addiu 0x5F90` to NIE adresy ROM, tylko offset pliku: `0x355F90 → plik 54`.

## Tabela wywołujących [V]
`WadOpenA` = `80019010`, `WadOpenB` = `80019158` (oba: alokacja `8000E990`, `8000EF48` lookup, `8000EF94` odczyt nagłówka WAD).

| stała a0 (offset) | plik k | zawartość (doc 68) | wywołujący |
|---|---|---|---|
| 0x355F90 | 54 | statki, pit, czcionki, bronie, medale | `80029A70` (init wyścigu), `80036504`, `800379D8`, `8005C010` (WadOpenB) |
| 0x375E50 | 55 | turbo, para, lawa, wentylator, płomień, billboardy | `80043BA0`, `8004D76C`, `8004E008`, `8004E188`, `8004EA38`, `8004EE78`, `8005C268` (WadOpenA) |
| 0x3463A0 | 51 | tekstury .tim + .cmp broni/HUD (wofont.tim) | `80029790` (adres 0x80029888), `800661D4` (0x80066404) (WadOpenB) |
| 0x386830 | 56 | frntEnd, modele, backg, start, config1–4, leag, midway, legal2 | `800598A0`, `8005C388` (WadOpenB) |
| 0x355F90 (też) | 54 | j.w. | `800661D4` (0x800663C8) |
| 0x27F80 | 9 | tor 0 (WAD toru) | `8000ED50` (lookup) |
| z rejestru (`lw $a0,8(0x800C5B20)`) | 9/15/21/27/33/39/45 | WAD wybranego toru | `80029A70` (0x80029C54, WadOpenA) |
| z rejestru (`lw $a0,−0x5FA0(0x800B…)`) | ? | plik z `0x800AA060` [?] – argument funkcji `8000ED50` | `800661D4` (0x800663C0) |
| z rejestru (`lw $a0,0($s2)`) | ? | pętla po liście plików (ekran ładowania) | `8005C388` (0x8005C48C) |

Ważne: **plik 54 jest wczytywany m.in. w `80029A70` (start wyścigu)**, plik 51 w `800661D4` (wejście do trybu wyścigu/menu) – to pozwala przy porcie wiedzieć, które WAD-y są potrzebne w danym trybie [V].

## Tabela torów w danych gry [V]
ROM `0x93CD8` = RAM `0x800930D8`, rekordy **0x40 B**, 8 sztuk, big-endian:
- `+0x00 u32` offset WAD toru (jak w tablicy plików: 0x27F80, 0x80710, 0xF0F60, 0x17CCA0, 0x1ECCC0, 0x2669E0, 0x2D1DA0) → pliki 9, 15, 21, 27, 33, 39, 45;
- `+0x04 u32 = 5`, `+0x08 u32` numer (0x12, 0x10, 0x0F, 0x13, 0x11, 0x0E, 0x0D) [?], `+0x0C u32` kolejny numer 2–7 (−1 dla ostatniego);
- `+0x10…` nazwa ASCII (maks. ~28 B): QORON IV, SOKANA, DYRONESS, MACHAON II, TERAFUMOS, VELOCITAR; rekord 6 = bez nazwy (offset 0x2D1DA0 – plik 45, **tor w WAD-zie, ale bez wpisu menu**) a rekord 7 = „FEISAR” (offset 0, to nie tor – wpis dla zespołu) [V na ROM];
- `+0x30…` flagi (`01 01 00 00`, `2`, `3`, numer 2–7) [?].
Uwaga: tabela jest w danych ROM (wartości początkowe) – gra może je zmieniać w RAM.

## Do rozpoznania [?]
- Dokładne znaczenie pól `+0x08/+0x0C/+0x30..` rekordu toru; tor 6 (plik 45) – prawdopodobnie tor ukryty/niewykorzystany [I].
- Pliki 0–8 i 57–62: konsumenci nie znalezieni wśród bezpośrednich wywołań WadOpen (wczytywane inną ścieżką: `8000ED50`/`StreamBegin`) [?].
