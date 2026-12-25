# Wipeout 64 (USA, Rev 00) – analiza logiki gry

Dokumentacja wygenerowana z deasemblacji `asm/code.s` (978 funkcji, ok. 130 tys. instrukcji) oraz napisów z ROM-u.

## Pliki
| plik | zawartość |
|---|---|
| `01_architektura.md` | wątki, pętla gry, stany, przepływ klatki, pamięć, pliki, wejście/wibracje, grafika |
| `06_renderowanie.md` | **renderowanie**: klatka, zadania RSP, segmenty, viewporty, listy materiałów, tekstury, tryby RDP |
| `02_struktury.md` | struktury i najważniejsze zmienne (opcje wyścigu, statek, kamera, sterta) |
| `03_moduly.md` | podział na oryginalne pliki źródłowe (z napisów assert) |
| `03_zmienne.md` | wszystkie 2267 zmiennych globalnych: typ, liczba odczytów/zapisów, kto czyta i zapisuje |
| `04_funkcje.md` | wszystkie 978 funkcji: parametry, zwracanie, wołane, wołające, zmienne, opis |
| `05_napisy.md` | napisy z ROM i funkcje, które ich używają |
| `pseudo_c/` | pseudo-kod C każdej funkcji (czytelniejszy niż asembler) |
| `names_suggested.txt` | sugerowane nazwy symboli (niezastosowane w `symbol_addrs.txt`) |
| `db.json`, `tools/` | baza maszynowa i skrypty do ponownego wygenerowania / rozszerzania |

## Poziomy pewności
- **V** – przeczytałem kod funkcji i opis wynika z niego.
- **I** – wywnioskowane z napisów, grafu wywołań i zmiennych (prawdopodobne, niezweryfikowane).
- brak oznaczenia – tylko dane automatyczne (parametry, zwrot, wołane, zmienne).

## Zakres (szczerze)
Dla wszystkich 978 funkcji i 2267 zmiennych są dane automatyczne i pseudo-kod. Ręcznie opisanych jest ok. 80 funkcji i ok. 40 zmiennych (rdzeń: start, wątki, pętla gry, stany, wyścig, kamery, pamięć, wejście/wibracje). Reszta (fizyka statków, bronie, AI, HUD, menu, zapis, audio) ma tylko opis automatyczny i wymaga dalszej analizy – narzędzia w `tools/` pozwalają ją prowadzić podsystem po podsystemie.

Parametry bywają przybliżone (heurystyka: rejestr a0..a3 czytany przed zapisem). Zwrot `T` = funkcja ustawia v0 przed powrotem.

| `07_budowa_toru.md` | budowa toru, warianty 1P/MP w WAD |
| `08_fizyka_statkow.md` | fizyka statków, struktura statku, zachowania |
| `09_encje_bronie.md` | encje/bronie, spawn, funkcje aktualizujące |
| `10_zapis_menu_hud.md` | menu, HUD, zapis |

| 11 | [11_hud_timery_60fps.md](11_hud_timery_60fps.md) | Timer checkpointu (func_800339C0), stan zmieniany w RaceRender, pady, kamera, architektura 60 FPS |
| 12 | [12_bron_sterowanie_timer_notatki.md](12_bron_sterowanie_timer_notatki.md) | Pad, zbocza przyciskow, bron, timer checkpointu - stan prac i diagnostyka |
| 13 | [13_bron_kod_romu.md](13_bron_kod_romu.md) | Analiza kodu broni: func_80027228, func_800372B8, broń ciągła, tabele |
| 14 | [14_cheaty_launcher_kamera.md](14_cheaty_launcher_kamera.md) | Kody z launchera (cheats.txt, hooki), opcje zapisu, język/czcionka launchera, analiza wolnej kamery |
| 15 | [15_mapa_kodu_gry_skrot.md](15_mapa_kodu_gry_skrot.md) | Skrót wiedzy o kodzie gry: pamięć/hooki, statki, kody, HUD, pauza, kamera, nieznane |
