# Architektura gry

## Start i wątki (zweryfikowane w kodzie)
1. `EntryBoot` (80065BB0): `osInitialize`, tworzy wątek **BootThread** (prio 10).
2. `BootThread` (80065C38): tworzy PI manager, wątek **SchedulerThread** (80065DC0, prio 6), po czym zostaje jako wątek bezczynności (prio 0). Liczy klatki bez zmian wejścia (`D_800969B0`), po 61 klatkach woła `HeapWalk` na stertach `D_80099614/18`.
3. `SchedulerThread`: pętla na kolejce komunikatów (13 typów, tablica `jtbl_80003C70`): retrace VI, koniec zadań RSP/RDP, pomiar czasu klatki (`osGetTime`, `D_800CBB80`), wysyła klatkę do GameThread (kolejka `D_800C31D8`) i zleca odczyt padów.
4. `InputInit` (8000F220) → `RumbleInit` (80049B6C): wątek odczytu padów (80049950, prio 4) i wątek wibracji (800499B4, prio 3).
5. `AudioInit` (80008C50): sterta audio, syntezator 22050 Hz, wątek audio (80075610), DMA próbek przez `osEPiStartDma`.
6. `GameThread` (8004A1EC): główna pętla gry (poniżej).

## Pętla gry i stany (`D_80092180` = g_gameState)
`GameThread` czeka na `osRecvMesg(D_800C31D8)` (komunikat klatki). Jeśli trzeba, inicjalizuje stan, potem wykonuje klatkę według `g_gameState`:
| stan | znaczenie | co się dzieje |
|---|---|---|
| 0 | start/logo | `func_8004D5A4` |
| 1 | wyścig | gdy `g_raceLoaded==0`: `RaceInit` (80029A70); potem `RaceUpdate` (8004A660) + `RaceRender` (8004C148) |
| 2,3 | nieużywane | pusta klatka |
| 4 | menu (frontend) | gdy `g_frontendLoaded==0`: `FrontendInit` (8005C388); potem `FrontendUpdate` (8005B2D4) + `FrontendRender` (80052334) |
Przejście menu → wyścig robi `StartRace` (80052E40): kopiuje wybór do `frontendOptions_g` (D_800C5B20), ustawia `g_gameState=1`, `g_raceLoaded=0`.
Monit o Rumble Pak: w pętli gry, dla każdego gracza, jeśli kontroler obecny i wciśnięto A (bit 0x8000 w `D_800AA0F8[port]`) → `ContRescan` (80049D08).

## Wyścig
- **RaceInit** (Race.c): alokacje w stercie z nazwą pliku i linią; ładuje WAD toru (`frontendOptions_g+8`), ustawia `g_multiFlag = (graczy>=2)`, woła `TrackLoadChunks` (8000F7E0), buduje wierzchołki/ściany/sekcje/listę widoczności (Track.c: 80015CA0, 80016144, 80016340, 80016590, bufory DL 800164C0), efekty toru według `D_800C5B2C` (switch `jtbl_800013A0`: 8004EA38, 8004EE78, 8004E008, 8004D76C, 8004E188), checkpointy (800183B0), statki, kamery.
- **RaceUpdate**: dla każdego gracza ustawia funkcje kamery i statku, aktualizuje wibracje (`PlayerRumbleUpdate`), pady, pozycje, bronie, AI.
- **RaceRender**: per gracz kamera i viewport; `DrawTrackForPlayer` (80017760: liczba sekcji zależy od liczby graczy: 1P 22/20, 2P 18, 3P 14, 4P 10), `DrawShips` (800110A0), tło (80011CE0), HUD.
- Wiele elementów zależy od `g_numPlayers` (D_800C5B30): rozmiary buforów DL, progi odległości rysowania, zasięg sekcji, wybór zasobów toru (w 4P ładowane są inne dane toru niż w 1P – to uboższy zestaw scenerii, potwierdzony w emulatorze).

## Kamery
Każdy gracz ma wskaźnik funkcji trybu kamery: `D_800A1044` (P1), `D_800A5E18`, `D_800A5E1C`, `D_800A5E20`. Handlery: 8001ACAC, 8001AF88 (stała), 8001B084 (pościgowa, domyślna), 8001B478, 8001BC94, 8001BE9C, 8001C130. Statek ma własny wskaźnik zachowania w polu `+0x104` (8002033C, 80020C40, 80020F30, 80027B20).

## Pamięć
Własny alokator sterty (mem.c): nagłówek bloku 0x20 B (flaga, rozmiar, dane, następny, magic 0x12345678, linia, plik), `HeapAlloc(heap,size,file,line,flags)`. Brak pamięci → wołający woła `ErrorHang(komunikat,plik,linia)` (pętla nieskończona). Sterty: główna `D_80099610`, pomocnicze `D_80099614/18`.

## Pliki (WAD)
`WadOpen` (80019010) otwiera plik po numerze; `StreamBegin/StreamRead` czytają rekordy, dekompresja w `Init.c`. Pliki toru: `frontendOptions_g+8`. Dane ładowane z ROM przez DMA PI (`osPiStartDma`), strumieniowo.

## Wejście i wibracje (zweryfikowane)
- `D_8008A9F0` – maska podłączonych kontrolerów (`osContInit`). `D_8009BD24` – przyciski pada 1.
- Port pada gracza i = bajt `frontendOptions_g[+0x3B + 4*i]`.
- Wibracje: wątek 800499B4 odbiera `{typ, port}` z kolejki `D_800BEF80`: typ 1 → `func_800774F8` (silnik wł.), 0 → `func_80077390` (wył.). `D_800BEF40[port]` = Rumble Pak wykryty, `D_8009205C[port]` = wibracja trwa, `D_8009204C[gracz]` = licznik. Semafor pakietu: `PakLock/PakUnlock` (kolejka `D_800BEFC0`) chroni wspólny dostęp pakiet/Controller Pak.
- Wniosek dla portu: wibracja jest per port, zapis na Controller Pak idzie przez port 1 (napisy: „controller pak … controller 1”).

## Grafika i audio
- Zadania RSP: `SubmitRspTask` (8007CBE0), zamiana buforów `SwapBuffer` (8007CE64), VI w `VideoInit` (8007D3A0). Mikrokody: F3DLX 1.21, L3DEX 1.21, F3D 2.0H (`UCODE_NOTES.md`).
- Lista rysowania budowana w buforach `D_800C44D8` (tor), `D_800C4550`, `D_800C45F8` (obiekty); rozmiar zależy od liczby graczy (`func_800164C0`).
- Audio: biblioteka al* (0x800733C8–0x80076660), wątek 80075610, `osAiSetNextBuffer` w 80075D68.
