# Funkcje (wszystkie 978)

Legenda pewności opisu: **V** = przeczytane w kodzie, **I** = wywnioskowane (napisy/graf wywołań/zmienne), brak = tylko dane automatyczne.
"parametry" = ile z a0..a3 funkcja faktycznie czyta, "zwraca" = czy zapisuje v0 przed powrotem i wołający go używają.


## audio.c (80008C50) – Start audio: sterta audio + konfiguracja syntezatora, DMA audio

| adres | nazwa | instr | par. | zw. | woła | wołana z | zmienne (R/W) | opis |
|---|---|---|---|---|---|---|---|---|
| 80008C50 | AudioInit | 86 | 0 | - | 80008DA8, 8000915C, 800733C8, HeapAlloc, osCreateMesgQueue | 800661D4 | g_heapMain:r, 800987D8:rw, 80098730:rw | [V] Alokuje sterty audio (HeapAlloc "audio.c" l.0x77/0x7D), kopiuje dane dźwięku z ROM (DMA), konfiguruje syntezator: 22050 Hz (0x5622), 0x14 głosów, bufor 0x1000; woła func_800733C8. |
| 80008DA8 |  | 45 | 3 | - | osInvalDCache, osPiStartDma, osRecvMesg | AudioInit, 8000915C |  |  |
| 80008E5C |  | 74 | 0 | T | 80008FE4, 80009128, 8001CFAC, 80073718 | RaceInit, 80056EB4, 80056FE4, 80057114… | 80089F90:rw, 80089FBC:rw, 80098714:w, 800C5B90:w |  |
| 80008F84 |  | 15 | 0 | T | 80073A20 | StartRace, 80056EB4, 80056FE4, 80057114… | 80089F90:rw |  |
| 80008FC0 |  | 9 | 1 | - | 800736EC | 80009008, 800090C0, 80054660, 80054720… |  |  |
| 80008FE4 |  | 9 | 1 | - | 800736EC | 80008E5C, 80009008, 800090C0, 80054660… |  |  |
| 80009008 |  | 46 | 0 | T | 80008FC0, 80008FE4 | StartRace, 8006C678, 8006CC4C, 8006E1B0 | 80089F90:rw, 800C5B94:r, 800C5B98:r |  |
| 800090C0 |  | 26 | 0 | T | 80008FC0, 80008FE4 | 8006DF6C | 80089F90:rw, 800C5B94:r |  |
| 80009128 |  | 13 | 1 | T |  | 80008E5C | 80098710:r | funkcja liściowa |
| 8000915C |  | 221 | 0 | - | 80008DA8, HeapAlloc | AudioInit | g_heapMain:r, 80098734:rw, 80098738:rw, 8009873C:rw, 80098740:rw, 80098744:rw | używa napisów: 'audio.c' |

## gfx.c (800094D0) – Inicjalizacja grafiki (bufory DL, kolejki)

| adres | nazwa | instr | par. | zw. | woła | wołana z | zmienne (R/W) | opis |
|---|---|---|---|---|---|---|---|---|
| 800094D0 |  | 82 | 0 | - | 8000973C, 80066130, HeapAlloc | 800661D4 | g_heapMain:r, g_gfxSeg1:w | używa napisów: 'gfx.c' |
| 80009618 |  | 73 | 1 | T | osGetTime, osSendMesg | GameThread | 80089FC8:rw, 800CE6C4:r, 800CBB80:w, 800CBB84:w, 800993E0:rw |  |
| 8000973C |  | 349 | 2 | - | 80035498, osWritebackDCache | 800094D0 |  | zawiera switch (tablica skoków) |
| 80009CB0 |  | 9 | 1 | T |  | TimDecode, TimDecompress, StreamRead, WadOpen… |  | mała funkcja liściowa |
| 80009CD4 |  | 5 | 1 | T |  | TimDecode, WadOpen, WadOpen2 |  | mała funkcja liściowa |
| 80009CE8 |  | 7 | 1 | T |  | TimDecode |  | mała funkcja liściowa |
| 80009D04 |  | 91 | 1f | - | 80076860 | 80009E70 | 80000598:r, 800005A0:r | liczy na floatach |

## Scene.c (80009E70) – Ładowanie scen/obiektów (LoadPrm), listy obiektów

| adres | nazwa | instr | par. | zw. | woła | wołana z | zmienne (R/W) | opis |
|---|---|---|---|---|---|---|---|---|
| 80009E70 |  | 378 | 3 | - | 80009D04, 8000A4A8, 8000AAC4, 8000AC00, 8000AD94, 8000ADD0, 8000EB18, 8000EE90… | ReadValue, 8000A47C | g_heapMain:r, g_trackIndex:r | używa napisów: 'scene.c:LoadPrm: File %s not' / 'Scene.c' / 'scene.c:LoadPrm(): Failed to'; zawiera switch (tablica skoków) |
| 8000A458 | ReadValue | 9 | 2 | - | 80009E70 | TrackLoadChunks, 80012374, RaceInit, 800379D8… |  | [I] Odczyt i dekodowanie kolejnego elementu z uchwytu pliku. |
| 8000A47C |  | 11 | 2 | T | 80009E70 | 80012374 |  |  |
| 8000A4A8 |  | 58 | 1 | T | HeapAlloc | 80009E70, 8000A694 | g_heapMain:r | używa napisów: 'Scene.c' |
| 8000A590 |  | 65 | 3 | T | 8000AC00, 8000ADD0, HeapAlloc | 8000A694 | g_heapMain:r | używa napisów: 'Scene.c' |
| 8000A694 |  | 124 | 2 | T | 8000A4A8, 8000A590, HeapAlloc |  | g_heapMain:r | używa napisów: 'Scene.c'; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 8000A884 |  | 118 | 1 | T | HeapAlloc | 80012374, 800379D8, 80046068 | g_heapMain:r | używa napisów: 'Scene.c' |
| 8000AA5C |  | 26 | 4 | T |  | 8000ADD0, DrawObjectLists, BuildTrackDL, 80064B48… |  | funkcja liściowa |
| 8000AAC4 |  | 79 | 2 | T | 8000D9F0, 8000DAA4 | 80009E70 | 8008A972:r |  |
| 8000AC00 |  | 101 | 4 | - | 8000D9F0, 8000DAA4, HeapAlloc | 80009E70, 8000A590 | g_heapMain:r, 8008A972:r | używa napisów: 'Scene.c' |
| 8000AD94 |  | 15 | 3 | T |  | 80009E70, 8000ADD0 |  | funkcja liściowa |
| 8000ADD0 |  | 2824 | 4 | - | 8000AA5C, 8000AD94, 8000D9F0, 8000DAA4, 8000DB98, 8000DD5C, ErrorHang, HeapAlloc… | 80009E70, 8000A590 | g_heapMain:r, 80089FD0:rw, g_trackIndex:r, 800AA060:r | używa napisów: 'Scene.c' / 'Scene.c' / 'vCount'; zawiera switch (tablica skoków); rozbudowana logika warunkowa |
| 8000D9F0 |  | 45 | 2 | T |  | 8000AAC4, 8000AC00, 8000ADD0 |  | funkcja liściowa; zawiera switch (tablica skoków) |
| 8000DAA4 |  | 61 | 1 | T | Fatal, Sprintf | 8000AAC4, 8000AC00, 8000ADD0, 8000DB98… |  | zawiera switch (tablica skoków) |
| 8000DB98 |  | 113 | 2 | T | 8000DAA4 | 8000ADD0 |  | zawiera switch (tablica skoków) |
| 8000DD5C |  | 64 | 2 | T | 8000DAA4 | 8000ADD0 |  | zawiera switch (tablica skoków) |
| 8000DE5C |  | 48 | 1f | - | 80076860 | 8000DF1C, 8000E098 | 800009C0:r | liczy na floatach |
| 8000DF1C |  | 95 | 4f | T | 8000DE5C | 8000E098 |  | liczy na floatach |
| 8000E098 |  | 147 | 2 | - | 8000DAA4, 8000DE5C, 8000DF1C | 8000E2E4 | 800009E8:r | liczy na floatach; zawiera switch (tablica skoków) |
| 8000E2E4 |  | 398 | 4 | - | 8000DAA4, 8000E098, HeapAlloc | 8004F3A8, 80063EC0, 8006448C | g_heapMain:r | używa napisów: 'Scene.c'; zawiera switch (tablica skoków) |
| 8000E91C |  | 1 | 0 | - |  |  |  | mała funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |

## mem.c (8000E920) – Alokator sterty (HeapInit/HeapAlloc/HeapFree) i drobne pomocnicze

| adres | nazwa | instr | par. | zw. | woła | wołana z | zmienne (R/W) | opis |
|---|---|---|---|---|---|---|---|---|
| 8000E920 | HeapInit | 13 | 2 | T |  | RaceHeapInit, 8005C6C8, 800661D4 |  | [V] HeapInit(heap,size): zeruje nagłówek sterty, pierwszy blok od (heap+0x2F)&~0xF, magic 0x12345678. |
| 8000E954 | HeapWalk | 15 | 1 | T |  | 8000ADD0, BootThread |  | [I] Przechodzi listę bloków sterty (+0x10) porównując magic/uchwyt. Wołana przy wyjściu z gry i po załadowaniu. |
| 8000E990 | HeapAlloc | 98 | 4 | T | HashFileName | AudioInit, 8000915C, 800094D0, 80009E70… | g_heapA:r, 8008A848:rw | [V] HeapAlloc(heap,size,file,line,flags): alokacja z nagłówkiem 0x20 B (flaga użycia, rozmiar, wskaźnik danych, następny, magic 0x12345678, linia, nazwa pliku). flags!=0 -> alokacja od końca sterty. Zwraca 0 gdy brak miejsca (wołający wtedy woła ErrorHang z nazwą). |
| 8000EB18 |  | 17 | 3 | T |  | 80009E70, HashFileName, 80046068, 80046A18 |  | funkcja liściowa |
| 8000EB5C | HashFileName | 78 | 1 | T | 8000EB18, StrLen | HeapAlloc | 8008A840:rw | [I] Skrót nazwy pliku (strlen + porównanie) dla nagłówka bloku sterty. |
| 8000EC94 | HeapFree | 47 | 2 | T |  | 8000ADD0, 8000F200, TimDecode, TimDecompress… |  | [V] HeapFree(heap,ptr): znajduje blok po wskaźniku danych i scala z sąsiednim wolnym. |

## files.c (8000ED50) – Obsługa plików (nazwy, porównania)

| adres | nazwa | instr | par. | zw. | woła | wołana z | zmienne (R/W) | opis |
|---|---|---|---|---|---|---|---|---|
| 8000ED50 |  | 80 | 0 | T | 8000EF48, HeapAlloc | 800661D4 | 8008A854:r, g_heapMain:r, 8008A850:w, 800999C8:rw | używa napisów: 'files.c' |
| 8000EE90 |  | 18 | 0 | T | 8000EF48 | 80009E70, TimDecompress, 800183B0, LoadTexture… | 800999C8:r |  |
| 8000EED8 |  | 28 | 2 | T | 8000EF48, 80066130 | 80009E70, TimDecompress, 800183B0, LoadTexture… | 800999C8:r |  |
| 8000EF48 |  | 19 | 1 | T |  | 8000ED50, 8000EE90, 8000EED8, WadOpen… | 800999C8:r | funkcja liściowa |
| 8000EF94 |  | 99 | 0 | - |  | WadOpen, WadOpen2 |  | funkcja liściowa |
| 8000F120 | Fatal | 3 | 0 | - |  | 80009E70, 8000DAA4, TimDecode, TimDecompress… |  | [V] Natychmiastowy `break` (wyjątek). |
| 8000F12C | StrCpy | 7 | 2 | T |  | 8000F148, 8000F194, 8005DEB0, 8005EE8C… |  | [V] strcpy: zwraca wskaźnik na koniec. |
| 8000F148 |  | 19 | 1 | T | StrCpy | 80062E1C |  |  |

## Error.c (8000F194) – Obsługa błędów

| adres | nazwa | instr | par. | zw. | woła | wołana z | zmienne (R/W) | opis |
|---|---|---|---|---|---|---|---|---|
| 8000F194 |  | 27 | 1 | T | HeapAlloc, StrCpy, StrLen | 800518DC | g_heapMain:r | używa napisów: 'Error.c' |
| 8000F200 |  | 8 | 0 | - | HeapFree |  |  | brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |

## input.c (8000F220) – Start wątku pada, odczyt kontrolerów

| adres | nazwa | instr | par. | zw. | woła | wołana z | zmienne (R/W) | opis |
|---|---|---|---|---|---|---|---|---|
| 8000F220 | InputInit | 21 | 0 | - | RumbleInit, osCreateMesgQueue, osSetEventMesg | 800661D4 |  | [V] Tworzy kolejkę komunikatów i ustawia zdarzenie SI, wywołuje RumbleInit (func_80049B6C). |
| 8000F274 | ReadPads | 224 | 0 | T | osContGetReadData | PadReadThread | g_contPattern:r, g_pad1Buttons:w | [I] osContGetReadData + zapis przycisków do D_8009BD24 (pad 1) i innych. |
| 8000F5F4 |  | 123 | 0 | - |  | 8005EE8C |  | funkcja liściowa |

## trackload (8000F7E0) – Loader zasobów toru (chunki z WAD: tekstury, sekcje, listy)

| adres | nazwa | instr | par. | zw. | woła | wołana z | zmienne (R/W) | opis |
|---|---|---|---|---|---|---|---|---|
| 8000F7E0 | TrackLoadChunks | 229 | 3 | - | 8004D7F0, 8004DE0C, 8004E434, 8004EC9C, 8004EFA4, ReadValue, RenderListInit, StreamBegin… | RaceInit | g_trackIndex:r, g_multiFlag:r, 8008A970:r, 80096998:w, 8009699C:w | [V] Pętla wczytująca chunki zasobów toru z WAD (jump table po typie 1..7); flaga wieloosobowa D_80096994 zmienia kolejność odczytu elementów (lista 0x4520/0x45B0/0x4598). |

## Init.c (8000FB74) – Strumień danych z WAD, dekompresja (Tim), tekstury, palety

| adres | nazwa | instr | par. | zw. | woła | wołana z | zmienne (R/W) | opis |
|---|---|---|---|---|---|---|---|---|
| 8000FB74 | StreamBegin | 62 | 1 | T | TimDecode | TrackLoadChunks, 80012374, RaceInit, 8002A320… | 8009BED8:r, 8008A970:rw | [I] Przetwarzanie nagłówka bloku danych WAD. |
| 8000FC6C |  | 111 | 1 | T |  | TimDecode, 8004EA38 |  | funkcja liściowa |
| 8000FE28 | TimDecode | 395 | 1 | T | 80009CB0, 80009CD4, 80009CE8, 8000FC6C, 80010454, 80010988, Fatal, HeapAlloc… | StreamBegin, LoadTexture, 80034AE0 | g_heapMain:r | [I] Dekodowanie tekstury Tim: alokacje „texture alloc”, „Palette alloc”, „newTex”. |
| 80010454 |  | 34 | 2 | T |  | TimDecode |  | funkcja liściowa |
| 800104DC | TimDecompress | 142 | 1 | T | 80009CB0, 8000EE90, 8000EED8, 80010EF0, Fatal, HeapAlloc, HeapFree, Sprintf | 80012374, 80048124, 80059444 | g_heapMain:r, 8009BED8:rw, 8008AAB0:rw, 800AA120:rw | [I] Dekompresja pliku Tim („Tim decompress: file %s not found”). |
| 80010714 | StreamRead | 122 | 1 | T | 80009CB0, 80010EF0, 800192F8, Fatal, HeapAlloc, HeapFree | TrackLoadChunks, 80012374, RaceInit, 8002A320… | g_heapMain:r, 8009BED8:rw, 8008AAB0:rw, 800AA770:rw | [I] Czyta kolejne słowo/rekord ze strumienia (uchwyt a0, pozycja +6). |
| 800108FC |  | 35 | 3 | T |  |  |  | funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 80010988 |  | 346 | 0 | - |  | TimDecode |  | funkcja liściowa |
| 80010EF0 |  | 108 | 0 | - |  | TimDecompress, StreamRead |  | funkcja liściowa |

## scenedraw (800110A0) – Rysowanie sceny wyścigu: statki, obiekty, tło, tor

| adres | nazwa | instr | par. | zw. | woła | wołana z | zmienne (R/W) | opis |
|---|---|---|---|---|---|---|---|---|
| 800110A0 | DrawShips | 784 | 4 | - | 80014578, 80014FE4, 800199B0, 80019CE0, 80019E2C, 80019F54, 8001CEC4, RenderListAdd… | RaceRender | g_numPlayers:r, 8008FAEC:r, 800AAE00:rw, 800A0F34:rw, g_dlWrite:r, 800AAE28:rw | [V] Rysowanie statków/obiektów; progi dystansu zależne od liczby graczy. |
| 80011CE0 | DrawBackground | 421 | 3 | - | 800199B0, 80019CE0, 80019E2C, RenderListAdd, RenderListFlush, RenderListReset, VecSet3 | RaceRender | 800A0F34:rw, g_dlWrite:r, 800AAE00:rw, g_numPlayers:r, 80091FFE:r, g_shipArray:r | [I] Listy tła/kamery (czyta liczbę graczy ==1). |
| 80012374 |  | 251 | 4 | - | 8000A47C, 8000A884, ReadValue, RenderListInit, StreamBegin, StreamRead, TimDecompress | RaceStartup | 8008A990:r, 8008AE78:w, 800CBB88:r, 8008A970:r, 8008AE98:w |  |
| 80012760 | LoadTrackObjects | 1597 | 3 | - | 80014054, 80014C30, 8001812C | RaceInit, 8006C678 | g_gameType:r, 800C5B35:r, 8008A974:r, g_ship_p1:r, g_numPlayers:r, g_ship_p2:r | [I] Ładowanie obiektów toru (RaceInit, wersja zależna od liczby graczy). |

## objutil (80014054) – Narzędzia list obiektów i dźwięku

| adres | nazwa | instr | par. | zw. | woła | wołana z | zmienne (R/W) | opis |
|---|---|---|---|---|---|---|---|---|
| 80014054 |  | 329 | 4 | T |  | LoadTrackObjects | g_gameType:r, g_trackIndex:r, g_ship_p1:r, g_numPlayers:r, g_ship_p2:r, g_ship_p3:r | funkcja liściowa; zawiera switch (tablica skoków) |
| 80014578 |  | 40 | 4 | T |  | DrawShips |  | funkcja liściowa |
| 80014618 |  | 11 | 1 | T |  | 800146CC, 80014884 |  | mała funkcja liściowa |
| 80014644 |  | 34 | 3 | T |  | 800146CC, 80014884 |  | funkcja liściowa |
| 800146CC |  | 110 | 1 | - | 80014618, 80014644, HeapAlloc | RaceInit | g_heapMain:r, g_shipArray:r, 8008AAC0:rw, 8008AAC4:w |  |
| 80014884 |  | 235 | 0 | - | 80014618, 80014644, HeapAlloc | RaceInit | g_numPlayers:r, g_ship_p1:r, g_ship_p2:r, 800923F9:r, g_ship_p3:r, g_ship_p4:r |  |
| 80014C30 |  | 11 | 2 | T | 80019350 | LoadTrackObjects, CamHandler_Chase, CamHandler_B, 8001B7C4… |  |  |
| 80014C5C |  | 9 | 1 | T |  | CamHandler_B, 8001C6D8, RaceSetupShips, 8001FF04… |  | mała funkcja liściowa |
| 80014C80 |  | 9 | 1 | T |  | CamHandler_B, 8001C6D8, 8001EE08, RaceSetupShips… |  | mała funkcja liściowa |
| 80014CA4 |  | 37 | 3 | T |  | RaceSetupShips |  | funkcja liściowa |
| 80014D38 | PlaySfx | 23 | 2 | - | 8007386C, 80073B8C | ShipBehavior_A, ShipBehavior_C, 80023838, 800248D8… | g_soundOff:r | [I] PlaySfx(id,obj): jeśli dźwięk włączony (D_800AA088 != 1) i id-1 < 0x47 oraz nie gra już -> uruchamia efekt przez 8007386C. |
| 80014D94 |  | 10 | 1 | T |  | 80019F54 |  | mała funkcja liściowa |
| 80014DBC |  | 14 | 1 | T |  | 80019F54 |  | funkcja liściowa |
| 80014DF4 |  | 124 | 3 | T |  | 80014FE4, 80067F2C, 80068768, 80068E1C… |  | funkcja liściowa |
| 80014FE4 |  | 12 | 2 | T | 80014DF4 | DrawShips, 8001ECBC, 8004F0C8 |  |  |
| 80015014 |  | 3 | 0 | - |  | 8006EF48 |  | mała funkcja liściowa |

## Track.c (80015020) – Wczytanie toru: wierzchołki, ściany, sekcje, lista widoczności

| adres | nazwa | instr | par. | zw. | woła | wołana z | zmienne (R/W) | opis |
|---|---|---|---|---|---|---|---|---|
| 80015020 |  | 39 | 0 | T | Fatal | 80016340 | 8008A98C:r | używa napisów: 'Convert track with track10' |
| 800150BC |  | 48 | 0 | T |  | 80016340 | 8008A98C:r | funkcja liściowa |
| 8001517C |  | 301 | 1 | - | 80019F90 | 80015CA0 | 8008A98C:r |  |
| 80015630 |  | 25 | 0 | T | 80019780 | 80015CA0 | 8008A98C:r |  |
| 80015694 |  | 234 | 2 | - |  | 80015CA0 | 8008A98C:r | funkcja liściowa |
| 80015A3C |  | 118 | 2 | T | 800162E4 | 80015CA0 | 8008A98C:r |  |
| 80015C14 |  | 35 | 0 | T |  | 80015CA0 | 8008A98C:r | funkcja liściowa |
| 80015CA0 |  | 297 | 1 | - | 8001517C, 80015630, 80015694, 80015A3C, 80015C14, 800192F8, 8004F63C, Fatal… | RaceInit | g_heapMain:r, 8008A98C:r, 800AAE78:rw, 800AAE58:rw, 800CBAF0:r | używa napisów: 'Track.c' / 'Track.c:InitVertices: Failed' / 'Track.c' |
| 80016144 |  | 104 | 1 | T | 800192F8, Fatal, HeapAlloc | RaceInit | g_heapMain:r, 8008A98C:r | używa napisów: 'Track.c' / 'Track.c:InitFaces: Failed to' / 'Track.c:InitFaces: Failed to' |
| 800162E4 |  | 23 | 2 | T |  | 80015A3C |  | funkcja liściowa |
| 80016340 |  | 96 | 1 | - | 80015020, 800150BC, 800192F8, Fatal, HeapAlloc | RaceInit | g_heapMain:r, 8008A98C:r | używa napisów: 'Track.c' / 'Track.c:InitSections: Failed' |
| 800164C0 |  | 52 | 0 | - | HeapAlloc | RaceInit | g_heapMain:r, 800AAE70:rw, 800AAE60:w | używa napisów: 'Track.c' |
| 80016590 |  | 100 | 1 | - | 800192F8, Fatal, HeapAlloc | RaceInit | g_heapMain:r, 8008A98C:r | używa napisów: 'Track.c' / 'Track.c:InitViewList: Failed' / 'track.c::InitViewList():prob' |
| 80016720 |  | 17 | 1 | T |  | 8001A560 | 8008A98C:r | funkcja liściowa |
| 80016764 | DrawObjectLists | 436 | 3 | - | 8000AA5C, 80019CE0, 80019E2C, RenderListAddNode, VecSet3 | DrawTrackForPlayer | 8008A98C:r, g_skyDlWrite:rw, 800A0F34:rw, g_dlWrite:r, 800AAE58:r, 8008AEA4:r | [V] Pętle list obiektów toru (nieużywane na starcie Kues Bridge w 1P). |
| 80016E34 | BuildTrackDL | 587 | 4 | - | 8000AA5C, 80019CE0, 80019E2C, RenderListAddNode, VecSet3 | DrawTrackForPlayer | g_numPlayers:r, g_skyDlWrite:rw, 8008A98C:r, 800A0F34:rw, g_dlWrite:r, 800AAE58:r | [V] Buduje listę rysowania toru (a2=liczba sekcji, a3=LOD). |
| 80017760 | DrawTrackForPlayer | 561 | 3 | - | 80018024, 80028A10, BuildTrackDL, DrawObjectLists, RenderListReset | RaceRender | 800AA010:r, g_ship_p1:r, 800AA014:r, g_ship_p2:r, 800AA018:r, g_ship_p3:r | [V] Rysuje sekcje toru dla jednego gracza; liczba sekcji s0 zależy od liczby graczy (1P 22/20, 2P 18, 3P 14, 4P 10). |
| 80018024 |  | 66 | 2 | T |  | DrawTrackForPlayer, RaceRender, 80063EC0, 8006448C… |  | funkcja liściowa |
| 8001812C |  | 161 | 4f | T |  | LoadTrackObjects, 8001DB1C, RaceSetupShips, ShipBehavior_C… | 8008A98C:r, 80000EA4:r, 80000EA8:r, 80000EB0:r, 80000EB8:r, 80000EC0:r | funkcja liściowa; liczy na floatach |

