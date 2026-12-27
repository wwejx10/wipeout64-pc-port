# 27 – `func_80043538`: wygaszanie efektów per slot (kolor/migotanie), 60 FPS

**[V]** = z pseudokodu `entities.c` (0x80043538, 117 instr.); **[I]** = wniosek. Wołana z `func_800368E0` (doc 26, pętla po 4 slotach, tylko gdy `D_8008A9D0 != 0`) i z `FrontendUpdate`.

## Co robi [V]
Dla slotu `a0` (0..3) wylicza trzy bajty wyjściowe (`out+0`, `out+1`, `out+2`, gdzie `out` to wskaźnik z ramki wołającej `a1`):
- `out+0`: porównanie sumy `D_800AD748[slot] (s16) + D_80091E94[slot] (s16)` z 0x100; wartość bajtu wybierana z młodszych bajtów jednej z tych tablic,
- `out+1`: suma `D_800AD740[slot] + D_80091E94[slot] + D_80091C22 + D_80092394` (< 0x100) wybiera wartość z `D_800AD740[slot]`/`D_80091E94`/`D_80091C22`/`D_80092394`,
- `out+2`: suma `D_800AD6F8[slot] + D_80091E94[slot] + D_80092394`.
Potem wygaszanie – w KAŻDYM wywołaniu:
- `D_80091E94[slot]` (s16): jeśli > 0, `−= 0x14` (20); minimum 0 (0x8004369C–AC, B0–BC),
- `D_80091C22` (s16): jeśli > 0, `−= 0xA` (10); minimum 0,
- `D_80092394` (s32): jeśli > 0, `−= 0x19` (25); jeśli < 0x32 (50) → 0.
Zwraca wartość `D_80092394` po aktualizacji.

## Kto ustawia liczniki [V, zapisy po wzorcu `sh/sw …, offset(reg)`]
- **`D_80091C22`** (s16): ustawiane na `0xFF` w `PadUpdateAndCheats` (0x80027790, 0x80027818, 0x80027898, 0x80027970, 0x80027A44, 0x80027AB4 – 6 miejsc, przy czym tuż przed 0x80027818 jest odczyt `D_80091C26` (bajt)) oraz zmniejszane i zerowane w `func_80043538` (0x800436D0, 0x800436DC). **Zdarzenie ustalone [V z pseudokodu `PadUpdateAndCheats`]:** każdy z sześciu zapisów `0xFF` następuje w chwili rozpoznania kodu przycisków (cheatu) i przełączenia jego flagi `^= 1`: `D_80091C24` (0x80027768, tylko w wyścigu `g_gameState == 1`, `g_gameType == 0`), `D_80091C26` (0x80027820), `D_80091C27` (0x800278A4), `D_80091C29` (0x800279EC, menu, `D_80092180 == 4` i `D_8009238C == 1`), `D_80091C2A` (0x80027920, to samo menu), `D_80091C28` (0x80027AC0, ustawia też `D_80092F14` i kopiuje `D_80092D64+0x1B0` do `D_800C5B7E`). Znaczenia flag cheatów opisuje doc 14 i doc 16 (C28 = podwójne obrażenia). Czyli `D_80091C22 = 0xFF` to impuls „kod przyjęty", wygasający w `func_80043538` – prawdopodobnie sygnał wizualny (migotanie) potwierdzający kod [I].
- **`D_80091E94[slot]`** (s16): ustawiane na `0xFF` w `func_8003E564` (0x8003E5E4) oraz na `s5` w 0x8003E70C – w tej samej funkcji, która zadaje obrażenia typu 14 (doc 23, broń 13).
- **`D_80092394`** (s32): jedynymi zapisami są odejmowanie i zerowanie w `func_80043538` (0x800436F0, 0x80043700); w całym kodzie gry nie znalazłem zapisu wartości dodatniej wzorcem `…, 0x2394(reg)` ani przez wskaźnik (`addiu …, 0x2394` występuje tylko w 0x800435F0/0x80043668 – odczyty w `func_80043538`). Czyli [I]: zawsze 0, o ile nie jest zapisywany adresem obliczonym inaczej (nie sprawdzałem).

## Interpretacja [I]
Trzy bajty to składowe koloru (RGB) nakładki/efektu per gracz (np. migotanie po trafieniu), a `D_80091E94`, `D_80091C22`, `D_80092394` to liczniki intensywności, które wygasają przy każdym wywołaniu. Nie sprawdziłem, kto je zapisuje ani czym są wyjściowe bajty.

## 60 FPS [V z zakresów, I z działania]
- `D_80091E94`, `D_80091C22` (0x80089000–0x80092180) i `D_80092394` (0x800921A0–0x80098000) leżą w zakresach przywracanych po klatce pomijanej (doc 11), więc wygaszanie wykonane na klatce pomijanej jest cofane – efekt wygasa w tempie 30 Hz, jak w oryginale [I].
- Tablice wejściowe `D_800AD748`, `D_800AD740`, `D_800AD6F8` leżą poza przywracanymi zakresami (doc 11, lista „NIE przywracane": `D_800AD700/D750`) – ich ewentualne zmiany na klatkach pomijanych nie są cofane [I, niesprawdzone, kto je zapisuje].
  - **Weryfikacja [V]:** zapisy do `0x800AD748` (`sh −0x28B8`), `0x800AD740` (`−0x28C0`) i `0x800AD6F8` (`−0x2908`) wykonuje **wyłącznie `func_8003ED14`** (0x8003EF98–0x8003EFAC wyzerowanie dla gracza 1 – porównanie `ship+0x41` z `0x800A5E2C`; analogicznie dla graczy 2–4 na sąsiednich halfwordach `−0x2906/−0x28BE/−0x28B6` itd.; oraz kopiowanie wartości z tablic 4-bajtowych 0x8003F174/0x8003F1AC/0x8003F198). To funkcja z grupy obsługi encji broni (0x8003ED14, rozmiar 0x10E4), wskazywana jako handler `+0x44` przez start Shield (brak bezpośrednich `jal`). Zapisy odbywają się więc w logice broni i na klatce pomijanej są wykonywane razem z całą logiką – niecofane, ale tak samo jak w oryginale. `8003ED14` to **handler Shield** (start `8003EB8C`, doc 44/45) [V]; tablice te to efekt osłony (doc 47). Skutek: kosmetyczny.

## Nieustalone
- Do czego służą bajty wyjściowe i kto zapisuje `D_800AD6F8/740/748`.
