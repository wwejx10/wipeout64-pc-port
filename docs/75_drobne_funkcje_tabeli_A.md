# 75. Drobne funkcje tabeli A (doc 61) – część 1: narzędzia, wrappery, stuby

Legenda: [V] = zweryfikowane w asemblerze, [I] = wniosek, [?] = nieustalone. Zakres: funkcje `func_*` 0x80000000–0x8006FFFF < 450 B bez opisu w docs 62–74 (102 szt., 12 364 B).

## Funkcje startowe/ narzędziowe [V]
| adres | rozmiar | opis |
|---|---|---|
| `8000043C` | 92 | pętla „static constructors”: iteruje po tablicy wskaźników `0x80004A60…0x80004A60` (zakres pusty) i wywołuje niezerowe wpisy (`jalr`) – w tej grze **nic nie robi** (początek = koniec) |
| `80000498` | 92 | to samo dla „destruktorów” (zakres pusty) – no-op |
| `8000AD94` | 60 | `memcmp(a0, a1, n=a2)` → 0 gdy równe, 1 gdy różne (bajt po bajcie) |
| `8000EB18` | 68 | jw. (inna kolejność argumentów: `a0` = pierwszy bufor, `a1` = drugi, `a2` = n) – używana przez `8000EB5C` i przy porównaniu nazw w WAD (`80009E70`, `80046068`) |
| `8000E954` | 60 | sprawdzenie bloku sterty: czyta wskaźnik z `+0x10`, porównuje znacznik `0x12345678` pod `+0x14` (nagłówek bloku, doc 62), w pętli po liście `+0x10`; wołana z `8000ADD0` i `80065C38` |
| `8000F200` | 32 | wrapper `8000EC94` (zwolnienie bloku/`HeapFree`, 188 B) |
| `8000A458` | 36 | wrapper `LoadScn`: `80009E70(a0, 0, a1)` – wołają `8000F7E0`, `80012374`, `80029A70`, … (doc 70/74) |
| `80008FE4` | 36 | wrapper `800736EC(2, a0)` (wołana z `80008E5C`, `80009008`, `800090C0` – zdarzenia/ wiadomości systemu [?]) |
| `8000AA5C` | 104 | buduje polecenie GBI `0xB214…` (rect/sprite): `a0` = wskaźnik listy, dwa słowa: `0xB2140000 | (a1<<1)` i `(a2·w<<6)>>16 <<16 | (a3·h<<6)>>16` gdzie `w,h` = `u16 +0x14/+0x16` rekordu tekstury z tablicy `0x800A5198[sp+0x10]`; zwraca `a0+8`; wołana przez `8000ADD0` (DrawObjectLists) |
| `800192A0` / `800192CC` | 44/44 | wrappery `StreamBegin`/`WadOpen` (wołane z 80029A70 itd., doc 70) [V struktura] |

## Puste stuby (`jr $ra`, bez efektu) [V]
`80015014` (4 B), `800364C0`, `80069CF8`, `8006F548`, `8006F550`, `8006F558`, `8006F560`, `8006F568`, `8006F570`, `8006FC38`, `8006FC40` – puste funkcje (pozostałości `osSetIntMask`‑podobnych/ debug); `80057520` = `return a0` (identity); `8000E91C`, `800648E8`, `8006AD0C`, `8006C128`, `8006EF0C`, `8006FC48` = 4–8 B ogony/ wejścia w środek sąsiednich funkcji (przerwane ścieżki skoku/ delay-slot, nie funkcje samodzielne) [I].

# Część 2 (0x8000D9F0–0x800162E4)