## Initrace.c (800183B0) – Inicjalizacja checkpointów i wyścigu

| adres | nazwa | instr | par. | zw. | woła | wołana z | zmienne (R/W) | opis |
|---|---|---|---|---|---|---|---|---|
| 800183B0 |  | 195 | 2 | - | 8000EE90, 8000EED8, Fatal, HeapAlloc, HeapFree, Sprintf | RaceInit | 800AA028:w, g_trackIndex:r, g_heapMain:r | używa napisów: 'Initrace.c' / 'initrace.c : InitCheckPoints' / 'initrace.c:InitCheckPoints()' |
| 800186BC |  | 113 | 4 | - | 8001F33C | RaceInit | 8009BC88:rw, 800A5E34:w |  |
| 80018880 |  | 132 | 2 | - | CamInit | 8006E880 | g_ship_p1:r, g_cam_handler_p1:w, g_ship_p2:r, g_cam_handler_p2:w, g_ship_p3:r, g_cam_handler_p3:w |  |
| 80018A90 |  | 24 | 1 | - |  | 8006E880 |  | funkcja liściowa |
| 80018AF0 |  | 12 | 4 | T |  | RaceInit |  | mała funkcja liściowa |
| 80018B20 |  | 316 | 0 | - |  | RaceInit |  | funkcja liściowa |

## Wadfile.c (80019010) – Dostęp do plików w WAD (ROM), układ pliku

| adres | nazwa | instr | par. | zw. | woła | wołana z | zmienne (R/W) | opis |
|---|---|---|---|---|---|---|---|---|
| 80019010 | WadOpen | 82 | 1 | T | 80009CB0, 80009CD4, 8000EF48, 8000EF94, HeapAlloc | RaceInit, 80043BA0, 8004D76C, TrackFx_LoadAnimTex… | g_heapMain:r | [I] Otwiera plik WAD po numerze (DMA z ROM). |
| 80019158 | WadOpen2 | 82 | 1 | T | 80009CB0, 80009CD4, 8000EF48, 8000EF94, HeapAlloc | RaceStartup, RaceInit, 800379D8, 800598A0… | g_heapMain:r | [I] Wariant otwarcia pliku WAD. |
| 800192A0 |  | 11 | 1 | T | HeapFree | RaceInit, 800379D8, 800598A0, 8005AC14… | g_heapMain:r |  |
| 800192CC | WadClose | 11 | 1 | T | HeapFree | RaceInit, 80043BA0, 8004D76C, TrackFx_LoadAnimTex… | g_heapMain:r | [I] Zamknięcie uchwytu pliku. |
| 800192F8 |  | 22 | 0 | - |  | 80009E70, StreamRead, 80015CA0, 80016144… |  | funkcja liściowa |
| 80019350 |  | 94 | 2 | T | 800194C8 | 80014C30 |  |  |
| 800194C8 |  | 10 | 0 | - |  | 80019350 |  | mała funkcja liściowa |
| 800194F0 |  | 164 | 3 | T |  | 80019CE0 |  | funkcja liściowa |

## Skeleton.c+mathlib (80019780) – Szkielety obiektów + podstawowa biblioteka wektorów/macierzy

| adres | nazwa | instr | par. | zw. | woła | wołana z | zmienne (R/W) | opis |
|---|---|---|---|---|---|---|---|---|
| 80019780 |  | 34 | 0 | T | HeapAlloc | 80015630, 8005AC14 | g_heapMain:r | używa napisów: 'Skeleton.c' |
| 80019808 | VecSet3 | 6 | 4 | T |  | DrawShips, DrawBackground, DrawObjectLists, BuildTrackDL… |  | [V] VecSet3(v,x,y,z): zapisuje 3 floaty/wartości do +0x14/+0x18/+0x1C i ustawia flagę +0x40=1. |
| 80019820 |  | 100 | 4 | T |  | CamHandler_A, CamHandler_Chase, CamHandler_B, 8001B7C4… |  | funkcja liściowa |
| 800199B0 |  | 101 | 4 | T |  | DrawShips, DrawBackground, 80023FEC, 800286D0… |  | funkcja liściowa |
| 80019B44 |  | 103 | 4 | T |  | CamHandler_Fixed, CamHandler_C |  | funkcja liściowa |
| 80019CE0 |  | 83 | 1 | T | 800194F0, 80019CE0 | DrawShips, DrawBackground, DrawObjectLists, BuildTrackDL… |  |  |
| 80019E2C |  | 74 | 2 | T |  | DrawShips, DrawBackground, DrawObjectLists, BuildTrackDL… |  | funkcja liściowa |
| 80019F54 |  | 15 | 0 | - | 80014D94, 80014DBC, 80019CE0 | DrawShips, 8001ECBC, 8004F0C8 |  |  |
| 80019F90 |  | 38 | 1 | T |  | 8001517C, 8001A028, 8001A560, CamHandler_Chase… |  | funkcja liściowa |

## Radscn.c (8001A028) – Promienie/widoczność obiektów w sekcjach

| adres | nazwa | instr | par. | zw. | woła | wołana z | zmienne (R/W) | opis |
|---|---|---|---|---|---|---|---|---|
| 8001A028 |  | 334 | 2 | - | 80019F90, Fatal, HeapAlloc, HeapFree |  | g_heapMain:r | używa napisów: 'Radius.c:SceneRadiusCheck: M' / 'Radscn.c' / 'Error:: radius.c: Not enough'; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |

## Dynam.c (8001A560) – Dynamika statków: fizyka, zawieszenie, napęd, kolizje z torem

| adres | nazwa | instr | par. | zw. | woła | wołana z | zmienne (R/W) | opis |
|---|---|---|---|---|---|---|---|---|
| 8001A560 |  | 428 | 1 | - | 80016720, 80019F90, Fatal, HeapAlloc | RaceInit | g_heapMain:r, 8009BD1C:rw, 8008A98C:r, g_numPlayers:r, 80089FC0:w | używa napisów: 'Radscn.c' / 'radscn.c::SceneRadiusCheck()' / 'Radius.c:SceneRadiusCheck: M' |
| 8001AC10 | CamInit | 39 | 2 | - | VecSet3 | 80018880, RaceInit, 8006C678 |  | [V] CamInit(cam,ship): ustawia pozycję kamery względem statku, zeruje kąty (+8/+A/+C, +0x14..0x18). |
| 8001ACAC | CamHandler_A | 183 | 4 | T | 80019820, 8001CA78, 8001CEC4, 8001CF50, 8001EE08, VecSet3 | CamHandler_Wrap | g_ship_p1:r, g_ship_p2:r, g_ship_p3:r, g_ship_p4:r, g_camChaseFlag:w | [I] Handler trybu kamery (wskaźnik w D_800A1044/5E18/5E1C/5E20 per gracz). Wariant bazowy; ustawia D_8008FAD8. |
| 8001AF88 | CamHandler_Fixed | 63 | 2 | T | 80019B44, 8001C6D8, VecSet3 |  | g_camChaseFlag:w | [V] Handler kamery: pozycja z obiektu statku (+0x44..0x4C) i kąty z +0x74..0x78, bez wygładzania; D_8008FAD8=0. |
| 8001B084 | CamHandler_Chase | 253 | 4 | T | 80014C30, 80019820, 80019F90, 8001CA78, VecSet3 |  | g_camChaseFlag:w, g_gameType:r, 800C5B35:r, 800C5B79:r, g_ship_p1:r, g_cam_handler_p1:w | [V] Domyślna kamera pościgowa (ustawiana w RaceInit): interpolacja pozycji z opóźnieniem zależnym od prędkości (współczynniki 200-v), D_8008FAD8=1; specjalne ścieżki dla g_gameType 1/6. |
| 8001B478 | CamHandler_B | 211 | 4 | T | 80014C30, 80014C5C, 80014C80, 80019820, 80019F90, 8001C6D8, VecSet3 |  | g_ship_p1:r, g_camChaseFlag:w, g_ship_p2:r, g_ship_p3:r, g_ship_p4:r, 80096990:r | [I] Handler trybu kamery (wariant). |
| 8001B7C4 |  | 105 | 4 | T | 80014C30, 80019820, 80019F90, 8001C6D8, VecSet3 |  | g_ship_p1:r, g_camChaseFlag:w, g_ship_p2:r, g_ship_p3:r, g_ship_p4:r | brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 8001B968 | CamHandler_Wrap | 19 | 4 | T | CamHandler_A |  | g_camChaseFlag:w, g_shipArray:r | [V] Wrapper: czyści bit 4 flag statku i woła CamHandler_A. |
| 8001B9B4 |  | 184 | 4 | T | 80019820, 8001CA78, 8001CEC4, 8001CF50, 8001EE08, VecSet3 |  | g_ship_p1:r, g_ship_p2:r, g_ship_p3:r, g_ship_p4:r, g_camChaseFlag:w | brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 8001BC94 | CamHandler_C | 130 | 4 | T | 80019B44, 8001C6D8, VecSet3 |  | g_ship_p1:r, g_camChaseFlag:w, g_ship_p2:r, g_ship_p3:r, g_ship_p4:r, 80096990:r | [I] Handler trybu kamery (wariant). |
| 8001BE9C | CamHandler_D | 165 | 4 | T | 80014C30, 80019820, 80019F90, VecSet3 |  | g_ship_p1:r, g_camChaseFlag:w, g_ship_p2:r, g_ship_p3:r, g_ship_p4:r, g_shipArray:r | [I] Handler trybu kamery (wariant). |
| 8001C130 | CamHandler_E | 362 | 4 | T | 8001CFAC |  | g_ship_p1:r, g_ship_p2:r, g_ship_p3:r, g_ship_p4:r, g_shipArray:r, g_camChaseFlag:w | [I] Handler trybu kamery (wariant, najczęściej przypisywany). |
| 8001C6D8 |  | 82 | 2 | T | 80014C5C, 80014C80 | CamHandler_Fixed, CamHandler_B, 8001B7C4, CamHandler_C |  |  |
| 8001C820 |  | 150 | 1 | T | 80019F90 | RaceSetupShips, ShipBehavior_B |  |  |
| 8001CA78 |  | 135 | 4 | T |  | CamHandler_A, CamHandler_Chase, 8001B9B4, 8003833C… |  | funkcja liściowa |
| 8001CC94 |  | 67 | 4 | - | 8001CDA0, 8001CEC4, 8001CF18 | 8001FB60, 80023FEC, 80026CD0, 80030A1C |  |  |
| 8001CDA0 |  | 18 | 4 | T |  | 8001CC94, 80023FEC |  | funkcja liściowa |
| 8001CDE8 |  | 38 | 2 | T |  | 80023FEC |  | funkcja liściowa |
| 8001CE80 |  | 17 | 4 | T |  | 80023FEC |  | funkcja liściowa |
| 8001CEC4 |  | 21 | 4 | T | 80019F90 | DrawShips, CamHandler_A, 8001B9B4, 8001CC94… |  |  |
| 8001CF18 |  | 14 | 1 | T |  | 8001CC94, 8001EE08 |  | funkcja liściowa |
| 8001CF50 |  | 7 | 2 | T |  | CamHandler_A, 8001B9B4, 8001DB1C, ShipBehavior_C… |  | mała funkcja liściowa |
| 8001CF6C |  | 7 | 1 | T |  | 8001CFD0, 8001DB1C, ShipBehavior_C, ShipBehavior_D… |  | mała funkcja liściowa |
| 8001CF88 |  | 9 | 4 | T |  | 80023FEC |  | mała funkcja liściowa |
| 8001CFAC |  | 9 | 0 | T |  | 80008E5C, CamHandler_E, ShipBehavior_A, ShipBehavior_C… | 8008A978:rw | mała funkcja liściowa |
| 8001CFD0 |  | 348 | 3 | T | 80014C30, 80019F90, 8001CEC4, 8001CF6C, 8001EE08, 80022F28, 80022F38 |  | 8008A98C:r | brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 8001D540 |  | 375 | 2 | T |  | RaceUpdate | g_ship_p1:r, g_ship_p2:r, g_ship_p3:r, g_ship_p4:r, g_trackIndex:r, g_numPlayers:r | funkcja liściowa; zawiera switch (tablica skoków) |
| 8001DB1C |  | 1128 | 2 | T | 8001812C, 8001CEC4, 8001CF50, 8001CF6C, 8001EE08, 800248D8, 80024BF4, 80026C00… | ShipBehavior_A | 8008A98C:r, 80091C30:w, g_gameType:r, 800A1126:w | rozbudowana logika warunkowa |
| 8001ECBC |  | 83 | 4 | - | 80014FE4, 80019820, 80019F54, VecSet3 | 80023FEC | 800CBAF0:r, 800AB228:r |  |
| 8001EE08 |  | 156 | 4 | T | 80014C80, 8001CEC4, 8001CF18 | CamHandler_A, 8001B9B4, 8001CFD0, 8001DB1C… |  |  |
| 8001F078 | RaceSetupShips | 177 | 1 | - | 80014C5C, 80014C80, 80014CA4, 8001812C, 8001C820 | 8001F710, RaceInit | 8008A98C:r | [I] Przygotowanie statków po załadowaniu (RaceInit). |
| 8001F33C |  | 245 | 0 | - |  | 800186BC |  | funkcja liściowa |
| 8001F710 |  | 276 | 4 | - | 8001CEC4, 8001FB60, 800237B0, 8006ED54, RaceSetupShips | RaceUpdate | 8008FAEC:r, 8009BC70:r, 800AA02C:r, g_gameType:r, g_ship_p1:r, 8008A974:r |  |
| 8001FB60 |  | 233 | 1 | - | 80014C80, 8001CC94, 8001CEC4 | 8001F710 | 8009BC70:rw, 800AA02C:r, 800A9F9C:r |  |
| 8001FF04 |  | 151 | 3 | T | 80014C5C, 80020B0C, 8002704C, 800270F4 |  | g_ship_p1:r, g_numPlayers:r, g_ship_p2:r, g_ship_p3:r, g_ship_p4:r, 80091B10:w | brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 80020160 |  | 119 | 0 | T |  | 8006E880 | 800A1040:r, 800CDE90:rw, 8008A98C:r, g_gameType:r, 800C5B35:r, g_numPlayers:r | funkcja liściowa |
| 8002033C | ShipBehavior_A | 500 | 4 | - | 8001CFAC, 8001DB1C, 8002704C, 800270F4, 80027228, 80027514, 80049720, PlaySfx |  | 80091E60:w, 8008A980:rw, g_ship_p1:r, g_numPlayers:r, g_ship_p2:r, g_ship_p3:r | [I] Callback zachowania statku (wskaźnik w polu statku +0x104). |
| 80020B0C |  | 77 | 0 | - |  | 8001FF04 |  | funkcja liściowa |
| 80020C40 | ShipBehavior_B | 46 | 3 | T | 80014C5C, 8001C820 |  |  | [I] Callback zachowania statku (+0x104). |
| 80020CF8 |  | 142 | 1 | T |  | ShipBehavior_C, 8002AA38, 8002D350, 80040A14… | 800923F9:r, g_ship_p4:r, g_ship_p3:r, g_numPlayers:r, g_ship_p1:r, g_ship_p2:r | funkcja liściowa; liczy na floatach; zawiera switch (tablica skoków) |
| 80020F30 | ShipBehavior_C | 2046 | 4 | - | 80014C30, 8001812C, 80019F90, 8001CEC4, 8001CF50, 8001CF6C, 8001CFAC, 8001EE08… |  | 800AA020:r, 800AA0C0:r, 800A5E2E:r, g_numPlayers:r, 800AA0D6:r, 800A9F8E:r | [I] Duży callback zachowania statku (+0x104), liczy na floatach (2046 instr.). |
| 80022F28 |  | 4 | 1 | - |  | 8001CFD0, ShipBehavior_C |  | mała funkcja liściowa |
| 80022F38 |  | 38 | 4 | T | 8001812C | 8001CFD0, ShipBehavior_C, 80022FD0 | 800A9F9C:r |  |
| 80022FD0 |  | 134 | 4 | - | 80022F38, 800231E8, 80023430, 800234DC | ShipBehavior_C | 8008A98C:r |  |
| 800231E8 |  | 146 | 4 | T | 8001812C | ShipBehavior_C, 80022FD0 | 8008A98C:r |  |
| 80023430 |  | 43 | 4 | T | 8001812C | 80022FD0 |  |  |
| 800234DC |  | 43 | 4 | T | 8001812C | 80022FD0 |  |  |
| 80023588 |  | 59 | 2 | T |  | ShipBehavior_C, 800237B0, 8003753C | 8009BC70:r, 800AA02C:r | funkcja liściowa |
| 80023674 |  | 61 | 2 | T |  | ShipBehavior_C, 800376B4 | 8009BC70:r, 800AA02C:r | funkcja liściowa |
| 80023768 |  | 18 | 0 | - |  | 8002D350, 80036A40, 8006E1B0, 8006ED54 |  | funkcja liściowa |
| 800237B0 |  | 34 | 3 | - | 80023588, 80023838 | 8001F710 |  |  |
| 80023838 |  | 493 | 4 | T | 8001CEC4, 8001CF50, 80023FEC, 80042764, 80049738, 800664EC, PlaySfx | 800237B0 | g_ship_p1:r, g_ship_p2:r, g_ship_p3:r, g_ship_p4:r, 800AAEC0:w, g_numPlayers:r |  |

## collide.c (80023FEC) – Kolizje statek-statek, statek-ściana, pociski

| adres | nazwa | instr | par. | zw. | woła | wołana z | zmienne (R/W) | opis |
|---|---|---|---|---|---|---|---|---|
| 80023FEC |  | 571 | 4 | - | 800199B0, 8001CC94, 8001CDA0, 8001CDE8, 8001CE80, 8001CF88, 8001ECBC, ErrorHang… | 80023838 |  | używa napisów: 'collide.c'; zawiera switch (tablica skoków) |
| 800248D8 |  | 149 | 3 | T | 80049738, PlaySfx | 8001DB1C | 80091C10:rw, g_ship_p1:r, g_shipArray:r, g_numPlayers:r, g_ship_p2:r, g_ship_p3:r |  |
| 80024B2C |  | 50 | 3 | T |  | ShipBehavior_C | 80091C10:rw | funkcja liściowa |
| 80024BF4 |  | 1231 | 2 | - | 8001812C, 80025F30, 80026060, 800263EC, 8002682C, 80026C00, 80026CD0 | 8001DB1C | 8008A98C:r, 80091CA0:r | rozbudowana logika warunkowa |
| 80025F30 |  | 76 | 1 | T |  | 80024BF4 | 8008A98C:r | funkcja liściowa |
| 80026060 |  | 227 | 3 | - | 80049738, 800664EC, 80066624, ErrorHang | 80024BF4 | g_ship_p1:r, g_shipArray:r, g_ship_p2:r, g_ship_p3:r, g_ship_p4:r, 800972F4:rw | używa napisów: 'playerShip' / 'collide.c' / 'facePtr' |
| 800263EC |  | 272 | 4 | T | 80042764, 80049738, 800664EC, PlaySfx | 80024BF4 | g_ship_p1:r, g_shipArray:r, g_numPlayers:r, g_ship_p2:r, g_ship_p3:r, g_ship_p4:r |  |
| 8002682C |  | 245 | 4 | T | 80042764, 80049738, 800664EC, PlaySfx | 80024BF4 | g_ship_p1:r, g_shipArray:r, g_numPlayers:r, g_ship_p2:r, g_ship_p3:r, g_ship_p4:r |  |
| 80026C00 |  | 52 | 4 | - |  | 8001DB1C, ShipBehavior_C, 80024BF4, 80038AD8… |  | funkcja liściowa |
| 80026CD0 |  | 172 | 4 | T | 8001812C, 8001CC94 | 8001DB1C, 80024BF4 |  |  |
| 80026F80 |  | 51 | 0 | T |  | 8005AC14 | 800AA048:w, 800AA040:w, 800AA0CC:w, 800AA0D0:w, 800AA008:w, 800A9F98:w | funkcja liściowa |
| 8002704C |  | 42 | 2 | T |  | 8001FF04, ShipBehavior_A |  | funkcja liściowa |
| 800270F4 |  | 77 | 3 | T |  | 8001FF04, ShipBehavior_A | g_ship_p1:r, g_cam_handler_p1:w, g_ship_p2:r, g_cam_handler_p2:w, g_ship_p3:r, g_cam_handler_p3:w | funkcja liściowa |
| 80027228 |  | 187 | 4 | - | 800372B8, 80043A08, 800686F4, 8007006C, 800700A8, 800700CC, PlaySfx | ShipBehavior_A | 8009730C:rw, 800012B0:r, 800012B4:r, g_ship_p1:r, 800AAED4:r, g_ship_p2:r |  |
| 80027514 |  | 42 | 4 | T | 80043A08, PlaySfx | ShipBehavior_A | 80091E78:w, 80091E7C:w, 80091C24:r, g_shipArray:r, g_ship_p1:r |  |
| 800275BC |  | 35 | 2 | T |  | 8006BA04, 8006CDB0, 8006DF6C, 8006E0B0… | 800A9FE8:r | funkcja liściowa; zawiera switch (tablica skoków) |
| 80027648 | PadUpdateAndCheats | 310 | 0 | T | 80043A08 | RaceUpdate, FrontendUpdate | g_pad1Buttons:r, g_pad1Prev:rw, 80091C2C:rw, g_pad1Pressed:rw, g_gameState:r, g_gameType:r | [I] Aktualizacja stanu przycisków pada 1 (D_8009BD24 -> D_800AAED0/D_800AAEF8 zbocza) oraz detektor kodów (historia wejść). |
| 80027B20 | ShipBehavior_D | 288 | 3 | T | 80014C30, 8001CEC4, 8001CF6C |  | g_ship_p1:r, g_ship_p2:r, g_ship_p3:r, g_ship_p4:r | [I] Callback zachowania statku (+0x104). |
| 80027FA0 |  | 171 | 4 | T | 80014C5C, 80014C80, 800286D0 |  | g_ship_p1:r, g_ship_p2:r, g_ship_p3:r, g_ship_p4:r, 800A9F70:r, g_trackIndex:r | brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 8002824C |  | 104 | 4 | T | 800700A8 |  | g_ship_p1:r, g_ship_p2:r, g_ship_p3:r, g_ship_p4:r, 80097300:rw, 800A9F70:r | brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 800283EC |  | 185 | 4 | - | 800286D0, 8007006C |  | g_ship_p1:r, g_ship_p2:r, g_ship_p3:r, g_ship_p4:r, 800A9F70:r, 80091C30:rw | brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 800286D0 |  | 157 | 4 | - | 800199B0, 80019CE0, 80019E2C, 8001CEC4, 8001CF6C, RenderListAdd, RenderListFlush, RenderListReset… | 80027FA0, 800283EC | 800A9F70:r, g_shipArray:r, 800A0F34:rw, g_dlWrite:r, 800AAE00:rw |  |
| 80028944 | ShipInitPlayer | 51 | 3 | T |  | RaceInit, 8006C678 | 8008A98C:r | [I] Inicjalizacja statku gracza (wołane w pętli po graczach w RaceInit). |
| 80028A10 |  | 53 | 2 | T | 80014C30, 8001CF6C | DrawTrackForPlayer |  |  |
| 80028AE4 |  | 811 | 0 | - |  | RaceRender |  | funkcja liściowa |

## Race.c (80029790) – Start i konfiguracja wyścigu (RaceInit), zegar, pozycje

