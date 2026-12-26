# 21 – Dodawanie czasu na checkpointach (`func_800339C0`, 0x80033EA4–0x80034124)

Oznaczenia: **[V]** = odczytane z asemblera (`RecompiledFuncs/funcs_4.c`) i pseudokodu `hud.c.c`; **[I]** = wniosek. Dotyczy trybów z limitem czasu (Single Race/Challenge). Rejestry: `t1` = statek gracza, `fp` = numer gracza, `s1` = wskaźnik licznika czasu, `s4` = liczba wpisów tabeli checkpointów, `t0` = indeks bieżącego wpisu, tabela checkpointów `a0..` = wpisy po 6 bajtów.

## Warunek przyznania czasu [V]
Dla kolejnych wpisów `i` tabeli checkpointów toru (wpis 6 B: `+0` s16 indeks odcinka, `+2` s16 bonus w sekundach):
1. `wpis[i].+0` jest równy `ship+0x98` (aktualny odcinek statku), `ship+0x98 − 1` albo `ship+0x98 − 2` (0x80033EC4–ED8).
2. Bajt `D_8009BC48[i*4 + gracz − 1]` (liczony z `t3` + `fp`) jest **mniejszy** niż `ship+0xCA` (bieżące okrążenie) (0x80033EF0–EFC) – checkpoint płaci raz na okrążenie.
3. Wyjątki: gdy `ship+0x10 & 8 == 0` i `*(sektor+0) == −1` i wskazany sektor ma `*(*(sektor+8)) == −1` → brak nagrody (0x80033F04–F30).
4. Tryb: `g_gameType == 1` (Time Trial) → osobna ścieżka (patrz niżej); `g_gameType == 6` oraz `D_800C5B35 == 2` → brak dodania czasu (skok do 0x800340D0).

## Efekt [V]
- `timer += 60 × wpis[i].+2` (0x80033F78–F98: `(v<<4 − v)<<2 = 60·v`).
- `tablica[gracz] = 60` (0x80033F9C–FA0; licznik wyświetlania bonusu – wskaźnik w `a1`, adres niesprawdzony).
- `ship+0xB0 &= 0xFFF7` (zerowanie bitu 8) (0x80033FA4–FB0).
- Następnie (0x800340D0–0x80034104): zapis `D_8009BC48[i*4+gracz−1] = ship+0xCA` oraz dźwięk 13 (`0x80014D38`, `a1=0x140`).
- Pętla kończy się po pierwszym trafionym wpisie (skok do 0x80034124) lub po `s4` wpisach.

## Time Trial (`g_gameType == 1`, 0x80033FB4–0x800340CC) [V, bez interpretacji]
Porównuje s16 z wpisu z `D_8008AE48[...]`; gdy różne, `timer = *(ship_gracz1 + lap*4 + 0xCC) − *(D_800A5E38+…+0x4068)`, ustawia `D_80091CD0` i zeruje `D_80091CC8`; gdy równe, `timer = D_80091CCC` i ustawia `D_80091CD0` z `D_80091CD4/CD8`. Zapisuje też `D_800A9FF0[i] = czas okrążenia` (tablica w zakresach `w64_state_ranges`).

## Odliczanie [V]
- 0x80033C64: `timer −= 2` na wywołanie – gdy `g_gameType != 1`, timer > 0, bit 0x8000 w `ship+0xB0` nie jest ustawiony itd. (warunki 0x80033B80–C14).
- 0x80033D78–D88: gdy `D_80091C20 != 0` → `timer = 0x8C9F` (35999) – nieskończony czas (flaga cheatu).
- Gdy timer ≤ 0 w trybie wyścigu: ścieżka 0x80033E14–E54 (zniszczenie/zatrzymanie statku: `ship+0xC6 = 0`, `ship+0x104 = ShipBehavior_A`, `ship+0x7A = 0`) [V adresy, znaczenie I].

## Co to znaczy dla błędu „+30 s, potem spadek" [I]
Trzy rzeczy mogą go wyjaśnić, żadnej nie potwierdziłem w grze: (a) warunek 1 pozwala trafić we wpis przez 3 kolejne odcinki, więc zależy od `ship+0x98` w danej klatce (pole zmieniane przy rysowaniu – doc 11); (b) warunek 2 opiera się na tablicy bajtów w zakresie przywracanym po klatce pomijanej (`D_8009BC40–68`), a licznik wyświetlania (`=60`) może być w innej tablicy, nieobjętej; (c) 0x80033C64 odejmuje 2 na każde wywołanie – wywołanie na klatkach 60 Hz podwaja tempo, jeśli funkcja nie jest ograniczona (doc 11/15 mówią o pomijaniu odliczania na klatkach pomijanych).
Do ustalenia po reprodukcji z diagnostyką.

## Nieustalone
- Adres tablicy wskazanej przez `a1` (licznik bonusu), znaczenie pól `ship+0x98`, `+0xB0` bitu 8, `+0xCA`.
- Dokładne warunki odejmowania w 0x80033B80–C14 (część pseudokodu w `hud.c.c` jest skompresowana do niepełnych wyrażeń; asembler nie przeczytany w całości).
