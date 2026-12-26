# 53. Tabela typów obrażeń `func_80042764` (zweryfikowana z kodu i ROM)

Legenda: [V] = asembler i dane ROM (tablica skoku `0x80001CC8` – 130 pozycji, `0x80001BF8` – 25 pozycji, dane `0x80091EA0`, `0x80091EE0`, `0x80091EF0`), [I] = wniosek, [?] = nieustalone.

## Mechanizm [V]
`func_80042764(typ, statek, źródło)`: tablica skoku po `typ−1` (do 130). Wartość w `sp+0x18`:
- typy `1,2,3,5,12,14,15,17,18,19,23,24,25` → `func_8004264C(&wartość, typ)` → indeks 0–15 → **tablica `0x80091EA0`** (16 słów, dane ROM `0x92AA0`): `[50, 100, 20, 20, 100, 40, 70, 50, 20, 150, 40, 20, 10, 20, 30, 40]`;
- typ 21 → **−50**; typ 22 → **10000**; typ 128 → wartość z tablicy `0x80091EE0[trudność]` = `[−10, −20, −30, −40]` (trudność = bajt `0x800A9F08`); typy 129, 130 → **+10**;
- pozostałe typy (4, 6–11, 13, 16, 20, 26–127) → ścieżka domyślna (**brak ustawienia wartości, `sp+0x18` niezainicjowane**) – żadne wywołanie w kodzie ich nie używa (skan wywołań, poniżej) [I].
**Skalowanie ×0,5 / tablica `0x80091EF0` dotyczy WYŁĄCZNIE typu 128** (blok od 0x800428CC wykonywany tylko gdy `typ == 0x80`; dla pozostałych skok od razu do 0x80042A0C) [V] – poprzednie przypuszczenie o ogólnym skalowaniu było błędne. Dalszy przepływ: doc 54.

## Mapowanie typ → obrażenia [V]
| Typ | Źródło | Indeks tablicy | Wartość |
|---|---|---|---|
| 1 | Rockets (80041B90) | 1 | **100** |
| 2 | Missiles (80038AD8) | 0 | **50** |
| 3 | Mines (8003A7C8) | 3 | **20** |
| 5 | Electro Bolt (8003CF94) | 2 | **20** |
| 12 | Quake (8003833C) | 5 | **40** |
| 14 | Thunder Bomb (8003E564) | 4 | **100** |
| 15 | Mini Gun (80039A18) | 6 | **70** |
| 17 | Power Snare (8003DE8C) | 12–15 wg trudności | **10 / 20 / 30 / 40** |
| 18 | Shield Raider (800388E0) | 7 | **50** |
| 19 | 8003FE70 (trafienie w trakcie życia) | 8 | **20** |
| 21 | pocisk typ 30 z `+0x42 == 0x15` | – | **−50** (naprawa?) [?] |
| 22 | 8003FE70 (ostatni krok) | – | **10000** (zniszczenie) |
| 23 | Energy Sphere (ładunek ≥ 60) | 9 | **150** |
| 24 | Energy Sphere (30–59) | 10 | **40** |
| 25 | Energy Sphere (< 30) | 11 | **20** |
| 128 | `func_80043268` | – | −10…−40 |
| 129 | `func_800263EC`, `func_8002682C` | – | +10 |
| 130 | `func_80023838` | – | +10 |

Skan wywołań (a0 wartością natychmiastową przed `jal 0x80042764`) potwierdza użycie tylko typów: 1, 2, 3, 5, 12, 14, 15, 17, 18, 19, 21 (a0 w delay slocie), 22, 23–25 (a0 = `encja+0x42`), 128, 129, 130 [V]. Typy 8 i 20 (gdzie wcześniej myślano o niewiadomych): **nie są nigdy przekazywane**; wartość „20” z pierwszego skanu była czasem trwania wibracji (`80049720(0x14,…)`).

## Korekta [V]
Doc 39 i 49 podawały typ **0x16 (22)** dla pocisku `+0x42 == 0x15`; poprawnie jest **0x15 = 21** (`addu $a0,$v0,$zero` w delay slocie @0x800393B8, `v0 = 0x15`). Typ **22 (10000)** używa tylko `func_8003FE70` (doc 45).

## Uwagi [I]
- Obrażenia typu 21 (−50) oznaczałyby naprawę ofiary; znaczenie w grze (Shield Raider?) wymaga potwierdzenia [?].
- Typ 22 = 10000 = natychmiastowe zniszczenie niezależnie od energii (po zdjęciu osłony – doc 45).
- Blokada obrażeń na klatce skip (hak) obejmuje wszystkie typy.