| adres | nazwa | instr | par. | zw. | woła | wołana z | zmienne (R/W) | opis |
|---|---|---|---|---|---|---|---|---|
| 80029790 | RaceStartup | 162 | 0 | - | 80012374, 8002A490, 800379D8, 80046068, 80048124, 80048B34, 80066B94, 8006F578… | 8005AC14 | g_heapMain:r, 800CBAF0:r, g_shipArray:w, 800A5E24:r, 800CDE28:rw, 8008A970:r | [I] Start wyścigu po wyborze w menu: alokacje, ładowanie WAD toru, wywołuje RaceInit-podobne kroki (wołane z ekranu ostrzeżeń pada). |
| 80029A18 | RaceHeapInit | 22 | 0 | T | HeapInit | GameThread | g_heapRace:r, 8008A970:w, 800AA030:w, 800AA060:w, g_heapMain:w | [I] HeapInit dla sterty wyścigu (D_80099618). |
| 80029A70 | RaceInit | 556 | 0 | - | 80008E5C, 800146CC, 80014884, 80015CA0, 80016144, 80016340, 800164C0, 80016590… | GameThread | g_heapMain:r, 80096A48:w, 80096A40:w, 8008A970:rw, 800A1040:w, 8008A998:w | [V] Inicjalizacja wyścigu: alokuje struktury (Race.c linie 0x7B0..0x83C), wczytuje WAD toru (D_800C5B20+8), ustawia flagę wieloosobową D_80096994=(graczy>=2), ładuje tor (func_8000F7E0), buduje wierzchołki/ściany/sekcje/listę widoczności (Track.c), checkpointy, efekty toru wg D_800C5B2C (jtbl_800013A0), statki, kamery. |
| 8002A320 |  | 92 | 0 | - | 80086870, StreamBegin, StreamRead | 800661D4 | 800CBB88:r, 8008A970:r, 800A0F30:w, 8009BD20:w, 800A0F38:w |  |
| 8002A490 |  | 362 | 2 | - | 80086870 | RaceStartup | 800CDE28:r, 800A5E24:r, 800AC2D4:w, 800AD050:w, 800AD04C:w, 800AC2D0:w |  |
| 8002AA38 |  | 490 | 4 | - | 80020CF8 | 8002D350 | 800AC2D0:r, 800ACDE8:r, g_ship_p1:r, g_ship_p2:r, 800ABD1A:w, g_ship_p3:r | zawiera switch (tablica skoków) |
| 8002B1E0 |  | 463 | 4 | - |  | 8002D350, 80030E38, 8006B2D0 | 800AC804:r, 800AC824:r, 800AC9E4:r, 800AA034:rw | funkcja liściowa |

## hud.c (8002B91C) – Interfejs w wyścigu: liczniki, napisy, tabele wyników

| adres | nazwa | instr | par. | zw. | woła | wołana z | zmienne (R/W) | opis |
|---|---|---|---|---|---|---|---|---|
| 8002B91C | FormatTime | 50 | 3 | - | Sprintf | 8002D350, 80030E38, 8005CC94, 8005D104… |  | [V] Formatowanie czasu "%d:%.2d.%.1d" (sprintf). |
| 8002B9E4 | DrawTextBox | 193 | 4 | - | ErrorHang | 8002D350, 80030E38, 800339C0, RenderMessageFrame… | 800ABD58:w, 800AA034:rw | [I] Rysowanie napisu z wyrównaniem (hud.c); wołane z RenderMessageFrame. |
| 8002BCE8 |  | 204 | 4 | T |  | 8002D350, 80030E38 | 800AC804:r, 800AC824:r, 800AC9E4:r, 800AA034:rw, 800ABD58:w | funkcja liściowa |
| 8002C018 |  | 26 | 2 | T |  | 8002D350, 80030E38 |  | funkcja liściowa |
| 8002C080 |  | 249 | 4 | T |  | 8002D350, 80030E38 | 800AC804:r, 800AC824:r, 800AC9E4:r, 800AA034:rw | funkcja liściowa |
| 8002C464 |  | 73 | 3 | T |  | 8005EE8C, 8006BA04 |  | funkcja liściowa |
| 8002C588 |  | 366 | 1 | - | 80086870 | FrontendInit, 800661D4 | 800A0EE4:r, 8009BD20:r, 800A0F30:r, 800A0F38:r |  |
| 8002CB40 | DrawTextShadow | 257 | 4 | - | ErrorHang | 8002D350, 80030E38, RenderMessageFrame, 80052B3C… | 800ABD58:w, 800AA034:rw | [I] Napis 2D z cieniem (28 wywołań). |
| 8002CF44 |  | 259 | 4 | - | ErrorHang | 800592C0, 8005EE8C | 800ABD58:w, 800AA034:rw | używa napisów: 'FALSE' / 'hud.c' |
| 8002D350 |  | 3507 | 4 | - | 80020CF8, 80023768, 8002AA38, 8002B1E0, 8002BCE8, 8002C018, 8002C080, 80030A1C… | 80034D64 | g_soundOff:r, g_gameType:r, 80091CBC:rw, 80091DF8:rw, 800C5B35:r, 80091CC0:rw | używa napisów: 'DEMO MODE' / 'PRESS START' / 'LAP RECORD'; liczy na floatach; zawiera switch (tablica skoków); rozbudowana logika warunkowa |
| 80030A1C |  | 215 | 2 | - | 80014C80, 8001CC94, 8001CEC4 | 8002D350, 800415BC | 800969DC:r |  |
| 80030D78 |  | 48 | 2 | T |  | 8002D350, 8006C130 | g_ship_p1:r, g_ship_p2:r, g_ship_p3:r, g_ship_p4:r | funkcja liściowa |
| 80030E38 |  | 2786 | 4 | - | 8002B1E0, 8002BCE8, 8002C018, 8002C080, 800364C0, DrawButton, DrawText, DrawTextBox… | 8006CDB0 | 80091DEC:rw, g_numPlayers:r, g_ship_p1:r, 80092245:rw, 8009BA18:r, g_gameType:r | używa napisów: 'BAD LUCK' / 'YOU RAN OUT OF TIME' / 'BAD LUCK'; zawiera switch (tablica skoków); rozbudowana logika warunkowa |
| 800339C0 |  | 548 | 4 | - | 800700CC, 8007386C, 80073BE4, DrawTextBox, PlaySfx, osGetTime | 8002D350 | g_numPlayers:r, g_trackIndex:r, 8008A98C:r, 8008A982:r, g_gameType:r, 800C5B35:r | używa napisów: 'EXTENDED TIME'; zawiera switch (tablica skoków) |
| 80034250 |  | 16 | 0 | - |  | 8006CDB0 |  | funkcja liściowa |

## loader/Tim/gfx2d (80034290) – Ładowanie tekstur Tim, rysowanie 2D, klatka DL

| adres | nazwa | instr | par. | zw. | woła | wołana z | zmienne (R/W) | opis |
|---|---|---|---|---|---|---|---|---|
| 80034290 | RenderMessageFrame | 242 | 2 | - | DrawButton, DrawText, DrawTextBox, DrawTextShadow, DrawTextSmall, ErrorHang, osWritebackDCache | RenderIdleFrame | g_gfxSeg1:r, g_gameState:r, g_soundOff:r, g_raceLoaded:r | [V] Klatka z komunikatem tekstowym (np. „THIS GAME IS RUMBLE PAK COMPATIBLE”, „PLEASE WAIT”): ustawia segmenty, wypisuje teksty, kończy FULLSYNC+ENDDL, kontroluje przepełnienie bufora (assert gfx2d.c:145). |
| 80034658 | RenderIdleFrame | 218 | 1 | - | BuildRspTask, RenderMessageFrame, guMtxCatL, guOrtho, guPerspective, osWritebackDCache | GameThread | 800A0F34:w, g_dlWrite:w, g_gfxSeg1:r, 800018E4:r, 800018E8:r, 80089FC0:r | [V] Buduje klatkę „bez gry” (ekran ostrzeżeń/zapis): wypełnia 6 zadań RSP, ortho + perspektywa, DL na stałych offsetach struktury klatki. |
| 800349C0 | LoadTexture | 72 | 2 | - | 8000EE90, 8000EED8, Fatal, HeapAlloc, Sprintf, TimDecode |  | g_heapMain:r | [V] LoadTexture(plik): sprawdza plik (func_8000EE90), alokuje (Tim.c linia 181), czyta (func_8000EED8), dekompresuje (func_8000FE28); błędy -> sprintf + Fatal. |
| 80034AE0 |  | 32 | 2 | - | 800192F8, HeapAlloc, TimDecode |  | g_heapMain:r | używa napisów: 'Tim.c'; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 80034B60 |  | 129 | 1 | T |  | 80034D64 |  | funkcja liściowa |
| 80034D64 |  | 311 | 2 | - | 8002D350, 80034B60, 8004370C, 80049094, 8006E8F8, 8006E984, DrawText, DrawTextBox… | RaceRender | g_gfxSeg1:r, g_shipArray:r, 800A9F70:r, g_numPlayers:r, 8009BCB4:r | używa napisów: 'F5000' / 'ANTI-GRAVITY' / 'RACING LEAGUE' |
| 80035240 | RenderFrontendFrame | 150 | 3 | - | 80050F10, 800522A0, ErrorHang, osWritebackDCache | FrontendRender | g_gfxSeg1:r | [V] Zadanie GFX dla menu: segmenty, DL menu (func_800522A0 lub 80050F10), assert „glist2D < GLIST_LEN” (gfx2d.c:0x1b0), ucode F3D 2.0H. |
| 80035498 |  | 110 | 2 | T | 80076394, guPerspective, osWritebackDCache | 8000973C | 80001A1C:r, 80001A20:r, 80001A24:r |  |
| 80035650 |  | 30 | 1 | T |  | 800604B4 |  | używa napisów: 'VENOM' / 'RAPIER' / 'PHANTOM'; funkcja liściowa |
| 800356C8 |  | 37 | 1 | T |  | 8005CC94, 8005D104, 800604B4 |  | używa napisów: 'KLIES BRIDGE' / 'QORON IV' / 'SOKANA'; funkcja liściowa; zawiera switch (tablica skoków) |
| 8003575C | DrawButton | 245 | 4 | T | DrawText | 8002D350, 80030E38, RenderMessageFrame, 800518DC… | 8009238C:r, 800923AC:r | [I] Rysowanie przycisku/etykiety (np. „CONTINUE”). |

## gfx2d-text (80035B30) – Rysowanie tekstu i sprite'ów

| adres | nazwa | instr | par. | zw. | woła | wołana z | zmienne (R/W) | opis |
|---|---|---|---|---|---|---|---|---|
| 80035B30 |  | 90 | 4 | - | DrawText, Sprintf | 8002D350, 80056A20 |  |  |
| 80035C98 | DrawText | 161 | 3 | T |  | 8002D350, 80030E38, RenderMessageFrame, 80034D64… | 800ABD58:w, 800AA034:rw | [I] Rysowanie napisu 2D (gfx2d), wołane z HUD i menu. |
| 80035F1C | DrawTextSmall | 166 | 3 | T |  | 8002D350, 80030E38, RenderMessageFrame, 80057528… | 800ABD58:w, 800AA034:rw | [I] Napis 2D, wariant mały (komunikaty Rumble Pak). |
| 800361B4 |  | 165 | 3 | T |  | 8002D350, 80055204, 8005544C, 80055694… | 800ABD58:w, 800AA034:rw | funkcja liściowa |
| 80036448 |  | 30 | 2 | T | DrawText |  |  | brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 800364C0 |  | 2 | 0 | - |  | 80030E38 |  | mała funkcja liściowa |
| 800364C8 |  | 15 | 0 | T | StreamBegin, StreamRead |  | 800CDE28:r, 8008A970:r, 80091E6C:w | brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 80036504 |  | 247 | 0 | - |  | 800661D4 |  | funkcja liściowa |
| 800368E0 |  | 88 | 4 | - | 80043538, RenderListFlush, RenderListReset | RaceRender | 8008A9D0:r, 80091C22:r |  |

## entities (80036A40) – Logika encji wyścigu: statki, bronie, power-upy, AI, efekty

| adres | nazwa | instr | par. | zw. | woła | wołana z | zmienne (R/W) | opis |
|---|---|---|---|---|---|---|---|---|
| 80036A40 |  | 542 | 4 | - | 80023768, 80042728, 800700A8, 800700CC, PlaySfx | 800372B8, 80037414, 800388E0, 80038A74… | 80091F04:rw, 800AD78F:r, g_shipArray:r, 80094F7E:r, 80091C28:r, g_gameType:r | zawiera switch (tablica skoków); rozbudowana logika warunkowa |
| 800372B8 |  | 87 | 4 | - | 80036A40, 80049738 | ShipBehavior_C, 80027228 | g_ship_p1:r, g_ship_p2:r, g_ship_p3:r, g_ship_p4:r |  |
| 80037414 |  | 74 | 4 | - | 80036A40 | RaceUpdate |  |  |
| 8003753C |  | 94 | 3 | - | 80023588, PlaySfx | RaceUpdate | 800A9F9C:r, 800A10C2:r, 80091E8C:w |  |
| 800376B4 |  | 201 | 2 | T | 80023674 | RaceUpdate | 800A9F9C:r, 800A10C2:r, g_ship_p1:r, 80091E80:rw, g_numPlayers:r, g_ship_p2:r |  |
| 800379D8 |  | 185 | 3 | - | 8000A884, 800192A0, ReadValue, RenderListInit, StreamBegin, StreamRead, WadOpen2 | RaceStartup | 8008A970:r, 800CDE28:r |  |
| 80037CBC |  | 72 | 1 | T |  | 8003833C | 8008A98C:r, 800A10C0:r | funkcja liściowa |
| 80037DDC |  | 71 | 1 | T |  | 8003833C | 8008A98C:r, 800A10C0:r | funkcja liściowa |
| 80037EF8 |  | 78 | 1 | T |  | 80038030, 8003833C | 8008A98C:r, 800A10C0:r | funkcja liściowa |
| 80038030 |  | 27 | 0 | T | 80037EF8 | 8006C678 | 8008A98C:r |  |
| 8003809C |  | 168 | 0 | T |  | RaceInit | 8008A98C:r | funkcja liściowa |
| 8003833C |  | 361 | 3 | - | 8001812C, 8001CA78, 8001CFAC, 80037CBC, 80037DDC, 80037EF8, 80042764, 80049720… |  | 8008A9D0:r, 8008A98C:r, g_ship_p1:r, g_ship_p2:r, g_ship_p3:r, g_ship_p4:r | brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 800388E0 |  | 101 | 4 | T | 80036A40, 80042764, 80049720, 80049738, PlaySfx | 80038AD8 | g_ship_p1:r, g_ship_p2:r, g_ship_p3:r, g_ship_p4:r, 800AD78C:w |  |
| 80038A74 |  | 25 | 4 | T | 80036A40 |  | 8008A9D0:r, 800AD78C:w | brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 80038AD8 |  | 759 | 4 | - | 80014C30, 80014C5C, 80014C80, 8001812C, 800199B0, 80019CE0, 80019E2C, 80019F90… |  | 8008A9D0:r, 800A10C0:r, 8008A98C:r, 800A0F34:rw, g_dlWrite:r, g_gameType:r | rozbudowana logika warunkowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 800396B4 |  | 217 | 3 | T | 800199B0, 8004069C |  | g_ship_p1:r, g_ship_p2:r, g_ship_p3:r, g_ship_p4:r, 8008A9D0:r, 8008A98C:r | brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 80039A18 |  | 514 | 4 | - | 80014C30, 80014C5C, 80014C80, 8001812C, 80019F90, 8001CA78, 8001CEC4, 8001CF6C… |  | 8008A9D0:r, 800AA0C4:r, g_gameType:r, g_ship_p1:r, g_ship_p2:r, g_ship_p3:r | brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 8003A220 |  | 53 | 4 | T | 80036A40 |  | 8008A9D0:r, g_ship_p1:r, 800AAED4:w, g_ship_p2:r, 800AAED5:w, g_ship_p3:r | brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 8003A2F4 |  | 65 | 3 | T |  |  | g_ship_p1:r, g_ship_p2:r, g_ship_p3:r, g_ship_p4:r, 8008A9D0:r, 800AAED4:w | funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 8003A3F8 |  | 244 | 3 | T | 800700A8, 800700CC |  | g_ship_p1:r, g_ship_p2:r, g_ship_p3:r, g_ship_p4:r, 8008A9D0:r, 80091F08:rw | brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 8003A7C8 |  | 358 | 3 | - | 80014C5C, 800199B0, 80019CE0, 80019E2C, 8001CEC4, 8001CF50, 80042764, 80049720… |  | 8008A9D0:r, 800A0F34:rw, g_dlWrite:r, g_gameType:r, g_ship_p1:r, g_ship_p2:r | brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 8003AD60 |  | 154 | 3 | T | 8004069C |  | g_ship_p1:r, g_ship_p2:r, g_ship_p3:r, g_ship_p4:r, 8008A9D0:r, 8008A98C:r | brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 8003AFC8 |  | 157 | 3 | T | 8004069C |  | g_ship_p1:r, g_ship_p2:r, g_ship_p3:r, g_ship_p4:r, 8008A9D0:r, 8008A98C:r | brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 8003B23C |  | 630 | 4 | - | 80014C30, 8001812C, 80019F90, 8001CA78, 8001CEC4, 8001CFAC, 80026C00, 80040864… |  | 8008A9D0:r, 8008A98C:r, g_gameType:r, g_ship_p1:r, g_ship_p2:r, g_ship_p3:r | rozbudowana logika warunkowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 8003BC14 |  | 167 | 3 | T | 800199B0, 8004069C |  | g_ship_p1:r, g_ship_p2:r, g_ship_p3:r, g_ship_p4:r, 8008A9D0:r, 8008A98C:r | brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 8003BEB0 |  | 32 | 4 | T |  | 8003C168 |  | funkcja liściowa |
| 8003BF30 |  | 142 | 3 | T | 800199B0, 80019CE0, 80019E2C, RenderListAdd, VecSet3 |  | 8008A9D0:r, 800A0F34:rw, g_dlWrite:r | brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 8003C168 |  | 404 | 3 | - | 8001CFAC, 8003BEB0, 80040984 |  | 80091F0E:r, 80091F10:r, 80091F14:r, 800923F9:r, g_ship_p4:r, g_ship_p3:r | zawiera switch (tablica skoków); brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 8003C7B8 |  | 250 | 3 | T | 800199B0, 8004069C |  | g_ship_p1:r, g_ship_p2:r, g_ship_p3:r, g_ship_p4:r, 8008A9D0:r, 8008A98C:r | brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 8003CBA0 |  | 253 | 3 | T | 800199B0, 8004069C |  | g_ship_p1:r, g_ship_p2:r, g_ship_p3:r, g_ship_p4:r, 8008A9D0:r, 8008A98C:r | brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 8003CF94 |  | 593 | 4 | - | 80014C30, 80014C5C, 80014C80, 8001812C, 800199B0, 80019CE0, 80019E2C, 80019F90… |  | 8008A9D0:r, 8008A98C:r, 800A0F34:rw, g_dlWrite:r, g_gameType:r, g_ship_p1:r | brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 8003D8D8 |  | 172 | 3 | T | 800199B0 |  | g_ship_p1:r, g_ship_p2:r, g_ship_p3:r, g_ship_p4:r, 8008A9D0:r | brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 8003DB88 |  | 94 | 3 | T | PlaySfx |  | g_ship_p1:r, g_ship_p2:r, g_ship_p3:r, g_ship_p4:r, 8008A9D0:r | brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 8003DD00 |  | 99 | 3 | T | 80044DF8 |  | g_ship_p1:r, g_ship_p2:r, g_ship_p3:r, g_ship_p4:r, 8008A9D0:r, 8008A98C:r | brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 8003DE8C |  | 274 | 3 | T | 8001CFAC, 80042764, 80043954, 80049720, 80049738, PlaySfx |  | 8008A9D0:r, 8008A98C:r, g_gameType:r, g_ship_p1:r, g_ship_p2:r, g_ship_p3:r | brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 8003E2D4 |  | 104 | 3 | T | PlaySfx |  | g_ship_p1:r, g_ship_p2:r, g_ship_p3:r, g_ship_p4:r | brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 8003E474 |  | 60 | 3 | - | 800683D8, PlaySfx | 8003E564 |  |  |
| 8003E564 |  | 394 | 4 | - | 800199B0, 80019CE0, 80019E2C, 8001CEC4, 8001CFAC, 8003E474, 80042764, 80049720… |  | 8008A9D0:r, g_ship_p1:r, 80091E94:w, g_ship_p2:r, 80091E96:w, g_ship_p3:r | brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 8003EB8C |  | 98 | 3 | T | 800199B0 |  |  | brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 8003ED14 |  | 1081 | 3 | - | 80014C5C, 800199B0, 80019CE0, 80019E2C, 80070048, 8007006C, 800700A8, 800700CC… |  | 8008A9D0:r, 800972F8:rw, g_ship_p1:r, g_ship_p2:r, g_ship_p3:r, g_ship_p4:r | rozbudowana logika warunkowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 8003FDF8 |  | 30 | 3 | T | 80070048 |  | 80097304:r, 80097308:r | brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 8003FE70 |  | 279 | 3 | - | 8001CEC4, 80042764, 80049720, 80049738, 80068440, PlaySfx |  | 8008A9D0:r, g_gameType:r, g_ship_p1:r, g_ship_p2:r, g_ship_p3:r, g_ship_p4:r | brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 800402CC |  | 244 | 3 | - | 80014C5C, 80014C80, 80040A14, 800415BC, 80043A08, PlaySfx | RaceUpdate | 8008A98C:r, g_ship_p1:r, g_ship_p2:r, g_ship_p3:r, g_ship_p4:r, 80091C24:r |  |
| 8004069C |  | 114 | 4 | T | 8001812C, 80026C00 | 800396B4, 8003AD60, 8003AFC8, 8003BC14… |  |  |
| 80040864 |  | 72 | 4 | T | 8001CEC4, PlaySfx | 80038AD8, 80039A18, 8003B23C, 8003CF94… |  |  |
| 80040984 |  | 36 | 1 | T |  | 8003C168, 80040A14, 80043A08 | 800923F9:r, g_ship_p4:r, g_ship_p3:r | funkcja liściowa; zawiera switch (tablica skoków) |
| 80040A14 |  | 746 | 2 | - | 80020CF8, 80040984, 80043AE8, PlaySfx | 800402CC | g_ship_p1:r, 800AA010:r, g_numPlayers:r, g_ship_p2:r, 800AA014:r, g_ship_p3:r | zawiera switch (tablica skoków); rozbudowana logika warunkowa |
| 800415BC |  | 373 | 2 | T | 80030A1C, 80043AE8 | 800402CC | g_ship_p1:r, 800AA010:r, g_numPlayers:r, g_ship_p2:r, 800AA014:r, g_ship_p3:r | rozbudowana logika warunkowa |
| 80041B90 |  | 687 | 4 | - | 80014C30, 8001812C, 80019CE0, 80019E2C, 80019F90, 8001CA78, 8001CEC4, 8001CFAC… | 80038AD8 | 8008A9D0:r, 8008A98C:r, 800A0F34:rw, g_dlWrite:r, g_gameType:r, g_ship_p1:r | rozbudowana logika warunkowa |
| 8004264C |  | 55 | 2 | T |  | 80042764 | 800A9F08:r | funkcja liściowa; zawiera switch (tablica skoków) |
| 80042728 |  | 15 | 2 | T |  | 80036A40, 80042764 |  | funkcja liściowa; zawiera switch (tablica skoków) |
| 80042764 |  | 705 | 3 | T | 80020CF8, 8004264C, 80042728, 8007006C, PlaySfx | 80023838, 800263EC, 8002682C, 8003833C… | g_shipArray:r, g_ship_p1:r, 800AA010:r, g_numPlayers:r, g_ship_p2:r, 800AA014:r | zawiera switch (tablica skoków); rozbudowana logika warunkowa |
| 80043268 |  | 180 | 0 | - | 80042764, 80069D00, 8007006C, 800700A8 | RaceUpdate | g_shipArray:r, 8008A98C:r, g_ship_p1:r, g_ship_p2:r, g_ship_p3:r, g_ship_p4:r |  |
| 80043538 |  | 117 | 1 | T |  | 800368E0, FrontendUpdate | 80091C22:rw, 80092394:rw | funkcja liściowa |
| 8004370C |  | 146 | 4 | T |  | 80034D64, FrontendUpdate, 8006F508 |  | funkcja liściowa; zawiera switch (tablica skoków) |
| 80043954 |  | 45 | 1 | T |  | 80038AD8, 8003B23C, 8003DE8C, 80041B90 | 8008A98C:r | funkcja liściowa |
| 80043A08 |  | 56 | 2 | T | 8001CFAC, 80040984 | 80027228, 80027514, PadUpdateAndCheats, 800402CC | 800C5B78:r | zawiera switch (tablica skoków) |
| 80043AE8 |  | 10 | 0 | T |  | 80040A14, 800415BC | 80091E90:rw | mała funkcja liściowa |
| 80043B10 |  | 36 | 4 | T |  | 800456B4, 800459EC |  | funkcja liściowa |
| 80043BA0 |  | 72 | 0 | T | StreamBegin, StreamRead, WadClose, WadOpen | RaceInit | 8008A970:r, 800AD7A0:rw, 800AD7A4:w, 800AD7A8:rw, 800AD7AC:w, 800AD7B0:rw |  |
| 80043CC0 |  | 461 | 4 | - | 80019CE0, 80019E2C, 800450FC, 80048188, 8004BB10, 80066C84, 80067044, 80067F2C… | RaceRender | g_skyDlWrite:rw, g_numPlayers:r, 800A0F34:rw, g_dlWrite:r, 80096A00:r, 800969EC:r |  |
| 800443F4 |  | 372 | 4 | - | 80019CE0, 80019E2C, 8004BB10, 8006675C, 80069D00, 80069F60, 8006A3E4, 800709B0… | RaceRender | g_skyDlWrite:rw, g_numPlayers:r, 800A0F34:rw, g_dlWrite:r, g_ship_p1:r, g_ship_p2:r |  |
| 800449C4 |  | 68 | 3 | T | 8004F3A8, RenderListAddNode | RaceRender | g_skyDlWrite:rw, g_gameType:r, 800A0F34:r, g_dlWrite:r |  |
| 80044AD4 |  | 33 | 0 | T |  | RaceRender | 80097320:rw, 80097324:w, 80091E8C:rw, 80097328:rw, 800969EC:rw, 80096A00:rw | funkcja liściowa |
| 80044B58 |  | 168 | 3 | - | 8006740C, 8006A748, 80071E9C, RenderListAddNode | RaceRender | g_skyDlWrite:rw, 800A0F34:r, g_soundOff:r, 800AAE68:w, 800AAE6C:w, g_dlWrite:r |  |
| 80044DF8 |  | 193 | 2 | - |  | 8003DD00 | 8008A98C:r, 800AD7C0:w | funkcja liściowa |
| 800450FC |  | 331 | 2 | T | 80051604, 8006675C | 80043CC0 | 8008A98C:r, g_numPlayers:r, 800AA0C4:r, g_skyDlWrite:rw, 80091E78:rw |  |
| 80045628 |  | 35 | 0 | T |  | 8006C678 | 8008A988:r | funkcja liściowa |
| 800456B4 |  | 206 | 1 | - | 80014C5C, 80043B10 | RaceUpdate | 80092018:rw |  |
| 800459EC |  | 415 | 3 | - | 80014C30, 80043B10 | RaceUpdate | g_numPlayers:r, 800A9F9C:r, 800A10C2:r, g_gameType:r, g_multiFlag:r, 8009201C:rw |  |
| 80046068 |  | 620 | 3 | - | 8000A884, 8000EB18, 80086870, ReadValue, RenderListInit, StreamBegin, StreamRead | RaceStartup | 8008A970:r, 800CDE28:r, 800CBB88:r, 800A0EF8:r, 80092004:w, 800A0EE8:r |  |
| 80046A18 |  | 174 | 4 | - | 8000EB18 | RaceInit | 80091CA4:w, 8008A98C:r, g_numPlayers:r, 80091FFE:rw, 800AD948:rw, 800AE968:w | używa napisów: 'light' / 'light' |
| 80046CD0 |  | 94 | 0 | T | 80014C30, 800199B0, VecSet3 | 8006C678 | 80091FFE:r, 80091CA4:w |  |
| 80046E48 |  | 1207 | 0 | - | 80014C5C, MemCpy | RaceUpdate | 80092020:rw, g_numPlayers:r, 80091B10:r, 80092030:rw, 80092004:r, 800AD7A0:r | rozbudowana logika warunkowa |
| 80048124 |  | 25 | 0 | T | StreamBegin, TimDecompress | RaceStartup | 8008A970:r, 800AD94C:w, 800AE96C:w |  |
| 80048188 |  | 619 | 3 | - | 80026C00 | 80043CC0 | g_skyDlWrite:rw, 800AD94C:r, g_gameType:r, g_ship_p1:r, g_ship_p2:r, g_ship_p3:r |  |
| 80048B34 |  | 329 | 2 | - | 80086870, StreamBegin, StreamRead | RaceStartup | 800CDE28:r, 8008A970:r, 800CBB88:r, 800AB740:w |  |
| 80049058 |  | 15 | 1 | T |  | 80049094 |  | funkcja liściowa; zawiera switch (tablica skoków) |
| 80049094 |  | 419 | 4 | - | 80049058 | 80034D64 | 80092034:rw, 80091B10:r, g_numPlayers:r, 800A9F70:r, 80094F7E:r, 80091C28:r | zawiera switch (tablica skoków) |

