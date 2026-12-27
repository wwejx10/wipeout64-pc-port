# 71. Funkcje tabeli A – część 3 (doc 61)

Legenda: [V] zweryfikowane w asemblerze, [I] wniosek, [?] nieustalone.

## `func_8000F5F4` – nazwa przycisku kontrolera (Error.c / ekran konfiguracji) [V]
- Args: `a0` = maska przycisku (u16), `a1` = numer układu kontrolera (0–3, reszta → „UNKNOWN INDEX”). Zwraca wskaźnik na napis z ROM (`0x80000A50…`): `A`, `B`, `BOTTOM C`, `Z`, `R`, `TOP C`, `L`, `UNKNOWN INDEX` (0xA78), `UNKNOWN ACTION` (0xA88, nieznana maska).
- Maski obsługiwane: 0x8000, 0x4000, 0x2000, 0x1000, 0x800, 0x400 (każdy układ a1 mapuje je inaczej – 4 układy = pliki `config1–4` w WAD 56). Dla `a1=0` [V]: 0x4000→`A`, 0x2000→`B`, 0x8000→`BOTTOM C`, 0x1000→`TOP C`, 0x400→`Z`, 0x800→`R`. Pozostałe układy: ta sama struktura skoków (0x8000F668, 0x8000F6D0, 0x8000F714), inne przypisania [V w kodzie, nie rozpisane].
- Wołający: `8005FAB8…` (9 wywołań, ekran sterowania w menu) [V]. Dla portu: napisy są w ROM; przy zmianie układu sterowania (Linux/Steam Deck) wystarczy podmienić mapowanie masek na własne.

## `func_80015694` – test bliskości punktu do odcinków toru [V] (opis poprawiony, patrz korekta niżej)
- Args: `a0` = rekord (obiekt/statek) z `s16 +0x8E` = indeks pierwszego odcinka, `s16 +0x90` = liczba odcinków; `a1` = wyjście `s32[6]` (min x,y,z, max x,y,z) [I co do kolejności].
  - **KOREKTA [V] po ponownym odczycie (0x80015694–0x80015A34):** `a1` jest **wejściem**, a nie wyjściem: to wskaźnik na punkt `s32[3]` (x, y, z; odczyt `lw 0x0/0x4/0x8($a1)` w 0x80015978–0x800159D8). Funkcja liczy min/max po wierzchołkach odcinków rekordu `a0` (3 osie: `t0/t1`, `t2/t3`, `t4/v1`), a na końcu **zwraca 1 tylko wtedy, gdy dla każdej osi zarówno min, jak i max leżą w odległości `< 0x2000` od współrzędnej punktu**, w przeciwnym razie 0. Nic nie zapisuje do `a1`. Jest to więc test „czy punkt jest blisko (małego) obszaru toru”, wołany z `func_80015CA0` (0x80015E60) z rekordem `*(0x8008A98C + 0x20) + 28·indeks` (rozmiar rekordu 28 B), po czym wynik 0 powoduje pominięcie. Poprzedni opis „obwiednia (AABB) – wyjście s32[6]” był błędny.
- Dane toru: `*(0x8008A98C)` (lui 0x8009 −0x5674): `+0x10` = tablica wierzchołków (16 B: x,y,z s32 pod +0/+4/+8), `+0x1C` = tablica odcinków (20 B, 4 × `s16` indeksy wierzchołków od +0). Pętla po odcinkach liczy min/max po 4 wierzchołkach każdego [V]. Wołający: `func_80015CA0` (0x80015E60) [V].

## `func_80014DF4` / `func_80014EEC` – transformacja wektora macierzą [V]
- Macierz (`a0`): 9 × `s16` stałoprzecinkowe 12-bitowe (`>>12`) pod +0..+0x10 oraz translacja `s32[3]` pod +0x14/+0x18/+0x1C; `out[i] = (Σ m[i][j]·v[j] >> 12) + t[i]`.
- `80014DF4`: wektor wejściowy `a1` = `s16[3]`; `80014EEC`: `a1` = `s32[3]`; wynik `a2` = `s32[3]` [V]. Ogólna funkcja geometrii (świat↔lokalne).

