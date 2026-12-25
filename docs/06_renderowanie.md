# Renderowanie grafiki – jak gra rysuje klatkę

Oznaczenia: **V** = zweryfikowane w kodzie, **I** = wywnioskowane, **O** = zaobserwowane w zrzutach list rysowania z uruchomionego portu (`dl_race_1.txt`, `dl_race_4.txt`, Kues Bridge).

## 1. Droga klatki
1. Scheduler (`SchedulerThread`) wysyła komunikat klatki → `GameThread` (V).
2. Dla stanu 1 (wyścig) `RaceRender` (8004C148) buduje listę rysowania do jednej z **dwóch struktur klatki** `g_frames` (D_800CE6C8, stride 0x7BB8, podwójne buforowanie: indeks `1-D_8009224C`) (V).
3. Struktura klatki: +0x3A8 macierze (ortho, perspektywa), +0x4A8 początek DL, +0x48A8 dalszy obszar DL, +0x7BA8 wskaźnik segmentu 2, +0x7BB0 flaga, +0x7BB4 flagi (bit 0 = klatka menu) (V/I).
4. `BuildRspTask` (8004D470) wypełnia struktury **OSTask** (typ 1 = GFX): 0x800 B bufor yield, stos DRAM `D_800FF0E0` 0x400 B, bufor wyjściowy `D_800999D0`, `data_ptr = dlStart`, `data_size = (dlEnd-dlStart)*8`. Zadanie nr 2 używa **L3DEX 1.21** (D_80006D80), pozostałe **F3DLX 1.21** (D_80005950); menu/HUD używa **F3D 2.0H** (D_80007D70) (V).
5. Zadania trafiają do schedulera (`SubmitRspTask` 8007CBE0 = osSpTaskLoad+StartGo), po RDP `SwapBuffer` (8007CE64 = osViSwapBuffer) (I).
6. Każda DL kończy się `FULLSYNC (0xE9)` + `ENDDL (0xB8)`; kontrola przepełnienia: assert w `gfx2d.c` (`glist2D-&i->dp < GLIST_LEN*sizeof(Gfx)`, linie 145 i 0x1B0) (V).

## 2. Segmenty RSP
Na początku każdej DL: `MOVEWORD` segment 0 = 0, **segment 1 = D_800993E4** (statyczny blok: viewporty i gotowe DL trybów RDP; adresy `0x01000000..0x010001D8`), **segment 2 = frame+0x7BA8** (dane dynamiczne klatki) (V).
Odwołania `0x010000B0`, `0x01000000`, `0x01000090`, `0x01000130`, `0x01000168` to wywołania `G_DL` do stałych bloków (ustawienia trybu RDP, wspólny stan) (I).

## 3. Macierze i viewporty
- Ortho: `guOrtho` (80078E50), perspektywa: `guPerspective` (80076FB4), iloczyn: `guMtxCatL` (8007AB90), wszystko przez SDK `gu*` (V).
- `RaceRender` wybiera zestaw viewportów od liczby graczy (`stack[0x38]` = indeks w tabeli viewportów: 1P → 0, 2P → 3 (lub `<<5` dla trybu 2P pionowego, pole `+0x28`), 3–4P → 5). Wpis viewportu = 0x10 B pod `0x01000000 + (indeks<<4)`, ładowany `G_MOVEMEM (0x03800010)` (I).
- Dla 3 graczy `func_8004BB10` buduje osobne macierze ortho/perspektywy (czwarta ćwiartka jest wypełniana inaczej) – stąd pętla per gracz (V/I).
- Rozdzielczość logiczna ekranu jest zapisana w stałych rodata (D_80002040 ..D_800020BC: zakresy ortho i perspektywy) (I).

