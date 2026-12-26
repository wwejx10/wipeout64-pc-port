# 55. Maksymalna energia statku (`func_80020CF8`) i flagi modyfikatorów obrażeń

Legenda: [V] = asembler + dane ROM (tablice `0x8008A9A0`, `0x8008A9B4`, doubles `0x80001220/28`), [I] = wniosek, [?] = nieustalone. Uzupełnia doc 54.

## `func_80020CF8(statek)` – próg zniszczenia [V]
Zwraca maksymalną „energię” (próg, przy którym licznik obrażeń `0x8009BCE0 + 4·statek` powoduje eliminację, doc 54).
1. **Klasa statku** = `statek / 3` (jump table `0x800011E0`: statki 0–2 → 0, 3–5 → 1, 6–8 → 2, 9–11 → 3, 12–14 → 4).
2. **Wartość bazowa** z tablicy `0x8008A9A0` (dane ROM `0x8B5A0`): klasa 0 = **550**, klasa 1 = **660**, klasa 2 = **750**, klasa 3 = **1000**, klasa 4 = **330**.
3. **Statki sterowane przez AI:** jeśli `0x800C5B30` (liczba graczy 1–4) ma wartość N, to statki NIE będące graczami 1..N są mnożone przez **`0x8008A9B4[klasa] / 100`** = **50/100 = ×0,5** (wartości `[50,50,50,50,50]`). W praktyce: **statki AI mają o połowę mniejszą wytrzymałość** niż zwykły limit (np. klasa 0: 275 zamiast 550) [V @0x80020E6C–0x80020EA0].
4. **Tryby 2–4 graczy** (`0x800C5B30 ≥ 2`): dla statków graczy limit jest zwiększany o **+25%** (`+ limit·0,25`, double `0x80001228`), np. 550 → 687 [V @0x80020EFC].
5. Flaga `*(0x800923F9)` ≠ 0 (ustawiona np. w trybie specjalnym/„cheat”) podmienia statek w zapytaniu na gracza 4 (`0x800A9F94`)/3 – tylko wybór wiersza tabeli [V; znaczenie [?]].

Przykładowe progi: typowy gracz klasy 0 (1 gracz) 550; AI klasy 0: 275; gracz klasy 3 w trybie 2P: 1250 [obliczenia z kodu].

## Zestawienie z obrażeniami (doc 53) [I]
Rockets (100) zabijają gracza klasy 0 w 6 trafień (550), AI klasy 0 w 3; Quake/MiniGun/Mines liczone analogicznie. Typ 22 (10000) zawsze zabija.

## Flagi modyfikatorów (doc 54) – skorygowane wg doc 14 [V]
Wbudowane kody gry (detektor `PadUpdateAndCheats`, `func_80027648`, doc 14 §2) przełączają bajty: **`0x80091C28` = kod „obrażenia” (podwójne obrażenia broni, Cyclone)**, **`0x80091C26` = kod „energia” (tarcza się nie wyczerpuje – licznik obrażeń gracza 0 jest zerowany, doc 54 krok 6)**, `0x80091C24` = „amunicja”, `0x80091C27` = „czas”. Zatem modyfikator ×2 (doc 54 krok 4) jest efektem kodu „obrażenia”; `0x80092F14` ustawiane razem z `0x80091C28` (1/0) i kopiowane do `0x800C5B7E`. `0x80094F7E` ustawiane w `0x8005AA7C` (menu opcji) – druga ścieżka włączenia tego samego efektu [I; szczegóły [?]].
Cheaty z launchera (doc 14 §1: `damage`, `energy` …) to osobny mechanizm w silniku (`w64_cheat`) i nie zmieniają tych bajtów, chyba że `w64_apply_cheats` wpisuje flagi wbudowanych kodów (doc 14 §1, ostatni punkt).

## 60 FPS [I]
Funkcja jest czysta (odczyt tablic i flag), wołana z `func_80042764` (blokowanej na klatce skip) i HUD (`func_8002D350`): brak wpływu.
