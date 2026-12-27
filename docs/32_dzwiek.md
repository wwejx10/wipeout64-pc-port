# 32. Dźwięk: `PlaySfx` (0x80014D38) i wywołania z gry

Legenda: [V] = sprawdzone w asemblerze/skanie, [I] = wniosek, [?] = nieustalone.

## `PlaySfx(id a0, klucz a1)` – 0x80014D38 [V]
1. Jeśli `*(0x800AA088) == 1` → **nic nie gra** (ta sama flaga blokuje obrażenia w `func_80042764`, doc 23; więc `0x800AA088==1` = tryb bez efektów, np. ekran/ujęcie demo [I; źródło flagi nie ustalone]).
2. Jeśli `id − 1 ≥ 0x47` (tzn. id poza 1..71) → nic.
3. `func_80073B8C(a1)`: jeśli `a1 == 0` zwraca 0; inaczej **liczy aktywne głosy, których `głos+0x40 == a1`** (tablica głosów pod wskaźnikiem 0x800F92A0, krok 0x120 B, liczba głosów 0x800F9298). Jeśli wynik ≠ 0 → nie gra [V]. Czyli `a1` to klucz „nie dubluj" (ten sam obiekt nie gra tego samego dźwięku dwa razy naraz) [I].
4. `func_8007386C(id)`: bierze priorytet `P = tablica[0x800F92A8][id]`; przegląda głosy (z flagą `+0x0`, aktywne `+0x9E`) szukając głosu o najniższym priorytecie `+0x44`; jeśli `P` ≥ najniższy → wywołuje `func_8007556C(głos, …, 0x80, 0x80)` (start dźwięku; 0x80/0x80 = domyślna głośność/panorama [I]); inaczej odrzuca [V dla struktury pętli, znaczenia pól [I]].
- Konsekwencja dla portu 60 FPS [I]: na klatkach pominiętych (`w64_i.skip`) kod walki/hit nadal może wywołać `PlaySfx`; klucz `a1` chroni tylko przed duplikatem tego samego klucza, nie przed ponownym wywołaniem z innym kluczem (por. otwarty punkt „podwójny dźwięk trafienia").

## ID dźwięków z wywołań ze stałą (skan wszystkich `jal 0x80014D38`, `a0` ze stałej) [V – częściowy]
Liczba wywołań w plikach: funcs_3:21, 4:7, 5:32, 6:10, 8:11, 9:28, 11:21. Wywołania, gdzie `a0` jest liczone dynamicznie (np. ID 13 z doc 21), pominięte.
| id | funkcje wołające (skrót) |
|---|---|
| 3 | `func_80023838` (kolizja, typ 130) |
| 4 | `func_8002033C`, `func_8006CDB0` |
| 5, 23 | `func_80020B0C` |
| 9 | `func_8002D350` (HUD) |
| 10 | `func_8003833C`, `func_80039A18`, `func_8003B23C`, `func_8003E564`, `func_8003FE70`, `func_80041B90` (**trafienia bronią**) |
| 11 | `func_80039A18`, `func_8003B23C`, `func_80040864` |
| 16 | `func_80027514` |
| 18, 30, 31, 38, 62 | `func_80020F30` (ShipBehavior_C) |
| 20 | `func_80042764` (funkcja obrażeń) |
| 22, 32, 36, 39 | `func_80036A40` (rozdzielacz typów encji, doc 23) |
| 24 | `func_800248D8`, `func_800263EC`, `func_8002682C` (kolizje) |
| 25 | `func_8003753C` |
| 26, 27 | **Skan [V]** (wywołania `PlaySfx` = `func_80014D38` z `a0 = 26/27` w oknie ±5 instrukcji): ID 26 – `func_80027228` (przycisk broni, **w wyścigu**), `80057528`, `80059094`, `8005E810`, `8006BA04`, `8006CDB0`, `8006E0B0`; ID 27 – `8005318C`, `800539A0`, `8005E810`, `8006BA04`, `8006CDB0`, `8006DF6C`, `8006E1B0`. Poza `func_80027228` wszystko to funkcje menu 0x8005xxxx–0x8006xxxx, więc „dźwięki interfejsu” [I] dla 27 i większości 26; ID 26 jest też używane w wyścigu przy przycisku broni (znaczenie dźwięku [?]). Skan mógł pominąć wywołania z innym przygotowaniem `a0` |
| 29 | `func_8003DB88`, `func_8003E2D4` |
| 34 | `func_800402CC` |
| 46 | `func_8004A0E0` |
| 47, 55, 56 | `func_80030E38` |
| 59 | `func_8006AFF0` |
| 60 | `func_80040A14` |
- Znaczenia dźwięków (co brzmi jak które ID) [?] – nie słuchane; tylko wiązanie ID↔funkcja.

## Nieustalone
- Skąd bierze się `*(0x800AA088)` i kto go ustawia [?]; zawartość tablicy priorytetów 0x800F92A8 [?]; ID wołane dynamicznie [?]; `func_8007556C` (start głosu) [?].
