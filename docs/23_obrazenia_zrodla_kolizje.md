# 23 – Kto zadaje obrażenia (wywołania `func_80042764`) i mapa funkcji kolizji

**[V]** = wynik skryptu przeszukującego wygenerowany kod (`RecompiledFuncs`): wszystkie 20 miejsc wywołania `func_80042764` i wartość `a0` (typ obrażeń) ustawiona tuż przed `jal`. **[I]** = wniosek z doc 13/16.

## Miejsca wywołania [V]
| adres `jal` | funkcja | typ obrażeń (a0) | uwaga |
|---|---|---|---|
| 0x80023DB4 | `func_80023838` | 130 (0x82; stała ustawiona w 0x80023D68) | zderzenie |
| 0x80023DC8 | `func_80023838` | 130 (0x82) | zderzenie, ustawia zabójcę `D_800AAEC0` (doc 16) |
| 0x800267C0 | `func_800263EC` (collide) | 129 (0x81) | +10, zderzenie |
| 0x80026ACC, 0x80026ADC | `func_8002682C` (collide) | 129 (0x81) | +10, zderzenie |
| 0x800385B8 | `func_8003833C` | 12 | pocisk śledzący (typ broni 11, doc 13) |
| 0x800389EC | `func_800388E0` | 18 | |
| 0x800393C4 | `func_80038AD8` | 21 (0x15), gdy `entity+0x42 == 0x15` (a `0x12` → inna ścieżka) | leczenie −50 |
| 0x80039568 | `func_80038AD8` | 2 | |
| 0x80039F78 | `func_80039A18` | 15 (0xF; stała w 0x80039F54) | efekt z losowością (broń 19, doc 13) |
| 0x8003ACD4 | `func_8003A7C8` | 3 | broń 2 (`func_8003DB88` woła ją) |
| 0x8003BA58 | `func_8003B23C` | **zmienny: `entity+0x42`** (0x8003BA54 `lbu a0,0x42(s3)`) | jedyne wywołanie bez stałej |
| 0x8003D6FC | `func_8003CF94` | 5 | Electro Bolt (doc 13), klasa 2 = 20 |
| 0x8003E164 | `func_8003DE8C` | 17 | broń 16 (`func_8003DD00`); klasa wg `D_800A9F08` |
| 0x8003E6EC | `func_8003E564` | 14 | broń 13 (`func_8003E2D4`) |
| 0x80040144, 0x80040164 | `func_8003FE70` | 22 (0x16; stała w delay slocie 0x80040118 dla obu gałęzi) | zabicie (+10000), `a1 = entity+0x41` (zabójca) |
| 0x800401CC | `func_8003FE70` | 19 | |
| 0x80042474 | `func_80041B90` | 1 | pocisk (broń 0 i 9, doc 13) |
| 0x80043374, 0x800433A8 | `func_80043268` | 128 (0x80) | naprawa w boksie |

## Typy bez stałego źródła [V]
Po uwzględnieniu stałych ustawianych w delay slotach pozostają **23, 24, 25** – mogą pochodzić tylko z wywołania `func_8003B23C` (0x8003BA58), które przekazuje `entity+0x42` jako typ. Które encje (bronie) mają w `+0x42` 23/24/25 i wartości dla 3, 17 (klasy 12–15) – nieustalone; wymaga odczytu miejsc zapisujących `+0x42` przy tworzeniu encji.

## Skąd bierze się `entity+0x42` (typ obrażeń encji) [V adresy; przypisanie do broni częściowe]
Wszystkie zapisy bajtu `+0x42` w kodzie gry (skrypt po `sb …, 0x42(reg)`, wartości z poprzedzającego `addiu/ori $reg,$zero,X`):
- `func_80036A40` (tworzenie encji broni; tablica skoków **0x80001B28**, 30 wpisów, indeks `t2 < 0x1E` – numer typu broni/encji): zapisuje 20 (0x80036D94), 3 (0x80036DEC), 17 (0x80036E1C), 21 (0x80036E7C i 0x80036EAC), 5 (0x80036EEC), 19 (0x80037164), 8 (0x80037184) oraz wartości zmienne z rejestrów `a3`/`fp` (0x80036B00, 0x80036B40, 0x80036B5C).
- `0x8003B0AC`: zapis **24** (0x18) – poza `func_80036A40`.
- `0x80037C68`: zapis 0 (`sb $zero`); `0x8006C8D8`: zapis 0 – zerowanie.
- Zapisy na stosie (`0x8006F0AC`, `0x800776EC`, `0x80077D10`, `0x8008543C`) dotyczą innych struktur, nie encji broni [I].
Bezpośrednio z tablicy skoków (segmenty kodu między celami skoków, **heurystyka – wiele wpisów dzieli bloki**, więc przypisanie jest niepewne [I]): wpis 2 → 3, wpis 4 → 5, wpis 7 → 8, wpis 16 → 17, wpis 18 → 19, wpis 19 → 20, wpis 20 → 21, wpis 29 → 21; wpisy 25–28 → wartość z `a3` (parametr wywołania); wpisy 3, 21–24 → brak encji (cel 0x80037264).
Typy 20 i 8 wpadają w ścieżkę domyślną tablicy 0x80001CC8 (patrz niżej).
Typ **23** nie znalazł się w żadnym zapisie stałej: pochodzi z `a3`/`fp` (parametr) albo z danych [nieustalone].

