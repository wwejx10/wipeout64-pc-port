# 95. Rozdzielczość (natywna, natywna x2), 30 FPS poza wyścigiem

## 1. Opcja „Rozdzielczość” w launcherze (zakładka Obraz)
Nie ma opcji rozmiaru okna: okno zawsze ma ok. 90% wysokości obszaru roboczego ekranu (16:9; zapas na pasek zadań), a gdy się nie mieści – 1280×720. Opcja ustawia rozdzielczość renderowania obrazu (w pełnym ekranie – rozdzielczość pełnego ekranu). Klucze w `[video]` pliku `w64_config.ini`: `res_mode` (0, 1, 2) i `resolution` (wysokość renderowania dla trybu 2).
| Pozycja | `res_mode` | Rozdzielczość wewnętrzna RT64 |
|---|---|---|
| Natywna (ekran) – domyślna | 0 | całkowita wielokrotność 240 linii dopasowana do ekranu/okna (dotychczasowy tryb „Auto”) |
| Natywna x2 | 1 | wielokrotność 240 linii dająca ok. 2× wysokości ekranu/okna (`ceil(2·H/240)`), potem zmniejszana do ekranu (wygładzenie, bardzo wymagające dla GPU) |
| 480p … 4K | 2 | wysokość `resolution` (480/720/1080/1440/2160) podzielona przez 240 (`w64_opt_res_multiplier` = `res_h/240.0`), obraz skalowany do ekranu/okna |
- Wysokość H do trybu x2 liczona raz przy tworzeniu renderera: pełny ekran = rozdzielczość pulpitu (`SDL_GetDesktopDisplayMode`), okno = rozmiar okna. Przełączenie F11 w trakcie gry jej nie zmienia [I].
- Starsze pliki `.ini` bez `res_mode` są wczytywane jako „Natywna”; wartość `resolution` oznacza teraz wysokość renderowania, nie okna (okno dotychczas 720p staje się oknem na ok. 90% ekranu).
- Test w chmurze [V]: okno 1152×648 na ekranie 1280×720 (we wszystkich trybach), tryby 1 i 2 (`resolution=720`) renderują poprawnie (obraz demo), wolniej na GPU programowym; test jednostkowy zapisu i odczytu `res_mode`, `fps` (20→35, 361→60, 0→0). Wygląd i wydajność na prawdziwym GPU, pełny ekran i x2 przy 4K [N].
- Pliki: `w64_config.h`, `main.cpp` (`w64_opt_res_multiplier`, rozmiar okna), `render_context.cpp`, `launcher/launcher.cpp`.

## 2. Dlaczego poza wyścigiem gra ma 30 FPS [V z kodu, I co do przyczyny]
- Scheduler gry czeka między klatkami, aż upłynie czas zapisany w `D_80003CA8` (double). Oryginalna wartość to 0,034 s, czyli klatka co najmniej 34 ms (maks. ok. 30 FPS). Port zapisuje tam w wyścigu inną wartość (`w64_set_frame_wait`: 0,0165 przy 60 FPS lub wynik z limitu FPS), a poza wyścigiem (menu, ładowanie, filmy) zostawia oryginał.
- Logika i animacje menu liczone są najpewniej na klatkę, nie na czas [I], więc przyspieszenie do 60 FPS przyspieszyłoby je dwukrotnie, a ładowanie i zapis audio/wideo też zakładają to tempo. Nie sprawdzano [N].
