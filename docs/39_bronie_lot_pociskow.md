# 39. Lot i trafienie pocisków namierzających – `func_80038AD8` (Missiles, Shield Raider, typy 13/30)

Legenda: [V] = asembler (0x80038AD8–0x800396AC), [I] = wniosek, [?] = nieustalone. Etap startowy: doc 38.

## Przebieg jednego kroku [V]
1. **Cel `encja+0x40 == −1`** (brak namierzenia) → tylko `func_80041B90` (lot prosto, bez trafień w tej gałęzi) i koniec.
2. **Reszta wykonuje się tylko gdy `D_8008A9D0 ≠ 0`** (doc 25) – czyli w każdej klatce renderu z ustawioną flagą (z cofaniem stanu na klatce pomijanej).
3. **Naprowadzanie:** wektor do celu = (pozycja statku-celu `ship+0x44/48/4C` − `encja+0x2C/30/34`) >> 3; odległość `func_80019F90`, kąty przez `func_80014C30` (atan2) → różnica yaw/pitch do `encja+0x3C/0x3E` zawijana do ±0x800; **zmiana kąta = połowa różnicy na krok** (`sra 1`, Electro Bolt: 1/4).
4. **Prędkość:** z kątów (`func_80014C5C/80`); tłumienie poprzedniej prędkości zależne od `D_800A10C0` (u16 z 0x800A10C0): `< 2` → `v −= v>>2` (×0,75), inaczej `v −= v/6` (×5/6; mnożenie przez 0x2AAAAAAB). Sens `D_800A10C0` = klasa prędkości [V, doc 02/29] (**korekta [V]:** to NIE jest liczba graczy – `RaceInit` (0x80029B68) kopiuje do niego bajt z `0x800C5B24`, który zapisuje funkcja menu `func_80055B2C` (0x80055B7C) z rekordu wybranej pozycji menu (`[0x80092390]·0x40 + … + 0x30`); wartość 0–3 służy też jako indeks tablic `0x80091B28` (4 wpisy po 4 B, doc 72). Zgodnie z doc 02 i 29 to **klasa prędkości (0–3)**; źródło w menu potwierdzone [V], nazwa pozycji menu [?]).
5. Pozycja += prędkość; kolejna sekcja toru `func_8001CA78`; **pułap/podłoga: `encja+0x30` ≥ (wartość toru − 0x12C)**; `życie −= 1` (gdy 0 → slot `D_800A9EB8…` zwolniony, `slot+4 = 0`); aktualizacja obiektu graficznego (`func_80019808`, `func_800199B0`, `func_80019E2C`, dodanie do listy `func_8004FA30`, `D_800A0F34 += 1`).
6. **Trafienia (pętla po 15 statkach, tylko gdy `D_8008A9D0 ≠ 0`):** pomija statki wyeliminowane (`ship+0xB0 & 0x8000`) i, zależnie od `g_gameType` (0x800AA024 == 3) oraz `D_800C5B30+0x10` (tryby drużynowe 2/3/4), własnego właściciela/sojuszników. Trafienie, gdy `func_8001CEC4(Δ>>3) < 0x64` (100). Statki z `ship+0x10 & 0x4000` i ze Stealthem (`ship+0xB0 & 0x100`) są pomijane (bez trafienia).
   - typ encji `+0x42 == 0x12` (**Shield Raider**) → ścieżka `0x80038DD4` → `func_800388E0` (osobny efekt; nie czytany [?]);
   - `+0x42 == 0x15` (typy 21/30) → `func_80042764(0x15, …)` (obrażenia typu **21**, wartość −50; KOREKTA: wcześniej błędnie 0x16 – zob. doc 53);
   - pozostałe (**Missiles = typ obrażeń 2**): statek AI dostaje spowolnienie (prędkość `ship+0x54/58/5C` −25%, losowe `ship+0x7E/0x80` przez `func_8001CFAC`); właściciele-gracze → **wibracja** `func_80049720(0x14, port)` + `func_80049738(8, port)`; potem `func_80042764(2, …)`, dźwięk `PlaySfx(0xB, 0xA0)`, **życie = −2**, slot zwolniony.
7. Kolizja ze ścianą toru: pętla po wpisach toru z `func_80026C00` (≤0 = uderzenie) → ścieżka eksplozji (życie −2, slot zwolniony, `PlaySfx(0xB,0xA0)`); na końcu `func_80040864` (efekt końcowy).

## 60 FPS [V logika / I wnioski]
- Wszystkie zmiany stanu pocisku (kąt, prędkość, pozycja, życie, slot) leżą w tablicy encji/slotów, które port cofa na klatce pomijanej → krok liczony **raz na 30 Hz** (patrz doc 35). **OK.**
- Na klatce pomijanej trafienie jest wykrywane i wykonuje skutki niecofane: **wibracja** (`80049720/38`), **dźwięk** `PlaySfx(0xB,0xA0)` (klucz 0xA0 ≠ 0 – drugi dźwięk z tym samym kluczem jest pomijany, jeśli pierwszy jeszcze gra [doc 32]), **RNG**; obrażenia i eliminacje blokuje hak. Skutek [I]: przy trafieniu możliwa **podwójna wibracja/dźwięk** (klatka pomijana + aktualizacji) – kosmetyczne.
- Na klatce z aktualizacją test trafienia (próg 100) używa pozycji statków przesuniętych o pół kroku wstecz (port interpoluje statki, doc 35 §1). Efektywny promień trafienia względem ruchu statku zmienia się o ≤ ½ kroku ruchu statku [I]. **Ryzyko niskie**; czy to realnie zmienia skuteczność – wymaga testu w grze.
- Naprowadzanie na klatce aktualizacji celuje w pozycję interpolowaną – zgodną z tym, co widzi gracz [I].

## Werdykt (Missiles / Shield Raider-lot / typy 13, 30) [I]
**OK funkcjonalnie; ryzyko niskie** (przesunięcie promienia trafienia o pół kroku; podwójna wibracja/dźwięk).

## Nieustalone [?]
`func_800388E0` (efekt Shield Raider, ścieżka 0x80038DD4), `func_80040864`, sens `D_800A10C0`, wartości obrażeń typu 2 (tabela doc 23).
