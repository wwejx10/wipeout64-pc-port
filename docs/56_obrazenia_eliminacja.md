# 56. `func_80042764` – eliminacja i ostrzeżenie o niskiej energii (0x80042D74–0x80043244)

Legenda: [V] = asembler, [I] = wniosek, [?] = nieustalone. Ciąg dalszy doc 54.

## Eliminacja ofiary [V]
Po przekroczeniu progu (doc 54 krok 7) i pominięciu przypadku `g_gameType == 1` (0x80042D74: gdy `*(0x800AA088…-0x5F78) == 1` skok do 0x80042EB4 bez licznika):
1. **Licznik odliczania po eliminacji** `0x800A9EC0 + 4·ofiara` (`lui 0x800B −0x6140`) = **0x3C (60)** gdy `0x800C5B30 == 1` (jeden gracz), w trybach wieloosobowych **6** [V].
2. Dla ofiary będącej graczem 1–4 (`0x800A5E2C`, `0x800A9F8C/90/94`): zapis do wskaźnika kamery/stanu gracza (`0x800A1044` dla gracza 0, `0x800A5E18/1C/20` dla graczy 1–3) wartości `0x8009B968` (`−0x4698`) – prawdopodobnie przełączenie na „martwą” kamerę/widok [I], oraz **zdjęcie bitu `ship+0x10 &= ~4`** (flaga bitowa 4 – np. stan AutoPilot/„żywy”; doc 34) [V].
3. **Zaliczenie zabójstwa:** jeśli źródło `s4 != 0` → `właściciel = s4+0x41`, licznik **`ship[właściciel]+0xF0 += 1`** (@0x80042EF0, odczyt kill-counter, doc 18/23). Dla źródła 0 (np. typ 130 z `func_80023838`) właściciel brany z tablicy `0x800AECC0`+… (`-0x5140`) [V; semantyka [?]].
4. Typy 128 i 129 (naprawy/zdarzenia środowiskowe): pomijają ścieżkę zabójstwa (`sltiu typ−0x80 < 2`), ustawiają błyski osłony `0x800AD750/0x800AD700 = 0xFF` (doc 46).

## Ostrzeżenie o niskiej energii dla graczy [V]
Dla każdego z 4 graczy (po kolei, @0x80042F58–0x80043244): `próg = 3·(func_80020CF8(gracz)/4)` (=75% maksimum, dzielenie ze zaokrągleniem do 0). Jeśli poprzednia wartość zapamiętana w **`0x80091FD8 + 4·gracz`** (zakres cofany) ≤ próg, a bieżący licznik obrażeń `tabela[gracz]` > próg (przekroczenie 75% w górę) → **`PlaySfx(0x14, 0x1FE, 0xF, 0x100)`** (dźwięk ostrzeżenia). Na końcu zapamiętuje bieżącą wartość w `0x80091FD8 + 4·gracz` [V].

## 60 FPS [I]
Cała funkcja jest blokowana hakiem na klatce skip (wejście: `*(0x807FF1F0)` ≠ 0 → `r2=0; return`), więc eliminacja i dźwięk ostrzeżenia odpalają się raz, na klatce aktualizacji. Licznik `0x800A9EC0` (60 → odliczanie w logice 30 Hz = 2 s) – zob. doc 5/18 [I].

## Nieustalone [?]
Kto dekrementuje `0x800A9EC0`; dokładna rola `0x8009B968`; tablica `0x800AECC0` (źródło zabójstwa dla typu 130).
