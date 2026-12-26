# 52. Struktura `0x800A9F70` (źródło `D_8008A9D0`)

Legenda: [V] = asembler, [I] = wniosek, [?] = nieustalone. Poprawka błędu adresowania: `0x800A9F70` = `lui 0x800B` + (−0x6090).

## Ustalone [V]
- `0x800A9F70` to **początek struktury** (nie pojedyncza flaga). Jest inicjalizowana w `func_80018A90(a0 = 0x800A9F70)` (wołanej z `func_8006E880`, czyli z inicjalizacji wyścigu/menu): `+0x00 = −1`, `+0x04 = 0`, `+0x08 = −1`, `+0x0C = 0`, `+0x10 = 0`, bajty `+0x14 = 0`, `+0x15 = 0`, `+0x16 = 1`, `+0x17 = 2`, `+0x18 = 2`, `+0x19 = 0`; druga struktura `0x800AA008+…` (`a1 = 0x800AA008 +0xC`) zerowana `+0 = 0`.
- Ta sama struktura jest przekazywana (`addiu …,−0x6090`) do: `func_8006E880` (@0x8002A1D0, 0x8004BACC – z `+0x18 = 2`, `+0x19 = 0`), `func_8006E1B0` (@0x8004A898 – 422 instr., duży menedżer menu: 6 wywołań `func_8006F508`, `func_8006EF48`, licznik `0x80096A44`), `func_8006C5F4`. Po powrocie z menu `func_8004A660` (HUD/ekran końca wyścigu, 1260 instr.) czyta `*(0x800A9F70)` i, gdy ≥ 0, zapisuje go jako **wybraną pozycję** (`sw $s4, 0x2264($s1)`; pętla po `s4 = 0..`) [V].
- Nie znaleziono bezpośrednich zapisów `lui`+offset do `0x800A9F70`; zapisy idą przez wskaźnik (`func_8006E1B0`, `func_8006F508`) [V skan].

## Wniosek [I]
`*(0x800A9F70)` jest **indeksem wybranej pozycji menu** (−1 = brak wyboru / menu nieaktywne). `D_8008A9D0 = (*(0x800A9F70) == −1)` (ustawiana w `RaceRender` przed `DrawShips`, doc 35) działa więc jako **bramka „menu/pauza nie przejmuje wejścia”**: gdy gracz ma otwarte menu pauzy (wybór ≥ 0), logika broni i encji (`func_800368E0`) jest zatrzymana, a render trwa dalej. To zgadza się z zamrożeniem broni w pauzie [I; nie obserwowano w grze].

## Ryzyko 60 FPS [I]
Bramka jest czytana tak samo na klatkach skip i update (jedna wartość między nimi) → brak rozjazdu.

## Nieustalone [?]
Dokładne wartości zapisywane przez `func_8006F508`/`func_8006EF48`; rola `+0x04/+0x08/+0x0C`; potwierdzenie w grze, że pauza zatrzymuje encje.