## pad.c (80049720) – Wejście: pady, wibracje (Rumble Pak), wątki odczytu

| adres | nazwa | instr | par. | zw. | woła | wołana z | zmienne (R/W) | opis |
|---|---|---|---|---|---|---|---|---|
| 80049720 |  | 6 | 2 | T |  | ShipBehavior_A, 8003833C, 800388E0, 80038AD8… |  | mała funkcja liściowa |
| 80049738 |  | 10 | 2 | T |  | 80023838, 800248D8, 80026060, 800263EC… |  | mała funkcja liściowa |
| 80049760 |  | 67 | 1 | T | 8001CFAC | RaceUpdate |  |  |
| 8004986C | PlayerRumbleUpdate | 57 | 2 | T | RumbleStart, RumbleStop | GameThread, RaceUpdate, 8006C678, 8006CC4C… |  | [V] PlayerRumbleUpdate(gracz,stop): port gracza = D_800C5B20[+0x3B+4*gracz]; stop -> RumbleStop; inaczej odlicza D_8009204C[gracz] i startuje wibrację (D_8009205C[port]). |
| 80049950 | PadReadThread | 25 | 0 | - | PakUnlock, ReadPads, osRecvMesg |  | 800969B8:rw | [V] Wątek: czeka na zdarzenie SI; gdy D_800969B8 -> semafor, odczyt padów (func_8000F274). |
| 800499B4 | RumbleThread | 61 | 0 | - | 80077390, 800774F8, PakLock, PakUnlock, osRecvMesg |  |  | [V] Wątek: odbiera komunikaty; 1 -> func_800774F8 (włącz silnik), 0 -> func_80077390 (wyłącz). |
| 80049AA8 | RumbleStart | 25 | 1 | T | osSendMesg | PlayerRumbleUpdate |  | [V] RumbleStart(port): wysyła do wątku komunikat {1,port} jeśli D_800BEF40[port]. |
| 80049B0C | RumbleStop | 24 | 1 | - | osSendMesg | PlayerRumbleUpdate, RumbleInit, ContRescan |  | [V] RumbleStop(port): wysyła komunikat {0,port}. |
| 80049B6C | RumbleInit | 103 | 0 | - | 800777E0, 8007FAA0, RumbleStop, osContInit, osCreateMesgQueue, osCreateThread, osStartThread | InputInit | g_contPattern:r | [V] Tworzy kolejkę D_800BEF80 i dwa wątki: odczytu (func_80049950, prio 4) i wibracji (func_800499B4, prio 3); osContInit; dla każdego portu wykrywa Rumble Pak (func_800777E0), zapisuje D_800BEF40[port] i ustawia D_8009205C. |
| 80049D08 | ContRescan | 70 | 0 | - | 800777E0, RumbleStop, osContGetReadData, osContInit, osContStartReadData | GameThread, 80057528 | g_contPattern:r | [V] Ponowne wykrycie kontrolerów/pakietów (po monicie o Rumble Pak). |
| 80049E20 |  | 80 | 1 | - | 80077390, 800777E0, PakLock, PakUnlock | 8002D350, SchedulerThread, 8006C130, 8006C678… | 800923C9:r, g_contPattern:r |  |
| 80049F60 | PakLockInit | 22 | 0 | - | osCreateMesgQueue, osSendMesg | PakLock | 80092070:w | [V] Tworzy kolejkę semafora. |
| 80049FB8 | PakLock | 16 | 0 | - | PakLockInit, osRecvMesg | RumbleThread, 80049E20, SchedulerThread | 80092070:r | [V] Semafor dostępu do pakietu (kolejka D_800BEFC0). |
| 80049FF8 | PakUnlock | 14 | 0 | - | osSendMesg | PadReadThread, RumbleThread, 80049E20 |  | [V] Zwolnienie semafora pakietu. |

## game.c (8004A030) – Główna pętla gry (GameThread), stany gry, wyścig: update/render

| adres | nazwa | instr | par. | zw. | woła | wołana z | zmienne (R/W) | opis |
|---|---|---|---|---|---|---|---|---|
| 8004A030 |  | 44 | 0 | - | GameStateLogo, osCreateMesgQueue, osCreateThread, osSendMesg, osStartThread | 800661D4 |  |  |
| 8004A0E0 |  | 67 | 1 | T | PlaySfx | GameThread | 80092248:rw, g_trackIndex:r | zawiera switch (tablica skoków) |
| 8004A1EC | GameThread | 285 | 0 | - | 80009618, 8004A0E0, 800598A0, 8005C6C8, 8006FFD8, 8007006C, ContRescan, FrontendInit… |  | 80098230:r, 80098234:r, g_gameState:r, g_raceLoaded:rw, 80092250:rw, g_soundOff:r | [V] Główna pętla gry: czeka na komunikat klatki (D_800C31D8), w zależności od D_80092180 inicjalizuje (RaceInit/FrontendInit) lub wykonuje klatkę: stan 1 = wyścig (RaceUpdate+RaceRender), stan 4 = menu (FrontendUpdate+FrontendRender), 0 = ekran startowy. Obsługuje pauzę i monit o Rumble Pak (przycisk A). |
| 8004A660 | RaceUpdate | 1324 | 0 | - | 8001CFAC, 8001D540, 8001F710, 80037414, 8003753C, 800376B4, 800402CC, 80043268… | GameThread | 800BEFE0:rw, g_soundOff:r, 800A9EC0:w, 800CBAF4:r, g_ship_p1:r, 800CBB10:r | [V] Logika jednej klatki wyścigu: odświeża pady graczy, wibracje (func_8004986C/80049760), pozycje, ruch statków (func_8001D540, 8001F710), AI, bronie, wynik; per-gracz wątki D_800A5E2C..9F94. |
| 8004BB10 |  | 398 | 4 | T | guMtxCatL, guOrtho, guPerspective | 80043CC0, 800443F4, RaceRender | 800C5B48:r, 8000203C:r, 80002040:r, 80089FC0:r, 80002044:r, 80002048:r |  |
| 8004C148 | RaceRender | 1226 | 1 | - | 80018024, 80028AE4, 80034D64, 800368E0, 80043CC0, 800443F4, 800449C4, 80044AD4… | GameThread | 80092190:w, 800A0F34:w, g_dlWrite:w, g_gfxSeg1:r, 80002090:r, 80002098:r | [I] Rysowanie klatki wyścigu: dla każdego gracza kamera + viewport, tor (func_80017760), statki/obiekty (func_800110A0), tło (func_80011CE0), HUD. |

## trackfx (8004D470) – Efekty toru: animowane tekstury, woda/lawa, per-tor

| adres | nazwa | instr | par. | zw. | woła | wołana z | zmienne (R/W) | opis |
|---|---|---|---|---|---|---|---|---|
| 8004D470 | BuildRspTask | 77 | 4 | T |  | RenderIdleFrame, RaceRender, GameStateLogo, FrontendRender | g_gameType:r, 8009BA18:r | [V] BuildRspTask(frame,idxZadania,dlStart,dlEnd): wypełnia OSTask (typ 1 = GFX): boot=D_80004A60, ucode F3DLX (D_80005950) lub L3DEX (D_80006D80) dla zadania nr 2, dane ucode, stos DRAM D_800FF0E0, bufor wyjścia, data_ptr=dlStart, data_size=(dlEnd-dlStart)*8. |
| 8004D5A4 | GameStateLogo | 63 | 1 | T | BuildRspTask | 8004A030, GameThread | g_gfxSeg1:r | [I] Klatka stanu 0 (ekran startowy). |
| 8004D6A0 |  | 37 | 0 | T | 80019820 | RaceUpdate | 80092270:rw |  |
| 8004D734 |  | 14 | 1 | T |  | 80009E70 | 80092274:rw | funkcja liściowa |
| 8004D76C |  | 33 | 0 | T | StreamBegin, StreamRead, WadClose, WadOpen | RaceInit | 8008A970:r, 800C3438:rw, 800C31FC:w |  |
| 8004D7F0 |  | 12 | 0 | T |  | TrackLoadChunks | 80092220:w | mała funkcja liściowa |
| 8004D820 |  | 26 | 2 | T |  | 80009E70 |  | funkcja liściowa |
| 8004D888 |  | 79 | 1 | T |  | 80009E70 | 80092220:w | funkcja liściowa |
| 8004D9C4 |  | 72 | 1 | T | MemCpy | 8004DCAC | 80092220:r, 800C3438:r, 800C31FC:r |  |
| 8004DAE4 |  | 114 | 2 | T | VecSet3 | 8004DCAC | 8009229C:r |  |
| 8004DCAC |  | 88 | 0 | T | 8004D9C4, 8004DAE4 | RaceRender | 800BEFE4:rw, 80092220:r |  |
| 8004DE0C |  | 10 | 0 | T |  | TrackLoadChunks |  | mała funkcja liściowa |
| 8004DE34 |  | 95 | 1 | - | 800199B0, VecSet3 | 8004DFB0 | 800922A0:r, 800922A6:r, 800922AA:r |  |
| 8004DFB0 |  | 22 | 0 | T | 8004DE34 | RaceRender |  |  |
| 8004E008 | TrackFx_LoadAnimTex | 96 | 0 | - | ReadValue, RenderListInit, StreamBegin, StreamRead, WadClose, WadOpen | RaceInit | g_multiFlag:r, 8008A970:r | [V] Wczytuje animowane tekstury toru (ROM 0x375E50) do tablicy D_800921A8; w trybie wieloosobowym od indeksu 0xD. |
| 8004E188 |  | 33 | 0 | T | StreamBegin, StreamRead, WadClose, WadOpen | RaceInit | 8008A970:r, 800C3228:rw, 800C31F0:w |  |
| 8004E20C |  | 79 | 1 | T |  | 80009E70 | 80092224:w | funkcja liściowa |
| 8004E348 |  | 59 | 0 | T | MemCpy | 8004E9C0 | 80092224:r, 800C3228:r, 800922AC:rw, 800922B4:rw, 800922B0:r, 800C31F0:r |  |
| 8004E434 |  | 12 | 0 | T |  | TrackLoadChunks | 80092224:w | mała funkcja liściowa |
| 8004E464 |  | 309 | 2 | T | 8001CFAC, VecSet3 | 8004E938, 8004E9C0 | 800922C0:r, 800922C4:r |  |
| 8004E938 |  | 34 | 2 | T | 8004E464 | 80009E70 |  |  |
| 8004E9C0 |  | 30 | 0 | T | 8004E348, 8004E464 | RaceRender | 80092224:r |  |
| 8004EA38 |  | 54 | 0 | - | 8000FC6C, StreamBegin, StreamRead, WadClose, WadOpen | RaceInit | 8008A970:r, 800C31F4:rw, 800C3230:rw |  |
| 8004EB10 |  | 60 | 1 | T | HeapAlloc, HeapFree, MemCpy | 80009E70 | 8009222C:rw, g_heapMain:r, 800C31F8:rw |  |
| 8004EC00 |  | 39 | 1 | T |  | 80009E70 | 80092228:w | funkcja liściowa |
| 8004EC9C |  | 8 | 0 | T |  | TrackLoadChunks | 80092228:w, 8009222C:w, 800C31F8:w | mała funkcja liściowa |
| 8004ECBC |  | 56 | 0 | T | MemCpy | 8004ED9C | 80092228:r, 800C31F4:r, 800922CC:rw, 800922C8:rw, 800C3230:r |  |
| 8004ED9C |  | 55 | 0 | T | 8001CFAC, 8004ECBC, 80066A10 | RaceRender | 80092228:r, g_numPlayers:r, 8009222C:r, 800AA0C4:r, 800C31F8:r |  |
| 8004EE78 |  | 33 | 0 | T | StreamBegin, StreamRead, WadClose, WadOpen | RaceInit | 8008A970:r, 800C31D0:rw, 800C322C:w |  |
| 8004EEFC |  | 42 | 1 | T |  | 80009E70 | 80092230:w | funkcja liściowa |
| 8004EFA4 |  | 4 | 0 | T |  | TrackLoadChunks | 80092230:w | mała funkcja liściowa |
| 8004EFB4 |  | 57 | 0 | T | MemCpy | 8004F098 | 80092230:r, 800C31D0:r, 800922D4:rw, 800922D0:rw, 800C322C:r |  |
| 8004F098 |  | 12 | 0 | T | 8004EFB4 | RaceRender | 80092230:r |  |

## drawlist (8004F0C8) – Pomocnicze listy rysowania (DL), alokacja DL

| adres | nazwa | instr | par. | zw. | woła | wołana z | zmienne (R/W) | opis |
|---|---|---|---|---|---|---|---|---|
| 8004F0C8 |  | 184 | 2 | - | 80014FE4, 80019E2C, 80019F54, RenderListAdd, RenderListFlush, RenderListReset | RaceRender | 800A5E30:r, 800A0F34:rw, g_dlWrite:r, 800AAF60:rw |  |
| 8004F3A8 |  | 165 | 2 | T | 8000E2E4, 80019820, 800199B0, 80019CE0, 80019E2C, HeapFree, VecSet3 | 800449C4 | 8009BA18:r, 80091E04:r, 80091C98:r, 80091C9C:r, 800922DC:rw, g_heapMain:r |  |
| 8004F63C |  | 9 | 1 | T |  | 80015CA0 |  | mała funkcja liściowa |
| 8004F660 | RenderListReset | 33 | 1 | T |  | DrawShips, DrawBackground, DrawTrackForPlayer, 800286D0… | g_rlNodePool:w | [V] Zeruje kubełki materiałów listy: ustawia wskaźnik DL materiału z tablicy D_800A5198[start+i]+0x20, zeruje pulę węzłów D_800C4628=D_800C3440. |
| 8004F6E4 | RenderListInit | 43 | 3 | T | HeapAlloc, RenderListReset | TrackLoadChunks, 80012374, RaceStartup, RaceInit… | g_heapMain:r | [V] RenderListInit(list,startIndex,count) (n64render.c): alokuje count*12 B węzłów i bufor 0x320 B (G_TEXTURE+ENDDL), resetuje. |
| 8004F790 | RenderListFlush | 168 | 2 | T |  | DrawShips, DrawBackground, 800286D0, 800368E0… |  | [I] Przechodzi kubełki materiałów i emituje do bufora DL polecenia (G_DL, kolory, mieszanie), po jednym nagłówku materiału na kubełek; obsługuje tryb przezroczysty (negacja znacznika). |
| 8004FA30 | RenderListAdd | 53 | 3 | T |  | DrawShips, DrawBackground, 800286D0, 80038AD8… | g_rlNodePool:rw | [V] Dodaje do kubełków listy pozycje (materiał, wskaźnik DL, znacznik) z puli węzłów (12 B: następny, znacznik, DL). |
| 8004FB04 | RenderListAddNode | 19 | 0 | - |  | DrawObjectLists, BuildTrackDL, 80043CC0, 800443F4… |  | [I] Wstawia pojedynczy węzeł do kubełka (pisane ręcznie w asemblerze). |
| 8004FB50 |  | 85 | 0f | - | 80076860 | 80050BA4 | 800021A8:r, 800021B0:r, 800C4658:r, 800021B4:r, 800021B8:r | liczy na floatach |
| 8004FCA4 |  | 90 | 0f | - | 80076860, 8007F7E0 | 80050BA4 | 800021C0:r, 800021C8:r, 800021CC:r, 800C465C:r, 800021D0:r, 800021D8:r | liczy na floatach |
| 8004FE0C |  | 339 | 0 | T |  | 80050BA4 | 800C4660:r | funkcja liściowa |
| 80050358 |  | 453 | 0f | T |  | 80050BA4, 800550A8 | 800021E0:r, 800021E4:r, 800C4660:r, 800021E8:r, 800021EC:r, 800021F0:r | funkcja liściowa; liczy na floatach |

## plasma.c (80050A6C) – Efekt plazmy / tła

| adres | nazwa | instr | par. | zw. | woła | wołana z | zmienne (R/W) | opis |
|---|---|---|---|---|---|---|---|---|
| 80050A6C |  | 78 | 4 | - |  | 80050CD0 | 800C5068:r, 800C4658:r, 800C465C:r | funkcja liściowa |
| 80050BA4 |  | 75 | 0 | T | 8004FB50, 8004FCA4, 8004FE0C, 80050358, 800550A8, 80086870, HeapAlloc | FrontendInit | g_heapMain:r, 800C5068:rw, 800C4660:rw, 800C4658:w, 800C465C:w | używa napisów: 'plasma.c' |
| 80050CD0 |  | 144 | 0f | - | 80050A6C, 8007F7E0, 80087B50 | FrontendUpdate | 800922F0:rw, 80002278:r, 800922F4:rw, 8000227C:r, 800922FC:rw, 80092300:rw | liczy na floatach |
| 80050F10 |  | 107 | 1 | - | 8005960C | RenderFrontendFrame, FrontendUpdate |  |  |
| 800510BC |  | 338 | 0 | T |  | 8005AC14 |  | funkcja liściowa |
| 80051604 |  | 175 | 1 | - | 80014C5C | 800450FC | 800C4630:rw, 800C4634:rw, 80092314:rw, 800C4638:rw |  |

## frontend.c (800518C0) – Menu (frontend): wybór gry, statków, toru, opcje, zapis

