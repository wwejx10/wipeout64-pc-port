# 22 – Timer wyścigu: adresy, ostrzeżenie „ostatnie sekundy", liczba checkpointów na tor

Uzupełnienie doc 21. **[V]** = z asemblera `func_800339C0` (`RecompiledFuncs/funcs_4.c`) i ROM-u.

## Wskaźnik licznika czasu (`s1`) [V, 0x80033AB4–AEC]
Zależnie od liczby graczy/numeru gracza `fp` kod ustawia `s1 = lui + offset`:
- gra jednoosobowa (domyślnie) → `0x800CDE90` (−0x2170 od 0x800D0000),
- `fp == 2/3/4` w grze wieloosobowej → odpowiednio `0x800CE6B8`, `0x800CE6BC`, `0x800CE6C0` (−0x1948, −0x1944, −0x1940 od 0x800D0000).
(zgodne z zakresami `w64_state_ranges` w doc 11). Jednostka licznika: 1/60 s wyświetlanego czasu przy odejmowaniu 2 na wywołanie [I z dzielenia przez 60].

## Odejmowanie i sygnał ostrzegawczy [V]
Warunki wejścia (0x80033B78–BCC): `a2 == −1` (parametr „gracz żywy"), `D_8008A982 (s16 @0x8008A982) == 0`, `ship+0xCA < D_80091DE0[ship+0x8… bajt] + 1` (bieżące okrążenie nie przekracza liczby okrążeń toru), `ship+0xCA ≥ 0`.
Dla `g_gameType != 1`, timer > 0 i (nie wyzwanie z `D_800C5B35 == 2`):
1. `nowy = timer − 2` zapisywany do `*s1` (0x80033C64).
2. `sek = nowy / 60`, `min = sek / 60`, `sek % 60 < 11` (oba dzielenia mnożeniem przez 0x88888889).
3. Gdy `nowy / 6 == sek × 10` (czyli `nowy` w oknie pierwszych 6 jednostek sekundy) i `min == 0` (zostało mniej niż minuta), oraz `D_800C5B7B != 0` lub `D_80096994 == 0` – wykonywany jest blok sygnału: `osGetTime` porównany z `D_800AB7C0/C4` (ograniczenie: min. 0x186A0 tyknięć między sygnałami), a potem `func_8007386C(13)` i `PlaySfx`-podobne wywołania z `D_800017B4` (float) – **sygnał „kończy się czas" co sekundę w ostatnich 10 s** [I z struktury; dokładnie, który dźwięk – nie sprawdzałem].
4. Gdy `D_80091C20 != 0`: `*s1 = 0x8C9F` (35999) – cheat nieskończonego czasu (0x80033D78–D88).

## Dane torów [V]
- `s4` (liczba checkpointów sprawdzanych w pętli doc 21) pochodzi z tablicy skoków `0x80001798` indeksowanej `g_trackIndex − 1` (tylko 1..7): **tory 1, 2, 4 → `s4 = 2`; tory 3, 5, 6, 7 → `s4 = 3`** (cele skoków: 0x80033B24 → `s4 = 2` w delay slocie 0x80033B28; 0x80033B2C → `s4 = 3`). Dla `g_trackIndex` spoza 1..7 `s4` nie jest tu ustawiane (wartość wynika z wcześniejszego kodu) – nieustalone.
- Tablica `a1` z doc 21 to `D_80091E0C[gracz]` (0x80033E98: `lui 0x8009 + 0x1E0C`): licznik wyświetlania bonusu czasu, ustawiany na 60 po dodaniu czasu, czytany w 0x8003416C (ścieżka rysowania „+czas"), [V adres; użycie przy rysowaniu – częściowo].
- Tablica checkpointów `D_8009BC48` (0x80033E88: `t3 = 0x800A0000 − 0x43B8`) [V].

## Nieustalone
- Dokładna funkcja dźwiękowa w sygnale ostrzegawczym i znaczenie `D_8008A982`, `D_80096994`, `D_800C5B7B`.
- (Sprawdzone) `D_80091E0C[]` leży w zakresie `0x80089000–0x80092180`, `0x800CDE90–94` i `0x800CE6B8–C4` oraz `D_8009BC48` w `0x8009BC40–68` – wszystkie są cofane na klatkach pomijanych. Nieustalone: czy nie koliduje to z odejmowaniem timera, gdy wywołanie `func_800339C0` zostaje wykonane na klatce pomijanej (to wymaga testu z diagnostyką).