## Wektory, macierze, tablice [V]
| adres | rozm. | opis |
|---|---|---|
| `80014C80` | 36 | `cos`: `s16 *(0x8008B6B0 + 2·(a0 & 0xFFF)) >> 2` – tablica sinusów (`0x8008AEB0`, doc 14) przesunięta o ćwierć okresu (0x400 elementów); wynik w skali 12-bitowej |
| `80014CA4` | 148 | iloczyn wektorowy `a2 = a0 × a1` (wektory `s32[3]`, wynik `>>12`) |
| `80014D94` | 40 | zapis translacji (słowa `+0x14/+0x18/+0x1C` rekordu `a0`) do globalnej `0x800AAE44` |
| `80014DBC` | 56 | kopiuje macierz (3 słowa + słowo + `s16`, 0x12 B) z `a0` do globalnej macierzy `0x800AAE30` |
| `80014FE4` | 48 | `80014DF4(&0x800AAE30, a0, a1)` – transformacja wektora `a0` globalną macierzą (wynik `a1`); wołana z `800110A0`, `8001ECBC`, `80028AE4` |
| `800162E4` | 92 | sortowanie bąbelkowe rosnąco tablicy `s32[a1]` (`a0`) – wołana z `80015A3C` (Track.c) |
| `8000DF1C` | 380 | geometria PRM (Scene.c): z trzech wierzchołków (`s16 x,y,z`, stride 16 B od `a3`) liczy w `float` wektory krawędzi i iloczyn wektorowy (normalna ściany), wywołuje `8000DE5C` (normalizacja) [I]; wołana z `8000E098` |

> **Weryfikacja [V] dla `8000DF1C` i `8000DE5C` (odczyt 0x8000DF1C–0x8000E090, 0x8000DE5C–0x8000DF14):** `a0, a1, a2` = numery trzech wierzchołków, `a3` = baza tablicy wierzchołków (wpisy po 16 B, `s16 x,y,z`), piąty argument (stos `+0xA0`) = wskaźnik na wynik (3 × float). Liczy `e1 = P1−P0`, `e2 = P2−P0`, iloczyn wektorowy `e1×e2`, normalizuje go przez `8000DE5C` (wektor ÷ długość; dla długości 0 zeruje wszystkie trzy składowe) i zapisuje **ze zmienionym znakiem** (`−n`). Czyli wynik to znormalizowana normalna ściany o znaku przeciwnym do `e1×e2`. Zgodne z opisem, z dodatkiem o odwróceniu znaku.


## PRM (Scene.c, doc 62) [V/I]
- `8000D9F0` (180 B): dla wielokąta (`u16 type` 1–19, tablica skoków `0x80000848`) wybiera jedno z pól `s16` rekordu (`+0xA/+0xC/+0xE/+0x10/+0x14` zależnie od typu – numer tekstury/koloru) i zwraca 1 gdy równe `a1` lub gdy `a1 == −1` (typ bez pola); wołana z `8000AAC4`, `8000AC00`, `8000ADD0` [V]. Rola: test „czy wielokąt używa tekstury a1” [I].
- `8000DD5C` (256 B): pętla po `s16 *(a0+0x20)` wielokątach (lista `*(a0+0x24)`), liczy ile ma pole równe `a1` (tablica skoków `0x80000970`), przesuwa wskaźnik `8000DAA4` (AdvancePoly) – zwraca liczbę dopasowań [V]; wołana tylko z `8000ADD0`.
- `8000EB5C` (312 B): parsuje nazwę pliku do kropki (`0x2E`), wpisuje do rejestru nazw 12-bajtowych `0x800A9620` (stride 0xC; licznik `byte 0x80095A40`), sprawdza duplikaty (`strlen 8007DB3C` + `memcmp 8000EB18`) – zwraca indeks nazwy [V struktura]; wołana z `8000E990` (alokator – rejestr plik:linia, doc 62).
- `8000EC94` (188 B) = **HeapFree**: znajduje blok (`+0x10` lista, `+0xC` wskaźnik danych), zmniejsza `*(heap+8)` o rozmiar, scala sąsiednie wolne bloki (nagłówek 0x20 B, rozmiar `+0x4`), czyści znacznik użycia (`+0x0`) [V].

## Tekstury/ grafika [V/I]
- `800108FC` (140 B): z wymiarów `u16 +6` i `u16 +8` (szer./wys. w półsłowach) oblicza ilość przesunięć (log2) – zapis do `*a1` i `*a2`; wartość 0 gdy ≥2 bity [I]; wołana z `80010988` (Init.c, DL tekstur).
  - **Weryfikacja [V] (odczyt 0x800108FC–0x80010984):** dla każdego z dwóch wymiarów `v = (s16 wymiar) >> 1`; pętla przesuwa `v` w prawo, zliczając kolejne bity (`a3`) i bity ustawione (`t0`); wynik = liczba bitów `v`, ale **0, jeśli ustawione są ≥2 bity** (czyli `v` nie jest potęgą dwójki) lub `v = 0`. Dla `v = 2^k` wynik = `k+1`. Przy `v = wymiar/2` daje to `log2(wymiar)` – wartość pasująca do maski przesunięcia tekstury N64 (S/T shift) [I co do przeznaczenia]; zapis do `*a1` (pierwszy wymiar, `+6`) i `*a2` (drugi, `+8`).
