# 15 – Skrót wiedzy o kodzie gry (adresy, struktury, funkcje) zebrany przy pracy nad portem

Zbiorcza ściąga: to, co wiemy o kodzie gry z analizy asemblera, wygenerowanego C (`RecompiledFuncs`) i testów w grze. Szczegóły i uzasadnienia są w docs 01–14; tu jest szybki indeks.
Oznaczenia: **[V]** = odczytane z kodu (lub sprawdzone testem), **[I]** = wniosek, **[N]** = nietestowane w grze.
Adresy to adresy wirtualne N64 (KSEG0). Funkcje nazywane `func_XXXXXXXX`.

## 1. Pamięć i konwencje przy recompilacji
- RDRAM w silniku jest „zamieniony bajtowo”: słowa (32 bit) dostępne bezpośrednio, półsłowa pod adresem `addr ^ 2`, bajty pod `addr ^ 3` [V] (`w64_h`, `w64_p8`, makra `MEM_W/MEM_H/MEM_B`).
- Rejestry w wygenerowanym C są 64-bitowe ze znakiem: stałe adresów trzeba pisać `(gpr)(int32_t)0x800A5E2C` [V].
- Hook (`[[patches.hook]]`, `before_vram`) wykonuje się tuż przed instrukcją o danym adresie; na wejściu funkcji `ctx->r29` to jeszcze stos wołającego, więc argumenty stosowe są pod `MEM_W(0x10…, r29)` [V]. W hooku na wejściu można zrobić `return` (trzeba wtedy samemu ustawić `ctx->r2`).
- Hooki są w C bez deklaracji (flaga `-Wno-implicit-function-declaration`); nowa funkcja hosta = zmiana `w64_game_api.h`, `game_loader.cpp`, `module/w64_game_module.cpp` + przebudowa silnika i modułu [V].

## 2. Gracze, statki
| co | adres | opis |
|---|---|---|
| indeks statku gracza 1 | `0x800A5E2C` | `g_ship_p1` [V] |
| indeksy graczy 2–4 | `0x800A9F8C/90/94` | [V] |
| liczba graczy (bajt) | `0x800C5B30` | [V] (też w pętli rysowania pauzy) |
| tablica statków | wskaźnik pod `0x800AA0A4` | krok **0x108** na statek [V] |
| pozycja statku | +0x44 / +0x48 / +0x4C (s32) | [V] (używane przez mnożnik prędkości) |
| broń w posiadaniu | +0xBE | [V] |
- Mnożnik prędkości: hook na wejściu `func_8001DB1C` (zapamiętuje pozycję) i na `0x8001ECB4` (dodaje `(pct−100)/100` × przemieszczenie z kroku) [V].
- AI strzela przez `func_800372B8` (a2 = indeks statku). Miny i inne byty idą przez `func_80036A40` – niepokryte hookiem „SI bez broni” [V].

## 3. Kody wbudowane w grę (detektor `func_80027648`, `PadUpdateAndCheats`)
Flagi bajtowe w `0x80091C24+n`:  `0x24` ammo (po użyciu broni statek dostaje kolejną losową), `0x26` energia, `0x27` czas (czas się kończy, ale gra nie), `0x28` podwójne obrażenia, `0x29` wszystkie statki, `0x2A` Velocitar [V].
Samo ustawienie flagi nie wystarcza dla statków i toru: detektor zapisuje też wpisy tablic menu – bajt **`0x800933C9`** (statki) i **`0x80093249`** (Velocitar) [V]. Flagi trzeba zapisywać też co klatkę w wyścigu (`w64_race_update_hook`), nie tylko w menu [V].
Flagi czytają m.in. `func_8005E810` (menu 3→4 statki), `func_8005318C`, `func_8005CC94`, `func_8005D104` (Velocitar).

## 4. Wyścig: okrążenia, timery, HUD
- Liczba okrążeń: `RaceInit = func_80029A70` czyta bajt `+0xF` struktury opcji `frontendOptions_g` (`0x800C5B20`) przy `0x80029B60`; zapisuje do `+5`, `(−1)` do `+4` i do `0x800A5E30` [V]. (Cheat „liczba okrążeń” usunięty – plan: zmienić opcję w menu gry.)
- HUD: `func_8002D350` (woła też `func_800339C0` – timer checkpointu, więc **nie wolno jej pomijać**). Zwraca w `v0` wskaźnik listy wyświetlania; ukrywanie = zwrócenie wskaźnika z wejścia (`MEM_W(0x20, sp)` na wejściu, nadpisanie `r2` przy `0x80030A14`) [V]. Komunikaty wyścigu ("LAP RECORD", "PERFECT LAP"…) są w tej samej funkcji.
- Pauza i ekran końcowy: moduł `Racefunc.c` (`0x8006E8F8…`).

