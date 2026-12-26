# 81. Rear Lock – sterowanie C-prawo i celownik Missiles za statkiem z tyłu

Znaczniki: [V] odczytane z kodu ROM-u, [I] wniosek, [N] nietestowane w grze, [?] nieznane. Poprzednia analiza: doc 80.

## Cel
1. Tylny cel (Rear Lock) ma się włączać także przez przytrzymanie **C-prawo** (kamera wsteczna portu), tak jak przez drążek w dół – wystarczy jedno z dwóch.
2. Celownik Missiles ma iść za statkiem *za graczem*, gdy gracz patrzy w tył (C-prawo).

## Analiza [V]
- **Włączenie trybu**: `ship+0xC0 = 1`, gdy `pad+0xC & 0x40` (`func_80027228`, 0x80027468..0x80027480; instrukcja `andi v0,v0,0x40` na 0x8002746C). Strzał Missiles (`func_800372B8`, 0x80037320..0x80037338) przy `+0xC0 != 0` i `+0xC2 != −1` ustawia `+0xC1 = +0xC2`.
- **Cel tylny `+0xC2`** liczy `func_800376B4` co krok logiki, tylko gdy `ship+0xBE == 2` (wywołanie z `func_8004A660`, 0x8004A9BC itd.). Niezależnie od przycisku, więc `+0xC2` jest aktualne, zanim gracz coś wciśnie.
- **Celownik** rysuje `func_800443F4` (0x80044700..0x80044778): warunek `ship+0x10 & 0x40` i broń `+0xBE` ∈ {2, 5, 0x12}; indeks celu = `lb a3, 0xC1(statek widza)` (0x80044748); pozycja celu `ship[a3]+0x44/48/4C` trafia do `func_800709B0` (kolejkuje sprite celownika dla widza `s6`/r22). Celownik zawsze podąża więc za `+0xC1` – czyli za celem *przednim*, stąd brak ruchu za statkiem z tyłu.
- Indeks statku → gracz: `D_800A5E2C` (gracz 1) i `0x800A9F8C + 4*(k−1)` (gracze 2–4) [V, jak w docs/79].

## Implementacja
- **Host** (`libultra_stubs.cpp`, `w64_rv_begin`): co klatkę renderu zapisuje maskę graczy trzymających C-prawo pod `0x807FF208` (bit k = gracz k). Zostaje do następnej klatki, bo logika gry liczy się poza renderem.
- **Hak A** (`gen_toml.py`, `func_80027228` przed 0x8002746C): jeśli `r17` (indeks statku) to statek gracza k, a bit k maski `0x807FF208` jest ustawiony, to `v0 |= 0x40` → ten sam efekt co drążek w dół ([V] ścieżka dalej bez zmian).
- **Hak B** (`func_800443F4` przed 0x8004474C, po `lb a3,0xC1`): jeśli widz r22 jest w kamerze wstecznej (maska `0x807FF204`), jego broń to Missiles (`+0xBE == 2`) i `ship+0xC2 != −1`, to `a3 = ship+0xC2` → celownik na statku z tyłu. Gdy tylnego celu nie ma, zostaje zachowanie oryginalne (celownik na celu przednim).
- Ograniczenie [I]: sam drążek w dół przy widoku do przodu nie przenosi celownika (cel leży za kamerą; nie sprawdzałem, czy projekcja sprite'a celownika zniesie punkt za kamerą). Celownik przenosi się tylko przy kamerze wstecznej.

## Do sprawdzenia w grze [N]
- 1p i 2–4p: z Missiles trzymać C-prawo, strzelić statkiem z tyłu w zasięgu (do 39 sekcji za graczem): celownik na statku z tyłu, pocisk leci do niego.
- Bez C-prawo i bez drążka: pocisk dalej celuje do przodu (bez zmian).
- Czy napis „Rear Lock" pojawia się w obu trybach (czytnik tego napisu nieznany [?], doc 80).
