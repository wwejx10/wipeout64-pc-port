# 08 – Fizyka i aktualizacja statków (Dynam.c, 0x8001A560–0x80029790)

Legenda: **V** = odczytane wprost z lifted pseudo-C, **I** = wniosek z kontekstu użycia, brak pewności co do nazwy/znaczenia.
Stałe: kąty 0x1000 = pełny obrót (`func_8001CF6C` maskuje `&0xFFF`), liczby stałoprzecinkowe 12 bitów, przesunięcia w prawo przez `func_8001CF50(x,n)` (przesunięcie arytmetyczne z zachowaniem znaku) [V].

## 1. Funkcje pomocnicze (matematyka) [V]
| Adres | Nazwa robocza | Opis |
|---|---|---|
| 8001CEC4 | VecLen3 | `isqrt(x²+y²+z²)` przez `func_80019F90` |
| 8001CF50 | ShiftRound | `x >> n` z obsługą znaku (symetrycznie dla ujemnych) |
| 8001CF6C | Angle12 | normalizacja kąta do 0..0xFFF |
| 8001CF18 | SinTab | sinus z tablicy `D_8008FB00` (s16), argument ze znakiem |
| 8001CFAC | Rand15 | RNG: `D_8008A978 = (s>>1) ^ (s<<3)`, zwraca `& 0x7FFF` |
| 8001CDA0 | Dot3 | iloczyn skalarny (tablice 3 liczb) |
| 8001CE80 | VecSub3 | `out = a - b` |
| 8001CF88 | VecSet3 | wypełnienie wektora |
| 80019808 | VecSet3 (już nazwane) | |
| 80026C00 | DotNormal | iloczyn skalarny z normalną (składowe >>12) – używany do odległości od płaszczyzny ściany |
| 80026CD0 | PointInFace | test punktu względem ściany toru [I] |
| 8001812C | FaceVerts | pobiera wierzchołki ściany: indeksy s16 (3×) → `D_8008A98C+0x10` (stride 0x10, 3×s32) [V] |

