# 17 – Tryby gry (`g_gameType`) i menu GAME SELECT

Oznaczenia: **[V]** = odczytane z kodu/ROM-u, **[I]** = wniosek bez testu w grze. Analiza statyczna.

## 1. Skąd bierze się tryb [V]
Menu **GAME SELECT** to tablica 64-bajtowych wpisów pod `0x80092664` (w ROM: offset pliku `0x93264`). Po wyborze pozycji `func_80052C60` (0x80052D00..D3C) kopiuje pola wpisu:
- `+0x30` → `frontendOptions_g+0x13` i `D_800AA020` (kategoria trybu: 2 = gra jednoosobowa, 3 = wieloosobowa),
- `+0x38` (bajt) → **`g_gameType` (`0x800AA024`)**,
- `+0x31` → `frontendOptions_g+0x10`,
- `+0x28` → cel przejścia (numer strony menu / stan gry).

| wpis | napis | `g_gameType` | kategoria (+0x30) | cel (+0x28) |
|---|---|---|---|---|
| 0 | CHALLENGE | **6** | 2 | 8 |
| 1 | SINGLE RACE | **0** | 2 | 3 |
| 2 | TIME TRIAL | **1** | 2 | 3 |
| 3 | MULTIPLAYER | **3** | 3 | 3 |
| 4 | OPTIONS | 0 (nie startuje wyścigu) | 2 | 0x15 |
| 6 | LOAD AND SAVE | – | 0 | 0x18 |
(Wpis 5 to znacznik końca strony; port dodaje tu wpis „EXIT" – patrz docs 14.)

Dodatkowe ustawienia `g_gameType`: `= 6` przy wyborze konkretnego wyzwania (0x800552D4, 0x8005551C, 0x80055768, 0x800559B4 – cztery typy wyzwań), `= 3` (0x8005910C, 0x8005BD54 – ścieżki trybu wieloosobowego), `= 0` (0x8005B464, 0x8005BD3C, 0x8005BF60 – powrót do zwykłego wyścigu), `= 99` w `frontend2.c` (0x8006CCFC, 0x8006CD8C, 0x8006CF94, 0x8006DAC0, `D_800AA024` w 0x8006CF48 – stan ekranów końcowych/wyników, „brak trybu") [V].

## 2. Znaczenie wartości
- **0 – Single Race** [V z tablicy].
- **1 – Time Trial** [V z tablicy]. Używane m.in. w `RaceInit`, `RaceRender`, `CamHandler_Chase`, `func_80042764` (w Time Trial obrażenia są anulowane: warunek `g_gameType == 1` przy 0x80042AFC), `func_80027228`, `func_800339C0` (HUD timer).
- **3 – Multiplayer** [V z tablicy]. Używane w `DrawShips`, `ShipBehavior_A/C`, `func_80036A40` (utworzenie encji broni), `func_8003CF94` (Electro Bolt – dla trybu 3 właściciel nie jest pomijany we własnej kolizji), `func_8006E1B0/F268` (pauza).
- **6 – Challenge** [V z tablicy]; kolejne typy wyzwań rozróżnia `D_800C5B35` (m.in. `g_gameType == 6 && D_800C5B35 == 2` → obrażenia anulowane) [I]. Napisy w `func_80030E38`: RACE CHALLENGE, TIME TRIAL CHALLENGE, WEAPON CHALLENGE, SUPER COMBO CHALLENGE oraz wersje GOLD (`05_napisy.md`).
- **2 i 4** – porównywane w kodzie (2: `RaceInit`, `LoadTrackObjects`, `ShipBehavior_C`, HUD, `func_80042764`; 4: HUD końcowy i pauza `func_8006CC4C/CDB0/E1B0`), ale nie znalazłem zapisu tych wartości w wyniku wyboru z menu głównego – prawdopodobnie ustawiane z podstron wyzwań/statystyk tablicami `+0x38` (np. `D_80093564`, `D_80094BE4`) [nieustalone].
- **99** – stan po wyścigu/na ekranach wyników [I].

## 3. Gdzie tryb jest sprawdzany (lista funkcji [V], skutki [I/nieustalone])
Funkcje porównujące `g_gameType` z daną wartością (skrypt analizujący pseudokod; skutku porównania w większości NIE zbadałem):
- **0:** `PadUpdateAndCheats`, `ShipBehavior_C`, `StartRace`, `func_80030E38` (HUD), `func_80036A40` (tworzenie encji broni).
- **1:** `BuildRspTask`, `CamHandler_Chase`, `LoadTrackObjects`, `RaceInit`, `RaceRender`, `func_80014054`, `func_8001DB1C`, `func_8001F710`, `func_8001FF04`, `func_80020160`, `func_80027228` (przycisk broni), `func_8002D350`, `func_80030E38`, `func_800339C0` (timer), `func_80042764` (obrażenia) i inne.
- **2:** `LoadTrackObjects`, `RaceInit`, `ShipBehavior_C`, `func_8001FF04`, `func_80020160`, `func_8002D350`, `func_80030E38`, `func_800339C0`, `func_80042764`, `func_800459EC`, `func_8006B2D0`, `func_8006BA04`.
- **3:** `DrawShips`, `ShipBehavior_A/C`, `func_8001F710`, `func_8002D350`, `func_80030E38`, `func_80036A40`, `func_8003A7C8`, `func_8003CF94`, `func_8003FE70`, `func_80052C60`, `func_8006CDB0`, `func_8006E1B0`, `func_8006F268`.
- **4:** `func_80030E38`, `func_8006CC4C`, `func_8006CDB0`, `func_8006E1B0`.
- **6:** `BuildRspTask`, `CamHandler_Chase`, `LoadTrackObjects`, `RaceInit`, `RaceRender`, `func_80014054`, `func_8001F710`, `func_8001FF04`, `func_80020160`, `func_8002D350`, `func_80030E38`, `func_800339C0`, `func_80040A14`, `func_80042764`, `func_800449C4` i inne.
Potwierdzone skutki [V z kodu]: w `func_80042764` obrażenia dodatnie są zerowane w Time Trial (1) i dla `g_gameType == 6` z `D_800C5B35 == 2` (0x80042AFC..B34); w `func_8003CF94` (Electro Bolt) w trybie 3 właściciel pocisku nie jest pomijany w kolizji (docs 13).

## 4. Czego nie wiem
- Dokładnych znaczeń 2 i 4 oraz listy wartości `D_800C5B35` (podtypy wyzwań).
- Pełnego opisu różnic w `RaceInit` dla poszczególnych trybów (liczba okrążeń, obiekty, AI).
