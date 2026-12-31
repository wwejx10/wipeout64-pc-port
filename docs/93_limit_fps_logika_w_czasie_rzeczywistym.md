# 93. Limit FPS (35–360 i bez limitu), logika w czasie rzeczywistym, V-Sync (v1.4)

Legenda: [V] odczytane z kodu lub zmierzone w testach bez grafiki (Linux, chmura), [I] wniosek, [?] nieustalone, [N] nie testowane w grze (czeka na test na Windows z prawdziwym GPU).

## 1. Co się zmieniło
- Launcher, zakładka Obraz: zamiast listy „60 FPS / 30 FPS (oryginał)” jest **suwak „Limit FPS”** (35–360; skrajnie w prawo = „bez limitu”) oraz pole **„Synchronizacja pionowa (V-Sync)”**. Zapis w `w64_config.ini`, sekcja `[video]`: `fps=` (0 = bez limitu, 35–360; wartości 1–34 są podnoszone do 35; wartość spoza 0–360 = 60), `vsync=0/1` (domyślnie 1), `classic_pacing=0/1` (domyślnie 0; 1 = stary sposób, patrz §4).
- Opcja „30 FPS” **dotąd nie działała** [V]: launcher zapisywał `fps=30`, silnik wczytywał to do `Config::fps`, ale żaden kod tego nie używał (czas ramki 0,0165 s i pomijanie co drugiej aktualizacji były na stałe). Po naprawie limit działał także dla 30 (klatka co 1/30 s, bez interpolacji, jak oryginał); dolny limit suwaka ustawiono potem na 35 (doc 95), więc 30 FPS nie da się już wybrać.
- **Logika gry jest niezależna od liczby klatek** (w wyścigu): zawsze 30 kroków logiki na sekundę rzeczywistego czasu. Gra nie zwalnia, gdy komputer daje mniej klatek niż limit (do ok. 30 FPS), a przy większym limicie ruch statków i kamer jest wygładzany interpolacją.
- Cheat „Tempo gry” (25–200 %) skaluje teraz czas akumulatora (zamiast zmieniać czas klatki), więc działa tak samo przy każdym limicie FPS.

## 2. Jak to działa [V z kodu]
1. **Wątek VI** (`ultramodern/src/events.cpp`, nowa łatka `patches/N64ModernRuntime_fps.patch`): dotąd na sztywno 60 Hz. Teraz `ultramodern::set_vi_rate(hz)` (20–1000 Hz) zmienia częstotliwość „przerwań VI” w trakcie działania (zegar z punktem odniesienia, bez skoku licznika). Wiadomości audio (AI) zawsze idą 60 razy na sekundę, niezależnie od częstotliwości VI (przy 60 Hz kod jest taki jak był).
2. **Silnik** (`libultra_stubs.cpp`): w wyścigu `w64_set_frame_wait` ustawia VI na docelową częstotliwość R (z `w64_opt_target_rate()` w `main.cpp`) i stałą oczekiwania schedulera gry `D_80003CA8` (dotąd 0,0165 s) na 0,85/R s (dla R = 60 bez zmian: 0,0165 s). Poza wyścigiem (menu, ładowanie) VI wraca do 60 Hz, a stała do oryginalnej 0,034 s.
3. **Akumulator czasu** w `w64_race_update_hook` (hak na wejściu `RaceUpdate`): z każdą klatką dodajemy rzeczywisty czas od poprzedniej klatki (× tempo gry); gdy zbierze się krok 1/30 s, ta klatka wykonuje `RaceUpdate`, w przeciwnym razie jest tylko rysowana (jak dotychczasowa „klatka pomijana”, z przywracaniem stanu zmienianego przez `RaceRender`, doc 11). Maksymalnie jeden krok na klatkę; po pauzie lub zacięciu dłuższym niż 0,25 s akumulator jest zerowany (bez gonienia).
4. **Interpolacja**: na każdej klatce rysujemy stan pośredni między poprzednim a obecnym krokiem logiki, w ułamku `alpha = akumulator / krok` (pozycje i kąty statków, pozycja i macierz obrotu kamer; ta sama funkcja co dotąd, teraz z dowolnym ułamkiem, także na klatkach bez kroku). Koszt: obraz opóźniony o jeden krok logiki (33 ms) względem stanu gry, dawniej średnio ok. 25 ms [I].
5. **Limit przy V-Sync**: z V-Sync docelowa częstotliwość = min(limit, odświeżanie monitora z RT64); „bez limitu” z V-Sync = odświeżanie monitora, bez V-Sync = 1000 (górny bezpiecznik). Bez tego nadmiarowe aktualizacje ekranu czekałyby w kolejce prezentacji i narastałoby opóźnienie [I].
6. **V-Sync wyłączony**: silnik przy starcie tworzy plik `novsync.txt` (z napisem `w64auto`) obok gry; RT64 (nasza łatka) wyłącza wtedy synchronizację pionową (D3D12: interwał 0, Vulkan: tryb IMMEDIATE, jeśli obsługiwany). Przy `vsync=1` silnik usuwa tylko własny plik; ręcznie utworzony `novsync.txt` (bez znacznika) zostaje.