## 2. Struktura statku (stride 0x108) — pola potwierdzone użyciem [I]
| Offset | Typ | Znaczenie robocze |
|---|---|---|
| +0x08 | ptr | bieżąca sekcja toru (sekcja+0x8 → wskaźnik do wierzchołka/pozycji; sekcja+0x96 flagi, +0x8E indeks ściany) |
| +0x10 | u32 | flagi stanu: 0x1, 0x4 (wybuch/„zniszczony" → kamera `CamHandler_A`, wibracja), 0x10 (poza torem/w locie), 0x20, 0x400, 0x8000 (uszkodzenie – losowe zwalnianie) |
| +0x14/18/1C | s32×3 | wektor ciągu/kierunku (mnożony przez dt, >>12) |
| +0x44/48/4C | s32×3 | pozycja statku (x,y,z) |
| +0x54/58/5C | s32×3 | prędkość |
| +0x64/68/6C | s32×3 | przyspieszenie/siły sumowane w kroku |
| +0x74, +0x7E | s16 | kąty (obrót) |
| +0x7A | s16 | skręt (yaw) wygładzany względem wychylenia gałki |
| +0x7C | s16 | pochylenie (pitch) |
| +0x82 | s16 | typ/klasa statku (wartość 110 ma szczególną obsługę) |
| +0x84/88/8C | s32×3 | opór (drag) = `speed² × składowa >> 6` |
| +0x94/+0x96 | s16 | siły nośne/zawieszenia (przód/tył) |
| +0x98 | u16 | prędkość wypadkowa = `VecLen3(vel/2)` (ustawiana gdy `+0xC6==0`) |
| +0x9C | s16 | prędkość napędu (throttle); maks. `+0x9E`; −0x40/klatkę w stanie `+0xB0&8` |
| +0x9E | s16 | prędkość maksymalna |
| +0xA0 | s16 | licznik doładowania (ustawiany na 9) |
| +0xA4/+0xA6 | s16 | limity prędkości skrętu (±) |
| +0xB0 | u16 | flagi stanu 2: 0x4 (wibracja), 0x8 (hamowanie/wyłączony napęd), 0x8000 (statek nieaktywny) |
| +0xBE | u8 | stan (0 = normalny) |
| +0xC4/+0xC8 | s16 | liczniki czasowe (spowolnienie po uszkodzeniu) |
| +0xE4 | s32 | licznik; wartość 90 → warunek doładowania/dźwięku |
| +0xF5 | u8 | flaga „kontakt z ziemią" |
| +0x104 | ptr | funkcja zachowania (behavior), wywoływana co klatkę |

Struktura pada gracza (arg `s3` w `8002033C`): +2 u16 przyciski, +9 s8 oś X, +0xA s8 oś Y [V].

## 3. Przepływ aktualizacji [V]
`RaceUpdate (8004A660)` → `8001F710` (aktualizacja statków, przez `8001FB60`, `8001F078`) → dla każdego statku wywołanie `ship+0x104`:

- **`func_8002033C` = ShipBehavior_Player** (2000 B): sprawdza `D_800A9EC0[idx] == -1` (statek aktywny?), jeśli nie – pomija; wygładza skręt (`+0x7A`) do wychylenia gałki z ograniczeniem `±(+0xA4/+0xA6)`; przy uszkodzeniu (`flagi&0x8000`) dodaje losowe zakłócenia (`Rand15`); ogranicza `+0x9C` do `+0x9E`; wywołuje kolejno `8002704C`, `800270F4`, `80027228`, `80027514` (podsystemy: wejście→siły, doładowanie, broń/hamulce [I]) i **`8001DB1C` (krok fizyki)**; po wybuchu (`flagi&4`) ustawia kamerę gracza na `CamHandler_A` i uruchamia wibrację `func_80049720(2,port)`.
- **`func_80020F30` = ShipBehavior_C** (8184 B): zachowanie sterowane AI (RNG, `80022FD0`, `80022F38`, `800231E8`, `80023588`, `80023674`, jazda po „ścieżce" toru) [I].
- **`func_80027B20` = ShipBehavior_D**: stan „zniszczony/spadanie" – ustawiany przez fizykę, gdy statek oddali się od toru > 0x7D00 (`+0x104 = &ShipBehavior_D`, `+0xE4 = 500`, `flagi |= 0x401`, `D_80091C30 = 1000`) [V].
- `func_80020C40` (B), `func_8001FF04`: pozostałe zachowania (ta druga porównywana w `8002D350`).

### `func_8001DB1C` – krok fizyki statku [V/I]
1. oblicza opór: `+0x84/88/8C = +0x9C² · składowa >> 6`; `+0x98 = VecLen3(+0x54..5C /2)`.
2. integruje ciąg: `+0x14.. × dt >> 12`.
3. wyszukuje ścianę toru pod statkiem: `FaceVerts(+0x8)` + `func_80026C00` (odległość do płaszczyzny); gdy flaga `+0x10&0x10` (w powietrzu) – pomija kolizję z torem i opada.
4. wywołuje **`func_80024BF4`** (4924 B; kolizja statek–tor/ściany: `80026060`, `800263EC`, `8002682C`, `80025F30`, `80026CD0`) oraz `800248D8`.
5. aktualizuje siły (`+0x64..6C`), prędkość (`+0x54..5C`) i pozycję (`+0x44..4C += prędkość>>6`).
6. odległość od toru > 0x7D00 → patrz `ShipBehavior_D`.

### Kolizje statek–statek/pociski [I]
`func_80023838` (1972 B, woła `80023FEC`), `80023FEC` (collide.c, 2284 B: `VecSub3`, `Dot3`, odbicia), `800237B0` (z `8001F710`), `80042764` (efekt uderzenia/obrażenia, dźwięk).

## 4. Wnioski dla portu
- Fizyka jest w pełni deterministyczna na stałoprzecinkowych liczbach – przy 30 FPS (krok gry) działa jak oryginał. **Nie zmieniać kroku fizyki** przy 60 FPS: interpolować tylko render.
- RNG globalny `D_8008A978` – ten sam seed daje powtarzalny wyścig (przydatne do testów).
