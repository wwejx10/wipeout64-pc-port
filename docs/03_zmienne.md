# Zmienne globalne

Wszystkie symbole `D_xxxxxxxx` używane bezpośrednio (lui+lw/sw) przez kod: typ wywnioskowany z szerokości dostępów. Struktury dostępne przez wskaźnik (np. statki) opisuje `02_struktury.md`.

## Nazwane (pewność V/I)

| adres | nazwa | typ | opis | pewn. |
|---|---|---|---|---|
| 8008A9D8 | g_raceLoaded | u32 | 1 = wyścig zainicjowany. | V |
| 8008A9DC | g_frontendLoaded | u32 | 1 = menu zainicjowane. | V |
| 8008A9F0 | g_contPattern | u8 | Maska podłączonych kontrolerów (osContInit). | V |
| 8008FAD8 | g_camChaseFlag | u32 | 1 gdy aktywna kamera pościgowa. | I |
| 8009204C | g_rumbleTimer | u32[4] | Licznik klatek wibracji gracza. | I |
| 8009205C | g_rumbleActive | u32[4] | Czy wibracja trwa na porcie. | V |
| 80092180 | g_gameState | u32 | Stan gry: 0 start, 1 wyścig, 4 menu (2,3 nieużywane). | V |
| 800921A8 | g_animTexTable | ptr[] | Tablica animowanych tekstur toru. | V |
| 80096994 | g_multiFlag | u32 | =(graczy>=2) ustawiane w RaceInit; czytane przy ładowaniu toru. | V |
| 800969B0 | g_idleCounter | s32 | Licznik klatek zmiany wejść w BootThread. | I |
| 800993E4 | g_gfxSeg1 | ptr | Segment 1 RSP: statyczny blok danych graficznych (viewporty, DL trybów RDP) – używane jako adres bazowy w MOVEWORD segmentu. | I |
| 80099610 | g_heapMain | Heap* | Główna sterta gry (argument HeapAlloc). | V |
| 80099614 | g_heapA | Heap* | Sterta pomocnicza A. | I |
| 80099618 | g_heapRace | Heap* | Sterta wyścigu. | I |
| 8009BA20 | g_viewMtx | Mtx | Macierz widoku/bazowa mnożona z projekcją (guMtxCatL). | I |
| 8009BD24 | g_pad1Buttons | u16 | Przyciski pada 1. | I |
| 800A0EE0 | g_dlWrite | Gfx* | Wskaźnik zapisu bieżącej listy rysowania (+0x48A8 od początku struktury klatki). | I |
| 800A1044 | g_cam_handler_p1 | fnptr | Funkcja trybu kamery gracza 1. | V |
| 800A5198 | g_materialDLs | ptr[] | Tablica wskaźników do DL materiałów (indeks = materiał); używana przez RenderListReset. | V |
| 800A5E18 | g_cam_handler_p2 | fnptr | Funkcja trybu kamery gracza 2. | V |
| 800A5E1C | g_cam_handler_p3 | fnptr | Funkcja trybu kamery gracza 3. | V |
| 800A5E20 | g_cam_handler_p4 | fnptr | Funkcja trybu kamery gracza 4. | V |
| 800A5E2C | g_ship_p1 | s32 | Indeks statku gracza 1 (-1 brak). | V |
| 800A9F8C | g_ship_p2 | s32 | Indeks statku gracza 2. | V |
| 800A9F90 | g_ship_p3 | s32 | Indeks statku gracza 3. | V |
| 800A9F94 | g_ship_p4 | s32 | Indeks statku gracza 4. | V |
| 800AA024 | g_gameType | s32 | Tryb gry (0 wyścig, 1 time trial?, 3, 6..., **0x63 (99) = koniec wyścigu/wyjście, ustawiane przez `func_8006CD1C`** [V doc 58]). | I |
| 800AA088 | g_soundOff | s32 | 1 = dźwięk wyłączony w PlaySfx. | I |
| 800AA0A4 | g_shipArray | Ship* | Tablica statków; element 264 B (0x108): +0x10 flagi (0x40 = sterowany przez gracza?, 0x8 ...), +0xB0 u16 flagi, +0xBE stan. | I |
| 800AA0F8 | g_padHeld | u16[4] | Przyciski padów (po porcie), bit 0x8000 = A. | I |
| 800AAE5C | g_skyDlWrite | Gfx* | Wskaźnik zapisu bufora list nieba (od 0x800C6268). | V |
| 800AAED0 | g_pad1Prev | u16 | Poprzedni stan pada 1. | I |
| 800AAEF8 | g_pad1Pressed | u16 | Zbocza wciśnięć pada 1. | I |
| 800BEF40 | g_rumblePresent | u32[4] | Czy w porcie jest Rumble Pak. | V |
| 800BEF80 | g_rumbleQueue | OSMesgQueue | Kolejka komunikatów wibracji. | V |
| 800C31D8 | g_frameQueue | OSMesgQueue | Kolejka klatek scheduler -> GameThread. | V |
| 800C44D8 | g_trackRL | RenderList | Lista rysowania toru (bufor DL toru). | I |
| 800C4628 | g_rlNodePool | ptr | Wskaźnik na wolny węzeł puli list rysowania (początek D_800C3440). | V |
| 800C5B20 | frontendOptions_g | struct | Opcje wyścigu z menu: +0x00 drużyna(<15), +0x04 klasa(<4), +0x08 id WAD toru, +0x0C ?, +0x10 numPlayers(u8, <=4), +0x14 ownShip[4], +0x24 screenLayout[4], +0x3B+4*gracz port pada gracza. | V |
| 800C5B2C | g_trackIndex | u32 | Indeks toru/środowiska (switch efektów toru, zasięg rysowania: 7 -> inny). | I |
| 800C5B30 | g_numPlayers | u8 | = frontendOptions_g.numPlayers (0 w menu). | V |
| 800CE6C8 | g_frames | Frame[2] | Dwa bufory klatki (podwójne buforowanie), każdy 0x7BB8 B: +0x3A8.. macierze, +0x4A8 początek DL, +0x7BA8 wskaźnik segmentu 2, +0x7BB0 flaga klatki, +0x7BB4 flagi (bit0=menu). | V |

## Wszystkie zmienne (R = liczba odczytów, W = zapisów)

