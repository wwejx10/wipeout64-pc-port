# 99. Tryb wieloosobowy (2–4 graczy): audyt opcji, zasięg scenerii, zapas listy obiektów

Status: wdrożone 2026-12-30 na prośbę użytkownika („opcje tylko dla jednego gracza mają działać też dla 2, 3 i 4”; poprawka przepełniania obiektów wokół toru; skrócenie opisów w launcherze). Znaczniki: [V] sprawdzone w kodzie/ROM-ie lub testem w chmurze, [I] wniosek, [N] nietestowane, [?] nieznane. **Tryby 2–4 graczy nie zostały uruchomione w grze** (test w chmurze bez prawdziwego menu i padów, doc 97 §4), więc wszystko, co dotyczy 2–4 graczy, jest sprawdzone tylko w kodzie [V] i wymaga próby w grze [N].

## 1. Audyt: które opcje działały tylko dla gracza 1

| Opcja | Wynik audytu [V z kodu] |
|---|---|
| Zasięg terenu i obiektów wokół toru | Było tylko 1 gracz (warunek `0x800C5B30 == 1`). **Poprawione** (§2). |
| Nieskończona energia (flaga 0x80091C26) | `func_80042764`: zerowanie obrażeń tylko dla statku z `0x800A5E2C` (gracz 1). **Poprawione**: hak przed 0x80042CA0 robi to samo dla graczy 2–4 (`0x800A9F8C/90/94`). |
| Nieskończone bronie (flaga 0x80091C24) | `func_80027514`: nową broń dostaje zawsze statek z `0x800A5E2C`, niezależnie od tego, kto strzelił. **Poprawione**: hak przed 0x800275A0 podstawia indeks strzelającego statku, gdy jest graczem 1–4 (w 1P bez zmian; gdy strzela statek SI, dawne zachowanie). |
| Licznik prędkości | **Wycofany** na prośbę użytkownika (opcja i klucz `speedmeter` usunięte; doc 100 §5). Poniższy §3 opisuje tylko licznik FPS i zasady współrzędnych HUD. |
| Licznik FPS | W 2–4 graczach pozycja (8, 224) leży poza oknem gracza 1 [I]; **przeniesiony** do okna gracza 1 (§3; licznik prędkości został później wycofany). |
| Wolna kamera | Steruje kamerą gracza 1 (`w64_cam_node(0)`); w grze wieloosobowej zastępuje widok gracza 1, pozostałe okna działają normalnie [V z kodu, N]. Nie rozszerzono (osobna kamera na okno to większa funkcja); opis w launcherze to mówi. |
| Mnożnik prędkości, Nieskończony autopilot, SI: bez ruchu/broni, Phantom Pain, Heaven or Hell, Floor Hugger, Wybór broni klawiszami, Pula losowych broni, Zasięg rysowania statków, Dystans rysowania toru, wibracje | Już obsługują wszystkich graczy (pętle po 4 indeksach graczy lub wszystkie statki) [V z kodu]. |
| Nieskończony czas, Podwójne obrażenia, Odblokowania | Flagi globalne gry, działają dla wszystkich statków/gracza zgodnie z kodem gry [V]. |

## 2. Zasięg scenerii dla 2–4 graczy i zapas listy obiektów

**Dlaczego wcześniej tylko 1P (doc 84 §13do):** pula macierzy 204 wpisów (`0x800A0F34`, doc 77) nie ma sprawdzania zakresu i jest wspólna dla wszystkich okien jednej klatki; lista obiektów sekcji miała twardy limit 128 wpisów (bufor tymczasowy na stosie, `func_8001A560`), przekroczenie wywoływało błąd gry albo (po hamulcu z §13dr) pomijało obiekty w kolejności pętli.

**Zmiany (`gen_toml.py`):**
1. Mnożnik promienia listy obiektów: `k = 100 + (zasięg% − 100) / liczba_graczy` (%). Dla 1 gracza identycznie jak dotąd; dla 2–4 graczy nadwyżka ponad 100% jest dzielona (200% → 150% dla 2P, 133% dla 3P, 125% dla 4P). 100% = bez zmian we wszystkich trybach.
2. **Większy bufor listy:** `fp` (r30) w `func_8001A560` ustawiony po `addiu fp, sp, 0x10` (@0x8001A648) na wolny RDRAM `0x80700000` (obszar zerowy w zrzutach), limit **1024** wpisów zamiast 128 (hak @0x8001AAD4 zastępuje dodanie wpisu). Nie ma już pomijania obiektów z powodu listy ani błędu `8000F120` przy zwykłych torach. Test w chmurze [V] (zasięg ×10, wszystkie 210 obiektów toru 1 w każdej liście): najdłuższa lista 210 (> 128), 467 list > 128, gra działa bez błędu do kroku logiki 900.
3. **Straznik puli macierzy przy rysowaniu obiektów** (`func_80028AE4`, hak @0x800292A8; tylko gdy zasięg > 100%): obiekt jest pomijany, gdy licznik puli `0x800A0F34` ≥ 170, albo gdy to wywołanie zużyło już `150 / liczba_graczy` wpisów (zapis licznika przy wejściu @0x80028BC8 pod `0x807FF3B4`). Pula nie może więc zostać przepełniona przez obiekty (zapas ≥ 34 wpisy dla statków i reszty). Test [V]: przy sztucznie niskim progu (6) straznik pominął 6889 obiektów, gra działała dalej.
- Pominięte przez straznik są obiekty z końca iteracji pętli (nie zawsze najdalsze) [I]; w 1P przy 200% próg 170 nie jest osiągany (pomiar doc 84 §13ds: narysowane max 60) [I].

## 3. Liczniki na ekranie w grze wieloosobowej

`func_8002D350` (HUD) jest wołana raz na gracza z `sp+0x18` = numer gracza od 1 (w miejscu haka @0x80030A14 `sp` jest już zwrócony do ramki wołającego, więc to slot wołającego `s1`, [V] w kodzie `func_80034658`) i `sp+0x1C` = układ ekranu gracza (`frontendOptions+0x28…`: 3 = góra, 4 = dół, 5 = lewa-góra, 6 = prawa-góra, 7 = lewa-dół, 8 = prawa-dół). Współrzędne DrawText są **bezwzględne dla ekranu 320x240**, a rysowanie jest przycinane do okna bieżącego gracza – napis dla gracza p musi więc leżeć w jego oknie (stąd przesunięcie o 160 px w prawo dla układów 6 i 8 oraz o 120 px w dół dla 4, 7 i 8). **Stan po wycofaniu licznika prędkości (doc 100 §5):** 1P: „FPS n” w (8, 224) lub wg `metx/mety`; 2–4 graczy: „FPS n” tylko w oknie gracza 1 (x = 8, y = 48; `metx/mety` względem rogu okna). Opisane wyżej odkrycia (numer gracza z `sp+0x18`, układ z `sp+0x1C`, współrzędne bezwzględne przycinane do okna) pozostają prawdziwe [V] i można z nich skorzystać przy kolejnych elementach HUD per gracz. Historyczna wersja z licznikiem prędkości została przetestowana w chmurze na prawdziwym wyścigu 4P (każdy gracz „SPD n” we własnym oknie).
