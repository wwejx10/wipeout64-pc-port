# 94. Miganie obrazu i za szybki dźwięk przy częstotliwości innej niż 60 Hz

Test użytkownika (Windows) z opcją „bez limitu”: „HUD cały czas miga, dźwięk idzie dużo za szybko”. Przyczyny znalezione i naprawione w chmurze (test z prawdziwym rendererem: Vulkan programowy lavapipe + Xvfb, boty wejścia z doc 93).

## 1. Dźwięk za szybki [V]
- Wątek audio gry (`func_80075C28`, kolejka pod `D_800FB318`) dostaje komunikat z **każdego przerwania VI** (scheduler rozsyła go klientom). Przy każdym komunikacie `func_80075D68` buduje kolejny bufor audio i wysyła go przez `osAiSetNextBuffer`.
- Dotąd (doc 93) nasz wątek VI w wyścigu chodził z częstotliwością R (limit FPS), więc bufory powstawały R razy na sekundę. Pomiar `queue_samples`: 60 fps → 60 wywołań/s i 23 tys. ramek/s; **144 fps → 144 wywołań/s i 50 tys. ramek/s** (SDL ucinał nadmiar, muzyka grała szybciej).
- Przy R poniżej 60 odwrotnie: 45 fps → 45 wywołań/s i 20,8 tys. ramek/s, 30 fps → 13,8 tys. ramek/s, czyli bufory za krótkie i dźwięk urywany.
- **Poprawka A (R powyżej 60):** hak `before_vram = 0x80075D68` w `gen_toml.py` wywołuje `w64_audio_gate` (`libultra_stubs.cpp`): bufor powstaje najwyżej 60 razy na sekundę czasu rzeczywistego (z mnożnikiem szybkości gry), reszta przerwań zwraca `v0 = 0`, czyli „brak bufora” (pętla audio idzie dalej).
- **Poprawka B (R poniżej 60):** VI zostaje 60 Hz (audio i ekran jak w oryginale), a częstotliwość klatek ustawia scheduler: stała `D_80003CA8` jest wyliczana dla każdej klatki z „idealnej” osi czasu (dithering: 45 fps = odstępy 1,1,2,1,1,2 tyknięć VI), `w = (m - 0,5) / 60`.
- **Poprawka C (limit 30, test użytkownika: „audio trochę przycina”):** przy 30 fps scheduler czeka 25 ms przed klatką, więc przerwania VI, a z nimi bufory audio, przychodzą seriami: odstępy do 40 ms, 12–15 na sekundę (pomiar `queue_samples`; przy 60 fps maks. 18 ms, przy 45 maks. 24 ms), a kolejka SDL zmniejszała się do 6–16 ms. Przy limicie poniżej 60 poduszka audio w `main.cpp` (`w64_cushion_bytes`) rośnie z 40 do 100 ms: minimum kolejki po rozruchu ok. 30 KB (ok. 80 ms), czyli ponad dwa razy dłużej niż najdłuższa przerwa. Koszt: dźwięk opóźniony o ok. 60 ms tylko przy limicie poniżej 60 [V w teście bez odsłuchu, odsłuch [N]]. Próba dodawania ciszy przy niskiej kolejce nie działa: pętla regulacji gry (długość bufora zależy od `osAiGetLength`) od razu ją kasuje [V].
- Wynik testu [V] (null renderer, 50 s): limit 30 → 30 klatek/s, 45 → 46, 50 → 50, 60, 144, bez limitu → 60 wywołań audio/s i ok. 23,2 tys. ramek/s we wszystkich przypadkach (przy 30 fps: 55–60 wywołań/s).

## 2. Miganie toru i HUD [V]
- Gra składa jedną klatkę z **7 zadań graficznych** (tło, tor, 2D/HUD na końcu), po nich woła `osViSwapBuffer`.
- RT64 ma tryb prezentacji `SkipBuffering` (domyślny): na przerwanie VI pokazuje **bufor, który ostatnio rysowano**, a nie ten wskazany przez VI. Jeśli prezentacja wypadnie między zadaniami tej samej klatki, na ekranie jest klatka niedokończona (samo niebo i celownik, bez toru, napisów i HUD).
- Przy 60 Hz prezentacja zbiega się z początkiem klatki (kolejny VI przychodzi po zakończeniu rysowania), więc nie było widać. Przy VI > 60 Hz albo klatce dłuższej niż 1/60 s prezentacja trafia w środek klatki.
- Pomiar z prawdziwym rendererem (lavapipe, nagranie 20 s po 60 klatek/s, liczba przełączeń „pełna ↔ częściowa klatka”): 60 fps: 4; 144 fps: 16; bez limitu: 53 (częściowych klatek 66 z 1162). Ograniczenie liczby prezentacji pogarszało wynik (tryb eksperymentalny: 221 przełączeń), więc przyczyną nie jest liczba prezentacji, lecz moment.
- **Poprawka:** `render_context.cpp`: `app->enhancementConfig.presentation.mode = Console` (pokazuje bufor wskazany przez rejestry VI, a ten po `osViSwapBuffer` jest zawsze kompletny) oraz `events.cpp`: zadanie `ScreenUpdateAction` dostaje rejestry VI **po** `update_vi()` (bufor ustawiony ostatnim `osViSwapBuffer`, jak na konsoli), nie sprzed jednego przerwania.
- Wynik po poprawce [V]: 0 przełączeń i 0 częściowych klatek przy 60, 144, 45 (VI 60) i bez limitu; obraz poprawny (niebo, tor, „DEMO MODE”, celownik).
- Zmiana dotyczy także 60 FPS (domyślne): opóźnienie obrazu takie samo jak dotąd [I] (prezentacja przy tym samym przerwaniu VI), ale tryb jest odporny na klatki dłuższe niż 16,7 ms, które wcześniej mogły migać [I].

## 3. Sprawdzone i odrzucone [V]
- Kolejność prezentacji sama w sobie (stare rejestry vs nowe) nie była przyczyną: log zadań/zamian/prezentacji (okno `W64_VILOG`) nie wykazał ani jednej prezentacji bufora, do którego gra właśnie rysowała, w żadnej kolejności. Przyczyną jest tryb `SkipBuffering` w RT64 (wybór „ostatnio rysowanego” bufora).
- Liczba zadań graficznych na klatkę: zawsze 7, także przy 144 fps i bez limitu (log).

## 4. Pliki
`libultra_stubs.cpp` (`w64_audio_gate`, dithering poniżej 60 FPS), `w64_game_api.h`, `game_loader.cpp`, `module/w64_game_module.cpp` (nowy wskaźnik hosta `w64_audio_gate`), `gen_toml.py` (hak `func_80075D68`), `render_context.cpp` (tryb `Console`), `main.cpp` (poduszka audio poniżej 60 FPS), `patches/N64ModernRuntime_fps.patch` (kolejność `ScreenUpdateAction`).
Po aktualizacji: `.\build_clean.bat --recomp` (zmienia się hak i biblioteki).

## 5. Do sprawdzenia [N]
- Wynik użytkownika (Windows, D3D12) po poprawkach A i B (i Console): bez limitu ok. 87–90 fps (limit sprzętu), HUD nie migał, dźwięk poprawny; przy limicie 30 lekkie przycinanie dźwięku (poprawka C jeszcze nie sprawdzona na sprzęcie).
- Odsłuch dźwięku i wygląd na prawdziwym GPU (D3D12 i Vulkan) przy 144 fps; opóźnienie sterowania w trybie `Console` przy 60 FPS.
- Menu, 2–4 graczy i wideo (intro) w trybie `Console`: w teście wyścigu i dema bez zastrzeżeń.