| adres | nazwa | typ | R | W | obszar | funkcje czytające | funkcje zapisujące |
|---|---|---|---|---|---|---|---|
| 1000000 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| 1000010 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| 1000030 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| 1000050 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| 1000060 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| 1000070 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| 1000080 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| 1000090 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| 10000B0 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| 1000130 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| 1000168 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| 10001B0 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| 10001D8 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| 17CCA0 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| 1ECCC0 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| 25FB0 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| 2669E0 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| 26CB0 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| 27F80 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| 2D1DA0 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| 3463A0 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| 355F90 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| 375E50 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| 386830 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| 3DB430 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| 3E2A60 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| 3E5460 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| 3E5700 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| 3E59A0 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| 3E5DC0 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| 3E8F10 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| 80000000 |  | u32/ptr | 0 | 1 | rodata (napisy, tablice skoków) |  | osInitialize |
| 80000004 |  | u32/ptr | 0 | 1 | rodata (napisy, tablice skoków) |  | osInitialize |
| 80000008 |  | u32/ptr | 0 | 1 | rodata (napisy, tablice skoków) |  | osInitialize |
| 8000000C |  | u32/ptr | 0 | 1 | rodata (napisy, tablice skoków) |  | osInitialize |
| 80000300 |  | u32/ptr | 7 | 0 | rodata (napisy, tablice skoków) | 80065C10, 800661D4, 800733C8, __osViInit, osInitialize |  |
| 80000308 |  | u32/ptr | 2 | 0 | rodata (napisy, tablice skoków) | 8007FD60, osPiRawStartDma |  |
| 8000030C |  | u32/ptr | 1 | 0 | rodata (napisy, tablice skoków) | osInitialize |  |
| 8000031C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80000538 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80000554 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80000598 |  | f64 | 1 | 0 | rodata (napisy, tablice skoków) | 80009D04 |  |
| 800005A0 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 80009D04 |  |
| 800005A4 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800005C8 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800005D0 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 8000060C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80000638 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80000650 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80000654 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80000660 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80000668 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80000674 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80000680 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 8000068C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80000694 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 8000069C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800006A4 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800006AC |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80000734 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 8000073C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80000744 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 8000074C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 8000075C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80000760 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80000764 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80000768 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 8000076C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80000774 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 8000077C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80000784 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80000790 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 8000079C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80000894 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800009C0 |  | f64 | 1 | 0 | rodata (napisy, tablice skoków) | 8000DE5C |  |
| 800009E8 |  | f64 | 1 | 0 | rodata (napisy, tablice skoków) | 8000E098 |  |
| 80000A30 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80000A40 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80000ABC |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80000AC4 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80000AD4 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80000AE4 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80000AEC |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80000B00 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80000B10 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80000B24 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80000B48 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80000B88 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80000BB0 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80000C08 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80000C84 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80000D08 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80000D24 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80000D2C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80000D70 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80000DB0 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80000DF0 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80000E34 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80000E74 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80000EA4 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 8001812C |  |
| 80000EA8 |  | f64 | 1 | 0 | rodata (napisy, tablice skoków) | 8001812C |  |
| 80000EB0 |  | f64 | 1 | 0 | rodata (napisy, tablice skoków) | 8001812C |  |
| 80000EB8 |  | f64 | 1 | 0 | rodata (napisy, tablice skoków) | 8001812C |  |
| 80000EC0 |  | f64 | 1 | 0 | rodata (napisy, tablice skoków) | 8001812C |  |
| 80000EC8 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 8001812C |  |
| 80000ECC |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 8001812C |  |
| 80000ED0 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 8001812C |  |
| 80000EE0 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80000EEC |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80000F34 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80000FA0 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80001028 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80001040 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80001080 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 8000108C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800010C8 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800011D8 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80001220 |  | f64 | 1 | 0 | rodata (napisy, tablice skoków) | 80020CF8 |  |
| 80001228 |  | f64 | 1 | 0 | rodata (napisy, tablice skoków) | 80020CF8 |  |
| 80001230 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | ShipBehavior_C |  |
| 80001234 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | ShipBehavior_C |  |
| 80001238 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | ShipBehavior_C |  |
| 8000123C |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | ShipBehavior_C |  |
| 80001240 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | ShipBehavior_C |  |
| 80001244 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | ShipBehavior_C |  |
| 80001264 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80001268 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80001290 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 8000129C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800012B0 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 80027228 |  |
| 800012B4 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 80027228 |  |
| 80001338 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80001340 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80001348 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80001350 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80001364 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80001370 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80001378 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80001384 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800013D4 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800013E4 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 8000141C |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 8002AA38 |  |
| 80001420 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 8002AA38 |  |
| 80001424 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80001434 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80001444 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 8000144C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80001454 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 8000145C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80001468 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80001474 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80001480 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80001490 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80001498 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800014B0 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800014BC |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800014C0 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800014C4 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800014C8 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800014D4 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800014E0 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800014EC |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800014F0 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800014F4 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80001500 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 8000150C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80001518 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80001520 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80001530 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 8000153C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 8000154C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80001558 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80001564 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800015A4 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800015B0 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800015C4 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800015DC |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800015EC |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800015FC |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80001610 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80001624 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80001634 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80001650 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80001668 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80001680 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80001694 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800016B0 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800016C8 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800016D0 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800016D8 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800016E0 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800016E8 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800016F4 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800016F8 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800016FC |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80001700 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80001704 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 8000170C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80001718 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80001728 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 8000175C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800017B4 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 800339C0 |  |
| 800017F8 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80001800 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80001810 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80001820 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80001844 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80001868 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80001888 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80001894 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800018A0 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800018D8 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800018E4 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | RenderIdleFrame |  |
| 800018E8 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | RenderIdleFrame |  |
| 800018EC |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | RenderIdleFrame |  |
| 800018F0 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | RenderIdleFrame |  |
| 80001900 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80001928 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80001930 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 8000196C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800019B4 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800019BC |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800019CC |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800019DC |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80001A14 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80001A1C |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 80035498 |  |
| 80001A20 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 80035498 |  |
| 80001A24 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 80035498 |  |
| 80001A30 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80001A38 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80001A40 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80001A48 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80001A50 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80001A5C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80001A6C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80001A78 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80001A80 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80001A8C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80001A98 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80001AA4 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80001AE8 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80001ED0 |  | f64 | 1 | 0 | rodata (napisy, tablice skoków) | 80042764 |  |
| 80001F20 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80001F28 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80001F38 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 8000203C |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 8004BB10 |  |
| 80002040 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 8004BB10 |  |
| 80002044 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 8004BB10 |  |
| 80002048 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 8004BB10 |  |
| 8000204C |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 8004BB10 |  |
| 80002050 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 8004BB10 |  |
| 80002054 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 8004BB10 |  |
| 80002058 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 8004BB10 |  |
| 8000205C |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 8004BB10 |  |
| 80002060 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 8004BB10 |  |
| 80002064 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 8004BB10 |  |
| 80002068 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 8004BB10 |  |
| 8000206C |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 8004BB10 |  |
| 80002070 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 8004BB10 |  |
| 80002074 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 8004BB10 |  |
| 80002078 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 8004BB10 |  |
| 8000207C |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 8004BB10 |  |
| 80002080 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 8004BB10 |  |
| 80002084 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 8004BB10 |  |
| 80002088 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 8004BB10 |  |
| 80002090 |  | f64 | 1 | 0 | rodata (napisy, tablice skoków) | RaceRender |  |
| 80002098 |  | f64 | 1 | 0 | rodata (napisy, tablice skoków) | RaceRender |  |
| 800020A0 |  | f64 | 1 | 0 | rodata (napisy, tablice skoków) | RaceRender |  |
| 800020A8 |  | f64 | 1 | 0 | rodata (napisy, tablice skoków) | RaceRender |  |
| 800020B0 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | RaceRender |  |
| 800020B4 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | RaceRender |  |
| 800020B8 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | RaceRender |  |
| 800020BC |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | RaceRender |  |
| 800020C0 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800020FC |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002138 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002140 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800021A8 |  | f64 | 1 | 0 | rodata (napisy, tablice skoków) | 8004FB50 |  |
| 800021B0 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 8004FB50 |  |
| 800021B4 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 8004FB50 |  |
| 800021B8 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 8004FB50 |  |
| 800021C0 |  | f64 | 1 | 0 | rodata (napisy, tablice skoków) | 8004FCA4 |  |
| 800021C8 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 8004FCA4 |  |
| 800021CC |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 8004FCA4 |  |
| 800021D0 |  | f64 | 1 | 0 | rodata (napisy, tablice skoków) | 8004FCA4 |  |
| 800021D8 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 8004FCA4 |  |
| 800021DC |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 8004FCA4 |  |
| 800021E0 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 80050358 |  |
| 800021E4 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 80050358 |  |
| 800021E8 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 80050358 |  |
| 800021EC |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 80050358 |  |
| 800021F0 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 80050358 |  |
| 800021F4 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 80050358 |  |
| 800021F8 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 80050358 |  |
| 800021FC |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 80050358 |  |
| 80002200 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 80050358 |  |
| 80002204 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 80050358 |  |
| 80002208 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 80050358 |  |
| 8000220C |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 80050358 |  |
| 80002210 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 80050358 |  |
| 80002214 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 80050358 |  |
| 80002218 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 80050358 |  |
| 8000221C |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 80050358 |  |
| 80002220 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 80050358 |  |
| 80002224 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 80050358 |  |
| 80002228 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 80050358 |  |
| 8000222C |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 80050358 |  |
| 80002230 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 80050358 |  |
| 80002234 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 80050358 |  |
| 80002238 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 80050358 |  |
| 8000223C |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 80050358 |  |
| 80002240 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 80050358 |  |
| 80002244 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 80050358 |  |
| 80002248 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 80050358 |  |
| 8000224C |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 80050358 |  |
| 80002250 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 80050358 |  |
| 80002254 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 80050358 |  |
| 80002258 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 80050358 |  |
| 8000225C |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 80050358 |  |
| 80002260 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 80050358 |  |
| 80002264 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 80050358 |  |
| 80002268 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 80050358 |  |
| 8000226C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002278 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 80050CD0 |  |
| 8000227C |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 80050CD0 |  |
| 80002280 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 80050CD0 |  |
| 80002284 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 80050CD0 |  |
| 80002288 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 80050CD0 |  |
| 8000228C |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 80050CD0 |  |
| 80002290 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 80050CD0 |  |
| 80002294 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 80050CD0 |  |
| 80002298 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 80050CD0 |  |
| 800022B4 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800022C0 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800022C8 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800022D0 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800022DC |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800022E4 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800022F4 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002304 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002314 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002320 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 8000232C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002338 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002344 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002350 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002360 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002368 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002378 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002384 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 8000238C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002398 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800023A4 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800023AC |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800023B8 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800023C4 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800023D4 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800023E4 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800023F0 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002400 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002410 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 8000241C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002424 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 8000242C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002438 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002440 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 8000244C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002454 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002460 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002468 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002514 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002534 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002558 |  | f64 | 1 | 0 | rodata (napisy, tablice skoków) | FrontendRender |  |
| 80002560 |  | f64 | 1 | 0 | rodata (napisy, tablice skoków) | FrontendRender |  |
| 80002568 |  | f64 | 1 | 0 | rodata (napisy, tablice skoków) | FrontendRender |  |
| 80002570 |  | f64 | 1 | 0 | rodata (napisy, tablice skoków) | FrontendRender |  |
| 80002578 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | FrontendRender |  |
| 8000257C |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | FrontendRender |  |
| 80002580 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | FrontendRender |  |
| 80002584 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | FrontendRender |  |
| 80002618 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 8000263C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002658 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 8000267C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800026A4 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800026D0 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800026F4 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002718 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 8000273C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002760 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 8000277C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002784 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002794 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800027A0 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800027AC |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800027BC |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800027CC |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800027D4 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800027D8 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800027DC |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800027E0 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800027E4 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800027E8 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800027EC |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800027F0 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002834 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002844 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 8000284C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002854 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 8000285C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002868 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002884 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 8000289C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800028B4 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800028C0 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800028DC |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800028F4 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002900 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002918 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002930 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 8000293C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002960 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002970 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 8000297C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002990 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800029A8 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800029B8 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800029D8 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800029F0 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002A08 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002A24 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002A40 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002A58 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002A70 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002A88 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002A9C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002AB0 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002AC4 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002AD8 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002AF0 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002B08 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002B14 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002B2C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002B44 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002B54 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002B64 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002B70 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002B84 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002BA0 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002BB4 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002BC8 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002BE4 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002BFC |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002C14 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002C24 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002C2C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002C30 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002C38 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002C44 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002C54 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002C68 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002C7C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002C80 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002C84 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002C94 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002CA4 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002CB8 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002CC4 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002CD8 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002CEC |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002D04 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002D0C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002D14 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002D24 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002D34 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002D44 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002D54 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002D64 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002D78 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002D8C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002DA0 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002DB0 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002DC0 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002DCC |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002DD8 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002DEC |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002E00 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002E0C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002E18 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002E24 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002E38 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002E4C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002E60 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002E6C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002E78 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002E90 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002EA4 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002EC0 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002ED8 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002EF0 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002F08 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002F20 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002F34 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002F48 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002F5C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002F74 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002F88 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002F98 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002FA8 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002FC0 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002FCC |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002FE4 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002FEC |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80002FFC |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 8000300C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003024 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003038 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 8000304C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003058 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003064 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003078 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 8000308C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003134 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003158 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800031C0 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800031D0 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800031E8 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800031FC |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 8000320C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003220 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003230 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003238 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003250 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003268 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003280 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003298 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800032AC |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800032B8 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800032D0 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800032E4 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800032F0 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003304 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003318 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 8000332C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003340 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003350 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003368 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 8000340C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003418 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003428 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003438 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 8000345C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 8000346C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003474 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 8000347C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003484 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003490 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 8000349C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800034A4 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800034AC |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800034B4 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800034D8 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003500 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 8000350C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003514 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 8000351C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 8000352C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003538 |  | u32/ptr | 1 | 0 | rodata (napisy, tablice skoków) | 8005DEB0 |  |
| 8000353C |  | u32/ptr | 1 | 0 | rodata (napisy, tablice skoków) | 8005DEB0 |  |
| 80003540 |  | u32/ptr | 1 | 0 | rodata (napisy, tablice skoków) | 8005DEB0 |  |
| 80003544 |  | u32/ptr | 1 | 0 | rodata (napisy, tablice skoków) | 8005DEB0 |  |
| 80003548 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 8005DFF0 |  |
| 8000354C |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 8005DFF0 |  |
| 80003550 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 8005DFF0 |  |
| 80003554 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 8005DFF0 |  |
| 80003558 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 8005DFF0 |  |
| 8000355C |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 8005DFF0 |  |
| 80003560 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 8005DFF0 |  |
| 80003564 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 8005DFF0 |  |
| 80003568 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 8005DFF0 |  |
| 8000356C |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 8005DFF0 |  |
| 80003570 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 8005DFF0 |  |
| 80003574 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 8005DFF0 |  |
| 80003578 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 8005DFF0 |  |
| 8000357C |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 8005DFF0 |  |
| 80003580 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 8005DFF0 |  |
| 80003584 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 8005DFF0 |  |
| 80003588 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 8005DFF0 |  |
| 8000358C |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 8005DFF0 |  |
| 80003590 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 8005DFF0 |  |
| 80003594 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 8005DFF0 |  |
| 80003598 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800035AC |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800035BC |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800035C8 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800035D8 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800035E4 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800035EC |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800035F4 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800035FC |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003608 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003614 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003644 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 8000366C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800036BC |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800036C8 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800036D0 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800036D8 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800036E0 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003770 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 8000377C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003788 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003794 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800037A0 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800037BC |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800037C8 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800037D8 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800037E8 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800037F8 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800037FC |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003800 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003804 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003808 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 8000380C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003810 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003814 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003818 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 8000381C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003820 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003824 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003828 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 8000382C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003830 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003834 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003838 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 8000383C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003840 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003844 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003848 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 8000384C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003850 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003854 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003858 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 8000385C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003860 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003864 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003868 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 8000386C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003870 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003874 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003878 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 8000387C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003880 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003884 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003888 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 8000388C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003890 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003894 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003898 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 8000389C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800038A0 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800038A4 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800038A8 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800038AC |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800038B0 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003B0C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003B24 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003B30 |  | adres struktury/tablicy/u8 | 2 | 0 | rodata (napisy, tablice skoków) | 80063274 |  |
| 80003B34 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003B3C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003B48 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003B50 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003B58 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003B5C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003B68 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003B6C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003B74 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003B84 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003B8C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003B9C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003BB0 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003C24 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 80064B48 |  |
| 80003C28 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 80064B48 |  |
| 80003C2C |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 80064B48 |  |
| 80003C30 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | SetupPlayerView_A |  |
| 80003C34 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | SetupPlayerView_A |  |
| 80003C38 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | SetupPlayerView_A |  |
| 80003C3C |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | SetupPlayerView_B |  |
| 80003C40 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | SetupPlayerView_B |  |
| 80003C44 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | SetupPlayerView_B |  |
| 80003C64 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 80065C10 |  |
| 80003C68 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 80065C10 |  |
| 80003CA8 |  | f64 | 1 | 0 | rodata (napisy, tablice skoków) | SchedulerThread |  |
| 80003CB0 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003CC0 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003CCC |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 800661D4 |  |
| 80003CE4 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003CF0 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003D58 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003DD8 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003E58 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003ED8 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003EE8 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003EF4 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003EFC |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003F08 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003F14 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003F20 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003F2C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003F3C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003F48 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003F54 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003F64 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003F8C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003F98 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80003FF8 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 8000400C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80004020 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80004034 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80004048 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80004058 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80004068 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 8000407C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 8000408C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80004098 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800040A8 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800040C0 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800040D4 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800040E0 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800040F0 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80004110 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 8000411C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80004208 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80004210 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 8000421C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80004224 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80004230 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 8000423C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 8000424C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80004260 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80004270 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80004284 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80004294 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800042A8 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800042AC |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800042E8 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800042F4 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80004340 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 8000437C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800043C4 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80004414 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 8006FC50 |  |
| 80004418 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 8006FC50 |  |
| 80004420 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80004430 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 80072330 |  |
| 80004438 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 80072330 |  |
| 80004440 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 80072330 |  |
| 80004450 |  | u8 | 3 | 0 | rodata (napisy, tablice skoków) | 80072410 |  |
| 80004550 |  | f64 | 1 | 0 | rodata (napisy, tablice skoków) | 80072AC8 |  |
| 80004558 |  | f64 | 1 | 0 | rodata (napisy, tablice skoków) | 80072D0C |  |
| 80004560 |  | f64 | 1 | 0 | rodata (napisy, tablice skoków) | 80072D54 |  |
| 80004568 |  | f64 | 1 | 0 | rodata (napisy, tablice skoków) | 80072E20 |  |
| 80004570 |  | f64 | 1 | 0 | rodata (napisy, tablice skoków) | 8007337C |  |
| 80004578 |  | f64 | 1 | 0 | rodata (napisy, tablice skoków) | 80074774 |  |
| 80004580 |  | f64 | 1 | 0 | rodata (napisy, tablice skoków) | 80074774 |  |
| 80004588 |  | f64 | 1 | 0 | rodata (napisy, tablice skoków) | 80074C3C |  |
| 80004590 |  | f64 | 1 | 0 | rodata (napisy, tablice skoków) | 80074D80 |  |
| 80004598 |  | f64 | 1 | 0 | rodata (napisy, tablice skoków) | 80074E94 |  |
| 800045A0 |  | f64 | 1 | 0 | rodata (napisy, tablice skoków) | 80074E94 |  |
| 800045A8 |  | f64 | 1 | 0 | rodata (napisy, tablice skoków) | 80074E94 |  |
| 800045B0 |  | f64 | 1 | 0 | rodata (napisy, tablice skoków) | 80074E94 |  |
| 800045B8 |  | f64 | 1 | 0 | rodata (napisy, tablice skoków) | 80074E94 |  |
| 800045C0 |  | f64 | 1 | 0 | rodata (napisy, tablice skoków) | 80074E94 |  |
| 800045C8 |  | f64 | 1 | 0 | rodata (napisy, tablice skoków) | 80074E94 |  |
| 800045D0 |  | f64 | 1 | 0 | rodata (napisy, tablice skoków) | 80074E94 |  |
| 800045D8 |  | f64 | 1 | 0 | rodata (napisy, tablice skoków) | 80074E94 |  |
| 800045E0 |  | f64 | 1 | 0 | rodata (napisy, tablice skoków) | 80074E94 |  |
| 800045E8 |  | f64 | 1 | 0 | rodata (napisy, tablice skoków) | 80074E94 |  |
| 800045F0 |  | f64 | 1 | 0 | rodata (napisy, tablice skoków) | 80074E94 |  |
| 800045F8 |  | f64 | 1 | 0 | rodata (napisy, tablice skoków) | 80074E94 |  |
| 80004600 |  | f64 | 1 | 0 | rodata (napisy, tablice skoków) | 80074E94 |  |
| 80004608 |  | f64 | 1 | 0 | rodata (napisy, tablice skoków) | 80075028 |  |
| 80004610 |  | f64 | 1 | 0 | rodata (napisy, tablice skoków) | AudioThread |  |
| 80004618 |  | f64 | 1 | 0 | rodata (napisy, tablice skoków) | AudioThread |  |
| 80004620 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 80076200 |  |
| 80004630 |  | f64 | 1 | 0 | rodata (napisy, tablice skoków) | guOrthoF |  |
| 80004640 |  | u16/adres struktury/tablicy | 1 | 0 | rodata (napisy, tablice skoków) | osSetIntMask |  |
| 800046C0 |  | u8 | 1 | 0 | rodata (napisy, tablice skoków) | 8007B4F0 |  |
| 80004730 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80004734 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 8000473C |  | u32/ptr | 1 | 0 | rodata (napisy, tablice skoków) | VFormat |  |
| 80004830 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80004878 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 8000487C |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80004880 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80004888 |  | f64 | 1 | 0 | rodata (napisy, tablice skoków) | 8007F100 |  |
| 80004890 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 800048B8 |  | f64 | 1 | 0 | rodata (napisy, tablice skoków) | 8007F7E0 |  |
| 800048C0 |  | f64 | 1 | 0 | rodata (napisy, tablice skoków) | 8007F7E0 |  |
| 800048C8 |  | f64 | 1 | 0 | rodata (napisy, tablice skoków) | 8007F7E0 |  |
| 800048D0 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 8007F7E0 |  |
| 800048E0 |  | f64 | 1 | 0 | rodata (napisy, tablice skoków) | 80080DA8 |  |
| 800048E8 |  | f64 | 1 | 0 | rodata (napisy, tablice skoków) | 80080EE8 |  |
| 800048F0 |  | f64 | 1 | 0 | rodata (napisy, tablice skoków) | 80081A34 |  |
| 800048F8 |  | f64 | 1 | 0 | rodata (napisy, tablice skoków) | 80081A34 |  |
| 80004970 |  | f64 | 1 | 0 | rodata (napisy, tablice skoków) | 80082B38 |  |
| 800049A8 |  | f64 | 1 | 0 | rodata (napisy, tablice skoków) | 800831DC |  |
| 800049B0 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 800831DC |  |
| 800049D8 |  | f64 | 1 | 0 | rodata (napisy, tablice skoków) | 80083750 |  |
| 80004A00 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80004A28 |  | f64 | 1 | 0 | rodata (napisy, tablice skoków) | 80087B50 |  |
| 80004A30 |  | f64 | 1 | 0 | rodata (napisy, tablice skoków) | 80087B50 |  |
| 80004A38 |  | f64 | 1 | 0 | rodata (napisy, tablice skoków) | 80087B50 |  |
| 80004A40 |  | f32 | 1 | 0 | rodata (napisy, tablice skoków) | 80087B50 |  |
| 80004A50 |  | f32 | 2 | 0 | rodata (napisy, tablice skoków) | 8007F7E0, 80087B50 |  |
| 80004A60 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80004B30 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80005950 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80006D80 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 80007D70 |  | adres struktury/tablicy | 0 | 0 | rodata (napisy, tablice skoków) |  |  |
| 8007B500 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 8007BDF0 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80087D10 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80087FD0 |  | adres struktury/tablicy | 0 | 0 | dane mikrokodów RSP |  |  |
| 800887D0 |  | adres struktury/tablicy | 0 | 0 | dane mikrokodów RSP |  |  |
| 80088FD0 |  | adres struktury/tablicy | 0 | 0 | dane mikrokodów RSP |  |  |
| 80089F90 |  | u32/ptr | 4 | 4 | dane mikrokodów RSP | 80008E5C, 80008F84, 80009008, 800090C0 | 80008E5C, 80008F84, 80009008, 800090C0 |
| 80089F94 |  | adres struktury/tablicy | 0 | 0 | dane mikrokodów RSP |  |  |
| 80089FBC |  | u32/ptr | 1 | 1 | dane mikrokodów RSP | 80008E5C | 80008E5C |
| 80089FC0 |  | f32/u32/ptr | 13 | 1 | dane mikrokodów RSP | RenderIdleFrame, 8004BB10, RaceRender, FrontendRender, 8005DFF0 | 8001A560 |
| 80089FC8 |  | u32/ptr | 1 | 1 | dane mikrokodów RSP | 80009618 | 80009618 |
| 80089FD0 |  | u32/ptr | 1 | 1 | dane mikrokodów RSP | 8000ADD0 | 8000ADD0 |
| 80089FE8 |  | adres struktury/tablicy | 0 | 0 | dane mikrokodów RSP |  |  |
| 8008A7F0 |  | adres struktury/tablicy | 0 | 0 | dane mikrokodów RSP |  |  |
| 8008A808 |  | adres struktury/tablicy | 0 | 0 | dane mikrokodów RSP |  |  |
| 8008A820 |  | adres struktury/tablicy | 0 | 0 | dane mikrokodów RSP |  |  |
| 8008A840 |  | u8/s8 | 5 | 1 | dane mikrokodów RSP | HashFileName | HashFileName |
| 8008A848 |  | u32/ptr | 1 | 1 | dane mikrokodów RSP | HeapAlloc | HeapAlloc |
| 8008A850 |  | u32/ptr | 0 | 1 | dane mikrokodów RSP |  | 8000ED50 |
| 8008A854 |  | adres struktury/tablicy/u32/ptr | 1 | 0 | dane mikrokodów RSP | 8000ED50 |  |
| 8008A970 |  | s16/u16 | 51 | 9 | dane mikrokodów RSP | TrackLoadChunks, StreamBegin, 80012374, RaceStartup, RaceInit | StreamBegin, RaceHeapInit, RaceInit, 800598A0, 8005AC14 |
| 8008A972 |  | s16 | 5 | 0 | dane mikrokodów RSP | 8000AAC4, 8000AC00, 8005AC14 |  |
| 8008A974 |  | u32/ptr | 14 | 1 | dane mikrokodów RSP | DrawShips, LoadTrackObjects, 8001F710, 80027228, 8002D350 | 8006EA10 |
| 8008A978 |  | u32/ptr | 2 | 4 | dane mikrokodów RSP | 8001CFAC, 8006EA10 | 8001CFAC, 8005BE30, FrontendInit, 8006EA10 |
| 8008A97C |  | u32/ptr | 0 | 1 | dane mikrokodów RSP |  | 8006CD1C |
| 8008A980 |  | u8/s8 | 2 | 1 | dane mikrokodów RSP | ShipBehavior_A | ShipBehavior_A |
| 8008A982 |  | s16 | 2 | 1 | dane mikrokodów RSP | 800339C0, 8006E1B0 | 8006C678 |
| 8008A984 |  | s16 | 0 | 1 | dane mikrokodów RSP |  | 8006C678 |
| 8008A986 |  | s16 | 0 | 10 | dane mikrokodów RSP |  | 8006C678, 8006CDB0, 8006E1B0 |
| 8008A988 |  | s16 | 2 | 0 | dane mikrokodów RSP | 80045628 |  |
| 8008A98C |  | u32/ptr/adres struktury/tablicy | 159 | 1 | dane mikrokodów RSP | DrawShips, LoadTrackObjects, 80015020, 800150BC, 8001517C | RaceInit |
| 8008A990 |  | u8 | 1 | 0 | dane mikrokodów RSP | 80012374 |  |
| 8008A994 |  | adres struktury/tablicy/u32/ptr | 1 | 0 | dane mikrokodów RSP | RaceUpdate |  |
| 8008A998 |  | adres struktury/tablicy/s16 | 0 | 1 | dane mikrokodów RSP |  | RaceInit |
| 8008A99A |  | s8/u8 | 1 | 1 | dane mikrokodów RSP | 8006AF78 | 80059D64 |
| 8008A99C |  | adres struktury/tablicy/s16 | 0 | 1 | dane mikrokodów RSP |  | RaceInit |
| 8008A9A0 |  | adres struktury/tablicy | 0 | 0 | dane mikrokodów RSP |  |  |
| 8008A9B4 |  | adres struktury/tablicy | 0 | 0 | dane mikrokodów RSP |  |  |
| 8008A9CC |  | u32/ptr | 4 | 2 | dane mikrokodów RSP | RaceUpdate | 8006BA04, 8006E1B0 |
| 8008A9D0 |  | u32/ptr | 32 | 2 | dane mikrokodów RSP | 800368E0, 8003833C, 80038A74, 80038AD8, 800396B4 | RaceRender |
| 8008A9D4 |  | u32/ptr | 2 | 2 | dane mikrokodów RSP | DrawShips, 80071E9C | 8006EA10 |
| 8008A9D8 | g_raceLoaded | u32/ptr | 3 | 2 | dane mikrokodów RSP | RenderMessageFrame, GameThread | GameThread, StartRace |
| 8008A9DC | g_frontendLoaded | u32/ptr | 2 | 3 | dane mikrokodów RSP | GameThread | GameThread, 8005A45C, 8006CC4C |
| 8008A9E0 |  | u32/ptr | 6 | 2 | dane mikrokodów RSP | RaceInit, 8004F3A8 | RaceInit |
| 8008A9F0 | g_contPattern | u8/adres struktury/tablicy | 11 | 0 | dane mikrokodów RSP | ReadPads, RumbleInit, ContRescan, 80049E20, GameThread |  |
| 8008A9F4 |  | adres struktury/tablicy | 0 | 0 | dane mikrokodów RSP |  |  |
| 8008AA94 |  | u32/ptr/adres struktury/tablicy | 4 | 2 | dane mikrokodów RSP | 80062240 | 80054620, 80062240 |
| 8008AAB0 |  | u32/ptr | 2 | 2 | dane mikrokodów RSP | TimDecompress, StreamRead | TimDecompress, StreamRead |
| 8008AAC0 |  | u32/ptr | 6 | 1 | dane mikrokodów RSP | DrawShips, 800146CC | 800146CC |
| 8008AAC4 |  | u32/ptr | 0 | 1 | dane mikrokodów RSP |  | 800146CC |
| 8008AAC8 |  | adres struktury/tablicy | 0 | 0 | dane mikrokodów RSP |  |  |
| 8008AAE8 |  | adres struktury/tablicy | 0 | 0 | dane mikrokodów RSP |  |  |
| 8008AB08 |  | adres struktury/tablicy | 0 | 0 | dane mikrokodów RSP |  |  |
| 8008AB28 |  | adres struktury/tablicy | 0 | 0 | dane mikrokodów RSP |  |  |
| 8008AB48 |  | adres struktury/tablicy | 0 | 0 | dane mikrokodów RSP |  |  |
| 8008AB54 |  | adres struktury/tablicy | 0 | 0 | dane mikrokodów RSP |  |  |
| 8008AB60 |  | adres struktury/tablicy | 0 | 0 | dane mikrokodów RSP |  |  |
| 8008AB6C |  | adres struktury/tablicy | 0 | 0 | dane mikrokodów RSP |  |  |
| 8008AB78 |  | adres struktury/tablicy | 0 | 0 | dane mikrokodów RSP |  |  |
| 8008AB84 |  | adres struktury/tablicy | 0 | 0 | dane mikrokodów RSP |  |  |
| 8008AB90 |  | adres struktury/tablicy | 0 | 0 | dane mikrokodów RSP |  |  |
| 8008AB9C |  | adres struktury/tablicy | 0 | 0 | dane mikrokodów RSP |  |  |
| 8008ABA8 |  | adres struktury/tablicy | 0 | 0 | dane mikrokodów RSP |  |  |
| 8008ABB4 |  | adres struktury/tablicy | 0 | 0 | dane mikrokodów RSP |  |  |
| 8008ABC0 |  | adres struktury/tablicy | 0 | 0 | dane mikrokodów RSP |  |  |
| 8008ABCC |  | adres struktury/tablicy | 0 | 0 | dane mikrokodów RSP |  |  |
| 8008ABD8 |  | adres struktury/tablicy | 0 | 0 | dane mikrokodów RSP |  |  |
| 8008ABE4 |  | adres struktury/tablicy | 0 | 0 | dane mikrokodów RSP |  |  |
| 8008ABF0 |  | adres struktury/tablicy | 0 | 0 | dane mikrokodów RSP |  |  |
| 8008ABFC |  | adres struktury/tablicy | 0 | 0 | dane mikrokodów RSP |  |  |
| 8008AC08 |  | adres struktury/tablicy | 0 | 0 | dane mikrokodów RSP |  |  |
| 8008AC14 |  | adres struktury/tablicy | 0 | 0 | dane mikrokodów RSP |  |  |
| 8008AC20 |  | adres struktury/tablicy | 0 | 0 | dane mikrokodów RSP |  |  |
| 8008AC2C |  | adres struktury/tablicy | 0 | 0 | dane mikrokodów RSP |  |  |
| 8008AC38 |  | adres struktury/tablicy | 0 | 0 | dane mikrokodów RSP |  |  |
| 8008AC44 |  | adres struktury/tablicy | 0 | 0 | dane mikrokodów RSP |  |  |
| 8008AC50 |  | adres struktury/tablicy | 0 | 0 | dane mikrokodów RSP |  |  |
| 8008AC5C |  | adres struktury/tablicy | 0 | 0 | dane mikrokodów RSP |  |  |
| 8008AC68 |  | adres struktury/tablicy | 0 | 0 | dane mikrokodów RSP |  |  |
| 8008ACA4 |  | adres struktury/tablicy | 0 | 0 | dane mikrokodów RSP |  |  |
| 8008ACE0 |  | adres struktury/tablicy | 0 | 0 | dane mikrokodów RSP |  |  |
| 8008AD1C |  | adres struktury/tablicy | 0 | 0 | dane mikrokodów RSP |  |  |
| 8008AD58 |  | adres struktury/tablicy | 0 | 0 | dane mikrokodów RSP |  |  |
| 8008AD94 |  | adres struktury/tablicy | 0 | 0 | dane mikrokodów RSP |  |  |
| 8008ADD0 |  | adres struktury/tablicy | 0 | 0 | dane mikrokodów RSP |  |  |
| 8008AE0C |  | adres struktury/tablicy | 0 | 0 | dane mikrokodów RSP |  |  |
| 8008AE48 |  | adres struktury/tablicy | 0 | 0 | dane mikrokodów RSP |  |  |
| 8008AE78 |  | adres struktury/tablicy/s16 | 0 | 1 | dane mikrokodów RSP |  | 80012374 |
| 8008AE98 |  | s16 | 0 | 1 | dane mikrokodów RSP |  | 80012374 |
| 8008AE9A |  | s16 | 1 | 0 | dane mikrokodów RSP | LoadTrackObjects |  |
| 8008AEA0 |  | u32/ptr | 0 | 1 | dane mikrokodów RSP |  | DrawTrackForPlayer |
| 8008AEA4 |  | u32/ptr | 5 | 1 | dane mikrokodów RSP | DrawObjectLists, BuildTrackDL, DrawTrackForPlayer, RaceRender | RaceRender |
| 8008AEA8 |  | u32/ptr | 4 | 3 | dane mikrokodów RSP | DrawObjectLists, BuildTrackDL | DrawObjectLists, BuildTrackDL, RaceRender |
| 8008AEB0 |  | adres struktury/tablicy | 0 | 0 | dane mikrokodów RSP |  |  |
| 8008B6B0 |  | adres struktury/tablicy | 0 | 0 | dane mikrokodów RSP |  |  |
| 8008D6B4 |  | adres struktury/tablicy | 0 | 0 | dane mikrokodów RSP |  |  |
| 8008F6C0 |  | adres struktury/tablicy | 0 | 0 | dane mikrokodów RSP |  |  |
| 8008FAD0 |  | adres struktury/tablicy | 0 | 0 | dane mikrokodów RSP |  |  |
| 8008FAD2 |  | adres struktury/tablicy | 0 | 0 | dane mikrokodów RSP |  |  |
| 8008FAD4 |  | adres struktury/tablicy | 0 | 0 | dane mikrokodów RSP |  |  |
| 8008FAD6 |  | adres struktury/tablicy | 0 | 0 | dane mikrokodów RSP |  |  |
| 8008FAD8 | g_camChaseFlag | u32/ptr | 1 | 10 | dane mikrokodów RSP | DrawTrackForPlayer | CamHandler_A, CamHandler_Fixed, CamHandler_Chase, CamHandler_B, 8001B7C4 |
| 8008FADC |  | adres struktury/tablicy | 0 | 0 | dane mikrokodów RSP |  |  |
| 8008FAE0 |  | adres struktury/tablicy | 0 | 0 | dane mikrokodów RSP |  |  |
| 8008FAE4 |  | adres struktury/tablicy | 0 | 0 | dane mikrokodów RSP |  |  |
| 8008FAE8 |  | adres struktury/tablicy | 0 | 0 | dane mikrokodów RSP |  |  |
| 8008FAEC |  | u32/ptr | 2 | 0 | dane mikrokodów RSP | DrawShips, 8001F710 |  |
| 8008FAF0 |  | adres struktury/tablicy | 0 | 0 | dane mikrokodów RSP |  |  |
| 8008FAF4 |  | adres struktury/tablicy | 0 | 0 | dane mikrokodów RSP |  |  |
| 8008FAF8 |  | adres struktury/tablicy | 0 | 0 | dane mikrokodów RSP |  |  |
| 8008FAFC |  | adres struktury/tablicy | 0 | 0 | dane mikrokodów RSP |  |  |
| 8008FB00 |  | adres struktury/tablicy | 0 | 0 | dane mikrokodów RSP |  |  |
| 80091B00 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80091B10 |  | u32/ptr | 3 | 1 | .data | 80046E48, 80049094 | 8001FF04 |
| 80091B20 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80091B28 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80091B30 |  | u32/ptr | 0 | 1 | .data |  | ShipBehavior_C |
| 80091B34 |  | u32/ptr | 0 | 1 | .data |  | ShipBehavior_C |
| 80091B38 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80091B48 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80091B58 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80091B68 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80091B78 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80091B88 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80091B98 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80091BA8 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80091BB8 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80091BC8 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80091BD8 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80091BE8 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80091BF8 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80091C10 |  | u32/ptr | 2 | 2 | .data | 800248D8, 80024B2C | 800248D8, 80024B2C |
| 80091C20 |  | u8 | 1 | 0 | .data | 800339C0 |  |
| 80091C22 |  | s16/adres struktury/tablicy/u16 | 6 | 8 | .data | 800368E0, 80043538, FrontendUpdate | PadUpdateAndCheats, 80043538 |
| 80091C24 |  | u8/s8 | 5 | 2 | .data | 80027228, 80027514, PadUpdateAndCheats, 800402CC | PadUpdateAndCheats, StartRace |
| 80091C25 |  | u8 | 1 | 0 | .data | FrontendUpdate |  |
| 80091C26 |  | u8/s8 | 2 | 2 | .data | PadUpdateAndCheats, 80042764 | PadUpdateAndCheats, StartRace |
| 80091C27 |  | u8/s8 | 2 | 2 | .data | PadUpdateAndCheats, 800339C0 | PadUpdateAndCheats, StartRace |
| 80091C28 |  | u8/s8 | 5 | 1 | .data | PadUpdateAndCheats, 80036A40, 80042764, 80049094, 80054900 | PadUpdateAndCheats |
| 80091C29 |  | u8/s8 | 4 | 1 | .data | PadUpdateAndCheats, 8005E810, 8005EE8C | PadUpdateAndCheats |
| 80091C2A |  | u8/s8 | 7 | 1 | .data | PadUpdateAndCheats, 8005318C, 800539A0, 8005CC94, 8005D104 | PadUpdateAndCheats |
| 80091C2C |  | s16/u16 | 1 | 1 | .data | PadUpdateAndCheats | PadUpdateAndCheats |
| 80091C30 |  | u32/ptr | 1 | 3 | .data | 800283EC | 8001DB1C, 800283EC |
| 80091C44 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80091C64 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80091C94 |  | u32/ptr | 0 | 1 | .data |  | 8006C678 |
| 80091C98 |  | u32/ptr/adres struktury/tablicy | 3 | 1 | .data | 8004F3A8 | RaceInit |
| 80091C9C |  | u32/ptr/adres struktury/tablicy | 2 | 1 | .data | 8004F3A8 | RaceInit |
| 80091CA0 |  | s16 | 1 | 0 | .data | 80024BF4 |  |
| 80091CA4 |  | u32/ptr | 0 | 2 | .data |  | 80046A18, 80046CD0 |
| 80091CA8 |  | u32/ptr | 0 | 2 | .data |  | 8006E1B0 |
| 80091CAC |  | s16 | 2 | 1 | .data | RaceUpdate | RaceStartup |
| 80091CB0 |  | s16 | 1 | 0 | .data | 8006CDB0 |  |
| 80091CB2 |  | s16 | 1 | 0 | .data | 8006CDB0 |  |
| 80091CB4 |  | s16 | 1 | 0 | .data | 8006CDB0 |  |
| 80091CB6 |  | s16 | 1 | 0 | .data | 8006CDB0 |  |
| 80091CB8 |  | s16 | 0 | 1 | .data |  | 8006CDB0 |
| 80091CBA |  | s16 | 0 | 1 | .data |  | 8006CDB0 |
| 80091CBC |  | u32/ptr | 1 | 2 | .data | 8002D350 | 8002D350, 8006C678 |
| 80091CC0 |  | u32/ptr | 3 | 4 | .data | 8002D350 | RaceInit, 8002D350, 8006EA10 |
| 80091CC4 |  | u32/ptr | 3 | 3 | .data | 8002D350, 8006EE20 | 8002D350, 8006EA10 |
| 80091CC8 |  | u32/ptr | 1 | 3 | .data | 8002D350 | 8002D350, 800339C0 |
| 80091CCC |  | u32/ptr | 1 | 1 | .data | 800339C0 | 8002D350 |
| 80091CD0 |  | u32/ptr | 1 | 4 | .data | 8002D350 | 8002D350, 800339C0, 8006C678 |
| 80091CD4 |  | u32/ptr | 3 | 2 | .data | 8002D350, 800339C0 | 8002D350, 8006C678 |
| 80091CD8 |  | u32/ptr | 2 | 2 | .data | 8002D350, 800339C0 | 8006C678, 8006EA10 |
| 80091CDC |  | u32/ptr | 1 | 2 | .data | 8002D350 | 8006EA10 |
| 80091CE0 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80091CFC |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80091D50 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80091DA0 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80091DE0 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80091DE4 |  | u32/ptr | 2 | 2 | .data | 8002D350 | 8002D350, 8006C678 |
| 80091DE8 |  | u32/ptr | 4 | 4 | .data | 8002D350 | 8002D350 |
| 80091DEC |  | s16/u16 | 1 | 2 | .data | 80030E38 | 80030E38, 8006C678 |
| 80091DF0 |  | u32/ptr | 2 | 1 | .data | 8002AA38 | 8002AA38 |
| 80091DF4 |  | u32/ptr | 3 | 1 | .data | 8002D350 | 8002D350 |
| 80091DF8 |  | u32/ptr | 2 | 2 | .data | 8002D350 | 8002D350 |
| 80091DFC |  | u32/ptr | 2 | 2 | .data | 8002D350 | 8002D350 |
| 80091E00 |  | u32/ptr | 2 | 2 | .data | 8002D350 | 8002D350 |
| 80091E04 |  | u32/ptr | 4 | 17 | .data | 80030E38, 8004F3A8 | RaceInit, 80030E38, 8006C678 |
| 80091E08 |  | u32/ptr | 1 | 1 | .data | 80030E38 | 80030E38 |
| 80091E0C |  | adres struktury/tablicy/u32/ptr | 2 | 1 | .data | 800339C0 | 800339C0 |
| 80091E20 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80091E60 |  | u32/ptr | 0 | 1 | .data |  | ShipBehavior_A |
| 80091E68 |  | u32/ptr | 1 | 0 | .data | 80030E38 |  |
| 80091E6C |  | u32/ptr | 0 | 1 | .data |  | 800364C8 |
| 80091E70 |  | s8 | 0 | 1 | .data |  | 8006C678 |
| 80091E74 |  | u32/ptr | 0 | 1 | .data |  | 8003A3F8 |
| 80091E78 |  | u32/ptr | 2 | 4 | .data | 80040A14, 800450FC | 80027514, 80040A14, 800450FC, 8006C678 |
| 80091E7C |  | u32/ptr | 2 | 5 | .data | 80040A14, 80067044 | 80027514, 80040A14, 80042764, 80067044, 8006C678 |
| 80091E7F |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80091E80 |  | adres struktury/tablicy/s8/u8 | 1 | 2 | .data | 800376B4 | 800376B4 |
| 80091E81 |  | s8 | 0 | 1 | .data |  | 800376B4 |
| 80091E82 |  | s8 | 0 | 1 | .data |  | 800376B4 |
| 80091E83 |  | s8 | 0 | 1 | .data |  | 800376B4 |
| 80091E84 |  | s8/adres struktury/tablicy/u8 | 1 | 3 | .data | 8002D350 | 8002D350, 80042764 |
| 80091E85 |  | s8 | 0 | 1 | .data |  | 80042764 |
| 80091E88 |  | adres struktury/tablicy/s8 | 0 | 1 | .data |  | 8002D350 |
| 80091E8C |  | s16/u16 | 4 | 2 | .data | 800443F4, 80044AD4, 80070AB8 | 8003753C, 80044AD4 |
| 80091E90 |  | u32/ptr | 1 | 1 | .data | 80043AE8 | 80043AE8 |
| 80091E94 |  | adres struktury/tablicy/s16 | 0 | 2 | .data |  | 8003E564 |
| 80091E96 |  | s16 | 0 | 1 | .data |  | 8003E564 |
| 80091E98 |  | s16 | 0 | 1 | .data |  | 8003E564 |
| 80091E9A |  | s16 | 0 | 1 | .data |  | 8003E564 |
| 80091E9C |  | u32/ptr | 0 | 1 | .data |  | 8006F578 |
| 80091EA0 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80091EE0 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80091EF0 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80091F00 |  | s8/u8 | 1 | 5 | .data | 80040A14 | 80036A40, 8003ED14, 80040A14, 8006C678 |
| 80091F04 |  | u32/ptr | 1 | 2 | .data | 80036A40 | 80036A40 |
| 80091F08 |  | u8/s8 | 2 | 1 | .data | 8003A3F8 | 8003A3F8 |
| 80091F0E |  | u16 | 1 | 0 | .data | 8003C168 |  |
| 80091F10 |  | u32/ptr | 3 | 0 | .data | 8003C168 |  |
| 80091F14 |  | u32/ptr | 1 | 0 | .data | 8003C168 |  |
| 80091F18 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80091F38 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80091F58 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80091F78 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80091F98 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80091FB8 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80091FD8 |  | u32/ptr | 1 | 1 | .data | 80042764 | 80042764 |
| 80091FDC |  | u32/ptr | 1 | 1 | .data | 80042764 | 80042764 |
| 80091FE0 |  | u32/ptr | 1 | 1 | .data | 80042764 | 80042764 |
| 80091FE4 |  | u32/ptr | 1 | 1 | .data | 80042764 | 80042764 |
| 80091FEE |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80091FFE |  | s16 | 8 | 2 | .data | DrawBackground, 80046A18, 80046CD0, 80046E48 | 80046A18 |
| 80092004 |  | u32/ptr | 2 | 1 | .data | 80046E48 | 80046068 |
| 80092008 |  | u32/ptr | 2 | 1 | .data | 80046E48 | 80046068 |
| 8009200C |  | u32/ptr | 2 | 1 | .data | 80046E48 | 80046068 |
| 80092010 |  | u32/ptr | 2 | 1 | .data | 80046E48 | 80046068 |
| 80092018 |  | u16/s16 | 3 | 1 | .data | 800456B4 | 800456B4 |
| 8009201C |  | u32/ptr | 2 | 1 | .data | 800459EC | 800459EC |
| 80092020 |  | u32/ptr | 1 | 1 | .data | 80046E48 | 80046E48 |
| 80092024 |  | u32/ptr/adres struktury/tablicy | 2 | 1 | .data | 80046E48 | 80046E48 |
| 80092028 |  | u32/ptr | 16 | 4 | .data | 80046E48 | 80046E48 |
| 8009202C |  | u32/ptr | 0 | 2 | .data |  | 80046E48 |
| 80092030 |  | u32/ptr | 4 | 2 | .data | 80046E48 | 80046E48 |
| 80092034 |  | u32/ptr | 3 | 3 | .data | 80049094 | 80049094 |
| 80092038 |  | u32/ptr | 1 | 2 | .data | 80049094 | 80049094 |
| 8009203C |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 8009204C | g_rumbleTimer | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 8009205C | g_rumbleActive | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80092070 |  | u32/ptr | 1 | 1 | .data | PakLock | PakLockInit |
| 80092080 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80092180 | g_gameState | u32/ptr | 6 | 2 | .data | PadUpdateAndCheats, RenderMessageFrame, GameThread | StartRace, 8006CC4C |
| 80092184 |  | s16/adres struktury/tablicy | 0 | 2 | .data |  | RaceRender, SchedulerThread |
| 80092186 |  | s16 | 0 | 1 | .data |  | RaceRender |
| 80092188 |  | s16 | 0 | 1 | .data |  | RaceRender |
| 8009218C |  | s16 | 0 | 1 | .data |  | RaceRender |
| 8009218E |  | s16 | 0 | 1 | .data |  | RaceRender |
| 80092190 |  | s16 | 0 | 1 | .data |  | RaceRender |
| 80092194 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 8009219C |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 800921A8 | g_animTexTable | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 800921E4 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 800921F0 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 800921FC |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80092208 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80092210 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80092218 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80092220 |  | u32/ptr | 2 | 2 | .data | 8004D9C4, 8004DCAC | 8004D7F0, 8004D888 |
| 80092224 |  | u32/ptr | 2 | 2 | .data | 8004E348, 8004E9C0 | 8004E20C, 8004E434 |
| 80092228 |  | u32/ptr | 2 | 4 | .data | 8004ECBC, 8004ED9C | 8004EC00, 8004EC9C |
| 8009222C |  | u32/ptr | 5 | 2 | .data | 8004EB10, 8004ED9C | 8004EB10, 8004EC9C |
| 80092230 |  | u32/ptr | 2 | 4 | .data | 8004EFB4, 8004F098 | 8004EEFC, 8004EFA4 |
| 80092234 |  | u32/ptr | 2 | 2 | .data | 8001FF04, RaceUpdate | GameThread, RaceUpdate |
| 80092238 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80092244 |  | u8/s8 | 9 | 2 | .data | 80030E38 | RaceUpdate, 8006CDB0 |
| 80092245 |  | s8/u8 | 1 | 2 | .data | 80030E38 | 80030E38, RaceUpdate |
| 80092246 |  | s8/u8 | 3 | 4 | .data | GameThread, 8006C678 | GameThread, 8006C678, 8006CC4C |
| 80092248 |  | u32/ptr | 2 | 2 | .data | 8004A0E0 | 8004A0E0 |
| 8009224C |  | u32/ptr | 0 | 1 | .data |  | GameThread |
| 80092250 |  | u32/ptr | 2 | 4 | .data | GameThread | GameThread |
| 80092254 |  | u32/ptr | 2 | 1 | .data | GameThread | GameThread |
| 80092258 |  | u32/ptr | 0 | 2 | .data |  | GameThread |
| 8009225C |  | s8 | 0 | 1 | .data |  | RaceUpdate |
| 80092264 |  | u32/ptr/adres struktury/tablicy | 2 | 1 | .data | RaceUpdate | RaceUpdate |
| 80092268 |  | u32/ptr | 3 | 0 | .data | RenderIdleFrame, RaceRender, FrontendRender |  |
| 80092270 |  | u32/ptr/adres struktury/tablicy | 1 | 2 | .data | 8004D6A0 | 8004D6A0 |
| 80092274 |  | u32/ptr | 1 | 2 | .data | 8004D734 | 8004D734 |
| 80092278 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80092280 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80092288 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80092290 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 8009229C |  | u32/ptr | 1 | 0 | .data | 8004DAE4 |  |
| 800922A0 |  | u32/ptr | 1 | 0 | .data | 8004DE34 |  |
| 800922A6 |  | s16 | 1 | 0 | .data | 8004DE34 |  |
| 800922AA |  | s16 | 1 | 0 | .data | 8004DE34 |  |
| 800922AC |  | u32/ptr | 2 | 2 | .data | 8004E348 | 8004E348 |
| 800922B0 |  | u32/ptr | 1 | 0 | .data | 8004E348 |  |
| 800922B4 |  | u32/ptr | 1 | 2 | .data | 8004E348 | 8004E348 |
| 800922B8 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 800922C0 |  | adres struktury/tablicy/u32/ptr | 1 | 0 | .data | 8004E464 |  |
| 800922C4 |  | u32/ptr | 1 | 0 | .data | 8004E464 |  |
| 800922C8 |  | u32/ptr | 1 | 2 | .data | 8004ECBC | 8004ECBC |
| 800922CC |  | u32/ptr | 2 | 2 | .data | 8004ECBC | 8004ECBC |
| 800922D0 |  | u32/ptr | 1 | 2 | .data | 8004EFB4 | 8004EFB4 |
| 800922D4 |  | u32/ptr | 2 | 2 | .data | 8004EFB4 | 8004EFB4 |
| 800922D8 |  | u32/ptr/adres struktury/tablicy | 1 | 2 | .data | 8004F3A8 | 8004F3A8 |
| 800922DC |  | u32/ptr | 1 | 1 | .data | 8004F3A8 | 8004F3A8 |
| 800922E0 |  | u32/ptr | 2 | 0 | .data | DrawObjectLists, BuildTrackDL |  |
| 800922F0 |  | f32 | 1 | 1 | .data | 80050CD0 | 80050CD0 |
| 800922F4 |  | f32 | 2 | 1 | .data | 80050CD0 | 80050CD0 |
| 800922F8 |  | f32 | 2 | 1 | .data | 80050CD0 | 80050CD0 |
| 800922FC |  | f32 | 2 | 1 | .data | 80050CD0 | 80050CD0 |
| 80092300 |  | f32 | 2 | 1 | .data | 80050CD0 | 80050CD0 |
| 80092304 |  | f32 | 2 | 1 | .data | 80050CD0 | 80050CD0 |
| 80092308 |  | f32 | 2 | 1 | .data | 80050CD0 | 80050CD0 |
| 8009230C |  | f32 | 2 | 1 | .data | 80050CD0 | 80050CD0 |
| 80092310 |  | u32/ptr | 1 | 1 | .data | 80050CD0 | 80050CD0 |
| 80092314 |  | s16/u16 | 2 | 1 | .data | 80051604 | 80051604 |
| 80092320 |  | u32/ptr | 2 | 1 | .data | 800522A0, 800598A0 | FrontendInit |
| 80092324 |  | u32/ptr | 8 | 0 | .data | 80055204, 8005544C, 80055694, 800558E0 |  |
| 80092328 |  | s8 | 0 | 1 | .data |  | 800518DC |
| 8009232C |  | u32/ptr | 4 | 2 | .data | 800522A0, FrontendUpdate | 800598A0, FrontendInit |
| 80092330 |  | u32/ptr | 69 | 103 | .data | 800522A0, 8005A45C, 8005AADC, 8005AC14, FrontendUpdate | 8005A45C, 8005AADC, 8005AC14, FrontendUpdate, 800630C8 |
| 80092334 |  | u32/ptr | 1 | 1 | .data | 8005960C | FrontendInit |
| 80092338 |  | u32/ptr | 1 | 1 | .data | 8005960C | FrontendInit |
| 8009233C |  | u32/ptr | 1 | 1 | .data | 8005960C | FrontendInit |
| 80092340 |  | u32/ptr | 1 | 1 | .data | 8005960C | FrontendInit |
| 80092344 |  | u32/ptr | 1 | 1 | .data | 8005960C | FrontendInit |
| 80092348 |  | u32/ptr | 1 | 1 | .data | 8005960C | FrontendInit |
| 8009234C |  | u32/ptr/adres struktury/tablicy | 3 | 1 | .data | 80063EC0 | 8005C6C8 |
| 80092350 |  | u32/ptr/adres struktury/tablicy | 3 | 1 | .data | 80063EC0 | 8005C6C8 |
| 80092354 |  | u32/ptr/adres struktury/tablicy | 2 | 1 | .data | 80063EC0 | 8005C6C8 |
| 80092358 |  | u32/ptr/adres struktury/tablicy | 1 | 1 | .data | 80063EC0 | 8005C6C8 |
| 8009235C |  | u32/ptr/adres struktury/tablicy | 2 | 1 | .data | 8006448C | 8005C6C8 |
| 80092360 |  | u32/ptr/adres struktury/tablicy | 2 | 1 | .data | 8006448C | 8005C6C8 |
| 80092364 |  | u32/ptr/adres struktury/tablicy | 2 | 1 | .data | 8006448C | 8005C6C8 |
| 80092368 |  | u32/ptr/adres struktury/tablicy | 2 | 1 | .data | 8006448C | 8005C6C8 |
| 8009236C |  | u32/ptr/adres struktury/tablicy | 2 | 1 | .data | 8006448C | 8005C6C8 |
| 80092370 |  | u32/ptr/adres struktury/tablicy | 2 | 1 | .data | 8006448C | 8005C6C8 |
| 80092374 |  | u32/ptr | 3 | 2 | .data | 800542A4, 8005C268, 800604B4 | 8005C268 |
| 80092378 |  | u32/ptr | 3 | 1 | .data | FrontendUpdate, 8005C268 | 8005C268 |
| 8009238C |  | u32/ptr | 13 | 30 | .data | PadUpdateAndCheats, DrawButton, 800518DC, FrontendRender, 8005318C | 800518DC, 80052C60, 80055C78, 80055EF4, 80056EB4 |
| 80092390 |  | s8/u8 | 115 | 9 | .data | 800518DC, 80052C60, 8005318C, 800539A0, 800541CC | 8005318C, 800539A0, 8005BE30, 8005C770, 8005CA30 |
| 80092394 |  | u32/ptr/adres struktury/tablicy | 4 | 2 | .data | 80043538 | 80043538 |
| 80092398 |  | u32/ptr | 9 | 5 | .data | 8005318C, 800539A0, 80062240, 800624DC | 8005318C, 800539A0, 800624DC |
| 8009239C |  | u32/ptr | 2 | 4 | .data | 800624DC | 8005318C, 800539A0 |
| 800923A0 |  | u32/ptr | 7 | 0 | .data | 8005318C, 800539A0, 800624DC |  |
| 800923A4 |  | u32/ptr | 1 | 2 | .data | 80057250 | 800571DC, 80057250 |
| 800923A8 |  | u32/ptr | 2 | 5 | .data | 8005AC14 | FrontendUpdate, 80062CF0, 80063274 |
| 800923AC |  | u32/ptr | 20 | 2 | .data | DrawButton, 800518DC, FrontendInit, 800604B4 | FrontendInit |
| 800923B0 |  | u32/ptr | 1 | 1 | .data | 8005960C | FrontendInit |
| 800923B4 |  | u32/ptr | 1 | 1 | .data | 8005960C | 800598A0 |
| 800923B8 |  | u32/ptr | 1 | 1 | .data | 8005960C | 800598A0 |
| 800923BC |  | u32/ptr | 1 | 1 | .data | 8005960C | 800598A0 |
| 800923C0 |  | u32/ptr | 1 | 1 | .data | 8005960C | 800598A0 |
| 800923C4 |  | u32/ptr | 4 | 0 | .data | 800518C0, 800518DC |  |
| 800923C8 |  | s8/u8 | 8 | 12 | .data | 80055C78, 80055EF4, 80057368, 80057444, 800616DC | 80055204, 8005544C, 80055694, 800558E0, 80055C78 |
| 800923C9 |  | u8/s8 | 2 | 1 | .data | 80049E20, FrontendUpdate | 8005A45C |
| 800923CC |  | u32/ptr/adres struktury/tablicy | 5 | 8 | .data | 8005C770, 8005CA30, 80063EC0, 8006448C | 8005C770, 8005CA30, 80063EC0, 8006448C |
| 800923CE |  | s16 | 4 | 0 | .data | 8005CA30, 80063EC0, 8006448C |  |
| 800923D0 |  | u32/ptr | 5 | 6 | .data | 80056EB4, 80056FE4, 80057114, 80057250, FrontendUpdate | 80056EB4, 80056FE4, 80057114, 80057250, FrontendUpdate |
| 800923D4 |  | u16 | 3 | 0 | .data | 80057528, 8005A45C |  |
| 800923D8 |  | u32/ptr | 3 | 0 | .data | 80057528, 8005A45C |  |
| 800923DC |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 800923EC |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 800923F0 |  | u32/ptr | 4 | 0 | .data | 80057528, 80062CF0, 80063274 |  |
| 800923F8 |  | s8/u8 | 1 | 2 | .data | 80063274 | FrontendUpdate, 80063274 |
| 800923F9 |  | u8/s8 | 7 | 3 | .data | LoadTrackObjects, 80014884, 80020CF8, 8003C168, 80040984 | 80052C60, 8005FF5C |
| 800923FC |  | u32/ptr/adres struktury/tablicy | 12 | 3 | .data | FrontendRender, 8005E620, 8005E810, 8005FF5C | 8005E810, 8005FF5C |
| 80092400 |  | u32/ptr | 3 | 3 | .data | 8005E810, 8005FF5C | 8005E810, 8005FF5C |
| 80092404 |  | u32/ptr | 4 | 1 | .data | FrontendRender, 8005E620, 8005E810 | 8005E810 |
| 80092408 |  | u32/ptr | 2 | 0 | .data | 8005DFF0, 8005E620 |  |
| 8009240C |  | u8/s8 | 8 | 1 | .data | 800592C0, 8006448C | 80056A20 |
| 80092410 |  | u32/ptr | 2 | 1 | .data | 8005EE8C, 8005FF5C | 8005FF5C |
| 80092414 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80092664 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 800927E4 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 800929E4 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80092A0C |  | u32/ptr | 2 | 0 | .data | 8005D6F0 |  |
| 80092A54 |  | u8 | 1 | 0 | .data | 8005D6F0 |  |
| 80092AE4 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80092B0C |  | u32/ptr | 2 | 0 | .data | 80062240 |  |
| 80092B14 |  | u8/s8 | 1 | 1 | .data | 80059BDC | 80059F44 |
| 80092B64 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80092D64 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80092F09 |  | s8 | 0 | 1 | .data |  | 80054900 |
| 80092F14 |  | s8/u8 | 1 | 3 | .data | 80054568 | PadUpdateAndCheats, 800547E8 |
| 80092F64 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 800930A4 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 800932A4 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80093424 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 8009351D |  | s8/u8 | 1 | 2 | .data | 80054FF8 | 80054FF8, 8005A920 |
| 80093564 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80093764 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 800937E4 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80093964 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 8009398C |  | u32/ptr | 1 | 0 | .data | 80056F7C |  |
| 800939E4 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80093A8C |  | u32/ptr | 1 | 0 | .data | 800570AC |  |
| 80093AE4 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80093B8C |  | u32/ptr | 1 | 0 | .data | 800571DC |  |
| 80093BE4 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80093C64 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80093C8C |  | u32/ptr | 1 | 0 | .data | 80057250 |  |
| 80093CE4 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80093D64 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80093DE4 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80093FE4 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80094064 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 800941E4 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 800943E4 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80094464 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 800945E4 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 800947E4 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80094864 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 800949E4 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80094A64 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80094AE4 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80094B64 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80094BE4 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80094D16 |  | u8/s8 | 14 | 1 | .data | PadUpdateAndCheats, 80052C60, 8005318C, 800539A0, 8005CC94 | 8005A920 |
| 80094D18 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80094E4A |  | u8/s8 | 5 | 1 | .data | PadUpdateAndCheats, 80052C60, 8005E810, 8005EE8C | 8005A920 |
| 80094E4C |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80094F7E |  | u8/s8 | 6 | 1 | .data | 80036A40, 80042764, 80049094, 80052C60, 80054900 | 8005A920 |
| 80094F80 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 800950B2 |  | s8 | 0 | 1 | .data |  | 8005A920 |
| 800950B4 |  | u32/ptr | 1 | 1 | .data | 800522A0 | 800522A0 |
| 800950B8 |  | u32/ptr | 2 | 3 | .data | 80052C60 | 80052C60 |
| 800950BC |  | u32/ptr | 2 | 3 | .data | 80057528 | 80057528 |
| 800950C0 |  | u32/ptr | 1 | 2 | .data | 80057528 | 80057528 |
| 800950C4 |  | u32/ptr | 30 | 28 | .data | 80057528 | 80057528 |
| 800950C8 |  | u32/ptr | 2 | 42 | .data | 80057528 | 80057528 |
| 800950CC |  | u32/ptr | 6 | 13 | .data | 80057528 | 80057528 |
| 800950D0 |  | s8/u8 | 1 | 2 | .data | 80057528 | 80057528 |
| 800950D4 |  | u32/ptr | 1 | 2 | .data | 80059094 | 80059094 |
| 800950D8 |  | u32/ptr | 4 | 4 | .data | 80059094 | 80059094 |
| 800950DC |  | u32/ptr | 1 | 1 | .data | 8005A45C | 8005A45C |
| 800950E0 |  | u32/ptr | 1 | 2 | .data | 8005A45C | 8005A45C |
| 800950E4 |  | u32/ptr | 1 | 2 | .data | 8005A45C | 8005A45C |
| 800950E8 |  | u32/ptr | 1 | 3 | .data | 8005A45C | 8005A45C |
| 800950EC |  | u32/ptr | 4 | 3 | .data | 8005AC14 | 8005AC14 |
| 800950F0 |  | u32/ptr | 3 | 2 | .data | 8005AC14 | 8005AC14 |
| 800950F4 |  | u32/ptr | 1 | 1 | .data | FrontendUpdate | FrontendUpdate |
| 800950F8 |  | u32/ptr | 1 | 2 | .data | FrontendUpdate | FrontendUpdate |
| 800950FC |  | u32/ptr | 1 | 1 | .data | FrontendUpdate | FrontendUpdate |
| 80095100 |  | u32/ptr | 1 | 5 | .data | FrontendUpdate | FrontendUpdate |
| 80095104 |  | u32/ptr | 2 | 2 | .data | FrontendUpdate | FrontendUpdate |
| 80095108 |  | u32/ptr | 1 | 1 | .data | FrontendUpdate | FrontendUpdate |
| 8009510C |  | u32/ptr | 2 | 3 | .data | 8005BE30 | 8005BE30 |
| 80095110 |  | u16/s16 | 2 | 1 | .data | 8005BE30 | 8005BE30 |
| 80095112 |  | u8/s8 | 1 | 1 | .data | 8005BE30 | 8005BE30 |
| 80095114 |  | u32/ptr | 2 | 2 | .data | 8005BFD4, 8005BFE8 | 8005BFE8 |
| 80095118 |  | u32/ptr | 1 | 1 | .data | 8005FF5C | 8005FF5C |
| 8009511C |  | u32/ptr | 15 | 0 | .data | 800616DC, 80061910, 80061BE8, 80061ED0 |  |
| 80095120 |  | u32/ptr | 15 | 0 | .data | 800616DC, 80061910, 80061BE8, 80061ED0 |  |
| 80095124 |  | u32/ptr | 10 | 0 | .data | 800616DC, 80061910, 80061BE8, 80061ED0 |  |
| 80095128 |  | u32/ptr | 2 | 2 | .data | 800604B4 | 800604B4 |
| 8009512C |  | u32/ptr | 9 | 3 | .data | 80063274 | 80063274 |
| 80095130 |  | u32/ptr | 3 | 4 | .data | 80063274 | 80063274 |
| 80095134 |  | u8/s8 | 1 | 1 | .data | 80063274 | 80063274 |
| 80095135 |  | u8/s8 | 1 | 1 | .data | 80063274 | 80063274 |
| 80095138 |  | u32/ptr | 1 | 2 | .data | 80063274 | 80063274 |
| 8009513C |  | u32/ptr | 1 | 1 | .data | 80063274 | 80063274 |
| 80095140 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80096700 |  | u32/ptr | 1 | 0 | .data | 80063C60 |  |
| 80096704 |  | u32/ptr | 2 | 0 | .data | 80063C08, 80063C60 |  |
| 80096708 |  | u32/ptr | 1 | 0 | .data | 80063C08 |  |
| 8009670C |  | u32/ptr | 1 | 0 | .data | 80063C60 |  |
| 80096710 |  | u32/ptr | 1 | 2 | .data | 80063C60 | 80063C08, 80063C60 |
| 80096714 |  | u32/ptr | 2 | 2 | .data | 80063C60 | 80063C60 |
| 80096718 |  | u32/ptr | 1 | 1 | .data | 80063EC0 | 80063EC0 |
| 80096720 |  | s8 | 0 | 1 | .data |  | 80063EC0 |
| 80096730 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80096738 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80096754 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80096770 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 8009678C |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 800967A8 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80096988 |  | u32/ptr | 3 | 0 | .data | 80064B48, SetupPlayerView_A, SetupPlayerView_B |  |
| 80096990 |  | u8/s8 | 2 | 2 | .data | CamHandler_B, CamHandler_C | 8006C678 |
| 80096994 | g_multiFlag | u32/ptr | 10 | 1 | .data | TrackLoadChunks, 8002D350, 800339C0, 800459EC, TrackFx_LoadAnimTex | RaceInit |
| 80096998 |  | u32/ptr | 2 | 1 | .data | RaceInit | TrackLoadChunks |
| 8009699C |  | u32/ptr | 1 | 1 | .data | RaceInit | TrackLoadChunks |
| 800969A0 |  | u32/ptr | 0 | 1 | .data |  | RaceInit |
| 800969A4 |  | u32/ptr | 1 | 0 | .data | BootThread |  |
| 800969A8 |  | u32/ptr | 2 | 1 | .data | BootThread, SchedulerThread | SchedulerThread |
| 800969AC |  | u32/ptr | 1 | 2 | .data | BootThread | GameThread, BootThread |
| 800969B0 | g_idleCounter | u32/ptr | 2 | 2 | .data | BootThread | BootThread |
| 800969B4 |  | u32/ptr | 1 | 1 | .data | BootThread | BootThread |
| 800969B8 |  | u32/ptr | 2 | 2 | .data | PadReadThread, SchedulerThread | PadReadThread, SchedulerThread |
| 800969BC |  | u32/ptr | 1 | 1 | .data | SchedulerThread | SchedulerThread |
| 800969C4 |  | u32/ptr | 1 | 2 | .data | SchedulerThread | SchedulerThread |
| 800969D0 |  | adres struktury/tablicy/u32/ptr | 1 | 3 | .data | 8006CDB0 | 8002D350, 8006C678 |
| 800969D4 |  | u32/ptr | 0 | 1 | .data |  | 8002D350 |
| 800969D8 |  | u32/ptr | 0 | 1 | .data |  | 8002D350 |
| 800969DC |  | adres struktury/tablicy/u32/ptr | 2 | 1 | .data | 8002D350, 80030A1C | 8006C678 |
| 800969E8 |  | u32/ptr | 1 | 2 | .data | 80068768 | 80068768, 8006A3C0 |
| 800969EC |  | u32/ptr | 3 | 1 | .data | 80043CC0, 80044AD4 | 80044AD4 |
| 800969F0 |  | u32/ptr | 6 | 2 | .data | 800694D8 | 800694D8, 8006A3C0 |
| 800969F4 |  | u32/ptr | 3 | 1 | .data | 80043CC0, 80044AD4 | 80044AD4 |
| 800969F8 |  | u32/ptr | 2 | 3 | .data | 80069D00, 80069EDC | 80069D00, 80069EDC, 8006A3C0 |
| 800969FC |  | u32/ptr | 1 | 2 | .data | 80068E1C | 80068E1C, 8006A3C0 |
| 80096A00 |  | u32/ptr | 3 | 1 | .data | 80043CC0, 80044AD4 | 80044AD4 |
| 80096A04 |  | u8/s8 | 2 | 1 | .data | 80066C84 | 80066C84 |
| 80096A08 |  | u32/ptr | 6 | 6 | .data | 8003A3F8, 800664EC, 80066624, 8006675C, 80066878 | 8003A3F8, 800664EC, 80066624, 8006675C, 80066878 |
| 80096A0C |  | u32/ptr | 1 | 2 | .data | 8006740C | 8006740C |
| 80096A10 |  | u32/ptr | 1 | 2 | .data | 8006740C | 8006740C |
| 80096A20 |  | u32/ptr | 2 | 2 | .data | 8006B2D0 | 8006B2D0, 8006BA04 |
| 80096A24 |  | u32/ptr | 2 | 2 | .data | 8006B2D0 | 8006B2D0, 8006BA04 |
| 80096A28 |  | u32/ptr | 3 | 2 | .data | 8006B2D0 | 8006BA04 |
| 80096A2C |  | u32/ptr | 1 | 1 | .data | 8006AF78 | 8006AF78 |
| 80096A30 |  | u32/ptr | 4 | 1 | .data | 8006B2D0 | 8006B2D0 |
| 80096A40 |  | u32/ptr | 3 | 1 | .data | 8006E1B0, 8006E8F8 | RaceInit |
| 80096A44 |  | u32/ptr | 12 | 14 | .data | 8006E1B0, 8006E8F8 | 8006E1B0 |
| 80096A48 |  | u32/ptr | 3 | 1 | .data | RaceUpdate, 8006E984 | RaceInit |
| 80096A4C |  | u32/ptr | 4 | 4 | .data | RaceUpdate, 8006E984 | RaceUpdate |
| 80096A50 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80096A70 |  | u32/ptr | 1 | 1 | .data | 8006E8F8 | 8006E8F8 |
| 80096A74 |  | u32/ptr | 1 | 1 | .data | 8006E984 | 8006E984 |
| 80096A80 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80096AA8 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80096AD2 |  | s8 | 0 | 1 | .data |  | 8006EF48 |
| 80096AD3 |  | s8 | 0 | 1 | .data |  | 8006EF48 |
| 80096AD5 |  | s8 | 0 | 1 | .data |  | 8006EF48 |
| 80096AD6 |  | s8 | 0 | 1 | .data |  | 8006EF48 |
| 80096AD8 |  | s16 | 0 | 1 | .data |  | 8006EF48 |
| 80096ADA |  | s16 | 0 | 1 | .data |  | 8006EF48 |
| 800970B0 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 800971D0 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 800972F0 |  | u32/ptr | 3 | 2 | .data | 8006FC50, 8006FF20, 8006FFD8 | 8006FF20, 8006FFD8 |
| 800972F4 |  | s16/u16 | 7 | 4 | .data | 80026060, 8006FC50 | 80026060, 8006FC50 |
| 800972F8 |  | u32/ptr/adres struktury/tablicy | 6 | 3 | .data | 80036A40, 8003ED14, 800518DC, 8005D6F0 | 80036A40, 8003ED14, 8005D6F0 |
| 800972FA |  | s16 | 1 | 0 | .data | 8006EF48 |  |
| 800972FC |  | u32/ptr/adres struktury/tablicy | 4 | 2 | .data | 80043268 | 80043268 |
| 80097300 |  | adres struktury/tablicy/u32/ptr | 2 | 1 | .data | 8002824C, 800283EC | 8002824C |
| 80097304 |  | u32/ptr | 7 | 2 | .data | 8003FDF8, 8006FC50, 8006FF20, 8006FFD8 | 8006FF20, 8006FFD8 |
| 80097308 |  | u32/ptr | 6 | 2 | .data | 8003FDF8, 8006FC50, 8006FF20, 8006FFD8 | 8006FF20, 8006FFD8 |
| 8009730C |  | adres struktury/tablicy/u32/ptr | 3 | 1 | .data | 80027228, 80042764 | 80027228 |
| 80097320 |  | u32/ptr | 2 | 1 | .data | 80044AD4, 800709B0 | 80044AD4 |
| 80097324 |  | s8 | 0 | 1 | .data |  | 80044AD4 |
| 80097328 |  | u32/ptr | 7 | 1 | .data | 800443F4, 80044AD4, 800709B0 | 80044AD4 |
| 80097330 |  | u32/ptr | 1 | 0 | .data | 800741F0 |  |
| 800973E0 |  | u32/ptr | 5 | 1 | .data | AudioDmaCallback, 80075C28, 80075FA0 | 80075FA0 |
| 800973E4 |  | u32/ptr | 3 | 2 | .data | AudioDmaCallback, 80075FA0 | AudioDmaCallback, 80075FA0 |
| 800973E8 |  | u32/ptr | 3 | 1 | .data | 80075D68 | 80075D68 |
| 800973EC |  | u32/ptr | 1 | 1 | .data | AudioThread | AudioThread |
| 800973F0 |  | u32/ptr | 1 | 1 | .data | 80075C28 | 80075C28 |
| 800973F4 |  | u32/ptr | 1 | 1 | .data | 80075F20 | 80075F20 |
| 80097400 |  | u32/ptr/adres struktury/tablicy | 6 | 1 | .data | 800760F4, 80080E98, 80080EB0, 80080EE8, 80081F4C | 800760F4 |
| 80097410 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 800974B0 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80097910 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80097D70 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80098130 |  | u32/ptr | 1 | 1 | .data | 80077A00 | 800779B0 |
| 80098140 |  | s8/u8 | 1 | 2 | .data | osAiSetNextBuffer | osAiSetNextBuffer |
| 80098150 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 800981B0 |  | u32/ptr | 6 | 2 | .data | __osViInit, __osViSwapContext, __osViGetCurrentContext, osViGetCurrentFramebuffer | __osViInit, __osViSwapContext |
| 800981B4 |  | u32/ptr | 30 | 2 | .data | osViSetSpecialFeatures, __osViInit, osViBlack, __osViSwapContext, osViSetMode | __osViInit, __osViSwapContext |
| 800981C0 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80098210 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80098218 |  | adres struktury/tablicy/u32/ptr | 4 | 0 | .data | osStartThread, 8007B770, osSetThreadPri |  |
| 8009821C |  | u32/ptr | 3 | 2 | .data | osCreateThread, osDestroyThread | osCreateThread, osDestroyThread |
| 80098220 |  | u32/ptr | 14 | 1 | .data | osStartThread, osRecvMesg, osJamMesg, 8007B4F0, __osEnqueueAndYield | __osDispatchThread |
| 80098224 |  | u32/ptr | 0 | 1 | .data |  | 8007B770 |
| 80098230 |  | u32/ptr | 11 | 2 | .data | GameThread, 8005A45C, osInitialize, osContInit | osInitialize |
| 80098234 |  | u32/ptr | 11 | 2 | .data | GameThread, 8005A45C, osInitialize, osContInit | osInitialize |
| 80098238 |  | u32/ptr | 2 | 3 | .data | osAiSetFrequency | osInitialize |
| 8009823C |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80098240 |  | u32/ptr/adres struktury/tablicy | 7 | 7 | .data | __osDispatchThread, 8007C4A4, 80084EB0, 80084F50 | __osDispatchThread, 8007C4A4, 80084EB0, 80084F50 |
| 80098250 |  | u32/ptr | 1 | 0 | .data | 8007B770 |  |
| 80098270 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 800982C0 |  | u32/ptr | 0 | 1 | .data |  | SubmitRspTask |
| 800982C4 |  | u32/ptr | 0 | 1 | .data |  | SubmitRspTask |
| 800982C8 |  | u32/ptr | 1 | 1 | .data | SwapBuffer | SwapBuffer |
| 800982D0 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 800982F4 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80098320 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80098334 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80098350 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 800983A0 |  | u32/ptr | 1 | 1 | .data | osContInit | osContInit |
| 800983B0 |  | u32/ptr | 12 | 0 | .data | osSetTimer, __osTimerServicesInit, __osTimerInterrupt, __osInsertTimer |  |
| 800983C0 |  | s16 | 5 | 0 | .data | 80081C04, 80081F4C |  |
| 800984BE |  | s16 | 5 | 0 | .data | 80081C04, 80081F4C |  |
| 800984C0 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80098500 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80098568 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 800985F0 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80098618 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80098640 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80098668 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80098690 |  | u32/ptr/adres struktury/tablicy | 1 | 1 | .data | osCreateViManager | osCreateViManager |
| 80098694 |  | u32/ptr | 0 | 1 | .data |  | osCreateViManager |
| 80098698 |  | u32/ptr | 0 | 1 | .data |  | osCreateViManager |
| 8009869C |  | u32/ptr | 0 | 1 | .data |  | osCreateViManager |
| 800986A0 |  | u32/ptr | 0 | 1 | .data |  | osCreateViManager |
| 800986A4 |  | u32/ptr | 0 | 1 | .data |  | osCreateViManager |
| 800986A8 |  | u32/ptr | 0 | 1 | .data |  | osCreateViManager |
| 800986B0 |  | u32/ptr/adres struktury/tablicy | 4 | 1 | .data | osEPiStartDma, osPiGetCmdQueue, osPiStartDma, osCreatePiManager | osCreatePiManager |
| 800986B4 |  | u32/ptr | 0 | 1 | .data |  | osCreatePiManager |
| 800986B8 |  | u32/ptr | 1 | 1 | .data | osPiGetCmdQueue | osCreatePiManager |
| 800986BC |  | u32/ptr | 0 | 1 | .data |  | osCreatePiManager |
| 800986C0 |  | u32/ptr | 0 | 1 | .data |  | osCreatePiManager |
| 800986C4 |  | u32/ptr | 0 | 1 | .data |  | osCreatePiManager |
| 800986C8 |  | u32/ptr | 0 | 1 | .data |  | osCreatePiManager |
| 800986CC |  | u32/ptr | 2 | 2 | .data | 8007C8B0, 8007DA20 | 8007C8B0, 8007DA20 |
| 800986D0 |  | u32/ptr | 1 | 1 | .data | 8007C680 | 8007C680 |
| 800986E0 |  | u32/ptr | 2 | 1 | .data | osCreatePiManager, __osPiGetAccess | __osPiCreateAccessQueue |
| 800986F0 |  | adres struktury/tablicy/u32/ptr | 0 | 1 | .data |  | 8000915C |
| 80098710 |  | u32/ptr | 1 | 0 | .data | 80009128 |  |
| 80098714 |  | u32/ptr | 0 | 1 | .data |  | 80008E5C |
| 80098718 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80098730 |  | u32/ptr | 1 | 1 | .data | AudioInit | AudioInit |
| 80098734 |  | u32/ptr | 2 | 1 | .data | 8000915C | 8000915C |
| 80098738 |  | u32/ptr | 2 | 1 | .data | 8000915C | 8000915C |
| 8009873C |  | u32/ptr | 2 | 1 | .data | 8000915C | 8000915C |
| 80098740 |  | u32/ptr | 2 | 1 | .data | 8000915C | 8000915C |
| 80098744 |  | u32/ptr | 2 | 1 | .data | 8000915C | 8000915C |
| 80098748 |  | u32/ptr | 2 | 1 | .data | 8000915C | 8000915C |
| 8009874C |  | u32/ptr | 2 | 1 | .data | 8000915C | 8000915C |
| 80098750 |  | u32/ptr | 2 | 1 | .data | 8000915C | 8000915C |
| 80098754 |  | u32/ptr | 2 | 1 | .data | 8000915C | 8000915C |
| 80098758 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 800987D8 |  | u32/ptr | 1 | 1 | .data | AudioInit | AudioInit |
| 800987E0 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 800993E0 |  | u32/ptr | 1 | 1 | .data | 80009618 | 80009618 |
| 800993E4 | g_gfxSeg1 | u32/ptr | 12 | 1 | .data | RenderMessageFrame, RenderIdleFrame, 80034D64, RenderFrontendFrame, RaceRender | 800094D0 |
| 80099610 | g_heapMain | u32/ptr | 121 | 6 | .data | AudioInit, 8000915C, 800094D0, 80009E70, 8000A4A8 | RaceHeapInit, 8005AC14, 8005C6C8, 800661D4 |
| 80099614 | g_heapA | u32/ptr | 3 | 1 | .data | HeapAlloc, 8005AC14, BootThread | 800661D4 |
| 80099618 | g_heapRace | u32/ptr | 7 | 1 | .data | RaceHeapInit, 8005AC14, 8005C6C8, BootThread, 800661D4 | 800661D4 |
| 80099620 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 80099920 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 800999C8 |  | u32/ptr | 5 | 1 | .data | 8000ED50, 8000EE90, 8000EED8, 8000EF48 | 8000ED50 |
| 800999D0 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 8009B9D0 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 8009B9E8 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 8009BA0C |  | u32/ptr | 1 | 2 | .data | RaceInit | RaceInit, FrontendUpdate |
| 8009BA10 |  | s8/u8 | 1 | 2 | .data | RaceInit | RaceInit, FrontendUpdate |
| 8009BA14 |  | u32/ptr | 2 | 1 | .data | RaceInit, RaceUpdate | RaceInit |
| 8009BA17 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 8009BA18 |  | adres struktury/tablicy/u8/s8 | 4 | 1 | .data | 80030E38, RaceRender, BuildRspTask, 8004F3A8 | 8006C130 |
| 8009BA19 |  | s8 | 0 | 1 | .data |  | 8006C130 |
| 8009BA1A |  | s8 | 0 | 1 | .data |  | 8006C130 |
| 8009BA1B |  | s8 | 0 | 1 | .data |  | 8006C130 |
| 8009BA20 | g_viewMtx | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 8009BA60 |  | s8 | 0 | 4 | .data |  | 8006BA04, 8006C678, 8006CDB0 |
| 8009BA68 |  | adres struktury/tablicy/u32/ptr | 1 | 0 | .data | 8006448C |  |
| 8009BB1C |  | u32/ptr | 1 | 0 | .data | RaceUpdate |  |
| 8009BC20 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 8009BC48 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 8009BC60 |  | s16/adres struktury/tablicy | 0 | 1 | .data |  | 80026F80 |
| 8009BC66 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 8009BC68 |  | s16/adres struktury/tablicy | 14 | 2 | .data | 80030E38, 8006CDB0 | LoadTrackObjects, 8006C130 |
| 8009BC6A |  | s16 | 0 | 1 | .data |  | 8006C130 |
| 8009BC6C |  | s16 | 0 | 1 | .data |  | 8006C130 |
| 8009BC6E |  | s16 | 0 | 1 | .data |  | 8006C130 |
| 8009BC70 |  | s16/u16 | 12 | 3 | .data | LoadTrackObjects, 8001F710, 8001FB60, ShipBehavior_C, 80023588 | LoadTrackObjects, 8001FB60 |
| 8009BC78 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 8009BC7A |  | u8 | 1 | 0 | .data | 80062CF0 |  |
| 8009BC88 |  | u32/ptr | 2 | 3 | .data | 800186BC | 800186BC |
| 8009BC90 |  | adres struktury/tablicy/u8/s8 | 1 | 1 | .data | 800599BC | 80059D64 |
| 8009BCB4 |  | u8/s8 | 2 | 1 | .data | 80034D64, RaceRender | 8006C678 |
| 8009BCE0 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 8009BD1C |  | u32/ptr | 1 | 1 | .data | 8001A560 | 8001A560 |
| 8009BD20 |  | s16 | 1 | 1 | .data | 8002C588 | 8002A320 |
| 8009BD24 | g_pad1Buttons | u16/s16/adres struktury/tablicy | 15 | 9 | .data | PadUpdateAndCheats, 80052C60, 8005318C, 800539A0, 8005BE30 | ReadPads, 8005318C, 800539A0 |
| 8009BD30 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 8009BE60 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 8009BED8 |  | u32/ptr | 8 | 2 | .data | StreamBegin, TimDecompress, StreamRead | TimDecompress, StreamRead |
| 8009BEDC |  | u32/ptr | 9 | 1 | .data | RaceInit, RaceUpdate, RaceRender | RaceStartup |
| 8009BEE0 |  | adres struktury/tablicy | 0 | 0 | .data |  |  |
| 800A0EE0 | g_dlWrite | u32/ptr | 80 | 3 | .bss | DrawShips, DrawBackground, DrawObjectLists, BuildTrackDL, 800286D0 | RenderIdleFrame, RaceRender, FrontendRender |
| 800A0EE4 |  | s16 | 1 | 1 | .bss | 8002C588 | FrontendInit |
| 800A0EE8 |  | adres struktury/tablicy/u32/ptr | 1 | 0 | .bss | 80046068 |  |
| 800A0EEC |  | u32/ptr | 1 | 0 | .bss | 80046068 |  |
| 800A0EF8 |  | u32/ptr | 1 | 0 | .bss | 80046068 |  |
| 800A0EFC |  | u32/ptr | 1 | 0 | .bss | 80046068 |  |
| 800A0F30 |  | s16 | 1 | 1 | .bss | 8002C588 | 8002A320 |
| 800A0F34 |  | u32/ptr | 106 | 38 | .bss | DrawShips, DrawBackground, DrawObjectLists, BuildTrackDL, 800286D0 | DrawShips, DrawBackground, DrawObjectLists, BuildTrackDL, 800286D0 |
| 800A0F38 |  | s16 | 1 | 1 | .bss | 8002C588 | 8002A320 |
| 800A0F40 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800A1040 |  | u32/ptr | 2 | 1 | .bss | 80020160 | RaceInit |
| 800A1044 | g_cam_handler_p1 | u32/ptr | 3 | 23 | .bss | CamHandler_E, 8002AA38, RaceUpdate | 80018880, CamHandler_Chase, CamHandler_B, CamHandler_C, CamHandler_D |
| 800A1048 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800A10C0 |  | u16/s16 | 20 | 1 | .bss | ShipBehavior_C, 80037CBC, 80037DDC, 80037EF8, 8003833C | RaceInit |
| 800A10C2 |  | u16/s16 | 18 | 0 | .bss | DrawShips, DrawBackground, ShipBehavior_C, 8002D350, 8003753C |  |
| 800A10C8 |  | adres struktury/tablicy/f32/u32/ptr | 6 | 0 | .bss | 80030E38 |  |
| 800A1118 |  | adres struktury/tablicy/u32/ptr | 0 | 1 | .bss |  | 8006EA10 |
| 800A1126 |  | s16 | 0 | 1 | .bss |  | 8001DB1C |
| 800A5198 | g_materialDLs | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800A519C |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800A51B8 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800A51C4 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800A5E18 | g_cam_handler_p2 | u32/ptr | 2 | 22 | .bss | CamHandler_E, RaceUpdate | 80018880, CamHandler_Chase, CamHandler_B, CamHandler_C, CamHandler_D |
| 800A5E1C | g_cam_handler_p3 | u32/ptr | 2 | 22 | .bss | CamHandler_E, RaceUpdate | 80018880, CamHandler_Chase, CamHandler_B, CamHandler_C, CamHandler_D |
| 800A5E20 | g_cam_handler_p4 | u32/ptr | 2 | 20 | .bss | CamHandler_E, RaceUpdate | 80018880, CamHandler_Chase, CamHandler_B, CamHandler_C, CamHandler_D |
| 800A5E24 |  | s16 | 11 | 0 | .bss | RaceStartup, 8002A490 |  |
| 800A5E28 |  | u32/ptr | 5 | 5 | .bss | RaceUpdate, 8006CD1C | 80018880, 8002D350, RaceUpdate, 8006C130, 8006E880 |
| 800A5E2C | g_ship_p1 | u32/ptr/adres struktury/tablicy | 278 | 5 | .bss | DrawShips, LoadTrackObjects, 80014054, 80014884, DrawTrackForPlayer | StartRace |
| 800A5E2E |  | u16 | 2 | 0 | .bss | ShipBehavior_C |  |
| 800A5E2F |  | u8 | 1 | 0 | .bss | 8006AFF0 |  |
| 800A5E30 |  | u16/s16 | 2 | 1 | .bss | ShipBehavior_C, 8004F0C8 | RaceInit |
| 800A5E34 |  | u32/ptr | 0 | 1 | .bss |  | 800186BC |
| 800A5E38 |  | adres struktury/tablicy/u32/ptr | 1 | 0 | .bss | 8006EA10 |  |
| 800A5E46 |  | s16 | 0 | 1 | .bss |  | RaceInit |
| 800A9E9C |  | u32/ptr | 1 | 0 | .bss | 8006EA10 |  |
| 800A9EB8 |  | u32/ptr | 7 | 1 | .bss | RaceStartup, RaceInit, RaceUpdate, RaceRender | RaceStartup |
| 800A9EC0 |  | adres struktury/tablicy/u32/ptr | 0 | 1 | .bss |  | RaceUpdate |
| 800A9F00 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800A9F08 |  | s8 | 3 | 0 | .bss | 8004264C, 80042764 |  |
| 800A9F1A |  | s16 | 1 | 1 | .bss | RaceRender | 8006E880 |
| 800A9F70 |  | u32/ptr/adres struktury/tablicy | 20 | 0 | .bss | 80027FA0, 8002824C, 800283EC, 800286D0, 8002D350 |  |
| 800A9F8C | g_ship_p2 | u32/ptr | 210 | 4 | .bss | DrawShips, LoadTrackObjects, 80014054, 80014884, DrawTrackForPlayer | StartRace |
| 800A9F8E |  | u16 | 1 | 0 | .bss | ShipBehavior_C |  |
| 800A9F90 | g_ship_p3 | u32/ptr | 198 | 3 | .bss | DrawShips, LoadTrackObjects, 80014054, 80014884, DrawTrackForPlayer | StartRace |
| 800A9F92 |  | u16 | 1 | 0 | .bss | ShipBehavior_C |  |
| 800A9F94 | g_ship_p4 | u32/ptr | 176 | 2 | .bss | DrawShips, LoadTrackObjects, 80014054, 80014884, DrawTrackForPlayer | StartRace |
| 800A9F96 |  | u16 | 1 | 0 | .bss | ShipBehavior_C |  |
| 800A9F98 |  | s16/adres struktury/tablicy | 0 | 1 | .bss |  | 80026F80 |
| 800A9F9C |  | u32/ptr | 18 | 1 | .bss | DrawShips, DrawBackground, LoadTrackObjects, 8001FB60, ShipBehavior_C | 800661D4 |
| 800A9FA0 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800A9FA4 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800A9FE8 |  | u16 | 1 | 0 | .bss | 800275BC |  |
| 800A9FF0 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800AA008 |  | s16/adres struktury/tablicy | 0 | 1 | .bss |  | 80026F80 |
| 800AA00C |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800AA010 |  | adres struktury/tablicy/u32/ptr | 4 | 1 | .bss | DrawTrackForPlayer, 80040A14, 800415BC, 80042764 | 8006C130 |
| 800AA014 |  | u32/ptr | 4 | 1 | .bss | DrawTrackForPlayer, 80040A14, 800415BC, 80042764 | 8006C130 |
| 800AA018 |  | u32/ptr | 4 | 1 | .bss | DrawTrackForPlayer, 80040A14, 800415BC, 80042764 | 8006C130 |
| 800AA01C |  | u32/ptr | 4 | 1 | .bss | DrawTrackForPlayer, 80040A14, 800415BC, 80042764 | 8006C130 |
| 800AA020 |  | u8/s8 | 10 | 10 | .bss | LoadTrackObjects, ShipBehavior_C, 8002D350, 80040A14, 8005BBE0 | 80052C60, 80055204, 8005544C, 80055694, 800558E0 |
| 800AA024 | g_gameType | u32/ptr | 163 | 15 | .bss | DrawShips, LoadTrackObjects, 80014054, CamHandler_Chase, CamHandler_E | 80052C60, 80055204, 8005544C, 80055694, 800558E0 |
| 800AA028 |  | s8/u8 | 1 | 4 | .bss | 800339C0 | 800183B0 |
| 800AA02C |  | u32/ptr | 8 | 1 | .bss | LoadTrackObjects, 8001F710, 8001FB60, 80023588, 80023674 | 800661D4 |
| 800AA030 |  | u32/ptr | 2 | 7 | .bss | 800661D4 | RaceHeapInit, 8005AC14, 8005C6C8, 800661D4 |
| 800AA034 |  | u32/ptr | 13 | 13 | .bss | 8002B1E0, DrawTextBox, 8002BCE8, 8002C080, DrawTextShadow | 8002B1E0, DrawTextBox, 8002BCE8, 8002C080, DrawTextShadow |
| 800AA038 |  | u32/ptr | 4 | 14 | .bss | 8002D350, RaceUpdate, 8006C130 | RaceUpdate, 8006C678, 8006CD1C, 8006CDB0, 8006E1B0 |
| 800AA03C |  | s16/u16 | 2 | 4 | .bss | 8006C130, 8006C5F4 | 8005BBE0, 8006C5F4, 8006C678 |
| 800AA040 |  | s16/adres struktury/tablicy | 0 | 1 | .bss |  | 80026F80 |
| 800AA048 |  | s16/adres struktury/tablicy | 0 | 1 | .bss |  | 80026F80 |
| 800AA05C |  | u32/ptr | 0 | 1 | .bss |  | 8006AFF0 |
| 800AA060 |  | u32/ptr | 3 | 7 | .bss | 8000ADD0, 800661D4 | RaceHeapInit, 8005AC14, 8005C6C8, 800661D4 |
| 800AA068 |  | adres struktury/tablicy/u32/ptr | 1 | 0 | .bss | 8002D350 |  |
| 800AA084 |  | u32/ptr | 1 | 2 | .bss | RaceInit | RaceInit, FrontendUpdate |
| 800AA088 | g_soundOff | u32/ptr/adres struktury/tablicy | 19 | 14 | .bss | PlaySfx, DrawTrackForPlayer, ShipBehavior_A, RaceInit, 8002D350 | 800541CC, 80055BC0, 80055C78, 80055EF4, 80057368 |
| 800AA090 |  | adres struktury/tablicy/s16 | 0 | 1 | .bss |  | 8006EA10 |
| 800AA094 |  | s16 | 0 | 1 | .bss |  | 8006EA10 |
| 800AA0A4 | g_shipArray | u32/ptr | 158 | 1 | .bss | DrawBackground, 800146CC, 80014884, DrawTrackForPlayer, CamHandler_Wrap | RaceStartup |
| 800AA0A8 |  | s8/u8 | 1 | 4 | .bss | RaceUpdate | 8006C678, 8006CDB0, 8006E1B0 |
| 800AA0B0 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800AA0C0 |  | s16/u16 | 4 | 1 | .bss | ShipBehavior_A, ShipBehavior_C, 8002D350, 80040A14 | 8002D350 |
| 800AA0C4 |  | u32/ptr | 14 | 1 | .bss | 80023838, 80026060, 800263EC, 8002682C, 80039A18 | RaceInit |
| 800AA0C8 |  | s16/u16 | 1 | 4 | .bss | 8006ED54 | 8006EA10, 8006ED54 |
| 800AA0CC |  | s16/adres struktury/tablicy | 0 | 1 | .bss |  | 80026F80 |
| 800AA0D0 |  | s16/adres struktury/tablicy | 0 | 1 | .bss |  | 80026F80 |
| 800AA0D4 |  | u8/s8 | 4 | 1 | .bss | 8006CDB0 | 8006CDB0 |
| 800AA0D6 |  | s16/u16 | 4 | 1 | .bss | ShipBehavior_A, ShipBehavior_C, 8002D350, 80040A14 | 8002D350 |
| 800AA0D8 |  | s16/u16 | 4 | 1 | .bss | ShipBehavior_A, ShipBehavior_C, 8002D350, 80040A14 | 8002D350 |
| 800AA0DC |  | u32/ptr | 0 | 1 | .bss |  | 8006AFF0 |
| 800AA0E0 |  | s16/u16 | 4 | 1 | .bss | ShipBehavior_A, ShipBehavior_C, 8002D350, 80040A14 | 8002D350 |
| 800AA0F0 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800AA0F8 | g_padHeld | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800AA100 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800AA108 |  | adres struktury/tablicy/u16/s16 | 9 | 3 | .bss | 8005AC14, 80062CF0, 800630C8, 80063274 | 8005AC14, 80063274 |
| 800AA120 |  | adres struktury/tablicy/u32/ptr | 2 | 1 | .bss | TimDecompress | TimDecompress |
| 800AA770 |  | adres struktury/tablicy/u32/ptr | 2 | 1 | .bss | StreamRead | StreamRead |
| 800AADC0 |  | adres struktury/tablicy/u32/ptr | 2 | 0 | .bss | DrawShips |  |
| 800AADD0 |  | adres struktury/tablicy/u32/ptr | 1 | 0 | .bss | DrawShips |  |
| 800AADE0 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800AAE00 |  | u32/ptr | 13 | 14 | .bss | DrawShips, DrawBackground, 800286D0 | DrawShips, DrawBackground, 800286D0 |
| 800AAE08 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800AAE18 |  | s16 | 0 | 1 | .bss |  | LoadTrackObjects |
| 800AAE28 |  | u32/ptr | 1 | 2 | .bss | DrawShips | DrawShips |
| 800AAE30 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800AAE44 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800AAE54 |  | u32/ptr | 2 | 5 | .bss | DrawObjectLists, BuildTrackDL | DrawObjectLists, BuildTrackDL, DrawTrackForPlayer |
| 800AAE58 |  | u32/ptr | 7 | 1 | .bss | 80015CA0, DrawObjectLists, BuildTrackDL | 80015CA0 |
| 800AAE5C | g_skyDlWrite | u32/ptr | 84 | 204 | .bss | DrawObjectLists, BuildTrackDL, DrawTrackForPlayer, 80043CC0, 800443F4 | DrawObjectLists, BuildTrackDL, 80043CC0, 800443F4, 800449C4 |
| 800AAE60 |  | adres struktury/tablicy/u32/ptr | 0 | 1 | .bss |  | 800164C0 |
| 800AAE68 |  | u32/ptr | 0 | 4 | .bss |  | DrawTrackForPlayer, 80043CC0, 800443F4, 80044B58 |
| 800AAE6C |  | u32/ptr | 0 | 4 | .bss |  | DrawTrackForPlayer, 80043CC0, 800443F4, 80044B58 |
| 800AAE70 |  | u32/ptr | 2 | 1 | .bss | 800164C0, DrawTrackForPlayer | 800164C0 |
| 800AAE78 |  | u32/ptr | 1 | 1 | .bss | 80015CA0 | 80015CA0 |
| 800AAE80 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800AAE90 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800AAEA0 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800AAEB0 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800AAEC0 |  | u32/ptr | 1 | 2 | .bss | 80042764 | 80023838 |
| 800AAED0 | g_pad1Prev | u16/s16 | 1 | 1 | .bss | PadUpdateAndCheats | PadUpdateAndCheats |
| 800AAED4 |  | s8/u8/adres struktury/tablicy | 1 | 2 | .bss | 80027228 | 8003A220, 8003A2F4 |
| 800AAED5 |  | s8/u8 | 1 | 2 | .bss | 80027228 | 8003A220, 8003A2F4 |
| 800AAED6 |  | s8/u8 | 1 | 2 | .bss | 80027228 | 8003A220, 8003A2F4 |
| 800AAED7 |  | s8/u8 | 1 | 2 | .bss | 80027228 | 8003A220, 8003A2F4 |
| 800AAED8 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800AAEF8 | g_pad1Pressed | adres struktury/tablicy/u16/s16 | 6 | 2 | .bss | PadUpdateAndCheats | PadUpdateAndCheats |
| 800AAF20 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800AAF30 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800AAF40 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800AAF50 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800AAF60 |  | u32/ptr | 1 | 1 | .bss | 8004F0C8 | 8004F0C8 |
| 800AAF70 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800AB228 |  | u32/ptr/adres struktury/tablicy | 6 | 0 | .bss | 8001ECBC |  |
| 800AB22C |  | u32/ptr | 3 | 0 | .bss | 8004F3A8 |  |
| 800AB238 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800AB4F8 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800AB548 |  | u32/ptr | 1 | 0 | .bss | 8006CDB0 |  |
| 800AB54C |  | u32/ptr | 1 | 0 | .bss | 80030E38 |  |
| 800AB550 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800AB650 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800AB6C8 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800AB6E0 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800AB740 |  | adres struktury/tablicy/u32/ptr | 0 | 1 | .bss |  | 80048B34 |
| 800AB7C0 |  | u32/ptr | 1 | 1 | .bss | 800339C0 | 800339C0 |
| 800AB7C4 |  | u32/ptr | 1 | 1 | .bss | 800339C0 | 800339C0 |
| 800AB7C8 |  | u32/ptr | 3 | 1 | .bss | 8002A490 | 8002A490 |
| 800AB7CC |  | u32/ptr | 4 | 1 | .bss | 8002A490, 8002AA38 | 8002A490 |
| 800AB7D0 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800AB7D8 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800ABD10 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800ABD1A |  | s16 | 0 | 1 | .bss |  | 8002AA38 |
| 800ABD28 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800ABD32 |  | s16 | 0 | 1 | .bss |  | 8002AA38 |
| 800ABD40 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800ABD4A |  | s16 | 0 | 1 | .bss |  | 8002AA38 |
| 800ABD58 |  | u32/ptr | 9 | 7 | .bss | 80030E38, 80054900, 8005CC94, 8005D104, 8005D6F0 | DrawTextBox, 8002BCE8, DrawTextShadow, 8002CF44, DrawText |
| 800ABD60 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800ABD78 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800ABD90 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800ABD98 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800AC2D0 |  | u32/ptr | 1 | 1 | .bss | 8002AA38 | 8002A490 |
| 800AC2D4 |  | u32/ptr | 0 | 4 | .bss |  | 8002A490 |
| 800AC2D8 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800AC2F0 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800AC308 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800AC320 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800AC328 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800AC804 |  | u16 | 4 | 0 | .bss | 8002B1E0, 8002BCE8, 8002C080 |  |
| 800AC824 |  | u16 | 4 | 0 | .bss | 8002B1E0, 8002BCE8, 8002C080 |  |
| 800AC860 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800AC868 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800AC9E4 |  | u16 | 4 | 0 | .bss | 8002B1E0, 8002BCE8, 8002C080 |  |
| 800ACDA0 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800ACDAA |  | s16 | 0 | 1 | .bss |  | 8002AA38 |
| 800ACDB8 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800ACDC2 |  | s16 | 0 | 1 | .bss |  | 8002AA38 |
| 800ACDD0 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800ACDDA |  | s16 | 0 | 1 | .bss |  | 8002AA38 |
| 800ACDE8 |  | u32/ptr | 4 | 1 | .bss | 8002A490, 8002AA38 | 8002A490 |
| 800ACDF0 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800AD048 |  | u32/ptr | 1 | 4 | .bss | 800719D8 | 8006C678, 8006E880, 800719D8, 80071E9C |
| 800AD04C |  | u32/ptr | 0 | 1 | .bss |  | 8002A490 |
| 800AD050 |  | u32/ptr | 1 | 1 | .bss | 8002AA38 | 8002A490 |
| 800AD054 |  | u32/ptr | 0 | 1 | .bss |  | 80071E9C |
| 800AD058 |  | u32/ptr | 0 | 1 | .bss |  | 800721A0 |
| 800AD05C |  | u32/ptr | 0 | 1 | .bss |  | 800721A0 |
| 800AD060 |  | u32/ptr | 0 | 1 | .bss |  | 800721A0 |
| 800AD070 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800AD0B0 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800AD6F0 |  | adres struktury/tablicy/s8 | 0 | 1 | .bss |  | 8003ED14 |
| 800AD6F1 |  | s8 | 0 | 1 | .bss |  | 8003ED14 |
| 800AD6F2 |  | s8 | 0 | 1 | .bss |  | 8003ED14 |
| 800AD6F3 |  | s8 | 0 | 1 | .bss |  | 8003ED14 |
| 800AD6F8 |  | s16/adres struktury/tablicy | 0 | 2 | .bss |  | 8003ED14 |
| 800AD6FA |  | s16 | 0 | 2 | .bss |  | 8003ED14 |
| 800AD6FC |  | s16 | 0 | 2 | .bss |  | 8003ED14 |
| 800AD6FE |  | s16 | 0 | 2 | .bss |  | 8003ED14 |
| 800AD700 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800AD740 |  | s16/adres struktury/tablicy | 0 | 2 | .bss |  | 8003ED14 |
| 800AD742 |  | s16 | 0 | 2 | .bss |  | 8003ED14 |
| 800AD744 |  | s16 | 0 | 2 | .bss |  | 8003ED14 |
| 800AD746 |  | s16 | 0 | 2 | .bss |  | 8003ED14 |
| 800AD748 |  | s16/adres struktury/tablicy | 0 | 2 | .bss |  | 8003ED14 |
| 800AD74A |  | s16 | 0 | 2 | .bss |  | 8003ED14 |
| 800AD74C |  | s16 | 0 | 2 | .bss |  | 8003ED14 |
| 800AD74E |  | s16 | 0 | 2 | .bss |  | 8003ED14 |
| 800AD750 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800AD78C |  | u32/ptr/adres struktury/tablicy | 0 | 2 | .bss |  | 800388E0, 80038A74 |
| 800AD78F |  | u8 | 2 | 0 | .bss | 80036A40 |  |
| 800AD790 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800AD7A0 |  | u32/ptr | 3 | 1 | .bss | 80043BA0, 80046E48 | 80043BA0 |
| 800AD7A4 |  | u32/ptr | 2 | 1 | .bss | 80046E48 | 80043BA0 |
| 800AD7A8 |  | u32/ptr | 3 | 1 | .bss | 80043BA0, 80046E48 | 80043BA0 |
| 800AD7AC |  | u32/ptr | 2 | 1 | .bss | 80046E48 | 80043BA0 |
| 800AD7B0 |  | u32/ptr | 3 | 1 | .bss | 80043BA0, 80046E48 | 80043BA0 |
| 800AD7B4 |  | u32/ptr | 2 | 1 | .bss | 80046E48 | 80043BA0 |
| 800AD7B8 |  | u32/ptr | 3 | 1 | .bss | 80043BA0, 80046E48 | 80043BA0 |
| 800AD7BC |  | u32/ptr | 2 | 1 | .bss | 80046E48 | 80043BA0 |
| 800AD7C0 |  | adres struktury/tablicy/u32/ptr | 0 | 1 | .bss |  | 80044DF8 |
| 800AD820 |  | u32/ptr | 0 | 3 | .bss |  | 8003DE8C, 8005AC14, 8006C678 |
| 800AD948 |  | u32/ptr | 1 | 1 | .bss | 80046A18 | 80046A18 |
| 800AD94C |  | u32/ptr | 1 | 1 | .bss | 80048188 | 80048124 |
| 800AD950 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800AE950 |  | adres struktury/tablicy/u32/ptr | 1 | 0 | .bss | 80046A18 |  |
| 800AE968 |  | u32/ptr | 0 | 1 | .bss |  | 80046A18 |
| 800AE96C |  | u32/ptr | 3 | 1 | .bss | 80067044, 8006740C, 8006A748 | 80048124 |
| 800AE970 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800AE980 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800AEA20 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800BAA20 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800BAA30 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800BAA40 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800BABF0 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800BCDA0 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800BEDA0 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800BEF40 | g_rumblePresent | adres struktury/tablicy/u32/ptr | 3 | 0 | .bss | 80057528, 8005A45C, FrontendUpdate |  |
| 800BEF50 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800BEF80 | g_rumbleQueue | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800BEF98 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800BEFB0 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800BEFC0 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800BEFE0 |  | u32/ptr | 1 | 1 | .bss | RaceUpdate | RaceUpdate |
| 800BEFE4 |  | u32/ptr | 4 | 2 | .bss | 8004DCAC | 8004DCAC |
| 800BEFF0 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800C3010 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800C31C0 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800C31D0 |  | u32/ptr | 2 | 1 | .bss | 8004EE78, 8004EFB4 | 8004EE78 |
| 800C31D8 | g_frameQueue | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800C31F0 |  | u32/ptr | 1 | 1 | .bss | 8004E348 | 8004E188 |
| 800C31F4 |  | u32/ptr | 3 | 1 | .bss | 8004EA38, 8004ECBC | 8004EA38 |
| 800C31F8 |  | u32/ptr | 3 | 2 | .bss | 8004EB10, 8004ED9C | 8004EB10, 8004EC9C |
| 800C31FC |  | u32/ptr | 1 | 1 | .bss | 8004D9C4 | 8004D76C |
| 800C3200 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800C3210 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800C3228 |  | u32/ptr | 2 | 1 | .bss | 8004E188, 8004E348 | 8004E188 |
| 800C322C |  | u32/ptr | 1 | 1 | .bss | 8004EFB4 | 8004EE78 |
| 800C3230 |  | u32/ptr | 2 | 1 | .bss | 8004EA38, 8004ECBC | 8004EA38 |
| 800C3238 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800C3438 |  | u32/ptr | 2 | 1 | .bss | 8004D76C, 8004D9C4 | 8004D76C |
| 800C3440 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800C44A8 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800C44C0 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800C44D8 | g_trackRL | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800C44F0 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800C4508 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800C4520 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800C4538 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800C4550 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800C4568 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800C4580 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800C4598 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800C45B0 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800C45C8 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800C45E0 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800C45F8 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800C4610 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800C4628 | g_rlNodePool | u32/ptr | 2 | 3 | .bss | RenderListAdd | RenderListReset, RenderListAdd |
| 800C4630 |  | s16/u16 | 4 | 4 | .bss | 80051604 | 80051604 |
| 800C4634 |  | s16/u16 | 4 | 4 | .bss | 80051604 | 80051604 |
| 800C4638 |  | s16/u16 | 4 | 3 | .bss | 80051604 | 80051604 |
| 800C4640 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800C4658 |  | u32/ptr | 2 | 1 | .bss | 8004FB50, 80050A6C | 80050BA4 |
| 800C465C |  | u32/ptr | 2 | 1 | .bss | 8004FCA4, 80050A6C | 80050BA4 |
| 800C4660 |  | u32/ptr | 17 | 1 | .bss | 8004FE0C, 80050358, 80050BA4 | 80050BA4 |
| 800C4668 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800C4E68 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800C5068 |  | u32/ptr | 2 | 1 | .bss | 80050A6C, 80050BA4 | 80050BA4 |
| 800C5070 |  | u16/s16 | 2 | 1 | .bss | 8005318C | 8005318C |
| 800C5074 |  | u32/ptr | 3 | 6 | .bss | 80057528 | 80057528 |
| 800C5078 |  | u32/ptr | 1 | 2 | .bss | 80057528 | 80057528 |
| 800C5080 |  | u32/ptr | 5 | 1 | .bss | 8005A45C | 8005A45C |
| 800C5084 |  | u32/ptr | 5 | 1 | .bss | 8005A45C | 8005A45C |
| 800C5088 |  | u32/ptr | 0 | 2 | .bss |  | 8005A45C |
| 800C508C |  | adres struktury/tablicy/u32/ptr | 1 | 0 | .bss | 80063274 |  |
| 800C5090 |  | adres struktury/tablicy/u32/ptr | 1 | 0 | .bss | 80063274 |  |
| 800C5094 |  | u32/ptr/adres struktury/tablicy | 3 | 1 | .bss | 80063274 | 80063274 |
| 800C5098 |  | u16/s16 | 1 | 1 | .bss | 80063274 | 80063274 |
| 800C509C |  | u32/ptr | 1 | 1 | .bss | FrontendUpdate | 8005C268 |
| 800C50A0 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800C5118 |  | adres struktury/tablicy/s8/u8 | 1 | 1 | .bss | 80059D38 | 80059990 |
| 800C5122 |  | s8/u8 | 1 | 1 | .bss | 80059F44 | 80059BDC |
| 800C5123 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800C512A |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800C5131 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800C5138 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800C5678 |  | adres struktury/tablicy/u32/ptr | 2 | 0 | .bss | 8005A258, 8005A314 |  |
| 800C5680 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800C56C0 |  | adres struktury/tablicy/u32/ptr | 0 | 1 | .bss |  | 8005C010 |
| 800C56E4 |  | u32/ptr | 1 | 0 | .bss | 800624DC |  |
| 800C5758 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800C5848 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800C58FC |  | u32/ptr | 0 | 1 | .bss |  | 800545F8 |
| 800C58FF |  | u8 | 1 | 0 | .bss | 80054620 |  |
| 800C5900 |  | u32/ptr | 11 | 2 | .bss | 80059444, 800598A0, 8005C010, FrontendInit, 8005DDD8 | 800598A0, FrontendInit |
| 800C5904 |  | u16/s16 | 23 | 4 | .bss | 8005318C, 800539A0, 80057528, 80059094 | 8005318C, 800539A0 |
| 800C5908 |  | u32/ptr/adres struktury/tablicy | 4 | 4 | .bss | 800518DC, 8005318C, 800539A0 | 800518C0, 800518DC, 8005318C, 800539A0 |
| 800C590C |  | u32/ptr | 3 | 0 | .bss | 8005318C, 800539A0, 80063C60 |  |
| 800C5910 |  | s16 | 0 | 1 | .bss |  | RaceInit |
| 800C5918 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800C5B20 | frontendOptions_g | adres struktury/tablicy/u32/ptr | 7 | 20 | .bss | RaceInit, StartRace, 800616DC, 80061910, 80061BE8 | StartRace, 80055BC0, 80055C78, 80055EF4, 80057368 |
| 800C5B24 |  | s8 | 0 | 1 | .bss |  | 80055B2C |
| 800C5B2C | g_trackIndex | u32/ptr | 21 | 0 | .bss | 80009E70, 8000ADD0, TrackLoadChunks, 80014054, DrawTrackForPlayer |  |
| 800C5B30 | g_numPlayers | u8 | 131 | 0 | .bss | DrawShips, DrawBackground, LoadTrackObjects, 80014054, 80014884 |  |
| 800C5B35 |  | u8 | 36 | 0 | .bss | LoadTrackObjects, CamHandler_Chase, 8001FF04, 80020160, RaceInit |  |
| 800C5B36 |  | u8 | 3 | 0 | .bss | 80055D48 |  |
| 800C5B48 |  | u32/ptr | 1 | 0 | .bss | 8004BB10 |  |
| 800C5B58 |  | u32/ptr | 4 | 0 | .bss | RaceUpdate, 8006BA04, 8006E1B0, 8006EA10 |  |
| 800C5B68 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800C5B78 |  | u8 | 2 | 0 | .bss | 80043A08, RaceUpdate |  |
| 800C5B79 |  | u8 | 1 | 0 | .bss | CamHandler_Chase |  |
| 800C5B7A |  | u8 | 1 | 0 | .bss | ShipBehavior_A |  |
| 800C5B7B |  | u8 | 3 | 0 | .bss | 8002D350, 800339C0 |  |
| 800C5B7E |  | u8/s8 | 3 | 2 | .bss | 80042764, 80049094, 800547E8 | PadUpdateAndCheats, 80054568 |
| 800C5B84 |  | u32/ptr | 7 | 0 | .bss | 80056EB4, 80056FE4, 80057114, 80057250, 8005C770 |  |
| 800C5B88 |  | u8/s8 | 2 | 2 | .bss | 800518DC, 800550A8 | 800550A8, 8005C1C0 |
| 800C5B89 |  | s8 | 0 | 1 | .bss |  | 80057250 |
| 800C5B8C |  | u32/ptr | 0 | 1 | .bss |  | 8005D6F0 |
| 800C5B90 |  | u32/ptr | 0 | 1 | .bss |  | 80008E5C |
| 800C5B94 |  | u32/ptr | 3 | 0 | .bss | 80009008, 800090C0, 8005D6F0 |  |
| 800C5B98 |  | u32/ptr | 2 | 0 | .bss | 80009008, 8005D6F0 |  |
| 800C5B9C |  | u8 | 1 | 0 | .bss | 80059094 |  |
| 800C5BA0 |  | s16 | 0 | 1 | .bss |  | RaceInit |
| 800C5BA8 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800C5EA8 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800C5F08 |  | u32/ptr | 1 | 2 | .bss | 80054720 | 80054660, FrontendUpdate |
| 800C5F0C |  | u32/ptr | 0 | 2 | .bss |  | 80054660, FrontendUpdate |
| 800C5F0F |  | u8 | 1 | 0 | .bss | 80054720 |  |
| 800C5F10 |  | u32/ptr | 0 | 2 | .bss |  | 80054660, FrontendUpdate |
| 800C5F13 |  | u8 | 1 | 0 | .bss | 80054720 |  |
| 800C5F14 |  | u32/ptr | 3 | 2 | .bss | 80062CF0, 80063274 | 80062CF0, 800630C8 |
| 800C5F20 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800C60C0 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800C6260 |  | u32/ptr | 3 | 3 | .bss | 80064B48, SetupPlayerView_A, SetupPlayerView_B | 80064B48, SetupPlayerView_A, SetupPlayerView_B |
| 800C6268 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800C9790 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800C9870 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800CA2D0 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800CB2D0 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800CB2F0 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800CB308 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800CB4B8 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800CB668 |  | u32/ptr | 0 | 1 | .bss |  | 800661D4 |
| 800CB670 |  | f32 | 0 | 1 | .bss |  | 80065C10 |
| 800CB678 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800CB690 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800CB730 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800CB7D0 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800CB870 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800CB910 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800CB9B0 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800CBAF0 |  | adres struktury/tablicy/u32/ptr | 18 | 0 | .bss | 80015CA0, 8001ECBC, RaceStartup, RaceInit, 8005AC14 |  |
| 800CBAF4 |  | u32/ptr | 1 | 0 | .bss | RaceUpdate |  |
| 800CBB0C |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800CBB10 |  | u32/ptr | 1 | 0 | .bss | RaceUpdate |  |
| 800CBB28 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800CBB2C |  | u32/ptr | 1 | 0 | .bss | RaceUpdate |  |
| 800CBB44 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800CBB48 |  | u32/ptr | 1 | 0 | .bss | RaceUpdate |  |
| 800CBB60 |  | u32/ptr | 0 | 1 | .bss |  | 8005AC14 |
| 800CBB64 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800CBB68 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800CBB80 |  | u32/ptr | 2 | 1 | .bss | SchedulerThread | 80009618 |
| 800CBB84 |  | u32/ptr | 2 | 1 | .bss | SchedulerThread | 80009618 |
| 800CBB88 |  | u32/ptr | 13 | 1 | .bss | 80012374, 8002A320, 80046068, 80048B34, 8005AC14 | 800661D4 |
| 800CBB90 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800CBE18 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800CDE28 |  | u32/ptr/adres struktury/tablicy | 11 | 2 | .bss | RaceStartup, 8002A490, 800364C8, 800379D8, 80046068 | RaceStartup, 800661D4 |
| 800CDE30 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800CDE90 |  | u32/ptr/adres struktury/tablicy | 2 | 5 | .bss | 80020160 | 80020160, 8006C678 |
| 800CDE98 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800CDEA0 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800CE6B8 |  | u32/ptr/adres struktury/tablicy | 0 | 2 | .bss |  | 80020160, 8006C678 |
| 800CE6BC |  | u32/ptr/adres struktury/tablicy | 0 | 2 | .bss |  | 80020160, 8006C678 |
| 800CE6C0 |  | u32/ptr/adres struktury/tablicy | 0 | 2 | .bss |  | 80020160, 8006C678 |
| 800CE6C4 |  | u32/ptr | 8 | 1 | .bss | 80009618 | 800661D4 |
| 800CE6C8 | g_frames | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800DDE40 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800DE140 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800DEE40 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800DEEA0 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800DF2A0 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800E2720 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800E29F0 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800E2AB0 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800E2F30 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800E4D30 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800E7D30 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800E9930 |  | u32/ptr | 1 | 1 | .bss | 80066C84 | 80066B94 |
| 800E9938 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800EBE38 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800EFE38 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800EFEC0 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800EFEC8 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800EFED0 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800EFEE8 |  | adres struktury/tablicy | 0 | 0 | .bss |  |  |
| 800F05D0 |  | s16/u16 | 3 | 3 | .bss (wysoko) | 8006CDB0 | 8006C678, 8006CDB0 |
| 800F05D2 |  | s16 | 0 | 2 | .bss (wysoko) |  | 8006C678, 8006E1B0 |
| 800F05E0 |  | s16 | 0 | 1 | .bss (wysoko) |  | 8006EF48 |
| 800F05E2 |  | s16 | 0 | 1 | .bss (wysoko) |  | 8006EF48 |
| 800F05E4 |  | s16 | 0 | 1 | .bss (wysoko) |  | 8006EF48 |
| 800F05E6 |  | s16 | 0 | 1 | .bss (wysoko) |  | 8006EF48 |
| 800F0640 |  | adres struktury/tablicy | 0 | 0 | .bss (wysoko) |  |  |
| 800F4640 |  | adres struktury/tablicy | 0 | 0 | .bss (wysoko) |  |  |
| 800F46C0 |  | adres struktury/tablicy | 0 | 0 | .bss (wysoko) |  |  |
| 800F4840 |  | adres struktury/tablicy | 0 | 0 | .bss (wysoko) |  |  |
| 800F4860 |  | u32/ptr | 64 | 1 | .bss (wysoko) | 80070F1C, 8007147C, 800716D0, 80071E9C | 80070F1C |
| 800F4868 |  | adres struktury/tablicy | 0 | 0 | .bss (wysoko) |  |  |
| 800F8868 |  | adres struktury/tablicy | 0 | 0 | .bss (wysoko) |  |  |
| 800F9270 |  | adres struktury/tablicy | 0 | 0 | .bss (wysoko) |  |  |
| 800F9274 |  | u32/ptr | 0 | 1 | .bss (wysoko) |  | 800733C8 |
| 800F9278 |  | u32/ptr | 0 | 1 | .bss (wysoko) |  | 800733C8 |
| 800F9288 |  | adres struktury/tablicy/u32/ptr | 1 | 0 | .bss (wysoko) | 800733C8 |  |
| 800F928C |  | u32/ptr | 1 | 0 | .bss (wysoko) | 800733C8 |  |
| 800F9298 |  | u32/ptr | 31 | 1 | .bss (wysoko) | 80072BF0, 800732AC, 800733C8, 8007386C, 80073918 | 800733C8 |
| 800F929C |  | u32/ptr | 12 | 1 | .bss (wysoko) | 800733C8, 80073F90, 800741F0, 80074584, 80074610 | 800733C8 |
| 800F92A0 |  | u32/ptr | 24 | 1 | .bss (wysoko) | 80072BF0, 800732AC, 800733C8, 80073718, 8007386C | 800733C8 |
| 800F92A4 |  | u32/ptr | 1 | 1 | .bss (wysoko) | 8007556C | 800733C8 |
| 800F92A8 |  | u32/ptr | 2 | 1 | .bss (wysoko) | 8007386C, 80073918 | 800733C8 |
| 800F92AC |  | u32/ptr | 4 | 1 | .bss (wysoko) | 80072BF0, 800733C8, 80075254 | 800733C8 |
| 800F92B0 |  | u32/ptr | 4 | 1 | .bss (wysoko) | 80073F90, 800741F0, 80074610 | 800733C8 |
| 800F92B4 |  | s16/u16 | 1 | 1 | .bss (wysoko) | 80074610 | 800736EC |
| 800F92B6 |  | s16/u16 | 1 | 1 | .bss (wysoko) | 80074610 | 800736EC |
| 800F92B8 |  | u32/ptr | 2 | 3 | .bss (wysoko) | 80073718, 8007556C | 800733C8, 80073718, 8007556C |
| 800F92BC |  | u32/ptr/f32 | 2 | 3 | .bss (wysoko) | 800751C0 | 800733C8, 800751C0 |
| 800F92C0 |  | u32/ptr | 1 | 7 | .bss (wysoko) | 80075254 | 800733C8, 80073E54, 80073E98, 80073EDC |
| 800F92C4 |  | u32/ptr | 3 | 1 | .bss (wysoko) | 80073E54, 80073E98, 80073EDC | 800733C8 |
| 800F92D0 |  | u32/ptr | 1 | 1 | .bss (wysoko) | AudioDmaCallback | 800733C8 |
| 800FB2E0 |  | adres struktury/tablicy/s8 | 0 | 1 | .bss (wysoko) |  | AudioThread |
| 800FB2E4 |  | u32/ptr/adres struktury/tablicy | 3 | 3 | .bss (wysoko) | AudioDmaCallback | AudioDmaCallback, 80075F60 |
| 800FB2E8 |  | adres struktury/tablicy/u32/ptr | 0 | 1 | .bss (wysoko) |  | 80075F60 |
| 800FB2EC |  | u32/ptr | 1 | 1 | .bss (wysoko) | 80075D68 | AudioThread |
| 800FB2F0 |  | u32/ptr | 3 | 3 | .bss (wysoko) | AudioThread, 80075D68 | AudioThread |
| 800FB2F4 |  | u32/ptr | 1 | 1 | .bss (wysoko) | AudioThread | AudioThread |
| 800FB2F8 |  | u32/ptr | 0 | 1 | .bss (wysoko) |  | AudioThread |
| 800FB300 |  | adres struktury/tablicy | 0 | 0 | .bss (wysoko) |  |  |
| 800FB318 |  | u32/ptr | 2 | 1 | .bss (wysoko) | 80075C28, 80075D68 | AudioThread |
| 800FB31C |  | u32/ptr | 5 | 1 | .bss (wysoko) | AudioThread, 80075F60 | AudioThread |
| 800FB320 |  | u32/ptr | 1 | 1 | .bss (wysoko) | AudioDmaCallback | AudioThread |
| 800FB324 |  | u32/ptr | 1 | 1 | .bss (wysoko) | AudioThread | AudioThread |
| 800FB328 |  | u32/ptr | 2 | 1 | .bss (wysoko) | AudioDmaCallback | AudioThread |
| 800FB32C |  | u32/ptr | 1 | 1 | .bss (wysoko) | AudioDmaCallback | AudioThread |
| 800FB330 |  | u32/ptr | 1 | 1 | .bss (wysoko) | AudioDmaCallback | AudioThread |
| 800FB340 |  | adres struktury/tablicy/u32/ptr | 1 | 0 | .bss (wysoko) | 80075D68 |  |
| 800FB348 |  | adres struktury/tablicy | 0 | 0 | .bss (wysoko) |  |  |
| 800FB508 |  | adres struktury/tablicy | 0 | 0 | .bss (wysoko) |  |  |
| 800FB540 |  | adres struktury/tablicy | 0 | 0 | .bss (wysoko) |  |  |
| 800FB578 |  | adres struktury/tablicy | 0 | 0 | .bss (wysoko) |  |  |
| 800FB5D0 |  | f32 | 1 | 1 | .bss (wysoko) | 80076200 | 80076200 |
| 800FB5E0 |  | adres struktury/tablicy | 0 | 0 | .bss (wysoko) |  |  |
| 800FB6E0 |  | adres struktury/tablicy | 0 | 0 | .bss (wysoko) |  |  |
| 800FB7E0 |  | s8/adres struktury/tablicy | 0 | 1 | .bss (wysoko) |  | 800777E0 |
| 800FB800 |  | s8/adres struktury/tablicy | 0 | 1 | .bss (wysoko) |  | 800777E0 |
| 800FB820 |  | adres struktury/tablicy | 0 | 0 | .bss (wysoko) |  |  |
| 800FB828 |  | adres struktury/tablicy | 0 | 0 | .bss (wysoko) |  |  |
| 800FB840 |  | u32/ptr | 0 | 1 | .bss (wysoko) |  | osInitialize |
| 800FB850 |  | adres struktury/tablicy | 0 | 0 | .bss (wysoko) |  |  |
| 800FC850 |  | adres struktury/tablicy/u32/ptr | 0 | 1 | .bss (wysoko) |  | 8007C8B0 |
| 800FC854 |  | s8 | 0 | 1 | .bss (wysoko) |  | 8007C8B0 |
| 800FC855 |  | s8 | 0 | 1 | .bss (wysoko) |  | 8007C8B0 |
| 800FC856 |  | s8/u8 | 1 | 1 | .bss (wysoko) | 8007C8B0 | 8007C8B0 |
| 800FC858 |  | s8/u8 | 1 | 1 | .bss (wysoko) | 8007C8B0 | 8007C8B0 |
| 800FC859 |  | s8 | 0 | 1 | .bss (wysoko) |  | 8007C8B0 |
| 800FC85C |  | u32/ptr | 0 | 1 | .bss (wysoko) |  | 8007C8B0 |
| 800FC8C4 |  | u32/ptr | 5 | 1 | .bss (wysoko) | __osDispatchThread, 8007C4A4 | 8007C8B0 |
| 800FC8D0 |  | adres struktury/tablicy | 0 | 0 | .bss (wysoko) |  |  |
| 800FC910 |  | adres struktury/tablicy/u32/ptr | 0 | 1 | .bss (wysoko) |  | 8007DA20 |
| 800FC914 |  | s8 | 0 | 1 | .bss (wysoko) |  | 8007DA20 |
| 800FC915 |  | s8 | 0 | 1 | .bss (wysoko) |  | 8007DA20 |
| 800FC916 |  | s8 | 0 | 1 | .bss (wysoko) |  | 8007DA20 |
| 800FC917 |  | s8 | 0 | 1 | .bss (wysoko) |  | 8007DA20 |
| 800FC918 |  | s8 | 0 | 1 | .bss (wysoko) |  | 8007DA20 |
| 800FC919 |  | s8 | 0 | 1 | .bss (wysoko) |  | 8007DA20 |
| 800FC91C |  | u32/ptr | 1 | 1 | .bss (wysoko) | 8007DA20 | 8007DA20 |
| 800FC990 |  | adres struktury/tablicy | 0 | 0 | .bss (wysoko) |  |  |
| 800FCA10 |  | adres struktury/tablicy/u32/ptr | 0 | 3 | .bss (wysoko) |  | osContStartReadData, 80078ADC, 80080118 |
| 800FCA4C |  | u32/ptr | 0 | 3 | .bss (wysoko) |  | osContStartReadData, 80078ADC, 80080118 |
| 800FCA50 |  | s8/u8 | 1 | 8 | .bss (wysoko) | osContStartReadData | 80077390, 800774F8, 80077A70, osContStartReadData, 8007FAA0 |
| 800FCA51 |  | u8/s8 | 17 | 3 | .bss (wysoko) | osContGetReadData, 80078ADC, 80080048, 80080118, 800808E0 | 8007FAA0, osContInit |
| 800FCA78 |  | adres struktury/tablicy | 0 | 0 | .bss (wysoko) |  |  |
| 800FCA90 |  | adres struktury/tablicy | 0 | 0 | .bss (wysoko) |  |  |
| 800FCAC0 |  | u32/ptr | 2 | 3 | .bss (wysoko) | 800844E8, osGetTime | __osTimerServicesInit, 800844E8 |
| 800FCAC4 |  | u32/ptr | 2 | 3 | .bss (wysoko) | 800844E8, osGetTime | __osTimerServicesInit, 800844E8 |
| 800FCAC8 |  | u32/ptr | 3 | 2 | .bss (wysoko) | 800844E8, osGetTime | __osTimerServicesInit, 800844E8 |
| 800FCACC |  | u32/ptr | 1 | 2 | .bss (wysoko) | 800844E8 | __osTimerServicesInit, 800844E8 |
| 800FCAD0 |  | u32/ptr | 2 | 3 | .bss (wysoko) | __osTimerInterrupt, __osSetTimerIntr | __osTimerInterrupt, __osSetTimerIntr |
| 800FCAE0 |  | adres struktury/tablicy/u32/ptr | 0 | 3 | .bss (wysoko) |  | 80077C8C, 80080A80, 800853B4 |
| 800FCB1C |  | u32/ptr | 0 | 3 | .bss (wysoko) |  | 80077C8C, 80080A80, 800853B4 |
| 800FCB20 |  | adres struktury/tablicy | 0 | 0 | .bss (wysoko) |  |  |
| 800FCCD0 |  | adres struktury/tablicy | 0 | 0 | .bss (wysoko) |  |  |
| 800FCE80 |  | adres struktury/tablicy | 0 | 0 | .bss (wysoko) |  |  |
| 800FDE80 |  | adres struktury/tablicy | 0 | 0 | .bss (wysoko) |  |  |
| 800FDE98 |  | adres struktury/tablicy | 0 | 0 | .bss (wysoko) |  |  |
| 800FDEB0 |  | s16/adres struktury/tablicy | 0 | 1 | .bss (wysoko) |  | osCreateViManager |
| 800FDEB2 |  | s8 | 0 | 1 | .bss (wysoko) |  | osCreateViManager |
| 800FDEB4 |  | u32/ptr | 0 | 1 | .bss (wysoko) |  | osCreateViManager |
| 800FDEC8 |  | s16/adres struktury/tablicy | 0 | 1 | .bss (wysoko) |  | osCreateViManager |
| 800FDECA |  | s8 | 0 | 1 | .bss (wysoko) |  | osCreateViManager |
| 800FDECC |  | u32/ptr | 0 | 1 | .bss (wysoko) |  | osCreateViManager |
| 800FDEE0 |  | s16/u16 | 1 | 4 | .bss (wysoko) | 800844E8 | 800844E8 |
| 800FDEF0 |  | adres struktury/tablicy | 0 | 0 | .bss (wysoko) |  |  |
| 800FE0A0 |  | adres struktury/tablicy | 0 | 0 | .bss (wysoko) |  |  |
| 800FF0A0 |  | adres struktury/tablicy | 0 | 0 | .bss (wysoko) |  |  |
| 800FF0B8 |  | adres struktury/tablicy | 0 | 0 | .bss (wysoko) |  |  |
| 800FF0C0 |  | adres struktury/tablicy | 0 | 0 | .bss (wysoko) |  |  |
| 800FF0C8 |  | adres struktury/tablicy | 0 | 0 | .bss (wysoko) |  |  |
| 800FF0E0 |  | adres struktury/tablicy | 0 | 0 | .bss (wysoko) |  |  |
| 8014A500 |  | adres struktury/tablicy | 0 | 0 | .bss (wysoko) |  |  |
| 803B5000 |  | adres struktury/tablicy | 0 | 0 | .bss (wysoko) |  |  |
| 803DA800 |  | adres struktury/tablicy | 0 | 0 | .bss (wysoko) |  |  |
| 80710 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| A0000000 |  | u32/ptr | 3 | 2 | .bss (wysoko) | osSpTaskLoad, 8007FD10, 80084FB0 | 80086B90, 80087CC0 |
| A4040000 |  | u32/ptr | 0 | 1 | .bss (wysoko) |  | __osSpRawStartDma |
| A4040004 |  | u32/ptr | 0 | 1 | .bss (wysoko) |  | __osSpRawStartDma |
| A4040008 |  | u32/ptr | 0 | 1 | .bss (wysoko) |  | __osSpRawStartDma |
| A404000C |  | u32/ptr | 0 | 1 | .bss (wysoko) |  | __osSpRawStartDma |
| A4040010 |  | u32/ptr | 4 | 2 | .bss (wysoko) | 8007B770, 8007D830, __osSpGetStatus, 8007D8F0 | 8007B770, 8007D930 |
| A4080000 |  | u32/ptr | 0 | 1 | .bss (wysoko) |  | 8007D8F0 |
| A4100000 |  | u32/ptr | 0 | 1 | .bss (wysoko) |  | osDpSetNextBuffer |
| A4100004 |  | u32/ptr | 0 | 1 | .bss (wysoko) |  | osDpSetNextBuffer |
| A410000C |  | u32/ptr | 2 | 1 | .bss (wysoko) | osDpSetNextBuffer, 8007D9F0 | osDpSetNextBuffer |
| A4300000 |  | u32/ptr | 0 | 1 | .bss (wysoko) |  | 8007B770 |
| A4300008 |  | u32/ptr | 1 | 0 | .bss (wysoko) | 8007B770 |  |
| A430000C |  | u32/ptr/adres struktury/tablicy | 3 | 1 | .bss (wysoko) | osSetIntMask, 8007B4F0, __osEnqueueAndYield | osSetIntMask |
| A4400000 |  | u32/ptr | 0 | 2 | .bss (wysoko) |  | __osViInit, __osViSwapContext |
| A4400004 |  | u32/ptr | 0 | 1 | .bss (wysoko) |  | __osViSwapContext |
| A4400008 |  | u32/ptr | 0 | 1 | .bss (wysoko) |  | __osViSwapContext |
| A440000C |  | u32/ptr | 0 | 1 | .bss (wysoko) |  | __osViSwapContext |
| A4400010 |  | u32/ptr | 3 | 1 | .bss (wysoko) | __osViInit, __osViSwapContext | 8007B770 |
| A4400014 |  | u32/ptr | 0 | 1 | .bss (wysoko) |  | __osViSwapContext |
| A4400018 |  | u32/ptr | 0 | 1 | .bss (wysoko) |  | __osViSwapContext |
| A440001C |  | u32/ptr | 0 | 1 | .bss (wysoko) |  | __osViSwapContext |
| A4400020 |  | u32/ptr | 0 | 1 | .bss (wysoko) |  | __osViSwapContext |
| A4400024 |  | u32/ptr | 0 | 1 | .bss (wysoko) |  | __osViSwapContext |
| A4400028 |  | u32/ptr | 0 | 1 | .bss (wysoko) |  | __osViSwapContext |
| A440002C |  | u32/ptr | 0 | 1 | .bss (wysoko) |  | __osViSwapContext |
| A4400030 |  | u32/ptr | 0 | 1 | .bss (wysoko) |  | __osViSwapContext |
| A4400034 |  | u32/ptr | 0 | 1 | .bss (wysoko) |  | __osViSwapContext |
| A4500000 |  | u32/ptr | 0 | 1 | .bss (wysoko) |  | osAiSetNextBuffer |
| A4500004 |  | u32/ptr | 1 | 1 | .bss (wysoko) | osAiGetLength | osAiSetNextBuffer |
| A4500008 |  | u32/ptr | 0 | 1 | .bss (wysoko) |  | osAiSetFrequency |
| A450000C |  | u32/ptr | 1 | 1 | .bss (wysoko) | __osAiDeviceBusy | 8007B770 |
| A4500010 |  | u32/ptr | 0 | 1 | .bss (wysoko) |  | osAiSetFrequency |
| A4500014 |  | u32/ptr | 0 | 1 | .bss (wysoko) |  | osAiSetFrequency |
| A4600000 |  | u32/ptr | 0 | 2 | .bss (wysoko) |  | 8007C680, osPiRawStartDma |
| A4600004 |  | u32/ptr | 0 | 2 | .bss (wysoko) |  | 8007C680, osPiRawStartDma |
| A4600008 |  | u32/ptr | 0 | 2 | .bss (wysoko) |  | 8007C680, osPiRawStartDma |
| A460000C |  | u32/ptr | 0 | 2 | .bss (wysoko) |  | 8007C680, osPiRawStartDma |
| A4600010 |  | u32/ptr | 21 | 6 | .bss (wysoko) | __osDispatchThread, 8007C4A4, 8007C680, 8007FD60, osPiRawStartDma | 8007B770, __osDispatchThread, 8007C4A4, __osDevMgrMain |
| A4600014 |  | u32/ptr | 0 | 1 | .bss (wysoko) |  | 8007C680 |
| A4600018 |  | u32/ptr | 0 | 1 | .bss (wysoko) |  | 8007C680 |
| A460001C |  | u32/ptr | 0 | 1 | .bss (wysoko) |  | 8007C680 |
| A4600020 |  | u32/ptr | 0 | 1 | .bss (wysoko) |  | 8007C680 |
| A4600024 |  | u32/ptr | 0 | 2 | .bss (wysoko) |  | 8007C680, 8007C8B0 |
| A4600028 |  | u32/ptr | 0 | 2 | .bss (wysoko) |  | 8007C680, 8007C8B0 |
| A460002C |  | u32/ptr | 0 | 2 | .bss (wysoko) |  | 8007C680, 8007C8B0 |
| A4600030 |  | u32/ptr | 0 | 2 | .bss (wysoko) |  | 8007C680, 8007C8B0 |
| A4800000 |  | u32/ptr | 0 | 1 | .bss (wysoko) |  | __osSiRawStartDma |
| A4800004 |  | u32/ptr | 0 | 1 | .bss (wysoko) |  | __osSiRawStartDma |
| A4800010 |  | u32/ptr | 0 | 1 | .bss (wysoko) |  | __osSiRawStartDma |
| A4800018 |  | u32/ptr | 1 | 1 | .bss (wysoko) | 8007FBC0 | 8007B770 |
| A5000508 |  | u32/ptr | 2 | 0 | .bss (wysoko) | __osDispatchThread |  |
| A5000510 |  | u32/ptr | 1 | 3 | .bss (wysoko) | __osDispatchThread | __osDispatchThread, 8007C4A4 |
| AB6E0 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| AB6F8 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| AB710 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| AB728 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| ABD10 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| ABD28 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| ABD40 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| ABD60 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| ABD78 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| AC7E8 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| AC808 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| AC828 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| AC9E8 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| ACDA0 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| ACDB8 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| ACDD0 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| ACF70 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| ACF88 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| ACFA0 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| AD070 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| AD0B0 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| AD0F8 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| AD110 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| AD130 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| AD148 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| AD168 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| AD6B0 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| AD6C8 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| AD830 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| B0099300 |  | adres struktury/tablicy | 0 | 0 | .bss (wysoko) |  |  |
| B0099550 |  | adres struktury/tablicy | 0 | 0 | .bss (wysoko) |  |  |
| B03ADAA0 |  | adres struktury/tablicy | 0 | 0 | .bss (wysoko) |  |  |
| B03B4DC0 |  | adres struktury/tablicy | 0 | 0 | .bss (wysoko) |  |  |
| B03B9660 |  | adres struktury/tablicy | 0 | 0 | .bss (wysoko) |  |  |
| B03BBCD0 |  | adres struktury/tablicy | 0 | 0 | .bss (wysoko) |  |  |
| B03C0220 |  | adres struktury/tablicy | 0 | 0 | .bss (wysoko) |  |  |
| B03C1CF0 |  | adres struktury/tablicy | 0 | 0 | .bss (wysoko) |  |  |
| B03C8380 |  | adres struktury/tablicy | 0 | 0 | .bss (wysoko) |  |  |
| B03C9000 |  | adres struktury/tablicy | 0 | 0 | .bss (wysoko) |  |  |
| B03C9580 |  | adres struktury/tablicy | 0 | 0 | .bss (wysoko) |  |  |
| B03C9A30 |  | adres struktury/tablicy | 0 | 0 | .bss (wysoko) |  |  |
| B03CDF10 |  | adres struktury/tablicy | 0 | 0 | .bss (wysoko) |  |  |
| C4640 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| C5EA8 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| C5EF0 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| C5F20 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| C60C0 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| C9790 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| C9870 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| CDEA0 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| F0F60 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| FF500 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| osDevMgrMain |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_8001ACAC | CamHandler_A | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_8001AF88 | CamHandler_Fixed | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_8001B084 | CamHandler_Chase | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_8001B478 | CamHandler_B | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_8001B7C4 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_8001B968 | CamHandler_Wrap | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_8001B9B4 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_8001BC94 | CamHandler_C | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_8001BE9C | CamHandler_D | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_8001C130 | CamHandler_E | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_8001FF04 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_8002033C | ShipBehavior_A | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_80020C40 | ShipBehavior_B | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_80020F30 | ShipBehavior_C | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_80027B20 | ShipBehavior_D | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_80027FA0 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_8002824C |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_800283EC |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_8003833C |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_80038A74 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_80038AD8 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_800396B4 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_80039A18 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_8003A220 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_8003A2F4 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_8003A3F8 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_8003A7C8 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_8003AD60 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_8003AFC8 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_8003B23C |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_8003BC14 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_8003BF30 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_8003C168 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_8003C7B8 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_8003CBA0 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_8003CF94 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_8003D8D8 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_8003DB88 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_8003DD00 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_8003DE8C |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_8003E2D4 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_8003E564 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_8003EB8C |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_8003ED14 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_8003FDF8 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_8003FE70 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_80041B90 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_80049950 | PadReadThread | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_800499B4 | RumbleThread | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_8004A1EC | GameThread | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_80065C38 | BootThread | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_80065DC0 | SchedulerThread | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_80073F90 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_80075A24 | AudioDmaCallback | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_80075C28 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_80075F60 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_8007B4F0 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_8007C680 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_8007D094 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_8007DBB0 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_80081480 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_800814B4 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_80081540 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_80081570 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_80081650 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_80081680 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_80081954 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_80081F4C |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_80082B38 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_80082D94 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_80082DAC |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_800830F0 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_800831DC |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_800844E8 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_80086C70 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_80086E44 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| nc_8008731C |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| bl_80000560 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| bl_800006B8 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| bl_80000718 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| bl_800007A8 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| bl_800007F8 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| bl_80000848 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| bl_800008C0 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| bl_80000920 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| bl_80000970 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| bl_800009C8 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| bl_800009F0 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| bl_80000A10 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| bl_80000AA0 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| bl_80000C28 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| bl_80000C48 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| bl_80000C68 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| bl_80001158 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| bl_800011E0 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| bl_80001278 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| bl_800012B8 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| bl_800013A0 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| bl_800013F8 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| bl_80001580 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| bl_80001738 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| bl_80001770 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| bl_80001798 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| bl_80001AB0 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| bl_80001AD0 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| bl_80001B28 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| bl_80001BA0 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| bl_80001BB8 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| bl_80001BD0 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| bl_80001BF8 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| bl_80001C60 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| bl_80001CC8 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| bl_80001ED8 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| bl_80001F00 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| bl_80001F40 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| bl_80001F90 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| bl_80002008 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| bl_80002028 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| bl_80002478 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| bl_80002540 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| bl_80002588 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| bl_800027F8 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| bl_80002818 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| bl_80003098 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| bl_80003108 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| bl_80003160 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| bl_80003190 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| bl_80003370 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| bl_80003448 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| bl_800034C0 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| bl_800034E8 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| bl_80003620 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| bl_80003658 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| bl_80003688 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| bl_800036F0 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| bl_80003730 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| bl_800038B8 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| bl_80003BB8 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| bl_80003C70 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| bl_80003D00 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| bl_80003F70 |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
| bl_800046E0 |  | u32/ptr | 1 | 0 | ? | 8007B4F0 |  |
| bl_80004710 |  | u32/ptr | 1 | 0 | ? | 8007CC80 |  |
| bl_80004754 |  | u32/ptr | 1 | 0 | ? | 8007DC30 |  |
| bl_80004900 |  | u32/ptr | 1 | 0 | ? | 80081F4C |  |
| bl_80004950 |  | u32/ptr | 1 | 0 | ? | 80082B38 |  |
| bl_80004980 |  | u32/ptr | 1 | 0 | ? | 800830F0 |  |
| bl_800049C0 |  | u32/ptr | 1 | 0 | ? | 80083750 |  |
| bl_800049E0 |  | u32/ptr | 1 | 0 | ? | __osDevMgrMain |  |
| PiRawStartDma |  | adres struktury/tablicy | 0 | 0 | ? |  |  |