- `8000FC6C` (444 B): kopiuje wiersze obrazu TIM (wysokość `u16 +8`, szerokość `u16 +6 / 2` B) w odwrotnej kolejności przez bufor 0x100 B – **odwrócenie obrazu w pionie** przy `TimDecode` (PSX → N64) [I]; wołana z `8000FE28`, `8004EA38`.
  - **Weryfikacja [V] (odczyt 0x8000FC6C–0x8000FE20):** `a0` = nagłówek obrazu: szerokość `s16 +6`, wysokość `s16 +8`, wskaźnik na piksele `+0xC`. Rząd ma `szerokość/2` bajtów (zaokrąglenie ku zeru), bufor tymczasowy na stosie ma 0x100 B. Dla `i = 0 … wysokość/2 − 1` zamienia rząd `i` z rzędem `wysokość − 1 − i` (kopia dolnego do bufora, górnego na dolny, bufora na górny) – czyli **odwrócenie w pionie**, jak opisano. Zakres rzędu ≤ 256 B nie jest sprawdzany [?].
- `80014578` (160 B): przechodzi po liście fragmentów DL (`a0`: licznik `+0`, tablica `+4`, stride 8, wskaźnik w `+4`), znajduje komendy `0xFA` (SetPrimColor, `0xFA000000`) i nadpisuje kolor na `(a1<<24) | (a2<<16) | (a3<<8) | 0x5F`; zatrzymuje się na `0xB8` (EndDL) – **zmiana koloru/przezroczystości modelu** (np. duchy, doc 13) [I]; wołana z `800110A0`.
  - **Weryfikacja [V] (odczyt 0x80014578–0x80014610):** komenda `0xFA` rozpoznawana jako bajt `−6` (znak), koniec listy jako bajt `0xB8` (`−0x48`). Dla każdego fragmentu listy (`a0+4 + 8·i`, wskaźnik w drugim słowie) zapisuje: słowo 0 = `0xFA000000`, słowo 1 = `(a1<<24) | ((a2&0xFF)<<16) | ((a3&0xFF)<<8) | 0x5F`; `a1` nie jest maskowane (liczą się jego dolne 8 bitów po przesunięciu). Zgodne z opisem.

## Tor (Track.c) [V]
- `80015630` (100 B) – **AddTrackObject**: `obj = 80019780()` (alokacja węzła), zapis do tablicy `*(0x8008A98C + 0x30 + 4·n)` o liczniku `*(+0x2C)` (limit 200 = 0xC8), zeruje `obj+0x14/+0x18/+0x1C` (pozycja); zwraca wskaźnik lub 0; wołana z `80015CA0`.
- `80015C14` (140 B): zeruje `s16 +6` w każdym 16-bajtowym wpisie dwóch list toru (`+0x14` o liczbie `*(+0)`, `+0x350` o liczbie `*(+0xC)`) – czyszczenie flag/ liczników na początku wyścigu; wołana z `80015CA0`.

# Część 3 (0x80016720–0x80038030)