## Wejście i tablica typów w `func_80042764` [V, asembler 0x80042764–0x800428D0]
Funkcja kończy się natychmiast (skok do 0x80043244, bez obrażeń), gdy:
- `ship+0xFC != 0` (pole ustawiane przez HUD przy mecie, doc 16) – statek, który ukończył wyścig, nie dostaje obrażeń,
- dla statku gracza 1 (`0x800A5E2C`) zmienna `0x800AA010 != 0`; dla gracza 2 (`0x800A9F8C`, gdy `D_800C5B30 ≥ 2`) zmienna `0x800AA014 != 0`; dla gracza 3 (`0x800A9F90`, gdy `≥ 3`) `0x800AA018 != 0`; dla gracza 4 (`0x800A9F94`, gdy `== 4`) `0x800AA01C != 0` (znaczenie tych flag – nieustalone),
- `*(0x800AA088) == 1` (ta sama zmienna blokuje też zapis stanu zniszczenia w `ShipBehavior_A`, doc 19; znaczenie nieustalone).
Dalej: skok przez tablicę **0x80001CC8** (130 wpisów, indeks `typ − 1`, tylko dla `typ − 1 < 0x82`), cele (odczytane z ROM-u):
| cel | typy | efekt |
|---|---|---|
| 0x80042890 | 128 | `dmg = −10` (potem w 0x800428CC rozpatrywana naprawa w boksie) |
| 0x8004289C | 21 | `dmg = −50` |
| 0x800428A8 | 129, 130 | `dmg = +10` |
| 0x800428B4 | 22 | `dmg = +10000` (0x2710) |
| 0x800428C0 | 1, 2, 3, 5, 12, 14, 15, 17, 18, 19, 23, 24, 25 | `func_8004264C(&dmg, typ)` (tablica broni, doc 16) |
| 0x800428CC (domyślny) | **wszystkie pozostałe, w tym 4, 6, 7, 8, 9, 10, 11, 13, 16, 20, 26 … 127** | brak przypisania `dmg` |
**Wniosek [V z asemblera, bez testu w grze]:** `dmg` leży na stosie pod `sp+0x18` i w ścieżce domyślnej nie jest inicjalizowany w funkcji (jedyne zapisy `sp+0x18`: 0x80042898, 0x800428A4, 0x800428B0, 0x800428BC, 0x800428F4, 0x80042A04, 0x80042B30). Dla typów spoza tabeli (np. 8, 20, które zapisują encje w `func_80036A40`) wartość byłaby więc zawartością stosu z poprzednich wywołań – o ile funkcja jest w ogóle wywoływana z takim typem. Wywołania ze stałą nie używają tych typów; jedyny zmienny typ to `entity+0x42` w `func_8003B23C` (0x8003BA58). Czy kiedykolwiek przychodzi tam 8 lub 20 – nieustalone.

## Funkcje kolizji (`collide.c.c`) [V: rozmiary i wołający z call-grafu]
| funkcja | instr. | wołana przez | uwaga |
|---|---|---|---|
| `func_80024BF4` | 1231 | `func_8001DB1C` | największa; wołają ją `func_80025F30`, `func_80026060`, `func_800263EC`, `func_8002682C` (testy kolizji statek–statek/tor) [wołane przez – V] |
| `func_80026C00`, `func_80026CD0` | 52, 172 | `func_8001DB1C`, `func_80024BF4`, i wiele funkcji broni | test przecięcia/sektor toru |
| `func_800263EC`, `func_8002682C` | 272, 245 | `func_80024BF4` | zadają obrażenia 129 |
| `func_80023FEC` | 571 | `func_80023838` | |
| `func_80027228`, `func_80027514`, `func_800270F4`, `func_8002704C` | 187, 42, 77, 42 | `ShipBehavior_A` (+ `func_8001FF04`) | obsługa wejścia/broni statku [I] |
Plik zawiera też `PadUpdateAndCheats` (0x80027648), `ShipBehavior_D` (0x80027B20), `ShipInitPlayer` (0x80028944), `func_80028AE4` (811 instr., `RaceRender`).

## Nieustalone
- Treść funkcji kolizji (poza wywołaniami `func_80042764`), kształty/rozmiary hitboxów, wartości odbicia.

## Uzupełnienie: źródło typów 23/24/25 [V]
Typy 23, 24, 25 ustawia `func_8003AFC8` (Energy Sphere) w `encja+0x42` zależnie od naładowania: ≥60 → 23, 30–59 → 24, <30 → 25 (doc 37).

> **Uzupełnienie (docs 53–57):** niezależna weryfikacja z ROM potwierdza tę tabelę wartości (doc 53), podwojenie ×2 (doc 54), maks. energię statków 550/660/750/1000/330 z AI ×0,5 i +25% w 2–4P (doc 55), eliminację i ostrzeżenie 75% (doc 56). Korekta: typ obrażeń pocisku `+0x42 == 0x15` to **21** (−50), nie 22 (doc 39/53).
