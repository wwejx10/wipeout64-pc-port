# 19 – Stan zniszczenia statku `D_800A9EC0[16]` (weryfikacja w kodzie)

Wszystkie punkty **[V]** pochodzą z analizy wygenerowanego kodu (`RecompiledFuncs`, adresy w nawiasach). Pole „Nieustalone" oznacza, że NIE sprawdziłem.

## Wszystkie miejsca użycia tablicy (adres 0x800A9EC0)
| adres | funkcja | operacja |
|---|---|---|
| 0x8004A6BC–A6CC | inicjalizacja (game.c) | zapis −1 do elementów 0, 1, 2, 3 |
| 0x8005B0A8–B0BC | pętla (game.c) | zapis wartości z `a0` (−1 w 0x8005B09C) do elementów 14, 13, …, 0 (15 zapisów, wskaźnik −4) |
| 0x8006C900–C920 | pętla (frontend) | zapis −1 (`a1`) do elementów 0..14 (15 zapisów); w tej samej pętli zerowany jest też adres `0x8009BCE0` (suma obrażeń) |
| 0x80042CDC/CE4 | `func_80042764` | odczyt: jeśli ≠ −1 → śmierć już zaliczona, wyjście |
| 0x80042D90–DB4 | `func_80042764` | zapis: `60` gdy `D_800C5B30 == 1`, w przeciwnym razie `6` |
| 0x80020A18–A3C | `ShipBehavior_A` | zapis `60`/`6` jak wyżej; wykonywany, gdy po wywołaniu `func_8001DB1C` (0x800209E8) rejestr `s4` ≠ 0 (0x800209F4) i `*(0x800AA088) != 1` (0x80020A04); wybór 60/6 według `D_800C5B30 == 1` (0x80020A10) |
| 0x800203A8 | `ShipBehavior_A` | odczyt: ≠ −1 → wywołanie `func_8001DB1C` zamiast normalnej logiki |
| 0x8004B1A8–B1F8 | game.c | dla statku wskazanego przez `0x800A5E2C` (gracz 1) i `0x800A9F8C` (gracz 2): jeśli wartość == 6 → `ship+0x10 &= ~4` (tablica statków pod wskaźnikiem `0x800AA0A4`, struktura 0x108 B) |
| 0x8002E7D4 | HUD | `(wartość & 7) < 4` oraz `wartość < 16` – wartość jest też używana jako bity/liczniki w HUD |
| 0x80031794, 0x80033314 | HUD | `wartość < 8` |
| 0x80033CBC | HUD | porównanie wartości z wartością w rejestrze |

## Wnioski
- [V] −1 = statek żywy; 60 (Time Trial, `D_800C5B30 == 1`) lub 6 = zniszczony; wartość działa też jako licznik (HUD sprawdza `<8`, `<16`, `&7`).
- [V] Bramka `== −1` w `func_80042764` gwarantuje jednorazowość śmierci.
- [V] Gdy wartość == 6 dla statku gracza 1/2, kod zeruje bit 4 pola `+0x10` statku (flaga niezbadana).
- [V] Nie znalazłem w pliku `RecompiledFuncs` żadnej instrukcji odliczającej tę tablicę przez bezpośredni adres; odliczanie (jeśli istnieje) idzie innym rejestrem bazowym.

## ShipBehavior_A: kiedy zapisuje stan zniszczenia [V, kod 0x80020790–0x80020A3C]
1. Jeśli `ship+0xB0 & 0x0008` (0x80020788–790), kod skacze do 0x800208EC.
2. Tam `ship+0x9C` (u16) jest zmniejszane o `0x40`; gdy wynik < 0 **i** `ship+0x98 < 0x1388` (5000), to `ship+0x9C = 0` oraz `s4 = 1` (0x80020914). W innych gałęziach `+0x9C` zmienia się inaczej (+0x10 przy bicie 0x4000 w `[s3+2]`, w przeciwnym razie −8 z ograniczeniem do `s1`).
3. Dalej (0x800209E8) zawsze wywoływana jest `func_8001DB1C`; po niej, gdy `s4 != 0` i `*(0x800AA088) != 1`, zapis `D_800A9EC0[ship] = 60` (jeśli `D_800C5B30 == 1`) albo `6`.
Interpretacja nazw pól: brak (nie sprawdzono), podano tylko adresy.

## Nieustalone
- Kto zmniejsza wartość 60 → 6 → …, kiedy wraca do −1 (odrodzenie / koniec) i znaczenie bitu 4 w `ship+0x10`.
- Znaczenia pól `ship+0x98`, `+0x9C`, `+0xA0`, `+0xE4`, bitu 8 w `ship+0xB0` oraz zmiennej `0x800AA088` (nazwy/opis).
