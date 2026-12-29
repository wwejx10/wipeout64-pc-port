# 88. Odblokowanie challenge: struktury, funkcje gry i kod „Odblokuj wszystkie challenge” (29.12.2026)

Legenda: [V] = sprawdzone w kodzie (asembler z ROM) lub w pamięci uruchomionej gry, [I] = wniosek, [?] = nieustalone, [N] = nietestowane.
Zadanie (29.12.2026, 16:02): zastąpić kod „Odblokuj Super-Combo Challenge” kodem, który odblokowuje wszystkie challenge **bez dawania medali** (do testów bez zapisu).

## 1. Jak gra przechowuje challenge [V]
- **Cztery zestawy**: Race, Time Trial, Weapon, Super Combo. Każdy ma **7 challenge** (po jednym na tor; ostatni, siódmy, to „GOLD CHALLENGE”).
- **Rekord zestawu** (0x134 B = 7 × 0x2C B): `0x80094BE4` (Race), `0x80094D18` (Time Trial), `0x80094E4C` (Weapon), `0x80094F80` (Super Combo). W każdej pozycji rekordu (0x2C B) bajt **+0x28 = medal** (0 = brak; 3 = złoto [V]: tak sprawdza `func_800550A8`; 1 i 2 = brąz i srebro [I]). Bajt `+0x131` rekordu = flaga „złote challenge odblokowane”, `+0x132` = flaga ustawiana przez `func_80054F84`, gdy medale pozycji 0..5 są wszystkie ≠ 0 (znaczenie „zestaw ukończony” [I]).
- **Pozycje menu** (0x40 B każda): tablica `0x800930A4`, listy challenge zaczynają się pod `0x80093564` (Race), `0x80093DE4` (Time Trial), `0x800941E4` (Weapon), `0x800945E4` (Super Combo); pozycja 0..5 = „CHALLENGE 1..6”, pozycja 6 = „GOLD CHALLENGE”. Bajt **+0x25 = pozycja dostępna**, bajt **+0x39 = zablokowana** (ważny dla pozycji 6 i dla typu Super Combo).
- **Typy challenge** w menu głównym: pozycje 14 (RACE), 15 (TIME TRIAL), 16 (WEAPON), 17 (SUPER COMBO) tablicy `0x800930A4`; blokadę Super Combo niesie bajt `0x8009351D` (+0x39 pozycji 17), początkowo 1.
- **Zapis (Controller Pak)** zawiera tylko medale: bufor `0x800C5118`, medale zestawów od +0x0B (7 B na zestaw: `0x800C5123`, `0x800C512A`, `0x800C5131`, `0x800C5138`). Wczytuje je `func_8005A0F8` (sekcja stosowana przy ręcznym LOAD i przez autoload portu, **nie** przy natywnym rozruchu `func_8005A314(1,1,1,0)`), po czym `func_80059F58` **przelicza** blokady z medali. Flagi dostępności pozycji nie są zapisywane.

## 2. Reguły odblokowania wg kodu gry [V]
- `func_80054F08(tablica, zestaw, i)`: jeśli `i < 5` i medal pozycji `i` ≠ 0, to pozycja `i+1` dostaje `+0x25 = 1`, `+0x39 = 0`. Zwraca 1, gdy pozycja `i+1` (dla `i < 6`) jest dostępna; wynik decyduje o pokazaniu **NEXT CHALLENGE** na ekranie wyników (`func_8006CDB0`, wywołanie w 0x8006D63C z `frontendOptions+0x60/+0x64/+0x16`).
- `func_800551AC(tablica, zestaw)`: gdy `+0x131 == 0` i medale pozycji 0..5 wszystkie = 3 (złoto), pozycja 6 dostaje `+0x25 = 1`, `+0x39 = 0`, a `+0x131 = 1`.
- `func_80054FF8`: gdy bajt `0x8009351D` ≠ 0 i medale 0..5 w zestawach Race, Time Trial i Weapon są wszystkie ≠ 0, zeruje `0x8009351D` (Super Combo otwarty, komunikat „SUPER COMBO CHALLENGES OPENED!”).
- `func_800550A8`: gdy wszystkie 7 medali we wszystkich czterech zestawach = 3 i `0x800C5B88 == 0`, ustawia `0x800C5B88 = 1` i wywołuje `func_80050358` („ALL GOLD MEDALS AWARDED!”).
- Numer wybranego challenge: `frontendOptions+0x16` (`0x800C5B36`), `g_gameType = 6`, `frontendOptions+0x15` = wariant 1..4 (doc 58).