| adres | rozm. | opis [V = asembler, I = wniosek] |
|---|---|---|
| `80016720` | 68 | **następny odcinek toru z zawinięciem**: tablica odcinków `*(0x8008A98C + 0x20)`, liczba `*(+8)`, **rozmiar odcinka 0x9C = 156 B**; zwraca `a0 + 0x9C` lub początek tablicy gdy wyjdzie poza koniec [V]; wołana z `8001A560` |
| `80038030` | 108 | pętla po wszystkich odcinkach toru (stride 0x9C) wywołująca `80037EF8(odcinek)` – inicjalizacja odcinków (flagi specjalne, doc 65 `8003809C`) [V]; wołana z `8006C678` |
| `80018AF0` | 48 | setter 7 słów: `a0[0..6] = a1, a2, a3, stack0..3` (struktura 28 B – np. prostopadłościan/ wektory) [V]; wołana z `80029A70` |
| `80019350` | 376 | **ArcTan2** w stałym przecinku: argumenty `a0`, `a1` (znak i wartość bezwzględna, zamiana gdy |a0|<|a1|), dzielenie z użyciem długości bitowej (`800194C8`) i tablicy; przypadki zerowe zwracają ±0x4000; wynik w skali 16-bitowej (0x4000 = ćwierć okręgu) [V struktura, I skala]; wołana z `80014C30` |
| `800194C8` | 40 | **długość bitowa** liczby (`a0`): liczba przesunięć w prawo do zera [V] |
| `80019B44` | 412 | **macierz obrotu z trzech kątów 12-bitowych** (`a1,a2,a3 & 0xFFF`) → `s16` elementy macierzy w rekordzie `a0` (sin z `0x8008AEB0`, cos = +0x800 B), ustawia flagę `s16 +0x40 = 1` [V]; wołana z `8001AF88`, `8001BC94` |
| `8001C6D8` | 328 | macierz obrotu z kątów `s16 +0x74/+0x76/+0x78` rekordu `a1` (sin `80014C5C`, cos `80014C80`) → `s32[9]` w `a0` (iloczyny `>>12`) [V]; wołana z `8001AF88`, `8001B478`, `8001B7C4` (Skeleton.c/Radius.c) |
| `8001AC10` | 156 | węzeł hierarchii: `node+4 = a1` (rodzic/dane), pobiera z danych `+0xC/+0x10/+0x14` (rozmiary bryły) i ustawia środek obrotu `-(rozmiar)/2` przez `80019808`, zeruje kąty `s16 +8,+0xA,+0xC,+0x14,+0x16,+0x18` [V]; wołana z `80018880`, `80029A70`, `8006C678` |
| `8001CC94` | 268 | **kąt między dwoma wektorami**: `cos = dot / (|a|·|b|)` z długościami `8001CEC4`, ograniczenie ±0xFFF, potem `8001CF18` (arccos) [V struktura]; wołana z `8001FB60`, `80023FEC`, `80026CD0` (sterowanie/AI, doc 58) |
| `8001CDE8` | 152 | iloczyn wektorowy `a0 = a × b` (a=`a1..a3` jako 3 słowa, b na stosie), wynik `>>9` [V]; wołana z `80023FEC` |
| `80029A18` | 88 | **utworzenie głównej sterty**: `8000E920(*(0x800A9618), 0x184C00)` (≈1,6 MB), zeruje `s16 0x8008A970`, kopiuje wskaźnik sterty do `0x800AA030`, `0x800AA060`, `0x800A9610` (główny wskaźnik sterty, doc 69) [V]; wołana z `8004A1EC` |
| `8002C018` | 104 | **itoa dziesiętne**: zapis cyfr ASCII `'0'+(n%10)` **od najmłodszej** do bufora `a1` (do 9 cyfr) + bajt 0 – kolejność odwrotna (wołający odwraca lub rysuje od końca) [V]; wołana z `8002D350`, `80030E38` |
| `8002C464` | 292 | ustawienia RDP (`0xE7` sync, `0xFA` SetPrim, `0xFC…` combine) – dwie wersje zależnie od flagi `a4 == 1` – przygotowanie rysowania prostokątów HUD (gfx2d) [I]; wołana z `8005EE8C`, `8006BA04` |
| `80030D78` | 192 | dla 5 okrążeń przepisuje `ship+0xD0+4·i` (czasy okrążeń, doc 21) po zaokrągleniu do wielokrotności 6 (`n/6·6`) do tabeli `0x800A10C8` (stride 0x10); statek wg `a1` (0 = `0x800A5E2C`, 1–3 = `0x800AA08C…`) [V]; wołana z `8002D350`, `8006C130` |
| `80034250` | 64 | licznik pętli do `byte 0x800AA0D4` (liczba graczy/ekranów) – zwraca wartość [?] |
| `80036448` | 120 | **tekst wyrównany do prawej**: szerokość = Σ(3 dla spacji i `I`, 6 dla pozostałych) px; woła `DrawText` z `x = a1 − szerokość` [V, zgodne z doc 66]; brak bezpośredniego wołającego (wskaźnik/ niewykorzystana) |

# Część 4 (0x80043B10–0x8004FB04)

