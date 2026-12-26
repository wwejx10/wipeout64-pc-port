# 59. Audio – alokacja głosów (`func_8007386C`, `func_8007556C`) i globalne wskaźniki

Legenda: [V] odczytane z asemblera, [I] wniosek, [?] nieustalone.

## Globalne audio (lui 0x8010 + ujemny offset) [V]
| Adres | Rola |
|---|---|
| `0x800F9298` (−0x6D68) | liczba głosów (`s32`) |
| `0x800F92A0` (−0x6D60) | tablica głosów (stride 0x120) |
| `0x800F92A4` (−0x6D5C) | tablica wskaźników do danych dźwięków (indeks = id·4); wpis kopiowany do `voice+0x78` i `voice+0x0` |
| `0x800F92A8` (−0x6D58) | **tablica priorytetów** dźwięków (`u32` na id) |
| `0x800F92B8` (−0x6D48) | licznik kolejnościowy głosów (rośnie przy każdym starcie, trafia do `voice+0x40`) |

## `func_8007386C(id, …)` – start dźwięku z priorytetem [V]
1. `t0 = priorytet[id]`; `a3 = t0+1`.
2. Przechodzi po wszystkich głosach: głos z `voice+0 == 0` = **wolny** → natychmiast użyty. Głos aktywny (`voice+0x9E ≠ 0`) z `voice+0x44` (jego priorytet) < `a3` → zapamiętany jako kandydat do wywłaszczenia (najniższy priorytet).
3. Jeżeli nie ma wolnego i najniższy priorytet kandydata ≥ `t0` → **zwraca 0 (dźwięk odrzucony)**. W przeciwnym razie wywołuje `func_8007556C(głos, id, 0x80, 0x80, t0)`.
- [I] Czyli w razie braku wolnych głosów **ważniejszy dźwięk wywłaszcza najcichszy/najmniej ważny**, a mniej ważny jest gubiony. Przy 60 FPS duplikaty PlaySfx (doc 41, 47) zajmują dodatkowe głosy – realne ryzyko tylko przy wyczerpaniu liczby głosów (efekt: gubienie dźwięków niskiego priorytetu); nie zmienia logiki gry.

## `func_8007556C(głos, id, a2=0x80, a3=0x80, prio)` – inicjalizacja głosu [V]
Wywołuje `func_80075254` (czyszczenie), potem: `+0x9E = id`, `+0x96 = a2` (głośność), `+0xA8 = a3` (panorama), `+0x40 = licznik 0x800F92B8++`, `+0x44 = prio`, `+0x78 = +0x0 = wpis z tablicy 0x800F92A4[id]` [V].

## Nieustalone [?]
Zawartość tablicy priorytetów (wartości per id), działanie `func_80075254`, rola `voice+0x40` (kolejność – prawdopodobnie do wywłaszczania najstarszego).