## 3. Wyniki testów bez grafiki (Linux, ROM użytkownika, bot: Race 5, jazda z gazem) [V]
Silnik z atrapą renderera; 1 s = jeden wiersz `fr` (klatki) / `up` (kroki logiki):
| Limit (V-Sync) | klatek/s | kroków logiki/s |
|---|---|---|
| 30 | 30 | 30 |
| 45 | 45 | 30 |
| 60 | 60 | 30 |
| 90 (wył.) | 90 | 30 |
| 144 (wył.) | 144 | 30 |
| 240 (wył.) | 240 | 30 |
| bez limitu (wył.) | ok. 750 (średnia; VI 1000 Hz) | 30 |
- Symulacja wolnego GPU (opóźnienie 2 ms na zadanie graficzne): klatek 32–38/s, kroków logiki 30/s, czyli gra nie zwalnia; przy 4 ms: 30/30 (granica). Poniżej 30 klatek/s zwalnia, jak oryginał (patrz §5).
- Tempo gry 50 %: 15 kroków/s przy 60 FPS; 200 %: 60 kroków/s przy 144 FPS.
- Interpolacja: `alpha` przy 144 FPS przebiega pilą 0 → 1 co ok. 4,8 klatki; kolejne pozycje statku rosną równomiernie (1–2 jednostki na klatkę przy tej prędkości) [V].
- Test jednostkowy `w64_config.h`: `fps=0|144|30|60` zapisuje się i wczytuje poprawnie, `fps=29` i `fps=361` → 60 [V].

## 4. Tryb zgodności
`classic_pacing=1` w `[video]` przywraca stary sposób (co druga klatka krok logiki, rysowanie 60 Hz, środek między krokami na klatce z krokiem). Przy limicie innym niż 60 stary sposób nie ma sensu, służy tylko do porównań.

## 5. Ograniczenia i do sprawdzenia [N]/[?]
- **Poniżej 30 klatek/s gra zwalnia** (jeden krok logiki na klatkę). Wykonanie kilku kroków w jednej klatce wymagałoby rysowania pośrednich klatek bez wyjścia (`RaceRender` zmienia stan gry: timery HUD, pociski, cząsteczki) [I].
- Efekty liczone w kodzie rysującym (cząsteczki, smugi, przewijanie tekstur) nadal odświeżają się 30 razy na sekundę, bez interpolacji; ruch statków i kamer jest płynny [I].
- Pozostałe liczniki gry liczone na przerwanie VI (np. `D_800969A8`, scheduler `func_80065C38`) nie były badane pod kątem częstotliwości innej niż 60 Hz; w testach nic się nie zawiesiło, a bot przeszedł menu i wyścig przy każdej wartości [V], ale zachowanie na prawdziwym GPU i przy 2–4 graczach nie było sprawdzane [N].
- Prezentacja RT64 (Vulkan i D3D12) przy VI powyżej 60 Hz oraz zachowanie kolejki prezentacji bez V-Sync [N]; „bez limitu” bez V-Sync ogranicza VI do 1000 Hz, a rzeczywiste FPS zależy od procesora i GPU.
- Audio i miganie obrazu przy VI innym niż 60 Hz: przyczyny i poprawki w doc 94 (po teście użytkownika „bez limitu”); odsłuch na prawdziwym sprzęcie [N].
- Opóźnienie sterowania: obraz o jeden krok logiki (33 ms) starszy niż stan gry [I]; przy 30 FPS i 60 FPS ok. 8 ms więcej niż dawniej [I].
- Pliki: `libultra_stubs.cpp`, `main.cpp`, `w64_config.h`, `launcher/launcher.cpp`; łatka `patches/N64ModernRuntime_fps.patch` (kolejność: po `N64ModernRuntime_komunikaty.patch`).

## 6. Aktualizacja (po teście na Windows)
Poniżej 60 klatek/s VI zostaje 60 Hz, a klatki są rozkładane w czasie (dithering), nie przez zmianę częstotliwości VI; powyżej 60 VI = limit FPS, bufor audio najwyżej 60/s, prezentacja RT64 w trybie `Console`. Szczegóły i pomiary: **doc 94**.

Dolny limit suwaka to 35 FPS (decyzja użytkownika po teście 30 FPS na Windows, przycinanie dźwięku, doc 94). Wartości `fps=1..34` w `w64_config.ini` są wczytywane jako 35, `fps=0` = bez limitu, powyżej 360 = 60 [V, test jednostkowy].