| adres | nazwa | instr | par. | zw. | woła | wołana z | zmienne (R/W) | opis |
|---|---|---|---|---|---|---|---|---|
| 800518C0 |  | 7 | 1 | T |  | 80052C60, 8005318C, 800539A0, 800541CC… | 800923C4:r, 800C5908:w | mała funkcja liściowa |
| 800518DC |  | 625 | 3 | - | 8000F194, 80049720, 80063C08, 8007006C, DrawButton, DrawTextBox, HeapFree, PlaySfx… | 80052B3C | 800C5908:rw, 800923C4:r, 8009238C:rw, 800972F8:r, 80092328:w, 800923AC:r | używa napisów: 'CONTINUE' / 'ACCEPT' / 'SELECT'; zawiera switch (tablica skoków) |
| 800522A0 |  | 37 | 1 | T | ErrorHang | RenderFrontendFrame | 80092330:r, 8009232C:r, 800950B4:rw, 80092320:r | używa napisów: 'MaxLength < FRONTEND_DLIST_S' / 'frontend.c' |
| 80052334 | FrontendRender | 514 | 1 | - | 8005C770, 8005CA30, 8005DFF0, 800624DC, 80063EC0, 8006448C, BuildRspTask, RenderFrontendFrame… | GameThread | 800923FC:r, 80092404:r, 800A0F34:w, g_dlWrite:w, g_gfxSeg1:r, 80002558:r | [I] Rysowanie menu. |
| 80052B3C |  | 73 | 4 | - | 800518DC, DrawTextShadow | 80052C60, 800541CC, 800542A4, 80054878… |  |  |
| 80052C60 |  | 120 | 1 | T | 800518C0, 80052B3C, 8005318C | FrontendUpdate | 80094D16:r, 80094E4A:r, 80094F7E:r, 80092390:r, 800AA020:w, g_gameType:rw |  |
| 80052E40 | StartRace | 211 | 0 | - | 80008F84, 80009008, ErrorHang | 800541CC, 80055BC0, 80055C78, 80055EF4… | g_ship_p1:rw, g_ship_p2:rw, g_ship_p3:rw, g_ship_p4:rw, frontendOptions_g:rw, g_numPlayers:r | [V] StartRace(opcje): kopiuje wybór z menu do frontendOptions_g (D_800C5B20): drużyna, klasa, numPlayers (+0x10, max 4), statki graczy -> D_800A5E2C/9F8C/9F90/9F94 (-1 = brak), layout ekranu; assert-y z frontend.c; ustawia D_80092180=1 (stan: wyścig) i D_8008A9D8=0 (wyścig niezainicjowany). |
| 8005318C |  | 517 | 1 | T | 800518C0, PlaySfx | 80052C60, 800541CC, 800542A4, 80054878… | g_pad1Buttons:rw, 800C5070:rw, 800C5904:rw, 800C5908:rw, 800C590C:r, 80092390:rw | rozbudowana logika warunkowa |
| 800539A0 |  | 523 | 2 | T | 800518C0, PlaySfx | 80057528 | g_pad1Buttons:rw, 800C5904:rw, 800C5908:rw, 800C590C:r, 80092390:rw, 80092398:rw | rozbudowana logika warunkowa |
| 800541CC |  | 54 | 1 | - | 800518C0, 80052B3C, 8005318C, StartRace | FrontendUpdate | 80092390:r, g_soundOff:w |  |
| 800542A4 |  | 177 | 1 | - | 800518C0, 80052B3C, 8005318C | FrontendUpdate | 80092390:r, 80092374:r |  |
| 80054568 |  | 36 | 0 | T |  | 80054900, FrontendUpdate | 80092F14:r, 800C5B7E:w | funkcja liściowa |
| 800545F8 |  | 10 | 0 | T |  | FrontendUpdate, 80062240 | 80092390:r, 800C58FC:w | mała funkcja liściowa |
| 80054620 |  | 16 | 0 | T |  | 80062240 | 80092390:r, 800C58FF:r, 8008AA94:w | funkcja liściowa |
| 80054660 |  | 48 | 0 | T | 80008FC0, 80008FE4 | 8005D6F0 | 800C5F08:w, 800C5F10:w, 800C5F0C:w |  |
| 80054720 |  | 50 | 0 | T | 80008FC0, 80008FE4 | 8005D6F0 | 800C5F08:r, 800C5F13:r, 800C5F0F:r |  |
| 800547E8 |  | 36 | 0 | T |  | 80054900 | 800C5B7E:r, 80092F14:w | funkcja liściowa |
| 80054878 |  | 34 | 1 | - | 800518C0, 80052B3C, 8005318C | FrontendUpdate | 80092390:r |  |
| 80054900 |  | 354 | 1 | - | 800518C0, 80052B3C, 8005318C, 80054568, 800547E8, 8005BFD4, DrawTextBox | FrontendUpdate | 80094F7E:r, 80091C28:r, 80092390:r, 800ABD58:r, 80092F09:w | używa napisów: 'WEAPONS' / 'DEFAULT VIEW' / 'CATCH UP'; zawiera switch (tablica skoków) |
| 80054E88 |  | 32 | 1 | T |  | 80055204, 8005544C, 80055694, 800558E0 |  | funkcja liściowa; zawiera switch (tablica skoków) |
| 80054F08 |  | 31 | 3 | T |  | 80059F58, 8006CDB0 |  | funkcja liściowa |
| 80054F84 |  | 29 | 2 | T |  | 80056F7C, 80059F58 |  | funkcja liściowa |
| 80054FF8 |  | 44 | 0 | T |  | 800571DC, 80059F58 | 8009351D:rw | funkcja liściowa |
| 800550A8 |  | 65 | 0 | T | 80050358 | 80050BA4, 80059F58 | 800C5B88:rw |  |
| 800551AC |  | 22 | 2 | T |  | 800570AC, 80059F58 |  | funkcja liściowa |
| 80055204 |  | 146 | 1 | - | 800361B4, 800518C0, 80052B3C, 8005318C, 80054E88 | FrontendUpdate | 80092390:r, 800AA020:w, g_gameType:w, 800923C8:w, 80092324:r | używa napisów: 'CURRENT AWARD' / 'BRONZE' / 'SILVER' |
| 8005544C |  | 146 | 1 | - | 800361B4, 800518C0, 80052B3C, 8005318C, 80054E88 | FrontendUpdate | 80092390:r, 800AA020:w, g_gameType:w, 800923C8:w, 80092324:r | używa napisów: 'CURRENT AWARD' / 'BRONZE' / 'SILVER' |
| 80055694 |  | 147 | 1 | - | 800361B4, 800518C0, 80052B3C, 8005318C, 80054E88 | FrontendUpdate | 80092390:r, 800AA020:w, g_gameType:w, 800923C8:w, 80092324:r | używa napisów: 'CURRENT AWARD' / 'BRONZE' / 'SILVER' |
| 800558E0 |  | 147 | 1 | - | 800361B4, 800518C0, 80052B3C, 8005318C, 80054E88 | FrontendUpdate | 80092390:r, 800AA020:w, g_gameType:w, 800923C8:w, 80092324:r | używa napisów: 'CURRENT AWARD' / 'BRONZE' / 'SILVER' |
| 80055B2C |  | 37 | 1 | - | 800518C0, 80052B3C, 8005318C | FrontendUpdate | 80092390:r, 800C5B24:w |  |
| 80055BC0 |  | 46 | 1 | T | 800518C0, 80052B3C, 8005318C, 8006280C, StartRace | FrontendUpdate | 80092390:r, frontendOptions_g:w, g_soundOff:w |  |
| 80055C78 |  | 52 | 1 | - | 80052B3C, 8005318C, 80055D48, StartRace | FrontendUpdate | 800923C8:rw, 80092390:r, g_soundOff:w, frontendOptions_g:w, 8009238C:w |  |
| 80055D48 |  | 107 | 2 | T |  | 80055C78, 80055EF4, 80057368, 80057444… | 800C5B36:r | funkcja liściowa |
| 80055EF4 |  | 52 | 1 | - | 80052B3C, 8005318C, 80055D48, StartRace | FrontendUpdate | 800923C8:rw, 80092390:r, g_soundOff:w, frontendOptions_g:w, 8009238C:w |  |
| 80055FC4 |  | 219 | 2 | T | DrawText, DrawTextShadow | 80056EB4 |  | używa napisów: 'WELL DONE!' / 'YOU HAVE QUALIFIED ON ALL' / 'THE RACE CHALLENGES.' |
| 80056330 |  | 213 | 2 | T | DrawTextShadow | 80056FE4 |  | używa napisów: 'WELL DONE!' / 'YOU HAVE GOLD QUALIFICATIONS' / 'ON THE FIRST SIX RACE' |
| 80056684 |  | 81 | 2 | - | DrawTextShadow | 80057114 |  | używa napisów: 'SUPER COMBO' / 'CHALLENGES OPENED!' / 'WELL DONE FSOOO PILOT' |
| 800567C8 |  | 97 | 2 | - | DrawTextShadow | 80057250 |  | używa napisów: 'ALL GOLD MEDALS' / 'AWARDED!' / 'YOU CAN NOW CLASS' |
| 8005694C |  | 12 | 2 | T |  | 80056A20 |  | mała funkcja liściowa |
| 8005697C |  | 41 | 2 | T | Sprintf | 80056A20, 800592C0 | g_numPlayers:r | używa napisów: 'CPU%i' |
| 80056A20 |  | 293 | 1 | - | 80035B30, 80052B3C, 8005694C, 8005697C, 8005960C, DrawText, DrawTextShadow, Sprintf | 80059094 | g_shipArray:r, 8009240C:w | używa napisów: '%d OF %d' / 'RACES COMPLETE' |
| 80056EB4 |  | 50 | 1 | T | 80008E5C, 80008F84, 8005318C, 80055FC4 | FrontendUpdate | 800923D0:rw, 80092390:r, 8009238C:w, 800C5B84:r |  |
| 80056F7C |  | 26 | 1 | T | 80054F84 | FrontendUpdate | 8009238C:w, 8009398C:r |  |
| 80056FE4 |  | 50 | 1 | T | 80008E5C, 80008F84, 8005318C, 80056330 | FrontendUpdate | 800923D0:rw, 80092390:r, 8009238C:w, 800C5B84:r |  |
| 800570AC |  | 26 | 1 | T | 800551AC | FrontendUpdate | 8009238C:w, 80093A8C:r |  |
| 80057114 |  | 50 | 1 | T | 80008E5C, 80008F84, 8005318C, 80056684 | FrontendUpdate | 800923D0:rw, 80092390:r, 8009238C:w, 800C5B84:r |  |
| 800571DC |  | 29 | 1 | T | 80054FF8 | FrontendUpdate | 8009238C:w, 800923A4:w, 80093B8C:r |  |
| 80057250 |  | 70 | 1 | T | 80008E5C, 80008F84, 8005318C, 800567C8 | FrontendUpdate | 800923A4:rw, 800923D0:rw, 80092390:r, 800C5B89:w, 8009238C:w, 800C5B84:r |  |
| 80057368 |  | 55 | 1 | - | 80052B3C, 8005318C, 80055D48, StartRace | FrontendUpdate | 800923C8:rw, 80092390:r, g_soundOff:w, frontendOptions_g:w, 8009238C:w |  |
| 80057444 |  | 55 | 1 | - | 80052B3C, 8005318C, 80055D48, StartRace | FrontendUpdate | 800923C8:rw, 80092390:r, g_soundOff:w, frontendOptions_g:w, 8009238C:w |  |
| 80057520 |  | 2 | 1 | - |  | FrontendUpdate |  | mała funkcja liściowa |
| 80057528 |  | 1755 | 1 | - | 800518C0, 80052B3C, 800539A0, 8005A258, 8005A314, 8005A3F4, 80078170, 800783D0… | FrontendUpdate | 800950C8:rw, 800950D0:rw, 80092390:r, 800950C4:rw, 800C5904:r, 800950BC:rw | używa napisów: 'LOAD INFORMATION' / 'SAVE INFORMATION' / 'CONTROLLER PAK'; zawiera switch (tablica skoków); rozbudowana logika warunkowa |
| 80059094 |  | 139 | 1 | T | 800518C0, 8005318C, 80056A20, DrawTextBox, DrawTextShadow, PlaySfx | FrontendUpdate | 800950D4:rw, 8009238C:w, 800AA020:w, g_gameType:w, 800C5B9C:r, 800950D8:rw | używa napisów: 'QUIT LEAGUE' |
| 800592C0 |  | 97 | 1 | - | 8002CF44, 800518C0, 80052B3C, 8005318C, 8005697C, ErrorHang | FrontendUpdate | 80092390:r, 8009240C:r | używa napisów: 'frontend.c' |
| 80059444 |  | 114 | 3 | T | 80086870, ErrorHang, HeapAlloc, StreamBegin, StreamRead, TimDecompress | 800598A0, FrontendInit | 8008A970:r, 800C5900:r, g_heapMain:r | używa napisów: 'frontend.c' / 'sprites'; zawiera switch (tablica skoków) |
| 8005960C |  | 165 | 4 | T |  | 80050F10, 80056A20, 8005A45C, 8005AADC… | 800923B4:r, 800923B8:r, 80092334:r, 800923B0:r, 80092338:r, 8009233C:r | funkcja liściowa; zawiera switch (tablica skoków) |
| 800598A0 |  | 60 | 0 | T | 800192A0, 80059444, ErrorHang, HeapAlloc, WadOpen2 | GameThread | 80092320:r, g_heapMain:r, 8009232C:w, 8008A970:w, 800923B4:w, 800923B8:w | używa napisów: 'frontend.c' / 'FrontendDList' |
| 80059990 |  | 11 | 0 | T |  | 8005A258 | 800C5118:w | mała funkcja liściowa |
| 800599BC |  | 136 | 0 | - |  | 8005A258 | 80094F7E:r, 8009BC90:r | funkcja liściowa |
| 80059BDC |  | 5 | 0 | T |  | 8005A258 | 80092B14:r, 800C5122:w | mała funkcja liściowa |
| 80059BF0 |  | 82 | 0 | T |  | 8005A258 |  | funkcja liściowa |
| 80059D38 |  | 11 | 0 | T |  | 8005A314 | 800C5118:r | mała funkcja liściowa |
| 80059D64 |  | 120 | 0 | T |  | 8005A314 | 8009BC90:w, 8008A99A:w | funkcja liściowa |
| 80059F44 |  | 5 | 0 | T |  | 8005A314 | 800C5122:r, 80092B14:w | mała funkcja liściowa |
| 80059F58 |  | 104 | 0 | - | 80054F08, 80054F84, 80054FF8, 800550A8, 800551AC | 8005A0F8 |  |  |
| 8005A0F8 |  | 88 | 0 | T | 80059F58 | 8005A314 |  |  |
| 8005A258 |  | 47 | 4 | T | 80059990, 800599BC, 80059BDC, 80059BF0, 8008562C | 80057528 | 800C5678:r |  |
| 8005A314 |  | 56 | 4 | T | 80059D38, 80059D64, 80059F44, 8005A0F8, 8008562C | 80057528, 8005A45C | 800C5678:r |  |
| 8005A3F4 |  | 26 | 0 | T | 80085BA0 | 80057528, 8005A45C, 80062CF0, 800630C8 |  |  |
| 8005A45C |  | 305 | 0 | T | 8005960C, 8005A314, 8005A3F4, 8005C6C8, 800723F0, 800783D0, osContGetReadData, osContStartReadData… | FrontendUpdate | 800950DC:rw, 800C5080:rw, 800C5084:rw, 800950E0:rw, 800C5088:w, 800950E4:rw |  |
| 8005A920 |  | 111 | 0 | T |  | FrontendUpdate | 80094D16:w, 80094E4A:w, 80094F7E:w, 8009351D:w, 800950B2:w | funkcja liściowa |
| 8005AADC |  | 78 | 0 | T | 8005960C, DrawTextShadow | FrontendUpdate | g_contPattern:r, 80092330:rw | używa napisów: 'NO CONTROLLER DETECTED.' / 'PLEASE TURN OFF THE' / 'POWER INSERT A' |
| 8005AC14 |  | 432 | 0 | T | 800192A0, 80019780, 80019820, 80026F80, 800510BC, 8005960C, 8005BFD4, 8006AD10… | FrontendUpdate | 800950EC:rw, 80092330:rw, 800950F0:rw, 8008A970:rw, g_heapA:r, 800AA030:w | używa napisów: 'WARNING' / 'WARNING' / 'THERE IS NO CONTROLLER' |
| 8005B2D4 | FrontendUpdate | 579 | 0 | T | 80008E5C, 80008FC0, 80008FE4, 80043538, 8004370C, 80050CD0, 80050F10, 80052C60… | GameThread | 8009238C:r, 800923C9:r, 8009232C:r, 80092330:rw, 800950FC:rw, 800950F8:rw | [I] Logika jednej klatki menu. |
| 8005BBE0 |  | 148 | 0 | - | 8001CFAC, StartRace | 8005BE30 | g_soundOff:w, 800AA020:rw, g_gameType:w, 800AA03C:w |  |
| 8005BE30 |  | 105 | 1 | T | 8005960C, 8005BBE0, 8005BFD4, DrawTextShadow, PlaySfx | FrontendUpdate | 80095112:rw, 80095110:rw, g_pad1Buttons:r, 8008A978:w, 8009238C:w, 80092390:w |  |
| 8005BFD4 |  | 5 | 0 | T |  | 8002D350, 80054900, 8005AC14, 8005BE30… | 80095114:r | mała funkcja liściowa |
| 8005BFE8 |  | 10 | 0 | T |  | 8002D350, FrontendUpdate | 80095114:rw | mała funkcja liściowa |
| 8005C010 |  | 108 | 0 | - | ReadValue, RenderListInit, StreamBegin, StreamRead, WadOpen2 | FrontendInit | 800C5900:r, 8008A970:r, 800C56C0:w, 800CBAF0:r |  |
| 8005C1C0 |  | 42 | 0 | T |  | FrontendInit | 800C5B88:w | funkcja liściowa |
| 8005C268 |  | 72 | 0 | - | 80086870, ErrorHang, HeapAlloc, StreamBegin, StreamRead, WadClose, WadOpen | FrontendInit | 8008A970:r, 80092378:rw, 800C509C:w, g_heapMain:r, 80092374:rw | używa napisów: 'frontend.c' / 'spinningMedal' |
| 8005C388 | FrontendInit | 208 | 0 | - | 800192A0, 80019820, 8002C588, 80050BA4, 80059444, 8005C010, 8005C1C0, 8005C268… | GameThread | g_heapMain:r, 80092320:w, 8009232C:w, 8008A970:rw, 800C5900:rw, 800923AC:rw | [I] Inicjalizacja menu (D_8008A9DC=0 w stanie 4). |
| 8005C6C8 |  | 42 | 0 | T | HeapInit | GameThread, 8005A45C | g_heapRace:r, 8009234C:w, 80092350:w, 80092354:w, 80092358:w, 8009235C:w |  |
| 8005C770 |  | 176 | 2 | T | 800199B0, 80019CE0, 80019E2C, RenderListAdd, RenderListFlush, RenderListReset, VecSet3 | FrontendRender | 80092390:rw, 800C5B84:r, 800923CC:rw, 800A0F34:rw, g_dlWrite:r |  |
| 8005CA30 |  | 153 | 4 | T | 800199B0, 80019CE0, 80019E2C, ErrorHang, RenderListAdd, RenderListFlush, RenderListReset, VecSet3 | FrontendRender | 80092390:rw, 800923CC:rw, 800923CE:r, 800A0F34:rw, g_dlWrite:r | używa napisów: 'playerNum < 0' / 'frontend.c'; zawiera switch (tablica skoków) |
| 8005CC94 |  | 284 | 1 | - | 800356C8, 80052B3C, 8005318C, 8005BFD4, DrawText, DrawTextShadow, FormatTime | FrontendUpdate | 80092390:r, 800ABD58:r, 80094D16:r, 80091C2A:r | używa napisów: 'BEST LAP TIMES' / 'AURICOM' / 'FEISAR'; zawiera switch (tablica skoków) |
| 8005D104 |  | 379 | 1 | - | 800356C8, 80052B3C, 8005318C, 8005BFD4, DrawText, DrawTextShadow, FormatTime | FrontendUpdate | 80092390:r, 800ABD58:r, 80094D16:r, 80091C2A:r | używa napisów: 'BEST RACE TIMES' / 'BEST LAP TIMES' / 'AURICOM'; zawiera switch (tablica skoków) |
| 8005D6F0 |  | 442 | 1 | - | 80008E5C, 80008F84, 80008FC0, 80008FE4, 800361B4, 800518C0, 80052B3C, 8005318C… | FrontendUpdate | 80092390:r, 800ABD58:r, 800C5B8C:w, 80092A54:r, 800C5B94:r, 800972F8:rw | używa napisów: 'BANG ON' / 'BANG ON' / '[%s]' |
| 8005DDD8 |  | 54 | 0 | T | 80086870, StreamBegin, StreamRead | FrontendInit | 800C5900:r, 8008A970:r |  |
| 8005DEB0 |  | 80 | 0 | - | 800788D0, StrCpy | 8005FF5C | 80003538:r, 8000353C:r, 80003540:r, 80003544:r |  |
| 8005DFF0 |  | 396 | 4 | T | guMtxCatL, guOrtho, guPerspective | FrontendRender | 80092408:r, 80003548:r, 8000354C:r, 80089FC0:r, 80003550:r, 80003554:r |  |
| 8005E620 |  | 124 | 0 | T |  | 8005E810, 8005FF5C | 800923FC:r, 80092404:r, 80092408:r | funkcja liściowa |
| 8005E810 |  | 415 | 1 | T | 8005E620, PlaySfx | 8005EE8C | 80094E4A:r, 80091C29:r, 800923FC:rw, 80092404:rw, 80092400:rw |  |
| 8005EE8C |  | 1042 | 2 | - | 8000F5F4, 8002C464, 8002CF44, 800361B4, 8005BFD4, 8005E810, DrawText, DrawTextBox… | 8005FF5C | 80094E4A:r, 80091C29:r, 80092410:r, 800ABD58:r | używa napisów: 'WAITING FOR OTHER' / 'PLAYERS TO JOIN' / 'WAITING FOR OTHER'; zawiera switch (tablica skoków) |
| 8005FED4 |  | 34 | 1 | T | ErrorHang | 8005FF5C |  | używa napisów: 'TRUE == FALSE' / 'frontend.c'; zawiera switch (tablica skoków) |
| 8005FF5C |  | 342 | 1 | - | 8005BFD4, 8005DEB0, 8005E620, 8005EE8C, 8005FED4, DrawTextShadow, PlaySfx, StartRace… | FrontendUpdate | 80095118:rw, 80092410:rw, g_contPattern:r, 800923FC:rw, 8009238C:w, 80092400:rw | zawiera switch (tablica skoków) |
| 800604B4 |  | 1162 | 2 | - | 80035650, 800356C8, 800361B4, 80052B3C, DrawText, DrawTextShadow | 800616DC, 80061910, 80061BE8, 80061ED0 | 800923AC:r, 80092374:r, 80095128:rw | używa napisów: 'FEISAR' / 'AG SYSTEMS' / 'AURICOM'; zawiera switch (tablica skoków) |
| 800616DC |  | 141 | 1 | T | 800361B4, 8005318C, 80055D48, 800604B4, StartRace | FrontendUpdate | 800923C8:rw, 8009511C:r, 80095120:r, 80095124:r, frontendOptions_g:rw, g_soundOff:w | używa napisów: 'FINISH 2ND' / 'FINISH 3RD' |
| 80061910 |  | 182 | 1 | - | 800361B4, 8005318C, 80055D48, 800604B4, FormatTime, StartRace | FrontendUpdate | 800923C8:rw, 8009511C:r, 80095120:r, 80095124:r, frontendOptions_g:rw, g_soundOff:w |  |
| 80061BE8 |  | 186 | 1 | - | 800361B4, 8005318C, 80055D48, 800604B4, Sprintf, StartRace | FrontendUpdate | 800923C8:rw, 8009511C:r, 80095120:r, 80095124:r, frontendOptions_g:rw, g_soundOff:w | używa napisów: 'DESTROY %i' |
| 80061ED0 |  | 220 | 1 | - | 800361B4, 8005318C, 80055D48, 800604B4, Sprintf, StartRace | FrontendUpdate | 800923C8:rw, 8009511C:r, 80095120:r, 80095124:r, frontendOptions_g:rw, g_soundOff:w | używa napisów: 'DESTROY %i' / 'FINISH 2ND' / 'FINISH 3RD' |
| 80062240 |  | 167 | 1 | - | 800518C0, 80052B3C, 8005318C, 800545F8, 80054620, 8005960C, 8005BFD4, DrawTextShadow… | FrontendUpdate | 80092390:r, 8008AA94:rw, 80092398:r, 800ABD58:r, 80092B0C:r | używa napisów: 'CONFIG %i' |
| 800624DC |  | 204 | 2 | T | 800199B0, 80019CE0, 80019E2C, RenderListAdd, RenderListFlush, RenderListReset, VecSet3 | FrontendRender | 80092398:rw, 800C56E4:r, 800923A0:r, 8009239C:r, 800A0F34:rw, g_dlWrite:r |  |
| 8006280C |  | 313 | 2 | - | DrawText | 80055BC0 |  | używa napisów: 'THRUST' / 'TOP SPEED' / 'TURNING ABILITY' |
| 80062CF0 |  | 75 | 1 | T | 8005A3F4, 80080C50, 80086A00, osContGetReadData, osContStartReadData, osRecvMesg | FrontendUpdate | 8009BC7A:r, 800C5F14:rw, 800923A8:w, 800923F0:r, 800AA108:r |  |
| 80062E1C |  | 171 | 2 | - | 8000F148 | 80063274 |  | zawiera switch (tablica skoków) |
| 800630C8 |  | 107 | 0 | T | 8005A3F4, 80078170, DrawButton, DrawText, DrawTextShadow | 80063274 | 80092330:rw, 800AA108:r, 800C5F14:w | używa napisów: 'THERE IS A PROBLEM WITH' / 'THE CONTROLLER PAK' / 'ON PORT 1.' |
| 80063274 |  | 613 | 1 | T | 8005960C, 80062E1C, 800630C8, 8007B160, 80080C50, 80083BC0, 80086A00, DrawButton… | FrontendUpdate | 80095135:rw, 8009513C:rw, 80092330:rw, 800AA108:rw, 800C5098:rw, 800923F8:rw | używa napisów: 'THERE IS A PROBLEM WITH' / 'THE CONTROLLER PAK' / 'ON PORT 1.' |
| 80063C08 |  | 22 | 0 | T |  | 800518DC | 80096704:r, 80096708:r, 80096710:w | funkcja liściowa |
| 80063C60 |  | 152 | 1 | - | 80008E5C, 80008F84, 800361B4, 80052B3C, 8005318C, DrawTextShadow | FrontendUpdate | 80096710:rw, 80096714:rw, 800C590C:r, 8009670C:r, 80096700:r, 80096704:r | używa napisów: 'WIPEOUT 64' / 'COPYRIGHT PSYGNOSIS' / '1998' |
| 80063EC0 |  | 371 | 4 | - | 8000E2E4, 80018024, 800199B0, 80019CE0, 80019E2C, HeapFree, RenderListAddNode, RenderListReset… | FrontendRender | 800923CC:rw, 80092390:rw, 800A0F34:rw, 80092354:r, g_heapMain:r, 80092358:r |  |
| 8006448C |  | 279 | 2 | - | 8000E2E4, 80018024, 800199B0, 80019CE0, 80019E2C, ErrorHang, HeapFree, RenderListAddNode… | FrontendRender | 800923CC:rw, 8009240C:r, 800A0F34:rw, 800923F9:r, g_ship_p4:r, g_ship_p3:r | używa napisów: 'frontend.c'; zawiera switch (tablica skoków) |
| 800648E8 |  | 2 | 0 | - |  |  |  | mała funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 800648F0 |  | 132 | 0 | T |  | RaceInit | g_trackIndex:r | funkcja liściowa |
| 80064B00 |  | 18 | 1 | T |  | 80064B48, SetupPlayerView_A, SetupPlayerView_B |  | funkcja liściowa |
| 80064B48 |  | 425 | 2 | - | 8000AA5C, 80018024, 80019CE0, 80019E2C, 80064B00, 80076394, RenderListAddNode, RenderListReset… |  | 80003C24:r, 80003C28:r, 80003C2C:r, g_skyDlWrite:rw, 80096988:r, 800A0F34:rw | brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 800651EC | SetupPlayerView_A | 425 | 2 | - | 8000AA5C, 80018024, 80019CE0, 80019E2C, 80064B00, 80076394, RenderListAddNode, RenderListReset… | RaceRender | 80003C30:r, 80003C34:r, 80003C38:r, g_skyDlWrite:rw, 80096988:r, 800A0F34:rw | [I] Wołane w pętli graczy z RaceRender dla widoku normalnego. |
| 80065890 | SetupPlayerView_B | 200 | 2 | - | 80018024, 80019CE0, 80019E2C, 80064B00, 80076394, RenderListAddNode, RenderListReset, VecSet3… | RaceRender | 80003C3C:r, 80003C40:r, 80003C44:r, g_skyDlWrite:rw, 80096988:r, 800A0F34:rw | [I] Wołane w pętli graczy z RaceRender (po ustawieniu viewportu) dla drugiego rodzaju widoku (D_… ==2). |
| 80065BB0 | EntryBoot | 24 | 0 | - | osCreateThread, osInitialize, osStartThread |  |  | [V] osInitialize + utworzenie wątku (prio 10) z funkcją BootThread. |
| 80065C10 |  | 10 | 0 | T |  | SchedulerThread | 80000300:r, 80003C64:r, 80003C68:r, 800CB670:w | mała funkcja liściowa |
| 80065C38 | BootThread | 98 | 1 | - | HeapWalk, osCreatePiManager, osCreateThread, osSetThreadPri, osStartThread |  | 800969A4:r, 800969AC:rw, 800969A8:r, 800969B4:rw, g_idleCounter:rw, g_heapA:r | [V] Tworzy PI manager, wątek schedulera (prio 6, func_80065DC0), potem pętla bezczynności: licznik klatek zmiany stanu wejść D_800969B0; po 61 klatkach wywołuje HeapWalk dla sterty D_80099614/18. |
| 80065DC0 | SchedulerThread | 208 | 0 | - | 80049E20, 80065C10, 80066100, 800661D4, 800722F0, 80072330, PakLock, osContStartReadData… |  | 800969C4:rw, 800969A8:rw, g_contPattern:r, 800969B8:rw, 800CBB80:r, 800CBB84:r | [V] Pętla komunikatów (13 typów, jtbl_80003C70): retrace, koniec zadania RSP/RDP, czas klatki (osGetTime, D_800CBB80), wysyła klatkę do GameThread (D_800C31D8); obsługuje odczyt padów i reset. |
| 80066100 |  | 12 | 0 | - | 80008F84, osViBlack | SchedulerThread |  |  |