## `func_80034B60` – inicjalizacja RDP/display list (gfx2d) [V]
- Arg `a0` = wskaźnik do listy poleceń F3DEX; zapisuje: SetOtherMode (0xBB00…), SetFillColor/ SetCombine (0xFCFFFFFF/0xFFFDF6FB), SetPrimColor (0xFA00…, 0xFF), a następnie – zależnie od `byte *(0x800C5B20+0x10)` (tryb ekranu: 2 = pełny, 3–4 = dwa/ cztery widoki) – komendy SetScissor/ FillRect (0xE428…, 0xE450…) i `0xB400/0xB300` (S2DEX), kończy `0xE7` (RDP pipe sync). Zwraca nowy koniec listy [V]; wołający: `func_80034E68` okolice (jedno wywołanie, 0x80034E68) [V].

## `func_8000A884` – klonowanie obiektu sceny (Scene.c) [V]
- Arg `a0` = obiekt źródłowy; alokuje kopię 0x40 B (`8000E990`, plik/linia „Scene.c” 0x306) i podobiekt 0x50 B (linia 0x315), kopiuje pola (nagłówek: `u16 +0x10/+0x18/+0x20`, słowa `+0x14/+0x1C/+0x24..+0x2C`, wskaźnik `+0x30` na podobiekt z kopią pól `+0x00..+0x1C,+0x44..+0x4C`, `+0x34`, `u16 +0x38`, `+0x3C=0`, nazwa 16 B od `+0x00`). Zwraca nową kopię w `v0` [V].
- Wołający: ~20× w `800125B0…800126E0` (init sceny), 9× w `80037AEC…80037C0C`, 4× w `80046308…80046418` – tworzenie wielu egzemplarzy tego samego modelu (np. statki/efekty) [V].

## `func_80036504` – wczytanie zasobów wyścigu z pliku 54 [V częściowo]
- 988 B; wywołuje `WadOpenB` na pliku 54 (doc 70) i dalej buduje bufory (7× funkcja `80019010`-pochodna); wołający tylko `800661D4`. Szczegóły pól [?].

## `func_80062E1C` – kod znaku Controller Pak → ASCII (strcat) [V]
- Args: `a0` = kod (0–0x94), `a1` = bufor tekstowy; sprawdza `a0 < 0x95`, skacze tabelą (0x800038B8), po czym `strcat(a1, napis)` (`8000F148` = strcat; `8000F12C` = strcpy) [V].
- Alfabet (kody znaków notatek Controller Pak): 0 = koniec (nic nie dopisuje), 1–14 = `-` , 15 = spacja, 16–25 = `0`–`9`, 26–51 = `A`–`Z`, 52 `!`, 53 `"`, 54 `#`, 55 `'`, 56 `*`, 57 `+`, 58 `,`, 59 `-`, 60 `.`, 61 `/`, 62 `:`, 63 `=`, 64 `?`, 65 `@`, 66–148 = `-` [V na tablicy skoków].
- Wołający: `800637E0` i `8006388C` – nazwa notatki zapisu odczytana z pamięci Pak (bajt z `+0xE` rekordu) → tekst na ekranie „LOAD AND SAVE DATA”. Przy porcie na Linuxa: ten sam alfabet przydatny przy własnym formacie zapisu [I].

## `func_8006AD10` – inicjalizacja tabeli pozycji menu zapisu [V strukturalnie]
- Arg `a0` = wskaźnik na strukturę z markerem `0x25345327` na +0 (jeśli równy – nic nie robi: „już zainicjowane”); kopiuje trzy tablice 128 B z ROM (`0x80003D58`, `0x80003DD8`, `0x80003E58`, bajty niewyrównane `lwl/lwr`) na stos i buduje w `0x800EFED0…` (`lui 0x800F −0x130`) 16 × 4 rekordów 0x1C B: nazwa (strcpy `8000F12C`), długość `×60`, flagi `0xF`, indeks. Wołający: `8005B0CC`. Rola [I]: tabela nazw/pozycji notatek zapisu w ekranie Controller Pak.

## Zasada dla portu (Linux)
Powyższe funkcje nie wymagają zmian: operują wyłącznie na pamięci gry i na ROM; żadna nie zależy od platformy. [I]

> **Korekta (doc 58):** tabela budowana przez `func_8006AD10` w `0x800EFED0` to **tabela rekordów (domyślne czasy i nazwy)**, używana m.in. przez `func_8006AFF0` – zob. doc 58, dodatek „tabela `0x800EFED0`” [V odczyty, I wniosek].
