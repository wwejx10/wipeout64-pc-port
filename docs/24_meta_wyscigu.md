# 24 – Meta wyścigu: `ship+0xFC`, okrążenia, `D_80091DE0`

**[V]** = odczytane z asemblera/ROM-u; **[I]** = wniosek.

## `ship+0xFC` (s16) [V]
- Zerowane w `func_80012760` (0x80012EFC: `sh $zero, 0xFC($a0)`) – inicjalizacja parametrów statku.
- Zapisywane **tylko** w 0x8002EA64 (HUD, `func_8002D350`): `ship+0xFC = s6` (wartość z rejestru `s6`, który w pętli po miejscach/pozycjach odpowiada numerowi zajętego miejsca [I – nie prześledziłem źródła `s6`]), gdy `D_80091DE0[ bajt(+0x8) struktury toru/ustawień ] < ship+0xCA` (porównanie w 0x8002EA44–EA50), czyli gdy bieżące okrążenie przekroczy próg z tabeli.
- Po zapisie: dla `s6 == s3` zapis `*(t0+0x69DC) = s3` (0x8002EA6C), dla innych wartości `s3` zapisywane do `*(s4+0x4)` lub `*(s4+0x8)` (0x8002EA7C, 0x8002EA84) – zapis wyniku miejsca (np. tablice wyników) [I].
- Odczyt: `func_80042764` – `ship+0xFC != 0` → brak obrażeń (doc 23).

## Tabela `D_80091DE0` [V, ROM 0x88910+(0x80091DE0−0x80087D10)]
Bajty: **2, 3, 4, 5** (potem 255, 255, 216, 241 … dane innej tablicy). Indeks = bajt `+0x8` wskazanej struktury (`0x8($t4)`, `$t4 = *(sp+0x2A0)`) – wartość z ustawień wyścigu [I: liczba okrążeń wybrana w menu, indeks 0..3].
- Ta sama tabela jest używana w `func_800339C0` (doc 22): odejmowanie czasu tylko dopóki `ship+0xCA < tabela[i] + 1`.
- Wniosek [I]: próg (2, 3, 4, 5) = indeks ostatniego okrążenia (liczone od 0) dla opcji 3, 4, 5, 6 okrążeń; `RaceInit` ustawia `laps − 1` (doc 02, `+0x0F`). Nie sprawdziłem, czy menu rzeczywiście oferuje 3–6.
  - **KOREKTA [V] (doc 14, „Poprawka po teście” i „Korekta (crash także przy 8)”):** indeksem `D_80091DE0[ ]` jest **klasa prędkości** (`options+4`, 0–3, ten sam bajt co `D_800A10C0`, zob. doc 39), a nie liczba okrążeń wybrana w menu. Dowód: cheat „liczba okrążeń” działał dopiero po dopisaniu `D_80091DE0[klasa] = laps` w haku (Phantom, wartość 2 – bez efektu przed poprawką). Maksymalny wpis w ROM = 5 (liczba pól czasów okrążeń statku `ship+0xD0…+0xE0`). Czy liczba okrążeń = wartość tablicy czy +1 (pomiary w doc 77 wspominają 3 okrążenia na torach 1P): [?]. Hipoteza „menu oferuje 3–6 okrążeń” – nie potwierdzona.

## Źródło `s6` – `func_80030A1C(?, ship)` [V z asemblera 0x8002E98C i pseudokodu `hud.c.c`]
- W pętli HUD (po statkach `s1`, warunek `ship+0xF4 != 0`, 0x8002E954) `s6 = func_80030A1C(…, ship)` (0x8002E98C–E994) – **miejsce statku w wyścigu**; funkcja woła też `func_800415BC`.
- `func_80030A1C` porównuje statek z każdym innym (`s3`): pomija statki z `ship+0xB0 & 0x8000` i ze zgodnością sektorów toru; dla równego `ship+0xB4` (postęp na torze, doc 11) liczy wektory różnicy pozycji statku (`+0x44/48/4C`) i środka sektora (`sektor+0xC/0x10/0x14`) i rozstrzyga o kolejności po rzucie na kierunek toru (wywołania od 0x80030C48) [I – szczegół rozstrzygania nieprzeczytany].
- Wynik: `s6 == 1` i brak drugiego statku z flagą → `*(0x800969D0 + …) = indeks statku` (0x8002E9C8, zwycięzca), kolejne miejsca trafiają do `D_800969DC`, `+4`, `+8` (tablica trzech pierwszych miejsc: 0x800969DC, 0x800969E0, 0x800969E4) [V adresy, znaczenie I].

## Nieustalone
- Pełna logika `func_80030A1C` (od 0x80030C48 – nie czytałem), wartości zwracane i kolejność miejsc (czy 1 = pierwsze).
- Znaczenie `+0x69DC($t0)`, `+0x4/+0x8($s4)` (struktury wyników).