## n64init.c (80066130) – Inicjalizacja N64: wątki, PI, start gry

| adres | nazwa | instr | par. | zw. | woła | wołana z | zmienne (R/W) | opis |
|---|---|---|---|---|---|---|---|---|
| 80066130 |  | 41 | 3 | - | ErrorHang, osInvalDCache, osPiStartDma, osRecvMesg | 800094D0, 8000EED8 |  | używa napisów: 'retVal != -1' / 'n64init.c' |
| 800661D4 |  | 179 | 0 | - | 800094D0, 8000ED50, 800192A0, 8002A320, 8002C588, 80036504, 8004A030, 800761B4… | SchedulerThread | 80000300:r, 800CB668:w, 800CE6C4:w, 800AA060:rw, 800AA030:rw, g_heapA:w | używa napisów: 'n64init.c' |

## Particle.c (800664A0) – Cząsteczki i efekty

| adres | nazwa | instr | par. | zw. | woła | wołana z | zmienne (R/W) | opis |
|---|---|---|---|---|---|---|---|---|
| 800664A0 |  | 19 | 0 | T | 80066B54, HeapAlloc | RaceInit | g_heapMain:r | używa napisów: 'Particle.c' |
| 800664EC |  | 78 | 4 | - | 8001CFAC | 80023838, 80026060, 800263EC, 8002682C… | 80096A08:rw |  |
| 80066624 |  | 78 | 4 | - | 8001CFAC | 80026060 | 80096A08:rw |  |
| 8006675C |  | 71 | 3 | - | 8001CFAC | 800443F4, 800450FC | 80096A08:rw |  |
| 80066878 |  | 102 | 4 | - | 8001CFAC |  | 80096A08:rw | brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 80066A10 |  | 81 | 4 | - | 8001CFAC | 8004ED9C | 80096A08:rw |  |
| 80066B54 |  | 16 | 1 | T |  | 800664A0 |  | funkcja liściowa |
| 80066B94 |  | 31 | 0 | T | StreamBegin, StreamRead | RaceStartup | 800CDE28:r, 8008A970:r, 800E9930:w |  |
| 80066C10 |  | 29 | 0 | T |  | RaceInit, 8006C678 |  | funkcja liściowa |
| 80066C84 |  | 240 | 3 | - | ErrorHang | 80043CC0 | 80096A04:rw, 800E9930:r, g_skyDlWrite:rw | używa napisów: 'frame >= 0' / 'Particle.c' |
| 80067044 |  | 242 | 3 | - |  | 80043CC0 | g_skyDlWrite:rw, 800AE96C:r, 80091E7C:rw | funkcja liściowa |
| 8006740C |  | 412 | 3 | - | 800199B0, 80019CE0, 80019E2C, 80069EDC, VecSet3 | 80044B58 | 80096A0C:rw, 800AE96C:r, 80096A10:rw, g_skyDlWrite:rw, g_shipArray:r, 800A0F34:rw |  |
| 80067A7C |  | 300 | 0 | T |  | RaceInit, 8006C678 |  | funkcja liściowa |
| 80067F2C |  | 273 | 3 | - | 80014DF4, 8006AB80, 8006AC20 | 80043CC0 | g_skyDlWrite:rw |  |
| 80068370 |  | 26 | 4 | T |  | RaceUpdate |  | funkcja liściowa |
| 800683D8 |  | 26 | 4 | T |  | 8003833C, 8003B23C, 8003E474, 8003E564… |  | funkcja liściowa |
| 80068440 |  | 30 | 3 | T |  | 8003FE70, 80043CC0 |  | funkcja liściowa |
| 800684B8 |  | 27 | 4 | T |  | RaceUpdate |  | funkcja liściowa |
| 80068524 |  | 27 | 4 | T |  | RaceUpdate |  | funkcja liściowa |
| 80068590 |  | 29 | 3 | T |  | RaceUpdate |  | funkcja liściowa |
| 80068604 |  | 24 | 3 | T |  | 8003B23C, 80043CC0 |  | funkcja liściowa |
| 80068664 |  | 36 | 4 | T |  | 8003B23C |  | funkcja liściowa |
| 800686F4 |  | 29 | 2 | T |  | 80027228 |  | funkcja liściowa |
| 80068768 |  | 429 | 4 | - | 80014DF4 | 80043CC0 | 800969E8:rw, g_skyDlWrite:rw |  |
| 80068E1C |  | 431 | 4 | - | 80014DF4 | 80043CC0 | 800969FC:rw, g_skyDlWrite:rw |  |
| 800694D8 |  | 520 | 4 | - | 80014DF4 | 80043CC0 | 800969F0:rw, g_skyDlWrite:rw |  |
| 80069CF8 |  | 2 | 0 | - |  | 8006C678 |  | mała funkcja liściowa |
| 80069D00 |  | 119 | 2 | T | 8001CFAC | 80043268, 800443F4 | 800969F8:rw |  |
| 80069EDC |  | 33 | 2 | T |  | 8006740C | 800969F8:rw | funkcja liściowa |
| 80069F60 |  | 280 | 2 | - | 8001CFAC | 800443F4 | g_skyDlWrite:rw |  |
| 8006A3C0 |  | 9 | 0 | T |  | RaceRender | 800969F8:w, 800969FC:w, 800969E8:w, 800969F0:w | mała funkcja liściowa |
| 8006A3E4 |  | 188 | 3 | T |  | 800443F4 | g_skyDlWrite:rw | funkcja liściowa; zawiera switch (tablica skoków) |
| 8006A6D4 |  | 29 | 3 | T |  | 8006A748 |  | funkcja liściowa |
| 8006A748 |  | 260 | 3 | - | 800199B0, 80019CE0, 80019E2C, 8006A6D4, VecSet3 | 80044B58 | g_shipArray:r, 800A0F34:rw, g_dlWrite:r, g_skyDlWrite:rw, 800AE96C:r, g_numPlayers:r |  |
| 8006AB58 |  | 10 | 0 | T |  | RaceRender |  | mała funkcja liściowa |
| 8006AB80 |  | 40 | 3 | T | 80014C5C, 80014C80 | 80043CC0, 80067F2C, 80070AB8 |  |  |
| 8006AC20 |  | 59 | 2 | T |  | 80043CC0, 80067F2C, 80070AB8 |  | funkcja liściowa |
| 8006AD0C |  | 1 | 0 | - |  |  |  | mała funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 8006AD10 |  | 154 | 1 | - | StrCpy | 8005AC14 |  |  |
| 8006AF78 |  | 30 | 1 | T |  | 8006C678, 8006CDB0 | 80096A2C:rw, 8008A99A:r | funkcja liściowa |
| 8006AFF0 |  | 184 | 4 | T | PlaySfx | 8002D350, 8006CDB0 | g_gameType:r, 800C5B35:r, g_ship_p1:r, 800AA05C:w, 800A5E2F:r, 800AA0DC:w |  |

## frontend2 (8006B2D0) – Ekrany końca wyścigu, rekordy, wyzwania

| adres | nazwa | instr | par. | zw. | woła | wołana z | zmienne (R/W) | opis |
|---|---|---|---|---|---|---|---|---|
| 8006B2D0 |  | 461 | 4 | - | 8002B1E0, 8006BA04, DrawText, DrawTextBox, DrawTextShadow, FormatTime | 8006CDB0 | g_gameType:r, 800C5B35:r, 80096A20:rw, 80096A24:rw, g_trackIndex:r, 80096A30:rw | używa napisów: 'QORON IV' / 'SOKANA' / 'DYRONESS'; zawiera switch (tablica skoków) |
| 8006BA04 |  | 457 | 4 | T | 800275BC, 8002C464, DrawTextBox, DrawTextShadow, PlaySfx, StrCpy | 8006B2D0 | 800C5B58:r, g_gameType:r, 800C5B35:r, 80096A28:w, 8009BA60:w, 80096A20:w | używa napisów: 'ENTER YOUR NAME' |
| 8006C128 |  | 2 | 0 | - |  |  |  | mała funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 8006C130 |  | 305 | 4 | T | 80030D78, 80049E20 | RaceUpdate | 800AA03C:r, g_numPlayers:r, g_ship_p1:r, g_cam_handler_p1:w, 800AA010:w, 8009BA18:w |  |
| 8006C5F4 |  | 33 | 2 | T |  | RaceUpdate | g_contPattern:r, g_soundOff:r, 800AA020:r, 800AA03C:rw | funkcja liściowa |
| 8006C678 |  | 373 | 2 | - | 80008F84, 80009008, 80038030, 80045628, 80046CD0, 80049E20, 80066C10, 80067A7C… | 8006E880 | 800AD820:w, 80091E78:w, 80091E7C:w, 800CDE90:w, 800CE6B8:w, 800CE6BC:w |  |
| 8006CC4C |  | 52 | 0 | T | 80008F84, 80009008, 80049E20, 8006FFD8, 8007006C, PlayerRumbleUpdate | RaceUpdate | 80092246:w, 800AA020:w, g_gameType:rw, g_gameState:w, g_frontendLoaded:w |  |
| 8006CD1C |  | 37 | 1 | T |  | RaceUpdate | g_pad1Buttons:r, g_ship_p1:r, g_shipArray:r, 800A5E28:r, g_gameType:w, 8008A97C:w | funkcja liściowa |
| 8006CDB0 |  | 1135 | 4 | - | 800275BC, 80030E38, 80034250, 800518C0, 80054F08, 8006AF78, 8006AFF0, 8006B2D0… | RaceUpdate | g_gameType:rw, 8009BC68:r, 80091CB8:w, 8008A986:w, 800AA038:w, 80091CBA:w | używa napisów: 'PHANTOM CHALLENGE' / 'PIRANHA CHALLENGE' / ' CIRCUIT COMPLETE'; rozbudowana logika warunkowa |
| 8006DF6C |  | 81 | 4 | - | 800090C0, 800275BC, 80049E20, PlaySfx | RaceUpdate | g_ship_p1:r, g_numPlayers:r, g_ship_p2:r, g_ship_p3:r, g_ship_p4:r |  |
| 8006E0B0 |  | 64 | 3 | - | 800275BC, PlaySfx | 8006E1B0 | g_numPlayers:r |  |
| 8006E1B0 |  | 436 | 3 | - | 80009008, 80023768, 800275BC, 800518C0, 8006E0B0, 8006EF48, 8006F268, 8006F508… | RaceUpdate | 80096A40:r, 80096A44:rw, 8008A982:r, g_gameType:r, 8008A9CC:w, g_ship_p1:r |  |
| 8006E880 |  | 30 | 3 | T | 80018880, 80018A90, 80020160, 8006C678 | RaceInit, RaceUpdate | 800A5E28:w, g_shipArray:r, 800A9F1A:w, 800AD048:w |  |

## Racefunc.c (8006E8F8) – Pauza i ekran ukończenia wyścigu

| adres | nazwa | instr | par. | zw. | woła | wołana z | zmienne (R/W) | opis |
|---|---|---|---|---|---|---|---|---|
| 8006E8F8 |  | 35 | 1 | T | ErrorHang | 80034D64 | 80096A44:r, 80096A40:r, 80096A70:rw | używa napisów: 'MaxLength < PAUSE_DLIST_SIZE' / 'Racefunc.c' |
| 8006E984 |  | 35 | 1 | T | ErrorHang | 80034D64 | 80096A4C:r, 80096A48:r, 80096A74:rw | używa napisów: 'MaxLength < RACE_COMPLETE_DL' / 'Racefunc.c' |
| 8006EA10 |  | 158 | 3 | T |  | 8002D350, 8006C678 | 8008A978:rw, 800A1118:w, 800C5B58:r, 8008A974:rw, g_ship_p1:r, 800AA0C8:w | funkcja liściowa |
| 8006EC88 |  | 51 | 0 | T |  | RaceUpdate | 800A9F70:r | funkcja liściowa |
| 8006ED54 |  | 51 | 0 | T | 80023768 | 8001F710 | 800AA0C8:rw, 8008A974:r |  |
| 8006EE20 |  | 59 | 0 | T |  | 8002D350 | 80091CC4:r | funkcja liściowa |
| 8006EF0C |  | 1 | 0 | - |  |  |  | mała funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 8006EF10 |  | 7 | 1 | T |  | 8002D350, 8005D6F0 |  | mała funkcja liściowa |
| 8006EF2C |  | 7 | 1 | T |  | 8002D350, 8005D6F0 |  | mała funkcja liściowa |
| 8006EF48 |  | 200 | 1 | - | 80015014, DrawTextShadow | 8006E1B0 | 800F05E0:w, 800F05E2:w, 800F05E4:w, 800F05E6:w, 80096AD2:w, 80096AD3:w | używa napisów: 'PAUSED' / 'CONTINUE' / 'RESTART' |
| 8006F268 |  | 168 | 4 | T | 800275BC, DrawTextBox, DrawTextShadow, PlaySfx | 8006E1B0 | g_gameType:r | używa napisów: 'ARE YOU SURE YOU' / 'WANT TO RESTART' / 'ARE YOU SURE YOU' |
| 8006F508 |  | 16 | 3 | T | 8004370C | 8006CDB0, 8006E1B0 |  |  |
| 8006F548 |  | 2 | 0 | - |  |  |  | mała funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 8006F550 |  | 2 | 0 | - |  |  |  | mała funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 8006F558 |  | 2 | 0 | - |  |  |  | mała funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 8006F560 |  | 2 | 0 | - |  |  |  | mała funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 8006F568 |  | 2 | 0 | - |  |  |  | mała funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 8006F570 |  | 2 | 0 | - |  |  |  | mała funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |

## inspect.c (8006F578) – Wczytanie danych AI (obrażenia, statki AI)

| adres | nazwa | instr | par. | zw. | woła | wołana z | zmienne (R/W) | opis |
|---|---|---|---|---|---|---|---|---|
| 8006F578 |  | 163 | 0 | T | 8000EE90, 8000EED8, Fatal, HeapAlloc, HeapFree, Sprintf | RaceStartup | g_heapMain:r, 80091E9C:w | używa napisów: 'inspect.c' / 'inspect.c : InspectLoadAiDam' / 'inspect.c : InspectLoadAiDam' |
| 8006F804 |  | 269 | 0 | T | 8000EE90, 8000EED8, Fatal, HeapAlloc, HeapFree, Sprintf | RaceStartup | g_heapMain:r | używa napisów: 'inspect.c' / 'inspect.c : InspectLoadAiShi' / 'inspect.c : InspectLoadAiShi' |
| 8006FC38 |  | 2 | 0 | - |  |  |  | mała funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 8006FC40 |  | 2 | 0 | - |  |  |  | mała funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 8006FC48 |  | 2 | 0 | - |  |  |  | mała funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 8006FC50 |  | 180 | 1 | - | 80073BE4, 80073CB4 | RaceUpdate | 800972F4:rw, 800972F0:r, g_ship_p1:r, g_shipArray:r, g_numPlayers:r, g_ship_p2:r |  |
| 8006FF20 |  | 46 | 0 | T | 80073918, 80073CB4 | RaceUpdate, 8006C678 | 800972F0:rw, 80097308:rw, 80097304:rw |  |
| 8006FFD8 |  | 28 | 0 | - | 80073B1C | GameThread, RaceUpdate, 8006C678, 8006CC4C | 800972F0:rw, 80097308:rw, 80097304:rw |  |

## misc2 (80070000) – Różne: dźwięk 3D, pomocnicze efekty

| adres | nazwa | instr | par. | zw. | woła | wołana z | zmienne (R/W) | opis |
|---|---|---|---|---|---|---|---|---|
| 80070048 |  | 9 | 1 | - | 80073BE4 | 8003ED14, 8003FDF8 |  |  |
| 8007006C |  | 15 | 1 | - | 80073B1C | 80027228, 800283EC, 8003ED14, 80042764… |  |  |
| 800700A8 |  | 9 | 0 | T | 80073918 | 80027228, 8002824C, 80036A40, 8003A3F8… |  |  |
| 800700CC |  | 8 | 0 | - | 80073CB4 | 80027228, 800339C0, 80036A40, 8003A3F8… |  |  |
| 800700EC |  | 1 | 1 | - |  |  |  | mała funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 800700F0 |  | 560 | 4 | - |  | 800719D8 | g_shipArray:r, g_numPlayers:r, g_ship_p1:r, g_ship_p2:r, g_ship_p3:r, g_ship_p4:r | funkcja liściowa |
| 800709B0 |  | 66 | 3 | T |  | 800443F4 | 80097328:r, 80097320:r | funkcja liściowa |
| 80070AB8 |  | 281 | 4 | - | 80014DF4, 8006AB80, 8006AC20 | 800443F4 | 80091E8C:r, g_skyDlWrite:rw |  |
| 80070F1C |  | 344 | 0 | - | HeapAlloc | RaceInit | g_heapMain:r, 800F4860:rw, g_numPlayers:r, g_ship_p1:r, g_ship_p2:r, g_ship_p3:r |  |
| 8007147C |  | 149 | 3 | T | 8001CFAC |  | g_shipArray:r, 800F4860:r | brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 800716D0 |  | 194 | 3 | - | 8001CFAC | 800721A0 | g_numPlayers:r, g_ship_p1:r, g_ship_p2:r, g_shipArray:r, 800F4860:r |  |
| 800719D8 |  | 305 | 4 | - | 800700F0 | 80071E9C | 800AD048:rw, g_numPlayers:r, g_ship_p1:r, g_soundOff:r, g_skyDlWrite:rw |  |
| 80071E9C |  | 193 | 3 | - | 800199B0, 80019CE0, 80019E2C, 800719D8, VecSet3 | 80044B58 | 800AD054:w, 800AD048:w, g_shipArray:r, 800A0F34:rw, g_dlWrite:r, g_skyDlWrite:rw |  |
| 800721A0 |  | 81 | 2 | T | 800716D0 | RaceUpdate | g_ship_p1:r, 800AD058:w, 800AD05C:w, 800AD060:w | [V, doc 84 §13bp] Buduje statyczną wstęgę płomienia silnika w układzie lokalnym statku (punkty A/B, 15 statków) i woła `800716D0`; to nie jest historia pozycji. |

## libm (800722E4) – Arytmetyka 64-bit, biblioteka matematyczna

| adres | nazwa | instr | par. | zw. | woła | wołana z | zmienne (R/W) | opis |
|---|---|---|---|---|---|---|---|---|
| 800722E4 |  | 3 | 0 | - |  |  |  | mała funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 800722F0 |  | 16 | 4 | T |  | SchedulerThread |  | funkcja liściowa |
| 80072330 |  | 47 | 2 | T |  | SchedulerThread | 80004430:r, 80004438:r, 80004440:r | funkcja liściowa |
| 800723EC |  | 1 | 0 | - |  |  |  | mała funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 800723F0 |  | 8 | 0 | - | 80072410 | 8005A45C |  |  |
| 80072410 |  | 399 | 4 | T |  | 800723F0 | 80004450:r | funkcja liściowa |
| 80072A4C |  | 1 | 0 | - |  |  |  | mała funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 80072A50 |  | 7 | 1 | T |  | 80073F90 |  | mała funkcja liściowa |
| 80072A6C |  | 12 | 2 | T |  |  |  | mała funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 80072A9C |  | 8 | 2 | T |  |  |  | mała funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 80072ABC |  | 3 | 2 | - |  |  |  | mała funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 80072AC8 |  | 74 | 2 | T |  | 80072E78, 800741F0 | 80004550:r | funkcja liściowa; liczy na floatach |
| 80072BF0 |  | 57 | 2 | T |  |  | 800F92AC:r, 800F9298:r, 800F92A0:r | funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 80072CD4 |  | 5 | 2 | T |  |  |  | mała funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 80072CE8 |  | 9 | 2 | T |  |  |  | mała funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 80072D0C |  | 18 | 2 | T |  |  | 80004558:r | funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 80072D54 |  | 19 | 2 | T |  |  | 80004560:r | funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 80072DA0 |  | 4 | 2 | T |  |  |  | mała funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 80072DB0 |  | 16 | 2 | T |  |  |  | funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 80072DF0 |  | 4 | 2 | T |  |  |  | mała funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 80072E00 |  | 4 | 2 | T |  |  |  | mała funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 80072E10 |  | 4 | 2 | T |  |  |  | mała funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 80072E20 |  | 22 | 2 | T |  |  | 80004568:r | funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 80072E78 |  | 24 | 2 | T | 80072AC8 |  |  | brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 80072ED8 |  | 4 | 2 | T |  |  |  | mała funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 80072EE8 |  | 3 | 2 | - |  |  |  | mała funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 80072EF4 |  | 4 | 2 | T |  |  |  | mała funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 80072F04 |  | 3 | 2 | - |  |  |  | mała funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 80072F10 |  | 45 | 2 | T |  |  |  | funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 80072FC4 |  | 43 | 1 | T |  |  |  | funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 80073070 |  | 10 | 2 | T |  |  |  | mała funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 80073098 |  | 3 | 2 | - |  |  |  | mała funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 800730A4 |  | 4 | 2 | T |  |  |  | mała funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 800730B4 |  | 3 | 2 | - |  |  |  | mała funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 800730C0 |  | 5 | 2 | T |  |  |  | mała funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 800730D4 |  | 5 | 2 | T |  |  |  | mała funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 800730E8 |  | 2 | 2 | - |  |  |  | mała funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 800730F0 |  | 10 | 2 | T |  |  |  | mała funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 80073118 |  | 3 | 2 | - |  |  |  | mała funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 80073124 |  | 2 | 2 | - |  |  |  | mała funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 8007312C |  | 28 | 2 | T |  |  |  | funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 8007319C |  | 4 | 2 | T |  |  |  | mała funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 800731AC |  | 20 | 2 | T | 800751C0 |  |  | brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 800731FC |  | 20 | 2 | T | 800751C0 |  |  | brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 8007324C |  | 20 | 2 | T | 800751C0 |  |  | brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 8007329C |  | 4 | 2 | T |  |  |  | mała funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 800732AC |  | 52 | 2 | T | 80073918 |  | 800F9298:r, 800F92A0:r | brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 8007337C |  | 15 | 2 | T |  |  | 80004570:r | funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 800733B8 |  | 4 | 2 | T |  |  |  | mała funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |

## audiolib (800733C8) – Biblioteka audio (syntezator, sekwencer, DMA audio)

| adres | nazwa | instr | par. | zw. | woła | wołana z | zmienne (R/W) | opis |
|---|---|---|---|---|---|---|---|---|
| 800733C8 |  | 201 | 1 | T | 800736EC, 80075028, 80075254, 80075508, 80076800, 80076BE8, 80078BD0, 8007CA50… | AudioInit | 80000300:r, 800F92D0:w, 800F9298:rw, 800F92A4:w, 800F92A8:w, 800F92AC:rw |  |
| 800736EC |  | 11 | 2 | T |  | 80008FC0, 80008FE4, 800733C8 | 800F92B4:w, 800F92B6:w | mała funkcja liściowa |
| 80073718 |  | 85 | 1 | T | 80075254, 80075388, 80075534 | 80008E5C, 80073E54 | 800F92B8:rw, 800F92A0:r |  |
| 8007386C |  | 43 | 1 | T | 8007556C | PlaySfx, 800339C0, 80073E98 | 800F92A8:r, 800F92A0:r, 800F9298:r |  |
| 80073918 |  | 66 | 4 | T | 8007556C | RaceUpdate, 8006FF20, 800700A8, 800732AC… | 800F92A8:r, 800F9298:r, 800F92A0:r |  |
| 80073A20 |  | 32 | 2 | T |  | 80008F84 | 800F9298:r, 800F92A0:r | funkcja liściowa |
| 80073AA0 |  | 31 | 1 | T |  |  | 800F9298:r, 800F92A0:r | funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 80073B1C |  | 28 | 2 | T |  | 8006FFD8, 8007006C | 800F9298:r, 800F92A0:r | funkcja liściowa |
| 80073B8C |  | 22 | 1 | T |  | PlaySfx | 800F9298:r, 800F92A0:r | funkcja liściowa |
| 80073BE4 |  | 24 | 2 | T |  | 800339C0, 8006FC50, 80070048 | 800F9298:r, 800F92A0:r | funkcja liściowa |
| 80073C44 |  | 28 | 2 | T |  |  | 800F9298:r, 800F92A0:r | funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 80073CB4 |  | 28 | 1 | T |  | 8006FC50, 8006FF20, 800700CC | 800F9298:r, 800F92A0:r | funkcja liściowa |
| 80073D24 |  | 35 | 2 | T |  |  | 800F9298:r, 800F92A0:r | funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 80073DB0 |  | 34 | 2 | T |  |  | 800F9298:r, 800F92A0:r | funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 80073E38 |  | 7 | 0 | - | 80075028 |  |  | brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 80073E54 |  | 17 | 2 | T | 80073718 |  | 800F92C0:w, 800F92C4:r | brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 80073E98 |  | 17 | 2 | T | 8007386C |  | 800F92C0:w, 800F92C4:r | brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 80073EDC |  | 22 | 4 | T | 80073918 |  | 800F92C0:w, 800F92C4:r | brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 80073F34 |  | 23 | 2 | T |  |  | 800F9298:r, 800F92A0:r | funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 80073F90 |  | 152 | 0 | T | 80072A50, 800741F0, 80074584, 80074610, 80074774, 8007491C, 80074B2C, 80074BE4… |  | 800F9298:r, 800F92A0:r, 800F929C:r, 800F92B0:r | brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 800741F0 |  | 229 | 2 | - | 80072AC8, 80074584, 800748B4, 80074B10, 80076D90, 80079490, 8007C9B0 | 80073F90 | 80097330:r, 800F92B0:r, 800F929C:r |  |
| 80074584 |  | 35 | 2 | T | 80079490, 8007F9E0 | 80073F90, 800741F0 | 800F929C:r |  |
| 80074610 |  | 89 | 2 | T | 8007C9B0, 80085B10 | 80073F90 | 800F92B6:r, 800F92B4:r, 800F929C:r, 800F92B0:r |  |
| 80074774 |  | 80 | 2f | T | 80074E94, 8007FC80 | 80073F90 | 80004578:r, 80004580:r, 800F929C:r | liczy na floatach |
| 800748B4 |  | 26 | 1 | T |  | 800741F0 |  | funkcja liściowa |
| 8007491C |  | 125 | 1 | T |  | 80073F90 |  | funkcja liściowa |
| 80074B10 |  | 7 | 1 | T |  | 800741F0 |  | mała funkcja liściowa |
| 80074B2C |  | 46 | 1 | T |  | 80073F90 |  | funkcja liściowa |
| 80074BE4 |  | 22 | 1 | T |  | 80073F90 |  | funkcja liściowa |
| 80074C3C |  | 32 | 1f | T | 8007F7E0 | 80073F90 | 80004588:r |  |
| 80074CBC |  | 49 | 1 | T |  | 80073F90 |  | funkcja liściowa |
| 80074D80 |  | 69 | 1 | T |  | 80073F90 | 80004590:r | funkcja liściowa |
| 80074E94 |  | 101 | 0f | T |  | 80074774 | 80004598:r, 800045A0:r, 800045A8:r, 800045B0:r, 800045B8:r, 800045C0:r | funkcja liściowa; liczy na floatach |
| 80075028 |  | 102 | 2 | T | 80075534, osWritebackDCacheAll | 800733C8, 80073E38 | 80004608:r |  |
| 800751C0 |  | 37 | 0 | T |  | 800731AC, 800731FC, 8007324C | 800F92BC:rw | funkcja liściowa |
| 80075254 |  | 77 | 1 | - |  | 800733C8, 80073718, 8007556C | 800F92AC:r, 800F92C0:r | funkcja liściowa |
| 80075388 |  | 96 | 2 | T |  | 80073718 | 800F9298:r, 800F92A0:r | funkcja liściowa |
| 80075508 |  | 11 | 3 | T |  | 800733C8 |  | mała funkcja liściowa |
| 80075534 |  | 14 | 3 | T |  | 80073718, 80075028 |  | funkcja liściowa |
| 8007556C |  | 41 | 4 | T | 80075254 | 8007386C, 80073918 | 800F92B8:rw, 800F92A4:r |  |
| 80075610 | AudioThread | 261 | 4 | - | 800760D0, 8007612C, 80076800, 8007DA20, osAiSetFrequency, osCreateMesgQueue, osCreateThread, osStartThread | 800733C8 | 800FB32C:w, 800FB2E0:w, 800FB330:w, 800FB318:w, 800FB328:w, 800FB31C:rw | [I] Wątek audio: osAiSetFrequency, bufory, osAiSetNextBuffer (func_80075D68). |
| 80075A24 | AudioDmaCallback | 129 | 2 | T | 800760A0, 800760D0, osEPiStartDma, osVirtualToPhysical |  | 800FB330:r, 800F92D0:r, 800FB32C:r, 800FB2E4:rw, 800FB328:r, 800973E0:r | [I] osEPiStartDma dla próbek audio. |
| 80075C28 |  | 80 | 0 | - | 80075D68, 80075F20, 800760F4, 8007D350, osRecvMesg |  | 800FB318:r, 800973E0:r, 800973F0:rw | brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 80075D68 |  | 110 | 2 | T | 80075FA0, 8007D2C0, 80080EE8, osAiGetLength, osAiSetNextBuffer, osSendMesg, osVirtualToPhysical | 80075C28 | 800FB2F0:r, 800FB2EC:r, 800973E8:rw, 800FB340:r, 800FB318:r |  |
| 80075F20 |  | 16 | 0 | T | osAiGetLength | 80075C28 | 800973F4:rw |  |
| 80075F60 |  | 16 | 1 | T |  |  | 800FB31C:r, 800FB2E4:w, 800FB2E8:w | funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 80075FA0 |  | 64 | 0 | T | 800760A0, 800760D0, osRecvMesg | 80075D68 | 800973E4:rw, 800973E0:rw |  |
| 800760A0 |  | 12 | 1 | T |  | AudioDmaCallback, 80075FA0, 80076B00, 80080E00… |  | mała funkcja liściowa |
| 800760D0 |  | 9 | 2 | T |  | AudioThread, AudioDmaCallback, 80075FA0, 80076B00… |  | mała funkcja liściowa |
| 800760F4 |  | 14 | 0 | - | 8007FDC0 | 80075C28 | 80097400:rw |  |
| 8007612C |  | 13 | 1 | T | 80081180 | AudioThread |  |  |
| 80076160 |  | 21 | 4 | - | 800764F0 | 800761B4 |  |  |
| 800761B4 |  | 19 | 1f | - | 80076160, guMtxF2L | 800661D4 |  |  |
| 80076200 |  | 101 | 4f | - | 800764F0, 80079510, 8007F7E0, 80087B50 | 80076394 | 80004620:r, 800FB5D0:rw | liczy na floatach |
| 80076394 |  | 23 | 1f | - | 80076200, guMtxF2L | 80035498, 80064B48, SetupPlayerView_A, SetupPlayerView_B |  |  |
| 800763F0 | guMtxF2L | 64 | 2f | - |  | 800761B4, 80076394, 80076578, guPerspective… |  | [V] Konwersja macierzy float -> format RSP (Mtx). |
| 800764F0 |  | 34 | 1 | T |  | 80076160, 80076200, 80076578, guPerspectiveF… |  | funkcja liściowa |
| 80076578 |  | 12 | 1 | - | 800764F0, guMtxF2L |  |  | brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 800765A8 | guMtxL2F | 46 | 2 | - |  | 8007AB30, guMtxCatL |  | [I] Konwersja macierzy RSP -> float. |

## libultra (80076660) – libultra: wątki, kolejki, VI, PI, SI, SP/DP, timery

| adres | nazwa | instr | par. | zw. | woła | wołana z | zmienne (R/W) | opis |
|---|---|---|---|---|---|---|---|---|
| 80076660 |  | 4 | 0 | - |  | 80075D68, 80075F20 | A4500004:r | mała funkcja liściowa |
| 80076670 |  | 84 | 4 | - | __osDisableInt, __osRestoreInt | RumbleInit, 8004A030, EntryBoot, BootThread… | 8009821C:rw |  |
| 800767C0 |  | 8 | 0 | T |  | __osInsertTimer, __osSetTimerIntr, 8007C8B0, 8007DA20… |  | mała funkcja liściowa |
| 800767E0 |  | 8 | 1 | - |  | __osInsertTimer, __osSetTimerIntr, 8007C8B0, 8007DA20… |  | mała funkcja liściowa |
| 80076800 |  | 24 | 3 | T |  | 800733C8, AudioThread, 80081180, 800834DC… |  | funkcja liściowa |
| 80076860 |  | 4 | 0f | - |  | 80009D04, 8000DE5C, 8004FB50, 8004FCA4… |  | mała funkcja liściowa |
| 80076870 |  | 84 | 1 | - | __osDisableInt, __osDispatchThread, __osEnqueueAndYield, __osEnqueueThread, __osPopThread, __osRestoreInt | RumbleInit, 8004A030, EntryBoot, BootThread… | 80098220:r, 80098218:r |  |
| 800769C0 |  | 80 | 3 | T | __osDisableInt, __osEnqueueAndYield, __osPopThread, __osRestoreInt, osStartThread | __osDevMgrMain, __osPiGetAccess, 80008DA8, PadReadThread… | 80098220:r |  |
| 80076B00 |  | 58 | 3 | T | 800760A0, 800760D0 | 80076BE8 |  |  |
| 80076BE8 |  | 106 | 3 | T | 80076B00, 80080EB0 | 800733C8 |  |  |
| 80076D90 |  | 40 | 3 | - | 80080EB0 | 800741F0 |  |  |
| 80076E30 |  | 12 | 0 | - |  | 80075028, SubmitRspTask |  | mała funkcja liściowa |
| 80076E60 | guOrthoF | 85 | 4f | T | 800764F0 | guOrtho (80076FB4) |  | [I] Macierz ortograficzna (float). KOREKTA: wcześniej opisana jako guPerspectiveF – zob. doc 84 §13bc. |
| 80076FB4 | guOrtho | 27 | 1f | - | guMtxF2L, guOrthoF | RenderIdleFrame, 80035498, 8004BB10, RaceRender… |  | [V] guOrtho(Mtx*,l,r,b,t,n,f,scale) – 7 floatów (a1–a3 + 4 na stosie); w func_8004BB10 wołana z (−160,160,−120,120,0,4000,1.0) – wrapper nad func_80076E60 + guMtxF2L. KOREKTA nazwy (doc 84 §13bc). |
| 80077020 |  | 56 | 3 | T | osJamMesg, osPiGetCmdQueue, osSendMesg | AudioDmaCallback | 800986B0:r |  |
| 80077100 |  | 84 | 3 | T | __osDisableInt, __osEnqueueAndYield, __osPopThread, __osRestoreInt, osStartThread | osEPiStartDma, osPiStartDma | 80098220:r |  |
| 80077250 |  | 12 | 0 | T |  | osEPiStartDma, osPiStartDma | 800986B0:r, 800986B8:r | mała funkcja liściowa |
| 80077280 |  | 68 | 4 | T | osJamMesg, osPiGetCmdQueue, osSendMesg | 80008DA8, 80066130 | 800986B0:r |  |
| 80077390 |  | 90 | 1 | T | 80077A00, __osSiRawStartDma, __osSiRelAccess, osRecvMesg | RumbleThread, 80049E20 | 800FCA50:w |  |
| 800774F8 |  | 91 | 1 | T | 80077A00, __osSiRawStartDma, __osSiRelAccess, osRecvMesg | RumbleThread | 800FCA50:w |  |
| 80077664 |  | 95 | 4 | - | 80077F10 | 800777E0 |  |  |
| 800777E0 |  | 116 | 3 | T | 80077664, 80077A70, 800851B0 | RumbleInit, ContRescan, 80049E20 | 800FB800:w, 800FB7E0:w |  |
| 800779B0 |  | 20 | 0 | - | osCreateMesgQueue, osSendMesg | 80077A00, osContInit | 80098130:w |  |
| 80077A00 |  | 17 | 0 | - | 800779B0, osRecvMesg | 80077390, 800774F8, 80077A70, 8007FAA0… | 80098130:r |  |
| 80077A44 |  | 11 | 0 | - | osSendMesg | 80077390, 800774F8, 80077A70, 8007FAA0… |  |  |
| 80077A70 |  | 135 | 4 | T | 80077A00, 80077C8C, 80077E00, 80077FC0, __osSiRawStartDma, __osSiRelAccess, osRecvMesg | 800777E0, 80078170, 800783D0, 80079664… | 800FCA50:w |  |
| 80077C8C |  | 93 | 2 | - | 80077F10 | 80077A70 | 800FCAE0:w, 800FCB1C:w |  |
| 80077E00 |  | 68 | 2 | T | 80080A80, 80080B7C, __osSiRawStartDma, osRecvMesg | 80077A70, 800851B0, 80085BA0 |  |  |
| 80077F10 |  | 44 | 1 | T |  | 80077664, 80077C8C, 800853B4 |  | funkcja liściowa |
| 80077FC0 |  | 52 | 1 | T |  | 80077A70, 800851B0 |  | funkcja liściowa |
| 80078090 |  | 44 | 2 | T | __osAiDeviceBusy, osVirtualToPhysical | 80075D68 | 80098140:rw, A4500000:w, A4500004:w |  |
| 80078140 |  | 12 | 0 | T |  | osAiSetNextBuffer | A450000C:r | mała funkcja liściowa |
| 80078170 |  | 152 | 1 | T | 80077A70, 800795FC, 80079664, 80079A7C, 8007A28C | 80057528, 800630C8 |  |  |
| 800783D0 |  | 112 | 4 | T | 80077A70, 80079E70 | 80057528, 8005A45C, 8007A380, 80083BC0 |  |  |
| 80078590 |  | 112 | 1 | - | __osDisableInt, __osRestoreInt | 800661D4 | 800981B4:r |  |
| 80078750 |  | 80 | 0 | - | 800788D0, __osViSwapContext | osCreateViManager | 800981B0:rw, 800981B4:rw, 80000300:r, A4400010:r, A4400000:w |  |
| 80078890 |  | 16 | 2 | - |  | osDestroyThread, osSetThreadPri |  | funkcja liściowa |
| 800788D0 |  | 40 | 2 | - |  | __osViInit, 8005DEB0, 800661D4, 8007C8B0… |  | funkcja liściowa |
| 80078970 |  | 49 | 1 | T | 80077A00, 80078ADC, __osSiRawStartDma, __osSiRelAccess, osRecvMesg | ContRescan, 80057528, 8005A45C, 8005AC14… | 800FCA50:rw, 800FCA10:w, 800FCA4C:w |  |
| 80078A34 |  | 42 | 1 | - |  | ReadPads, ContRescan, 80057528, 8005A45C… | 800FCA51:r | funkcja liściowa |
| 80078ADC |  | 61 | 0 | - |  | osContStartReadData | 800FCA10:w, 800FCA51:r, 800FCA4C:w | funkcja liściowa |
| 80078BD0 |  | 20 | 2 | - | osSetIntMask | 800733C8 |  |  |
| 80078C20 | guPerspectiveF | 140 | 4f | - | 800764F0, 8007F7E0, 80087B50 | guPerspective (80078E50) | 80004630:r | [I] Macierz perspektywy (float; woła funkcje trygonometryczne). KOREKTA nazwy (doc 84 §13bc). |
| 80078E50 | guPerspective | 24 | 1f | - | guMtxF2L, guPerspectiveF | RenderIdleFrame, 8004BB10, RaceRender, FrontendRender… |  | [V] guPerspective(Mtx*,&perspNorm,fovy,aspect,near,far,scale): wrapper liczący float (func_80078C20 = guPerspectiveF) i zamieniający na Mtx (func_800763F0 = guMtxF2L); w func_8004BB10: fovy 0x42A472B0 (≈82,2), aspect 2/3, 4/3 lub 8/3, near 16, far z D_80089FC0. KOREKTA nazwy (doc 84 §13bc). |
| 80078EB0 |  | 28 | 1 | - | __osDisableInt, __osRestoreInt | 80066100, SwapBuffer, VideoInit | 800981B4:r |  |
| 80078F20 |  | 164 | 0 | - | 800788D0, 80079218, 80079318, 8007FD10, 8007FD60, 80084280, 80084300, 80087CC0… | EntryBoot | 800FB840:w, 80000000:w, 80000004:w, 80000008:w, 8000000C:w, 80098230:rw |  |
| 800791B0 |  | 11 | 4 | T |  |  |  | mała funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 800791DC |  | 15 | 4 | T |  | 8007E8F0 |  | funkcja liściowa |
| 80079218 |  | 15 | 4 | T |  | 8007E8F0, osContInit, osInitialize |  | funkcja liściowa |
| 80079254 |  | 11 | 4 | T |  |  |  | mała funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 80079280 |  | 15 | 4 | T |  |  |  | funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 800792BC |  | 23 | 4 | T |  | 8007F650 |  | funkcja liściowa |
| 80079318 |  | 12 | 4 | T |  | 8007F650, osContInit, osInitialize |  | mała funkcja liściowa |
| 80079348 |  | 24 | 4 | - |  |  |  | funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 800793A8 |  | 39 | 4 | T |  |  |  | funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 80079444 |  | 11 | 4 | T |  |  |  | mała funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 80079470 |  | 4 | 0 | T |  | osInitialize |  | mała funkcja liściowa |
| 80079480 |  | 4 | 0 | - |  | osInitialize |  | mała funkcja liściowa |
| 80079490 |  | 32 | 2 | - | 80080EB0 | 80073F90, 800741F0, 80074584 |  |  |
| 80079510 |  | 36 | 3f | - | 80076860 | 80076200 |  | liczy na floatach |
| 800795A0 |  | 23 | 2 | T |  | 80079F6C, 800840D8 |  | funkcja liściowa |
| 800795FC |  | 26 | 3 | T |  | 80078170, 80079664, 80079A7C, 80079C14… |  | funkcja liściowa |
| 80079664 |  | 262 | 3 | T | 80077A70, 800795FC, 8007A28C, 800851B0, osGetCount | 80078170, 80079C14, 80085BA0 |  |  |
| 80079A7C |  | 102 | 2 | T | 80077A70, 800795FC, 8007A28C, 800851B0 | 80078170, 80079C14, 80085BA0 |  |  |
| 80079C14 |  | 151 | 1 | T | 80077A70, 800795FC, 80079664, 80079A7C, 8007A28C | 80085E10 |  |  |
| 80079E70 |  | 63 | 1 | T | 80077A70, 8007A28C | 800783D0, 8007A380, 8007B160, 80080C50… |  |  |
| 80079F6C |  | 200 | 4 | T | 80077A70, 800795A0, 8007A28C, 800851B0 | 8007A380, 8007B160, 80083BC0, 80085530… |  |  |
| 8007A28C |  | 29 | 1 | T | 800851B0 | 80078170, 80079664, 80079A7C, 80079C14… |  |  |
| 8007A300 |  | 32 | 2 | - |  | __osSiRawStartDma, 8000973C, RenderMessageFrame, RenderIdleFrame… |  | funkcja liściowa |
| 8007A380 |  | 289 | 4 | T | 800783D0, 80079E70, 80079F6C, 8007A804, 800851B0, 80086A00 | 80057528 |  |  |
| 8007A804 |  | 153 | 4 | T | 8007AA68 | 8007A380 |  |  |
| 8007AA68 |  | 50 | 4 | T | 8007A28C, 800851B0 | 8007A804 |  |  |
| 8007AB30 |  | 24 | 4 | - | 8007ABF0, guMtxL2F |  |  | brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 8007AB90 | guMtxCatL | 24 | 3 | - | guMtxCatF, guMtxF2L, guMtxL2F | RenderIdleFrame, 8004BB10, RaceRender, FrontendRender… |  | [V] guMtxCatL(m1,m2,dst): mnożenie macierzy RSP (L2F, mnożenie func_8007AC90, F2L). |
| 8007ABF0 |  | 40 | 1f | - |  | 8007AB30 |  | funkcja liściowa; liczy na floatach |
| 8007AC90 | guMtxCatF | 92 | 3f | T |  | guMtxCatL |  | [I] Mnożenie macierzy float. |
| 8007AE00 |  | 216 | 0 | - | osVirtualToPhysical | __osViInit, 800844E8 | 800981B4:rw, A4400010:r, A4400004:w, A4400008:w, A4400014:w, A4400018:w |  |
| 8007B160 |  | 188 | 3 | T | 80077A70, 80079E70, 80079F6C, 8007A28C | 80063274 |  |  |
| 8007B450 |  | 40 | 1 | - |  | 80078BD0, 8007D2C8, 8007D350 | A430000C:rw, 80004640:r | funkcja liściowa |
| 8007B4F0 |  | 160 | 4f | - | 8007BA34 |  | 80098220:r, A430000C:r, 800046C0:r, jtbl_800046E0:r | zawiera switch (tablica skoków); brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 8007B770 |  | 177 | 0 | - | 8007BA34, __osEnqueueThread |  | 80098250:r, A4300008:r, A4040010:rw, A4400010:w, A450000C:w, A4800018:w | brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 8007BA34 |  | 58 | 1 | - | __osEnqueueThread, __osPopThread | 8007B4F0, 8007B770 |  | zawiera switch (tablica skoków) |
| 8007BB1C |  | 64 | 1 | - | __osEnqueueThread | osJamMesg, osRecvMesg, osSendMesg, osSetThreadPri… | 80098220:r, A430000C:r |  |
| 8007BC1C |  | 18 | 2 | - |  | __osEnqueueAndYield, 8007B770, 8007BA34, 8007C58C… |  | funkcja liściowa |
| 8007BC64 |  | 4 | 1 | T |  | __osDispatchThread, 8007BA34, 8007C58C, osJamMesg… |  | mała funkcja liściowa |
| 8007BC74 |  | 524 | 0 | T | 8007C4A4, 8007C58C, 8007C680, __osPopThread, osDestroyThread | osDestroyThread, osStartThread | 80098220:w, 800FC8C4:r, A4600010:rw, 80098240:rw, A5000508:r, A5000510:rw |  |
| 8007C4A4 |  | 58 | 0 | - | 8007C58C | __osDispatchThread | 800FC8C4:r, A4600010:rw, A5000510:w, 80098240:rw |  |
| 8007C58C |  | 61 | 0 | - | __osEnqueueThread, __osPopThread | __osDispatchThread, 8007C4A4 |  |  |
| 8007C680 |  | 140 | 4 | T | osVirtualToPhysical | __osDispatchThread | A4600010:r, 800986D0:rw, A4600014:w, A460001C:w, A4600020:w, A4600018:w |  |
| 8007C8B0 |  | 64 | 0 | T | 800788D0, __osDisableInt, __osRestoreInt |  | 800FC854:w, 800FC85C:w, 800FC855:w, 800FC858:rw, 800FC856:rw, 800FC859:w | brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 8007C9B0 |  | 40 | 4 | - | 80080DA8, 80080EB0 | 800741F0, 80074610 |  |  |
| 8007CA50 |  | 16 | 3 | T |  | 800733C8 |  | funkcja liściowa |
| 8007CA90 |  | 64 | 1 | - | __osDequeueThread, __osDisableInt, __osDispatchThread, __osRestoreInt | __osDispatchThread | 80098220:r, 8009821C:rw |  |
| 8007CB90 |  | 20 | 1 | T | osViGetCurrentFramebuffer, osViGetNextFramebuffer | 8007CC80 |  |  |
| 8007CBE0 | SubmitRspTask | 40 | 0 | - | osDpSetNextBuffer, osSpTaskLoad, osSpTaskStartGo, osWritebackDCacheAll | 8007CF14, 8007D094 | 800982C0:w, 800982C4:w | [I] osSpTaskLoad + osSpTaskStartGo (+ DP buffer). |
| 8007CC80 |  | 121 | 4 | - | 8007CB90 | 8007CF14, 8007D094 | jtbl_80004710:r | zawiera switch (tablica skoków) |
| 8007CE64 | SwapBuffer | 36 | 0 | T | osSendMesg, osViBlack, osViSwapBuffer | 8007D094 | 800982C8:rw | [I] osViSwapBuffer + osViBlack + komunikat. |
| 8007CEF4 |  | 2 | 0 | - |  |  |  | mała funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 8007CEFC |  | 2 | 0 | - |  |  |  | mała funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 8007CF04 |  | 2 | 0 | - |  |  |  | mała funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 8007CF0C |  | 2 | 0 | - |  |  |  | mała funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 8007CF14 |  | 96 | 0 | - | 8007CC80, 8007FC60, SubmitRspTask, osRecvMesg, osSendMesg | 8007D094 |  |  |
| 8007D094 |  | 139 | 1 | - | 8007CC80, 8007CF14, SubmitRspTask, SwapBuffer, osRecvMesg, osSendMesg, osSpTaskYielded |  |  | brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 8007D2C0 |  | 2 | 1 | - |  | 800661D4, 80075D68 |  | mała funkcja liściowa |
| 8007D2C8 |  | 34 | 2 | T | osSetIntMask |  |  | brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 8007D350 |  | 20 | 3 | T | osSetIntMask | 800661D4, 80075C28 |  |  |
| 8007D3A0 | VideoInit | 76 | 4 | - | osCreateMesgQueue, osCreateThread, osCreateViManager, osSetEventMesg, osStartThread, osViBlack, osViSetEvent, osViSetMode | 800661D4 |  | [I] osCreateViManager, osViSetMode, osViSetEvent, wątek i kolejki. |
| 8007D4D0 |  | 28 | 1 | - | __osDisableInt, __osRestoreInt | VideoInit | 800981B4:r |  |
| 8007D540 |  | 71 | 1 | T | 80087840, osVirtualToPhysical | osSpTaskLoad |  |  |
| 8007D65C |  | 100 | 1 | - | 8007D540, 8007D830, 8007D8F0, 8007D930, __osSpRawStartDma, osWritebackDCache | SubmitRspTask | A0000000:r |  |
| 8007D7EC |  | 17 | 1 | - | 8007D830, 8007D930 | SubmitRspTask |  |  |
| 8007D830 |  | 12 | 0 | T |  | __osSpRawStartDma, osSpTaskLoad, osSpTaskStartGo | A4040010:r | mała funkcja liściowa |
| 8007D860 |  | 32 | 1 | T | __osSpGetStatus | 8007D094 |  |  |
| 8007D8E0 |  | 4 | 0 | - |  | osSpTaskYielded | A4040010:r | mała funkcja liściowa |
| 8007D8F0 |  | 16 | 1 | T |  | osSpTaskLoad | A4040010:r, A4080000:w | funkcja liściowa |
| 8007D930 |  | 4 | 1 | - |  | 8007FC60, osSpTaskLoad, osSpTaskStartGo | A4040010:w | mała funkcja liściowa |
| 8007D940 |  | 44 | 4 | T | 8007D9F0, osVirtualToPhysical | SubmitRspTask | A410000C:rw, A4100000:w, A4100004:w |  |
| 8007D9F0 |  | 12 | 0 | T |  | osDpSetNextBuffer | A410000C:r | mała funkcja liściowa |
| 8007DA20 |  | 60 | 0 | T | 800788D0, 8007FD60, __osDisableInt, __osRestoreInt | AudioThread | 800FC91C:rw, 800FC914:w, 800FC915:w, 800FC918:w, 800FC916:w, 800FC917:w |  |

