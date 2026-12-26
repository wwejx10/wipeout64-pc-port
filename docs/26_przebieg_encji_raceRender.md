# 26 – Okno encji w `RaceRender`: `DrawShips` i `func_800368E0`

**[V]** = z pseudokodu (`pseudo_c/scenedraw.c`, `gfx2d-text.c`) i asemblera; **[I]** = wniosek. Uzupełnia doc 25.

## `func_800110A0` = `DrawShips` [V]
- Wołana z `RaceRender` w oknie, w którym `D_8008A9D0` jest już ustawione (doc 25: ustawienie w delay slocie wywołania 0x8004CB78).
- Opis z bazy: rysowanie statków/obiektów; progi dystansu zależne od liczby graczy: 1 gracz → `0x4B0` (1200), 2 → `0x3E8` (1000), 3 i 4 → `0x1C2` (450) (zapis na stos 0x80011138/48/58/60).

## `func_800368E0` – przebieg po encjach [V]
Wołana z `RaceRender` (po `DrawShips`; po jej zakończeniu `D_8008A9D0` zerowane – doc 25):
1. Gdy `D_8008A9D0 != 0` – pętla po 4 slotach: bajt flagi slotu = 0, a przy `D_80091C22 > 0` ustawiany na `a0` (0x8003693C–48) [znaczenie nieustalone].
2. `RenderListReset(&D_800C4580)`.
3. **Pętla po 0x34 (52) encjach:** jeśli `encja+0x0` (s16 typ/żywotność) > 0 → wywołanie funkcji zapisanej w `encja+0x44`: `(*encja->callback)(a0, a1, encja, a2)` (0x8003698C–90; `a0..a2` przekazane z `RaceRender`, na stosie `s6` i `s3` – wynik poprzedniej encji) [V]. Rozmiar encji (krok wskaźnika) – nieustalony (inkrementacja nie występuje w odczytanym fragmencie).
4. Gdy `D_8008A9D0 != 0` – pętla po 4 slotach: jeśli `slot+0 (s16) > 0` → bajt = `s4`; jeśli bajt ≠ 0 → `func_80043538(slot)` (0x800369D0–E8) [znaczenie nieustalone].
5. `RenderListFlush(&D_800C4580, s3)`.
Callbacki encji (`+0x44`) to funkcje broni/efektów z `entities.c`; **to w tym przebiegu wykonuje się logika trafień** (doc 23) [V z struktury wywołania].

## Konsekwencja dla 60 FPS [I]
Przebieg po encjach odbywa się w każdym `RaceRender` (też na klatkach pomijanych), więc trafienia i efekty broni są liczone 60 razy na sekundę, podczas gdy `RaceUpdate` (liczniki, timery) – 30 razy. Zgodne z doc 11.

## Nieustalone
- Stride encji, pola `+0x0`/`+0x44` poza tym, co wyżej; znaczenie `func_80043538` i `D_80091C22`.
- Wartość `*(0x800A9F70) == -1` – występuje w `func_80027FA0`, `func_8002824C`, `func_800283EC`, `func_800286D0`, `func_8002D350` (doc 03), niezbadane.
