# 77. Limity bufora ramki i zabezpieczenie zasięgu rysowania

Status: tymczasowa diagnostyka (`w64_diag.txt`, skan sekcji, hak promienia terenu) została **usunięta** przed publikacją; zostały pomiary poniżej oraz zabezpieczenie `w64_budget_core` (`libultra_stubs.cpp`) + hak `func_8004D470` w `gen_toml.py`, które przy zbliżaniu się do limitów (pula macierzy > 185 / bufor DL > 15500 B) czasowo zmniejszają zasięg rysowania toru.


Plik logu: `w64_diag.txt` (w katalogu uruchomienia gry). Kod do usunięcia po testach: `w64_diag_core` + `w64_diag_ds` w `libultra_stubs.cpp` (kopia `.bak_pre_diag`) oraz hak `func_8004D470` w `gen_toml.py`.

## Limity struktury ramki `g_frames[i]` (stride 0x7BB8, `fp`) [V z RaceRender 0x8004C148]
- `fp+0x3A8..0x4A8` macierze projekcji; `fp+0x4D0..0x48A8` = **0x43D8 B (2171 poleceń)** bufor DL kolejnych zadań RSP (`BuildRspTask 8004D470`).
- `fp+0x48A8..0x7BA8` = **0x3300 B = 204 macierze po 64 B** (`g_dlWrite D_800A0EE0` + `D_800A0F34`×64); każdy statek/sekcja/obiekt toru zajmuje wpis (np. `DrawShips`, `func_80016E34`), **bez sprawdzania zakresu** [V: brak porównań w kodzie]. `fp+0x7BA8` = wskaźnik bufora obrazu (zapis poza pulą = uszkodzenie).
- Obiekty toru: `func_80015630` max 200 (`track+0x2C`).
- Zasięg rysowania toru: `func_80016E34(…, a2 = liczba sekcji)` z `func_80017760` (s0: 22/20/18…); port wymusza `draw_sections` z launchera (5..40).
- [?] Co dokładnie zużywa wpisy puli na sekcję i ile DL na sekcję – to mają pokazać pomiary.

## Format linii logu
`r` licznik renderów, `P` gracze, `T` numer toru, `sek` liczba sekcji toru, `ds` rysowane sekcje; `mp` (limit 204), `obj` (200), `dl` bajty (limit 17368), `ovf` liczba przekroczeń DL; `ms` czas między renderami; `sec` sekcja gracza (+0x8E/+0x98). Linia co 120 renderów + `ALERT` gdy mp≥190, obj≥190, dl≥0x3E00 lub przekroczenie.

## Wyniki pomiaru (2026-12-26, Piranha II, ds=35, zasięg statków 300%, 3 okrążenia na torach 1P + 1 okrążenie 4P) [V]
- 1P (7 torów, 310–467 sekcji): pula macierzy max 66/204, obiekty toru max 143/200, bufor DL max 5352/17368 B, przekroczeń 0, ALERT 0, czas renderu max ok. 21 ms.
- 4P (tor 1): pula max 136/204, DL max 5504 B (2808 w oknie), przekroczeń 0.
- Wniosek [I]: z pomiaru (66 wpisów puli przy ds = 35) wychodzi **ok. 1,9 wpisu puli na rysowaną sekcję** (nie 1:1 – wlicza też m.in. statki; skład wpisów nie rozbity [?]); cały tor (310–467 sekcji) przekroczyłby pulę 204 w każdym wariancie → wymaga przeniesienia bufora ramki. Ekstrapolacja liniowa: pula 204 wystarczyłaby do ds ≈ 100 (1P); **nie testowane** (poprzednia wartość „ok. 90” też była tylko szacunkiem). Rzeczywisty limit przy ds > 35 wyznaczają widoczne artefakty (decyzja: zostaje 35).
## Wdrożone po pomiarze
- (WYCOFANE, patrz niżej) suwak do 100, limity 90/70/55/45; awaryjne obniżanie zasięgu (`cut`), gdy pula > 185 lub DL > 15500 B (log: pole `cut`, ALERT).

