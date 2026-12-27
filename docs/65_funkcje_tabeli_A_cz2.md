# 65. Funkcje z tabeli A (doc 61) – część 2

Legenda: [V] odczyt asemblera, [I] wniosek, [?] nieustalone.

## `func_8001F33C` (Dynam.c) – tworzenie punktów kontrolnych/stref z rekordów sekcji toru [V]/[I]
- Wołana z `func_800186BC` (`Initrace.c`), tylko przy inicjalizacji wyścigu [V]. Argumenty: `a0` = obiekt/sekcja (`+0x8E` indeks sekcji, `+0x98` numer), `a2` wskaźnik na licznik `checkPointCount`, `a3` tablica rekordów (6 B: `+0` numer, `+2` typ, `+4` bajt) [V].
- Szuka w tablicy sekcji (`*(0x8008A98C)+0x1C`, rekordy 0x14 B) pierwszego rekordu z bitem `0x1` w `+0xF`; zależnie od bitów `+0xF`: `0x2` (przy trybie `0x800AA024` = 6/0/3 i warunkach `0x800C5B35/5B78`) – kolor RGB (0xFF,0x23,0x75) różowy; `0x20` – (0x23,0x23,0xFF) niebieski; `0x40` – (0x80,0,0) ciemnoczerwony; `0x80` – zapisuje rekord punktu kontrolnego (typ 0xA, numer z `+0x98`) i inkrementuje licznik; wartość licznika porównywana z `MAX_CHECKPOINTS` (assert `(*checkPointCount) < MAX_CHECKPOINTS` z napisu ROM `0x80001174`) [V]. [I] kolory służą wizualizacji stref toru (pit/boost/zakręty) – bity `+0xF` rekordu sekcji to flagi stref.
- Port/60 FPS: tylko inicjalizacja, brak zależności od klatek [I].
  - **Weryfikacja [V]:** `func_8001F33C` jest wołana wyłącznie z `func_800186BC` (3× jal: 0x8001873C, 0x80018798, 0x800187EC), a ta jedynym `jal` z 0x80029E40 wewnątrz `func_80029A70` (RaceInit, 0x80029A70–0x8002A320). Czyli wykonywana raz przy starcie wyścigu – bez zależności od klatek. Analogicznie `func_8003809C` (jal z 0x8002A1BC) i `func_800648F0` (jal z 0x80029CA8) są wołane tylko z RaceInit.

## `func_8003809C` – oznaczanie sekcji toru zależne od toru [V]/[I]
Wołana z `RaceInit` (`0x80029A70`). Pętla po rekordach (`*(0x8008A98C)+0x8` liczba, `+0x20` tablica): czyści bajt, a potem **ustawia bajt = 1**, gdy numer sekcji (`s16 −3`) leży w zakresach zależnych od numeru toru (`*(0x800A9F05)` = id toru 2,1,8,0xD,0x11,6,0x14… – kilka tuzinów przedziałów, np. tor 2: `0x67–0x9D`, `0xBF–0xDC`, `0x10E–0x181`) [V]. [I] lista stref specjalnych toru (np. tunele/ukryte/obszary bez efektu) – dokładne znaczenie flagi [?]. Zamiast ręcznego odtwarzania zakresów w razie potrzeby wystarczy ta tablica z asemblera.

## `func_800648F0` – inicjalizacja tablic kolorów/pozycji elementów HUD [V]/[I]
Wołana z `RaceInit`; kopiuje 21 rekordów 8 B z `0x800967A8` do `0x800D9870` (−0x6790) i buduje dwie tablice rekordów 16 B (`0x800C5F20` i `0x800C60C0`, `0x800D9790`): pozycje x,y z przesunięciami `−0x90/−0x48/+0x48/+0x90`, kolory z tablic gracza `0x80096738/54/70/8C` wg trybu gry (`*(0x800C5B2C)−1`) [V]. [I] układ ikon/pasków HUD wg trybu (liczba graczy). Tylko inicjalizacja.

## Funkcje tylko skatalogowane (nieczytane szczegółowo) [?]
| Adres | Rozmiar | Wołająca | Plik (doc 63) | Wstępna rola [I] |
|---|---|---|---|---|
| `80036504` | 988 | `800661D4` | – | duże wczytywanie z cartridge (stałe `0x355160/0x355F90`, `0x4EC4…` – adresy ROM) |
| `8003575C` | 980 | `8002D350`, `80030E38`, `80034290`, `800518DC`, `800630C8` | gfx2d | wypisywanie tekstu 2D (używana przez HUD, ekran końca, menu) |
| `80015694` | 936 | `80015CA0` | Track.c | test bliskości punktu do odcinków toru, zwraca 0/1 [V, doc 71 – poprzedni opis „budowa tablicy sekcji” był błędny] |
| `80062E1C` | 684 | `80063274` | – | tablice stałych `0x800027D8…`/`0x800037F8…` |
| `8006AD10` | 616 | `8005AC14` | – | stałe `0x80003D58…` (menu/ścieżka zapisu) |
| `80034B60` | 516 | `80034D64` | gfx2d | komendy RDP (`0xE4280000`, `0xB3`, `0xB4`) – rysowanie prostokątów 2D |
| `80014DF4` | 496 | `80014FE4`, `80067F2C`, `80068768`… | – | funkcja pomocnicza cząsteczek/rysowania (bez globali) |
| `8000F5F4` | 492 | `8005EE8C` | Error.c | tekst „BOTTOM C / TOP C / UNKNOWN INDEX / ACTION” – ekran konfiguracji przycisków |
| `8000A884` | 472 | `80012374`, `800379D8`, `80046068` | Scene.c | alokacja i wczytanie obiektu (2× alokator `8000E990`) |

## Pogłębienie – `func_8003575C` (gfx2d) [V]/[I]
- **To `DrawButton` (nazwa z doc 04): rysuje przycisk/etykietę – ramkę z ikoną i napisem; sam napis rysuje `DrawText` (`80035C98`, doc 66) wołany 5×.** Argumenty: `a0` x, `a1` y, `a2` typ ikony (0x1 = osobny wariant, 0xC–0x11 = 6 typów przez tablicę skoków `0x80001AD0`), `a3` bieżący wskaźnik display listy (`glist2D`), `sp+0x38` kolejny wskaźnik zapisu [V].
- Dla każdego typu: `func_80035C98` (rezerwacja/rozmiar prostokąta ikony, 5 wywołań), potem zapis komend F3DEX: `0xE7000000` (pipesync), tryby `0xFCFFFFFF/0xFFFCF279` (setcombine – kolor/tekstura), `0x09000018` (G_DL do tekstury), `0xBE000000`/`0xBD000000` (komendy sprite/tekstura), adresy tekstur z `0x800B-0x2950/-0x2938/-0x2ED0/-0x2EF0` (czyli tekstury ikon w pamięci gry; `0x8009238C`/`0x800923AC` = wskaźnik/indeks bieżącej ikony i bazy tekstur) [V].
- Wołana z HUD (`8002D350`), ekranu końca (`80030E38`), loadera (`80034290`), menu (`800518DC`), `800630C8` [V] → ikony przycisków A/B/Z/C w podpowiedziach.
- 60 FPS: rysowanie 2D, bez stanu; [?] Port Linux/Steam Deck: ikony są przycisków N64 – ewentualna zamiana na przyciski innego pada wymagałaby podmiany tych tekstur (adresy powyżej).
- Funkcja tekstu/czcionki: `DrawText` `80035C98` – patrz doc 66.
