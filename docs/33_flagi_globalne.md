# 33. Flagi globalne `0x800AA088` i `0x800A9F70` – kto zapisuje i kto czyta

Legenda: [V] = sprawdzone skanem wszystkich wygenerowanych funkcji (adres = `lui` + offset ze znakiem, zapis/odczyt `lw/lh/lhu/lb/lbu/sw/sh/sb`), [I] = wniosek, [?] = nieustalone. Skan nie wykrywa dostępu przez inny rejestr bazowy niż ustawiony `lui` w tej samej funkcji (np. wskaźnik przekazany jako argument) [ograniczenie].

## `0x800AA088` [V]
**Zapisy:**
- `= 1`: `func_8005AC14` (0x8005B194, rozmiar 0x6C0) i `func_8005BBE0` (0x8005BC24, rozmiar 0x250) – oba w obszarze kodu menu/frontendu (0x8005xxxx) [V].
- `= 0`: `func_800541CC`, `func_80055BC0`, `func_80055C78`, `func_80055EF4`, `func_80057368`, `func_80057444`, `func_8005BE30`, `func_8005FF5C`, `func_800616DC`, `func_80061910`, `func_80061BE8`, `func_80061ED0` (wszystkie 0x8005xxxx–0x8006xxxx) [V].
**Odczyty (blokady/gałęzie):** `PlaySfx` (doc 32: =1 → cisza), `func_80042764` (obrażenia: =1 → brak obrażeń, doc 23; oraz 0x80042D74 – ścieżka śmierci), `func_80017760`, `func_8002033C`, `func_80029A70`, `func_8002D350` (HUD, 2 miejsca), `func_80034290`, `func_80040A14`, `func_800415BC`, `func_80044B58`, `func_8004A1EC`, `func_8004A660` (2), `func_8006C5F4`, `func_800719D8`, a także `ShipBehavior_A` (0x80020A18-okolice w doc 19) [V dla wymienionych; ostatni z doc 19].
**Wniosek [I]:** flaga ustawiana wyłącznie z kodu menu i kasowana w wielu przejściach menu → oznacza „jesteśmy w scenie menu/frontendu z żywą symulacją (bez obrażeń/dźwięku gry)". [?] Dlaczego menu jednocześnie wywołuje `PlaySfx` ID 26/27 (doc 32) przy fladze =1 – nie rozstrzygnięte (flaga może być zdjęta w tych momentach).
**Weryfikacja [V] (ponowny skan zapisów `sw …, −0x5F78(reg)`):** wszystkie 16 miejsc zapisu (z czego w czterech próbkach potwierdziłem `lui 0x800B`, czyli adres `0x800AA088`) leży w funkcjach menu `0x80054xxx–0x80061xxx`: `func_800541CC`, `80055BC0`, `80055C78`, `80055EF4`, `80057368`, `80057444`, `8005AC14`, `8005BBE0`, `8005BE30`, `8005FF5C`, `800616DC`, `80061910`, `80061BE8`, `80061ED0`. Które z nich zapisują 1, a które 0 – wg wcześniejszej listy powyżej (1: `8005AC14`, `8005BBE0`); mój skan sprawdził tylko adres i położenie funkcji, nie wartość zapisywaną (potwierdzone ręcznie: `8005AC14` zapisuje 1, `800541CC`, `800616DC`, `8005FF5C` zapisują 0). Z kodu wyścigu (`< 0x80050000`) nie ma zapisów. Sens flagi („scena menu”) nadal [I].

## `0x800A9F70` [V]
- **Zapisów nie znalazłem** skanem (tylko odczyty): `func_8006EC88`, `func_80027FA0`, `func_8002824C`, `func_800283EC`, `func_800286D0`, `func_8002D350` (2), `func_80034D64`, `func_80043268`, `func_80049094` (2), `func_8004A660` (5), `func_8004C148` (4; w tym 0x8004CB60 = źródło `D_8008A9D0`, doc 25).
- Znane użycie: `(*(0x800A9F70) == −1)` → flaga aktualizacji encji `D_8008A9D0` (doc 25/26).
- [?] Skąd ma wartość: możliwa inicjalizacja wskaźnikiem, zapis poza wzorcem skanu lub przez jednolity blok zerujący/inicjujący (np. `memset` obszaru danych) – nie ustalone. Wartość −1 oznacza prawdopodobnie „brak/niezainicjowane" [I].

## `0x800AA010 / 14 / 18 / 1C` – tablica 4 słów (po jednym na gracza) [V]
- Zapisywane **wyłącznie** w `func_8006C130` (0x4C4 B; wołana z 0x8004A7AC w `func_8004A660`): po jednym zapisie `=1` dla każdego z 4 indeksów graczy 0..3 (0x8006C2BC, 0x8006C398, 0x8006C474, 0x8006C550), razem z `sh 1, 0x12/0x14/0x16/0x18($s1)` (pola struktury `a1`). Funkcja najpierw sprawdza liczbę graczy `*(0x800C5B30)` (lbu) i przegląda ten sam zakres 0x800AA010… (czy któryś jest 0) [V].
- Odczyty: `func_80042764` (obrażenia – warunek wejścia, doc 23), `func_80017760`, `func_80040A14`, `func_800415BC` [V].
- Wniosek [I]: tablica „gracz i jest aktywny/zainicjowany" (4 sloty); funkcja obrażeń używa jej do rozróżnienia statków gracza. [?] Dokładny sens warunku w `func_80042764`.

## `0x800AA0C0`, `0x800AA0D6`, `0x800AA0D8`, `0x800AA0E0` [V]
- Zapisywane tylko w HUD `func_8002D350` (0x8002EAC8 / EAF8 / EB24 / EB4C): `sh s6` – `s6` = miejsce statku z `func_80030A1C` (doc 24), zapis zależny od tego, który slot gracza (`D_800A5E2C`/`9F8C`/`9F90`/`9F94`) = ten statek [V: porównanie `fp` z `0x800A5E2C` przed 0x8002EAC8].
- Odczyty: `func_8002033C`, `func_80020F30` (ShipBehavior_C), `func_8002D350`, `func_80040A14` [V].
- Wniosek [I]: tablica „miejsce w wyścigu każdego gracza-człowieka". [?] Nierówne odstępy adresów (0xC0, 0xD6, 0xD8, 0xE0) sugerują więcej niż jedną tablicę/pól w obiekcie – nie rozstrzygnąłem układu.

## Nieustalone
- Dokładna rola `0x800AA088` w pętli menu vs wyścig; źródło wartości `0x800A9F70`; układ pól wokół `0x800AA0C0–0xE0` [?].