## 4. Rysowanie w klatce wyścigu (kolejność w `RaceRender`)
1. Stałe: SETGEOM/CLRGEOM, tryby, `D_80092190=22` (liczba sekcji dla 1P), `D_8009218C=20`.
2. **Niebo / tło**: bufor list nieba od `D_800C6268` (`g_skyDlWrite`), zadanie L3DEX (O: ~46–61 linii, 13 OTHERMODE_H).
3. **Tor**: dla każdego gracza `DrawTrackForPlayer` (80017760) → `BuildTrackDL` (80016E34) + listy obiektów (80016764). Liczba sekcji zależy od liczby graczy (1P 22/20, 2P 18, 3P 14, 4P 10) (V).
4. **Statki i obiekty**: `DrawShips` (800110A0) i `DrawBackground` (80011CE0); sortowanie po materiałach przez „render lists” (rozdz. 5).
5. **HUD / 2D**: `hud.c` (liczniki, napisy) i `gfx2d` (sprite'y, teksty) → ostatnie zadanie F3D 2.0H.

## 5. Listy rysowania sortowane po materiałach (n64render.c) (V)
- `RenderListInit(list,start,count)`: `count*12` B węzłów + bufor 0x320 B.
- Kubełek na materiał; tablica wskaźników DL materiałów `D_800A5198`. Węzeł 12 B: `next`, `znacznik`, `DL`.
- `RenderListAdd` (8004FA30) wkłada obiekty do kubełków; `RenderListFlush` (8004F790) przechodzi kubełki i emituje `G_DL` materiału + obiektów; materiały przezroczyste mają ujemny znacznik.
- Pula węzłów: `D_800C4628`, start `D_800C3440`.
Dzięki temu każdy materiał (tekstura + tryb) ustawia się raz na klatkę.

## 6. Tekstury
`LoadTexture` (800349C0, Tim.c:181) → `TimDecode` (8000FE28, alokacje „texture alloc”, „Palette alloc”, „newTex”) → dekompresja `TimDecompress` (800104DC). Pliki Tim z WAD przez `WadOpen`. Tekstury toru wczytuje `TrackLoadChunks`; animowane: `TrackFx_LoadAnimTex` (8004E008) i pokrewne (8004D76C, 8004E188, 8004EA38, 8004EE78) wybierane przez `D_800C5B2C` (V).

## 7. 2D, tekst, ekrany stałe
- `RenderMessageFrame` (80034290): ekran „RUMBLE PAK COMPATIBLE / PLEASE WAIT”.
- `RenderIdleFrame` (80034658): klatka bez gry (6 zadań, ortho + perspektywa).
- `RenderFrontendFrame` (80035240): menu (F3D 2.0H).
- Tekst: 80035C98/80035F1C/800361B4 (wersje rysujące napisy), `DrawTextBox` (8002B9E4), `DrawTextShadow` (8002CB40).

## 8. Tryby RDP / geometria – obserwacje (O)
Z zrzutu klatki wyścigu (Kues Bridge):
| element | COMBINE (RDP) | tryb | uwagi |
|---|---|---|---|
| tor (tekstura × kolor wierzchołka) | `0x119623FF 2FFFFF`, `0x121824FF 33FFFF` | OTHERMODE_L `0x00552008/00552220/00552230` | 1P: 368 VTX, 196 TRI2 w zadaniu toru |
| ustawienia domyślne | `0xFFFFFF FFFE793C` (SHADE) | | co zadanie |
| statki/obiekty | `0xFFFFFFFF FCF279` (PRIM×SHADE), `0x11FE23FF FFF3F9` | `0x00504240/00504A50` | CULLDL/POPMTX (F3D 2.0H) |
| przełączanie culling | SETGEOM/CLRGEOM `0x1000` (cull front/back) | | 30× w zadaniu toru |
Liczba wywołań rośnie z liczbą graczy: CULLDL/POPMTX 37 (1P) → 84 (4P); zadanie toru w 4P ma inną budowę (376 TRI2, 316 SETTIMG, 0 VTX – wierzchołki ładowane wcześniej) niż w 1P (368 VTX).

## 9. Zależność od liczby graczy (ważne dla portu)
- Rozmiar buforów DL: `func_800164C0` (nie podmieniać – crash).
- Sekcje toru, progi odległości obiektów (`DrawShips`: 1P 0x4B0/0x320, 2P 0x3E8/0x258, 3–4P 0x1C2/0x190).
- W 4P ładowane są **inne zasoby toru** (inne DMA z ROM) – uboższa sceneria i inne kolory podłogi są w oryginale (potwierdzone w emulatorze), nie są błędem portu.
- Flaga wieloosobowa `g_multiFlag` (D_80096994) zmienia kolejność odczytu chunków toru i indeks animowanych tekstur.
