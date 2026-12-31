# 92. Licznik FPS i prędkości na ekranie (v1.3)

> **Stan w v1.4:** licznik prędkości statku (`speedmeter`, napis `SPD`) został **usunięty** na prośbę użytkownika (opcja, klucz i kod haka); zostaje licznik FPS (`fpsmeter`). Poniższy opis dotyczy v1.3 i jest zachowany jako dokumentacja techniki (rysowanie czcionką gry w HUD-zie). Zmiany dla 2–4 graczy: doc 99 §3, doc 100 §5.

Legenda: [V] odczytane z kodu / zmierzone, [I] wniosek, [?] nieustalone, [N] nie testowane w grze.

## Co to jest
Dwie opcje w launcherze (zakładka Obraz): **Licznik FPS** (`fpsmeter`) i **Licznik prędkości statku** (`speedmeter`), zapisywane w `w64_launcher.ini`, sekcja `[cheats]` (czytane przez silnik co ok. 1 s, zmiana działa bez restartu gry). Napis (np. `FPS 60  SPD 318`) jest rysowany **czcionką gry** na końcu HUD-u wyścigu, więc: znika, gdy interfejs jest schowany (wolna kamera + klawisz hide_ui, `w64_hud_off`), i widać go tylko w wyścigu (nie w menu).
Opcjonalne położenie: klucze `metx=` (1–320) i `mety=` (1–240) w `[cheats]` (0 lub brak = domyślnie x=8, y=224, czyli lewy dolny róg; współrzędne jak w HUD-zie gry 320×240) [V z użycia `DrawTextShadow`/`DrawTextBox` w HUD]. Launcher zachowuje te dwa klucze przy zapisie, ale ich nie edytuje.

## Zasada: brak wpływu na działanie gry [V]
- Przy wyłączonych licznikach hak wykonuje tylko dwa odczyty `w64_cheat(20)`/`w64_cheat(40)` (zbuforowane liczby) – żadnych zapisów.
- Po włączeniu hak tylko **dopisuje do listy wyświetlania** HUD-u kilka poleceń (ok. 230 B na klatkę w teście: `dl` rośnie o `0xE8` dla napisu `FPS 60  SPD 0`) i zapisuje napis w nieużywanym obszarze RDRAM `0x807FFE00`. Stan gry (statki, timery, losowanie) nie jest dotykany.
- `DrawText` (`func_80035C98`) zapisuje po drodze dwie zmienne globalne (`0x800ABD58` – położenie kursora tekstu, `0x800AA034`); hak zapamiętuje je przed rysowaniem i **przywraca po**, więc kolejne rysowanie tekstu w grze zachowuje się jak bez licznika [V kod; N w grze].
- Test w chmurze (Linux, tryb headless, bot, Race 5, jazda z gazem): porównanie przebiegu z licznikami i bez: wskaźnik końca listy wyświetlania w tych samych klatkach różni się dokładnie o długość dopisanych poleceń (`0xE8` w trzech kolejnych próbkach), czyli reszta sceny jest taka sama; wyścig kończy się bez błędów (`exit=0`) [V]. Pełne porównanie stanu statków między przebiegami nie było robione [N].

## Jak to działa
- Hak w `func_8002D350` (HUD gracza, wołana w pętli dla graczy 1..N; numer gracza liczony od 1 leży w `sp+0x18` rodzica) przed `jr ra` @`0x80030A14` (ten sam punkt co ukrywanie HUD-u): tylko dla gracza 1 wywołuje `func_80035C98(napis, x, y, 8, dl)` – `DrawText` bierze wskaźnik listy z `0x10($sp)` i zwraca nowy w `v0` [V z kodu `func_80035B30`, które robi to samo dla liczb].
- **FPS**: silnik (`w64_cheat(102)` w `main.cpp`) liczy wywołania na narysowaną klatkę wyścigu i zwraca średnią z ok. 0,5 s. To liczba klatek, w jakich gra buduje HUD (czyli klatek wyścigu, 60 przy włączonym 60 FPS), a nie osobny pomiar prezentacji w RT64 [I]. Test jednostkowy `w64_cheat` (sleep 16 ms × 40) dał 64 [V].
- **Prędkość (`SPD`)**: `half ship+0x98` statku gracza 1 (`0x800AA0A4` + `0x108` × `word 0x800A5E2C`) = długość wektora prędkości w jednostkach gry, nie km/h [V doc 58, wzór `ship+0x98 = |v|`]. Wartości w teście: 0 na starcie, kilkaset w czasie jazdy (np. 318, 208, 112 – bot jechał w ścianę) [V]; przelicznik na km/h nieznany [?].

## Do sprawdzenia przez użytkownika [N]
- Położenie i wygląd napisu (kolor, czy nie nachodzi na elementy HUD-u) – domyślnie lewy dolny róg (x=8, y=224); zmiana przez `metx`/`mety` bez przebudowy.
- Tryb 2–4 graczy: liczniki pokazują tylko gracza 1 (rysowane w jego widoku), prędkość tylko jego statku.
- Czy napis `DrawText` ma domyślnie dobry kolor (używa stanu RDP ustawianego w samej funkcji).