## CRASH przy ds=90 [V] i prawdziwy limit
`crash_log.txt`: 0xC0000005 w `func_80016E34 + 0xEC0`. Przyczyna [V z asm]: `func_80016E34` zapisuje wskaźniki kolejnych sekcji do tablicy **na stosie** od `sp+0x38` (`sw s7, 0x20(a1)`, a1 += 4 w każdej iteracji, liczba iteracji = a2 (+1/+2)); powyżej `sp+0xF8` leżą zmienne lokalne (wskaźnik macierzy 0xF8/0xFC, 0x100…0x130) → **maks. 48 sekcji na wywołanie**. Stąd oryginalne limity (22) i granica 35–44. Poprawka: suwak/clamp max 44, limit 44 dla wszystkich liczb graczy.
Pomysł na więcej [I, nie wdrożone]: wołać `func_80016E34` wielokrotnie dla kolejnych odcinków (start od sekcji n+44), ale każde wywołanie ma własny stan (macierz, flagi) – wymaga analizy.

## Artefakty przy ds > 35 (Velocitar, test użytkownika) [O] i eksperyment z far [I]
- Użytkownik: ds=35 brak artefaktów, ds=40 mniej, ds=44 dużo (rozciągnięte fragmenty toru w tych samych miejscach każdego okrążenia).
- Poprawka do pomiaru: pula macierzy NIE rośnie z liczbą sekcji (ds 44: mp ≤ 63, jak przy 35) – macierz jest przydzielana na wywołanie `func_80016E34`, nie na sekcję. Wcześniejszy wniosek „1 wpis/sekcję" jest błędny.
- [V] Perspektywa: `RaceRender` 0x8004C34C woła `guPerspective`-odpowiednik (80078E50) z fov 82,22, near 16.0, **far = `D_80089FC0`** (s32), ustawiane w `func_8001A560` (0x8001A6AC): 1P 0x4000 (16384), pozostałe 0x5FFF/0x3000/0x2555 zależnie od liczby graczy (gałąź 1P=0x4000 [V], reszta [I]).
  - **KOREKTA [V] po odczycie `func_8001A560` (0x8001A64C–0x8001A6B0):** wartość `far` (`D_80089FC0`, zapis `sw` w 0x8001A6AC) zależy od liczby graczy `0x800C5B30`: **1 gracz → 0x4000, 2 graczy → 0x3000, 3–4 graczy → 0x2555**; dla innych wartości (0, ≥5) `far` nie jest tu zapisywany. Wartości 0x5FFF (2P) i 0x4AA9 (3–4P) to **inne pola**: progi `s16` w rekordzie tablicy `*(0x8008A98C)+0x20` (`+0x92` i `+0x94`) używane w pętli wyboru rysowanych sekcji (porównanie `|pierwsza składowa różnicy| < +0x92`, podwajane gdy `+0x96 & 1`, w 0x8001A708–0x8001A740; kolejne składowe analogicznie z `+0x94` – nie czytane dalej [?]). Wcześniejszy zapis „0x5FFF/0x3000/0x2555 zależnie od liczby graczy” mieszał dwa różne parametry.
- [I] Hipoteza: sekcje dalej niż far są obcinane/źle rzutowane → rozciągnięte trójkąty. Eksperyment (`w64_far_scale` w `libultra_stubs.cpp`, kopia `.bak_pre_far`): far = bazowy × ds/22 (max 32000), ustawiany na początku każdego renderu. W logu pole `far=`.

**Wynik eksperymentu z far: bez zmian przy ds=44 [O] → hipoteza odrzucona, kod wycofany** (kopia `libultra_stubs.cpp.bak_far_exp`). Artefakty przy ds>35 pozostają niewyjaśnione [?]; użytkownik uznał 30–35 za wystarczające.
