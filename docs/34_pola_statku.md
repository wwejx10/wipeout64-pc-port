# 34. Pola statku `+0x98`, `+0x9C`, `+0xB2`, `+0xE4` – co potwierdzone

Legenda: [V] = sprawdzone w asemblerze, [I] = wniosek, [?] = nieustalone. **Ograniczenie [V]:** skan po offsetach nie rozróżnia struktury (statek vs wpis sektora, który też ma `+0x98`, doc 21/30) – dlatego poniżej tylko miejsca, gdzie kontekst potwierdza statek.

## Tablica dostępów w funkcjach statku [V]
| offset | funkcja: adresy (R=odczyt, W=zapis) |
|---|---|
| `+0x98` | `func_80012760` (R 0x80012874, W 0x80012EBC), `func_8001DB1C` (W 0x8001DC28, 0x8001EB3C), `func_80020F30` (47 dostępów, m.in. W 0x800213DC/F4/5C/B4), `func_8002D350` (W 0x80030804), `func_8002033C` (R 0x80020904) |
| `+0x9C` | `func_80012760` (W 0x80012EC4), `func_8001DB1C` (W 0x8001E600, 0x8001EC88), `func_8002033C` (15 dostępów), `func_80020F30` (R 0x80022E18, W 0x80022E2C) |
| `+0xB2` | `func_80020F30` (R 0x800210E8/EC, W 0x800210F8, R 0x80021814), `func_80012760` (R 0x800130F0) |
| `+0xE4` | `func_80012760` (W 0x80012F48), `func_8001DB1C` (W 0x8001E5F4, 0x8001EC7C), `func_8002033C` (W 0x80020784), `func_80020B0C` (W 0x80020B48), `func_80020F30` (W 0x80020F58, 0x80021104), `func_8002D350` (W 0x80030544) |
(0x80012784 `sw s5,0xE4(sp)` to zapis na stos, nie pole statku.)

## Potwierdzone zachowania [V]
- **`ship+0xE4` = licznik odliczający w dół:** `ShipBehavior_B` (`func_8002033C`): `if (v>0) {v−1 → +0xE4}` (0x80020778–84); `func_80020B0C`: `+0xE4 = +0xE4 − 1` (0x80020B40–48). Zgodne z doc 18 (animacja startowa).
- **`ship+0xB2` = licznik odliczający:** w `ShipBehavior_C` zapisuje `wartość − 1` pod warunkiem `wartość > 0` (0x800210F0–F8).
- **`ship+0x9C` (s16):** w `ShipBehavior_B` kopiowane z `+0x9E` (0x8002072C–3C, razem z `+0xA0 = 9`); w `ShipBehavior_C` na końcu: `+0x9C = x − (x>>2)` = **0,75·x** (zanik, 0x80022E24–2C) [V arytmetyka; sens „zanik" [I]].
- **`ship+0x98`:** w `ShipBehavior_A` (doc 19) porównywane z 5000 przy odliczaniu `+0x9C` (por. doc 19); w `ShipBehavior_C` służy jako wartość ciągu/prędkości (doc 29) [I]; w `func_80012760` zapisywane przy starcie (0x80012EBC) [V].

## Nieustalone [?]
- Pełne znaczenie `+0x98/+0x9C` (które odczyty dotyczą statku, a które wpisu sektora); wartości początkowe `+0xB2`/`+0xE4` ustawiane w `func_80012760` (zapis 0x80012F48 / 0x80012EC4: wartość nie sprawdzona).