| adres | rozm. | opis [V = asembler, I = wniosek] |
|---|---|---|
| `80043B10` | 144 | zmiana koloru w liście poleceń: w DL od `a0` szuka komendy `0xFA` (SetPrimColor), nadpisuje kolor `RGBA = (a1,a2,a3,stack+0x10)`; przeszukuje maks. `stack+0x14` komend, kończy na `0xB8` (EndDL) [V]; wołana z `800456B4`, `800459EC` (cząstki/efekty, doc 60); odpowiednik `80014578` |
| `80049058` | 60 | predykat po `typ−1` (1–19, tablica skoków `0x80001F40`) → 0/1 [V]; wołana z `80049094` (typy wielokątów, por. `8000D9F0`) |
| `80049AA8` / `80049B0C` | 100/96 | **żądania zdarzeń**: jeśli `tab[a0]` (`0x800BEF40`) ≠ 0 → wpis `0x800BEF50+12·a0`: `+4 = a0`, `s16 +0 = 1` (AA8) lub `0` (B0C) i `osSendMesg`-podobne `80080700(0x800BEF80, …, 1)` [V struktura, I przeznaczenie – sygnalizacja Pak/ wibracji (rumble)]; wołane z `8004986C`, `80049B6C`, `80049D08` |
| `80049F60` | 88 | inicjalizacja semafora/kolejki: `8007FA70(0x800BEFC0, 0x800BEFB0, 4)` (osCreateMesgQueue), flaga `0x80092070 = 1`, wysłanie komunikatu `80080700(q, 0, 0)` [V]; wołana z `80049FB8` |
| `80049FB8` | 64 | **zablokuj** (wait): jeśli `0x80092070 == 0` → init (`80049F60`), potem `800769C0(q, &msg, 1)` (osRecvMesg blokujące) [V]; wołana z `800499B4`, `80049E20`, `80065DC0` |
| `80049FF8` | 56 | **odblokuj**: `80080700(q = 0x800BEFC0, 0, 0)` (osSendMesg) [V]; para do `80049FB8` – muteks dostępu do Controller Pak/ wibracji [I] |
| `8004D820` | 104 | rejestruje obiekt `a0` pod indeksem `a1`: `0x8009219C[a1] = a0`; kopiuje jego pozycję (`*(a0+0x30)+0x14/+0x18/+0x1C`) do tablic `0x800921E4[a1]`, `0x800921F0[a1]`, `0x800921FC[a1]` [V]; wołana z `80009E70` |
| `8004DE0C` | 40 | zeruje 15 słów tablicy `0x800921A8…0x800921E4` (15 = liczba statków, **zakres odtwarzany przy pominięciu klatki, doc 11**) [V] |
| `8004DFB0` | 88 | dla każdego z 15 wpisów `0x800921A8[i] ≠ 0` wywołuje `8004DE34(i)` (rysowanie/ usunięcie obiektu statku) [V]; wołana z `RaceRender` (`8004C148`) |
| `8004F63C` | 36 | `byte 0x80092080[a0 & 0xFF]` – odczyt tablicy bajtów [V]; wołana z `80015CA0` |
| `8004F660` | 132 | **RenderListInit**: dla `n = *(a0)` wpisów (12 B, `*(a0+8)`) zeruje `+0,+4`, ustawia `+8 = *(0x800A5198 + 4·(i + *(a0+4))) + 0x20` (wskaźnik na dane obiektu z tablicy modeli), zeruje `a0+0xC/+0x10`, ustawia globalny wskaźnik puli węzłów `*(0x800C4628) = 0x800C3440` [I]; wołana z `800110A0`, `80011CE0`, `80017760` |
| `8004FB04` | 76 | **RenderListAddNode**: pobiera węzeł 12 B z puli `*(0x800C4628)`, wstawia do listy `*(a0+8)` (`+0` = poprzedni, `+4 = a2`, `+8 = *a1`), przesuwa pulę o 0xC [I]; wołana z `80016764`, `80016E34`, `80043CC0` (DrawObjectLists/ cząstki) |

Uwaga dla portu: pula węzłów `0x800C3440…` i listy rysowania są odbudowywane co klatkę – bez potrzeby przywracania przy pominięciu klatki logiki (doc 11) [I].

## Dla portu
Żadna z tych funkcji nie wymaga zmian; stuby i wrappery są rekompilowane bez modyfikacji [I].