## 5. Menu pauzy [V z asemblera, N w grze]
- `func_8006E1B0(a0=0x800A9F70, a1=wskaźnik DL, a2, a3, stos…)` wołana co klatkę z GameThread (`0x8004A898`). `*(a0) < 0` = brak pauzy; `a0+0` kursor (−1 po wyjściu), `+0x10` licznik animacji, `+0x16` stan menu, `+0x17` wybrana pozycja, `+0x18` stan potwierdzenia, `+0x19` flaga okna potwierdzenia.
- Stan przycisków składany do `$s4` (`0x8006E24C–0x8006E27C`: `lhu 4(entry)` | bity z `0xE(entry)`; tabela pada `0x800B6060 + 18*indeks`); testy przez `func_800275BC(maska, $s4)`: maska 6 = wyjście z pauzy (Start), 5 = zatwierdzenie.
- Rysowanie: `func_8006EF48` (tytuł "PAUSED" + 3 lub 4 pozycje: CONTINUE/RESTART/…, co 0xC px od y=0x5F, napisy od `0x80004208`, pomocnicza `func_8002CB40` rysuje pozycję), `func_8006F268` (okno „ARE YOU SURE…”), `func_8006F508(a0, a1=kursor, a2=indeks)` → `func_8004370C(a2, 0, kursor, 1)` – półprzezroczyste przyciemnienie (per gracz).
- Bufor listy pauzy: początek `0x80096A40`, wskaźnik zapisu `0x80096A44`; kontrola rozmiaru w `func_8006E8F8` (napis `MaxLength < PAUSE_DLIST_SIZE`).
- Schowanie menu: hooki z docs 14 §10.

## 6. Kamera (szczegóły w docs 14 §7–9)
- Struktura kamery gracza: `D_800CBAF0 + 0x1C*i`: +0 węzeł (pozycja s32 pod `węzeł+0x14/18/1C` zapisana jako **−P/2**, flaga brudna `+0x40`), +4 sekcja toru, +8 yaw, +0xA pitch (kąty 12-bitowe, `func_80014C30` = atan2).
- Orientacja: macierz 3×3 s16 (1.0 = 0x1000) pod `*(węzeł+0x44)`, budowana przez `func_80019820(q, pitch, yaw, roll)`; po zmianie flaga `q+0x40`; `func_80019CE0` składa łańcuch przy ustawionej fladze [V].
- Tablica sinusów: **`0x8008AEB0`** (s16, skala 0x4000, kosinus = przesunięcie o 0x400 elementów) [V – wzory macierzy sprawdzone na oryginalnej funkcji w chmurze].
- Sekcja toru kamery: `func_8001CA78(poprzednia, x, y, z)` – lokalne szukanie (3 wstecz po `+4`, 6 w przód po `+8`; pozycja sekcji `+0xC/+0x10/+0x14`, flagi `+0x96`) [V].

## 7. Wejście, broń, zapis
- Przyciski i zbocza: docs 11–12; wybór broni z klawiszy/pada (`sel_wep.txt`) wpisuje do `w64_give_weapon_pl[4]` [V].
- Zapis gry: plik `wipeout64_pak.bin` (pamięć kontrolera, tylko pad 1); autosave/autoload sterowane opcjami launchera [V].
- Start gry: logo/informacje prawne pomijane opcją „Szybki start” (`boot_skip`) [V].

## 8. Czego NIE wiemy / do zbadania
- Skala jednostek świata (prędkość wolnej kamery 6000 j./s to zgadywanka), znak osi Y względem pochylenia [N].
- Czy ikona broni w HUD jest częścią `func_8002D350` (przy schowaniu menu) [N].
- Dodanie nowej pozycji w menu pauzy (licznik pozycji, tablice napisów, kursor) – nie zbadane.
- Miny/inne byty wystrzeliwane przez `func_80036A40`; rozwidlenia toru w kamerze; wielu graczy w wolnej kamerze.
- Dokładne znaczenie `0x800A9F70+0x10…0x19` poza wypisanym, `func_8004370C` (rysuje całoekranowy prostokąt?).
