# 25 – Flaga `D_8008A9D0`: okno aktualizacji encji/broni w `RaceRender`

**[V]** = z asemblera (`RecompiledFuncs/funcs_7.c`, `funcs_*`), **[I]** = wniosek. Adres `0x8008A9D0`, ROM: wartość początkowa 0.

## Zapisy [V]
Tylko dwa miejsca, oba w `RaceRender` (`func_8004C148`, game.c):
- **0x8004CB7C:** `D_8008A9D0 = (*(0x800A9F70) == 0xFFFFFFFF)` – w delay slocie wywołania `func_800110A0(...)` (0x8004CB78). Obliczenie: `nor v0,zero,v0; sltiu v0,v0,1` na wartości z 0x8004CB60 (`lw -0x6090($v0)`, `v0 = 0x800B…` → 0x800A9F70).
- **0x8004CC3C:** `D_8008A9D0 = 0` – w delay slocie skoku po `func_800368E0(...)` (0x8004CC28–C38).
Czyli flaga jest ustawiana tuż przed wywołaniem `func_800110A0` i zerowana po `func_800368E0` w tym samym przebiegu `RaceRender`.

## Odczyty [V]
Pierwsza instrukcja (lub jedna z pierwszych) większości funkcji broni/encji w `entities.c` (np. `func_8003833C` 0x80038340: `if (D_8008A9D0 == 0) goto koniec`; podobnie 0x80038A94, 0x80038B40, 0x80038C08, 0x80039194 … 0x8003CC1C – ok. 20 miejsc) – funkcja wykonuje swoją logikę **tylko gdy flaga ≠ 0**.

## Znaczenie [I]
- Logika pocisków/broni (kolizje i obrażenia, doc 23) wykonuje się wyłącznie w oknie czasowym wewnątrz `RaceRender`, w którym flaga jest ustawiona (jeśli `*(0x800A9F70) == -1`). To zgadza się z ustaleniem z doc 11, że trafienia liczą się w `RaceRender`, także na klatkach pomijanych (60 FPS).
- `0x8008A9D0` mieści się w zakresie przywracanym `0x80089000–0x80092180`, ale jest ustawiana i zerowana w obrębie jednego `RaceRender`, więc przywracanie nie zmienia jej zachowania.
- Znaczenie `*(0x800A9F70)` (czy wartość −1 oznacza np. „brak ścieżki/zamrożenie") – nieustalone (użycia: `func_80027FA0`, `func_8002824C`, `func_800283EC`, `func_800286D0`, `func_8002D350` wg doc 03).

## Nieustalone
- (Wyjaśnione w doc 26: `func_800110A0` = `DrawShips`, `func_800368E0` = przebieg po 52 encjach.)
- Dlaczego przy `0x800A9F70 != -1` logika broni jest wyłączona.
