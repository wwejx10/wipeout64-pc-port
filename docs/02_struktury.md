# Struktury i kluczowe zmienne

## frontendOptions_g (D_800C5B20) – opcje wyścigu z menu (V)
| offset | typ | pole |
|---|---|---|
| +0x00 | u32 | drużyna (<15) |
| +0x04 | u8 | klasa drużyny (<4); RaceInit kopiuje do D_800A9F00+8 i D_800A10C0 |
| +0x08 | u32 | numer pliku WAD toru |
| +0x0C | u32 | (używane do porównania „czy ten sam wyścig”) |
| +0x0F | u8 | liczba okrążeń (RaceInit ustawia laps-1) |
| +0x10 | u8 | **numPlayers** (≤4); kopia w D_800C5B30 |
| +0x14.. | s32[4] | ownShip[i] (indeks statku gracza, nie -1) |
| +0x24.. | s32[4] | screenLayout[i] |
| +0x3B+4*i | u8 | port pada gracza i |
Assert-y w `StartRace` (frontend.c linie 0x797–0x7AE) potwierdzają te ograniczenia.

## Statek (element g_shipArray = D_800AA0A4, krok 264 B = 0x108) (I)
| offset | znaczenie |
|---|---|
| +0x08 | wskaźnik do powiązanego obiektu/sekcji |
| +0x10 | flagi: 0x40 (sterowany/aktywny), 0x08, 0x04 (czyszczone przez CamHandler_Wrap) |
| +0x44/+0x48/+0x4C | pozycja (używana przez kamerę) |
| +0x74/+0x76/+0x78 | kąty orientacji |
| +0xB0 | u16 flagi (0x8000) |
| +0xBE | u8 stan statku (2,5,15,18 mają specjalną obsługę wibracji/uszkodzeń) |
| +0xE4 | prędkość/wartość używana do wygładzania kamery |
| +0x104 | wskaźnik funkcji zachowania statku |
Indeksy statków graczy: D_800A5E2C (P1), D_800A9F8C, D_800A9F90, D_800A9F94 (-1 = brak).

## Kamera (V częściowo)
Obiekt kamery: +0x00 wskaźnik pozycji (VecSet3), +0x04 cel, +0x08/+0x0A/+0x0C kąty (s16), +0x14/+0x16/+0x18 przesunięcia.

## Sterta (HeapInit/HeapAlloc) (V)
Nagłówek sterty: +0 flaga, +4 rozmiar całkowity, +8 wolne bajty, +0xC pierwszy blok, +0x10 lista, +0x14 magic 0x12345678.
Blok: +0 użyty, +4 rozmiar, +0xC dane, +0x10 następny, +0x14 magic, +0x18 linia, +0x1C nazwa pliku.

## Uchwyt pliku WAD / strumień (I)
+0x06 pozycja czytania (u16), +0x08 liczba rekordów, +0x0C wskaźnik danych, +0x20/+0x24/+0x28 tablice rekordów.

Pełna lista zmiennych: `03_zmienne.md`.