## 3. Weryfikacja na uruchomionej grze (kopia chmurowa, zapis użytkownika z 28–29.12.2026) [V]
Pamięć gry po wczytaniu zapisu (autoload) zgadza się w całości z regułami z §2: Race = 7 × złoto, flagi `+0x131 = +0x132 = 1`, pozycje 1..6 dostępne, pozycja 6 odblokowana; Time Trial medale [3, 3, 1, 0, 0, 0, 0] → dostępne pozycje 0..3; Weapon [2, 0, …] → pozycje 0..1; Super Combo [0, …] → tylko pozycja 0; typ Super Combo nadal zablokowany. Na świeżym zapisie wszystko poza pozycją 0 jest zablokowane (stan z ROM).

## 4. Kod „Odblokuj wszystkie challenge” (cheat 12, klucz `challenges`) [V zmiana w kodzie, test w chmurze]
- **Co robi:** `w64_unlock_challenges` (`libultra_stubs.cpp`, wołana z `w64_apply_cheats` w menu i w kroku wyścigu): dla każdego z 4 zestawów ustawia pozycje 1..5 `+0x25 = 1`, `+0x39 = 0` i pozycję 6 `+0x25 = 1`, `+0x39 = 0`, oraz `0x8009351D = 0` (typ Super Combo). **Nie dotyka medali (+0x28), flag `+0x131/+0x132` ani zapisu.**
- **Po wyłączeniu kodu** (zmiana w launcherze działa po ok. 1 s) stan jest przeliczany tak jak w grze: pozycje 1..5 dostępne tylko przy medalu poprzedniej ≠ 0, pozycja 6 zablokowana, gdy `+0x131 == 0`, Super Combo zablokowany, gdy brakuje medali w Race/Time Trial/Weapon.
- **Zmiana nazwy klucza:** dawny klucz `supercombo` w `[cheats]` pliku `w64_launcher.ini` jest ignorowany; nowy klucz to `challenges`. Launcher: grupa „Odblokowania”, pozycja „Odblokuj wszystkie challenge” (PL/EN/UK).
- **Testy w chmurze [V]** (silnik z tą zmianą, tryb bez grafiki, bot wciskający przyciski): (1) zapis użytkownika + kod włączony: wszystkie 4 × 7 pozycji dostępne i odblokowane, typ Super Combo odblokowany, medale bez zmian; po wyłączeniu stan identyczny z tym bez kodu (zestawy 1, 2, 3 i typ Super Combo wracają do stanu z medali). (2) Świeży zapis, kod włączony: wszystko odblokowane; po wyłączeniu wraca stan z ROM. (3) **Test zachowania:** świeży zapis, wejście w Race Challenge, 4 × W DÓŁ, A: **z kodem** gra startuje challenge nr 5 (`+0x16 = 4`, tor 3, `g_gameType = 6`), **bez kodu** (kontrola) zostaje challenge nr 1 (`+0x16 = 0`, tor 1).
- **Nie sprawdzono [N]:** ekranów wyników i przycisku NEXT CHALLENGE po wygranej z kodem (z kodu [I]: pozycja `i+1` dostępna, więc `func_80054F08` zwraca 1 bez medalu); wyglądu pozycji w menu z prawdziwym rendererem; kompilacji pod Windows w chmurze (na Windows kod zbudował i sprawdził użytkownik 29.12.2026: „kod działa”; ekran NEXT CHALLENGE po wygranej z kodem nadal nie był sprawdzany).
- **Do testów bez zapisu:** kod nie zmienia zapisu, ale gra nadal zapisuje medale zdobyte w trakcie; do pełnego testu bez zapisu włącz w launcherze wyłączenie autozapisu (`autosave=0`).