## libc (8007DB10) – memcpy, strlen, sprintf (vfprintf), formatowanie liczb

| adres | nazwa | instr | par. | zw. | woła | wołana z | zmienne (R/W) | opis |
|---|---|---|---|---|---|---|---|---|
| 8007DB10 | MemCpy | 11 | 3 | T |  | 80046E48, 8004D9C4, 8004E348, 8004EB10… |  | [V] memcpy(dst,src,n) |
| 8007DB3C | StrLen | 10 | 1 | T |  | HashFileName, 8000F194, 8007DC30 |  | [V] strlen |
| 8007DB64 | StrChr | 19 | 2 | T |  | VFormat |  | [V] strchr |
| 8007DBB0 |  | 9 | 3 | - | MemCpy |  |  | brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 8007DBD4 | Sprintf | 23 | 4 | T | VFormat | 80009E70, 8000DAA4, TimDecompress, 800183B0… |  | [V] sprintf(buf,fmt,...) przez vfprintf (func_8007E2A0). |
| 8007DC30 |  | 412 | 4 | - | 8007E8F0, 8007F100, StrLen | VFormat | jtbl_80004754:r | zawiera switch (tablica skoków) |
| 8007E2A0 | VFormat | 404 | 4 | - | 8007DC30, StrChr | Sprintf | 8000473C:r | [I] Rdzeń vfprintf (flagi " +-#0"). |
| 8007E8F0 |  | 168 | 2 | - | 800791DC, 80079218, 8007F650, MemCpy | 8007DC30 |  |  |
| 8007EB90 |  | 346 | 0 | T | MemCpy | 8007F100 |  |  |
| 8007F0F8 |  | 2 | 0 | - |  |  |  | mała funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 8007F100 |  | 340 | 2 | - | 8007EB90, 8007F750, MemCpy | 8007DC30 | 80004888:r | rozbudowana logika warunkowa |
| 8007F650 |  | 64 | 4 | - | 800792BC, 80079318 | 8007E8F0 |  |  |
| 8007F750 |  | 36 | 3 | T |  | 8007F100 |  | funkcja liściowa |

## libultra2 (8007F7E0) – libultra: dalszy ciąg (sterowniki, DMA, pady)

| adres | nazwa | instr | par. | zw. | woła | wołana z | zmienne (R/W) | opis |
|---|---|---|---|---|---|---|---|---|
| 8007F7E0 |  | 112 | 0f | T |  | 8004FCA4, 80050CD0, 80074C3C, 80076200… | 800048B8:r, 800048C0:r, 800048C8:r, 80004A50:r, 800048D0:r | funkcja liściowa; liczy na floatach |
| 8007F9A0 |  | 16 | 0 | T | __osDisableInt, __osRestoreInt | 8007CB90 | 800981B4:r |  |
| 8007F9E0 |  | 36 | 3 | - | 80080EB0 | 80074584 |  |  |
| 8007FA70 |  | 12 | 3 | - |  | __osPiCreateAccessQueue, AudioInit, InputInit, RumbleInit… |  | mała funkcja liściowa |
| 8007FAA0 |  | 28 | 1 | T | 80077A00, __osSiRelAccess | RumbleInit | 800FCA51:w, 800FCA50:w |  |
| 8007FB10 |  | 44 | 2 | T | 8007FBC0, osInvalDCache, osVirtualToPhysical, osWritebackDCache | 80077390, 800774F8, 80077A70, 80077E00… | A4800000:w, A4800004:w, A4800010:w |  |
| 8007FBC0 |  | 12 | 0 | T |  | __osSiRawStartDma, 8007FD10, 80087CC0 | A4800018:r | mała funkcja liściowa |
| 8007FBF0 |  | 28 | 3 | - | __osDisableInt, __osRestoreInt | InputInit, VideoInit, osCreatePiManager, osCreateViManager |  |  |
| 8007FC60 |  | 8 | 0 | - | 8007D930 | 8007CF14 |  |  |
| 8007FC80 |  | 36 | 3 | - | 80080EB0 | 80074774 |  |  |
| 8007FD10 |  | 20 | 2 | T | 8007FBC0 | osInitialize | A0000000:r |  |
| 8007FD60 |  | 24 | 2 | T |  | 8007DA20, osInitialize | A4600010:r, 80000308:r | funkcja liściowa |
| 8007FDC0 |  | 4 | 1 | - |  | 800760F4 |  | mała funkcja liściowa |
| 8007FDD0 |  | 4 | 0 | T |  | __osSetTimerIntr, __osTimerInterrupt, 80079664, 800844E8… |  | mała funkcja liściowa |
| 8007FDE0 |  | 28 | 3 | - | __osDisableInt, __osRestoreInt | VideoInit | 800981B4:r |  |
| 8007FE50 |  | 126 | 3 | T | 800779B0, 80079218, 80079318, 80080048, 80080118, __osSiRawStartDma, osCreateMesgQueue, osGetTime… | RumbleInit, ContRescan | 800983A0:rw, 80098234:r, 80098230:r, 800FCA51:w, 800FCA50:w |  |
| 80080048 |  | 52 | 2 | - |  | osContInit | 800FCA51:r | funkcja liściowa |
| 80080118 |  | 62 | 1 | - |  | osContInit | 800FCA10:w, 800FCA51:r, 800FCA4C:w | funkcja liściowa |
| 80080210 |  | 56 | 4 | T | __osInsertTimer, __osSetTimerIntr | osContInit | 800983B0:r |  |
| 800802F0 |  | 35 | 0 | - |  | osCreateViManager | 800FCAC4:w, 800FCAC0:w, 800983B0:r, 800FCAC8:w, 800FCACC:w | funkcja liściowa |
| 8008037C |  | 94 | 0 | - | __osInsertTimer, __osSetCompare, __osSetTimerIntr, osGetCount, osSendMesg | 800844E8 | 800983B0:r, 800FCAD0:rw |  |
| 800804F4 |  | 29 | 2 | - | __osDisableInt, __osRestoreInt, __osSetCompare, osGetCount | __osTimerInterrupt, osSetTimer | 800FCAD0:rw |  |
| 80080568 |  | 98 | 1 | T | __osDisableInt, __osRestoreInt | __osTimerInterrupt, osSetTimer | 800983B0:r |  |
| 800806F0 |  | 4 | 0 | - |  | __osSetTimerIntr, __osTimerInterrupt |  | mała funkcja liściowa |
| 80080700 |  | 84 | 3 | T | __osDisableInt, __osEnqueueAndYield, __osPopThread, __osRestoreInt, osStartThread | __osDevMgrMain, __osPiCreateAccessQueue, __osPiRelAccess, __osSiRelAccess… | 80098220:r |  |
| 80080850 |  | 36 | 4 | T | 8007D830, osVirtualToPhysical | osSpTaskLoad | A4040000:w, A4040004:w, A404000C:w, A4040008:w |  |
| 800808E0 |  | 104 | 2 | T | 80077A00, 80080A80, 80080B7C, __osSiRawStartDma, __osSiRelAccess, osRecvMesg |  | 800FCA51:r | brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 80080A80 |  | 63 | 1 | - |  | 80077E00, 800808E0 | 800FCA50:w, 800FCAE0:w, 800FCA51:r, 800FCB1C:w | funkcja liściowa |
| 80080B7C |  | 53 | 2 | - |  | 80077E00, 800808E0 | 800FCA51:r | funkcja liściowa |
| 80080C50 |  | 84 | 3 | T | 80077A70, 80079E70, 8007A28C | 80057528, 80062CF0, 80063274 |  |  |
| 80080DA0 |  | 2 | 0 | - |  |  |  | mała funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 80080DA8 |  | 22 | 1 | T |  | 8007C9B0 | 800048E0:r | funkcja liściowa |
| 80080E00 |  | 14 | 2 | - | 800760A0, 800760D0 | 80081F4C |  |  |
| 80080E38 |  | 24 | 1 | - | 800760A0, 800760D0 | 80080EE8 |  |  |
| 80080E98 |  | 6 | 1 | T |  | 80081F4C | 80097400:r | mała funkcja liściowa |
| 80080EB0 |  | 12 | 0 | T |  | 80076BE8, 80076D90, 80079490, 8007C9B0… | 80097400:r | mała funkcja liściowa |
| 80080EE0 |  | 2 | 0 | - |  |  |  | mała funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 80080EE8 |  | 166 | 4 | - | 80080E38 | 80075D68 | 80097400:r, 800048E8:r |  |
| 80081180 |  | 192 | 2 | - | 800760D0, 80076800, 80081480, 80081540, 80081650, 800817A0, 80081954, 800830F0… | 8007612C |  |  |
| 80081480 |  | 13 | 3 | T |  | 80081180 |  | funkcja liściowa |
| 800814B4 |  | 35 | 3 | T |  |  |  | funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 80081540 |  | 12 | 3 | T |  | 80081180 |  | mała funkcja liściowa |
| 80081570 |  | 56 | 4 | T |  |  |  | funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 80081650 |  | 12 | 3 | T |  | 80081180, 800817A0 |  | mała funkcja liściowa |
| 80081680 |  | 72 | 4 | T |  |  |  | funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 800817A0 |  | 40 | 4 | T | 80081650, 80082D94, 80083750 | 80081180 |  |  |
| 80081840 |  | 10 | 3f | - |  |  |  | mała funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 80081868 |  | 59 | 3f | T |  | 80081A34 |  | funkcja liściowa; liczy na floatach |
| 80081954 |  | 56 | 3 | T |  | 80081180 |  | funkcja liściowa |
| 80081A34 |  | 116 | 1f | - | 80081868 | 80081C04 | 800048F0:r, 800048F8:r | liczy na floatach |
| 80081C04 |  | 166 | 0 | T | 80081A34, osVirtualToPhysical | 80081F4C | 800983C0:r, 800984BE:r |  |
| 80081E9C |  | 44 | 3f | T |  | 80081F4C |  | funkcja liściowa |
| 80081F4C |  | 341 | 4 | - | 80080E00, 80080E98, 80081C04, 80081E9C |  | jtbl_80004900:r, 800983C0:r, 800984BE:r, 80097400:r | zawiera switch (tablica skoków); brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 800824A0 |  | 42 | 1 | T |  | 80082914 |  | funkcja liściowa; liczy na floatach |
| 80082548 |  | 46 | 4 | T | osVirtualToPhysical | 80082DAC |  |  |
| 80082600 |  | 98 | 4 | T | osVirtualToPhysical | 80082DAC |  |  |
| 80082788 |  | 99 | 4 | T | osVirtualToPhysical | 80082914, 80082DAC |  |  |
| 80082914 |  | 137 | 4f | T | 800824A0, 80082788, osVirtualToPhysical | 80082DAC |  | liczy na floatach |
| 80082B38 |  | 151 | 3 | T | 800836B0 |  | jtbl_80004950:r, 80097400:r, 80004970:r | liczy na floatach; zawiera switch (tablica skoków); brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 80082D94 |  | 6 | 3 | - |  | 800817A0 |  | mała funkcja liściowa |
| 80082DAC |  | 209 | 3 | - | 80082548, 80082600, 80082788, 80082914 |  |  | brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 800830F0 |  | 59 | 3 | T |  | 80081180 | jtbl_80004980:r | funkcja liściowa; zawiera switch (tablica skoków) |
| 800831DC |  | 133 | 3f | T | osVirtualToPhysical |  | 800049A8:r, 800049B0:r | liczy na floatach; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 800833F0 |  | 17 | 1 | - | 80083B90 | 80081180 |  |  |
| 80083434 |  | 21 | 3 | - | 80083B90 | 80081180 |  |  |
| 80083488 |  | 21 | 3 | - | 80083B90 | 80081180 |  |  |
| 800834DC |  | 34 | 2 | - | 80076800, 80083B90 | 80081180 |  |  |
| 80083564 |  | 42 | 3 | - | 80076800, 80083B90 | 80081180 |  |  |
| 8008360C |  | 41 | 2 | - | 80076800, 80083B90 | 80081180 |  |  |
| 800836B0 |  | 40 | 1f | T |  | 80082B38, 80083750 |  | funkcja liściowa |
| 80083750 |  | 272 | 3 | - | 80076800, 800836B0, 80083B90 | 800817A0 | jtbl_800049C0:r, 800049D8:r | liczy na floatach; zawiera switch (tablica skoków) |
| 80083B90 |  | 8 | 4 | - |  | 800833F0, 80083434, 80083488, 800834DC… |  | mała funkcja liściowa |
| 80083BB0 |  | 4 | 0 | T |  | osInitialize |  | mała funkcja liściowa |
| 80083BC0 |  | 184 | 4 | T | 80077A70, 800783D0, 80079E70, 80079F6C, 8007A28C, 80083EA0, 800851B0 | 80063274 |  |  |
| 80083EA0 |  | 142 | 4 | T | 800840D8 | 80083BC0 |  |  |
| 800840D8 |  | 62 | 4 | T | 80077A70, 800795A0, 8007A28C | 80083EA0 |  |  |
| 800841D0 |  | 44 | 2 | - |  | __osSiRawStartDma, 80008DA8, 80066130 |  | funkcja liściowa |
| 80084280 |  | 32 | 2 | - |  | osInitialize |  | funkcja liściowa |
| 80084300 |  | 24 | 0 | - |  | osInitialize |  | funkcja liściowa |
| 80084360 |  | 98 | 1 | - | __osDisableInt, __osRestoreInt, __osTimerServicesInit, __osViInit, osCreateMesgQueue, osCreateThread, osGetThreadPri, osSetEventMesg… | VideoInit | 80098690:rw, 800FDEB0:w, 800FDEB2:w, 800FDEB4:w, 800FDEC8:w, 800FDECA:w |  |
| 800844E8 |  | 118 | 1 | - | __osTimerInterrupt, __osViGetCurrentContext, __osViSwapContext, osGetCount, osRecvMesg, osSendMesg |  | 800FDEE0:rw, 800FCACC:rw, 800FCAC0:rw, 800FCAC4:rw, 800FCAC8:rw | brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 800846C0 |  | 8 | 1 | - |  | osCreatePiManager, osCreateViManager | 80098220:r | mała funkcja liściowa |
| 800846E0 |  | 4 | 0 | T |  | 800844E8 | 800981B0:r | mała funkcja liściowa |
| 800846F0 |  | 100 | 4 | - | __osDisableInt, __osPiCreateAccessQueue, __osRestoreInt, osCreateMesgQueue, osCreateThread, osGetThreadPri, osSetEventMesg, osSetThreadPri… | BootThread | 800986B0:rw, 800986E0:r, 800986B4:w, 800986BC:w, 800986B8:w, 800986C0:w |  |
| 80084880 |  | 20 | 0 | - | osCreateMesgQueue, osSendMesg | __osPiGetAccess, osCreatePiManager | 800986E0:w |  |
| 800848D0 |  | 17 | 0 | - | __osPiCreateAccessQueue, osRecvMesg |  | 800986E0:r | brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 80084914 |  | 11 | 0 | - | osSendMesg |  |  | brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 80084940 |  | 56 | 4 | T | osVirtualToPhysical |  | A4600010:r, A4600000:w, 80000308:r, A4600004:w, A460000C:w, A4600008:w | brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 80084A20 |  | 292 | 1 | - | 80084EB0, 80084F50, 80084FB0, 80086B90, osRecvMesg, osSendMesg, osYieldThread |  | A4600010:w, jtbl_800049E0:r | zawiera switch (tablica skoków); brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 80084EB0 |  | 20 | 1 | - | __osDisableInt, __osRestoreInt | __osDevMgrMain | 80098240:rw |  |
| 80084F00 |  | 20 | 0 | - | __osDisableInt, __osEnqueueAndYield, __osRestoreInt | __osDevMgrMain | 80098220:r |  |
| 80084F50 |  | 24 | 1 | - | __osDisableInt, __osRestoreInt | __osDevMgrMain | 80098240:rw |  |
| 80084FB0 |  | 20 | 3 | T |  | __osDevMgrMain | A4600010:r, A0000000:r | funkcja liściowa |
| 80085000 |  | 20 | 1 | - | __osDisableInt, __osRestoreInt | SwapBuffer | 800981B4:r |  |
| 80085050 |  | 88 | 1f | T |  | AudioThread | 80098238:r, A4500010:w, A4500014:w, A4500008:w | funkcja liściowa |
| 800851B0 |  | 129 | 4 | T | 80077A00, 80077E00, 80077FC0, 800853B4, __osSiRawStartDma, __osSiRelAccess, osRecvMesg | 800777E0, 80079664, 80079A7C, 80079F6C… | 800FCA50:w |  |
| 800853B4 |  | 95 | 3 | - | 80077F10 | 800851B0 | 800FCAE0:w, 800FCB1C:w |  |
| 80085530 |  | 63 | 4 | T | 80079F6C | 8008562C |  |  |
| 8008562C |  | 257 | 4 | T | 80077A70, 80079E70, 8007A28C, 800851B0, 80085530 | 8005A258, 8005A314 |  |  |
| 80085A30 |  | 56 | 2 | - | __osDequeueThread, __osDisableInt, __osEnqueueAndYield, __osEnqueueThread, __osRestoreInt | BootThread, osCreatePiManager, osCreateViManager | 80098220:r, 80098218:r |  |
| 80085B10 |  | 36 | 3 | - | 80080EB0 | 80074610 |  |  |
| 80085BA0 |  | 156 | 3 | T | 80077A00, 80077A70, 80077E00, 800795FC, 80079664, 80079A7C, 8007A28C, 80085E10… | 8005A3F4 |  |  |
| 80085E10 |  | 433 | 1 | T | 80077A70, 80079C14, 80079E70, 80079F6C, 8007A28C, 800851B0, 800864D4, 80086688 | 80085BA0 |  | rozbudowana logika warunkowa |
| 800864D4 |  | 109 | 2 | T | 80079F6C | 80085E10 |  |  |
| 80086688 |  | 122 | 3 | T | 80079F6C | 80085E10 |  |  |
| 80086870 |  | 20 | 4 | - |  | RaceStartup, 8002A320, 8002A490, 8002C588… |  | funkcja liściowa |
| 800868C0 |  | 32 | 1 | T | __osProbeTLB | __osSiRawStartDma, __osSpRawStartDma, __osViSwapContext, AudioDmaCallback… |  |  |
| 80086940 |  | 48 | 1 | T |  | osVirtualToPhysical |  | funkcja liściowa |
| 80086A00 |  | 84 | 2 | T | 80079E70, 80079F6C | 80057528, 80062CF0, 80063274, 8007A380 |  |  |
| 80086B50 |  | 16 | 0 | T | __osDisableInt, __osRestoreInt | 8007CB90 | 800981B0:r |  |
| 80086B90 |  | 20 | 3 | - |  | __osDevMgrMain | A4600010:r, A0000000:w | funkcja liściowa |
| 80086BE0 |  | 36 | 0 | T | __osDisableInt, __osRestoreInt, osGetCount | 80009618, 800339C0, GameThread, 8005A45C… | 800FCAC8:r, 800FCAC4:r, 800FCAC0:r |  |
| 80086C70 |  | 117 | 3 | T | 800877C0 | 80081180 |  |  |
| 80086E44 |  | 235 | 4 | T |  |  |  | funkcja liściowa; brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 800871F0 |  | 75 | 0 | T |  | 8008731C |  | funkcja liściowa |
| 8008731C |  | 297 | 4 | - | 800871F0 |  |  | brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku |
| 800877C0 |  | 32 | 3 | T |  | 80086C70 |  | funkcja liściowa |
| 80087840 |  | 196 | 3 | T |  | 8007D540 |  | funkcja liściowa |
| 80087B50 |  | 92 | 0f | T |  | 80050CD0, 80076200, guOrthoF | 80004A28:r, 80004A30:r, 80004A38:r, 80004A50:r, 80004A40:r | funkcja liściowa; liczy na floatach |
| 80087CC0 |  | 20 | 2 | T | 8007FBC0 | osInitialize | A0000000:w |  |
